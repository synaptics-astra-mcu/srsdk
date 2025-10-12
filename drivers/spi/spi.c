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
 * \file    spi.c
 *
 * \brief   This file contains API and local functions of the generic SPI driver.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "spi.h"
#include "spi_registers.h"
#include "clk.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define SPI_LOOP_GUARD_MAX_COUNT    100000U   /**< Max loop count to guard against
                                                   lock-up (tune per clock) */
#define SPI_MIN_LEGAL_DIV_VALUE     2         /**< Minimum legal divider value for SPI clock */
#define MIN_FRAME_SIZE              4         /**< Minimum SPI frame size in bits */
#define MAX_FRAME_SIZE              32        /**< Maximum SPI frame size in bits */

/**
 * \brief Calculate SPI clock divider value
 *
 * This macro calculates the divider needed to derive the desired SPI clock frequency
 * (in kHz) from the source clock frequency (in Hz). The result is an even value as
 * required by most SPI controllers.
 *
 * \param base_clk_hz        Base clock in Hertz
 * \param target_clk_khz     Desired SPI clock in kHz
 *
 * \return Clock divider value (even number)
 */
#define SPI_CALC_DIVIDER(base_clk_hz, target_clk_khz) \
    ((((base_clk_hz) / 1000U) / (target_clk_khz)) & ~1U)

/*******************************************************************************
*                             Type definitions
*******************************************************************************/
/**
 * \brief SPI runtime context structure.
 *
 * Holds complete configuration, hardware status, buffers, and callbacks for a SPI instance.
 */
typedef struct spi_ctx {
    SPI_REG_Type*       base;          /**< Pointer to SPI peripheral base address */
    int                 int_vec_num;   /**< Interrupt vector number for SPI */
    int                 fifo_size;     /**< Size of the hardware FIFO */
    clk_ids_en          clk_id;        /**< Clock ID */
    int                 tx_index;      /**< TX buffer index (current position) */
    int                 rx_index;      /**< RX buffer index (current position) */
    spi_xfer_config_t   *xfer;         /**< Pointer to active SPI transfer config */
    spi_cb_t            callback;      /**< Transfer complete callback */
    void                *user_data;    /**< User context data for callback */
    bool                is_controller; /**< true if in controller mode, false for peripheral */
    uint32_t            tx_th;         /**< To hold and set TX threshold */
    uint32_t            rx_th;         /**< To hold and set RX threshold */
} spi_ctx_t;


/*******************************************************************************
*                             Variable definitions
*******************************************************************************/
#define SPI_CTX(ID, BASE, MODE, IRQn, FIFO, CLK) \
    static spi_ctx_t ctx_##ID = {                \
        .base = (SPI_REG_Type *)(BASE),          \
        .int_vec_num = IRQn,                     \
        .fifo_size = FIFO,                       \
        .clk_id = CLK,                           \
        .tx_index = 0,                           \
        .rx_index = 0,                           \
        .callback = NULL,                        \
        .user_data = NULL,                       \
        .is_controller = MODE,                   \
    };
SOC_SPI_LIST
#undef SPI_CTX

static spi_ctx_t * const spi_ctx_map[SPI_INSTANCE_COUNT] = {
    #define SPI_CTX(ID, BASE, MODE, IRQ, FIFO, CLK) (&ctx_##ID),
    SOC_SPI_LIST
    #undef SPI_CTX
};

/*******************************************************************************
*                             Function definitions
*******************************************************************************/
/**
 * \brief   Helper to get the context struct based on instance id.
 *
 * \param   id SPI instance ID.
 *
 * \return  Context from context map.
 */
__STATIC_INLINE spi_ctx_t *get_spi_ctx(spi_instance_en id)
{
    return spi_ctx_map[id];
}

