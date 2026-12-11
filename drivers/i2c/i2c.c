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
* \file    i2c.c
*
* \brief   This file contains API and local functions of the generic I2C driver.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "i2c.h"
#ifdef CONFIG_SERVICE_PM_ENABLED
#include "pm_runtime.h"
#endif
#include "irq.h"
/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

#ifdef CONFIG_SERVICE_PM_ENABLED
/** \brief PM module IDs for each I²C instance. Must not clash with other drivers. */
#endif
/** \brief High count percentage for standard mode clock configuration. */
#define SPEED_STD_MODE_HIGH_CNT_PERCENT			40

/** \brief High count percentage for fast and fast_plus mode clock configuration. */
#define SPEED_FAST_MODE_HIGH_CNT_PERCENT		33

/** \brief Standard mode I2C speed in kHz. */
#define SPEED_STANDARD_KHZ				100

/** \brief Fast mode I2C speed in kHz. */
#define SPEED_FAST_KHZ					400

/** \brief Fast-plus mode I2C speed in kHz. */
#define SPEED_FAST_PLUS_KHZ				1000

/** \brief Hold time percentage for SDA hold in all modes (standard, fast, fast-plus). */
#define SPEED_HOLD_CNT_PERCENT				30

/** \brief I2C spike suppression length in nanoseconds. */
#define SPIKE_LENGTH                                    5

/** \brief Default IRQ priority for I2C */
#define I2C_IRQ_DEFAULT_PRIORITY                        6U

/** \brief Factor to convert kHz to ns: 1,000,000 ns in one kHz. */
#define I2C_CLK_KHZ_TO_NS                               1000000

/** \brief Maximum loop count guard to avoid infinite polling. */
#define I2C_LOOP_GUARD_MAX_COUNT			10000

/** \brief Minimum SCL high count value required by the hardware. */
#define I2C_MIN_HIGH_COUNT                              6

/** \brief Minimum SCL low count value required by the hardware. */
#define I2C_MIN_LOW_COUNT                               8

/** \brief Enable flag (used for generic control). */
#define ENABLE                                          1

/** \brief Disable flag (used for generic control). */
#define DISABLE                                         0

/** \brief Divider used to convert Hz to kHz. */
#define KILO_HZ_DIVIDER                                 1000

/** \brief FIFO threshold level for ISR trigger. */
#define ISR_THRESHOLD                                   4

/** \brief FIFO threshold level for ISR trigger. */
#define TARGET_READ_THRESHOLD                           32

/** \brief FIFO threshold level for ISR trigger. */
#define TARGET_WRITE_THRESHOLD                           2

/** \brief SDA Setup time for standard speed. */
#define SDA_SETUP_TIME_NS_STANDARD                      250

/** \brief SDA Setup time for fast speed. */
#define SDA_SETUP_TIME_NS_FAST                          100

/** \brief SDA Setup time for fast plus speed. */
#define SDA_SETUP_TIME_NS_FAST_PLUS                     50

/** \brief Mask to extract 8-bit data (bits [7:0]) from 32-bit I2C data register. */
#define DATA_MASK                                       0xFF


/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * \brief I²C runtime context structure.
 *
 * Holds complete configuration, buffers, and callbacks for a I²C instance.
 */
typedef struct {
    I2C_REG_Type *base_address;                  /**< Base address of the I²C peripheral registers */
    IRQn_Type irqn;                              /**< Interrupt number associated with the I²C instance */
    uint32_t tx_fifo_depth;                      /**< Depth of the transmit FIFO */
    uint32_t rx_fifo_depth;                      /**< Depth of the receive FIFO */
    clk_ids_en clk_id;                           /**< Clock ID used for enabling and configuring the I²C peripheral clock */
    uint32_t supported_modes;                    /**< Bitmask of roles supported by this instance */
    i2c_transfer_dir_en dir;                     /**< Direction of the current transfer (read or write) */
    i2c_mode_en current_mode;                    /**< Active operating mode selected at runtime */
    uint8_t *tx_buf;                             /**< Pointer to transmit buffer */
    uint32_t tx_len;                             /**< Total number of bytes to transmit */
    uint32_t tx_idx;                             /**< Current index in the transmit buffer */
    uint8_t *rx_buf;                             /**< Pointer to receive buffer */
    uint32_t rx_len;                             /**< Total number of bytes to receive */
    uint32_t rx_idx;                             /**< Current index in the receive buffer */
    bool ten_bits;                               /**< Indicates if 10-bit addressing mode is enabled */
    bool initialized;                            /**< Indicates whether this I2C instance has been initialized */
    bool pending_xfer;                           /**< Indicates if a transfer is currently in progress */
    bool send_stop;                              /**< Whether to send STOP condition at the end of transfer */
    bool xfer_active;                            /**< True if a non-blocking I²C transfer is active. */
    bool mode_configured;                        /**< True once controller or target mode has been configured */
    i2c_event_cb_t event_cb_func;                /**< User-defined callback function for I2C events */
    void *user_data;                             /**< Pointer to user-specific data passed to the callback */
    bool suspended;                              /**< True if the I²C instance is currently suspended */
    struct {
        uint32_t ic_con;                         /**< Saved IC_CON register */
        uint32_t ic_tar;                         /**< Saved IC_TAR register (controller mode) */
        uint32_t ic_sar;                         /**< Saved IC_SAR register (target mode) */
        uint32_t ic_ss_scl_hcnt;                 /**< Saved standard-speed SCL high count */
        uint32_t ic_ss_scl_lcnt;                 /**< Saved standard-speed SCL low count */
        uint32_t ic_fs_scl_hcnt;                 /**< Saved fast-speed SCL high count */
        uint32_t ic_fs_scl_lcnt;                 /**< Saved fast-speed SCL low count */
        uint32_t ic_sda_hold;                    /**< Saved SDA hold time */
        uint32_t ic_sda_setup;                   /**< Saved SDA setup time */
        uint32_t ic_fs_spklen;                   /**< Saved spike suppression length */
        uint32_t ic_scl_stuck_timeout;           /**< Saved SCL stuck-low timeout */
        uint32_t ic_sda_stuck_timeout;           /**< Saved SDA stuck-low timeout */
        uint32_t ic_intr_mask;                   /**< Saved interrupt mask */
        uint32_t ic_enable;                      /**< Saved IC_ENABLE register (enabled state) */
        uint32_t ic_ack_general_call;            /**< Saved general-call acknowledge register */
    } saved_state;
} i2c_ctx_t;

/**
* \brief I²C clock timing configuration structure.
*
* Holds the calculated values for SCL high/low/hold timing.
*/
typedef struct i2c_data_speed {
    uint16_t high_count;     /**< calculated high count */
    uint16_t low_count;      /**< calculated low count  */
    uint16_t hold_count;     /**< calculated hold count */
} i2c_data_speed_t;

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/
#define I2C_CTX(id, BASE, IRQn, TX_FIFO, RX_FIFO, CLK, SUPPORTED_MODES) \
    static i2c_ctx_t ctx_##id = {                                       \
        .base_address    = (I2C_REG_Type *)(BASE),                      \
        .irqn            = IRQn,                                        \
        .tx_fifo_depth   = TX_FIFO,                                     \
        .rx_fifo_depth   = RX_FIFO,                                     \
        .clk_id          = CLK,                                         \
        .supported_modes = (SUPPORTED_MODES),                           \
        .current_mode    = I2C_MODE_CONTROLLER,                         \
        .initialized     = false,                                       \
        .mode_configured = false,                                       \
        .event_cb_func   = NULL,                                        \
        .user_data       = NULL                                         \
    };
SOC_I2C_LIST
#undef I2C_CTX

static i2c_ctx_t * const ctx_map[I2C_INSTANCE_COUNT] =
{
    #define I2C_CTX(id, BASE, IRQn, TX_FIFO, RX_FIFO, CLK, SUPPORTED_MODES) (&ctx_##id),
    SOC_I2C_LIST
    #undef I2C_CTX
};

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
* \brief Retrieve the I²C context structure for the specified instance.
*
* Returns a pointer to the internal I²C context structure associated with the
* given I²C instance. The context holds all runtime information such as buffer
* pointers, transfer state, and configuration for that instance.
*
* If the provided instance index is invalid or out of range, this function returns NULL.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C1, I2C2)
*
* \return Pointer to the corresponding \ref i2c_ctx_t structure, or NULL if the instance is invalid.
*/
__STATIC_INLINE i2c_ctx_t *get_i2c_ctx(i2c_instance_en id)
{
    if ((uint32_t)id >= I2C_INSTANCE_COUNT) {
        return NULL;
    }

    return ctx_map[id];
}

__STATIC_INLINE bool i2c_ctx_supports_mode(const i2c_ctx_t *ctx, i2c_supported_mode_en mode)
{
    return (ctx != NULL) && ((ctx->supported_modes & (uint32_t)mode) != 0U);
}

__STATIC_INLINE bool i2c_ctx_is_mode_active(const i2c_ctx_t *ctx, i2c_mode_en mode)
{
    return (ctx != NULL) && ctx->mode_configured && (ctx->current_mode == mode);
}

__STATIC_INLINE bool i2c_supports_controller_mode(i2c_instance_en id)
{
    return i2c_ctx_supports_mode(get_i2c_ctx(id), I2C_SUPPORTED_MODE_CONTROLLER);
}

__STATIC_INLINE bool i2c_supports_target_mode(i2c_instance_en id)
{
    return i2c_ctx_supports_mode(get_i2c_ctx(id), I2C_SUPPORTED_MODE_TARGET);
}

#ifdef CONFIG_SERVICE_PM_ENABLED
/*******************************************************************************
*                         PM Context & Ops Tables
*******************************************************************************/

/**
 * \brief PM suspend callback – called by the MCU LP sequencer.
 *
 * \param ctx  Pointer to the device PM context; user_data field holds
 *             the i2c_instance_en cast to void*.
 * \return 0 on success, -1 on failure.
 */
static int i2c_pm_suspend_cb(dev_pm_ctx_t *ctx)
{
    i2c_instance_en id = (i2c_instance_en)(uintptr_t)ctx->saved_ctx;
    i2c_status_en rc = i2c_suspend(id);
    if (rc == I2C_OK) {
        ctx->state = DEV_SUSPENDED;
        return 0;
    }
    return (rc == I2C_ERROR_BUSY) ? PM_ERR_BUSY : PM_ERR_OP_FAILED;
}

/**
 * \brief PM resume callback – called by the MCU LP sequencer.
 *
 * \param ctx  Pointer to the device PM context.
 * \return 0 on success, -1 on failure.
 */
static int i2c_pm_resume_cb(dev_pm_ctx_t *ctx)
{
    i2c_instance_en id = (i2c_instance_en)(uintptr_t)ctx->saved_ctx;
    i2c_status_en rc = i2c_resume(id);
    if (rc == I2C_OK) {
        ctx->state = DEV_ACTIVE;
        return 0;
    }
    return PM_ERR_OP_FAILED;
}

/**
 * \brief PM busy query callback.
 *
 * \param ctx  Pointer to the device PM context.
 * \return true if a transfer is in progress and the device cannot be suspended.
 */
