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
 * \file    lp_disp_frame.h
*
* \brief   This file contains the boot/test pattern generation API used by
*          the LP_DISP LCDC wrapper to push frames to the display.
*
*/

#ifndef _LP_DISP_FRAME_H_
#define _LP_DISP_FRAME_H_

#include "lcdc.h"

/* Pattern selection IDs for 1BPP display content. */
#define LP_DISP_PATTERN_CLOCK        0
#define LP_DISP_PATTERN_CHECKER      1

/**
 * \brief Push a generated frame to LCDC display path.
 *
 * Creates or reuses an internal frame buffer, generates the requested
 * pattern content, and submits the frame to the LCDC device.
 *
 * \param[in] dev LCDC device handle.
 * \param[in] width Output content width in pixels.
 * \param[in] height Output content height in pixels.
 * \param[in] scale_mode LCDC scale mode for the generated content.
 * \param[in] pattern Pattern selector ID.
 * \param[in] src_fmt Source pixel format selector.
 *
 * \return MV_LCDC_OK on success, negative error code on failure.
 */
int lp_disp_frame_pushframe(lcdc_device_t* dev, unsigned int width, unsigned int height, unsigned int scale_mode, int pattern, unsigned int src_fmt);

/**
 * \brief Release internally allocated frame descriptors and buffers.
 */
void lp_disp_frame_destroy_vbuf_desc(void);

/**
 * \brief Generate a 1BPP pattern into the destination buffer.
 *
 * Supports counter, checker, and text pattern IDs.
 *
 * \param[out] buff Destination frame buffer.
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[in] stride_bytes Frame stride in bytes.
 * \param[in] pattern_type Pattern selector ID.
 *
 * \return 0 on success, negative error code on failure.
 */
int lp_disp_frame_generate_1bpp_pattern(volatile unsigned char *buff, unsigned int width, unsigned int height, unsigned int stride_bytes, int pattern_type);

/**
 * \brief Generate centered 0-9 counter glyph pattern in 1BPP buffer.
 *
 * \param[out] buff Destination frame buffer.
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[in] stride_bytes Frame stride in bytes.
 * \param[in] pattern_type Counter pattern selector ID.
 *
 * \return 0 on success, negative error code on failure.
 */
int lp_disp_frame_generate_1bpp_counter(volatile unsigned char *buff, unsigned int width, unsigned int height, unsigned int stride_bytes, int pattern_type);

/**
 * \brief Generate centered hh:mm clock pattern in 1BPP buffer.
 *
 * The separator ':' blinks at 1 Hz.
 *
 * \param[out] buff Destination frame buffer.
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[in] stride_bytes Frame stride in bytes.
 *
 * \return 0 on success, negative error code on failure.
 */
int lp_disp_frame_generate_1bpp_clock(volatile unsigned char *buff, unsigned int width, unsigned int height, unsigned int stride_bytes);

/**
 * \brief Advance LP display clock state by one second.
 *
 * Called periodically by the LP display task so clock time advances even when
 * the MCU is not actively pushing frames.
 */
void lp_disp_frame_clock_tick(void);

#endif //_LP_DISP_FRAME_H_
