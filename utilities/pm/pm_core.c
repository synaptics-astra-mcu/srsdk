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
* \file    pm_core.c
*
* \brief   This file contains API and local functions for PM Core.
*
*/

#include "pm_core_internal.h"
#include "pm_domain.h"
#include "pm_runtime.h"
#include "pm_wakeup.h"
#include "logger.h"
#include "secure_definition.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

#define PM_CORE_MAX_WAKEUP_SRCS  ((uint32_t)PM_WAKEUP_COUNT)

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

pm_core_state_t s_current_state = SOC_PM_ACTIVE;
static pm_sleep_state_t s_configured_sleep_state = PM_SLEEP_STATE_IDLE;
pm_core_wakeup_entry_t s_wakeup_table[PM_CORE_MAX_WAKEUP_SRCS];
static bool s_initialized = false;
static uint32_t s_suspend_count;
static uint32_t s_resume_count;
static uint32_t s_suspend_fail_count;
static bool s_asoc_powered_on = false;
static pm_wakeup_status_t s_last_wakeup = {
    .valid = false,
    .source = PM_WAKEUP_COUNT,
    .flags = 0U,
};

/**
* \brief State-to-domain mapping table.
*
* Table order must match pm_core_state_t values.
*/
static const pm_core_map_entry_t s_pm_map[SOC_PM_STATE_COUNT] = {
    [SOC_PM_ACTIVE] = {
        .sys   = SOC_PM_ACTIVE,
        .board = BOARD_PM_ACTIVE,
        .domain  = DOMAIN_PM_ACTIVE,
        .mcu   = MCU_PM_ACTIVE,
        .name  = "ACTIVE",
    },
    [SOC_PM_ACTIVE_SLEEP] = {
        .sys   = SOC_PM_ACTIVE_SLEEP,
        .board = BOARD_PM_ACTIVE,
        .domain  = DOMAIN_PM_ACTIVE,
        .mcu   = MCU_PM_ACTIVE_SLEEP,
        .name  = "ACTIVE_SLEEP",
    },
    [SOC_PM_NORMALSTANDBY] = {
        .sys   = SOC_PM_NORMALSTANDBY,
        .board = BOARD_PM_DDR_RETAIN,
        .domain  = DOMAIN_PM_POWEROFF,
        .mcu   = MCU_PM_DS_FRET,
        .name  = "NORMALSTANDBY",
    },
    [SOC_PM_LOWPOWERSTANDBY] = {
        .sys   = SOC_PM_LOWPOWERSTANDBY,
        .board = BOARD_PM_POWEROFF,
        .domain  = DOMAIN_PM_POWEROFF,
        .mcu   = MCU_PM_DS_FRET,
        .name  = "LOWPOWERSTANDBY",
    },
    [SOC_PM_SUSPEND] = {
        .sys   = SOC_PM_SUSPEND,
        .board = BOARD_PM_SUSPEND,
        .domain  = DOMAIN_PM_SUSPEND,
        .mcu   = MCU_PM_DS_FRET,
        .name  = "SUSPEND",
    },
    [SOC_PM_MCU_ACTIVE_ASOC_SUSPEND] = {
        .sys   = SOC_PM_MCU_ACTIVE_ASOC_SUSPEND,
        .board = BOARD_PM_SUSPEND,
        .domain  = DOMAIN_PM_SUSPEND,
        .mcu   = MCU_PM_ACTIVE,
        .name  = "MCU_ACTIVE_ASOC_SUSPEND",
    },
    [SOC_PM_MCU_ACTIVE_ASOC_OFF] = {
        .sys   = SOC_PM_MCU_ACTIVE_ASOC_OFF,
        .board = BOARD_PM_POWEROFF,
        .domain  = DOMAIN_PM_POWEROFF,
        .mcu   = MCU_PM_ACTIVE,
        .name  = "MCU_ACTIVE_ASOC_OFF",
    },
};

/**
* \brief Mutable state mapping entry used for SOC_PM_DYNAMIC.
*/
pm_core_map_entry_t s_dynamic_entry = {
    .sys   = SOC_PM_DYNAMIC,
    .board = BOARD_PM_ACTIVE,
    .domain  = DOMAIN_PM_ACTIVE,
    .mcu   = MCU_PM_ACTIVE,
    .name  = "DYNAMIC",
};

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
* \brief Save wakeup flags from MCU wake callback context.
*
* \param flags
* Raw wakeup cause bitfield captured from hardware.
*/
static void pm_core_set_wakeup_flags(uint32_t flags)
{
    s_last_wakeup.flags = flags;
    s_last_wakeup.valid = true;
    s_last_wakeup.source = PM_WAKEUP_COUNT;

    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        if (s_wakeup_table[i].valid && ((flags & (1UL << i)) != 0U)) {
            s_last_wakeup.source = (pm_wakeup_event_e)i;
            break;
        }
    }
}