/**
 * \brief   Initialize the SPI interface.
 *
 * Sets up the SPI peripheral with default or initial configuration.
 *
 * \param   id SPI instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE spi_status_en spi_init(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    spi_soc_init(id);
    clk_enable(ctx->clk_id);
    return SPI_OK;
}

/**
 * \brief   Deinitialize the SPI interface.
 *
 * Shuts down the SPI peripheral, disables clocks, and restores registers
 * to their reset states.
 *
 * \param   id SPI instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE spi_status_en spi_deinit(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    spi_soc_deinit(id);
    clk_disable(ctx->clk_id);
    return SPI_OK;
}

/**
 * \brief   Enables the SPI block.
 *
 * \param   id SPI instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_enable(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_REG_SET_FIELD(SSIENR, ctx->base, SSI_EN, 1);
    return SPI_OK;
}

/**
 * \brief   Disables the SPI block.
 *
 * \param   id SPI instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_disable(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_REG_SET_FIELD(SSIENR, ctx->base, SSI_EN, 0);
    return SPI_OK;
}

/**
 * \brief   Selects a peripheral for the SPI controller.
 *
 * \details This function configures the chip select lines to enable communication
 *          with a specific peripheral device connected to the SPI controller.
 *
 * \param   id                 SPI instance ID.
 * \param   peripheral_select  Peripheral index or chip select ID to activate.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_controller_select_peripheral(spi_instance_en id, uint32_t peripheral_select)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_SER(ctx->base) = peripheral_select;
    return SPI_OK;
}

/**
 * \brief   Writes a single data word to the SPI TX FIFO.
 *
 * \details This function writes one data word to the transmit FIFO of the
 *          specified SPI instance. It is typically used in blocking or
 *          manual transmission mode.
 *
 * \param   id         SPI instance ID.
 * \param   tx_data    Data word to transmit.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_write_tx_data(spi_instance_en id, uint32_t tx_data)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_DR(ctx->base, 0) = tx_data;
    return SPI_OK;
}

/**
 * \brief   Reads a single data word from the SPI RX FIFO.
 *
 * \details This function reads one data word from the receive FIFO of the
 *          specified SPI instance. It is typically used after checking that
 *          RX FIFO is not empty.
 *
 * \param   id SPI instance ID.
 *
 * \return  Received data word on success.
 *
 */
uint32_t spi_read_rx_data(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_DR(ctx->base, 0);
}

/**
 * \brief   Set SPI configuration parameters.
 *
 * Applies the specified configuration parameters to the SPI hardware.
 * Returns the actual clock rate achieved if requested.
 *
 * \param   id SPI instance ID.
 * \param   config pointer to configuration structure.
 * \param   achieved_clk_rate_khz pointer to variable to receive actual clock rate.
 *
 * \return  Status code indicating success or the reason for failure.
 */

spi_status_en spi_set_configuration(spi_instance_en id,
                                    spi_config_t *config,
                                    uint32_t *achieved_clk_rate_khz)
{
    uint32_t spi_base_clock;
    uint32_t spi_divider = 0;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx || !config) {
        return SPI_ERROR_PARAMETER;
    }
    if (SPI_REG_GET_FIELD(SSIENR, SPI_SSIENR(ctx->base), SSI_EN)) {
        return SPI_ERROR;
    }
    if (config->frame_size < MIN_FRAME_SIZE || config->frame_size > MAX_FRAME_SIZE) {
        return SPI_ERROR_PARAMETER;
    }
    uint32_t ctrlr0 = 0;
    /* Set frame size (DFS: Data Frame Size) */
    ctrlr0 |= SPI_REG_FIELD_SET(CTRLR0, DFS_32, config->frame_size - 1);
    /* Set clock polarity and phase */
    ctrlr0 |= SPI_REG_FIELD_SET(CTRLR0, SCPOL, (config->clock_mode >> 1) & 0x1);
    ctrlr0 |= SPI_REG_FIELD_SET(CTRLR0, SCPH, config->clock_mode & 0x1);
    /* Set transfer mode (TMOD) */
    ctrlr0 |= SPI_REG_FIELD_SET(CTRLR0, TMOD, config->xfer_mode);
    /* Clear Frame Format (FRF) and Shift Register Loop (SRL) bits */
    ctrlr0 &= ~SPI_REG_FIELD_MASK(CTRLR0, FRF);
    ctrlr0 &= ~SPI_REG_FIELD_MASK(CTRLR0, SRL);
    /* Enable Slave Select Toggle (SSTE) if applicable in controller mode */
    if (config->spi_controller && config->toggle_peripheral_select) {
        ctrlr0 |= SPI_CTRLR0__SSTE_MASK;
    }
    if (!config->spi_controller) {
        if (config->disable_peripheral_out) {
            ctrlr0 &= ~SPI_CTRLR0__SLV_OE_MASK;
        }
        else {
            ctrlr0 |= SPI_CTRLR0__SLV_OE_MASK;
        }
    }
    SPI_CTRLR0(ctx->base) = ctrlr0;
    if (config->spi_controller) {
        clk_get_rate(ctx->clk_id, &spi_base_clock);
        spi_divider = SPI_CALC_DIVIDER(spi_base_clock, config->spi_clk_freq_khz);
        spi_divider &= ~1;
        if (spi_divider == 0) {
            spi_divider = SPI_MIN_LEGAL_DIV_VALUE;
        }
        SPI_BAUDR(ctx->base) = spi_divider;
        if (achieved_clk_rate_khz) {
            *achieved_clk_rate_khz = spi_base_clock / spi_divider;
        }
    }
    return SPI_OK;
}

