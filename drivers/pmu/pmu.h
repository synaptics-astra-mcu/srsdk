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
 * @file	pmu.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the performance manager
 *
 * @details
 */

#ifndef _PMU_H_
#define _PMU_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition
#include "FreeRTOS.h"
#include "pmu_armv8.h"

//**************************** Macro definitions *******************************

/// Additional error codes
#define PMU_ERROR_INVALID_EVENT_NUM		    (ARM_DRIVER_ERROR_SPECIFIC - 20)		///< Invalid PMU Event number

//***************************** Type definitions *******************************

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	Enable the PMU
 * @return	Success/error code
 */
int32_t pmu_enable(void);

/**
 * @brief	Disable the PMU
 * @return	Success/error code
 */
int32_t pmu_disable(void);

/**
 * @brief   Add an event for the PMU to track
 * @param   event_num - the user will assign a number for the event
 * @param   event_type - the user will define the type of event they wish to track
 * @return  Success/error code
 */
int32_t pmu_add_event_tracker(uint32_t event_num, uint32_t event_type);

/**
 * @brief   Remove an event from the PMU to stop tracking it
 * @param   event_num - the number of the event
 * @return  Success/error code
 */
int32_t pmu_remove_event_tracker(uint32_t event_num);

/**
 * @brief	Start the PMU
 * @return	Success/error code
 */
int32_t pmu_start(void);

/**
 * @brief	Stop the PMU
 * @return	Success/error code
 */
int32_t pmu_stop(void);

/**
 * @brief		Get the cycle count that the PMU has tracked so far
 * @param[OUT]	p_cycle_count - pointer to the cycle count
 * @return		Success/error code
 */
int32_t pmu_get_cycles(uint32_t* p_cycle_count);

/**
 * @brief		Get the event count that the PMU has tracked so far
 * @param       event_num - the number of the event
 * @param[OUT]	p_event_count - pointer to the event count
 * @return		Success/error code
 */
int32_t pmu_get_event_count(uint32_t event_num, uint32_t* p_event_count);

#ifdef __cplusplus
}
#endif

#endif	// _PMU_H_
