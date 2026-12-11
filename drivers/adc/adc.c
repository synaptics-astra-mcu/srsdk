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
 * \file    adc.c
 *
 * \brief   This file contains API and local functions of the SAR ADC driver.
 *
 */

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include "adc.h"
#include "clk.h"
/*******************************************************************************
 *                              Macro Definitions
 ******************************************************************************/

/** Maximum polling loop count to guard against lock-up. Tune per system clock. */
#define ADC_LOOP_GUARD_MAX_COUNT    100000U

/** Mask for all three interrupt-status bits in SAR_ADC_STATUS / SAR_ADC_INT_EN. */
#define ADC_STATUS_ALL_FLAGS        (ADC_SAR_ADC_STATUS__CONV_DONE_MASK     | \
                                     ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_MASK | \
                                     ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_MASK)

/*******************************************************************************
 *                             Type Definitions
 ******************************************************************************/

/**
 * \brief SAR ADC runtime context structure.
 *
 * Holds hardware address, interrupt line, clock ID, registered callback,
 * and driver-level state flags for one ADC instance.
 */
typedef struct
{
    ADC_REG_Type    *base;            /**< Pointer to ADC peripheral register base   */
    IRQn_Type        irqn;            /**< NVIC interrupt line for this ADC instance  */
    clk_ids_en       clk_id;          /**< Core clock ID for the ADC block            */
    adc_event_cb_t   event_cb;        /**< User-registered event callback             */
    void            *user_data;       /**< Opaque user data passed to the callback    */
    bool             initialized;     /**< true after adc_init() completes            */
    bool             enabled;         /**< true while ADC block is powered and active */
    bool             bist_configured; /**< true after adc_bist_configure() succeeds   */
    volatile bool    conv_done;       /**< Set by ISR on CONV_DONE; cleared on read   */
    volatile uint16_t result;          /**< DATA captured by ISR before W1C STATUS     */
    uint32_t         ana_reg;          /**< Last value written to SAR_ADC_CTRL1        */
    uint32_t         ctrl_cfg;         /**< Timing fields for CTRL (no power/ctrl bits) */
    adc_channel_en   channel;          /**< Channel selected by adc_select_channel()    */
} adc_ctx_t;

/*******************************************************************************
 *                             Variable Definitions
 ******************************************************************************/

/**
 * \brief Expand SOC_ADC_LIST to define one static context per instance.
 *
 * ADC_CTX(ID, BASE, IRQn, CLK) is used as the expansion template.
 * After expansion, #undef ADC_CTX prevents collisions if re-included.
 */
#define ADC_CTX(ID, BASE, IRQn, CLK)                \
    static adc_ctx_t ctx_##ID = {                   \
        .base            = (ADC_REG_Type *)(BASE),  \
        .irqn            = (IRQn),                  \
        .clk_id          = (CLK),                   \
        .event_cb        = NULL,                    \
        .user_data       = NULL,                    \
        .initialized     = false,                   \
        .enabled         = false,                   \
        .bist_configured = false,                   \
        .conv_done       = false,                   \
        .result          = 0U,                      \
        .ana_reg         = 0U,                      \
        .ctrl_cfg        = 0U,                      \
        .channel         = ADC_CH_0,                \
    };
SOC_ADC_LIST
#undef ADC_CTX

/** \brief Context map: one pointer per instance index for O(1) lookup. */
static adc_ctx_t * const adc_ctx_map[ADC_INSTANCE_COUNT] = {
    #define ADC_CTX(ID, BASE, IRQn, CLK) (&ctx_##ID),
    SOC_ADC_LIST
    #undef ADC_CTX
};

/*******************************************************************************
 *                             Local Functions
 ******************************************************************************/

/**
 * \brief Retrieve the ADC context structure for the given instance.
 *
 * Returns NULL for out-of-range instance IDs.
 *
 * \param id  ADC instance identifier.
 * \return    Pointer to the corresponding ::adc_ctx_t, or NULL if invalid.
 */
__STATIC_INLINE adc_ctx_t *get_adc_ctx(adc_instance_en id)
{
    if ((uint32_t)id >= (uint32_t)ADC_INSTANCE_COUNT) {
        return NULL;
    }
    return adc_ctx_map[id];
}

