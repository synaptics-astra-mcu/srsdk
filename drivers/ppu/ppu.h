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
* \file    ppu.h
*
* \brief   Public API for Power Policy Unit (PPU) control.
*
*/

#ifndef __PPU_H__
#define __PPU_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "ppu_regs.h"

/***************************************************************************//**
* \defgroup group_ppu_driver PPU
* \ingroup  api_ref
* \{
*
* The PPU (Power Policy Unit) driver provides APIs to configure default power
* policy and dynamic transition behavior for supported PPU instances.
*
* The PPU policy register controls the baseline power behavior of a domain,
* while dynamic transition controls whether hardware may autonomously optimize
* transitions according to configured policy.
*
* \section group_ppu_features Key Features
* - Per-instance power policy programming
* - Dynamic transition enable/disable
* - Lightweight API for platform power manager integration
*
* \section group_ppu_configuration Configuration Considerations
* Typical usage flow:
* 1. Select target instance (for example, ::PPU_INSTANCE_0).
* 2. Set the desired baseline policy with ppu_set_power_mode().
* 3. Enable or disable autonomous transition behavior with
*    ppu_set_dynamic_transition().
*
* \section group_ppu_usage_examples Usage Examples
* \subsection group_ppu_usage_set_mode Set Power Mode
* \code
* if (ppu_set_power_mode(PPU_INSTANCE_0, PM_STATE_MEM_RET) != 0) {
*     // handle error
* }
* \endcode
*
* \subsection group_ppu_usage_dynamic_transition Control Dynamic Transition
* \code
* if (ppu_set_dynamic_transition(PPU_INSTANCE_0, true) != 0) {
*     // handle error
* }
* \endcode
*
*/

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/**
* \defgroup group_ppu_macros Macros
* \ingroup group_ppu_driver
* \{
* \brief Helper macros used by the PPU driver.
*/

/*******************************************************************************
* Bit operations
*******************************************************************************/
/**
 * N_BIT cannot be bigger than type width, i.e. 32 for u32, otherwise
 * this has issue on AArch64.
 */
#ifndef GET_BIT_MASK
#define GET_BIT_MASK(N_BIT) \
    (((1U << (N_BIT)) - 1))
#endif

#ifndef GET_BIT
#define GET_BIT(VALUE, BIT_POS, N_BIT) \
    ((((VALUE) & (GET_BIT_MASK(N_BIT) << (BIT_POS))) >> (BIT_POS)))
#endif

#ifndef SET_BIT
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT) \
    ((VARIABLE) = ((VARIABLE) & (~(GET_BIT_MASK(N_BIT) << (BIT_POS)))) | (((VALUE) & GET_BIT_MASK(N_BIT)) << (BIT_POS)))
#endif

/** \} group_ppu_macros */

/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/**
* \defgroup group_ppu_functions Functions
* \ingroup group_ppu_driver
* \{
* \brief Functions for the PPU driver.
*/

/**
 * \brief Set the power mode for a PPU instance.
 *
 * \param[in] id PPU instance id.
 * \param[in] mode Power mode to set.
 *
 * \return int32_t
 * Status code indicating success or failure.
 *
 * \retval 0
 * Power mode configured successfully.
 *
 * \retval -1
 * Invalid PPU instance identifier.
 */
int32_t ppu_set_power_mode(ppu_instance_en id, power_state_e mode);

/**
 * \brief Enable or disable dynamic transition for a PPU instance.
 *
 * \param[in] id PPU instance id.
 * \param[in] enable true to enable, false to disable.
 *
 * \return int32_t
 * Status code indicating success or failure.
 *
 * \retval 0
 * Dynamic transition state updated successfully.
 *
 * \retval -1
 * Invalid PPU instance identifier.
 */
int32_t ppu_set_dynamic_transition(ppu_instance_en id, bool enable);

/** \} group_ppu_functions */

/** \} group_ppu_driver */

#ifdef __cplusplus
}
#endif

#endif /* __PPU_H__ */