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
 * \file    uart.c
 *
 * \brief   This file contains API and local functions of the generic UART driver for
 *			an instance of the Synaptics UART peripheral
*/

/*******************************************************************************
*                               Include files
*******************************************************************************/

#include <stdint.h>
// #include "RTE_Components.h"									// for UART IRQ definitions
#include "syna_device.h"								// for UART IRQ definitions

#include "uart.h"
#include "irq.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/

/** \brief Oversampling factor used for baud rate generation. */
#define BAUDRATE_FACTOR             16.0

/** \brief Mask representing all UART interrupts. */
#define UART_INT_MASK               (UART_RX_INT | UART_TX_INT | UART_ERROR_INT | UART_MODEM_INT)

/** \brief Invalid interrupt */
#define INVALID_INT                 -127

/** \brief Default IRQ priority for UART */
#define UART_IRQ_DEFAULT_PRIORITY   6U

/*******************************************************************************
*                            Type Definitions
*******************************************************************************/

/**
 * \brief Generic data buffer structure used for UART transfers.
 *
 * Used for tracking transfer buffers during UART transmission or reception.
 */
typedef struct {
    char *addr;        /**< Start address of the data buffer. */
    uint32_t len;      /**< Total buffer length in bytes. */
    uint32_t offset;   /**< Current byte offset during read/write operations. */
} data_buf_t;

/**
 * \brief UART runtime context structure.
 *
 * Holds complete configuration, hardware status, buffers, and callbacks for a UART instance.
 */
typedef struct {
    UART_REG_TYPE *base;                   /**< Pointer to UART peripheral base address */
    uint32_t fifo_size; 	           /**< FIFO length */
    clk_ids_en clk_id;                 /**< Clock ID */
    IRQn_Type irqn;                        /**< IRQ number */
    uart_hw_status_t hw_status;            /**< Current hardware status of UART */
    bool initialized;                      /**< initialization flag */
    data_buf_t tx_buf;                     /**< Transmit data buffer */
    data_buf_t rx_buf;                     /**< Receive data buffer */
    uart_cb_t event_cb_func;               /**< Pointer to client event callback function */
    void *user_data;                       /**< user data passed to the callback */
    bool wait_for_tx_fifo_drain;           /**< from put_config->wait_for_tx_fifo_drain */
    bool suspended;                        /**< True if the UART instance is currently suspended */
    struct {
        uint32_t lcr;    /**< Saved Line Control Register */
        uint32_t ier;    /**< Saved Interrupt Enable Register */
        uint32_t mcr;    /**< Saved Modem Control Register */
        uint32_t sfe;    /**< Saved Shadow FIFO Enable register */
        uint32_t dll;    /**< Saved Divisor Latch Low */
        uint32_t dlh;    /**< Saved Divisor Latch High */
        uint32_t dlf;    /**< Saved Divisor Latch Fraction */
    } saved_state;
} uart_ctx_t;

/*******************************************************************************
*                            Variable Definitions
*******************************************************************************/

#define UART_CTX(id, BASE, CLK, IRQ, FIFO)               \
    static uart_ctx_t ctx_##id = {                       \
        .base = (UART_REG_TYPE *)(BASE),                 \
        .fifo_size = (FIFO),                             \
        .clk_id = (CLK),                                 \
        .irqn = (IRQ),                                   \
        .initialized = false,                            \
        .tx_buf = {0},                                   \
        .rx_buf = {0},                                   \
        .event_cb_func = NULL,                           \
        .user_data = NULL,                               \
        .wait_for_tx_fifo_drain = false                  \
    };
SOC_UART_LIST
#undef UART_CTX


static uart_ctx_t * const uart_ctx_map[UART_COUNT] = {
    #define UART_CTX(id, BASE, CLK, IRQ, FIFO) (&ctx_##id),
    SOC_UART_LIST
    #undef UART_CTX
};

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 *
 * \brief    Retrieves the UART context structure for the specified UART instance.
 * \param    id UART Instance ID.
 * \return   Pointer to the corresponding UART context.
 */

__STATIC_INLINE uart_ctx_t *get_uart_ctx(uart_instance_en id)
{
    return uart_ctx_map[id];
}

#ifdef CONFIG_SERVICE_PM_ENABLED
/*******************************************************************************
*                         PM Context & Ops Tables
*******************************************************************************/

static int uart_pm_suspend_cb(dev_pm_ctx_t *ctx)
{
    uart_instance_en id = (uart_instance_en)(uintptr_t)ctx->saved_ctx;
    uart_status_en rc = uart_suspend(id);
    if (rc == UART_OK) {
        ctx->state = DEV_SUSPENDED;
        return 0;
    }
    return (rc == UART_ERROR_BUSY) ? PM_ERR_BUSY : PM_ERR_OP_FAILED;
}

static int uart_pm_resume_cb(dev_pm_ctx_t *ctx)
{
    uart_instance_en id = (uart_instance_en)(uintptr_t)ctx->saved_ctx;
    uart_status_en rc = uart_resume(id);
    if (rc == UART_OK) {
        ctx->state = DEV_ACTIVE;
        return 0;
    }
    return PM_ERR_OP_FAILED;
}

static bool uart_pm_is_busy_cb(dev_pm_ctx_t *ctx)
{
    uart_instance_en id = (uart_instance_en)(uintptr_t)ctx->saved_ctx;
    uart_ctx_t *uctx = get_uart_ctx(id);
    return (uctx != NULL) && (uctx->hw_status.tx_busy || uctx->hw_status.rx_busy);
}

static dev_pm_ops_t uart_pm_ops = {
    .init            = NULL,
    .suspend         = uart_pm_suspend_cb,
    .resume          = uart_pm_resume_cb,
    .save_context    = NULL,
    .restore_context = NULL,
    .is_busy         = uart_pm_is_busy_cb,
};

/*
 * One static dev_pm_ctx_t + linker-section descriptor per UART instance.
 * pm_runtime_register_all_devices() picks these up at boot automatically.
 * saved_ctx carries the instance ID to the callbacks.
 */
