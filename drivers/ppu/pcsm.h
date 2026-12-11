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
* \file    pcsm.h
*
* \brief   Public API for Power Control State Machine (PCSM).
*
*/

#ifndef __PCSM_H__
#define __PCSM_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_pcsm_driver PCSM
* \ingroup  api_ref
* \{
*
* The PCSM (Power Control State Machine) driver provides APIs to configure
* wakeup sources, query domain status, and control deep-sleep behavior.
*
* PCSM is typically used by system power-management flows to define wake
* masks/polarities and map runtime policy requests into hardware CTRL
* programming.
*
* \section group_pcsm_features Key Features
* - Wakeup mask and polarity programming
* - Wakeup mask readback and selective clear
* - Domain stability and power-state status readout
* - Deep-sleep control mapping via power_state_e
*
* \section group_pcsm_configuration Configuration Considerations
* Typical usage flow:
* 1. Configure wakeup behavior using pcsm_set_wakeup().
* 2. Verify mask configuration using pcsm_get_wakeup_mask().
* 3. Select deep-sleep policy using pcsm_ctrl_config_ds_mode().
* 4. Monitor runtime state using is_power_domain_stable() and
*    get_power_state().
* 5. Clear temporary wake bits with pcsm_clear_wakeup_mask() when needed.
*
* \section group_pcsm_usage_examples Usage Examples
* \subsection group_pcsm_usage_wakeup Configure Wakeup Mask/Polarity
* \code
* uint32_t wake_mask = (1U << 0) | (1U << 3);
* uint32_t wake_pol  = (1U << 3); // source 3 active-high
*
* if (pcsm_set_wakeup(PCSM_INSTANCE_0, wake_mask, wake_pol) != PCSM_OK) {
*     // handle configuration failure
* }
* \endcode
*
* \subsection group_pcsm_usage_power_mode Configure Deep-Sleep Mode
* \code
* if (pcsm_ctrl_config_ds_mode(PCSM_INSTANCE_0, PM_STATE_MEM_RET) != PCSM_OK) {
*     // handle configuration failure
* }
* \endcode
*
*/

/*******************************************************************************
*                              Enumerations
*******************************************************************************/

/**
* \defgroup group_pcsm_enums Enumerated Types
* \ingroup group_pcsm_driver
* \{
* \brief Enumerated types for PCSM driver.
*/

typedef enum {
    PCSM_OK                 =  0,  /**< Success */
    PCSM_ERR_INVALID_PARAM  = -1,  /**< Invalid parameter or instance ID */
    PCSM_ERR_NOT_SUPPORTED  = -2,  /**< Feature not supported on this chipset */
} pcsm_err_e;

/** \} group_pcsm_enums */

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
* \defgroup group_pcsm_data_structures Data Structures
* \ingroup group_pcsm_driver
* \{
* \brief Data structures for PCSM driver.
*/

struct pcsm_reg_state_sts {
    uint32_t pcsm_curr_st       :4 ;
    uint32_t pcsm_prev_st       :4 ;
    uint32_t pcsm_stable_on     :1 ;
};

/** \} group_pcsm_data_structures */

/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/**
* \defgroup group_pcsm_functions Functions
* \ingroup group_pcsm_driver
* \{
* \brief Functions for the PCSM driver.
*/

/**
 * \brief Set wakeup event mask and polarity for a PCSM instance.
 *
 * \param[in] id PCSM instance id.
 * \param[in] mask Wakeup event mask.
 * \param[in] pol Wakeup event polarity.
 *
 * \return \ref pcsm_err_e
 * Status code indicating success or failure.
 *
 * \retval PCSM_OK
 * Wakeup mask and polarity configured successfully.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier.
 */
int32_t pcsm_set_wakeup(pcsm_instance_en id, uint32_t mask, uint32_t pol);

/**
 * \brief Get wakeup event mask for a PCSM instance.
 *
 * \param[in] id PCSM instance id.
 * \param[out] mask Pointer to store wakeup event mask.
 *
 * \return \ref pcsm_err_e
 * Status code indicating success or failure.
 *
 * \retval PCSM_OK
 * Wakeup mask read successfully.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier or NULL \p mask pointer.
 */
int32_t pcsm_get_wakeup_mask(pcsm_instance_en id, uint32_t *mask);

/**
 * \brief Check whether the power domain is stable-on.
 *
 * \param[in] id PCSM instance id.
 *
 * \return int32_t
 * 1 if stable-on, 0 if not stable-on, otherwise \ref pcsm_err_e negative error code.
 *
 * \retval 1
 * Power domain is stable-on.
 *
 * \retval 0
 * Power domain is not stable-on.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier.
 *
 * \retval PCSM_ERR_NOT_SUPPORTED
 * State-status feature is not supported on this SoC.
 */
int32_t is_power_domain_stable(pcsm_instance_en id);

/**
 * \brief Clear wakeup event mask bits for a PCSM instance.
 *
 * \param[in] id PCSM instance id.
 * \param[in] mask Wakeup event mask bits to clear.
 *
 * \return \ref pcsm_err_e
 * Status code indicating success or failure.
 *
 * \retval PCSM_OK
 * Wakeup mask bits cleared successfully.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier.
 */
int32_t pcsm_clear_wakeup_mask(pcsm_instance_en id, uint32_t mask);

/**
 * \brief Get current power state from PCSM.
 *
 * \param[in] id PCSM instance id.
 * \param[out] state Pointer to store the power state value.
 *
 * \return \ref pcsm_err_e
 * Status code indicating success or failure.
 *
 * \retval PCSM_OK
 * Power-state value read successfully.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier or NULL \p state pointer.
 *
 * \retval PCSM_ERR_NOT_SUPPORTED
 * Power-state readback is not supported on this SoC.
 */
int32_t get_power_state(pcsm_instance_en id, uint32_t *state);

/**
 * \brief Configure PCSM CTRL register for a target deep-sleep mode.
 *
 * Mode mapping:
 * - PM_STATE_ON: sleep and deep-sleep disabled.
 * - PM_STATE_MEM_RET: sleep and deep-sleep enabled.
 * - PM_STATE_FULL_RET: sleep and deep-sleep enabled.
 * - PM_STATE_STANDBY: sleep and deep-sleep enabled.
 *
 * \param[in] id PCSM instance id.
 * \param[in] ds_mode Target power state.
 *
 * \return \ref pcsm_err_e
 * Status code indicating success or failure.
 *
 * \retval PCSM_OK
 * Deep-sleep mode control configured successfully.
 *
 * \retval PCSM_ERR_INVALID_PARAM
 * Invalid PCSM instance identifier or unsupported \p ds_mode.
 */
int32_t pcsm_ctrl_config_ds_mode(pcsm_instance_en id, power_state_e ds_mode);

/** \} group_pcsm_functions */

/** \} group_pcsm_driver */

#ifdef __cplusplus
}
#endif

#endif /* __PCSM_H__ */

