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
 * @file	fw_tasks.c
 *
 * @brief	Firmware examples and practical tasks
 */


//****************************** Include files *********************************

#include <assert.h>
#include "fw_tasks.h"
//  #include "apps_config.h"
#if CONFIG_MODULE_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_MODULE_LOGGER_ENABLED
#if CONFIG_MODULE_HOST_API_ENABLED
#include "host_api.h"
#endif //CONFIG_MODULE_HOST_API_ENABLED
#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "watchdog.h"
#endif //CONFIG_MODULE_WATCHDOG_ENABLED
#if CONFIG_MODULE_UC_MANAGER_ENABLED && CONFIG_MODULE_HOST_API_ENABLED
#include "service_uc_manager.h"
#endif //CONFIG_MODULE_UC_MANAGER_ENABLED && CONFIG_MODULE_HOST_API_ENABLED
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif //CONFIG_MODULE_PWR_MNG_ENABLED
#if CONFIG_MODULE_IPC_ENABLED
#include "ipc.h"
#endif //CONFIG_MODULE_IPC_ENABLED


//*************************** 		 Macros		   *****************************

#define G3_G0_SWITCH_TIMEOUT							(7 * 1000)	// 7 seconds
#define G3_G0_SWITCH_TIMER_INSTANCE						2			// Timer 2

#define ENABLE_TASK_DEMO2 								1  // 1 to create the task, 0 to skip creation

//*************************** Variable Definitions *****************************

StackType_t  xStackIdle[IDLE_STACK_DEPTH];

#if CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED
StackType_t  xStackDemo1[SAMPLE_APP_STACK_DEPTH];
StackType_t  xStackDemo2[SAMPLE_APP_STACK_DEPTH];
#endif

#if CONFIG_MODULE_LOGGER_ENABLED
StackType_t  xStackLogger[LOGGER_STACK_DEPTH];
StaticTask_t xTaskBufferLogger;
#endif

#if CONFIG_LOG_ROUTING_ENABLED
StackType_t  xStackReceiver[LOGGER_STACK_DEPTH];
StackType_t  xStacklogroute[SAMPLE_APP_STACK_DEPTH];
StaticTask_t xTaskBufferReceiver;
StaticTask_t xTaskBufferlogroute;
#endif

#if CONFIG_MODULE_HOST_API_ENABLED
StackType_t  xStackHostAPI[HOST_API_STACK_DEPTH];
StaticTask_t xTaskBufferHostAPI;
TaskHandle_t host_api_handle;
#endif

#if CONFIG_MODULE_UC_MANAGER_ENABLED
StackType_t  xStackServiceUCManager[UC_MANAGER_STACK_DEPTH];
StaticTask_t xTaskBufferServiceUCManager;
TaskHandle_t service_uc_manager_handle;
#endif

#if CONFIG_MODULE_IPC_ENABLED
StackType_t  xStackIpcRegular[IPC_TASK_STACK_DEPTH];
StackType_t  xStackIpcUrgent[IPC_TASK_STACK_DEPTH];
StaticTask_t xTaskBufferIpcRegular;
StaticTask_t xTaskBufferIpcUrgent;
#endif

#if CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED
StaticTask_t xTaskBufferDemo1;
StaticTask_t xTaskBufferDemo2;
#endif

StaticTask_t xTaskBufferIdle;

//**************************** Function definitions ****************************

void vTaskFirmwareIdle(void *pvParameters);



//******************************** All tasks ***********************************

#if CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED

/**
 * @brief	Demo task1
 */
void vTaskDemo1(void *pvParameters)
{
    vTaskDelay(100);							// Delay to ensure idle task completes configuring all tasks
    while(1)
    {
        LOG_INFO(LOG_MOD_SYSTEM, "Task %s\n", __FUNCTION__);
        vTaskDelay(IDLE_TASK_DEMO1_DELAY_MS);
    }
}

/**
 * @brief	Demo task2
 */
void vTaskDemo2(void *pvParameters)
{
    vTaskDelay(1000);							// Delay to ensure idle task completes configuring all tasks
    while(1)
    {
        LOG_INFO(LOG_MOD_SYSTEM, "Task %s\n", __FUNCTION__);
        vTaskDelay(IDLE_TASK_DEMO2_DELAY_MS);
    }
}

/**
 * @brief	create demo tasks with default values
 */
