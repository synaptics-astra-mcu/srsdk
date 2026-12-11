/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file    dmic_sample_app.c
 *
 * \brief   DMIC PDM-Rx sample application.
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "dmic.h"
#include "dmic_sample_app.h"
#include "hw_init.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "cache.h"
#endif

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/

/* DMIC sample app supports 32-bit capture samples only. */
#define DMIC_CAPTURE_SAMPLE_SIZE         (DMIC_SAMPLE_32BIT)
#define DMIC_CAPTURE_SAMPLE_BYTES        (4U)
#if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 1U)
#elif (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
#else
#error "CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT supports only 1 or 2"
#endif
#define SAMPLE_LENGTH_VERIFY             (CONFIG_APP_DMIC_SAMPLE_RATE_HZ * \
                                         CONFIG_APP_DMIC_CAPTURE_DURATION_SEC * \
                                         CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT)
#define DMIC_CAPTURE_TOTAL_BYTES         (SAMPLE_LENGTH_VERIFY * DMIC_CAPTURE_SAMPLE_BYTES)
#define DMIC_CAPTURE_FRAME_BYTES         (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT * DMIC_CAPTURE_SAMPLE_BYTES)
#define DMIC_PRINT_SAMPLE_COUNT          (480U)
#define DMIC_READ_TIMEOUT_MS             (6000)
#define DMIC_START_SETTLE_DELAY_MS       (50U)
/* Single log-throttling mechanism: per-line delay (vTaskDelay already yields CPU). */
#define DMIC_LOG_LINE_DELAY_MS           (20U)
/* Final wait so buffered log lines can flush before task deletion. */
#define DMIC_LOG_FLUSH_DELAY_MS          (5000U)


#define DMIC_DMA_RING_PERIOD_COUNT       (16U)
#define DMIC_DMA_RING_PERIOD_BYTES       (DMIC_CAPTURE_TOTAL_BYTES / DMIC_DMA_RING_PERIOD_COUNT)
#if ((DMIC_CAPTURE_TOTAL_BYTES % DMIC_DMA_RING_PERIOD_COUNT) != 0U)
#error "DMIC_CAPTURE_TOTAL_BYTES must be divisible by DMIC_DMA_RING_PERIOD_COUNT"
#endif
#if ((DMIC_DMA_RING_PERIOD_BYTES % DMIC_CAPTURE_FRAME_BYTES) != 0U)
#error "DMIC_DMA_RING_PERIOD_BYTES must be a multiple of DMIC_CAPTURE_FRAME_BYTES"
#endif
#if (CONFIG_APP_DMIC_SAMPLE_RATE_HZ == 8000U)
#define DMIC_PDM_CLK_SETTING_HZ          (512000U)
#elif (CONFIG_APP_DMIC_SAMPLE_RATE_HZ == 16000U)
#define DMIC_PDM_CLK_SETTING_HZ          (1024000U)
#elif (CONFIG_APP_DMIC_SAMPLE_RATE_HZ == 24000U)
#define DMIC_PDM_CLK_SETTING_HZ          (1536000U)
#else
#define DMIC_PDM_CLK_SETTING_HZ          (3072000U)
#endif
#define DMIC_CH0_GAIN_SETTING            (DMIC_GAIN_0DB)
#define DMIC_CH0_BOOST_SETTING           (DMIC_BOOST_0DB)
#define DMIC_CH1_GAIN_SETTING            (DMIC_GAIN_0DB)
#define DMIC_CH1_BOOST_SETTING           (DMIC_BOOST_0DB)
#define DMIC_DEBUG_FILL_BYTE             (0xA5U)
#define DMIC_DMA_ALIGN_BYTES             (64U)
/* Linker-provided capture region should reserve:
 * DMIC_CAPTURE_TOTAL_BYTES + (DMIC_DMA_ALIGN_BYTES - 1U). */
#define DMIC_CAPTURE_RESERVED_BYTES      (DMIC_CAPTURE_TOTAL_BYTES + (DMIC_DMA_ALIGN_BYTES - 1U))


/*******************************************************************************
*                              Variable definitions
*******************************************************************************/

extern uint8_t __img_buff_start[];
static uint8_t * const data_buff = (uint8_t *)__img_buff_start;

