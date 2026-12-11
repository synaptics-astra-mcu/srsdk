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

#ifndef I2S_CNXT_H_
#define I2S_CNXT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "i2s.h"
#include "i2s_priv.h"

#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif

typedef struct
{
    i2s_state_en tx_state;
    i2s_state_en rx_state;
    i2s_clock_mode_en clock_mode;
    i2s_word_size_en word_size;
    uint16_t num_of_channels;
    uint32_t sample_rate;
    bool enable_dma;
    bool initialized;
    bool configured;
    const void *tx_buffer;
    size_t tx_size;
    i2s_event_cb_t event_cb_func;
    i2s_buffer_cb_t buffer_cb_func;
    void *event_user_data;
    void *buffer_user_data;
} i2s_cnxt_priv_t;

/**
 * \brief Initialize the CNXT I2S backend.
 *
 * \param ctx I2S context pointer.
 *
 * \return I2S_OK on success, error code otherwise.
 */
INIT_CODE i2s_status_en i2s_cnxt_init(i2s_rt_ctx_t *ctx);

/**
 * \brief Deinitialize the CNXT I2S backend.
 *
 * \param ctx I2S context pointer.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_deinit(i2s_rt_ctx_t *ctx);

/**
 * \brief Reset CNXT backend runtime state to defaults.
 *
 * \param ctx I2S context pointer.
 */
void i2s_cnxt_reset_context(i2s_rt_ctx_t *ctx);

/**
 * \brief Return true when CNXT backend uses shared memory interface state.
 *
 * \param ctx I2S context pointer.
 *
 * \return true when shared memory state is active, false otherwise.
 */
bool i2s_cnxt_shared_mem_active(const i2s_rt_ctx_t *ctx);

/**
 * \brief Configure CNXT backend for the requested direction.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 * \param cfg Configuration parameters.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_configure(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                  const i2s_config_t *cfg);

/**
 * \brief Retrieve the last applied configuration for the direction.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 * \param config Output configuration structure.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_get_config(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                   i2s_config_t *config);

/**
 * \brief Query CNXT backend capabilities.
 *
 * \param ctx I2S context pointer.
 * \param caps Output capability structure.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_get_capabilities(i2s_rt_ctx_t *ctx, i2s_capabilities_t *caps);

/**
 * \brief Issue a trigger command to the CNXT backend.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 * \param cmd Trigger command.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_trigger(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                i2s_trigger_cmd_en cmd);

/**
 * \brief Register an event callback for CNXT backend events.
 *
 * \param ctx I2S context pointer.
 * \param callback Event callback function.
 * \param user_data User data passed to the callback.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_register_callback(i2s_rt_ctx_t *ctx, i2s_event_cb_t callback,
                                          void *user_data);

/**
 * \brief Register a buffer callback for CNXT backend transfers.
 *
 * \param ctx I2S context pointer.
 * \param callback Buffer callback function.
 * \param user_data User data passed to the callback.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_register_buffer_callback(i2s_rt_ctx_t *ctx, i2s_buffer_cb_t callback,
                                                 void *user_data);

/**
 * \brief Submit a TX buffer for asynchronous transfer.
 *
 * \param ctx I2S context pointer.
 * \param buffer Source buffer.
 * \param size Buffer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_write_async(i2s_rt_ctx_t *ctx, const void *buffer, size_t size);

/**
 * \brief Submit an RX buffer for asynchronous transfer.
 *
 * \param ctx I2S context pointer.
 * \param buffer Destination buffer.
 * \param size Buffer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_read_async(i2s_rt_ctx_t *ctx, void *buffer, size_t size);

/**
 * \brief Retrieve the current CNXT backend state.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 *
 * \return Current I2S state.
 */
i2s_state_en i2s_cnxt_get_state(i2s_rt_ctx_t *ctx, i2s_direction_en direction);

/**
 * \brief Flush the CNXT backend data path for the direction.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_flush(i2s_rt_ctx_t *ctx, i2s_direction_en direction);

/**
 * \brief Get configured FIFO depth for the direction.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 * \param depth Output depth in words.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_get_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                       uint32_t *depth);

/**
 * \brief Set FIFO depth for the direction.
 *
 * \param ctx I2S context pointer.
 * \param direction Transfer direction (TX/RX).
 * \param depth_words FIFO depth in words.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_set_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                       uint32_t depth_words);

#if CONFIG_MODULE_DMA_ENABLED
/**
 * \brief Select DMA instance for CNXT backend.
 *
 * \param ctx I2S context pointer.
 * \param dma_instance DMA instance to use.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_set_dma_instance(i2s_rt_ctx_t *ctx, dma_instance_en dma_instance);
#endif

/**
 * \brief Enable or disable CNXT backend interrupts.
 *
 * \param ctx I2S context pointer.
 * \param enable Non-zero to enable, zero to disable.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_cnxt_intr_enable(i2s_rt_ctx_t *ctx, int enable);

/**
 * \brief Handle DMA interrupt for CNXT backend.
 *
 * \param ctx I2S context pointer.
 */
void i2s_cnxt_dma_irq_handler(i2s_rt_ctx_t *ctx);

#ifdef __cplusplus
}
#endif

#endif /* I2S_CNXT_H_ */
