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
 * @file tca9534.h
 *
 * @brief TCA9534 IO Expander driver
 *
 *
 * @details
 */

#ifndef _TCA9534_H_
#define _TCA9534_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "io_expander_helper.h"

/***************************************************************************//**
* \defgroup group_tca9534 TCA9534
* \addtogroup group_tca9534
* \{
* Driver API for TCA9534 IO Expander
*/
/*******************************************************************************
*                              Function Declarations
*******************************************************************************/

#define DEVICE_NAME "TCA9534"

/**
 * @brief Set GPIO output for TCA9534 expander
 *
 * @param io_exp_configs Configuration structure
 * @return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_tca9534(io_exp_configs* io_exp_configs);

/**
 * @brief Get GPIO input for TCA9534 expander
 *
 * @param io_exp_configs Configuration structure
 * @return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_tca9534(io_exp_configs *io_exp_configs);

/**
 * @brief Get GPIO output for TCA9534 expander
 *
 * @param io_exp_configs Configuration structure
 * @return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_tca9534(io_exp_configs *io_exp_configs);

/** \} */ /* end of group_tca9534 */
#ifdef __cplusplus
}
#endif

#endif /* _TCA9534_H_ */