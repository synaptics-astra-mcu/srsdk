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
 * @file	tinyusb_device.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the USB HAL implemented above tinyusb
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
 * limitations under the License.
*/

#ifndef _TINYUSB_DEVICE_H_
#define _TINYUSB_DEVICE_H_

#include "fw_error.h"
#include <stdint.h>


#ifdef __cplusplus
extern "C" {
#endif

#include "tusb.h"

//***************************** Type definitions *******************************

typedef struct {
        uint16_t vid;
        uint16_t pid;
        const char * product_name;
        const char * manufacturer_name;
        const char * serial_number;
        uint16_t fw_version;
        
        uint16_t usb_version;
        uint8_t usb_class;
        uint8_t usb_subclass;
        uint8_t usb_protocol;
        uint8_t usb_attributes;
        uint16_t usb_power_ma;
} tinyusb_device_config_t;

fw_err_t tinyusb_init(tinyusb_device_config_t *config);

// The following definitions and functions are to be used only by the drivers
typedef enum {
    USB_INTERFACE_MSC,
    USB_INTERFACE_DFU,
    USB_INTERFACE_HID,
    USB_INTERFACE_VENDOR,
    USB_INTERFACE_CDC_0,
	USB_INTERFACE_CDC_1,
    USB_INTERFACE_MIDI,
    USB_INTERFACE_CUSTOM,
    USB_INTERFACE_MAX
} tinyusb_interface_t;

typedef uint16_t (*tinyusb_descriptor_cb_t)(uint8_t * dst, uint8_t * itf);

//*************************** Function Declarations ****************************

/**
 * @brief	Enable TinyUSB interface
 *          Should be called for each interface (MSC, CDC, ....)
 * @param   interface IN -- Interface type (MSC, CDC, ...)
 * @param   descriptor_len IN -- Length of USB descriptor (TinyUSB dedicated defines such as TUD_CDC_DESC_LEN can be  used)
 * @param   cb IN -- callback function that will fill descriptor buffer
 * @return	FW_OK if succeed, FW_ERR code otherwise.
 */
fw_err_t tinyusb_enable_interface(tinyusb_interface_t interface, uint16_t descriptor_len, tinyusb_descriptor_cb_t cb);

/**
 * @brief	Add string to descriptors string DB
 * @param   str IN -- Pointer to string buffer
 * @return	Index of the descriptor string if succeed, -1 otherwise.
 */
uint8_t tinyusb_add_string_descriptor(const char * str);

/**
 * @brief	Reserve full duplex endpoint (IN AND OUT)
 * @return	Endpoint index if available, 0 otherwise.
 */
uint8_t tinyusb_get_free_duplex_endpoint(void);

/**
 * @brief	Reserve IN endpoint
 * @return	Endpoint index if available, 0 otherwise.
 */
uint8_t tinyusb_get_free_in_endpoint(void);

/**
 * @brief	Reserve OUT endpoint
 * @return	Endpoint index if available, 0 otherwise.
 */
uint8_t tinyusb_get_free_out_endpoint(void);

/**
 * @brief	Take mutex for TinyUSB access.
 *          When mutex is taken tud_task should be called to avoid starvation
 * @param	timeout timeout in milliseconds, negative value means wait forever.
 * @return	0 on success, -1 otherwise.
 */
int tinyusb_lock_access(int timeout);

/**
 * @brief	Release mutex for TinyUSB access
 */
void tinyusb_unlock_access();

/**
 * @brief	Stop the TinyUSB stack and wait until teardown is complete.
 * @details	This API is synchronous. It returns only after the USB task has
 *          completed stack disconnect/deinitialization or timeout is reached.
 * @return	FW_OK on success, FW_ERR_TIMEOUT if shutdown did not complete in time,
 *          FW_ERR_INVALID_STATE if called from an invalid context.
 */
fw_err_t tinyusb_stop(void);

/**
 * @brief	Free the allocated TinyUSB configuration descriptor buffer.
 */
void tinyusb_reset_config_descriptor(void);

/**
 * @brief	Reset the enabled-interface mask tracked by the TinyUSB HAL.
 */
void tinyusb_reset_loaded_interfaces_mask(void);

/**
 * @brief	Reset the enabled-interface count tracked by the TinyUSB HAL.
 */
void tinyusb_reset_loaded_interfaces_num(void);

/**
 * @brief	Clear the registered descriptor callback table.
 */
void tinyusb_reset_loaded_interfaces_callbacks(void);

/**
 * @brief	Reset the tracked TinyUSB endpoint reservations.
 */
void tinyusb_reset_reserved_endpoints(void);

/**
 * @brief	Reset the string descriptor table to its built-in base entries.
 */
void tinyusb_reset_string_descriptors(void);

/**
 * @brief	Clear the reusable product/manufacturer/serial string buffers.
 */
void tinyusb_reset_device_strings(void);

/**
 * @brief	Delete the TinyUSB access mutex and clear its handle.
 */
void tinyusb_reset_access_lock(void);

#ifdef __cplusplus
}
#endif

#endif /* _TINYUSB_DEVICE_H_ */
