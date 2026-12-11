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
 * \file    spwm.c
 *
 * \brief   This file contains API and local functions of the generic SPWM driver.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include "spwm.h"
#include "clk.h"
#include "irq.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define SPWM_GROUP_REG_OFFSET(grp, reg)    (offsetof(SPWM_REG_Type, GROUP[0].reg) + ((grp) * \
                                           sizeof(((SPWM_REG_Type *)0)->GROUP[0])))

#define SPWM_CFG_HDR_BUILD(reg, num, last)   spwm_cfg_hdr_build((reg), (num), (last))

#define SPWM_IRQ_DEFAULT_PRIORITY 6U
#define SPWM_SYN_HDR_BUILD(sem_mask, sem_grp, op, last) \
                                            spwm_syn_hdr_build((sem_mask), (sem_grp), (op), (last))

#define SPWM_POLL_STEP_US           5u
#define TIMEOUT_US                  1000    /* CMD Timeout */
#define SPWM_PR_MODE_PERIOD_MAX     0xFFFFFFFFu

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief Descriptor type identifiers.
 *
 * This enumeration defines the types of descriptors supported by the
 * descriptor engine.
 */
typedef enum {
    SPWM_DSC_ID_CFG = 1U,   /**< Configuration descriptor */
    SPWM_DSC_ID_SYN = 6U,   /**< Synchronization descriptor */
    SPWM_DSC_ID_NXT = 7U,   /**< Next descriptor (jump) */
} spwm_dsc_id_en;

/**
 * \brief Descriptor execution state.
 *
 * This enumeration defines the execution states of a descriptor instance.
 */
typedef enum {
    SPWM_DSC_STATE_IDLE  = 0U,  /**< Descriptor idle, not executing */
    SPWM_DSC_STATE_BUSY  = 1U,  /**< Descriptor currently executing */
    SPWM_DSC_STATE_DONE  = 2U,  /**< Descriptor execution completed */
    SPWM_DSC_STATE_ERROR = 3U,  /**< Descriptor execution error */
} spwm_dsc_state_en;

/*******************************************************************************
*                             Type definitions
*******************************************************************************/

/**
 * \brief SPWM driver context structure
 *
 * Holds all per-instance runtime state, configuration, and linkage data
 * for the SPWM peripheral.
 */
typedef struct {
    SPWM_REG_Type       *base;             /**< Register base address */
    const uint32_t      *grp_irq_list;     /**< IRQs per group instance (12 entries) */
    const uint32_t      *desc_irq_list;    /**< IRQs per descriptor instance (3 entries) */
    clk_ids_en           clk_id;           /**< Clock ID */
    spwm_isr_cb_t        grp_cb;           /**< Group ISR callback handler */
    void                *grp_ctx;          /**< User-defined context for group ISR */
    spwm_desc_isr_cb_t   desc_cb;          /**< Descriptor ISR callback handler */
    void                *desc_ctx;         /**< User-defined context for descriptor ISR */
} spwm_ctx_t;


typedef struct {
    union {
        struct {
            uint32_t reg_start_offset : 16; /**< Start BIU register byte offset */
            uint32_t reg_count        : 12; /**< Number of consecutive 32-bit registers */
            uint32_t desc_id          : 3;  /**< Descriptor type = 0x1 (CFG) */
            uint32_t last_cmd         : 1;  /**< Last command in sequence */
        } field;
        uint32_t raw;
    } header;

    uint32_t values[0];  /* N values follow (reg_count entries) */
} spwm_cfg_desc_t;

typedef struct {
    union {
        struct {
            uint32_t semaphore_mask     : 16; /**< Mask of counters' semaphores to wait/set/clear */
            uint32_t semaphore_group    : 1;  /**< 0 or 1: semaphore group index */
            uint32_t reserved_17_23     : 7;  /**< Reserved */
            uint32_t operation          : 4;  /**< Sync operation */
            uint32_t desc_id            : 3;  /**< Descriptor type = 0x6 (SYN) */
            uint32_t last_cmd           : 1;  /**< Last command in sequence */
        } field;
        uint32_t raw;
    } header;
} spwm_syn_desc_t;

typedef struct {
    union {
        struct {
            uint32_t next_desc_offset  : 24; /**< Byte offset inside descriptor memory */
            uint32_t reserved_24_27    : 4;  /**< Reserved */
            uint32_t desc_id           : 3;  /**< Descriptor type = 0x7 (NXT) */
            uint32_t last_cmd          : 1;  /**< Last command in sequence */
        } field;
        uint32_t raw;
    } header;
} spwm_nxt_desc_t;

typedef struct {
    uint16_t base;     /**< start offset in descriptor memory (bytes / 4-byte aligned) */
    uint16_t size;     /**< size in bytes */
    bool     used;
} spwm_desc_block_t;

typedef struct {
    spwm_desc_isr_cb_t callback;   /**< Descriptor interrupt callback */
    void               *param;     /**< User context */
    uint8_t            enable;     /**< Enable/disable interrupt */
} spwm_desc_intr_cfg_t;

struct spwm_dsc_chain
{
    uintptr_t dmem_base;     /**< Descriptor SRAM base (SPWM->MEM) */
    uint32_t  dmem_size;     /**< Descriptor SRAM size in bytes */
    uint32_t  start_offset;  /**< Chain start offset in bytes */
    uint32_t  write_offset;  /**< Current append offset in bytes */
    uint32_t  limit_offset;  /**< start_offset + block_size */
};

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/
#define SPWM_CTX(ID, BASE, GRP_IRQ_PTR, DESC_IRQ_PTR, CLK)      \
    static spwm_ctx_t ctx_##ID = {                              \
        .base            = (SPWM_REG_Type *)(BASE),             \
        .grp_irq_list    = (GRP_IRQ_PTR),                       \
        .desc_irq_list   = (DESC_IRQ_PTR),                      \
        .clk_id          = CLK,                                 \
        .grp_cb          = NULL,                                \
        .grp_ctx         = NULL,                                \
        .desc_cb         = NULL,                                \
        .desc_ctx        = NULL                                 \
    };
SOC_SPWM_LIST
#undef SPWM_CTX

static spwm_ctx_t * const spwm_ctx_map[SPWM_INSTANCE_COUNT] = {
    #define SPWM_CTX(ID, BASE, GRP_IRQ_PTR, DESC_IRQ_PTR, CLK) (&ctx_##ID),
    SOC_SPWM_LIST
    #undef SPWM_CTX
};

/* Each descriptor instance gets a fixed block in MEM[] */
static spwm_desc_block_t g_desc_blocks[SPWM_CONFIG_DESC_INSTANCE_NUM] =
{
    { .base = 0 * DESC_BLOCK_SIZE, .size = DESC_BLOCK_SIZE, .used = false },
    { .base = 1 * DESC_BLOCK_SIZE, .size = DESC_BLOCK_SIZE, .used = false },
    { .base = 2 * DESC_BLOCK_SIZE, .size = DESC_BLOCK_SIZE, .used = false },
};

/*******************************************************************************
*                             Function definitions
*******************************************************************************/
/**
 * \brief   Helper to get the context struct based on instance id.
 *
 * \param   id SPWM instance ID.
 *
 * \return  Context from context map.
 */
__STATIC_INLINE spwm_ctx_t *get_spwm_ctx(spwm_instance_en id)
{
    return spwm_ctx_map[id];
}

ISR_CODE void spwm_irq_handler(spwm_instance_en id);

static int spwm_irq_wrapper(unsigned int param)
{
    spwm_irq_handler((spwm_instance_en)param);
    return 0;
}

/**
 * \brief   Initialize the SPWM interface.
 *
 * Sets up the SPWM peripheral with default or initial configuration.
 *
 * \param   id SPWM instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE spwm_status_en spwm_init(spwm_instance_en id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_ERROR_PARAMETER;
    }

    spwm_soc_init(id);
    clk_enable(ctx->clk_id);
    if (ctx->grp_irq_list) {
        for (uint8_t group_id = 0; group_id < SPWM_CONFIG_GROUP_INSTANCE_NUM; group_id++) {
            if (irq_request(ctx->grp_irq_list[group_id], SPWM_IRQ_DEFAULT_PRIORITY,
                            spwm_irq_wrapper, (unsigned int)id) == 0) {
                /* Keep IRQs disabled until enabled explicitly */
                irq_disable(ctx->grp_irq_list[group_id]);
            }
        }
    }
    if (ctx->desc_irq_list) {
        for (uint8_t desc_id = 0; desc_id < SPWM_CONFIG_DESC_INSTANCE_NUM; desc_id++) {
            if (irq_request(ctx->desc_irq_list[desc_id], SPWM_IRQ_DEFAULT_PRIORITY,
                            spwm_irq_wrapper, (unsigned int)id) == 0) {
                /* Keep IRQs disabled until enabled explicitly */
                irq_disable(ctx->desc_irq_list[desc_id]);
            }
        }
    }
    return SPWM_OK;
}

/**
 * \brief   Deinitialize the SPWM interface.
 *
 * Shuts down the SPWM peripheral, disables clocks, and restores registers
 * to their reset states.
 *
 * \param   id SPWM instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE spwm_status_en spwm_deinit(spwm_instance_en id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_ERROR_PARAMETER;
    }

    if (ctx->grp_irq_list) {
        for (uint8_t group_id = 0; group_id < SPWM_CONFIG_GROUP_INSTANCE_NUM; group_id++) {
            irq_release(ctx->grp_irq_list[group_id]);
        }
    }
    if (ctx->desc_irq_list) {
        for (uint8_t desc_id = 0; desc_id < SPWM_CONFIG_DESC_INSTANCE_NUM; desc_id++) {
            irq_release(ctx->desc_irq_list[desc_id]);
        }
    }
    spwm_soc_deinit(id);
    clk_disable(ctx->clk_id);
    return SPWM_OK;
}

/**
 * \brief   Enables a specific SPWM group.
 *
 * \details This function enables the specified SPWM group within a given
 *          SPWM instance. It sets the ENABLED bit in the group control
 *          register. Typically used when preparing a SPWM group for output.
 *
 * \param   id         SPWM instance ID.
 * \param   group_id   Group index to enable.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_enable(spwm_instance_en id, uint8_t group_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id), ENABLED, 1);
    return SPWM_OK;
}

/**
 * \brief   Disables a specific SPWM group.
 *
 * \details This function disables the specified SPWM group within a given
 *          SPWM instance by clearing the ENABLED bit in the group control
 *          register. Typically used when stopping output from a SPWM group.
 *
 * \param   id         SPWM instance ID.
 * \param   group_id   Group index to disable.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_disable(spwm_instance_en id, uint8_t group_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* ENABLED = 0 */
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id), ENABLED, 0);
    return SPWM_OK;
}

