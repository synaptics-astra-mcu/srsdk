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
 * @file	usb.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the USB driver
 *
d * @details
 */

#ifndef _USB_H_
#define _USB_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"

//**************************** Macro definitions *******************************

#define ARM_USB_DRV_VERSION						ARM_DRIVER_VERSION_MAJOR_MINOR(0, 1)	///< driver version

/// Additional event types
#define USB_EVENT_UNKNOWN_ERROR					(1UL << 20) 	///< unknown error

/// Additional error codes
#define USB_ERROR_NOT_INITIALIZED				(ARM_DRIVER_ERROR_SPECIFIC - 20)		///< USB instance was not initialized
#define USB_ERROR_NOT_CONNECTED					(ARM_DRIVER_ERROR_SPECIFIC - 21)		///< USB cable is not connected

#define USB_DEFAULT_DEVICE_TASK_PRIORITY		28
#define USB_DEFAULT_DEVICE_STACK_SIZE			(12*configMINIMAL_STACK_SIZE)
#define USB_DEFAULT_DEVICE_STACK_SIZE_DBG		((12*configMINIMAL_STACK_SIZE) * 2)

#define USB_DEFAULT_EVENT_LOOP_STACK_SIZE		(4*configMINIMAL_STACK_SIZE)
#define USB_DEFAULT_EVENT_LOOP_TASK_PRIORITY	29

//***************************** Type definitions *******************************

typedef enum {
	USB_APP_EVENT_STARTED = 0,
	USB_APP_EVENT_STOPPED,
	USB_APP_EVENT_SUSPEND,
	USB_APP_EVENT_RESUME,
	USB_APP_EVENT_MAX,
} usb_app_event_t;

typedef union {
	struct {
		bool remote_wakeup_en;
	} suspend;
} usb_app_event_data_t;

typedef void (*usb_app_event_handler_t)(void *arg, usb_app_event_t event, const usb_app_event_data_t *event_data);

/**
 * @brief Access structure of USB driver auxiliary functions (in addition to CMSIS API functions)
 */

/**
 * @brief Structure containing pointers to all USB driver (single instance) API functions
 */

//*************************** Variable Declarations ****************************

/**
 * @brief USBx instance handles to access functions
 */

//*************************** Function Declarations ****************************

/**
 * @brief	Initialize all supported USB instances
 * @return	success/failure code
 * @note	@b MUST be called during system initialization
 */
int32_t usb_all_install(void);

/**
 * @brief	Uninitialize all supported USB instances
 * @return	success/failure code
 * @note	@b MUST be called during system deinitialization
 */
int32_t usb_all_uninstall(void);

/**
 * @brief	Returns the TinyUSB version used
 * @return	none
 */
void get_usb_version(void);

/**
 * @brief	Register an application-level USB event callback
 * @param   callback IN -- application callback for USB lifecycle events
 * @param   arg IN -- callback context pointer
 * @return	true if registration succeeded
 */
bool usb_register_event_handler(usb_app_event_handler_t callback, void *arg);

/**
 * @brief	Unregister an application-level USB event callback
 * @param   callback IN -- callback previously registered
 * @param   arg IN -- callback context pointer used during registration
 * @return	true if unregister succeeded
 */
bool usb_unregister_event_handler(usb_app_event_handler_t callback, void *arg);

#ifdef __cplusplus
}
#endif

#endif	// _USB_H_
