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
 * @file	usb_dev.h
 *
 * @brief	This file contains PUBLIC API, exported definitions, variable and function declarations
 * 		 	of the USB DEV driver
 *d
 * @details
 */
#ifndef USB_DEV_H
#define USB_DEV_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include "sys_event.h"

//***************************** Type definitions *******************************

SYS_EVENT_DECLARE_BASE(USB_EVENTS);

typedef enum {
    USB_ANY_EVENT = SYS_EVENT_ANY_ID,
    USB_STARTED_EVENT = 0,
    USB_STOPPED_EVENT,
    USB_SUSPEND_EVENT,
    USB_RESUME_EVENT,
    USB_MAX_EVENT,
} usb_event_t;

typedef union {
    struct {
        bool remote_wakeup_en;
    } suspend;
} usb_event_data_t;

struct usb_device_data_t;

typedef struct usb_device_data_t usb_device_data_t;

//*************************** Function Declarations ****************************

/**
 * @brief	Get USB Device Handler
 * @return	Pointer (handler) to the USB Device
  */
usb_device_data_t * usbdev_get_device();

/**
 * @brief	Query if USB Device is started and Connected (plugged)
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	true if started and plugged, false if not
 */
bool usbdev_is_online(usb_device_data_t *p);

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
 * @brief	Get USB Device Vendor ID
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Device Vendor ID
 */
uint16_t usbdev_get_VID(usb_device_data_t *p);

/**
 * @brief	Get USB Device Product ID (PID)
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Device Product ID (PID)
 */
uint16_t usbdev_get_PID(usb_device_data_t *pid);

/**
 * @brief	Get USB Device Firmware Version
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Device Firmware Version
 */
uint16_t usbdev_get_firmware_version(usb_device_data_t *p);

/**
 * @brief	Get USB Version (BCD)
 * 			USB Version specified USB Specification Release Number in Binary-Coded Decimal
 * 			This field identifies the release of the USB Specification with which the device
 * 			and its descriptors are compliant.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Version
 */
uint16_t usbdev_get_usb_version(usb_device_data_t *p);

/**
 * @brief	Get USB Device Power (ma)
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Device Power
 */
uint16_t usbdev_get_usb_power(usb_device_data_t *p);

/**
 * @brief	Get USB Class
 * 			Class code (assigned by the USB-IF).
 * 			(AUDIO, CDC, HID, MSC, VIDEO, MISC, VENDOR_SPECIFIC, ...)
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Class
 */
uint8_t usbdev_get_usb_class(usb_device_data_t *p);

/**
 * @brief	Get USB Sub Class
 * 			Sub Class code (assigned by the USB-IF).
 *          These codes are qualified by the value of the Device Class field.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Sub Class
 */
uint8_t usbdev_get_usb_subclass(usb_device_data_t *p);


/**
 * @brief	Get USB Protocol Code
 * 			Protocol code (assigned by the USB-IF).
 *          These codes are qualified by the value of the Device Class and Sub Class fields.
 *          If a device supports class-specific protocols on a device basis as opposed to an interface basis,
 *          this code identifies the protocols that the device uses as defined by the specification of the device class.
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Protocol Code
 */
uint8_t usbdev_get_usb_protocol(usb_device_data_t *p);

/**
 * @brief	Get USB Device Attributes
 * 			Example for attributes: Self Powered, Remote Wakeup
 * @param   p IN -- Pointer (handler) to the USB Devices
 * @return	USB Device Attributes
 */
uint8_t usbdev_get_usb_attributes(usb_device_data_t *p);

/**
 * @brief	Get USB Device Product Name
 * @return	USB Device Product Name
 */
const char *usbdev_get_product_name(usb_device_data_t *p);

/**
 * @brief	Get USB Device Manufacturer Name
 * @return	USB Device Manufacturer Name
 */
const char *usbdev_get_manufacturer_name(usb_device_data_t *p);

/**
 * @brief	Get USB Device Serial Number
 * @param   p IN -- Pointer (handler) to the USB Device
 * @return	USB Device Serial Number
 */
const char *usbdev_get_serial_number(usb_device_data_t *p);

/**
 * Enable pull-up resistor on D+ D-
 */
void usbdev_connect();

/**
 * Disable pull-up resistor on D+ D-
 */
void usbdev_disconnect();


#ifdef __cplusplus
}
#endif

#endif /* USB_DEV_H */
