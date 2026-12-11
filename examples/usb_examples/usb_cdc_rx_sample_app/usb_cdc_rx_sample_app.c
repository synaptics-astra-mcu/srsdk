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
 * @file usb_cdc_rx_sample_app.c
 *
 */

//****************************** Include files *********************************

#include "usb_cdc_rx_sample_app.h"

//************************ Local Variable Definitions **************************

uint8_t buf[512];

void usb_cdc_rx_sample_app_task(void* params)
{
    uint32_t total_rcvd = 0;
    uint32_t last_print = 0;
    uint32_t print_interval = 4096 * 8; // 4096*50;

    LOG_INFO(LOG_MOD_USB, "Usb CDC Rx Test Task Enter\n");

    usb_cdc *p_cdc_dev = (usb_cdc *)params;

    // RTOS forever loop
    while (1)
    {
#if CONFIG_APP_USB_CDC_RX_SAMPLE_APP_BLOCKING_READ
        uint32_t count = usb_cdc_read_bytes_blocking(p_cdc_dev, buf, sizeof(buf), 10000);
        total_rcvd += count;
        if (count > 0) {
            if (total_rcvd > print_interval && (total_rcvd - last_print) > print_interval) {
                last_print = total_rcvd;
                LOG_DEBUG(LOG_MOD_USB, "Got %u bytes, total of %u bytes\n", count, total_rcvd);
            }
        } else {
            vTaskDelay(100);
        }
#else
        vTaskDelay(1000);
#endif

    }

    vTaskDelete(NULL);

}

void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
#if USB_CDC_RX_SAMPLE_APP_INPUT_PORT_ITF == 0
    if (event_base == USB_CDC_0_EVENTS) {
#else
    if (event_base == USB_CDC_1_EVENTS) {
#endif
        usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

        switch (event_id){
          case USB_CDC_CONNECTED_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC CONNECTED\n");
            break;
          case USB_CDC_DISCONNECTED_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP:CDC DISCONNECTED\n");
            break;
          case USB_CDC_LINE_STATE_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC LINE STATE: dtr: %u, rts: %u\n", data->line_state.dtr, data->line_state.rts);
            break;
          case USB_CDC_LINE_CODING_EVENT:
            LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC LINE CODING: bit_rate: %u, data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, data->line_coding.data_bits, data->line_coding.stop_bits, data->line_coding.parity);
            break;
          case USB_CDC_RX_EVENT:
            {
#if !CONFIG_APP_USB_CDC_RX_SAMPLE_APP_BLOCKING_READ
                uint8_t buf[data->rx.len];
#if CFG_TUSB_DEBUG >= 2
                size_t len = usb_cdc_read_bytes(p_cdc_dev, buf, data->rx.len);
                TU_LOG2("CDC1 RX [%u] [%u read]:\n", data->rx.len, len);
#else
                usb_cdc * p_cdc_dev = usb_cdc_get_device(USB_CDC_RX_SAMPLE_APP_INPUT_PORT_ITF);
                usb_cdc_read_bytes(p_cdc_dev, buf, data->rx.len);
#endif
#endif
            }
            break;
          case USB_CDC_RX_OVERFLOW_EVENT:
            {
                LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: RX OVERFLOW\n");
            }
            break;
          default:
            break;
        }
    }
}