static bool i2c_pm_is_busy_cb(dev_pm_ctx_t *ctx)
{
    i2c_instance_en id = (i2c_instance_en)(uintptr_t)ctx->saved_ctx;
    i2c_ctx_t *i2c_ctx = get_i2c_ctx(id);
    return (i2c_ctx != NULL) && i2c_ctx->xfer_active;
}

/** \brief Shared PM ops for all I²C instances. */
static dev_pm_ops_t i2c_pm_ops = {
    .init            = NULL,
    .suspend         = i2c_pm_suspend_cb,
    .resume          = i2c_pm_resume_cb,
    .save_context    = NULL,
    .restore_context = NULL,
    .is_busy         = i2c_pm_is_busy_cb,
};

/*
 * One static dev_pm_ctx_t + linker-section descriptor per I²C instance.
 * pm_runtime_register_all_devices() picks these up at boot automatically.
 * saved_ctx carries the instance ID to the callbacks.
 */
#define I2C_CTX(id_val, BASE, IRQn, TX, RX, CLK, MODE)                      \
    static dev_pm_ctx_t __i2c_pm_ctx_##id_val = {                           \
        .state        = DEV_ACTIVE,                                             \
        .caps         = (dev_pm_caps_t)(CAP_CLK_GATING | CAP_CONTEXT_SAVE), \
        .power_domain = DEV_PM_DOMAIN_SM,                                    \
        .clk_id       = (CLK),                                               \
        .saved_ctx    = (void *)(uintptr_t)(id_val),                         \
    };                                                                       \
    DECLARE_DEVICE_PM(id_val, PM_MODULE_##id_val, #id_val,                   \
                      &__i2c_pm_ctx_##id_val, &i2c_pm_ops);
SOC_I2C_LIST
#undef I2C_CTX

#endif /* CONFIG_SERVICE_PM_ENABLED */

extern i2c_status_en i2c_isr(i2c_instance_en id);

static int i2c_irq_wrapper(unsigned int param)
{
    i2c_isr((i2c_instance_en)param);
    return 0;
}

/**
* \brief Configures the I2C controller speed and timing parameters.
*
* This function sets up the I2C timing registers based on the desired speed
* mode (Standard, Fast, or High). It calculates and configures the SCL high/low
* counts, SDA hold/setup times, and spike suppression lengths. The speed
* configuration ensures the I2C bus timing complies with the I2C specification
* for the selected mode.
*
* \param ctx         Pointer to the I2C context structure.
* \param cfg         Pointer to the I2C controller configuration structure containing the desired
                     speed.
* \param base_clock  The base clock frequency (in kHz) driving the I2C controller.
*
* \return    I2C_OK on success,
*            I2C_ERROR_UNSUPPORTED if an unsupported speed mode is requested.
*/
static i2c_status_en i2c_configure_speed(i2c_ctx_t *ctx, i2c_speed_en speed_configure,
    uint32_t base_clock)
{
    int32_t speed, high_percent, high_count, low_count, hold_count;
    uint32_t sda_setup_time_ns;
    uint32_t control_value, sda_setup_value;

    I2C_REG_Type *i2c = ctx->base_address;

    switch(speed_configure) {
        case I2C_SPEED_STANDARD:
            speed = SPEED_STANDARD_KHZ;
            high_percent = SPEED_STD_MODE_HIGH_CNT_PERCENT;
            control_value = I2C_SPEED_STANDARD;
            sda_setup_time_ns = SDA_SETUP_TIME_NS_STANDARD;
            break;

        case I2C_SPEED_FAST:
            speed = SPEED_FAST_KHZ;
            high_percent = SPEED_FAST_MODE_HIGH_CNT_PERCENT;
            control_value = I2C_SPEED_FAST;
            sda_setup_time_ns = SDA_SETUP_TIME_NS_FAST;
            break;

        case I2C_SPEED_FAST_PLUS:
            speed = SPEED_FAST_PLUS_KHZ;
            high_percent = SPEED_FAST_MODE_HIGH_CNT_PERCENT;
            control_value = I2C_SPEED_FAST_PLUS;
            sda_setup_time_ns = SDA_SETUP_TIME_NS_FAST_PLUS;
            break;

        default:
            return I2C_ERROR_UNSUPPORTED;
    }

    /* Calculate counts */
    high_count = (base_clock / speed) * high_percent / 100;
    if (high_count < I2C_MIN_HIGH_COUNT) {
        high_count = I2C_MIN_HIGH_COUNT;
    }
    low_count = (base_clock / speed) - high_count;
    if (low_count < I2C_MIN_LOW_COUNT) {
        low_count = I2C_MIN_LOW_COUNT;
    }
    hold_count = low_count * SPEED_HOLD_CNT_PERCENT / 100;

    if (speed_configure == I2C_SPEED_STANDARD) {
        i2c->IC_SS_SCL_HCNT = high_count;
        i2c->IC_SS_SCL_LCNT = low_count;
    }
    else {
        i2c->IC_FS_SCL_HCNT = high_count;
        i2c->IC_FS_SCL_LCNT = low_count;
    }

    i2c->IC_SDA_HOLD   = hold_count;
    i2c->IC_FS_SPKLEN  = SPIKE_LENGTH;

    /* Write SPEED field of IC_CON */
    uint32_t con = i2c->IC_CON;
    con &= ~I2C_IC_CON__SPEED_MASK;
    con |= (control_value << I2C_IC_CON__SPEED_POS) & I2C_IC_CON__SPEED_MASK;
    i2c->IC_CON = con;

    uint32_t ic_clk_period_ns = I2C_CLK_KHZ_TO_NS / base_clock;
    sda_setup_value = ((sda_setup_time_ns + ic_clk_period_ns - 1) / ic_clk_period_ns) + 1;

    i2c->IC_SDA_SETUP = sda_setup_value;

    return I2C_OK;
}

/**
* \brief Initialize the I²C peripheral and internal driver structures.
*
* This function initializes the specified I²C instance by setting up the hardware,
* configuring internal data structures, and preparing the peripheral for further configuration
* and use. It must be called before any other I²C operations such as setting the configuration
* or starting transfers.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C1, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Initialization successful
* - I2C_ERROR_PARAMETER : Invalid instance identifier
* - I2C_ERROR           : Internal or hardware error during initialization
*/
INIT_CODE i2c_status_en i2c_init(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (ctx->initialized) {
        return I2C_OK;
    }

    ctx->xfer_active = false;
    ctx->pending_xfer = false;
    ctx->mode_configured = false;
    i2c_soc_init(id);
    clk_enable(ctx->clk_id);
    ctx->initialized = true;
    irq_request((unsigned int)ctx->irqn, I2C_IRQ_DEFAULT_PRIORITY,
                i2c_irq_wrapper, (unsigned int)id);
    return I2C_OK;
}

/**
* \brief Deinitialize the I²C peripheral and release driver resources.
*
* This function deinitializes the specified I²C instance, resets the hardware state,
* disables clocks and interrupts, and releases any internal resources used by the driver.
* After calling this function, the I²C instance must be reinitialized before use.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* -  I2C_OK              : Deinitialization successful
* -  I2C_ERROR_PARAMETER : Invalid I²C instance identifier
* -  I2C_ERROR           : Hardware or internal driver error
*/
INIT_CODE i2c_status_en i2c_deinit(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_OK;
    }

    ctx->xfer_active = false;
    ctx->pending_xfer = false;
    ctx->mode_configured = false;
    i2c_soc_deinit(id);
    clk_disable(ctx->clk_id);
    ctx->initialized = false;
    irq_release((unsigned int)ctx->irqn);
    return I2C_OK;
}

/**
 * \brief Set the controller mode configuration of the I²C peripheral.
 *
 * This function programs the I²C hardware registers based on the user-supplied configuration
 * structure. The configuration may include:
 * - 7-bit or 10-bit addressing mode
 * - I²C bus speed (standard, fast, fast-plus, etc.)
 * - Bus clear enable
 * - Stuck SDA line handling enable
 * - SCL stuck timeout (in milliseconds)
 * - SDA stuck timeout (in milliseconds)
 *
 * This function must be called before enabling the I²C peripheral via \ref i2c_enable.
 * After the block is enabled, changes to the configuration are not permitted.
 *
 * \param id   I²C instance identifier (e.g., I2C0, I2C1)
 * \param cfg  Pointer to the \ref i2c_controller_config_t structure specifying desired settings
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Configuration applied successfully
 * - I2C_ERROR_PARAMETER : Invalid instance or NULL configuration pointer
 * - I2C_ERROR           : Hardware error occurred while applying configuration
 */
i2c_status_en i2c_controller_set_config(i2c_instance_en id, i2c_controller_config_t *cfg)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL || cfg == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_supports_mode(ctx, I2C_SUPPORTED_MODE_CONTROLLER)) {
        return I2C_ERROR_UNSUPPORTED;
    }

    if (IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) {
        return I2C_ERROR; /* must be disabled for configuration */
    }

    I2C_REG_Type *base = ctx->base_address;

    /* Prepare control register */
    uint32_t con = 0;
    /* BUS_CLEAR_FEATURE_CTRL */
    con |= (cfg->enable_bus_clear ? I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_MASK : 0);
    /* STOP_DET_IF_MASTER_ACTIVE */
    con |= I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_MASK;
    /* RX_FIFO_FULL_HLD_CTRL */
    con |= I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_MASK;
    /* IC_SLAVE_DISABLE */
    con |= I2C_IC_CON__IC_SLAVE_DISABLE_MASK;
    /* IC_RESTART_EN */
    con |= I2C_IC_CON__IC_RESTART_EN_MASK;
    /* 10BITADDR_MASTER */
    con |= (cfg->ten_bit_addr ? I2C_IC_CON__IC_10BITADDR_MASTER_MASK : 0);
    /* MASTER_MODE */
    con |= I2C_IC_CON__MASTER_MODE_MASK;
    ctx->ten_bits = (cfg->ten_bit_addr ? 1 : 0);
    IC_CON(base) = con;

    /* SDA stuck recovery bit */
    uint32_t enable = IC_ENABLE(base);
    enable &= ~I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_MASK;
    enable |= (cfg->clear_stuck_sda ? I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_MASK : 0);
    IC_ENABLE(base) = enable;

    /* Get clock and call speed configuration */
    uint32_t base_clock;
    clk_get_rate(ctx->clk_id, &base_clock);
    base_clock /= KILO_HZ_DIVIDER; /* convert Hz to KHz */
    i2c_status_en status = i2c_configure_speed(ctx, cfg->speed, base_clock);
    if (status != I2C_OK) {
        return status;
    }
    /* Configure stuck timeout */
    IC_SCL_STUCK_AT_LOW_TIMEOUT(base) = cfg->scl_stuck_timeout_ms;
    IC_SDA_STUCK_AT_LOW_TIMEOUT(base) = cfg->sda_stuck_timeout_ms;

    ctx->current_mode = I2C_MODE_CONTROLLER;
    ctx->mode_configured = true;

    return I2C_OK;  /* Return success instead of I2C_ERROR */
}

