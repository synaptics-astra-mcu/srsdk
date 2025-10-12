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
 * @file	pmu_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the PMU unit test
 *
 * @details
 */

#ifndef _PMU_TEST_H_
#define _PMU_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "pmu.h"
#include "logger.h"

//**************************** Macro definitions *******************************

#define PMU_DRIVER_DEBUG 0

//***************************** Type definitions *******************************

typedef enum
{
    PMU_TEST_RC_OK = 0,
    PMU_TEST_RC_FAIL = 1
} en_pmu_test_rc;

//*************************** Function Declarations ****************************

/**
 * @brief	Run all the unit tests of the PMU
 *
 * @return	pass/fail status
 */
uint32_t pmu_test_enable(void);
uint32_t pmu_test_disable(void);
uint32_t pmu_test_add_event_tracker(void);
uint32_t pmu_test_remove_event_tracker(void);
uint32_t pmu_test_start(void);
uint32_t pmu_test_stop(void);
uint32_t pmu_test_get_cycles(void);
uint32_t pmu_test_get_event_count(void);

#ifdef __cplusplus
}
#endif

#endif	// _PMU_TEST_H_
