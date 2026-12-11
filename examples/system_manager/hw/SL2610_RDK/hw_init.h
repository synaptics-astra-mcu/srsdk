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
#include "process_bootsource.h"
#include "pm_wakeup.h"
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#if CONFIG_SERVICE_HOST_API_ENABLED
#include "host_api.h"
#endif /* CONFIG_SERVICE_HOST_API_ENABLED */

/**
 * @brief Callback invoked when a GPIO wakeup interrupt fires.
 *
 * @param port  GPIO port that triggered the interrupt.
 * @param pin   GPIO pin number that triggered the interrupt.
 * @param type  Wakeup source type associated with the pin.
 */
typedef void (*gpio_wakeup_callback_t)(uint32_t port, uint32_t pin,
                                       pm_wakeup_source_t type);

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

/*******************************************************************************
* Function Name: board_cfg_gpio_input
****************************************************************************//**
*
* \brief Configure a GPIO pin as an input wakeup source
*
* \param port     GPIO port identifier
* \param pin      GPIO pin number
* \param pin_mask GPIO pin mask
* \param fn       Pinmux function enumeration
* \param int_en   Whether to enable the GPIO interrupt
* \param callback Optional callback invoked from the ISR when the pin's
*                 interrupt fires. May be NULL if no notification is needed.
*
 * \return 0 on success, -1 on failure.
*
*******************************************************************************/
int32_t board_cfg_gpio_input(uint32_t port, uint32_t pin, uint32_t pin_mask,
                             pinmux_functions_en fn, bool int_en,
                             gpio_wakeup_callback_t callback);

/*******************************************************************************
* Function Name: pm_board_enable_gpio_wakeup
****************************************************************************//**
*
* \brief Enable GPIO wakeup sources (SM active mode)
*
* \return 0 on success, -1 on failure.
*
*******************************************************************************/
int32_t pm_board_enable_gpio_wakeup(void);
int32_t pm_board_enable_gpio_wakeup(void);
int32_t pm_board_disable_gpio_wakeup(void);
/*******************************************************************************
* Function Name: pm_board_enable_aon_gpio_wakeup
****************************************************************************//**
*
* \brief Enable AON GPIO wakeup sources for MCU deep sleep.
*
* Iterates over the AON wakeup config table, saves current pinmux state, and
* configures each pin as a wakeup input with its associated callback.
*
* \return 0 on success, -1 on failure.
*
*******************************************************************************/
int32_t pm_board_enable_aon_gpio_wakeup(void);

/*******************************************************************************
* Function Name: pm_board_disable_aon_gpio_wakeup
****************************************************************************//**
*
* \brief Disable AON GPIO wakeup sources after MCU deep sleep wakeup.
*
* Disables GPIO interrupts and restores the saved pinmux configuration for
* each AON wakeup pin.
*
* \return 0 on success, -1 if any write operation fails.
*
*******************************************************************************/
int32_t pm_board_disable_aon_gpio_wakeup(void);

/*******************************************************************************
* Function Name: pm_board_disable_gpio_wakeup
****************************************************************************//**
*
* \brief Restore the original pinmux function and electrical config for GPIO wakeup pins
*
* Restores the saved configuration after exiting low power mode.
*
* \return 0 on success, -1 if any write operation fails
*
*******************************************************************************/
int32_t pm_board_disable_gpio_wakeup(void);

/**
 * @brief Perform board-specific cold boot flow based on boot source.
 *
 * Determines the boot source and executes the corresponding boot flow
 * such as XSPI or eMMC boot.
 *
 * @return SM_STATUS_OK on success, negative value on failure.
 */
sm_status_en handle_cold_boot_impl(void);

/** \} group_board_init_function */
#ifdef __cplusplus
}
#endif

#endif // __HW_INIT_H__
