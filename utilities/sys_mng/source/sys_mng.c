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
 * @file    sys_mng.c
 *
 * @brief    System manager framework implementation
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "sm_rt_module.h"
#include "sys_mng.h"
#if CONFIG_APP_SYSTEM_MANAGER_ENABLED
#include "process_bootsource.h"
#endif /* CONFIG_APP_SYSTEM_MANAGER_ENABLED */
#include "logger.h"
#include "stdbool.h"
#include "sm_ipc.h"
#include "pm_core.h"
#include "pm_domain.h"
#include "queue.h"
#include "semphr.h"
#include "secure_definition.h"
#include "seclib/seclib.h"

/*****************************************************************************
*                             Variable definitions
******************************************************************************/

StackType_t  xStackSysMng[SYS_MNG_STACK_DEPTH];
StaticTask_t xTaskBufferSysMng;

#define SYS_MNG_IPC_CMD_QUEUE_LEN 8
/* Bounded retries for CA55/ACPU release during resume before rolling back. */
#define SYS_MNG_CA55_RELEASE_MAX_RETRIES 3U
static QueueHandle_t s_sys_mng_ipc_cmd_queue = NULL;
static SemaphoreHandle_t s_sys_mng_resume_mutex = NULL;
static StaticQueue_t s_sys_mng_ipc_cmd_queue_struct;
static uint32_t s_sys_mng_ipc_cmd_queue_storage[SYS_MNG_IPC_CMD_QUEUE_LEN];
static TaskHandle_t s_sys_mng_task_handle = NULL;
static int32_t g_resume_trigger_time = 0;

static bool sys_mng_resume_lock(void)
{
    if (s_sys_mng_resume_mutex == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_mng: resume mutex not initialized\n");
        return false;
    }

    if (xSemaphoreTake(s_sys_mng_resume_mutex, portMAX_DELAY) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_mng: failed to acquire resume mutex\n");
        return false;
    }

    return true;
}

static void sys_mng_resume_unlock(void)
{
    if (s_sys_mng_resume_mutex != NULL) {
        (void)xSemaphoreGive(s_sys_mng_resume_mutex);
    }
}

/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief Validate a system management command value.
 *
 * \param value Command value to check.
 *
 * \return true if the value is a supported SM command, false otherwise.
 */
static bool is_valid_sm_command(uint32_t value)
{
    return (value == SM_SYSTEM_RESET ||
            value == SM_SYSTEM_OFF ||
            value == SM_SYSTEM_SUSPEND_POWEROFF ||
            value == SM_SYSTEM_SUSPEND_WFI ||
            value == SM_SYSTEM_WARMUP);
}

/**
 * \brief Process a received system management IPC command.
 *
 * Validates the command, dispatches the requested power action and, where
 * applicable, drives the matching resume sequence after verifying the stored
 * PM state.
 *
 * \param cmd_value Raw system management command value.
 *
 * \return IPC_OK on success, IPC_ERROR_PARAMETER for invalid commands or
 *         PM-state mismatches (cast to int32_t).
 */
int32_t sys_mng_process_ipc_command(uint32_t cmd_value)
{
    ipc_status_en rc = IPC_OK;

    if (!is_valid_sm_command(cmd_value)) {
        LOG_INFO(LOG_MOD_SYSTEM,
                 "[IPC_MNG] Invalid command 0x%08X ignored\n", cmd_value);
        return (int32_t)IPC_ERROR_PARAMETER;
    }

    switch (cmd_value) {
        case SM_SYSTEM_RESET:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Action: System Reset Requested\n");
            break;
        case SM_SYSTEM_OFF:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Action: System Power Off Requested\n");
            pm_core_suspend(PM_SLEEP_STATE_OFF);
            if (pm_domain_get_sleep_mode() != 0) {
                if (pm_core_get_state() != PM_SLEEP_STATE_OFF) {
                    LOG_ERROR(LOG_MOD_SYSTEM,
                              "[IPC_MNG] Power Off flow: stored PM state %d does not match "
                              "expected OFF; skipping resume\n",
                              (int)pm_core_get_state());
                    rc = IPC_ERROR_PARAMETER;
                    break;
                }
                sys_mng_resume_from_standby();
            }
            break;
        case SM_SYSTEM_SUSPEND_POWEROFF:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Action: System Suspend Poweroff Requested\n");
            pm_core_suspend(PM_SLEEP_STATE_SUSPEND);
            if (pm_domain_get_sleep_mode() != 0) {
                if (pm_core_get_state() != PM_SLEEP_STATE_SUSPEND) {
                    LOG_ERROR(LOG_MOD_SYSTEM,
                              "[IPC_MNG] Suspend flow: stored PM state %d does not match "
                              "expected SUSPEND; skipping resume\n",
                              (int)pm_core_get_state());
                    rc = IPC_ERROR_PARAMETER;
                    break;
                }
                sys_mng_resume_from_suspend();
            }
            break;
        case SM_SYSTEM_SUSPEND_WFI:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Action: System Suspend WFI (SL1620 mode)\n");
            break;
        case SM_SYSTEM_WARMUP:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Action: System Warmup Requested\n");
            break;
        default:
            LOG_INFO(LOG_MOD_SYSTEM, "[IPC_MNG] Warning: Unknown command received\n");
            break;
    }

    return (int32_t)rc;
}