/* DMIC interface configuration for PDM clock and input settings. */
static const dmic_io_config_t dmic_config = {
    .fs_Hz = CONFIG_APP_DMIC_SAMPLE_RATE_HZ,
    .pdm_clk_Hz = DMIC_PDM_CLK_SETTING_HZ,
    .polarity_reversal = false,
    .channel_swap = false,
    .input_phase = DMIC_PHASE_POS_EDGE_ALIGN_NEG,
};

/* DMIC ADC channel configuration for filter and power settings. */
static const dmic_channel_config_t adc_cfg = {
    .hpf_cutoff_freq = 0U,
    .enable = true,
    .enable_low_power = false,
    .enable_ll_filter = false,
    .enable_hpf =  false,
    .enable_iir = false,
};

/* DMIC FIFO data-path configuration for Channel 0 capture. */
static const dmic_data_path_config_t fifo_path_cfg_ch0 = {
    .channel = DMIC_CH_0,
    .transfer_mode = DMIC_TRANSFER_MODE_FIFO,
    .cfg.fifo = {
        .enable = true,
        .threshold = 6U,
        .int_almost_full_enable = true,
        .int_full_enable = true,
        .int_overflow_enable = true,
    },
};

#if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
/* DMIC FIFO data-path configuration for Channel 1 capture. */
static const dmic_data_path_config_t fifo_path_cfg_ch1 = {
    .channel = DMIC_CH_1,
    .transfer_mode = DMIC_TRANSFER_MODE_FIFO,
    .cfg.fifo = {
        .enable = true,
        .threshold = 6U,
        .int_almost_full_enable = true,
        .int_full_enable = true,
        .int_overflow_enable = true,
    },
};
#endif

/* DMIC DMA data-path configuration for interleaved buffer mode. */
static dmic_data_path_config_t dma_path_cfg_interleaved = {
    .channel = DMIC_CH_0,
    .transfer_mode = DMIC_TRANSFER_MODE_DMA,
    .cfg.dma = {
        .buffer = NULL,
        .buffer_bytes = DMIC_CAPTURE_TOTAL_BYTES,
        .period_bytes = DMIC_DMA_RING_PERIOD_BYTES,
        .frame_bytes = DMIC_CAPTURE_FRAME_BYTES,
    },
};

static volatile uint32_t dmic_nb_bytes_captured = 0U;
static volatile uint32_t dmic_nb_target_bytes = 0U;
static volatile bool dmic_nb_overflow = false;
static volatile bool dmic_nb_error = false;

/*******************************************************************************
*                              Function definitions
*******************************************************************************/

/**
 * \brief DMIC event callback handler for non-blocking capture.
 *
 * This callback is invoked by the DMIC driver to notify about capture-related
 * events such as read completion or overflow conditions. It updates the global
 * capture status, including the number of bytes captured and completion flags.
 *
 * \param instance   DMIC instance identifier.
 * \param channel    DMIC channel identifier.
 * \param event      Event type indicating the status of the capture.
 * \param offset     Offset in the buffer where new data is written.
 * \param size       Size of the newly captured data in bytes.
 * \param user_data  User-defined context pointer (unused in this implementation).
 *
 * \return void
 */
static void dmic_sample_app_event_cb(dmic_instance_en instance, uint8_t channel,
                                     dmic_event_en event, uint32_t offset,
                                     uint32_t size, void *user_data)
{
    (void)instance;
    (void)channel;
    (void)offset;
    (void)user_data;

    if (event == DMIC_EVENT_OVERFLOW) {
        dmic_nb_overflow = true;
        return;
    }

    if (event == DMIC_EVENT_ERROR) {
        dmic_nb_error = true;
        return;
    }

    if ((event == DMIC_EVENT_READ_COMPLETE) ||
        (event == DMIC_EVENT_READ_PARTIAL_COMPLETE)) {
        dmic_nb_bytes_captured += size;
    }
}

/**
 * \brief Loads a sample from a byte buffer in little-endian format.
 *
 * This function reads a sample from the input buffer using the specified
 * sample index and byte width. The sample bytes are assembled into a
 * 32-bit value assuming little-endian ordering.
 *
 * \param samples       Pointer to the input sample buffer.
 * \param sample_index  Index of the sample to be loaded.
 * \param sample_bytes  Number of bytes per sample.
 *
 * \return Returns the assembled sample value as a 32-bit unsigned integer.
 */
