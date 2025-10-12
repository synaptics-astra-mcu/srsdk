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
 * @file	mpu_table.h
 *
 * @brief	This file contains function declaration of the MPU driver table creation function
 *
 * @details
 */

#ifndef _MPU_TABLE_H_
#define _MPU_TABLE_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition
#include "mpu.h"

//**************************** Macro definitions *******************************

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief   Creates an MPU Region Table
 * @details Each region is configured using 2 registers:
 * 			1. RBAR (Region Base Address Register)
 * 				a. Base address				- bits [31:5]
 * 				b. Shareability				- bits [4:3]
 * 				c. Access Permissions		- bits [2:1]
 * 				d. Execute Never			- bit [0]
 * 			2. RLAR (Region Limit Address Register)
 * 				a. Limit address			- bits [31:5]
 * 				b. Privileged Execute Never	- bit [4]
 * 				c. Attribute Index			- bits [3:1]
 * 				d. Region enable			- bit [0]
 */
void mpu_create_region_table(mpu_region_t* mpu_regions_table);

#ifdef __cplusplus
}
#endif

#endif	// _MPU_TABLE_H_
