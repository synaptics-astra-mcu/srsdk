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
 * @file	mpu_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the MPU driver unit test
 *
 * @details
 */

#ifndef _MPU_TEST_H_
#define _MPU_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#if CONFIG_MODULE_MPU_ENABLED
#include "mpu.h"
#endif //CONFIG_MODULE_MPU_ENABLED


//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************

/**
 * \brief Return codes for MPU unit tests
 */
typedef enum
{
    MPU_TEST_RC_OK = 0,   /* Test passed */
    MPU_TEST_RC_FAIL = 1  /* Test failed */
} en_mpu_test_rc;

//*************************** Function Declarations ****************************

/**
 * \brief Test MPU initialization functionality
 *
 * Creates a test region table, initializes and enables the MPU.
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_init(void);

/**
 * \brief Test enabling the MPU
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_enable(void);

/**
 * \brief Test disabling the MPU
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_disable(void);

/**
 * \brief Test disabling and cleaning MPU settings
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_disable_and_clean(void);

/**
 * \brief Test enabling a specific MPU region
 *
 * Configures and enables a region using test parameters.
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_enable_region(void);

/**
 * \brief Test disabling a specific MPU region
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_disable_region(void);

/**
 * \brief Test dumping MPU configuration
 *
 * Calls the dump function to print current MPU setup.
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_dump(void);

/**
 * \brief Test getting memory attributes from MPU
 *
 * \return MPU_TEST_RC_OK on success, MPU_TEST_RC_FAIL on failure
 */
uint32_t mpu_test_get_mem_attr(void);


#ifdef __cplusplus
}
#endif

#endif	// _MPU_TEST_H_
