/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
* \file    fc.c
*
* \brief   This file contains API and local functions of the generic
*          Flight Control driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "fc.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/
/** \brief Debug assert helper (no-op if configASSERT is unavailable). */
#ifndef FC_ASSERT
#if defined(configASSERT)
#define FC_ASSERT(cond) configASSERT(cond)
#else
#define FC_ASSERT(cond) ((void)0)
#endif
#endif

/** \brief Number of fault inputs represented by one hardware fault group. */
#define FC_FAULTS_PER_GROUP          32u
/** \brief Total number of hardware fault inputs supported by FC. */
#define FC_FAULT_NUM                 (FC_CONFIG_FAULT_GRP_NUM * FC_FAULTS_PER_GROUP)
/** \brief Maximum value accepted by 12-bit FC timing fields. */
#define FC_FIELD_12BIT_MAX           0x0FFFu
/** \brief Maximum fault/software log ID encoded by the hardware log entry. */
#define FC_LOG_ID_MAX                ((uint32_t)((1ULL << FC_LOG__ID_WIDTH) - 1ULL))
/** \brief First software log ID reserved above hardware fault IDs. */
#define FC_SW_LOG_MIN_ID             (FC_FAULT_NUM + 1u)
/** \brief PRIMASK bit value indicating interrupts were already disabled. */
#define FC_PRIMASK_IRQ_DISABLED      1u
/** \brief Valid mask bits for all FC interrupt outputs. */
#define FC_INTERRUPT_VALID_MASK      ((uint32_t)((1ULL << FC_CONFIG_INTERRUPT_NUM) - 1ULL))
/** \brief Build a 32-bit mask with one bit set at position \p bit. */
#define FC_BIT_MASK(bit)             ((uint32_t)(1u << (bit)))

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
typedef struct {
    FC_REG_Type    *base;           /**< FC register base */
    const uint32_t *irq_list;       /**< NVIC interrupt list */
    fc_event_cb_t   event_cb;       /**< User event callback */
    void           *user_data;      /**< User callback context */
    bool            initialized;    /**< Driver instance initialization state */
} fc_ctx_t;

/*******************************************************************************
*                             Variable Definitions
*******************************************************************************/
#define FC_CTX(ID, BASE, IRQ_LIST)                    \
    static fc_ctx_t ctx_##ID = {                      \
        .base      = (FC_REG_Type *)(BASE),           \
        .irq_list  = IRQ_LIST,                        \
        .event_cb  = NULL,                            \
        .user_data = NULL,                            \
        .initialized = false                          \
    };
SOC_FC_LIST
#undef FC_CTX

static fc_ctx_t * const fc_ctx_map[FC_INSTANCE_COUNT] = {
    #define FC_CTX(ID, BASE, IRQ_LIST) (&ctx_##ID),
    SOC_FC_LIST
    #undef FC_CTX
};

/*******************************************************************************
*                             Function Definitions
*******************************************************************************/
/**
 * \brief   Helper to get the context struct based on instance id.
 *
 * \param   id FC instance ID.
 *
 * \return  Context from context map.
 */
__STATIC_INLINE const fc_ctx_t *get_fc_ctx(fc_instance_en id)
{
    if ((uint32_t)id >= (uint32_t)FC_INSTANCE_COUNT) {
        FC_ASSERT(false);
        return NULL;
    }

    return fc_ctx_map[id];
}

/**
 * \brief Mutable context accessor for APIs that update runtime state.
 *
 * \param id FC instance ID.
 *
 * \return Mutable context from context map.
 */
__STATIC_INLINE fc_ctx_t *get_fc_ctx_mut(fc_instance_en id)
{
    return (fc_ctx_t *)get_fc_ctx(id);
}

/**
 * \brief Reset FC software runtime state.
 *
 * \param ctx         FC driver context.
 * \param initialized Initialization state to store after reset.
 */
static void fc_reset_runtime_state(fc_ctx_t *ctx, bool initialized)
{
    ctx->event_cb = NULL;
    ctx->user_data = NULL;
    ctx->initialized = initialized;
}

