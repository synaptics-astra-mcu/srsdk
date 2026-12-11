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
#include "gesture_mouse_hid.h"
#include "hid_driver_standard.h"
#include "tusb.h"

/* **************************** Macro definitions ******************************* */
#define GM_HID_GET_REPORT_EMPTY_LEN         (0U)
#define GM_HID_SET_IDLE_ACCEPT              (true)

/* ******************************* Type Definitions ****************************** */
typedef struct {
    uint8_t buttons;
    int8_t x;
    int8_t y;
} gm_hid_mouse_report_t;

/* **************************** Function definitions **************************** */

/**
 * \brief Initialize HID mouse bridge state.
 *
 * No runtime state is required for the HID bridge.
 */
void gesture_mouse_hid_init(void)
{
    /* No runtime state is required for the HID bridge. */
}

/**
 * \brief Send a HID mouse report (buttons + X + Y).
 *
 * \param buttons Button bitmask.
 * \param x       Relative X delta.
 * \param y       Relative Y delta.
 *
 * \return true if the report was queued successfully.
 */
bool gesture_mouse_hid_send_report(uint8_t buttons, int8_t x, int8_t y)
{
    gm_hid_mouse_report_t report;

    report.buttons = buttons;
    report.x = x;
    report.y = y;

    if (tud_suspended()) {
        tud_remote_wakeup();
        return false;
    }

    if (!tud_hid_n_ready(GM_HID_INSTANCE)) {
        return false;
    }

    return tud_hid_n_report(GM_HID_INSTANCE,
                            GM_HID_REPORT_ID,
                            &report,
                            GM_HID_REPORT_LEN);
}

/**
 * \brief TinyUSB GET_REPORT callback.
 *
 * Returning 0 indicates no report is provided.
 */
uint16_t tud_hid_get_report_cb(uint8_t instance,
                               uint8_t report_id,
                               hid_report_type_t report_type,
                               uint8_t *buffer,
                               uint16_t reqlen)
{
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)reqlen;
    return GM_HID_GET_REPORT_EMPTY_LEN;
}

/**
 * \brief TinyUSB SET_REPORT callback.
 */
void tud_hid_set_report_cb(uint8_t instance,
                           uint8_t report_id,
                           hid_report_type_t report_type,
                           uint8_t const *buffer,
                           uint16_t bufsize)
{
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)bufsize;
}

/**
 * \brief TinyUSB SET_IDLE callback.
 *
 * Return true to accept idle rate changes.
 */
bool tud_hid_set_idle_cb(uint8_t instance, uint8_t idle_rate)
{
    (void)instance;
    (void)idle_rate;
    return GM_HID_SET_IDLE_ACCEPT;
}

/**
 * \brief TinyUSB SET_PROTOCOL callback.
 */
void tud_hid_set_protocol_cb(uint8_t instance, uint8_t protocol)
{
    (void)instance;
    (void)protocol;
}

/**
 * \brief TinyUSB report complete callback.
 */
void tud_hid_report_complete_cb(uint8_t instance, uint8_t const *report, uint16_t len)
{
    (void)instance;
    (void)report;
    (void)len;
}
