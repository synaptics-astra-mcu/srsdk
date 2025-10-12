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
 * @file	cache.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Cache driver
 *
 * @details
 */

#ifndef _CACHE_H_
#define _CACHE_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition


//**************************** Macro definitions *******************************

/**
 * Additional error codes
 */
#define CACHE_ERROR_INVALID_TYPE	    (ARM_DRIVER_ERROR_SPECIFIC - 20)		///< Invalid cache type
#define CACHE_ERROR_INVALID_CORE	    (ARM_DRIVER_ERROR_SPECIFIC - 21)		///< Invalid core type


//***************************** Type definitions *******************************

/**
 * @brief   Types of specific caches
 */
typedef enum
{
    CACHE_TYPE_INSTRUCTION = 0,
	CACHE_TYPE_DATA = 1
} en_cache_type;

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	Enable the specified cache
 *
 * @param	cache_type - cache type (instruction or data)
 * @return	Success/error code
 */
int32_t cache_enable(en_cache_type cache_type);

/**
 * @brief	Disable the specified cache
 *
 * @param	cache_type - cache type (instruction or data)
 * @return	Success/error code
 */
int32_t cache_disable(en_cache_type cache_type);

/**
 * @brief   Invalidate an address range in cache
 *
 * @param	cache_type		- cache type (instruction or data)
 * @param   p_address		- pointer to address to invalidate
 * @param   size_in_bytes	- number of bytes in block
 * @return  Success/error code
 */
int32_t cache_invalidate_addr(en_cache_type cache_type, void* p_address, uint32_t size_in_bytes);

/**
 * @brief   Invalidate cache for all addresses
 *
 * @param	cache_type - cache type (instruction or data)
 * @return  Success/error code
 */
int32_t cache_invalidate_all(en_cache_type cache_type);

/**
 * @brief   Clean data cache for specified address
 *
 * @param   p_address		- pointer to address to clean
 * @param   size_in_bytes	- number of bytes in block
 * @return  Success/error code
 */
int32_t cache_clean_addr(void* p_address, uint32_t size_in_bytes);

/**
 * @brief   Clean the entire data cache
 *
 * @return  Success/error code
 */
int32_t cache_clean_all(void);

/**
 * @brief   Clean and invalidate the data cache for specified address
 *
 * @param   p_address		- pointer to address to clean
 * @param   size_in_bytes	- number of bytes in block
 * @return  Success/error code
 */
int32_t cache_clean_and_invalidate_addr(void* p_address, uint32_t size_in_bytes);

/**
 * @brief   Clean and invalidate the entire data cache
 *
 * @return  Success/error code
 */
int32_t cache_clean_and_invalidate_all(void);

#ifdef __cplusplus
}
#endif

#endif	// _CACHE_H_