/**
* \brief Retrieve the current controller mode configuration of the I²C peripheral.
*
* This function retrieves the current I²C controller configuration, including:
* - 7-bit or 10-bit addressing mode
* - I²C bus speed
* - Bus clear enable status
* - Stuck SDA line handling enable
* - SCL stuck timeout (in milliseconds)
* - SDA stuck timeout (in milliseconds)
*
* The retrieved settings are stored in the user-provided \ref i2c_controller_config_t structure.
* This function is typically used for diagnostics, debugging, or backing up configuration state.
*
* \param  id   I²C instance identifier (e.g., I2C0, I2C1)
* \param cfg  Pointer to the structure that will receive the current controller configuration
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Configuration retrieved successfully
* - I2C_ERROR_PARAMETER : Invalid instance or NULL pointer
*/
i2c_status_en i2c_controller_get_config(i2c_instance_en id, i2c_controller_config_t *cfg)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);

    if (cfg == NULL || ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    uint32_t con = IC_CON(ctx->base_address);
    uint32_t enable = IC_ENABLE(ctx->base_address);

    /* Read fields */
    cfg->ten_bit_addr     = I2C_GET_FIELD(con, IC_CON, IC_10BITADDR_MASTER);
    cfg->enable_bus_clear = I2C_GET_FIELD(con, IC_CON, BUS_CLEAR_FEATURE_CTRL);
    cfg->clear_stuck_sda  = I2C_GET_FIELD(enable, IC_ENABLE, SDA_STUCK_RECOVERY_ENABLE);


    /* Read timeout values */
    cfg->scl_stuck_timeout_ms = IC_SCL_STUCK_AT_LOW_TIMEOUT(ctx->base_address);
    cfg->sda_stuck_timeout_ms = IC_SDA_STUCK_AT_LOW_TIMEOUT(ctx->base_address);

    return I2C_OK;
}

/**
* \brief Set the 7- or 10-bit target address for the I²C controller.
*
* Configures the address of the target device that the I²C controller will communicate with.
* This function must be called only when the I²C peripheral is disabled. After enabling the block
* using \ref i2c_enable, the target address cannot be changed until the block is disabled again.
*
* \param id       I²C instance identifier (e.g., I2C0, I2C1)
* \param address  7-bit or 10-bit I²C target address
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Target address set successfully
* - I2C_ERROR_PARAMETER : Invalid instance or address
* - I2C_ERROR           : Address could not be set (e.g., block is enabled)
*/
i2c_status_en i2c_controller_set_target_address(i2c_instance_en id, uint32_t address)
{

    bool ten_bit = false;
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR;
    }

    /* Check if I2C is enabled */
    if ((IC_ENABLE(ctx->base_address)) & I2C_IC_ENABLE__ENABLE_MASK) {
        return I2C_ERROR_UNSUPPORTED;
    }

    ten_bit = ctx->ten_bits;
    if ((address > 0x7F) && !ten_bit) {
        return I2C_ERROR;
    }
    IC_TAR(ctx->base_address) = address;

    return I2C_OK;
}

/**
 * \brief Get the configured target address for the I²C controller.
 *
 * Retrieves the currently configured 7-bit or 10-bit target address
 * for the specified I²C controller instance. This is the address the
 * controller uses to initiate communication with the target device.
 *
 * \param  id        I²C instance identifier (e.g., I2C0, I2C1)
 * \param  tar_addr  Pointer to a variable to store the target address
 *
 * \return I2C_OK on success, or an appropriate error code on failure:
 *         - I2C_ERROR_PARAMETER if the input is invalid
 *         - I2C_ERROR if the instance is not in controller mode
 */
i2c_status_en i2c_controller_get_target_address(i2c_instance_en id, uint32_t *tar_addr)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL || tar_addr == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR;
    }

    *tar_addr = IC_TAR(ctx->base_address);
    return I2C_OK;
}

/**
* \brief Enable the I²C peripheral.
*
* Enables the specified I²C instance and prepares it for communication.
* After enabling, no further configuration changes (such as speed, mode, or target address)
* can be applied until the I²C block is disabled again using \ref i2c_disable.
*
* This function must be called after all configuration is completed, and before any transfer is initiated.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : I²C block enabled successfully
* - I2C_ERROR_PARAMETER : Invalid I²C instance identifier
* - I2C_ERROR           : Hardware error occurred during enable
*/
i2c_status_en i2c_enable(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    /* Write to IC_ENABLE[0] to enable the I2C block */
    SET_REG_FIELD(IC_ENABLE(ctx->base_address),I2C_IC_ENABLE__ENABLE_POS,
        I2C_IC_ENABLE__ENABLE_WIDTH, ENABLE);

    return I2C_OK;
}

/**
* \brief Disable the I²C peripheral.
*
* Disables the specified I²C instance by masking and clearing all interrupts,
* and resetting internal state as needed. This function should be called
* before reconfiguring the peripheral or when it is no longer needed.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Successfully disabled
* - I2C_ERROR_PARAMETER : Invalid I²C instance identifier
*/
i2c_status_en i2c_disable(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    SET_REG_FIELD(IC_ENABLE(ctx->base_address),I2C_IC_ENABLE__ENABLE_POS,
        I2C_IC_ENABLE__ENABLE_WIDTH, DISABLE);

    return I2C_OK;
}

/**
* \brief Register a user callback for I2C event notifications.
*
* This function registers a callback to be invoked by the driver ISR for various I2C-related events.
* The majority of the I2C block’s logic is handled in interrupt context, and the callback enables
* the application to respond to asynchronous events such as:
* - Completion of non-blocking transfers (read or write)
* - General call detection (in target mode)
* - Read request from controller (in target mode)
* - Write initiation from controller (in target mode)
* - Transmit aborts (e.g., NACK, arbitration lost)
* - SCL stuck low timeout detection
*
* \note The callback may be triggered at any time after the I²C block is enabled,
* especially in target mode when a controller sends a read request or a general call.
*
* \param id         I2C instance identifier (e.g., I2C0, I2C2)
* \param cb         User-defined event callback function
* \param user_data  Pointer to user data that will be passed back during callback invocation
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK                 : Callback registered successfully
* - I2C_ERROR_PARAMETER    : Invalid instance or NULL callback
*/
i2c_status_en i2c_register_callback(i2c_instance_en id, i2c_event_cb_t cb, void *user_data)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    ctx->event_cb_func = cb;
    ctx->user_data = user_data;

    return I2C_OK;
}

/**
* \brief Abort an ongoing I2C controller transfer.
*
* Aborts a currently active I2C transfer on the specified controller instance.
* This function issues a STOP condition on the bus (if possible), clears both TX and RX FIFOs,
* and resets the internal transfer state.
*
* This can be used in case of a timeout, bus error, or user-initiated cancellation.
*
* \param id I2C instance identifier (e.g., I2C0, I2C1)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK                 : Transfer aborted successfully
* - I2C_ERROR_PARAMETER    : Invalid transfer configuration (e.g., NULL buffer, zero size)
* - I2C_ERROR              : Hardware error occurred while applying configuration
*/
i2c_status_en i2c_controller_abort(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0 ) ||
        (!i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER))) {
        return I2C_ERROR;
    }

    /* Abort the transfer by setting ABORT bit in IC_ENABLE */
    IC_ENABLE(ctx->base_address) |= I2C_IC_ENABLE__ABORT_MASK;

    return I2C_OK;
}

/**
* \brief Perform a blocking write as an I2C controller.
*
* Initiates a blocking write operation to the target device at the address
* previously set via \ref i2c_controller_set_target_address. This function blocks
* execution until one of the following conditions is met:
* - All data is loaded into the TX FIFO
* - All data is sent and acknowledged by the target
* - A timeout occurs
* - An error is encountered (e.g., NACK from target, bus error, etc.)
*
* To avoid sending a STOP condition at the end of the transfer, set
* \ref i2c_blocking_config_t.send_stop to false. This will cause the next transfer
* to use a repeated START (RESTART) condition instead of a fresh START.
*
* \param id    I2C instance identifier (e.g., I2C0, I2C1)
* \param xfer  Pointer to the blocking transfer configuration structure
*
* \return Status code of type \ref i2c_status_en. Possible error return values:
* - I2C_ERROR_PARAMETER     : Invalid transfer configuration (e.g., NULL buffer, zero size)
* - I2C_ERROR               : Generic error occurred during transfer
* - I2C_ERROR_BUSY          : Another transfer is currently in progress
*/
i2c_status_en i2c_controller_write_blocking(i2c_instance_en id, i2c_blocking_config_t *xfer)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    i2c_status_en rc = I2C_OK;
    if ( ctx == NULL || !xfer || !xfer->buf || xfer->size == 0 ||
         !i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if ((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0) {
        return I2C_ERROR_UNSUPPORTED;
    }

    if(ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    if (!ctx->pending_xfer) {
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            return I2C_ERROR_BUSY;
        }
    }

    const uint8_t *tx_buf = xfer->buf;
    uint32_t remaining    = xfer->size;
    uint32_t timeout      = xfer->timeout * I2C_LOOP_GUARD_MAX_COUNT;
    uint32_t loop_cnt     = 0;
    ctx->dir              = I2C_TRANSFER_WRITE;


    while (remaining > 0) {
        if (++loop_cnt > timeout) {
            rc = I2C_ERROR_TIMEOUT;
            break;
        }

        /* Check for NACK*/
        if (IC_RAW_INTR_STAT(ctx->base_address) & I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK) {
            (void)IC_CLR_INTR(ctx->base_address);
            (void)IC_CLR_TX_ABRT(ctx->base_address);
            rc = I2C_ERROR_NACK;
            break;
        }


        /* If TX FIFO not full */
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFNF_MASK) {
            uint32_t idx = xfer->size - remaining;
            uint32_t cmd = tx_buf[idx];

            /* First byte: emit RESTART if previous xfer didn't send STOP */
            if (idx == 0 && ctx->pending_xfer) {
                cmd |= I2C_IC_DATA_CMD__RESTART_MASK;
            }

            /* Last byte: emit STOP if required */
            if ((remaining == 1) && xfer->send_stop) {
                cmd |= I2C_IC_DATA_CMD__STOP_MASK;
            }
            IC_DATA_CMD(ctx->base_address) = cmd;
            remaining--;
        }

    }

    /* Wait for FIFO to drain */
    if (rc == I2C_OK) {
        loop_cnt = 0;
        while (1) {
            uint32_t status = IC_STATUS(ctx->base_address);
            if (xfer->send_stop) {
                if (!(status & I2C_IC_STATUS__ACTIVITY_MASK) && (status & I2C_IC_STATUS__TFE_MASK)) {
                    break;
                }
            }
            else {
                /* Repeated START expected: only wait until FIFO is drained */
                if (status & I2C_IC_STATUS__TFE_MASK) {
                    break;
                }
            }
            if (++loop_cnt > timeout) {
                rc = I2C_ERROR_TIMEOUT;
                break;
            }
        }
    }
    /* Check for NACK */
    if (IC_RAW_INTR_STAT(ctx->base_address) & I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK) {
        (void)IC_CLR_INTR(ctx->base_address);
        (void)IC_CLR_TX_ABRT(ctx->base_address);

        uint32_t abort_src = IC_TX_ABRT_SOURCE(ctx->base_address);
        if (abort_src & (I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_MASK |
                     I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_MASK |
                     I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_MASK)) {
            rc = I2C_ERROR_NACK;
        }
        else if (abort_src & I2C_IC_TX_ABRT_SOURCE__ARB_LOST_MASK) {
            rc = I2C_ERROR_ARBITRATION_LOST;
        }
        else if (abort_src & I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_MASK) {
            rc = I2C_ERROR_TX_FLUSHED;
        }
        else {
            rc = I2C_ERROR;
        }

        if (ctx->event_cb_func != NULL) {
            ctx->event_cb_func(id, I2C_EVENT_ABORT, ctx->user_data);
        }

        return rc;
    }

    /* Clear error interrupts */
    (void)IC_CLR_INTR(ctx->base_address);
    ctx->pending_xfer = !(xfer->send_stop);

    return rc;
}