/**
 * \brief   Configures the integer and fractional dividers for an SPWM clock divider.
 *
 * \details This function programs the INT_DIV and FRA_DIV fields of the selected
 *          SPWM clock divider. The divider must be disabled prior to calling this
 *          function. Both integer and fractional divider ranges are validated
 *          before applying configuration.
 *
 * \param   id          SPWM instance ID.
 * \param   clkdiv_id   Clock divider index.
 * \param   int_div     Integer divider value (must be >= 1).
 * \param   fra_div     Fractional divider value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_clkdiv_config(spwm_instance_en id, uint8_t clkdiv_id,
                                  uint32_t int_div, uint32_t fra_div)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Validate clock divider index */
    if (clkdiv_id >= SPWM_CONFIG_CLKDIV_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Validate integer divider range (must be >= 1) */
    if (int_div < 1 || int_div > SPWM_CLKDIV_DIVCTRL_INT_DIV_MASK + 1) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Validate fractional divider */
    if (fra_div > SPWM_CLKDIV_DIVCTRL_FRA_DIV_MASK) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Divider must be disabled before configure */
    uint32_t divsts = SPWM_CLKDIV_DIVSTS(ctx->base, clkdiv_id);
    uint32_t en = (divsts >> SPWM_CLKDIV_DIVSTS_EN_LSB) & SPWM_CLKDIV_DIVSTS_EN_MASK;
    if (en) {
        return SPWM_ERROR;
    }

    /* Build register value */
    uint32_t reg = SPWM_CLKDIV_DIVCTRL(ctx->base, clkdiv_id);

    reg &= ~(SPWM_CLKDIV_DIVCTRL_INT_DIV_MASK << SPWM_CLKDIV_DIVCTRL_INT_DIV_LSB);
    reg |= (((int_div - 1) & SPWM_CLKDIV_DIVCTRL_INT_DIV_MASK)
            << SPWM_CLKDIV_DIVCTRL_INT_DIV_LSB);

    reg &= ~(SPWM_CLKDIV_DIVCTRL_FRA_DIV_MASK << SPWM_CLKDIV_DIVCTRL_FRA_DIV_LSB);
    reg |= ((fra_div & SPWM_CLKDIV_DIVCTRL_FRA_DIV_MASK)
            << SPWM_CLKDIV_DIVCTRL_FRA_DIV_LSB);

    SPWM_CLKDIV_DIVCTRL(ctx->base, clkdiv_id) = reg;

    return SPWM_OK;
}

/**
 * \brief   Enables or disables a specific SPWM clock divider.
 *
 * \details This function issues the DIV_CMD sequence to enable or disable the
 *          selected clock divider. When enabling, both divider selection and
 *          phase-alignment selection are written before asserting ENABLE.
 *          When disabling, the DISABLE command is issued. The function waits
 *          for hardware acknowledgement and times out if the state does not
 *          update in time.
 *
 * \param   id               SPWM instance ID.
 * \param   clkdiv_id        Clock divider index.
 * \param   enable           true to enable, false to disable.
 * \param   phase_align_sel  Divider ID to phase-align with when enabling.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_clkdiv_enable(spwm_instance_en id,
                                  uint8_t clkdiv_id,
                                  bool enable,
                                  uint8_t phase_align_sel)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx ||
        clkdiv_id >= SPWM_CONFIG_CLKDIV_INSTANCE_NUM ||
        phase_align_sel >= SPWM_CONFIG_CLKDIV_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    uint32_t sts = SPWM_CLKDIV_DIVSTS(ctx->base, clkdiv_id);
    uint32_t en  = (sts >> SPWM_CLKDIV_DIVSTS_EN_LSB) & 0x1U;

    /* ENABLE */
    if (enable && !en) {
        /* Write DIV_SEL + PA_DIV_SEL */
        uint32_t val = 0;

        val |= ((uint32_t)clkdiv_id << SPWM_DIV_CMD_DIV_SEL_LSB);
        val |= ((uint32_t)phase_align_sel << SPWM_DIV_CMD_PA_DIV_SEL_LSB);
        SPWM_DIV_CMD(ctx->base) = val;

        val |= (1u << SPWM_DIV_CMD_ENABLE_LSB);
        SPWM_DIV_CMD(ctx->base) = val;

        /* Poll for EN = 1 */
        for (uint32_t waited = 0; waited < TIMEOUT_US;
             waited += SPWM_POLL_STEP_US) {

            sts = SPWM_CLKDIV_DIVSTS(ctx->base, clkdiv_id);
            en  = (sts >> SPWM_CLKDIV_DIVSTS_EN_LSB) & 0x1u;

            if (en) {
                return SPWM_OK;
            }

            vTaskDelayUs(SPWM_POLL_STEP_US);
        }

        return SPWM_ERROR_TIMEOUT;
    }

    /* DISABLE */
    if (!enable && en) {
        /* Write DIV_SEL */
        uint32_t val = ((uint32_t)clkdiv_id << SPWM_DIV_CMD_DIV_SEL_LSB);
        SPWM_DIV_CMD(ctx->base) = val;

        /* Set DISABLE = 1 */
        val |= (1u << SPWM_DIV_CMD_DISABLE_LSB);
        SPWM_DIV_CMD(ctx->base) = val;

        /* Poll for EN = 0 */
        for (uint32_t waited = 0; waited < TIMEOUT_US;
             waited += SPWM_POLL_STEP_US) {

            sts = SPWM_CLKDIV_DIVSTS(ctx->base, clkdiv_id);
            en  = (sts >> SPWM_CLKDIV_DIVSTS_EN_LSB) & 0x1u;

            if (!en) {
                return SPWM_OK;
            }

            vTaskDelayUs(SPWM_POLL_STEP_US);
        }

        return SPWM_ERROR_TIMEOUT;
    }

    return SPWM_OK;
}

/**
 * \brief   Selects the output-trigger clock divider for the SPWM block.
 *
 * \details This function configures the OTRIGCLK clock source by selecting
 *          which clock divider output is routed to the SPWM trigger-clock
 *          domain. It updates the CLKDIV_SEL field in the OTRIGCLK_CTRL
 *          register.
 *
 * \param   id          SPWM instance ID.
 * \param   clkdiv_id   Clock divider index to route as the trigger clock.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_otrigclk_config(spwm_instance_en id, uint8_t clkdiv_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || clkdiv_id >= SPWM_CONFIG_CLKDIV_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    uint32_t reg = SPWM_OTRIGCLK_CTRL(ctx->base);

    reg &= ~(SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_MASK << SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_LSB);
    reg |= ((clkdiv_id & SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_MASK)
              << SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_LSB);

    SPWM_OTRIGCLK_CTRL(ctx->base) = reg;

    return SPWM_OK;
}

/**
 * \brief   Configures timer-mode settings for an SPWM group.
 *
 * \details This internal function applies timer-related configuration fields
 *          for the specified SPWM group. It programs auto-reload behavior for
 *          CC0/CC1, the counter direction mode, and the prescaler value.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_timer(spwm_instance_en id, uint8_t group_id,
                                        const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    const spwm_timer_cfg_t *cfg = &config->cfg.timer;

    spwm_set_mode(id, group_id, config->mode);
    spwm_set_period(id, group_id, config->period);
    spwm_set_cc0(id, group_id, config->cc0);
    spwm_set_cc0_buff(id, group_id, config->cc0_buff);
    spwm_set_count_mode(id, group_id, config->count_mode);
    spwm_set_one_shot(id, group_id, config->one_shot);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC0, cfg->auto_reload_cc0);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC1, cfg->auto_reload_cc1);

    return SPWM_OK;
}

/**
 * \brief   Configures capture-mode settings for an SPWM group.
 *
 * \details This internal function applies capture-related configuration fields
 *          for the specified SPWM group. It programs auto-reload behavior for
 *          CC0/CC1, the counter direction mode, and the prescaler value.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_capture(spwm_instance_en id, uint8_t group_id,
                                          const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);

    spwm_set_mode(id, group_id, config->mode);
    spwm_set_period(id, group_id, config->period);
    spwm_set_cc0(id, group_id, config->cc0);
    spwm_set_cc0_buff(id, group_id, config->cc0_buff);
    spwm_set_count_mode(id, group_id, config->count_mode);
    spwm_set_one_shot(id, group_id, config->one_shot);
    spwm_set_cc1(id, group_id, config->cc1);
    spwm_set_cc1_buff(id, group_id, config->cc1_buff);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC0, config->cfg.timer.auto_reload_cc0);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC1, config->cfg.timer.auto_reload_cc1);
    return SPWM_OK;
}

/**
 * \brief   Configures quadrature-decoder mode for an SPWM group.
 *
 * \details This internal function programs quadrature-decoder control fields,
 *          including auto-reload, period configuration, quadrature mode,
 *          encoding type, and the prescaler. It also applies the necessary
 *          trigger-input routing required for quadrature operation and performs
 *          period compensation by incrementing the configured period value.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_quad(spwm_instance_en id, uint8_t group_id,
                                       const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    const spwm_quad_cfg_t *cfg = &config->cfg.quad;

    spwm_set_mode(id, group_id, config->mode);
    spwm_set_count_mode(id, group_id, config->count_mode);
    spwm_set_one_shot(id, group_id, config->one_shot);

    /* Counter and compare registers */
    spwm_set_counter(id, group_id, config->counter);

    spwm_set_cc0(id, group_id, config->cc0);
    spwm_set_cc0_buff(id, group_id, config->cc0_buff);
    spwm_set_cc1(id, group_id, config->cc1);
    spwm_set_cc1_buff(id, group_id, config->cc1_buff);

    spwm_set_period(id, group_id, config->period);
    spwm_set_period_buff(id, group_id, config->period_buff);

    /* CTRL */
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC0, cfg->auto_reload_cc0);
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC1, cfg->auto_reload_cc1);
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_PERIOD, cfg->auto_reload_period);

    /* Quad-mode controls */
    /**
    * NOTE:
    * In Quadrature mode, CTRL.up_down_mode selects quadrature range
    * (e.g., QUAD_RANGE0 = 0), not linear count direction.
    */
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       UP_DOWN_MODE, cfg->quad_mode);
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       QUAD_ENCODING_MODE, cfg->encoding);

    /* Triggers */
    spwm_set_trig_in(id, group_id, SPWM_TRIG_COUNT,  &cfg->trig_a);
    spwm_set_trig_in(id, group_id, SPWM_TRIG_START,  &cfg->trig_b);
    spwm_set_trig_in(id, group_id, SPWM_TRIG_RELOAD, &cfg->trig_idx);

    uint32_t per;

    spwm_get_period(id, group_id, &per);

    /* Quad mode requires period < MAX to allow +1 compensation */
    if (per >= SPWM_PR_MODE_PERIOD_MAX)
    {
        return SPWM_ERROR;
    }

    spwm_set_period(id, group_id, per + 1);

    return SPWM_OK;
}