static uint32_t dmic_load_sample_le(const uint8_t *samples, uint32_t sample_index,
                                    uint32_t sample_bytes)
{
    const uint8_t *sample_ptr = &samples[sample_index * sample_bytes];
    uint32_t sample = 0U;
    uint32_t byte_idx;

    for (byte_idx = 0U; byte_idx < sample_bytes; ++byte_idx) {
        sample |= ((uint32_t)sample_ptr[byte_idx]) << (8U * byte_idx);
    }

    return sample;
}

/**
 * \brief Main entry function for the DMIC sample application.
 *
 * This function serves as the starting point for the DMIC sample
 * application. It initializes required configurations and triggers
 * the execution of DMIC capture and processing workflows.
 *
 * \return void
 */
void dmic_sample_app_main(void *pvParameters)
{
    (void)pvParameters;
    uintptr_t aligned_addr;
#if CONFIG_APP_DMIC_UART_DUMP
    uint32_t i;
    uint32_t dump_count = 0U;
#endif
    uint32_t captured_total_bytes = 0U;
    uint32_t captured_total_words = 0U;
    bool capture_valid = false;
    uint8_t *capture_buff = data_buff;
    dmic_status_en status;
    dmic_buffer_context_t buf = {
        /* In interleaved FIFO mode dmic_read() pulls CH0/CH1 frames from the combined FIFO. */
        .channel = DMIC_CH_0,
        .buffer = NULL,
        .buffer_size = DMIC_CAPTURE_TOTAL_BYTES,
        .offset_bytes = 0U,
        .available_bytes = 0U,
    };

    board_dmic_power();

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] init start: inst=%u\n",
             (unsigned int)DMIC_INSTANCE_0);
    status = dmic_init(DMIC_INSTANCE_0);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_init failed: %d\n", status);
        return;
    }
    
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] init done\n");

#if CONFIG_APP_DMIC_NONBLOCKING_READ || CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    status = dmic_register_callback(DMIC_INSTANCE_0, dmic_sample_app_event_cb, NULL);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_register_callback failed: %d\n", status);
        return;
    }
#endif

    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] io cfg request: fs=%u pdm_clk=%u phase=%u swap=%u pol_rev=%u\n",
             (unsigned int)dmic_config.fs_Hz,
             (unsigned int)dmic_config.pdm_clk_Hz,
             (unsigned int)dmic_config.input_phase,
             (unsigned int)(dmic_config.channel_swap ? 1U : 0U),
             (unsigned int)(dmic_config.polarity_reversal ? 1U : 0U));
    
    status = dmic_configure_io(DMIC_INSTANCE_0, &dmic_config);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_configure_io failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] io cfg done\n");

    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] ch0 cfg request: en=%u ll=%u lp=%u hpf=%u cutoff=%u\n",
             (unsigned int)(adc_cfg.enable ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_ll_filter ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_low_power ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_hpf ? 1U : 0U),
             (unsigned int)adc_cfg.hpf_cutoff_freq);
    status = dmic_config_channel(DMIC_INSTANCE_0, DMIC_CH_0, &adc_cfg);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_config_channel ch0 failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch0 cfg done\n");

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch0 gain request: %u\n",
             (unsigned int)DMIC_CH0_GAIN_SETTING);
    status = dmic_set_channel_gain(DMIC_INSTANCE_0, DMIC_CH_0, DMIC_CH0_GAIN_SETTING);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_set_channel_gain ch0 failed: %d\n", status);
        return;
    }

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch0 boost request: %u\n",
             (unsigned int)DMIC_CH0_BOOST_SETTING);
    status = dmic_set_channel_boost(DMIC_INSTANCE_0, DMIC_CH_0, DMIC_CH0_BOOST_SETTING);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_set_channel_boost ch0 failed: %d\n", status);
        return;
    }