/**
 * \brief Get the current configuration of the specified SPI block.
 *
 * This function reads relevant SPI control and configuration registers
 * and populates a user-provided structure with the current settings.
 * It also returns the actual clock rate currently configured for the SPI block.
 *
 * \param id SPI instance ID.
 * \param config Pointer to the structure to populate with SPI configuration.
 * \param achieved_clk_rate_khz Pointer to store the actual achieved SPI clock frequency in kHz.
 *
 * \return Status code indicating success or the reason for failure.
 *
 * \note This API reads hardware register values and does not perform any changes
 *       to the SPI configuration.
 */
spi_status_en spi_get_configuration(spi_instance_en id, spi_config_t *config,
                                    uint32_t *achieved_clk_rate_khz)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx || !config) {
        return SPI_ERROR_PARAMETER;
    }
    uint32_t spi_base_clock = 0;
    uint32_t reg_val = SPI_CTRLR0(ctx->base);
    config->frame_size = SPI_REG_GET_FIELD(CTRLR0, reg_val, DFS) + 1;
    uint32_t cpol = SPI_REG_GET_FIELD(CTRLR0, reg_val, SCPOL);
    uint32_t cpha = SPI_REG_GET_FIELD(CTRLR0, reg_val, SCPH);
    config->clock_mode = (spi_sclk_mode_en)((cpol << 1) | cpha);
    config->xfer_mode = (spi_xfer_mode_en)SPI_REG_GET_FIELD(CTRLR0, reg_val, TMOD);
    clk_get_rate(ctx->clk_id, &spi_base_clock);
    uint32_t baud_rate = SPI_BAUDR(ctx->base);
    if (baud_rate == 0) {
        return SPI_ERROR_BAUDRATE;
    }
    uint32_t actual_clk_khz = (spi_base_clock / baud_rate) / 1000U;
    if (achieved_clk_rate_khz) {
        *achieved_clk_rate_khz = actual_clk_khz;
    }
    config->spi_clk_freq_khz = actual_clk_khz;
    return SPI_OK;
}

/**
 * \brief   Check if the TX FIFO is not full.
 *
 * Returns true if the SPI transmit FIFO has space for more data.
 *
 * \param   id SPI instance ID.
 *
 * \return  true if not full, false otherwise.
 */
bool spi_tx_fifo_not_full(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return (SPI_REG_GET_FIELD(SR, SPI_SR(ctx->base), TFNF) == 1);
}

/**
 * \brief   Check if the RX FIFO is not empty.
 *
 * Returns true if the SPI receive FIFO contains data.
 *
 * \param   id SPI instance ID.
 *
 * \return  true if not empty, false otherwise.
 */
bool spi_rx_fifo_not_empty(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return (SPI_REG_GET_FIELD(SR, SPI_SR(ctx->base), RFNE) == 1);
}