static TaskHandle_t task_create_sample_params(TaskFunction_t pxTaskCode, const char *taskName, StackType_t *xStack, StaticTask_t *xTaskBuffer)
{
    // Create the task using xTaskCreateStatic()
    TaskHandle_t xTaskHandle;
    xTaskHandle = xTaskCreateStatic(
                    pxTaskCode,        		// Task function
                    taskName,           	// Task name (for debugging)
                    SAMPLE_APP_STACK_DEPTH,    	// Stack depth (in words)
                    NULL,                 	// Task parameter
                    SAMPLE_APP_TASK_PRIORITY,  	// Task priority
                    xStack,               	// Stack buffer
                    xTaskBuffer          	// Task control block (TCB)
                );

    return xTaskHandle;
}


/**
 * @brief	create application tasks demo
 */
static void demo_task_create(void)
{
    TaskHandle_t handle;
#if (ENABLE_TASK_DEMO2)
    handle = task_create_sample_params(vTaskDemo2, "task2", xStackDemo2, &xTaskBufferDemo2);
    assert(handle != NULL);
#endif
    handle = task_create_sample_params(vTaskDemo1, "task1", xStackDemo1, &xTaskBufferDemo1);
    assert(handle != NULL);
}

#endif //CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED

#if CONFIG_LOG_ROUTING_ENABLED
/**
 * @brief	Log router task
 */

void log_router_task(void *pvParameters)
{
	vTaskDelay(1000);							// Delay to ensure idle task completes configuring all tasks
	while(1)
	{
		handle_received_log(CONFIG_LOG_RECEIVER_UART_ID);
	}
}

/**
 * @brief	create log routing task
 */
static void log_route_task_create(void)
{
	TaskHandle_t handle;

	handle = task_create_sample_params(log_router_task, "log routing task", xStacklogroute, &xTaskBufferlogroute);
	assert(handle != NULL);
}
#endif

/**
 * @brief	create the task that reads the logger buffer and print it into configured interface.
 * 			must stay at low priority in order to prevent impact on SW run time
 */
static void logger_task_create(void)
{
#if CONFIG_MODULE_LOGGER_ENABLED
    logger_handle = xTaskCreateStatic(	vTaskLogger,        	// Task function
                                        "Logger",           	// Task name (for debugging)
                                        LOGGER_STACK_DEPTH,    	// Stack depth (in words)
                                        NULL,                 	// Task parameter
                                        LOGGER_TASK_PRIORITY,  	// Task priority
                                        xStackLogger,           // Stack buffer
                                        &xTaskBufferLogger      // Task control block (TCB)
                                        );
    assert(logger_handle != NULL);
    logger_register_handler(logger_handle);
#endif
#if CONFIG_LOG_ROUTING_ENABLED
	receiver_handle = xTaskCreateStatic(	vTaskReceiver,        	// Task function
												"Log_Receiver",         // Task name (for debugging)
												LOGGER_STACK_DEPTH,    	// Stack depth (in words)
												NULL,                 	// Task parameter
												LOGGER_TASK_PRIORITY,  	// Task priority
												xStackReceiver,           // Stack buffer
												&xTaskBufferReceiver      // Task control block (TCB)
												);
	assert(receiver_handle != NULL);
	receiver_register_handler(receiver_handle);
#endif
}

/**
 * @brief	create the host API task
 */
static void host_api_task_create(void)
{
#if CONFIG_MODULE_HOST_API_ENABLED
    host_api_handle = xTaskCreateStatic(vTaskHostAPI,        	// Task function
                                        "Host API Router",      // Task name (for debugging)
                                        HOST_API_STACK_DEPTH,   // Stack depth (in words)
                                        NULL,                 	// Task parameter
                                        HOST_API_TASK_PRIORITY, // Task priority
                                        xStackHostAPI,          // Stack buffer
                                        &xTaskBufferHostAPI     // Task control block (TCB)
                                        );

    assert(host_api_handle != NULL);
#endif
}

/**
 * @brief	create the use case manager service task.
 */
static void service_uc_manager_task_create(void)
{
#if CONFIG_MODULE_UC_MANAGER_ENABLED && CONFIG_MODULE_HOST_API_ENABLED
    service_uc_manager_handle = xTaskCreateStatic(	service_uc_manager_task,		// Task function
                                                    "Service Usecase Manager",		// Task name (for debugging)
                                                    UC_MANAGER_STACK_DEPTH,   		// Stack depth (in words)
                                                    NULL,                 			// Task parameter
                                                    UC_MANAGER_TASK_PRIORITY,		// Task priority
                                                    xStackServiceUCManager,			// Stack buffer
                                                    &xTaskBufferServiceUCManager	// Task control block (TCB)
                                                    );
#endif
}

/**
 * @brief	create the ipc tasks - regular and urgent.
 */
