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

#ifndef _GESTURE_MOUSE_HID_H_
#define _GESTURE_MOUSE_HID_H_

#ifdef __cplusplus
extern "C" {
#endif

/* ****************************** Include files ********************************* */
#include <stdbool.h>
#include <stdint.h>

/* **************************** Macro definitions ******************************* */
/** HID instance index used by TinyUSB. */
#define GM_HID_INSTANCE                      (0U)
/** HID report ID (0 means no report ID in descriptor). */
#define GM_HID_REPORT_ID                     (0U)
/** Mouse report length: buttons + X + Y. */
#define GM_HID_REPORT_LEN                    (3U)

/* *************************** Function declarations **************************** */
/**
 * \brief Register the HID mouse interface descriptor.
 *
 * Must be called before USB init to ensure HID is enumerated.
 */
void usb_mouse_descriptors_init(void);

/**
 * \brief Initialize HID mouse bridge state.
 *
 * No runtime state is required, but this keeps the interface explicit.
 */
void gesture_mouse_hid_init(void);

/**
 * \brief Send a HID mouse report (buttons + X + Y).
 *
 * \param buttons Button bitmask.
 * \param x       Relative X delta.
 * \param y       Relative Y delta.
 *
 * \return true if the report was queued successfully.
 */
bool gesture_mouse_hid_send_report(uint8_t buttons, int8_t x, int8_t y);

#ifdef __cplusplus
}
#endif

#endif /* _GESTURE_MOUSE_HID_H_ */
