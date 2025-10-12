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
 * @file	tusb_sr100_config.h
 *
 * @brief	This file contains definitions that configures TinyUSB stack
 *
 * @details
 */

#ifndef _TUSB_SR100_CONFIG_H_
#define _TUSB_SR100_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif


//**************************** Macro definitions *******************************
/**
 * @brief Configure TinyUSB To Use SR100 driver
 */
#define CFG_TUSB_MCU			OPT_MCU_SR100_XXX

/**
 * @brief Configure TinyUSB to use FreeRTOS
 */
#define CFG_TUSB_OS				OPT_OS_FREERTOS				

/**
 * @brief TinyUSB Debug Level
 * 		  0 - No Debug
 * 		  1 - Error
 * 		  2 - Warning
 * 		  3 - Info
 */
#define CFG_TUSB_DEBUG          0

/**
 * @brief Configure TinyUSB to use Synapsys DWC2
 */
#define TUP_USBIP_DWC2			1
#define TUP_DCD_ENDPOINT_MAX    8
#define TUP_RHPORT_HIGHSPEED    1



#ifdef __cplusplus
}
#endif

#endif	// _TUSB_SR100_CONFIG_H_
