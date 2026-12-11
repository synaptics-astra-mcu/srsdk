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
#include "irq.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif
#include "logger.h"
/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define SPI_LOOP_GUARD_MAX_COUNT    100000U     /**< Max loop count to guard against
                                                     lock-up (tune per clock) */
#define SPI_IRQ_DEFAULT_PRIORITY    6U           /**< Default interrupt priority */
#define SPI_MIN_LEGAL_DIV_VALUE     2           /**< Minimum legal divider value for SPI clock */
#define MIN_FRAME_SIZE              4           /**< Minimum SPI frame size in bits */
#define MAX_FRAME_SIZE              32          /**< Maximum SPI frame size in bits */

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
    uint32_t            dma_instance;   /**< SPI DMA instance */
    uint32_t            dma_tx_channel; /**< SPI DMA TX channel */
    uint32_t            dma_rx_channel; /**< SPI DMA RX channel */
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
        .dma_instance = 0,                       \
        .dma_tx_channel = 0,                     \
        .dma_rx_channel = 0,                     \
    };
SOC_SPI_LIST
#undef SPI_CTX

static spi_ctx_t * const spi_ctx_map[SPI_INSTANCE_COUNT] = {
    #define SPI_CTX(ID, BASE, MODE, IRQ, FIFO, CLK) (&ctx_##ID),
    SOC_SPI_LIST
    #undef SPI_CTX
};

__STATIC_INLINE uint32_t spi_get_frame_bits(const spi_ctx_t *ctx)
{
    return SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(ctx->base), DFS_32) + 1U;
}

__STATIC_INLINE uint32_t spi_get_frame_bytes(const spi_ctx_t *ctx)
{
    uint32_t frame_bits = spi_get_frame_bits(ctx);
    if (frame_bits <= 8U) {
        return 1U;
    }
    if (frame_bits <= 16U) {
        return 2U;
    }
    return 4U;
}

__STATIC_INLINE uint32_t spi_xfer_read_element(const spi_xfer_config_t *xfer,
                                               uint32_t index, uint32_t frame_bytes)
{
    switch (frame_bytes) {
    case 1U:
        return ((const uint8_t *)xfer->tx_buff)[index];
    case 2U:
        return ((const uint16_t *)xfer->tx_buff)[index];
    default:
        return ((const uint32_t *)xfer->tx_buff)[index];
    }
}

__STATIC_INLINE void spi_xfer_write_element(spi_xfer_config_t *xfer, uint32_t index,
                                            uint32_t frame_bytes, uint32_t data)
{
    switch (frame_bytes) {
    case 1U:
        ((uint8_t *)xfer->rx_buff)[index] = (uint8_t)data;
        break;
    case 2U:
        ((uint16_t *)xfer->rx_buff)[index] = (uint16_t)data;
        break;
    default:
        ((uint32_t *)xfer->rx_buff)[index] = data;
        break;
    }
}