#if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] ch1 cfg request: en=%u ll=%u lp=%u hpf=%u cutoff=%u\n",
             (unsigned int)(adc_cfg.enable ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_ll_filter ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_low_power ? 1U : 0U),
             (unsigned int)(adc_cfg.enable_hpf ? 1U : 0U),
             (unsigned int)adc_cfg.hpf_cutoff_freq);
    status = dmic_config_channel(DMIC_INSTANCE_0, DMIC_CH_1, &adc_cfg);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_config_channel ch1 failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch1 cfg done\n");

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch1 gain request: %u\n",
             (unsigned int)DMIC_CH1_GAIN_SETTING);
    status = dmic_set_channel_gain(DMIC_INSTANCE_0, DMIC_CH_1, DMIC_CH1_GAIN_SETTING);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_set_channel_gain ch1 failed: %d\n", status);
        return;
    }

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] ch1 boost request: %u\n",
             (unsigned int)DMIC_CH1_BOOST_SETTING);
    status = dmic_set_channel_boost(DMIC_INSTANCE_0, DMIC_CH_1, DMIC_CH1_BOOST_SETTING);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_set_channel_boost ch1 failed: %d\n", status);
        return;
    }
#endif

#if CONFIG_APP_DMIC_DMA_READ || CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    aligned_addr = (((uintptr_t)data_buff) + (DMIC_DMA_ALIGN_BYTES - 1U)) &
                   (~((uintptr_t)DMIC_DMA_ALIGN_BYTES - 1U));
    capture_buff = (uint8_t *)aligned_addr;
    if ((((uintptr_t)capture_buff + DMIC_CAPTURE_TOTAL_BYTES) < (uintptr_t)capture_buff)) {
        LOG_ERROR(LOG_MOD_DMIC, "[APP][DMIC] dma buffer alignment overflow\n");
        return;
    }
    dma_path_cfg_interleaved.cfg.dma.buffer = (void *)capture_buff;
    buf.buffer = capture_buff;

    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] dma path request: instance-level interleaved stream period_bytes=%u ring_bytes=%u frame_bytes=%u addr=%p aligned_from=%p\n",
             (unsigned int)dma_path_cfg_interleaved.cfg.dma.period_bytes,
             (unsigned int)dma_path_cfg_interleaved.cfg.dma.buffer_bytes,
             (unsigned int)dma_path_cfg_interleaved.cfg.dma.frame_bytes,
             (void *)capture_buff,
             (void *)data_buff);
    status = dmic_config_data_path(DMIC_INSTANCE_0, &dma_path_cfg_interleaved);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_config_data_path dma failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] dma path cfg done\n");
#else
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] fifo ch0 request: en=%u threshold=%u afull=%u full=%u over=%u\n",
             (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.enable ? 1U : 0U),
             (unsigned int)fifo_path_cfg_ch0.cfg.fifo.threshold,
             (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.int_almost_full_enable ? 1U : 0U),
             (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.int_full_enable ? 1U : 0U),
             (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.int_overflow_enable ? 1U : 0U));
    status = dmic_config_data_path(DMIC_INSTANCE_0, &fifo_path_cfg_ch0);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_config_data_path ch0 failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] fifo ch0 cfg done\n");

#if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] fifo ch1 request: en=%u threshold=%u afull=%u full=%u over=%u\n",
             (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.enable ? 1U : 0U),
             (unsigned int)fifo_path_cfg_ch1.cfg.fifo.threshold,
             (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.int_almost_full_enable ? 1U : 0U),
             (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.int_full_enable ? 1U : 0U),
             (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.int_overflow_enable ? 1U : 0U));
    status = dmic_config_data_path(DMIC_INSTANCE_0, &fifo_path_cfg_ch1);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_config_data_path ch1 failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] fifo ch1 cfg done\n");
#endif
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] irq request: mask=0x%08X (AFULL|FULL|OVER)\n",
             (unsigned int)(DMIC_INT_AFULL | DMIC_INT_FULL | DMIC_INT_OVER));
    status = dmic_enable_interrupts(
        DMIC_INSTANCE_0, DMIC_INT_AFULL | DMIC_INT_FULL | DMIC_INT_OVER);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_enable_interrupts failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] irq cfg done\n");
#endif
    if (buf.buffer == NULL) {
        buf.buffer = capture_buff;
    }

