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
 * \file	i2s_sample_app.c
 *
 * \brief	I2S Driver sample application
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "logger.h"
#include "i2s_sample_app.h"
#include "hw_init.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/
#define I2S_PROFILE_START(i2sProfilingVar)  TickType_t i2sProfilingVar = xTaskGetTickCount()
#define I2S_PROFILE_END(i2sProfilingVar, api) \
    do { \
        TickType_t __end = xTaskGetTickCount(); \
        LOG_INFO(LOG_MOD_I2S, "Time for %s = %lu msec\r\n", api, (__end - i2sProfilingVar)); \
    } while(0)

/* 32-bit signed PCM, stereo (L = R), 1 sine period */
static const uint32_t i2s_tx_sine_wave[] = {
    0x00000000, 0x00000000,
    0x18F8B83C, 0x18F8B83C,
    0x30FBC54D, 0x30FBC54D,
    0x471CECE7, 0x471CECE7,
    0x5A82799A, 0x5A82799A,
    0x6A6D98A4, 0x6A6D98A4,
    0x7641AF3D, 0x7641AF3D,
    0x7D8A5F40, 0x7D8A5F40,
    0x7FFFFFFF, 0x7FFFFFFF,
    0x7D8A5F40, 0x7D8A5F40,
    0x7641AF3D, 0x7641AF3D,
    0x6A6D98A4, 0x6A6D98A4,
    0x5A82799A, 0x5A82799A,
    0x471CECE7, 0x471CECE7,
    0x30FBC54D, 0x30FBC54D,
    0x18F8B83C, 0x18F8B83C,
    0x00000000, 0x00000000,
    0xE70747C4, 0xE70747C4,
    0xCF043AB3, 0xCF043AB3,
    0xB8E31319, 0xB8E31319,
    0xA57D8666, 0xA57D8666,
    0x9592675C, 0x9592675C,
    0x89BE50C3, 0x89BE50C3,
    0x8275A0C0, 0x8275A0C0,
    0x80000001, 0x80000001,
    0x8275A0C0, 0x8275A0C0,
    0x89BE50C3, 0x89BE50C3,
    0x9592675C, 0x9592675C,
    0xA57D8666, 0xA57D8666,
    0xB8E31319, 0xB8E31319,
    0xCF043AB3, 0xCF043AB3,
    0xE70747C4, 0xE70747C4,
};

#define I2S_SINE_WORDS      (sizeof(i2s_tx_sine_wave) / sizeof(uint32_t))
#define I2S_SINE_FRAMES     (I2S_SINE_WORDS / 2U)
#define I2S_STD_I2S_FMT_ID  (0U)
#define I2S_TDM_FMT_ID      (3U)
#define I2S_MATCH_TOL_WORDS (40U)

#if (CONFIG_APP_I2S_DATA_FORMAT == I2S_TDM_FMT_ID)
#if !((CONFIG_APP_I2S_NUM_CHANNELS == 2) || \
      (CONFIG_APP_I2S_NUM_CHANNELS == 4) || \
      (CONFIG_APP_I2S_NUM_CHANNELS == 6) || \
      (CONFIG_APP_I2S_NUM_CHANNELS == 8) || \
      (CONFIG_APP_I2S_NUM_CHANNELS == 16))
#error "TDM mode supports channel counts: 2, 4, 6, 8, 16"
#endif
#endif

static uint32_t i2s_tx_full_buffer[2][I2S_TX_BLOCK_WORDS];
static uint8_t i2s_tx_sine_raw_pcm[I2S_SINE_WORDS * sizeof(uint32_t)];

static uint32_t *g_i2s_tx_full_buffer_ptr = NULL;
static size_t g_i2s_tx_full_buffer_bytes = 0U;
static uint8_t g_i2s_tx_app_buf_idx = 0U;
static const uint8_t *g_i2s_tx_src_pcm = NULL;
static uint32_t g_i2s_tx_src_pcm_bytes = 0U;
static uint32_t g_i2s_tx_src_bytes_per_sample = 0U;

static volatile uint32_t g_i2s_tx_irq_count = 0U;
static volatile uint32_t g_i2s_tx_buf_cb_count = 0U;
static volatile uint32_t g_i2s_rx_buf_cb_count = 0U;
static uint32_t g_i2s_tx_frame_phase = 0U;

static volatile uint32_t g_i2s_tx_complete_count;
static volatile uint32_t g_i2s_rx_complete_count;
static volatile uint32_t g_i2s_error_count;
static uint8_t g_i2s_tx_dump_done = 0U;

static uint32_t i2s_get_cmp_channels(void)
{
    /*
     * Validation path consumes uint32_t words. For sub-32-bit word sizes,
     * multiple audio samples are packed per 32-bit word, so lane-rotation
     * compare across logical channels is not meaningful in this checker.
     */
    if ((uint32_t)CONFIG_APP_I2S_WORD_SIZE < 32U) {
        return 1U;
    }

    /* Standard I2S is stereo; ignore extra logical channels in compare path. */
    if (((uint32_t)CONFIG_APP_I2S_DATA_FORMAT == I2S_STD_I2S_FMT_ID) &&
        (I2S_NUMBER_OF_CHANNEL > 2U)) {
        return 2U;
    }
    return I2S_NUMBER_OF_CHANNEL;
}

