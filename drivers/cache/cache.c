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
 * @file    cache.c
 *
 * @brief   This file contains the implementation of the Cache driver
 *
 * @details 
 */

//****************************** Include files *********************************

#include <stdint.h>

#include "syna_device.h"
#include "cachel1_armv7.h"
#include "hw_reg_macro.h"
#include "Driver_Common.h"						// from CMSIS-Drivers pack
#include "dev_common.h"
#include "logger.h"
#include "cache.h"

//***************************** Macro definitions ******************************

//*************************** Variable definitions *****************************

/**
 * Local variables
 */

/**
 * Global variables
 */

//**************************** Function definitions ****************************

//****************************** Local functions *******************************

#if CONFIG_MODULE_CACHE_ICACHE_ENABLED

/**
 * @brief	Enable the instruction cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t icache_enable(void)
{
SCB_EnableICache();
return ARM_DRIVER_OK;
}

/**
 * @brief	Disable the instruction cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t icache_disable(void)
{
SCB_DisableICache();
return ARM_DRIVER_OK;
}

/**
 * @brief	Invalidate an address range in the instruction cache
 *
 * @param   p_address		- pointer to address to invalidate
 * @param   size_in_bytes	- number of bytes in block
 * @return	Success/error code
 */
static int32_t icache_invalidate_addr(void* p_address, uint32_t size_in_bytes)
{
SCB_InvalidateICache_by_Addr(p_address, size_in_bytes);
return ARM_DRIVER_OK;
}

/**
 * @brief	Invalidate the instruction cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t icache_invalidate_all(void)
{
SCB_InvalidateICache();
return ARM_DRIVER_OK;
}

#endif // CONFIG_MODULE_CACHE_ICACHE_ENABLED

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED

/**
 * @brief	Enable the data cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t dcache_enable(void)
{
SCB_EnableDCache();
return ARM_DRIVER_OK;
}

/**
 * @brief	Disable the data cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t dcache_disable(void)
{
SCB_DisableDCache();
return ARM_DRIVER_OK;
}

/**
 * @brief	Invalidate an address range in the data cache
 *
 * @param   p_address		- pointer to address to invalidate
 * @param   size_in_bytes	- number of bytes in block
 * @return	Success/error code
 */
static int32_t dcache_invalidate_addr(void* p_address, uint32_t size_in_bytes)
{
SCB_InvalidateDCache_by_Addr(p_address, size_in_bytes);
return ARM_DRIVER_OK;
}

/**
 * @brief	Invalidate the data cache
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t dcache_invalidate_all(void)
{
SCB_InvalidateDCache();
return ARM_DRIVER_OK;
}

#endif // CONFIG_MODULE_CACHE_DCACHE_ENABLED


//******************************* API functions ********************************

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_enable(en_cache_type cache_type)
{
	switch (cache_type)
	{
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
		case CACHE_TYPE_INSTRUCTION:			// Enable I-Cache
			return icache_enable();
#endif

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
		case CACHE_TYPE_DATA:					// Enable D-Cache
			return dcache_enable();
#endif

		default:
        	return CACHE_ERROR_INVALID_TYPE;
	}
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_disable(en_cache_type cache_type)
{
	switch (cache_type)
	{
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
		case CACHE_TYPE_INSTRUCTION:			// Disable I-Cache
			return icache_disable();
#endif

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
		case CACHE_TYPE_DATA:					// Disable D-Cache
			return dcache_disable();
#endif

		default:
        	return CACHE_ERROR_INVALID_TYPE;
	}
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_invalidate_addr(en_cache_type cache_type, void* p_address, uint32_t size_in_bytes)
{
	switch (cache_type)
	{
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
		case CACHE_TYPE_INSTRUCTION:			// Invalidate I-Cache by address
			return icache_invalidate_addr(p_address, size_in_bytes);
#endif

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
		case CACHE_TYPE_DATA:					// Invalidate D-Cache by address
			return dcache_invalidate_addr(p_address, size_in_bytes);
#endif

		default:
        	return CACHE_ERROR_INVALID_TYPE;
	}
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_invalidate_all(en_cache_type cache_type)
{
	switch (cache_type)
	{
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
		case CACHE_TYPE_INSTRUCTION:			// Invalidate I-Cache
			return icache_invalidate_all();
			break;
#endif

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
		case CACHE_TYPE_DATA:					// Invalidate D-Cache
			return dcache_invalidate_all();
#endif

		default:
			return CACHE_ERROR_INVALID_TYPE;
	}
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_clean_addr(void* p_address, uint32_t size_in_bytes)
{ 
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    SCB_CleanDCache_by_Addr(p_address, size_in_bytes);
    return ARM_DRIVER_OK;
#endif
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_clean_all(void)
{
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    SCB_CleanDCache();
    return ARM_DRIVER_OK;
#endif
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_clean_and_invalidate_addr(void* p_address, uint32_t size_in_bytes)
{
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    SCB_InvalidateDCache_by_Addr(p_address, size_in_bytes);
    return ARM_DRIVER_OK;
#endif
}

/**
 * @brief	See full documentation in cache.h
 */
int32_t cache_clean_and_invalidate_all(void)
{
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    SCB_CleanInvalidateDCache();
    return ARM_DRIVER_OK;
#endif
}