/**
 * \brief Validate FC instance and initialized state for read-only operations.
 *
 * \param id  FC instance ID.
 * \param ctx Output pointer updated with validated context.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_validate_initialized_ctx_const(fc_instance_en id,
                                                      const fc_ctx_t **ctx)
{
    const fc_ctx_t *local_ctx;

    if (!ctx) {
        return FC_ERROR_PARAMETER;
    }

    local_ctx = get_fc_ctx(id);
    if (!local_ctx) {
        return FC_ERROR_PARAMETER;
    }

    if (!local_ctx->initialized) {
        return FC_ERROR_NOT_INITIALIZED;
    }

    *ctx = local_ctx;
    return FC_OK;
}

/**
 * \brief Validate FC instance and initialized state for mutable operations.
 *
 * \param id  FC instance ID.
 * \param ctx Output pointer updated with validated mutable context.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_validate_initialized_ctx(fc_instance_en id, fc_ctx_t **ctx)
{
    const fc_ctx_t *local_ctx;
    fc_status_en status;

    if (!ctx) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx_const(id, &local_ctx);
    if (status != FC_OK) {
        return status;
    }

    *ctx = (fc_ctx_t *)local_ctx;
    return FC_OK;
}

/**
 * \brief Enter a short FC register update critical section.
 *
 * \return Previous PRIMASK value to be restored by \ref fc_exit_critical.
 */
static uint32_t fc_enter_critical(void)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    __DSB();
    __ISB();
    return primask;
}

/**
 * \brief Leave an FC register update critical section.
 *
 * \param primask PRIMASK value returned by \ref fc_enter_critical.
 */
static void fc_exit_critical(uint32_t primask)
{
    __DSB();
    /* Restore interrupt-enable state only when this critical section disabled it. */
    if ((primask & FC_PRIMASK_IRQ_DISABLED) == 0u) {
        __enable_irq();
        __ISB();
    }
}

/**
 * \brief Enable one FC interrupt output at NVIC level.
 *
 * \param ctx     FC driver context.
 * \param intr_id FC interrupt output index.
 */
static void fc_enable_irq(const fc_ctx_t *ctx, uint32_t intr_id)
{
    if (intr_id < FC_CONFIG_INTERRUPT_NUM) {
        NVIC_ClearPendingIRQ((IRQn_Type)ctx->irq_list[intr_id]);
        NVIC_EnableIRQ((IRQn_Type)ctx->irq_list[intr_id]);
    }
}

/**
 * \brief Disable one FC interrupt output at NVIC level.
 *
 * \param ctx     FC driver context.
 * \param intr_id FC interrupt output index.
 */
static void fc_disable_irq(const fc_ctx_t *ctx, uint32_t intr_id)
{
    if (intr_id < FC_CONFIG_INTERRUPT_NUM) {
        NVIC_DisableIRQ((IRQn_Type)ctx->irq_list[intr_id]);
        NVIC_ClearPendingIRQ((IRQn_Type)ctx->irq_list[intr_id]);
    }
}

/**
 * \brief Disable all FC interrupt outputs.
 *
 * Disable FC interrupt generation in hardware, clear pending FC status,
 * then disable and clear all NVIC interrupt outputs.
 *
 * \param ctx FC driver context.
 */
static void fc_disable_all_irq(const fc_ctx_t *ctx)
{
    uint32_t primask = fc_enter_critical();
    uint32_t pending;

    /* Mask all FC outputs in hardware before touching NVIC routing. */
    FC_INTR_MASK(ctx->base) = FC_INTERRUPT_VALID_MASK;
    pending = FC_INTR_STATUS(ctx->base) & FC_INTERRUPT_VALID_MASK;
    if (pending != 0u) {
        FC_INTR_CLEAR(ctx->base) = pending;
        __DSB();
    }
    fc_exit_critical(primask);

    for (uint32_t i = 0; i < FC_CONFIG_INTERRUPT_NUM; i++) {
        fc_disable_irq(ctx, i);
    }
}

