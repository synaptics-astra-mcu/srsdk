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

#include <assert.h>
#include "logger.h"
#include "timer.h"
#include "fw_tasks.h"
#include "usb_cdc_echo_sample_app.h"
#include "usb_mouse_sample_app.h"
#include "syna_version.h"
#include "syna_system_init.h"
#include "usb.h"
#include "hw_init.h"

#define USB_CDC_ECHO_SAMPLE_APP_STACK_SIZE        (10 * configMINIMAL_STACK_SIZE)
#define USB_CDC_ECHO_SAMPLE_APP_TASK_PRIORITY     5

StackType_t  usb_cdc_echo_sample_app_stack[USB_CDC_ECHO_SAMPLE_APP_STACK_SIZE];
StaticTask_t usb_cdc_echo_sample_app_taskdef;

usb_cdc_echo_sample_app_params_t sample_app_params;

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

#define sys_usb_init() (usb_all_install())

static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Register HID mouse interface before USB init. */
    usb_mouse_descriptors_init();

    rc = sys_usb_init();
    if ((rc != ARM_DRIVER_OK) && (rc != USB_ERROR_NOT_CONNECTED)) {
        LOG_ERROR(LOG_MOD_USB, "sys_usb_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if (error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

int main(void)
{
    syna_system_init();
    app_board_init();
    syna_logger_init();

    app_driver_init();

    syna_service_init();
    sdk_version();

    usb_cdc *p_cdc_dev_in = usb_cdc_get_device(USB_CDC_ECHO_SAMPLE_APP_INPUT_PORT_ITF);
    if (!p_cdc_dev_in) {
        LOG_ERROR(LOG_MOD_USB, "No input USB CDC devices\n");
        return 0;
    }

    usb_cdc *p_cdc_dev_out_1 = usb_cdc_get_device(USB_CDC_ECHO_SAMPLE_APP_OUTPUT_PORT_ITF_1);
    if (!p_cdc_dev_out_1) {
        LOG_ERROR(LOG_MOD_USB, "No Output USB CDC devices\n");
        return 0;
    }

#if USB_CDC_ECHO_SAMPLE_APP_OUTPUT_PORT_ITF_2 && (USB_CDC_ECHO_SAMPLE_APP_OUTPUT_PORT_ITF_2 > 0)
    usb_cdc *p_cdc_dev_out_2 = usb_cdc_get_device(USB_CDC_ECHO_SAMPLE_APP_OUTPUT_PORT_ITF_2);
    if (!p_cdc_dev_out_2) {
        LOG_ERROR(LOG_MOD_USB, "No Second Output USB CDC devices\n");
        return 0;
    }
#else
    usb_cdc *p_cdc_dev_out_2 = NULL;
#endif

    sample_app_params.p_cdc_dev_input = p_cdc_dev_in;
    sample_app_params.p_cdc_dev_output_1 = p_cdc_dev_out_1;
    sample_app_params.p_cdc_dev_output_2 = p_cdc_dev_out_2;

    usb_cdc_on_event(p_cdc_dev_in, usb_cdc_event_callback);

    xTaskCreateStatic(cdc_dual_echo_task,
                      "usb_cdc_echo_task",
                      USB_CDC_ECHO_SAMPLE_APP_STACK_SIZE,
                      (void *)(&sample_app_params),
                      USB_CDC_ECHO_SAMPLE_APP_TASK_PRIORITY,
                      usb_cdc_echo_sample_app_stack,
                      &usb_cdc_echo_sample_app_taskdef);

    usb_mouse_sample_app_init();

    vTaskStartScheduler();
    assert(0);

    return 0;
}
