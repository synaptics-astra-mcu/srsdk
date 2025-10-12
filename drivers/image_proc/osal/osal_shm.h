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

////////////////////////////////////////////////////////////////////////////////
//! \file amp_shm.h
//!
//! \brief This file define all common data structure, enum and API for
//!        share memory management.
//!
//! Purpose:
//!
//!
//! Version, Date and Author :
//!   V 1.00,    November 12 2012,    Justin Wu
//!   V 1.01,    December 17 2012,   Weizhao Jiang
//!
//! Note:
////////////////////////////////////////////////////////////////////////////////
#ifndef __SHM_H__
#define __SHM_H__

///////////////////////////////////////////////////////////////////////////////
//! [Part1] Header file include
///////////////////////////////////////////////////////////////////////////////
#include "osal_types.h"
///////////////////////////////////////////////////////////////////////////////
//! [Part2] Declaration of external variables or functions
///////////////////////////////////////////////////////////////////////////////
/** share memory classes */
#define SHM_CLASS_CONTROL       0   /**< For control data structures */
#define SHM_CLASS_VIDEO         1   /**< For video frame buffers */
#define SHM_CLASS_GRAPHICS      2   /**< For graphics buffers */
#define SHM_CLASS_OTHERS        3   /**< For other usage */

/** share memory attribute flags */
#define SHM_FLAG_SECURE     0x01    /**< Secure memory or not */
#define SHM_FLAG_CACHEABLE  0x02    /**< Cacheable memory or not */
#define SHM_FLAG_DYNAMIC    0x04    /**< Dynamic usage or not */

#define SHM_TYPE_MAGIC      0xDEAD  /**< The magic value for SHM type */
#define SHM_TYPE_INVALIDATE     0   /**< The invalidate SHM type */


/** \def SHM_TYPE_GEN(c, f)
 *
 *  \brief This macro function is used to generate SHM type based on
 *         memory class and memory attribute flag.
 *
 *  \param[in] c The share memory class.
 *  \param[in] f The share memory attribute flag. It can combinate several AMP
 *               share memory flags with "|" operator.
 *
 *  \sa SHM_CLASS_CONTROL
 *  \sa SHM_CLASS_VIDEO
 *  \sa SHM_CLASS_GRAPHICS
 *  \sa SHM_CLASS_OTHERS
 *  \sa SHM_FLAG_SECURE
 *  \sa SHM_FLAG_CACHEABLE
 *  \sa SHM_FLAG_DYNAMIC
 */
#define SHM_TYPE_GEN(c, f)  \
    ((SHM_TYPE_MAGIC << 16) | (((c) & 0x3) << 3) | ((f) & 0x7))

/** \def SHM_TYPE_GET_INDEX(t)
 *
 *  \brief This macro function is used to get pool index from SHM type.
 *
 *  \param[in] t The share memory type.
 *
 *  \sa SHM_TYPE_GEN
 */
#define SHM_TYPE_GET_INDEX(t)   ((t) & 0x1F)

/** \def SHM_TYPE_GET_MAGIC(t)
 *
 *  \brief This macro function is used to get magic code from SHM type.
 *
 *  \param[in] t The share memory type.
 *
 *  \sa SHM_TYPE_GEN
 */
#define SHM_TYPE_GET_MAGIC(t)   ((t) >> 16)

/** \def SHM_TYPE_IS_VALID(t)
 *
 *  \brief This macro function is used to check the SHM type is valid or not.
 *
 *  \param[in] t The share memory type.
 *
 *  \sa SHM_TYPE_GEN
 *  \sa SHM_TYPE_GET_MAGIC
 */
#define SHM_TYPE_IS_VALID(t)    \
    (SHM_TYPE_GET_MAGIC(t) == SHM_TYPE_MAGIC)


///////////////////////////////////////////////////////////////////////////////
//! [Part3] Local macros, type definitions
///////////////////////////////////////////////////////////////////////////////
/** Share memory type for various space. */
typedef UINT32 SHM_TYPE;

/**< For buffer descriptor usage. */
#define SHM_BUFDESC                     \
    SHM_TYPE_GEN(SHM_CLASS_CONTROL, \
                     SHM_FLAG_CACHEABLE | SHM_FLAG_DYNAMIC)

/**< For uncacheable usage and from MV SHM.
     The space usually will be used by hardware device like TSP, DRMDMX
     Figo. The memory will allocated from hardware init, and be kept till
     deinit. */
