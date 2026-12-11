/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/**
 * \file    lp_disp.c
*
 * \brief   This file contains the implementation of the LP_DISP module,
*          providing display initialization, task management, and
*          synchronization between display and system manager.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "sm_rt_module.h"
#include "pm_domain.h"
#include "logger.h"
#include "lp_disp_lcdc.h"
#include "rpmsg/lp_disp_rpmsg.h"
#include "lp_disp.h"
#include "lp_disp_frame.h"
#include "stdbool.h"
#include <string.h>
#include "lcdc.h"

#ifndef DEFAULT_TASK_STACK_DEPTH
#define DEFAULT_TASK_STACK_DEPTH           400
#endif

#define LP_DISP_STACK_DEPTH                (DEFAULT_TASK_STACK_DEPTH * 4)
#define LP_DISP_RESUME_SYNC_TIMEOUT_MS     100U
#define LP_DISP_RPMSG_STOP_TIMEOUT_MS      3000U
#define LP_DISP_SW_INIT_DELAY_MS           100U
#define LP_DISP_PATTERN_UPDATE_PERIOD_MS   1000U

StackType_t  xStackSysDisp[LP_DISP_STACK_DEPTH];
StaticTask_t xTaskBufferSysDisp;

static bool display_active = false;
static bool disp_ready = false;
static bool disp_init_ok = false;
static bool rpmsg_dispcfg_ok = false;
static bool s_rpmsg_stopped_for_poweroff = false;

/* Binary semaphore used to signal that DISP has reached the post-resume
 * sync point required by the resume path.
 * Given from the LCDC ISR via lp_disp_resume_sync_from_isr();
 * waited on from the resume path via lp_disp_wait_resume_sync(). */
static SemaphoreHandle_t s_disp_resume_sync_sem = NULL;
static StaticSemaphore_t s_disp_resume_sync_sem_buf;

/**
 * \brief Signals the display resume synchronization from ISR context.
 *
 * Called from the LCDC interrupt handler to signal that the display
 * has completed the post-resume sync point. This function is ISR-safe
 * and coordinates with the display task to ensure proper synchronization
 * during resume operations.
 *
 * \ingroup group_lp_disp_functions
 */
