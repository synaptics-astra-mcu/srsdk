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

#include "imgproc_shm.h"

UINT  IMGP_SHM_MALLOC(unsigned int  eMemType, unsigned int  uiSize, unsigned int  uiAlign, SHM_HANDLE  *phShm)
{
#ifdef IMGP_DIAGS
    //following results in virtual address
    if(uiAlign==32)
        *phShm = (UINT32 *)GALOIS_32_MALLOC(uiSize);
    if(uiAlign==8)
        *phShm = (UINT32 *)GALOIS_8_MALLOC(uiSize);
    if(uiAlign==1024)
        *phShm = (UINT32 *)GALOIS_1K_MALLOC(uiSize);
    else
        *phShm = (UINT32 *)GALOIS_32_MALLOC(uiSize);

    return (SYNA_IMGP_OK);
#else
#ifdef IMGP_SHM_ALLOC_UNCACHEABLE
    return SHM_Allocate(SHM_UNCACHEABLE, uiSize, uiAlign, phShm);
#else
    return SHM_Allocate(eMemType, uiSize, uiAlign, phShm);
#endif
#endif
}

UINT IMGP_SHM_Free(SHM_HANDLE  phShm)
{
#ifdef IMGP_DIAGS
    SHM_HANDLE  *pMem = phShm;
    GALOIS_32_FREE(pMem);
    return (SYNA_IMGP_OK);
#else
    return SHM_Release(phShm);
#endif
}

void *IMGP_SHM_GetVirtualAddress(SHM_HANDLE  phShm, unsigned int offset)
{
    void *vir_addr;
#ifdef IMGP_DIAGS
    vir_addr = (phShm+offset);
#else
    SHM_GetVirtualAddress(phShm, offset, &vir_addr);
#endif
    return vir_addr;
}

void *IMGP_SHM_GetPhysicalAddress(SHM_HANDLE  phShm, unsigned int offset)
{
    void *phy_addr;
#ifdef IMGP_DIAGS
    phy_addr = (phShm+offset);
#else
    SHM_GetPhysicalAddress(phShm, offset, &phy_addr);
#endif
    return phy_addr;
}

#ifdef IMGP_DIAGS
extern void CleanDCacheRegion(int *adr, int size);
#endif
UINT IMGP_SHM_CleanCache(SHM_HANDLE  phShm, unsigned int offset, unsigned int  size)
{
#ifdef IMGP_DIAGS
    int *addr;
    addr = (int *)(phShm+offset);
    CleanDCacheRegion(addr, size);
    return (SYNA_IMGP_OK);
#else
#ifdef IMGP_SHM_ALLOC_UNCACHEABLE
    return (SYNA_IMGP_OK);
#else
    return SHM_CleanCache(phShm, offset, size);
#endif
#endif
}
