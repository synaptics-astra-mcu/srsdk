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
* \file    lcdc_bcm.h
*
* \brief   This file contains the BCM buffer pool
*          and DHUB configuration queue management API for the LCDC driver.
*
*/

#ifndef _LCDC_BCM_H_
#define _LCDC_BCM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "com_type.h"

/**
* \defgroup group_lcdc_bcm_driver LCDC BCM
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC BCM module manages BCM buffers and DHUB
* configuration queues used to program display register writes through
* the DMA engine.
*
*/

/*******************************************************************************
 *                              Macros
 *******************************************************************************/

#define LCDC_BCM_QID   1
#define BCM_BUF_COUNT 0x2
#define BCM_BUFFER_SIZE      (1*1024)       /* DDR - 0x17700 , ITCM/DTCM/PSRAM - 68000 or 0x109A0 */

typedef struct VbiBcmResources VbiBcmResources_t;

typedef struct DHUB_CFGQ_T {
    unsigned int handle;
    int shm_offset;
    int *addr;
    int len;
    unsigned int *phy_addr;
} DHUB_CFGQ;

/* structure of a buffer descriptor */
/* a buffer descriptor contains the pointers of the entire buffer and sub-buffers */
typedef struct BCMBUF_T {
    /*Note: Ensure the following order matches the order of hal_dhub.c:VIP_BCMBUF
     * 'writer' is updated inside hal_dhub.c:clear functions */
    unsigned int *head;          // head of total BCM buffer
    unsigned int *tail;          // tail of the buffer, used for checking wrap around
    unsigned int *writer;        // write pointer of queue, update with shadow_tail with commit
    int size;                    // size of total BCM buffer
    unsigned int handle;
    int shm_offset;
    int subID;                   // sub-buffer ID currently in use
    int *phy_addr;
} BCMBUF;

typedef enum {
        BCM_SCHED_Q0 = 0,
        BCM_SCHED_Q1,
        BCM_SCHED_Q2,
        BCM_SCHED_Q3,
        BCM_SCHED_Q4,
        BCM_SCHED_Q5,
        BCM_SCHED_Q6,
        BCM_SCHED_Q7,
        BCM_SCHED_Q8,
        BCM_SCHED_Q9,
        BCM_SCHED_Q10,
        BCM_SCHED_Q11,
        BCM_SCHED_Q12,
        BCM_SCHED_Q13,
        BCM_SCHED_Q14,
        BCM_SCHED_Q15,
        BCM_SCHED_Q16,
        BCM_SCHED_Q17,
        BCM_SCHED_Q18,
} ENUM_BCM_SCHED_QID;