/**
 * \brief   Configures PWM mode for an SPWM group.
 *
 * \details This internal function applies all PWM-related configuration fields
 *          for the selected SPWM group. It programs auto-reload behavior,
 *          compare match actions, kill modes, counter direction, PWM line
 *          selection, match/overflow/underflow modes, and the prescaler.
 *          This function is the core configuration routine used by multiple
 *          PWM-derived modes (standard PWM, PWM+dead-time, pseudo-random PWM).
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_pwm(spwm_instance_en id, uint8_t group_id,
                                      const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    const spwm_pwm_cfg_t *cfg = &config->cfg.pwm;

    spwm_set_mode(id, group_id, config->mode);
    spwm_set_count_mode(id, group_id, config->count_mode);

    spwm_set_cc0(id, group_id, config->cc0);
    spwm_set_cc0_buff(id, group_id, config->cc0_buff);
    spwm_set_cc1(id, group_id, config->cc1);
    spwm_set_cc1_buff(id, group_id, config->cc1_buff);

    spwm_set_period(id, group_id, config->period);
    spwm_set_period_buff(id, group_id, config->period_buff);

    /* GRP_CTRL */
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC0, cfg->auto_reload_cc0);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC1, cfg->auto_reload_cc1);
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_PERIOD, cfg->auto_reload_period);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_LINE_SEL, cfg->auto_reload_line_sel);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       CC0_MATCH_UP_EN, cfg->cc0_match_up_en);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       CC0_MATCH_DOWN_EN, cfg->cc0_match_down_en);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       CC1_MATCH_UP_EN, cfg->cc1_match_up_en);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       CC1_MATCH_DOWN_EN, cfg->cc1_match_down_en);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       PWM_IMM_KILL, cfg->pwm_imm_kill);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       PWM_STOP_ON_KILL, cfg->pwm_stop_on_kill);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       PWM_SYNC_KILL, cfg->pwm_sync_kill);

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       PWM_DISABLE_MODE, cfg->disable_mode);

    /* GRP_PWM_CTRL */
    SPWM_REG_SET_FIELD(GRP_PWM_CTRL, SPWM_GRP_PWM_CTRL(ctx->base, group_id),
                       CC0_MATCH_MODE, cfg->cc0_match_mode);
    SPWM_REG_SET_FIELD(GRP_PWM_CTRL, SPWM_GRP_PWM_CTRL(ctx->base, group_id),
                       OVERFLOW_MODE, cfg->overflow_mode);

    SPWM_REG_SET_FIELD(GRP_PWM_CTRL, SPWM_GRP_PWM_CTRL(ctx->base, group_id),
                       UNDERFLOW_MODE, cfg->underflow_mode);

    SPWM_REG_SET_FIELD(GRP_PWM_CTRL, SPWM_GRP_PWM_CTRL(ctx->base, group_id),
                       CC1_MATCH_MODE, cfg->cc1_match_mode);

    /* Line select */
    spwm_set_line_sel(id, group_id, cfg->line_sel);
    spwm_set_line_sel_buff(id, group_id, cfg->line_sel_buff);
    return SPWM_OK;
}

/**
 * \brief   Configures PWM mode with dead-time insertion for an SPWM group.
 *
 * \details This internal function extends the standard PWM configuration by
 *          adding dead-time settings to both the main PWM output and its
 *          complementary output. It first invokes the base PWM configuration
 *          routine and then programs the additional dead-time registers.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_pwmdt(spwm_instance_en id, uint8_t group_id,
                                        const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    const spwm_pwmdt_cfg_t *cfg = &config->cfg.pwmdt;

    int ret = spwm_config_pwm(id, group_id, config);
    if (ret) {
        return ret;
    }

    /* Dead time values */
    spwm_set_deadtime(id, group_id, cfg->deadtime, cfg->compl_deadtime);

    return SPWM_OK;
}

/**
 * \brief   Configures pseudo-random PWM mode for an SPWM group.
 *
 * \details This internal function builds upon the standard PWM configuration
 *          and adds pseudo-random PWM adjustments, including updating the
 *          counter value and applying period compensation to both the active
 *          and buffered period registers. It also re-applies the prescaler
 *          setting as required by this PWM variant.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   cofig     Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_pwmpr(spwm_instance_en id, uint8_t group_id,
                                        const spwm_config_t *config)
{
    int ret = spwm_config_pwm(id, group_id, config);
    if (ret) {
        return ret;
    }

    /* Counter */
    spwm_set_counter(id, group_id, config->counter);

    /* Apply period compensation (+1) */
    uint32_t per;

    spwm_get_period(id, group_id, &per);
    if (per >= SPWM_PR_MODE_PERIOD_MAX)
    {
        return SPWM_ERROR;
    }
    spwm_set_period(id, group_id, per + 1);

    spwm_get_period_buff(id, group_id, &per);

    /* PR mode requires period < MAX to allow +1 compensation */
    if (per >= SPWM_PR_MODE_PERIOD_MAX)
    {
        return SPWM_ERROR;
    }
    spwm_set_period_buff(id, group_id, per + 1);

    return SPWM_OK;
}

/**
 * \brief   Configures shift-register (SR) mode for an SPWM group.
 *
 * \details This internal function programs SR-mode fields for the specified
 *          SPWM group. It sets the auto-reload flags for CC0 and CC1, writes
 *          the initial counter value, updates the buffered period register,
 *          and applies the prescaler. All SR-specific behavior is derived from
 *          the unified configuration structure.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to the unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static spwm_status_en spwm_config_sr(spwm_instance_en id, uint8_t group_id,
                                     const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    const spwm_sr_cfg_t *cfg = &config->cfg.sr;

    spwm_set_mode(id, group_id, config->mode);
    spwm_set_count_mode(id, group_id, config->count_mode);
    spwm_set_one_shot(id, group_id, config->one_shot);

    /* Counter and compare registers */
    spwm_set_counter(id, group_id, config->counter);

    spwm_set_cc0(id, group_id, config->cc0);
    spwm_set_cc0_buff(id, group_id, config->cc0_buff);
    spwm_set_cc1(id, group_id, config->cc1);
    spwm_set_cc1_buff(id, group_id, config->cc1_buff);

    spwm_set_period(id, group_id, config->period);
    spwm_set_period_buff(id, group_id, config->period_buff);

    /* Auto-reload flags */
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC0, cfg->auto_reload_cc0);
    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       AUTO_RELOAD_CC1, cfg->auto_reload_cc1);

    return SPWM_OK;
}

/**
 * \brief   Applies a full configuration to an SPWM group.
 *
 * \details This function programs all configuration parameters for the selected
 *          SPWM group. It sets the operating mode, applies clock divider selection,
 *          initializes compare and period registers (including buffered values),
 *          routes trigger inputs/outputs, sets one-shot mode, and finally applies
 *          mode-specific configuration through the appropriate internal helper.
 *
 *          The configuration structure (`spwm_config_t`) contains both common
 *          parameters and mode-specific sub-structures, and this function ensures
 *          all applicable fields are written in the correct sequence.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   config    Pointer to unified SPWM configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_configure(spwm_instance_en id, uint8_t group_id,
                              const spwm_config_t *config)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !config || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    spwm_disable(id, group_id);

    spwm_status_en ret = SPWM_OK;

    /* Basic group configuration */
    spwm_set_clkdiv(id, group_id, config->clkdiv_sel);
    spwm_set_prescale(id, group_id, config->prescale);

    /* Trigger configuration  */
    for (int i = 0; i < SPWM_TRIG_IN_COUNT; i++) {
        spwm_set_trig_in(id, group_id, i, &config->trig_in[i]);
    }

    for (int i = 0; i < SPWM_TRIG_OUT_COUNT; i++) {
        spwm_set_trig_out(id, group_id, i, config->trig_out[i]);
        spwm_set_sema_sel(id, group_id, i, config->sema[i]);
    }

    /* Mode-specific configuration */
    switch (config->mode) {
        case SPWM_MODE_TIMER:
            ret = spwm_config_timer(id, group_id, config);
            break;

        case SPWM_MODE_CAPTURE:
            ret = spwm_config_capture(id, group_id, config);
            break;

        case SPWM_MODE_PWM:
            ret = spwm_config_pwm(id, group_id, config);
            break;

        case SPWM_MODE_PWM_DT:
            ret = spwm_config_pwmdt(id, group_id, config);
            break;

        case SPWM_MODE_PWM_PR:
            ret = spwm_config_pwmpr(id, group_id, config);
            break;

        case SPWM_MODE_QUAD:
            ret = spwm_config_quad(id, group_id, config);
            break;

        case SPWM_MODE_SR:
            ret = spwm_config_sr(id, group_id, config);
            break;

        default:
            return SPWM_ERROR_UNSUPPORTED;
    }

    if (ret != SPWM_OK) {
        return ret;
    }

    return SPWM_OK;
}

