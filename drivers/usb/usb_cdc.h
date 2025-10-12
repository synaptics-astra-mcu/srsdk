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
 * @file	usb_cdc.h
 *
 * @brief	This file contains PUBLIC API, exported definitions, variable and function declarations
 * 		 	of the USB CDC driver
 *
 * @details
 */

#ifndef _USB_CDC_H_
#define _USB_CDC_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <inttypes.h>
#include <stdint.h>
#include "dev_common.h"
#include "sys_event.h"

//***************************** Type definitions *******************************

SYS_EVENT_DECLARE_BASE(USB_CDC_0_EVENTS);
SYS_EVENT_DECLARE_BASE(USB_CDC_1_EVENTS);

typedef enum {
    USB_CDC_ANY_EVENT = SYS_EVENT_ANY_ID,
    USB_CDC_CONNECTED_EVENT = 0,
    USB_CDC_DISCONNECTED_EVENT,
    USB_CDC_LINE_STATE_EVENT,
    USB_CDC_LINE_CODING_EVENT,
    USB_CDC_RX_EVENT,
    USB_CDC_TX_EVENT,
    USB_CDC_RX_OVERFLOW_EVENT,
    USB_CDC_MAX_EVENT,
} usb_cdc_event_t;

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
} usb_cdc_event_data_t;


typedef enum {
    USB_CDC_PERFORMANCE_MODE_LOW = 0,
    USB_CDC_PERFORMANCE_MODE_NORMAL,
    USB_CDC_PERFORMANCE_MODE_DEV_READ_ONLY,
    USB_CDC_PERFORMANCE_MODE_DEV_WRITE_HIGH,
    USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_NORMAL,
    USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH,
} usb_cdc_performance_mode_t;


struct usb_cdc;

typedef struct usb_cdc usb_cdc;

typedef void (*usb_cdc_event_handler_t)(usb_cdc *cdc, usb_cdc_event_t event, usb_cdc_event_data_t *data);


//*************************** Function Declarations ****************************

/**
 * @brief	Get USB CDC Device Handler
 * @param   itf IN -- Interface index
 * @return	Pointer (handler) to the USB CDC Device / NULL if index is out of range
 */
usb_cdc *usb_cdc_get_device(uint8_t itf);

/**
 * @brief	Get Device Interface number (port number)
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	Interface number (port number), -1 in a case of failure
 */
int usb_cdc_get_device_itf(usb_cdc *cdc);

/**
 * @brief	Register event processing callback in USB CDC Device Event Loop
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   callback IN -- Sys Event Callback
 */
void usb_cdc_on_event(usb_cdc *cdc, sys_event_handler_t callback);

/**
 * @brief	Register event processing callback for specific Event in USB CDC Device Event Loop
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   event IN -- Usb CDC Event to get callback
 * @param   callback IN -- Sys Event Callback
 */
void usb_cdc_on_event_ex(usb_cdc *cdc, usb_cdc_event_t event, sys_event_handler_t callback);


bool usb_cdc_is_connected(usb_cdc *cdc);

/**
 * @brief	Query if CDC USB Device is started and Connected (plugged and connected via terminal for example)
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	true if plugged and connected, false if not
 */
bool usb_cdc_is_online(usb_cdc *cdc);

/**
 * @brief	Query if any CDC USB Device is started and Connected (plugged and connected via terminal for example)
 * @return	true if plugged and connected, false if not
 */
bool usb_cdc_any_device_online();

/**
 * @brief	Get USB CDC Device Baudrate
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	USB CDC Device Baudrate
 */
uint32_t usb_cdc_baudrate(usb_cdc *cdc);


void usb_cdc_lock_exclusive(usb_cdc *cdc);
void usb_cdc_unlock_exclusive(usb_cdc *cdc);
void usb_cdc_is_exclusive_locked(usb_cdc *cdc);

/**
 * @brief	Set USB CDC RX Buffer Size (RX Queue Length)
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   rx_queue_len IN -- RX Queue Length
 * @return	Updated USB CDC RX Queue size
 * @note    If the updated queue size is smaller than previous queue size, RX overflow will occur,
 *          Clients registered on USB CDC Event loop will get the message
 */
size_t usb_cdc_set_rx_buffer_size(usb_cdc *cdc, size_t rx_queue_len);

