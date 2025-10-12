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
 * @file    mpu_table.c
 *
 * @brief   This file contains the implementation of the MPU driver region table creation function
 *
 * @details 
 */

//****************************** Include files *********************************

#include "mpu.h"
#include "mpu_internal.h"
#include "Driver_Common.h"									// from CMSIS-Drivers pack
#include "syna_device.h"
#include "logger.h"
#include "hardware_reg.h"
#include "global_registers.h"

//**************************** Macro definitions *******************************

//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

/**
 * Global variables
 */

//**************************** Function definitions ****************************

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

#define FLASH_SECTOR_SIZE	0x1000

#if defined(__ARMCC_VERSION)

// SRAM Code Section - Cached
extern uint32_t Image$$ER_CODE_SRAM$$Length;
extern uint32_t Image$$ER_CODE_SRAM$$Base;
extern uint32_t Image$$ER_CODE_SRAM$$Limit;

// SRAM Code Section - Cached
extern uint32_t Image$$ER_CODE_TFLM$$Length;
extern uint32_t Image$$ER_CODE_TFLM$$Base;
extern uint32_t Image$$ER_CODE_TFLM$$Limit;

// SRAM Data Section - Cached
extern uint32_t Image$$ER_DATA_CACHED$$Length;
extern uint32_t Image$$ER_DATA_CACHED$$Base;
extern uint32_t Image$$ER_DATA_CACHED$$Limit;

// SRAM Data Section - Cached
extern uint32_t Image$$ER_DATA_TF_ARENA$$Length;
extern uint32_t Image$$ER_DATA_TF_ARENA$$Base;
extern uint32_t Image$$ER_DATA_TF_ARENA$$Limit;

// SRAM Data Section - Uncached
extern uint32_t Image$$ER_DATA_NON_CACHED$$Length;
extern uint32_t Image$$ER_DATA_NON_CACHED$$Base;
extern uint32_t Image$$ER_DATA_NON_CACHED$$Limit;

#else

extern uint32_t __SRAM_code_start;
extern uint32_t __SRAM_code_end;
extern uint32_t __SRAM_data_cached_start;
extern uint32_t __SRAM_cached_no_init_end;
extern uint32_t __non_cached_start;
extern uint32_t __non_cached_end;

#endif // __ARMCC_VERSION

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
__attribute__((weak)) void mpu_create_region_table(mpu_region_t* mpu_regions_table)
{

	// Region #1 - ITCM + ROM (0x00000000 - 0x1100FFFF)
	mpu_regions_table[0].rbar = (ITCM_BASE_ADDRESS & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RO_ANY | MPU_EXECUTE_PERMITTED;
	mpu_regions_table[0].rlar = (ROM_END_ADDRESS & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_PERMITTED | MPU_REGION_ENABLED;

	// Region #2 - DTCM (0x30000000 - 0x3001FFFF)
	mpu_regions_table[1].rbar = (DTCM_BASE_ADDRESS & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[1].rlar = (DTCM_END_ADDRESS & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;

	// Region #3 - Peripherals (0x50011000 - 0x5813FFFF)
	mpu_regions_table[2].rbar = (CPU0_SECCTRL_BASE_ADDRESS & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[2].rlar = (GLOBAL_END_ADDRESS & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_DEVICE_nGnRE) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;

	// Add regions that can only be defined during runtime (SRAM scatter)
#if defined(__ARMCC_VERSION)
    volatile uint32_t code_sram_base        = (uint32_t)&(Image$$ER_CODE_SRAM$$Base);
    volatile uint32_t code_tflm_limit       = (uint32_t)&(Image$$ER_CODE_TFLM$$Limit);
    volatile uint32_t data_cached_base      = (uint32_t)&(Image$$ER_DATA_CACHED$$Base);
    volatile uint32_t data_tf_arena_limit	= (uint32_t)&(Image$$ER_DATA_TF_ARENA$$Limit);
    volatile uint32_t data_non_cached_base	= (uint32_t)&(Image$$ER_DATA_NON_CACHED$$Base);
    volatile uint32_t data_non_cached_limit	= (uint32_t)&(Image$$ER_DATA_NON_CACHED$$Limit);
#else
    volatile uint32_t code_sram_base        = (uint32_t)&(__SRAM_code_start);
    volatile uint32_t code_tflm_limit       = (uint32_t)&(__SRAM_code_end);
    volatile uint32_t data_cached_base      = (uint32_t)&(__SRAM_data_cached_start);
    volatile uint32_t data_tf_arena_limit	= (uint32_t)&(__SRAM_cached_no_init_end);
    volatile uint32_t data_non_cached_base	= (uint32_t)&(__non_cached_start);
    volatile uint32_t data_non_cached_limit	= (uint32_t)&(__non_cached_end);
#endif // __ARMCC_VERSION
	// Region #4 - (VM0/VM1) ER_CODE_SRAM + ER_CODE_TFLM (0x31000000 - 0x313FFFFF)
	mpu_regions_table[3].rbar = (code_sram_base & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RO_ANY | MPU_EXECUTE_PERMITTED;
	mpu_regions_table[3].rlar = (code_tflm_limit & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_PERMITTED | MPU_REGION_ENABLED;

	// Region #5 - (VM0/VM1) ER_DATA_CACHED + ER_DATA_TF_ARENA (0x31000000 - 0x313FFFFF)
	mpu_regions_table[4].rbar = (data_cached_base & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[4].rlar = (data_tf_arena_limit & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;

	// Region #6 - (VM0/VM1) ER_DATA_NON_CACHED (0x31000000 - 0x313FFFFF)
	mpu_regions_table[5].rbar = (data_non_cached_base & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[5].rlar = (data_non_cached_limit & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_NON_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;

	// Region #7 - XSPI+XIP (0x60000000 - 0x9FFFFFFF)
	mpu_regions_table[6].rbar = (XSPI_XIP_BASE_ADDRESS & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[6].rlar = ((XSPI_XIP_BASE_ADDRESS+FLASH_SECTOR_SIZE-1) & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_NON_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;

	// Region #8 - Flash
	mpu_regions_table[7].rbar = ((XSPI_XIP_BASE_ADDRESS+FLASH_SECTOR_SIZE) & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
	mpu_regions_table[7].rlar = (XSPI_XIP_END_ADDRESS & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;
}
