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
* \file    i2s_syna.c
*
* \brief   This file contains the Synaptics I2S backend implementation.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <string.h>
#include "i2s_syna.h"
#include "i2s_memintf.h"
#include "logger.h"
#include "syna_device.h"
#include "soc.h"
#include "clk.h"
#include "irq.h"
#if CONFIG_MODULE_I2S_DHUB_ENABLED
#include "i2s_dhub.h"
#endif

#ifndef I2S_ENABLE_IRQ_PROFILING
#define I2S_ENABLE_IRQ_PROFILING 1
#endif

#ifndef I2S_RX_PREFILL_WORD
#define I2S_RX_PREFILL_WORD 0xA5A5A5A5U
#endif

#ifndef I2S_RXPORT_MODE_WHEN_SLAVE
#define I2S_RXPORT_MODE_WHEN_SLAVE 0U
#endif

#ifndef I2S_RXPORT_MODE_WHEN_MASTER
#define I2S_RXPORT_MODE_WHEN_MASTER 1U
#endif

#define I2S_TX_REPEAT_COUNT_DEFAULT 480

/* RX sampler/aprkt bit positions are missing from the generated register field header. */
#define I2S_SAMP_CTRL_EN_I2SRX1_BIT       5U
#define I2S_SAMP_CTRL_EN_I2SRX2_BIT       6U
#define I2S_SAMP_CTRL_EN_I2SRX3_BIT       7U
#define I2S_SAMP_CTRL_PAUSE_I2SRX1_BIT   23U
#define I2S_SAMP_CTRL_PAUSE_I2SRX2_BIT   24U
#define I2S_SAMP_CTRL_PAUSE_I2SRX3_BIT   25U
#define I2S_SAMPINFO_REQ_I2SRX1_BIT       5U
#define I2S_SAMPINFO_REQ_I2SRX2_BIT       6U
#define I2S_SAMPINFO_REQ_I2SRX3_BIT       7U
#define I2S_APRKT_EN_MIC21_BIT            5U
#define I2S_APRKT_EN_MIC22_BIT            6U
#define I2S_APRKT_EN_MIC23_BIT            7U

extern uint32_t __img_buff_start;

static const i2s_mem_if_ops_t i2s_mem_ops_dhub =
{
    .init           = i2s_dhub_mem_init,
    .submit         = i2s_dhub_mem_submit,
    .wait_complete  = i2s_dhub_mem_wait_complete,
    .clear          = i2s_dhub_mem_clear,
    .get_channel    = i2s_dhub_mem_get_channel,
    .intr_status    = i2s_dhub_mem_intr_status,
};

typedef struct {
    i2s_mem_if_en type;
    const i2s_mem_if_ops_t *ops;
} i2s_mem_backend_desc_t;

static const i2s_mem_backend_desc_t i2s_mem_backends[] = {
    { I2S_MEM_IF_DHUB, &i2s_mem_ops_dhub },
};

/**
* \brief Get the private Synaptics backend context from a generic I²S context.
*
* Validates the input context and returns the backend private structure
* used by the Synaptics implementation.
*
* \param ctx  Pointer to I²S context structure.
*
* \return Pointer to private context on success, or NULL if ctx is invalid.
*/
static i2s_syna_priv_t *i2s_syna_priv(i2s_rt_ctx_t *ctx)
{
    if ((ctx == NULL) || (ctx->backend.priv == NULL)) {
        return NULL;
    }

    return (i2s_syna_priv_t *)ctx->backend.priv;
}

/**
* \brief Reset Synaptics I²S context to default configuration values.
*
* Initializes runtime configuration and channel bookkeeping to
* default safe values.
*
* \param ctx  Pointer to I²S context structure.
*/
void i2s_syna_reset_context(i2s_rt_ctx_t *ctx)
{
    i2s_syna_priv_t *priv = i2s_syna_priv(ctx);

    if (priv == NULL) {
        return;
    }

    priv->tx_cfg.word_size = I2S_WORD_SIZE_16BIT;
    priv->rx_cfg.word_size = I2S_WORD_SIZE_16BIT;
    priv->tx_cfg.clock_mode = I2S_MODE_MASTER;
    priv->rx_cfg.clock_mode = I2S_MODE_MASTER;
    priv->tx_cfg.num_of_channels = 2U;
    priv->rx_cfg.num_of_channels = 2U;
    priv->tx_cfg.enable_dma = true;
    priv->rx_cfg.enable_dma = true;
    priv->tx_rt.repeat_remaining = I2S_TX_REPEAT_COUNT_DEFAULT;
    priv->dhub_backend.rt.tx_channel = -1;
    priv->dhub_backend.rt.rx_channel = -1;
}

/**
* \brief Check whether shared backend memory is active for an I²S context.
*
* Returns true when the memory interface has been initialized.
*
* \param ctx  Pointer to I²S context structure.
*
* \return true if the backend memory interface is active, false otherwise.
*/
bool i2s_syna_shared_mem_active(const i2s_rt_ctx_t *ctx)
{
    const i2s_syna_priv_t *priv = NULL;

    if ((ctx == NULL) || (ctx->backend.priv == NULL)) {
        return false;
    }

    priv = (const i2s_syna_priv_t *)ctx->backend.priv;
    return priv->mem_if_initialized;
}

/**
* \brief Get the backend storage pointer for the active memory interface.
*
 * Returns the DHUB backend instance associated with this context.
*
* \param ctx  Pointer to I²S context structure.
*
* \return Backend storage pointer, or NULL if ctx or mem_if_type is invalid.
*/
static void *i2s_get_mem_backend(i2s_rt_ctx_t *ctx)
{
    if (ctx == NULL) {
        return NULL;
    }

    if (ctx->mem_if_type == I2S_MEM_IF_DHUB) {
        return &i2s_syna_priv(ctx)->dhub_backend;
    }

    return NULL;
}

/**
* \brief Get runtime channel bookkeeping for the active memory interface.
*
* Returns a pointer to the TX/RX channel runtime structure for
 * the configured DHUB interface.
*
* \param ctx  Pointer to I²S context structure.
*
* \return Pointer to runtime channel structure, or NULL on error.
*/
static i2s_mem_channel_rt_t *i2s_get_mem_channel_rt(i2s_rt_ctx_t *ctx)
{
    if (ctx == NULL) {
        return NULL;
    }

    if (ctx->mem_if_type == I2S_MEM_IF_DHUB) {
        return &i2s_syna_priv(ctx)->dhub_backend.rt;
    }

    return NULL;
}

/**
* \brief Get the currently assigned memory interface channel.
*
* \param ctx    Pointer to I²S context structure.
* \param is_tx  true to return TX channel, false for RX channel.
*
* \return Channel id on success, or -1 if unavailable.
*/
static int i2s_get_mem_channel(i2s_rt_ctx_t *ctx, bool is_tx)
{
    i2s_mem_channel_rt_t *rt = i2s_get_mem_channel_rt(ctx);

    if (rt == NULL) {
        return -1;
    }

    return is_tx ? rt->tx_channel : rt->rx_channel;
}

/**
* \brief Set the memory interface channel id for TX or RX.
*
* Updates the runtime channel bookkeeping for the active memory interface.
*
* \param ctx     Pointer to I²S context structure.
* \param is_tx   true to set TX channel, false to set RX channel.
* \param channel Channel id to assign.
*/
static void i2s_set_mem_channel(i2s_rt_ctx_t *ctx, bool is_tx, int channel)
{
    i2s_mem_channel_rt_t *rt = i2s_get_mem_channel_rt(ctx);

    if (rt == NULL) {
        return;
    }

    if (is_tx) {
        rt->tx_channel = channel;
    } else {
        rt->rx_channel = channel;
    }
}

/**
* \brief Map I²S instance to DHUB channel id.
*
* Returns the DHUB channel id corresponding to the specified instance
* and direction.
*
* \param instance  I²S instance identifier.
* \param is_tx     true for TX channel, false for RX channel.
*
* \return DHUB channel id, or -1 if the instance is invalid.
*/
static int i2s_syna_get_dhub_channel(i2s_instance_en instance, bool is_tx)
{
    return i2s_soc_get_dhub_channel(instance, is_tx);
}

/**
* \brief Configure DHUB backend parameters for an I²S context.
*
* Sets DHUB handle and channel ids.
*
* \param ctx  Pointer to I²S context structure.
* \param id   I²S instance identifier.
*/
static void i2s_configure_dhub_backend(i2s_rt_ctx_t *ctx, i2s_instance_en id)
{
    if (ctx == NULL) {
        return;
    }

    i2s_syna_priv(ctx)->dhub_backend.handle = i2s_dhub_backend_get_handle();
    i2s_syna_priv(ctx)->dhub_backend.rt.tx_channel = i2s_syna_get_dhub_channel(id, true);
    i2s_syna_priv(ctx)->dhub_backend.rt.rx_channel = i2s_syna_get_dhub_channel(id, false);
}

/**
* \brief Configure memory backend based on selected interface type.
*
* Dispatches to the appropriate backend configuration for DMA or DHUB.
*
* \param ctx  Pointer to I²S context structure.
* \param id   I²S instance identifier.
*/
static void i2s_configure_mem_backend(i2s_rt_ctx_t *ctx, i2s_instance_en id)
{
    if (ctx == NULL) {
        return;
    }

    if (ctx->mem_if_type == I2S_MEM_IF_DHUB) {
        i2s_configure_dhub_backend(ctx, id);
    }
}

/**
* \brief Find memory backend descriptor by interface type.
*
* \param type  Memory interface type (DMA/DHUB).
*
* \return Pointer to backend descriptor, or NULL if not found.
*/
static const i2s_mem_backend_desc_t *i2s_find_mem_backend(i2s_mem_if_en type)
{
    size_t i;

    for (i = 0U; i < (sizeof(i2s_mem_backends) / sizeof(i2s_mem_backends[0])); i++) {
        if (i2s_mem_backends[i].type == type) {
            return &i2s_mem_backends[i];
        }
    }

    return NULL;
}

/**
* \brief Convert MCU address to SoC-visible DMA address.
*
* Translates a given MCU-side memory address into the corresponding SoC-visible
* address for DMA transactions. Depending on the address region, the appropriate
* translation macro is applied:
* - DDR region addresses are translated using DDR_REGION_MCU2SOC().
* - DTCM region addresses are translated using DTCM_REGION_MCU2SOC().
*
* This function is typically used when configuring DMA descriptors for I²S
* transfers to ensure the correct address mapping between MCU and SoC domains.
*
* \param mcu_addr  MCU-side memory address to be translated.
*
* \return Translated 32-bit SoC-visible address for DMA access.
*/
static inline uint32_t i2s_dma_mcu_to_soc(uintptr_t mcu_addr)
{
    if (mcu_addr >= (uintptr_t)HW_DEVICE_BASE(SOC0)) {
        return (uint32_t)DDR_REGION_MCU2SOC(mcu_addr);
    }

    return (uint32_t)DTCM_REGION_MCU2SOC(mcu_addr);
}

/**
* \brief Retrieve the base address of the TX buffer pool for an I²S instance.
*
* Computes and returns the base address of the transmit (TX) buffer pool
* allocated for the specified I²S instance. Each instance is assigned a
* dedicated memory region within a contiguous buffer area starting at
* __img_buff_start.
*
* The offset is calculated based on:
* - Maximum number of TX blocks per instance (I2S_TX_POOL_MAX_BLOCKS)
* - Size of each block (I2S_TX_POOL_BLOCK_BYTES)
*
* If the provided instance index is invalid or out of range, this function
* returns NULL.
*
* \param id  I²S instance identifier (e.g., I2S1_TX, I2S1_RX)
*
* \return Pointer to the base of the TX buffer pool for the given instance,
*         or NULL if the instance is invalid.
*/
static uint8_t *i2s_get_tx_pool_base(i2s_instance_en id)
{
    uint32_t pool_bytes = 0U;
    uintptr_t base = 0U;

    if ((uint32_t)id >= (uint32_t)I2S_INSTANCE_COUNT) {
        return NULL;
    }

    pool_bytes = I2S_TX_POOL_MAX_BLOCKS * I2S_TX_POOL_BLOCK_BYTES;
    base = (uintptr_t)&__img_buff_start + ((uintptr_t)id * pool_bytes);
    return (uint8_t *)base;
}

/**
* \brief Validate if an I²S instance matches the specified transfer direction.
*
* Checks whether the given I²S instance is valid for the requested transfer
* direction:
* - TX direction requires a TX instance.
* - RX direction requires a RX instance.
*
* This function is typically used to validate configuration before starting
* a transfer.
*
* \param instance   I²S instance identifier.
* \param direction  Transfer direction (I2S_DIR_TX or I2S_DIR_RX).
*
* \return true if the instance matches the specified direction,
*         false otherwise or if the direction is invalid.
*/
static bool i2s_instance_matches_direction(i2s_instance_en instance, i2s_direction_en direction)
{
    if (direction == I2S_DIR_TX) {
        return i2s_soc_is_tx_instance(instance);
    }
    if (direction == I2S_DIR_RX) {
        return i2s_soc_is_rx_instance(instance);
    }

    return false;
}

/**
* \brief Update a specific bit in a register value.
*
* Sets or clears a single bit at the specified position within a 32-bit
* register value, based on the provided enable flag.
*
* This utility function is commonly used for register manipulation
* without affecting other bits.
*
* \param reg      Current register value.
* \param bit_pos  Bit position to update (0–31).
* \param enable   true to set the bit, false to clear the bit.
*
* \return Updated register value with the specified bit modified.
*/
static uint32_t i2s_update_raw_bit(uint32_t reg, uint32_t bit_pos, bool enable)
{
    uint32_t mask = (uint32_t)(1UL << bit_pos);

    if (enable) {
        return reg | mask;
    }

    return reg & ~mask;
}

/**
 * \brief Enable/disable NVIC interrupt for I2S instance.
 * \param ctx Pointer to I2S context structure.
 * \param enable 1 to enable, 0 to disable interrupt.
 * \return uint32_t Always returns 0.
 */
__STATIC_INLINE uint32_t i2s_enable_irq(i2s_rt_ctx_t *ctx, int enable)
{
    NVIC_ClearPendingIRQ(ctx->irqn);
    if (enable)
        NVIC_EnableIRQ(ctx->irqn);
    else
        NVIC_DisableIRQ(ctx->irqn);
    return 0;
}

/**
* \brief Flush the TX FIFO for a given I²S module.
*
* Triggers a flush operation on the transmit FIFO by setting and then clearing
* the FLUSH bit in the audio channel control register. This ensures any stale
* or residual data in the FIFO is cleared before starting a new transfer.
*
* \param ctx         Pointer to I²S context structure.
* \param module_idx  Hardware module index corresponding to the I²S instance.
*
* \note This operation is typically used during initialization or restart of TX path.
*/
static void i2s_tx_fifo_flush(i2s_rt_ctx_t *ctx, int module_idx)
{
    uint32_t aud_ctrl = 0U;

    aud_ctrl = TSD0_SEC_CTRL(ctx->base, module_idx);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FLUSH, 1u);
    TSD0_SEC_CTRL(ctx->base, module_idx) = aud_ctrl;

    aud_ctrl = TSD0_SEC_CTRL(ctx->base, module_idx);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FLUSH, 0u);
    TSD0_SEC_CTRL(ctx->base, module_idx) = aud_ctrl;
}

/**
* \brief Enable or disable APRKT for TX path.
*
* Configures the APRKT (Audio Packet) enable bit for the specified TX
* I²S instance. This controls packetized audio transmission behavior.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S instance identifier (I2S1_TX/I2S2_TX/I2S3_TX).
* \param enable     true to enable APRKT, false to disable.
*
* \note No action is taken for invalid module IDs.
*/
static void i2s_tx_set_aprkt_en(i2s_rt_ctx_t *ctx, i2s_instance_en module_id, bool enable)
{
    uint32_t aprkt_en = 0U;

    aprkt_en = APRKT_EN(ctx->base);
    switch (module_id) {
        case I2S1_TX:
            aprkt_en = I2S_REG_FIELD_UPDATE(aprkt_en, AIO_APRKT_EN, SEC1, enable ? 1U : 0U);
            break;
        case I2S2_TX:
            aprkt_en = I2S_REG_FIELD_UPDATE(aprkt_en, AIO_APRKT_EN, SEC2, enable ? 1U : 0U);
            break;
        case I2S3_TX:
            aprkt_en = I2S_REG_FIELD_UPDATE(aprkt_en, AIO_APRKT_EN, SEC3, enable ? 1U : 0U);
            break;
        default:
            return;
    }
    APRKT_EN(ctx->base) = aprkt_en;
}

/**
* \brief Prime the TX audio path.
*
* Prepares the TX FIFO and audio path by configuring control bits such as
* FIFO enable, mute, debug, and channel reset. This sequence ensures that
* the FIFO is properly initialized without altering format-related registers.
*
* \param ctx  Pointer to I²S context structure.
*
* \note This sequence is important during bring-up or restart to avoid
*       leaving FIFO reset asserted.
*/
static void i2s_tx_prime_audio_path(i2s_rt_ctx_t *ctx)
{
    uint32_t aud_reg = 0U;

    if (ctx == NULL) {
        return;
    }

    /*
     * Re-arm the TX FIFO path without disturbing the format registers.
     * This mirrors the older bring-up sequence more closely than the IRQ
     * wrapper path and avoids leaving FIFO reset asserted across starts.
     */
    aud_reg = TSD0_SEC_CTRL(ctx->base, ctx->module_idx);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, ENABLE, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_TXEN, 1u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, MUTE, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, DEBUGEN, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
    TSD0_SEC_CTRL(ctx->base, ctx->module_idx) = aud_reg;

    aud_reg = TSD0_SEC_CTRL(ctx->base, ctx->module_idx);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_CHRST, 0u);
    TSD0_SEC_CTRL(ctx->base, ctx->module_idx) = aud_reg;
}

/**
* \brief Convert RX clock mode to hardware configuration value.
*
* Determines the appropriate hardware configuration value for RX port mode
* based on the current clock mode (master/slave) in the I²S context.
*
* \param clock_mode  I²S clock mode.
*
* \return Hardware-specific RX port mode value.
*/
static uint32_t i2s_rx_mode_to_hw(i2s_clock_mode_en clock_mode)
{
    if (clock_mode == I2S_MODE_SLAVE) {
        return I2S_RXPORT_MODE_WHEN_SLAVE;
    }

    return I2S_RXPORT_MODE_WHEN_MASTER;
}

/**
* \brief Enable or disable APRKT for RX path.
*
* Configures the APRKT enable bit for the specified RX I²S instance.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S instance identifier (I2S1_RX/I2S2_RX/I2S3_RX).
* \param enable     true to enable APRKT, false to disable.
*
* \note No action is taken if ctx is NULL or module_id is invalid.
*/
static void i2s_rx_set_aprkt_en(i2s_rt_ctx_t *ctx, i2s_instance_en module_id, bool enable)
{
    uint32_t aprkt_en = 0U;
    uint32_t bit_pos;

    if (ctx == NULL) {
        return;
    }

    switch (module_id) {
        case I2S1_RX:
            bit_pos = I2S_APRKT_EN_MIC21_BIT;
            break;
        case I2S2_RX:
            bit_pos = I2S_APRKT_EN_MIC22_BIT;
            break;
        case I2S3_RX:
            bit_pos = I2S_APRKT_EN_MIC23_BIT;
            break;
        default:
            return;
    }

    aprkt_en = APRKT_EN(ctx->base);
    APRKT_EN(ctx->base) = i2s_update_raw_bit(aprkt_en, bit_pos, enable);
}