/**
 * \brief   Set TX FIFO threshold level.
 *
 * Sets the trigger level for the SPI transmit FIFO.
 *
 * \param   id SPI instance ID.
 * \param   fifo_level FIFO threshold level.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_set_tx_fifo_trig_level(spi_instance_en id, uint32_t fifo_level)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_REG_SET_FIELD(TXFTLR, ctx->base, TFT, fifo_level);
    return SPI_OK;
}

/**
 * \brief   Get TX FIFO threshold level.
 *
 * Retrieves the currently configured TX FIFO threshold.
 *
 * \param   id SPI instance ID.
 *
 * \return  TX FIFO threshold level.
 */

uint32_t spi_get_tx_fifo_trig_level(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_REG_GET_FIELD(TXFTLR, SPI_TXFTLR(ctx->base), TFT);
}

/**
 * \brief   Set RX FIFO threshold level.
 *
 * Sets the trigger level for the SPI receive FIFO.
 *
 * \param   id SPI instance ID.
 * \param   fifo_level FIFO threshold level.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_set_rx_fifo_trig_level(spi_instance_en id, uint32_t fifo_level)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_REG_SET_FIELD(RXFTLR, ctx->base, RFT, fifo_level);
    return SPI_OK;
}

/**
 * \brief   Get RX FIFO threshold level.
 *
 * Retrieves the currently configured RX FIFO threshold.
 *
 * \param   id SPI instance ID.
 *
 * \return  RX FIFO threshold level.
 */
uint32_t spi_get_rx_fifo_trig_level(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_REG_GET_FIELD(RXFTLR, SPI_RXFTLR(ctx->base), RFT);
}

/**
 * \brief   Get the number of elements in the TX FIFO.
 *
 * Returns the count of data words currently in the TX FIFO.
 *
 * \param   id SPI instance ID.
 *
 * \return  Number of words in TX FIFO.
 */
uint32_t spi_get_num_in_tx_fifo(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_REG_GET_FIELD(TXFLR, SPI_TXFLR(ctx->base), TXTFL);
}

/**
 * \brief   Get the number of elements in the RX FIFO.
 *
 * Returns the count of data words currently in the RX FIFO.
 *
 * \param   id SPI instance ID.
 *
 * \return  Number of words in RX FIFO.
 */
uint32_t spi_get_num_in_rx_fifo(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_REG_GET_FIELD(RXFLR, SPI_RXFLR(ctx->base), RXTFL);
}

/**
 * \brief   Get the SPI status register.
 *
 * Retrieves the current status register value for the SPI instance.
 *
 * \param   id SPI instance ID.
 *
 * \return  SPI status register value.
 */
uint32_t spi_get_status(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_SR(ctx->base);
}

/**
 * \brief   Set interrupt mask.
 *
 * Applies an interrupt mask to enable specific interrupt sources.
 *
 * \param   id SPI instance ID.
 * \param   mask Interrupt mask value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_set_interrupt_mask(spi_instance_en id, int mask)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_IMR(ctx->base) = mask;
    return SPI_OK;
}

/**
 * \brief   Get interrupt mask.
 *
 * Retrieves the currently configured interrupt mask.
 *
 * \param   id SPI instance ID.
 *
 * \return  Interrupt mask value.
 */
uint32_t spi_get_interrupt_mask(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_IMR(ctx->base);
}

/**
 * \brief   Get masked interrupt status.
 *
 * Returns the interrupt status with masking applied.
 *
 * \param   id SPI instance ID.
 *
 * \return  Masked interrupt status.
 */
int spi_get_masked_interrupt_status(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_ISR(ctx->base);
}

/**
 * \brief   Get raw interrupt status.
 *
 * Returns the raw interrupt status (unmasked).
 *
 * \param   id SPI instance ID.
 *
 * \return  Raw interrupt status.
 */
int spi_get_raw_interrupt_status(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_RISR(ctx->base);
}