static int spi_irq_wrapper(unsigned int param)
{
    spi_transfer_non_blocking_interrupt((spi_instance_en)param);
    return 0;
}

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
    irq_request((unsigned int)ctx->int_vec_num,
                      SPI_IRQ_DEFAULT_PRIORITY,
                      spi_irq_wrapper,
                      (unsigned int)id);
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
    irq_release((unsigned int)ctx->int_vec_num);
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
    uint32_t spi_base_clock_khz;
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
        clk_get_rate(ctx->clk_id, &spi_base_clock_khz);
        spi_divider = SPI_CALC_DIVIDER(spi_base_clock_khz, config->spi_clk_freq_khz);
        spi_divider &= ~1;
        if (spi_divider == 0) {
            spi_divider = SPI_MIN_LEGAL_DIV_VALUE;
        }
        SPI_BAUDR(ctx->base) = spi_divider;
        if (achieved_clk_rate_khz) {
            *achieved_clk_rate_khz = spi_base_clock_khz / spi_divider;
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
    uint32_t spi_base_clock_khz = 0;
    uint32_t reg_val = SPI_CTRLR0(ctx->base);
    config->frame_size = SPI_REG_GET_FIELD(CTRLR0, reg_val, DFS_32) + 1;
    uint32_t cpol = SPI_REG_GET_FIELD(CTRLR0, reg_val, SCPOL);
    uint32_t cpha = SPI_REG_GET_FIELD(CTRLR0, reg_val, SCPH);
    config->clock_mode = (spi_sclk_mode_en)((cpol << 1) | cpha);
    config->xfer_mode = (spi_xfer_mode_en)SPI_REG_GET_FIELD(CTRLR0, reg_val, TMOD);
    clk_get_rate(ctx->clk_id, &spi_base_clock_khz);
    uint32_t baud_rate = SPI_BAUDR(ctx->base);
    if (ctx->is_controller) {
        if (baud_rate == 0) {
            return SPI_ERROR_BAUDRATE;
            }
        }
    uint32_t actual_clk_khz = (spi_base_clock_khz / baud_rate) / 1000U;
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
    uint32_t frame_bytes = spi_get_frame_bytes(ctx);
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(ctx->base), TMOD);
    if (tmod == SPI_RECEIVE_ONLY && ctx->is_controller) {
        spi_disable(id);
        /* NDF = transfer size - 1 */
        SPI_REG_SET_FIELD(CTRLR1, base, NDF, xfer->xfer_size - 1);
        spi_enable(id);
        spi_write_tx_data(id, xfer->tx_dummy);
        ctx->tx_index++;
    }
    uint32_t wait_guard = 0;
    while ((ctx->tx_index < total) || (ctx->rx_index < total)) {
    if (tmod != SPI_TRANSMIT_ONLY) {
        while (spi_rx_fifo_not_empty(id) && ctx->rx_index < total) {
            uint32_t rx_data = spi_read_rx_data(id);
            if (xfer->rx_buff) {
                spi_xfer_write_element(xfer, ctx->rx_index, frame_bytes, rx_data);
            }
            ctx->rx_index++;
        }
    }

    if (tmod != SPI_RECEIVE_ONLY) {
        if (ctx->tx_index < total && spi_tx_fifo_not_full(id)) {
            uint32_t tx_data = xfer->tx_buff ?
                                spi_xfer_read_element(xfer, ctx->tx_index, frame_bytes) :
                                xfer->tx_dummy;
            spi_write_tx_data(id, tx_data);
            ctx->tx_index++;
        }

        if (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY) {
            wait_guard = 0;
            while (!(spi_rx_fifo_not_empty(id) && ctx->rx_index < total)) {
                if (++wait_guard > timeout_guard) {
                    return SPI_ERROR_TIMEOUT;
                }
            }
        }
    }

    if (++loop_guard > timeout_guard) {
        return SPI_ERROR_TIMEOUT;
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
    uint32_t frame_bytes = spi_get_frame_bytes(ctx);
    /* Reset indices and transfer context */
    ctx->tx_index = 0;
    ctx->rx_index = 0;
    ctx->xfer = xfer;
    ctx->callback = xfer->callback;
    int fifo_depth = ctx->fifo_size;
    int max_threshold = fifo_depth >> 1;
    int rx_th = (xfer->xfer_size < (fifo_depth >> 1)) ? (xfer->xfer_size - 1) : ((fifo_depth >> 1) - 1);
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
    irq_clear_pending(ctx->int_vec_num);
    irq_disable((unsigned int)ctx->int_vec_num);
    /* Manually drain any residual data in the RX FIFO before starting the new transfer */
    while (spi_get_num_in_rx_fifo(id)) {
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
            SPI_IMR(base) |= SPI_IMR__RXFIM_MASK;
            spi_write_tx_data(id, xfer->tx_dummy);
            ctx->tx_index = 1;
        }
        else {
            spi_set_rx_fifo_trig_level(id, rx_th);
            SPI_IMR(base) |= SPI_IMR__RXFIM_MASK;
        }
    }
    else {
        if (tmod != SPI_TRANSMIT_ONLY) {
           spi_set_rx_fifo_trig_level(id, rx_th);
           SPI_IMR(base) |= SPI_IMR__RXFIM_MASK;
        }
        else {
            tx_th = (xfer->xfer_size <= fifo_depth) ? 0 : (fifo_depth >> 1);
            spi_set_tx_fifo_trig_level(id, tx_th);
            SPI_IMR(base) |= SPI_IMR__TXEIM_MASK;
        }
        int fifo_tx = spi_get_num_in_tx_fifo(id);
        while ((fifo_tx < fifo_depth) && (ctx->tx_index < xfer->xfer_size)) {
            uint32_t data = xfer->tx_buff ?
                            spi_xfer_read_element(xfer, ctx->tx_index, frame_bytes) :
                            xfer->tx_dummy;
            spi_write_tx_data(id, data);
            ctx->tx_index++;
            fifo_tx++;
        }
    }
    ctx->rx_th = rx_th;
    ctx->tx_th = tx_th;
    irq_enable((unsigned int)ctx->int_vec_num);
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
    int fifo_depth = ctx->fifo_size;
    int max_threshold = ctx->fifo_size >> 1;
    uint32_t frame_bytes = spi_get_frame_bytes(ctx);
    int rx_th;
    if (xfer->xfer_size == 1) {
        rx_th = 0;
    } else if (xfer->xfer_size <= max_threshold) {
        rx_th = xfer->xfer_size - 1;
    } else {
        rx_th = max_threshold - 1;
    }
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
        uint32_t rx_count = spi_get_num_in_rx_fifo(id);
        while (rx_count && ctx->rx_index < total) {
            uint32_t data = spi_read_rx_data(id);
            if (xfer->rx_buff) {
                spi_xfer_write_element(xfer, ctx->rx_index, frame_bytes, data);
            }
            ctx->rx_index++;
            rx_count--;
        }

        if (ctx->rx_index >= total) {
            spi_transfer_abort(id);
            if (xfer->callback) {
                xfer->callback(SPI_TRANSFER_DONE, xfer->user_data);
            }
            return;
        } else {
            uint32_t remaining = total - ctx->rx_index;
            int new_rx_th;
            if (remaining == 1) {
                new_rx_th = 0;
            } else if (remaining <= max_threshold) {
                new_rx_th = remaining - 1;
            } else {
                new_rx_th = max_threshold - 1;
            }
            if (new_rx_th != ctx->rx_th) {
                ctx->rx_th = new_rx_th;
                spi_set_rx_fifo_trig_level(id, ctx->rx_th);
            }
        }
    }
    /* TX */
    if (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY) {
        int fifo_tx = spi_get_num_in_tx_fifo(id);
        while ((fifo_tx < fifo_depth) && (ctx->tx_index < total)) {
            uint32_t data = xfer->tx_buff
                            ? spi_xfer_read_element(xfer, ctx->tx_index, frame_bytes)
                            : xfer->tx_dummy;
            spi_write_tx_data(id, data);
            ctx->tx_index++;
            fifo_tx++;
        }

        uint32_t remaining = total - ctx->tx_index;

        if (xfer->wait_for_tx_fifo_drain) {
            if (tmod == SPI_TRANSMIT_ONLY &&
                ctx->tx_index >= total &&
                spi_get_num_in_tx_fifo(id) == 0) {
                spi_transfer_abort(id);
                if (xfer->callback) {
                    xfer->callback(SPI_TRANSFER_DONE, xfer->user_data);
                }
            } else {
                ctx->tx_th = (remaining < (fifo_depth >> 1)) ? 0 : (fifo_depth >> 1);
                spi_set_tx_fifo_trig_level(id, ctx->tx_th);
            }
        } else {
            if (tmod == SPI_TRANSMIT_ONLY &&
                ctx->tx_index >= total &&
                spi_get_num_in_tx_fifo(id) != 0) {
                spi_transfer_abort(id);
                if (xfer->callback) {
                    xfer->callback(SPI_ALL_DATA_IN_FIFO, xfer->user_data);
                }
            } else {
                if (remaining == 0) {
                    ctx->tx_th = 0;
                } else if (remaining <= (fifo_depth >> 1)) {
                    ctx->tx_th = 0;
                } else {
                    ctx->tx_th = (fifo_depth >> 1);
                }
                spi_set_tx_fifo_trig_level(id, ctx->tx_th);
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
    irq_clear_pending(ctx->int_vec_num);
    irq_disable(ctx->int_vec_num);

#if CONFIG_MODULE_DMA_ENABLED
    SPI_REG_Type *base = ctx->base;
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(base), TMOD);
    bool tx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY);
    bool rx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY);

    if (tx_enable) {
        (void)dma_disable_ints(ctx->dma_instance, ctx->dma_tx_channel,
                               (DMA_INT_DONE | DMA_INT_ERROR));
        SPI_DMACR(base) &= ~SPI_DMACR__TDMAE_MASK;
        SPI_DMATDLR(base) = SPI_DMATDLR__DMATDL_SET(0);
        (void)dma_abort_transfer(ctx->dma_instance, ctx->dma_tx_channel);
        ctx->dma_tx_channel = 0;
    }
    if (rx_enable) {
        (void)dma_disable_ints(ctx->dma_instance, ctx->dma_rx_channel,
                               (DMA_INT_DONE | DMA_INT_ERROR));
        SPI_DMACR(base) &= ~SPI_DMACR__RDMAE_MASK;
        SPI_DMARDLR(base) = SPI_DMARDLR__DMARDL_SET(0);
        (void)dma_abort_transfer(ctx->dma_instance, ctx->dma_rx_channel);
        ctx->dma_rx_channel = 0;
    }
