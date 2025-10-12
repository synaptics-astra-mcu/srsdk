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
 * @file	usb-cdc.c
 *
 * @brief	This file contains implementation of USB CDC implemented above tinyusb
 *
 * @details
 */

/* Copyright 2015-2020 Espressif Systems (Shanghai) PTE LTD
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
 * limitations under the License
*/
//****************************** Include files *********************************

#include <usb_dev_priv.h>
#include <usb_cdc_priv.h>
#include "sr100-hal-tinyusb.h"
#include "timer.h"
#include "usb_queue.h"
#include "logger.h"

//**************************** Macro definitions *******************************
#define MAX_USB_CDC_DEVICES 2
#define CONFIG_TINYUSB_CDC_RX_BUFSIZE 1024
#define CONFIG_TINYUSB_CDC_TX_BUFSIZE 1024

#define EPNUM_CDC_0_NOTIF   0x81
#define EPNUM_CDC_0_OUT     0x02
#define EPNUM_CDC_0_IN      0x82

#define EPNUM_CDC_1_NOTIF   0x83
#define EPNUM_CDC_1_OUT     0x04
#define EPNUM_CDC_1_IN      0x84

SYS_EVENT_DEFINE_BASE(USB_CDC_0_EVENTS);
SYS_EVENT_DEFINE_BASE(USB_CDC_1_EVENTS);

fw_err_t usbdev_event_post(sys_event_base_t event_base, int32_t event_id, void *event_data, size_t event_data_size, TickType_t ticks_to_wait);
fw_err_t usbdev_event_handler_register_with(sys_event_base_t event_base, int32_t event_id, sys_event_handler_t event_handler, void *event_handler_arg);

void usb_cdc_on_line_state(usb_cdc *cdc, bool _dtr, bool _rts);
void usb_cdc_on_rx(usb_cdc *cdc);
void usb_cdc_on_unplugged(usb_cdc *cdc);
void usb_cdc_on_line_coding(usb_cdc *cdc, uint32_t _bit_rate, uint8_t _stop_bits, uint8_t _parity, uint8_t _data_bits);


//*************************** Variable Definitions *****************************

usb_cdc usb_cdc_dev_0;
usb_cdc usb_cdc_dev_1;

usb_cdc * devices[MAX_USB_CDC_DEVICES] = {NULL, NULL};

uint8_t rx_buf[MAX_USB_CDC_DEVICES][CONFIG_TINYUSB_CDC_RX_BUFSIZE+1];

static uint32_t g_cdc_devices_online = 0;

//**************************** Function definitions ****************************


usb_cdc *usb_cdc_get_device(uint8_t itf)
{
	if(itf >= MAX_USB_CDC_DEVICES)
	{
		return NULL;
	}

	return devices[itf];
}


static uint16_t load_cdc_descriptor_0(uint8_t * dst, uint8_t * itf)
{
    uint8_t str_index = tinyusb_add_string_descriptor("SR100-B0 CDC 0");
#if TUD_OPT_HIGH_SPEED
    uint16_t ep_size = 512;
#else
    uint16_t ep_size = 64;
#endif
    uint8_t descriptor[TUD_CDC_DESC_LEN] = {
            // Interface number, string index, EP notification address and size, EP data address (out, in) and size.
			TUD_CDC_DESCRIPTOR(*itf, str_index, EPNUM_CDC_0_NOTIF, 64, EPNUM_CDC_0_OUT, EPNUM_CDC_0_IN, ep_size)
    };
    *itf+=2;
    memcpy(dst, descriptor, TUD_CDC_DESC_LEN);
    return TUD_CDC_DESC_LEN;
}

static uint16_t load_cdc_descriptor_1(uint8_t * dst, uint8_t * itf)
{
    uint8_t str_index = tinyusb_add_string_descriptor("SR100-B0 CDC 1");
#if TUD_OPT_HIGH_SPEED
    uint16_t ep_size = 512;
#else
    uint16_t ep_size = 64;
#endif
    uint8_t descriptor[TUD_CDC_DESC_LEN] = {
            // Interface number, string index, EP notification address and size, EP data address (out, in) and size.
			TUD_CDC_DESCRIPTOR(*itf, str_index, EPNUM_CDC_1_NOTIF, 64, EPNUM_CDC_1_OUT, EPNUM_CDC_1_IN, ep_size)
    };
    *itf+=2;
    memcpy(dst, descriptor, TUD_CDC_DESC_LEN);
    return TUD_CDC_DESC_LEN;
}