/**
 * \brief Clear the TX FIFO Overflow interrupt.
 *
 * This function clears the TX FIFO Overflow interrupt by reading the corresponding
 * interrupt clear register. The return value indicates whether the interrupt was active.
 *
 * \param id SPI instance ID.
 *
 * \return true if TX overflow interrupt was active, false otherwise.
 */
bool spi_clear_tx_fifo_overflow_interrupt(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_TXOICR(ctx->base);
}

/**
 * \brief Clear the RX FIFO Overflow interrupt.
 *
 * This function clears the RX FIFO Overflow interrupt by reading the corresponding
 * interrupt clear register. The return value indicates whether the interrupt was active.
 *
 * \param id SPI instance ID.
 *
 * \return true if RX overflow interrupt was active, false otherwise.
 */
bool spi_clear_rx_fifo_overflow_interrupt(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_RXOICR(ctx->base);
}

/**
 * \brief Clear RX FIFO Underflow interrupt and return its status.
 *
 * This function clears the RX FIFO Underflow interrupt by reading the corresponding
 * interrupt clear register. Reading this register clears the interrupt if it was set.
 * The return value indicates whether the interrupt was active before clearing.
 *
 * \param id SPI instance ID.
 *
 * \return true if RX FIFO Underflow interrupt was active, false otherwise.
 */
bool spi_clear_rx_fifo_underflow_interrupt(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_RXUICR(ctx->base);
}

/**
 * \brief Clear multi-controller conflict interrupt and return its status.
 *
 * This function clears the multi-controller conflict interrupt by reading the
 * corresponding interrupt clear register. Reading this register clears the interrupt
 * if it was active. The return value indicates whether the interrupt was active before clearing.
 *
 * \param id SPI instance ID.
 *
 * \return true if multi-controller conflict interrupt was active, false otherwise.
 */
bool spi_controller_clear_multi_controller_interrupt(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_MSTICR(ctx->base);
}

/**
 * \brief   Clear all active SPI interrupt flags.
 *
 * Clears all currently active (pending) interrupt sources for the given SPI instance
 * by reading the Interrupt Clear Register (ICR). This does not disable interrupt
 * generation; it only clears the status of interrupts that were triggered.
 *
 * \param id SPI instance ID.
 *
 * \return Bitmask of interrupt flags that were cleared.
 */
uint32_t spi_clear_interrupts(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    return SPI_ICR(ctx->base);
}

/**
 * \brief   Perform a full-duplex blocking SPI transfer.
 *
 * Transfers specified number of elements in a blocking manner. It waits until all
 * elements are transmitted and received or a timeout occurs. If tx_buff is NULL,
 * tx_dummy will be sent. If rx_buff is NULL, received data will be discarded.
 *
 * \param   id SPI instance ID.
 * \param   xfer     pointer to transfer configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_transfer_blocking(spi_instance_en id, spi_xfer_config_t *xfer)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx || !xfer || ((!(xfer->tx_buff)) && (!(xfer->rx_buff)))) {
        return SPI_ERROR_PARAMETER;
    }
    ctx->tx_index = 0;
    ctx->rx_index = 0;
    uint32_t loop_guard = 0;
    uint32_t timeout_guard = xfer->timeout * SPI_LOOP_GUARD_MAX_COUNT;
    uint32_t total = xfer->xfer_size;
    SPI_REG_Type *base = ctx->base;
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(ctx->base), TMOD);
    if (tmod == SPI_RECEIVE_ONLY && ctx->is_controller) {
        spi_disable(id);
        /* NDF = transfer size - 1 */
        SPI_REG_SET_FIELD(CTRLR1, base, NDF, xfer->xfer_size - 1);
        spi_enable(id);
        spi_write_tx_data(id, xfer->tx_dummy);
        ctx->tx_index++;
    }
    /* TX */
    while ((ctx->tx_index < total) || (ctx->rx_index < total)) {
        if (tmod != SPI_RECEIVE_ONLY) {
            if (ctx->tx_index < total && spi_tx_fifo_not_full(id)) {
                uint32_t tx_data = (xfer->tx_buff != NULL) ?
                                    xfer->tx_buff[ctx->tx_index] : xfer->tx_dummy;
                spi_write_tx_data(id, tx_data);
                ctx->tx_index++;
            }
        }
        /* RX */
        if (tmod != SPI_TRANSMIT_ONLY) {
            if (ctx->rx_index < total && spi_rx_fifo_not_empty(id)) {
                uint32_t rx_data = spi_read_rx_data(id);
                if (xfer->rx_buff != NULL) {
                    xfer->rx_buff[ctx->rx_index] = rx_data;
                }
                ctx->rx_index++;
            }
        }
        /* Timeout check */
        if (++loop_guard > timeout_guard) {
            return SPI_ERROR_TIMEOUT;
        }
    }
    /* Optional TX FIFO drain */
    if (xfer->wait_for_tx_fifo_drain) {
        while (spi_get_num_in_tx_fifo(id) > 0) {
            if (++loop_guard > timeout_guard) {
                return SPI_ERROR_TIMEOUT;
            }
        }
    }
    return SPI_OK;
}