#define UART_CTX(id_val, BASE, CLK, IRQ, FIFO)                               \
    static dev_pm_ctx_t __uart_pm_ctx_##id_val = {                           \
        .state        = DEV_ACTIVE,                                             \
        .caps         = (dev_pm_caps_t)(CAP_CLK_GATING | CAP_CONTEXT_SAVE), \
        .power_domain = DEV_PM_DOMAIN_SM,                                    \
        .clk_id       = (CLK),                                               \
        .saved_ctx    = (void *)(uintptr_t)(id_val),                         \
    };                                                                       \
    DECLARE_DEVICE_PM(id_val, PM_MODULE_##id_val, #id_val,                   \
                      &__uart_pm_ctx_##id_val, &uart_pm_ops);
SOC_UART_LIST
#undef UART_CTX

#endif /* CONFIG_SERVICE_PM_ENABLED */

void uart_isr(uart_instance_en id);

static int uart_irq_wrapper(unsigned int param)
{
    uart_isr((uart_instance_en)param);
    return 0;
}

/**
 *
 * \brief    Resets the UART Transmit FIFO, clearing all data in the FIFO.
 * \param    ctx Pointer to the UART context info structure.
 * \return   None
 */

__STATIC_INLINE void uart_reset_tx_fifo(uart_ctx_t *ctx)
{
    UART_SRR(ctx->base) = UART_REG_FIELD_MASK(SRR, XFR);
}

/**
 *
 * \brief    Resets the UART Receive FIFO, clearing all data in the FIFO.
 * \param    ctx Pointer to the UART context info structure.
 * \return   None
 */

__STATIC_INLINE void uart_reset_rx_fifo(uart_ctx_t *ctx)
{
    UART_SRR(ctx->base) = UART_REG_FIELD_MASK(SRR, RFR);
}

/**
 *
 * \brief    Resets the entire UART block, including both FIFOs and internal state.
 * \param    ctx Pointer to the UART context info structure.
 * \return   None
 */

__STATIC_INLINE void uart_reset_block(uart_ctx_t *ctx)
{
    UART_SRR(ctx->base) = UART_REG_FIELD_MASK(SRR, UR);
}

/**
 *
 * \brief    Checks for UART receive errors such as overrun, parity, framing, or break interrupt.
 * \param    lsr_val Value of the Line Status Register (LSR).
 * \return   Bitmask of receive errors (OE, PE, FE, BI). Returns 0 if no errors are detected.
 */

__STATIC_INLINE uint32_t uart_check_rx_error(uint32_t lsr_val)
{
    return ((lsr_val & UART_REG_FIELD_MASK(LSR, OE)) | (lsr_val & UART_REG_FIELD_MASK(LSR, PE)) |
             (lsr_val & UART_REG_FIELD_MASK(LSR, FE)) | (lsr_val & UART_REG_FIELD_MASK(LSR, BI)));
}

/**
 *
 * \brief    Calculates and returns 1/4 of the UART FIFO size.
 * \param    ctx Pointer to the UART context structure.
 * \return   One-quarter (1/4) of the FIFO size in bytes.
 */

__STATIC_INLINE uint32_t uart_get_fifo_quarter_len(const uart_ctx_t *ctx)
{
    return (ctx->fifo_size >> 2);
}

/**
 *
 * \brief    Calculates and returns 1/2 of the UART FIFO size.
 * \param    ctx Pointer to the UART context structure.
 * \return   One-half (1/2) of the FIFO size in bytes.
 */

__STATIC_INLINE uint32_t uart_get_fifo_half_len(const uart_ctx_t *ctx)
{
    return (ctx->fifo_size >> 1);
}

/**
 *
 * \brief    Calculates and returns 3/4 of the UART FIFO size.
 * \param    ctx Pointer to the UART context structure.
 * \return   Three-quarters (3/4) of the FIFO size in bytes.
 */

__STATIC_INLINE uint32_t uart_get_fifo_three_quarter_len(const uart_ctx_t *ctx)
{
    return uart_get_fifo_quarter_len(ctx) + uart_get_fifo_half_len(ctx);
}


/**
 *
 * \brief    Initializes the data buffer structure with the provided address and length.
 * \param    buf Pointer to the data buffer structure to be initialized.
 * \param    buf_addr Base address of the buffer.
 * \param    buf_len Length of the buffer in bytes.
 * \return   None
 */

static void init_buf(data_buf_t *buf, char *buf_addr, uint32_t buf_len)
{
    buf->addr = buf_addr;
    buf->len = buf_len;
    buf->offset = 0;
}

/**
 *
 * \brief    Calculates the integer and fractional baud rate divisors based on the requested
 *           baud rate and UART serial clock frequency.
 * \param    ctx Pointer to the UART context information structure.
 * \param    req_baud_rate Desired baud rate to be configured in bps.
 * \param    p_int_divisor Pointer to store the calculated integer divisor.
 * \param    p_frac_divisor Pointer to store the calculated fractional divisor.
 * \param    achieved_baudrate Pointer to store generated baudrate (in bps).
 * \return   Status code indicating success or the reason for failure.
 */

static uart_status_en uart_calc_divisors(uart_ctx_t *ctx, uint32_t req_baud_rate,
          uint32_t *p_int_divisor, uint32_t *p_frac_divisor, uint32_t *achieved_baudrate)
{
    uint32_t sclk; /* input serial clock frequency */
    float baud_rate_div;
    int int_part;
    float frac_part;
    uint32_t gen_baud_rate;
    /* turn off UART module? */
    if (req_baud_rate == 0) {
        *p_int_divisor = *p_frac_divisor = 0;
        return UART_OK;
    }

    if (req_baud_rate > UART_MAX_BAUD_RATE) {
        return UART_ERROR_BAUDRATE;
    }

    clk_get_rate(ctx->clk_id, &sclk);

    /* divider of the requested baud rate */
    baud_rate_div = (float)sclk / ((float)req_baud_rate * BAUDRATE_FACTOR);
    /* integer part of the divider (BRDi) */
    int_part = sclk / (req_baud_rate * BAUDRATE_FACTOR);
    if (int_part < 1) {
        return UART_ERROR_BAUDRATE;
    }
    *p_int_divisor = int_part;

    /* calculate the fractional divisor  */
    /* fractional part of the divider */
    frac_part = baud_rate_div - int_part;
    /* fractional divider (rounded) */
    *p_frac_divisor = (uint32_t)((frac_part * UART_FRAC_DIV_N_VALS) + 0.5);

    if (*p_frac_divisor == UART_FRAC_DIV_N_VALS) {
        *p_int_divisor += 1;
        *p_frac_divisor = 0;
    }

    /* calculate the generated baud rate */
    gen_baud_rate = (uint32_t)((float)sclk / (BAUDRATE_FACTOR * ((float)*p_int_divisor +
                                           (float)*p_frac_divisor / UART_FRAC_DIV_N_VALS)));

    /* Check whether the generated baud rate is within 2% of the desired baud rate */

    float baud_rate_diff = (((float)gen_baud_rate - (float)req_baud_rate)/
                                                            (float)req_baud_rate) * 100.0;

    if (baud_rate_diff > 2.0 || baud_rate_diff < -2.0) {
        return UART_ERROR_BAUDRATE;
    }

    if (achieved_baudrate) {
        *achieved_baudrate = gen_baud_rate;
    }

    return UART_OK;
}

/**
 *
 * \brief    Sets the UART baud rate by writing the integer and fractional divisors
 *           to the appropriate UART registers.
 *           This function enables the Divisor Latch Access Bit (DLAB) before updating
 *           the divisor registers and disables it afterward. The values are written to:
 *           - DLH: Divisor Latch High
 *           - DLL: Divisor Latch Low
 *           - DLF: Divisor Latch Fractional
 * \param    ctx Pointer to the UART context information structure.
 * \param    int_divisor Integer part of the baud rate divisor.
 * \param    frac_divisor Fractional part of the baud rate divisor.
 * \return   Status code indicating success or the reason for failure.
 */

static uart_status_en uart_set_divisors(uart_ctx_t *ctx, uint32_t int_divisor,
                                                                   uint32_t frac_divisor)
{
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 1); /* enable UART baud rate update (DLAB bit) */
    /* set baud rate divisor registers */
    UART_REG_SET_FIELD(DLH, ctx->base, dlh, (int_divisor >> 8) & 0xff);		/* set DLH */
    UART_REG_SET_FIELD(DLL, ctx->base, DLL, int_divisor & 0xff);		/* set DLL */
    UART_REG_SET_FIELD(DLF, ctx->base, DLF, frac_divisor & UART_FRAC_DIV_MASK); /* set DLF */
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 0);                                /* disable DLAB */
    return UART_OK;
}

/**
 *
 * \brief    Retrieves the currently configured UART baud rate.
 *           This function reads the integer and fractional baud rate divisor values
 *           from the UART hardware registers. It enables the Divisor Latch Access Bit
 *           (DLAB) to access the DLL, DLH, and DLF registers, then calculates the actual
 *           baud rate based on the source clock frequency and stores it.
 * \param    ctx Pointer to the UART context information structure.
 * \param    achieved_baudrate Pointer to variable where the calculated baud rate is stored.
 * \return   Status code indicating success or the reason for failure.
 */