static uint32_t i2s_get_sine_sample_for_frame(uint32_t frame_idx)
{
    return i2s_tx_sine_wave[frame_idx % I2S_SINE_WORDS];
}

static uint32_t i2s_get_cfg_bytes_per_sample(void)
{
    switch ((uint32_t)CONFIG_APP_I2S_WORD_SIZE) {
        case 8U:  
            return 1U;
        case 16U: 
            return 2U;
        case 24U: 
            return 3U;
        case 32U: 
            return 4U;
        default:  
            return 4U;
    }
}

static uint32_t i2s_extract_logical_sample(uint32_t sample_32bit)
{
    switch ((uint32_t)CONFIG_APP_I2S_WORD_SIZE) {
        case 8U:
            return (sample_32bit >> 24U) & 0xFFU;
        case 16U:
            return (sample_32bit >> 16U) & 0xFFFFU;
        case 24U:
            return (sample_32bit >> 8U) & 0x00FFFFFFU;
        case 32U:
        default:
            return sample_32bit;
    }
}

static uint32_t i2s_pack_logical_sample_for_dma(uint32_t logical_sample)
{
    switch ((uint32_t)CONFIG_APP_I2S_WORD_SIZE) {
        case 8U:
            return (logical_sample & 0xFFU) << 24U;
        case 16U:
            return (logical_sample & 0xFFFFU) << 16U;
        case 24U:
            return (logical_sample & 0x00FFFFFFU) << 8U;
        case 32U:
        default:
            return logical_sample;
    }
}

static uint32_t i2s_read_raw_pcm_sample(const uint8_t *src, uint32_t sample_idx,
                                        uint32_t bytes_per_sample, uint32_t total_bytes)
{
    uint32_t byte_idx;
    uint32_t sample;

    if ((src == NULL) || (bytes_per_sample == 0U) || (total_bytes < bytes_per_sample)) {
        return 0U;
    }

    byte_idx = (sample_idx * bytes_per_sample) % total_bytes;
    if ((byte_idx + bytes_per_sample) > total_bytes) {
        byte_idx = 0U;
    }

    sample = 0U;
    for (uint32_t i = 0U; i < bytes_per_sample; i++) {
        sample |= ((uint32_t)src[byte_idx + i]) << (8U * i);
    }
    return sample;
}

static void i2s_prepare_default_raw_pcm_source(void)
{
    uint32_t bytes_per_sample = i2s_get_cfg_bytes_per_sample();
    uint32_t raw_idx = 0U;

    /* Keep default stereo-paired LUT order: 0,0,18F8,18F8,30FB,30FB... */
    for (uint32_t i = 0U; i < I2S_SINE_WORDS; i++) {
        uint32_t logical = i2s_extract_logical_sample(i2s_tx_sine_wave[i]);
        for (uint32_t b = 0U; b < bytes_per_sample; b++) {
            i2s_tx_sine_raw_pcm[raw_idx++] = (uint8_t)((logical >> (8U * b)) & 0xFFU);
        }
    }

    g_i2s_tx_src_pcm = i2s_tx_sine_raw_pcm;
    g_i2s_tx_src_bytes_per_sample = bytes_per_sample;
    g_i2s_tx_src_pcm_bytes = raw_idx;
}

static uint32_t i2s_get_sine_sample_for_frame_channel(uint32_t frame_idx, uint32_t ch_idx,
                                                       uint32_t channels)
{
    uint32_t seq_idx;
    uint32_t source_sample_raw;
    uint32_t logical_sample;

    if (channels == 0U) {
        return i2s_get_sine_sample_for_frame(frame_idx);
    }

    /* Strict sequential packing across all slots and frames using RAW PCM source samples. */
    seq_idx = (frame_idx * channels) + ch_idx;
    source_sample_raw = i2s_read_raw_pcm_sample(g_i2s_tx_src_pcm, seq_idx,
                                                g_i2s_tx_src_bytes_per_sample,
                                                g_i2s_tx_src_pcm_bytes);
    logical_sample = source_sample_raw;

    return i2s_pack_logical_sample_for_dma(logical_sample);
}

static void i2s_fill_tx_full_buffer(uint32_t *dst, uint32_t dst_words)
{
    uint32_t dst_idx = 0U;

    while ((dst_idx + I2S_NUMBER_OF_CHANNEL) <= dst_words) {
        uint32_t cur_frame = g_i2s_tx_frame_phase++;
        for (uint32_t ch = 0U; ch < I2S_NUMBER_OF_CHANNEL; ch++) {
            dst[dst_idx++] = i2s_get_sine_sample_for_frame_channel(cur_frame, ch, I2S_NUMBER_OF_CHANNEL);
        }
    }

    while (dst_idx < dst_words) {
        dst[dst_idx++] = 0U;
    }
}

static void i2s_log_tx_head_words(const uint32_t *buf, uint32_t words)
{
    uint32_t n = (words < 8U) ? words : 8U;

    if ((buf == NULL) || (n == 0U) || (g_i2s_tx_dump_done != 0U)) {
        return;
    }

    LOG_INFO(LOG_MOD_I2S, "TX head words (first %lu)\n", (unsigned long)n);
    for (uint32_t i = 0U; i < n; i += 4U) {
        uint32_t w0 = buf[i];
        uint32_t w1 = (i + 1U < n) ? buf[i + 1U] : 0U;
        uint32_t w2 = (i + 2U < n) ? buf[i + 2U] : 0U;
        uint32_t w3 = (i + 3U < n) ? buf[i + 3U] : 0U;

        LOG_INFO(LOG_MOD_I2S, "TX[%02lu..%02lu]=%08lx %08lx %08lx %08lx\n",
                 (unsigned long)i,
                 (unsigned long)((i + 3U < n) ? (i + 3U) : (n - 1U)),
                 (unsigned long)w0, (unsigned long)w1,
                 (unsigned long)w2, (unsigned long)w3);
    }
    g_i2s_tx_dump_done = 1U;
}