/**
 * \brief Get the valid fault-bit mask for one association entry.
 *
 * \param entry_index Association entry index.
 *
 * \return Bitmask of supported fault bits for the selected entry.
 */
static uint32_t fc_get_assoc_entry_valid_mask(uint32_t entry_index)
{
    uint32_t start_fault = entry_index * FC_FAULTS_PER_GROUP;
    uint32_t remaining;

    if (start_fault >= FC_FAULT_NUM) {
        return 0u;
    }

    remaining = FC_FAULT_NUM - start_fault;
    if (remaining >= FC_FAULTS_PER_GROUP) {
        return UINT32_MAX;
    }

    return (uint32_t)((1ULL << remaining) - 1ULL);
}

/**
 * \brief Convert a fault ID into group and bit values.
 *
 * \param fault_id Fault ID to convert.
 * \param group    Pointer updated with fault group index.
 * \param bit      Pointer updated with bit index inside the fault group.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_get_fault_group_bit(uint8_t fault_id, uint8_t *group,
                                           uint8_t *bit)
{
    if (!group || !bit || (fault_id >= FC_FAULT_NUM)) {
        return FC_ERROR_PARAMETER;
    }

    *group = (uint8_t)(fault_id / FC_FAULTS_PER_GROUP);
    *bit   = (uint8_t)(fault_id % FC_FAULTS_PER_GROUP);

    return FC_OK;
}

/**
 * \brief Resolve an association table pointer and bounds.
 *
 * \param ctx   FC driver context.
 * \param type  Association table type.
 * \param id    Association table index.
 * \param table Pointer updated with resolved association table address.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_get_assoc_table(const fc_ctx_t *ctx, fc_assoc_type_en type,
                                       uint8_t id, FC_ASSO_REG_Type **table)
{
    if (!ctx || !table) {
        return FC_ERROR_PARAMETER;
    }

    switch (type) {
        case FC_ASSOC_INTERRUPT:
            if (id >= FC_CONFIG_INTERRUPT_NUM) {
                return FC_ERROR_PARAMETER;
            }
            *table = &ctx->base->INTERRUPT[id];
            break;

        case FC_ASSOC_TRIGGER:
            if (id >= FC_CONFIG_TRIGGER_NUM) {
                return FC_ERROR_PARAMETER;
            }
            *table = &ctx->base->TRIGGER[id];
            break;

        case FC_ASSOC_RESET:
            if (id >= FC_CONFIG_RESET_NUM) {
                return FC_ERROR_PARAMETER;
            }
            *table = &ctx->base->RESET[id];
            break;

        default:
            return FC_ERROR_PARAMETER;
    }

    return FC_OK;
}

/**
 * \brief Read the raw hardware fault log write counter.
 *
 * \param ctx   FC driver context.
 * \param count Pointer updated with raw write counter value.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_get_log_write_count_raw(const fc_ctx_t *ctx, uint16_t *count)
{
    uint32_t value;

    if (!ctx || !count) {
        return FC_ERROR_PARAMETER;
    }

    value = FC_FLWCNT(ctx->base);
    *count = (uint16_t)GET_REG_FIELD(value, FC_FLWCNT__COUNTER_POS,
                                     FC_FLWCNT__COUNTER_WIDTH);

    return FC_OK;
}

/**
 * \brief Read one raw fault log array entry.
 *
 * \param ctx   FC driver context.
 * \param index Hardware log array index.
 * \param entry Pointer updated with log entry.
 *
 * \return Status code indicating success or the reason for failure.
 */
static fc_status_en fc_read_log_raw(const fc_ctx_t *ctx, uint16_t index,
                                    fc_log_entry_t *entry)
{
    uint32_t value;

    if (!ctx || !entry || (index >= FC_CONFIG_LOG_DEPTH)) {
        return FC_ERROR_PARAMETER;
    }

    value = FC_FCLOG(ctx->base, index);
    entry->id = (uint16_t)GET_REG_FIELD(value, FC_LOG__ID_POS,
                                        FC_LOG__ID_WIDTH);

    return FC_OK;
}

