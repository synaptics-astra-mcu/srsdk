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

#include <stdio.h>
#include <assert.h>
#include "board.h"
#include "syna_system_init.h"
#include "secure_definition.h"
#include "dmem.h"
#include "syna_version.h"
#include "dmic_sample_app.h"
#include "logger.h"
#include "fw_tasks.h"
#include "hw_init.h"
#include "timer.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DMIC_TASK_STACK_DEPTH            (8 * configMINIMAL_STACK_SIZE)
#define DMIC_TASK_PRIORITY               (tskIDLE_PRIORITY + 1)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

/* Stack and Task Control Block for DMIC sample application */
static StackType_t dmic_sample_app_stack[DMIC_TASK_STACK_DEPTH];
static StaticTask_t dmic_sample_app_task_buffer;

#if REMOVE_SEMIHOSTING_USAGE
	__asm(".global __use_no_semihosting\n\t");
#endif

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

int main(void)
{
    dmem_init();
    /* Initialize system */
    syna_system_init();

    /* Set secure attributes */
    set_secure_attributes();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Initialize app specific drivers */
    app_driver_init();

    /* Create syna services task */
    syna_service_init();

    /* Print SDK version */
    sdk_version();

    /* Print Hash */
    syna_hash();

    (void)xTaskCreateStatic(dmic_sample_app_main,
                            "DMIC_SAMPLE_APP",
                            DMIC_TASK_STACK_DEPTH,
                            NULL,
                            DMIC_TASK_PRIORITY,
                            dmic_sample_app_stack,
                            &dmic_sample_app_task_buffer);

    vTaskStartScheduler();

    assert(0);

}