static void i2s_sample_event_cb(i2s_instance_en instance, i2s_direction_en direction,\
                                    i2s_event_en event, void *user_data)
{
    (void)instance;
    (void)user_data;

    if ((direction == I2S_DIR_TX) && (event == I2S_EVENT_TX_COMPLETE)) {
        g_i2s_tx_complete_count++;
    } else if ((direction == I2S_DIR_RX) && (event == I2S_EVENT_RX_COMPLETE)) {
        g_i2s_rx_complete_count++;
    } else if (event == I2S_EVENT_ERROR) {
        g_i2s_error_count++;
    }
}

static void i2s_sample_buffer_cb(i2s_instance_en instance, i2s_direction_en direction,\
                                    void *buffer, size_t size, void *user_data)
{
    (void)buffer;
    (void)size;
    (void)user_data;

    if (direction == I2S_DIR_RX) {
        g_i2s_rx_buf_cb_count++;
    }
    else if (direction == I2S_DIR_TX) {
        g_i2s_tx_buf_cb_count++;
#if (CONFIG_APP_I2S_USE_DRIVER_MANAGED_BUFFER != 0)
            if (buffer != NULL && size != 0U) {
                i2s_fill_tx_full_buffer((uint32_t *)buffer, (uint32_t)(size / sizeof(uint32_t)));
            }
#else
            /*
             * App-managed mode: use ping-pong buffers so we always submit a
             * fully prepared period and avoid stale/repeated cycles.
             */
            g_i2s_tx_app_buf_idx ^= 1U;
            g_i2s_tx_full_buffer_ptr = &i2s_tx_full_buffer[g_i2s_tx_app_buf_idx][0];
            i2s_fill_tx_full_buffer(g_i2s_tx_full_buffer_ptr, I2S_TX_BLOCK_WORDS);
            i2s_status_en st = i2s_write_async(instance, g_i2s_tx_full_buffer_ptr,
                                                g_i2s_tx_full_buffer_bytes);
            if (st != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_write_async (cb) failed: %d\n", st);
            }
#endif
    }
}

static void i2s_prepare_tx_config(i2s_config_t *cfg)
{
    memset(cfg, 0, sizeof(*cfg));

    cfg->data_format = (i2s_data_format_en)CONFIG_APP_I2S_DATA_FORMAT;
    cfg->clock_mode = I2S_MODE_MASTER;
    cfg->word_size = (i2s_word_size_en)CONFIG_APP_I2S_WORD_SIZE;
    cfg->channels = (uint8_t)I2S_NUMBER_OF_CHANNEL;
    cfg->sample_rate = (uint32_t)CONFIG_APP_I2S_SAMPLE_RATE;
    cfg->clock_config.bit_clk_inv = true;
    cfg->clock_config.frame_clk_inv = false;
    cfg->clock_config.bit_clk_gated = false;
    cfg->mclk_present = true;
    cfg->mclk_required = true;
    cfg->mclk_ratio = 0U;
    cfg->block_size = I2S_APP_DRIVER_BLOCK_BYTES;
    cfg->num_blocks = (CONFIG_APP_I2S_USE_DRIVER_MANAGED_BUFFER != 0) ? CONFIG_APP_I2S_DRIVER_NUM_BLOCKS : 0U;
    cfg->enable_dma = true;
}

static void i2s_prepare_rx_config(i2s_config_t *cfg, uint8_t use_master_clocking,\
    uint32_t capture_words)
{
    memset(cfg, 0, sizeof(*cfg));
    (void)use_master_clocking;

    cfg->data_format = (i2s_data_format_en)CONFIG_APP_I2S_DATA_FORMAT;
    cfg->clock_mode = I2S_MODE_SLAVE;
    cfg->word_size = (i2s_word_size_en)CONFIG_APP_I2S_WORD_SIZE;
    cfg->channels = (uint8_t)I2S_NUMBER_OF_CHANNEL;
    cfg->sample_rate = (uint32_t)CONFIG_APP_I2S_SAMPLE_RATE;
    cfg->clock_config.bit_clk_inv = (CONFIG_APP_I2S_RX_BIT_CLK_INV != 0);
    cfg->clock_config.frame_clk_inv = false;
    cfg->clock_config.bit_clk_gated = false;
    cfg->mclk_present = false;
    cfg->mclk_required = false;
    cfg->mclk_ratio = 0U;
    cfg->block_size = capture_words * sizeof(uint32_t);
    cfg->num_blocks = 0U;
    cfg->enable_dma = true;
}

static int i2s_wait_for_count(volatile uint32_t *counter, uint32_t start_count,\
    volatile uint32_t *error_counter, uint32_t error_start_count, uint32_t timeout_ms)
{
    uint32_t waited = 0U;

    while (waited < timeout_ms) {
        if (*counter != start_count) {
            return 0;
        }
        if ((error_counter != NULL) && (*error_counter != error_start_count)) {
            return -1;
        }
        vTaskDelay(I2S_WAIT_STEP_MS);
        waited += I2S_WAIT_STEP_MS;
    }

    return -1;
}

