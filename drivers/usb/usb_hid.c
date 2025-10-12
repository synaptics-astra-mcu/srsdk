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

#if CONFIG_DAP_ENABLED
/*- Includes ----------------------------------------------------------------*/
#include "usbd.h"
#include "usb_hid.h"
#include "sr100-hal-tinyusb.h"
#include "usb_dev_priv.h"
#include "tusb_option.h"
#include "hid.h"
#include "usb_std.h"
#include "usb_descriptors.h"

#define MAX_USB_HID_DEVICES 1

#define MESSAGE_SIZE 256

CFG_TUD_MEM_SECTION tu_static hidd_interface_t _hidd_itf[CFG_TUD_HID];

usb_hid usb_hid_dev_0;

//TODO : to implement dynamic HID creation and connection

static uint32_t g_hid_devices_online = 1;
usb_hid * hid_devices[MAX_USB_HID_DEVICES] = {NULL};

/*- Implementations ---------------------------------------------------------*/ 
size_t usb_hid_set_rx_buffer_size(usb_hid *hid, size_t rx_queue_len)
{
    assert(hid);
    size_t currentQueueSize = hid->rx_queue ?
            usb_queue_space_available(hid->rx_queue) + usb_queue_data_waiting(hid->rx_queue) : 0;
    if (rx_queue_len != currentQueueSize) {
        UsbQueueHandle_t new_rx_queue = NULL;
        if (rx_queue_len) {
            new_rx_queue = usb_queue_create(rx_queue_len, 0);
            if(!new_rx_queue){
                TU_LOG1("HID Queue creation failed.\n");
                return 0;
            }
            if (hid->rx_queue) {
                size_t copySize = usb_queue_data_waiting(hid->rx_queue);
                if (copySize > 0) {
                    for(size_t i = 0; i < copySize; i++) {
                        uint8_t ch = 0;
                        usb_queue_data_receive(hid->rx_queue, &ch, 1, 0);
                        if (!usb_queue_data_send(new_rx_queue, &ch, 1, 0)) {
                            usb_hid_event_data_t p;
                            p.rx_overflow.dropped_bytes = copySize - i;
                            LOG_ERROR(LOG_MOD_USB, "HID RX Overflow.\n");
                            break;
                        }
                    }    
                }
                usb_queue_delete(hid->rx_queue);
            }
            hid->rx_queue = new_rx_queue;
            return rx_queue_len;
        } else {
            if (hid->rx_queue) {
                usb_queue_delete(hid->rx_queue);
                hid->rx_queue = NULL;
            }
        }
    }
    return rx_queue_len;
}

void usb_hid_end(usb_hid *hid)
{
    assert(hid);
    if (hid->connected) {
        hid->connected = false;
        g_hid_devices_online--;
    }
    hid_devices[hid->itf] = NULL;
    usb_hid_set_rx_buffer_size(hid, 0);
    if(hid->tx_lock != NULL) {
        vSemaphoreDelete(hid->tx_lock);
        hid->tx_lock = NULL;
    }
    if(hid->exclusive_lock != NULL) {
        vSemaphoreDelete(hid->exclusive_lock);
        hid->exclusive_lock = NULL;
    }
}

bool usb_hid_begin(usb_hid *hid)
{
    assert(hid);
    if(hid->tx_lock == NULL) {
        hid->tx_lock = xSemaphoreCreateMutex();
    }
    if(hid->exclusive_lock == NULL) {
        hid->exclusive_lock = xSemaphoreCreateMutex();
    }
    // if rx_queue was set before begin(), keep it
    if (!hid->rx_queue)
        usb_hid_set_rx_buffer_size(hid, 1024); //default if not preset
    if (hid_devices[hid->itf] !=NULL)
        hid_devices[hid->itf] = hid;
    return true;
}

static uint16_t load_hid_descriptor(uint8_t * dst, uint8_t * itf)
{
    uint8_t str_index = tinyusb_add_string_descriptor("CMSIS-DAP v1 Adapter");
    uint16_t ep_size = 256;
    uint8_t descriptor[TUD_HID_INOUT_DESC_LEN] = {
            // Interface number, string index, EP notification address and size, EP data address (out, in) and size.
        TUD_HID_INOUT_DESCRIPTOR(*itf, str_index, 0, 30, USB_IN_ENDPOINT,USB_OUT_ENDPOINT, ep_size,1)
    };
    *itf+=2;
    memcpy(dst, descriptor, TUD_HID_INOUT_DESC_LEN);
    return TUD_HID_INOUT_DESC_LEN;
}

usb_hid *usb_hid_create(uint8_t itf)
{
    if(itf >= MAX_USB_HID_DEVICES)
    {
        LOG_ERROR(LOG_MOD_USB, "Failed to enable interface.\n");
        return NULL;
    }

    if (hid_devices[itf] != NULL)
    {
        LOG_ERROR(LOG_MOD_USB, "Failed to enable interface.\n");
        return hid_devices[itf];
    }

    hid_devices[itf] = &usb_hid_dev_0;
    hid_devices[itf]->itf = itf;
    hid_devices[itf]->bit_rate = 0;
    hid_devices[itf]->stop_bits = 0;
    hid_devices[itf]->parity = 0;
    hid_devices[itf]->data_bits = 0;
    hid_devices[itf]->dtr = false;
    hid_devices[itf]->rts = false;
    hid_devices[itf]->connected = false;
    hid_devices[itf]->reboot_enable = false;
    hid_devices[itf]->rx_queue = NULL;
    hid_devices[itf]->tx_lock = NULL;
    hid_devices[itf]->exclusive_lock = NULL;
    hid_devices[itf]->tx_timeout_ms = 250;

    fw_err_t err;
    err = tinyusb_enable_interface(USB_INTERFACE_HID, TUD_HID_INOUT_DESC_LEN, load_hid_descriptor);
    if (err != FW_OK) {
        LOG_ERROR(LOG_MOD_USB, "Failed to enable interface.\n");
    }

    return hid_devices[itf];
}
#endif