/**
* \brief Internal MCU wakeup callback registered by PM Core init.
*
* \param wakeup_flags
* Wakeup cause bitfield reported by MCU low-power domain.
*/
static void pm_mcu_wakeup_handler(uint32_t wakeup_flags)
{
    pm_core_set_wakeup_flags(wakeup_flags);
}

/**
* \brief Clear all internal wakeup source registrations.
*/
static void pm_core_wakeup_clear_all(void)
{
    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        s_wakeup_table[i].valid = false;
    }
    LOG_DEBUG(LOG_MOD_SYSTEM, "soc_pm: all wakeup sources cleared\n");
}

/**
* \brief Add or update one internal wakeup source entry.
*
* \param src
* Wakeup source descriptor.
*
* \return 0 on success, -1 on invalid argument.
*/
static int32_t pm_core_wakeup_add(const pm_core_wakeup_src_t *src)
{
    if (src == NULL || (uint32_t)src->src >= PM_CORE_MAX_WAKEUP_SRCS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_core_wakeup_add: invalid src\n");
        return -1;
    }
    s_wakeup_table[src->src].cfg   = *src;
    s_wakeup_table[src->src].valid = true;
    LOG_DEBUG(LOG_MOD_SYSTEM, "soc_pm: wakeup add src=%d pol=%d ticks=%u\n",
              (int)src->src, (int)src->polarity, src->timeout_ticks);
    return 0;
}

/**
* \brief Get map entry for a given internal PM state.
*
* \param state
* Internal PM state.
*
* \return Mapping entry pointer or NULL for invalid state.
*/
pm_core_map_entry_t *pm_core_get_current_entry_mutable(void)
{
    if (s_current_state == SOC_PM_DYNAMIC) {
        return &s_dynamic_entry;
    }
    return NULL;
}

const pm_core_map_entry_t *pm_core_get_entry(pm_core_state_t state)
{
    if (state == SOC_PM_DYNAMIC) {
        return &s_dynamic_entry;
    }
    if ((uint32_t)state < (uint32_t)SOC_PM_STATE_COUNT) {
        return &s_pm_map[state];
    }
    return NULL;
}

/**
* \brief Resolve public sleep state to internal PM mapping target.
*
* \param sleep_state
* Public PM sleep state.
*
* \param target
* Output internal PM state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
static pm_status_t pm_core_resolve_target_state(pm_sleep_state_t sleep_state,
                                                pm_core_state_t *target)
{
    if (target == NULL) {
        return PM_STATUS_INVALID_ARG;
    }

    switch (sleep_state) {
    case PM_SLEEP_STATE_IDLE:
        *target = SOC_PM_ACTIVE_SLEEP;
        break;
    case PM_SLEEP_STATE_STANDBY:
        if (pm_domain_get_sleep_mode() == MCU_PM_ACTIVE) {
            *target = SOC_PM_MCU_ACTIVE_ASOC_OFF;
        } else {
            *target = SOC_PM_NORMALSTANDBY;
        }
        break;
    case PM_SLEEP_STATE_SUSPEND:
        if (pm_domain_get_sleep_mode() == MCU_PM_ACTIVE) {
            *target = SOC_PM_MCU_ACTIVE_ASOC_SUSPEND;
        } else {
            *target = SOC_PM_SUSPEND;
        }
        break;
    case PM_SLEEP_STATE_OFF:
        if (pm_domain_get_sleep_mode() == MCU_PM_ACTIVE) {
            *target = SOC_PM_MCU_ACTIVE_ASOC_OFF;
        } else {
            *target = SOC_PM_LOWPOWERSTANDBY;
        }
        break;
    default:
        return PM_STATUS_INVALID_ARG;
    }

    return PM_STATUS_OK;
}

/**
* \brief Configure runtime dynamic mapping entry used by SOC_PM_DYNAMIC.
*
* \param board
* Board PM state.
*
* \param domain
* ASOC domain PM state.
*
* \param mcu
* MCU PM state.
*/
void pm_core_set_dynamic_state(board_pm_state_t board,
                               asoc_domain_state_t  domain,
                               mcu_pm_state_t   mcu)
{
    LOG_DEBUG(LOG_MOD_SYSTEM,
             "soc_pm: configure state : board=%d domain=%d mcu=%d\n",
             (int)board, (int)domain, (int)mcu);
    s_dynamic_entry.board = board;
    s_dynamic_entry.domain  = domain;
    s_dynamic_entry.mcu   = mcu;
}

