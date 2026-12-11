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
#include "syna_system_init.h"
#include "syna_version.h"
#include "i2c_sample_app.h"
#include "logger.h"
#include "fw_tasks.h"
#include "hw_init.h"
#include "timer.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DEFAULT_STACK_DEPTH                 (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TARGET_TASK_PRIORITY     (tskIDLE_PRIORITY + 2)
#define UC_MANAGER_CONTROLLER_TASK_PRIORITY (tskIDLE_PRIORITY + 2)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

SemaphoreHandle_t target_ready_semaphore;
SemaphoreHandle_t i2c_controller_semaphore;
SemaphoreHandle_t i2c_target_semaphore;

static StaticTask_t xTaskBufferTarget, xTaskBufferController;
static StackType_t xStackTarget[DEFAULT_STACK_DEPTH], xStackController[DEFAULT_STACK_DEPTH];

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

    /* Initialize system */
    syna_system_init();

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

    LOG_INFO(LOG_MOD_GENERIC, "Starting I2C sample app...\n");

#if CONFIG_APP_I2C_SINGLE_BOARD_MODE
    target_ready_semaphore   = xSemaphoreCreateBinary();
    i2c_target_semaphore     = xSemaphoreCreateBinary();
    i2c_controller_semaphore = xSemaphoreCreateBinary();

    if (target_ready_semaphore == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Semaphore creation failed!");
    }

    LOG_INFO(LOG_MOD_GENERIC, "Target task started\n");
    xTaskCreateStatic(i2c_target_task, "I2C_Target", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_TARGET_TASK_PRIORITY, xStackTarget, &xTaskBufferTarget);
    LOG_INFO(LOG_MOD_GENERIC, "Controller task started\n");
    xTaskCreateStatic(i2c_controller_task, "I2C_Controller", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_CONTROLLER_TASK_PRIORITY, xStackController, &xTaskBufferController);
#elif CONFIG_APP_I2C_DOUBLE_BOARD_MODE
    i2c_target_semaphore     = xSemaphoreCreateBinary();
    i2c_controller_semaphore = xSemaphoreCreateBinary();
    #if CONFIG_APP_I2C_TARGET_MODE
        LOG_INFO(LOG_MOD_GENERIC, "Target task started\n");
        xTaskCreateStatic(i2c_target_task, "I2C_Target", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_TARGET_TASK_PRIORITY, xStackTarget, &xTaskBufferTarget);
    #elif CONFIG_APP_I2C_CONTROLLER_MODE
        LOG_INFO(LOG_MOD_GENERIC, "Controller task started\n");
        xTaskCreateStatic(i2c_controller_task, "I2C_Controller", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_CONTROLLER_TASK_PRIORITY, xStackController, &xTaskBufferController);
    #endif
#endif

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    assert(0);

}