static uart_status_en uart_get_baudrate(uart_ctx_t *ctx, uint32_t *achieved_baudrate)
{
    /* Enable Divisor Latch Access Bit (DLAB) to read baud rate divisors */
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 1);

    /* Read Divisor Latch High (DLH), Divisor Latch Low (DLL), and Divisor Latch Fraction (DLF) */
    uint32_t dlh = UART_REG_GET_FIELD(DLH, UART_DLH(ctx->base), dlh);
    uint32_t dll = UART_REG_GET_FIELD(DLL, UART_DLL(ctx->base), DLL);
    uint32_t dlf = UART_REG_GET_FIELD(DLF, UART_DLF(ctx->base), DLF);

    /* Disable DLAB after reading divisor values */
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 0);

    /* Combine integer divisor (dlh << 8 | dll) */
    uint32_t int_div = (dlh << 8) | dll;
    uint32_t frac_div = dlf;

    /* Prevent invalid divisor or divide-by-zero */
    if (int_div == 0) {
        if (achieved_baudrate) {
            *achieved_baudrate = 0;
        }
        return UART_ERROR_BAUDRATE;
    }

    /* Get source clock frequency for UART */
    uint32_t sclk;
    clk_get_rate(ctx->clk_id, &sclk);

    /* Calculate baud rate using formula:
     * baud_rate = sclk / (BAUDRATE_FACTOR * (int_div + frac_div / UART_FRAC_DIV_N_VALS))
     */
    float divisor = int_div + ((float)frac_div / UART_FRAC_DIV_N_VALS);

    if (achieved_baudrate) {
        *achieved_baudrate = (uint32_t)((float)sclk / (BAUDRATE_FACTOR * divisor));
    }

    return UART_OK;
}

/**
 *
 * \brief    Handles data transmission from the software buffer to the UART TX FIFO.
 *           Sends as many characters as the FIFO can accept. If all data is sent,
 *           it disables TX interrupts and triggers the completion callback.
 * \param    id UART Instance ID.
 * \param    lsr_val Current value of the UART Line Status Register (not used).
 * \return   None
 */

static void uart_handle_tx_FIFO(uart_instance_en id, uint32_t lsr_val)
{
    uint32_t enabled_ints_mask;

    uart_ctx_t *ctx = get_uart_ctx(id);

    int remaining = ctx->tx_buf.len - ctx->tx_buf.offset;
    int free_fifo = ctx->fifo_size - uart_get_num_in_tx_fifo(id);
    int to_send = MIN(remaining, free_fifo);
    char *p_buf = ctx->tx_buf.addr + ctx->tx_buf.offset;

    for (int i = 0; i < to_send; i++, p_buf++) {
        uart_put_char(id, *p_buf);
    }

    ctx->tx_buf.offset += to_send;
    remaining -= to_send;

    enabled_ints_mask = uart_get_enabled_ints(id);

    if (remaining == 0) {
        if (!ctx->wait_for_tx_fifo_drain) {
            /* Callback after FIFO is filled (not waiting for transmission to finish) */
            if (ctx->event_cb_func != NULL) {
                ctx->event_cb_func(UART_SUCCESS, ctx->user_data);
            }
            ctx->hw_status.tx_busy = 0;

            /* Disable TX interrupt alone */
            uart_enable_ints(id, (~UART_TX_INT & enabled_ints_mask));
            if (!(enabled_ints_mask & UART_INT_MASK)) {
                irq_disable((unsigned int)ctx->irqn);
            }
        }
        else {
            /* Wait for full transmission completion (FIFO + shift register)*/
            if (uart_get_num_in_tx_fifo(id) == 0) {
                /* Now everything has been transmitted — safe to callback */
                if (ctx->event_cb_func != NULL) {
                    ctx->event_cb_func(UART_SUCCESS, ctx->user_data);
                }
                ctx->hw_status.tx_busy = 0;

                /* Disable TX interrupt alone */
                uart_enable_ints(id, (~UART_TX_INT & enabled_ints_mask));
                if (!(enabled_ints_mask & UART_INT_MASK)) {
                    irq_disable((unsigned int)ctx->irqn);
                }
            }
            else {
                /* Wait for TEMT in next interrupt */
                uart_set_tx_fifo_trigger(id, UART_TX_FIFO_EMPTY);
                /* Enable TX interrupt alone */
                uart_enable_ints(id, (UART_TX_INT | enabled_ints_mask));
            }
        }
    }
    else {
        uart_set_tx_fifo_trigger(id, UART_TX_FIFO_TWO);
        /* Enable TX interrupt alone */
        uart_enable_ints(id, (UART_TX_INT | enabled_ints_mask));
    }
}

/**
 *
 * \brief    Handles UART receive FIFO logic during an interrupt. It reads available
 *           data from the RX FIFO into the software buffer. If the entire receive
 *           buffer has been filled, it disables relevant interrupts and notifies the client.
 * \param    id UART Instance ID.
 * \param    lsr_val Current value of the UART Line Status Register.
 * \return   None
 */

static void uart_handle_rx_FIFO(uart_instance_en id, uint32_t lsr_val)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    uint32_t enabled_ints_mask, new_mask;
    int n_remaining_items = ctx->rx_buf.len - ctx->rx_buf.offset;
    char *p_rx_buf = ctx->rx_buf.addr + ctx->rx_buf.offset;

    /* Drain until FIFO empty or buffer full */
     while ((UART_REG_GET_FIELD(LSR, UART_LSR(ctx->base), DR) != 0) && (n_remaining_items > 0)) {
        *p_rx_buf++ = uart_get_char(id);
        ctx->rx_buf.offset++;
        n_remaining_items--;
    }

    enabled_ints_mask = uart_get_enabled_ints(id);

    if (n_remaining_items == 0) {
        /* Disable RX interrupts */

        new_mask = enabled_ints_mask & ~UART_RX_INT;

        if ((enabled_ints_mask & UART_INT_MASK) == UART_ERROR_INT) {
            new_mask &= ~UART_ERROR_INT;
        }

        uart_enable_ints(id, new_mask);

        if (!(new_mask & UART_INT_MASK)) {
            irq_disable((unsigned int)ctx->irqn);
        }

        if (ctx->event_cb_func != NULL) {
            ctx->event_cb_func(UART_SUCCESS, ctx->user_data);
        }

        ctx->hw_status.rx_busy = 0;
    }
    else {
        uart_rx_fifo_trigger_en trigger_level;

        if (n_remaining_items >= ctx->fifo_size - 2) {
            trigger_level = UART_RX_FIFO_TWO;
        } else if (n_remaining_items >= uart_get_fifo_half_len(ctx)) {
            trigger_level = UART_RX_FIFO_HALF;
        } else if (n_remaining_items >= uart_get_fifo_quarter_len(ctx)) {
            trigger_level = UART_RX_FIFO_QUARTER;
        } else if (n_remaining_items > 0) {
            trigger_level = UART_RX_FIFO_ONE;
        }

        uart_set_rx_fifo_trigger(id, trigger_level);
        /* Enable RX interrupts */
        uart_enable_ints(id, (UART_RX_INT | UART_ERROR_INT | enabled_ints_mask));
    }
}

/**
 *
 * \brief    Handles UART error-related interrupts. It identifies the specific error
 *           condition based on the interrupt ID and Line Status Register (LSR) value,
 *           notifies the client via callback, and aborts the current transfer operation.
 * \param    id UART Instance ID.
 * \param    int_id Interrupt identification value from the UART IIR register.
 * \param    lsr_val Current value of the UART Line Status Register (LSR).
 * \return   None
 */