/**
* \brief Configure RX sampling control.
*
* Enables or disables sampling for the specified RX instance and ensures
* the pause state is cleared. This controls whether the RX engine actively
* captures incoming samples.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S instance identifier.
* \param enable     true to enable sampling, false to disable.
*
* \note Pause bit is always cleared when this function is invoked.
*/
static void i2s_rx_set_samp_ctrl(i2s_rt_ctx_t *ctx, i2s_instance_en module_id, bool enable)
{
    uint32_t samp_ctrl = 0U;
    uint32_t en_bit;
    uint32_t pause_bit;

    if (ctx == NULL) {
        return;
    }

    switch (module_id) {
        case I2S1_RX:
            en_bit = I2S_SAMP_CTRL_EN_I2SRX1_BIT;
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX1_BIT;
            break;
        case I2S2_RX:
            en_bit = I2S_SAMP_CTRL_EN_I2SRX2_BIT;
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX2_BIT;
            break;
        case I2S3_RX:
            en_bit = I2S_SAMP_CTRL_EN_I2SRX3_BIT;
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX3_BIT;
            break;
        default:
            return;
    }

    samp_ctrl = SAMP_CTRL(ctx->base);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, en_bit, enable);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, pause_bit, false);
    SAMP_CTRL(ctx->base) = samp_ctrl;
}

/**
* \brief Set or clear RX pause state.
*
* Controls the pause state of the RX sampling engine for the specified
* I²S instance.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S instance identifier.
* \param pause      true to pause sampling, false to resume.
*
* \note No action is taken if ctx is NULL or module_id is invalid.
*/
static void i2s_rx_set_pause(i2s_rt_ctx_t *ctx, i2s_instance_en module_id, bool pause)
{
    uint32_t samp_ctrl = 0U;
    uint32_t pause_bit;

    if (ctx == NULL) {
        return;
    }

    switch (module_id) {
        case I2S1_RX:
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX1_BIT;
            break;
        case I2S2_RX:
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX2_BIT;
            break;
        case I2S3_RX:
            pause_bit = I2S_SAMP_CTRL_PAUSE_I2SRX3_BIT;
            break;
        default:
            return;
    }

    samp_ctrl = SAMP_CTRL(ctx->base);
    SAMP_CTRL(ctx->base) = i2s_update_raw_bit(samp_ctrl, pause_bit, pause);
}

/**
* \brief Enable or disable RX sample request generation.
*
* Controls the sample request generation mechanism for the specified RX
* I²S instance. This is typically used to trigger data fetch or processing
* in the RX data path.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S instance identifier.
* \param enable     true to enable sample requests, false to disable.
*
* \note No action is taken if ctx is NULL or module_id is invalid.
*/
static void i2s_rx_set_samp_req(i2s_rt_ctx_t *ctx, i2s_instance_en module_id, bool enable)
{
    uint32_t req = 0U;
    uint32_t bit_pos;

    if (ctx == NULL) {
        return;
    }

    switch (module_id) {
        case I2S1_RX:
            bit_pos = I2S_SAMPINFO_REQ_I2SRX1_BIT;
            break;
        case I2S2_RX:
            bit_pos = I2S_SAMPINFO_REQ_I2SRX2_BIT;
            break;
        case I2S3_RX:
            bit_pos = I2S_SAMPINFO_REQ_I2SRX3_BIT;
            break;
        default:
            return;
    }

    req = SAMPINFO_REQ(ctx->base);
    SAMPINFO_REQ(ctx->base) = i2s_update_raw_bit(req, bit_pos, enable);
}

/**
* \brief Forcefully stop the RX path for an I²S instance.
*
* Performs a hard stop of the RX data path by disabling APRKT, sample request,
* sampling control, RX port, and audio channel. Also resets FIFO and clears
* internal context state.
*
* \param ctx        Pointer to I²S context structure.
* \param module_id  I²S RX instance identifier (I2S1_RX/I2S2_RX/I2S3_RX).
*
* \note This function performs a non-graceful stop and clears runtime state.
*/
static void i2s_rx_stop_hard(i2s_rt_ctx_t *ctx, i2s_instance_en module_id)
{
    uint32_t rx_port = 0U;
    uint32_t aud_ctrl = 0U;

    if ((ctx == NULL) || !i2s_soc_is_rx_instance(module_id)) {
        return;
    }

    i2s_syna_priv(ctx)->rx_state = I2S_STATE_STOPPING;

    i2s_rx_set_aprkt_en(ctx, module_id, false);
    i2s_rx_set_samp_req(ctx, module_id, false);
    i2s_rx_set_samp_ctrl(ctx, module_id, false);

    rx_port = RXPORT(ctx->base, ctx->module_idx);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ENABLE, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ON, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ABSO, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_RELA, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ASAP, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ILB, 0u);
    RXPORT(ctx->base, ctx->module_idx) = rx_port;

    aud_ctrl = RSD0_CTRL(ctx->base, ctx->module_idx);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, ENABLE, 0u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_TXEN, 0u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, MUTE, 1u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
    RSD0_CTRL(ctx->base, ctx->module_idx) = aud_ctrl;

    i2s_syna_priv(ctx)->rx_rt.period_addr = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_chunk_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_offset_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.dma_buf = NULL;
    i2s_syna_priv(ctx)->rx_rt.paused = false;
}

/**
* \brief Read TX underflow counter.
*
* Retrieves the underflow count for the specified TX module, which indicates
* how many times the TX FIFO has underflowed.
*
* \param ctx         Pointer to I²S context structure.
* \param module_idx  Hardware module index.
*
* \return Underflow count value.
*/
static uint32_t i2s_tx_read_ufcnt(i2s_rt_ctx_t *ctx, int module_idx)
{
    uint32_t ufcnt = 0U;

    ufcnt = UFCNT(ctx->base, module_idx);
    return (uint32_t)I2S_REG_FIELD_GET(ufcnt, AIO_SEC_UFCNT, VAL);
}

/**
* \brief Get SECPORT enable state.
*
* Reads the enable bit from the SECPORT register for the specified module.
*
* \param ctx         Pointer to I²S context structure.
* \param module_idx  Hardware module index.
*
* \return 1 if enabled, 0 if disabled.
*/
static uint32_t i2s_secport_get_enable(i2s_rt_ctx_t *ctx, int module_idx)
{
    uint32_t secport = 0U;

    secport = SECPORT(ctx->base, module_idx);
    return (uint32_t)I2S_REG_FIELD_GET(secport, AIO_SEC_SECPORT, ENABLE);
}

/**
* \brief Build SECPORT runtime configuration value.
*
* Constructs a new SECPORT register value by preserving selected bits from the
* current value and updating enable and APRKT_ASAP control bits.
*
* \param current     Current SECPORT register value.
* \param enable      Enable flag for TX port.
* \param aprkt_asap  Enable ASAP packet mode.
*
* \return Updated SECPORT register value.
*
* \note Only specific runtime bits are modified; other bits are masked out.
*/
static uint32_t i2s_secport_build_runtime(uint32_t current, bool enable, bool aprkt_asap)
{
    uint32_t secport = current & (((uint32_t)0x3u << 6) | ((uint32_t)0x1u << 16));

    if (enable) {
        secport |= (uint32_t)0x1u;
    }

    if (aprkt_asap) {
        secport |= ((uint32_t)0x1u << 5);
    }

    return secport;
}

/**
* \brief Set SECPORT enable state.
*
* Enables or disables the TX port output (BCLK/LRCK/SD) for the specified module.
*
* \param ctx         Pointer to I²S context structure.
* \param module_idx  Hardware module index.
* \param enable      Non-zero to enable, zero to disable.
*/
static void i2s_secport_set_enable(i2s_rt_ctx_t *ctx, int module_idx, uint32_t enable)
{
    uint32_t secport = 0U;

    secport = SECPORT(ctx->base, module_idx);
    secport = I2S_REG_FIELD_UPDATE(secport, AIO_SEC_SECPORT, ENABLE, (enable != 0U) ? 1U : 0U);
    SECPORT(ctx->base, module_idx) = secport;
}

/**
* \brief Forcefully stop the TX path for an I²S instance.
*
* Performs a hard stop of the TX data path by disabling APRKT, sampler,
* SECPORT output, audio channel, and clock. Also resets FIFO and clears
* runtime context state.
*
* \param ctx         Pointer to I²S context structure.
* \param module_id   I²S TX instance identifier (I2S1_TX/I2S2_TX/I2S3_TX).
* \param final_state State to assign after the hard stop completes.
*
* \note This function drops the module clock and resets internal state.
*/
static void i2s_tx_stop_hard(i2s_rt_ctx_t *ctx, i2s_instance_en module_id,
                             i2s_state_en final_state)
{
    uint32_t samp_ctrl = 0U;
    uint32_t sec_port = 0U;
    uint32_t aud_ctrl = 0U;
    uint32_t sec_clk = 0U;
    uint32_t module_idx_u32 = i2s_soc_get_module_idx(module_id);

    if ((ctx == NULL) || !i2s_soc_is_tx_instance(module_id) || (module_idx_u32 >= 3U)) {
        return;
    }

    i2s_syna_priv(ctx)->tx_state = I2S_STATE_STOPPING;

    int module_idx = (int)module_idx_u32;

    /* Stop APRKT trigger for this TX path. */
    i2s_tx_set_aprkt_en(ctx, module_id, false);

    /* Disable sampler path for this TX engine. */
    samp_ctrl = SAMP_CTRL(ctx->base);
    switch (module_idx_u32) {
        case 0U:
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX1, 0u);
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX1, 0u);
            break;
        case 1U:
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX2, 0u);
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX2, 0u);
            break;
        case 2U:
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX3, 0u);
            samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX3, 0u);
            break;
        default:
            return;
    }
    SAMP_CTRL(ctx->base) = samp_ctrl;

    /* Disable TX port output (BCLK/LRCK/SD path). */
    sec_port = SECPORT(ctx->base, module_idx);
    sec_port = i2s_secport_build_runtime(sec_port, false, false);
    SECPORT(ctx->base, module_idx) = sec_port;

    /* Disable audio channel and mute it. */
    aud_ctrl = TSD0_SEC_CTRL(ctx->base, module_idx);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, ENABLE, 0u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_TXEN, 0u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, MUTE, 1u);
    aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
    TSD0_SEC_CTRL(ctx->base, module_idx) = aud_ctrl;

    /* Drop module clock root. */
    sec_clk = MCLKSEC_ACLK_CTRL(ctx->base, module_idx);
    sec_clk = I2S_REG_FIELD_UPDATE(sec_clk, AIO_MCLKSEC_ACLK_CTRL, CLK_ENABLE, 0u);
    sec_clk = I2S_REG_FIELD_UPDATE(sec_clk, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 0u);
    MCLKSEC_ACLK_CTRL(ctx->base, module_idx) = sec_clk;

    i2s_syna_priv(ctx)->tx_rt.period_addr = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.repeat_remaining = 0;
    i2s_syna_priv(ctx)->tx_rt.pool_next_idx = 0U;
    i2s_syna_priv(ctx)->tx_rt.dma_buf = NULL;
    i2s_syna_priv(ctx)->tx_rt.paused = false;
    i2s_syna_priv(ctx)->tx_state = final_state;
}

/**
* \brief Get number of bytes per audio sample.
*
* Converts the I²S word size into the corresponding number of bytes used
* per sample in memory.
*
* \param word_size     I²S word size enumeration.
* \param padded_32bit  true to return 32-bit padded size for memory interface,
*                      false to return the raw byte width.
*
* \return Number of bytes per sample.
*
* \note All samples are transferred in 32-bit containers for DMA/DHUB.
*/
static uint32_t i2s_get_bytes_per_sample(i2s_word_size_en word_size, bool padded_32bit)
{
    if (padded_32bit) {
        switch (word_size)
        {
            case I2S_WORD_SIZE_8BIT:
            case I2S_WORD_SIZE_16BIT:
            case I2S_WORD_SIZE_24BIT:
            case I2S_WORD_SIZE_32BIT:
                return 4;
            default:
                return 0;
        }
    }

    switch (word_size)
    {
        case I2S_WORD_SIZE_8BIT:  return 1;
        case I2S_WORD_SIZE_16BIT: return 2;
        case I2S_WORD_SIZE_24BIT: return 3;
        case I2S_WORD_SIZE_32BIT: return 4;
        default: return 0;
    }
}

/**
* \brief Get the on-wire bits per sample for clock derivation.
*
* \param word_size  I²S word size enumeration.
*
* \return Number of bits per sample on the serial bus.
*/
static uint32_t i2s_get_word_bits(i2s_word_size_en word_size)
{
    switch (word_size)
    {
        case I2S_WORD_SIZE_8BIT:  return 8U;
        case I2S_WORD_SIZE_16BIT: return 16U;
        /* Use 32-bit slotting for 24-bit samples to keep BCLK/MCLK divisors valid. */
        case I2S_WORD_SIZE_24BIT: return 32U;
        case I2S_WORD_SIZE_32BIT: return 32U;
        default: return 0U;
    }
}

/**
* \brief Fill a buffer with a 32-bit pattern.
*
* If the size is word-aligned, the pattern is written per 32-bit word.
* Otherwise, a byte fill using the low byte of the pattern is performed.
*
* \param buffer      Destination buffer.
* \param size_bytes  Buffer size in bytes.
* \param pattern     32-bit pattern to fill.
*/
static void i2s_fill_pattern32(void *buffer, size_t size_bytes, uint32_t pattern)
{
    uint32_t *dst = NULL;
    uint32_t count = 0U;
    uint32_t i = 0U;

    if ((buffer == NULL) || (size_bytes == 0U)) {
        return;
    }

    if ((size_bytes % sizeof(uint32_t)) == 0U) {
        dst = (uint32_t *)buffer;
        count = (uint32_t)(size_bytes / sizeof(uint32_t));
        for (i = 0U; i < count; i++) {
            dst[i] = pattern;
        }
    } else {
        memset(buffer, (int)(pattern & 0xFFU), size_bytes);
    }
}

/**
* \brief Clean D-cache for TX buffer before DMA/DHUB submission.
*
* \param buffer      Pointer to TX buffer.
* \param size_bytes  Buffer size in bytes.
*/
static void i2s_cache_clean_tx(const void *buffer, size_t size_bytes)
{
    if ((buffer == NULL) || (size_bytes == 0U)) {
        return;
    }
    cache_clean_addr((void *)buffer, (uint32_t)size_bytes);
}

/**
* \brief Prepare RX buffer for DMA/DHUB by cleaning D-cache.
*
* \param buffer      Pointer to RX buffer.
* \param size_bytes  Buffer size in bytes.
*/
static void i2s_cache_prep_rx(void *buffer, size_t size_bytes)
{
    if ((buffer == NULL) || (size_bytes == 0U)) {
        return;
    }
    cache_clean_addr(buffer, (uint32_t)size_bytes);
}

/**
* \brief Complete RX transfer by invalidating D-cache.
*
* \param buffer      Pointer to RX buffer.
* \param size_bytes  Buffer size in bytes.
*/
static void i2s_cache_complete_rx(void *buffer, size_t size_bytes)
{
    if ((buffer == NULL) || (size_bytes == 0U)) {
        return;
    }
    cache_invalidate_addr(CACHE_TYPE_DATA, buffer, (uint32_t)size_bytes);
}

/**
* \brief Update IRQ enable based on TX/RX running state.
*
* Enables IRQ when either TX or RX is running and not paused.
* Disables otherwise.
*
* \param ctx  Pointer to I²S context structure.
*/
static void i2s_update_irq(i2s_rt_ctx_t *ctx)
{
    bool enable = false;
    if (ctx == NULL) {
        return;
    }
    enable = ((i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) && !i2s_syna_priv(ctx)->tx_rt.paused) ||
             ((i2s_syna_priv(ctx)->rx_state == I2S_STATE_RUNNING) && !i2s_syna_priv(ctx)->rx_rt.paused);
    i2s_enable_irq(ctx, enable ? 1 : 0);
}

/**
* \brief Convert word size to DFM (Data Format Mode) value.
*
* Maps the I²S word size to the hardware-specific DFM encoding used in
* register configuration.
*
* \param word_size  I²S word size enumeration.
*
* \return DFM value on success, -1 for invalid input.
*/
static int i2s_word_size_to_dfm(i2s_word_size_en word_size)
{
    switch (word_size)
    {
        case I2S_WORD_SIZE_8BIT:  return 0x5;
        case I2S_WORD_SIZE_16BIT: return 0x0;
        case I2S_WORD_SIZE_24BIT: return 0x3;
        case I2S_WORD_SIZE_32BIT: return 0x4;
        default: return -1;
    }
}

/**
* \brief Convert word size to TCF (Timing Control Format) value.
*
* Maps the I²S word size to the corresponding TCF encoding, which defines
* the number of bit clocks per audio frame.
*
* \param word_size  I²S word size enumeration.
*
* \return TCF value on success, -1 for invalid input.
*/
static int i2s_word_size_to_tcf(i2s_word_size_en word_size)
{
    switch (word_size) {
        case I2S_WORD_SIZE_8BIT:  return 0x3; /* I2S_TCF_8CFM  -> half-cycle 4 BCLK */
        case I2S_WORD_SIZE_16BIT: return 0x0; /* I2S_TCF_16CFM -> half-cycle 8 BCLK */
        /* Use 32-bit slots for 24-bit samples so LRCK/BCLK match the 32-bit
         * slotting used in clock derivation. */
        case I2S_WORD_SIZE_24BIT: return 0x2; /* I2S_TCF_32CFM -> half-cycle 16 BCLK */
        case I2S_WORD_SIZE_32BIT: return 0x2; /* I2S_TCF_32CFM -> half-cycle 16 BCLK */
        default:
            return -1;
    }
}

/**
* \brief Convert TDM channel count to hardware encoding.
*
* Maps the number of TDM channels to the corresponding hardware register value.
*
* \param channels  Number of TDM channels.
*
* \return Encoded hardware value, or -1 if unsupported.
*/
static int i2s_tdm_channels_to_hw(uint8_t channels)
{
    switch (channels) {
        case 2:  return 0x0;
        case 4:  return 0x1;
        case 6:  return 0x2;
        case 8:  return 0x3;
        case 16: return 0x5;
        default:
            return -1;
    }
}

