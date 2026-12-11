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

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <assert.h>
#include "logger.h"
#include "timer.h"
#include "fw_tasks.h"
#include "dma_sample_app.h"
#include "syna_version.h"
#include "syna_system_init.h"
#if CONFIG_SECLIB_ENABLED
#include "secure_definition.h"
#else
static inline void set_secure_attributes(void) {}
#endif
#include "dmem.h"
#include "hw_init.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DEFAULT_STACK_DEPTH					(8 * configMINIMAL_STACK_SIZE)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

/* Stack and Task Control Block for DMA sample application */
StackType_t  dma_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t dma_sample_app_taskdef;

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
*                          Function Macro Definitons
*******************************************************************************/

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = DMA_OK;
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "System initialization complete without errors.\n");
    }
}
/**
 * \brief Main application entry point.
 */
int main(void)
{
    dmem_init();

    /* Initilaize System drivers*/
    syna_system_init();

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

    /* Run DMA sample application. */
    xTaskCreateStatic((void*)dma_sample_app_main,       /* Task function */
                        "Dma Sample APP",               /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,            /* Stack depth (in words) */
                        NULL,                           /* Task parameter */
                        UC_MANAGER_TASK_PRIORITY,       /* Task priority */
                        dma_sample_app_stack,           /* Stack buffer */
                        &dma_sample_app_taskdef         /* Task control block (TCB) */
                    );

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
