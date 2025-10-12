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
 * @file	mpu_internal.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the MPU driver
 *
 * @details
 */

#ifndef _MPU_INTERNAL_H_
#define _MPU_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"
#include "mpu_armv8.h"

//**************************** Macro definitions *******************************

/**
 * @brief   MPU Memory Attributes
 */

/**
 * @brief   MPU Transient Attribute
 * @details The transient attribute indicates that the benefit of caching is for a relatively short period,
 *          and that therefore it might be better to restrict allocation,
 *          to avoid possibly casting-out other, less transient, entries.
*/
#define MPU_ATTR_TRANSIENT              0
#define MPU_ATTR_NON_TRANSIENT          1

/**
 * @brief   MPU Write Back / Write Through Attribute
 * @details Write Through - Data is simultaneously updated to cache and memory. This adds delay, but solves inconsistency problems.
 *          Write Back -    On a cache hit, only the data cache is updated and not the main memory. 
 *                          The cache line is marked as dirty, and writes to the main memory are postponed until the cache is evicted, or explicitely cleaned.
*/
#define MPU_ATTR_WRITE_THROUGH          0
#define MPU_ATTR_WRITE_BACK             1

/**
 * @brief   MPU Read Allocate Attribute
 * @details Read Allocate -     Data cache lines are allocated when a cache miss occurs, bringing 32 bytes of data from the main memory into the cache memory.
 *                              As a results, subsequent access to these memory locations will results in a cache hit condition, and the data is directly read from the cache memory.
 *          No Read Allocate -  No data cache lines are allocated and this won't help future reads of the same data
*/
#define MPU_ATTR_NO_READ_ALLOCATE       0
#define MPU_ATTR_READ_ALLOCATE          1

/**
 * @brief   MPU Write Allocate Attribute
 * @details Write Allocate -    On a cache miss, a cache line is allocated and loaded with the data from the main memory. 
 *                              This means that executing a store instruction on the processor might cause a burst read to occur
 *                               to bring the data from the main memory to the cache.
 *          No Write Allocate - On a cache miss, a cache line is not allocated and the data is written directly into the main memory.
 *                              Here, a line is not cached until a cache miss on a read occurs, which then loads the cache using the Read Allocate policy.
*/
#define MPU_ATTR_NO_WRITE_ALLOCATE      0
#define MPU_ATTR_WRITE_ALLOCATE         1

/**
 * @brief   MPU MAIR Attributes
 */
#define MPU_MAIR_NUM_OF_ATTR_PER_REGISTER   4U
#define MPU_MAIR_SIZE_OF_ATTR               8U
#define MPU_MAIR_ATTR_MASK                  (0xFFU)

#define MPU_MAIR_TRANS_POS                  3U
#define MPU_MAIR_TRANS_MASK                 (1UL << MPU_MAIR_TRANS_POS) 

#define MPU_MAIR_WB_POS                     2U
#define MPU_MAIR_WB_MASK                    (1UL << MPU_MAIR_WB_POS) 

#define MPU_MAIR_RA_POS                     1U
#define MPU_MAIR_RA_MASK                    (1UL << MPU_MAIR_RA_POS) 

#define MPU_MAIR_WA_POS                     0U
#define MPU_MAIR_WA_MASK                    (1UL /*<< MPU_MAIR_WA_POS*/) 

//***************************** Type definitions *******************************

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	Create all MPU attribute presets
 * @param	none
 * @return	Success/error code
 */
void mpu_create_attribute_presets(void);

/**
 * @brief	Loads a region table into the MPU
 * @param	none
 * @return	Success/error code
 */
void mpu_load_region_table(mpu_region_t* mpu_regions_table);

#ifdef __cplusplus
}
#endif

#endif	// _MPU_INTERNAL_H_
