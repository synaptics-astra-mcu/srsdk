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
 * @file	watchdog.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Watchdog driver
 *
 * @details
 */

#ifndef _WATCHDOG_H_
#define _WATCHDOG_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition

//**************************** Macro definitions *******************************

/// Additional error codes
#define WATCHDOG_ERROR_INVALID_TIMEOUT		(ARM_DRIVER_ERROR_SPECIFIC - 20)		///< Invalid timeout value
#define WATCHDOG_ERROR_BUSY		            (ARM_DRIVER_ERROR_SPECIFIC - 21)		///< Watchdog timer already busy
#define WATCHDOG_ERROR_NOT_RUNNING          (ARM_DRIVER_ERROR_SPECIFIC - 22)		///< Watchdog timer not running, nothing to stop
#define WATCHDOG_ERROR_CLK                  (ARM_DRIVER_ERROR_SPECIFIC - 23)		///< Encountered an issue with clock

//***************************** Type definitions *******************************

/**
 * @brief   en_watchdog_status - watchdog watchdog status
 */
typedef enum
{
    WATCHDOG_IDLE,
    WATCHDOG_RUNNING
} en_watchdog_status;

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	Start a watchdog timer
 * @param	timeout_seconds - caller defined timeout value in seconds
 * @return	Success/error code
 */
int32_t watchdog_start(uint32_t timeout_seconds);


/**
 * @brief	Stop a running watchdog timer
 * @return	Success/error code
 */
int32_t watchdog_stop(void);

/**
 * @brief		Get the status of the watchdog timer
 * @param[OUT]	p_watchdog_status - pointer to watchdog status
 * @return		Success/error code
 */
int32_t watchdog_get_status(en_watchdog_status* p_watchdog_status);

/**
 * @brief	Refresh (pet) the watchdog
 * @return	Success/error code
 */
int32_t watchdog_refresh(void);

void NMI_Handler(void);

void watchdog_hook(uint32_t* sp);


#ifdef __cplusplus
}
#endif

#endif	// _WATCHDOG_H_