/**
* \brief Initialize APLL clocks for I²S operation.
*
* Configures APLL0 and APLL1 clock control registers to generate the required
* audio clocks for I²S modules, and applies initial wrap clock routing.
*
* \param ctx  Pointer to I²S context structure.
*
* \note This function uses fixed register values and is typically part of
*       early bring-up or platform initialization.
*/
static i2s_status_en i2s_apll_clk_init(i2s_rt_ctx_t *ctx)
{
    volatile uint32_t *apll_clk1_reg = NULL;
    volatile uint32_t *apll_ctrl0_reg = NULL;
    uint32_t apll_wrap = 0U;
    uint32_t apll_wrap_ctrl0 = 0U;
    int pll_id = 0;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    APLL0_WRAP_APLL_CLK1_CTRL(ctx->gbl_base) = I2S_APLL0_CLK1_CTRL_INIT;
    APLL0_WRAP_CTRL0(ctx->gbl_base) = I2S_APLL0_CTRL0_INIT;
    APLL0_WRAP_APLL_ctrlA(ctx->gbl_base) = I2S_APLL0_CTRL_A_INIT;
    APLL0_WRAP_APLL_ctrlB(ctx->gbl_base) = I2S_APLL0_CTRL_B_INIT;
    APLL0_WRAP_APLL_ctrlC(ctx->gbl_base) = I2S_APLL0_CTRL_C_INIT;
    APLL0_WRAP_APLL_ctrlD(ctx->gbl_base) = I2S_APLL0_CTRL_D_INIT;
    APLL0_WRAP_APLL_ctrlE(ctx->gbl_base) = I2S_APLL0_CTRL_E_INIT;
    APLL0_WRAP_APLL_ctrlF(ctx->gbl_base) = I2S_APLL0_CTRL_F_INIT;
    APLL0_WRAP_APLL_ctrlG(ctx->gbl_base) = I2S_APLL0_CTRL_G_INIT;

    APLL1_WRAP_APLL_CLK1_CTRL(ctx->gbl_base) = I2S_APLL1_CLK1_CTRL_INIT;
    APLL1_WRAP_CTRL0(ctx->gbl_base) = I2S_APLL1_CTRL0_INIT;
    APLL1_WRAP_APLL_ctrlA(ctx->gbl_base) = I2S_APLL1_CTRL_A_INIT;
    APLL1_WRAP_APLL_ctrlB(ctx->gbl_base) = I2S_APLL1_CTRL_B_INIT;
    APLL1_WRAP_APLL_ctrlC(ctx->gbl_base) = I2S_APLL1_CTRL_C_INIT;
    APLL1_WRAP_APLL_ctrlD(ctx->gbl_base) = I2S_APLL1_CTRL_D_INIT;
    APLL1_WRAP_APLL_ctrlE(ctx->gbl_base) = I2S_APLL1_CTRL_E_INIT;
    APLL1_WRAP_APLL_ctrlF(ctx->gbl_base) = I2S_APLL1_CTRL_F_INIT;
    APLL1_WRAP_APLL_ctrlG(ctx->gbl_base) = I2S_APLL1_CTRL_G_INIT;

    pll_id = (int)i2s_syna_priv(ctx)->pll_id;
    switch (pll_id) {
        case 0:
            apll_clk1_reg = &APLL0_WRAP_APLL_CLK1_CTRL(ctx->gbl_base);
            apll_ctrl0_reg = &APLL0_WRAP_CTRL0(ctx->gbl_base);
            break;
        case 1:
            apll_clk1_reg = &APLL1_WRAP_APLL_CLK1_CTRL(ctx->gbl_base);
            apll_ctrl0_reg = &APLL1_WRAP_CTRL0(ctx->gbl_base);
            break;
        default:
            return I2S_ERROR_INVALID_PARAM;
    }

    apll_wrap = *apll_clk1_reg;
    apll_wrap = I2S_REG_FIELD_UPDATE(apll_wrap, AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL, CLK_SWITCH, 0u);
    apll_wrap = I2S_REG_FIELD_UPDATE(apll_wrap, AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL, CLK_EN, 1u);
    *apll_clk1_reg = apll_wrap;

    apll_wrap_ctrl0 = *apll_ctrl0_reg;
    apll_wrap_ctrl0 = I2S_REG_FIELD_UPDATE(apll_wrap_ctrl0, AVIO_GBL_APLL_WRAP_CTRL0, CLK_SEL3, 0u);
    *apll_ctrl0_reg = apll_wrap_ctrl0;

    return I2S_OK;
}

/**
 * \brief Initialize I2S instance.
 *
 * Initializes the I2S peripheral hardware and internal driver resources. This function
 * must be called before any other I2S operations on this instance. It performs basic
 * hardware initialization and prepares the instance for configuration.
 *
* \param ctx                       I2S context pointer.
 *
 * \return                          I2S_OK on success, negative error code otherwise
 * \retval I2S_OK                   Operation successful
 * \retval I2S_ERROR_INVALID_PARAM  Invalid instance
 * \retval I2S_ERROR_BUSY           Instance already initialized
 * \retval I2S_ERROR_HW_FAULT       Hardware initialization failed
 */
INIT_CODE i2s_status_en i2s_syna_init(i2s_rt_ctx_t *ctx)
{
    const i2s_mem_backend_desc_t *backend_desc = NULL;
    uint32_t ctrl_reg = 0U;
    uint32_t ctrl0_reg = 0U;
    uint32_t srampwr = 0U;
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }
    if (i2s_syna_priv(ctx)->mem_if_initialized) {
        return I2S_ERROR_BUSY;
    }

    /* Assign backend ops table */
    backend_desc = i2s_find_mem_backend(ctx->mem_if_type);
    if (backend_desc == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    i2s_syna_priv(ctx)->mem_if_ops = backend_desc->ops;

    if (!i2s_syna_priv(ctx)->mem_if_ops->init)
        return I2S_ERROR_INVALID_PARAM;

    i2s_configure_mem_backend(ctx, ctx->instance);

    i2s_soc_init(ctx->instance);

    if (i2s_apll_clk_init(ctx) != I2S_OK) {
        return I2S_ERROR_INVALID_PARAM;
    }

    AVPLLA_CLK_EN(ctx->gbl_base) = 0x3F;
    SWPDWN_CTRL(ctx->gbl_base) = 0x0;

    ctrl_reg = AVIO_CTRL(ctx->gbl_base);
    ctrl_reg = I2S_REG_FIELD_UPDATE(ctrl_reg, AVIO_GBL_CTRL, AIODHUB_DYCG_EN, 1u);
    ctrl_reg = I2S_REG_FIELD_UPDATE(ctrl_reg, AVIO_GBL_CTRL, AIODHUB_CG_EN, 0u);
    AVIO_CTRL(ctx->gbl_base) = ctrl_reg;

    ctrl0_reg = AVIO_CTRL0(ctx->gbl_base);
    ctrl0_reg = I2S_REG_FIELD_UPDATE(ctrl0_reg, AVIO_GBL_CTRL0, I2S1_MCLK_SEL, 1u);
    ctrl0_reg = I2S_REG_FIELD_UPDATE(ctrl0_reg, AVIO_GBL_CTRL0, I2S2_MCLK_SEL, 1u);
    AVIO_CTRL0(ctx->gbl_base) = ctrl0_reg;

    if (ctx->mem_if_type == I2S_MEM_IF_DHUB) {
        /* Keep AIO64b DHUB SRAM powered up for DHUB command/data path. */
        srampwr = AIO64bDHUB_SRAMPWR_ctrl(ctx->gbl_base);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, SD, 0u);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, DSLP, 0u);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, SLP, 0u);
        AIO64bDHUB_SRAMPWR_ctrl(ctx->gbl_base) = srampwr;
    }

    if (i2s_syna_priv(ctx)->mem_if_ops->init(i2s_get_mem_backend(ctx)) != I2S_OK) {
        return I2S_ERROR_HW_FAULT;
    }

    i2s_syna_priv(ctx)->mem_if_initialized = true;

    i2s_syna_priv(ctx)->tx_state = I2S_STATE_READY;
    i2s_syna_priv(ctx)->rx_state = I2S_STATE_READY;

    return I2S_OK;
}

/**
 * \brief Deinitialize I2S instance.
 *
 * Stops all operations, disables the I2S peripheral, and releases all allocated
 * resources. After calling this function, the instance must be reinitialized
 * before it can be used again.
 *
* \param ctx                        I2S context pointer.
 *
 * \return                           I2S_OK on success, negative error code otherwise
 * \retval I2S_OK                    Operation successful
* \retval I2S_ERROR_INVALID_PARAM   Invalid context pointer
* \retval I2S_ERROR_NOT_READY       Instance not initialized
 */
i2s_status_en i2s_syna_deinit(i2s_rt_ctx_t *ctx)
{
    i2s_instance_en module_id;
    uint32_t samp_ctrl = 0U;
    uint32_t samp_req = 0U;
    uint32_t srampwr = 0U;
    uint32_t sec_port = 0U;
    uint32_t aud_ctrl = 0U;
    uint32_t sec_clk = 0U;
    int module_idx = 0;
    int tx_ch = -1;
    int rx_ch = -1;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (i2s_syna_priv(ctx)->mem_if_initialized == false) {
        return I2S_ERROR_NOT_READY;
    }

    /* Stop IRQ activity before touching runtime state and HW blocks. */
    i2s_enable_irq(ctx, 0);

    /* Disable active SEC TX path and its clock for this instance. */
    module_id = ctx->instance;
    if (i2s_soc_is_tx_instance(module_id)) {
        module_idx = (int)i2s_soc_get_module_idx(module_id);
        if (module_idx >= 3) {
            return I2S_ERROR_INVALID_PARAM;
        }

        i2s_tx_set_aprkt_en(ctx, module_id, false);

        sec_port = SECPORT(ctx->base, module_idx);
        sec_port = I2S_REG_FIELD_UPDATE(sec_port, AIO_SEC_SECPORT, ENABLE, 0u);
        sec_port = I2S_REG_FIELD_UPDATE(sec_port, AIO_SEC_SECPORT, APRKT_ON, 0u);
        sec_port = I2S_REG_FIELD_UPDATE(sec_port, AIO_SEC_SECPORT, APRKT_ASAP, 0u);
        sec_port = I2S_REG_FIELD_UPDATE(sec_port, AIO_SEC_SECPORT, APRKT_ABSO, 0u);
        sec_port = I2S_REG_FIELD_UPDATE(sec_port, AIO_SEC_SECPORT, APRKT_RELA, 0u);
        SECPORT(ctx->base, module_idx) = sec_port;

        aud_ctrl = TSD0_SEC_CTRL(ctx->base, module_idx);
        aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, ENABLE, 0u);
        aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_TXEN, 0u);
        aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, MUTE, 1u);
        aud_ctrl = I2S_REG_FIELD_UPDATE(aud_ctrl, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
        TSD0_SEC_CTRL(ctx->base, module_idx) = aud_ctrl;

        sec_clk = MCLKSEC_ACLK_CTRL(ctx->base, module_idx);
        sec_clk = I2S_REG_FIELD_UPDATE(sec_clk, AIO_MCLKSEC_ACLK_CTRL, CLK_ENABLE, 0u);
        sec_clk = I2S_REG_FIELD_UPDATE(sec_clk, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 0u);
        MCLKSEC_ACLK_CTRL(ctx->base, module_idx) = sec_clk;
    }
    if (i2s_soc_is_rx_instance(module_id)) {
        i2s_rx_stop_hard(ctx, module_id);
    }

    /* Disable sampler paths and pending sample info requests. */
    samp_ctrl = SAMP_CTRL(ctx->base);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX1, 0u);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX2, 0u);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX3, 0u);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_EN_I2SRX1_BIT, false);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_EN_I2SRX2_BIT, false);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_EN_I2SRX3_BIT, false);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX1, 0u);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX2, 0u);
    samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX3, 0u);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_PAUSE_I2SRX1_BIT, false);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_PAUSE_I2SRX2_BIT, false);
    samp_ctrl = i2s_update_raw_bit(samp_ctrl, I2S_SAMP_CTRL_PAUSE_I2SRX3_BIT, false);
    SAMP_CTRL(ctx->base) = samp_ctrl;

    samp_req = SAMPINFO_REQ(ctx->base);
    samp_req = I2S_REG_FIELD_UPDATE(samp_req, AIO_SAMPINFO_REQ, I2STX1, 0u);
    samp_req = I2S_REG_FIELD_UPDATE(samp_req, AIO_SAMPINFO_REQ, I2STX2, 0u);
    samp_req = I2S_REG_FIELD_UPDATE(samp_req, AIO_SAMPINFO_REQ, I2STX3, 0u);
    samp_req = i2s_update_raw_bit(samp_req, I2S_SAMPINFO_REQ_I2SRX1_BIT, false);
    samp_req = i2s_update_raw_bit(samp_req, I2S_SAMPINFO_REQ_I2SRX2_BIT, false);
    samp_req = i2s_update_raw_bit(samp_req, I2S_SAMPINFO_REQ_I2SRX3_BIT, false);
    SAMPINFO_REQ(ctx->base) = samp_req;

    /* Clear backend channel(s) for this instance. */
    if ((i2s_syna_priv(ctx)->mem_if_ops != NULL) && (i2s_syna_priv(ctx)->mem_if_ops->get_channel != NULL) &&
        (i2s_syna_priv(ctx)->mem_if_ops->clear != NULL)) {
        if (i2s_soc_is_tx_instance(module_id)) {
            tx_ch = i2s_syna_priv(ctx)->mem_if_ops->get_channel(i2s_get_mem_backend(ctx), true);
        }
        if (i2s_soc_is_rx_instance(module_id)) {
            rx_ch = i2s_syna_priv(ctx)->mem_if_ops->get_channel(i2s_get_mem_backend(ctx), false);
        }

        if (tx_ch >= 0) {
            (void)i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), tx_ch);
        }
        if (rx_ch >= 0) {
            (void)i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), rx_ch);
        }
    }

    /* Reset runtime context. */
    i2s_set_mem_channel(ctx, true, -1);
    i2s_set_mem_channel(ctx, false, -1);
    i2s_syna_priv(ctx)->tx_cfg.period_frames = 0U;
    i2s_syna_priv(ctx)->rx_cfg.period_frames = 0U;
    i2s_syna_priv(ctx)->tx_cfg.bytes_per_sample = 0U;
    i2s_syna_priv(ctx)->rx_cfg.bytes_per_sample = 0U;
    i2s_syna_priv(ctx)->tx_cfg.word_size = I2S_WORD_SIZE_16BIT;
    i2s_syna_priv(ctx)->rx_cfg.word_size = I2S_WORD_SIZE_16BIT;
    i2s_syna_priv(ctx)->tx_cfg.clock_mode = I2S_MODE_MASTER;
    i2s_syna_priv(ctx)->rx_cfg.clock_mode = I2S_MODE_MASTER;
    i2s_syna_priv(ctx)->tx_cfg.num_of_channels = 2U;
    i2s_syna_priv(ctx)->rx_cfg.num_of_channels = 2U;
    i2s_syna_priv(ctx)->tx_cfg.bit_clock_gated = false;
    i2s_syna_priv(ctx)->rx_cfg.bit_clock_gated = false;
    i2s_syna_priv(ctx)->tx_cfg.bit_clk_inv = false;
    i2s_syna_priv(ctx)->rx_cfg.bit_clk_inv = false;
    i2s_syna_priv(ctx)->tx_cfg.frame_clk_inv = false;
    i2s_syna_priv(ctx)->rx_cfg.frame_clk_inv = false;
    i2s_syna_priv(ctx)->tx_config_valid = false;
    i2s_syna_priv(ctx)->rx_config_valid = false;
    i2s_syna_priv(ctx)->tx_cfg.sample_rate = 0U;
    i2s_syna_priv(ctx)->rx_cfg.sample_rate = 0U;
    i2s_syna_priv(ctx)->tx_cfg.block_size_bytes = 0U;
    i2s_syna_priv(ctx)->rx_cfg.block_size_bytes = 0U;
    i2s_syna_priv(ctx)->tx_cfg.num_blocks = 0U;
    i2s_syna_priv(ctx)->rx_cfg.num_blocks = 0U;
    i2s_syna_priv(ctx)->tx_cfg.enable_dma = true;
    i2s_syna_priv(ctx)->rx_cfg.enable_dma = true;
    i2s_syna_priv(ctx)->tx_rt.period_addr = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
    i2s_syna_priv(ctx)->tx_rt.repeat_remaining = I2S_TX_REPEAT_COUNT_DEFAULT;
    i2s_syna_priv(ctx)->tx_rt.pool_next_idx = 0U;
    i2s_syna_priv(ctx)->tx_rt.dma_buf = NULL;
    i2s_syna_priv(ctx)->tx_rt.paused = false;
    i2s_syna_priv(ctx)->rx_rt.period_addr = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_chunk_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.period_offset_bytes = 0U;
    i2s_syna_priv(ctx)->rx_rt.repeat_remaining = 0;
    i2s_syna_priv(ctx)->rx_rt.pool_next_idx = 0U;
    i2s_syna_priv(ctx)->rx_rt.dma_buf = NULL;
    i2s_syna_priv(ctx)->rx_rt.paused = false;
    i2s_syna_priv(ctx)->mclk_present = false;
    i2s_syna_priv(ctx)->mclk_required = false;
    i2s_syna_priv(ctx)->mclk_ratio = 0U;
#if I2S_ENABLE_IRQ_PROFILING
    i2s_syna_priv(ctx)->tx_cmd_submitted_total = 0U;
    i2s_syna_priv(ctx)->tx_irq_total = 0U;
    i2s_syna_priv(ctx)->tx_cmd_submitted_window = 0U;
    i2s_syna_priv(ctx)->tx_irq_window = 0U;
    i2s_syna_priv(ctx)->tx_rate_tick_start = 0U;
    i2s_syna_priv(ctx)->tx_expected_irq_per_sec = 0U;
#endif
    i2s_syna_priv(ctx)->mem_if_initialized = false;
    i2s_syna_priv(ctx)->tx_state = I2S_STATE_NOT_READY;
    i2s_syna_priv(ctx)->rx_state = I2S_STATE_NOT_READY;
    i2s_syna_priv(ctx)->event_cb_func = NULL;
    i2s_syna_priv(ctx)->buffer_cb_func = NULL;
    i2s_syna_priv(ctx)->event_user_data = NULL;
    i2s_syna_priv(ctx)->buffer_user_data = NULL;

#if CONFIG_MODULE_I2S_DHUB_ENABLED
    if ((ctx->mem_if_type == I2S_MEM_IF_DHUB) && !i2s_rt_any_mem_if_active(ctx)) {
        srampwr = AIO64bDHUB_SRAMPWR_ctrl(ctx->gbl_base);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, SD, 1u);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, DSLP, 1u);
        srampwr = I2S_REG_FIELD_UPDATE(srampwr, AVIO_GBL_SRAMPWR, SLP, 1u);
        AIO64bDHUB_SRAMPWR_ctrl(ctx->gbl_base) = srampwr;
        i2s_dhub_backend_deinit(0);
    }
#endif

    return I2S_OK;
}

