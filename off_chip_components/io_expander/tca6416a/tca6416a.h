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
* \file    tca6416a.h
*
* \brief   This file contains API and local functions of the TCA6416A driver.
*
*/

#ifndef _TCA6416A_H_
#define _TCA6416A_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "io_expander_helper.h"

/***************************************************************************//**
* \defgroup group_tca6416a TCA6416A
* \addtogroup group_tca6416a
* \{
* Driver API for TCA6416A IO Expander
*/
/*******************************************************************************
*                              Function Declarations
*******************************************************************************/

#define DEVICE_NAME "TCA6416A"

/**
 * \brief Set GPIO output for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_tca6416a(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO input for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_tca6416a(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO output for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_tca6416a(io_exp_configs *io_exp_configs);

/** \} */ /* end of group_tca6416a */
#ifdef __cplusplus
}
#endif

#endif // _TCA6416A_H_
