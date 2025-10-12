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
 * @file	cache_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the Cache driver unit test
 *
 * @details
 */

#ifndef _CACHE_TEST_H_
#define _CACHE_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "cache.h"


//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************

typedef enum
{
    CACHE_TEST_RC_OK = 0,
    CACHE_TEST_RC_FAIL = 1
} en_cache_test_rc;


//*************************** Function Declarations ****************************

/**
 * @brief	Run all the unit tests of the Cache driver
 *
 * @return	pass/fail status
 */
uint32_t cache_test_enable_disable_icache(void);
uint32_t cache_test_enable_disable_dcache(void);
uint32_t cache_test_invalidate_addr(void);
uint32_t cache_test_invalidate_all(void);
uint32_t cache_test_clean_addr(void);
uint32_t cache_test_clean_all(void);
uint32_t cache_test_clean_and_invalidate_addr(void);
uint32_t cache_test_clean_and_invalidate_all(void);

#ifdef __cplusplus
}
#endif

#endif	// _CACHE_TEST_H_