static void ipc_tasks_create(void)
{
#if CONFIG_MODULE_IPC_ENABLED
    ipc_regular_mb_handler = xTaskCreateStatic(	ipc_regular_mb_task,				// Task function
                                                    "ipc router task - regular",	// Task name (for debugging)
                                                    IPC_TASK_STACK_DEPTH,   	// Stack depth (in words)
                                                    NULL,                 			// Task parameter
                                                    IPC_REGULAR_TASK_PRIORITY,		// Task priority
                                                    xStackIpcRegular,				// Stack buffer
                                                    &xTaskBufferIpcRegular			// Task control block (TCB)
                                                    );
    ipc_urgent_mb_handler = xTaskCreateStatic(	ipc_urgent_mb_task,				// Task function
                                                    "ipc router task - urgent",		// Task name (for debugging)
                                                    IPC_TASK_STACK_DEPTH,   	// Stack depth (in words)
                                                    NULL,                 			// Task parameter
                                                    IPC_URGENT_TASK_PRIORITY,		// Task priority
                                                    xStackIpcUrgent,				// Stack buffer
                                                    &xTaskBufferIpcUrgent			// Task control block (TCB)
                                                    );
#endif
}

/**
 * @brief	called form app_main.c - sr100_main function
 *			creates the idle task.
*/
void fw_idle_task_create(void)
{
TaskHandle_t handle;
handle = xTaskCreateStatic(vTaskFirmwareIdle, "FW_IDLE", IDLE_STACK_DEPTH, NULL, FW_IDLE_TASK_PRIORITY , xStackIdle, &xTaskBufferIdle);
assert(handle != NULL);
}

/**
 * @brief 	This is an entry point for creating sample applications
 * 			Current logic is to run:
 * 				inference basic sample application (if enableD)
 * 				else run the multiple mode inference sample application (if enabled)
 * 				else run the demo tasks
 */
static void sr100_sample_app(void)
{
    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");
    LOG_INFO(LOG_MOD_SYSTEM, "            Hello  ASTRA                  \n");
    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");
    LOG_INFO(LOG_MOD_SYSTEM, "System initialization done\n");

#if CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED
    demo_task_create();
    LOG_INFO(LOG_MOD_SYSTEM, "Demo sample app configured\n");
#endif //CONFIG_APP_DEFAULT_SAMPLE_APP_SAMPLE_TASK_ENABLED
#if CONFIG_LOG_ROUTING_ENABLED
	log_route_task_create();
#endif
}

/**
 * @brief	create all firmware tasks
 */
static void fw_tasks_create(void)
{
    /// Create here all the mandatory FW tasks
    logger_task_create();
    ipc_tasks_create();
    
}

/**
 * @brief	create all application tasks
 */
static void app_tasks_create(void)
{
host_api_task_create();

#if CONFIG_MODULE_FW_UPDATE_ENABLED
service_fw_update_task_create();
#endif

service_uc_manager_task_create();

/// Run the sample application entry point function
/// This call can be replaced with a custom user application
#ifndef ASRP_STANDALONE
sr100_sample_app();
#endif
}

//***************************** Firmware Idle Task *****************************

/**
 * @brief	Idle task - in current implementation it initialize other tasks and finish.
 * 		 	To make sure is finish creating all tasks - make sure the idle task gets the proper CPU time.
 * 			All tasks must be created via the idle task. idle functionality can be append to the end of the task under the commented while(1) loop.
 *
 * @param	pvParameters
 */
void vTaskFirmwareIdle(void *pvParameters)
{
    fw_tasks_create();
    app_tasks_create();

    while (1)
    {
        vTaskDelay(IDLE_TASK_WATCHDOG_DELAY_MS);

#if (CONFIG_MODULE_PWR_MNG_ENABLED && CONFIG_MODULE_GEAR_SWITCH_ENABLED && !CONFIG_UC_FACE_DETECTION_ENABLED && !CONFIG_UC_PERSON_DETECTION_ENABLED)
//		pwr_mng_g3_g0_wake_by_timer(G3_G0_SWITCH_TIMER_INSTANCE, G3_G0_SWITCH_TIMEOUT);
//		pwr_mng_g3_g0_wake_by_i2c();

        // 1 Start sensor
        if (lp_sense_start_sensor() != ARM_DRIVER_OK)
            return; // LP_SENSE_FAIL;

        pwr_mng_g3_g0_g1_wake_by_cdm();
#endif

#if CONFIG_MODULE_WATCHDOG_ENABLED
        watchdog_refresh();
#endif
    }
}