#if CONFIG_APP_DMIC_DMA_READ || CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    /* Prefill before dmic_start so DMA never races and overwrites app fill. */
    (void)memset(capture_buff, DMIC_DEBUG_FILL_BYTE, DMIC_CAPTURE_TOTAL_BYTES);
    (void)cache_clean_addr((void *)capture_buff,
                           (uint32_t)DMIC_CAPTURE_TOTAL_BYTES);
#endif

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] enable request\n");
    status = dmic_enable(DMIC_INSTANCE_0);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_enable failed: %d\n", status);
        return;
    }
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] enable done\n");

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] start request\n");
    status = dmic_start(DMIC_INSTANCE_0);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "dmic_start failed: %d\n", status);
        goto cleanup;
    }

#if CONFIG_APP_DMIC_DMA_READ || CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] settle delay after start: %u ms\n",
             (unsigned int)DMIC_START_SETTLE_DELAY_MS);
    vTaskDelay(pdMS_TO_TICKS(DMIC_START_SETTLE_DELAY_MS));
#endif

    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] capture started\n");
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] capture target: samples=%u bytes=%u timeout_ms=%u\n",
             (unsigned int)SAMPLE_LENGTH_VERIFY,
             (unsigned int)DMIC_CAPTURE_TOTAL_BYTES,
             (unsigned int)DMIC_READ_TIMEOUT_MS);
#if CONFIG_APP_DMIC_DMA_READ || CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    LOG_INFO(LOG_MOD_DMIC,
             "[APP][DMIC] dma aligned buffer requirement: reserve at least %u bytes\n",
             (unsigned int)DMIC_CAPTURE_RESERVED_BYTES);
#endif

#if CONFIG_APP_DMIC_DMA_READ
    {
        uint32_t captured_bytes = 0U;

        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][DMA] request: stereo interleaved samples=%u bytes=%u sample_bytes=%u\n",
                 (unsigned int)SAMPLE_LENGTH_VERIFY,
                 (unsigned int)DMIC_CAPTURE_TOTAL_BYTES,
                 (unsigned int)DMIC_CAPTURE_SAMPLE_BYTES);

        while (captured_bytes < DMIC_CAPTURE_TOTAL_BYTES) {
            status = dmic_read(DMIC_INSTANCE_0, &buf, DMIC_READ_TIMEOUT_MS);
            if (status != DMIC_OK) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "[APP][DMIC][DMA] capture failed: %d offset=%u bytes=%u captured=%u\n",
                          status,
                          (unsigned int)buf.offset_bytes,
                          (unsigned int)buf.available_bytes,
                          (unsigned int)captured_bytes);
                goto cleanup;
            }

            if (buf.available_bytes == 0U) {
                continue;
            }

            (void)cache_invalidate_addr(CACHE_TYPE_DATA,
                                        &buf.buffer[buf.offset_bytes],
                                        buf.available_bytes);

            if (captured_bytes + buf.available_bytes > DMIC_CAPTURE_TOTAL_BYTES) {
                captured_bytes = DMIC_CAPTURE_TOTAL_BYTES;
            } else {
                captured_bytes += buf.available_bytes;
            }
        }

        captured_total_bytes = captured_bytes;
        captured_total_words = captured_total_bytes / DMIC_CAPTURE_SAMPLE_BYTES;
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][DMA] stereo interleaved read done: samples=%u frames=%u bytes=%u\n",
                 (unsigned int)captured_total_words,
                 (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                 (unsigned int)captured_total_bytes);
        capture_valid = true;
    }