#endif
    return SPI_OK;
}

#if CONFIG_MODULE_DMA_ENABLED
/**
 * \brief Frees the DMA channel used by the SPI block.
 *
 * This function is used to free the DMA channel used by the SPI block after
 * a DMA transfer has completed. It is the responsibility of the caller
 * to ensure that the DMA transfer has completed before calling this
 * function.
 *
 * \param id SPI instance ID.
 *
 * \return \ref spi_status_en
 */
static dma_status_en spi_free_dma_channel(spi_instance_en id)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    SPI_REG_Type *base = ctx->base;

    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(base), TMOD);

    bool tx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY);
    bool rx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY);
    bool rx_dma_enable = rx_enable && ctx->xfer && (ctx->xfer->rx_buff != NULL);

    if (tx_enable) {
        rc = dma_disable_ints(ctx->dma_instance, ctx->dma_tx_channel,
                              (DMA_INT_DONE | DMA_INT_ERROR));
        if (rc != DMA_OK) {
            return rc;
        }
        SPI_DMACR(base) &= ~SPI_DMACR__TDMAE_MASK;
        SPI_DMATDLR(base) = SPI_DMATDLR__DMATDL_SET(0);
        rc = dma_abort_transfer(ctx->dma_instance, ctx->dma_tx_channel);
        if (rc != DMA_OK) {
            return rc;
        }
        ctx->dma_tx_channel = 0;
    }
    if (rx_dma_enable) {
        rc = dma_disable_ints(ctx->dma_instance, ctx->dma_rx_channel,
                              (DMA_INT_DONE | DMA_INT_ERROR));
        if (rc != DMA_OK) {
            return rc;
        }
        SPI_DMACR(base) &= ~SPI_DMACR__RDMAE_MASK;
        SPI_DMARDLR(base) = SPI_DMARDLR__DMARDL_SET(0);
        rc = dma_abort_transfer(ctx->dma_instance, ctx->dma_rx_channel);
        if (rc != DMA_OK) {
            return rc;
        }
        ctx->dma_rx_channel = 0;
    }

    return DMA_OK;
}

