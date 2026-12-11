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
 * @file pi4ioe5v6416.h
 *
 * @brief PI4IOE5V6416 IO Expander driver
 *
 *
 * @details
 */

#ifndef _PI4IOE5V6416_H_
#define _PI4IOE5V6416_H_

#ifdef __cplusplus
extern "C" {
#endif
/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "io_expander_helper.h"

/***************************************************************************//**
* \defgroup group_pi4ioe5v6416 PI4IOE5V6416
* \addtogroup group_pi4ioe5v6416
* \{
* Driver API for PI4IOE5V6416 IO Expander
*/

/*******************************************************************************
*                              Function Declarations
*******************************************************************************/

#define DEVICE_NAME "PI4IOE5V6416"

/**
 * \brief Set GPIO output for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_pi4ioe5v6416(io_exp_configs *io_exp_configs);

/**
 * \brief Set GPIO Input for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_set_pi4ioe5v6416(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO input for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_pi4ioe5v6416(io_exp_configs *i2c_expander_configs);

/**
 * \brief Get GPIO output for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_pi4ioe5v6416(io_exp_configs *i2c_expander_configs);

/**
 * \brief Set GPIO interrupt configuration for PI4IOE5V6416 expander
 *
 * Configures the interrupt behavior for the specified GPIO pin on the
 * PI4IOE5V6416 IO expander based on the provided configuration.
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_set_pi4ioe5v6416(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO interrupt status for PI4IOE5V6416 expander
 *
 * Reads the interrupt status of the specified GPIO pin on the
 * PI4IOE5V6416 IO expander and updates the configuration structure
 * with the interrupt state.
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_get_pi4ioe5v6416(io_exp_configs *io_exp_configs);

/** \} */ /* end of group_pi4ioe5v6416 */

#ifdef __cplusplus
}
#endif

#endif /* _PI4IOE5V6416_H_ */