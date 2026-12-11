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
 * \file    lp_disp_frame.c
*
* \brief   This file contains the boot/test pattern generation implementation
*          used by the LP_DISP LCDC wrapper to push frames to the display.
*
*/

#include "lcdc.h"
#include "lcdc_log.h"
#include <string.h>
#include "lp_disp_frame.h"

#include "font_bitmap_64x96.h"

#if CONFIG_MODULE_CACHE_ENABLED
#include "cache.h"

static void lp_disp_frame_cache_clean(volatile unsigned char *buff, unsigned int size)
{
    cache_clean_addr((int *)buff, size);
}
#else
static void lp_disp_frame_cache_clean(volatile unsigned char *buff, unsigned int size)
{
    (void)buff;
    (void)size;
}
#endif

#if (LCDC_FB_COUNT == 2)
static void *pLCDCFrameDesc[2] = {NULL, NULL};
#else
static void *pLCDCFrameDesc[1] = {NULL};
#endif

/**
 * \brief Calculate 1BPP frame size and stride.
 *
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[out] stride_bytes Output stride in bytes.
 *
 * \return Total frame size in bytes.
 */
unsigned int lp_disp_frame_1bpp_framesize(unsigned int width,
                                         unsigned int height,
                                         unsigned int *stride_bytes)
{
    unsigned int stride_byte;

    if (width % 128)
        stride_byte = ((width / 128 + 1) * 128) / 8;
    else
        stride_byte = (width + 7) / 8;

    if (stride_bytes != NULL)
        *stride_bytes = stride_byte;

    return stride_byte * height;
}

void lp_disp_frame_destroy_vbuf_desc(void)
{
    int i;
    for (i = 0; i < LCDC_FB_COUNT; i++) {
        lcdc_free_frame(pLCDCFrameDesc[i]);
        pLCDCFrameDesc[i] = NULL;
    }
}

static char text_1bpp_c[4][16] = {
    "20-08-2026     ",
    "SL2610 MCU DSI ",
    "INPFMT - 1BPP  ",
    "OUTPUT - RGB888"
};

static inline void lp_disp_frame_set_pixel(uint8_t *buf, int stride, int x, int y, int val)
{
    int byte_index = y * stride + (x >> 3);
    int bit_index = 7 - (x & 7);

    if (val)
        buf[byte_index] |= (1 << bit_index);
    else
        buf[byte_index] &= ~(1 << bit_index);
}

static void lp_disp_frame_draw_digit_64x96(volatile unsigned char *buff,
                                           unsigned int stride_bytes,
                                           unsigned int height,
                                           unsigned int tsize,
                                           int char_index,
                                           int dest_x,
                                           int dest_y)
{
    int font_bytes_per_row = FONT_64X96_WIDTH_PIXELS / 8;
    int font_y;

    if (char_index < 0 || char_index >= FONT_64X96_TOTAL_CHARS)
        return;

    for (font_y = 0; font_y < FONT_64X96_HEIGHT_PIXELS; font_y++) {
        int frame_y = dest_y + font_y;
        int font_byte;

        if (frame_y >= (int)height)
            break;

        for (font_byte = 0; font_byte < font_bytes_per_row; font_byte++) {
            int frame_x_byte = (dest_x / 8) + font_byte;
            int font_data_index;
            unsigned char font_byte_data;
            int frame_buffer_index;

            if (frame_x_byte >= (int)stride_bytes)
                break;

            font_data_index = (font_y * font_bytes_per_row) + font_byte;
            font_byte_data = font_bitmap_64x96[char_index][font_data_index];
            frame_buffer_index = (frame_y * (int)stride_bytes) + frame_x_byte;
            if (frame_buffer_index < (int)tsize)
                buff[frame_buffer_index] = font_byte_data;
        }
    }
}

