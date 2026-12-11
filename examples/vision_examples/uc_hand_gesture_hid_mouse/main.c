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
#include "board.h"
#include "timer.h"
#include "fw_tasks.h"
#include "uc_hand_gesture_hid_mouse.h"
#include "gesture_mouse_hid.h"
#include "io_expander.h"
#include "imgproc_wrapper.h"
#include "dma.h"
#include "usb.h"
#include "syna_version.h"
#include "syna_system_init.h"
#include "hw_init.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DEFAULT_STACK_DEPTH				    (8 * configMINIMAL_STACK_SIZE)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

static StackType_t  xStackAutonrun[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferAutorun;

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
*                          Function Macro Definitons
*******************************************************************************/

/**
 * \brief     initialize the USB instances and related system configurations:
 */
#define sys_usb_init() (usb_all_install())

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occurred = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occurred = true;
    }

    /* Init DMA controller instance 1. */
    if ((rc = dma_init(DMA_1)) != DMA_OK) {
        LOG_ERROR(LOG_MOD_DMA,"dma_init(DMA_INSTANCE_1) failed! rc = %d\n", rc);
        error_occurred = true;
    }

    /* Init DMA controller instance 0. */
    if ((rc = dma_init(DMA_0)) != DMA_OK) {
        LOG_ERROR(LOG_MOD_DMA,"dma_init(DMA_INSTANCE_0) failed! rc = %d\n", rc);
        error_occurred = true;
    }

    /* Register HID mouse interface before USB init. */
    usb_mouse_descriptors_init();

    /* Init USB peripheral. */
    rc = sys_usb_init();
    if ((rc != ARM_DRIVER_OK) && (rc != USB_ERROR_NOT_CONNECTED)) {
        LOG_ERROR(LOG_MOD_USB,"sys_usb_init() failed! rc = %d\n",rc);
        error_occurred = true;
    }

    gesture_mouse_hid_init();

    /* Init image processing. */
    if ((rc = image_proc_init()) != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "image_proc_init() failed! rc = %d\n", rc);
        error_occurred = true;
    }

    if(error_occurred != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

void app_register_services(void)
{
    uc_hand_gesture_detection_register();
}

/**
 * \brief Main application entry point.
 */
int main(void)
{
    /* Initialize system drivers */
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

#if CONFIG_APP_UC_AUTO_RUN
    /* Automatically creates and starts the hand gesture HID mouse use case */
    xTaskCreateStatic(
        (void*)uc_hand_gesture_detection_autorun,  /* Task function */
        "UC hand_gesture_hid_mouse - Auto run",    /* Task name */
        DEFAULT_STACK_DEPTH,                       /* Stack depth (in words) */
        NULL,                                      /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                  /* Task priority */
        xStackAutonrun,                            /* Stack buffer */
        &xTaskBufferAutorun                        /* Task control block (TCB) */
    );
#endif

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
