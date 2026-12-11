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
 * \file    sample_demo_app.c
 * \brief	This file contains a sample application
 */

#include <assert.h>
#include "sample_demo_app.h"

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/

#define SAMPLE_APP_STACK_DEPTH					(DEFAULT_TASK_STACK_DEPTH * 4)
#define SAMPLE_APP_TASK_PRIORITY				(tskIDLE_PRIORITY + 1)

/*******************************************************************************
*                           Variable Declarations
*******************************************************************************/
StackType_t  StackDemo1[SAMPLE_APP_STACK_DEPTH];
StackType_t  StackDemo2[SAMPLE_APP_STACK_DEPTH];

StaticTask_t TaskBufferDemo1;
StaticTask_t TaskBufferDemo2;

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/

/**
 * @brief	Demo task1
 */
void vTaskDemo1(void *pvParameters)
{
    vTaskDelay(100);   /* Delay to ensure idle task completes configuring all tasks */
    while(1)
    {
        LOG_INFO(LOG_MOD_SYSTEM, "Task %s\n", __FUNCTION__);
        vTaskDelay(CONFIG_APP_IDLE_TASK_DEMO1_DELAY_MS);
    }
}

/**
 * @brief	Demo task2
 */
void vTaskDemo2(void *pvParameters)
{
    vTaskDelay(1000);  /* Delay to ensure idle task completes configuring all tasks */
    while(1)
    {
        LOG_INFO(LOG_MOD_SYSTEM, "Task %s\n", __FUNCTION__);
        vTaskDelay(CONFIG_APP_IDLE_TASK_DEMO2_DELAY_MS);
    }
}

/**
 * @brief	create demo tasks with default values
 */
TaskHandle_t task_create_sample_params(TaskFunction_t pxTaskCode, const char *taskName,
                                       StackType_t *xStack, StaticTask_t *xTaskBuffer)
{
    // Create the task using xTaskCreateStatic()
    TaskHandle_t xTaskHandle;
    xTaskHandle = xTaskCreateStatic(
                    pxTaskCode,                /* Task function */
                    taskName,                  /* Task name (for debugging) */
                    SAMPLE_APP_STACK_DEPTH,    /* Stack depth (in words) */
                    NULL,                      /* Task parameter */
                    SAMPLE_APP_TASK_PRIORITY,  /* Task priority */
                    xStack,                    /* Stack buffer */
                    xTaskBuffer                /* Task control block (TCB) */
                );

    return xTaskHandle;
}

/**
 * \brief   Main function for the demo sample application
 * \return  None
 */
void sample_demo_app_main(void)
{
    TaskHandle_t handle;
    handle = task_create_sample_params(vTaskDemo2, "task2", StackDemo2, &TaskBufferDemo2);
    assert(handle != NULL);
    handle = task_create_sample_params(vTaskDemo1, "task1", StackDemo1, &TaskBufferDemo1);
    assert(handle != NULL);

    vTaskDelete(NULL);
}
