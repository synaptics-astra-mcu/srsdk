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

//****************************** Include files *********************************

#include <stdio.h>
#include "syna_system_init.h"
#include "FreeRTOS.h"
#include "task.h"
#include "xspi_sample_app.h"
#include <assert.h>
#include "logger.h"
#include "board.h"
#include "timer.h"
#ifdef CONFIG_SERVICE_SYNA_ENABLED
#include "fw_tasks.h"
#endif
#include "syna_version.h"
#include "syna_system_init.h"
#if CONFIG_SECLIB_ENABLED
#include "secure_definition.h"
#else
static inline void set_secure_attributes(void) {}
#endif
#include "dmem.h"
#include "usb.h"
#include "hw_init.h"

/*******************************************************************************
*                          Include files
*******************************************************************************/



#define DEFAULT_STACK_DEPTH             2048
#define XSPI_SAMPLE_TASK_PRIORITY       1

/*******************************************************************************
*                          Variable definitions
*******************************************************************************/

static StaticTask_t xTaskBufferExpander;
static StackType_t xStackExpander[DEFAULT_STACK_DEPTH];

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

#if !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS

#if CFG_TUSB_DEBUG
#define USB_DEV_STACK_SIZE                  USB_DEFAULT_DEVICE_STACK_SIZE_DBG
#else
#define USB_DEV_STACK_SIZE                  USB_DEFAULT_DEVICE_STACK_SIZE
#endif

#define USB_DEVICE_TASK_PRIORITY            USB_DEFAULT_DEVICE_TASK_PRIORITY

size_t  g_usb_event_loop_stack_size = USB_DEFAULT_EVENT_LOOP_STACK_SIZE;
size_t  g_usb_device_stack_size = USB_DEV_STACK_SIZE;
uint8_t g_usb_device_task_priority = USB_DEVICE_TASK_PRIORITY;
uint8_t g_usb_event_loop_task_priority = USB_DEFAULT_EVENT_LOOP_TASK_PRIORITY;

#if configSUPPORT_STATIC_ALLOCATION
StackType_t  g_usb_event_loop_stack[USB_DEFAULT_EVENT_LOOP_STACK_SIZE];
StaticTask_t g_usb_event_loop_taskdef;
StackType_t  g_usb_device_stack[USB_DEV_STACK_SIZE];
StaticTask_t g_usb_device_taskdef;
#endif

#endif /* !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS */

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
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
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

    /* Run pinmux sample application. */
    xTaskCreateStatic((void*)xspi_sample_app_main,          /* Task function */
                        "XSPI-SAMPLE_APP",         /* Task name */
                        DEFAULT_STACK_DEPTH,     /* Stack Depth */
                        NULL,                        /* Task Parameter */
                        XSPI_SAMPLE_TASK_PRIORITY,        /* Task Priority */
                        xStackExpander,                /* Stack buffer */
                        &xTaskBufferExpander           /* Task control block (TCB) */
                    );

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
