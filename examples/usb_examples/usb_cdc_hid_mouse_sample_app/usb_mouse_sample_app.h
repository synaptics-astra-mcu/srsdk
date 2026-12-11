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

#ifndef _USB_MOUSE_SAMPLE_APP_H_
#define _USB_MOUSE_SAMPLE_APP_H_

/**
 * @file usb_mouse_sample_app.h
 *
 * @brief USB HID mouse sample application APIs.
 */

//****************************** Include files *********************************

#include <stdbool.h>
#include <stdint.h>

//**************************** Function declarations ***************************

/**
 * @brief Register the USB HID mouse descriptors.
 */
void usb_mouse_descriptors_init(void);

/**
 * @brief Start the USB HID mouse demo task.
 */
void usb_mouse_sample_app_init(void);

/**
 * @brief Send a relative USB HID mouse report.
 *
 * @param buttons Mouse button bitmap.
 * @param x Relative X movement.
 * @param y Relative Y movement.
 *
 * @return true if the report was accepted by TinyUSB, false otherwise.
 */
bool usb_mouse_send_report(uint8_t buttons, int8_t x, int8_t y);

#endif