static void lp_disp_frame_draw_dot(volatile unsigned char *buff,
                                   unsigned int stride_bytes,
                                   unsigned int height,
                                   int center_x,
                                   int center_y,
                                   int size)
{
    int x;
    int y;
    int half = size / 2;
    int width = (int)stride_bytes * 8;

    for (y = center_y - half; y < center_y + half; y++) {
        if (y < 0 || y >= (int)height)
            continue;

        for (x = center_x - half; x < center_x + half; x++) {
            if (x < 0 || x >= width)
                continue;

            lp_disp_frame_set_pixel((uint8_t *)buff, (int)stride_bytes, x, y, 1);
        }
    }
}

#define LP_DISP_CLOCK_DIGIT_W     FONT_64X96_WIDTH_PIXELS
#define LP_DISP_CLOCK_DIGIT_H     FONT_64X96_HEIGHT_PIXELS
#define LP_DISP_CLOCK_COLON_W     8
#define LP_DISP_CLOCK_NUM_DIGITS  4

/* LP clock runtime in seconds since last power-on reset point. */
static unsigned int s_lp_disp_clock_elapsed_seconds = 0;

void lp_disp_frame_clock_tick(void)
{
    s_lp_disp_clock_elapsed_seconds++;
}

/**
 * \brief Generate selected 1BPP pattern into destination buffer.
 *
 * \param[out] buff Destination frame buffer.
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[in] stride_bytes Frame stride in bytes.
 * \param[in] pattern_type Pattern selector ID.
 *
 * \return 0 on success.
 */
int lp_disp_frame_generate_1bpp_pattern(volatile unsigned char *buff, unsigned int width, unsigned int height, unsigned int stride_bytes, int pattern_type)
{
    int count, x, y, value, tsize;
    static int x1, y1;
    count = 0;
    value = 0;
    tsize = stride_bytes * height;

    int z = 0, param = 0, c_sel = 0, line_cnt = 0, l_sel = 0;

    if (pattern_type == LP_DISP_PATTERN_CLOCK) {
        return lp_disp_frame_generate_1bpp_clock(buff, width, height, stride_bytes);
    }

    if (pattern_type != LP_DISP_PATTERN_CHECKER) {
        LOG_WARNING(LOG_MOD_LCDC,
                    "Unsupported pattern_type=%d, falling back to checker\n",
                    pattern_type);
    }
    for (y = 0; y < height; y++) {
        for (x = 0; x < stride_bytes; x++) {
            if (((x / 8 + y / 36) % 2 == 0) && (x < width))
                value = 0xFF;
            else
                value = 0x0;
            if ((count >= 0) && (count < tsize)) {
                buff[count++] = value;
            } else {
                if ((x1 != x) || (y1 != y)) {
                    x1 = x;
                    y1 = y;
                }
            }
        }
    }
    return 0;
}

/**
 * \brief Generate centered counter glyph (0-9) into 1BPP frame.
 *
 * \param[out] buff Destination frame buffer.
 * \param[in] width Frame width in pixels.
 * \param[in] height Frame height in pixels.
 * \param[in] stride_bytes Frame stride in bytes.
 * \param[in] pattern_type Counter pattern selector ID.
 *
 * \return 0 on success, negative error code on invalid glyph index.
 */