/*******************************************************************************
 *                             Function Definitions
 ******************************************************************************/

/**
* \brief SAR ADC interrupt service routine.
*
* Called from the SoC-level interrupt handler. Reads hardware status,
* masks fired interrupt enables, clears W1C status bits, updates driver
* completion state, and dispatches registered callback events.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_isr(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }

    ADC_REG_Type *base = ctx->base;

    /* Read the raw hardware status snapshot. */
    uint32_t status = SAR_ADC_STATUS(base);

    /*
     * Capture DATA before W1C-clearing STATUS.  On this hardware:
     *   (a) The ADC interrupt output is driven directly by STATUS (not
     *       gated by INT_EN), so STATUS must be cleared to drop the IRQ
     *       line and prevent the NVIC from immediately re-asserting the
     *       pending bit after the ISR returns.
     *   (b) W1C-clearing STATUS also resets the DATA register, so DATA
     *       must be read first.
     */
    if (status & ADC_SAR_ADC_STATUS__CONV_DONE_MASK) {
        ctx->result = (uint16_t)(SAR_ADC_DATA(base) & ADC_SAR_ADC_DATA__DATA_MASK);
    }

    /*
     * Mask the fired interrupt sources so that a rapid auto-retrigger
     * (e.g. CONT_CONV_INTV) does not fire a new ISR until the application
     * deliberately re-enables INT_EN.
     */
    uint32_t int_en = SAR_ADC_INT_EN(base);
    SAR_ADC_INT_EN(base) = int_en & ~(status & ADC_STATUS_ALL_FLAGS);

    /* W1C STATUS to drop the peripheral interrupt line. */
    SAR_ADC_STATUS(base) = status & ADC_STATUS_ALL_FLAGS;

    /*
     * Clear any NVIC-latched pending state.  Must be done AFTER both the
     * INT_EN mask and the STATUS W1C so the peripheral line is low before
     * we clear the pending bit (otherwise the NVIC re-latches immediately).
     */
    NVIC_ClearPendingIRQ(ctx->irqn);

    /* Notify the polling path that a conversion has completed. */
    if (status & ADC_SAR_ADC_STATUS__CONV_DONE_MASK) {
        ctx->conv_done = true;
    }

    /* Dispatch events to the application callback. */
    if (ctx->event_cb != NULL) {
        if (status & ADC_SAR_ADC_STATUS__CONV_DONE_MASK) {
            ctx->event_cb(id, ADC_EVENT_CONV_DONE, ctx->user_data);
        }
        if (status & ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_MASK) {
            ctx->event_cb(id, ADC_EVENT_ULIMIT_FAIL, ctx->user_data);
        }
        if (status & ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_MASK) {
            ctx->event_cb(id, ADC_EVENT_LLIMIT_FAIL, ctx->user_data);
        }
    }

    return ADC_OK;
}

/**
* \brief Initialize the SAR ADC peripheral for the given instance.
*
* Enables clocks, resets ADC registers to defaults, clears stale status,
* and initializes driver context for subsequent ADC operations.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
INIT_CODE adc_status_en adc_init(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (ctx->initialized) {
        return ADC_ERROR_BUSY;
    }

    /* Enable SoC-level clock gating for the ADC configuration path. */
    adc_soc_init(id);

    /* Enable the ADC core clock. */
    clk_enable(ctx->clk_id);

    /* Restore hardware to reset state: power-down asserted, interrupts masked. */
    SAR_ADC_CTRL(ctx->base)  = ADC_SAR_ADC_CTRL_RESET;
    SAR_ADC_CTRL1(ctx->base) = ADC_SAR_ADC_CTRL1_RESET;
    SAR_ADC_INT_EN(ctx->base) = 0U;
    /* Clear any stale status flags (W1C) left from a previous session. */
    SAR_ADC_STATUS(ctx->base) = ADC_STATUS_ALL_FLAGS;

    /* Clear driver-level state. */
    ctx->event_cb        = NULL;
    ctx->user_data       = NULL;
    ctx->enabled         = false;
    ctx->bist_configured = false;
    ctx->conv_done       = false;
    ctx->result          = 0U;
    ctx->ana_reg         = 0U;
    ctx->ctrl_cfg        = 0U;
    ctx->channel         = ADC_CH_0;
    ctx->initialized     = true;

    return ADC_OK;
}