/**
 * \brief   Issues a single trigger pulse to a specific SPWM group.
 *
 * \details This function generates a one-shot pulse on the selected trigger
 *          signal (START, STOP, RELOAD, CAPTURE0, or CAPTURE1). The function
 *          writes the required pulse pattern into the TR_CMD register for the
 *          specified group and then clears the bit to guarantee a clean pulse.
 *
 * \param   id          SPWM instance ID.
 * \param   group_id    Group index to send the trigger to.
 * \param   trig        Trigger type to issue (start/reload/capture/etc.).
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_trigger(spwm_instance_en id, uint8_t group_id,
                            spwm_trigger_en trig)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }
    uint32_t bit_pos = 0;;

    switch (trig) {
        case SPWM_TRIG_CAPTURE0:
            bit_pos = SPWM_GRP_TR_CMD_CAPTURE0_LSB;
            break;

        case SPWM_TRIG_RELOAD:
            bit_pos = SPWM_GRP_TR_CMD_RELOAD_LSB;
            break;

        case SPWM_TRIG_STOP:
            bit_pos = SPWM_GRP_TR_CMD_STOP_LSB;
            break;

        case SPWM_TRIG_START:
            bit_pos = SPWM_GRP_TR_CMD_START_LSB;
            break;

        case SPWM_TRIG_CAPTURE1:
            bit_pos = SPWM_GRP_TR_CMD_CAPTURE1_LSB;
            break;

        default:
            return SPWM_ERROR_PARAMETER;
    }

    volatile uint32_t *reg = &SPWM_GRP_TR_CMD(ctx->base, group_id);
    uint32_t pulse = (1UL << bit_pos);

    /* Set and Clear bit */
    *reg |= pulse;
    *reg &= ~pulse;

    return SPWM_OK;
}

/**
 * \brief   Generates a trigger pulse on the global SPWM group-trigger bus.
 *
 * \details This function asserts a single trigger line in the global TR_CMD
 *          register to activate the selected group trigger. The bit is set
 *          momentarily and then cleared to ensure a clean pulse and to avoid
 *          leaving the trigger asserted.
 *
 * \param   id                SPWM instance ID.
 * \param   group_trigger_id  Index of the group trigger to assert.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_group_trigger(spwm_instance_en id,
                                  uint8_t group_trigger_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_trigger_id > SPWM_CONFIG_GROUP_TRIGGER_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    uint32_t mask = (1u << group_trigger_id);

    /* Set the sticky bit to generate the trigger */
    SPWM_TR_CMD(ctx->base) |= mask;

    /* Clear the trigger bit manually for fail-safe */
    SPWM_TR_CMD(ctx->base) &= ~mask;

    return SPWM_OK;
}

/**
 * \brief   Reads the current counter value of a group.
 *
 * \details Retrieves the real-time value of the counter register for the
 *          specified SPWM group. The returned count represents the current
 *          position within the PWM/timer/quad cycle depending on operating mode.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the counter value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_counter(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_COUNTER(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the CC0 compare value of a group.
 *
 * \details Retrieves the active CC0 register value from the specified SPWM
 *          group. This value may correspond to duty cycle, capture compare,
 *          or quadrature reload thresholds depending on operating mode.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the CC0 value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_cc0(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_CC0(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the CC1 compare value of a group.
 *
 * \details Retrieves the active CC1 register value from the specified SPWM
 *          group. This value typically represents a secondary compare event
 *          depending on the operating mode (PWM, capture, quad, etc.).
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the CC1 value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_cc1(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_CC1(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the base period of a group.
 *
 * \details Retrieves the active period register value from the specified SPWM
 *          group. The period defines the full cycle length for timers, PWM,
 *          or quadrature operations.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the period value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_period(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_PERIOD(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the line selection register of a group.
 *
 * \details Retrieves the current line selection configuration for the specified
 *          SPWM group. This controls which hardware output lines are active
 *          for PWM or other modes.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the line selection value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_line_sel(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_LINE_SEL(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the CC0 buffered compare value of a group.
 *
 * \details Retrieves the buffered CC0 value from the specified SPWM group. This
 *          value is typically loaded into the active CC0 register at the next
 *          update event, allowing safe dynamic updates without glitches.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the buffered CC0 value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_cc0_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_CC0_BUFF(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the CC1 buffered compare value of a group.
 *
 * \details Retrieves the buffered CC1 value from the specified SPWM group. This
 *          value is typically loaded into the active CC1 register at the next
 *          update event, allowing safe dynamic updates without glitches.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the buffered CC1 value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_cc1_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_CC1_BUFF(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the buffered period of a group.
 *
 * \details Retrieves the period buffer value from the specified SPWM group. This
 *          buffered value will be applied to the active period register at the
 *          next update event.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the buffered period value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_period_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_PERIOD_BUFF(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Reads the buffered line selection of a group.
 *
 * \details Retrieves the line selection buffer value from the specified SPWM group.
 *          This value will be applied to the active line selection register at
 *          the next update event.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to read.
 * \param   val       Output pointer for the buffered line selection value.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_line_sel_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !val || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    *val = SPWM_GRP_LINE_SEL_BUFF(ctx->base, group_id);
    return SPWM_OK;
}

/**
 * \brief   Selects the clock divider used by an SPWM group.
 *
 * \details This function updates the CLKDIV_SEL field in the group clock
 *          control register to specify which clock divider output drives the
 *          selected SPWM group. It validates the group and divider indices
 *          before applying the configuration and logs the resulting setting.
 *
 * \param   id          SPWM instance ID.
 * \param   group_id    Group index whose clock divider is being selected.
 * \param   clkdiv_id   Clock divider index to assign to the group.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_clkdiv(spwm_instance_en id, uint8_t group_id, uint8_t clkdiv_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM ||
        clkdiv_id >= SPWM_CONFIG_CLKDIV_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    uint32_t reg = SPWM_GRP_CLK_CTRL(ctx->base, group_id);

    reg &= ~(SPWM_GRP_CLK_CTRL_CLKDIV_SEL_MASK
             << SPWM_GRP_CLK_CTRL_CLKDIV_SEL_LSB);

    reg |= (clkdiv_id & SPWM_GRP_CLK_CTRL_CLKDIV_SEL_MASK)
            << SPWM_GRP_CLK_CTRL_CLKDIV_SEL_LSB;

    SPWM_GRP_CLK_CTRL(ctx->base, group_id) = reg;

    return SPWM_OK;
}

/**
 * \brief Set operating mode of an SPWM group.
 *
 * \param id        SPWM instance.
 * \param group_id  SPWM group index.
 * \param mode      SPWM mode (timer / pwm / capture).
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_mode(spwm_instance_en id, uint8_t group_id,
                             spwm_mode_en mode)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if ((!ctx) || (group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM)) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       MODE, mode);
    return SPWM_OK;
}

/**
 * \brief Set counter up/down mode for an SPWM group.
 *
 * \param id        SPWM instance.
 * \param group_id  SPWM group index.
 * \param mode      Counter mode (up / down / up-down).
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_count_mode(spwm_instance_en id, uint8_t group_id,
                                   spwm_count_mode_en count_mode)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if ((!ctx) || (group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM)) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       UP_DOWN_MODE, count_mode);
    return SPWM_OK;
}

/**
 * \brief   Sets the counter value of a group.
 *
 * \details Writes a new value to the active counter of the specified SPWM group.
 *          This directly affects the current counting position in timer, PWM,
 *          or other modes.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       Counter value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_counter(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_COUNTER(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Configures the one-shot mode of a SPWM group.
 *
 * \details Enables or disables one-shot operation for the specified SPWM group.
 *          In one-shot mode, the counter stops automatically after reaching the
 *          terminal count instead of continuously cycling.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   one_shot  Boolean flag to enable (true) or disable (false) one-shot mode.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_one_shot(spwm_instance_en id, uint8_t group_id, bool one_shot)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_REG_SET_FIELD(GRP_CTRL, SPWM_GRP_CTRL(ctx->base, group_id),
                       ONE_SHOT, one_shot);
    return SPWM_OK;
}

/**
 * \brief   Sets the prescaler for a SPWM group.
 *
 * \details Configures the clock prescaler that divides the input clock to the
 *          specified SPWM group. This affects the counting speed of timers or
 *          PWM periods.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   prescale  Prescaler value from the spwm_prescale_en enumeration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_prescale(spwm_instance_en id, uint8_t group_id,
                                 spwm_prescale_en prescale)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_REG_SET_FIELD(GRP_DEADTIME,
                       SPWM_GRP_DEADTIME(ctx->base, group_id), PRE_SCALING, prescale);
    return SPWM_OK;
}

/**
 * \brief   Configures dead-time for PWM outputs of a SPWM group.
 *
 * \details Sets the line and complementary line dead-time values, which are
 *          inserted between high-side and low-side switches to prevent shoot-through.
 *
 * \param   id              SPWM instance ID.
 * \param   group_id        Group index to configure.
 * \param   deadtime        Dead-time for the main output line.
 * \param   compl_deadtime  Dead-time for the complementary output line.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_deadtime(spwm_instance_en id, uint8_t group_id,
                                uint32_t deadtime, uint32_t compl_deadtime)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_DEADTIME(ctx->base, group_id) =
        (deadtime << SPWM_GRP_DEADTIME_DT_LINE_OUT_LSB) |
        (compl_deadtime << SPWM_GRP_DEADTIME_DT_LINE_COMPL_OUT_LSB);

    return SPWM_OK;
}

/**
 * \brief   Sets the CC0 compare value of a SPWM group.
 *
 * \details Writes a new value to the CC0 register of the specified SPWM group.
 *          This value is typically used to define duty cycle, capture compare,
 *          or reload thresholds depending on the operating mode.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       CC0 compare value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_cc0(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_CC0(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the CC1 compare value of a SPWM group.
 *
 * \details Writes a new value to the CC1 register of the specified SPWM group.
 *          This value is typically used to define duty cycle, capture compare,
 *          or reload thresholds depending on the operating mode.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       CC1 compare value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_cc1(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_CC1(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the CC0 buffer compare value of a SPWM group.
 *
 * \details Writes a value to the CC0 buffer register of the specified SPWM group.
 *          This buffered value can be loaded into the active CC0 register at
 *          a defined event (e.g., period reload) to update the compare value
 *          without glitches.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       CC0 buffer value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_cc0_buff(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_CC0_BUFF(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the CC1 buffer compare value of a SPWM group.
 *
 * \details Writes a value to the CC1 buffer register of the specified SPWM group.
 *          This buffered value can be loaded into the active CC1 register at
 *          a defined event (e.g., period reload) to update the compare value
 *          without glitches.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       CC1 buffer value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_cc1_buff(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_CC1_BUFF(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the base period of a SPWM group.
 *
 * \details Updates the active period register of the specified SPWM group.
 *          This value determines the total count of the timer or PWM cycle.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       Period value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_period(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_PERIOD(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the line selection of a SPWM group.
 *
 * \details Configures the output line mapping for the SPWM group. The line
 *          selection determines which physical output pin the SPWM signal is
 *          routed to.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   val       Line selection value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_line_sel(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* LINE_SEL is meaningful only for PWM family modes */
    uint32_t ctrl = SPWM_GRP_CTRL(ctx->base, group_id);
    uint32_t mode = (ctrl >> SPWM_GRP_CTRL_MODE_LSB) & SPWM_GRP_CTRL_MODE_MASK;

    if ((mode != SPWM_MODE_PWM) &&
        (mode != SPWM_MODE_PWM_DT) &&
        (mode != SPWM_MODE_PWM_PR)) {
        return SPWM_ERROR_UNSUPPORTED;
    }

    SPWM_GRP_LINE_SEL(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the buffered line selection of a SPWM group.
 *
 * \details Writes to the line selection buffer register of the specified SPWM
 *          group. This buffered value can be applied to the active line selection
 *          at a reload event to avoid glitches during runtime.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       Line selection buffer value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_line_sel_buff(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_LINE_SEL_BUFF(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Sets the period buffer value of a SPWM group.
 *
 * \details Writes a value to the period buffer register of the specified SPWM group.
 *          The buffered period can be applied to the active period register at
 *          a reload event to avoid glitches during runtime.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to write.
 * \param   val       Period buffer value to set.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_period_buff(spwm_instance_en id, uint8_t group_id, uint32_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    SPWM_GRP_PERIOD_BUFF(ctx->base, group_id) = val;
    return SPWM_OK;
}

/**
 * \brief   Configures a trigger input for a SPWM group.
 *
 * \details Configures the source selection, edge detection, and polarity
 *          inversion for a specified trigger event of a SPWM group.
 *          The trigger input can be used to control group behavior such as
 *          start, stop, reload, count, or capture operations.
 *
 *          The configuration updates the corresponding trigger input control
 *          and edge select registers. All affected registers are read once,
 *          updated locally, and written back together to ensure consistency.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   event     Trigger event to configure (e.g. start, stop, capture).
 * \param   cfg       Pointer to trigger input configuration structure defining
 *                    the source, edge sensitivity, and inversion.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_trig_in(spwm_instance_en id,
                                uint8_t          group_id,
                                spwm_trigger_en  event,
                                const spwm_trigger_in_cfg_t *cfg)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !cfg || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    if ((uint32_t)cfg->edge > 3u) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Read all three registers once */
    uint32_t trin_ctrl0    = SPWM_GRP_TRIN_CTRL0(ctx->base, group_id);
    uint32_t trin_ctrl1    = SPWM_GRP_TRIN_CTRL1(ctx->base, group_id);
    uint32_t trin_edge_sel = SPWM_GRP_TRIN_EDGE_SEL(ctx->base, group_id);

    uint32_t src  = (uint32_t)cfg->src;
    uint32_t edge = (uint32_t)cfg->edge;
    uint32_t inv  = cfg->invert ? 1u : 0u;

    switch (event)
    {
        case SPWM_TRIG_CAPTURE0:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL0, trin_ctrl0, CAPTURE0_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, CAPTURE0_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, CAPTURE0_INV, inv);
            break;

        case SPWM_TRIG_COUNT:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL0, trin_ctrl0, COUNT_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, COUNT_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, COUNT_INV, inv);
            break;

        case SPWM_TRIG_RELOAD:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL0, trin_ctrl0, RELOAD_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, RELOAD_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, RELOAD_INV, inv);
            break;

        case SPWM_TRIG_STOP:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL0, trin_ctrl0, STOP_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, STOP_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, STOP_INV, inv);
            break;

        case SPWM_TRIG_START:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, START_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, START_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, START_INV, inv);
            break;

        case SPWM_TRIG_CAPTURE1:
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, CAPTURE1_SEL, src);
            SPWM_REG_SET_FIELD(GRP_TRIN_EDGE_SEL, trin_edge_sel, CAPTURE1_EDGE, edge);
            SPWM_REG_SET_FIELD(GRP_TRIN_CTRL1, trin_ctrl1, CAPTURE1_INV, inv);
            break;

        default:
            return SPWM_ERROR_PARAMETER;
    }

    /* Write all three registers once */
    SPWM_GRP_TRIN_CTRL0(ctx->base, group_id)    = trin_ctrl0;
    SPWM_GRP_TRIN_CTRL1(ctx->base, group_id)    = trin_ctrl1;
    SPWM_GRP_TRIN_EDGE_SEL(ctx->base, group_id) = trin_edge_sel;

    return SPWM_OK;
}