static void i2s_recover_rx_path(i2s_instance_en instance)
{
    i2s_state_en state = i2s_get_state(instance, I2S_DIR_RX);

    if ((state == I2S_STATE_RUNNING) || (state == I2S_STATE_STOPPING)) {
        (void)i2s_flush(instance, I2S_DIR_RX);
        state = i2s_get_state(instance, I2S_DIR_RX);
    }

    if (state == I2S_STATE_ERROR) {
        (void)i2s_trigger(instance, I2S_DIR_RX, I2S_TRIGGER_PREPARE);
    }
}

static int i2s_find_best_match(const uint32_t *rx, uint32_t rx_words, uint32_t *best_start,\
    uint32_t *best_offset, uint32_t *best_mismatch)
{
    uint32_t start_f;
    uint32_t off_f;
    uint32_t i_f;
    uint32_t ch;
    uint32_t rx_frames;
    uint32_t pattern_frames;
    uint32_t channels;
    uint32_t local_best_start = 0U;
    uint32_t local_best_offset = 0U;
    uint32_t local_best_mismatch = 0xFFFFFFFFU;
    uint32_t rot_count = 1U;
    uint32_t rot_idx;

    channels = i2s_get_cmp_channels();
    pattern_frames = I2S_SINE_FRAMES;

    if ((rx == NULL) || (channels == 0U) || (pattern_frames == 0U) ||
        (rx_words < (pattern_frames * channels)) || ((rx_words % channels) != 0U)) {
        return -1;
    }

    rx_frames = rx_words / channels;
    rot_count = channels;

    for (start_f = 0U; (start_f + pattern_frames) <= rx_frames; start_f++) {
        for (off_f = 0U; off_f < pattern_frames; off_f++) {
            for (rot_idx = 0U; rot_idx < rot_count; rot_idx++) {
                uint32_t mismatch = 0U;

                for (i_f = 0U; i_f < pattern_frames; i_f++) {
                    uint32_t base = (start_f + i_f) * channels;
                    for (ch = 0U; ch < channels; ch++) {
                        uint32_t expected;
                        uint32_t got;
                        uint32_t src_ch;
                        uint32_t delta;

                        /* Allow channel-lane circular rotation across TDM slots. */
                        src_ch = (ch + rot_idx) % channels;

                        expected = i2s_get_sine_sample_for_frame_channel(i_f + off_f, src_ch, channels);
                        got = rx[base + ch];
                        if (got == expected) {
                            continue;
                        }

                        delta = got ^ expected;
                        if (((delta & 0x0003FFFFU) == delta) || (__builtin_popcount(delta) <= 1)) {
                            continue;
                        }
                        mismatch++;
                    }
                }

                if (mismatch < local_best_mismatch) {
                    local_best_mismatch = mismatch;
                    local_best_start = start_f * channels;
                    local_best_offset = off_f * channels;
                }

                if (mismatch <= I2S_MATCH_TOL_WORDS) {
                    if (best_start != NULL) {
                        *best_start = start_f * channels;
                    }
                    if (best_offset != NULL) {
                        *best_offset = off_f * channels;
                    }
                    if (best_mismatch != NULL) {
                        *best_mismatch = mismatch;
                    }
                    return 0;
                }
            }
        }
    }

    if (best_start != NULL) {
        *best_start = local_best_start;
    }
    if (best_offset != NULL) {
        *best_offset = local_best_offset;
    }
    if (best_mismatch != NULL) {
        *best_mismatch = local_best_mismatch;
    }

    return -1;
}

static void i2s_dump_rx_words(const uint32_t *rx, uint32_t words, uint32_t max_words)
{
    uint32_t n = words;
    if (n > max_words) {
        n = max_words;
    }

    for (uint32_t i = 0U; i < n; i += 4U) {
        uint32_t w0 = rx[i];
        uint32_t w1 = (i + 1U < n) ? rx[i + 1U] : 0U;
        uint32_t w2 = (i + 2U < n) ? rx[i + 2U] : 0U;
        uint32_t w3 = (i + 3U < n) ? rx[i + 3U] : 0U;
        LOG_INFO(LOG_MOD_I2S, "RX[%02lu..%02lu]=%08lx %08lx %08lx %08lx\n",
                 (unsigned long)i,
                 (unsigned long)((i + 3U < n) ? (i + 3U) : (n - 1U)),
                 (unsigned long)w0, (unsigned long)w1,
                 (unsigned long)w2, (unsigned long)w3);
    }
}

static void i2s_log_rx_stuck_pattern(const uint32_t *rx, uint32_t words)
{
    uint8_t all_zeros = 1U;
    uint8_t all_ones = 1U;
    uint8_t all_prefill = 1U;

    if ((rx == NULL) || (words == 0U)) {
        return;
    }

    for (uint32_t i = 0U; i < words; i++) {
        if (rx[i] != 0x00000000U) {
            all_zeros = 0U;
        }
        if (rx[i] != 0xFFFFFFFFU) {
            all_ones = 0U;
        }
        if (rx[i] != 0xA5A5A5A5U) {
            all_prefill = 0U;
        }
    }

    if (all_ones != 0U) {
        LOG_ERROR(LOG_MOD_I2S, "RX looks stuck at all-ones (0xFFFFFFFF)\n");
    } else if (all_zeros != 0U) {
        LOG_ERROR(LOG_MOD_I2S, "RX looks stuck at all-zeros (0x00000000)\n");
    } else if (all_prefill != 0U) {
        LOG_ERROR(LOG_MOD_I2S, "RX unchanged from prefill (0xA5A5A5A5)\n");
    }
}

