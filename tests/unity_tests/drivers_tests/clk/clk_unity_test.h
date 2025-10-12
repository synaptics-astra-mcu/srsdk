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
 * \file	clk_unity_test.h
 *
 * \brief	This file contains declarations of exported unity test functions for the clock driver
 */


#ifndef _CLK_UNITY_TEST_H_
#define _CLK_UNITY_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>

/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_clk_unity_test_function_prototypes
 * \{
 * \brief Function Prototypes for Clock driver Unity test
 */

/**
 * \brief   Function to run all Unity test cases for the Clock driver.
 *
 * Initializes the Unity test framework, executes all clock-related
 * test cases (e.g., frequency configuration, enable/disable operations),
 * and returns the Unity result code.
 *
 * \return  int Unity test framework result code.
 */
int clk_unity_test_main(void);

/** \} group_clk_unity_test_function_prototypes */

/** \} group_clk_unity_test */


#ifdef __cplusplus
}
#endif

#endif // _CLK_UNITY_TEST_H_