/**
 * \brief   Configures a trigger output for a SPWM group.
 *
 * \details Sets the output mode for a specified trigger output of a SPWM group.
 *          Each group supports two trigger outputs. The output can be routed
 *          to external hardware or other internal modules.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   out_id    Trigger output index (0 or 1).
 * \param   out       Trigger output configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_trig_out(spwm_instance_en id, uint8_t group_id,
                                 int out_id, spwm_trigger_out_en out)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM || out_id > 1) {
        return SPWM_ERROR_PARAMETER;
    }

    if (out_id == 0) {
        SPWM_REG_SET_FIELD(GRP_TROUT_SEL, SPWM_GRP_TROUT_SEL(ctx->base, group_id), OUT0, out);
    } else {
        SPWM_REG_SET_FIELD(GRP_TROUT_SEL, SPWM_GRP_TROUT_SEL(ctx->base, group_id), OUT1, out);
    }

    return SPWM_OK;
}

/**
 * \brief   Sets the semaphore value of a SPWM group.
 *
 * \details Writes the specified value to a semaphore register (SEMA0 or SEMA1) of a SPWM group.
 *          This is a read-modify-write operation, as allowed by the hardware.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   sema_id   Semaphore index (0 or 1).
 * \param   val       Semaphore value (0 or 1).
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_sema(spwm_instance_en id, uint8_t group_id,
                             uint8_t sema_id, uint8_t val)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM || sema_id > 1u || (val > 1u)) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Read-modify-write is explicitly allowed by HW */
    uint32_t reg = SPWM_GRP_SEMA_STS(ctx->base, group_id);

    if (sema_id == 0u) {
        SPWM_REG_SET_FIELD(GRP_SEMA_STS, reg, SEMA0_VAL, val);
    } else {
        SPWM_REG_SET_FIELD(GRP_SEMA_STS, reg, SEMA1_VAL, val);
    }

    SPWM_GRP_SEMA_STS(ctx->base, group_id) = reg;

    return SPWM_OK;
}

/**
 * \brief   Selects the trigger output associated with a SPWM semaphore.
 *
 * \details Configures which trigger output (OUT0 or OUT1) is controlled by the specified semaphore.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   sema_id   Semaphore index (0 or 1).
 * \param   out       Trigger output selection for the semaphore.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_set_sema_sel(spwm_instance_en id, uint8_t group_id,
                                 int sema_id, spwm_trigger_out_en out)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    if (sema_id == 0) {
        SPWM_REG_SET_FIELD(GRP_SEMA_CTRL, SPWM_GRP_SEMA_CTRL(ctx->base, group_id),
                           SEMA0_SEL, out);
    } else {
        SPWM_REG_SET_FIELD(GRP_SEMA_CTRL, SPWM_GRP_SEMA_CTRL(ctx->base, group_id),
                           SEMA1_SEL, out);
    }

    return SPWM_OK;
}

/**
 * \brief   Constructs a line selection value from normal and complementary outputs.
 *
 * \details Combines the selected output and complementary output sources into
 *          a single 32-bit value suitable for the LINE_SEL register.
 *
 * \param   out       Normal output source.
 * \param   compl     Complementary output source.
 *
 * \return  32-bit packed value to write to LINE_SEL register.
 */
uint32_t spwm_make_line_sel(spwm_line_src_en out, spwm_line_src_en compl)
{
    uint32_t out_val   = ((uint32_t)out   & SPWM_GRP_LINE_SEL_OUT_SEL_MASK)
                         << SPWM_GRP_LINE_SEL_OUT_SEL_LSB;

    uint32_t compl_val = ((uint32_t)compl & SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_MASK)
                         << SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_LSB;

    return (out_val | compl_val);
}