static int i2s_validate_locked_async_cfg(i2s_instance_en tx_module, i2s_instance_en rx_module)
{
    i2s_status_en st;
    i2s_config_t tx_applied;
    i2s_config_t rx_applied;

    st = i2s_get_config(tx_module, I2S_DIR_TX, &tx_applied);
    if (st != I2S_OK) {
        LOG_ERROR(LOG_MOD_I2S, "i2s_get_config(TX) failed: %d\n", st);
        return -1;
    }

    st = i2s_get_config(rx_module, I2S_DIR_RX, &rx_applied);
    if (st != I2S_OK) {
        LOG_ERROR(LOG_MOD_I2S, "i2s_get_config(RX) failed: %d\n", st);
        return -1;
    }

    LOG_INFO(LOG_MOD_I2S, "applied TX: fmt=%lu ch=%lu mode=%lu fs=%lu\n",
             (unsigned long)tx_applied.data_format,
             (unsigned long)tx_applied.channels,
             (unsigned long)tx_applied.clock_mode,
             (unsigned long)tx_applied.sample_rate);
    LOG_INFO(LOG_MOD_I2S, "applied RX: fmt=%lu ch=%lu mode=%lu fs=%lu\n",
             (unsigned long)rx_applied.data_format,
             (unsigned long)rx_applied.channels,
             (unsigned long)rx_applied.clock_mode,
             (unsigned long)rx_applied.sample_rate);

    if ((tx_applied.data_format != rx_applied.data_format) ||
        (tx_applied.channels != (uint8_t)I2S_NUMBER_OF_CHANNEL) ||
        (rx_applied.channels != (uint8_t)I2S_NUMBER_OF_CHANNEL) ||
        (tx_applied.clock_mode != I2S_MODE_MASTER) || (rx_applied.clock_mode != I2S_MODE_SLAVE)) {
        LOG_ERROR(LOG_MOD_I2S,
                  "Locked async cfg mismatch: need same fmt, ch=%lu, TX-MASTER RX-SLAVE\n",
                  (unsigned long)I2S_NUMBER_OF_CHANNEL);
        return -1;
    }

    return 0;
}

static void i2s_cleanup_instance(i2s_instance_en instance, i2s_direction_en direction)
{
    i2s_state_en state = i2s_get_state(instance, direction);

    if (state == I2S_STATE_RUNNING) {
        (void)i2s_trigger(instance, direction, I2S_TRIGGER_STOP);
    }

    (void)i2s_deinit(instance);
}

/**
 * \brief       Starts the I2S sample application
 *
 * \details     This function initializes the I2S driver and runs the configured
 *              I2S demo mode based on build-time settings.
 *
 * \return      None
 */