/**
* \brief Retrieve the current configuration of an I²S instance.
*
* Copies the active configuration parameters from the internal I²S context
* into the user-provided configuration structure. This includes data format,
* clock settings, word size, channel configuration, and DMA-related settings.
*
* The direction parameter selects which direction's last-applied
* configuration to return.
*
* \param ctx        I²S context pointer.
* \param direction  Transfer direction (TX or RX).
* \param config     Pointer to structure to store the configuration.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if ctx is invalid or config is NULL,
*         I2S_ERROR_NOT_READY if the selected direction has no valid config.
*
* \note The returned configuration reflects the last applied settings in the
*       driver context and may not reflect transient runtime changes.
*/
i2s_status_en i2s_syna_get_config(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                             i2s_config_t *config)
{
    if ((ctx == NULL) || (config == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        if (!i2s_syna_priv(ctx)->tx_config_valid) {
            return I2S_ERROR_NOT_READY;
        }
        *config = i2s_syna_priv(ctx)->tx_config;
        return I2S_OK;
    }

    if (direction == I2S_DIR_RX) {
        if (!i2s_syna_priv(ctx)->rx_config_valid) {
            return I2S_ERROR_NOT_READY;
        }
        *config = i2s_syna_priv(ctx)->rx_config;
        return I2S_OK;
    }

    return I2S_ERROR_INVALID_PARAM;
}

/**
* \brief Retrieve the hardware capabilities of an I²S instance.
*
* Provides the supported features and limits of the I²S hardware, including
* supported data formats, clock modes, channel count, sample rates, and
* word sizes.
*
* This API can be used by applications to validate configurations before
* applying them.
*
* \param ctx       I²S context pointer.
* \param caps      Pointer to structure to store capability information.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if instance is invalid or caps is NULL.
*
* \note Capabilities are static and represent hardware limits, not current configuration.
*/
i2s_status_en i2s_syna_get_capabilities(i2s_rt_ctx_t *ctx, i2s_capabilities_t *caps)
{
    enum { I2S_SYNA_MAX_CHANNELS = 16U };

    if ((ctx == NULL) || (caps == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    caps->formats = (uint32_t)(I2S_FMT_CAP_STANDARD_I2S |
                               I2S_FMT_CAP_LEFT_JUSTIFIED |
                               I2S_FMT_CAP_RIGHT_JUSTIFIED |
                               I2S_FMT_CAP_TDM);
    caps->master_mode = true;
    caps->slave_mode = true;
    caps->max_channels = I2S_SYNA_MAX_CHANNELS;
    caps->min_sample_rate = I2S_SAMPLE_RATE_8000;
    caps->max_sample_rate = I2S_SAMPLE_RATE_384000;
    caps->word_sizes = (i2s_word_size_caps_en)(I2S_WORD_SIZE_CAP_8BIT |
                                               I2S_WORD_SIZE_CAP_16BIT |
                                               I2S_WORD_SIZE_CAP_24BIT |
                                               I2S_WORD_SIZE_CAP_32BIT);

    return I2S_OK;
}

/**
 * \brief Update I2S IRQ state from runtime state.
 *
 * Applies state-based IRQ policy derived from the current TX/RX runtime
 * state for the specified I2S instance.
 *
 * \param ctx            I2S context pointer.
 * \param enable         Ignored. Kept for upper-layer API compatibility.
 *
 * \return               Status of the operation (::i2s_status_en)
 *                       - I2S_ERROR_INVALID_PARAM if ctx is NULL.
 */
i2s_status_en i2s_syna_intr_enable(i2s_rt_ctx_t *ctx, int enable)
{
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    (void)enable;
    i2s_update_irq(ctx);
    return I2S_OK;
}

/**
* \brief Get the current state of an I²S instance.
*
* Returns the current runtime state of the specified I²S instance
* for the given transfer direction (TX or RX).
*
* \param ctx        I²S context pointer.
* \param direction  Transfer direction (I2S_DIR_TX or I2S_DIR_RX).
*
* \return Current state of the I²S instance:
*         - I2S_STATE_* values on success
*         - I2S_STATE_ERROR if instance is invalid or direction is unsupported
*
* \note This API is safe to call at any time to query driver status.
*/
i2s_state_en i2s_syna_get_state(i2s_rt_ctx_t *ctx, i2s_direction_en direction)
{
    if (ctx == NULL) {
        return I2S_STATE_ERROR;
    }

    if (direction == I2S_DIR_TX) {
        return i2s_syna_priv(ctx)->tx_state;
    }
    if (direction == I2S_DIR_RX) {
        return i2s_syna_priv(ctx)->rx_state;
    }

    return I2S_STATE_ERROR;
}

/**
* \brief Flush the I²S data path for a given direction.
*
* Stops any ongoing transfer (if active), clears the associated memory
* interface (DMA/DHub), and resets the internal FIFO or sampling state.
*
* For TX:
* - Stops transmission if running
* - Clears memory interface channel (if allocated)
* - Flushes TX FIFO
* - Resets internal buffer offsets
*
* For RX:
* - Stops reception if running
* - Clears memory interface channel (if allocated)
*
* \param ctx        I²S context pointer.
* \param direction  Transfer direction (I2S_DIR_TX or I2S_DIR_RX).
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if instance or direction is invalid,
*         I2S_ERROR_INVALID_STATE if the direction is stopping.
*
* \note This API can be used to recover from error conditions or to
*       reinitialize the data path before restarting transfers.
*
* \warning Calling this API during active streaming will stop the transfer
*          immediately (hard stop).
*/
i2s_status_en i2s_syna_flush(i2s_rt_ctx_t *ctx, i2s_direction_en direction)
{
    int tx_ch = -1;
    int rx_ch = -1;
    i2s_instance_en instance;
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }
    instance = ctx->instance;
    if (direction == I2S_DIR_TX) {
        if (i2s_syna_priv(ctx)->tx_state == I2S_STATE_STOPPING) {
            return I2S_ERROR_INVALID_STATE;
        }
        tx_ch = i2s_get_mem_channel(ctx, true);
        if (i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) {
            i2s_tx_stop_hard(ctx, instance, I2S_STATE_READY);
        }
        if ((i2s_syna_priv(ctx)->mem_if_ops != NULL) && (i2s_syna_priv(ctx)->mem_if_ops->clear != NULL) &&
            (tx_ch >= 0)) {
            (void)i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), tx_ch);
        }
        i2s_tx_fifo_flush(ctx, ctx->module_idx);
        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
        return I2S_OK;
    }

    if (direction == I2S_DIR_RX) {
        if (i2s_syna_priv(ctx)->rx_state == I2S_STATE_STOPPING) {
            return I2S_ERROR_INVALID_STATE;
        }
        rx_ch = i2s_get_mem_channel(ctx, false);
        if (i2s_syna_priv(ctx)->rx_state == I2S_STATE_RUNNING) {
            i2s_rx_stop_hard(ctx, instance);
            i2s_syna_priv(ctx)->rx_state = I2S_STATE_READY;
        }
        if ((i2s_syna_priv(ctx)->mem_if_ops != NULL) && (i2s_syna_priv(ctx)->mem_if_ops->clear != NULL) &&
            (rx_ch >= 0)) {
            (void)i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), rx_ch);
        }
        return I2S_OK;
    }

    return I2S_ERROR_INVALID_PARAM;
}

/**
 * \brief Register I2S event callback.
 *
 * Registers a user callback function that will be invoked when
 * I2S events occur (such as transfer completion, errors, or
 * other driver-generated events).
 *
 * The callback will be executed from the I2S interrupt context.
 * The user_data pointer provided here will be passed back to the
 * callback when it is invoked.
 *
* \param ctx            I2S context pointer.
* \param callback       Pointer to event callback function
* \param user_data      User-defined data passed to the callback
 *
 * \return               Status of the operation (::i2s_status_en)
 *                       - I2S_OK on success
 *                       - I2S_ERROR_INVALID_PARAM if instance is invalid
 *                       - I2S_ERROR_NOT_READY if memory interface is not initialized
 */
i2s_status_en i2s_syna_register_callback(i2s_rt_ctx_t *ctx, i2s_event_cb_t callback,
                                    void *user_data)
{
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (i2s_syna_priv(ctx)->mem_if_initialized == false) {
        return I2S_ERROR_NOT_READY;
    }

    i2s_syna_priv(ctx)->event_cb_func = callback;
    i2s_syna_priv(ctx)->event_user_data = user_data;

    return I2S_OK;
}

/**
 * \brief Register I2S buffer callback.
 *
 * Registers a callback function that will be invoked when
 * buffer-related events occur during I2S data transfers.
 * This is typically used for streaming audio use cases where
 * the application must provide or process buffers dynamically
 * (for example, period completion in DMA transfers).
 *
 * The callback runs in interrupt context and receives the
 * user_data pointer supplied during registration.
 *
* \param ctx            I2S context pointer.
* \param callback       Pointer to buffer callback function
* \param user_data      User-defined data passed to the callback
 *
 * \return               Status of the operation (::i2s_status_en)
 *                       - I2S_OK on success
 *                       - I2S_ERROR_INVALID_PARAM if instance is invalid
 *                       - I2S_ERROR_NOT_READY if memory interface is not initialized
 */
i2s_status_en i2s_syna_register_buffer_callback(i2s_rt_ctx_t *ctx, i2s_buffer_cb_t callback,
                                           void *user_data)
{
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (i2s_syna_priv(ctx)->mem_if_initialized == false) {
        return I2S_ERROR_NOT_READY;
    }

    i2s_syna_priv(ctx)->buffer_cb_func = callback;
    i2s_syna_priv(ctx)->buffer_user_data = user_data;

    return I2S_OK;
}

/**
* \brief Configure the I²S module clock settings.
*
* Programs the clock control register for the specified I²S module,
* including PLL source selection, clock divider, and clock routing.
*
* The sequence ensures proper synchronization by:
* - Deasserting software reset
* - Updating clock configuration fields
* - Reasserting reset to latch new settings
* - Enabling the clock output
*
* \param ctx             Pointer to I²S driver context.
* \param module_id       I²S instance identifier.
* \param apll0_clkSel    APLL0 clock selection value.
* \param apll1_clkSel    APLL1 clock selection value.
* \param div_val         Clock divider value (0–63).
* \param clk_sel         Audio clock selection.
* \param clk_d3_switch   Clock divide-by-3 switch control.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if any parameter is invalid.
*
* \note This API directly programs hardware registers and should be
*       called during initialization or when the I²S module is stopped.
*
* \warning Changing clock settings while the I²S module is running may
*          result in undefined behavior or data corruption.
*/
static i2s_status_en i2s_set_clock_module(i2s_rt_ctx_t *ctx, i2s_instance_en module_id,
                                            int apll0_clkSel, int apll1_clkSel,
                                            int div_val, i2s_aclk_sel_en clk_sel,
                                            i2s_aclk_d3_switch_en clk_d3_switch)
{
    uint32_t reg = 0U;
    volatile uint32_t *regAddr;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((uint32_t)module_id >= (uint32_t)I2S_INSTANCE_COUNT) {
        return I2S_ERROR_INVALID_PARAM;
    }

    int module_idx = ctx->module_idx;
    regAddr = &MCLKSEC_ACLK_CTRL(ctx->base, module_idx);

    if ((div_val < 0) || (div_val > 0x3F) ||
        (clk_sel < 0) || (clk_sel > 0x7) ||
        (clk_d3_switch < 0) || (clk_d3_switch > 0x1)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    reg = *(volatile uint32_t *)(regAddr);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 0u);
    *(volatile uint32_t *)(regAddr) = reg;

    reg = *(volatile uint32_t *)(regAddr);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, APLL0_SEL, apll0_clkSel);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, APLL1_SEL, apll1_clkSel);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, DIV_VAL, div_val);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, SRC_SEL, i2s_syna_priv(ctx)->pll_id);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLK_SWITCH, 1u);
    if (clk_d3_switch == I2S_ACLK_D3_DIV_3) {
        reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLKD3_SWITCH, 1u);
        reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLK_SEL, I2S_ACLK_SEL_BYPASS);
    } else {
        reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLKD3_SWITCH, 0u);
        reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLK_SEL, clk_sel);
    }
    *(volatile uint32_t *)(regAddr) = reg;

    reg = *(volatile uint32_t *)(regAddr);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 1u);
    *(volatile uint32_t *)(regAddr) = reg;

    reg = *(volatile uint32_t *)(regAddr);
    reg = I2S_REG_FIELD_UPDATE(reg, AIO_MCLKSEC_ACLK_CTRL, CLK_ENABLE, 1u);
    *(volatile uint32_t *)(regAddr) = reg;

    return I2S_OK;
}

/**
 * \brief Configure I2S clock source and PLL selection.
 *
 * Selects and applies the clock source and PLL settings used
 * by the I2S hardware.
 *
* \param ctx             I2S context pointer.
* \param direction       I2S direction (TX/RX)
 * \param apll0_clkSel    APLL0 clock selection
 * \param apll1_clkSel    APLL1 clock selection
 * \param div_val         ACLK divider value to derive the required bit clock
 * \param clk_sel         ACLK source selection for the I2S module
 * \param clk_d3_switch   Enable or disable ACLK D3 switching
 *
 * \return                Status of the operation (::i2s_status_en)
 */
