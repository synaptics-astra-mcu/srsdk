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

#include "i2s_cnxt.h"

/*
* CNXT support is kept as an explicit placeholder backend for now.
* The common layer can link against these entry points, while the
* backend reports that runtime operations are not currently available.
*/

/**
* \brief Reset CNXT backend-private runtime state.
*
* This placeholder backend does not maintain runtime state in the current
* implementation, so the function intentionally performs no work.
*
* \param ctx Pointer to CNXT backend context.
*/
void i2s_cnxt_reset_context(i2s_rt_ctx_t *ctx)
{
    (void)ctx;
}

/**
* \brief Report whether the CNXT backend uses shared memory interface state.
*
* The placeholder CNXT backend does not activate any shared memory state.
*
* \param ctx Pointer to CNXT backend context.
*
* \return false in the current placeholder implementation.
*/
bool i2s_cnxt_shared_mem_active(const i2s_rt_ctx_t *ctx)
{
    (void)ctx;
    return false;
}

#if CONFIG_MODULE_DMA_ENABLED
/**
* \brief Select a DMA instance for the CNXT backend.
*
* DMA-backed CNXT operation is not available in the current placeholder
* implementation.
*
* \param ctx          Pointer to CNXT backend context.
* \param dma_instance Requested DMA instance identifier.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_set_dma_instance(i2s_rt_ctx_t *ctx, dma_instance_en dma_instance)
{
    (void)ctx;
    (void)dma_instance;
    return I2S_ERROR_NOT_SUPPORTED;
}
#endif

/**
* \brief Initialize the CNXT backend.
*
* The CNXT backend is currently provided as a link-safe placeholder only.
*
* \param ctx Pointer to CNXT backend context.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
INIT_CODE i2s_status_en i2s_cnxt_init(i2s_rt_ctx_t *ctx)
{
    (void)ctx;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Deinitialize the CNXT backend.
*
* The CNXT backend is currently provided as a link-safe placeholder only.
*
* \param ctx Pointer to CNXT backend context.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_deinit(i2s_rt_ctx_t *ctx)
{
    (void)ctx;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Configure CNXT backend parameters for a direction.
*
* Configuration is not available in the current placeholder implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
* \param cfg       Pointer to I2S configuration data.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_configure(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                 const i2s_config_t *cfg)
{
    (void)ctx;
    (void)direction;
    (void)cfg;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Retrieve the active CNXT configuration for a direction.
*
* Configuration queries are not available in the current placeholder
* implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
* \param config    Output configuration structure.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_get_config(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                  i2s_config_t *config)
{
    (void)ctx;
    (void)direction;
    (void)config;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Retrieve CNXT backend capabilities.
*
* Capability queries are not available in the current placeholder
* implementation.
*
* \param ctx  Pointer to CNXT backend context.
* \param caps Output capability structure.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_get_capabilities(i2s_rt_ctx_t *ctx, i2s_capabilities_t *caps)
{
    (void)ctx;
    (void)caps;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Execute a CNXT trigger command for a direction.
*
* Runtime trigger control is not available in the current placeholder
* implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
* \param cmd       Trigger command to execute.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_trigger(i2s_rt_ctx_t *ctx, i2s_direction_en direction, i2s_trigger_cmd_en cmd)
{
    (void)ctx;
    (void)direction;
    (void)cmd;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Register an event callback for the CNXT backend.
*
* Callback registration is not available in the current placeholder
* implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param callback  Event callback function.
* \param user_data Opaque user data passed to the callback.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_register_callback(i2s_rt_ctx_t *ctx, i2s_event_cb_t callback, void *user_data)
{
    (void)ctx;
    (void)callback;
    (void)user_data;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Register a buffer callback for the CNXT backend.
*
* Buffer callback registration is not available in the current placeholder
* implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param callback  Buffer callback function.
* \param user_data Opaque user data passed to the callback.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_register_buffer_callback(i2s_rt_ctx_t *ctx, i2s_buffer_cb_t callback,
                                                void *user_data)
{
    (void)ctx;
    (void)callback;
    (void)user_data;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Queue an asynchronous TX transfer for the CNXT backend.
*
* Asynchronous TX is not available in the current placeholder implementation.
*
* \param ctx    Pointer to CNXT backend context.
* \param buffer Pointer to TX buffer data.
* \param size   Size of the TX buffer in bytes.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_write_async(i2s_rt_ctx_t *ctx, const void *buffer, size_t size)
{
    (void)ctx;
    (void)buffer;
    (void)size;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Queue an asynchronous RX transfer for the CNXT backend.
*
* Asynchronous RX is not available in the current placeholder implementation.
*
* \param ctx    Pointer to CNXT backend context.
* \param buffer Pointer to RX buffer storage.
* \param size   Size of the RX buffer in bytes.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_read_async(i2s_rt_ctx_t *ctx, void *buffer, size_t size)
{
    (void)ctx;
    (void)buffer;
    (void)size;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Retrieve the current CNXT backend state for a direction.
*
* The placeholder CNXT backend does not enter active runtime states.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
*
* \return ::I2S_STATE_NOT_READY in the current placeholder implementation.
*/
i2s_state_en i2s_cnxt_get_state(i2s_rt_ctx_t *ctx, i2s_direction_en direction)
{
    (void)ctx;
    (void)direction;
    return I2S_STATE_NOT_READY;
}

/**
* \brief Flush pending CNXT backend activity for a direction.
*
* Flush control is not available in the current placeholder implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_flush(i2s_rt_ctx_t *ctx, i2s_direction_en direction)
{
    (void)ctx;
    (void)direction;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Retrieve the configured FIFO depth for a CNXT direction.
*
* FIFO depth queries are not available in the current placeholder
* implementation.
*
* \param ctx       Pointer to CNXT backend context.
* \param direction Requested transfer direction.
* \param depth     Output FIFO depth in words.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_get_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction, uint32_t *depth)
{
    (void)ctx;
    (void)direction;
    (void)depth;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Configure FIFO depth for a CNXT direction.
*
* FIFO depth updates are not available in the current placeholder
* implementation.
*
* \param ctx         Pointer to CNXT backend context.
* \param direction   Requested transfer direction.
* \param depth_words Requested FIFO depth in words.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_set_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction, uint32_t depth_words)
{
    (void)ctx;
    (void)direction;
    (void)depth_words;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Enable or disable CNXT backend interrupts.
*
* Interrupt control is not available in the current placeholder
* implementation.
*
* \param ctx    Pointer to CNXT backend context.
* \param enable Non-zero to enable interrupts, zero to disable them.
*
* \return ::I2S_ERROR_NOT_SUPPORTED.
*/
i2s_status_en i2s_cnxt_intr_enable(i2s_rt_ctx_t *ctx, int enable)
{
    (void)ctx;
    (void)enable;
    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Handle a CNXT backend DMA IRQ.
*
* The placeholder CNXT backend does not service runtime interrupts in the
* current implementation.
*
* \param ctx Pointer to CNXT backend context.
*/
void i2s_cnxt_dma_irq_handler(i2s_rt_ctx_t *ctx)
{
    (void)ctx;
}