/**
* \brief Deinitialize the SAR ADC peripheral for the given instance.
*
* Disables interrupts and clocking, returns the block to power-down/reset,
* and clears driver context state.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
INIT_CODE adc_status_en adc_deinit(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    /* Disable NVIC line, mask all ADC interrupts. */
    NVIC_DisableIRQ(ctx->irqn);
    SAR_ADC_INT_EN(ctx->base) = 0U;

    /* Put ADC core into power-down. */
    uint32_t ctrl = SAR_ADC_CTRL(ctx->base);
    ctrl &= ADC_SAR_ADC_CTRL__EN_CTRL_CLEAR;   /* clear EN_CTRL */
    ctrl &= ADC_SAR_ADC_CTRL__RESET_N_CLEAR;   /* assert RESET_N (active-low, clear = hold in reset) */
    ctrl |= ADC_SAR_ADC_CTRL__PD_MASK;         /* assert power-down */
    SAR_ADC_CTRL(ctx->base) = ctrl;

    /* Disable clocks and release SoC-level resources. */
    clk_disable(ctx->clk_id);
    adc_soc_deinit(id);

    /* Invalidate context. */
    ctx->initialized     = false;
    ctx->enabled         = false;
    ctx->bist_configured = false;
    ctx->conv_done       = false;
    ctx->result          = 0U;
    ctx->ana_reg         = 0U;
    ctx->ctrl_cfg        = 0U;
    ctx->channel         = ADC_CH_0;
    ctx->event_cb        = NULL;
    ctx->user_data       = NULL;

    return ADC_OK;
}

/**
* \brief Configure ADC conversion, timing, and threshold parameters.
*
* Stores control/timing fields, analog tuning, and threshold values used
* when enabling and operating the ADC.
*
* \param id
* ADC instance identifier.
* \param cfg
* Pointer to ADC configuration structure.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_config(adc_instance_en id, const adc_config_t *cfg)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL || cfg == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }
    if (ctx->enabled) {
        return ADC_ERROR_BUSY;
    }

    ADC_REG_Type *base = ctx->base;

    /*
     * Build ctrl_cfg: timing fields only (CONV_MODE, CONV_TYPE, BGCLK_DIV,
     * CONT_CONV_INTV, CON_DATA_LT).  Power/control bits (PD, RESET_N,
     * EN_CTRL, SEL_EN, SEL, START_CONV) are intentionally left at 0.
     * adc_enable() writes these fields to hardware AFTER releasing PD and
     * RESET_N, exactly matching the diag saradc_enable() sequence.
     */
    uint32_t ctrl_cfg = 0U;

    ctrl_cfg |= ADC_SAR_ADC_CTRL__CONV_MODE_SET((uint32_t)cfg->conv_mode);
    ctrl_cfg |= ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_SET((uint32_t)cfg->conv_type);
    ctrl_cfg |= ADC_SAR_ADC_CTRL__BGCLK_DIV_SET((uint32_t)cfg->bgclk_div);
    ctrl_cfg |= ADC_SAR_ADC_CTRL__CONT_CONV_INTV_SET((uint32_t)cfg->cont_conv_intv);
    ctrl_cfg |= ADC_SAR_ADC_CTRL__CON_DATA_LT_SET((uint32_t)cfg->con_data_lt);

    ctx->ctrl_cfg = ctrl_cfg;

    /* Analog tuning register – saved here; written to hardware in adc_enable()
     * after EN_CTRL is asserted (matching diag step 6). */
    ctx->ana_reg = cfg->ana_reg;

    /* Threshold registers are safe to write any time. */
    SAR_ADC_DATA_ULIMIT(base) = ADC_SAR_ADC_DATA_ULIMIT__VALUE_SET(
                                    (uint32_t)(cfg->ulimit_value) & 0xFFFU);
    SAR_ADC_DATA_LLIMIT(base) = ADC_SAR_ADC_DATA_LLIMIT__VALUE_SET(
                                    (uint32_t)(cfg->llimit_value) & 0xFFFU);

    return ADC_OK;
}