void i2s_sample_app_main(void)
{
    i2s_status_en status;
    i2s_config_t tx_cfg;
    i2s_config_t rx_cfg;
    uint8_t tx_initialized = 0U;
    uint8_t rx_initialized = 0U;
    static uint32_t rx_capture[I2S_CAPTURE_WORDS];
    static uint32_t simple_rx_capture[I2S_ASYNC_RX_WORDS];
    uint32_t best_start = 0U;
    uint32_t best_offset = 0U;
    uint32_t best_mismatch = 0U;
    const i2s_instance_en tx_module = (i2s_instance_en)CONFIG_APP_I2S_TX_MODULE;
    const i2s_instance_en rx_module = (i2s_instance_en)CONFIG_APP_I2S_RX_MODULE;

    LOG_INFO(LOG_MOD_I2S, "I2S Sample App Starts\n");
    LOG_INFO(LOG_MOD_I2S,
        "cfg: fmt=%lu channels=%lu cmp_channels=%lu word_size=%lu sample_rate=%lu rx_bclk_inv=%lu\n",
        (unsigned long)CONFIG_APP_I2S_DATA_FORMAT,
        (unsigned long)I2S_NUMBER_OF_CHANNEL,
        (unsigned long)i2s_get_cmp_channels(),
        (unsigned long)CONFIG_APP_I2S_WORD_SIZE,
        (unsigned long)CONFIG_APP_I2S_SAMPLE_RATE,
        (unsigned long)CONFIG_APP_I2S_RX_BIT_CLK_INV);
    LOG_INFO(LOG_MOD_I2S, "expected clocks: LRCK=%lu Hz BCLK=%lu Hz\n",
             (unsigned long)CONFIG_APP_I2S_SAMPLE_RATE,
             (unsigned long)((uint32_t)CONFIG_APP_I2S_SAMPLE_RATE *
                             (uint32_t)CONFIG_APP_I2S_WORD_SIZE *
                             (uint32_t)I2S_NUMBER_OF_CHANNEL));

    /* Unmute DAC module */
    board_unmute_dac();

    g_i2s_tx_complete_count = 0U;
    g_i2s_rx_complete_count = 0U;
    g_i2s_error_count = 0U;
    g_i2s_tx_buf_cb_count = 0U;
    g_i2s_rx_buf_cb_count = 0U;
    g_i2s_tx_dump_done = 0U;

    g_i2s_tx_app_buf_idx = 0U;
    g_i2s_tx_full_buffer_ptr = &i2s_tx_full_buffer[g_i2s_tx_app_buf_idx][0];
    g_i2s_tx_full_buffer_bytes = sizeof(i2s_tx_full_buffer[0]);
    g_i2s_tx_frame_phase = 0U;
    i2s_prepare_default_raw_pcm_source();

    i2s_fill_tx_full_buffer(&i2s_tx_full_buffer[0][0], I2S_TX_BLOCK_WORDS);
    i2s_fill_tx_full_buffer(&i2s_tx_full_buffer[1][0], I2S_TX_BLOCK_WORDS);
    if ((uint32_t)CONFIG_APP_I2S_DATA_FORMAT == I2S_TDM_FMT_ID) {
        i2s_log_tx_head_words(&i2s_tx_full_buffer[0][0], I2S_TX_BLOCK_WORDS);
    }

    do {
#if CONFIG_APP_I2S_VERIFY_DUAL_TX_NODE || CONFIG_APP_I2S_VERIFY_ASYNC_TX_WITH_RX || \
    CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        status = i2s_init(tx_module);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_init(TX) failed: %d\n", status);
            break;
        }
        tx_initialized = 1U;

        i2s_config_t tx_cfg;

        memset(&tx_cfg, 0, sizeof(tx_cfg));

        tx_cfg.data_format = (i2s_data_format_en)CONFIG_APP_I2S_DATA_FORMAT;
        tx_cfg.clock_mode = I2S_MODE_MASTER;
        tx_cfg.word_size = (i2s_word_size_en)CONFIG_APP_I2S_WORD_SIZE;
        tx_cfg.channels = (uint8_t)I2S_NUMBER_OF_CHANNEL;
        tx_cfg.sample_rate = (uint32_t)CONFIG_APP_I2S_SAMPLE_RATE;
        tx_cfg.clock_config.bit_clk_inv = false;
        tx_cfg.clock_config.frame_clk_inv = false;
        tx_cfg.clock_config.bit_clk_gated = false;
        tx_cfg.mclk_present = true;
        tx_cfg.mclk_required = true;
        tx_cfg.mclk_ratio = 0U;
        tx_cfg.block_size = I2S_APP_DRIVER_BLOCK_BYTES;
        tx_cfg.num_blocks = (CONFIG_APP_I2S_USE_DRIVER_MANAGED_BUFFER != 0) ?
                            CONFIG_APP_I2S_DRIVER_NUM_BLOCKS : 0U;
        tx_cfg.enable_dma = true;

#if !CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        LOG_INFO(LOG_MOD_I2S, "tx_cfg: fmt=%lu ch=%lu ws=%lu fs=%lu blk=%lu num_blk=%lu dma=%lu\n",
                 (unsigned long)tx_cfg.data_format,
                 (unsigned long)tx_cfg.channels,
                 (unsigned long)tx_cfg.word_size,
                 (unsigned long)tx_cfg.sample_rate,
                 (unsigned long)tx_cfg.block_size,
                 (unsigned long)tx_cfg.num_blocks,
                 (unsigned long)tx_cfg.enable_dma);
        status = i2s_configure(tx_module, I2S_DIR_TX, &tx_cfg);
        if (status != I2S_OK) {
            if ((status == I2S_ERROR_INVALID_PARAM) && (tx_cfg.num_blocks > 0U)) {
                LOG_INFO(LOG_MOD_I2S,
                         "Retry TX configure with app-managed buffer (num_blocks=0)\n");
                tx_cfg.num_blocks = 0U;
                status = i2s_configure(tx_module, I2S_DIR_TX, &tx_cfg);
            }
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_configure(TX) failed: %d\n", status);
                break;
            }
        }
#endif

        status = i2s_register_callback(tx_module, i2s_sample_event_cb, NULL);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_register_callback(TX) failed: %d\n", status);
            break;
        }

        status = i2s_register_buffer_callback(tx_module, i2s_sample_buffer_cb, NULL);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_register_buffer_callback failed: %d\n", status);
            break;
        }
#endif

#if CONFIG_APP_I2S_VERIFY_DUAL_TX_NODE || CONFIG_APP_I2S_VERIFY_ASYNC_TX_WITH_RX || \
    CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        i2s_set_fifo_depth(tx_module, I2S_DIR_TX, I2S_APP_FIFO_DEPTH_WORDS);
#endif

#if CONFIG_APP_I2S_VERIFY_DUAL_RX_NODE || CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        /* Prepare RX config for dual-board capture / replay */
        i2s_prepare_rx_config(&rx_cfg, 0U, I2S_CAPTURE_WORDS);
#elif CONFIG_APP_I2S_VERIFY_ASYNC_TX_WITH_RX
        i2s_prepare_rx_config(&rx_cfg,
                              (uint8_t)CONFIG_APP_I2S_USE_MASTER_CLOCKING,
                              I2S_ASYNC_RX_WORDS);
#endif

