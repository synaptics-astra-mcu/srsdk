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
 * @file	internal_common.h
 * @brief	This file contains APBL internal common definitions, variable and function declarations.
 *
 */

#ifndef _INTERNAL_COMMON_H_
#define _INTERNAL_COMMON_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************


//**************************** Macro definitions *******************************

#define MANUAL_CHIP_SABRE_C0 					(0)
// Boot Source
#define BOOT_SRC_MASK 							(0x07)
#define BOOT_PLL_QSPI 							(0x04)
#define BOOT_PLLBYP_QSPI 						(0x05)
#define BOOT_SRC_FLASH							(0x00)
#define BOOT_SRC_EXT_HOST						(0x01)
//
#define FLASH_SRV_RD_MAX_BUFF_SIZE_IN_BYTES 	((4*1024) + 4) // 4KB + 4B for being able to read the magic number of adjustment attributes A and adjustment attributes B (at offset 0x0 and 0x1000)
#define FLASH_SRV_PP_MAX_BUFF_SIZE_IN_BYTES 	(0x100)

//***************************** Type definitions *******************************


//*************************** Function Declarations ****************************



#ifdef __cplusplus
}
#endif

#endif     // _INTERNAL_COMMON_H_