/**
 * \brief   Initialize the FC interface.
 *
 * \param   id FC instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE fc_status_en fc_init(fc_instance_en id)
{
    fc_ctx_t *ctx = get_fc_ctx_mut(id);
    uint32_t primask;

    if (!ctx) {
        return FC_ERROR_PARAMETER;
    }

    if (ctx->initialized) {
        return FC_ERROR_BUSY;
    }

    if (fc_soc_init(id) != 0) {
        return FC_ERROR;
    }

    primask = fc_enter_critical();
    fc_reset_runtime_state(ctx, true);
    fc_exit_critical(primask);
    __DSB();

    return FC_OK;
}

/**
 * \brief   Deinitialize the FC interface.
 *
 * \param   id FC instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE fc_status_en fc_deinit(fc_instance_en id)
{
    fc_ctx_t *ctx = get_fc_ctx_mut(id);
    uint32_t primask;

    if (!ctx) {
        return FC_ERROR_PARAMETER;
    }

    if (!ctx->initialized) {
        return FC_OK;
    }

    fc_disable_all_irq(ctx);

    primask = fc_enter_critical();
    fc_reset_runtime_state(ctx, false);
    fc_exit_critical(primask);
    fc_soc_deinit(id);
    __DSB();

    return FC_OK;
}

/**
 * \brief Configure one fault input.
 *
 * \param id  FC instance ID.
 * \param cfg Fault input configuration.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_config_fault(fc_instance_en id, const fc_fault_config_t *cfg)
{
    fc_ctx_t *ctx;
    uint8_t group;
    uint8_t bit;
    fc_status_en status;
    uint32_t primask;

    if (!cfg) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    status = fc_get_fault_group_bit(cfg->fault_id, &group, &bit);
    if (status != FC_OK) {
        return status;
    }

    if ((cfg->type != FC_FAULT_LEVEL) && (cfg->type != FC_FAULT_PULSE)) {
        return FC_ERROR_PARAMETER;
    }

    primask = fc_enter_critical();
    SET_REG_FIELD(FC_FAULT_INPUT(ctx->base, group), bit, 1u,
                  cfg->type == FC_FAULT_PULSE);
    SET_REG_FIELD(FC_FAULT_FLMASK(ctx->base, group), bit, 1u, cfg->mask);
    fc_exit_critical(primask);
    __DSB();

    return FC_OK;
}

/**
 * \brief Configure one interrupt output.
 *
 * \param id  FC instance ID.
 * \param cfg Interrupt output configuration.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_config_interrupt(fc_instance_en id, const fc_intr_config_t *cfg)
{
    fc_ctx_t *ctx;
    fc_status_en status;
    uint32_t primask;

    if (!cfg || (cfg->intr_id >= FC_CONFIG_INTERRUPT_NUM)) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    if ((cfg->type != FC_INTR_LEVEL) && (cfg->type != FC_INTR_EDGE)) {
        return FC_ERROR_PARAMETER;
    }

    primask = fc_enter_critical();
    SET_REG_FIELD(FC_INTR_TOCTRL(ctx->base), cfg->intr_id, 1u,
                  cfg->timeout_clear_enable);
    SET_REG_FIELD(FC_INTR_MASK(ctx->base), cfg->intr_id, 1u, cfg->mask);
    SET_REG_FIELD(FC_INTR_EDGE(ctx->base), cfg->intr_id, 1u,
                  cfg->type == FC_INTR_EDGE);

    if (!cfg->mask) {
        FC_INTR_CLEAR(ctx->base) = FC_BIT_MASK(cfg->intr_id);
    }
    fc_exit_critical(primask);

    if (cfg->mask) {
        fc_disable_irq(ctx, cfg->intr_id);
    } else {
        fc_enable_irq(ctx, cfg->intr_id);
    }

    return FC_OK;
}

/**
 * \brief Clear interrupt status bits.
 *
 * \param id   FC instance ID.
 * \param mask Interrupt status bits to clear.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_clear_interrupt(fc_instance_en id, uint32_t mask)
{
    fc_ctx_t *ctx;
    fc_status_en status;

    if ((mask & ~FC_INTERRUPT_VALID_MASK) != 0u) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    if (mask == 0u) {
        return FC_OK;
    }

    FC_INTR_CLEAR(ctx->base) = mask;
    __DSB();

    return FC_OK;
}

/**
 * \brief Get interrupt status bits.
 *
 * \param id     FC instance ID.
 * \param status Pointer updated with interrupt status bits.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_get_interrupt_status(fc_instance_en id, uint32_t *status)
{
    const fc_ctx_t *ctx;
    fc_status_en ret;

    if (!status) {
        return FC_ERROR_PARAMETER;
    }

    ret = fc_validate_initialized_ctx_const(id, &ctx);
    if (ret != FC_OK) {
        return ret;
    }

    *status = FC_INTR_STATUS(ctx->base);

    return FC_OK;
}

/**
 * \brief Configure one timing control.
 *
 * \param id  FC instance ID.
 * \param cfg Timing control configuration.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_config_timing(fc_instance_en id, const fc_timing_config_t *cfg)
{
    fc_ctx_t *ctx;
    fc_status_en status;
    uint32_t primask;

    if (!cfg || (cfg->value > FC_FIELD_12BIT_MAX)) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    primask = fc_enter_critical();
    switch (cfg->type) {
        case FC_TIMING_INTERRUPT_TIMEOUT:
            SET_REG_FIELD(FC_INTRCTRL(ctx->base), FC_INTRCTRL__TIMEOUT_POS,
                          FC_INTRCTRL__TIMEOUT_WIDTH, cfg->value);
            break;

        case FC_TIMING_TRIGGER_WIDTH:
            SET_REG_FIELD(FC_TRIGCTRL(ctx->base), FC_TRIGCTRL__TPLS_WIDTH_POS,
                          FC_TRIGCTRL__TPLS_WIDTH_WIDTH, cfg->value);
            break;

        case FC_TIMING_RESET_WIDTH:
            SET_REG_FIELD(FC_RSTNCTRL(ctx->base), FC_RSTNCTRL__RPLS_WIDTH_POS,
                          FC_RSTNCTRL__RPLS_WIDTH_WIDTH, cfg->value);
            break;

        default:
            fc_exit_critical(primask);
            return FC_ERROR_PARAMETER;
    }
    fc_exit_critical(primask);
    __DSB();

    return FC_OK;
}

/**
 * \brief Set interrupt timeout value.
 *
 * \param id      FC instance ID.
 * \param timeout Interrupt timeout value, 12-bit.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_set_interrupt_timeout(fc_instance_en id, uint16_t timeout)
{
    fc_timing_config_t cfg = {
        .type = FC_TIMING_INTERRUPT_TIMEOUT,
        .value = timeout
    };

    return fc_config_timing(id, &cfg);
}

/**
 * \brief Set trigger pulse width.
 *
 * \param id    FC instance ID.
 * \param width Trigger pulse width, 12-bit.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_set_trigger_pulse_width(fc_instance_en id, uint16_t width)
{
    fc_timing_config_t cfg = {
        .type = FC_TIMING_TRIGGER_WIDTH,
        .value = width
    };

    return fc_config_timing(id, &cfg);
}

/**
 * \brief Set reset pulse width.
 *
 * \param id    FC instance ID.
 * \param width Reset pulse width, 12-bit.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_set_reset_pulse_width(fc_instance_en id, uint16_t width)
{
    fc_timing_config_t cfg = {
        .type = FC_TIMING_RESET_WIDTH,
        .value = width
    };

    return fc_config_timing(id, &cfg);
}

/**
 * \brief Program a fault association table entry.
 *
 * \param id       FC instance ID.
 * \param type     Association table type.
 * \param assoc_id Association table index.
 * \param assoc    Fault association bitmap.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_set_fault_association(fc_instance_en id, fc_assoc_type_en type,
                                      uint8_t assoc_id, const fc_fault_assoc_t *assoc)
{
    fc_ctx_t *ctx;
    FC_ASSO_REG_Type *table;
    fc_status_en status;
    uint32_t primask;

    if (!assoc) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    status = fc_get_assoc_table(ctx, type, assoc_id, &table);
    if (status != FC_OK) {
        return status;
    }

    primask = fc_enter_critical();
    for (uint32_t i = 0u; i < FC_CONFIG_ASSO_ENTRY_NUM; i++) {
        uint32_t valid_mask = fc_get_assoc_entry_valid_mask(i);

        table->ENTRY[i] = assoc->entry[i] & valid_mask;
    }
    fc_exit_critical(primask);
    __DSB();

    return FC_OK;
}

/**
 * \brief Read a fault association table entry.
 *
 * \param id       FC instance ID.
 * \param type     Association table type.
 * \param assoc_id Association table index.
 * \param assoc    Pointer updated with fault association bitmap.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_get_fault_association(fc_instance_en id, fc_assoc_type_en type,
                                      uint8_t assoc_id, fc_fault_assoc_t *assoc)
{
    const fc_ctx_t *ctx;
    FC_ASSO_REG_Type *table;
    fc_status_en status;

    if (!assoc) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx_const(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    status = fc_get_assoc_table(ctx, type, assoc_id, &table);
    if (status != FC_OK) {
        return status;
    }

    for (uint32_t i = 0u; i < FC_CONFIG_ASSO_ENTRY_NUM; i++) {
        assoc->entry[i] = table->ENTRY[i];
    }

    return FC_OK;
}

/**
 * \brief Erase the fault log array and write pointer.
 *
 * \param id FC instance ID.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_erase_log(fc_instance_en id)
{
    fc_ctx_t *ctx;
    fc_status_en status;
    uint32_t primask;

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    primask = fc_enter_critical();
    SET_REG_FIELD(FC_FLCTRL(ctx->base), FC_FLCTRL__ERASE_POS,
                  FC_FLCTRL__ERASE_WIDTH, 1u);
    fc_exit_critical(primask);

    return FC_OK;
}

/**
 * \brief Write one software log value.
 *
 * \param id    FC instance ID.
 * \param value Software log value in the hardware accepted range.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_write_sw_log(fc_instance_en id, uint32_t value)
{
    fc_ctx_t *ctx;
    fc_status_en status;

    if ((value < FC_SW_LOG_MIN_ID) || (value > FC_LOG_ID_MAX)) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    FC_SWLOG(ctx->base) = value;
    __DSB();

    return FC_OK;
}

/**
 * \brief Get current retained fault log count.
 *
 * \param id    FC instance ID.
 * \param count Pointer updated with current retained log count.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_get_log_count(fc_instance_en id, uint16_t *count)
{
    const fc_ctx_t *ctx;
    fc_status_en status;

    if (!count) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx_const(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    status = fc_get_log_write_count_raw(ctx, count);
    if (status != FC_OK) {
        return status;
    }

    if (*count > FC_CONFIG_LOG_DEPTH) {
        *count = FC_CONFIG_LOG_DEPTH;
    }

    return FC_OK;
}

/**
 * \brief Read one fault log entry.
 *
 * \param id    FC instance ID.
 * \param index Fault log index.
 * \param entry Pointer updated with log entry.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_read_log(fc_instance_en id, uint16_t index, fc_log_entry_t *entry)
{
    const fc_ctx_t *ctx;
    fc_status_en status;

    if (!entry) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_validate_initialized_ctx_const(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    return fc_read_log_raw(ctx, index, entry);
}

/**
 * \brief Read multiple fault log entries.
 *
 * Entries are returned in chronological order from the oldest retained log.
 * When the hardware write counter exceeds the array depth, the read starts at
 * the circular buffer wrap point.
 *
 * \param id          FC instance ID.
 * \param entries     Output entry array.
 * \param max_entries Maximum entries to read.
 * \param read_count  Pointer updated with number of entries read.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_read_logs(fc_instance_en id, fc_log_entry_t *entries,
                          uint16_t max_entries, uint16_t *read_count)
{
    const fc_ctx_t *ctx;
    uint16_t write_count;
    uint16_t valid_count;
    uint16_t limit;
    uint16_t start_index;
    uint16_t log_index;
    fc_status_en status;

    if (!read_count || ((max_entries != 0u) && !entries)) {
        return FC_ERROR_PARAMETER;
    }

    *read_count = 0u;

    status = fc_validate_initialized_ctx_const(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    status = fc_get_log_write_count_raw(ctx, &write_count);
    if (status != FC_OK) {
        return status;
    }

    valid_count = write_count;
    if (valid_count > FC_CONFIG_LOG_DEPTH) {
        valid_count = FC_CONFIG_LOG_DEPTH;
    }

    start_index = 0u;
    if (write_count > FC_CONFIG_LOG_DEPTH) {
        start_index = (uint16_t)(write_count % FC_CONFIG_LOG_DEPTH);
    }

    limit = (valid_count < max_entries) ? valid_count : max_entries;
    for (uint16_t i = 0; i < limit; i++) {
        log_index = (uint16_t)((start_index + i) % FC_CONFIG_LOG_DEPTH);
        status = fc_read_log_raw(ctx, log_index, &entries[i]);
        if (status != FC_OK) {
            return status;
        }
    }

    *read_count = limit;

    return FC_OK;
}

/**
 * \brief Register an interrupt callback.
 *
 * \param id        FC instance ID.
 * \param cb        Callback function pointer.
 * \param user_data User context passed to the callback.
 *
 * \return Status code indicating success or the reason for failure.
 */
