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
* \file    pcsm.c
*
* \brief   This file contains API and local functions of the generic PCSM driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "pcsm.h"
#include "pcsm_regs.h"
#include "logger.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/* PCSM Context Structure */
typedef struct {
	const char *name;
	struct pcsm_regs *regs;
} pcsm_ctx_t;

/*****************************************************************************
*                           Macro definitions
******************************************************************************/

/* PCSM Context Instances - Defined in platform SOC files */
#define PCSM_CTX(id, NAME, PCSM_REG) \
    static pcsm_ctx_t ctx_##id = {                              \
        .name    = (NAME),         \
        .regs    = ((void*)PCSM_REG),                             \
    };
SOC_PCSM_LIST
#undef PCSM_CTX

/*****************************************************************************
*                             Variable definitions
******************************************************************************/

static pcsm_ctx_t *pcsm_ctx_map[PCSM_INSTANCE_COUNT] = {
    #define PCSM_CTX(id, NAME, PCSM_REG) (&ctx_##id),
    SOC_PCSM_LIST
    #undef PCSM_CTX
};


/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Retrieve PCSM context for an instance.
 *
 * \param[in] inst PCSM instance identifier.
 *
 * \return Pointer to instance context, or NULL if the instance is invalid.
 */
static pcsm_ctx_t *pcsm_get_ctx(pcsm_instance_en inst)
{
    if ((uint32_t)inst >= PCSM_INSTANCE_COUNT)
        return NULL;
    return pcsm_ctx_map[inst];
}


/**
 * \brief Set PCSM wakeup event mask and polarity.
 *
 * \param[in] id PCSM instance id.
 * \param[in] mask Wakeup event mask.
 * \param[in] pol Wakeup event polarity.
 *
 * \return 0 on success, negative error code on failure.
 */
int32_t pcsm_set_wakeup(pcsm_instance_en id, uint32_t mask, uint32_t pol)
{
	pcsm_ctx_t *pcsm = pcsm_get_ctx(id);

    if(!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

	/* Set wakeup mask and polarity */
	pcsm->regs->WAKE_MASK |= mask | (pol << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS);

    LOG_DEBUG(LOG_MOD_SYSTEM, "PCSM wake mask: 0x%08X ctrl %08X\n", pcsm->regs->WAKE_MASK, pcsm->regs->CTRL);
	return PCSM_OK;
}


/**
 * \brief Get PCSM wakeup event mask.
 *
 * \param[in] id PCSM instance id.
 * \param[out] mask Pointer to store wakeup event mask.
 *
 * \return 0 on success, negative error code on failure.
 */
int32_t pcsm_get_wakeup_mask(pcsm_instance_en id, uint32_t *mask)
{
	pcsm_ctx_t *pcsm = pcsm_get_ctx(id);

    if(!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

	if (!mask)
		return PCSM_ERR_INVALID_PARAM;

	*mask = pcsm->regs->WAKE_MASK;

	return PCSM_OK;
}

/**
 * \brief Clear PCSM wakeup event mask bits.
 *
 * \param[in] id PCSM instance id.
 * \param[in] mask Wakeup event mask bits to clear.
 *
 * \return 0 on success, negative error code on failure.
 */
int32_t pcsm_clear_wakeup_mask(pcsm_instance_en id, uint32_t mask)
{
	pcsm_ctx_t *pcsm = pcsm_get_ctx(id);

    if(!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

	/* Clear specified wakeup mask bits */
	pcsm->regs->WAKE_MASK &= ~mask & ~(mask << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS);

	LOG_DEBUG(LOG_MOD_SYSTEM, "[%s] cleared wakeup event mask 0x%08X\n", pcsm->name, mask);

	return PCSM_OK;
}


/**
 * \brief Check if the power domain controlled by PCSM is stable-on.
 *
 * \param[in] id PCSM instance id.
 *
 * \return 1 if stable-on, 0 if not, or negative error code on failure.
 */
int32_t is_power_domain_stable(pcsm_instance_en id)
{
    pcsm_ctx_t *pcsm = pcsm_get_ctx(id);
    uint32_t status_sts = 0;

    if(!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

/* SL2610 SOC doesn't support state_sts */
#if CONFIG_SOC_SL2610
    return PCSM_ERR_NOT_SUPPORTED;
#endif

    status_sts = pcsm->regs->state_sts;
    struct pcsm_reg_state_sts state_sts = *(struct pcsm_reg_state_sts *)&status_sts;

	return state_sts.pcsm_stable_on;
}

/**
 * \brief Get power state from PCSM.
 *
 * \param[in] id PCSM instance id.
 * \param[out] state Pointer to store the power state value.
 *
 * \return 0 on success, negative error code on failure.
 */
int32_t get_power_state(pcsm_instance_en id, uint32_t *state)
{
    pcsm_ctx_t *pcsm = pcsm_get_ctx(id);

    if(!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

    if (!state)
        return PCSM_ERR_INVALID_PARAM;

/* SL2610 SOC doesn't support get power state */
#if CONFIG_SOC_SL2610
    return PCSM_ERR_NOT_SUPPORTED;
#endif
    *state = pcsm->regs->state_sts;
	return PCSM_OK;
}

/**
 * \brief Configure PCSM CTRL register for a target DS power mode.
 *
 * Sets or clears SLEEP_DIS and DSLEEP_DIS based on the requested
 * deep-sleep target state:
 *
 *   PM_STATE_ON       -> SLEEP_DIS=1, DSLEEP_DIS=1  (no sleep transitions)
 *   PM_STATE_MEM_RET  -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *   PM_STATE_FULL_RET -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *   PM_STATE_STANDBY  -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *
 * \param[in] id PCSM instance id.
 * \param[in] ds_mode Target DS power mode (::power_state_e).
 *
 * \return 0 on success, negative error code on failure.
 */
int32_t pcsm_ctrl_config_ds_mode(pcsm_instance_en id, power_state_e ds_mode)
{
    pcsm_ctx_t *pcsm = pcsm_get_ctx(id);
    uint32_t sleep_dis, dsleep_dis;

    if (!pcsm) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid PCSM ID: %d\n", id);
        return PCSM_ERR_INVALID_PARAM;
    }

    switch (ds_mode) {
    case PM_STATE_ON:
        /* No sleep transitions allowed */
        sleep_dis  = 1U;
        dsleep_dis = 1U;
        break;

    case PM_STATE_MEM_RET:
    case PM_STATE_FULL_RET:
    case PM_STATE_STANDBY:
        /* Allow both sleep and deep-sleep */
        sleep_dis  = 0U;
        dsleep_dis = 0U;
        break;

    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "[%s] Unknown DS mode: %d\n", pcsm->name, ds_mode);
        return PCSM_ERR_INVALID_PARAM;
    }

    uint32_t ctrl = pcsm->regs->CTRL;
    if (sleep_dis)
        ctrl |=  PCSM_CTRL_SLEEP_DIS_Msk;
    else
        ctrl &= ~PCSM_CTRL_SLEEP_DIS_Msk;

    if (dsleep_dis)
        ctrl |=  PCSM_CTRL_DSLEEP_DIS_Msk;
    else
        ctrl &= ~PCSM_CTRL_DSLEEP_DIS_Msk;

    LOG_DEBUG(LOG_MOD_SYSTEM, "PCSM_CTRL update: 0x%X -> 0x%X\n", pcsm->regs->CTRL, ctrl);
    pcsm->regs->CTRL = ctrl;

    return PCSM_OK;
}