/**
 * \brief   Perform a full-duplex non-blocking SPI transfer.
 *
 * Initiates an SPI transfer without blocking the calling thread. Data transmission and
 * reception happen in the background using interrupts. When the transfer is complete,
 * the registered callback function (if any) in the xfer structure will be called.
 *
 * This function returns immediately after initiating the transfer.
 * The user must ensure that the rx_buff and tx_buff remain valid until the transfer completes.
 *
 * If tx_buff is NULL, tx_dummy will be sent. If rx_buff is NULL, received data will be discarded.
 *
 * \param   id SPI instance ID.
 * \param   xfer transfer configuration structure (by value, not pointer).
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_transfer_non_blocking(spi_instance_en id, spi_xfer_config_t *xfer)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    /* Validate SPI info pointer and at least one buffer */
    if (!ctx || ((!(xfer->tx_buff)) && (!(xfer->rx_buff))) || !(xfer->xfer_size)) {
        return SPI_ERROR_PARAMETER;
    }
    SPI_REG_Type *base = ctx->base;
    /* Reset indices and transfer context */
    ctx->tx_index = 0;
    ctx->rx_index = 0;
    ctx->xfer = xfer;
    ctx->callback = xfer->callback;
    int fifo = ctx->fifo_size;
    int rx_th = (xfer->xfer_size < ctx->fifo_size - 4) ? (xfer->xfer_size - 1) : fifo - 4;
    int tx_th = 0;
    /* Check available space in TX FIFO */
    int fifo_space = ctx->fifo_size - spi_get_num_in_tx_fifo(id);
    if (fifo_space <= 0) {
        return SPI_ERROR_TX_OVERFLOW;
    }
    /* Clear interrupts */
    spi_clear_interrupts(id);
    /* Disable all SPI interrupts before configuring new interrupt masks */
    SPI_IMR(base) = 0x00000000;
    NVIC_ClearPendingIRQ(ctx->int_vec_num);
    NVIC_DisableIRQ(ctx->int_vec_num);
    /* Manually drain any residual data in the RX FIFO before starting the new transfer */
    while (spi_get_num_in_rx_fifo(id) && ctx->rx_index < xfer->xfer_size) {
        spi_read_rx_data(id);
    }
    /* Determine TMOD */
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(base), TMOD);
    if (tmod == SPI_RECEIVE_ONLY) {
        if (ctx->is_controller) {
            spi_disable(id);
            /* NDF = transfer size - 1 */
            SPI_REG_SET_FIELD(CTRLR1, base, NDF, xfer->xfer_size - 1);
            spi_enable(id);
            spi_set_rx_fifo_trig_level(id, rx_th);
            SPI_IMR(base) |= SPI_REG_FIELD_MASK(IMR, RXFIM);
            spi_write_tx_data(id, xfer->tx_dummy);
            ctx->tx_index = 1;
        }
        else {
            spi_set_rx_fifo_trig_level(id, rx_th);
            SPI_IMR(base) |= SPI_REG_FIELD_MASK(IMR, RXFIM);
        }
    }
    else {
        if (tmod != SPI_TRANSMIT_ONLY) {
           spi_set_rx_fifo_trig_level(id, rx_th);
           SPI_IMR(base) |= SPI_REG_FIELD_MASK(IMR, RXFIM);
        }
        else {
            tx_th = (xfer->xfer_size < fifo) ? 0 : 4;
            spi_set_tx_fifo_trig_level(id, tx_th);
            SPI_IMR(base) |= SPI_REG_FIELD_MASK(IMR, TXEIM);
        }
        while (spi_get_num_in_tx_fifo(id) < fifo && ctx->tx_index < xfer->xfer_size) {
            uint32_t data = xfer->tx_buff ? xfer->tx_buff[ctx->tx_index] : xfer->tx_dummy;
            spi_write_tx_data(id, data);
            ctx->tx_index++;
        }
    }
    ctx->rx_th = rx_th;
    ctx->tx_th = tx_th;
    NVIC_EnableIRQ(ctx->int_vec_num);
    return SPI_OK;
}