static i2s_status_en i2s_set_clock(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                            int apll0_clkSel, int apll1_clkSel, int div_val,
                            i2s_aclk_sel_en clk_sel, i2s_aclk_d3_switch_en clk_d3_switch)
{
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((direction != I2S_DIR_TX) &&
        (direction != I2S_DIR_RX)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    return i2s_set_clock_module(ctx, ctx->instance,
                                apll0_clkSel, apll1_clkSel, div_val,
                                clk_sel, clk_d3_switch);
}

/**
 * \brief Configure I2S bit clock.
 *
 * Sets up the bit clock generation based on the selected
 * clock mode for the specified module.
 *
* \param ctx            I2S context pointer.
* \param direction      I2S direction (TX/RX)
 * \param mode           Clock mode configuration
 *
 * \return               Status of the operation (::i2s_status_en)
 */
static i2s_status_en i2s_config_bit_clock(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                            i2s_clock_mode_en mode, i2s_clkdiv_en clk_div)
{
    uint32_t reg1 = 0U;
    uint32_t reg_aclk = 0U;
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((direction != I2S_DIR_TX) &&
        (direction != I2S_DIR_RX)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (!i2s_instance_matches_direction(ctx->instance, direction)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        int module_idx = ctx->module_idx;
        uint32_t secPortreg = 0U;
        uint32_t reg_clkdiv = 0U;

        reg1 = IOSELTX_SECBCLK(ctx->base, module_idx);
        reg1 = I2S_REG_FIELD_UPDATE(reg1, AIO_IOSELTX_SECBCLK, SEL,
                                    (mode == I2S_MODE_MASTER) ? 1U : 0U);
        IOSELTX_SECBCLK(ctx->base, module_idx) = reg1;

        reg_aclk = MCLKSEC_ACLK_CTRL(ctx->base, module_idx);
        reg_aclk = I2S_REG_FIELD_UPDATE(reg_aclk, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 0u);
        MCLKSEC_ACLK_CTRL(ctx->base, module_idx) = reg_aclk;

        secPortreg = SECPORT(ctx->base, module_idx);
        secPortreg = I2S_REG_FIELD_UPDATE(secPortreg, AIO_SEC_SECPORT, ENABLE, 0u);
        SECPORT(ctx->base, module_idx) = secPortreg;

        reg_clkdiv = SECAUD_CLKDIV(ctx->base, module_idx);
        reg_clkdiv = I2S_REG_FIELD_UPDATE(reg_clkdiv, AIO_SECAUD_CLKDIV, SETTING, clk_div);
        SECAUD_CLKDIV(ctx->base, module_idx) = reg_clkdiv;

        reg_aclk = MCLKSEC_ACLK_CTRL(ctx->base, module_idx);
        reg_aclk = I2S_REG_FIELD_UPDATE(reg_aclk, AIO_MCLKSEC_ACLK_CTRL, SW_SYNC_RST, 1u);
        MCLKSEC_ACLK_CTRL(ctx->base, module_idx) = reg_aclk;
        /* Keep SECPORT disabled here; i2s_trigger() enables it after DHUB prime. */
        return I2S_OK;
    }

    reg1 = RXPORT(ctx->base, ctx->module_idx);
    reg1 = I2S_REG_FIELD_UPDATE(reg1, AIO_MIC_RXPORT, ENABLE, 0u);
    RXPORT(ctx->base, ctx->module_idx) = reg1;

    reg1 = MICCTRL_CLKDIV(ctx->base, ctx->module_idx);
    reg1 = I2S_REG_FIELD_UPDATE(reg1, AIO_MICCTRL_CLKDIV, SETTING, clk_div);
    MICCTRL_CLKDIV(ctx->base, ctx->module_idx) = reg1;

    reg1 = RXPORT(ctx->base, ctx->module_idx);
    reg1 = I2S_REG_FIELD_UPDATE(reg1, AIO_MIC_RXPORT, MODE,
                                (mode == I2S_MODE_SLAVE) ?
                                I2S_RXPORT_MODE_WHEN_SLAVE :
                                I2S_RXPORT_MODE_WHEN_MASTER);
    RXPORT(ctx->base, ctx->module_idx) = reg1;

    return I2S_OK;
}

/**
 * \brief Select I2S clock operating mode.
 *
 * Configures the clock mode (master/slave) for the specified
 * I2S instance and module.
 *
* \param ctx            I2S context pointer.
* \param direction      I2S direction (TX/RX)
 * \param mode           Clock mode selection
 *
 * \return               Status of the operation (::i2s_status_en)
 */
static i2s_status_en i2s_mode_select(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                        i2s_clock_mode_en mode)
{
    uint32_t was_enabled = 0U;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((direction != I2S_DIR_TX) &&
        (direction != I2S_DIR_RX)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (!i2s_instance_matches_direction(ctx->instance, direction)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        uint32_t port_reg = 0U;

        was_enabled = i2s_secport_get_enable(ctx, ctx->module_idx);
        if (was_enabled != 0U) {
            i2s_secport_set_enable(ctx, ctx->module_idx, 0U);
        }

        port_reg = SECPORT(ctx->base, ctx->module_idx);
        port_reg = I2S_REG_FIELD_UPDATE(port_reg, AIO_SEC_SECPORT, MODE, (unsigned int)mode);
        SECPORT(ctx->base, ctx->module_idx) = port_reg;

        if (was_enabled != 0U) {
            i2s_secport_set_enable(ctx, ctx->module_idx, 1U);
        }
        return I2S_OK;
    }

    uint32_t port_reg = RXPORT(ctx->base, ctx->module_idx);
    was_enabled = I2S_REG_FIELD_GET(port_reg, AIO_MIC_RXPORT, ENABLE);

    if (was_enabled != 0U) {
        port_reg = I2S_REG_FIELD_UPDATE(port_reg, AIO_MIC_RXPORT, ENABLE, 0u);
        RXPORT(ctx->base, ctx->module_idx) = port_reg;
        port_reg = RXPORT(ctx->base, ctx->module_idx);
    }

    port_reg = I2S_REG_FIELD_UPDATE(port_reg, AIO_MIC_RXPORT, MODE, i2s_rx_mode_to_hw(mode));
    RXPORT(ctx->base, ctx->module_idx) = port_reg;

    if (was_enabled != 0U) {
        port_reg = RXPORT(ctx->base, ctx->module_idx);
        port_reg = I2S_REG_FIELD_UPDATE(port_reg, AIO_MIC_RXPORT, ENABLE, 1u);
        RXPORT(ctx->base, ctx->module_idx) = port_reg;
    }

    return I2S_OK;
}

/**
* \brief Apply MCLK (Master Clock) configuration for an I²S module.
*
* Configures the MCLK presence, requirement, and ratio settings in the
* I²S context and updates the hardware register to enable or disable
* MCLK output based on the configuration.
*
* The API ensures that MCLK output is only enabled when both:
* - MCLK is present
* - MCLK is required
*
* Hardware limitation:
* - MCLK output is supported only for specific modules (e.g., SEC1 and SEC2).
*
* \param ctx        Pointer to I²S driver context.
* \param module_id  I²S instance identifier.
* \param cfg        Pointer to I²S configuration structure.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if ctx or cfg is NULL,
*         I2S_ERROR_NOT_SUPPORTED if MCLK is required but not available
*         or not supported on the selected module.
*
* \note If cfg->mclk_ratio is zero, the existing context value is retained.
*
* \warning This API should be invoked when the I²S module is not running,
*          as changing clock configuration during operation may lead to
*          unstable behavior.
*/
static i2s_status_en i2s_apply_mclk_config(i2s_rt_ctx_t *ctx,
                                           const i2s_config_t *cfg)
{
    if ((ctx == NULL) || (cfg == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (cfg->mclk_required && !cfg->mclk_present) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    int module_idx = ctx->module_idx;

    /* MCLK output enable only available for SEC1/SEC2 on this SoC. */
    if (module_idx > 1) {
        return (cfg->mclk_required) ? I2S_ERROR_NOT_SUPPORTED : I2S_OK;
    }

    uint32_t ctrl0_reg = AVIO_CTRL0(ctx->gbl_base);
    uint32_t enable = (cfg->mclk_present && cfg->mclk_required) ? 1U : 0U;

    if (module_idx == 0) {
        ctrl0_reg = I2S_REG_FIELD_UPDATE(ctrl0_reg, AVIO_GBL_CTRL0, I2S1_MCLK_OEN, enable);
    } else {
        ctrl0_reg = I2S_REG_FIELD_UPDATE(ctrl0_reg, AVIO_GBL_CTRL0, I2S2_MCLK_OEN, enable);
    }

    AVIO_CTRL0(ctx->gbl_base) = ctrl0_reg;
    return I2S_OK;
}

/**
 * \brief Configure I2S module parameters.
 *
 * Initializes and applies the I2S configuration for the specified
 * instance and module.
 *
* \param ctx            I2S context pointer.
* \param direction      I2S direction (TX/RX)
 * \param cfg            Pointer to I2S configuration structure
 *
 * \return               Status of the operation (::i2s_status_en)
 */
static i2s_status_en i2s_config(i2s_rt_ctx_t *ctx, i2s_direction_en direction,\
                                    const i2s_config_t *cfg)
{
    i2s_config_t new_config;
    i2s_stream_cfg_t next_stream_cfg;
    uint16_t next_mclk_ratio;
    uint32_t bytes_per_sample;
    uint32_t frame_bytes;
    uint32_t period_frames;
    int dfm;
    int tcf;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (cfg == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (cfg->enable_dma == false) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    if (cfg->block_size == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }
    if (cfg->num_blocks > 0U) {
        if (cfg->num_blocks > I2S_TX_POOL_MAX_BLOCKS) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if (cfg->block_size > I2S_TX_POOL_BLOCK_BYTES) {
            return I2S_ERROR_INVALID_PARAM;
        }
    }

    if ((direction != I2S_DIR_TX) &&
        (direction != I2S_DIR_RX)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    /*
     * Runtime reconfiguration is direction-specific: TX config checks only TX
     * state and RX config checks only RX state.
     */
    if (direction == I2S_DIR_TX) {
        if ((i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) ||
            (i2s_syna_priv(ctx)->tx_state == I2S_STATE_STOPPING) ||
            (i2s_syna_priv(ctx)->tx_state == I2S_STATE_NOT_READY)) {
            return I2S_ERROR_INVALID_STATE;
        }
    } else {
        if ((i2s_syna_priv(ctx)->rx_state == I2S_STATE_RUNNING) ||
            (i2s_syna_priv(ctx)->rx_state == I2S_STATE_STOPPING) ||
            (i2s_syna_priv(ctx)->rx_state == I2S_STATE_NOT_READY)) {
            return I2S_ERROR_INVALID_STATE;
        }
    }

    dfm = i2s_word_size_to_dfm(cfg->word_size);
    tcf = i2s_word_size_to_tcf(cfg->word_size);
    if (dfm < 0 || tcf < 0) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    bytes_per_sample = i2s_get_bytes_per_sample(cfg->word_size,
                                                (I2S_MEM_SAMPLE_PAD_32BIT != 0));
    if (bytes_per_sample == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    frame_bytes = bytes_per_sample * cfg->channels;
    if (frame_bytes == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((cfg->block_size % frame_bytes) != 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    period_frames = (uint32_t)(cfg->block_size / frame_bytes);
    new_config = *cfg;

    if (direction == I2S_DIR_TX) {
        uint32_t i2s_ctrl_reg = 0U;
        uint32_t i2s_ctrl1_reg = 0U;
        uint32_t aud_reg = 0U;
        uint32_t was_enabled = i2s_secport_get_enable(ctx, ctx->module_idx);

        if (was_enabled != 0U) {
            i2s_secport_set_enable(ctx, ctx->module_idx, 0U);
        }

        switch(cfg->data_format)
        {
            case I2S_FMT_STANDARD_I2S:
            case I2S_FMT_LEFT_JUSTIFIED:
            case I2S_FMT_RIGHT_JUSTIFIED:
            case I2S_FMT_TDM:
            {
                i2s_ctrl_reg = SECAUD_CTRL(ctx->base, ctx->module_idx);

                if (cfg->data_format == I2S_FMT_STANDARD_I2S) {
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TFM, 0x2);
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, INVFS, 0x1);
                } else {
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TFM, 0x1);
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, INVFS, 0x0);
                }

                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDM, (uint32_t)dfm);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TCF, (uint32_t)tcf);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, LEFTJFY,
                                                    (cfg->data_format == I2S_FMT_RIGHT_JUSTIFIED) ? 1u : 0u);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, INVCLK,
                                                    cfg->clock_config.bit_clk_inv);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, INVFSMS,
                                                    cfg->clock_config.frame_clk_inv);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, INVCLKMS, 0u);

                if (cfg->data_format == I2S_FMT_TDM) {
                    int tdm_ch = i2s_tdm_channels_to_hw(cfg->channels);
                    if (tdm_ch < 0) {
                        return I2S_ERROR_INVALID_PARAM;
                    }
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDMMODE, 1u);
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDMCHCNT,
                                                        (uint32_t)tdm_ch);
                } else {
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDMMODE, 0u);
                    i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDMCHCNT, 0u);
                }

                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TDMWSHIGH, 0u);
                i2s_ctrl_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl_reg, AIO_SECAUD_CTRL, TLSB, 0u);
                SECAUD_CTRL(ctx->base, ctx->module_idx) = i2s_ctrl_reg;

                i2s_ctrl1_reg = 0U;
                if (cfg->channels == 1U) {
                    i2s_ctrl1_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl1_reg, AIO_SECAUD_CTRL1, PCM_MONO_CH, 1u);
                    i2s_ctrl1_reg = I2S_REG_FIELD_UPDATE(i2s_ctrl1_reg, AIO_SECAUD_CTRL1, TEST_PCMONO, 1u);
                }
                SECAUD_CTRL1(ctx->base, ctx->module_idx) = i2s_ctrl1_reg;

                aud_reg = TSD0_SEC_CTRL(ctx->base, ctx->module_idx);
                aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_TXEN, 0u);
                aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, MUTE, 1u);
                aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, ENABLE, 0u);
                aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
                TSD0_SEC_CTRL(ctx->base, ctx->module_idx) = aud_reg;
                break;
            }
            default:
                return I2S_ERROR_INVALID_PARAM;
        }

        if (was_enabled != 0U) {
            i2s_secport_set_enable(ctx, ctx->module_idx, 1U);
        }
    } else {
        uint32_t mic_ctrl = 0U;
        uint32_t mic_ctrl1 = 0U;
        uint32_t rsd0_ctrl = 0U;
        uint32_t rx_port = 0U;
        uint32_t aprkt = 0U;

        switch (cfg->data_format) {
            case I2S_FMT_STANDARD_I2S:
            case I2S_FMT_LEFT_JUSTIFIED:
            case I2S_FMT_RIGHT_JUSTIFIED:
            case I2S_FMT_TDM:
                break;
            default:
                return I2S_ERROR_INVALID_PARAM;
        }

        mic_ctrl = MICCTRL_CTRL(ctx->base, ctx->module_idx);
        if (cfg->data_format == I2S_FMT_STANDARD_I2S) {
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TFM, 0x2);
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, INVFS, 0x1);
        } else {
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TFM, 0x1);
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, INVFS, 0x0);
        }

        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDM, (uint32_t)dfm);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TCF, (uint32_t)tcf);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, LEFTJFY,
                                        (cfg->data_format == I2S_FMT_RIGHT_JUSTIFIED) ? 1u : 0u);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, INVCLK,
                                        cfg->clock_config.bit_clk_inv);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, INVFSMS,
                                        cfg->clock_config.frame_clk_inv);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, INVCLKMS, 0u);
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TLSB, 0u);

        if (cfg->data_format == I2S_FMT_TDM) {
            int tdm_ch = i2s_tdm_channels_to_hw(cfg->channels);
            if (tdm_ch < 0) {
                return I2S_ERROR_INVALID_PARAM;
            }
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDMMODE, 1u);
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDMCHCNT, (uint32_t)tdm_ch);
        } else {
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDMMODE, 0u);
            mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDMCHCNT, 0u);
        }
        mic_ctrl = I2S_REG_FIELD_UPDATE(mic_ctrl, AIO_MICCTRL_CTRL, TDMWSHIGH, 0u);
        MICCTRL_CTRL(ctx->base, ctx->module_idx) = mic_ctrl;

        mic_ctrl1 = 0U;
        if (cfg->channels == 1U) {
            mic_ctrl1 = I2S_REG_FIELD_UPDATE(mic_ctrl1, AIO_MICCTRL_CTRL1, PCM_MONO_CH, 1u);
            mic_ctrl1 = I2S_REG_FIELD_UPDATE(mic_ctrl1, AIO_MICCTRL_CTRL1, TEST_PCMONO, 1u);
        }
        MICCTRL_CTRL1(ctx->base, ctx->module_idx) = mic_ctrl1;

        rsd0_ctrl = RSD0_CTRL(ctx->base, ctx->module_idx);
        rsd0_ctrl = I2S_REG_FIELD_UPDATE(rsd0_ctrl, AIO_AUDCH_CTRL, FIFO_TXEN, 1u);
        rsd0_ctrl = I2S_REG_FIELD_UPDATE(rsd0_ctrl, AIO_AUDCH_CTRL, MUTE, 0u);
        rsd0_ctrl = I2S_REG_FIELD_UPDATE(rsd0_ctrl, AIO_AUDCH_CTRL, ENABLE, 0u);
        rsd0_ctrl = I2S_REG_FIELD_UPDATE(rsd0_ctrl, AIO_AUDCH_CTRL, FIFO_CHRST, 1u);
        RSD0_CTRL(ctx->base, ctx->module_idx) = rsd0_ctrl;

        rsd0_ctrl = RSD0_CTRL(ctx->base, ctx->module_idx);
        rsd0_ctrl = I2S_REG_FIELD_UPDATE(rsd0_ctrl, AIO_AUDCH_CTRL, FIFO_CHRST, 0u);
        RSD0_CTRL(ctx->base, ctx->module_idx) = rsd0_ctrl;

        aprkt = APRKT_MIC(ctx->base, ctx->module_idx);
        aprkt = I2S_REG_FIELD_UPDATE(aprkt, AIO_MIC_APRKT, VAL, 64u);
        APRKT_MIC(ctx->base, ctx->module_idx) = aprkt;

        rx_port = RXPORT(ctx->base, ctx->module_idx);
        rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ENABLE, 0u);
        rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, MODE,
                                       i2s_rx_mode_to_hw(cfg->clock_mode));
        rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ON, 0u);
        rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ASAP, 0u);
        rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ILB, 0u);
        RXPORT(ctx->base, ctx->module_idx) = rx_port;
    }

    if (direction == I2S_DIR_TX) {
        i2s_status_en mclk_rc = i2s_apply_mclk_config(ctx, cfg);
        if (mclk_rc != I2S_OK) {
            return mclk_rc;
        }

        next_mclk_ratio = i2s_syna_priv(ctx)->mclk_ratio;
        if (cfg->mclk_ratio != 0U) {
            next_mclk_ratio = cfg->mclk_ratio;
        }

        next_stream_cfg = i2s_syna_priv(ctx)->tx_cfg;
        next_stream_cfg.data_format = cfg->data_format;
        next_stream_cfg.period_frames = period_frames;
        next_stream_cfg.bytes_per_sample = bytes_per_sample;
        next_stream_cfg.word_size = cfg->word_size;
        next_stream_cfg.clock_mode = cfg->clock_mode;
        next_stream_cfg.num_of_channels = cfg->channels;
        next_stream_cfg.bit_clock_gated = cfg->clock_config.bit_clk_gated;
        next_stream_cfg.bit_clk_inv = cfg->clock_config.bit_clk_inv;
        next_stream_cfg.frame_clk_inv = cfg->clock_config.frame_clk_inv;
        next_stream_cfg.sample_rate = cfg->sample_rate;
        next_stream_cfg.block_size_bytes = (uint32_t)cfg->block_size;
        next_stream_cfg.num_blocks = cfg->num_blocks;
        next_stream_cfg.enable_dma = cfg->enable_dma;

        i2s_syna_priv(ctx)->mclk_present = cfg->mclk_present;
        i2s_syna_priv(ctx)->mclk_required = cfg->mclk_required;
        i2s_syna_priv(ctx)->mclk_ratio = next_mclk_ratio;
        i2s_syna_priv(ctx)->tx_cfg = next_stream_cfg;
        i2s_syna_priv(ctx)->tx_config_valid = true;
        i2s_syna_priv(ctx)->tx_config = new_config;
    } else if (direction == I2S_DIR_RX) {
        next_stream_cfg = i2s_syna_priv(ctx)->rx_cfg;
        next_stream_cfg.data_format = cfg->data_format;
        next_stream_cfg.period_frames = period_frames;
        next_stream_cfg.bytes_per_sample = bytes_per_sample;
        next_stream_cfg.word_size = cfg->word_size;
        next_stream_cfg.clock_mode = cfg->clock_mode;
        next_stream_cfg.num_of_channels = cfg->channels;
        next_stream_cfg.bit_clock_gated = cfg->clock_config.bit_clk_gated;
        next_stream_cfg.bit_clk_inv = cfg->clock_config.bit_clk_inv;
        next_stream_cfg.frame_clk_inv = cfg->clock_config.frame_clk_inv;
        next_stream_cfg.sample_rate = cfg->sample_rate;
        next_stream_cfg.block_size_bytes = (uint32_t)cfg->block_size;
        next_stream_cfg.num_blocks = cfg->num_blocks;
        next_stream_cfg.enable_dma = cfg->enable_dma;

        i2s_syna_priv(ctx)->rx_cfg = next_stream_cfg;
        i2s_syna_priv(ctx)->rx_config_valid = true;
        i2s_syna_priv(ctx)->rx_config = new_config;
    }

    return I2S_OK;
}

