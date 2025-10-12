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
 * @file	watchdog_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the Watchdog driver unit test
 *
 * @details
 */

#ifndef _WATCHDOG_TEST_H_
#define _WATCHDOG_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "watchdog.h"


//**************************** Macro definitions *******************************

//***************************** Type definitions *******************************

typedef enum
{
    WATCHDOG_TEST_RC_OK = 0,
    WATCHDOG_TEST_RC_FAIL = 1
} en_watchdog_test_rc;

//*************************** Function Declarations ****************************

/**
 * @brief	Run all the unit tests of the Watchdog driver
 *
 * @return	pass/fail status
 */
uint32_t	watchdog_test_start(void);
uint32_t	watchdog_test_stop(void);
uint32_t	watchdog_test_get_status(void);
uint32_t	watchdog_test_refresh(void);

#ifdef __cplusplus
}
#endif

#endif	// _WATCHDOG_TEST_H_