/**
 * \brief   Requests DMA channels for SPI DMA transfer.
 *
 * This function allocates DMA channels for SPI DMA transfer based on the provided
 * attributes. It should be called before calling `spi_dma_transfer` to enable DMA
 * transfer mode.
 *
 * \param   id      SPI instance ID.
 * \param   dma_instance DMA instance ID.
 * \param   tx_channel Whether to request a DMA channel for transmit.
 * \param   rx_channel Whether to request a DMA channel for receive.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static dma_status_en spi_request_dma_channel(spi_instance_en id, dma_instance_en dma_instance,
                                             bool tx_channel, bool rx_channel)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    ctx->dma_instance = dma_instance;

    dma_channel_attr_t req_attr_common = {
        .is_free           = true,
        .security          = DMA_SECURITY_SECURE,
        .required_fifo_depth = DMA_CHANNEL_FIFO_DEPTH_ANY,
        .support_2d        = false,
        .template_supported = false,
        .cmd_link_supported = false,
    };

    if (tx_channel) {
        dma_channel_attr_t req_attr = req_attr_common;
        rc = dma_peripheral_channel_request(ctx->dma_instance, &ctx->dma_tx_channel,
                                            &req_attr, DMA_PERIPH_SPI,
                                            (uint32_t)id, true);
        if (rc != DMA_OK) {
            return rc;
        }
    }

    if (rx_channel) {
        dma_channel_attr_t req_attr = req_attr_common;
        rc = dma_peripheral_channel_request(ctx->dma_instance, &ctx->dma_rx_channel,
                                            &req_attr, DMA_PERIPH_SPI,
                                            (uint32_t)id, false);
        if (rc != DMA_OK) {
            if (tx_channel) {
                (void)dma_disable_ints(ctx->dma_instance, ctx->dma_tx_channel,
                                       (DMA_INT_DONE | DMA_INT_ERROR));
                SPI_DMACR(ctx->base) &= ~SPI_DMACR__TDMAE_MASK;
                SPI_DMATDLR(ctx->base) = SPI_DMATDLR__DMATDL_SET(0);
                (void)dma_free_channel(ctx->dma_instance, ctx->dma_tx_channel);
                ctx->dma_tx_channel = 0;
            }
            return rc;
        }
    }

    return rc;
}

/**
 * \brief   Configures DMA channels for SPI DMA transfer.
 *
 * This function configures DMA channels for SPI DMA transfer based on the provided
 * attributes. It should be called after calling `spi_request_dma_channel` to
 * configure DMA transfer mode.
 *
 * \param   id      SPI instance ID.
 * \param   tx_config Whether to configure a DMA channel for transmit.
 * \param   rx_config Whether to configure a DMA channel for receive.
 * \param   tx_buff  Pointer to the transmit buffer.
 * \param   rx_buff  Pointer to the receive buffer.
 * \param   size    Size of the transmit and receive buffers.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static dma_status_en spi_config_dma_channel(spi_instance_en id, bool tx_config, bool rx_config,
                                            void *tx_buff, void *rx_buff, uint32_t size)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    uint32_t frame_bytes = spi_get_frame_bytes(ctx);
    dma_unit_size_en unit = DMA_UNIT_SIZE_1BYTE;
    if (frame_bytes == 2U) {
        unit = DMA_UNIT_SIZE_2BYTES;
    } else if (frame_bytes >= 4U) {
        unit = DMA_UNIT_SIZE_4BYTES;
    }

    dma_burst_size_en burst = DMA_BURST_SIZE_1;
    if (ctx->fifo_size >= 4) {
        burst = DMA_BURST_SIZE_4;
    }

    dma_channel_config_t config_1d_spi = {
        .mode = DMA_TRANSFER_MODE_1D,
        .config_1d = {
            .x_type           = DMA_OP_CONTINUE,
            .src_addr         = (uintptr_t)NULL,
            .dest_addr        = (uintptr_t)NULL,
            .transfer_size    = size,
            .unit_size        = unit,
            .src_burst_size   = burst,
            .dest_burst_size  = burst,
            .src_x_increment  = 1,
            .dest_x_increment = 0,
            .fill_value       = 0,
            .template_config  = { 0 },
            .link_addr        = 0
        },
        /* Security and privilege attributes */
        .priority           = 0,
        .src_security       = DMA_SECURITY_SECURE,
        .dest_security      = DMA_SECURITY_SECURE,
        .src_privilege      = DMA_PRIVILEGE_PRIVILEGED,
        .dest_privilege     = DMA_PRIVILEGE_PRIVILEGED,
        .src_trigger        = { 0 },
        .dest_trigger       = { 0 },
        .auto_restart.enable_auto_restart = 0,
        .auto_restart.infinite_restart = 0,
        .reg_reload_type    = DMA_REG_RELOAD_DISABLED,
        .callback           = NULL,
        .user_data          = NULL
    };

    uint32_t periph_addr = (uintptr_t)&SPI_DR(ctx->base, 0);

    /* TX config */
    if (tx_config) {
        if (tx_buff) {
            /* Normal TX transfer */
            config_1d_spi.config_1d.src_addr = (uintptr_t)tx_buff;
            config_1d_spi.config_1d.src_x_increment = 1;
        } else if (rx_config) {
            /* Dummy transmit allowed only when RX is also enabled (RX-only mode) */
            config_1d_spi.config_1d.src_addr = 0U;
            config_1d_spi.config_1d.src_x_increment = 0;
            config_1d_spi.config_1d.fill_value = ctx->xfer ? ctx->xfer->tx_dummy : 0U;
        } else {
            /* Invalid: TX requested without buffer and not in RX mode */
            return DMA_ERROR_INVALID_CONFIG;
        }

        config_1d_spi.config_1d.dest_addr = periph_addr;
        config_1d_spi.config_1d.dest_x_increment = 0;

        rc = dma_prepare_transfer(ctx->dma_instance, ctx->dma_tx_channel, &config_1d_spi);
        if (rc != DMA_OK) {
            return rc;
        }
    }
    /* RX config */
    if (rx_config) {
        if (!rx_buff) {
            return DMA_ERROR_INVALID_CONFIG;
        }
        config_1d_spi.config_1d.src_addr = periph_addr;
        config_1d_spi.config_1d.dest_addr = (uintptr_t)rx_buff;
        config_1d_spi.config_1d.src_x_increment = 0;
        config_1d_spi.config_1d.dest_x_increment = 1;
        rc = dma_prepare_transfer(ctx->dma_instance, ctx->dma_rx_channel, &config_1d_spi);
        if (rc != DMA_OK) {
            return rc;
        }
    }

    return rc;
}