#define SHM_UNCACHEABLE                 \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS, 0)

/**< Similar with SHM_UNCACHEABLE but it is cacheable */
#define SHM_STATIC                      \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS, SHM_FLAG_CACHEABLE)

/**< This memory will be dynamically allocated for component input/out
     buffer, like ES buffer etc. */
#define SHM_DYNAMIC                     \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS,  \
        SHM_FLAG_CACHEABLE | SHM_FLAG_DYNAMIC)

/**< Similar with SHM_DYNAMIC but the required size is bigger than
     others. */
#define SHM_VIDEO_FB                    \
    SHM_TYPE_GEN(SHM_CLASS_VIDEO,   \
        SHM_FLAG_CACHEABLE | SHM_FLAG_DYNAMIC)

/**< Similar with SHM_UNCACHEABLE but it is secure memory space. */
#define SHM_SECURE_UNCACHEABLE          \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS,  SHM_FLAG_SECURE)

/**< Similar with SHM_STATIC but it is secure memory space. */
#define SHM_SECURE_STATIC               \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS,  \
        SHM_FLAG_CACHEABLE | SHM_FLAG_SECURE)

/**< Similar with SHM_DYNAMIC but it is secure memory space. */
#define SHM_SECURE_DYNAMIC              \
    SHM_TYPE_GEN(SHM_CLASS_OTHERS,  \
        SHM_FLAG_DYNAMIC | SHM_FLAG_CACHEABLE | SHM_FLAG_SECURE)

/**< Similar with SHM_VIDEO_FB but it is secure memory space. */
#define SHM_SECURE_VIDEO_FB             \
    SHM_TYPE_GEN(SHM_CLASS_VIDEO,   \
        SHM_FLAG_DYNAMIC | SHM_FLAG_CACHEABLE | SHM_FLAG_SECURE)

/**< Invalidate share memory pool. */
#define SHM_INVALIDATE          0

/**< Invalidate share memory handle. */
#define SHM_HANDLE_INVALIDATE   ((UINT32)-1)

/** \typedef SHM_HANDLE
 *  \brief SHM handle is the key that operate the share memory.
 */
typedef UINT32  SHM_HANDLE;

