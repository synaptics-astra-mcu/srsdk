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

#ifndef __DRIVERS_TEST_H__
#define __DRIVERS_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>

/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_drivers_unity_test_function_prototypes
 * \{
 * \brief Function Prototypes for Drivers Unity Test
 */

/**
 * \brief   Function to run all Unity test cases for various drivers.
 *
 * Initializes the Unity test framework, executes all test cases related to
 * supported drivers (e.g., UART, SPI, I2C), and returns the Unity result code.
 *
 * \return  int Unity test framework result code.
 */
int drivers_unity_test_main(void);

/** \} group_drivers_unity_test_function_prototypes */

/** \} group_drivers_unity_test */


#ifdef __cplusplus
}
#endif
#endif // __DRIVERS_TEST_H__
