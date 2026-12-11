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
 * @file    cache_stub.c
 * @brief   Stub implementation for Cache driver when module is disabled.
 */

#include "cache.h"

cache_status_en cache_enable(en_cache_type cache_type)
{
    (void)cache_type;
    return CACHE_OK;
}

cache_status_en cache_disable(en_cache_type cache_type)
{
    (void)cache_type;
    return CACHE_OK;
}

cache_status_en cache_invalidate_addr(en_cache_type cache_type, void *p_address, uint32_t size_in_bytes)
{
    (void)cache_type;
    (void)p_address;
    (void)size_in_bytes;
    return CACHE_OK;
}

cache_status_en cache_invalidate_all(en_cache_type cache_type)
{
    (void)cache_type;
    return CACHE_OK;
}

cache_status_en cache_clean_addr(void *p_address, uint32_t size_in_bytes)
{
    (void)p_address;
    (void)size_in_bytes;
    return CACHE_OK;
}

cache_status_en cache_clean_all(void)
{
    return CACHE_OK;
}

cache_status_en cache_clean_and_invalidate_addr(void *p_address, uint32_t size_in_bytes)
{
    (void)p_address;
    (void)size_in_bytes;
    return CACHE_OK;
}

cache_status_en cache_clean_and_invalidate_all(void)
{
    return CACHE_OK;
}
