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
* \file    lcdc_device.h
*
* \brief   Internal LCDC device context and backend resource definitions.
*
* This header contains the private runtime state used by the LCDC driver.
* The public API remains defined in lcdc.h.
*
*/

#ifndef _LCDC_DEVICE_H_
#define _LCDC_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "lcdc.h"
#include "lcdc_bcm.h"
#include "framequeue.h"

/**
* \defgroup group_lcdc_device_internal LCDC Internal Device Context
* \ingroup  group_lcdc_driver
* \{
* \brief Internal (private) LCDC device state, not part of the public API.
*/

/**
 * \brief BCM buffer pool structure.
 *
 * A pool of BCM buffers containing the array
 * and a pointer to the currently active buffer.
 */
typedef struct {
    BCMBUF  buffers[BCM_BUF_COUNT]; /**< Array of BCM buffers. */
    BCMBUF *current;                /**< Pointer to the active BCM buffer. */
} BcmBufferPool_t;

/**
 * \brief DHUB configuration queue pool structure.
 *
 * A pool of DHUB configuration queues containing the array
 * and a pointer to the currently active queue.
 */
typedef struct {
    DHUB_CFGQ queues[BCM_BUF_COUNT]; /**< Array of DHUB config queues. */
    DHUB_CFGQ *current;              /**< Pointer to the active config queue. */
} ConfigQueuePool_t;

/**
 * \brief VBI/BCM resource structure.
 *
 * Contains BCM buffers, configuration queues, and synchronization resources
 * for VBI (Vertical Blanking Interval) operations.
 */
struct VbiBcmResources {
    BcmBufferPool_t bcm_buffers;           /**< Pool of VBI BCM buffers. */
    ConfigQueuePool_t dma_config_queues;   /**< Pool of DMA configuration queues. */
    ConfigQueuePool_t bcm_config_queues;   /**< Pool of BCM configuration queues. */
    uint8_t bcm_enable;                    /**< BCM enable flag. */
    uint8_t bcm_autopush_en;               /**< BCM auto-push enable flag. */
    MV_OSAL_HANDLE_MUTEX_t lock;           /**< Mutex to protect all VBI resources. */
};

/**
 * \brief LCDC device context structure.
 *
 * Holds complete runtime state, configuration, and resources for an LCDC instance.
 * This structure is internal to the driver; external consumers only ever hold
 * an opaque lcdc_device_t pointer obtained from lcdc_create().
 */
struct lcdc_device {
    /* Frame Management */
    FRAMEQUEUE inputq;                     /**< Input frame buffer queue. */
    FRAMEQUEUE outputq;                    /**< Recycle (completed) frame buffer queue. */
    void *current_frame;                   /**< Currently active frame. */
    void *previous_frame;                  /**< Previously displayed frame. */

    /* Resources */
    VbiBcmResources_t res;                 /**< Resource descriptor for backend usage. */
    uintptr_t base_addr;                   /**< LCDC base register address. */

    /* DMA / Interrupt Channels */
    int dmaRID_Y_R;                        /**< DMA Read channel ID for Y (luma). */
    int dmaRID_C_R;                        /**< DMA Read channel ID for C (chroma). */
    int dhubID;                            /**< DHUB channel ID. */
    int intrID;                            /**< Internal interrupt ID (driver-level). */
    int intrNo;                            /**< GIC interrupt number (hardware-level). */

    /* Statistics */
    int interrupt_count;                   /**< Number of LCDC interrupts handled. */
    int underrun_count;                    /**< Number of underrun events detected. */

    /* Display Format / Ordering */
    int m_srcfmt;                          /**< Source format (e.g., RGB888, RGB565). */
    int m_order;                           /**< Pixel order (e.g., RGB/BGR). */
    int m_1bpp_scl;                        /**< 1BPP scaling configuration. */

    /* Displayed Content Dimensions */
    uint32_t content_width;                /**< Active content width (may be <= panel width). */
    uint32_t content_height;               /**< Active content height (may be <= panel height). */
    uint8_t  updateCfg;                    /**< Configuration update flag. */
};

/** \} */  /* end of group_lcdc_device_internal */

#ifdef __cplusplus
}
#endif

#endif //_LCDC_DEVICE_H_
