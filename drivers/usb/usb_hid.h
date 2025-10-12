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
 #ifndef _USB_HID_H_
 #define _USB_HID_H_
 
 /*- Includes ----------------------------------------------------------------*/ 
 #include "usb_queue.h"
 #include "tusb_option.h" 
 #include "hid_device.h"
 /*- Definitions -------------------------------------------------------------*/
 
 #define USB_CMD_VALUE(req)     (((req)->bRequest << 8) | (req)->bmRequestType) 
 
 #define USB_CMD(dir, rcpt, type, cmd) \
     ((USB_##cmd << 8) | (USB_##dir##_TRANSFER << 7) | \
     (USB_##type##_REQUEST << 5) | (USB_##rcpt##_RECIPIENT << 0)) 
 
 SYS_EVENT_DECLARE_BASE(USB_HID_0_EVENTS); 
 SYS_EVENT_DECLARE_BASE(USB_HID_1_EVENTS); 
 
 typedef struct usb_hid usb_hid;
 
 struct usb_hid {
     uint8_t itf;
     uint32_t bit_rate;
     uint8_t stop_bits; // 0: 1 stop bit - 1: 1.5 stop bits - 2: 2 stop bits
     uint8_t parity;    // 0: None - 1: Odd - 2: Even - 3: Mark - 4: Space
     uint8_t data_bits; // can be 5, 6, 7, 8 or 16
     bool dtr;
     bool rts;
     bool connected;
     bool reboot_enable;
     UsbQueueHandle_t rx_queue;
     xSemaphoreHandle tx_lock;
     xSemaphoreHandle exclusive_lock;
     uint32_t tx_timeout_ms;
 };
 
 typedef struct {
     uint8_t itf_num;
     uint8_t ep_in;
     uint8_t ep_out;       // optional Out endpoint
     uint8_t itf_protocol; // Boot mouse or keyboard
     
     tu_fifo_t rx_ff;
     tu_fifo_t tx_ff;
     
     uint16_t report_desc_len;
     uint8_t protocol_mode; // Boot (0) or Report protocol (1)
     uint8_t idle_rate;     // up to application to handle idle rate
     
         // Endpoint Transfer buffer
     CFG_TUSB_MEM_ALIGN uint8_t epout_buf[CFG_TUD_HID_EP_BUFSIZE];
     CFG_TUSB_MEM_ALIGN uint8_t epin_buf[CFG_TUD_HID_EP_BUFSIZE];
     
     // TODO save hid descriptor since host can specifically request this after enumeration
     // Note: HID descriptor may be not available from application after enumeration
     const tusb_hid_descriptor_hid_t*hid_descriptor;
 } hidd_interface_t;
 
 bool usb_hid_begin(usb_hid *hid);
 void usb_hid_end(usb_hid *hid);
 size_t usb_hid_set_rx_buffer_size(usb_hid *hid, size_t rx_queue_len);
 
 usb_hid *usb_hid_create(uint8_t itf);
 typedef union {
     struct {
         bool dtr;
         bool rts;
     } line_state;
     struct {
         uint32_t bit_rate;
         uint8_t stop_bits; // 0: 1 stop bit - 1: 1.5 stop bits - 2: 2 stop bits
         uint8_t parity;    // 0: None - 1: Odd - 2: Even - 3: Mark - 4: Space
         uint8_t data_bits; // can be 5, 6, 7, 8 or 16
     } line_coding;
     struct {
         size_t len;
     } rx;
     struct {
         size_t dropped_bytes;
     } rx_overflow;
 } usb_hid_event_data_t;
 
 /*- Prototypes --------------------------------------------------------------*/
 bool tud_hid_n_report(uint8_t instance, uint8_t report_id, void const* report, uint16_t len); 
 #endif // _USB_HID_H_
 #endif
 