/**
 * \brief   Reads the interrupt status of a SPWM group.
 *
 * \details Retrieves the enabled and active interrupts for a specific SPWM group.
 *          The effective status considers both the raw latched status and the interrupt mask.
 *
 * \param   id          SPWM instance ID.
 * \param   group_id    Group index to query.
 * \param   irq_status  Output pointer to store the active interrupt bits.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_get_interrupt_status(spwm_instance_en id, uint8_t group_id,
                                         uint32_t *irq_status)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM || !irq_status) {
        return SPWM_ERROR_PARAMETER;
    }

    /*
     * Read raw interrupt bits.
     *     INTR_STA : latched interrupt bits
     *     INTR_MASK: bit=0 means enabled, bit=1 means masked
     *
     * So the effective enabled-status = INTR_STA & ~INTR_MASK.
     */
    uint32_t status  = SPWM_GRP_INTR_STA(ctx->base, group_id);
    uint32_t mask    = SPWM_GRP_INTR_MASK(ctx->base, group_id);

    *irq_status = status & ~mask;

    return SPWM_OK;
}

/**
 * \brief   Enables a specific interrupt for a SPWM group.
 *
 * \details Clears any pending interrupt, unmasks the selected interrupt, and enables
 *          the corresponding NVIC line. Safe to call even if the interrupt was previously
 *          enabled or pending.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   intr      Interrupt to enable.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_enable_interrupt(spwm_instance_en id, uint8_t group_id,
                                     spwm_intr_en intr)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Clear any stale pending interrupt */
    SPWM_GRP_INTR_STA(ctx->base, group_id) = (1u << intr);

    /* Unmask this interrupt: bit=0 means enabled */
    SPWM_GRP_INTR_MASK(ctx->base, group_id) &= ~(1u << intr);

    /* Enable IRQ via arch layer (clears pending there) */
    irq_enable((unsigned int)ctx->grp_irq_list[group_id]);

    return SPWM_OK;
}

/**
 * \brief   Disables a specific interrupt for a SPWM group.
 *
 * \details Masks the given interrupt. If all interrupts for the group are masked,
 *          the corresponding NVIC line is disabled.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 * \param   intr      Interrupt to disable.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_disable_interrupt(spwm_instance_en id, uint8_t group_id,
                                      spwm_intr_en intr)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Mask this interrupt: bit=1 means disabled/ignored. */
    SPWM_GRP_INTR_MASK(ctx->base, group_id) |= (1u << intr);

    /* Disable NVIC only if all interrupts for this group are masked. */
    uint32_t mask_all = (1u << SPWM_INTR_TC) | (1u << SPWM_INTR_CC0_MATCH) |
                        (1u << SPWM_INTR_CC1_MATCH);

    uint32_t masked = SPWM_GRP_INTR_MASK(ctx->base, group_id) & mask_all;

    if (masked == mask_all) {
        irq_disable((unsigned int)ctx->grp_irq_list[group_id]);
    }

    return SPWM_OK;
}

/**
 * \brief   Clears specific interrupt status bits for a SPWM group.
 *
 * \details Writes '1' to the specified bits in the interrupt status register
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to clear.
 * \param   mask      Bitmask of interrupts to clear.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_clear_interrupt(spwm_instance_en id, uint8_t group_id,
                                    uint32_t mask)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Write 1 to clear interrupt status bit. */
    SPWM_GRP_INTR_STA(ctx->base, group_id) = mask;
    return SPWM_OK;
}

/**
 * \brief   Disables all interrupts for a SPWM group.
 *
 * \details Masks all hardware interrupt sources for the group and disables
 *          the corresponding NVIC line.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to configure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_disable_all_interrupts(spwm_instance_en id, uint8_t group_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Mask all hardware interrupt sources */
    uint32_t mask_all =
        (1u << SPWM_INTR_TC)        |
        (1u << SPWM_INTR_CC0_MATCH) |
        (1u << SPWM_INTR_CC1_MATCH);

    SPWM_GRP_INTR_MASK(ctx->base, group_id) |= mask_all;

    /* Disable NVIC for this group */
    irq_disable((unsigned int)ctx->grp_irq_list[group_id]);
    return SPWM_OK;
}

/**
 * \brief   Clears all interrupts for a SPWM group.
 *
 * \details Clears all possible latched interrupt status bits for the group.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  Group index to clear.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_clear_all_interrupts(spwm_instance_en id, uint8_t group_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Clear all possible interrupt status bits */
    uint32_t clear_all = (1u << SPWM_INTR_TC) | (1u << SPWM_INTR_CC0_MATCH) |
                         (1u << SPWM_INTR_CC1_MATCH);

    SPWM_GRP_INTR_STA(ctx->base, group_id) = clear_all;
    return SPWM_OK;
}

/**
 * \brief   Selects the output pin for a specific SPWM group.
 *
 * \details Configures which SPWM group drives a specific output pin and
 *          optionally selects its complementary output.
 *
 * \param   id        SPWM instance ID.
 * \param   group_id  SPWM group to route to the pin.
 * \param   pin       Output pin index (0–11).
 * \param   compl     Set true to use complementary output, false otherwise.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_output_select(spwm_instance_en id, uint8_t group_id,
                                        spwm_io_pin_en pin, bool compl)
{
    if (pin >= SPWM_IO_PIN_MAX || group_id >= SPWM_CONFIG_GROUP_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Register index: 6 pins per register */
    uint32_t reg_addr = SPWM_CTRL_REG_ADDR(pin);
    /* Read full register */
    uint32_t reg_val = SPWM_REG32_READ(reg_addr);
    /* OUT_SEL is 4 bits per pin */
    uint32_t sel_lsb = SPWM_OUTSEL_SHIFT(pin);

    /* Update Output Selection
       Clear old values & Set new group */
    reg_val = (reg_val & ~(SPWM_OUTSEL_MASK << sel_lsb)) |
              ((group_id & SPWM_OUTSEL_MASK) << sel_lsb);

    /* Update Complement */
    if (compl) {
        reg_val |= SPWM_COMPL_MASK(pin);
    } else {
        reg_val &= ~SPWM_COMPL_MASK(pin);
    }
    /* Write back */
    SPWM_REG32_WRITE(reg_addr, reg_val);
    return SPWM_OK;
}

spwm_status_en spwm_enable_desc_interrupt(spwm_instance_en id, uint8_t desc_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || desc_id >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Clear stale CMD_DONE for this descriptor only */
    SPWM_DSCCFG_STS(ctx->base, desc_id) =
        (SPWM_DSCCFG_STS_CMD_DONE_MASK << SPWM_DSCCFG_STS_CMD_DONE_LSB);

    /* Unmask CMD_DONE interrupt for this descriptor only */
    SPWM_DSCCFG_CTRL(ctx->base, desc_id) &=
        ~(SPWM_DSCCFG_CTRL_CMD_DONE_MASK_MASK << SPWM_DSCCFG_CTRL_CMD_DONE_MASK_LSB);

    /* Enable IRQ via arch layer (clears pending there) */
    irq_enable((unsigned int)ctx->desc_irq_list[desc_id]);
    return SPWM_OK;
}

spwm_status_en spwm_disable_desc_interrupt(spwm_instance_en id, uint8_t desc_id)
{
    uint32_t reg;

    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || desc_id >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Clear any pending CMD_DONE status */
    SPWM_DSCCFG_STS(ctx->base, desc_id) =
        (SPWM_DSCCFG_STS_CMD_DONE_MASK << SPWM_DSCCFG_STS_CMD_DONE_LSB);

    /* Mask future completions */
    reg = SPWM_DSCCFG_CTRL(ctx->base, desc_id);
    reg |= (SPWM_DSCCFG_CTRL_CMD_DONE_MASK_MASK << SPWM_DSCCFG_CTRL_CMD_DONE_MASK_LSB);
    SPWM_DSCCFG_CTRL(ctx->base, desc_id) = reg;

    return SPWM_OK;
}

spwm_status_en spwm_clear_desc_interrupt(spwm_instance_en id, uint8_t desc_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || desc_id >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return SPWM_ERROR_PARAMETER;
    }

    /* Clear CMD_DONE interrupt status */
    SPWM_DSCCFG_STS(ctx->base, desc_id) =
        SPWM_REG_FIELD_SET(DSCCFG_STS, CMD_DONE, 1U);
    return SPWM_OK;
}
/**
 * \brief       Checks whether a descriptor interrupt has completed.
 *
 * \details     Returns the status of the CMD_DONE interrupt for the specified
 *              descriptor instance of an SPWM device.
 *
 * \param id    SPWM instance identifier.
 * \param desc_id Descriptor instance index.
 *
 * \return      true if the descriptor CMD_DONE interrupt is set,
 *              false otherwise.
 */
__STATIC_INLINE bool
spwm_is_desc_interrupt_done(spwm_instance_en id, uint8_t desc_id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || desc_id >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return false;
    }

    return SPWM_REG_GET_FIELD(DSCCFG_STS,
                              SPWM_DSCCFG_STS(ctx->base, desc_id),
                              CMD_DONE);
}

/**
 * \brief   Registers a callback function for SPWM group interrupts.
 *
 * \details The callback will be invoked whenever an unmasked group interrupt
 *          occurs. User context is passed back to the callback.
 *
 * \param   id        SPWM instance ID.
 * \param   cb        Pointer to callback function.
 * \param   grp_ctx  User-defined context passed to the callback.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_status_en spwm_register_callback(spwm_instance_en id, spwm_isr_cb_t cb,
                                      void *grp_ctx)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_ERROR_PARAMETER;
    }

    ctx->grp_cb = cb;
    ctx->grp_ctx = grp_ctx;
    return SPWM_OK;
}

/**
 * \brief       Registers a descriptor completion callback for an SPWM instance.
 *
 * \details     Registers a user callback function that is invoked when a
 *              descriptor instance completes execution or reports an error.
 *
 * \param id    SPWM instance identifier.
 * \param cb    Descriptor ISR callback function.
 * \param param User-defined context pointer passed to the callback.
 *
 * \return      Status code indicating success or failure.
 */