static i2s_status_en i2s_map_aclk_sel(i2s_aclk_div_en aclk_div, i2s_aclk_sel_en *clk_sel)
{
    if (clk_sel == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    switch (aclk_div) {
        case I2S_ACLK_DIV_D1:
            *clk_sel = I2S_ACLK_SEL_BYPASS;
            return I2S_OK;
        case I2S_ACLK_DIV_D2:
            *clk_sel = I2S_ACLK_SEL_D2;
            return I2S_OK;
        case I2S_ACLK_DIV_D4:
            *clk_sel = I2S_ACLK_SEL_D4;
            return I2S_OK;
        case I2S_ACLK_DIV_D6:
            *clk_sel = I2S_ACLK_SEL_D6;
            return I2S_OK;
        case I2S_ACLK_DIV_D8:
            *clk_sel = I2S_ACLK_SEL_D8;
            return I2S_OK;
        case I2S_ACLK_DIV_D12:
            *clk_sel = I2S_ACLK_SEL_D12;
            return I2S_OK;
        default:
            break;
    }

    return I2S_ERROR_NOT_SUPPORTED;
}

/**
* \brief Derive hardware clock parameters from I²S configuration.
*
* Computes PLL selection, clock divider, and bit clock divider values
* based on the requested sample rate, word size, and channel count.
*
* The function maps sample rates into predefined clock domains
* (e.g., 44.1kHz family, 48kHz family) and derives a valid
* MCLK-to-BCLK ratio.
*
* \param ctx             Pointer to I²S driver context.
* \param cfg             Pointer to I²S configuration.
* \param apll0_clkSel    Output: APLL0 selection value.
* \param apll1_clkSel    Output: APLL1 selection value.
* \param div_val         Output: PLL divider value.
* \param clk_sel         Output: audio clock source selection.
* \param clk_d3_switch   Output: divide-by-3 switch setting.
* \param bit_clk_div     Output: bit clock divider.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if inputs are invalid,
*         I2S_ERROR_NOT_SUPPORTED if requested configuration cannot be derived.
*
* \note This API does not program hardware registers.
*       It only computes parameters for later configuration.
*/
static i2s_status_en i2s_derive_clock_params(i2s_rt_ctx_t *ctx, const i2s_config_t *cfg,\
    int *apll0_clkSel, int *apll1_clkSel, int *div_val, i2s_aclk_sel_en *clk_sel,\
    i2s_aclk_d3_switch_en *clk_d3_switch, i2s_clkdiv_en *bit_clk_div)
{
    i2s_status_en selector_rc = I2S_OK;
    uint32_t i = 0U;
    uint32_t j = 0U;
    if ((ctx == NULL) || (cfg == NULL) ||
        (apll0_clkSel == NULL) || (apll1_clkSel == NULL) ||
        (div_val == NULL) || (clk_sel == NULL) || (clk_d3_switch == NULL) ||
        (bit_clk_div == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    static const i2s_fs_map_t fs_map[] = {
        { I2S_APLL_ID_1, I2S_ACLK_DIV_D6, I2S_ACLK_D3_DIV_NOR, 45158400U, 5U,
            { I2S_SAMPLE_RATE_11025, I2S_SAMPLE_RATE_22050,
                I2S_SAMPLE_RATE_44100, I2S_SAMPLE_RATE_88200,
                I2S_SAMPLE_RATE_176400 } },
        { I2S_APLL_ID_0, I2S_ACLK_DIV_D12, I2S_ACLK_D3_DIV_NOR, 24576000U, 5U,
            { I2S_SAMPLE_RATE_12000, I2S_SAMPLE_RATE_24000,
                I2S_SAMPLE_RATE_48000, I2S_SAMPLE_RATE_96000,
                I2S_SAMPLE_RATE_192000 } },
        { I2S_APLL_ID_0, I2S_ACLK_DIV_D6, I2S_ACLK_D3_DIV_NOR, 49152000U, 1U,
            { I2S_SAMPLE_RATE_384000 } },
        { I2S_APLL_ID_0, I2S_ACLK_DIV_D18, I2S_ACLK_D3_DIV_3, 16384000U, 4U,
            { I2S_SAMPLE_RATE_8000, I2S_SAMPLE_RATE_16000,
                I2S_SAMPLE_RATE_32000, I2S_SAMPLE_RATE_64000 } }
    };

    const i2s_fs_map_t *match = NULL;
    for (i = 0U; i < (uint32_t)(sizeof(fs_map) / sizeof(fs_map[0])); i++) {
        for (j = 0U; j < fs_map[i].sample_rate_count; j++) {
            if (cfg->sample_rate == fs_map[i].sample_rates[j]) {
                match = &fs_map[i];
                break;
            }
        }
        if (match != NULL) {
            break;
        }
    }

    if (match == NULL) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    *apll0_clkSel = (int)I2S_APLL0_CLK_SEL_PLLOUT0;
    *apll1_clkSel = (int)I2S_APLL1_CLK_SEL_PLLOUT1;
    *div_val = (int)match->plldiv;
    if (match->d3_switch == I2S_ACLK_D3_DIV_NOR) {
        *clk_d3_switch = I2S_ACLK_D3_DIV_NOR;
        selector_rc = i2s_map_aclk_sel(match->plldiv, clk_sel);
        if (selector_rc != I2S_OK) {
            return selector_rc;
        }
    } else {
        *clk_d3_switch = I2S_ACLK_D3_DIV_3;
        *clk_sel = I2S_ACLK_SEL_BYPASS;
    }

    uint32_t word_bits = i2s_get_word_bits(cfg->word_size);
    if (word_bits == 0U || cfg->channels == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    uint32_t frame_bits = word_bits * (uint32_t)cfg->channels;
    if (frame_bits == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (cfg->sample_rate == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    uint32_t mclk_ratio = 0U;
    if ((match->mclkrate % cfg->sample_rate) != 0U) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    mclk_ratio = match->mclkrate / cfg->sample_rate;
    if ((mclk_ratio % frame_bits) != 0U) {
        return I2S_ERROR_NOT_SUPPORTED;
    }

    uint32_t divider = mclk_ratio / frame_bits;
    switch (divider) {
        case 1U:   *bit_clk_div = I2S_CLKDIV_DIV1; break;
        case 2U:   *bit_clk_div = I2S_CLKDIV_DIV2; break;
        case 4U:   *bit_clk_div = I2S_CLKDIV_DIV4; break;
        case 8U:   *bit_clk_div = I2S_CLKDIV_DIV8; break;
        case 16U:  *bit_clk_div = I2S_CLKDIV_DIV16; break;
        case 32U:  *bit_clk_div = I2S_CLKDIV_DIV32; break;
        case 64U:  *bit_clk_div = I2S_CLKDIV_DIV64; break;
        case 128U: *bit_clk_div = I2S_CLKDIV_DIV128; break;
        case 256U: *bit_clk_div = I2S_CLKDIV_DIV256; break;
        case 512U: *bit_clk_div = I2S_CLKDIV_DIV512; break;
        case 1024U:*bit_clk_div = I2S_CLKDIV_DIV1024; break;
        default:
            return I2S_ERROR_NOT_SUPPORTED;
    }

    i2s_syna_priv(ctx)->pll_id = match->apll_id;
    i2s_syna_priv(ctx)->mclk_ratio = mclk_ratio;
    return I2S_OK;
}

/**
* \brief Configure the I²S module with the given parameters.
*
* This API performs a full configuration sequence:
* 1. Derives clock parameters from the configuration
* 2. Programs the module clock
* 3. Sets master/slave mode
* 4. Configures bit clock divider
* 5. Applies remaining configuration (format, channels, etc.)
*
* \param ctx        I²S context pointer.
* \param direction  Transfer direction (TX/RX).
* \param cfg        Pointer to configuration structure.
*
* \return I2S_OK on success,
*         error code from underlying configuration steps otherwise.
*
* \note This API should be called when the I²S instance is not running.
*/
i2s_status_en i2s_syna_configure(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                            const i2s_config_t *cfg)
{
    i2s_status_en rc;
    int apll0_clkSel = 0;
    int apll1_clkSel = 0;
    int div_val = 0;
    i2s_aclk_sel_en clk_sel = I2S_ACLK_SEL_BYPASS;
    i2s_aclk_d3_switch_en clk_d3_switch = I2S_ACLK_D3_DIV_NOR;
    i2s_clkdiv_en bit_clk_div = I2S_CLKDIV_DIV1;

    if (cfg == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) ||
        (i2s_syna_priv(ctx)->rx_state == I2S_STATE_RUNNING)) {
        return I2S_ERROR_BUSY;
    }

    rc = i2s_derive_clock_params(ctx, cfg,
                                    &apll0_clkSel, &apll1_clkSel, &div_val,
                                    &clk_sel, &clk_d3_switch, &bit_clk_div);
    if (rc != I2S_OK) {
        return rc;
    }

    rc = i2s_set_clock(ctx, direction, apll0_clkSel, apll1_clkSel,
                        div_val, clk_sel, clk_d3_switch);
    if (rc != I2S_OK) {
        return rc;
    }

    rc = i2s_mode_select(ctx, direction, cfg->clock_mode);
    if (rc != I2S_OK) {
        return rc;
    }

    rc = i2s_config_bit_clock(ctx, direction, cfg->clock_mode, bit_clk_div);
    if (rc != I2S_OK) {
        return rc;
    }

    return i2s_config(ctx, direction, cfg);
}

/**
* \brief Handle RX transfer completion interrupt.
*
* This function manages chunked RX transfers using the memory interface
* (DMA/DHub). It clears the completed transfer, submits the next chunk,
* and signals completion when the full period is received.
*
* Behavior:
* - Clears completed transfer from memory interface
* - Submits next chunk if pending
* - On completion:
*   - Invalidates cache for received buffer
*   - Stops RX
*   - Notifies application via callbacks
*
* \param ctx  I²S context pointer.
*
* \note This function is intended to be called from ISR context.
*
* \warning Must be ISR-safe and non-blocking.
*/
static void i2s_rx_irq_complete(i2s_rt_ctx_t *ctx)
{
    i2s_status_en result;
    void *completed_buf;
    size_t completed_size;
    uint32_t remaining = 0U;
    uint32_t chunk_bytes = 0U;
    uint32_t addr = 0U;

    if ((ctx == NULL) ||
        (i2s_syna_priv(ctx)->mem_if_initialized == false) ||
        (i2s_syna_priv(ctx)->mem_if_ops == NULL)) {
        return;
    }

    if ((i2s_syna_priv(ctx)->rx_state != I2S_STATE_RUNNING) ||
        (i2s_get_mem_channel(ctx, false) < 0)) {
        return;
    }
    if (i2s_syna_priv(ctx)->rx_rt.paused) {
        return;
    }

    result = i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), i2s_get_mem_channel(ctx, false));
    if (result != I2S_OK) {
        i2s_rx_stop_hard(ctx, ctx->instance);
        i2s_syna_priv(ctx)->rx_state = I2S_STATE_ERROR;
        i2s_update_irq(ctx);
        if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
            i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_RX, I2S_EVENT_ERROR, i2s_syna_priv(ctx)->event_user_data);
        }
        return;
    }

    if (i2s_syna_priv(ctx)->rx_rt.period_offset_bytes < i2s_syna_priv(ctx)->rx_rt.period_bytes) {
        remaining = i2s_syna_priv(ctx)->rx_rt.period_bytes - i2s_syna_priv(ctx)->rx_rt.period_offset_bytes;
        chunk_bytes = i2s_syna_priv(ctx)->rx_rt.period_chunk_bytes;
        addr = i2s_syna_priv(ctx)->rx_rt.period_addr + i2s_syna_priv(ctx)->rx_rt.period_offset_bytes;

        if ((chunk_bytes == 0U) || (chunk_bytes > remaining)) {
            chunk_bytes = remaining;
        }

        result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                         i2s_get_mem_channel(ctx, false), addr, chunk_bytes);
        if (result != I2S_OK) {
            i2s_rx_stop_hard(ctx, ctx->instance);
            i2s_syna_priv(ctx)->rx_state = I2S_STATE_ERROR;
            i2s_update_irq(ctx);
            if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
                i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_RX, I2S_EVENT_ERROR,
                                   i2s_syna_priv(ctx)->event_user_data);
            }
            return;
        }

        i2s_syna_priv(ctx)->rx_rt.period_offset_bytes += chunk_bytes;
        return;
    }

    completed_buf = (void *)i2s_syna_priv(ctx)->rx_rt.dma_buf;
    completed_size = (size_t)i2s_syna_priv(ctx)->rx_rt.period_bytes;

    i2s_cache_complete_rx(completed_buf, completed_size);

    i2s_rx_stop_hard(ctx, ctx->instance);
    i2s_syna_priv(ctx)->rx_state = I2S_STATE_READY;
    i2s_update_irq(ctx);

    if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
        i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_RX, I2S_EVENT_RX_COMPLETE,
                           i2s_syna_priv(ctx)->event_user_data);
    }

    if ((i2s_syna_priv(ctx)->buffer_cb_func != NULL) && (completed_buf != NULL) && (completed_size > 0U)) {
        i2s_syna_priv(ctx)->buffer_cb_func(ctx->instance, I2S_DIR_RX, completed_buf, completed_size,
                            i2s_syna_priv(ctx)->buffer_user_data);
    }
}

#if I2S_ENABLE_IRQ_PROFILING
/**
* \brief Log TX IRQ profiling statistics.
*
* Emits rate metrics for TX DHUB/DMA interrupts once per second
* based on accumulated window counters.
*
* \param ctx  Pointer to I²S context structure.
*/
static void i2s_tx_irq_profile_log(i2s_rt_ctx_t *ctx)
{
    TickType_t now;
    TickType_t elapsed_ticks;
    uint32_t elapsed_ms;
    uint32_t cmd_per_sec;
    uint32_t irq_per_sec;
    float irq_per_cmd;

    now = xTaskGetTickCountFromISR();
    elapsed_ticks = now - i2s_syna_priv(ctx)->tx_rate_tick_start;
    if (elapsed_ticks < pdMS_TO_TICKS(1000U)) {
        return;
    }

    elapsed_ms = (uint32_t)elapsed_ticks * portTICK_PERIOD_MS;
    if (elapsed_ms == 0U) {
        elapsed_ms = 1U;
    }

    cmd_per_sec = (i2s_syna_priv(ctx)->tx_cmd_submitted_window * 1000U) / elapsed_ms;
    irq_per_sec = (i2s_syna_priv(ctx)->tx_irq_window * 1000U) / elapsed_ms;
    irq_per_cmd = (i2s_syna_priv(ctx)->tx_cmd_submitted_window == 0U) ? 0.0f :
                    ((float)i2s_syna_priv(ctx)->tx_irq_window / (float)i2s_syna_priv(ctx)->tx_cmd_submitted_window);

    LOG_INFO(LOG_MOD_I2S,
                "[I2S][DHUB_RATE] cmd/s=%lu irq/s=%lu irq_per_cmd=%.3f window_ms=%lu expected_irq/s=%lu\n",
                cmd_per_sec, irq_per_sec, irq_per_cmd, elapsed_ms, i2s_syna_priv(ctx)->tx_expected_irq_per_sec);

    i2s_syna_priv(ctx)->tx_rate_tick_start = now;
    i2s_syna_priv(ctx)->tx_cmd_submitted_window = 0U;
    i2s_syna_priv(ctx)->tx_irq_window = 0U;
}
#endif

/**
* \brief Handle TX transfer completion interrupt.
*
* This ISR routine processes completed TX chunks from the memory interface
* (DMA/DHub), submits the next chunk, and signals period completion.
*
* Behavior:
* - Clears completed transfer
* - Submits next chunk if data remains
* - On period completion:
*   - Notifies application via callbacks
*   - Handles repeat logic
*   - Optionally pre-queues next buffer for continuous streaming
*
* \param ctx  I²S context pointer.
*
* \note This function is intended to be called from ISR context.
*
* \warning Must be non-blocking and ISR-safe.
*/
static void i2s_tx_irq_complete(i2s_rt_ctx_t *ctx)
{
    i2s_status_en result;
    bool period_done = false;
    uint32_t remaining = 0U;
    uint32_t chunk_bytes = 0U;
    uint32_t addr = 0U;
    bool pool_active = false;
    uint8_t completed_index = 0U;
    uint8_t next_index = 0U;
    uint8_t prequeue_index = 0U;
    uint8_t *pool_base = NULL;
    uint32_t prequeue_addr = 0U;
#if I2S_ENABLE_IRQ_PROFILING
    uint32_t chunk_frames = 0U;
#endif

    if ((ctx == NULL) ||
        (i2s_syna_priv(ctx)->mem_if_initialized == false) ||
        (i2s_syna_priv(ctx)->mem_if_ops == NULL)) {
        return;
    }

    if ((i2s_syna_priv(ctx)->tx_state != I2S_STATE_RUNNING) ||
        (i2s_get_mem_channel(ctx, true) < 0)) {
        return;
    }
    if (i2s_syna_priv(ctx)->tx_rt.paused) {
        return;
    }

    result = i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), i2s_get_mem_channel(ctx, true));
    if (result != I2S_OK) {
        i2s_tx_stop_hard(ctx, ctx->instance, I2S_STATE_ERROR);
        if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
            i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_TX, I2S_EVENT_ERROR, i2s_syna_priv(ctx)->event_user_data);
        }
        return;
    }


#if I2S_ENABLE_IRQ_PROFILING
    i2s_syna_priv(ctx)->tx_irq_total++;
    i2s_syna_priv(ctx)->tx_irq_window++;
#endif
    if (i2s_syna_priv(ctx)->tx_rt.period_offset_bytes < i2s_syna_priv(ctx)->tx_rt.period_bytes) {
        remaining = i2s_syna_priv(ctx)->tx_rt.period_bytes - i2s_syna_priv(ctx)->tx_rt.period_offset_bytes;
        chunk_bytes = i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes;
        if (chunk_bytes == 0U || chunk_bytes > remaining) {
            chunk_bytes = remaining;
        }

        addr = i2s_syna_priv(ctx)->tx_rt.period_addr + i2s_syna_priv(ctx)->tx_rt.period_offset_bytes;
        result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                         i2s_get_mem_channel(ctx, true), addr, chunk_bytes);
        if (result != I2S_OK) {
            LOG_ERROR(LOG_MOD_I2S, "[TX][IRQ] submit fail resched idx=%u err=%d repeat=%d off=%lu chunk=%lu",
                      (unsigned int)i2s_syna_priv(ctx)->tx_rt.pool_next_idx,
                      (int)result,
                      (int)i2s_syna_priv(ctx)->tx_rt.repeat_remaining,
                      (unsigned long)i2s_syna_priv(ctx)->tx_rt.period_offset_bytes,
                      (unsigned long)i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes);
            i2s_tx_stop_hard(ctx, ctx->instance, I2S_STATE_READY);
            i2s_update_irq(ctx);
            if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
                i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_TX, I2S_EVENT_ERROR,
                                   i2s_syna_priv(ctx)->event_user_data);
            }
            return;
        }

        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes += chunk_bytes;
    } else {
        period_done = true;
    }

    if (period_done) {
        pool_active = (i2s_syna_priv(ctx)->tx_cfg.num_blocks > 0U);
        if (pool_active) {
            completed_index = i2s_syna_priv(ctx)->tx_rt.pool_next_idx;
            pool_base = i2s_get_tx_pool_base(ctx->instance);
            if (pool_base != NULL) {
                i2s_syna_priv(ctx)->tx_rt.dma_buf = (uint32_t *)(uintptr_t)(pool_base +
                                   ((uint32_t)completed_index * i2s_syna_priv(ctx)->tx_cfg.block_size_bytes));
            }
        }

        if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
            i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_TX, I2S_EVENT_TX_COMPLETE,
                               i2s_syna_priv(ctx)->event_user_data);
        }

        if (i2s_syna_priv(ctx)->buffer_cb_func != NULL) {
            i2s_syna_priv(ctx)->buffer_cb_func(ctx->instance, I2S_DIR_TX, i2s_syna_priv(ctx)->tx_rt.dma_buf,
                                (size_t)i2s_syna_priv(ctx)->tx_rt.period_bytes, i2s_syna_priv(ctx)->buffer_user_data);
        }

        if (i2s_syna_priv(ctx)->tx_rt.repeat_remaining == 0) {
            i2s_tx_stop_hard(ctx, ctx->instance, I2S_STATE_READY);
            i2s_tx_fifo_flush(ctx, ctx->module_idx);
            i2s_update_irq(ctx);
            return;
        }

        if (i2s_syna_priv(ctx)->tx_rt.repeat_remaining > 0) {
            i2s_syna_priv(ctx)->tx_rt.repeat_remaining--;
        }
        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
        if (pool_active) {
            next_index = (uint8_t)((completed_index + 1U) % i2s_syna_priv(ctx)->tx_cfg.num_blocks);
            /* Pre-queue the block two steps ahead so DHUB never idles between commands.
             * For a 2-block pool this equals completed_index (re-submit the same block). */
            prequeue_index = (uint8_t)((completed_index + 2U) % i2s_syna_priv(ctx)->tx_cfg.num_blocks);
            pool_base = i2s_get_tx_pool_base(ctx->instance);
            if (pool_base == NULL) {
                result = I2S_ERROR_INVALID_PARAM;
            } else {
                prequeue_addr = i2s_dma_mcu_to_soc((uintptr_t)pool_base) +
                                ((uint32_t)prequeue_index * i2s_syna_priv(ctx)->tx_cfg.block_size_bytes);
                i2s_cache_clean_tx((void *)(uintptr_t)(pool_base +
                                  ((uint32_t)prequeue_index * i2s_syna_priv(ctx)->tx_cfg.block_size_bytes)),
                                   i2s_syna_priv(ctx)->tx_cfg.block_size_bytes);
                result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                                 i2s_get_mem_channel(ctx, true),
                                                 prequeue_addr,
                                                 i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes);
                if (result == I2S_OK) {
                    i2s_syna_priv(ctx)->tx_rt.period_addr = prequeue_addr;
                    i2s_syna_priv(ctx)->tx_rt.pool_next_idx = next_index;
                    i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes;
                }
            }
        } else {
            result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                             i2s_get_mem_channel(ctx, true),
                                             i2s_syna_priv(ctx)->tx_rt.period_addr,
                                             i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes);
        }
        if (result != I2S_OK) {
            i2s_tx_stop_hard(ctx, ctx->instance, I2S_STATE_READY);
            i2s_update_irq(ctx);
            if (i2s_syna_priv(ctx)->event_cb_func != NULL) {
                i2s_syna_priv(ctx)->event_cb_func(ctx->instance, I2S_DIR_TX, I2S_EVENT_ERROR,
                                   i2s_syna_priv(ctx)->event_user_data);
            }
            return;
        }

        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes;
    }