static void uart_handle_error_int(uart_instance_en id, uint32_t int_id, uint32_t lsr_val)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    uint32_t error_mask = 0;
    bool error_flag = 0;

    if ((error_mask = uart_check_rx_error(lsr_val)) != 0) {
        if (ctx->event_cb_func != NULL) {
            ctx->event_cb_func(error_mask, ctx->user_data);
        }
        error_flag = 1;
    }

    if (int_id == IIR_IID_CHARACTER_TIMEOUT) {
        error_mask = UART_RX_TIMEOUT;
        if (!error_flag) {
            if (ctx->event_cb_func != NULL) {
                ctx->event_cb_func(error_mask, ctx->user_data);
            }
            error_flag = 1;
        }
    }

    if (!error_flag) {
        if (error_mask == 0) {
            error_mask = UART_UNKNOWN_ERROR;
        }
        if (ctx->event_cb_func != NULL) {
            ctx->event_cb_func(error_mask, ctx->user_data);
        }
    }

    uart_abort_get(id); /* Abort RX operation as error is detected in RX line */
}

/**
 *
 * \brief    Initializes the UART hardware and internal driver structures.
 * \param    id UART Instance ID.
 * \return   Status code indicating success or the reason for failure.
 */

INIT_CODE uart_status_en uart_init(uart_instance_en id)
{
    uart_status_en rc;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    /** Clear all hardware status bits */
    memset(&ctx->hw_status, 0, sizeof(ctx->hw_status));

    /** Perform software reset of the UART block & enable cfg clks (SoC-specific) */
    uart_soc_init(id);

    /** Enable core clk */
    clk_enable(ctx->clk_id);
    irq_request((unsigned int)ctx->irqn, UART_IRQ_DEFAULT_PRIORITY,
                uart_irq_wrapper, (unsigned int)id);

    if (!ctx->initialized) {
        uart_reset_tx_fifo(ctx);
        uart_reset_rx_fifo(ctx);
        uart_reset_block(ctx);
        ctx->initialized = 1;
    }

    return UART_OK;
}

/**
 *
 * \brief    Deinitializes the UART hardware and releases any resources held by the driver.
 * \param    id UART Instance ID.
 * \return   Status code indicating success or the reason for failure.
 */

INIT_CODE uart_status_en uart_deinit(uart_instance_en id)
{
    uart_status_en rc;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return UART_ERROR_NOT_INITIALIZED; /* instance was not initialized */
    }

    if (ctx->initialized) {
        uart_reset_tx_fifo(ctx);
        uart_reset_rx_fifo(ctx);
        uart_reset_block(ctx);
    }

    UART_IER(ctx->base) = 0;  /* disable all uart interrupt types */

    irq_release((unsigned int)ctx->irqn);

    /** Perform software reset of the UART block & disable cfg clks (SoC-specific) */
    uart_soc_deinit(id);

    /** Disable core clk */
    clk_disable(ctx->clk_id);

    init_buf(&ctx->tx_buf, NULL, 0); /* clear transmit buffer */
    init_buf(&ctx->rx_buf, NULL, 0); /* clear receive buffer */
    ctx->event_cb_func = NULL;
    memset(&ctx->hw_status, 0, sizeof(ctx->hw_status));  /* clear all HW status bits */
    ctx->initialized = 0;

    return UART_OK;
}

/**
 *
 * \brief    Sets the UART hardware configuration, including data bits, stop bits,
 *           parity, flow control, and baud rate. This function programs the UART
 *           registers accordingly and returns the actual baud rate achieved.
 * \param    id UART Instance ID.
 * \param    cfg Pointer to the UART configuration structure specifying desired settings.
 * \param    achieved_baudrate Pointer to a variable to store the actual baud rate configured.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_set_configuration(uart_instance_en id, uart_config_t *cfg,
                                                             uint32_t* achieved_baudrate)
{
    if (!cfg) {
        return UART_ERROR_PARAMETER;
    }

    /* Variables for configuring LCR register fields */
    uint32_t data_bits;
    uint32_t stop_bits;
    uint32_t parity;
    uint32_t lcr_val;

    /* Variables for baud rate divisors */
    uint32_t int_divisor;
    uint32_t frac_divisor;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    /* Enable UART FIFOs */
    UART_REG_SET_FIELD(SFE, ctx->base, SFE, 1);

    /* Enable Programmable THRE Interrupt */
    UART_REG_SET_FIELD(IER, ctx->base, PTIME, 1);

    /* Clear LSR register upon reading */
    UART_REG_SET_FIELD(IER, ctx->base, ELCOLR, 1);

    /* Configure character length (data bits) */
    switch (cfg->char_len) {
    case UART_CHAR_LEN_FIVE:
        data_bits = LCR_WORD_LEN5_MASK;
        break;

    case UART_CHAR_LEN_SIX:
        data_bits = LCR_WORD_LEN6_MASK;
        break;

    case UART_CHAR_LEN_SEVEN:
        data_bits = LCR_WORD_LEN7_MASK;
        break;

    case UART_CHAR_LEN_EIGHT:
        data_bits = LCR_WORD_LEN8_MASK;
        break;

    default:
        /* Invalid data bits setting */
        return UART_ERROR_DATA_BITS;
    }

    /* Configure stop bits */
    switch (cfg->stop_bits) {
    case UART_STOP_BITS_ONE:
        stop_bits = LCR_1_STOP_BIT_MASK;
        break;

    case UART_STOP_BITS_ONE_FIVE:
        /* One and a half stop bits is only valid if data bits = 5 */
        if (cfg->char_len != UART_CHAR_LEN_FIVE) {
            return UART_ERROR_STOP_BITS;
        }
        stop_bits = LCR_1P5_STOP_BIT_MASK;
        break;

    case UART_STOP_BITS_TWO:
        stop_bits = LCR_2_STOP_BIT_MASK;
        break;

    default:
        /* Invalid stop bits setting */
        return UART_ERROR_STOP_BITS;
    }

    /* Configure parity */
    switch (cfg->parity) {
    case UART_PARITY_NONE:
        parity = LCR_PARITY_NONE_MASK;
        break;

    case UART_PARITY_EVEN:
        parity = LCR_PARITY_EVEN_MASK;
        break;

    case UART_PARITY_ODD:
        parity = LCR_PARITY_ODD_MASK;
        break;

    default:
        /* Invalid parity setting */
        return UART_ERROR_PARITY;
    }

    /* Read current LCR value, clear data bits, stop bits, parity bits fields */
    lcr_val = UART_LCR(ctx->base) & ~UART_LCR_DPS_MASK;

    /* Set configured data bits, stop bits and parity bits */
    lcr_val |= data_bits | stop_bits | parity;

    /* Write updated configuration to LCR register */
    UART_LCR(ctx->base) = lcr_val;

    /* Enable automatic flow control if requested */
    if (cfg->flow_control) {
        UART_REG_SET_FIELD(MCR, ctx->base, AFCE, 1);
        UART_REG_SET_FIELD(MCR, ctx->base, RTS, 1);
    }

    /* Calculate baud rate divisors for requested baud rate */
    if (uart_calc_divisors(ctx, cfg->baud_rate, &int_divisor, &frac_divisor,
                                                                achieved_baudrate) == UART_OK) {
        /* Set baud rate divisors into UART registers */
        return uart_set_divisors(ctx, int_divisor, frac_divisor);
    }
    else {
        /* Failed to calculate baud rate divisors */
        return UART_ERROR_BAUDRATE;
    }

    /* Should never reach here, but return OK for completeness */
    return UART_OK;
}

