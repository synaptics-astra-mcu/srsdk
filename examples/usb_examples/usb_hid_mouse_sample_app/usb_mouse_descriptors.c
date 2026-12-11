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
 * @file usb_mouse_descriptors.c
 *
 * @brief USB HID mouse descriptor registration.
 */

//****************************** Include files *********************************

#include <string.h>

#include "tusb.h"
#include "hid_driver_standard.h"
#include "tinyusb_device.h"
#include "usb_descriptors.h"

//****************************** Macro definitions *****************************

#define USB_MOUSE_INTERFACE_STRING       "Test Mouse"
#define USB_MOUSE_HID_EP_IN              (0x85U)
#define USB_MOUSE_HID_EP_SIZE            (16U)
#define USB_MOUSE_HID_POLL_INTERVAL      (10U)
#define USB_MOUSE_HID_INTERFACE_COUNT    (1U)

//***************************** Variable definitions ***************************

static uint8_t const g_desc_mouse_report[] = {
    TUD_HID_REPORT_DESC_MOUSE()
};

//**************************** Function definitions ****************************

/**
 * @brief Append the HID mouse interface descriptor to the USB configuration.
 *
 * @param dst Destination buffer provided by the TinyUSB HAL.
 * @param itf Current interface number. Updated for the next interface.
 *
 * @return Number of descriptor bytes copied to @p dst.
 */
static uint16_t load_mouse_descriptor(uint8_t *dst, uint8_t *itf)
{
    uint8_t descriptor[TUD_HID_DESC_LEN] = {0};
    uint8_t str_index = 0;

    str_index = tinyusb_add_string_descriptor(USB_MOUSE_INTERFACE_STRING);
    memcpy(descriptor,
           (uint8_t[TUD_HID_DESC_LEN]) {
               TUD_HID_DESCRIPTOR(*itf,
                                  str_index,
                                  HID_ITF_PROTOCOL_MOUSE,
                                  sizeof(g_desc_mouse_report),
                                  USB_MOUSE_HID_EP_IN,
                                  USB_MOUSE_HID_EP_SIZE,
                                  USB_MOUSE_HID_POLL_INTERVAL)
           },
           TUD_HID_DESC_LEN);

    *itf += USB_MOUSE_HID_INTERFACE_COUNT;

    memcpy(dst, descriptor, TUD_HID_DESC_LEN);
    return TUD_HID_DESC_LEN;
}

/**
 * @brief Return the HID mouse report descriptor for TinyUSB.
 *
 * @param instance HID instance requested by TinyUSB.
 *
 * @return Pointer to the HID mouse report descriptor.
 */
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance)
{
    (void)instance;
    return g_desc_mouse_report;
}

/**
 * @brief Register the HID mouse interface with the TinyUSB HAL.
 */
void usb_mouse_descriptors_init(void)
{
    tinyusb_enable_interface(USB_INTERFACE_HID,
                             TUD_HID_DESC_LEN,
                             load_mouse_descriptor);
}
