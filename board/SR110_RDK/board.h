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
 * \file	board.h
 *
 * \brief	Contains board related initalizations
 */

#ifndef __BOARD_H__
#define __BOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <stdint.h>
#include "sr110_device.h"

/**
* \addtogroup group_board
* \{
* For Initialisation of necessary external modules for board pinmux configuration
*
*/

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/
/**
* \addtogroup group_board_init_function
* \{
* \brief Pins init for the board
*/
/*******************************************************************************
* Function Name: board_pinmux_init
****************************************************************************//**
*
* \brief Initialization of board pins
*
* \return void
*
*******************************************************************************/
void board_pinmux_init(void);

/******************************************************************************
 *                                I2C Section
*******************************************************************************/

#if CONFIG_MODULE_I2C_ENABLED
/*******************************************************************************
* Function Name: board_get_i2c_instance
********************************************************************************
*
* Returns the appropriate I2C instance based on the active board revision
* configuration.
*
* This function abstracts the board-specific I2C instance selection logic.
* - For CONFIG_SR110_RDK_REV_B, returns I2CM0
* - For CONFIG_SR110_RDK_REV_C, returns I2CM1
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2CM0, I2CM1).
*
*******************************************************************************/
i2c_instance_en board_get_i2c_instance(void);

#endif /* CONFIG_MODULE_I2C_ENABLED */

/** \} group_board_init_function */
/** \} group_board */
#ifdef __cplusplus
}
#endif

#endif // __BOARD_H__
