/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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

#ifndef __HW_INIT_H__
#define __HW_INIT_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <stdint.h>
#include "sl2610_device.h"
#include "pinmux.h"
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#if CONFIG_SERVICE_HOST_API_ENABLED
#include "host_api.h"
#endif /* CONFIG_SERVICE_HOST_API_ENABLED */


/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/
/**
* \addtogroup group_board_init_function
* \{
* \brief Pins init for the board
*/
/*******************************************************************************
* Function Name: app_pinmux_init
****************************************************************************//**
*
* \brief Initialization of board pins
*
* \return void
*
*******************************************************************************/
void app_pinmux_init(void);

/*******************************************************************************
* Function Name: app_hw_mux_init
****************************************************************************//**
*
* \brief Application-level hardware mux configuration
*
* \return void
*
*******************************************************************************/
void app_hw_mux_init(void);

/*******************************************************************************
* Function Name: app_board_init
****************************************************************************//**
*
* \brief Application-specific board initialization wrapper
*
* \return void
*
*******************************************************************************/
void app_board_init(void);

/**
* \addtogroup dmic power 
* \{
* \brief dmic power gpio set
*/
/*******************************************************************************
* Function Name: board_dmic_power
****************************************************************************//**
*
* \brief dmic power_gpio set
*
* \return void
*
*******************************************************************************/
uint32_t board_dmic_power(void);


/** \} group_board_init_function */
#ifdef __cplusplus
}
#endif

#endif // __HW_INIT_H__