/**
 * \brief   SPI non-blocking transfer interrupt handler logic.
 *
 * This function handles SPI interrupt-driven transmit and receive.
 * It should be called from the SPI interrupt handler to continue or complete
 * the non-blocking SPI transfer initiated by `spi_transfer_non_blocking`.
 *
 * It manages TX FIFO, RX FIFO, and invokes the user-provided callback when the transfer completes.
 *
 * \param   id SPI instance ID.
 */
ISR_CODE void spi_transfer_non_blocking_interrupt(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        spi_transfer_abort(id);
        return;
    }
    spi_xfer_config_t *xfer = ctx->xfer;
    if (!xfer) {
        spi_transfer_abort(id);
        return;
    }
    uint32_t total = xfer->xfer_size;
    int fifo = ctx->fifo_size;
    SPI_REG_Type *base = ctx->base;
    if (spi_transfer_status(id) == SPI_TRANSFER_TIMEOUT) {
        spi_transfer_abort(id);
        if (xfer->callback) {
            xfer->callback(SPI_TRANSFER_TIMEOUT, xfer->user_data);
        }
        return;
    }
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(ctx->base), TMOD);
    /* RX */
    if (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY) {
        while (spi_get_num_in_rx_fifo(id) && ctx->rx_index < xfer->xfer_size) {
            uint32_t data = spi_read_rx_data(id);
            if (xfer->rx_buff) {
                xfer->rx_buff[ctx->rx_index] = data;
            }
            ctx->rx_index++;
        }
        if (ctx->rx_index >= total) {
            spi_transfer_abort(id);
            if (xfer->callback) {
                xfer->callback(SPI_TRANSFER_DONE, xfer->user_data);
            }
            return;
        }
        else {
            /* Use threshold 0 for final bytes to trigger interrupt
            immediately to avoid losing final few bytes */
            ctx->rx_th = ((total - ctx->rx_index) < fifo - 4) ?
                            ((total - ctx->rx_index)- 1 ) : fifo - 4;
            spi_set_rx_fifo_trig_level(id, ctx->rx_th);
        }
    }
    /* TX */
    if (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY) {
        while (spi_get_num_in_tx_fifo(id) < fifo && ctx->tx_index < total) {
            uint32_t data = xfer->tx_buff
                            ? xfer->tx_buff[ctx->tx_index]
                            : xfer->tx_dummy;
            spi_write_tx_data(id, data);
            ctx->tx_index++;
        }
        if (ctx->tx_index >= xfer->xfer_size && tmod == SPI_TRANSMIT_ONLY &&
                spi_get_num_in_tx_fifo(id) != 0) {
            spi_set_tx_fifo_trig_level(id, 0); /*Trigger next when TX FIFO is empty*/
            if (xfer->callback) {
                /* Tell user all data is in TX FIFO */
                xfer->callback(SPI_ALL_DATA_IN_FIFO, xfer->user_data);
            }
        }
        else if (ctx->tx_index >= xfer->xfer_size && tmod == SPI_TRANSMIT_ONLY &&
                spi_get_num_in_tx_fifo(id) == 0) {
            spi_transfer_abort(id);
            if (xfer->callback) {
                xfer->callback(SPI_TRANSFER_DONE, xfer->user_data);
            }
        }
    }
}