int lp_disp_frame_generate_1bpp_counter(volatile unsigned char *buff,
                                       unsigned int width,
                                       unsigned int height,
                                       unsigned int stride_bytes,
                                       int pattern_type)
{
    int tsize;
    int char_index;

    /* Clear the buffer first. */
    tsize = stride_bytes * height;
    memset((void *)buff, 0x00, tsize);

    /* Get character index from pattern_type parameter (direct mapping for digits 0-9). */
    char_index = pattern_type % 10; /* 0->0, 1->1, ..., 9->9 */
    if (char_index < 0 || char_index >= FONT_64X96_TOTAL_CHARS) {
        DISP_LOG_ERROR("lp_disp_frame_generate_1bpp_counter: Invalid character index %d for pattern_type=%d\r\n",
                      char_index, pattern_type);
        return -1;
    }

    /* Calculate center position for 64x96 font. */
    int center_x = (width - FONT_64X96_WIDTH_PIXELS) / 2;
    int center_y = (height - FONT_64X96_HEIGHT_PIXELS) / 2;

    /* Ensure we don't go out of bounds. */
    if (center_x < 0) center_x = 0;
    if (center_y < 0) center_y = 0;
    if (center_x + FONT_64X96_WIDTH_PIXELS > width)
        center_x = width - FONT_64X96_WIDTH_PIXELS;
    if (center_y + FONT_64X96_HEIGHT_PIXELS > height)
        center_y = height - FONT_64X96_HEIGHT_PIXELS;

    /* Copy font bitmap to center of frame buffer. */
    int font_bytes_per_row = FONT_64X96_WIDTH_PIXELS / 8;

    for (int font_y = 0; font_y < FONT_64X96_HEIGHT_PIXELS; font_y++) {
        int frame_y = center_y + font_y;
        if (frame_y >= height)
            break;

        for (int font_byte = 0; font_byte < font_bytes_per_row; font_byte++) {
            int frame_x_byte = (center_x / 8) + font_byte;
            if (frame_x_byte >= stride_bytes)
                break;

            int font_data_index = (font_y * font_bytes_per_row) + font_byte;
            unsigned char font_byte_data = font_bitmap_64x96[char_index][font_data_index];

            int frame_buffer_index = (frame_y * stride_bytes) + frame_x_byte;
            if (frame_buffer_index < tsize) {
                buff[frame_buffer_index] = font_byte_data;
            }
        }
    }

    lp_disp_frame_cache_clean(buff, tsize);
    return 0;
}

int lp_disp_frame_generate_1bpp_clock(volatile unsigned char *buff,
                                      unsigned int width,
                                      unsigned int height,
                                      unsigned int stride_bytes)
{
    unsigned int h;
    unsigned int m;
    int digits[LP_DISP_CLOCK_NUM_DIGITS];
    int total_w = LP_DISP_CLOCK_DIGIT_W * LP_DISP_CLOCK_NUM_DIGITS + LP_DISP_CLOCK_COLON_W;
    int origin_x;
    int origin_y;
    int i;
    int x;
    unsigned int tsize = stride_bytes * height;
    int colon_on;

    h = (12U + (s_lp_disp_clock_elapsed_seconds / 3600U)) % 24U;
    m = (s_lp_disp_clock_elapsed_seconds / 60U) % 60U;
    colon_on = ((s_lp_disp_clock_elapsed_seconds % 2U) == 0U) ? 1 : 0;

    digits[0] = (int)(h / 10U);
    digits[1] = (int)(h % 10U);
    digits[2] = (int)(m / 10U);
    digits[3] = (int)(m % 10U);

    memset((void *)buff, 0x00, tsize);

    origin_x = ((int)width - total_w) / 2;
    if (origin_x < 0)
        origin_x = 0;
    origin_x -= origin_x % 8;

    origin_y = ((int)height - LP_DISP_CLOCK_DIGIT_H) / 2;
    if (origin_y < 0)
        origin_y = 0;

    x = origin_x;
    for (i = 0; i < LP_DISP_CLOCK_NUM_DIGITS; i++) {
        lp_disp_frame_draw_digit_64x96(buff, stride_bytes, height, tsize,
                                      digits[i], x, origin_y);
        x += LP_DISP_CLOCK_DIGIT_W;
        if (i == 1) {
            if (colon_on) {
                lp_disp_frame_draw_dot(buff, stride_bytes, height,
                                       x + LP_DISP_CLOCK_COLON_W / 2,
                                       origin_y + LP_DISP_CLOCK_DIGIT_H * 35 / 100,
                                       8);
                lp_disp_frame_draw_dot(buff, stride_bytes, height,
                                       x + LP_DISP_CLOCK_COLON_W / 2,
                                       origin_y + LP_DISP_CLOCK_DIGIT_H * 65 / 100,
                                       8);
            }
            x += LP_DISP_CLOCK_COLON_W;
        }
    }

    lp_disp_frame_cache_clean(buff, tsize);
    return 0;
}

