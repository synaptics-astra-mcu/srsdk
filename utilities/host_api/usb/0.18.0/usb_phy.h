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
 * @file	usb_phy.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the USB PHY driver
 *
 * @details
 */

#ifndef _USB_PHY_H_
#define _USB_PHY_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>

//**************************** Variable declarations ****************************

//**************************** Macro definitions *******************************

//**************************** Function definitions *******************************
/**
 * @brief	Dump USB Phy Layer status
 * @return	success/failure code
 */
int usb2_phy_status(int long_dump);

int usb2_phy_set_post_reset_conf();

#ifdef __cplusplus
}
#endif

#endif	// _USB_PHY_H_
