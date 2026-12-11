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
 * @file	io_expander_helper.h
 *
 * @brief	Helper functions for IO expander
 *
 *
 * @details
 */

#ifndef _IO_EXPANDER_HELPER_H_
#define _IO_EXPANDER_HELPER_H_

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files ********************************/

#include "io_expander.h"
#include "syna_device.h"
#include <stdint.h>

/***************************************************************************//**
* \defgroup group_io_expander_helper IO Expander Helper
* \addtogroup group_io_expander_helper
* \{
* Helper functions for IO Expander devices over I2C.
*/

/**
 * \brief Common helper function to get IO expander register value
 *
 * \param i2c_instance I2C instance
 * \param reg Register address
 * \param reg_value Pointer to store the read register value
 * \param device_name Device name for error logging (optional, can be NULL)
 * \return int32_t IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en io_expander_get_reg(i2c_instance_en i2c_instance, uint8_t reg, uint8_t *reg_value, const char *device_name);

/**
 * \brief Common helper function to set IO expander register value
 *
 * \param i2c_instance I2C instance
 * \param reg Register address
 * \param mask Bit mask for the register
 * \param value Value to write to the register
 * \param device_name Device name for error logging (optional, can be NULL)
 * \return int32_t IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en io_expander_set_reg(i2c_instance_en i2c_instance, uint8_t reg, uint8_t mask, uint8_t value, const char *device_name);


/** \} */ /* end of group_io_expander */

#ifdef __cplusplus
}
#endif

#endif	/* _IO_EXPANDER_HELPER_H_ */