/**
 * \brief   Aborts an ongoing SPI transfer.
 *
 * This function aborts a non-blocking SPI transfer by disabling related interrupts,
 * clearing any pending RX FIFO data, and disabling the NVIC interrupt.
 *
 * It should be used when the application needs to forcibly stop a transfer.
 * initiated using `spi_transfer_non_blocking`.
 *
 * \param   id  SPI instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_transfer_abort(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }
    /* Disable TX FIFO Empty interrupt */
    SPI_IMR(ctx->base) &= ~SPI_INT_TX_FIFO_EMPTY;
    SPI_IMR(ctx->base) &= ~(1 << SPI_IMR__TXEIM_POS);
    /* Disable RX FIFO Full interrupt */
    SPI_IMR(ctx->base) &= ~SPI_INT_RX_FIFO_FULL;
    SPI_IMR(ctx->base) &= ~(1 << SPI_IMR__RXFIM_POS);
    /* Flush RX FIFO */
    while (spi_get_num_in_rx_fifo(id) > 0) {
        spi_read_rx_data(id);
    }
    /* Clear interrupt flags */
    spi_clear_interrupts(id);
    NVIC_ClearPendingIRQ(ctx->int_vec_num);
    NVIC_DisableIRQ(ctx->int_vec_num);
    return SPI_OK;
}


/**
 * \brief   Get the current status of an ongoing or completed SPI transfer
 *
 * This function returns the status of the current SPI transfer associated with
 * the provided instance id. It can be used to check whether a transfer
 * is still in progress, has completed successfully, or has encountered a timeout.
 *
 * \param   id SPI instance ID.
 *
 * \return  SPI transfer status as defined in `spi_transfer_status_en`.
 */
spi_transfer_status_en spi_transfer_status(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    SPI_REG_Type *base = ctx->base;
    uint32_t status = SPI_SR(base);
    /* Check if SPI is busy */
    if (status & SPI_STATUS_BUSY) {
        return SPI_TRANSFER_IN_PROGRESS;
    }
    /* If not busy, check if TX FIFO is empty and RX FIFO is empty */
    if ((status & SPI_STATUS_TRANSMIT_FIFO_EMPTY) &&
        !(status & SPI_STATUS_RECEIVE_FIFO_NOT_EMPTY)) {
        return SPI_TRANSFER_DONE;
    }
    /* If transfer is stuck or error detected, mark timeout */
    uint32_t isr = SPI_ISR(base);
    if ((isr & SPI_ISR__TXOIS_MASK) || (isr & SPI_ISR__RXOIS_MASK) ||
        (isr & SPI_ISR__RXUIS_MASK)) {
        return SPI_TRANSFER_TIMEOUT;
    }
    return SPI_TRANSFER_IN_PROGRESS;
}

/**
 * \brief Returns the number of SPI elements transferred so far.
 *
 * This function returns how many data elements have been successfully transferred
 * (either transmitted or received) up to the current point in the SPI transaction.
 *
 * \param id SPI instance ID.
 *
 * \return Number of elements currently transferred.
 */
uint32_t spi_transfer_elements_transferred(spi_instance_en id)
{
    spi_ctx_t *ctx = get_spi_ctx(id);
    uint32_t tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(ctx->base), TMOD);

    if (tmod == SPI_TRANSMIT_ONLY) {
        int tx_fifo_level = spi_get_num_in_tx_fifo(id);
        int tx_loaded = ctx->tx_index;
        int32_t transferred = tx_loaded - tx_fifo_level;
        return (transferred >= 0) ? (uint32_t)transferred : 0U;
    } else {
        int elements_in_rx_fifo = spi_get_num_in_rx_fifo(id);
        int elements_already_received = ctx->rx_index;
        return (uint32_t)(elements_already_received + elements_in_rx_fifo);
    }
}