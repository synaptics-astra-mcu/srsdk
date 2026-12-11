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
* \file    lcdc.c
*
* \brief   This file contains the API implementation for the LCDC (Low-Power
*          Display Controller) driver. It provides functions for device creation,
*          frame management, configuration, and power control.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <string.h>
#include "lcdc.h"
#include "lcdc_device.h"
#include "lcdc_log.h"
#include "lcdc_hal.h"
#include "lcdc_wrap.h"
#include "lcdc_dhub.h"
#include "avio_Dhub.h"
#include "avio.h"
#include "lcdc_fb.h"
#include "lcdc_bcm.h"
#include "lcdc_shm.h"

/***************************************************************************//**
*                              Variable definitions
******************************************************************************/

/** \brief Default LCDC display configuration used when a client creates a new device. */
static lcdc_display_config_t default_lcdc_config = {
    .format = RGB888_CONFIG1,
    .swap_mode = LCDC_SWAP_NONE,
    .color_invert = 0,
    .background_color = 0xff,
    .polarity = {
        .hsync_active_high = 1,
        .vsync_active_high = 1,
        .de_active_high = 0,
        .pclk_active_rising = 1
    },
    .frame_sync_type = FRAME_SYNC_FRAME_DONE,
    .timing = {
        .width = 800,
        .height = 1280,
        .pixel_clock_hz = 75000, /* in KHz */
        .hsync = {
            .pulse_width = 152,
            .back_porch = 60,
            .front_porch = 60
        },
        .vsync = {
            .pulse_width = 32,   /* vsync 5; 5+4+36 */
            .back_porch = 14,
            .front_porch = 16
        }
    },
    .position = 0,
    .color_1bpp_0 = 0x000000,  /* 1BPP bit 0 color: black (default) */
    .color_1bpp_1 = 0xffffff   /* 1BPP bit 1 color: white (default) */
};

/**
 * \brief Performs software initialization of the LCDC device.
 *
 * Creates and initializes an LCDC device with default display configuration.
 * This function should be called during system boot to set up the display
 * controller infrastructure.
 *
 * \param[out] dev  Pointer to device handle pointer (will be allocated).
 * \param[out] dCfg Pointer to display config pointer (will be allocated).
 *
 * \return MV_LCDC_OK on success, MV_LCDC_ENOMEM if memory allocation fails.
 *
 * \ingroup group_lcdc_functions
 */
int lcdc_create(lcdc_device_t **dev, lcdc_display_config_t **dCfg){
    *dev = lcdc_create_dev();
    if (*dev == NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "ERROR:device_sw_init\r\n");
        return MV_LCDC_ENOMEM;
    }
    *dCfg = lcdc_alloc_dispCfg();
    if (*dCfg == NULL) {
        GaloisFree(*dev); *dev = NULL;
        LOG_ERROR(LOG_MOD_LCDC, "ERROR:dispCfg \r\n");
        return MV_LCDC_ENOMEM;
    }
    memcpy(*dCfg, &default_lcdc_config, sizeof(lcdc_display_config_t));
    return MV_LCDC_OK;
}

/**
 * \brief Starts LCDC operation with the specified display configuration.
 *
 * Initializes the LCDC hardware and begins display operations using
 * the provided configuration.
 *
 * \param[in] dev        LCDC device handle.
 * \param[in] config_out Display configuration to apply.
 */
void lcdc_start(lcdc_device_t *dev, lcdc_display_config_t *config_out){
    lcdc_wrap_start(dev, config_out);
}

/**
 * \brief Stops LCDC display operations.
 *
 * Halts the LCDC hardware and terminates display updates.
 *
 * \param[in] dev LCDC device handle.
 */
void lcdc_stop_display(lcdc_device_t *dev) {
    lcdc_wrap_stop(dev);
}

