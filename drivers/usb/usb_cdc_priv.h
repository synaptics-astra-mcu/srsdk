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
 * @file	usb_cdc_priv.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the USB PHY driver
 *
 * @details
 */

#ifndef _USB_CDC_PRIV_H_
#define _USB_CDC_PRIV_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include <inttypes.h>
#include <stdint.h>
#include "dev_common.h"
#include "sys_event.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "usb_cdc.h"
#include "usb_queue.h"

//***************************** Type definitions *******************************

typedef void (*usb_cdc_event_handler_t)(usb_cdc *cdc, usb_cdc_event_t event, usb_cdc_event_data_t *data);

struct usb_cdc {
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

//*************************** Function Declarations ****************************

/**
 * @brief	Create USB CDC Device
 * @param   itf IN -- Interface (port) index
 * @return	cdc OUT Pointer to USB CDC Device
 */
usb_cdc *usb_cdc_create(uint8_t itf);

/**
 * @brief	Destroy USB CDC Device
 * @param	cdc IN --  Pointer to USB CDC Device
 */
void usb_cdc_destroy(usb_cdc *cdc);

/**
 * @brief	Start USB CDC Device
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	True if succeed, false otherwise.
 * @note usb_cdc_create() should be called prior to usb_cdc_begin
 */
bool usb_cdc_begin(usb_cdc *cdc);

/**
 * @brief	Stop USB CDC Device
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 */
void usb_cdc_end(usb_cdc *cdc);

/**
 * @brief	Set whether  USB CDC Device supports reboot command receive (command received via predefined low baudrate)
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 */
void usb_cdc_enable_reboot(usb_cdc *cdc, bool enable);


/**
 * @brief	Query whether  USB CDC Device supports reboot command receive (command received via predefined low baudrate)
 * @param   cdc IN -- Pointer (handler) to the USB CDC Device
 * @return	True if reboot is supported, false otherwise.
 */
bool usb_cdc_is_reboot_enabled(usb_cdc *cdc);


#ifdef __cplusplus
}
#endif

#endif	// _USB_CDC_PRIV_H_