/**
 *
 * \brief    Retrieves the current UART hardware configuration including data bits,
 *           stop bits, parity, flow control status, and the baud rate currently set.
 *           The configuration is populated into the provided structure, and the actual
 *           baud rate is optionally returned.
 * \param    id UART Instance ID.
 * \param    cfg Pointer to the UART configuration structure to be populated with current settings.
 * \param    achieved_baudrate Pointer to a variable to receive the current baud rate
 *           (optional, can be NULL).
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_get_configuration(uart_instance_en id, uart_config_t *cfg,
                                                            uint32_t *achieved_baudrate)
{
    /* Validate input pointers */
    if (!cfg) {
        return UART_ERROR_PARAMETER;
    }

    uart_status_en rc;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    /* Read Line Control Register (LCR) value */
    uint32_t lcr_val = UART_LCR(ctx->base);

    /* Decode character length from LCR */
    switch (lcr_val & UART_REG_FIELD_MASK(LCR, DLS)) {
    case LCR_WORD_LEN5_MASK:
        cfg->char_len = UART_CHAR_LEN_FIVE;
        break;
    case LCR_WORD_LEN6_MASK:
        cfg->char_len = UART_CHAR_LEN_SIX;
        break;
    case LCR_WORD_LEN7_MASK:
        cfg->char_len = UART_CHAR_LEN_SEVEN;
        break;
    case LCR_WORD_LEN8_MASK:
        cfg->char_len = UART_CHAR_LEN_EIGHT;
        break;
    default:
        return UART_ERROR_DATA_BITS; /* Invalid data bits configuration */
    }

    /* Decode stop bits from LCR */
    switch (lcr_val & UART_REG_FIELD_MASK(LCR, STOP)) {
    case LCR_1_STOP_BIT_MASK:
        cfg->stop_bits = UART_STOP_BITS_ONE;
        break;
    case LCR_1P5_STOP_BIT_MASK:
        /* 1.5 stop bits valid only with 5 data bits, else treat as 2 stop bits */
        if (cfg->char_len == UART_CHAR_LEN_FIVE) {
            cfg->stop_bits = UART_STOP_BITS_ONE_FIVE;
	}
        else {
            cfg->stop_bits = UART_STOP_BITS_TWO;
	}
        break;
    default:
        return UART_ERROR_STOP_BITS; /* Invalid stop bits configuration */
    }

    /* Decode parity from LCR parity enable (PEN) and even parity select (EPS) bits */
    switch (lcr_val & (UART_REG_FIELD_MASK(LCR, PEN) | UART_REG_FIELD_MASK(LCR, EPS))) {
    case LCR_PARITY_NONE_MASK:
        cfg->parity = UART_PARITY_NONE;
        break;
    case LCR_PARITY_EVEN_MASK:
        cfg->parity = UART_PARITY_EVEN;
        break;
    case LCR_PARITY_ODD_MASK:
        cfg->parity = UART_PARITY_ODD;
        break;
    default:
        return UART_ERROR_PARITY; /* Invalid parity configuration */
    }

    /* Check if hardware flow control (AFCE) is enabled in Modem Control Register (MCR) */
    if (UART_REG_GET_FIELD(MCR, UART_MCR(ctx->base), AFCE) == 1) {
        cfg->flow_control = 1;
    }
    else {
        cfg->flow_control = 0;
    }

    if ((rc = uart_get_baudrate(ctx, achieved_baudrate)) != UART_OK) {
        return rc;
    }

    return UART_OK;
}

/**
 *
 * \brief    Initiates a non-blocking transmit operation over UART. Data is written
 *           to the UART transmit FIFO and the function returns immediately.
 *           Completion is handled via callback.
 * \param    id UART Instance ID.
 * \param    put_config Pointer to the transmit configuration structure containing
 *           buffer, size, callback and user_data.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_put_non_blocking(uart_instance_en id, uart_put_config_t *put_config)
{
    if (!put_config) {
        return UART_ERROR_PARAMETER;
    }

    uint32_t enabled_ints_mask;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return UART_ERROR_NOT_INITIALIZED;
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    if ((put_config->put_buff == NULL) || (put_config->num == 0)) {
        return UART_ERROR_PARAMETER;
    }

    if (ctx->irqn == INVALID_INT) {
        return UART_ERROR_INTERRUPT_MODE;
    }

    if (ctx->hw_status.tx_busy) {
        return UART_ERROR_TX_BUSY;
    }

    ctx->hw_status.tx_busy = 1;
    ctx->event_cb_func = put_config->callback;
    ctx->user_data = put_config->user_data;
    ctx->wait_for_tx_fifo_drain = put_config->wait_for_tx_fifo_drain;

    init_buf(&ctx->tx_buf, (char *)put_config->put_buff, put_config->num);

    enabled_ints_mask = uart_get_enabled_ints(id);
    /* Enable TX interrupt alone */
    uart_enable_ints(id, (UART_TX_INT | enabled_ints_mask));

    irq_enable((unsigned int)ctx->irqn); /* enable UART interrupt in NVIC */

    uart_handle_tx_FIFO(id, UART_LSR(ctx->base));

    return UART_OK;
}

/**
 *
 * \brief    Performs a blocking transmit operation over UART. This function sends data
 *           from the provided buffer and blocks until all bytes are transmitted or the
 *           timeout occurs.
 * \param    id UART Instance ID.
 * \param    put_buff Pointer to the buffer containing data to be transmitted.
 * \param    num Number of bytes to transmit.
 * \param    timeout Loop count to wait before timing out.
 * \param    wait_for_tx_fifo_drain If true, wait until all data is fully sent.
 *           If false, return after writing to the TX buffer.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_put_blocking(uart_instance_en id, char *put_buff, uint32_t num,
                                            uint32_t timeout, bool wait_for_tx_fifo_drain)
{
    if (!put_buff || (num == 0)) {
        return UART_ERROR_PARAMETER;
    }

    uart_status_en rc = UART_OK;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    char *p_char = put_buff;
    uint32_t loop_cnt = 0; /* loop guard */

    if (!ctx->initialized) {
        return UART_ERROR_NOT_INITIALIZED; /* instance was not initialized or enabled */
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    /* is the device already transmitting? */
    if (ctx->hw_status.tx_busy) {
        return UART_ERROR_TX_BUSY;
    }

    ctx->hw_status.tx_busy = 1;		   /* lock transmitter */
    init_buf(&ctx->tx_buf, put_buff, num); /* init Tx buffer */

    irq_disable((unsigned int)ctx->irqn); /* Disabling interrupt as a precaution */

    /* write the requested data to the Tx FIFO */
    for (int i = 0; i < num; i++) {
        rc = uart_put_char_blocking(id, *p_char++, timeout);
        if (rc != UART_OK) {
            break;
        }
        ctx->tx_buf.offset++; /* update number of sent items */
    }

    if (wait_for_tx_fifo_drain) {
        /* wait for Tx FIFO to empty */
        timeout *= LOOP_GUARD_MAX_COUNT;
        while (UART_REG_GET_FIELD(LSR, UART_LSR(ctx->base), TEMT) == 0) /* FIFO is not empty? */
        {
            if (++loop_cnt > timeout) {
                rc = UART_ERROR_TX_TIMEOUT; /* reached timeout */
                break;
            }
        }
    }

    ctx->hw_status.tx_busy = 0; /* release transmitter */
    return rc;
}

/**
 *
 * \brief    Transmits a single character through UART in a blocking manner.
 *           This function waits until there is room in the transmit FIFO to write
 *           the character. It uses a loop counter as a timeout mechanism to avoid
 *           indefinite blocking if the FIFO remains full.
 * \param    id UART Instance ID.
 * \param    chr Character to transmit.
 * \param    timeout Loop count to wait before timing out.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_put_char_blocking(uart_instance_en id, char chr, uint32_t timeout)
{
    uint32_t loop_cnt = 0; /* loop guard */

    timeout *= LOOP_GUARD_MAX_COUNT;
    /* Room to transmit? */
    while (!uart_room_to_transmit(id)) {
	/* reached timeout? */
        if (++loop_cnt > timeout) {
	    return UART_ERROR_TX_TIMEOUT;
        }
    }

    uart_put_char(id, chr);

    return UART_OK;
}