void lp_disp_resume_sync_from_isr(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (s_disp_resume_sync_sem != NULL)
        xSemaphoreGiveFromISR(s_disp_resume_sync_sem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

static BaseType_t lp_disp_wait_resume_sync(uint32_t timeout_ms)
{
    if (s_disp_resume_sync_sem == NULL)
        return pdFALSE;

    while (xSemaphoreTake(s_disp_resume_sync_sem, 0) == pdTRUE) {
        /* Drain stale semaphore gives (timeout=0, non-blocking) so the next wait sees only a fresh ISR event. */
    }

    lp_disp_lcdc_resume();
    return xSemaphoreTake(s_disp_resume_sync_sem,
                          pdMS_TO_TICKS(timeout_ms));
}

static int lp_disp_handle_poweroff_rpmsg_stop(void)
{
    if (s_rpmsg_stopped_for_poweroff) {
        LP_DISP_RPMSG_LOG("RPMsg already stopped for poweroff\n");
        return 0;
    }
    LP_DISP_RPMSG_LOG("Stopping RPMsg task for poweroff\n");
    if (lp_disp_rpmsg_stop(LP_DISP_RPMSG_STOP_TIMEOUT_MS) == 0) {
        s_rpmsg_stopped_for_poweroff = true;
        return 0;
    }
    LP_DISP_RPMSG_LOG("RPMsg stop failed during poweroff\n");
    return -1;
}

static void lp_disp_handle_poweroff_rpmsg_start(void)
{
    if (!s_rpmsg_stopped_for_poweroff) {
        LP_DISP_RPMSG_LOG("RPMsg start skipped for poweroff, task was not stopped\n");
        return;
    }
    LP_DISP_RPMSG_LOG("Starting RPMsg task\n");

    lp_disp_rpmsg_init();
    s_rpmsg_stopped_for_poweroff = false;
}

static void lp_disp_refresh_ready_state(void)
{
    disp_ready = disp_init_ok && rpmsg_dispcfg_ok;
}

static bool lp_disp_rpmsg_dispcfg_check(void)
{
    const lp_disp_rpmsg_cfg_msg_t *cfg = lp_disp_rpmsg_get_config();

    if (cfg == NULL) {
        return false;
    }

    return (cfg->msg_type == LP_DISP_RPMSG_MSG_CONFIG) &&
           (cfg->xres > 0U) &&
           (cfg->yres > 0U);
}

/**
 * \brief Handle ASOC domain suspend: resume LP display ownership.
 *
 * When the ASOC domain suspends (A55 goes to sleep), the M52-side LP display
 * takes over and resumes independent operation. Re-initializes LCDC
 * ownership, waits for the resume-sync interrupt threshold, and pushes the
 * initial counter pattern.
 *
 * \param[in] state ASOC domain transition state.
 *
 * \return 0 on success, -1 on failure.
 */
int lp_disp_pm_suspend(asoc_domain_state_t state)
{
    //LOG_INFO(LOG_MOD_LCDC, "lp_disp_pm_suspend: state=%d\n", (int)state);
    if (state == DOMAIN_PM_POWEROFF) {
        if (lp_disp_handle_poweroff_rpmsg_stop() != 0) {
            return -1;
        }
        display_active = false;
        rpmsg_dispcfg_ok = false;
        lp_disp_refresh_ready_state();
        return 0;
    }
    s_rpmsg_stopped_for_poweroff = false;

    if(!disp_ready)
        return -1;

    if (lp_disp_lcdc_init(LP_DISP_PATTERN_CLOCK) == MV_LCDC_OK) {
        if (lp_disp_wait_resume_sync(LP_DISP_RESUME_SYNC_TIMEOUT_MS) != pdTRUE) {
            LOG_ERROR(LOG_MOD_LCDC, "SM:DISP:Wait4Intr Timeout!\r\n");
            display_active = false;
            return -1;
        }
        lp_disp_lcdc_update_pattern(LP_DISP_PATTERN_CLOCK);
        display_active = true;
        return 0;
    }
    disp_init_ok = false;
    display_active = false;
    lp_disp_refresh_ready_state();
    LOG_ERROR(LOG_MOD_LCDC, "[lp_disp] mem alloc issue! \r\n");
    return -1;
}

/**
 * \brief Handle ASOC domain resume: hand LP display back to the A55.
 *
 * When the ASOC domain resumes (A55 wakes up), the LP display hands display
 * ownership back to the A55. Handles both suspend-to-A55 handoff and
 * power-off path behavior.
 *
 * \param[in] state ASOC domain transition state.
 *
 * \return 0 on success, -1 on failure.
 */
int lp_disp_pm_resume(asoc_domain_state_t state)
{
    unsigned int suspend_result = 1U;

    //LOG_INFO(LOG_MOD_LCDC, "lp_disp_pm_resume: state=%d\n", (int)state);
    if (state == DOMAIN_PM_POWEROFF) {
        lp_disp_handle_poweroff_rpmsg_start();
        display_active = false;
        rpmsg_dispcfg_ok = false;
        lp_disp_refresh_ready_state();
        return 0;
    }
    s_rpmsg_stopped_for_poweroff = false;

    if (!disp_ready)
        return -1;

    suspend_result = lp_disp_lcdc_suspend();
    if (suspend_result != 0U) {
        LOG_ERROR(LOG_MOD_LCDC, "DISP:Suspend handoff to A55 failed!\n");
        return -1;
    }
    display_active = false;
    return 0;
}

/**
 * \brief Check whether LP display path is ready for updates.
 *
 * \return true when LCDC init and RPMsg configuration are both ready,
 *         false otherwise.
 */
bool lp_disp_is_init_complete(void)
{
    return disp_ready;
}

/**
 * \brief LP display worker task.
 *
 * Performs software init, tracks RPMsg configuration readiness, and updates
 * display patterns periodically while active.
 *
 * \param[in] pvParameters Unused task parameter.
 */
void vTask_Disp(void *pvParameters)
{
    vTaskDelay(pdMS_TO_TICKS(LP_DISP_SW_INIT_DELAY_MS));

    if (lp_disp_lcdc_sw_init() == MV_LCDC_OK) {
        disp_init_ok = true;
    } else {
        disp_init_ok = false;
        LOG_ERROR(LOG_MOD_LCDC, "[lp_disp] mem alloc issue! \r\n");
    }
    rpmsg_dispcfg_ok = false;
    display_active = false;
    lp_disp_refresh_ready_state();

    while(1) {
        /* Keep clock state running at 1 Hz even while Linux owns display. */
        lp_disp_frame_clock_tick();

        if (!rpmsg_dispcfg_ok && lp_disp_rpmsg_dispcfg_check()) {
            rpmsg_dispcfg_ok = true;
            lp_disp_refresh_ready_state();
        }
        // Update recurring LP display pattern.
        if (disp_ready && display_active) {
            lp_disp_lcdc_update_pattern(LP_DISP_PATTERN_CLOCK);
        }
        vTaskDelay(pdMS_TO_TICKS(LP_DISP_PATTERN_UPDATE_PERIOD_MS));
    }
}

/**
 * \brief Create and start LP display worker task.
 *
 * Initializes resume-sync semaphore and launches the static LP display task.
 */
void __attribute__((used)) lp_disp_task(void)
{
    TaskHandle_t handle;

    /* Create the resume-sync semaphore before the task runs so that
     * lp_disp_resume_sync_from_isr() is safe to call at any point. */
    s_disp_resume_sync_sem = xSemaphoreCreateBinaryStatic(&s_disp_resume_sync_sem_buf);

    //LOG_INFO(LOG_MOD_LCDC, "[lp_disp_task] creating disp task (stack=%d)\r\n", LP_DISP_STACK_DEPTH);
    handle = xTaskCreateStatic(
                    vTask_Disp,
                    "disp",
                    LP_DISP_STACK_DEPTH,
                    NULL,
                    LP_DISP_TASK_PRIORITY,
                    xStackSysDisp,
                    &xTaskBufferSysDisp
                  );

    if (handle == NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "[lp_disp_task] ERROR: failed to create disp task!\r\n");
    }
}

DECLARE_DOMAIN_PM(lp_disp, PM_MODULE_ID_LP_DISP, "lp_disp", DEV_PM_DOMAIN_ASOC, lp_disp_pm_suspend, lp_disp_pm_resume);
DECLARE_RT_MODULE(disp, MV_SM_ID_DISP, NULL, lp_disp_task, NULL, NULL);