spwm_status_en spwm_register_desc_callback(spwm_instance_en id,
                                           spwm_desc_isr_cb_t cb,
                                           void *param)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_ERROR_PARAMETER;
    }

    ctx->desc_cb  = cb;
    ctx->desc_ctx = param;
    return SPWM_OK;
}

/**
 * \brief   Common SPWM IRQ handler.
 *
 * \details Handles both group-level and descriptor-level interrupts for a
 *          specific SPWM instance. Invokes registered callbacks for each
 *          pending interrupt.
 *
 * \param   id  SPWM instance ID.
 */
ISR_CODE void spwm_irq_handler(spwm_instance_en id)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    spwm_dsc_chain_status_t status;
    spwm_dsc_chain_t *chain = NULL;
    if (!ctx) {
        return;
    }

    /* Group Interrupts */
    for (uint8_t group_id = 0; group_id < SPWM_CONFIG_GROUP_INSTANCE_NUM; group_id++)
    {
        uint32_t status  = SPWM_GRP_INTR_STA(ctx->base, group_id);
        uint32_t mask    = SPWM_GRP_INTR_MASK(ctx->base, group_id);

        if (status != 0u) {
            /* pending = status bits that are NOT masked */
            uint32_t pending = status & ~mask;   /* 1 in MASK => ignored */

            /* Always clear all status bits that are set to avoid storms */
            SPWM_GRP_INTR_STA(ctx->base, group_id) = status;

            if (pending != 0u && ctx->grp_cb != NULL) {
                /* Callback executed */
                ctx->grp_cb(id, pending, ctx->grp_ctx);
            }
        }
    }

    /* Descriptor Interrupts */
    for (uint8_t desc_id = 0; desc_id < SPWM_CONFIG_DESC_INSTANCE_NUM; desc_id++) {
        spwm_dsc_chain_get_status(id, chain, desc_id, &status);
        if (status.irq_pending) {
            /* Clear descriptor interrupt */
            spwm_clear_desc_interrupt(id, desc_id);
            if (ctx->desc_cb != NULL) {
                /* Callback executed */
                ctx->desc_cb(id, desc_id, ctx->desc_ctx);
            }
        }
    }
}

/**
 * \brief   Allocates memory for a SPWM descriptor.
 *
 * \details Allocates a contiguous block of descriptor memory of the requested
 *          size (rounded up to 4 bytes) and returns a handle to the block.
 *          Fails if the requested size exceeds the available memory or if no
 *          free descriptor slots remain.
 *
 * \param   size_bytes  Number of bytes requested for allocation.
 * \param   handle      Output pointer to receive the descriptor handle.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_mem_alloc(size_t size_bytes, uint16_t *handle)
{
    if (!handle) {
        return SPWM_DSC_ERROR_NULL;
    }

    /* 4-byte align */
    size_bytes = (size_bytes + 3u) & ~3u;

    if (size_bytes == 0u || size_bytes > DESC_BLOCK_SIZE) {
        return SPWM_DSC_ERROR_RANGE;
    }

    for (uint32_t i = 0; i < SPWM_CONFIG_DESC_INSTANCE_NUM; i++)
    {
        if (!g_desc_blocks[i].used) {
            g_desc_blocks[i].used = true;
            g_desc_blocks[i].size = (uint16_t)size_bytes;

            *handle = (uint16_t)i;

            return SPWM_DSC_OK;
        }
    }

    return SPWM_DSC_ERROR_NOSPACE;
}

/**
 * \brief   Frees a previously allocated SPWM descriptor memory block.
 *
 * \details Marks the descriptor identified by the handle as unused, allowing
 *          its memory to be reallocated by future calls. Does nothing if the
 *          handle is invalid or the block is already free.
 *
 * \param   handle  Descriptor handle to free.
 */
void spwm_dsc_mem_free(uint16_t handle)
{
    if (handle < SPWM_CONFIG_DESC_INSTANCE_NUM && g_desc_blocks[handle].used) {
        g_desc_blocks[handle].used = false;
        g_desc_blocks[handle].size = 0;
    }
}

/**
 * \brief       Initializes a descriptor chain using a descriptor memory handle.
 *
 * \details     Associates the descriptor chain with descriptor SRAM allocated
 *              using a memory handle and prepares it for descriptor insertion.
 *
 * \param id    SPWM instance identifier.
 * \param chain Pointer to the descriptor chain structure to initialize.
 * \param handle Descriptor memory handle obtained from descriptor memory allocation.
 *
 * \return      Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_init_for_handle(spwm_instance_en id,
                                                  spwm_dsc_chain_t *chain,
                                                  uint16_t handle)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !chain) {
        return SPWM_DSC_ERROR_NULL;
    }

    if (handle >= SPWM_CONFIG_DESC_INSTANCE_NUM || !g_desc_blocks[handle].used) {
        return SPWM_DSC_ERROR_RANGE;
    }

    uint32_t start_offset = g_desc_blocks[handle].base;
    uint32_t block_size   = g_desc_blocks[handle].size;

    return spwm_dsc_chain_init(id, chain, start_offset, block_size);
}

/**
 * \brief   Creates a new SPWM descriptor chain.
 *
 * \details Allocates and zero-initializes a descriptor chain structure.
 *
 * \return  Pointer to the newly allocated chain, or NULL if allocation fails.
 */
spwm_dsc_chain_t *spwm_dsc_chain_create(void)
{
    struct spwm_dsc_chain *chain = (struct spwm_dsc_chain *)malloc(sizeof(struct spwm_dsc_chain));
    if (!chain) {
        return NULL;
    }

    memset(chain, 0, sizeof(*chain));
    return (spwm_dsc_chain_t *)chain;

}

/**
 * \brief   Destroys a SPWM descriptor chain.
 *
 * \details Frees the memory associated with a descriptor chain. Does nothing
 *          if the pointer is NULL.
 *
 * \param   chain  Pointer to the descriptor chain to destroy.
 */
void spwm_dsc_chain_destroy(spwm_dsc_chain_t *chain)
{
    if (chain) {
        free(chain);
    }
}

/**
 * \brief   Initializes a SPWM descriptor chain for a specific SPWM instance.
 *
 * \details Sets up the chain to start writing descriptor entries at the
 *          specified memory offset. Validates alignment and memory range.
 *
 * \param   id                  SPWM instance.
 * \param   chain               Descriptor chain to initialize.
 * \param   start_offset_bytes  Starting offset within SPWM descriptor memory.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_init(spwm_instance_en id, spwm_dsc_chain_t *chain,
                                     uint32_t start_offset_bytes, uint32_t block_size_bytes)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !chain) {
        return SPWM_DSC_ERROR_NULL;
    }

    if ((start_offset_bytes & 0x3u) != 0u) {
        return SPWM_DSC_ERROR_RANGE;
    }

    if (start_offset_bytes >= SPWM_CONFIG_DESC_MEM_SIZE) {
        return SPWM_DSC_ERROR_NOSPACE;
    }

    chain->dmem_base    = (uintptr_t)&ctx->base->MEM[0];
    chain->dmem_size    = SPWM_CONFIG_DESC_MEM_SIZE;
    chain->start_offset = start_offset_bytes;
    chain->write_offset = start_offset_bytes;

    /* Limit to this block only; clamp to global MEM size */
    uint32_t limit = start_offset_bytes + block_size_bytes;
    if (limit > SPWM_CONFIG_DESC_MEM_SIZE) {
        limit = SPWM_CONFIG_DESC_MEM_SIZE;
    }

    chain->limit_offset = limit;

    return SPWM_DSC_OK;
}

static inline uint32_t spwm_cfg_hdr_build(uint32_t reg, uint32_t num, uint32_t last)
{
    return (((reg << SPWM_CFG_HDR_REG_OFFSET_SHIFT)
             & SPWM_CFG_HDR_REG_OFFSET_MASK) |
            ((num << SPWM_CFG_HDR_NUM_VAL_SHIFT)
             & SPWM_CFG_HDR_NUM_VAL_MASK) |
            ((SPWM_DSC_ID_CFG << SPWM_CFG_HDR_DESC_ID_SHIFT)
             & SPWM_CFG_HDR_DESC_ID_MASK) |
            ((last & 0x1u) << SPWM_CFG_HDR_LAST_SHIFT));
}

static inline uint32_t spwm_syn_hdr_build(uint32_t sem_mask, uint32_t sem_grp, uint32_t op,
                                          uint32_t last)
{
    return (((sem_mask << SPWM_SYN_HDR_SEM_MASK_SHIFT)
             & SPWM_SYN_HDR_SEM_MASK_MASK) |
            ((sem_grp << SPWM_SYN_HDR_SEM_GRP_SHIFT)
             & SPWM_SYN_HDR_SEM_GRP_MASK) |
            ((op << SPWM_SYN_HDR_OP_SHIFT)
             & SPWM_SYN_HDR_OP_MASK) |
            ((SPWM_DSC_ID_SYN << SPWM_SYN_HDR_DESC_ID_SHIFT)
             & SPWM_SYN_HDR_DESC_ID_MASK) |
            ((last & 0x1u) << SPWM_SYN_HDR_LAST_SHIFT));
}

