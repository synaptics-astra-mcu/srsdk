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
 * @brief	Cache maintenance APIs for data and instruction caches.
 *
 * @details These APIs provide explicit cache maintenance operations for
 *          data cache (D-cache) and instruction cache (I-cache).
 */

#ifndef _CACHE_H_
#define _CACHE_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Cache maintenance API usage and alignment requirements.
 *
 * @section cache_line_granularity Cache-line granularity
 *
 * All cache maintenance operations are performed at cache-line granularity,
 * as required by the ARM architecture.
 *
 * The start address passed to any *_addr() API **must be aligned** to the
 * cache-line size.
 *
 * The size parameter does not need to be cache-line aligned; it is internally
 * rounded up to ensure full cache-line coverage.
 *
 * @note
 * Adjacent memory that shares a cache line with the specified region may be
 * affected by cache maintenance operations.
 *
 * @section alignment_policy Alignment policy
 *
 * This API intentionally does not align the start address downward internally,
 * in order to avoid touching memory preceding the specified address.
 *
 * If the start address is not cache-line aligned, the API returns
 * @ref CACHE_ERROR_PARAMETER.
 *
 * @section memory_barriers Memory barriers
 *
 * All cache maintenance operations include the required memory barriers to
 * guarantee architectural correctness:
 *
 * - Data cache clean and invalidate operations include a
 *   Data Synchronization Barrier (DSB).
 * - Instruction cache invalidate operations include both
 *   a Data Synchronization Barrier (DSB) and an
 *   Instruction Synchronization Barrier (ISB).
 *
 * Callers must not add additional barriers around these APIs unless required
 * by higher-level protocol sequencing.
 *
 * @section notes Notes
 *
 * - Cache enable and disable APIs do not perform cache maintenance.
 * - Incorrect cache maintenance usage may result in data corruption or
 *   execution of stale instructions.
 */

/*******************************************************************************
*                                Configuration
*******************************************************************************/
/**
 * @brief Cache line size in bytes.
 * Must match the target core cache line size.
 */

#ifndef CACHE_LINE_SIZE
#define CACHE_LINE_SIZE   32u
#endif

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * @brief Cache type identifiers.
 *
 * This enumeration defines the supported cache types available
 * in the system. It is used to select the appropriate cache
 * operations (e.g., instruction cache or data cache) during
 * initialization and runtime handling.
 */
typedef enum
{
    CACHE_TYPE_INSTRUCTION = 0,  /**< Instruction cache type */
    CACHE_TYPE_DATA        = 1,  /**< Data cache type */
    CACHE_TYPE_MAX         = 2   /**< Maximum cache type */
} en_cache_type;

/**
 * \brief Cache driver status and error codes.
 *
 * This enumeration defines return and error codes used by the cache driver
 * to indicate success, failure, and specific cache-related error conditions.
 */
typedef enum
{
    CACHE_OK,                          /**< Operation succeeded */
    CACHE_ERROR,                       /**< Unspecified/general error */
    CACHE_ERROR_UNSUPPORTED,           /**< Operation not supported */
    CACHE_ERROR_PARAMETER,             /**< Invalid argument passed to API */
    CACHE_ERROR_INVALID_TYPE,          /**< Invalid cache type (e.g., neither I-cache nor D-cache) */
    CACHE_ERROR_INVALID_CORE           /**< Invalid core or CPU target */

} cache_status_en;


/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/* -------------------------------------------------------------------------- */
/* Public API
 *
 * Wrapper layer guarantees:
 * - If cache support is disabled in Kconfig → all functions become NO-OP and
 *   return CACHE_OK.
 * - If enabled → appropriate SCB_* cache operations are executed.
 */
/* -------------------------------------------------------------------------- */

/*******************************************************************************
* Function Name: cache_enable
****************************************************************************//**
*
* Enables the specified cache type.
*
* \param[in] cache_type
* Cache type to enable (instruction or data). See \ref en_cache_type.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* The selected cache type must not be already enabled, although repeat calls
* are permitted and safe.
*
* \post
* The requested cache is enabled and ready for memory operations.
*
*******************************************************************************/
cache_status_en cache_enable(en_cache_type cache_type);


/*******************************************************************************
* Function Name: cache_disable
****************************************************************************//**
*
* Disables the specified cache type.
*
* \param[in] cache_type
* Cache type to disable (instruction or data). See \ref en_cache_type.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* Cache must be enabled. Multiple calls are permitted; redundant disables are
* treated as no-ops.
*
* \post
* The requested cache is disabled. Subsequent cache maintenance operations for
* this type become no-ops.
*
*******************************************************************************/
cache_status_en cache_disable(en_cache_type cache_type);


/*******************************************************************************
* Function Name: cache_invalidate_addr
****************************************************************************//**
*
* Invalidates a memory region in the specified cache.
*
* \param[in] cache_type
* Cache type to operate on (instruction or data).
*
* \param[in] p_address
* Starting address of the region to invalidate.
*
* \param[in] size_in_bytes
* Size of the region in bytes.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* Cache for the selected type must be enabled.
*
* \post
* The specified address range is invalidated. For data cache, dirty lines are
* discarded without being written back.
*
*******************************************************************************/
cache_status_en cache_invalidate_addr(en_cache_type cache_type,
                                void *p_address,
                                uint32_t size_in_bytes);


/*******************************************************************************
* Function Name: cache_invalidate_all
****************************************************************************//**
*
* Invalidates the entire cache of the selected type.
*
* \param[in] cache_type
* Cache type to invalidate (instruction or data).
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* The selected cache type must be enabled.
*
* \post
* All lines in the specified cache are invalidated.
*
*******************************************************************************/
cache_status_en cache_invalidate_all(en_cache_type cache_type);


/*******************************************************************************
* Function Name: cache_clean_addr
****************************************************************************//**
*
* Cleans (writes back) a memory region in the data cache.
*
* \note
* This function applies only to the Data cache. If the D-cache is disabled,
* this function becomes a no-op and returns CACHE_OK.
*
* \param[in] p_address
* Starting address of the region to clean.
*
* \param[in] size_in_bytes
* Size of the region in bytes.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* Data cache must be enabled.
*
* \post
* Any dirty lines in the given range are written back to memory.
*
*******************************************************************************/
cache_status_en cache_clean_addr(void *p_address, uint32_t size_in_bytes);


/*******************************************************************************
* Function Name: cache_clean_all
****************************************************************************//**
*
* Cleans (writes back) the entire data cache.
*
* \note
* No-op if the D-cache is disabled.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
*******************************************************************************/
cache_status_en cache_clean_all(void);


/*******************************************************************************
* Function Name: cache_clean_and_invalidate_addr
****************************************************************************//**
*
* Cleans and invalidates a memory region in the data cache.
*
* \param[in] p_address
* Starting address of the region to clean and invalidate.
*
* \param[in] size_in_bytes
* Size of the region in bytes.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* Data cache must be enabled.
*
* \post
* Dirty lines are written back to memory and then invalidated.
*
*******************************************************************************/
cache_status_en cache_clean_and_invalidate_addr(void *p_address,
                                        uint32_t size_in_bytes);


/*******************************************************************************
* Function Name: cache_clean_and_invalidate_all
****************************************************************************//**
*
* Cleans and invalidates the entire data cache.
*
* \return cache_status_en
* CACHE_OK on success, or an implementation-defined error code.
*
* \pre
* Data cache must be enabled.
*
* \post
* All dirty lines are written back to memory and then invalidated.
*
*******************************************************************************/
cache_status_en cache_clean_and_invalidate_all(void);

#ifdef __cplusplus
}
#endif

#endif /* _CACHE_H_ */