/**
* \brief Select the ADC input channel used for conversion.
*
* Saves the requested channel selection in driver context. The selected
* channel is applied when the ADC is enabled.
*
* \param id
* ADC instance identifier.
* \param channel
* ADC input channel.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_select_channel(adc_instance_en id, adc_channel_en channel)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if ((uint32_t)channel > (uint32_t)ADC_CH_7) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    /* Save channel; applied to CTRL in adc_enable(). */
    ctx->channel = channel;

    return ADC_OK;
}

/**
* \brief Enable or disable ADC interrupt sources.
*
* Updates interrupt-enable bits for selected sources and manages the
* instance NVIC line based on whether any ADC source remains enabled.
*
* \param id
* ADC instance identifier.
* \param int_flags
* Interrupt source mask.
* \param enable
* true to enable selected sources, false to disable.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_enable_interrupt(adc_instance_en id, uint32_t int_flags, bool enable)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    /* Reject any bits outside the supported set. */
    if (int_flags & ~(uint32_t)ADC_INT_ALL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    uint32_t int_en = SAR_ADC_INT_EN(ctx->base);

    if (enable) {
        int_en |= int_flags;
    } else {
        int_en &= ~int_flags;
    }

    SAR_ADC_INT_EN(ctx->base) = int_en;

    /* Manage the NVIC line: enable when any source is active, disable when none. */
    if (int_en & (uint32_t)ADC_INT_ALL) {
        NVIC_EnableIRQ(ctx->irqn);
    } else {
        NVIC_DisableIRQ(ctx->irqn);
    }

    return ADC_OK;
}

/**
* \brief Read the current ADC interrupt status flags.
*
* Returns a masked snapshot of hardware status bits corresponding to
* supported ADC driver interrupt flags.
*
* \param id
* ADC instance identifier.
* \param status
* Pointer to variable receiving status flags.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_get_interrupt_status(adc_instance_en id, uint32_t *status)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL || status == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    /*
     * SAR_ADC_STATUS bit layout matches the ADC_INT_* driver flags:
     *   bit 0 = CONV_DONE       → ADC_INT_CONV_DONE
     *   bit 1 = DATA_ULIMIT_FAIL → ADC_INT_ULIMIT_FAIL
     *   bit 2 = DATA_LLIMIT_FAIL → ADC_INT_LLIMIT_FAIL
     */
    *status = SAR_ADC_STATUS(ctx->base) & (uint32_t)ADC_INT_ALL;

    return ADC_OK;
}

/**
* \brief Enable the SAR ADC block.
*
* Performs required hardware bring-up sequencing, applies saved timing and
* channel configuration, programs analog tuning, and clears transient status.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_enable(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    /*
     * Replicate the diag saradc_enable() register sequence exactly:
     *
     *  Step 1  RESET_N=1 (PD still 1) — release internal reset
     *  Step 2  delay 1 µs
     *  Step 3  PD=0 — release power-down
     *  Step 4  Write timing fields to CTRL with PD=0, RESET_N=1
     *          (CONV_MODE, BGCLK_DIV, CONT_CONV_INTV, CON_DATA_LT, CONV_TYPE)
     *  Step 5  SEL_EN=1 | EN_CTRL=1 in the same write (enables analog core)
     *  Step 6  CTRL1 = ana_reg (bandgap / bias)
     *  Step 7  delay 20 µs — let bandgap settle
     *  Step 8  W1C STATUS + NVIC_ClearPendingIRQ (discard power-up transient)
     *
     * The critical ordering: timing fields MUST be written (step 4) AFTER
     * PD=0 (step 3) and BEFORE EN_CTRL (step 5).  Writing them earlier
     * (e.g. in adc_config while PD=1, RESET_N=0) causes DATA=0 on this
     * hardware even though CONV_DONE fires.
     */

    /* Step 1: RESET_N=1, PD still 1. */
    uint32_t ctrl = ADC_SAR_ADC_CTRL__RESET_N_MASK | ADC_SAR_ADC_CTRL__PD_MASK;
    SAR_ADC_CTRL(ctx->base) = ctrl;

    /* Step 2: 1 µs reset propagation. */
    delay_us(1U);

    /* Step 3: Release PD. */
    ctrl &= ADC_SAR_ADC_CTRL__PD_CLEAR;
    SAR_ADC_CTRL(ctx->base) = ctrl;

    /* Step 4: Write timing fields (with PD=0, RESET_N=1, no EN_CTRL yet). */
    ctrl = ADC_SAR_ADC_CTRL__RESET_N_MASK | ctx->ctrl_cfg;
    SAR_ADC_CTRL(ctx->base) = ctrl;

    /* Step 5: SEL + SEL_EN + EN_CTRL — all in one write. */
    ctrl |= ADC_SAR_ADC_CTRL__SEL_SET((uint32_t)ctx->channel)
         |  ADC_SAR_ADC_CTRL__SEL_EN_MASK
         |  ADC_SAR_ADC_CTRL__EN_CTRL_MASK;
    SAR_ADC_CTRL(ctx->base) = ctrl;

    /* Step 6: Analog tuning register. */
    SAR_ADC_CTRL1(ctx->base) = ctx->ana_reg;

    /* Step 7: Bandgap settling (20 µs matches diag). */
    delay_us(20U);

    /* Step 8: Discard any CONV_DONE from power-up transient. */
    SAR_ADC_STATUS(ctx->base) = ADC_STATUS_ALL_FLAGS;
    NVIC_ClearPendingIRQ(ctx->irqn);

    ctx->enabled   = true;
    ctx->conv_done = false;
    ctx->result    = 0U;

    return ADC_OK;
}

