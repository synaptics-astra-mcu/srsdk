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
 * @file usb_cdc_echo_sample_app.c
 *
 */

//****************************** Include files *********************************

#include "usb_cdc_echo_sample_app.h"

///////////////////////////////////////////////////////////////////////////////////////////
/* echo to either Serial0 or Serial1
   with Serial0 as all lower case, Serial1 as all upper case
 */
static void echo_serial_port(usb_cdc * p_cdc_dev, uint8_t buf[], uint32_t count)
{
    int itf = usb_cdc_get_device_itf(p_cdc_dev);

    for (uint32_t i = 0; i < count; i++)
    {
        if (itf == 0)
        {
            /* echo back 1st port as lower case */
            if (isupper(buf[i])) buf[i] += 'a' - 'A';
        }
        else
        {
            /* echo back additional ports as upper case */
            if (islower(buf[i])) buf[i] -= 'a' - 'A';
        }

        if ( buf[i] == '\r' )  buf[i] = '\n';
    }

    usb_cdc_write_bytes(p_cdc_dev, buf, count);

}


void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
#if USB_CDC_ECHO_SAMPLE_APP_INPUT_PORT_ITF == 0
    if (event_base == USB_CDC_0_EVENTS) {
#else
    if (event_base == USB_CDC_1_EVENTS) {
#endif
        usb_cdc_event_data_t *data = (usb_cdc_event_data_t*)event_data;

        switch (event_id) {
        case USB_CDC_CONNECTED_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB ECHO SAMPLE_APP: CDC CONNECTED\n");
            break;
        case USB_CDC_DISCONNECTED_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB ECHO SAMPLE_APP: CDC DISCONNECTED\n");
            break;
        case USB_CDC_LINE_STATE_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB ECHO SAMPLE_APP: CDC LINE STATE: dtr: %u, rts: %u\n",
                     data->line_state.dtr, data->line_state.rts);
            break;
        case USB_CDC_LINE_CODING_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB ECHO SAMPLE_APP: CDC LINE CODING: bit_rate: %u, data_bits: %u, stop_bits: %u, parity: %u\n",
                     data->line_coding.bit_rate, data->line_coding.data_bits, data->line_coding.stop_bits, data->line_coding.parity);
            break;
        default:
            LOG_INFO(LOG_MOD_USB, "USB ECHO SAMPLE_APP: event_id: %d\n", event_id);
            break;
        }
    }
}

/* One input two output */
void cdc_dual_echo_task(void* params)
{
    LOG_INFO(LOG_MOD_USB, "Usb CDC Echo Test Task Enter\n");

    usb_cdc_echo_sample_app_params_t *p_echo_sample_app_params = (usb_cdc_echo_sample_app_params_t *)params;

    // RTOS forever loop
    while (1)
    {
        if (usb_cdc_is_online(p_echo_sample_app_params->p_cdc_dev_input)) {

            if (usb_cdc_available(p_echo_sample_app_params->p_cdc_dev_input)) {

                uint8_t buf[64];

                uint32_t count = usb_cdc_read_bytes(p_echo_sample_app_params->p_cdc_dev_input, buf, sizeof(buf));

                /* echo back to both serial ports */
                echo_serial_port(p_echo_sample_app_params->p_cdc_dev_output_1, buf, count);
                if (p_echo_sample_app_params->p_cdc_dev_output_2) {
                    echo_serial_port(p_echo_sample_app_params->p_cdc_dev_output_2, buf, count);
                }
            }
        }

        vTaskDelay(10);
    }

    vTaskDelete(NULL);
}
