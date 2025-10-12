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
 * @file	aon_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the AON driver unit test
 *
 * @details
 */

#ifndef _AON_TEST_H_
#define _AON_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "aon.h"


//**************************** Macro definitions *******************************

enum aon_test_rc
{
    AON_TEST_RC_OK = 0,
    AON_TEST_RC_FAIL = 1
};

//***************************** Type definitions *******************************


//*************************** Variable declarations ****************************


//*************************** Function declarations ****************************

/**
 * @brief	Run all the unit tests of the AON driver
 *
 * @return	pass/fail status - AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_timers(void);					// test timers functionality
uint32_t aon_test_i2cs(void);					// test I2C slave functionality
uint32_t aon_test_sm(void);						// test state machine configurations
uint32_t aon_test_gpo(void);					// test GPO configurations
uint32_t aon_test_power_config(void);			// test power related functionality
uint32_t aon_test_por(void);					// test power on reset configurations
uint32_t aon_test_force_mode(void);				// test force mode configurations
uint32_t aon_test_misc(void);					// test miscellaneous functions not covered by other tests

/**
 * @brief	Initialize and configure the AON I2C slave module
 * @details	Prepare for communication with an external I2C master device
 *
 * @param	none
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_config_i2cs(void);

/**
 * @brief	Release the AON I2C slave module
 *
 * @param	none
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_release_i2cs(void);

#ifdef __cplusplus
}
#endif

#endif	// _AON_TEST_H_