// Invoked when line state DTR & RTS are changed via SET_CONTROL_LINE_STATE
__attribute__ ((used)) void tud_cdc_line_state_cb(uint8_t itf, bool dtr, bool rts)
{
    if(itf < MAX_USB_CDC_DEVICES && devices[itf] != NULL){
        usb_cdc_on_line_state(devices[itf], dtr, rts);
    }
}

// Invoked when line coding is change via SET_LINE_CODING
__attribute__ ((used)) void tud_cdc_line_coding_cb(uint8_t itf, cdc_line_coding_t const* p_line_coding)
{
    if(itf < MAX_USB_CDC_DEVICES && devices[itf] != NULL){
    	usb_cdc_on_line_coding(devices[itf], p_line_coding->bit_rate, p_line_coding->stop_bits, p_line_coding->parity, p_line_coding->data_bits);
    }
}

// Invoked when received new data
__attribute__ ((used)) void tud_cdc_rx_cb(uint8_t itf)
{
	if(itf < MAX_USB_CDC_DEVICES && devices[itf] != NULL){
    	usb_cdc_on_rx(devices[itf]);
    }
}

// Invoked when received send break
__attribute__ ((used)) void tud_cdc_send_break_cb(uint8_t itf, uint16_t duration_ms){
    //log_v("itf: %u, duration_ms: %u", itf, duration_ms);
}


#if ENABLE_TX_COMPLETE_CB
// Invoked when space becomes available in TX buffer
__attribute__ ((used)) void tud_cdc_tx_complete_cb(uint8_t itf){
    if(itf < MAX_USB_CDC_DEVICES && devices[itf] != NULL){
    	usb_cdc_on_tx(devices[itf]);
    }
}
#endif

static void usb_cdc_0_unplugged_cb(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data){

	usb_cdc_on_unplugged(((usb_cdc*)arg));
}

static void usb_cdc_1_unplugged_cb(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data){

	usb_cdc_on_unplugged(((usb_cdc*)arg));
}

usb_cdc *usb_cdc_create(uint8_t itf)
{
	if(itf >= MAX_USB_CDC_DEVICES)
	{
		return NULL;
	}

	if (devices[itf] != NULL)
	{
		return devices[itf];
	}
	if (itf == 0)
		devices[0] = &usb_cdc_dev_0;
	else
		devices[1] = &usb_cdc_dev_1;
	devices[itf]->itf = itf;
	devices[itf]->bit_rate = 0;
	devices[itf]->stop_bits = 0;
	devices[itf]->parity = 0;
	devices[itf]->data_bits = 0;
	devices[itf]->dtr = false;
	devices[itf]->rts = false;
	devices[itf]->connected = false;
	devices[itf]->reboot_enable = false;
	devices[itf]->rx_queue = NULL;
	devices[itf]->tx_lock = NULL;
	devices[itf]->exclusive_lock = NULL;
	devices[itf]->tx_timeout_ms = 250;
	fw_err_t err;

	if (itf == 0)
		err = tinyusb_enable_interface(USB_INTERFACE_CDC_0, TUD_CDC_DESC_LEN, load_cdc_descriptor_0);
	else
   	    err = tinyusb_enable_interface(USB_INTERFACE_CDC_1, TUD_CDC_DESC_LEN, load_cdc_descriptor_1);

	if (err != FW_OK) {
		LOG_ERROR(LOG_MOD_USB, "Failed to enable interface.\n");
	}
	if (itf == 0) {
		usbdev_event_handler_register_with(USB_EVENTS, USB_STOPPED_EVENT, usb_cdc_0_unplugged_cb, devices[itf]);
		usbdev_event_handler_register_with(USB_EVENTS, USB_SUSPEND_EVENT, usb_cdc_0_unplugged_cb, devices[itf]);
	} else {
		usbdev_event_handler_register_with(USB_EVENTS, USB_STOPPED_EVENT, usb_cdc_1_unplugged_cb, devices[itf]);
		usbdev_event_handler_register_with(USB_EVENTS, USB_SUSPEND_EVENT, usb_cdc_1_unplugged_cb, devices[itf]);
	}

	return devices[itf];
}

