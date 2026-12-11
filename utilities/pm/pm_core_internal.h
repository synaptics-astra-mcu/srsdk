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
* \file    pm_core_internal.h
*
* \brief   This file contains internal PM Core declarations.
*
*/

#ifndef PM_CORE_INTERNAL_H
#define PM_CORE_INTERNAL_H

#include <FreeRTOS.h>
#include "pm_core.h"
#include "pm_domain.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Enumerations
*******************************************************************************/

/**
* \brief Internal MCU low-power states used by PM Core mapping.
*/
typedef enum {
    MCU_PM_ACTIVE,
    MCU_PM_ACTIVE_SLEEP,
    MCU_PM_DS_FRET,
    MCU_PM_DS_MRET,
    MCU_PM_DS_STANDBY,
} mcu_pm_state_t;

/**
* \brief Internal SoC PM states used by PM Core sequencing.
*/
typedef enum {
    SOC_PM_ACTIVE               = 0,
    SOC_PM_ACTIVE_SLEEP,
    SOC_PM_NORMALSTANDBY,
    SOC_PM_LOWPOWERSTANDBY,
    SOC_PM_SUSPEND,
    SOC_PM_MCU_ACTIVE_ASOC_SUSPEND,
    SOC_PM_MCU_ACTIVE_ASOC_OFF,
    SOC_PM_DYNAMIC,
    SOC_PM_STATE_COUNT,
} pm_core_state_t;

/**
* \brief Internal wakeup source descriptor used by PM Core wakeup table.
*/
typedef struct {
    pm_wakeup_event_e src;
    bool              polarity;
    uint32_t          timeout_ticks;
} pm_core_wakeup_src_t;

typedef struct {
    pm_core_state_t      sys;
    board_pm_state_t     board;
    asoc_domain_state_t  domain;
    mcu_pm_state_t       mcu;
    const char          *name;
} pm_core_map_entry_t;

typedef struct {
    bool                 valid;
    pm_core_wakeup_src_t cfg;
} pm_core_wakeup_entry_t;

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/

/**
* \brief Get PM Core internal SoC state.
*
* \return Current internal SoC PM state.
*/
pm_core_state_t pm_core_get_current_state(void);

/**
* \brief Configure PM Core dynamic mapping state.
*
* \param board
* Board domain target state.
*
* \param domain
* ASOC domain target state.
*
* \param mcu
* MCU domain target state.
*/
void pm_core_set_dynamic_state(board_pm_state_t board,
                               asoc_domain_state_t domain,
                               mcu_pm_state_t mcu);

pm_core_map_entry_t *pm_core_get_current_entry_mutable(void);

const pm_core_map_entry_t *pm_core_get_entry(pm_core_state_t state);

extern pm_core_state_t s_current_state;
extern pm_core_wakeup_entry_t s_wakeup_table[(uint32_t)PM_WAKEUP_COUNT];
extern pm_core_map_entry_t s_dynamic_entry;

#ifdef __cplusplus
}
#endif

#endif /* PM_CORE_INTERNAL_H */