/**
* \brief Perform a blocking read as an I2C controller.
*
* Initiates a blocking read operation from the target device at the address previously
* set via \ref i2c_controller_set_target_address. This function blocks execution until
* one of the following conditions is met:
* - All data has been received and written into the provided buffer
* - A timeout occurs
* - An error is encountered
*
* To avoid sending a STOP condition at the end of the transfer, set
* \ref i2c_blocking_config_t.send_stop to false. This will cause the next transfer
* to use a repeated START (RESTART) condition instead of a new START.
*
* \param id    I2C instance identifier (e.g., I2C0, I2C1)
* \param xfer  Pointer to the blocking transfer configuration structure
*
* \return Status code of type \ref i2c_status_en. Possible error return values:
* - I2C_ERROR_PARAMETER     : Invalid configuration (NULL buffer, zero size, etc.)
* - I2C_ERROR               : Generic transfer or hardware error
* - I2C_ERROR_BUSY          : Another transfer is already in progress
*/
i2c_status_en i2c_controller_read_blocking(i2c_instance_en id, i2c_blocking_config_t *xfer)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if ( ctx == NULL || !xfer || !xfer->buf || xfer->size == 0 ||
         !i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!(IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK)) {
        return I2C_ERROR_UNSUPPORTED;
    }

    if(ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    if (!ctx->pending_xfer) {
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            return I2C_ERROR_BUSY;
        }
    }

     /* Flush stale RX data if present */
    while (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__RFNE_MASK) {
        volatile uint8_t discard = (uint8_t)(IC_DATA_CMD(ctx->base_address) & DATA_MASK);
        (void)discard;
    }

    ctx->rx_buf       = xfer->buf;
    ctx->rx_len       = xfer->size;
    uint32_t issued   = 0;
    uint32_t received = 0;
    uint32_t timeout  = xfer->timeout * I2C_LOOP_GUARD_MAX_COUNT;
    uint32_t loop_cnt = 0;
    ctx->dir          = I2C_TRANSFER_READ;

    /* Preload read commands into TX FIFO */
    while ((issued < ctx->rx_len)) {
        if (++loop_cnt > timeout) {
            return I2C_ERROR_TIMEOUT;
        }
        if((IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFNF_MASK) &&
            IC_RXFLR(ctx->base_address) < ctx->rx_fifo_depth - 1) {
            uint32_t cmd = I2C_IC_DATA_CMD__CMD_MASK;
            if (issued == 0 && ctx->pending_xfer) {
                cmd |= I2C_IC_DATA_CMD__RESTART_MASK;
            }
            if (issued == ctx->rx_len - 1) {
                cmd |= I2C_IC_DATA_CMD__STOP_MASK;
            }
            IC_DATA_CMD(ctx->base_address) = cmd;
            issued++;
        }
    }

    /*start reading data out of the RX FIFO if there is any*/
    while (received < ctx->rx_len) {
        if (++loop_cnt > timeout) {
            return I2C_ERROR_TIMEOUT;
        }
        /* If RX data available, read it first */
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__RFNE_MASK) {
            ctx->rx_buf[received++] = (uint8_t)(IC_DATA_CMD(ctx->base_address) & DATA_MASK);
            loop_cnt = 0;
            continue;
        }

        /* Then try to queue more reads if possible */
        if ((issued < ctx->rx_len) &&
            (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFNF_MASK)) {
            uint32_t cmd = I2C_IC_DATA_CMD__CMD_MASK;
            if (issued == ctx->rx_len - 1) {
                cmd |= I2C_IC_DATA_CMD__STOP_MASK;
            }
            IC_DATA_CMD(ctx->base_address) = cmd;
            issued++;
        }

        if (IC_RAW_INTR_STAT(ctx->base_address) & I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK) {
            (void)IC_CLR_TX_ABRT(ctx->base_address);
            return I2C_ERROR_NACK;
        }
    }
    /* Set before ACTIVITY check to ensure STOP is sent when required and
    bus is idle before next transfer */
    ctx->pending_xfer = !xfer->send_stop;
    /* Wait for activity to clear */
    loop_cnt = 0;
    if(!ctx->pending_xfer) {
        while (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            if (++loop_cnt > timeout) {
                (void)IC_CLR_INTR(ctx->base_address);
                return I2C_ERROR_TIMEOUT;
            }
        }

    }
    (void)IC_CLR_INTR(ctx->base_address);

    return I2C_OK;
}

/**
* \brief Get the status of an ongoing non-blocking I2C transfer.
*
* This function returns the current status of a non-blocking I2C controller transfer
* (either read or write). It is used to poll the state of the transfer when callbacks
* are not used or for debugging purposes.
*
* \param id I2C instance identifier (e.g., I2C0, I2C1)
*
* \return Transfer status of type \ref i2c_transfer_status_en. Possible return values:
* - I2C_TRANSFER_STATUS_IN_PROGRESS : Transfer is still ongoing
* - I2C_TRANSFER_STATUS_COMPLETE    : Transfer completed successfully
* - I2C_TRANSFER_STATUS_ABORTED     : Transfer was aborted
* - I2C_TRANSFER_STATUS_ERROR       : Transfer encountered an error
*/
i2c_transfer_status_en i2c_controller_get_transfer_status(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);

    if (ctx == NULL) {
        return I2C_TRANSFER_INVALID_ID;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    /* Check if transfer was aborted */
    if (IC_RAW_INTR_STAT(ctx->base_address) & I2C_IC_INTR_MASK__M_TX_ABRT_MASK ) {
        IC_CLR_TX_ABRT(ctx->base_address);
        return I2C_TRANSFER_STATUS_ABORTED;
    }

    if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__MST_ACTIVITY_MASK) {
        return I2C_TRANSFER_STATUS_IN_PROGRESS;
    }
    if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFE_MASK &&
        !(IC_STATUS(ctx->base_address) & I2C_IC_STATUS__MST_ACTIVITY_MASK) ||
        IC_RAW_INTR_STAT(ctx->base_address) & I2C_IC_INTR_STAT__R_STOP_DET_MASK) {
        return I2C_TRANSFER_STATUS_COMPLETE;
    }

    return I2C_TRANSFER_STATUS_IDLE;
}

/**
* \brief Start a non-blocking write as an I2C controller.
*
* Initiates a non-blocking write operation to the target device at the address
* previously set via \ref i2c_controller_set_target_address. This function begins
* by loading the TX FIFO with available data and configures the I2C interrupts
* to complete the transfer in the ISR.
*
* The callback registered via \ref i2c_register_callback will be triggered when:
* - All data is loaded into the TX FIFO (based on \ref i2c_nonblocking_config_t.block_all)
* - All data is successfully transmitted and acknowledged (based on \ref
    i2c_nonblocking_config_t.block_all)
* - An error occurs (e.g., NACK from target, bus error, arbitration lost, etc.)
*
* \param id    I2C instance identifier (e.g., I2C0, I2C1)
* \param xfer  Pointer to the non-blocking transfer configuration structure
*
* \return Status code of type \ref i2c_status_en. Possible error return values include:
* - I2C_ERROR_PARAMETER     : Invalid transfer configuration (NULL buffer, zero size, etc.)
* - I2C_ERROR               : Generic driver or hardware error
* - I2C_ERROR_BUSY          : Another transfer is already in progress
*/
i2c_status_en i2c_controller_write_non_blocking(i2c_instance_en id, i2c_nonblocking_config_t *xfer)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    i2c_status_en rc  = I2C_OK;
    if ( ctx == NULL || !xfer || !xfer->buf || xfer->size == 0) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR;
    }

    if ((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0) {
        return I2C_ERROR;
    }

    if (ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    if (!ctx->pending_xfer) {
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            return I2C_ERROR_BUSY;
        }
    }

    (void)IC_CLR_INTR(ctx->base_address);
    (void)IC_CLR_TX_ABRT(ctx->base_address);

    ctx->xfer_active = true;
    ctx->tx_buf      = xfer->buf;
    ctx->tx_len      = xfer->size;
    ctx->tx_idx      = 0;
    ctx->send_stop   = xfer->send_stop;
    ctx->dir         = I2C_TRANSFER_WRITE;

    /* Clear  and Disable any pending NVIC interrupts */
    irq_disable((unsigned int)ctx->irqn);
    irq_clear_pending(ctx->irqn);
    (void)IC_CLR_INTR(ctx->base_address);

    /* Fill TX FIFO as much as possible */
    while ((ctx->tx_idx < ctx->tx_len) && (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFNF_MASK)) {
        uint32_t cmd = ctx->tx_buf[ctx->tx_idx];
        /* Restart on first byte */
        if (ctx->tx_idx == 0 && ctx->pending_xfer) {
            cmd |= I2C_IC_DATA_CMD__RESTART_MASK;
        }
        /* Stop on last byte if requested */
        if ((ctx->tx_idx == ctx->tx_len -1) && ctx->send_stop) {
            cmd |= I2C_IC_DATA_CMD__STOP_MASK;
        }
        IC_DATA_CMD(ctx->base_address) = cmd;
        ctx->tx_idx++;
    }

    /* Set TX FIFO threshold: 4 if more data, 0 if all written */
    uint32_t remaining = ctx->tx_len - ctx->tx_idx;
    IC_TX_TL(ctx->base_address) = (remaining > 0) ? ISR_THRESHOLD : 0;

    /* Enable all necessary interrupts */
    IC_INTR_MASK(ctx->base_address) = I2C_IC_INTR_MASK__M_TX_EMPTY_MASK |
                                      I2C_IC_INTR_MASK__M_TX_OVER_MASK  |
                                      I2C_IC_INTR_MASK__M_TX_ABRT_MASK  |
                                      I2C_IC_INTR_MASK__M_STOP_DET_MASK;

    ctx->pending_xfer = !xfer->send_stop;
    irq_enable((unsigned int)ctx->irqn);

    return rc;
}