#elif CONFIG_APP_DMIC_READ
    {
        uint32_t captured_bytes = 0U;
        uint32_t chunk_bytes;

        #if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC] read request: stereo interleaved fifo bytes=%u timeout=%u ch0=%u ch1=%u\n",
                 (unsigned int)buf.buffer_size,
                 (unsigned int)DMIC_READ_TIMEOUT_MS,
                 (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.enable ? 1U : 0U),
                 (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.enable ? 1U : 0U));
        #else
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC] read request: mono fifo bytes=%u timeout=%u ch0=%u\n",
                 (unsigned int)buf.buffer_size,
                 (unsigned int)DMIC_READ_TIMEOUT_MS,
                 (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.enable ? 1U : 0U));
        #endif

        while (captured_bytes < DMIC_CAPTURE_TOTAL_BYTES) {
            buf.buffer = &capture_buff[captured_bytes];
            buf.buffer_size = DMIC_CAPTURE_TOTAL_BYTES - captured_bytes;
            buf.offset_bytes = 0U;
            buf.available_bytes = 0U;
            status = dmic_read(DMIC_INSTANCE_0, &buf, DMIC_READ_TIMEOUT_MS);
            if (status != DMIC_OK) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "dmic_read failed: %d offset=%u bytes=%u captured=%u\n",
                          status,
                          (unsigned int)buf.offset_bytes,
                          (unsigned int)buf.available_bytes,
                          (unsigned int)captured_bytes);
                goto cleanup;
            }

            if (buf.available_bytes == 0U) {
                continue;
            }

            chunk_bytes = buf.available_bytes;
            if (chunk_bytes > (DMIC_CAPTURE_TOTAL_BYTES - captured_bytes)) {
                chunk_bytes = DMIC_CAPTURE_TOTAL_BYTES - captured_bytes;
            }

            if (captured_bytes + chunk_bytes > DMIC_CAPTURE_TOTAL_BYTES) {
                captured_bytes = DMIC_CAPTURE_TOTAL_BYTES;
            } else {
                captured_bytes += chunk_bytes;
            }
        }

        captured_total_bytes = captured_bytes;
        captured_total_words = captured_total_bytes / DMIC_CAPTURE_SAMPLE_BYTES;
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC] read done: interleaved words=%u frames=%u bytes=%u\n",
                 (unsigned int)captured_total_words,
                 (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                 (unsigned int)captured_total_bytes);
        capture_valid = true;
    }
#elif CONFIG_APP_DMIC_NONBLOCKING_READ
    {
        uint32_t nb_target_words;
        uint32_t app_captured_bytes = 0U;
        TickType_t start_tick;
        TickType_t timeout_ticks;
        dmic_buffer_context_t nb_buf;

        nb_target_words = SAMPLE_LENGTH_VERIFY;
        #if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
        if ((nb_target_words & 0x1U) != 0U) {
            --nb_target_words;
        }
        #endif

        #if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][NB] read request: stereo interleaved fifo target_words=%u ch0=%u ch1=%u\n",
                 (unsigned int)nb_target_words,
                 (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.enable ? 1U : 0U),
                 (unsigned int)(fifo_path_cfg_ch1.cfg.fifo.enable ? 1U : 0U));
        #else
        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][NB] read request: mono fifo target_words=%u ch0=%u\n",
                 (unsigned int)nb_target_words,
                 (unsigned int)(fifo_path_cfg_ch0.cfg.fifo.enable ? 1U : 0U));
        #endif

        dmic_nb_bytes_captured = 0U;
        dmic_nb_target_bytes = 0U;
        dmic_nb_overflow = false;
        dmic_nb_error = false;

        nb_buf.channel = buf.channel;
        nb_buf.buffer = capture_buff;
        nb_buf.buffer_size = nb_target_words * DMIC_CAPTURE_SAMPLE_BYTES;
        nb_buf.offset_bytes = 0U;
        nb_buf.available_bytes = 0U;
        dmic_nb_target_bytes = nb_buf.buffer_size;

        start_tick = xTaskGetTickCount();
        timeout_ticks = pdMS_TO_TICKS(DMIC_READ_TIMEOUT_MS);
        while (app_captured_bytes < dmic_nb_target_bytes) {
            if ((xTaskGetTickCount() - start_tick) >= timeout_ticks) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "[APP][DMIC][NB] timeout waiting for capture completion\n");
                goto cleanup;
            }

            if (dmic_nb_error || dmic_nb_overflow) {
                break;
            }

            nb_buf.buffer = &capture_buff[app_captured_bytes];
            nb_buf.buffer_size = dmic_nb_target_bytes - app_captured_bytes;
            nb_buf.offset_bytes = 0U;
            nb_buf.available_bytes = 0U;
            status = dmic_read_nonblocking(DMIC_INSTANCE_0, &nb_buf);
            if (status != DMIC_OK) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "[APP][DMIC][NB] dmic_read_nonblocking failed: %d\n",
                          status);
                goto cleanup;
            }
            if (nb_buf.available_bytes != 0U) {
                app_captured_bytes += nb_buf.available_bytes;
                if (app_captured_bytes > dmic_nb_target_bytes) {
                    app_captured_bytes = dmic_nb_target_bytes;
                }
            }

            vTaskDelay(pdMS_TO_TICKS(1));
        }

        if (dmic_nb_error) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][NB] dmic_read_nonblocking failed: driver reported error\n");
            goto cleanup;
        }

        captured_total_bytes = app_captured_bytes;
        captured_total_words = captured_total_bytes / DMIC_CAPTURE_SAMPLE_BYTES;
        if (captured_total_words == 0U) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][NB] dmic_read_nonblocking failed: no samples captured\n");
            goto cleanup;
        }

        if (dmic_nb_overflow) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][NB] fifo overflow detected after words=%u frames=%u bytes=%u\n",
                      (unsigned int)captured_total_words,
                      (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                      (unsigned int)captured_total_bytes);
        }

        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][NB] read done: interleaved words=%u frames=%u bytes=%u\n",
                 (unsigned int)captured_total_words,
                 (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                 (unsigned int)captured_total_bytes);
        if (captured_total_words < nb_target_words) {
            LOG_INFO(LOG_MOD_DMIC,
                     "[APP][DMIC][NB] partial capture: requested_words=%u captured_words=%u overflow=%u\n",
                     (unsigned int)nb_target_words,
                     (unsigned int)captured_total_words,
                     (unsigned int)(dmic_nb_overflow ? 1U : 0U));
        }
        capture_valid = true;
    }