#if CONFIG_APP_I2S_VERIFY_DUAL_RX_NODE || CONFIG_APP_I2S_VERIFY_ASYNC_TX_WITH_RX || \
    CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        status = i2s_init(rx_module);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_init(RX) failed: %d\n", status);
            break;
        }
        rx_initialized = 1U;

        i2s_set_fifo_depth(rx_module, I2S_DIR_RX, I2S_APP_FIFO_DEPTH_WORDS);

        status = i2s_register_callback(rx_module, i2s_sample_event_cb, NULL);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_register_callback(RX) failed: %d\n", status);
            break;
        }

        status = i2s_register_buffer_callback(rx_module, i2s_sample_buffer_cb, NULL);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_register_buffer_callback(RX) failed: %d\n", status);
            break;
        }

        status = i2s_configure(rx_module, I2S_DIR_RX, &rx_cfg);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_configure(RX) failed: %d\n", status);
            break;
        }
#endif

#if CONFIG_APP_I2S_VERIFY_DUAL_TX_NODE
        LOG_INFO(LOG_MOD_I2S, "Mode: DUAL board TX node\n");

        status = i2s_write_async(tx_module, g_i2s_tx_full_buffer_ptr,
                                    g_i2s_tx_full_buffer_bytes);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_write_async failed: %d\n", status);
            break;
        }

        status = i2s_trigger(tx_module, I2S_DIR_TX, I2S_TRIGGER_START);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_trigger start failed: %d\n", status);
            break;
        }


        vTaskDelay(I2S_TX_SETTLE_MS);

        LOG_INFO(LOG_MOD_I2S, "DUAL board TX complete, tx_complete_irq_count=%lu\n",
                    (unsigned long)g_i2s_tx_complete_count);
#elif CONFIG_APP_I2S_VERIFY_DUAL_RX_NODE
        LOG_INFO(LOG_MOD_I2S, "Mode: DUAL board RX node\n");

        status = i2s_read_async(rx_module, rx_capture, sizeof(rx_capture));
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_read_async failed: %d\n", status);
            break;
        }
        status = i2s_trigger(rx_module, I2S_DIR_RX, I2S_TRIGGER_START);
        if (status != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "i2s_trigger(RX) start failed: %d\n", status);
            break;
        }

        if (i2s_wait_for_count(&g_i2s_rx_complete_count, 0U, &g_i2s_error_count,
            0U, I2S_RX_WAIT_TIMEOUT_MS) != 0) {
            i2s_recover_rx_path(rx_module);
            LOG_ERROR(LOG_MOD_I2S, "Timed out waiting for RX completion\n");
            break;
        }

        if (i2s_find_best_match(rx_capture, I2S_CAPTURE_WORDS,
                                &best_start, &best_offset, &best_mismatch) != 0) {
            LOG_ERROR(LOG_MOD_I2S, "DUAL board RX integrity FAIL "
                "(start=%lu offset=%lu mismatch=%lu)\n", (unsigned long)best_start,
                (unsigned long)best_offset, (unsigned long)best_mismatch);
            break;
        }

        LOG_INFO(LOG_MOD_I2S, "DUAL board RX integrity PASS (start=%lu offset=%lu)\n",
            (unsigned long)best_start, (unsigned long)best_offset);
#elif CONFIG_APP_I2S_VERIFY_DUAL_RX_REPLAY
        LOG_INFO(LOG_MOD_I2S, "Mode: DUAL board RX node + TX replay (all IRQ)\n");

        static uint32_t rx_replay[I2S_RX_CAPTURE_WORDS];
        uint32_t tx_waited_ms = 0U;
        uint32_t rx_start_count = g_i2s_rx_complete_count;
        uint32_t rx_err_start = g_i2s_error_count;
        const i2s_clock_mode_en rx_replay_tx_mode = I2S_MODE_MASTER;

            /* 1) Capture using RX interrupt */
            (void)i2s_flush(rx_module, I2S_DIR_RX);
            vTaskDelay(2U);
            LOG_INFO(LOG_MOD_I2S, "Starting RX capture for replay...\n");
            status = i2s_read_async(rx_module, rx_replay, sizeof(rx_replay));
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_read_async failed: %d\n", status);
                break;
            }
            status = i2s_trigger(rx_module, I2S_DIR_RX, I2S_TRIGGER_START);
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_trigger(RX) start failed: %d\n", status);
                break;
            }

            if (i2s_wait_for_count(&g_i2s_rx_complete_count, rx_start_count, &g_i2s_error_count,
                rx_err_start, I2S_RX_WAIT_TIMEOUT_MS) != 0) {
                LOG_ERROR(LOG_MOD_I2S, "RX replay capture timeout\n");
                i2s_recover_rx_path(rx_module);
                break;
            }
            vTaskDelay(20000);
            LOG_INFO(LOG_MOD_I2S, "Connect it with DAC\n");

            vTaskDelay(30000);

            LOG_INFO(LOG_MOD_GENERIC, "Starting TX replay...\n");
            /* 2) Configure TX and replay via TX interrupt */
            i2s_prepare_tx_config(&tx_cfg);
            tx_cfg.clock_mode = rx_replay_tx_mode;
            tx_cfg.clock_config.bit_clk_inv = (rx_replay_tx_mode == I2S_MODE_MASTER) ?
                                                false : true;
            tx_cfg.block_size = I2S_APP_DRIVER_BLOCK_BYTES;
            tx_cfg.num_blocks = 0U;

            status = i2s_configure(tx_module, I2S_DIR_TX, &tx_cfg);
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_configure TX replay failed: %d\n", status);
                break;
            }
            LOG_INFO(LOG_MOD_I2S, "TX replay block_size=%lu bytes (pattern=%lu bytes)\n",
                (unsigned long)tx_cfg.block_size, (unsigned long)g_i2s_tx_full_buffer_bytes);

            if (i2s_get_state(tx_module, I2S_DIR_TX) != I2S_STATE_READY) {
                (void)i2s_flush(tx_module, I2S_DIR_TX);
                vTaskDelay(2U);
            }

            status = i2s_write_async(tx_module, rx_replay, sizeof(rx_replay));
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_tx_start replay failed: %d\n", status);
                break;
            }

            status = i2s_trigger(tx_module, I2S_DIR_TX, I2S_TRIGGER_START);
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_trigger start failed: %d\n", status);
                break;
            }

            LOG_INFO(LOG_MOD_I2S, "Post start: TX state=%d tx_irq=%lu rx_irq=%lu"
                " err=%lu waited=%lums", (int)i2s_get_state(tx_module, I2S_DIR_TX),
                (unsigned long)g_i2s_tx_complete_count, (unsigned long)g_i2s_rx_complete_count,
                (unsigned long)g_i2s_error_count, (unsigned long)tx_waited_ms);

            LOG_INFO(LOG_MOD_I2S, "DUAL RX replay TX complete\n");