/**
 * \brief Enqueue a system management command from ISR context.
 *
 * Validates the command and forwards it to the sys_mng task queue for
 * processing in vTask_SysMng().
 *
 * \param cmd_value                 Command value to enqueue.
 * \param pxHigherPriorityTaskWoken Set to pdTRUE if a higher priority task was
 *                                  woken by the queue send.
 *
 * \return pdTRUE if the command was queued, pdFALSE otherwise.
 */
BaseType_t sys_mng_enqueue_req(uint32_t cmd_value,
                               BaseType_t *pxHigherPriorityTaskWoken)
{
    if (!is_valid_sm_command(cmd_value)) {
        return pdFALSE;
    }

    if (s_sys_mng_ipc_cmd_queue == NULL) {
        return pdFALSE;
    }

    return xQueueSendFromISR(s_sys_mng_ipc_cmd_queue,
                             &cmd_value,
                             pxHigherPriorityTaskWoken);
}

/**
 * \brief Record the RTOS tick at which a wakeup/resume was triggered.
 *
 * The stored timestamp is later used to compute the resume elapsed time.
 */
void sys_mng_record_wakeup_time(void)
{
    g_resume_trigger_time = xTaskGetTickCount();
}

/**
 * \brief Get the time elapsed since the last recorded wakeup trigger.
 *
 * \return Elapsed resume time in milliseconds.
 */
int32_t sys_mng_get_resume_elapsed_ms()
{
    TickType_t elapsed_ticks = xTaskGetTickCount() - g_resume_trigger_time;
    return (int32_t)(elapsed_ticks * portTICK_PERIOD_MS);
}

/**
 * \brief Shared resume helper: restore SM IPC after a PM resume.
 *        Uses the dedicated, idempotent IPC reinitialization API so both
 *        resume paths reinitialize IPC identically and safely.
 *
 * \return true on success, false if IPC could not be restored.
 */
static bool sys_mng_restore_ipc(void)
{
    ipc_status_en ipc_status = SmIpcReinit();
    if (ipc_status != IPC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "sys_mng: IPC restore failed (%d)\n", ipc_status);
        return false;
    }
    return true;
}

/**
 * \brief Performs warm bootup sequence (NormalStandby / LowPowerStandby → Active).
 *        Uses pm_core_resume() with the state that was active before standby.
 */
void sys_mng_resume_from_standby(void)
{
    LOG_DEBUG(LOG_MOD_SYSTEM, "warm bootup entry...\n");

    if (!sys_mng_resume_lock()) {
        return;
    }

    /* Resume from whichever standby state we were in */
    pm_sleep_state_t prev = pm_core_get_state();
    if (prev == PM_SLEEP_STATE_IDLE) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "warm_bootup: already active, skipping duplicate resume\n");
        goto out;
    }

    if (prev != PM_SLEEP_STATE_STANDBY && prev != PM_SLEEP_STATE_OFF) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "warm_bootup: unexpected previous state %d, expected STANDBY or OFF\n",
                  (int)prev);
        goto out;
    }

    if (pm_core_resume(prev) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "warm_bootup: pm_core_resume(%d) failed\n", (int)prev);
        goto out;
    }

    if (!sys_mng_restore_ipc()) {
        LOG_ERROR(LOG_MOD_SYSTEM, "warm_bootup: IPC restore failed\n");
        goto out;
    }
    if (handle_cold_boot() != SM_STATUS_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "warm_bootup: handle_cold_boot failed\n");
        goto out;
    }

out:
    sys_mng_resume_unlock();
}

/**
 * \brief Resumes the system from Linux suspend (S2RAM).
 *        Delegates full sequencing to pm_core_resume(SOC_PM_SUSPEND).
 */