/**
 * \brief Deinitializes the LCDC device and frees associated resources.
 *
 * Releases all memory and resources allocated for the LCDC device
 * and display configuration.
 *
 * \param[in] dev  LCDC device handle.
 * \param[in] dCfg Display configuration handle.
 */
void lcdc_deinitialize(lcdc_device_t *dev, lcdc_display_config_t *dCfg) {
    if (dev != NULL) {
        LCDC_BCM_DeInit_Resources(&(dev->res));
        GaloisFree(dev);
    }
    if (dCfg != NULL) {
        GaloisFree(dCfg);
    }
}

/**
 * \brief Submits a frame buffer for display.
 *
 * Enqueues the specified frame buffer for rendering on the display.
 * The operation is asynchronous; the frame is displayed when the
 * display hardware processes it.
 *
 * \param[in] dev         LCDC device handle.
 * \param[in] framebuffer Frame buffer address to display.
 *
 * \return true on successful submission, false if rejected (e.g., queue full).
 */
bool lcdc_display_frame(lcdc_device_t *dev, void *framebuffer) {
    return (bool)lcdc_pushframe(dev, framebuffer);
}

/**
 * \brief Recycles a frame buffer after display completion.
 *
 * Retrieves a frame buffer that has finished display operations,
 * making it available for reuse. This implements a pop operation
 * from the output frame queue.
 *
 * \param[in] dev LCDC device handle.
 *
 * \return Pointer to the recycled frame buffer, or NULL if no frame is available.
 */
void *lcdc_recycle_frame(lcdc_device_t *dev){
    return lcdc_popframe(dev);
}

/**
 * \brief Allocates a frame buffer and its descriptor for LCDC display use.
 *
 * Allocates the pixel buffer plus the internal frame descriptor used by the
 * LCDC frame queue. The returned handle is opaque to the caller and must be
 * passed to lcdc_update_frame(), lcdc_get_frame_buffer(), lcdc_display_frame(),
 * and lcdc_free_frame().
 *
 * \param[in] size         Pixel buffer size in bytes.
 * \param[in] stride_bytes Buffer stride in bytes (per line).
 * \param[in] src_fmt      Source pixel format (only LCDC_PIXFMT_1BPP is supported).
 *
 * \return Opaque frame handle on success, NULL on allocation failure or
 *         unsupported format.
 */
void *lcdc_alloc_frame(unsigned int size, unsigned int stride_bytes, unsigned int src_fmt) {
    VDEC_VID_BUF_DESC *pVidBufDesc;
    VBUF_INFO *pVBufInfo;
    void *base;

    if (src_fmt != LCDC_PIXFMT_1BPP) {
        return NULL;
    }

    pVidBufDesc = (VDEC_VID_BUF_DESC *)GALOIS_32_MALLOC(sizeof(VDEC_VID_BUF_DESC));
    if (pVidBufDesc == NULL) {
        return NULL;
    }

    pVBufInfo = (VBUF_INFO *)GALOIS_32_MALLOC(sizeof(VBUF_INFO));
    if (pVBufInfo == NULL) {
        GaloisFree(pVidBufDesc);
        return NULL;
    }

    base = (void *)GALOIS_1K_MALLOC(size);
    if (base == NULL) {
        GaloisFree(pVBufInfo);
        GaloisFree(pVidBufDesc);
        return NULL;
    }

    memset(pVBufInfo, 0, sizeof(VBUF_INFO));
    pVBufInfo->m_pbuf_start = base;
    pVBufInfo->m_srcfmt = (uint8_t)src_fmt;
    pVBufInfo->m_bits_per_pixel = 1;
    pVBufInfo->m_buf_stride = stride_bytes;
    pVBufInfo->m_datasize = size;

    pVidBufDesc->user_data = pVBufInfo;
    pVidBufDesc->base_addr = (unsigned int)(uintptr_t)base;
    pVidBufDesc->size = size;
    pVidBufDesc->id = 0;

    return (void *)pVidBufDesc;
}

