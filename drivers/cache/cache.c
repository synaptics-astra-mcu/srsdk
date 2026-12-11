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
#if defined(CONFIG_BL_LOGGER_ENABLED) || defined(CONFIG_INFRA_LOGGER_ENABLED)
#include "logger.h"
#endif
#include "cache.h"

#if CONFIG_MODULE_CACHE_ICACHE_ENABLED || CONFIG_MODULE_CACHE_DCACHE_ENABLED
#include "cachel1_armv7.h"
#endif

/* -------------------------------------------------------------------------- */
/* Helpers                                                                    */
/* -------------------------------------------------------------------------- */
#define IS_ALIGNED(x, a)   ((((uintptr_t)(x)) & ((a) - 1u)) == 0u)
#define ALIGN_UP(x, a)     (((x) + ((a) - 1u)) & ~((a) - 1u))

static inline bool valid_type(en_cache_type type)
{
return (type < CACHE_TYPE_MAX);
}

/* -------------------------------------------------------------------------- */
/* Generic NO-OP stubs (SR2610 compatible)                                    */
/* -------------------------------------------------------------------------- */

static cache_status_en cache_stub_void(void)
{
    return CACHE_OK;
}

static cache_status_en cache_stub_addr(void *addr, uint32_t size)
{
    return CACHE_OK;
}

/* -------------------------------------------------------------------------- */
/* I-CACHE wrapper implementations                                            */
/* -------------------------------------------------------------------------- */

#if CONFIG_MODULE_CACHE_ICACHE_ENABLED

static cache_status_en icache_enable_wrapper(void)
{
    SCB_EnableICache();
    return CACHE_OK;
}

static cache_status_en icache_disable_wrapper(void)
{
    SCB_DisableICache();
    return CACHE_OK;
}

static cache_status_en icache_invalidate_all_wrapper(void)
{
    SCB_InvalidateICache();
    return CACHE_OK;
}

static cache_status_en icache_invalidate_addr_wrapper(void *addr, uint32_t size)
{
    SCB_InvalidateICache_by_Addr(addr, size);
    return CACHE_OK;
}

#else
#define icache_enable_wrapper              cache_stub_void
#define icache_disable_wrapper             cache_stub_void
#define icache_invalidate_all_wrapper      cache_stub_void
#define icache_invalidate_addr_wrapper     cache_stub_addr
#endif

/* -------------------------------------------------------------------------- */
/* D-CACHE wrapper implementations                                            */
/* -------------------------------------------------------------------------- */

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED

static cache_status_en dcache_enable_wrapper(void)
{
    SCB_EnableDCache();
    return CACHE_OK;
}

static cache_status_en dcache_disable_wrapper(void)
{
    SCB_DisableDCache();
    return CACHE_OK;
}

static cache_status_en dcache_invalidate_all_wrapper(void)
{
    SCB_InvalidateDCache();
    return CACHE_OK;
}

static cache_status_en dcache_invalidate_addr_wrapper(void *addr, uint32_t size)
{
    SCB_InvalidateDCache_by_Addr(addr, size);
    return CACHE_OK;
}

static cache_status_en dcache_clean_all_wrapper(void)
{
    SCB_CleanDCache();
    return CACHE_OK;
}

static cache_status_en dcache_clean_addr_wrapper(void *addr, uint32_t size)
{
    SCB_CleanDCache_by_Addr(addr, size);
    return CACHE_OK;
}

static cache_status_en dcache_clean_invalidate_all_wrapper(void)
{
    SCB_CleanInvalidateDCache();
    return CACHE_OK;
}

static cache_status_en dcache_clean_invalidate_addr_wrapper(void *addr, uint32_t size)
{
    SCB_CleanInvalidateDCache_by_Addr(addr, size);
    return CACHE_OK;
}

#else
#define dcache_enable_wrapper                 cache_stub_void
#define dcache_disable_wrapper                cache_stub_void
#define dcache_invalidate_all_wrapper         cache_stub_void
#define dcache_invalidate_addr_wrapper        cache_stub_addr
#define dcache_clean_all_wrapper              cache_stub_void
#define dcache_clean_addr_wrapper             cache_stub_addr
#define dcache_clean_invalidate_all_wrapper   cache_stub_void
#define dcache_clean_invalidate_addr_wrapper  cache_stub_addr
#endif

/* -------------------------------------------------------------------------- */
/* Dispatch Table                                                             */
/* -------------------------------------------------------------------------- */

typedef struct {
    cache_status_en (*enable)(void);
    cache_status_en (*disable)(void);
    cache_status_en (*inv_all)(void);
    cache_status_en (*inv_addr)(void *, uint32_t);
    cache_status_en (*clean_all)(void);
    cache_status_en (*clean_addr)(void *, uint32_t);
    cache_status_en (*clean_inv_all)(void);
    cache_status_en (*clean_inv_addr)(void *, uint32_t);
} cache_ops_t;

static const cache_ops_t cache_ops[] = {

    /* CACHE_TYPE_INSTRUCTION */
    {
        icache_enable_wrapper,
        icache_disable_wrapper,
        icache_invalidate_all_wrapper,
        icache_invalidate_addr_wrapper,
        cache_stub_void,          /* I-cache has no clean */
        cache_stub_addr,
        icache_invalidate_all_wrapper,
        icache_invalidate_addr_wrapper,
    },

    /* CACHE_TYPE_DATA */
    {
        dcache_enable_wrapper,
        dcache_disable_wrapper,
        dcache_invalidate_all_wrapper,
        dcache_invalidate_addr_wrapper,
        dcache_clean_all_wrapper,
        dcache_clean_addr_wrapper,
        dcache_clean_invalidate_all_wrapper,
        dcache_clean_invalidate_addr_wrapper,
    }
};

/* -------------------------------------------------------------------------- */
/* Public API                                                                 */
/* -------------------------------------------------------------------------- */

cache_status_en cache_enable(en_cache_type type)
{
    if (!valid_type(type)) return CACHE_ERROR_INVALID_TYPE;
    return cache_ops[type].enable();
}

cache_status_en cache_disable(en_cache_type type)
{
    if (!valid_type(type)) return CACHE_ERROR_INVALID_TYPE;
    return cache_ops[type].disable();
}

cache_status_en cache_invalidate_all(en_cache_type type)
{
    if (!valid_type(type)) return CACHE_ERROR_INVALID_TYPE;
    return cache_ops[type].inv_all();
}

cache_status_en cache_invalidate_addr(en_cache_type type, void *addr, uint32_t size)
{
    if (!valid_type(type)) return CACHE_ERROR_INVALID_TYPE;
    return cache_ops[type].inv_addr(addr, size);
}

cache_status_en cache_clean_all(void)
{
    return cache_ops[CACHE_TYPE_DATA].clean_all();
}

cache_status_en cache_clean_addr(void *addr, uint32_t size)
{
    return cache_ops[CACHE_TYPE_DATA].clean_addr(addr, size);
}

cache_status_en cache_clean_and_invalidate_all(void)
{
    return cache_ops[CACHE_TYPE_DATA].clean_inv_all();
}

cache_status_en cache_clean_and_invalidate_addr(void *addr, uint32_t size)
{
    return cache_ops[CACHE_TYPE_DATA].clean_inv_addr(addr, size);
}
