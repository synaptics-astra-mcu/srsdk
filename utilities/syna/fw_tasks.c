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
#include <stdbool.h>
#include "fw_tasks.h"

#if CONFIG_INFRA_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_INFRA_LOGGER_ENABLED
#if CONFIG_SERVICE_HOST_API_ENABLED
#include "host_api.h"
#endif //CONFIG_SERVICE_HOST_API_ENABLED
#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "watchdog.h"
#endif //CONFIG_MODULE_WATCHDOG_ENABLED
#if CONFIG_SERVICE_UC_MANAGER_ENABLED && CONFIG_SERVICE_HOST_API_ENABLED
#include "service_uc_manager.h"
#endif //CONFIG_SERVICE_UC_MANAGER_ENABLED && CONFIG_SERVICE_HOST_API_ENABLED
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif //CONFIG_MODULE_PWR_MNG_ENABLED
#if CONFIG_MODULE_IPC_ENABLED
#include "ipc.h"
#endif //CONFIG_MODULE_IPC_ENABLED
#if CONFIG_SERVICE_USB_BOOT_ENABLED
#include "service_usb_verify.h"
#endif /* CONFIG_SERVICE_USB_BOOT_ENABLED */

//*************************** 		 Macros		   *****************************

#define G3_G0_SWITCH_TIMEOUT							(7 * 1000)	// 7 seconds
#define G3_G0_SWITCH_TIMER_INSTANCE						2			// Timer 2

#define ENABLE_TASK_DEMO2 								1  // 1 to create the task, 0 to skip creation

//*************************** Variable Definitions *****************************

StackType_t  xStackIdle[IDLE_STACK_DEPTH];

#if CONFIG_INFRA_LOGGER_ENABLED
StackType_t  xStackLogger[LOGGER_STACK_DEPTH];
StaticTask_t xTaskBufferLogger;
#endif

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
StackType_t  xStackReceiver[LOGGER_STACK_DEPTH];
StackType_t  xStacklogroute[SAMPLE_APP_STACK_DEPTH];
StaticTask_t xTaskBufferReceiver;
StaticTask_t xTaskBufferlogroute;
#endif

#if CONFIG_SERVICE_HOST_API_ENABLED
StackType_t  xStackHostAPI[HOST_API_STACK_DEPTH];
StaticTask_t xTaskBufferHostAPI;
TaskHandle_t host_api_handle;
#endif

#if CONFIG_SERVICE_UC_MANAGER_ENABLED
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

StaticTask_t xTaskBufferIdle;

#if CONFIG_INFRA_LOGGER_ENABLED
static bool syna_logger_initialized;
#endif

#if CONFIG_MODULE_WATCHDOG_ENABLED
StackType_t  xStackWatchdog[DEFAULT_TASK_STACK_DEPTH];
StaticTask_t xTaskBufferWatchdog;
#endif

//**************************** Function definitions ****************************

void vTaskFirmwareIdle(void *pvParameters);
void vTaskWatchdogRefresh(void *pvParameters);

/* Apps can override this hook to register UC-manager services during common service setup. */
__attribute__((weak)) void app_register_services(void)
{
}

#if CONFIG_INFRA_LOGGER_ENABLED
void syna_logger_init(void)
{
    int rc;

    rc = logger_init(CONFIG_LOGGER_DEFAULT_INTERFACE,
                     LOGGER_BUFFER_DEFAULT_SIZE,
                     LOGGER_ENABLE_ALL_MODULES,
                     CONFIG_LOG_LVL_LOWEST_AVAILABLE,
                     LOGGER_MODE_ASCII);
    assert(rc == LOGGER_RC_OK);

    syna_logger_initialized = true;
}
#else
void syna_logger_init(void)
{
}
#endif



//******************************** All tasks ***********************************

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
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
#if CONFIG_INFRA_LOGGER_ENABLED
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
#if CONFIG_INFRA_LOG_ROUTING_ENABLED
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
#if CONFIG_SERVICE_HOST_API_ENABLED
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
#if CONFIG_SERVICE_UC_MANAGER_ENABLED && CONFIG_SERVICE_HOST_API_ENABLED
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
 * @brief	create all firmware tasks
 */
