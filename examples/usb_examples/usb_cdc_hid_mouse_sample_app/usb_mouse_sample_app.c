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
 * @file usb_mouse_sample_app.c
 *
 * @brief USB HID mouse sample application.
 */

//****************************** Include files *********************************

#include <stdint.h>

#include "usb_mouse_sample_app.h"
#include "hid_driver_standard.h"
#include "tusb.h"
#include "FreeRTOS.h"
#include "task.h"

//****************************** Macro definitions *****************************

#define USB_MOUSE_HID_INSTANCE              (0U)
#define USB_MOUSE_REPORT_ID                 (0U)
#define USB_MOUSE_REPORT_LEN                (3U)
#define USB_MOUSE_REPORT_BUTTON_IDX         (0U)
#define USB_MOUSE_REPORT_X_IDX              (1U)
#define USB_MOUSE_REPORT_Y_IDX              (2U)
#define USB_MOUSE_BUTTON_NONE               (0U)

#define USB_MOUSE_TASK_PRIORITY             (tskIDLE_PRIORITY + 2)
#define USB_MOUSE_TASK_STACK_SIZE           (1024U)
#define USB_MOUSE_POLL_INTERVAL_MS          (10U)
#define USB_MOUSE_MOVE_DELTA                (5)
#define USB_MOUSE_SQUARE_EDGE_FRAMES        (50U)
#define USB_MOUSE_DEMO_REPORT_LIMIT         (1000U)


//******************************* Type definitions *****************************

typedef enum {
    USB_MOUSE_DIRECTION_RIGHT = 0,
    USB_MOUSE_DIRECTION_DOWN,
    USB_MOUSE_DIRECTION_LEFT,
    USB_MOUSE_DIRECTION_UP,
    USB_MOUSE_DIRECTION_COUNT
} usb_mouse_direction_t;

//***************************** Variable definitions ***************************

static TaskHandle_t g_mouse_task_handle = NULL;

//**************************** Function definitions ****************************

bool usb_mouse_send_report(uint8_t buttons, int8_t x, int8_t y)
{
    uint8_t report[USB_MOUSE_REPORT_LEN];

    report[USB_MOUSE_REPORT_BUTTON_IDX] = buttons;
    report[USB_MOUSE_REPORT_X_IDX] = (uint8_t)x;
    report[USB_MOUSE_REPORT_Y_IDX] = (uint8_t)y;

    if (tud_hid_n_ready(USB_MOUSE_HID_INSTANCE)) {
        return tud_hid_n_report(USB_MOUSE_HID_INSTANCE,
                                USB_MOUSE_REPORT_ID,
                                report,
                                USB_MOUSE_REPORT_LEN);
    }

    return false;
}

/**
 * @brief USB HID mouse demo task.
 *
 * The task sends relative mouse movement reports in a square pattern.
 */
static void usb_mouse_task(void *param)
{
    usb_mouse_direction_t direction = USB_MOUSE_DIRECTION_RIGHT;
    uint32_t demo_report_count = 0;
    uint8_t frame_count = 0;
    uint8_t buttons = USB_MOUSE_BUTTON_NONE;
    int8_t x = 0;
    int8_t y = 0;

    (void)param;

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(USB_MOUSE_POLL_INTERVAL_MS));

        if (++demo_report_count > USB_MOUSE_DEMO_REPORT_LIMIT) {
            continue;
        }

        if (tud_suspended()) {
            tud_remote_wakeup();
        } else {
            switch (direction) {
            case USB_MOUSE_DIRECTION_RIGHT:
                x = USB_MOUSE_MOVE_DELTA;
                y = 0;
                break;
            case USB_MOUSE_DIRECTION_DOWN:
                x = 0;
                y = USB_MOUSE_MOVE_DELTA;
                break;
            case USB_MOUSE_DIRECTION_LEFT:
                x = -USB_MOUSE_MOVE_DELTA;
                y = 0;
                break;
            case USB_MOUSE_DIRECTION_UP:
                x = 0;
                y = -USB_MOUSE_MOVE_DELTA;
                break;
            default:
                direction = USB_MOUSE_DIRECTION_RIGHT;
                x = 0;
                y = 0;
                break;
            }

            (void)usb_mouse_send_report(buttons, x, y);

            frame_count++;
            if (frame_count >= USB_MOUSE_SQUARE_EDGE_FRAMES) {
                frame_count = 0;
                direction++;
                if (direction >= USB_MOUSE_DIRECTION_COUNT) {
                    direction = USB_MOUSE_DIRECTION_RIGHT;
                }
            }
        }
    }
}

void usb_mouse_sample_app_init(void)
{
    xTaskCreate(usb_mouse_task,
                "MouseApp",
                USB_MOUSE_TASK_STACK_SIZE,
                NULL,
                USB_MOUSE_TASK_PRIORITY,
                &g_mouse_task_handle);
}