/** \} */  /* end of group_lcdc_bcm_driver macros/types */

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_lcdc_bcm_functions BCM Functions
* \ingroup group_lcdc_bcm_driver
* \{
* \brief BCM buffer pool and scheduler queue management functions
*/

/**
 * \brief Acquire the BCM resource lock.
 *
 * Disables interrupts via MV_OSAL_Mutex_Lock() to protect concurrent access
 * to BCM buffers and configuration queues. Must be paired with LCDC_BCM_Unlock().
 *
 * \param[in] res Pointer to the VBI BCM resource descriptor.
 */
void LCDC_BCM_Lock(VbiBcmResources_t *res);

/**
 * \brief Release the BCM resource lock.
 *
 * Re-enables interrupts via MV_OSAL_Mutex_Unlock(). If \p use_vbi is non-zero,
 * the current BCM buffer is committed and a VBI-triggered DMA transfer is
 * scheduled before the lock is released.
 *
 * \param[in] res     Pointer to the VBI BCM resource descriptor.
 * \param[in] use_vbi Non-zero to schedule a VBI-triggered BCM commit before unlock,
 *                zero to release the lock without submitting.
 */
void LCDC_BCM_Unlock(VbiBcmResources_t *res, int use_vbi);

/**
 * \brief Initialize BCM buffer resources.
 *
 * Allocates and initializes the BCM command buffers, DMA configuration queues,
 * and BCM configuration queues within the VBI resource descriptor. Also
 * initializes the BCM scheduler queue.
 *
 * \param[in] res Pointer to the VBI BCM resource descriptor to initialize.
 * \return MV_LCDC_OK on success, negative error code on failure.
 */
INT LCDC_BCM_Init_Resources(VbiBcmResources_t *res);

/**
 * \brief Release all BCM buffer resources.
 *
 * Destroys all BCM command buffers and configuration queues previously
 * allocated by LCDC_BCM_Init_Resources(). Safe to call if initialization
 * was only partially completed.
 *
 * \param[in] res Pointer to the VBI BCM resource descriptor to deinitialize.
 */
void LCDC_BCM_DeInit_Resources(VbiBcmResources_t *res);

/**
 * \brief Flush a BCM scheduler queue.
 *
 * Issues a flush command to the BCM hardware scheduler for the given queue
 * ID, discarding any pending entries. Typically called during stop or reset
 * to ensure no stale commands are executed.
 *
 * \param[in] QID BCM scheduler queue ID (BCM_SCHED_Q* enum value).
 */
void LCDC_BCM_SCHED_QueueFlush(UNSG32 QID);

/**
 * \brief Configure the trigger event source for a BCM scheduler queue.
 *
 * Sets the hardware mux so that the specified BCM scheduler queue is
 * triggered by \p TrigEvent (e.g., a VPP interrupt or VBI event).
 *
 * \param[in] QID       BCM scheduler queue ID (BCM_SCHED_Q* enum value).
 * \param[in] TrigEvent Hardware trigger event index to associate with the queue.
 */
void LCDC_BCM_SCHED_SetMux(UNSG32 QID, UNSG32 TrigEvent);

/**
 * \brief Allocate and initialize a BCM command buffer.
 *
 * Allocates \p size bytes of shared memory, sets up the head/tail/writer
 * bookkeeping pointers, and prepares the buffer for use with
 * LCDC_BCMBUF_Write() and LCDC_BCMBUF_HardwareTrans().
 *
 * \param[in] pbcmbuf Pointer to the BCMBUF structure to initialize.
 * \param[in] size    Size in bytes to allocate for the command buffer.
 * \return MV_LCDC_OK on success, negative error code on allocation failure.
 */
INT LCDC_BCMBUF_Create(BCMBUF *pbcmbuf, int size);

/**
 * \brief Destroy a BCM command buffer and free its memory.
 *
 * Releases the shared memory backing the buffer and resets all
 * bookkeeping fields in the BCMBUF structure.
 *
 * \param[in] pbcmbuf Pointer to the BCMBUF structure to destroy.
 * \return MV_LCDC_OK on success, negative error code on failure.
 */
INT LCDC_BCMBUF_Destroy(BCMBUF *pbcmbuf);

/**
 * \brief Append a register write entry to a BCM command buffer.
 *
 * Writes an (address, value) pair at the current write pointer position
 * and advances the pointer. The entry will be executed by the BCM hardware
 * DMA engine when LCDC_BCMBUF_HardwareTrans() is called.
 *
 * \param[in] pbcmbuf Pointer to the target BCM command buffer.
 * \param[in] address Target register address.
 * \param[in] value   Value to write to the register.
 * \return MV_LCDC_OK on success, MV_LCDC_EBCMBUFFULL if the buffer is full.
 */
INT LCDC_BCMBUF_Write(BCMBUF *pbcmbuf, UINT32 address, UINT32 value);

/**
 * \brief Submit a BCM command buffer to the hardware DMA engine.
 *
 * Programs the dHub DMA channel to execute all (address, value) entries
 * accumulated in the buffer. If \p block is non-zero the call spins until
 * the DMA transfer completes; otherwise it returns immediately.
 *
 * \param[in] pbcmbuf Pointer to the BCM command buffer to transfer.
 * \param[in] block   Non-zero to wait for transfer completion, zero for non-blocking.
 */
void LCDC_BCMBUF_HardwareTrans(BCMBUF *pbcmbuf, INT block);

/** \} */  /* end of group_lcdc_bcm_functions */
/** \} */  /* end of group_lcdc_bcm_driver */

#ifdef __cplusplus
}
#endif

#endif //_LCDC_BCM_H_
