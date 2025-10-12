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
 * @file	dmem_wrapper_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the DMEM unit test
 *
 * @details
 */

#ifndef _DMEM_WRAPPER_TEST_H_
#define _DMEM_WRAPPER_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>

//**************************** Macro definitions *******************************

enum dmem_test_rc
{
    DMEM_TEST_RC_OK = 0,
    DMEM_TEST_RC_FAIL = 1
};

//***************************** Type definitions *******************************


//*************************** Variable declarations ****************************


//*************************** Function declarations ****************************

/**
 * @brief	Run all the unit tests of the DMEM
 *
 * @return	pass/fail status
 */
uint32_t dmem_test_malloc(void);
uint32_t dmem_test_aligned_alloc(void);
uint32_t dmem_test_free(void);
uint32_t dmem_test_calloc(void);
uint32_t dmem_test_get_free_heap_size(void);
uint32_t dmem_test_get_minimum_free_heap_size(void);
uint32_t dmem_test_get_heap_stats(void);
uint32_t dmem_test_dump_heap_blocks(void);
uint32_t dmem_test_get_allocated_size(void);
uint32_t dmem_test_get_functions(void);

#ifdef __cplusplus
}
#endif

#endif // _DMEM_WRAPPER_TEST_H_
