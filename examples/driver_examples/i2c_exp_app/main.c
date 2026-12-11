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

#include <stdio.h>
#include <assert.h>
#include "FreeRTOS.h"
#include "task.h"
#include "board.h"
#include "logger.h"
#include "syna_system_init.h"
#include "syna_version.h"
#include "i2c_exp_app.h"
#include "hw_init.h"
#include "fw_tasks.h"

/*******************************************************************************
*                          Macro definitions
*******************************************************************************/

#if REMOVE_SEMIHOSTING_USAGE
    __asm(".global __use_no_semihosting\n\t");
#endif

#define DEFAULT_STACK_DEPTH         (8 * configMINIMAL_STACK_SIZE)  /**< Default stack depth for sample task */
#define I2C_EXP_TASK_PRIORITY       (tskIDLE_PRIORITY + 1)          /**< Task priority */

static StaticTask_t xTaskBufferExpander;
static StackType_t xStackExpander[DEFAULT_STACK_DEPTH];
/*******************************************************************************
*                          Function definitions
*******************************************************************************/

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif

/**
 * \brief Main function - entry point for I2C Expander GPIO toggle application
 *
 * Initializes the system and services, starts the I2C expander GPIO toggle task,
 * and starts the FreeRTOS scheduler.
 *
 * \return Should never return (scheduler runs indefinitely)
 */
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

    xTaskCreateStatic(
        i2c_exp_toggle_task,           /* Task function */
        "I2C_EXP_TOGGLE",              /* Task name */
        DEFAULT_STACK_DEPTH,           /* Stack depth */
        NULL,                          /* Task parameters */
        I2C_EXP_TASK_PRIORITY,         /* Task priority */
        xStackExpander,                /* Stack buffer */
        &xTaskBufferExpander           /* Task control block */
    );

    /* Start the FreeRTOS scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    assert(0);
}
