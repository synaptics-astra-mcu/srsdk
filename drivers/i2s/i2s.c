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

/*
 * Common I2S bridge:
 * - Public API remains in drivers/i2s/i2s.h
 * - Backend implementation is selected through an ops table.
 */

#include "i2s.h"
#include "i2s_syna.h"
#include "i2s_cnxt.h"
#include "i2s_priv.h"

#if CONFIG_MODULE_I2S_CNXT_ENABLED
static const i2s_ops_t cnxt_ops = {
    .init = i2s_cnxt_init,
    .deinit = i2s_cnxt_deinit,
    .reset_context = i2s_cnxt_reset_context,
    .shared_mem_active = i2s_cnxt_shared_mem_active,
    .configure = i2s_cnxt_configure,
    .get_config = i2s_cnxt_get_config,
    .get_capabilities = i2s_cnxt_get_capabilities,
    .trigger = i2s_cnxt_trigger,
    .register_callback = i2s_cnxt_register_callback,
    .register_buffer_callback = i2s_cnxt_register_buffer_callback,
    .write_async = i2s_cnxt_write_async,
    .read_async = i2s_cnxt_read_async,
    .get_state = i2s_cnxt_get_state,
    .flush = i2s_cnxt_flush,
    .get_fifo_depth = i2s_cnxt_get_fifo_depth,
    .set_fifo_depth = i2s_cnxt_set_fifo_depth,
#if CONFIG_MODULE_DMA_ENABLED
    .set_dma_instance = i2s_cnxt_set_dma_instance,
#endif
    .intr_enable = i2s_cnxt_intr_enable,
    .dma_irq_handler = i2s_cnxt_dma_irq_handler,
};
#else
static const i2s_ops_t cnxt_ops = {0};
#endif

#if CONFIG_MODULE_I2S_SYNA_ENABLED
static const i2s_ops_t syna_ops = {
    .init = i2s_syna_init,
    .deinit = i2s_syna_deinit,
    .reset_context = i2s_syna_reset_context,
    .shared_mem_active = i2s_syna_shared_mem_active,
    .configure = i2s_syna_configure,
    .get_config = i2s_syna_get_config,
    .get_capabilities = i2s_syna_get_capabilities,
    .trigger = i2s_syna_trigger,
    .register_callback = i2s_syna_register_callback,
    .register_buffer_callback = i2s_syna_register_buffer_callback,
    .write_async = i2s_syna_write_async,
    .read_async = i2s_syna_read_async,
    .get_state = i2s_syna_get_state,
    .flush = i2s_syna_flush,
    .get_fifo_depth = i2s_syna_get_fifo_depth,
    .set_fifo_depth = i2s_syna_set_fifo_depth,
    .intr_enable = i2s_syna_intr_enable,
    .dma_irq_handler = i2s_syna_dma_irq_handler,
};
#else
static const i2s_ops_t syna_ops = {0};
#endif

#define I2S_CTX(id, BASE, GBL_BASE, IRQn, CLK, MEMIF, MOD_IDX, OPS, PRIV_TYPE, TX_FIFO_WORDS, RX_FIFO_WORDS) \
    static PRIV_TYPE ctx_##id##_backend_storage = {0};                                                     \
    static i2s_rt_ctx_t rt_##id =                                                                           \
    {                                                                                                       \
        .instance      = (id),                                                                              \
        .base          = (uint32_t)(BASE),                                                                  \
        .gbl_base      = (uint32_t)(GBL_BASE),                                                              \
        .irqn          = (IRQn),                                                                            \
        .clk_id        = (CLK),                                                                             \
        .mem_if_type   = (MEMIF),                                                                           \
        .module_idx    = (MOD_IDX),                                                                         \
        .tx_fifo_depth = (TX_FIFO_WORDS),                                                                   \
        .rx_fifo_depth = (RX_FIFO_WORDS),                                                                   \
        .backend       = {                                                                                  \
            .ops = (OPS),                                                                                   \
            .priv = &ctx_##id##_backend_storage                                                             \
        }                                                                                                   \
    };                                                                                                      \
    static i2s_ctx_t ctx_##id =                                                                             \
    {                                                                                                       \
        .instance = (id),                                                                                   \
        .rt = &rt_##id                                                                                      \
    };

SOC_I2S_LIST
#undef I2S_CTX