static void lp_disp_frame_draw_pattern(void *FrameDescr,
                                      unsigned int width,
                                      unsigned int height,
                                      unsigned int scale_mode,
                                      int pattern_type,
                                      unsigned int src_fmt)
{
    unsigned int stride_bytes;
    volatile unsigned char *buff;

    if (!FrameDescr) {
        return;
    }

    if (src_fmt != LCDC_PIXFMT_1BPP) {
        return;
    }

    buff = (volatile unsigned char *)lcdc_get_frame_buffer(FrameDescr);
    lp_disp_frame_1bpp_framesize(width, height, &stride_bytes);
    lp_disp_frame_generate_1bpp_pattern(buff, width, height, stride_bytes, pattern_type);
    lcdc_update_frame(FrameDescr, width, height, stride_bytes, scale_mode);
    lp_disp_frame_cache_clean(buff, (int)height * stride_bytes);
}

static int lp_disp_frame_create_new_frame(void **frame,
                                         unsigned int width,
                                         unsigned int height,
                                         unsigned int scale_mode,
                                         int pattern,
                                         unsigned int src_fmt)
{
    void *FrameDescr;
    unsigned int stride_bytes, size;

    if (src_fmt != LCDC_PIXFMT_1BPP) {
        LOG_ERROR(LOG_MOD_LCDC, "Unsupported Srcfmt[%d]\r\n", src_fmt);
        return (-1);
    }

    size = lp_disp_frame_1bpp_framesize(width, height, &stride_bytes);
    FrameDescr = lcdc_alloc_frame(size, stride_bytes, src_fmt);
    if (!FrameDescr) {
        LOG_ERROR(LOG_MOD_LCDC,
                  "lp_disp_frame_create_new_frame allocation failed for size %d\r\n",
                  size);
        return (-1);
    }

    LOG_INFO(LOG_MOD_LCDC,
             "Base Address for BL video buffer 0x%X Size %d %dx%d\r\n",
             lcdc_get_frame_buffer(FrameDescr), size, width, height);

    lp_disp_frame_draw_pattern(FrameDescr, width, height, scale_mode, pattern, src_fmt);
    *frame = FrameDescr;
    return 0;
}

/**
 * \brief Push a newly generated or updated frame to LCDC.
 *
 * \param[in] dev LCDC device handle.
 * \param[in] width Output content width in pixels.
 * \param[in] height Output content height in pixels.
 * \param[in] scale_mode LCDC scale mode.
 * \param[in] pattern Pattern selector ID.
 * \param[in] src_fmt Source pixel format.
 *
 * \return MV_LCDC_OK on success, or error code returned by frame creation path.
 */
int lp_disp_frame_pushframe(lcdc_device_t *dev,
                           unsigned int width,
                           unsigned int height,
                           unsigned int scale_mode,
                           int pattern,
                           unsigned int src_fmt)
{
    int ret = MV_LCDC_OK;
    void *FrameDescr;
#if (LCDC_FB_COUNT == 2)
    static int frame_index = 0; /* Alternate between frame buffers (double buffering). */
#else
    const int frame_index = 0; /* Single buffer, always index 0. */
#endif

    FrameDescr = pLCDCFrameDesc[frame_index];
    if (FrameDescr == NULL) {
        ret = lp_disp_frame_create_new_frame((void **)&pLCDCFrameDesc[frame_index],
                                            width, height, scale_mode, pattern, src_fmt);
        if (ret != 0) {
            LOG_ERROR(LOG_MOD_LCDC, "Create new frame failed\r\n");
            return ret;
        }
    } else {
        lp_disp_frame_draw_pattern(FrameDescr, width, height, scale_mode, pattern, src_fmt);
    }

    lcdc_display_frame(dev, pLCDCFrameDesc[frame_index]);

#if (LCDC_FB_COUNT == 2)
    /* Alternate between the two frame buffers for double buffering. */
    frame_index = (frame_index + 1) % 2;
#endif

    return ret;
}