/**
* \brief Start a non-blocking read as an I2C controller.
*
* Initiates a non-blocking read operation to the target device at the address
* previously configured via \ref i2c_controller_set_target_address. The driver configures
* the necessary interrupts and handles the data transfer in the ISR.
*
* The user-registered callback via \ref i2c_register_callback will be invoked when:
* - All data has been successfully received and written to the buffer
* - An error occurs during the transfer
*
* \param id    I2C instance identifier (e.g., I2C0, I2C1)
* \param xfer  Pointer to the non-blocking transfer configuration structure
*
* \return Status code of type \ref i2c_status_en. Possible error conditions include:
* - I2C_ERROR_PARAMETER     : The transfer configuration is invalid (e.g., NULL buffer, zero size)
* - I2C_ERROR               : Generic error
* - I2C_ERROR_BUSY          : Another transfer is already in progress
*/
i2c_status_en i2c_controller_read_non_blocking(i2c_instance_en id, i2c_nonblocking_config_t *xfer)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if ( ctx == NULL || !xfer || !xfer->buf || xfer->size == 0) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        return I2C_ERROR;
    }

    if ((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0) {
        return I2C_ERROR;
    }

    if (ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    if (!ctx->pending_xfer) {
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            return I2C_ERROR_BUSY;
        }
    }
    /* Setup context */
    ctx->xfer_active = true;
    ctx->rx_buf      = xfer->buf;
    ctx->rx_len      = xfer->size;
    ctx->rx_idx      = 0;
    ctx->tx_len      = xfer->size;
    ctx->tx_idx      = 0;
    ctx->send_stop   = xfer->send_stop;
    ctx->dir         = I2C_TRANSFER_READ;

    /* Clear and disable interrupts */
    irq_disable((unsigned int)ctx->irqn);
    irq_clear_pending(ctx->irqn);
    (void)IC_CLR_INTR(ctx->base_address);

    /* Flush stale RX FIFO */
    while (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__RFNE_MASK) {
        volatile uint8_t discard = (uint8_t)(IC_DATA_CMD(ctx->base_address) & DATA_MASK);
        (void)discard;
    }

    /* Issue initial read commands */
    while ((ctx->tx_idx < ctx->tx_len) &&
           (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__TFNF_MASK)) {

        uint32_t cmd = I2C_IC_DATA_CMD__CMD_MASK;

        if (ctx->tx_idx == 0 && ctx->pending_xfer) {
            cmd |= I2C_IC_DATA_CMD__RESTART_MASK;
        }

        if ((ctx->tx_idx == ctx->tx_len - 1) && ctx->send_stop) {
            cmd |= I2C_IC_DATA_CMD__STOP_MASK;
        }

        IC_DATA_CMD(ctx->base_address) = cmd;
        ctx->tx_idx++;
    }

    /* Set RX FIFO threshold */
    uint32_t rx_th = (ctx->rx_len < (ctx->rx_fifo_depth - ISR_THRESHOLD)) ?
        ctx->rx_len -1 : (ctx->rx_fifo_depth - ISR_THRESHOLD);
    IC_RX_TL(ctx->base_address) = rx_th;

    /* Enable I2C interrupts */
    IC_INTR_MASK(ctx->base_address) = I2C_IC_INTR_MASK__M_RX_FULL_MASK |
                                      I2C_IC_INTR_MASK__M_TX_ABRT_MASK |
                                      I2C_IC_INTR_MASK__M_RX_OVER_MASK |
                                      I2C_IC_INTR_MASK__M_RX_UNDER_MASK;

    ctx->pending_xfer = !xfer->send_stop;
    irq_enable((unsigned int)ctx->irqn);
    return I2C_OK;
}