/**
 * \brief Configures DMA hardware trigger settings for SPI DMA transfer.
 *
 * Configures DMA hardware trigger settings for SPI DMA transfer based on the provided
 * attributes. It should be called before calling `spi_dma_transfer` to enable DMA
 * transfer mode.
 *
 * \param id SPI instance ID.
 * \param tx_enable Whether to enable DMA transmit mode.
 * \param rx_enable Whether to enable DMA receive mode.
 *
 * \return DMA_OK on success, error code otherwise.
 */
static dma_status_en spi_config_dma_hw_trigger(spi_instance_en id, bool tx_enable, bool rx_enable)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    dma_hw_trigger_config_t hw_cfg = {
        .trig_type  = DMA_TRIG_HW_REQ,
        .mode       = DMA_HW_TRIG_MODE_PERIPHERAL,
        .block_size = 1
    };

    if (tx_enable) {
        rc = dma_peripheral_get_trigger_sel(ctx->dma_instance, DMA_PERIPH_SPI,
                                            (uint32_t)id, true, &hw_cfg.trig_in_sel);
        if (rc != DMA_OK) {
            return rc;
        }
        hw_cfg.trig_in_event = DMA_TRIGGER_DEST;
        rc = dma_hw_trig_config(ctx->dma_instance, ctx->dma_tx_channel, &hw_cfg);
        if (rc != DMA_OK) {
            return rc;
        }
    }

    if (rx_enable) {
        rc = dma_peripheral_get_trigger_sel(ctx->dma_instance, DMA_PERIPH_SPI,
                                            (uint32_t)id, false, &hw_cfg.trig_in_sel);
        if (rc != DMA_OK) {
            return rc;
        }
        hw_cfg.trig_in_event = DMA_TRIGGER_SOURCE;
        rc = dma_hw_trig_config(ctx->dma_instance, ctx->dma_rx_channel, &hw_cfg);
        if (rc != DMA_OK) {
            return rc;
        }
    }

    return rc;
}