/**
* \brief Disable the SAR ADC block.
*
* Clears ADC enable control and places the ADC core in power-down state.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_disable(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    uint32_t ctrl = SAR_ADC_CTRL(ctx->base);

    /* Clear EN_CTRL and assert power-down. */
    ctrl &= ADC_SAR_ADC_CTRL__EN_CTRL_CLEAR;
    ctrl |= ADC_SAR_ADC_CTRL__PD_MASK;

    SAR_ADC_CTRL(ctx->base) = ctrl;

    ctx->enabled = false;

    return ADC_OK;
}

/**
* \brief Trigger an ADC conversion.
*
* Clears driver conversion-complete state and pulses START_CONV in hardware
* to begin a conversion sequence.
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_start_conversion(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized || !ctx->enabled) {
        return ADC_ERROR_NOT_READY;
    }
    if (SAR_ADC_STATUS(ctx->base) & ADC_SAR_ADC_STATUS__CONV_DONE_MASK) {
        /*
         * In single-shot mode CONV_DONE remains set after the previous
         * conversion has been read. Allow a new trigger if the caller has
         * already consumed the last result (conv_done cleared by adc_read).
         * In continuous/window modes the flag may still be set; allow retrigger.
         */
    }

    /* Clear the software conv_done flag before arming a new conversion. */
    ctx->conv_done = false;

    /* Write a pulse to START_CONV (hardware auto-clears this bit). */
    SAR_ADC_CTRL(ctx->base) |= ADC_SAR_ADC_CTRL__START_CONV_MASK;

    return ADC_OK;
}

/**
* \brief Read the most recent ADC conversion result.
*
* In callback mode, returns the value captured by ISR after conversion
* completion. In polling mode, waits for CONV_DONE with timeout guard,
* then reads data and clears status.
*
* \param id
* ADC instance identifier.
* \param result
* Pointer to variable receiving 12-bit conversion result.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_read(adc_instance_en id, uint16_t *result)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL || result == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized || !ctx->enabled) {
        return ADC_ERROR_NOT_READY;
    }

    /*
     * If a callback is registered the caller is using interrupt-driven mode.
     * Check the software flag set by the ISR instead of polling the register.
     * If no callback is registered, use polling with a loop guard.
     */
    if (ctx->event_cb != NULL) {
        if (!ctx->conv_done) {
            return ADC_ERROR_NOT_READY;
        }
        /*
         * The ISR already read DATA and W1C'd STATUS before calling the
         * callback; return the saved value directly.
         */
        *result = ctx->result;
        ctx->conv_done = false;
        return ADC_OK;
    } else {
        uint32_t guard = ADC_LOOP_GUARD_MAX_COUNT;
        while (!(SAR_ADC_STATUS(ctx->base) & ADC_SAR_ADC_STATUS__CONV_DONE_MASK)) {
            if (--guard == 0U) {
                return ADC_ERROR_TIMEOUT;
            }
        }
    }

    /* Polling path: read DATA then W1C STATUS. */
    *result = (uint16_t)(SAR_ADC_DATA(ctx->base) & ADC_SAR_ADC_DATA__DATA_MASK);

    /* W1C: clear CONV_DONE so the status register is clean for the next conversion. */
    SAR_ADC_STATUS(ctx->base) = ADC_SAR_ADC_STATUS__CONV_DONE_MASK;

    /* Clear the software done flag so the next call returns NOT_READY until
     * a new conversion completes. */
    ctx->conv_done = false;

    return ADC_OK;
}

