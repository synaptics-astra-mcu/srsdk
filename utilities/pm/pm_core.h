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
* \file    pm_core.h
*
* \brief   This file contains public API declarations for PM Core.
*
*/

#ifndef PM_CORE_H
#define PM_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_pm_core PM Core
* \ingroup  api_ref
* \{
*
* PM Core is the public power-management interface exposed to upper layers.
* It abstracts platform power transitions into high-level sleep states and
* owns the internal sequencing across board, ASOC, and MCU power domains.
*
*/

/**
* \brief PM Core return status.
*/
typedef enum {
    PM_STATUS_OK               = 0,
    PM_STATUS_ERROR            = -1,
    PM_STATUS_INVALID_ARG      = -2,
    PM_STATUS_NOT_INITIALIZED  = -3,
    PM_STATUS_NOT_SUPPORTED    = -4,
} pm_status_t;

/*******************************************************************************
*                              Enumerations
*******************************************************************************/

/**
* \brief Public sleep states supported by PM Core.
*/
typedef enum {
    PM_SLEEP_STATE_IDLE = 0,
    PM_SLEEP_STATE_STANDBY,
    PM_SLEEP_STATE_SUSPEND,
    PM_SLEEP_STATE_OFF,
} pm_sleep_state_t;

/**
* \brief Wakeup status captured by PM Core.
*/
typedef struct {
    bool             valid;
    pm_wakeup_event_e source;
    uint32_t         flags;
} pm_wakeup_status_t;

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/

/**
* \brief Initialize PM Core.
*
* Initializes PM Core runtime state, internal PM tasks/callbacks, and default
* wakeup source configuration required by the platform.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_init(void);

/**
* \brief Enter the requested low-power state.
*
* PM Core maps the public sleep state into internal domain states and performs
* the complete suspend sequencing.
*
* \param state
* Requested public sleep state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_suspend(pm_sleep_state_t  state);

/**
* \brief Get the currently configured PM sleep state.
*
* \return Current public PM sleep state.
*/
pm_sleep_state_t pm_core_get_state(void);

/**
* \brief Resume the system from the provided sleep state.
*
* PM Core maps the public sleep state into internal domain states and performs
* resume sequencing in hardware-safe order.
*
* \param from_state
* Sleep state from which resume is requested.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_core_resume(pm_sleep_state_t from_state);

/**
* \brief Set whether ASOC power should remain on during PM transitions.
*
* \param asoc_powered_on
* true keeps ASOC powered in low-power transitions, false allows power-off.
*/
void pm_core_set_asoc_powered_on(bool asoc_powered_on);

/**
* \brief Get whether ASOC power should remain on during PM transitions.
*
* \return true when ASOC should remain powered, false otherwise.
*/
bool pm_core_get_asoc_powered_on(void);

/**
* \brief Get total successful suspend count.
*
* \return Number of completed suspends.
*/
uint32_t pm_core_get_suspend_count(void);

/**
* \brief Get total successful resume count.
*
* \return Number of completed resumes.
*/
uint32_t pm_core_get_resume_count(void);

/**
* \brief Get total suspend/resume failure count.
*
* \return Number of failed suspend or resume operations.
*/
uint32_t pm_core_get_suspend_fail_count(void);

/** \} group_pm_core */

#ifdef __cplusplus
}
#endif

#endif /* PM_CORE_H */