/**
 * \brief Starts a DMA transfer on the specified SPI instance.
 *
 * Enables the configured DMA channels and begins transfer.
 *
 * \param id SPI instance ID.
 * \param tx_enable Whether to enable DMA transmit mode.
 * \param rx_enable Whether to enable DMA receive mode.
 *
 * \return DMA_OK on success, error code otherwise.
 */
static dma_status_en spi_start_dma(spi_instance_en id, bool tx_enable, bool rx_enable)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    if (tx_enable) {
        rc = dma_peripheral_unmask_request(ctx->dma_instance, ctx->dma_tx_channel, true);
        if (rc != DMA_OK) {
            return rc;
        }
        rc = dma_start_transfer(ctx->dma_instance, ctx->dma_tx_channel);
        if (rc != DMA_OK) {
            return rc;
        }
    }
    if (rx_enable) {
        rc = dma_peripheral_unmask_request(ctx->dma_instance, ctx->dma_rx_channel, false);
        if (rc != DMA_OK) {
            return rc;
        }
        rc = dma_start_transfer(ctx->dma_instance, ctx->dma_rx_channel);
        if (rc != DMA_OK) {
            return rc;
        }
    }

    return rc;
}

/**
 * \brief Waits for DMA transfer to complete.
 *
 * Waits for DMA transfer to complete. Blocks until both transmit and receive DMA
 * transfers are complete or a timeout occurs.
 *
 * \param id SPI instance ID.
 * \param max_poll_loops Maximum number of times to poll for DMA transfer completion.
 *
 * \return SPI_OK if both transfers are complete, SPI_ERROR_TIMEOUT if a timeout occurs.
 */