/**
 *
 * \brief    Initiates a non-blocking receive operation over UART. This function
 *           attempts to read data from the UART receive FIFO into the provided
 *           buffer and returns immediately with the number of bytes received so far.
 * \param    id UART Instance ID.
 * \param    xfer Pointer to the receive configuration structure containing the
 *           receive buffer, size, callback and user_data.
 * \param    received_chars Pointer to a variable where the number of bytes already
 *           available in RX FIFO is stored
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_get_non_blocking(uart_instance_en id, uart_get_config_t *xfer,
                                                                 uint32_t* received_chars)
{
    if (!xfer || !received_chars) {
        return UART_ERROR_PARAMETER;
    }

    uint32_t fifo_lvl, enabled_ints_mask;
    char *p_buf;

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    *received_chars = 0;

    /* check error conditions */

    if (!ctx->initialized) {
        return UART_ERROR_NOT_INITIALIZED; /* instance was not initialized or enabled */
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    if ((xfer->get_buff == NULL) || (xfer->num == 0)) {
        return UART_ERROR_PARAMETER;
    }

    if (ctx->irqn == INVALID_INT) {
        return UART_ERROR_INTERRUPT_MODE;
    }

    /* is the device already receiving? */
    if (ctx->hw_status.rx_busy) {
        return UART_ERROR_RX_BUSY;
    }

    ctx->event_cb_func = xfer->callback;
    ctx->user_data = xfer->user_data;

    ctx->hw_status.rx_busy = 1; /* lock receiver */
    init_buf(&ctx->rx_buf, xfer->get_buff, xfer->num); /* init Rx buffer */

    /* Read data available in the RX FIFO and store it to the rx buffer */

    fifo_lvl = uart_get_num_in_rx_fifo(id); /* read current Rx FIFO level */
    p_buf = (char *)ctx->rx_buf.addr;

    while ((fifo_lvl > 0) && (ctx->rx_buf.offset < ctx->rx_buf.len)) {
        /* Rx FIFO is not empty? */
        *p_buf = uart_get_char(id);
        ctx->rx_buf.offset++;
        (*received_chars)++;
        fifo_lvl = uart_get_num_in_rx_fifo(id); /* update FIFO level */
        p_buf = (char *)ctx->rx_buf.addr + ctx->rx_buf.offset;
    }

    enabled_ints_mask = uart_get_enabled_ints(id);

    /* Enable RX line status interrupt */
    uart_enable_ints(id, (UART_ERROR_INT | enabled_ints_mask));

    irq_enable((unsigned int)ctx->irqn); /* enable UART interrupt in NVIC */

    uart_handle_rx_FIFO(id, UART_LSR(ctx->base));
    return UART_OK;
}

/**
 *
 * \brief    Performs a blocking receive operation over UART. This function waits
 *           for the specified number of bytes to be received or until the timeout
 *           expires.
 * \param    id UART Instance ID.
 * \param    get_buff Pointer to the buffer where received data will be stored.
 * \param    num Number of bytes to receive.
 * \param    timeout Loop count to wait before timing out.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_get_blocking(uart_instance_en id, char *get_buff, uint32_t num,
                                                                       uint32_t timeout)
{
    if (!get_buff || (num == 0)) {
        return UART_ERROR_PARAMETER;
    }

    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    char *p_char = get_buff;
    int i;
    uart_status_en rc = UART_OK;

    if (!ctx->initialized) {
        return UART_ERROR_NOT_INITIALIZED; /* instance was not initialized or enabled */
    }

    if (ctx->suspended) {
        return UART_ERROR_SUSPENDED;
    }

    /* is the device already receiving? */
    if (ctx->hw_status.rx_busy) {
        return UART_ERROR_RX_BUSY;
    }

    ctx->hw_status.rx_busy = 1;                     /* lock receiver */
    init_buf(&ctx->rx_buf, get_buff, num);  /* init Rx buffer */

    irq_disable((unsigned int)ctx->irqn); /* Disabling interrupt as a precaution */

    /* Configure RX FIFO trigger level:
     * In blocking mode, the application reads data continuously from the FIFO in loop.
     * RTS is asserted when the FIFO reaches the configured threshold.
     * Setting the threshold to maximum ensures RTS remains deasserted.
     */
    uart_set_rx_fifo_trigger(id, UART_RX_FIFO_TWO);

    for (i = 0; i < num; i++) {
        rc = uart_get_char_blocking(id, p_char++, timeout);
        if (rc != UART_OK) {
            break;
        }
        ctx->rx_buf.offset++; /* update number of received items */
    }

    ctx->hw_status.rx_busy = 0; /* release receiver */
    return rc;
}


/**
 *
 * \brief    Receives a single character from UART in a blocking manner.
 *           This function waits until a character is available in the receive FIFO,
 *           then reads it into the provided pointer. It uses a loop counter as a
 *           timeout mechanism to prevent indefinite blocking if no character arrives.
 * \param    id UART Instance ID.
 * \param    p_chr Pointer to variable where received character will be stored.
 * \param    timeout Loop count to wait before timing out.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_get_char_blocking(uart_instance_en id, char *p_chr, uint32_t timeout)
{
    uint32_t loop_cnt = 0; /* loop guard */

    timeout *= LOOP_GUARD_MAX_COUNT;
    /* Received data available? */
    while (!uart_recv_char_avail(id)) {
	/* reached timeout? */
        if (++loop_cnt > timeout) {
            return UART_ERROR_RX_TIMEOUT;
        }
    }

    *p_chr = uart_get_char(id); /* receive data */
    return UART_OK;
}

/**
 *
 * \brief    Aborts any ongoing UART transmit (put) operation, releasing the transmitter
 *           and resetting the transmit state to idle.
 * \param    id UART Instance ID.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_abort_put(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    uint32_t enabled_ints_mask = uart_get_enabled_ints(id);

    /* Disable TX interrupt alone */

    uart_enable_ints(id, (~UART_TX_INT & enabled_ints_mask));

    /* Reset Tx FIFO control and treat the FIFO as empty */
    uart_reset_tx_fifo(ctx);
    init_buf(&ctx->tx_buf, NULL, 0); /* Clear transmit buffer */
    ctx->hw_status.tx_busy = 0;      /* Release transmitter */

    if (ctx->event_cb_func != NULL) {
        ctx->event_cb_func(UART_ABORT_TRANSFER, ctx->user_data); /* Notify event(s) to client */
    }

    return UART_OK;
}


/**
 *
 * \brief    Aborts any ongoing UART receive (get) operation, releasing the receiver
 *           and resetting the receive state to idle. The RX FIFO is not cleared.
 * \param    id UART Instance ID.
 * \return   Status code indicating success or the reason for failure.
 */

uart_status_en uart_abort_get(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    if (!ctx) {
        return UART_ERROR_PARAMETER;
    }

    uint32_t enabled_ints_mask = uart_get_enabled_ints(id);

    /* Disable RX interrupts */

    uart_enable_ints(id, ((~UART_RX_INT) & enabled_ints_mask));

    if ((enabled_ints_mask & UART_INT_MASK) == UART_ERROR_INT) {
        uart_enable_ints(id, ((~UART_ERROR_INT) & enabled_ints_mask));
    }

    init_buf(&ctx->rx_buf, NULL, 0); /* Clear receive buffer */
    ctx->hw_status.rx_busy = 0;      /* Release receiver */

    if (ctx->event_cb_func != NULL) {
        ctx->event_cb_func(UART_ABORT_TRANSFER, ctx->user_data); /* Notify event(s) to client */
    }

    return UART_OK;
}