#if I2S_ENABLE_IRQ_PROFILING
    i2s_syna_priv(ctx)->tx_cmd_submitted_total++;
    i2s_syna_priv(ctx)->tx_cmd_submitted_window++;
    i2s_tx_irq_profile_log(ctx);
#endif
}

/**
* \brief Shared IRQ handler for I²S TX and RX completion.
*
* Handles backend completion interrupts for the active memory interface
* (DHUB or DMA). Determines whether TX and/or RX channels triggered and
* dispatches the corresponding completion handlers.
*
* Behavior:
* - Checks interrupt status for both TX and RX channels
* - Calls TX handler (if not in polling mode)
* - Calls RX handler if pending
*
* \param ctx  I²S context pointer.
*
* \note TX and RX interrupts may occur simultaneously and are handled independently.
*/
static void i2s_syna_irq_complete(i2s_rt_ctx_t *ctx)
{
    void *backend = NULL;
    int tx_ch = -1;
    int rx_ch = -1;
    bool tx_pending = false;
    bool rx_pending = false;
    if (ctx == NULL) {
        return;
    }
    if (i2s_syna_priv(ctx)->mem_if_initialized == false) {
        return;
    }
    if ((i2s_syna_priv(ctx)->mem_if_ops == NULL) || (i2s_syna_priv(ctx)->mem_if_ops->get_channel == NULL) ||
        (i2s_syna_priv(ctx)->mem_if_ops->intr_status == NULL)) {
        return;
    }
    backend = i2s_get_mem_backend(ctx);
    if (backend == NULL) {
        return;
    }

    /*
     * Even with a single active instance, TX and RX completion can overlap.
     * Service whichever direction asserted instead of assuming one side only.
     */
    if (i2s_soc_is_tx_instance(ctx->instance)) {
        tx_ch = i2s_syna_priv(ctx)->mem_if_ops->get_channel(backend, true);
    }
    if (i2s_soc_is_rx_instance(ctx->instance)) {
        rx_ch = i2s_syna_priv(ctx)->mem_if_ops->get_channel(backend, false);
    }

    tx_pending = (tx_ch >= 0) &&
        (i2s_syna_priv(ctx)->mem_if_ops->intr_status(backend, tx_ch) != 0);
    rx_pending = (rx_ch >= 0) &&
        (i2s_syna_priv(ctx)->mem_if_ops->intr_status(backend, rx_ch) != 0);

    if (!tx_pending && !rx_pending) {
        return;
    }

    /* Handle TX only if we are not in polling mode for TX. */
    if (tx_pending) {
        i2s_tx_irq_complete(ctx);
    }

    if (rx_pending) {
        i2s_rx_irq_complete(ctx);
    }
}

/**
* \brief Set FIFO depth for I²S TX or RX path.
*
* Updates the software-configured FIFO depth used for transfer tuning.
*
* \param ctx          I²S context pointer.
* \param direction    Transfer direction (TX/RX).
* \param depth_words  FIFO depth in words.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if inputs are invalid,
*         I2S_ERROR_INVALID_STATE if the direction is running or stopping.
*
* \note This API updates only the driver context and does not directly
*       program hardware registers.
*/
i2s_status_en i2s_syna_set_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                    uint32_t depth_words)
{
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (depth_words == 0U) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        if ((i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) ||
            (i2s_syna_priv(ctx)->tx_state == I2S_STATE_STOPPING)) {
            return I2S_ERROR_INVALID_STATE;
        }
        ctx->tx_fifo_depth = depth_words;
        return I2S_OK;
    }

    if (direction == I2S_DIR_RX) {
        if ((i2s_syna_priv(ctx)->rx_state == I2S_STATE_RUNNING) ||
            (i2s_syna_priv(ctx)->rx_state == I2S_STATE_STOPPING)) {
            return I2S_ERROR_INVALID_STATE;
        }
        ctx->rx_fifo_depth = depth_words;
        return I2S_OK;
    }

    return I2S_ERROR_INVALID_PARAM;
}

/**
* \brief Get configured FIFO depth for I²S TX or RX path.
*
* Retrieves the FIFO depth from the driver context.
*
* \param ctx       I²S context pointer.
* \param direction Transfer direction (TX/RX).
* \param depth     Output pointer to store FIFO depth.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM if inputs are invalid,
*         I2S_ERROR_NOT_SUPPORTED if FIFO depth is not configured.
*/
i2s_status_en i2s_syna_get_fifo_depth(i2s_rt_ctx_t *ctx, i2s_direction_en direction,
                                 uint32_t *depth)
{
    if ((ctx == NULL) || (depth == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        if (ctx->tx_fifo_depth == 0U) {
            return I2S_ERROR_NOT_SUPPORTED;
        }
        *depth = ctx->tx_fifo_depth;
        return I2S_OK;
    }

    if (direction == I2S_DIR_RX) {
        if (ctx->rx_fifo_depth == 0U) {
            return I2S_ERROR_NOT_SUPPORTED;
        }
        *depth = ctx->rx_fifo_depth;
        return I2S_OK;
    }

    return I2S_ERROR_INVALID_PARAM;
}

/**
 * \brief Write data (asynchronous, buffered copy).
 *
* In app-managed mode, the provided buffer must be exactly one full period
* (block size). The TX DMA uses the caller buffer directly for that submitted
* period. The caller must trigger TX start separately via i2s_trigger().
* During streaming, this API can be used from the buffer callback to resubmit
* a full period.
*
* In driver-managed mode (num_blocks > 0), if a buffer is provided it is
* replicated across the entire TX pool; if NULL, the pool is zero-filled.
 *
 * \param ctx           I2S context pointer.
* \param buffer        Pointer to source buffer
* \param size          Number of bytes in buffer. App-managed TX expects
*                      32-bit aligned payload sizing.
 *
 * \return              I2S_OK on success, negative error code otherwise
 * \retval I2S_OK                   Buffer queued successfully
 * \retval I2S_ERROR_INVALID_PARAM  Invalid parameter
 * \retval I2S_ERROR_INVALID_STATE  Not in READY or RUNNING state
 * \retval I2S_ERROR_NOT_READY      Memory interface is not initialized
 */
i2s_status_en i2s_syna_write_async(i2s_rt_ctx_t *ctx, const void *buffer, size_t size)
{
    bool driver_managed;
    uint32_t period_bytes = 0U;
    uint32_t frame_bytes = 0U;
    uint8_t *pool_base = NULL;
    uint32_t total_pool_bytes = 0U;
    uint32_t dst_words_total = 0U;
    uint32_t src_words = 0U;
    uint32_t src_idx = 0U;
    uint32_t dst_idx = 0U;
    uint32_t *dst = NULL;
    uint32_t period_words = 0U;
    uint32_t tx_buf_words = 0U;
    uintptr_t mcu_addr = 0U;
    uint32_t soc_addr = 0U;
    uint32_t chunk_bytes = 0U;
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    driver_managed = (i2s_syna_priv(ctx)->tx_cfg.num_blocks > 0U);
    if (!driver_managed) {
        if ((buffer == NULL) || (size == 0U)) {
            return I2S_ERROR_INVALID_PARAM;
        }
    } else {
        if (i2s_syna_priv(ctx)->tx_cfg.block_size_bytes == 0U) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if (buffer == NULL) {
            if (size != 0U) {
                return I2S_ERROR_INVALID_PARAM;
            }
        } else {
            if ((size == 0U) || (size > i2s_syna_priv(ctx)->tx_cfg.block_size_bytes) ||
                ((size % sizeof(uint32_t)) != 0U)) {
                return I2S_ERROR_INVALID_PARAM;
            }
        }
    }

    if ((i2s_syna_priv(ctx)->mem_if_initialized == false) || (i2s_syna_priv(ctx)->mem_if_ops == NULL)) {
        return I2S_ERROR_NOT_READY;
    }

    if (i2s_syna_priv(ctx)->tx_state != I2S_STATE_READY) {
        if (!driver_managed && (i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING)) {
            /* allow one pending buffer in app-managed mode */
        } else {
            return I2S_ERROR_INVALID_STATE;
        }
    }

    period_bytes = i2s_syna_priv(ctx)->tx_cfg.period_frames *
                   i2s_syna_priv(ctx)->tx_cfg.num_of_channels *
                   i2s_syna_priv(ctx)->tx_cfg.bytes_per_sample;
    if (period_bytes == 0U) {
        return I2S_ERROR_INVALID_STATE;
    }

    if (driver_managed) {
        frame_bytes = i2s_syna_priv(ctx)->tx_cfg.bytes_per_sample *
                      i2s_syna_priv(ctx)->tx_cfg.num_of_channels;
        if (frame_bytes == 0U) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if ((i2s_syna_priv(ctx)->tx_cfg.block_size_bytes % frame_bytes) != 0U) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if ((buffer != NULL) && ((size % frame_bytes) != 0U)) {
            return I2S_ERROR_INVALID_PARAM;
        }

        period_bytes = i2s_syna_priv(ctx)->tx_cfg.block_size_bytes;
        pool_base = i2s_get_tx_pool_base(ctx->instance);
        total_pool_bytes = i2s_syna_priv(ctx)->tx_cfg.block_size_bytes *
                           i2s_syna_priv(ctx)->tx_cfg.num_blocks;
        if ((pool_base == NULL) || (total_pool_bytes == 0U)) {
            return I2S_ERROR_INVALID_PARAM;
        }

        if (buffer != NULL && size > 0U) {
            dst_words_total = total_pool_bytes / sizeof(uint32_t);
            src_words = (uint32_t)(size / sizeof(uint32_t));
            if (src_words == 0U) {
                return I2S_ERROR_INVALID_PARAM;
            }
            if (size > total_pool_bytes) {
                return I2S_ERROR_INVALID_PARAM;
            }
            dst = (uint32_t *)(uintptr_t)pool_base;
            dst_idx = 0U;
            while (dst_idx < dst_words_total) {
                for (src_idx = 0U;
                     (src_idx < src_words) && (dst_idx < dst_words_total);
                     src_idx++) {
                    dst[dst_idx++] = ((const uint32_t *)buffer)[src_idx];
                }
            }
        } else {
            memset(pool_base, 0, total_pool_bytes);
        }

        i2s_cache_clean_tx((void *)pool_base, total_pool_bytes);

        i2s_syna_priv(ctx)->tx_rt.pool_next_idx = 0U;
        i2s_syna_priv(ctx)->tx_rt.dma_buf = (uint32_t *)(uintptr_t)pool_base;
        i2s_syna_priv(ctx)->tx_rt.period_addr = i2s_dma_mcu_to_soc((uintptr_t)pool_base);
        i2s_syna_priv(ctx)->tx_rt.period_bytes = period_bytes;
        i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes = period_bytes;
        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
    } else {
        if ((size == 0U) || ((size % sizeof(uint32_t)) != 0U)) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if (i2s_syna_priv(ctx)->tx_cfg.block_size_bytes == 0U) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if (size != i2s_syna_priv(ctx)->tx_cfg.block_size_bytes) {
            return I2S_ERROR_INVALID_PARAM;
        }
        if (i2s_syna_priv(ctx)->tx_cfg.block_size_bytes > I2S_TX_POOL_BLOCK_BYTES) {
            return I2S_ERROR_INVALID_PARAM;
        }

        period_bytes = i2s_syna_priv(ctx)->tx_cfg.block_size_bytes;
        period_words = period_bytes / sizeof(uint32_t);
        tx_buf_words = (uint32_t)(size / sizeof(uint32_t));
        if ((period_words == 0U) || (tx_buf_words == 0U)) {
            return I2S_ERROR_INVALID_PARAM;
        }

        dst = (uint32_t *)(uintptr_t)buffer;
        i2s_cache_clean_tx((void *)dst, period_bytes);

        mcu_addr = (uintptr_t)dst;
        soc_addr = i2s_dma_mcu_to_soc(mcu_addr);

        if (i2s_syna_priv(ctx)->tx_state == I2S_STATE_RUNNING) {
            i2s_syna_priv(ctx)->tx_rt.dma_buf = dst;
            i2s_syna_priv(ctx)->tx_rt.period_addr = soc_addr;
            i2s_syna_priv(ctx)->tx_rt.period_bytes = period_bytes;
            i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes = period_bytes;
            i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
            /* Mark one more period ready so TX continues if app refills in callback. */
            i2s_syna_priv(ctx)->tx_rt.repeat_remaining = 1;
            return I2S_OK;
        }

        LOG_DEBUG(LOG_MOD_I2S,
                    "[I2S][APP_TX] soc_addr=0x%08lx bytes=%lu\n",
                    (unsigned long)soc_addr, (unsigned long)period_bytes);

        chunk_bytes = period_bytes;

        i2s_syna_priv(ctx)->tx_rt.dma_buf = dst;
        i2s_syna_priv(ctx)->tx_rt.period_addr = soc_addr;
        i2s_syna_priv(ctx)->tx_rt.period_bytes = period_bytes;
        i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes = chunk_bytes;
        i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = 0U;
    }

    return I2S_OK;
}

/**
* \brief Start asynchronous RX transfer using DMA/DHub.
*
* Prepares the RX path, configures chunking, and submits the first
* DMA transfer. Completion is handled via IRQ.
*
* \param ctx      I²S context pointer (MIC only).
* \param buffer    Destination buffer.
* \param size      Transfer size in bytes (must be 4-byte aligned).
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM on invalid input,
*         I2S_ERROR_NOT_READY if memory interface is not initialized,
*         I2S_ERROR_INVALID_STATE if RX is not in READY state.
*
* \note This API primes the memory interface immediately. Hardware starts
*       consuming data only after TRIGGER_START.
* \note The RX prefill pattern is predictable only for the 32-bit word sizing
*       enforced by this API. Ensure the buffer is naturally aligned for DMA.
*/
i2s_status_en i2s_syna_read_async(i2s_rt_ctx_t *ctx, void *buffer, size_t size)
{
    i2s_status_en result;
    int channel;
    uint32_t chunk_bytes;
    uint32_t frame_bytes;
    uint32_t chunk_words;
    uint32_t rx_port;
    uint32_t soc_addr;

    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (!i2s_soc_is_rx_instance(ctx->instance)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((buffer == NULL) || (size == 0U) || ((size % sizeof(uint32_t)) != 0U)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((i2s_syna_priv(ctx)->mem_if_initialized == false) || (i2s_syna_priv(ctx)->mem_if_ops == NULL) ||
        (i2s_syna_priv(ctx)->mem_if_ops->submit == NULL) || (i2s_syna_priv(ctx)->mem_if_ops->clear == NULL) ||
        (i2s_syna_priv(ctx)->mem_if_ops->get_channel == NULL)) {
        return I2S_ERROR_NOT_READY;
    }

    if (i2s_syna_priv(ctx)->rx_state != I2S_STATE_READY) {
        return I2S_ERROR_INVALID_STATE;
    }

    channel = i2s_syna_priv(ctx)->mem_if_ops->get_channel(i2s_get_mem_backend(ctx), false);
    if (channel < 0) {
        return I2S_ERROR_NOT_READY;
    }

    rx_port = RXPORT(ctx->base, ctx->module_idx);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ENABLE, 0u);
    RXPORT(ctx->base, ctx->module_idx) = rx_port;

    i2s_rx_set_samp_ctrl(ctx, ctx->instance, true);

    result = i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), channel);
    if (result != I2S_OK) {
        i2s_rx_set_samp_ctrl(ctx, ctx->instance, false);
        return result;
    }

    i2s_fill_pattern32(buffer, size, I2S_RX_PREFILL_WORD);
    i2s_cache_prep_rx(buffer, size);

    chunk_bytes = (uint32_t)size;
    if (i2s_syna_priv(ctx)->rx_cfg.block_size_bytes != 0U) {
        frame_bytes = i2s_syna_priv(ctx)->rx_cfg.bytes_per_sample *
                      i2s_syna_priv(ctx)->rx_cfg.num_of_channels;
        if ((frame_bytes == 0U) || (i2s_syna_priv(ctx)->rx_cfg.block_size_bytes > size) ||
            ((i2s_syna_priv(ctx)->rx_cfg.block_size_bytes % frame_bytes) != 0U)) {
            i2s_rx_set_samp_ctrl(ctx, ctx->instance, false);
            return I2S_ERROR_INVALID_PARAM;
        }
        chunk_bytes = i2s_syna_priv(ctx)->rx_cfg.block_size_bytes;
    } else {
        chunk_words = (uint32_t)size / sizeof(uint32_t);
        if ((ctx->rx_fifo_depth != 0U) && (ctx->rx_fifo_depth < chunk_words)) {
            chunk_words = ctx->rx_fifo_depth;
        }
        chunk_bytes = chunk_words * sizeof(uint32_t);
    }

    soc_addr = i2s_dma_mcu_to_soc((uintptr_t)buffer);

    result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx), channel, soc_addr, chunk_bytes);
    if (result != I2S_OK) {
        i2s_rx_set_samp_ctrl(ctx, ctx->instance, false);
        return result;
    }

    i2s_syna_priv(ctx)->rx_rt.dma_buf = (uint32_t *)buffer;
    i2s_set_mem_channel(ctx, false, channel);
    i2s_syna_priv(ctx)->rx_rt.period_addr = soc_addr;
    i2s_syna_priv(ctx)->rx_rt.period_bytes = (uint32_t)size;
    i2s_syna_priv(ctx)->rx_rt.period_chunk_bytes = chunk_bytes;
    i2s_syna_priv(ctx)->rx_rt.period_offset_bytes = chunk_bytes;

    return I2S_OK;
}

/**
 * \brief Trigger the I²S TX hardware data path.
 *
 * Configures and enables the transmit (TX) audio pipeline for the specified
 * I²S instance. This includes programming the SEC port, setting up sample
 * request signals, configuring APRKT (audio packet size), enabling FIFO,
 * and finally triggering the transmission.
 *
 * \param ctx        Pointer to I²S driver context.
* \param module_id  I²S TX module identifier (I2S1_TX/I2S2_TX/I2S3_TX).
 *
 * \note This function assumes that DMA/memory interface has already been
 *       configured and initial data has been queued before invocation.
 */