/**
* \brief Get the number of bytes transferred in a non-blocking I2C operation.
*
* This function returns the number of bytes successfully transferred (either transmitted or received)
* since the last call to a non-blocking read or write function on the specified I2C instance.
*
* \param  id     I2C instance identifier (e.g., I2C0, I2C1)
* \param count  Pointer to a variable where the transferred byte count will be stored
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK                 : Count retrieved successfully
* - I2C_ERROR_PARAMETER    : Invalid instance or null pointer
* - I2C_ERROR              : Generic error occurred
*/
i2c_status_en i2c_controller_get_transfer_count(i2c_instance_en id, uint32_t *count)
{
    /* Get the context associated with this instance */
    i2c_ctx_t *ctx = get_i2c_ctx(id);

    /* Check for null pointer */
    if (count == NULL || ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    /* Initialize count to 0 */
    *count = 0;

    /* Handle write direction */
    if (ctx->dir == I2C_TRANSFER_WRITE) {
        uint32_t tx_fifo_level = IC_TXFLR(ctx->base_address);
        if (ctx->tx_idx >= tx_fifo_level) {
            *count = ctx->tx_idx - tx_fifo_level;
        }
    }
    /* Handle read direction */
    else if (ctx->dir == I2C_TRANSFER_READ) {
        *count = ctx->rx_idx;
    }

    return I2C_OK;
}

/**
* \brief I2C non-blocking transfer interrupt handler.
*
* This function is invoked inside the I2C interrupt handler to manage the
* progress of a non-blocking I2C transfer. It handles both transmit (TX)
* and receive (RX) paths, manages FIFO states, detects transfer completion,
* and invokes the user-provided callback when appropriate.
*
* It should be called from the I2C interrupt context and is responsible for:
* - Checking interrupt status flags (e.g., TX_EMPTY, RX_FULL, TX_ABORT, etc.)
* - Managing data flow in/out of FIFOs
* - Detecting and handling errors
* - Calling the registered event callback upon transfer completion or failure
*
* \param id I2C instance identifier (e.g., I2C0, I2C1, I2C2)
*
* \return I2C status code indicating success, error, or unhandled condition.
*/
ISR_CODE i2c_status_en i2c_isr(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    i2c_status_en rc = I2C_OK;
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *base = ctx->base_address;
    uint32_t intr_stat = IC_INTR_STAT(base);
    uint32_t raw_intr_stat = IC_RAW_INTR_STAT(base);

    /* TX ABORT */
    if (intr_stat & I2C_IC_INTR_STAT__R_TX_ABRT_MASK) {
        (void)IC_CLR_TX_ABRT(base);
        IC_INTR_MASK(base) &= ~(
            I2C_IC_INTR_MASK__M_TX_EMPTY_MASK |
            I2C_IC_INTR_MASK__M_TX_ABRT_MASK |
            I2C_IC_INTR_MASK__M_TX_OVER_MASK);

         /* Disable all I2C interrupts */
        IC_INTR_MASK(ctx->base_address) = 0;

        /* clear all pending interrupts */
        (void)IC_CLR_INTR(ctx->base_address);

        ctx->tx_idx       = 0;
        ctx->tx_buf       = NULL;
        ctx->rx_idx       = 0;
        ctx->rx_buf       = NULL;
        ctx->pending_xfer = false;
        ctx->tx_len       = 0;
        ctx->rx_len       = 0;
        ctx->xfer_active  = false;

        if (ctx->event_cb_func) {
            ctx->event_cb_func(id, I2C_EVENT_ABORT, ctx->user_data);
        }
        return I2C_ERROR_NACK;
    }

    /* CONTROLLER PATH */
    if (i2c_ctx_is_mode_active(ctx, I2C_MODE_CONTROLLER)) {
        /* Controller READ path: service RX_FULL and keep issuing READ cmds */
        if(ctx->dir != I2C_TRANSFER_WRITE) {
            if (intr_stat & I2C_IC_INTR_STAT__R_RX_FULL_MASK &&
	           !(raw_intr_stat & I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK)) {
                while ((ctx->rx_idx < ctx->rx_len) &&
                    (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__RFNE_MASK)) {
                    ctx->rx_buf[ctx->rx_idx++] = (uint8_t)(IC_DATA_CMD(ctx->base_address) & DATA_MASK);
                    if ((ctx->tx_idx < ctx->tx_len) && (IC_STATUS(ctx->base_address) &
                    I2C_IC_STATUS__TFNF_MASK)) {

                        uint32_t cmd = I2C_IC_DATA_CMD__CMD_MASK;
                        if ((ctx->tx_idx == ctx->tx_len - 1) && ctx->send_stop) {
                            cmd |= I2C_IC_DATA_CMD__STOP_MASK;
                        }
                        IC_DATA_CMD(ctx->base_address) = cmd;
                        ctx->tx_idx++;
                    }
                }

                if (ctx->rx_idx >= ctx->rx_len) {
                    IC_INTR_MASK(ctx->base_address) &= ~(I2C_IC_INTR_MASK__M_RX_FULL_MASK |
                       I2C_IC_INTR_MASK__M_TX_ABRT_MASK  |
                       I2C_IC_INTR_MASK__M_RX_OVER_MASK  |
                       I2C_IC_INTR_MASK__M_RX_UNDER_MASK);
                    irq_clear_pending(ctx->irqn);
                    ctx->xfer_active = false;
                    if (ctx->event_cb_func) {
                      ctx->event_cb_func(id, I2C_EVENT_READ_COMPLETE, ctx->user_data);
                    }
                }
                else {
                    uint32_t remaining = ctx->rx_len - ctx->rx_idx;
                    uint32_t rx_th = (remaining < (ctx->rx_fifo_depth - ISR_THRESHOLD)) ?
                        remaining - 1 : (ctx->rx_fifo_depth - ISR_THRESHOLD);
                    IC_RX_TL(ctx->base_address) = rx_th;
                }
                while ((ctx->tx_idx < ctx->tx_len) &&
                    (IC_STATUS(base) & I2C_IC_STATUS__TFNF_MASK)) {
                    uint32_t cmd = I2C_IC_DATA_CMD__CMD_MASK;

                    if ((ctx->tx_idx == ctx->tx_len - 1) && ctx->send_stop) {
                        cmd |= I2C_IC_DATA_CMD__STOP_MASK;
                    }
                    IC_DATA_CMD(ctx->base_address) = cmd;
                    ctx->tx_idx++;
                }
            }
        }

        /* TX EMPTY */
        if(ctx->dir != I2C_TRANSFER_READ) {
            /* Controller WRITE path: service TX_EMPTY and push data bytes (STOP on last) */
            if ((intr_stat & I2C_IC_INTR_STAT__R_TX_EMPTY_MASK) &&
                !(raw_intr_stat & I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK)) {
                while ((ctx->tx_idx < ctx->tx_len) &&
                    (IC_STATUS(base) & I2C_IC_STATUS__TFNF_MASK)) {
                    uint32_t cmd = 0;
                    uint8_t data = ctx->tx_buf[ctx->tx_idx];
                    if ((ctx->tx_idx == (ctx->tx_len) - 1) && ctx->send_stop) {
                        cmd |= I2C_IC_DATA_CMD__STOP_MASK;
                    }
                    cmd |= (data & DATA_MASK);
                    IC_DATA_CMD(base) = cmd;
                    ctx->tx_idx++;
                }

                if ((ctx->tx_idx >= ctx->tx_len) && (!(IC_STATUS(base) & I2C_IC_STATUS__TFE_MASK))) {
                    IC_TX_TL(base) = 0;
                    if (ctx->event_cb_func) {
                        ctx->event_cb_func(id, I2C_EVENT_WRITE_IN_TX_FIFO, ctx->user_data);
                    }
                }

                if ((ctx->tx_idx >= ctx->tx_len) && (IC_STATUS(base) & I2C_IC_STATUS__TFE_MASK)) {
                    IC_INTR_MASK(ctx->base_address) &= ~(I2C_IC_INTR_MASK__M_TX_EMPTY_MASK |
                        I2C_IC_INTR_MASK__M_TX_OVER_MASK |
                        I2C_IC_INTR_MASK__M_TX_ABRT_MASK |
                        I2C_IC_INTR_MASK__M_STOP_DET_MASK);
                    irq_clear_pending(ctx->irqn);
                    ctx->xfer_active = false;
                    if (ctx->event_cb_func) {
                        ctx->event_cb_func(id, I2C_EVENT_WRITE_COMPLETE, ctx->user_data);
                    }
                }
            }
        }
    }
    /* TARGET PATH */
    else if (i2c_ctx_is_mode_active(ctx, I2C_MODE_TARGET)) {
        /* Target RECEIVE path: service RX_FULL and drain RX FIFO to rx_buf */
        if (ctx->dir == I2C_TRANSFER_READ) {
            if (intr_stat & I2C_IC_INTR_STAT__R_RX_FULL_MASK) {
                while ((ctx->rx_idx < ctx->rx_len) &&
                    (IC_STATUS(base) & I2C_IC_STATUS__RFNE_MASK)) {
                    ctx->rx_buf[ctx->rx_idx++] = (uint8_t)(IC_DATA_CMD(base) & DATA_MASK);
                }
            }

            if ((ctx->rx_idx >= ctx->rx_len) && !(IC_STATUS(base) & I2C_IC_STATUS__RFNE_MASK)) {
                IC_INTR_MASK(base) &= ~(I2C_IC_INTR_MASK__M_RX_FULL_MASK |
                                    I2C_IC_INTR_MASK__M_STOP_DET_MASK |
                                    I2C_IC_INTR_MASK__M_RX_OVER_MASK);
                irq_clear_pending(ctx->irqn);
                ctx->xfer_active = false;
                if (ctx->event_cb_func) {
                    ctx->event_cb_func(id, I2C_EVENT_READ_COMPLETE, ctx->user_data);
                }
            }
        }
        else if (ctx->dir == I2C_TRANSFER_WRITE) {
            /* Target TRANSMIT path: on RD_REQ push bytes to TX FIFO; on RX_DONE finish transfer */
            if (intr_stat & I2C_IC_INTR_STAT__R_RD_REQ_MASK) {
                while ((ctx->tx_idx < ctx->tx_len) &&
                    (IC_STATUS(base) & I2C_IC_STATUS__TFNF_MASK)) {
                    uint32_t cmd = 0;
                    uint8_t data = ctx->tx_buf[ctx->tx_idx];
                    cmd |= (data & DATA_MASK);
                    IC_DATA_CMD(base) = cmd;
                    ctx->tx_idx++;
                }
                IC_CLR_RD_REQ(base);
            }
            if (intr_stat & I2C_IC_INTR_STAT__R_RX_DONE_MASK) {
                (void)IC_CLR_RX_DONE(base);
                /* Disable all target write interrupts */
                IC_INTR_MASK(base) = 0;
                irq_clear_pending(ctx->irqn);
                ctx->xfer_active = false;
                if (ctx->event_cb_func) {
                    ctx->event_cb_func(id, I2C_EVENT_WRITE_COMPLETE, ctx->user_data);
                }
            }
        }
    }

    /*  STOP DETECTED  */
    if (intr_stat & I2C_IC_INTR_STAT__R_STOP_DET_MASK) {
        (void)IC_CLR_STOP_DET(base);
        IC_INTR_MASK(base) &= ~I2C_IC_INTR_MASK__M_STOP_DET_MASK;
        ctx->xfer_active = false;
        if (ctx->event_cb_func) {
            ctx->event_cb_func(id, I2C_EVENT_STOP_DET, ctx->user_data);
        }
    }

    /* TX Overflow */
    if (intr_stat & I2C_IC_INTR_STAT__R_TX_OVER_MASK) {
        (void)IC_CLR_TX_OVER(ctx->base_address);
        IC_INTR_MASK(ctx->base_address) &= ~I2C_IC_INTR_MASK__M_TX_OVER_MASK;
        irq_clear_pending(ctx->irqn);
        ctx->xfer_active = false;
        if (ctx->event_cb_func) {
            ctx->event_cb_func(id, I2C_EVENT_TX_OVERFLOW, ctx->user_data);
        }
    }

    /* RX Overflow */
    if (intr_stat & I2C_IC_INTR_STAT__R_RX_OVER_MASK) {
        (void)IC_CLR_RX_OVER(ctx->base_address);
        IC_INTR_MASK(ctx->base_address) &= ~I2C_IC_INTR_MASK__M_RX_OVER_MASK;
        irq_clear_pending(ctx->irqn);
        ctx->xfer_active = false;
        if (ctx->event_cb_func) {
            ctx->event_cb_func(id, I2C_EVENT_RX_OVERFLOW, ctx->user_data);
        }
    }

    /* RX Underflow */
    if (intr_stat & I2C_IC_INTR_STAT__R_RX_UNDER_MASK) {
        (void)IC_CLR_RX_UNDER(ctx->base_address);
        IC_INTR_MASK(ctx->base_address) &= ~I2C_IC_INTR_MASK__M_RX_UNDER_MASK;
        irq_clear_pending(ctx->irqn);
        ctx->xfer_active = false;
        if (ctx->event_cb_func) {
            ctx->event_cb_func(id, I2C_EVENT_RX_UNDERFLOW, ctx->user_data);
        }
    }

    return I2C_OK;
}


/**
 * \brief Configure the I²C peripheral for target (slave) mode operation.
 *
 * Sets up the I²C peripheral to operate in target mode, formerly referred to as slave mode.
 * This function must be called only when the I²C block is disabled. After enabling the block
 * using \ref i2c_enable, the configuration cannot be changed until it is disabled again.
 *
 * The following parameters are configured:
 * - Addressing mode (7-bit or 10-bit)
 * - Target address (address of this device)
 * - Bus speed (standard, fast, or fast-plus)
 * - General call response (if the target should respond to general call addresses)
 * - Stuck-low timeout values for SCL and SDA lines
 *
 * \param id   I²C instance identifier (e.g., I2C2)
 * \param cfg  Pointer to the configuration structure containing target mode settings
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Configuration applied successfully
 * - I2C_ERROR_PARAMETER : Invalid instance or configuration parameters
 * - I2C_ERROR           : Configuration could not be applied (e.g., block is enabled)
 */
i2c_status_en i2c_target_set_config(i2c_instance_en id, i2c_target_config_t *cfg)
{
    uint32_t con = 0;
    uint32_t base_clock;
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (cfg == NULL || ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_supports_mode(ctx, I2C_SUPPORTED_MODE_TARGET)) {
        return I2C_ERROR_UNSUPPORTED;
    }

    /* Check if I2C is enabled */
    if (IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) {
        return I2C_ERROR; /* must be disabled for configuration */
    }

    IC_CON(ctx->base_address) = 0;
    /* I2C_IC_CON__STOP_DET_IFADDRESSED_POS (bit 7) */
    con |= I2C_IC_CON__STOP_DET_IFADDRESSED_MASK;
    /* I2C2_IC_CON__IC_SLAVE_DISABLE_POS (bit 6) */
    con |= (0 << I2C_IC_CON__IC_SLAVE_DISABLE_POS);
    /* I2C2_IC_CON__IC_10BITADDR_SLAVE_POS (bit 3) */
    con |= (cfg->ten_bit_addr ? I2C_IC_CON__IC_10BITADDR_SLAVE_MASK : 0);
    /* MASTER_MODE (bit 0) */
    con |= (0 << I2C_IC_CON__MASTER_MODE_POS);
    /* Enable RESTART handling (bit 5) */
    con |= I2C_IC_CON__IC_RESTART_EN_MASK;

    IC_CON(ctx->base_address) = con;

    SET_REG_FIELD(IC_ACK_GENERAL_CALL(ctx->base_address), I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_POS,
        I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_WIDTH, cfg->general_call_response);

    clk_get_rate(ctx->clk_id, &base_clock);
    base_clock /= KILO_HZ_DIVIDER;				/* Convert Hz to KHz */
    i2c_status_en status = i2c_configure_speed(ctx, cfg->speed, base_clock);
    if (status != I2C_OK) {
        return status;
    }
    IC_SCL_STUCK_AT_LOW_TIMEOUT(ctx->base_address) = cfg->scl_stuck_timeout_ms;
    IC_SDA_STUCK_AT_LOW_TIMEOUT(ctx->base_address) = cfg->sda_stuck_timeout_ms;

    /* Setting the target's own address*/
    IC_SAR(ctx->base_address) = cfg->target_address;

    ctx->current_mode = I2C_MODE_TARGET;
    ctx->mode_configured = true;

    return I2C_OK;
}

/**
 * \brief Retrieve the current configuration of the I²C peripheral in target mode.
 *
 * Retrieves the active configuration parameters of the I²C peripheral when operating in target mode.
 * This function can be used to inspect the current state of the peripheral, including addressing mode,
 * target address, bus speed, general call setting, and stuck-low timeout values.
 *
 * \param id   I²C instance identifier (e.g., I2C2)
 * \param cfg  Pointer to a configuration structure that will be populated with the current settings
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Configuration retrieved successfully
 * - I2C_ERROR_PARAMETER : Invalid instance or NULL pointer
 */
i2c_status_en i2c_target_get_config(i2c_instance_en id, i2c_target_config_t *cfg)
{

    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    uint32_t i2c_con = IC_CON(ctx->base_address);
    cfg->ten_bit_addr = (i2c_con & I2C_IC_CON__IC_10BITADDR_SLAVE_MASK) ? true : false;

    uint32_t general_call = IC_ACK_GENERAL_CALL(ctx->base_address);
    cfg->general_call_response = I2C_GET_FIELD(general_call, IC_ACK_GENERAL_CALL,
        ACK_GEN_CALL);

    cfg->scl_stuck_timeout_ms = IC_SCL_STUCK_AT_LOW_TIMEOUT(ctx->base_address);
    cfg->sda_stuck_timeout_ms = IC_SDA_STUCK_AT_LOW_TIMEOUT(ctx->base_address);
    cfg->target_address = IC_SAR(ctx->base_address);

    return I2C_OK;
}

/**
 * \brief Get the number of bytes transferred in the last non-blocking I²C operation.
 *
 * Returns the number of bytes that have been transferred since the last invocation of a
 * non-blocking read or write API.
 *
 * \param id     I²C instance identifier (e.g., I2C2)
 * \param count  Pointer to a variable that will be updated with the number of bytes transferred
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Byte count retrieved successfully
 * - I2C_ERROR_PARAMETER : Invalid instance or NULL pointer
 */
i2c_status_en i2c_target_get_transfer_count(i2c_instance_en id, uint32_t *count)
{

    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (count == NULL || ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    *count = 0;

    if (ctx->dir == I2C_TRANSFER_READ) {  /* Target receiving data from controller */
        *count = ctx->rx_idx;
    }
    else if (ctx->dir == I2C_TRANSFER_WRITE) { /* Target sending data to controller */
        uint32_t tx_fifo_level = IC_TXFLR(ctx->base_address);
        if (ctx->tx_idx >= tx_fifo_level) {
            *count = ctx->tx_idx - tx_fifo_level;
        }
    }

    return I2C_OK;
}

/**
 * \brief Prepare the I²C peripheral to receive a write from the controller.
 *
 * Prepares the I²C peripheral, configured in target mode, to receive data from the controller.
 * If data already exists in the RX FIFO, it will be copied immediately to the provided buffer.
 * Remaining data will be received asynchronously through the I²C interrupt service routine.
 *
 * This function must be called with the I²C peripheral enabled and properly configured in target mode.
 *
 * \param id    I²C instance identifier (e.g., I2C2)
 * \param buf   Pointer to the buffer that will receive incoming data
 * \param size  Number of bytes expected in the transfer
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Transfer prepared successfully
 * - I2C_ERROR_PARAMETER : Invalid arguments (e.g., NULL buffer or zero size)
 * - I2C_ERROR_BUSY      : Bus is busy or another transfer is in progress
 */
i2c_status_en i2c_target_prep_controller_write(i2c_instance_en id, uint8_t *buf, uint32_t size)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL || buf == NULL || size == 0) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_TARGET)) {
        return I2C_ERROR;
    }

    if (ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    if (!ctx->pending_xfer) {
        if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
            return I2C_ERROR_BUSY;
        }
    }

    /* Clear interrupt status */
    (void)IC_CLR_INTR(ctx->base_address);

    /* Prepare the context for reception */
    ctx->xfer_active = true;
    ctx->rx_buf = buf;
    ctx->rx_len = size;
    ctx->rx_idx = 0;
    ctx->tx_buf = NULL;
    ctx->tx_len = 0;
    ctx->tx_idx = 0;
    ctx->dir = I2C_TRANSFER_READ;

    /* Disable and clear NVIC IRQ before configuration */
    irq_disable((unsigned int)ctx->irqn);
    IC_INTR_MASK(ctx->base_address) = 0;
    irq_clear_pending(ctx->irqn);
    (void)IC_CLR_INTR(ctx->base_address);

    /* Set RX FIFO threshold */
    uint32_t rx_threshold = size < ctx->rx_fifo_depth ? (size - 1) : TARGET_READ_THRESHOLD;
    IC_RX_TL(ctx->base_address) = rx_threshold;
    /* Enable RX_FULL, RX_OVER, and STOP_DET interrupts */
    IC_INTR_MASK(ctx->base_address) |= (
        I2C_IC_INTR_MASK__M_RX_FULL_MASK |
        I2C_IC_INTR_MASK__M_RX_OVER_MASK |
        I2C_IC_INTR_MASK__M_STOP_DET_MASK
    );
    /* Enable IRQ after configuration */
    irq_enable((unsigned int)ctx->irqn);

    return I2C_OK;
}

