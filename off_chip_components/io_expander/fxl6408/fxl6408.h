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
 * @file fxl6408.h
 *
 * @brief FXL6408 IO Expander driver
 *
 *
 * @details
 */

#ifndef _FXL6408_H_
#define _FXL6408_H_

#ifdef __cplusplus
extern "C" {
#endif
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "io_expander_helper.h"

/*******************************************************************************
*                              Function Declarations
*******************************************************************************/

#define DEVICE_NAME "FXL6408"
#define MAX_GPIO_ID 7


/***************************************************************************//**
* \defgroup group_fxl6408 FXL6408
* \addtogroup group_fxl6408
* \{
* Driver API for FXL6408 IO Expander
*/

/**
 * \brief Set GPIO output for FXL6408 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_fxl6408(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO input for FXL6408 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_fxl6408(io_exp_configs *io_exp_configs);

/**
 * \brief Get GPIO output state for FXL6408 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_fxl6408(io_exp_configs *io_exp_configs);

/**
 * \brief Enable GPIO interrupt for FXL6408 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_enable_fxl6408(io_exp_configs *io_exp_configs);

/**
 * \brief Disable GPIO interrupt for FXL6408 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_disable_fxl6408(io_exp_configs *io_exp_configs);

/** \} */ /* end of group_fxl6408 */

#ifdef __cplusplus
}
#endif

#endif /* _FXL6408_H_ */