/**
 * \brief   Adds a synchronization descriptor to the chain.
 *
 * \details Writes a descriptor that performs a semaphore-based synchronization
 *          operation on one or more SPWM groups.
 *
 * \param   chain         Descriptor chain to append to.
 * \param   opcode        Synchronization operation code.
 * \param   group         Semaphore group to affect.
 * \param   counter_mask  Mask of counters/semaphores to include in the operation.
 * \param   last          True if this is the last descriptor in the chain.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_add_cfg(spwm_dsc_chain_t *chain, uint8_t group_id,
                                          spwm_dsc_reg_id_en reg_id, const uint32_t *values,
                                          uint32_t num_values, bool last)
{
    if (!chain || !values) {
        return SPWM_DSC_ERROR_NULL;
    }

    if (num_values == 0u || num_values > 0xFFF) {
        return SPWM_DSC_ERROR_RANGE;
    }

     /* Translate symbolic register ID to actual hardware offset */
    uint32_t reg_offset;
    switch (reg_id) {
        case SPWM_DSC_REG_CTRL:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, CTRL);
            break;
        case SPWM_DSC_REG_CC0:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, CC0);
            break;
        case SPWM_DSC_REG_CC1:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, CC1);
            break;
        case SPWM_DSC_REG_PERIOD:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, PERIOD);
            break;
        case SPWM_DSC_REG_CC0_BUFF:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, CC0_BUFF);
            break;
        case SPWM_DSC_REG_CC1_BUFF:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, CC1_BUFF);
            break;
        case SPWM_DSC_REG_PERIOD_BUFF:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, PERIOD_BUFF);
            break;
        case SPWM_DSC_REG_LINE_SEL:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, LINE_SEL);
            break;
        case SPWM_DSC_REG_LINE_SEL_BUFF:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, LINE_SEL_BUFF);
            break;
        case SPWM_DSC_REG_TR_CMD:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, TR_CMD);
            break;
        case SPWM_DSC_REG_INTR_STA:
            reg_offset = SPWM_GROUP_REG_OFFSET(group_id, INTR_STA);
            break;
        default:
            return SPWM_DSC_ERROR_RANGE;
    }

    if ((reg_offset & 0x3u) != 0u) {
        return SPWM_DSC_ERROR_RANGE;
    }

    uint32_t bytes_needed = sizeof(uint32_t) * (1u + num_values);

    if ((chain->write_offset + bytes_needed) > chain->limit_offset) {
        return SPWM_DSC_ERROR_NOSPACE;
    }

    uint32_t *desc = (uint32_t *)(chain->dmem_base + chain->write_offset);

    /* Build header manually with explicit bit positions
     * Bits [15:0]: reg_start_offset
     * Bits [27:16]: reg_count
     * Bits [30:28]: desc_id = 0x1
     * Bit  [31]: last_cmd */
    uint32_t header = SPWM_CFG_HDR_BUILD(reg_offset, num_values, last);

    desc[0] = header;
    for (uint32_t i = 0; i < num_values; i++)
    {
        desc[1 + i] = values[i];
    }

    chain->write_offset += bytes_needed;
    return SPWM_DSC_OK;
}

/**
 * \brief       Adds a synchronization (SYN) descriptor to the descriptor chain.
 *
 * \details     Appends a descriptor that performs a semaphore-based
 *              synchronization operation for SPWM counters, enabling
 *              coordination between descriptor execution and hardware events.
 *
 * \param chain         Descriptor chain to append to.
 * \param opcode        Synchronization operation to perform.
 * \param group         Semaphore group index.
 * \param counter_mask  Bitmask selecting participating counters.
 * \param last          Indicates whether this is the last descriptor in the chain.
 *
 * \return      Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_add_syn(spwm_dsc_chain_t *chain,
                                          spwm_dsc_syn_op_en opcode, uint8_t group,
                                          uint32_t counter_mask, bool last)
{
    if (!chain) {
        return SPWM_DSC_ERROR_NULL;
    }

    /* Validate inputs */
    if (counter_mask == 0u || group > 1u || (uint32_t)opcode > 0xF) {
        return SPWM_DSC_ERROR_RANGE;
    }

    uint32_t bytes_needed = sizeof(uint32_t);

    if ((chain->write_offset + bytes_needed) > chain->limit_offset) {
        return SPWM_DSC_ERROR_NOSPACE;
    }

    uint32_t *desc = (uint32_t *)(chain->dmem_base + chain->write_offset);

    /* Build SYN descriptor header manually with explicit bit positions
     * Bit layout from spwm_syn_desc_t:
     *   [15:0]  = semaphore_mask
     *   [16]    = semaphore_group
     *   [23:17] = reserved
     *   [27:24] = operation (4 bits)
     *   [30:28] = desc_id (0x6 for SYN)
     *   [31]    = last_cmd
     */
    uint32_t header = SPWM_SYN_HDR_BUILD(counter_mask, group, opcode, last);

    desc[0] = header;

    chain->write_offset += bytes_needed;

    return SPWM_DSC_OK;
}

/**
 * \brief   Adds a "next" descriptor to a SPWM descriptor chain.
 *
 * \details Writes a descriptor that jumps to another descriptor in memory,
 *          enabling chaining of non-contiguous descriptor blocks.
 *
 * \param   chain                Descriptor chain to append to.
 * \param   target_offset_bytes  Memory offset of the target descriptor.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_add_nxt(spwm_dsc_chain_t *chain,
                                          uint32_t target_offset_bytes)
{
    if (!chain) {
        return SPWM_DSC_ERROR_NULL;
    }

    if ((target_offset_bytes & 0x3u) != 0u || target_offset_bytes >= SPWM_CONFIG_DESC_MEM_SIZE) {
        return SPWM_DSC_ERROR_RANGE;
    }

    uint32_t bytes_needed = sizeof(spwm_nxt_desc_t);

    if ((chain->write_offset + bytes_needed) > chain->limit_offset)
    {
        return SPWM_DSC_ERROR_NOSPACE;
    }

    spwm_nxt_desc_t *d = (spwm_nxt_desc_t *)(chain->dmem_base + chain->write_offset);

    d->header.raw = 0u;
    d->header.field.next_desc_offset = target_offset_bytes;
    d->header.field.desc_id          = SPWM_DSC_ID_NXT;
    d->header.field.last_cmd         = 0u;  /* NXT usually not last */

    chain->write_offset += bytes_needed;

    return SPWM_DSC_OK;
}

/**
 * \brief   Starts execution of a SPWM descriptor chain on a specific instance.
 *
 * \details Programs the descriptor base address, optionally enables interrupts,
 *          and issues the CMD_REQ to begin execution. Returns an error if
 *          the descriptor engine is busy.
 *
 * \param   id                 SPWM instance.
 * \param   chain              Pointer to the descriptor chain to start.
 * \param   instance           Descriptor engine instance ID.
 * \param   enable_interrupt   Enable or disable completion interrupt.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_start(spwm_instance_en id, const spwm_dsc_chain_t *chain,
                                        uint8_t desc_id, bool enable_interrupt)
{
    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx || !chain) {
        return SPWM_DSC_ERROR_NULL;
    }

    if (desc_id >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return SPWM_DSC_ERROR_RANGE;
    }

    /* Check if descriptor is idle */
    uint32_t sts = SPWM_DSCCFG_STS(ctx->base, desc_id);
    uint32_t idle = (sts >> SPWM_DSCCFG_STS_IDLE_LSB) & 0x1u;
    if (!idle) {
        return SPWM_DSC_ERROR_BUSY;
    }

    SPWM_DSCCFG_BASE(ctx->base, desc_id) =
        (chain->start_offset & SPWM_DSCCFG_BASE_DSCMEM_ADDR_MASK);

    if (enable_interrupt) {
        spwm_enable_desc_interrupt(id, desc_id);
    } else {
        spwm_disable_desc_interrupt(id, desc_id);
    }

    uint32_t ctrl = SPWM_DSCCFG_CTRL(ctx->base, desc_id);
    ctrl |= (1u << SPWM_DSCCFG_CTRL_CMD_REQ_LSB);
    SPWM_DSCCFG_CTRL(ctx->base, desc_id) = ctrl;

    /* Poll for CMD_REQ to be cleared */
    for (uint32_t waited = 0; waited < TIMEOUT_US;
         waited += SPWM_POLL_STEP_US) {

        ctrl = SPWM_DSCCFG_CTRL(ctx->base, desc_id);

        if (!(ctrl & (1u << SPWM_DSCCFG_CTRL_CMD_REQ_LSB))) {
            return SPWM_DSC_OK;
        }

        vTaskDelayUs(SPWM_POLL_STEP_US);
    }

    return SPWM_DSC_ERROR_BUSY;
}

/**
 * \brief   Gets the status of a running SPWM descriptor chain instance.
 *
 * \details Fills a status structure with information about whether the chain
 *          is running, done, has errors, and interrupt status.
 *
 * \param   id       SPWM instance.
 * \param   chain    Pointer to the descriptor chain (currently unused).
 * \param   instance Descriptor engine instance ID.
 * \param   status   Pointer to a structure to receive the status.
 *
 * \return  Status code indicating success or the reason for failure.
 */
spwm_dsc_status_en spwm_dsc_chain_get_status(spwm_instance_en id, const spwm_dsc_chain_t *chain,
                                           uint8_t instance, spwm_dsc_chain_status_t *status)
{
    (void)chain;

    if (!status) {
        return SPWM_DSC_ERROR_NULL;
    }
    if (instance >= SPWM_CONFIG_DESC_INSTANCE_NUM) {
        return SPWM_DSC_ERROR_RANGE;
    }

    spwm_ctx_t *ctx = get_spwm_ctx(id);
    if (!ctx) {
        return SPWM_DSC_ERROR_INVALID;
    }
    uint32_t sts  = SPWM_DSCCFG_STS(ctx->base, instance);
    uint32_t ctrl = SPWM_DSCCFG_CTRL(ctx->base, instance);

    status->running     = !SPWM_REG_GET_FIELD(DSCCFG_STS, sts, IDLE);
    status->done        = SPWM_REG_GET_FIELD(DSCCFG_STS, sts, CMD_DONE);
    status->error       = 0; /* No HW error flag exposed */
    status->irq_enabled = !SPWM_REG_GET_FIELD(DSCCFG_CTRL, ctrl, CMD_DONE_MASK);
    status->irq_pending = spwm_is_desc_interrupt_done(id, instance);;

    return SPWM_DSC_OK;
}