#elif CONFIG_APP_DMIC_DMA_NONBLOCKING_READ
    {
        uint32_t nb_target_words;
        uint32_t app_captured_bytes = 0U;
        uint32_t cb_bytes_seen = 0U;
        TickType_t start_tick;
        TickType_t timeout_ticks;
        dmic_buffer_context_t nb_buf;

        nb_target_words = SAMPLE_LENGTH_VERIFY;
        #if (CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT == 2U)
        if ((nb_target_words & 0x1U) != 0U) {
            --nb_target_words;
        }
        #endif

        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][DMA-NB] read request: stereo interleaved dma target_samples=%u bytes=%u\n",
                 (unsigned int)nb_target_words,
                 (unsigned int)(nb_target_words * DMIC_CAPTURE_SAMPLE_BYTES));

        dmic_nb_bytes_captured = 0U;
        dmic_nb_target_bytes = 0U;
        dmic_nb_overflow = false;
        dmic_nb_error = false;

        nb_buf.channel = buf.channel;
        nb_buf.buffer = capture_buff;
        nb_buf.buffer_size = nb_target_words * DMIC_CAPTURE_SAMPLE_BYTES;
        nb_buf.offset_bytes = 0U;
        nb_buf.available_bytes = 0U;
        dmic_nb_target_bytes = nb_buf.buffer_size;

        start_tick = xTaskGetTickCount();
        timeout_ticks = pdMS_TO_TICKS(DMIC_READ_TIMEOUT_MS);
        while (app_captured_bytes < dmic_nb_target_bytes) {
            if ((xTaskGetTickCount() - start_tick) >= timeout_ticks) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "[APP][DMIC][DMA-NB] timeout waiting for capture completion\n");
                goto cleanup;
            }

            if (dmic_nb_error || dmic_nb_overflow) {
                break;
            }

            if (dmic_nb_bytes_captured == cb_bytes_seen) {
                vTaskDelay(pdMS_TO_TICKS(1));
                continue;
            }

            cb_bytes_seen = dmic_nb_bytes_captured;
            status = dmic_read_nonblocking(DMIC_INSTANCE_0, &nb_buf);
            if (status != DMIC_OK) {
                LOG_ERROR(LOG_MOD_DMIC,
                          "[APP][DMIC][DMA-NB] dmic_read_nonblocking failed: %d\n",
                          status);
                goto cleanup;
            }
            if (nb_buf.available_bytes != 0U) {
                (void)cache_invalidate_addr(CACHE_TYPE_DATA,
                                            &nb_buf.buffer[nb_buf.offset_bytes],
                                            nb_buf.available_bytes);
                app_captured_bytes += nb_buf.available_bytes;
                if (app_captured_bytes > dmic_nb_target_bytes) {
                    app_captured_bytes = dmic_nb_target_bytes;
                }
            }
            vTaskDelay(pdMS_TO_TICKS(1));
        }

        if (dmic_nb_error) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][DMA-NB] dmic_read_nonblocking failed: driver reported DMA error\n");
            goto cleanup;
        }

        captured_total_bytes = app_captured_bytes;
        captured_total_words = captured_total_bytes / DMIC_CAPTURE_SAMPLE_BYTES;
        if (captured_total_words == 0U) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][DMA-NB] dmic_read_nonblocking failed: no samples captured\n");
            goto cleanup;
        }

        if (dmic_nb_overflow) {
            LOG_ERROR(LOG_MOD_DMIC,
                      "[APP][DMIC][DMA-NB] overflow detected after words=%u frames=%u bytes=%u\n",
                      (unsigned int)captured_total_words,
                      (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                      (unsigned int)captured_total_bytes);
        }

        LOG_INFO(LOG_MOD_DMIC,
                 "[APP][DMIC][DMA-NB] read done: interleaved words=%u frames=%u bytes=%u\n",
                 (unsigned int)captured_total_words,
                 (unsigned int)(captured_total_words / CONFIG_APP_DMIC_CAPTURE_CHANNEL_COUNT),
                 (unsigned int)captured_total_bytes);
        if (captured_total_words < nb_target_words) {
            LOG_INFO(LOG_MOD_DMIC,
                     "[APP][DMIC][DMA-NB] partial capture: requested_words=%u captured_words=%u overflow=%u\n",
                     (unsigned int)nb_target_words,
                     (unsigned int)captured_total_words,
                     (unsigned int)(dmic_nb_overflow ? 1U : 0U));
        }
        capture_valid = true;
    }
