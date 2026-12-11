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
 * \file    lp_disp.h
*
* \brief   This file contains the API definitions for the LP_DISP module,
*          which provides high-level display management functionality and
*          synchronization between display subsystems.
*
*/

#ifndef __LP_DISP_H
#define __LP_DISP_H

#include <stdbool.h>

/***************************************************************************//**
* \defgroup group_lp_disp_module LP Display Manager
* \ingroup  api_ref
* \{
*
* The LP_DISP module provides high-level display
* management and synchronization services for display operations across
* multiple processors (A55, M52) in the SoC.
*
* \section group_lp_disp_features Key Features
* - Display initialization and readiness tracking
* - Boot mode management (cold, warm, resume)
* - Display/LCDC synchronization handshake
* - ISR-safe synchronization primitives
* - Power domain management integration
*
* \section group_lp_disp_usage Typical Usage
* 1. Initialize the display system during boot.
* 2. Check display initialization status with lp_disp_is_init_complete().
* 3. Handle display resume operations with LCDC ISR callbacks.
* 4. Use ISR-safe sync primitives for display handshake operations.
*
* \note
* This module is part of the system manager and requires FreeRTOS
* and the display driver infrastructure to be initialized.
*
*/

/*******************************************************************************
 *                              Macros
 *******************************************************************************/

/**
* \defgroup group_lp_disp_macros Macros and Constants
* \ingroup group_lp_disp_module
* \{
* \brief Macro definitions for SM Display Manager
*/

/** \brief Priority level for the idle task. */
#define LP_DISP_IDLE_TASK_PRIORITY                 (tskIDLE_PRIORITY)

/** \brief Priority level for the system display task. */
#define LP_DISP_TASK_PRIORITY             (tskIDLE_PRIORITY + 2)

/** \} */  /* end of group_lp_disp_macros */

/*******************************************************************************
 *                              Enumerations
 *******************************************************************************/

/**
* \defgroup group_lp_disp_enums Enumerated Types
* \ingroup group_lp_disp_module
* \{
* \brief Enumerated types for SM Display Manager
*/

/** \} */  /* end of group_lp_disp_enums */

/*******************************************************************************
 *                              Public Functions
 *******************************************************************************/

/**
* \defgroup group_lp_disp_functions Public Functions
* \ingroup group_lp_disp_module
* \{
* \brief Public API functions for SM Display Manager
*/

/**
 * \brief Checks if display initialization is complete.
 *
 * Queries the current status of the display subsystem initialization
 * to determine if it is ready for display operations.
 *
 * \return true if display initialization is complete and the subsystem is ready,
 *         false if initialization is still in progress or has failed.
 *
 * \see lp_disp_resume_sync_from_isr()
 */
bool lp_disp_is_init_complete(void);

/**
 * \brief Signals display resume sync point from the LCDC ISR.
 *
 * Called from the LCDC interrupt service routine to signal that the display
 * has reached the post-resume sync point required by the resume path. This
 * function is ISR-safe and intended specifically for the LCDC/display
 * handshake synchronization.
 *
 * \note This function is ISR-safe and uses internal synchronization primitives
 *       to communicate with waiting display task contexts.
 *
 * \see lp_disp_is_init_complete()
 */
void lp_disp_resume_sync_from_isr(void);

/** \} */  /* end of group_lp_disp_functions */
/** \} */  /* end of group_lp_disp_module */

#endif