///////////////////////////////////////////////////////////////////////////////
//! [Part4] Declaration of local/global variables
///////////////////////////////////////////////////////////////////////////////
#ifdef __cplusplus
extern "C"
{
#endif
///////////////////////////////////////////////////////////////////////////////
//! [Part5] Declarations of local static functions
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//! [Part6] Global functions
///////////////////////////////////////////////////////////////////////////////

/** \fn HRESULT SHM_Allocate(
 *       PARAM_IN      SHM_TYPE    eMemType,
 *       PARAM_IN      UINT32          uiSize,
 *       PARAM_IN      UINT32          uiAlign,
 *       PARAM_OUT     SHM_HANDLE  *phShm);
 *
 *  \brief This function is used to allocate a chunk of shared memory
 *         of a given type supported by AMP.
 *
 *         It always allocates physically contiguous 'shared memory',
 *         which can be used for inter-process communication or by the
 *         drivers (as opposed to 'system memory' which is normal
 *         Linux memory). It can allocate cached or uncached memory,
 *         or allocate for a a specific purpose: currently 'buffer
 *         descriptor' and 'video frame' are defined.
 *
 *         The video buffer pool is intended to hold video frames,
 *         which are typically large allocations, and it's separated
 *         in order to reduce memory fragmentation.
 *
 *         In the normal case, a SHM memory block is allocated which
 *         is large enough to hold the requested memory block, any
 *         padding required due to the alignment, and an internal
 *         header structure. In this case \c uiSize specifies the size
 *         of the memory block to be available to the caller.
 *
 *         As a special case, when allocating a buffer descriptor
 *         through \c eMemType == \c SHM_BUFDESC, or when \c
 *         uiAlign == 0, the space for the internal header is taken
 *         from the requested memory block size, so in this case the
 *         \c uiSize parameter specifies the total size of the
 *         allocation.
 *
 *         The size of the internal header depends on the internal
 *         implementation and can not be determined by the caller.
 *
 *         The memory type to allocate is controlled by the \c eMemType
 *         parameter.
 *
 *         The output parameter \c phShm is a shared memory handle. In
 *         case this function fails, the output parameter is not
 *         touched. The virtual address of the allocated shared
 *         memory can be retrieved by calling
 *         SHM_GetVirtualAddress(). This is the only way for the
 *         caller to read/write the allocated memory.
 *
 *         Note:1. If the memory will later be read by a hardware, any cached
 *                 data must be flushed by calling SHM_CleanCache() after
 *                 writing to the memory.
 *
 *              2. The physical address of a shared memory handle can be
 *                 retrieved by calling SHM_GetPhysicalAddress().
 *
 *              3. A handle from SHM_Allocate() can be freed with
 *                 SHM_Release().
 *
 *              4. Calling this function will automatically initialize the AMP
 *                 SHM subsystem, if it is not already initialized.
*
 *  \param[in]  eMemType The memory type to be allocated.
 *
 *  \param[in]  uiSize The memory size to be allocated
 *
 *  \param[in]  uiAlign The required alignment for the allocated
 *                      memory. 0 means no alignment, and additionally
 *                      uses space from \c uiSize to store the
 *                      internal header. Any integer alignment is
 *                      supported.
 *
 *  \param[out] phShm Handle to shared memory.
 *
 *  \retval SUCCESS allocation succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM eMemType is not a recognized memory type,
 *          or phShm is a NULL pointer.
 *  \retval MODULE_MEM|ERR_NOSHM    the allocation failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 *  \sa SHM_Release
 */
HRESULT SHM_Allocate(
              SHM_TYPE    eMemType,
              UINT32          uiSize,
              UINT32          uiAlign,
              SHM_HANDLE  *phShm);

/** \fn HRESULT SHM_Release(
 *       PARAM_IN      SHM_HANDLE  hShm);
 *
 *  \brief This function used to free shm with Shm Handle.
 *
 *         SHM_Release() is paired with SHM_Allocate().
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *         A ref count is introduced to maintian shm alloc/free. The count will
 *         be decreased if API i called. Only when the count is 0, the shm will
 *         be freed.
 *
 *  \param hShm the share memory handle to be freed.
 *
 *  \retval SUCCESS Release succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    the allocation failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Alloc
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_Release(
              SHM_HANDLE  hShm);

/** \fn HRESULT SHM_Import(
 *      PARAM_IN      int             gid,
 *      PARAM_IN      SHM_TYPE    eMemType,
 *      PARAM_IN      UINT32          uiAlign,
 *      PARAM_OUT     SHM_HANDLE  *phShm);
 *
 *  \brief This function is used to import one SHM handle with ion gid.
 *
 *         Some internal structure will be created to maintain this share
 *         memory. The SHM handle will be return for user to call SHM API.
 *
 *         Note: This API only will be called to make compatible for
 *               ion user space API.
 *
 *  \param gid      The ion SHM gid.
 *  \param eMemType The memory type for this memory.
 *  \param uiAlign  The alignment of the shm area.
 *  \param phShm    Returned the Shm Handle.
 *
 *  \retval SUCCESS construct succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM iShareFd is an invalid one, or mmap fail.
 *  \retval MODULE_MEM|ERR_NOSHM    Import failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Discard
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_Import(
              int             gid,
              SHM_TYPE    eMemType,
              UINT32          uiAlign,
             SHM_HANDLE  *phShm);

/** \fn HRESULT SHM_Discard(
 *       PARAM_IN      SHM_HANDLE  hShm);
 *
 *  \brief This function used to discard the shm that imported before.
 *
 *         SHM_Discard() is paired with SHM_Import().
 *
 *         The shm data area won't be touched but free the shm header.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *  \param hShm the memory handle to be discard.
 *
 *  \retval SUCCESS Succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    Failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Import
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_Discard(
              SHM_HANDLE  hShm);

/** \fn HRESULT SHM_Ref(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_OUT     VOID            **ppVirtAddr);
 *
 *  \brief This function used to ref a shm.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be frees before.
 *
 *  \param hShm the memory handle to be ref.
 *  \param ppVirtAddr Return the virtual address of this process.
 *
 *  \retval SUCCESS Ref succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    Ref failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_Ref(
              SHM_HANDLE  hShm,
             VOID            **ppVirtAddr);

/** \fn HRESULT SHM_Unref(
 *       PARAM_IN      SHM_HANDLE  hShm);
 *
 *  \brief This function used to un-refer a shm.
 *
 *         SHM_Unref() is paired with SHM_Ref().
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *  \param hShm the memory handle to be unref.
 *
 *  \retval SUCCESS unref succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    unref failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_Unref(
              SHM_HANDLE  hShm);

/** \fn HRESULT SHM_GetStatus(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_OUT     BOOL *pValid,
 *       PARAM_OUT     SHM_TYPE *pType,
 *       PARAM_OUT     UINT32 *pRefCnt);
 *
 *  \brief This function used to get the status by SHM handle. It also will
 *         debug fucntion for user.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *  \param hShm the memory handle.
 *  \param pValid Return TRUE if SHM handle is valid one, otherwise FALSE.
 *  \param pType Return the SHM type.
 *  \param pRefCnt Return the ref count of SHM.
 *
 *  \retval SUCCESS GetStatus succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    GetStatus failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_GetStatus(
              SHM_HANDLE  hShm,
             BOOL *pValid,
             SHM_TYPE *pType,
             UINT32 *pRefCnt);

/** \fn SHM_CleanCache(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_IN      UINT32          uiOffset,
 *       PARAM_IN      UINT32          uiSize);
 *
 *  \brief This function used to clean share memory cache.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *         The parameters \c uiSize and \c uiOffset will be checked to avoid
 *         the dangerous case -- out of the shm range.
 *
 *  \param hShm the memory handle.
 *  \param uiOffset The offset of shm start.
 *  \param uiSize The share memory size.
 *
 *  \retval SUCCESS CleanCache succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    CleanCache failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_CleanCache(
              SHM_HANDLE  hShm,
              UINT32          uiOffset,
              UINT32          uiSize);

/** \fn SHM_InvalidateCache(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_IN      UINT32          uiOffset,
 *       PARAM_IN      UINT32          uiSize);
 *
 *  \brief This function used to invalidate share memory cache.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *         The parameters \c uiSize and \c uiOffset will be checked to avoid
 *         the dangerous case -- out of the shm range.
 *
 *  \param hShm the memory handle.
 *  \param uiOffset The offset of shm start.
 *  \param uiSize The share memory size.
 *
 *  \retval SUCCESS InvalidateCache succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    InvalidateCache failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_InvalidateCache(
              SHM_HANDLE  hShm,
              UINT32          uiOffset,
              UINT32          uiSize);

/** \fn SHM_GetVirtualAddress(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_IN      UINT32          uiOffset,
 *       PARAM_OUT     void            **pVirtAddr);
 *
 *  \brief This function used to get share memory cacheable virtual address.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *         The parameters \c uiSize will be checked to avoid
 *         the dangerous case -- out of the shm range.
 *
 *  \param hShm the memory handle.
 *  \param uiOffset The offset of shm start.
 *  \param pVirtAddr The share memory cacheable virtual address.
 *
 *  \retval SUCCESS GetVirtualAddress succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    GetVirtualAddress failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_GetVirtualAddress(
              SHM_HANDLE  hShm,
              UINT32          uiOffset,
             void            **pVirtAddr);

/** \fn SHM_GetPhysicalAddress(
 *       PARAM_IN      SHM_HANDLE  hShm,
 *       PARAM_IN      UINT32          uiOffset,
 *       PARAM_OUT     void            **pPhyAddr);
 *
 *  \brief This function used to get share memory physical from shm offset.
 *
 *         The parameter \c hShm will be strictly checked before the share
 *         memory is freed. ERR_NOSHM will be returned to indicate that
 *         the shm doesn't exist any more, it may be freed before.
 *
 *         The parameters \c uiOffset will be checked to avoid
 *         the dangerous case -- out of the shm range.
 *
 *  \param hShm the memory handle.
 *  \param uiOffset The offset of shm start.
 *  \param pPhyAddr Return the share memory physical address.
 *
 *  \retval SUCCESS GetVirtualAddress succeeded
 *  \retval MODULE_MEM|ERR_ERRPARAM hShm is an invalid one.
 *  \retval MODULE_MEM|ERR_NOSHM    GetVirtualAddress failed
 *
 *  \sa SHM_TYPE
 *  \sa SHM_Construct
 *  \sa SHM_CleanCache
 *  \sa SHM_GetVirtualAddress
 *  \sa SHM_GetPhysicalAddress
 */
HRESULT SHM_GetPhysicalAddress(
              SHM_HANDLE  hShm,
              UINT32          uiOffset,
             void            **pPhyAddr);

#ifdef __cplusplus
}
#endif


#endif  /* __SHM_H__ */