static i2s_ctx_t *i2s_ctx_map[I2S_INSTANCE_COUNT] = {
#define I2S_CTX(id, BASE, GBL_BASE, IRQn, CLK, MEMIF, MOD_IDX, OPS, PRIV_TYPE, TX_FIFO_WORDS, RX_FIFO_WORDS) \
    (&ctx_##id),
    SOC_I2S_LIST
#undef I2S_CTX
};

/**
 * \brief Get the context for a specific I2S instance.
 *
 * This function returns the context for a given I2S instance.
 *
 * \param instance I2S instance ID.
 *
 * \return Pointer to the I2S context for the specified instance.
 */
static inline i2s_ctx_t *i2s_get_ctx(i2s_instance_en instance)
{
    return i2s_ctx_map[(uint32_t)instance];
}

/**
 * \brief Get the real-time context for a specific I2S instance.
 *
 * This function retrieves the real-time context associated with a given
 * I2S instance. If the context is invalid, it returns NULL.
 *
 * \param instance I2S instance ID.
 *
 * \return Pointer to the real-time context for the specified instance, or NULL if invalid.
 */
static inline i2s_rt_ctx_t *i2s_get_rt(i2s_instance_en instance)
{
    i2s_ctx_t *ctx = i2s_get_ctx(instance);

    if (ctx == NULL) {
        return NULL;
    }

    return ctx->rt;
}

/**
 * \brief Check if any I2S real-time memory interface is active, excluding a specific context.
 *
 * This function iterates through all I2S instances and checks if any memory interface is active,
 * excluding the specified context. It is useful to avoid interfering with a specific instance.
 *
 * \param exclude Pointer to the real-time context to exclude from the check.
 *
 * \return true if any memory interface is active (other than the excluded context), false otherwise.
 */
bool i2s_rt_any_mem_if_active(const i2s_rt_ctx_t *exclude)
{
    uint32_t i;
    i2s_rt_ctx_t *rt;

    for (i = 0U; i < (uint32_t)I2S_INSTANCE_COUNT; i++) {
        rt = i2s_get_rt((i2s_instance_en)i);
        if ((rt == NULL) || (rt == exclude) || (rt->backend.ops == NULL) ||
            (rt->backend.ops->shared_mem_active == NULL)) {
            continue;
        }
        if (rt->backend.ops->shared_mem_active(rt)) {
            return true;
        }
    }

    return false;
}

/**
 * \brief Initialize an I2S instance.
 *
 * Selects the appropriate backend based on the instance type
 * and initializes the I2S hardware.
 *
 * \param instance I2S instance ID.
 *
 * \return I2S_OK on success, error code otherwise.
 */
INIT_CODE i2s_status_en i2s_init(i2s_instance_en instance)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if (rt == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((rt->backend.ops == NULL) || (rt->backend.ops->init == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    if (rt->backend.ops->reset_context != NULL) {
        rt->backend.ops->reset_context(rt);
    }

    return rt->backend.ops->init(rt);
}

/**
 * \brief Deinitialize an I2S instance.
 *
 * \param instance I2S instance ID.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_deinit(i2s_instance_en instance)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->deinit == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->deinit(rt);
}

/**
 * \brief Get the current I2S configuration.
 *
 * \param instance I2S instance ID.
 * \param direction I2S direction (TX or RX).
 * \param config Pointer to configuration structure to populate.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_get_config(i2s_instance_en instance, i2s_direction_en direction, i2s_config_t *config)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->get_config == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->get_config(rt, direction, config);
}

/**
 * \brief Get I2S hardware capabilities.
 *
 * \param instance I2S instance ID.
 * \param caps Pointer to capabilities structure to populate.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_get_capabilities(i2s_instance_en instance, i2s_capabilities_t *caps)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->get_capabilities == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->get_capabilities(rt, caps);
}

/**
 * \brief Control I2S stream state.
 *
 * \param instance I2S instance ID.
 * \param direction I2S direction (TX or RX).
 * \param cmd Trigger command.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_trigger(i2s_instance_en instance, i2s_direction_en direction, i2s_trigger_cmd_en cmd)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->trigger == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->trigger(rt, direction, cmd);
}

/**
 * \brief Register or unregister I2S event callback.
 *
 * \param instance I2S instance ID.
 * \param callback Event callback function pointer (NULL to unregister).
 * \param user_data User context pointer.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_register_callback(i2s_instance_en instance, i2s_event_cb_t callback, void *user_data)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->register_callback == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->register_callback(rt, callback, user_data);
}

/**
 * \brief Register or unregister I2S buffer callback.
 *
 * \param instance I2S instance ID.
 * \param callback Buffer callback function pointer (NULL to unregister).
 * \param user_data User context pointer.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_register_buffer_callback(i2s_instance_en instance, i2s_buffer_cb_t callback, void *user_data)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->register_buffer_callback == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->register_buffer_callback(rt, callback, user_data);
}

/**
 * \brief Configure I2S clocking and format.
 *
 * \param id I2S instance ID.
 * \param direction I2S direction (TX or RX).
 * \param cfg Pointer to configuration structure.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_configure(i2s_instance_en id, i2s_direction_en direction, const i2s_config_t *cfg)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(id);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->configure == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->configure(rt, direction, cfg);
}

/**
 * \brief Queue a transmit buffer for asynchronous TX.
 *
 * \param instance I2S instance ID.
 * \param buffer Pointer to TX buffer.
 * \param size Buffer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_write_async(i2s_instance_en instance, const void *buffer, size_t size)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->write_async == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->write_async(rt, buffer, size);
}

/**
 * \brief Queue a receive buffer for asynchronous RX.
 *
 * \param instance I2S instance ID.
 * \param buffer Pointer to RX buffer.
 * \param size Buffer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_read_async(i2s_instance_en instance, void *buffer, size_t size)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->read_async == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->read_async(rt, buffer, size);
}

/**
 * \brief Get current I2S state for a direction.
 *
 * \param instance I2S instance ID.
 * \param direction I2S direction (TX or RX).
 *
 * \return Current I2S state.
 */
i2s_state_en i2s_get_state(i2s_instance_en instance, i2s_direction_en direction)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->get_state == NULL)) {
        return I2S_STATE_ERROR;
    }

    return rt->backend.ops->get_state(rt, direction);
}