/**
 *
 * \brief    Enables or disables UART interrupts by setting bits in the IER register
 *           for the specified UART instance. Performs a read-modify-write to preserve
 *           other control bits.
 *
 *           The interrupt mask bit values:
 *           - 1: Interrupt enable
 *           - 0: Interrupt disable
 *
 * \param    id UART Instance ID.
 * \param    mask Bitmask of UART interrupts to enable or disable.
 * \return   None
 */

void uart_enable_ints(uart_instance_en id, uint32_t mask)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    uint32_t ier_val = UART_IER(ctx->base);                          /* Read current IER */
    ier_val = (ier_val & ~UART_INT_MASK) | (mask & UART_INT_MASK);   /* Modify only bits [3:0] */
    UART_IER(ctx->base) = ier_val;                                   /* Write back */
}

/**
 *
 * \brief    Get the currently enabled UART interrupts.
 * \param    id UART Instance ID.
 * \return   Bitmask of currently enabled UART interrupts.
 */

uint32_t uart_get_enabled_ints(uart_instance_en id)
{
    uint32_t int_mask;

    uart_ctx_t *ctx = get_uart_ctx(id);

    int_mask = UART_IER(ctx->base) & UART_INT_MASK;   /* Read current IER */

    return int_mask;
}

/**
 *
 * \brief    UART interrupt service routine.
 *           Handles UART interrupts including transmit, receive, and error conditions.
 * \param    id UART Instance ID.
 * \return   None
 */

ISR_CODE void uart_isr(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    uint32_t int_id;  /**< UART interrupt ID */
    uint32_t lsr_val; /**< UART line status register value */

    /* Poll interrupt ID to handle possible delayed interrupt flag */
    for (int i = 0; i < LOOP_GUARD_MAX_COUNT; i++) {
        int_id = uart_get_interrupt_id(id);
        if (int_id != IIR_IID_NO_INTERRUPT_PENDING) {
            break;
        }
    }

    /* Read line status register, which may clear interrupt flags */
    lsr_val = UART_LSR(ctx->base);

    /* Handle UART interrupt based on interrupt ID */
    switch (int_id) {
        case IIR_IID_RECEIVER_LINE_STATUS:
        case IIR_IID_CHARACTER_TIMEOUT:
            /* Handle error and special interrupts */
            uart_handle_error_int(id, int_id, lsr_val);
            break;

        case IIR_IID_THR_EMPTY:
            /* Transmit Holding Register Empty interrupt */
            uart_handle_tx_FIFO(id, lsr_val);
            break;

        case IIR_IID_RECEIVED_DATA_AVAILABLE:
            /* Data available in RX FIFO interrupt */
            uart_handle_rx_FIFO(id, lsr_val);
            break;

        default:
            break;
    }
}

/**
 *
 * \brief    Returns number of chars shifted out since last call to uart_put_non_blocking.
 * \param    id UART Instance ID.
 * \return   Number of bytes transmitted.
 */

uint32_t uart_get_num_transmitted(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return ctx->tx_buf.offset - uart_get_num_in_tx_fifo(id);
}

/**
 *
 * \brief    Returns number of chars written into user buffer since last call to
 *           uart_get_non_blocking.
 * \param    id UART Instance ID.
 * \return   Number of bytes received.
 */

uint32_t uart_get_num_received(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return ctx->rx_buf.offset;
}

/**
 *
 * \brief    Retrieves the current UART hardware status by reading and combining
 *           the USR (UART Status Register) and LSR (Line Status Register). The
 *           combined status is returned as a structured bitfield representation.
 * \param    id UART Instance ID.
 * \return   Updated UART hardware status structure.
 */

uart_hw_status_t uart_get_status(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    /* Read USR and LSR registers */
    uint32_t usr_val = UART_USR(ctx->base);
    uint32_t lsr_val = UART_LSR(ctx->base);

    /* Combine into 16-bit: [15:8] = LSR, [7:0] = USR */
    uint16_t combined = (uint16_t)((lsr_val << 8) | (usr_val & 0xFF));

    /* Create temporary status struct */
    uart_hw_status_t status = ctx->hw_status;
    status.uart_status = *(uart_usr_lsr_status_bits_t *)&combined;

    /* Update hardware status field */
    ctx->hw_status.uart_status = status.uart_status;

    return status;
}

/**
 *
 * \brief    Returns the current transmit status of the UART.
 * \param    id UART Instance ID.
 * \return   uart_put_status_en - Transmit status:
 *           - TX_IN_PROGRESS
 *           - TX_COMPLETE
 *           - TX_ERROR
 */

uart_put_status_en uart_get_put_status(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    if (ctx->hw_status.tx_busy == 1) {
        return TX_IN_PROGRESS;
    }

    if (ctx->hw_status.tx_busy == 0 && (uart_get_num_transmitted(id) == ctx->tx_buf.len)) {
        return TX_COMPLETE;
    }

    return TX_ERROR;
}

/**
 *
 * \brief    Returns the current receive status of the UART.
 * \param    id UART Instance ID.
 * \return   uart_get_status_en - Receive status:
 *           - RX_IN_PROGRESS
 *           - RX_COMPLETE
 *           - RX_ERROR
 */

uart_get_status_en uart_get_get_status(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    uint32_t lsr_val = UART_LSR(ctx->base);

    if (uart_check_rx_error(lsr_val) != 0) {
        return RX_ERROR;
    }

    if (ctx->hw_status.rx_busy == 1) {
        return RX_IN_PROGRESS;
    }

    if (ctx->hw_status.rx_busy == 0 && (uart_get_num_received(id) == ctx->rx_buf.len)) {
        return RX_COMPLETE;
    }

    return RX_ERROR;
}

/**
 *
 * \brief    Sets the transmit FIFO trigger threshold for the specified UART instance.
 *
 *           This threshold defines when the UART transmit interrupt is generated
 *           based on the number of bytes remaining in the transmit FIFO.
 *
 * \param    id UART Instance ID.
 * \param    thres Threshold value to set for the transmit FIFO trigger.
 *
 * \return   None
 */

void uart_set_tx_fifo_trigger(uart_instance_en id, uart_tx_fifo_trigger_en thres)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    UART_REG_SET_FIELD(STET, ctx->base, STET, thres);
}

/**
 *
 * \brief    Sets the receive FIFO trigger threshold for the specified UART instance.
 *
 *           This threshold defines when the UART receive interrupt is generated
 *           based on the number of bytes in the receive FIFO.
 *
 * \param    id UART Instance ID.
 * \param    thres Threshold value to set for the receive FIFO trigger.
 *
 * \return   None
 */

void uart_set_rx_fifo_trigger(uart_instance_en id, uart_rx_fifo_trigger_en thres)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    UART_REG_SET_FIELD(SRT, ctx->base, SRT, thres);
}

/**
 *
 * \brief    Gets the transmit FIFO trigger threshold for the specified UART instance.
 *
 *           This value indicates the configured threshold at which the UART
 *           transmit interrupt is generated based on the number of bytes in
 *           the transmit FIFO.
 *
 * \param    id UART Instance ID.
 *
 * \return   uart_tx_fifo_trigger_en The current transmit FIFO trigger threshold value.
 */

uart_tx_fifo_trigger_en uart_get_tx_fifo_trigger(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return UART_REG_GET_FIELD(STET, UART_STET(ctx->base), STET);
}

/**
 *
 * \brief    Gets the receive FIFO trigger threshold for the specified UART instance.
 *
 *           This value indicates the configured threshold at which the UART
 *           receive interrupt is generated based on the number of bytes in
 *           the receive FIFO.
 *
 * \param    id UART Instance ID.
 *
 * \return   uart_rx_fifo_trigger_en The current receive FIFO trigger threshold value.
 */