/**
 * \brief Prepare the I²C peripheral to send data to the controller in target mode.
 *
 * Prepares the I²C peripheral, configured in target mode, to transmit data to the controller.
 * This function is typically called in response to a read request from the controller.
 * The transfer is completed asynchronously through the I²C interrupt service routine.
 *
 * This function must be called with the I²C peripheral enabled and properly configured in target mode.
 *
 * \param id    I²C instance identifier (e.g., I2C2)
 * \param buf   Pointer to the data buffer containing bytes to be transmitted
 * \param size  Number of bytes to transmit
 *
 * \return Status code of type \ref i2c_status_en:
 * - I2C_OK              : Transfer prepared successfully
 * - I2C_ERROR_PARAMETER : Invalid arguments (e.g., NULL buffer or zero size)
 * - I2C_ERROR_BUSY      : Bus is busy or another transfer is in progress
 * - I2C_ERROR           : I²C block is disabled
 */
i2c_status_en i2c_target_prep_controller_read(i2c_instance_en id, uint8_t *buf, uint32_t size)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL || buf == NULL || size == 0) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if ((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0) {
        return I2C_ERROR;
    }

    if (!i2c_ctx_is_mode_active(ctx, I2C_MODE_TARGET)) {
        return I2C_ERROR;
    }

    if (ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    /* Clear any stale interrupts */
    (void)IC_CLR_INTR(ctx->base_address);

    /* Prepare context for transmit */
    ctx->xfer_active = true;
    ctx->tx_buf = buf;
    ctx->tx_len = size;
    ctx->tx_idx = 0;
    ctx->rx_buf = NULL;
    ctx->rx_len = 0;
    ctx->rx_idx = 0;
    ctx->dir = I2C_TRANSFER_WRITE;

    irq_disable((unsigned int)ctx->irqn);
    IC_INTR_MASK(ctx->base_address) = 0;
    irq_clear_pending(ctx->irqn);

    /* Set TX FIFO threshold: 2 if data remains, else 0 if fully loaded */
    IC_TX_TL(ctx->base_address) = size > 0 ? TARGET_WRITE_THRESHOLD : 0;
    /* Enable interrupts for RD_REQ, RX_DONE, STOP_DET */
    IC_INTR_MASK(ctx->base_address) |= (
        I2C_IC_INTR_MASK__M_RD_REQ_MASK |
        I2C_IC_INTR_MASK__M_RX_DONE_MASK |
        I2C_IC_INTR_MASK__M_STOP_DET_MASK
    );

    irq_enable((unsigned int)ctx->irqn);

    return I2C_OK;
}

/**
* \brief Get the status of an ongoing non-blocking I²C transfer.
*
* This function returns the current status of a non-blocking I²C target transfer
* (either read or write). It is used to poll the state of the transfer when callbacks
* are not used or for debugging purposes.
*
* \param id I²C instance identifier (e.g., I2C2)
*
* \return Transfer status of type \ref i2c_transfer_status_en. Possible return values:
* - I2C_TRANSFER_STATUS_IN_PROGRESS : Transfer is still ongoing
* - I2C_TRANSFER_STATUS_COMPLETE    : Transfer completed successfully
* - I2C_TRANSFER_STATUS_ABORTED     : Transfer was aborted
* - I2C_TRANSFER_STATUS_ERROR       : Transfer encountered an error
*/
i2c_transfer_status_en i2c_target_get_transfer_status(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_TRANSFER_INVALID_ID;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    /* Bus error detection */
    if (IC_INTR_STAT(ctx->base_address) &
        (I2C_IC_INTR_STAT__R_RX_OVER_MASK | I2C_IC_INTR_STAT__R_RX_UNDER_MASK)) {
        return I2C_TRANSFER_STATUS_ERROR;
    }

    /* Check is target transfer is aborted */
    if (IC_INTR_STAT(ctx->base_address) & I2C_IC_INTR_STAT__R_TX_ABRT_MASK) {
        return I2C_TRANSFER_STATUS_ABORTED;
    }

    /* Check for bus activity indicating transfer in progress */
    if (IC_STATUS(ctx->base_address) & I2C_IC_STATUS__ACTIVITY_MASK) {
        return I2C_TRANSFER_STATUS_IN_PROGRESS;
    }

    /* Check if STOP detected, indicating transfer completion */
    if (IC_INTR_STAT(ctx->base_address) & I2C_IC_INTR_STAT__R_STOP_DET_MASK) {
        return I2C_TRANSFER_STATUS_COMPLETE;
    }

    return I2C_TRANSFER_STATUS_IDLE;
}

/**
* \brief Abort an ongoing I²C transfer in target mode.
*
* Aborts a currently active I²C transfer on the specified target instance.
* This function issues a STOP condition on the bus (if possible), clears both TX and RX FIFOs,
* and resets the internal transfer state.
*
* This can be used in case of a timeout, bus error, or user-initiated cancellation.
*
* \param id I2C instance identifier (e.g., I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK                 : Transfer aborted successfully
* - I2C_ERROR_PARAMETER    : Invalid transfer configuration (e.g., NULL buffer, zero size)
* - I2C_ERROR              : Hardware error occurred while applying configuration
*/
i2c_status_en i2c_target_abort(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    if (((IC_ENABLE(ctx->base_address) & I2C_IC_ENABLE__ENABLE_MASK) == 0) ||
        (!i2c_ctx_is_mode_active(ctx, I2C_MODE_TARGET))) {
        return I2C_ERROR;
    }

    /* Abort the transfer by setting ABORT bit in IC_ENABLE */
    IC_ENABLE(ctx->base_address) |= I2C_IC_ENABLE__ABORT_MASK;

    if (ctx->event_cb_func) {
        ctx->event_cb_func(id, I2C_EVENT_ABORT, ctx->user_data);
    }
    return I2C_OK;
}

/**
 * \brief Get I²C Standard-mode SCL low/high counts.
 *
 * Retrieves the Standard-mode SCL low and high count values from the I²C
 * hardware registers and stores them in the provided output variables.
 *
 * \param id            I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param ss_low_count  Pointer to a variable that will receive the SCL low count (must be non-NULL).
 * \param ss_high_count Pointer to a variable that will receive the SCL high count (must be non-NULL).
 *
 * \return
 * - I2C_OK              : Values retrieved successfully.
 * - I2C_ERROR_PARAMETER : Invalid instance or NULL pointer provided.
 */
i2c_status_en i2c_s_get_standard_speed_high_low_count(i2c_instance_en id,
                                                      uint32_t *ss_low_count,
                                                      uint32_t *ss_high_count)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if ( (ctx == NULL) || (ss_low_count == NULL) || (ss_high_count == NULL)) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;

    *ss_low_count  = (uint32_t)I2C_GET_FIELD(i2c->IC_SS_SCL_LCNT, IC_SS_SCL_LCNT, IC_SS_SCL_LCNT);
    *ss_high_count = (uint32_t)I2C_GET_FIELD(i2c->IC_SS_SCL_HCNT, IC_SS_SCL_HCNT, IC_SS_SCL_HCNT);

    return I2C_OK;
}

/**
 * \brief Get I²C Fast-mode SCL low/high counts.
 *
 * Retrieves the Fast-mode SCL low and high count values from the I²C
 * hardware registers and stores them in the provided output variables.
 *
 * \param id            I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param ss_low_count  Pointer to a variable that will receive the SCL low count (must be non-NULL).
 * \param ss_high_count Pointer to a variable that will receive the SCL high count (must be non-NULL).
 *
 * \return
 * - I2C_OK              : Values retrieved successfully.
 * - I2C_ERROR_PARAMETER : Invalid instance or NULL pointer provided.
 */
i2c_status_en i2c_s_get_fast_speed_high_low_count(i2c_instance_en id,
                                                  uint32_t *fs_low_count,
                                                  uint32_t *fs_high_count)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if ((ctx == NULL) || (fs_low_count == NULL) || (fs_high_count == NULL)) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;

    *fs_low_count  = (uint32_t)I2C_GET_FIELD(i2c->IC_FS_SCL_LCNT, IC_FS_SCL_LCNT, IC_FS_SCL_LCNT);
    *fs_high_count = (uint32_t)I2C_GET_FIELD(i2c->IC_FS_SCL_HCNT, IC_FS_SCL_HCNT, IC_FS_SCL_HCNT);

    return I2C_OK;
}