static void i2s_tx_trigger_hw(i2s_rt_ctx_t *ctx, i2s_instance_en module_id)
{
    uint32_t secPortreg = 0U;
    uint32_t req_val = 0U;
    uint32_t regAprkt = 0U;
    uint32_t aud_reg = 0U;
    uint32_t module_idx_u32 = i2s_soc_get_module_idx(module_id);

    if ((ctx == NULL) || !i2s_soc_is_tx_instance(module_id) || (module_idx_u32 >= 3U)) {
        return;
    }

    int module_idx = (int)module_idx_u32;

    secPortreg = SECPORT(ctx->base, module_idx);
    secPortreg = i2s_secport_build_runtime(secPortreg, false, false);

    req_val = SAMPINFO_REQ(ctx->base);

    i2s_tx_prime_audio_path(ctx);

    secPortreg = i2s_secport_build_runtime(secPortreg, false, true);
    regAprkt = I2S_REG_FIELD_UPDATE(regAprkt, AIO_SEC_APRKT, VAL, 64u);

    switch (module_idx_u32) {
        case 0U:
            req_val = I2S_REG_FIELD_UPDATE(req_val, AIO_SAMPINFO_REQ, I2STX1, 1u);
            break;
        case 1U:
            req_val = I2S_REG_FIELD_UPDATE(req_val, AIO_SAMPINFO_REQ, I2STX2, 1u);
            break;
        case 2U:
            req_val = I2S_REG_FIELD_UPDATE(req_val, AIO_SAMPINFO_REQ, I2STX3, 1u);
            break;
        default:
            return;
    }

    SAMPINFO_REQ(ctx->base) = req_val;

    /* Step A: Write APRKT_VAL register */
    APRKT_SEC(ctx->base, module_idx) = regAprkt;

    /* Step B: Enable the TX port with a clean runtime state. */
    secPortreg = i2s_secport_build_runtime(secPortreg, true, true);
    SECPORT(ctx->base, module_idx) = secPortreg;

    aud_reg = TSD0_SEC_CTRL(ctx->base, module_idx);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_TXEN, 1u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, ENABLE, 1u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, MUTE, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, DEBUGEN, 0u);
    TSD0_SEC_CTRL(ctx->base, module_idx) = aud_reg;

    /* Step C: Write APRKT_EN.SEC* = 1 to actually trigger TX (guide Section 2.13) */
    i2s_tx_set_aprkt_en(ctx, module_id, true);
}

/**
 * \brief Trigger the I²S RX hardware data path.
 *
 * Configures and enables the receive (RX) audio pipeline for the specified
 * I²S instance. This includes enabling the audio channel, configuring sample
 * control and request signals, setting up APRKT (audio packet size), and
 * enabling the RX port to start receiving data.
 *
 * \param ctx        Pointer to I²S driver context.
 * \param module_id  I²S module identifier (MIC instance only).
 *
 * \note This function assumes that DMA/memory interface has already been
 *       configured and a destination buffer has been submitted.
 */
static void i2s_rx_trigger_hw(i2s_rt_ctx_t *ctx, i2s_instance_en module_id)
{
    uint32_t rx_port = 0U;
    uint32_t aud_reg = 0U;
    uint32_t aprkt = 0U;

    if ((ctx == NULL) || !i2s_soc_is_rx_instance(module_id)) {
        return;
    }

    aud_reg = RSD0_CTRL(ctx->base, ctx->module_idx);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, ENABLE, 1u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, MUTE, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, DEBUGEN, 0u);
    aud_reg = I2S_REG_FIELD_UPDATE(aud_reg, AIO_AUDCH_CTRL, FIFO_TXEN, 1u);
    RSD0_CTRL(ctx->base, ctx->module_idx) = aud_reg;

    i2s_rx_set_samp_ctrl(ctx, module_id, true);
    i2s_rx_set_samp_req(ctx, module_id, true);

    aprkt = APRKT_MIC(ctx->base, ctx->module_idx);
    aprkt = I2S_REG_FIELD_UPDATE(aprkt, AIO_MIC_APRKT, VAL, 64u);
    APRKT_MIC(ctx->base, ctx->module_idx) = aprkt;

    rx_port = RXPORT(ctx->base, ctx->module_idx);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, MODE,
                                   i2s_rx_mode_to_hw(i2s_syna_priv(ctx)->rx_cfg.clock_mode));
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ILB, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ON, 1u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ABSO, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_RELA, 0u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, APRKT_ASAP, 1u);
    rx_port = I2S_REG_FIELD_UPDATE(rx_port, AIO_MIC_RXPORT, ENABLE, 1u);
    RXPORT(ctx->base, ctx->module_idx) = rx_port;

    i2s_rx_set_aprkt_en(ctx, module_id, true);
}

/**
 * \brief Send trigger command.
 *
 * Controls stream operation by sending trigger commands. Commands include
 * START, STOP, PAUSE, RESUME, and PREPARE. State transitions
 * depend on the current state and the command issued.
 *
* \param ctx           I2S context pointer.
* \param module_id     I2S module identifier.
 * \param cmd           Trigger command (::i2s_trigger_cmd_en)
 *
 * \return              I2S_OK on success, negative error code otherwise
 * \retval I2S_OK                   Operation successful
 * \retval I2S_ERROR_INVALID_PARAM  Invalid parameter
 * \retval I2S_ERROR_INVALID_STATE  Command not valid in current state
 * \retval I2S_ERROR_NOT_SUPPORTED  Direction not supported
 */
static i2s_status_en i2s_trigger_tx(i2s_rt_ctx_t *ctx, i2s_instance_en module_id,
                                    i2s_trigger_cmd_en cmd)
{
    int channel = -1;
    int module_idx = 0;
    uint32_t secport_reg = 0U;
    uint32_t samp_ctrl = 0U;
    i2s_status_en result = I2S_OK;

    switch (cmd) {
        case I2S_TRIGGER_START:
            if (i2s_syna_priv(ctx)->tx_state != I2S_STATE_READY) {
                return I2S_ERROR_INVALID_STATE;
            }
            if ((i2s_syna_priv(ctx)->mem_if_initialized == false) || (i2s_syna_priv(ctx)->mem_if_ops == NULL) ||
                (i2s_syna_priv(ctx)->mem_if_ops->submit == NULL) || (i2s_syna_priv(ctx)->mem_if_ops->clear == NULL) ||
                (i2s_syna_priv(ctx)->mem_if_ops->get_channel == NULL)) {
                return I2S_ERROR_NOT_READY;
            }
            if ((i2s_syna_priv(ctx)->tx_rt.period_bytes == 0U) || (i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes == 0U) ||
                (i2s_syna_priv(ctx)->tx_rt.period_addr == 0U)) {
                return I2S_ERROR_INVALID_STATE;
            }

            channel = i2s_syna_priv(ctx)->mem_if_ops->get_channel(i2s_get_mem_backend(ctx), true);
            if (channel < 0) {
                return I2S_ERROR_NOT_READY;
            }

            module_idx = (int)i2s_soc_get_module_idx(module_id);
            if (module_idx >= 3) {
                return I2S_ERROR_INVALID_PARAM;
            }

            secport_reg = SECPORT(ctx->base, module_idx);
            secport_reg = I2S_REG_FIELD_UPDATE(secport_reg, AIO_SEC_SECPORT, ENABLE, 0u);
            SECPORT(ctx->base, module_idx) = secport_reg;

            samp_ctrl = SAMP_CTRL(ctx->base);
            if (module_idx == 0) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX1, 1u);
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX1, 0u);
            } else if (module_idx == 1) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX2, 1u);
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX2, 0u);
            } else if (module_idx == 2) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, EN_I2STX3, 1u);
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX3, 0u);
            }

            SAMP_CTRL(ctx->base) = samp_ctrl;

            secport_reg = SECPORT(ctx->base, module_idx);
            secport_reg = I2S_REG_FIELD_UPDATE(secport_reg, AIO_SEC_SECPORT,
                FIFO_CG_ON, (i2s_syna_priv(ctx)->tx_cfg.bit_clock_gated) ? 1U : 0U);
            SECPORT(ctx->base, module_idx) = secport_reg;

            i2s_tx_fifo_flush(ctx, module_idx);

            result = i2s_syna_priv(ctx)->mem_if_ops->clear(i2s_get_mem_backend(ctx), channel);
            if (result != I2S_OK) {
                return result;
            }

            if (i2s_syna_priv(ctx)->tx_cfg.num_blocks > 0U) {
                /* Driver-managed TX is intended for continuous streaming.
                * Keep replaying indefinitely unless the application explicitly
                * set a finite repeat count before start. */
                i2s_syna_priv(ctx)->tx_rt.repeat_remaining = -1;
            } else {
                /* App-managed mode: allow streaming only when app refills via callback. */
                i2s_syna_priv(ctx)->tx_rt.repeat_remaining = 0;
            }

            result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                             channel,
                                             i2s_syna_priv(ctx)->tx_rt.period_addr,
                                             i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes);
            if (result != I2S_OK) {
                return result;
            }

            /* Pre-queue the next block so DHUB chains commands with no idle gap. */
            if (i2s_syna_priv(ctx)->tx_cfg.num_blocks >= 2U) {
                uint8_t *pool_base = i2s_get_tx_pool_base(module_id);
                if (pool_base != NULL) {
                    uint32_t prequeue_addr = i2s_dma_mcu_to_soc((uintptr_t)pool_base) +
                                             (1U * i2s_syna_priv(ctx)->tx_cfg.block_size_bytes);
                    i2s_cache_clean_tx((void *)(uintptr_t)(pool_base + (1U * i2s_syna_priv(ctx)->tx_cfg.block_size_bytes)),
                                       i2s_syna_priv(ctx)->tx_cfg.block_size_bytes);
                    result = i2s_syna_priv(ctx)->mem_if_ops->submit(i2s_get_mem_backend(ctx),
                                                     channel,
                                                     prequeue_addr,
                                                     i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes);
                    if (result != I2S_OK) {
                        return result;
                    }
                }
            }

            i2s_set_mem_channel(ctx, true, channel);
            i2s_syna_priv(ctx)->tx_rt.period_offset_bytes = i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes;
            i2s_tx_trigger_hw(ctx, module_id);
            i2s_syna_priv(ctx)->tx_state = I2S_STATE_RUNNING;
            i2s_update_irq(ctx);
#if I2S_ENABLE_IRQ_PROFILING
            i2s_syna_priv(ctx)->tx_cmd_submitted_total = 1U;
            i2s_syna_priv(ctx)->tx_irq_total = 0U;
            i2s_syna_priv(ctx)->tx_cmd_submitted_window = 1U;
            i2s_syna_priv(ctx)->tx_irq_window = 0U;
            i2s_syna_priv(ctx)->tx_rate_tick_start = xTaskGetTickCount();
            uint32_t chunk_frames = 0U;
            if ((i2s_syna_priv(ctx)->tx_cfg.bytes_per_sample > 0U) &&
                (i2s_syna_priv(ctx)->tx_cfg.num_of_channels > 0U)) {
                chunk_frames = i2s_syna_priv(ctx)->tx_rt.period_chunk_bytes /
                                (i2s_syna_priv(ctx)->tx_cfg.bytes_per_sample *
                                 i2s_syna_priv(ctx)->tx_cfg.num_of_channels);
            }
            i2s_syna_priv(ctx)->tx_expected_irq_per_sec = (chunk_frames > 0U) ?
                (i2s_syna_priv(ctx)->tx_cfg.sample_rate / chunk_frames) : 0U;

            LOG_INFO(LOG_MOD_I2S,
                        "[I2S][DHUB_RATE] start: period_frames=%lu expected_irq/s=%lu repeat=%d\n",
                        i2s_syna_priv(ctx)->tx_cfg.period_frames,
                        i2s_syna_priv(ctx)->tx_expected_irq_per_sec,
                        i2s_syna_priv(ctx)->tx_rt.repeat_remaining);
#endif
            return I2S_OK;
        case I2S_TRIGGER_STOP:
            if (i2s_syna_priv(ctx)->tx_state != I2S_STATE_RUNNING) {
                return I2S_ERROR_INVALID_STATE;
            }
            i2s_tx_stop_hard(ctx, module_id, I2S_STATE_READY);
            return I2S_OK;
        case I2S_TRIGGER_PAUSE:
        case I2S_TRIGGER_RESUME: {
            /* Pause/resume gates the sampler without dropping queued progress. */
            if (i2s_syna_priv(ctx)->tx_state != I2S_STATE_RUNNING) {
                return I2S_ERROR_INVALID_STATE;
            }
            if ((i2s_syna_priv(ctx)->mem_if_ops == NULL) || (i2s_syna_priv(ctx)->mem_if_ops->clear == NULL) ||
                (i2s_syna_priv(ctx)->mem_if_ops->submit == NULL)) {
                return I2S_ERROR_NOT_READY;
            }
            if (i2s_get_mem_channel(ctx, true) < 0) {
                return I2S_ERROR_NOT_READY;
            }
            uint32_t samp_ctrl = SAMP_CTRL(ctx->base);
            uint32_t pause = (cmd == I2S_TRIGGER_PAUSE) ? 1u : 0u;
            int tx_idx = (int)i2s_soc_get_module_idx(module_id);
            if (tx_idx == 0) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX1, pause);
            } else if (tx_idx == 1) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX2, pause);
            } else if (tx_idx == 2) {
                samp_ctrl = I2S_REG_FIELD_UPDATE(samp_ctrl, AIO_SAMP_CTRL, PAUSE_I2STX3, pause);
            } else {
                return I2S_ERROR_INVALID_PARAM;
            }
            SAMP_CTRL(ctx->base) = samp_ctrl;
            if (cmd == I2S_TRIGGER_PAUSE) {
                i2s_syna_priv(ctx)->tx_rt.paused = true;
                i2s_update_irq(ctx);
                return I2S_OK;
            }

            if (!i2s_syna_priv(ctx)->tx_rt.paused) {
                return I2S_OK;
            }
            i2s_syna_priv(ctx)->tx_rt.paused = false;
            i2s_update_irq(ctx);
            return I2S_OK;
        }
        case I2S_TRIGGER_PREPARE:
            if (i2s_syna_priv(ctx)->tx_state != I2S_STATE_ERROR) {
                return I2S_ERROR_INVALID_STATE;
            }
            if (i2s_syna_flush(ctx, I2S_DIR_TX) != I2S_OK) {
                return I2S_ERROR_HW_FAULT;
            }
            i2s_syna_priv(ctx)->tx_state = I2S_STATE_READY;
            return I2S_OK;
        default:
            return I2S_ERROR_INVALID_PARAM;
    }
}

/**
* \brief Handle RX trigger commands.
*
* Controls the RX data path state machine based on trigger commands.
*
* Supported commands:
* - START   : Starts RX transfer (READY → RUNNING)
* - STOP    : Stops RX transfer (RUNNING → READY)
* - PAUSE   : Pauses RX transfer (RUNNING only)
* - RESUME  : Resumes RX transfer (RUNNING only)
* - PREPARE : Recovers from ERROR (ERROR → READY)
*
* \param ctx        I²S driver context.
* \param module_id  I²S instance identifier.
* \param cmd        Trigger command.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_STATE if state transition is invalid.
*/
static i2s_status_en i2s_trigger_rx(i2s_rt_ctx_t *ctx, i2s_instance_en module_id,
                                    i2s_trigger_cmd_en cmd)
{
    switch (cmd) {
        case I2S_TRIGGER_START:
            if (i2s_syna_priv(ctx)->rx_state != I2S_STATE_READY) {
                return I2S_ERROR_INVALID_STATE;
            }
            if ((i2s_get_mem_channel(ctx, false) < 0) || (i2s_syna_priv(ctx)->rx_rt.period_bytes == 0U) ||
                (i2s_syna_priv(ctx)->rx_rt.dma_buf == NULL)) {
                return I2S_ERROR_INVALID_STATE;
            }
            i2s_rx_trigger_hw(ctx, module_id);
            i2s_syna_priv(ctx)->rx_state = I2S_STATE_RUNNING;
            i2s_update_irq(ctx);
            return I2S_OK;
        case I2S_TRIGGER_STOP:
            if (i2s_syna_priv(ctx)->rx_state != I2S_STATE_RUNNING) {
                return I2S_ERROR_INVALID_STATE;
            }
            i2s_rx_stop_hard(ctx, module_id);
            i2s_syna_priv(ctx)->rx_state = I2S_STATE_READY;
            return I2S_OK;
        case I2S_TRIGGER_PAUSE:
        case I2S_TRIGGER_RESUME:
            /* Pause/resume gates the sampler without dropping queued progress. */
            if (i2s_syna_priv(ctx)->rx_state != I2S_STATE_RUNNING) {
                return I2S_ERROR_INVALID_STATE;
            }
            if ((i2s_syna_priv(ctx)->mem_if_ops == NULL) || (i2s_syna_priv(ctx)->mem_if_ops->clear == NULL) ||
                (i2s_syna_priv(ctx)->mem_if_ops->submit == NULL)) {
                return I2S_ERROR_NOT_READY;
            }
            if (i2s_get_mem_channel(ctx, false) < 0) {
                return I2S_ERROR_NOT_READY;
            }

            i2s_rx_set_pause(ctx, module_id, (cmd == I2S_TRIGGER_PAUSE));
            if (cmd == I2S_TRIGGER_PAUSE) {
                i2s_syna_priv(ctx)->rx_rt.paused = true;
                i2s_update_irq(ctx);
                return I2S_OK;
            }

            if (!i2s_syna_priv(ctx)->rx_rt.paused) {
                return I2S_OK;
            }
            i2s_syna_priv(ctx)->rx_rt.paused = false;
            i2s_update_irq(ctx);
            return I2S_OK;
        case I2S_TRIGGER_PREPARE:
            if (i2s_syna_priv(ctx)->rx_state != I2S_STATE_ERROR) {
                return I2S_ERROR_INVALID_STATE;
            }
            if (i2s_syna_flush(ctx, I2S_DIR_RX) != I2S_OK) {
                return I2S_ERROR_HW_FAULT;
            }
            i2s_syna_priv(ctx)->rx_state = I2S_STATE_READY;
            return I2S_OK;
        default:
            return I2S_ERROR_INVALID_PARAM;
    }
}

/**
* \brief Top-level trigger API for I²S TX/RX control.
*
* Dispatches trigger commands to TX or RX paths and manages IRQ enable/disable.
*
* \param ctx        I²S context pointer.
* \param direction  Transfer direction (TX/RX).
* \param cmd        Trigger command.
*
* \return I2S_OK on success,
*         I2S_ERROR_INVALID_PARAM on invalid input,
*         I2S_ERROR_INVALID_STATE on invalid state transitions.
*
* \note IRQ enable follows runtime state (enabled when TX or RX is RUNNING).
*/
i2s_status_en i2s_syna_trigger(i2s_rt_ctx_t *ctx, i2s_direction_en direction,\
                            i2s_trigger_cmd_en cmd)
{
    i2s_status_en status = I2S_OK;
    if (ctx == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if ((direction != I2S_DIR_TX) &&
        (direction != I2S_DIR_RX)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (!i2s_instance_matches_direction(ctx->instance, direction)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (direction == I2S_DIR_TX) {
        status = i2s_trigger_tx(ctx, ctx->instance, cmd);
        if (status != I2S_OK) {
            return status;
        }
    }else if (direction == I2S_DIR_RX) {
        status = i2s_trigger_rx(ctx, ctx->instance, cmd);
        if (status != I2S_OK) {
            return status;
        }
    }

    i2s_update_irq(ctx);

    return I2S_OK;
}

/**
 * \brief Backend interrupt handler for I2S.
 *
 * Handles completion interrupts by dispatching to the active
 * backend-completion routine.
 *
* \param ctx   I2S context pointer.
 *
 * \return      None
 */
void i2s_syna_dma_irq_handler(i2s_rt_ctx_t *ctx)
{
    i2s_syna_irq_complete(ctx);
}