fc_status_en fc_register_callback(fc_instance_en id, fc_event_cb_t cb,
                                  void *user_data)
{
    fc_ctx_t *ctx;
    fc_status_en status;
    uint32_t primask;

    status = fc_validate_initialized_ctx(id, &ctx);
    if (status != FC_OK) {
        return status;
    }

    primask = fc_enter_critical();
    ctx->event_cb = cb;
    ctx->user_data = user_data;
    fc_exit_critical(primask);

    return FC_OK;
}

/**
 * \brief FC interrupt service routine.
 *
 * \param id FC instance ID.
 *
 * \return Status code indicating success or the reason for failure.
 */
ISR_CODE fc_status_en fc_isr(fc_instance_en id)
{
    const fc_ctx_t *ctx;
    uint32_t status;
    uint32_t pending;
    uint32_t mask;
    uint16_t log_count = 0;
    fc_event_cb_t event_cb;
    void *user_data;
    fc_status_en ret;

    ret = fc_validate_initialized_ctx_const(id, &ctx);
    if (ret != FC_OK) {
        return ret;
    }

    status = FC_INTR_STATUS(ctx->base);
    mask = FC_INTR_MASK(ctx->base);
    pending = status & ~mask;

    if (pending != 0u) {
        FC_INTR_CLEAR(ctx->base) = pending;
        __DSB();
    }

    /* Best-effort log snapshot: keep servicing interrupt even if log read fails. */
    (void)fc_get_log_count(id, &log_count);

    for (uint32_t i = 0; i < FC_CONFIG_INTERRUPT_NUM; i++) {
        if ((pending & FC_BIT_MASK(i)) != 0u) {
            NVIC_ClearPendingIRQ((IRQn_Type)ctx->irq_list[i]);
        }
    }

    event_cb = ctx->event_cb;
    user_data = ctx->user_data;
    if ((pending != 0u) && event_cb) {
        event_cb(id, pending, log_count, user_data);
    }

    return FC_OK;
}