uart_rx_fifo_trigger_en uart_get_rx_fifo_trigger(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return UART_REG_GET_FIELD(SRT, UART_SRT(ctx->base), SRT);
}

/**
 *
 * \brief    Gets the number of bytes currently present in the UART Transmit FIFO.
 *
 *           This value represents how many bytes are currently stored in the TX FIFO.
 *
 * \param    id UART Instance ID.
 *
 * \return   Number of bytes currently stored in the TX FIFO.
 */

uint32_t uart_get_num_in_tx_fifo(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return UART_REG_GET_FIELD(TFL, UART_TFL(ctx->base), tfl);
}

/**
 *
 * \brief    Gets the number of bytes currently present in the UART Receive FIFO.
 *
 *           This value represents how many bytes are currently stored in the RX FIFO.
 *
 * \param    id UART Instance ID.
 *
 * \return   Number of bytes currently stored in the RX FIFO.
 */

uint32_t uart_get_num_in_rx_fifo(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return UART_REG_GET_FIELD(RFL, UART_RFL(ctx->base), rfl);
}

/**
 *
 * \brief    Sends or stops sending a break signal on the UART TX line.
 *
 * \param    id          UART Instance ID.
 * \param    send_break  Boolean flag to start (True) or stop (False) break.
 *
 * \return   None
 */

void uart_put_break(uart_instance_en id, bool send_break)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    UART_REG_SET_FIELD(SBCR, ctx->base, SBCB, send_break);
}

/**
 *
 * \brief    Retrieves the current UART Interrupt Identification value.
 *
 * \param    id  UART Instance ID.
 *
 * \return   Interrupt ID value indicating the current interrupt source/status.
 */

uart_int_id_en uart_get_interrupt_id(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return UART_REG_GET_FIELD(IIR, UART_IIR(ctx->base), IID);
}

/**
 *
 * \brief    Checks whether there is room available in the UART transmitter buffer
 *           to accept new data.
 *
 * \param    id UART Instance ID.
 *
 * \return   True if there is room to transmit,
 *           False if there is no room to transmit.
 */

bool uart_room_to_transmit(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return (UART_REG_GET_FIELD(USR, UART_USR(ctx->base), TFNF) != 0);
}

/**
 *
 * \brief    Checks if a character has been received by the UART.
 *
 *           This function checks the Data Ready (DR) bit in the Line Status Register (LSR)
 *           to determine whether data is available in the UART receive FIFO.
 *
 * \param    id UART Instance ID.
 *
 * \return   True if data is available to be read,
 *           False if no data is available.
 */

bool uart_recv_char_avail(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return (UART_REG_GET_FIELD(LSR, UART_LSR(ctx->base), DR) != 0);
}

/**
 *
 * \brief    Writes a single character to the UART transmit holding register without
 *           checking if there is room.
 *
 *           This function writes a character directly to the UART's Transmit Holding
 *           Register (THR),initiating transmission if the UART is ready. It does **not** check
 *           whether there is room available before writing; calling code must ensure the
 *           transmitter is ready.
 *
 * \param    id  UART Instance ID.
 * \param    chr Character to transmit.
 *
 * \return   None
 */

void uart_put_char(uart_instance_en id, char chr)
{
    uart_ctx_t *ctx = get_uart_ctx(id);
    while (UART_REG_GET_FIELD(LSR, UART_LSR(ctx->base), TEMT) == 0) {};
    UART_THR(ctx->base) = chr;
}

/**
 *
 * \brief    Reads a single character from the UART receive buffer without checking
 *           if data is available.
 *
 *           This function reads the next available character from the UART's
 *           Receive Buffer Register (RBR). It assumes that data is already available.
 *
 * \param    id  UART Instance ID.
 *
 * \return   The received character from the UART.
 */

char uart_get_char(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);

    return (char)UART_RBR(ctx->base);
}

/**
 * \brief Suspend the UART peripheral and save its register state.
 *
 * Saves all critical UART hardware registers (LCR, IER, MCR, SFE, baud
 * rate divisors), disables interrupts, and gates the peripheral clock.
 * Intended to be called before entering a low-power sleep state.
 *
 * A suspend request is rejected if a TX or RX transfer is in progress.
 *
 * \param id  UART instance identifier
 *
 * \return UART_OK on success, UART_ERROR_PARAMETER if invalid id,
 *         UART_ERROR_BUSY if a transfer is active.
 */
uart_status_en uart_suspend(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);
    if (ctx == NULL) {
        return UART_ERROR_PARAMETER;
    }

    if (ctx->hw_status.tx_busy || ctx->hw_status.rx_busy) {
        return UART_ERROR_BUSY;
    }

    /* Save baud rate divisors — must set DLAB first */
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 1);
    ctx->saved_state.dll = UART_REG_GET_FIELD(DLL, UART_DLL(ctx->base), DLL);
    ctx->saved_state.dlh = UART_REG_GET_FIELD(DLH, UART_DLH(ctx->base), dlh);
    ctx->saved_state.dlf = UART_REG_GET_FIELD(DLF, UART_DLF(ctx->base), DLF);
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 0);

    /* Save control registers */
    ctx->saved_state.lcr = UART_LCR(ctx->base);
    ctx->saved_state.ier = UART_IER(ctx->base);
    ctx->saved_state.mcr = UART_MCR(ctx->base);
    ctx->saved_state.sfe = UART_REG_GET_FIELD(SFE, UART_SFE(ctx->base), SFE);

    /* Mask all interrupts and disable NVIC */
    UART_IER(ctx->base) = 0;
    NVIC_DisableIRQ(ctx->irqn);
    NVIC_ClearPendingIRQ(ctx->irqn);

    /* Gate peripheral clock */
    clk_disable(ctx->clk_id);

    ctx->suspended = true;
    return UART_OK;
}

/**
 * \brief Resume the UART peripheral from a previously suspended state.
 *
 * Re-enables the peripheral clock and restores all saved configuration
 * registers (LCR, IER, MCR, SFE, baud rate divisors). Re-enables the
 * NVIC interrupt if interrupts were active at suspend time.
 *
 * \param id  UART instance identifier
 *
 * \return UART_OK on success, UART_ERROR_PARAMETER if invalid id,
 *         UART_ERROR if not previously suspended.
 */
uart_status_en uart_resume(uart_instance_en id)
{
    uart_ctx_t *ctx = get_uart_ctx(id);
    if (ctx == NULL) {
        return UART_ERROR_PARAMETER;
    }

    if (!ctx->suspended) {
        return UART_ERROR;
    }

    /* Re-enable peripheral clock */
    clk_enable(ctx->clk_id);

    /* Restore baud rate divisors */
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 1);
    UART_REG_SET_FIELD(DLL, ctx->base, DLL, ctx->saved_state.dll);
    UART_REG_SET_FIELD(DLH, ctx->base, dlh, ctx->saved_state.dlh);
    UART_REG_SET_FIELD(DLF, ctx->base, DLF, ctx->saved_state.dlf);
    UART_REG_SET_FIELD(LCR, ctx->base, DLAB, 0);

    /* Restore control registers */
    UART_LCR(ctx->base) = ctx->saved_state.lcr;
    UART_REG_SET_FIELD(SFE, ctx->base, SFE, ctx->saved_state.sfe);
    UART_MCR(ctx->base) = ctx->saved_state.mcr;

    /* Restore interrupt enable register and re-enable NVIC if needed */
    UART_IER(ctx->base) = ctx->saved_state.ier;
    if (ctx->saved_state.ier != 0) {
        NVIC_ClearPendingIRQ(ctx->irqn);
        NVIC_EnableIRQ(ctx->irqn);
    }

    ctx->suspended = false;
    return UART_OK;
}