/**
* \brief Get current internal PM core state.
*
* \return Current internal SoC PM state.
*/
pm_core_state_t pm_core_get_current_state(void)
{
    return s_current_state;
}

/**
* \brief Get current public PM sleep state.
*
* \return Current configured PM sleep state.
*/
pm_sleep_state_t pm_core_get_state(void)
{
    return s_configured_sleep_state;
}

void pm_core_set_asoc_powered_on(bool asoc_powered_on)
{
    s_asoc_powered_on = asoc_powered_on;
}

bool pm_core_get_asoc_powered_on(void)
{
    return s_asoc_powered_on;
}

/**
* \brief Initialize PM Core runtime and default wakeup configuration.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_init(void)
{
    pm_domain_register_wakeup_cb(pm_mcu_wakeup_handler);
    pm_domain_init(pm_domain_domain_self(), true);
    pm_runtime_register_all_devices();
    pm_register_domain_cb();
    pm_core_wakeup_clear_all();
    s_current_state = SOC_PM_ACTIVE;
    s_configured_sleep_state = PM_SLEEP_STATE_IDLE;
    s_last_wakeup.valid = false;
    s_last_wakeup.flags = 0U;
    s_last_wakeup.source = PM_WAKEUP_COUNT;
    s_suspend_count      = 0U;
    s_resume_count       = 0U;
    s_suspend_fail_count = 0U;

    if (pm_core_wakeup_add(&(pm_core_wakeup_src_t){
            .src = PM_WAKEUP_GPIO0,
            .polarity = true,
            .timeout_ticks = 0U,
        }) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_core_init: default wakeup setup failed\n");
        return PM_STATUS_ERROR;
    }

    if (pm_core_wakeup_add(&(pm_core_wakeup_src_t){
            .src = PM_WAKEUP_SLOWCLK_TIMER,
            .polarity = 0,
            .timeout_ticks = 0,
        }) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_core_init: default wakeup setup failed\n");
        return PM_STATUS_ERROR;
    }

    s_initialized = true;
    return PM_STATUS_OK;
}

/**
* \brief Public API to enter one PM sleep state.
*
* \param state
* Requested public PM sleep state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_suspend(pm_sleep_state_t state)
{
    pm_core_state_t target;
    const pm_core_map_entry_t *m;
    pm_status_t st;

    if (!s_initialized) {
        return PM_STATUS_NOT_INITIALIZED;
    }

    st = pm_core_resolve_target_state(state, &target);
    if (st != PM_STATUS_OK) {
        return st;
    }

    m = pm_core_get_entry(target);
    if (!m) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_core_suspend: invalid state %d\n", (int)target);
        return PM_STATUS_ERROR;
    }

    s_configured_sleep_state = state;
    s_current_state = target;

    st = pm_domain_enter(m->name, m->board, m->domain, m->mcu);
    if (st != PM_STATUS_OK) {
        s_suspend_fail_count++;
        return PM_STATUS_ERROR;
    }

    s_suspend_count++;
    return PM_STATUS_OK;
}

/**
* \brief Public API to resume from one PM sleep state.
*
* \param from_state
* Public PM sleep state from which resume is requested.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_resume(pm_sleep_state_t from_state)
{
    pm_core_state_t target;
    const pm_core_map_entry_t *m;
    pm_status_t st;

    if (!s_initialized) {
        return PM_STATUS_NOT_INITIALIZED;
    }

    st = pm_core_resolve_target_state(from_state, &target);
    if (st != PM_STATUS_OK) {
        return st;
    }

    m = pm_core_get_entry(target);
    if (!m) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_core_resume: invalid state %d\n", (int)target);
        return PM_STATUS_ERROR;
    }

    st = pm_domain_exit(m->name, m->board, m->domain);
    if (st != PM_STATUS_OK) {
        s_configured_sleep_state = PM_SLEEP_STATE_IDLE;
        s_suspend_fail_count++;
        return PM_STATUS_ERROR;
    }

    s_current_state = SOC_PM_ACTIVE;
    s_configured_sleep_state = PM_SLEEP_STATE_IDLE;
    s_resume_count++;
    return PM_STATUS_OK;
}

/**
* \brief Get total successful suspend count.
*
* \return Number of completed suspends.
*/
uint32_t pm_core_get_suspend_count(void)
{
    return s_suspend_count;
}

/**
* \brief Get total successful resume count.
*
* \return Number of completed resumes.
*/
uint32_t pm_core_get_resume_count(void)
{
    return s_resume_count;
}

/**
* \brief Get total suspend/resume failure count.
*
* \return Number of failed suspend or resume operations.
*/
uint32_t pm_core_get_suspend_fail_count(void)
{
    return s_suspend_fail_count;
}