static void fw_tasks_create(void)
{
    /* Create here all the mandatory FW tasks */
    logger_task_create();
    ipc_tasks_create();

}

/**
 * @brief	create all application tasks
 */
static void app_tasks_create(void)
{
    host_api_task_create();

#if CONFIG_SERVICE_FW_UPDATE_ENABLED
    service_fw_update_task_create();
#endif

#if CONFIG_SERVICE_USB_BOOT_ENABLED
    service_usb_verify_task_create();
#endif /* CONFIG_SERVICE_USB_BOOT_ENABLED */

    service_uc_manager_task_create();

    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");
    LOG_INFO(LOG_MOD_SYSTEM, "            Hello  ASTRA                  \n");
    LOG_INFO(LOG_MOD_SYSTEM, "------------------------------------------\n");
    LOG_INFO(LOG_MOD_SYSTEM, "System initialization done\n");

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
	log_route_task_create();
#endif
}

//***************************** Firmware Idle Task *****************************

/**
 * @brief	Dedicated watchdog refresh task
 * @details	Runs at higher priority than application tasks to ensure watchdog
 *			is always serviced, even when app tasks are blocked (e.g., UART blocking I/O)
 * @param	pvParameters
 */
void vTaskWatchdogRefresh(void *pvParameters)
{
    (void)pvParameters;

#if CONFIG_MODULE_WATCHDOG_ENABLED
    /* Check debugger status once at task startup */
    uint32_t debugger_attached = debugger_is_attached();
#endif

    while (1)
    {
        vTaskDelay(IDLE_TASK_WATCHDOG_DELAY_MS);

#if CONFIG_MODULE_WATCHDOG_ENABLED
        /* Only refresh watchdog if debugger is not attached */
        if (!debugger_attached) {
            watchdog_refresh(0);
        }
#endif
    }
}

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

    while (1)
    {
        vTaskDelay(IDLE_TASK_WATCHDOG_DELAY_MS);

#if (CONFIG_MODULE_PWR_MNG_ENABLED && CONFIG_MODULE_GEAR_SWITCH_ENABLED)

        if (lp_sense_start_sensor() != ARM_DRIVER_OK)
            return; // LP_SENSE_FAIL;

        pwr_mng_g3_g0_g1_wake_by_cdm();
#endif
    }
}

/**
 * @brief Initializes all application-level services and tasks.
 * This function serves as an entry point to create tasks for the
 * Logger Task, IPC task, Host API, firmware update, use case manager.
 * @param
 */
void syna_service_init(void)
{
    syna_logger_init();

    TaskHandle_t handle;
    handle = xTaskCreateStatic(vTaskFirmwareIdle, "FW_IDLE", IDLE_STACK_DEPTH, NULL, FW_IDLE_TASK_PRIORITY , xStackIdle, &xTaskBufferIdle);
    assert(handle != NULL);

#if CONFIG_MODULE_WATCHDOG_ENABLED
    /* Create watchdog refresh task */

    handle = xTaskCreateStatic(     vTaskWatchdogRefresh,            /* Task function */
                                    "WDG_Refresh",                   /* Task name */
                                    DEFAULT_TASK_STACK_DEPTH,        /* Stack depth (in words) */
                                    NULL,                            /* Task parameter */
                                    WATCHDOG_REFRESH_TASK_PRIORITY,  /* Task priority */
                                    xStackWatchdog,                  /* Stack buffer */
                                    &xTaskBufferWatchdog);           /* Task control block (TCB) */
    assert(handle != NULL);
#endif

#if CONFIG_SYNA_APPLICATION_TASK_CREATE
    app_tasks_create();
#endif /* CONFIG_SYNA_APPLICATION_TASK_CREATE */

#if CONFIG_SERVICE_UC_MANAGER_ENABLED
    app_register_services();
#endif /* CONFIG_SERVICE_UC_MANAGER_ENABLED */
}