#else
    LOG_ERROR(LOG_MOD_DMIC,
              "[APP][DMIC] capture path disabled: enable CONFIG_APP_DMIC_READ, CONFIG_APP_DMIC_NONBLOCKING_READ, CONFIG_APP_DMIC_DMA_READ, or CONFIG_APP_DMIC_DMA_NONBLOCKING_READ\n");
    goto cleanup;
#endif

cleanup:
    status = dmic_stop(DMIC_INSTANCE_0);
    if (status != DMIC_OK) {
        LOG_ERROR(LOG_MOD_DMIC, "[APP][DMIC] stop failed: %d\n", status);
    } else {
        LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] stop done\n");
    }

    if (!capture_valid) {
        goto task_exit;
    }

    if ((captured_total_words == 0U) || (captured_total_bytes == 0U)) {
        LOG_ERROR(LOG_MOD_DMIC, "[APP][DMIC] capture completed with empty buffer\n");
        goto task_exit;
    }

    LOG_INFO(LOG_MOD_DMIC, "DMIC samples captured: %u\n", (unsigned int)captured_total_words);
#if CONFIG_APP_DMIC_UART_DUMP
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] Uart Dump: Enabled\n");
    dump_count = (captured_total_words < DMIC_PRINT_SAMPLE_COUNT) ?
        captured_total_words : DMIC_PRINT_SAMPLE_COUNT;

    LOG_INFO(LOG_MOD_DMIC, "DMIC first %u samples: index,raw32_hex\n",
             (unsigned int)dump_count);
    for (i = 0U; i < dump_count; ++i) {
        uint32_t sample = dmic_load_sample_le(capture_buff, i, DMIC_CAPTURE_SAMPLE_BYTES);
        LOG_INFO(LOG_MOD_DMIC, "%u,0x%08X\n", (unsigned int)i, (unsigned int)sample);
        vTaskDelay(pdMS_TO_TICKS(DMIC_LOG_LINE_DELAY_MS));
    }
#else
    LOG_INFO(LOG_MOD_DMIC, "[APP][DMIC] Uart Dump: Disabled\n");
#endif
    LOG_INFO(LOG_MOD_DMIC, "DMIC PDM-Rx Sample App completed\n");
    vTaskDelay(pdMS_TO_TICKS(DMIC_LOG_FLUSH_DELAY_MS));

task_exit:
    vTaskDelete(NULL);
}