#elif CONFIG_APP_I2S_VERIFY_ASYNC_TX_WITH_RX
        LOG_INFO(LOG_MOD_I2S, "Mode: SINGLE board ASYNC TX with RX loopback\n");

            if (i2s_validate_locked_async_cfg(tx_module, rx_module) != 0) {
                break;
            }

            status = i2s_write_async(tx_module, g_i2s_tx_full_buffer_ptr,
                                    g_i2s_tx_full_buffer_bytes);
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_write_async(TX) failed: %d\n", status);
                break;
            }

            status = i2s_trigger(tx_module, I2S_DIR_TX, I2S_TRIGGER_START);
            if (status != I2S_OK) {
                LOG_ERROR(LOG_MOD_I2S, "i2s_trigger(TX) start failed: %d\n", status);
                break;
            }

            uint32_t iter;
            uint32_t pass_cnt = 0U;
            uint32_t fail_cnt = 0U;
            for (iter = 0U; iter < I2S_ASYNC_TX_RX_ITERS; iter++) {
                uint32_t rx_start = g_i2s_rx_complete_count;
                uint32_t rx_err_start = g_i2s_error_count;

                status = i2s_read_async(rx_module,
                                        simple_rx_capture,
                                        sizeof(simple_rx_capture));
                if (status != I2S_OK) {
                    LOG_ERROR(LOG_MOD_I2S, "i2s_read_async(RX) failed: %d\n", status);
                    fail_cnt++;
                    break;
                }

                status = i2s_trigger(rx_module, I2S_DIR_RX, I2S_TRIGGER_START);
                if (status != I2S_OK) {
                    LOG_ERROR(LOG_MOD_I2S, "i2s_trigger(RX) start failed: %d\n", status);
                    break;
                }

                if (i2s_wait_for_count(&g_i2s_rx_complete_count, rx_start, &g_i2s_error_count,
                    rx_err_start, I2S_RX_WAIT_TIMEOUT_MS) != 0) {
                    LOG_ERROR(LOG_MOD_I2S, "RX timeout in async loopback (iter=%lu)\n",
                                (unsigned long)iter);
                    i2s_recover_rx_path(rx_module);
                    fail_cnt++;
                    break;
                }

                if (i2s_find_best_match(simple_rx_capture,
                                        I2S_ASYNC_RX_WORDS,
                                        &best_start,
                                        &best_offset,
                                        &best_mismatch) != 0) {
                    LOG_ERROR(LOG_MOD_I2S, "FAIL (iter=%lu start=%lu offset=%lu mismatch=%lu)\n",
                        (unsigned long)iter, (unsigned long)best_start,
                        (unsigned long)best_offset, (unsigned long)best_mismatch);
                    i2s_log_rx_stuck_pattern(simple_rx_capture, I2S_ASYNC_RX_WORDS);
                    i2s_dump_rx_words(simple_rx_capture, I2S_ASYNC_RX_WORDS, 32U);
                    fail_cnt++;
                } else {
                    pass_cnt++;
                }

            }
        (void)i2s_trigger(tx_module, I2S_DIR_TX, I2S_TRIGGER_STOP);
        (void)i2s_trigger(rx_module, I2S_DIR_RX, I2S_TRIGGER_STOP);

            LOG_INFO(LOG_MOD_I2S, "loopback done: pass=%lu fail=%lu tx_buf_cb=%lu rx_buf_cb=%lu\n",
                (unsigned long)pass_cnt, (unsigned long)fail_cnt,
                (unsigned long)g_i2s_tx_buf_cb_count, (unsigned long)g_i2s_rx_buf_cb_count);
#else
        #error "Unsupported verify mode\n"
#endif

        LOG_INFO(LOG_MOD_I2S, "I2S Sample App End\n");
    } while (0);

    if (tx_initialized == 1U) {
        i2s_cleanup_instance(tx_module, I2S_DIR_TX);
    }
    if (rx_initialized == 1U) {
        i2s_cleanup_instance(rx_module, I2S_DIR_RX);
    }

    vTaskDelete(NULL);
}
