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
 * \file	gpio_unity_test.h
 *
 * \brief	This file contains declarations of exported unity test functions for the GPIO driver
 */

#ifndef _GPIO_UNITY_TEST_H_
#define _GPIO_UNITY_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>


/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_gpio_unity_test_function_prototypes
 * \{
 * \brief Function Prototypes for GPIO driver Unity test
 */

/**
 * \brief   Function to create task and call main of the GPIO unity test
 * \return  integer
 */
int gpio_unity_test_main(void);

/** \} group_gpio_unity_test_function_prototypes */

/** \} group_gpio_unity_test */


#ifdef __cplusplus
}
#endif

#endif // _GPIO_UNITY_TEST_H_
