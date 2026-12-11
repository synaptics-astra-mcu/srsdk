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
 * @file	usb_dev_priv.h
 *
 * @brief	This file contains exported definitions, variable and Private API function declarations
 * 		 	of the USB Device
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

#ifndef USB_DEV_PRIV_H
#define USB_DEV_PRIV_H
//****************************** Include files *********************************

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>
#include <stdbool.h>
#include "sys_event.h"
#include "usb_dev.h"
#include "usb_cdc.h"

//***************************** Type definitions *******************************

struct usb_device_data_t {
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

        bool _started;
        uint8_t _write_pending;
        uint32_t _tud_task_wait_time;
        uint32_t _tud_task_sleep_time;
        usb_cdc_performance_mode_t _performance_mode;

};


//*************************** Function Declarations ****************************

/**
 * @brief	Initialize USB Device
 * @param   p OUT -- Pointer (handler) to the USB Device Configuration. (will be filled with preconfigured data)
 * @param   task_stack_size IN -- task size of USB Event Loop
 * @param   event_task_priority IN --USB Event Loop task priority
 * @param   x_event_loop_stack_buffer IN -- Pointer to the buffer of USB Event Loop (in a case of static allocation)
 * @param   x_event_loop_task IN -- Pointer to the task config (in a case of static allocation)
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before the call to usbdev_begin
 */

#ifdef SYS_EVENT_LOOP_TASK_STATIC
fw_err_t usbdev_init_device_data(usb_device_data_t *p, size_t event_loop_task_stack_size,
		                          StackType_t  *x_event_loop_stack_buffer, StaticTask_t  *x_event_loop_task,
								  uint8_t event_loop_task_priority);
#else
fw_err_t usbdev_init_device_data(usb_device_data_t *p, size_t event_loop_task_stack_size, uint8_t event_loop_task_priority);

#endif


/**
 * @brief	Start USB Device
 *			Function initializes tinyusb stack
 * @param   p IN -- Pointer (handler) to the USB Device Configuration
 * @return	True if succeed, false otherwise.
 */
bool usbdev_begin(usb_device_data_t *p);

/**
 * @brief	Register event processing callback in USB Device Event Loop
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   callback IN -- Sys Event Callback
 */
void usbdev_on_event(usb_device_data_t *p, sys_event_handler_t callback);

/**
 * @brief	Register event processing callback for specific Event in USB Device Event Loop
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   event IN -- Usb Event to get callback
 * @param   callback IN -- Sys Event Callback
 */
void usbdev_on_event_ex(usb_device_data_t *p, usb_event_t event, sys_event_handler_t callback);

/**
 * @brief	Stop USB Device
 *          USB Event handle loop will be stopped
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	True if succeed, false otherwise.
 */
void usbdev_end(usb_device_data_t *p);

/**
 * @brief	Set USB Device Vendor ID
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   v IN -- Vendor ID
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_VID(usb_device_data_t *p, uint16_t v);

/**
 * @brief	Set USB Device Product ID
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   pid IN -- Product ID
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_PID(usb_device_data_t *p, uint16_t pid);

/**
 * @brief	Set USB Device Firmware Version
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   version IN -- Firmware Version
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_firmware_version(usb_device_data_t *p, uint16_t version);

/**
 * @brief	Set USB Version (BCD)
 * 			USB Version specified USB Specification Release Number in Binary-Coded Decimal
 * 			This field identifies the release of the USB Specification with which the device
 * 			and its descriptors are compliant.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   version IN -- USB Version
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_version(usb_device_data_t *p, uint16_t version);

/**
 * @brief	Set USB Device Power in ma
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   ma IN -- USB Device Power
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_power(usb_device_data_t *p, uint16_t mA);

/**
 * @brief	Set USB Class
 * 			Class code (assigned by the USB-IF).
 * 			(AUDIO, CDC, HID, MSC, VIDEO, MISC, VENDOR_SPECIFIC, ...)
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   _class IN -- USB Class
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_class(usb_device_data_t *p, uint8_t _class);

/**
 * @brief	Set USB Sub Class
 * 			Sub Class code (assigned by the USB-IF).
 *          These codes are qualified by the value of the Device Class field.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   subclass IN -- USB Sub Class
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_subclass(usb_device_data_t *p, uint8_t subClass);


/**
 * @brief	Set USB Protocol Code
 * 			Protocol code (assigned by the USB-IF).
 *          These codes are qualified by the value of the Device Class and Sub Class fields.
 *          If a device supports class-specific protocols on a device basis as opposed to an interface basis,
 *          this code identifies the protocols that the device uses as defined by the specification of the device class.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   protocol IN -- USB Protocol Code
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_protocol(usb_device_data_t *p, uint8_t protocol);

/**
 * @brief	Set USB Device Attributes
 * 			Example for attributes: Self Powered, Remote Wakeup
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   attr IN -- USB Attributes
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_usb_attributes(usb_device_data_t *p, uint8_t attr);

/**
 * @brief	Set USB Product Name
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   name IN -- USB Product Name
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_product_name(usb_device_data_t *p, const char *name);

/**
 * @brief	Set USB Manufacturer Name
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   name IN -- USB Manufacturer Name
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_manufacturer_name(usb_device_data_t *p, const char *name);

/**
 * @brief	Set USB Serial Number
 * @param   p IN -- Pointer (handler) to the USB Device
 * @param   name IN -- USB Serial Number
 * @return	True if succeed, false otherwise.
 * @note    Function should be called before USB Device is started (before the call to usbdev_begin)
 */
bool usbdev_set_serial_number(usb_device_data_t *p, const char *name);

#ifdef __cplusplus
}
#endif


#endif /* USB_DEV_PRIV_H */
