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
 * @file	usb_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the USB driver
 *
 * @details
 */

#ifndef _USB_INTERNAL_H_

#define _USB_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "usb_dev.h"


//**************************** Macro definitions *******************************

/// General macros, should be provided by the system
#define MIN(a, b)								((a) < (b) ? (a) : (b))
#define MAX(a, b)								((a) > (b) ? (a) : (b))
#define ABS(a)              					((a) > (0) ? (a) : (-(a)))

/// USB instance control macros
#define USB_INVALID_INT_VEC_NUM           		(0xFFFFFFFF)


/// HW register and field access macros
#define POS(reg, field)							(USB0_ ## reg ## __ ## field ## _POS)
#define MASK(reg, field)						(USB0_ ## reg ## __ ## field ## _MASK)



//*************************** Variable Declarations ****************************



//*************************** Function Declarations ****************************

ARM_DRIVER_VERSION usb_GetVersion(void);
uint32_t usb_GetCapabilities (void);

#ifdef __cplusplus
}
#endif

#endif	// _USB_INTERNAL_H_
