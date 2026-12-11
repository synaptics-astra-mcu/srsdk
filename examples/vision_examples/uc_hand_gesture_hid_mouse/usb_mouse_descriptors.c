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

/* ****************************** Include files ********************************* */
#include <string.h>

#include "hid_driver_standard.h"
#include "tinyusb_device.h"
#include "tusb.h"
#include "usb_descriptors.h"

/* **************************** Macro definitions ******************************* */
#define USB_MOUSE_IF_STRING              "Gesture Mouse"
#define USB_MOUSE_EP_IN                  (0x85)
#define USB_MOUSE_EP_SIZE                (16)
#define USB_MOUSE_POLL_INTERVAL_MS       (10)

/* *************************** Variable Definitions ***************************** */
static uint8_t const g_desc_mouse_report[] = {
    TUD_HID_REPORT_DESC_MOUSE()
};

/* **************************** Function definitions **************************** */
/**
 * \brief Load the HID mouse descriptor into the configuration buffer.
 *
 * \param dst Pointer to destination buffer.
 * \param itf Pointer to the current interface index.
 *
 * \return Size of the HID descriptor written.
 */
static uint16_t load_mouse_descriptor(uint8_t *dst, uint8_t *itf)
{
    uint8_t str_index = tinyusb_add_string_descriptor(USB_MOUSE_IF_STRING);
    uint8_t descriptor[TUD_HID_DESC_LEN] = {
        TUD_HID_DESCRIPTOR(*itf,
                           str_index,
                           HID_ITF_PROTOCOL_MOUSE,
                           sizeof(g_desc_mouse_report),
                           USB_MOUSE_EP_IN,
                           USB_MOUSE_EP_SIZE,
                           USB_MOUSE_POLL_INTERVAL_MS)
    };

    (*itf)++;

    memcpy(dst, descriptor, TUD_HID_DESC_LEN);
    return TUD_HID_DESC_LEN;
}

/**
 * \brief TinyUSB callback to provide HID report descriptor.
 *
 * \param instance HID instance index.
 *
 * \return Pointer to report descriptor.
 */
uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance)
{
    (void)instance;
    return g_desc_mouse_report;
}

/**
 * \brief Register HID mouse interface with TinyUSB.
 */
void usb_mouse_descriptors_init(void)
{
    tinyusb_enable_interface(USB_INTERFACE_HID, TUD_HID_DESC_LEN, load_mouse_descriptor);
}