/**
 * \brief Updates content dimensions and scale mode for an allocated frame.
 *
 * \param[in] frame        Frame handle returned by lcdc_alloc_frame().
 * \param[in] width        Content width in pixels.
 * \param[in] height       Content height in pixels.
 * \param[in] stride_bytes Buffer stride in bytes (per line).
 * \param[in] scale_mode   LCDC scale mode to apply.
 */
void lcdc_update_frame(void *frame, unsigned int width, unsigned int height,
                      unsigned int stride_bytes, unsigned int scale_mode) {
    VDEC_VID_BUF_DESC *pDesc = (VDEC_VID_BUF_DESC *)frame;
    VBUF_INFO *pinfo;

    if (pDesc == NULL) {
        return;
    }

    pinfo = (VBUF_INFO *)pDesc->user_data;
    if (pinfo == NULL) {
        return;
    }

    pinfo->m_content_width = width;
    pinfo->m_content_height = height;
    pinfo->m_buf_stride = stride_bytes;
    pinfo->scale_mode = scale_mode;
}

/**
 * \brief Retrieves the pixel buffer address for an allocated frame.
 *
 * \param[in] frame Frame handle returned by lcdc_alloc_frame().
 *
 * \return Pointer to the pixel buffer, or NULL if frame is NULL.
 */
void *lcdc_get_frame_buffer(void *frame) {
    VDEC_VID_BUF_DESC *pDesc = (VDEC_VID_BUF_DESC *)frame;

    if (pDesc == NULL) {
        return NULL;
    }

    return (void *)(uintptr_t)pDesc->base_addr;
}

/**
 * \brief Frees a frame previously allocated with lcdc_alloc_frame().
 *
 * \param[in] frame Frame handle to free. Safe to call with NULL.
 */
void lcdc_free_frame(void *frame) {
    VDEC_VID_BUF_DESC *pDesc = (VDEC_VID_BUF_DESC *)frame;
    VBUF_INFO *pinfo;

    if (pDesc == NULL) {
        return;
    }

    pinfo = (VBUF_INFO *)pDesc->user_data;
    if (pinfo != NULL) {
        if (pinfo->m_pbuf_start != NULL) {
            GaloisFree(pinfo->m_pbuf_start);
        }
        GaloisFree(pinfo);
        pDesc->user_data = NULL;
    }

    memset(pDesc, 0, sizeof(VDEC_VID_BUF_DESC));
    GaloisFree(pDesc);
}

/**
 * \brief Suspends the LCDC device and hands display ownership to the A55.
 *
 * Disables the LCDC IRQ and transfers display responsibility to the other
 * processor, e.g., prior to a low-power suspend transition.
 *
 * \param[in] dev LCDC device handle.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lcdc_suspend(lcdc_device_t *dev) {
    return lcdc_set_power(dev, LCDC_POWER_SUSPEND);
}

/**
 * \brief Resumes the LCDC device and arms the resume-sync handshake.
 *
 * Re-enables the LCDC IRQ, returns display ownership to the M52, and arms
 * the resume-sync gate so a caller can wait for the LCDC interrupt handler
 * to signal that the post-resume sync point has been reached.
 *
 * \param[in] dev LCDC device handle.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lcdc_resume(lcdc_device_t *dev) {
    unsigned int ret = lcdc_set_power(dev, LCDC_POWER_RESUME);
    lcdc_arm_resume_sync(true);
    return ret;
}

/**
 * \brief Retrieves the current interrupt count for the LCDC device.
 *
 * Returns the total number of LCDC interrupts handled since initialization.
 *
 * \param[in] dev LCDC device handle.
 *
 * \return Current interrupt count, or 0 if dev is NULL.
 */
uint32_t lcdc_get_interrupt_count(lcdc_device_t *dev) {
    if (dev != NULL) {
        return dev->interrupt_count;
    }
    return 0;
}
