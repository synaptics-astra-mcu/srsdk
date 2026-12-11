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
* \file    lcdc_shm.h
*
* \brief   This file contains the shared memory allocation and cache
*          maintenance API used by the LCDC driver.
*
*/

#ifndef _LCDC_SHM_H_
#define _LCDC_SHM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "com_type.h"

/**
* \defgroup group_lcdc_shm_driver LCDC Shared Memory
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC Shared Memory module provides allocation, cache maintenance,
* and physical-address translation helpers used by the LCDC driver for
* buffers shared between the CPU and the display DMA engine.
*
*/

/*******************************************************************************
 *                              Macros
 *******************************************************************************/

#define GaloisMalloc            malloc
#define GaloisFree(p)               \
        do {                            \
                if ((p) != NULL) {          \
                        free((void *)(p));      \
                        (p) = NULL;             \
                }                           \
        } while (0)

#define GaloisMemcpy            memcpy
#define GaloisMemSet(buf, c, n) memset((buf), (c), (n))

#define GALOIS_32_FREE        Galois_align_free
#define GALOIS_8_MALLOC(x)    Galois_align_malloc((x), 8)
#define GALOIS_32_MALLOC(x)   Galois_align_malloc((x), 32)
#define GALOIS_1K_MALLOC(x)   Galois_align_malloc((x), 1024)

/** \} */  /* end of group_lcdc_shm_driver macros */

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_lcdc_shm_functions Shared Memory Functions
* \ingroup group_lcdc_shm_driver
* \{
* \brief Shared memory allocation and cache maintenance functions
*/

/**
 * \brief Allocate a buffer with the specified size and byte alignment.
 *
 * Uses malloc internally and returns a pointer aligned to \p align bytes.
 * The returned pointer must be freed with Galois_align_free().
 *
 * \param[in] size  Number of bytes to allocate.
 * \param[in] align Required byte alignment (must be a power of two).
 * \return Aligned pointer to the allocated buffer, or NULL on failure.
 */
void *Galois_align_malloc(unsigned int size, unsigned int align);

/**
 * \brief Free a buffer previously allocated with Galois_align_malloc().
 *
 * \param[in] buf Pointer returned by Galois_align_malloc(). Safe to call with NULL.
 */
void Galois_align_free(void *buf);

/**
 * \brief Return the physical (bus) address of a byte offset within a shared memory region.
 *
 * \param[in] phShm  Handle to a previously allocated shared memory region.
 * \param[in] offset Byte offset from the start of the shared memory region.
 * \return Physical address pointer corresponding to the given offset.
 */
void *LCDC_SHM_GetPhysicalAddress(AMP_SHM_HANDLE  phShm, unsigned int offset);

/**
 * \brief Flush and invalidate the data cache for a region of shared memory.
 *
 * Ensures coherence between the CPU cache and main memory for \p size bytes
 * starting at \p offset within the shared memory region identified by \p phShm.
 *
 * \param[in] phShm  Handle to the shared memory region.
 * \param[in] offset Byte offset from the start of the region.
 * \param[in] size   Number of bytes to flush.
 * \return 0 on success, non-zero on failure.
 */
UINT LCDC_SHM_CleanCache(AMP_SHM_HANDLE  phShm, unsigned int offset, unsigned int  size);

/**
 * \brief Release a shared memory region and invalidate its handle.
 *
 * \param[in] phShm Handle to the shared memory region to free.
 * \return 0 on success, non-zero on failure.
 */
UINT LCDC_SHM_Free(AMP_SHM_HANDLE  phShm);

/**
 * \brief Allocate a shared memory region.
 *
 * Allocates \p uiSize bytes of shared (physically contiguous) memory with
 * \p uiAlign byte alignment and returns a handle via \p phShm.
 *
 * \param[in]  uiSize  Number of bytes to allocate.
 * \param[in]  uiAlign Required byte alignment (must be a power of two).
 * \param[out] phShm   Output: handle to the allocated shared memory region.
 * \return 0 on success, non-zero on failure.
 */
UINT  LCDC_SHM_MALLOC(unsigned int  uiSize, unsigned int  uiAlign, AMP_SHM_HANDLE  *phShm);

/** \} */  /* end of group_lcdc_shm_functions */
/** \} */  /* end of group_lcdc_shm_driver */

#ifdef __cplusplus
}
#endif

#endif //_LCDC_SHM_H_
