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
 * \file	bt_sample_app.c
 *
 * \brief	Bluetooth sample application
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "bt_sample_app.h"
#include "bt_logger.h"
#include "FreeRTOS.h"
#include "task.h"
#include "pinmux.h"

/*******************************************************************************
*                   Integer and enum variables
*******************************************************************************/
#define DEFAULT_TASK_STACK_DEPTH				300

#define SHELL_TASK_PRIORITY						(tskIDLE_PRIORITY + 9)
#define SHELL_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH * 4)

StackType_t  xStackShell[SHELL_STACK_DEPTH];
StaticTask_t xTaskBufferShell;
TaskHandle_t shell_handle;

/*******************************************************************************
*                               Bluetooth Sample App
*******************************************************************************/

void bt_sample_app(void)
{
    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");
    LOG_INFO(LOG_MOD_SYSTEM, "        Synaptics Bluetooth RTOS         \n");
    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");

    shell_handle = xTaskCreateStatic(	vTaskShell,             // Task function
        "Shell",                // Task name (for debugging)
        SHELL_STACK_DEPTH,      // Stack depth (in words)
        NULL,                   // Task parameter
        SHELL_TASK_PRIORITY,    // Task priority
        xStackShell,            // Stack buffer
        &xTaskBufferShell       // Task control block (TCB)
        );

}