void sys_mng_resume_from_suspend(void)
{
    LOG_DEBUG(LOG_MOD_SYSTEM, "resume from suspend entry...\n");
    int32_t rc;

    if (!sys_mng_resume_lock()) {
        return;
    }

    pm_sleep_state_t prev = pm_core_get_state();
    if (prev == PM_SLEEP_STATE_IDLE) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "resume_from_suspend: already active, skipping duplicate resume\n");
        goto out;
    }

    if (pm_core_resume(prev) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "resume_from_suspend: pm_core_resume failed\n");
        goto out;
    }

    /* CA55 release can intermittently fail; retry a bounded number of times. */
    rc = -1;
    for (uint32_t attempt = 0; attempt < SYS_MNG_CA55_RELEASE_MAX_RETRIES; attempt++) {
        rc = sec_lib_hold_release_acpu();
        if (rc == 0) {
            break;
        }
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "resume_from_suspend: CA55 release attempt %u/%u failed (%d)\n",
                    (unsigned)(attempt + 1U),
                    (unsigned)SYS_MNG_CA55_RELEASE_MAX_RETRIES, rc);
    }

    if (rc != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "resume_from_suspend: CA55 release failed after %u attempts (%d); "
                  "restoring prior low-power state\n",
                  (unsigned)SYS_MNG_CA55_RELEASE_MAX_RETRIES, rc);
        /* Undo the partial resume so the system returns to a coherent state. */
        if (pm_core_suspend(prev) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "resume_from_suspend: rollback pm_core_suspend(%d) failed\n",
                      (int)prev);
        }
        goto out;
    }

    if (!sys_mng_restore_ipc()) {
        LOG_ERROR(LOG_MOD_SYSTEM, "resume_from_suspend: IPC restore failed\n");
        goto out;
    }
    LOG_INFO(LOG_MOD_SYSTEM, "Resume Time %dms\n", sys_mng_get_resume_elapsed_ms());

out:
    sys_mng_resume_unlock();
}

/**
 * \brief System manager task function.
 * \param pvParameters Task parameters (unused).
 */
void vTask_SysMng(void *pvParameters)
{
    uint32_t cmd_value;

    (void)pvParameters;

    s_sys_mng_task_handle = xTaskGetCurrentTaskHandle();

    asoc_chip_ctrl_store();
    if (handle_cold_boot()) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to handle cold boot...\n");
        while (1);
    }

    while(1) {
        if (xQueueReceive(s_sys_mng_ipc_cmd_queue, &cmd_value, portMAX_DELAY) == pdTRUE) {
            ipc_status_en rc = (ipc_status_en)sys_mng_process_ipc_command(cmd_value);
            if (rc != IPC_OK) {
                LOG_INFO(LOG_MOD_SYSTEM, "[sys_mng] ERROR: process command failed: %d\n", rc);
            }
        } else {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
}

/**
 * @brief    create system manager task
 *
 * Also registers sys_mng-specific callbacks into the standalone power
 * layer modules so they can operate correctly when the full sys_mng
 * framework is in use.
 */
void __attribute__((used)) sys_mng_task(void)
{
    TaskHandle_t handle;

    if (s_sys_mng_ipc_cmd_queue == NULL) {
        s_sys_mng_ipc_cmd_queue = xQueueCreateStatic(
                                    SYS_MNG_IPC_CMD_QUEUE_LEN,
                                    sizeof(uint32_t),
                                    (uint8_t *)s_sys_mng_ipc_cmd_queue_storage,
                                    &s_sys_mng_ipc_cmd_queue_struct);
    }

    if (s_sys_mng_resume_mutex == NULL) {
        s_sys_mng_resume_mutex = xSemaphoreCreateMutex();
        if (s_sys_mng_resume_mutex == NULL) {
            LOG_ERROR(LOG_MOD_SYSTEM, "sys_mng_task: failed to create resume mutex\n");
            return;
        }
    }

    if (pm_core_init() != PM_STATUS_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_mng_task: pm_core_init failed\n");
        return;
    }

#ifdef CONFIG_MODULE_LP_DISP_ENABLED
    pm_core_set_asoc_powered_on(true);
#endif /* CONFIG_MODULE_LP_DISP_ENABLED */

    handle = xTaskCreateStatic(
                    vTask_SysMng,
                    "SysMng",
                    SYS_MNG_STACK_DEPTH,     /* Stack depth (in words) */
                    NULL,                          /* Task parameter */
                    SYS_MNG_TASK_PRIORITY,      /* Task priority */
                    xStackSysMng,                   /* Stack buffer */
                    &xTaskBufferSysMng              /* Task control block (TCB) */
                  );

    if (handle == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_mng_task: failed to create SysMng task\n");
        return;
    }
}

DECLARE_RT_MODULE(sys_mng, MV_SM_ID_SYS, NULL, sys_mng_task, NULL, NULL);
