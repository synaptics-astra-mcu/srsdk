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

#ifdef __cplusplus
}
#endif

#endif	// _USB_H_