spi_status_en spi_dma_xfer_done(spi_instance_en id, uint32_t max_poll_loops)
{
    uint32_t status = 0, remaining = 0;
    uint32_t last_tx_remaining = 0, last_rx_remaining = 0;
    uint32_t idle_count = 0;
    bool tx_done = true, rx_done = true;
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }

    SPI_REG_Type *base = ctx->base;
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(base), TMOD);
    bool tx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY);
    bool rx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY);

    while (1) {
        if (tx_enable) {
            rc = dma_get_status(ctx->dma_instance, ctx->dma_tx_channel, &status);
            if (rc != DMA_OK) {
                goto free_dma;
            }

            rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_tx_channel, &remaining);
            if (rc != DMA_OK) {
                goto free_dma;
            }

            if (remaining != last_tx_remaining) {
                last_tx_remaining = remaining;
                idle_count = 0;
            }
            tx_done = DMA_IS_DONE(status) && (remaining == 0);
        }

        if (rx_enable) {
            rc = dma_get_status(ctx->dma_instance, ctx->dma_rx_channel, &status);
            if (rc != DMA_OK) {
                goto free_dma;
            }

            rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_rx_channel, &remaining);
            if (rc != DMA_OK) {
                goto free_dma;
            }

            if (remaining != last_rx_remaining) {
                last_rx_remaining = remaining;
                idle_count = 0;
            }
            rx_done = DMA_IS_DONE(status) && (remaining == 0);
        }

        if ((!tx_enable || tx_done) && (!rx_enable || rx_done)) {
            if (tx_enable && tx_done) {
                rc = dma_get_status(ctx->dma_instance, ctx->dma_tx_channel, &status);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_tx_channel, &remaining);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                LOG_INFO(LOG_MOD_SPI,
                        "SPI Instance = %d, TX status = %x, remaining = %x, channel = %d\n",
                         id, status, remaining, ctx->dma_tx_channel);
            }

            if (rx_enable && rx_done) {
                rc = dma_get_status(ctx->dma_instance, ctx->dma_rx_channel, &status);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_rx_channel, &remaining);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                LOG_INFO(LOG_MOD_SPI, "SPI Instance = %d, RX status = %x, \
                         remaining = %x, channel = %d\n", \
                         id, status, remaining, ctx->dma_rx_channel);
            }

            if ((spi_free_dma_channel(id)) != DMA_OK) {
                return SPI_ERROR_DMA_FAILED;
            }
            return SPI_OK;
        }

        idle_count++;
        if (idle_count > max_poll_loops) {
            if (tx_enable) {
                rc = dma_get_status(ctx->dma_instance, ctx->dma_tx_channel, &status);
                if (rc != DMA_OK)
                {
                    goto free_dma;
                }

                rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_tx_channel, &remaining);
                if (rc != DMA_OK)
                {
                    return SPI_ERROR_DMA_FAILED;
                }

                LOG_ERROR(LOG_MOD_SPI,
                          "SPI Instance = %d, TX Timeout! status = %x, \
                          remaining = %x, channel = %d\n", \
                          id, status, remaining, ctx->dma_tx_channel);

                goto free_dma;
            }
            if (rx_enable) {
                rc = dma_get_status(ctx->dma_instance, ctx->dma_rx_channel, &status);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                rc = dma_get_remaining_bytes(ctx->dma_instance, ctx->dma_rx_channel, &remaining);
                if (rc != DMA_OK) {
                    goto free_dma;
                }

                LOG_ERROR(LOG_MOD_SPI,
                          "SPI Instance = %d, RX Timeout! status = %x, \
                          remaining = %x, channel = %d\n", \
                          id, status, remaining, ctx->dma_rx_channel);

                goto free_dma;
            }
        }
        /* Small delay to yield CPU — prevents tight polling */
        vTaskDelay(pdMS_TO_TICKS(1));
    }

    return SPI_OK;

free_dma: {
    rc = spi_free_dma_channel(id);
    if (rc != DMA_OK) {
        LOG_ERROR(LOG_MOD_UART, "spi_free_dma_channel(%d) failed with %d\n", id, rc);
        return SPI_ERROR_DMA_FAILED;
    }
    return SPI_ERROR_DMA_FAILED;
}
}

