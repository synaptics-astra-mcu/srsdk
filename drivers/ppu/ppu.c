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
* \file    ppu.c
*
* \brief   This file contains API and local functions of the generic PPU driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "ppu.h"
#include "logger.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/* PPU Context Structure */
typedef struct {
	const char *name;
	struct ppu_regs *regs;
} ppu_ctx_t;


/*****************************************************************************
*                           Macro definitions
******************************************************************************/

/* PPU Context Instances - Defined in platform SOC files */
#define PPU_CTX(id, NAME, PPU_REG) \
    static ppu_ctx_t ctx_##id = {                              \
        .name    = (NAME),         \
        .regs    = ((void*)PPU_REG),                             \
    };
SOC_PPU_LIST
#undef PPU_CTX


/*****************************************************************************
*                             Variable definitions
******************************************************************************/

static ppu_ctx_t *ppu_ctx_map[PPU_INSTANCE_COUNT] = {
    #define PPU_CTX(id, NAME, PPU_REG) (&ctx_##id),
    SOC_PPU_LIST
    #undef PPU_CTX
};

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Retrieve PPU context for an instance.
 *
 * \param[in] inst PPU instance identifier.
 *
 * \return Pointer to instance context, or NULL if the instance is invalid.
 */
static ppu_ctx_t *ppu_get_ctx(ppu_instance_en inst)
{
    if ((uint32_t)inst >= PPU_INSTANCE_COUNT)
        return NULL;
    return ppu_ctx_map[inst];
}


/**
 * \brief Set PPU power mode.
 *
 * \param[in] id PPU instance id.
 * \param[in] mode Power mode to set.
 *
 * \return 0 on success, negative value on failure.
 */
int32_t ppu_set_power_mode(ppu_instance_en id, power_state_e mode)
{
	ppu_ctx_t *ctx = ppu_get_ctx(id);
    if (ctx == NULL)
        return -1;

    uint32_t reg_val = ctx->regs->PPU_PWPR;
    SET_BIT(reg_val, mode, PPU_PWPR_DEF_PWR_POLICY_LSB, PPU_PWPR_DEF_PWR_POLICY_NBITS);
    LOG_DEBUG(LOG_MOD_SYSTEM, "PPU_PWPR update: 0x%X -> 0x%X\n", ctx->regs->PPU_PWPR, reg_val);
    ctx->regs->PPU_PWPR = reg_val;
	return 0;
}

/**
 * \brief Enable or disable dynamic transition.
 *
 * \param[in] id PPU instance id.
 * \param[in] enable true to enable, false to disable.
 *
 * \return 0 on success, negative value on failure.
 */
int32_t ppu_set_dynamic_transition(ppu_instance_en id, bool enable)
{
	ppu_ctx_t *ctx = ppu_get_ctx(id);
    if (ctx == NULL)
        return -1;

    uint32_t reg_val = ctx->regs->PPU_PWPR;
	SET_BIT(reg_val, enable, PPU_PWPR_DEF_PWR_DYN_EN_LSB, PPU_PWPR_DEF_PWR_DYN_EN_NBITS);
	ctx->regs->PPU_PWPR = reg_val;
	LOG_DEBUG(LOG_MOD_SYSTEM, "[%s] set dynamic transition to %d\n", ctx->name, enable);
	return 0;
}