/**
 * \brief Flush I2S FIFO and reset transfer state.
 *
 * \param instance I2S instance ID.
 * \param direction I2S direction (TX or RX).
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_flush(i2s_instance_en instance, i2s_direction_en direction)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->flush == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->flush(rt, direction);
}

i2s_status_en i2s_get_fifo_depth(i2s_instance_en instance, i2s_direction_en direction, uint32_t *depth)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->get_fifo_depth == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->get_fifo_depth(rt, direction, depth);
}

/**
 * \brief Set FIFO depth (words) for a direction.
 *
 * \param instance I2S instance ID.
 * \param direction I2S direction (TX or RX).
 * \param depth_words FIFO depth in words.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_set_fifo_depth(i2s_instance_en instance, i2s_direction_en direction, uint32_t depth_words)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(instance);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->set_fifo_depth == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->set_fifo_depth(rt, direction, depth_words);
}

/**
 * \brief Enable or disable I2S interrupts.
 *
 * \param id I2S instance ID.
 * \param enable 0 to disable, 1 to enable.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_intr_enable(i2s_instance_en id, int enable)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(id);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->intr_enable == NULL)) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    return rt->backend.ops->intr_enable(rt, enable);
}

/**
 * \brief Check if the I2S state is IRQ active.
 *
 * This function returns true if the given state requires IRQ handling.
 *
 * \param state I2S state.
 *
 * \return true if active, false otherwise.
 */
static bool i2s_irq_state_active(i2s_state_en state)
{
    return (state == I2S_STATE_RUNNING) || (state == I2S_STATE_STOPPING);
}

/**
 * \brief Global I2S IRQ handler.
 *
 * This function iterates through all I2S instances and invokes the
 * backend DMA IRQ handler for active instances.
 *
 * \return None.
 */
void i2s_irq_handler(void)
{
    uint32_t i;
    i2s_rt_ctx_t *rt;
    i2s_state_en tx_state;
    i2s_state_en rx_state;

    for (i = 0U; i < (uint32_t)I2S_INSTANCE_COUNT; i++) {
        rt = i2s_get_rt((i2s_instance_en)i);
        if ((rt == NULL) || (rt->backend.ops == NULL) ||
            (rt->backend.ops->dma_irq_handler == NULL) ||
            (rt->backend.ops->get_state == NULL)) {
            continue;
        }

        tx_state = rt->backend.ops->get_state(rt, I2S_DIR_TX);
        rx_state = rt->backend.ops->get_state(rt, I2S_DIR_RX);
        if (!i2s_irq_state_active(tx_state) && !i2s_irq_state_active(rx_state)) {
            continue;
        }

        rt->backend.ops->dma_irq_handler(rt);
    }
}

/**
 * \brief Backend IRQ dispatch.
 *
 * \param id I2S instance ID.
 */
void i2s_dma_irq_handler(i2s_instance_en id)
{
    i2s_rt_ctx_t *rt = i2s_get_rt(id);

    if ((rt == NULL) || (rt->backend.ops == NULL) || (rt->backend.ops->dma_irq_handler == NULL)) {
        return;
    }

    rt->backend.ops->dma_irq_handler(rt);
}
