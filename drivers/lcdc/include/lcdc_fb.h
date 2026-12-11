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
* \file    lcdc_fb.h
*
* \brief   This file contains the frame buffer descriptor structures and
*          frame queue push/pop API used by the LCDC driver.
*
*/

#ifndef _LCDC_FB_H_
#define _LCDC_FB_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
* \defgroup group_lcdc_fb_driver LCDC Frame Buffer
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC Frame Buffer module defines the frame buffer descriptor and
* provides the frame queue push/pop API used to submit and recycle
* frames for display.
*
*/

/*******************************************************************************
 *                              Data Structures
 *******************************************************************************/

typedef struct {
    void     *m_pbuf_start;         /**< Start address of main buffer (Y or packed RGB). */
    void     *m_buf_pbuf_start_UV;  /**< Start address for UV/chroma plane (if applicable). */
    uint8_t  m_srcfmt;              /**< Source pixel format (matches lcdc_pix_fmt enum values). */
    uint8_t  m_order;               /**< Pixel order (e.g., RGB or BGR - define as macro/enum). */
    uint8_t  m_errflag;             /**< Error flag for this buffer. */
    uint32_t m_buf_stride;          /**< Buffer stride in bytes (per line). */
    uint32_t m_bits_per_pixel;      /**< Bits per pixel (for packed formats). */
    uint32_t m_content_width;       /**< Content width in pixels. */
    uint32_t m_content_height;      /**< Content height in pixels. */
    uint32_t m_datasize;            /**< Total data size in bytes. */
    lcdc_scale_mode_t scale_mode;   /**< Scaling mode to be applied (if any). */
} VBUF_INFO;

typedef struct
{
    void           *user_data;              /**< User-defined data, not used by the video decoder. */
    unsigned int    base_addr;              /**< Base address of the frame buffer (physical address). */
    unsigned int    size;                   /**< Buffer size. */
    unsigned int    id;                     /**< Buffer ID assigned by the buffer allocator, not used by the video decoder. */
} vdec_vid_buf_desc_t;

#define VDEC_VID_BUF_DESC   vdec_vid_buf_desc_t

/* LCDC_FB_COUNT: Number of frame buffers (1=single, 2=double buffering).
 * Override at compile time with -DLCDC_FB_COUNT=2 */
#ifndef LCDC_FB_COUNT
#define LCDC_FB_COUNT 1
#endif

/** \} */  /* end of group_lcdc_fb_driver data structures */

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_lcdc_fb_functions Frame Buffer Functions
* \ingroup group_lcdc_fb_driver
* \{
* \brief Frame buffer queue push/pop functions
*/

/**
 * \brief Retrieve the next frame buffer descriptor for DLR display update.
 *
 * Dequeues the next pending frame from the device input queue and returns
 * its VBUF_INFO descriptor so the caller can program the DLR DMA registers.
 * The frame remains owned by the hardware until recycled via lcdc_popframe().
 *
 * \param[in] dev LCDC device handle.
 * \return Pointer to the VBUF_INFO descriptor of the next frame, or NULL if
 *         no frame is available.
 */
VBUF_INFO *lcdc_dlr_frameupdate(lcdc_device_t* dev);

/**
 * \brief Enqueue a frame for LCDC display processing.
 *
 * \param[in] dev LCDC device context that owns the frame queues.
 * \param[in] frame Frame descriptor pointer to enqueue.
 * \return MV_LCDC_OK on success.
 * \return MV_LCDC_EFRAMEQFULL if the input queue is full and the frame is rejected.
 */
int lcdc_pushframe(lcdc_device_t *dev, void *frame);

/**
 * \brief Dequeue and return the next completed frame from the output queue.
 *
 * Retrieves a frame that has been fully displayed and is ready to be
 * recycled or reused by the application layer.
 *
 * \param[in] dev LCDC device handle.
 * \return Pointer to the recycled frame, or NULL if the output queue is empty.
 */
void *lcdc_popframe(lcdc_device_t *dev);

/** \} */  /* end of group_lcdc_fb_functions */
/** \} */  /* end of group_lcdc_fb_driver */

#ifdef __cplusplus
}
#endif

#endif //_LCDC_FB_H_
