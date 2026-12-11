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

#ifndef I2S_PRIV_H
#define I2S_PRIV_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "i2s.h"
#include "i2s_memintf.h"

#ifndef I2S_ENABLE_IRQ_PROFILING
#define I2S_ENABLE_IRQ_PROFILING 1
#endif

#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

typedef struct i2s_ctx i2s_ctx_t;
typedef struct i2s_rt_ctx i2s_rt_ctx_t;

typedef struct {
    const struct i2s_ops *ops;
    void *priv;
} i2s_backend_t;

/**
 * @brief I2S operations table.
 *
 * Defines the backend function pointer table for I2S driver implementations.
 */
typedef struct i2s_ops {
    i2s_status_en (*init)(struct i2s_rt_ctx *ctx);
    i2s_status_en (*deinit)(struct i2s_rt_ctx *ctx);
    void (*reset_context)(struct i2s_rt_ctx *ctx);
    bool (*shared_mem_active)(const struct i2s_rt_ctx *ctx);
    i2s_status_en (*configure)(struct i2s_rt_ctx *ctx, i2s_direction_en direction,
                               const i2s_config_t *cfg);
    i2s_status_en (*get_config)(struct i2s_rt_ctx *ctx, i2s_direction_en direction,
                                i2s_config_t *config);
    i2s_status_en (*get_capabilities)(struct i2s_rt_ctx *ctx, i2s_capabilities_t *caps);
    i2s_status_en (*trigger)(struct i2s_rt_ctx *ctx, i2s_direction_en direction,
                             i2s_trigger_cmd_en cmd);
    i2s_status_en (*register_callback)(struct i2s_rt_ctx *ctx, i2s_event_cb_t callback,
                                       void *user_data);
    i2s_status_en (*register_buffer_callback)(struct i2s_rt_ctx *ctx, i2s_buffer_cb_t callback,
                                              void *user_data);
    i2s_status_en (*write_async)(struct i2s_rt_ctx *ctx, const void *buffer, size_t size);
    i2s_status_en (*read_async)(struct i2s_rt_ctx *ctx, void *buffer, size_t size);
    i2s_state_en (*get_state)(struct i2s_rt_ctx *ctx, i2s_direction_en direction);
    i2s_status_en (*flush)(struct i2s_rt_ctx *ctx, i2s_direction_en direction);
    i2s_status_en (*get_fifo_depth)(struct i2s_rt_ctx *ctx, i2s_direction_en direction,
                                    uint32_t *depth);
    i2s_status_en (*set_fifo_depth)(struct i2s_rt_ctx *ctx, i2s_direction_en direction,
                                    uint32_t depth_words);
#if CONFIG_MODULE_DMA_ENABLED
    i2s_status_en (*set_dma_instance)(struct i2s_rt_ctx *ctx, dma_instance_en dma_instance);
#endif
    i2s_status_en (*intr_enable)(struct i2s_rt_ctx *ctx, int enable);
    void (*dma_irq_handler)(struct i2s_rt_ctx *ctx);
} i2s_ops_t;

/**
 * @brief I2S runtime context structure.
 *
 * Holds only common instance identity, static hardware details,
 * and a backend hook to opaque backend-private state.
 */
struct i2s_rt_ctx
{
    i2s_instance_en instance;            /**< Logical instance owned by this context. */
    uint32_t base;                        /**< I2S register base. */
    uint32_t gbl_base;                    /**< I2S global register base. */
    IRQn_Type irqn;                       /**< Interrupt line for this instance. */
    clk_ids_en clk_id;                    /**< Peripheral clock identifier. */
    i2s_mem_if_en mem_if_type;            /**< Selected memory interface kind. */
    uint8_t module_idx;                   /**< SoC-local module index. */
    uint32_t tx_fifo_depth;               /**< Configured TX FIFO depth in words. */
    uint32_t rx_fifo_depth;               /**< Configured RX FIFO depth in words. */
    i2s_backend_t backend;                /**< Selected backend ops and opaque state. */
};

struct i2s_ctx
{
    i2s_instance_en instance;            /**< Logical instance owned by this context. */
    i2s_rt_ctx_t *rt;                    /**< Backend runtime context pointer. */
};

bool i2s_rt_any_mem_if_active(const i2s_rt_ctx_t *exclude);

#ifdef __cplusplus
}
#endif

#endif /* I2S_PRIV_H */
