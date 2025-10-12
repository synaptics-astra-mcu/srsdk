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
 * \file	syna_system_init.h
 *
 * \brief	Contains drivers related initalizations
 */

#ifndef __SYNA_SYSTEM_H__
#define __SYNA_SYSTEM_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <stdint.h>
#include "board.h"

/**
* \addtogroup group_syna_system_init
* \{
* Test Application for Initialisation of necessary external modules for pinmux sample app
* This test application deals with the OS, uart and timer modules
*
*/

//**************************** Macro definitions *******************************

#define GLOBAL_INT_ID_OFFSET							0x8			// Internal ID register
#define SUPPORTED_HW_VERSION							(6)			// the sw supports this hw version

#define SDK_VER_MAJOR									(1)
#define SDK_VER_MINOR									(1)
#define SDK_VER_REVISION								(0)

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/
/**
* \addtogroup group_general_init_function
* \{
* \brief Test functions for Pinmux driver
*/

/*******************************************************************************
* Function Name: systick_int
****************************************************************************//**
*
* \brief System clock configuration
*
* \return void
*
*******************************************************************************/
void systick_init();

/*******************************************************************************
* Function Name: uart_config_mux
****************************************************************************//**
*
* \brief Configuration of pinmux driver for UART peripheral
*
* \return void
*
*******************************************************************************/
void uart_config_mux(void);

/*******************************************************************************
* Function Name: syna_system_init
****************************************************************************//**
*
* \brief  System Initialization which initializes the respective external modules 
          that are required for the pinmux sample app
*
* \return void
*
*******************************************************************************/
int syna_system_init(void);

/*******************************************************************************
* Function Name: syna_service_init
****************************************************************************//**
*
* \brief  System service initialization which performs the OS related tasks
*
* \return void
*
*******************************************************************************/
void syna_service_init(void);

/*******************************************************************************
* Function Name: sys_usb_init
****************************************************************************//**
*
* \brief Initializes the USB subsystem.
*
* \return uint32_t Returns `ARM_DRIVER_OK` if the USB initialization is successful,
* otherwise returns an error code from `usb_all_install()`.
*
*******************************************************************************/
uint32_t sys_usb_init(void);

/*******************************************************************************
* Function Name: sse300_sec_acc_init
****************************************************************************//**
*
* \brief Fixes security configuration for the Arm® Ethos-U NPU subsystem.
*
* This function configures security settings on the SSE-300 platform by:
* - Checking write access permissions to a security control register.
* - Configuring the Master Security Controller (MSC) to secure mode.
*
* \return int32_t Returns 0 on success.
* Returns -1 on failure.
*
*******************************************************************************/
int32_t sse300_sec_acc_init(void);

/*******************************************************************************
* Function Name: i2c_config_mux
****************************************************************************//**
*
* \brief Configuration of pinmux driver for I²C peripheral
*
* \return void
*
*******************************************************************************/
void i2c_config_mux(void);

/** \} group_general_init_function */
/** \} group_syna_system_init */
#ifdef __cplusplus
}
#endif

#endif // __SYNA_SYSTEM_H__