void usb_cdc_destroy(usb_cdc *cdc)
{
	assert(cdc);

	usb_cdc_end(cdc);
}
void usb_cdc_on_event(usb_cdc *cdc, sys_event_handler_t callback)
{
	assert(cdc);

	usb_cdc_on_event_ex(cdc, USB_CDC_ANY_EVENT, callback);
}

void usb_cdc_on_event_ex(usb_cdc *cdc, usb_cdc_event_t event, sys_event_handler_t callback)
{
	assert(cdc);

	if (cdc->itf == 0)
		usbdev_event_handler_register_with(USB_CDC_0_EVENTS, event, callback, cdc);
	else
		usbdev_event_handler_register_with(USB_CDC_1_EVENTS, event, callback, cdc);
}

size_t usb_cdc_set_rx_buffer_size(usb_cdc *cdc, size_t rx_queue_len)
{
	assert(cdc);

	size_t currentQueueSize = cdc->rx_queue ?
            usb_queue_space_available(cdc->rx_queue) + usb_queue_data_waiting(cdc->rx_queue) : 0;

    if (rx_queue_len != currentQueueSize) {
        UsbQueueHandle_t new_rx_queue = NULL;
        if (rx_queue_len) {
            new_rx_queue = usb_queue_create(rx_queue_len, 0);
            if(!new_rx_queue){
                TU_LOG1("CDC Queue creation failed.\n");
                return 0;
            }
            if (cdc->rx_queue) {
                size_t copySize = usb_queue_data_waiting(cdc->rx_queue);
                if (copySize > 0) {
                    for(size_t i = 0; i < copySize; i++) {
                        uint8_t ch = 0;
                        usb_queue_data_receive(cdc->rx_queue, &ch, 1, 0);
                        if (!usb_queue_data_send(new_rx_queue, &ch, 1, 0)) {
                            usb_cdc_event_data_t p;
                            p.rx_overflow.dropped_bytes = copySize - i;
                            if (cdc->itf == 0)
                            	usbdev_event_post(USB_CDC_0_EVENTS, USB_CDC_RX_OVERFLOW_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
                            else
                            	usbdev_event_post(USB_CDC_1_EVENTS, USB_CDC_RX_OVERFLOW_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
                            LOG_ERROR(LOG_MOD_USB, "CDC RX Overflow.\n");
                            break;
                        }
                    }    
                }
                usb_queue_delete(cdc->rx_queue);
            }
            cdc->rx_queue = new_rx_queue;
            return rx_queue_len;
        } else {
            if (cdc->rx_queue) {
            	usb_queue_delete(cdc->rx_queue);
                    cdc->rx_queue = NULL;
            }
        }
    }
    return rx_queue_len;
}

bool usb_cdc_begin(usb_cdc *cdc)
{
	assert(cdc);

    if(cdc->tx_lock == NULL) {
    	cdc->tx_lock = xSemaphoreCreateMutex();
    }

    if(cdc->exclusive_lock == NULL) {
    	cdc->exclusive_lock = xSemaphoreCreateMutex();
    }

    // if rx_queue was set before begin(), keep it
    if (!cdc->rx_queue)
    	usb_cdc_set_rx_buffer_size(cdc, 1024); //default if not preset

    if (devices[cdc->itf] !=NULL)
    	devices[cdc->itf] = cdc;

    return true;
}

void usb_cdc_end(usb_cdc *cdc)
{
	assert(cdc);

	if (cdc->connected) {
		cdc->connected = false;
		g_cdc_devices_online--;
	}

    devices[cdc->itf] = NULL;
    usb_cdc_set_rx_buffer_size(cdc, 0);

    if(cdc->tx_lock != NULL) {
        vSemaphoreDelete(cdc->tx_lock);
        cdc->tx_lock = NULL;
    }

    if(cdc->exclusive_lock != NULL) {
        vSemaphoreDelete(cdc->exclusive_lock);
        cdc->exclusive_lock = NULL;
    }

}

void usb_cdc_set_tx_timeout_ms(usb_cdc *cdc, uint32_t timeout)
{
	assert(cdc);

    cdc->tx_timeout_ms = timeout;
}

void usb_cdc_on_unplugged(usb_cdc *cdc)
{
	assert(cdc);

	if(cdc->connected) {
		cdc->connected = false;
    	cdc->dtr = false;
    	cdc->rts = false;
        usb_cdc_event_data_t p;
        if (cdc->itf == 0)
        	usbdev_event_post(USB_CDC_0_EVENTS, USB_CDC_DISCONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        else
        	usbdev_event_post(USB_CDC_1_EVENTS, USB_CDC_DISCONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        g_cdc_devices_online--;
    }
}


enum { CDC_LINE_IDLE, CDC_LINE_1, CDC_LINE_2, CDC_LINE_3 };

void usb_cdc_on_line_state(usb_cdc *cdc, bool _dtr, bool _rts)
{
	assert(cdc);

    static uint8_t lineState = CDC_LINE_IDLE;

    if(cdc->dtr == _dtr && cdc->rts == _rts){
        return; // Skip duplicate events
    }

    sys_event_base_t event_base;
    if (cdc->itf == 0)
    	event_base = USB_CDC_0_EVENTS;
    else
    	event_base = USB_CDC_1_EVENTS;

    cdc->dtr = _dtr;
    cdc->rts = _rts;

    if(cdc->reboot_enable){
        if(!cdc->dtr && cdc->rts){
            if(lineState == CDC_LINE_IDLE){
                lineState++;
                if(cdc->connected){
                	cdc->connected = false;
                    usb_cdc_event_data_t p;
                    g_cdc_devices_online--;
                    if (cdc->itf == 0)
                    	usbdev_event_post(event_base, USB_CDC_DISCONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
                    else
                    	usbdev_event_post(event_base, USB_CDC_DISCONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
                }
            } else {
                lineState = CDC_LINE_IDLE;
            }
        } else if(cdc->dtr && cdc->rts){
            if(lineState == CDC_LINE_1){
                lineState++;
            } else {
                lineState = CDC_LINE_IDLE;
            }
        } else if(cdc->dtr && !cdc->rts){
            if(lineState == CDC_LINE_2){
                lineState++;
            } else {
                lineState = CDC_LINE_IDLE;
            }
        } else if(!cdc->dtr && !cdc->rts){
            if(lineState == CDC_LINE_3){
                //usb_persist_restart(RESTART_BOOTLOADER);
            } else {
                lineState = CDC_LINE_IDLE;
            }
        }
    }
    
    if(lineState == CDC_LINE_IDLE){
        if(cdc->dtr && cdc->rts && !cdc->connected){
        	cdc->connected = true;
        	g_cdc_devices_online++;
            usb_cdc_event_data_t p;
            usbdev_event_post(event_base, USB_CDC_CONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        } else if(!cdc->dtr && cdc->connected){
        	cdc->connected = false;
        	g_cdc_devices_online--;
            usb_cdc_event_data_t p;
            usbdev_event_post(event_base, USB_CDC_DISCONNECTED_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        }
        usb_cdc_event_data_t l;
        l.line_state.dtr = cdc->dtr;
        l.line_state.rts = cdc->rts;
        usbdev_event_post(event_base, USB_CDC_LINE_STATE_EVENT, &l, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
    }

}
void usb_cdc_on_line_coding(usb_cdc *cdc, uint32_t _bit_rate, uint8_t _stop_bits, uint8_t _parity, uint8_t _data_bits)
{
	assert(cdc);

    if(cdc->bit_rate != _bit_rate || cdc->data_bits != _data_bits || cdc->stop_bits != _stop_bits || cdc->parity != _parity){
        // ArduinoIDE sends LineCoding with 1200bps baud to reset the device
        if(cdc->reboot_enable && _bit_rate == 1200){
            //usb_persist_restart(RESTART_BOOTLOADER);
        } else {
        	cdc->bit_rate = _bit_rate;
        	cdc->data_bits = _data_bits;
        	cdc->stop_bits = _stop_bits;
        	cdc->parity = _parity;
            usb_cdc_event_data_t p;
            p.line_coding.bit_rate = cdc->bit_rate;
            p.line_coding.data_bits = cdc->data_bits;
            p.line_coding.stop_bits = cdc->stop_bits;
            p.line_coding.parity = cdc->parity;
            if (cdc->itf == 0)
            	usbdev_event_post(USB_CDC_0_EVENTS, USB_CDC_LINE_CODING_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
            else
            	usbdev_event_post(USB_CDC_1_EVENTS, USB_CDC_LINE_CODING_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);

        }
    }
}

void usb_cdc_on_rx(usb_cdc *cdc)
{
	assert(cdc);

	sys_event_base_t event_base;

	uint8_t *p_rx_buf;

	if (cdc->itf == 0) {
    	event_base = USB_CDC_0_EVENTS;
    	p_rx_buf = &(rx_buf[0][0]);
    } else {
    	event_base = USB_CDC_1_EVENTS;
    	p_rx_buf = &(rx_buf[1][0]);
    }

    usb_cdc_event_data_t p;
    //tinyusb_lock_access(UINT32_MAX);
    uint32_t count = tud_cdc_n_read(cdc->itf, p_rx_buf, CONFIG_TINYUSB_CDC_RX_BUFSIZE);
    //tinyusb_unlock_access();
    if(cdc->rx_queue == NULL) {
    	p.rx_overflow.dropped_bytes = count;
        usbdev_event_post(event_base, USB_CDC_RX_OVERFLOW_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        TU_LOG1("CDC RX Overflow (QUEUE is NULL), count = %u, message waiting %lu\n", count, usb_queue_data_waiting(cdc->rx_queue));
    }

    size_t sent = usb_queue_data_send(cdc->rx_queue, p_rx_buf, count, 100);

    if(sent < count) {
    	p.rx_overflow.dropped_bytes = count - sent;
        usbdev_event_post(event_base, USB_CDC_RX_OVERFLOW_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
        TU_LOG1("CDC RX Overflow, sent = %u, count = %u, message waiting %lu\n", sent, count, usb_queue_data_waiting(cdc->rx_queue));
    }
    if (sent) {
        p.rx.len = sent;
        TU_LOG2("Sending RX event, newly arrived data: %u bytes, queue size is %lu\n", sent, usb_queue_data_waiting(cdc->rx_queue));
        usbdev_event_post(event_base, USB_CDC_RX_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
    }

}

void usb_cdc_on_tx(usb_cdc *cdc)
{
	assert(cdc);

    usb_cdc_event_data_t p;
    if (cdc->itf == 0)
    	usbdev_event_post(USB_CDC_0_EVENTS, USB_CDC_TX_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
    else
    	usbdev_event_post(USB_CDC_1_EVENTS, USB_CDC_TX_EVENT, &p, sizeof(usb_cdc_event_data_t), portMAX_DELAY);
}



void usb_cdc_enable_reboot(usb_cdc *cdc, bool enable)
{
	assert(cdc);

    cdc->reboot_enable = enable;
}

bool usb_cdc_is_reboot_enabled(usb_cdc *cdc)
{
	assert(cdc);

    return cdc->reboot_enable;
}


int usb_cdc_get_device_itf(usb_cdc *cdc)
{
   if (cdc == NULL)
	   return -1;

   return cdc->itf;
}

int usb_cdc_available(usb_cdc *cdc)
{
	assert(cdc);

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->rx_queue == NULL){
        return -1;
    }

    return usb_queue_data_waiting(cdc->rx_queue);
}

int usb_cdc_read_byte(usb_cdc *cdc, uint8_t *byte)
{
	assert(cdc);
	assert(byte);

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->rx_queue == NULL){
        return 0;
    }

    TU_LOG2("Reading from CDC event queue size is %lu\n", usb_queue_data_waiting(cdc->rx_queue));


    if(usb_queue_data_receive(cdc->rx_queue, byte, 1, 0)) {
        return 1;
    }

    return 0;
}

size_t usb_cdc_read_bytes(usb_cdc *cdc, uint8_t *buffer, size_t size)
{
	assert(cdc);

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->rx_queue == NULL){
        return -1;
    }

    return usb_queue_data_receive(cdc->rx_queue, buffer, size, 0);
}


/**
 * @brief	Blocking Read Operation.
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   buffer OUT -- Pointer to the buffer which will held the read values on a successful read operation completion
 * @param   size IN -- Number of bytes to read
 * @param   timeout_ms IN -- timeout for blocking operation
 * @return	Number of bytes read (Returned size is less or equal to the request size)
 */
size_t usb_cdc_read_bytes_blocking(usb_cdc *cdc, uint8_t *buffer, size_t size, int timeout_ms)
{
	assert(cdc);
	uint32_t timeout_in_ticks = timeout_ms / portTICK_PERIOD_MS;
	return usb_queue_data_receive(cdc->rx_queue, buffer, size, timeout_in_ticks);
}


void usb_cdc_flush(usb_cdc *cdc)
{
	assert(cdc);

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->tx_lock == NULL || !tud_cdc_n_connected(cdc->itf)){
        return;
    }

    if(xSemaphoreTake(cdc->tx_lock, cdc->tx_timeout_ms / portTICK_PERIOD_MS) != pdPASS){
        return;
    }

    tud_cdc_n_write_flush(cdc->itf);

    xSemaphoreGive(cdc->tx_lock);
}

size_t usb_cdc_available_for_write(usb_cdc *cdc)
{
	assert(cdc);

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->tx_lock == NULL || !tud_cdc_n_connected(cdc->itf)){
        return 0;
    }
    if(xSemaphoreTake(cdc->tx_lock, cdc->tx_timeout_ms / portTICK_PERIOD_MS) != pdPASS){
        return 0;
    }
    size_t a = tud_cdc_n_write_available(cdc->itf);
    xSemaphoreGive(cdc->tx_lock);
    return a;
}
extern uint8_t g_usb_device_task_priority;

size_t usb_cdc_write_bytes(usb_cdc *cdc, const uint8_t *buffer, size_t size)
{
	assert(cdc);

	int retry = 0;

    if(cdc->itf >= MAX_USB_CDC_DEVICES || cdc->tx_lock == NULL || buffer == NULL || size == 0 || !tud_cdc_n_connected(cdc->itf)){
        return 0;
    }
    if(xSemaphoreTake(cdc->tx_lock, cdc->tx_timeout_ms / portTICK_PERIOD_MS) != pdPASS){
       return 0;
    }

    usb_device_data_t *p_usb_dev =  usbdev_get_device();
    p_usb_dev->_write_pending = 1;
    if(tinyusb_lock_access(cdc->tx_timeout_ms) < 0) {
    	xSemaphoreGive(cdc->tx_lock);
    	p_usb_dev->_write_pending = 0;
    	return 0;
    }

    size_t to_send = size, so_far = 0;
    while(to_send){
        if(!tud_cdc_n_connected(cdc->itf)){
            size = so_far;
            break;
        }

        size_t space = tud_cdc_n_write_available(cdc->itf);

        if(!space){
        	//vTaskDelay(1);
            //tud_cdc_n_write_flush(cdc->itf);
        	tud_task_ext(retry ,false);
            tud_cdc_n_write_flush(cdc->itf);
            retry++;
            if (retry >= 50)
            	break;
            continue;
        }

        retry = 0;
        if(space > to_send){
            space = to_send;
        }

        TU_LOG3("%s [1] Space=%u, to_send=%u, so_far=%u\n", __func__, space, to_send,so_far);

        size_t sent = tud_cdc_n_write(cdc->itf, buffer+so_far, space);
        tud_task_ext(0,false);
        if(sent){
            so_far += sent;
            to_send -= sent;
            tud_cdc_n_write_flush(cdc->itf);
        } else {
            size = so_far;
            break;
        }

        TU_LOG3("%s [2] Space=%u, to_send=%u, sent=%u,so_far=%u\n", __func__, space, to_send,sent,so_far);
    }

    p_usb_dev->_write_pending = 0;
    tinyusb_unlock_access();
    xSemaphoreGive(cdc->tx_lock);

    return size;
}


size_t usb_cdc_write_string(usb_cdc *cdc, const char *str)
{
	return usb_cdc_write_bytes(cdc, (const uint8_t*)str, strlen(str));
}

size_t usb_cdc_write_string_len(usb_cdc *cdc, const char *str, const uint32_t size)
{
	return usb_cdc_write_bytes(cdc, (const uint8_t*)str, size);
}

size_t usb_cdc_write_uint32_le(usb_cdc *cdc, uint32_t n)
{
    uint8_t bytes[4];

    bytes[0] = (uint8_t)(n >>  0);
    bytes[1] = (uint8_t)(n >>  8);
    bytes[2] = (uint8_t)(n >> 16);
    bytes[3] = (uint8_t)(n >> 24);

    return usb_cdc_write_bytes(cdc, bytes, 4);
}

size_t usb_cdc_write_uint32_be(usb_cdc *cdc, uint32_t n)
{
    uint8_t bytes[4];

    bytes[0] = (uint8_t)(n >> 24);
    bytes[1] = (uint8_t)(n >> 16);
    bytes[2] = (uint8_t)(n >>  8);
    bytes[3] = (uint8_t)(n >>  0);

    return usb_cdc_write_bytes(cdc, bytes, 4);
}

size_t usb_cdc_write_int32_le(usb_cdc *cdc, int32_t n)
{
    uint8_t bytes[4];

    bytes[0] = (uint8_t)(n >>  0);
    bytes[1] = (uint8_t)(n >>  8);
    bytes[2] = (uint8_t)(n >> 16);
    bytes[3] = (uint8_t)(n >> 24);

    return usb_cdc_write_bytes(cdc, bytes, 4);
}

size_t usb_cdc_write_int32_be(usb_cdc *cdc, int32_t n)
{
    uint8_t bytes[4];

    bytes[0] = (uint8_t)(n >> 24);
    bytes[1] = (uint8_t)(n >> 16);
    bytes[2] = (uint8_t)(n >>  8);
    bytes[3] = (uint8_t)(n >>  0);

    return usb_cdc_write_bytes(cdc, bytes, 4);
}

size_t usb_cdc_write_uint16_le(usb_cdc *cdc, uint16_t n)
{
    uint8_t bytes[2];

    bytes[0] = (uint8_t)(n >>  0);
    bytes[1] = (uint8_t)(n >>  8);

    return usb_cdc_write_bytes(cdc, bytes, 2);
}

size_t usb_cdc_write_uint16_be(usb_cdc *cdc, uint16_t n)
{
    uint8_t bytes[2];

    bytes[0] = (uint8_t)(n >>  8);
    bytes[1] = (uint8_t)(n >>  0);

    return usb_cdc_write_bytes(cdc, bytes, 2);
}

size_t usb_cdc_write_int16_le(usb_cdc *cdc, int16_t n)
{
    uint8_t bytes[2];

    bytes[0] = (uint8_t)(n >>  0);
    bytes[1] = (uint8_t)(n >>  8);

    return usb_cdc_write_bytes(cdc, bytes, 2);
}

size_t usb_cdc_write_int16_be(usb_cdc *cdc, int16_t n)
{
    uint8_t bytes[2];

    bytes[0] = (uint8_t)(n >>  8);
    bytes[1] = (uint8_t)(n >>  0);

    return usb_cdc_write_bytes(cdc, bytes, 2);
}


size_t usb_cdc_write_byte(usb_cdc *cdc, uint8_t n)
{
    return usb_cdc_write_bytes(cdc, &n, 1);
}


uint32_t usb_cdc_baudrate(usb_cdc *cdc)
{
	assert(cdc);

    return cdc->bit_rate;
}


bool usb_cdc_is_online(usb_cdc *cdc)
{
	if(cdc == NULL)
		return false;

	if(cdc->itf >= MAX_USB_CDC_DEVICES){
        return false;
    }
    return cdc->connected;
}

bool usb_cdc_any_device_online()
{
	return (g_cdc_devices_online > 0) ? true: false;
}

void usb_cdc_set_performance_mode(usb_cdc_performance_mode_t mode)
{
    usb_device_data_t *p_usb_dev =  usbdev_get_device();

    switch (mode){
      case USB_CDC_PERFORMANCE_MODE_LOW:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Low\r\n");
    	  p_usb_dev->_tud_task_wait_time = 100;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;
      case USB_CDC_PERFORMANCE_MODE_NORMAL:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Normal\r\n");
    	  p_usb_dev->_tud_task_wait_time = 20;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;
      case USB_CDC_PERFORMANCE_MODE_DEV_READ_ONLY:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Read Only\r\n");
    	  p_usb_dev->_tud_task_wait_time = 100;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;
      case USB_CDC_PERFORMANCE_MODE_DEV_WRITE_HIGH:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Write High Performance\r\n");
    	  p_usb_dev->_tud_task_wait_time = 1;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;
      case USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_NORMAL:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Write Normal Performance\r\n");
    	  p_usb_dev->_tud_task_wait_time = 10;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;
      case USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Read/Write High Performance\r\n");
    	  p_usb_dev->_tud_task_wait_time = 1;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = mode;
        break;

      default:
    	  LOG_INFO(LOG_MOD_USB, "USB CDC Performance Mode: Normal\r\n");
    	  p_usb_dev->_tud_task_wait_time = 20;
    	  p_usb_dev->_tud_task_sleep_time = 1;
    	  p_usb_dev->_performance_mode = USB_CDC_PERFORMANCE_MODE_NORMAL;
    	  break;
    }

}

usb_cdc_performance_mode_t usb_cdc_get_performance_mode()
{
    usb_device_data_t *p_usb_dev =  usbdev_get_device();
    return p_usb_dev->_performance_mode;
}
