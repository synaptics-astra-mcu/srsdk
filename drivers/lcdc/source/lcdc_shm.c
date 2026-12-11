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
* \file    lcdc_shm.c
*
* \brief   This file contains the shared memory allocation and cache
*          maintenance implementation used by the LCDC driver.
*
*/

#include "stdint.h"
#include "lcdc.h"
#include "lcdc_shm.h"
#if CONFIG_MODULE_CACHE_ENABLED
#include "cache.h"
#endif

void *Galois_align_malloc(unsigned int size, unsigned int align)
{
    unsigned int  buf;
    if (size) {
        buf = (unsigned int)(uintptr_t)malloc(size + align + sizeof (void **));
        if (buf) {
            unsigned int align_buf;
            align_buf = buf + align -1 + sizeof (void **);
            align_buf -= align_buf & (align -1);
            *(((void **)(uintptr_t)align_buf) - 1) = (void *)(uintptr_t)buf;
            return (void *)(uintptr_t)align_buf;
        }
    }
    return NULL;
}

void Galois_align_free(void * buf)
{
    void *p;
    if (buf)
    {
        p = *(((void **)buf) - 1);
        free(p);
    }
}

UINT  LCDC_SHM_MALLOC(unsigned int  uiSize, unsigned int  uiAlign, AMP_SHM_HANDLE  *phShm)
{
    //following results in virtual address
    if(uiAlign==32)
        *phShm = (UINT32)GALOIS_32_MALLOC(uiSize);
    if(uiAlign==8)
        *phShm = (UINT32)GALOIS_8_MALLOC(uiSize);
    if(uiAlign==1024)
        *phShm = (UINT32)GALOIS_1K_MALLOC(uiSize);
    else
        *phShm = (UINT32)GALOIS_32_MALLOC(uiSize);
    return (MV_LCDC_OK);
}

UINT LCDC_SHM_Free(AMP_SHM_HANDLE  phShm)
{
    AMP_SHM_HANDLE  *pMem = (AMP_SHM_HANDLE*)(uintptr_t)phShm;
    GALOIS_32_FREE(pMem);
    return (MV_LCDC_OK);
}

void *LCDC_SHM_GetPhysicalAddress(AMP_SHM_HANDLE  phShm, unsigned int offset)
{
    void *phy_addr;
    phy_addr = (void *)(uintptr_t)(phShm+offset);
    return phy_addr;
}

UINT LCDC_SHM_CleanCache(AMP_SHM_HANDLE  phShm, unsigned int offset, unsigned int  size)
{
#if CONFIG_MODULE_CACHE_ENABLED
    int *addr;
    addr = (int *)(uintptr_t)(phShm+offset);
    cache_clean_addr(addr, size);
#endif
    return (MV_LCDC_OK);
}
