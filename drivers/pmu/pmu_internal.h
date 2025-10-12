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
 * @file	pmu_internal.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the PMU
 *
 * @details
 */

#ifndef _PMU_INTERNAL_H_
#define _PMU_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"

//**************************** Macro definitions *******************************

#define PMU_MAX_EVENTS  30

//***************************** Type definitions *******************************

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

#ifdef __cplusplus
}
#endif

#endif	// _PMU_INTERNAL_H_
