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
 * \file	main.c
 *
 * \brief	I2C Bus Scanner Sample Application - Main entry point
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "FreeRTOS.h"
#include "task.h"
#include "board.h"
#include "logger.h"
#include "syna_system_init.h"
#include "syna_version.h"
#include "fw_tasks.h"
#include "i2c_scan_sample_app.h"
#include "hw_init.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DEFAULT_STACK_DEPTH                 (8 * configMINIMAL_STACK_SIZE)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

/* Stack and Task Control Block for I2C scan sample application */
StackType_t  i2c_scan_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t i2c_scan_sample_app_taskdef;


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


int main(void)
{

    /* Initialize system */
    syna_system_init();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Print Hash */
    syna_hash();

    /* Create I2C scan task */
    xTaskCreateStatic(i2c_scan_sample_task,
                      "I2C_SCAN_TASK",
                      DEFAULT_STACK_DEPTH,
                      NULL,
                      UC_MANAGER_TASK_PRIORITY,
                      i2c_scan_sample_app_stack,
                      &i2c_scan_sample_app_taskdef);

    vTaskStartScheduler();

    assert(0);

}