/**
* \brief Register or unregister ADC event callback.
*
* Stores callback pointer and user context for interrupt-driven event
* notification.
*
* \param id
* ADC instance identifier.
* \param cb
* Callback function pointer, or NULL to unregister.
* \param user_data
* User context passed back to callback.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_register_callback(adc_instance_en id, adc_event_cb_t cb, void *user_data)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    ctx->event_cb  = cb;
    ctx->user_data = user_data;

    return ADC_OK;
}

/**
* \brief Configure ADC Built-In Self-Test (BIST) reference bounds.
*
* Programs BIST mode control and min/max reference values used by the ADC
* self-test sequence.
*
* \param id
* ADC instance identifier.
* \param cfg
* Pointer to BIST configuration structure.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_bist_configure(adc_instance_en id, const adc_bist_config_t *cfg)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL || cfg == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }
    /* BIST parameters can be configured regardless of enable state. */
    if (cfg->ref_min >= cfg->ref_max) {
        return ADC_ERROR_PARAMETER;
    }

    uint32_t bist_ctrl = 0U;

    /* Set BIST_MODE and load the reference bounds. */
    bist_ctrl |= ADC_SAR_ADC_BIST_CTRL__BIST_MODE_MASK;
    bist_ctrl |= ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_SET((uint32_t)cfg->ref_min);
    bist_ctrl |= ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_SET((uint32_t)cfg->ref_max);

    SAR_ADC_BIST_CTRL(ctx->base) = bist_ctrl;

    ctx->bist_configured = true;

    return ADC_OK;
}

/**
* \brief Start ADC Built-In Self-Test (BIST).
*
* Triggers the configured BIST sequence; completion and result are read via
* adc_bist_get_status().
*
* \param id
* ADC instance identifier.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_bist_start(adc_instance_en id)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }
    if (!ctx->bist_configured) {
        return ADC_ERROR_NOT_READY;
    }
    /* BIST requires the ADC analog core to be powered on. */
    if (!ctx->enabled) {
        return ADC_ERROR_NOT_READY;
    }
    if (SAR_ADC_BIST_CTRL(ctx->base) & ADC_SAR_ADC_BIST_CTRL__BIST_START_MASK) {
        return ADC_ERROR_BUSY;
    }

    /* Assert BIST_START; hardware auto-clears this bit when the sequence begins. */
    SAR_ADC_BIST_CTRL(ctx->base) |= ADC_SAR_ADC_BIST_CTRL__BIST_START_MASK;

    return ADC_OK;
}

/**
* \brief Get ADC Built-In Self-Test (BIST) status.
*
* Reads BIST status bits and returns completion and failure flags.
*
* \param id
* ADC instance identifier.
* \param done
* Pointer to completion flag.
* \param fail
* Pointer to failure flag.
*
* \return \ref adc_status_en
* Status code indicating success or the reason for failure.
*/
adc_status_en adc_bist_get_status(adc_instance_en id, bool *done, bool *fail)
{
    adc_ctx_t *ctx = get_adc_ctx(id);
    if (ctx == NULL || done == NULL || fail == NULL) {
        return ADC_ERROR_PARAMETER;
    }
    if (!ctx->initialized) {
        return ADC_ERROR_NOT_READY;
    }

    uint32_t bist_sts = SAR_ADC_BIST_STS(ctx->base);

    *done = (bool)((bist_sts & ADC_SAR_ADC_BIST_STS__BIST_DONE_MASK) != 0U);
    *fail = (bool)((bist_sts & ADC_SAR_ADC_BIST_STS__BIST_FAIL_MASK) != 0U);

    return ADC_OK;
}