/**
 * @brief	Get number of bytes held in RX queue and available for immediate read
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	Number of bytes available for immediate read
 */
int usb_cdc_available(usb_cdc *cdc);

/**
 * @brief	Read one byte of data
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   byte OUT -- Pointer to the byte which will held the read value on a successful read operation completion
 * @return	In a case of success 1, otherwise 0
 */
int usb_cdc_read_byte(usb_cdc *cdc, uint8_t *byte);

/**
 * @brief	Non blocking Read Operation. Reads data from RX Queue.
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   buffer OUT -- Pointer to the buffer which will held the read values on a successful read operation completion
 * @param   size IN -- Number of bytes to read
 * @return	Number of bytes read from RX Queue (Returned size is less or equal to the request size)
 */
size_t usb_cdc_read_bytes(usb_cdc *cdc, uint8_t *buffer, size_t size);


/**
 * @brief	Blocking Read Operation.
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   buffer OUT -- Pointer to the buffer which will held the read values on a successful read operation completion
 * @param   size IN -- Number of bytes to read
 * @param   timeout_ms IN -- timeout for blocking operation
 * @return	Number of bytes read (Returned size is less or equal to the request size)
 */
size_t usb_cdc_read_bytes_blocking(usb_cdc *cdc, uint8_t *buffer, size_t size, int timeout_ms);


/**
 * @brief	Set TX timeout in ms for write operation
 *          Sets the max timeout write operation can block
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   timeout IN -- timeout in ms allowed to write operation to block
 */
void usb_cdc_set_tx_timeout_ms(usb_cdc *cdc, uint32_t timeout);

/**
 * @brief	Get number of bytes available in a TX buffer
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	Number of bytes available in TX buffer
 */
size_t usb_cdc_available_for_write(usb_cdc *cdc);


/**
 * @brief	Write buffer of bytes
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   buffer IN -- Pointer to the buffer which contains data to write
 * @param   size IN -- Number of bytes to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_bytes(usb_cdc *cdc, const uint8_t *buffer, size_t size);

/**
 * @brief	Write string
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   str IN -- Pointer to string to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_string(usb_cdc *cdc, const char *str);

/**
 * @brief	Write string
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   str IN -- Pointer to string to write
 * @param   size IN -- Size of the string
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_string_len(usb_cdc *cdc, const char *str, const uint32_t size);

/**
 * @brief	Write Uint32 value (little endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_uint32_le(usb_cdc *cdc, uint32_t n);

/**
 * @brief	Write Uint32 value (big endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_uint32_be(usb_cdc *cdc, uint32_t n);

/**
 * @brief	Write int32 value (little endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_int32_le(usb_cdc *cdc, int32_t n);

/**
 * @brief	Write int32 value (big endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_int32_be(usb_cdc *cdc, int32_t n);

/**
 * @brief	Write uint16 value (little endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_uint16_le(usb_cdc *cdc, uint16_t n);

/**
 * @brief	Write uint16 value (big endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_uint16_be(usb_cdc *cdc, uint16_t n);

/**
 * @brief	Write int16 value (little endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */

size_t usb_cdc_write_int16_le(usb_cdc *cdc, int16_t n);

/**
 * @brief	Write int16 value (big endian)
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_int16_be(usb_cdc *cdc, int16_t n);

/**
 * @brief	Write byte
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @param   n IN -- value to write
 * @return	Number of bytes actually written (Written size is less or equal to the request size)
 */
size_t usb_cdc_write_byte(usb_cdc *cdc, uint8_t n);

/**
 * @brief	Flush USB CDC TX buffer
 *          The function can block up to max timeout time that is set via usb_cdc_set_tx_timeout_ms
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 */
void usb_cdc_flush(usb_cdc *cdc);

/**
 * @brief	Set USB CDC Performance mode
 *          The mode effect CPU usage and read write latency and speed
 * @param   mode IN -- Performance Mode
 */
void usb_cdc_set_performance_mode(usb_cdc_performance_mode_t mode);

/**
 * @brief	Get USB CDC Performance mode
 *
 */
usb_cdc_performance_mode_t usb_cdc_get_performance_mode();

#ifdef __cplusplus
}
#endif

#endif	// _USB_CDC_H_