/**
 * \brief Get SDA RX/TX hold time configuration.
 *
 * Reads the SDA RX and TX hold time values from the IC_SDA_HOLD register
 * and stores them in the provided output variables.
 *
 * \param id                I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param sda_hold_time_rx  Pointer to a variable that will receive the SDA RX hold time (must be non-NULL).
 * \param sda_hold_time_tx  Pointer to a variable that will receive the SDA TX hold time (must be non-NULL).
 *
 * \return
 * - I2C_OK              : Values retrieved successfully.
 * - I2C_ERROR_PARAMETER : Invalid I²C instance or NULL pointer argument.
 */
i2c_status_en i2c_s_get_sda_hold_config(i2c_instance_en id,
                                        uint32_t *sda_hold_time_rx,
                                        uint32_t *sda_hold_time_tx)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL || (sda_hold_time_rx == NULL) || (sda_hold_time_tx == NULL) ) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;

    *sda_hold_time_rx = (uint32_t)I2C_GET_FIELD(i2c->IC_SDA_HOLD, IC_SDA_HOLD, IC_SDA_RX_HOLD);
    *sda_hold_time_tx = (uint32_t)I2C_GET_FIELD(i2c->IC_SDA_HOLD, IC_SDA_HOLD, IC_SDA_TX_HOLD);

    return I2C_OK;
}

/**
 * \brief Set Standard-mode SCL low/high counts.
 *
 * Disables the I²C block, programs the Standard-mode SCL low/high count
 * registers (IC_SS_SCL_LCNT / IC_SS_SCL_HCNT), then re-enables the block.
 *
 * \param id            I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param ss_low_count  Standard-mode SCL low count value to program.
 * \param ss_high_count Standard-mode SCL high count value to program.
 *
 * \return
 * - I2C_OK              : Counts programmed successfully.
 * - I2C_ERROR_PARAMETER : Invalid I²C instance context.
 */
i2c_status_en i2c_s_set_standard_speed_high_low_count(i2c_instance_en id,
                                                      uint32_t ss_low_count,
                                                      uint32_t ss_high_count)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;
    SET_REG_FIELD(IC_SS_SCL_LCNT(ctx->base_address), I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_POS,
        I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_WIDTH,ss_low_count);
    SET_REG_FIELD(IC_SS_SCL_HCNT(ctx->base_address), I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_POS,
        I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_WIDTH,ss_high_count);

    return I2C_OK;
}

/**
 * \brief Set Fast-mode SCL low/high counts.
 *
 * Disables the I²C block, programs the Fast-mode SCL low/high count
 * registers (IC_FS_SCL_LCNT / IC_FS_SCL_HCNT), then re-enables the block.
 *
 * \param id            I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param fs_low_count  Fast-mode SCL low count value to program.
 * \param fs_high_count Fast-mode SCL high count value to program.
 *
 * \return
 * - I2C_OK              : Counts programmed successfully.
 * - I2C_ERROR_PARAMETER : Invalid I²C instance context.
 */
i2c_status_en i2c_s_set_fast_speed_high_low_count(i2c_instance_en id,
                                                  uint32_t fs_low_count,
                                                  uint32_t fs_high_count)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;
    SET_REG_FIELD(IC_FS_SCL_LCNT(ctx->base_address), I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_POS,
        I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_WIDTH,fs_low_count);
    SET_REG_FIELD(IC_FS_SCL_HCNT(ctx->base_address), I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_POS,
        I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_WIDTH,fs_high_count);

    return I2C_OK;
}

/**
 * \brief Set SDA RX/TX hold times.
 *
 * Disables the I²C block, programs the SDA RX and TX hold times in the
 * IC_SDA_HOLD register, then re-enables the block.
 *
 * \param id                I²C instance identifier (e.g., I2C0, I2C1, I2C2).
 * \param sda_hold_time_rx  SDA RX hold time value to program.
 * \param sda_hold_time_tx  SDA TX hold time value to program.
 *
 * \return
 * - I2C_OK              : Hold times programmed successfully.
 * - I2C_ERROR_PARAMETER : Invalid I²C instance context.
 */
i2c_status_en i2c_s_set_sda_hold_config(i2c_instance_en id,
                                         uint32_t sda_hold_time_rx,
                                         uint32_t sda_hold_time_tx)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return I2C_ERROR; /* instance was not initialized */
    }

    I2C_REG_Type *i2c = ctx->base_address;
    SET_REG_FIELD(IC_SDA_HOLD(ctx->base_address), I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_POS,
        I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_WIDTH,sda_hold_time_rx);
    SET_REG_FIELD(IC_SDA_HOLD(ctx->base_address), I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_POS,
        I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_WIDTH,sda_hold_time_tx);

    return I2C_OK;
}

/**
* \brief Suspend the I²C peripheral and save its register state.
*
* This function saves all critical I²C hardware registers, disables any active
* interrupts, disables the I²C block, and gates the peripheral clock. It is
* intended to be called before entering a low-power sleep state so that the
* driver can be fully restored by \ref i2c_resume after wakeup.
*
* A suspend request is rejected if a transfer is currently in progress.
* The caller must ensure all transfers are complete (or aborted) before
* suspending.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C1, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Peripheral suspended successfully
* - I2C_ERROR_PARAMETER : Invalid I²C instance identifier
* - I2C_ERROR_BUSY      : A transfer is currently in progress
*/
i2c_status_en i2c_suspend(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    /* Refuse to suspend while a non-blocking transfer is active */
    if (ctx->xfer_active) {
        return I2C_ERROR_BUSY;
    }

    I2C_REG_Type *i2c = ctx->base_address;

    /* Save hardware register state */
    ctx->saved_state.ic_con              = IC_CON(i2c);
    ctx->saved_state.ic_tar              = IC_TAR(i2c);
    ctx->saved_state.ic_sar              = IC_SAR(i2c);
    ctx->saved_state.ic_ss_scl_hcnt      = IC_SS_SCL_HCNT(i2c);
    ctx->saved_state.ic_ss_scl_lcnt      = IC_SS_SCL_LCNT(i2c);
    ctx->saved_state.ic_fs_scl_hcnt      = IC_FS_SCL_HCNT(i2c);
    ctx->saved_state.ic_fs_scl_lcnt      = IC_FS_SCL_LCNT(i2c);
    ctx->saved_state.ic_sda_hold         = IC_SDA_HOLD(i2c);
    ctx->saved_state.ic_sda_setup        = IC_SDA_SETUP(i2c);
    ctx->saved_state.ic_fs_spklen        = IC_FS_SPKLEN(i2c);
    ctx->saved_state.ic_scl_stuck_timeout = IC_SCL_STUCK_AT_LOW_TIMEOUT(i2c);
    ctx->saved_state.ic_sda_stuck_timeout = IC_SDA_STUCK_AT_LOW_TIMEOUT(i2c);
    ctx->saved_state.ic_intr_mask        = IC_INTR_MASK(i2c);
    ctx->saved_state.ic_enable           = IC_ENABLE(i2c);
    ctx->saved_state.ic_ack_general_call = IC_ACK_GENERAL_CALL(i2c);

    /* Disable NVIC interrupt for this instance */
    NVIC_DisableIRQ(ctx->irqn);
    NVIC_ClearPendingIRQ(ctx->irqn);

    /* Mask all I²C interrupts at the peripheral */
    IC_INTR_MASK(i2c) = 0;
    (void)IC_CLR_INTR(i2c);

    /* Disable the I²C block */
    SET_REG_FIELD(IC_ENABLE(i2c), I2C_IC_ENABLE__ENABLE_POS,
        I2C_IC_ENABLE__ENABLE_WIDTH, DISABLE);

    /* Gate the peripheral clock */
    clk_disable(ctx->clk_id);

    ctx->suspended = true;

    return I2C_OK;
}

/**
* \brief Resume the I²C peripheral from a previously suspended state.
*
* This function restores the I²C hardware to the state it was in prior to the
* last call to \ref i2c_suspend. It re-enables the peripheral clock, restores
* all saved configuration registers, and re-enables the I²C block and its NVIC
* interrupt if they were active at the time of suspension.
*
* \param id  I²C instance identifier (e.g., I2C0, I2C1, I2C2)
*
* \return Status code of type \ref i2c_status_en:
* - I2C_OK              : Peripheral resumed successfully
* - I2C_ERROR_PARAMETER : Invalid I²C instance identifier
* - I2C_ERROR           : Instance was not previously suspended
*/
i2c_status_en i2c_resume(i2c_instance_en id)
{
    i2c_ctx_t *ctx = get_i2c_ctx(id);
    if (ctx == NULL) {
        return I2C_ERROR_PARAMETER;
    }

    if (!ctx->suspended) {
        return I2C_ERROR;
    }

    I2C_REG_Type *i2c = ctx->base_address;

    /* Re-enable the peripheral clock */
    clk_enable(ctx->clk_id);

    /* The I²C block must be disabled before restoring configuration registers */
    SET_REG_FIELD(IC_ENABLE(i2c), I2C_IC_ENABLE__ENABLE_POS,
        I2C_IC_ENABLE__ENABLE_WIDTH, DISABLE);

    /* Restore configuration registers */
    IC_CON(i2c)                        = ctx->saved_state.ic_con;
    IC_TAR(i2c)                        = ctx->saved_state.ic_tar;
    IC_SAR(i2c)                        = ctx->saved_state.ic_sar;
    IC_SS_SCL_HCNT(i2c)                = ctx->saved_state.ic_ss_scl_hcnt;
    IC_SS_SCL_LCNT(i2c)                = ctx->saved_state.ic_ss_scl_lcnt;
    IC_FS_SCL_HCNT(i2c)                = ctx->saved_state.ic_fs_scl_hcnt;
    IC_FS_SCL_LCNT(i2c)                = ctx->saved_state.ic_fs_scl_lcnt;
    IC_SDA_HOLD(i2c)                   = ctx->saved_state.ic_sda_hold;
    IC_SDA_SETUP(i2c)                  = ctx->saved_state.ic_sda_setup;
    IC_FS_SPKLEN(i2c)                  = ctx->saved_state.ic_fs_spklen;
    IC_SCL_STUCK_AT_LOW_TIMEOUT(i2c)   = ctx->saved_state.ic_scl_stuck_timeout;
    IC_SDA_STUCK_AT_LOW_TIMEOUT(i2c)   = ctx->saved_state.ic_sda_stuck_timeout;
    IC_ACK_GENERAL_CALL(i2c)           = ctx->saved_state.ic_ack_general_call;

    /* Restore interrupt mask */
    IC_INTR_MASK(i2c) = ctx->saved_state.ic_intr_mask;

    /* Restore the I²C enable state */
    if (ctx->saved_state.ic_enable & I2C_IC_ENABLE__ENABLE_MASK) {
        SET_REG_FIELD(IC_ENABLE(i2c), I2C_IC_ENABLE__ENABLE_POS,
            I2C_IC_ENABLE__ENABLE_WIDTH, ENABLE);
    }

    /* Re-enable the NVIC interrupt if interrupts were unmasked at suspend time */
    if (ctx->saved_state.ic_intr_mask != 0) {
        NVIC_ClearPendingIRQ(ctx->irqn);
        NVIC_EnableIRQ(ctx->irqn);
    }

    ctx->suspended = false;

    return I2C_OK;
}