/**
 * @brief   Perform a full-duplex SPI transfer using DMA.
 *
 * This function starts a full-duplex SPI transfer using DMA. It will
 * initiate the transfer and return immediately. The caller is responsible
 * for ensuring that the DMA transfer has completed before calling
 * `spi_free_dma_channel` to free the DMA channel.
 *
 * @param   id SPI instance ID.
 * @param   xfer transfer configuration structure (by value, not pointer).
 *
 * @return  Status code indicating success or the reason for failure.
 */
spi_status_en spi_dma_transfer(spi_instance_en id, dma_instance_en dma_instance,
                               spi_xfer_config_t *xfer)
{
    dma_status_en rc = DMA_OK;
    spi_ctx_t *ctx = get_spi_ctx(id);
    if (!ctx) {
        return SPI_ERROR_PARAMETER;
    }

    SPI_REG_Type *base = ctx->base;

    ctx->xfer = xfer;
    ctx->callback = xfer->callback;
    int fifo = ctx->fifo_size;

    while (spi_get_num_in_rx_fifo(id) && ctx->rx_index < xfer->xfer_size) {
        spi_read_rx_data(id);
    }

    /* Determine TMOD */
    int tmod = SPI_REG_GET_FIELD(CTRLR0, SPI_CTRLR0(base), TMOD);

    bool tx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_TRANSMIT_ONLY);
    bool rx_enable = (tmod == SPI_TRANSMIT_AND_RECEIVE || tmod == SPI_RECEIVE_ONLY);

    if (tmod == SPI_RECEIVE_ONLY && ctx->is_controller) {
        spi_disable(id);
        SPI_REG_SET_FIELD(CTRLR1, ctx->base, NDF, xfer->xfer_size - 1);
        spi_enable(id);

        SPI_DMACR(ctx->base) = SPI_DMACR__RDMAE_SET(1);
        SPI_DMARDLR(ctx->base) = SPI_DMARDLR__DMARDL_SET(1);

        rc = spi_request_dma_channel(id, dma_instance, false, true);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_request_dma_channel(%d) failed with %d\n", id, rc);
            return SPI_ERROR_DMA_FAILED;
        }

        rc = spi_config_dma_channel(id, false, true, NULL, xfer->rx_buff, xfer->xfer_size);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_config_dma_channel(%d) failed with %d\n", id, rc);
            goto free_dma;
        }

        rc = spi_config_dma_hw_trigger(id, false, true);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_config_dma_hw_trigger(%d) failed with %d\n", id, rc);
            goto free_dma;
        }

        rc = spi_start_dma(id, false, true);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_start_dma(%d) failed with %d\n", id, rc);
            goto free_dma;
        }

        spi_write_tx_data(id, xfer->tx_dummy);
    }
    else if (tx_enable || rx_enable) {
        if (tx_enable) {
            SPI_DMACR(ctx->base) |= SPI_DMACR__TDMAE_SET(1);
            SPI_DMATDLR(ctx->base) = SPI_DMATDLR__DMATDL_SET(fifo);
        }

        if (rx_enable) {
            SPI_DMACR(ctx->base) |= SPI_DMACR__RDMAE_SET(1);
            SPI_DMARDLR(ctx->base) = SPI_DMARDLR__DMARDL_SET(0);
        }

        rc = spi_request_dma_channel(id, dma_instance, tx_enable, rx_enable);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_request_dma_channel(%d) failed with %d\n", id, rc);
            return SPI_ERROR_DMA_FAILED;
        }

        rc = spi_config_dma_channel(id, tx_enable, rx_enable, xfer->tx_buff,
                                    xfer->rx_buff, xfer->xfer_size);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_config_dma_channel(%d) failed with %d\n", id, rc);
            goto free_dma;
        }

        rc = spi_config_dma_hw_trigger(id, tx_enable, rx_enable);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_config_dma_hw_trigger(%d) failed with %d\n", id, rc);
            goto free_dma;
        }

        rc = spi_start_dma(id, tx_enable, rx_enable);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_start_dma(%d) failed with %d\n", id, rc);
            goto free_dma;
        }
    }

    return SPI_OK;

    free_dma:
       /* Ensure DMA channels freed on error */
        rc = spi_free_dma_channel(id);
        if (rc != DMA_OK) {
            LOG_ERROR(LOG_MOD_SPI, "spi_free_dma_channel(%d) failed with %d\n", id, rc);
        }
        return SPI_ERROR_DMA_FAILED;
}
#endif /* CONFIG_MODULE_DMA_ENABLED */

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
