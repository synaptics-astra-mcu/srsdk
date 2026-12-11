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

#include <assert.h>
#include "logger.h"
#include "hw_init.h"
#include "board.h"
#include "timer.h"
#include "imgproc_wrapper.h"
#include "usb.h"
#include "fw_tasks.h"
#include "usb_cdc_camera_sensor_tx_sample_app.h"
#include "syna_version.h"
#include "syna_system_init.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE      (10 * configMINIMAL_STACK_SIZE)
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TASK_PRIORITY    5
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_PORT_ITF         1

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

StackType_t  usb_cdc_camera_sensor_tx_sample_app_stack[USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE];
StaticTask_t usb_cdc_camera_sensor_tx_sample_app_taskdef;

SemaphoreHandle_t g_irq_mutex;
StaticSemaphore_t g_irq_mutex_buf;  // static allocation for the mutex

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
StaticTask_t g_usb_event_loop_taskdef;
StackType_t  g_usb_device_stack[USB_DEV_STACK_SIZE];
StaticTask_t g_usb_device_taskdef;
StackType_t  g_usb_event_loop_stack[USB_DEFAULT_EVENT_LOOP_STACK_SIZE];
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
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Init USB peripheral. */
    rc = sys_usb_init();
    if ((rc != ARM_DRIVER_OK) && (rc != USB_ERROR_NOT_CONNECTED)) {
        LOG_ERROR(LOG_MOD_USB,"sys_usb_init() failed! rc = %d\n",rc);
        error_occured = true;
    }

    /* Init image processing. */
    if ((rc = image_proc_init()) != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "image_proc_init() failed! rc = %d\n", rc);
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
    /* Initilaize System drivers*/
    syna_system_init();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Initialize app specific drivers */
    app_driver_init();

    /* Create syna services task */
    syna_hash();

    /* Create syna services task */
    syna_service_init();

    /* Print SDK version */
    sdk_version();

    /* Start usb_cdc_camera_sensor_tx sample app. */
    usb_cdc * p_cdc_dev  = usb_cdc_get_device(USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_PORT_ITF);

    if (!p_cdc_dev) {
        LOG_ERROR(LOG_MOD_USB, "No USB CDC devices\n");
        return 0;
    }

#if !USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
    /* create the semaphore and take */
    g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);
#endif

    usb_cdc_on_event(p_cdc_dev, usb_cdc_event_callback);
    vTaskDelay(5000);

    xTaskCreateStatic(usb_cdc_camera_sensor_tx_sample_app_task,
    "usb_cdc_camera_sample_app_tx_sample_app_task",
                    USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE,
                    (void *)p_cdc_dev,
                    USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TASK_PRIORITY,
                    usb_cdc_camera_sensor_tx_sample_app_stack,
                    &usb_cdc_camera_sensor_tx_sample_app_taskdef);

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
