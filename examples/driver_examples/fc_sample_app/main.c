/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <assert.h>
#include "logger.h"
#include "hw_init.h"
#include "fc_sample_app.h"
#include "syna_version.h"
#include "syna_system_init.h"
#include "timer.h"
#include "board.h"
#include "fw_tasks.h"

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

/* Stack and Task Control Block for FC sample application */
StackType_t fc_sample_app_stack[(CONFIG_APP_FC_TASK_STACK_MINIMAL_MULTIPLIER *
                                 configMINIMAL_STACK_SIZE)];
StaticTask_t fc_sample_app_task_buffer;

#if REMOVE_SEMIHOSTING_USAGE
    __asm(".global __use_no_semihosting\n\t");
#endif

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_TIMER,
                  "FC Sample App: timer_init failed, rc=%d\n",
                  rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM,
                 "FC Sample App: driver initialization complete\n");
    }
}

/**
 * \brief Main application entry point.
 */
int main(void)
{
    /* Initilaize System drivers*/
    syna_system_init();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Initialize app specific drivers */
    app_driver_init();

    /* Create syna services task */
    syna_hash();

    /* Print SDK version */
    sdk_version();

    /* Run FC sample application. */
    xTaskCreateStatic((void*)fc_sample_app_main,       /* Task function */
                        "FC_SAMPLE_APP",               /* Task name (for debugging) */
                        (CONFIG_APP_FC_TASK_STACK_MINIMAL_MULTIPLIER *
                         configMINIMAL_STACK_SIZE),    /* Stack depth (in words) */
                        NULL,                          /* Task parameter */
                        (tskIDLE_PRIORITY +
                         CONFIG_APP_FC_TASK_PRIORITY_OFFSET), /* Task priority */
                        fc_sample_app_stack,           /* Stack buffer */
                        &fc_sample_app_task_buffer     /* Task control block (TCB) */
                    );

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
