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
 * @file	irq_test.h
 *
 * @brief	This file contains function declarations of the IRQ driver unit tests
 */
#ifndef _IRQ_TEST_H_
#define _IRQ_TEST_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "irq.h"


enum en_irq_test_return_code{
    IRQ_TEST_RC_OK = 0,
    IRQ_TEST_RC_FAIL
};


//////////////////////// IRQ Driver  //////////////////////////////


/**
 * @brief initialize IRQ driver
 *
 * @return IRQ_TEST_RC_OK
 */
uint32_t irq_test_init();

/**
 * @brief test enable IRQ function

 * @return IRQ_TEST_RC_OK/IRQ_TEST_RC_FAIL
 */
uint32_t irq_test_NVIC_EnableIRQ();

/**
 * @brief test Disable IRQ function

 * @return IRQ_TEST_RC_OK/IRQ_TEST_RC_FAIL
 */
uint32_t irq_test_NVIC_DisableIRQ();

/**
 * @brief test get enable IRQ function

 * @return IRQ_TEST_RC_OK/IRQ_TEST_RC_FAIL
 */
uint32_t irq_test_NVIC_GetEnableIRQ();

/**
 * @brief	test NVIC set/get interrupt priority
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_SetGetPriority();

/**
 * @brief	test NVIC set get pending interrupt test
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_SetGetPendingIRQ();

/**
 * @brief	test NVIC interrupt triggering
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_Interrupt_trigerring();

/**
 * @brief	test disable all interrupt
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_disable_all_Interrupt();

/**
 * @brief clear IRQ test driver
 *
 * @return IRQ_TEST_RC_OK
 */
uint32_t irq_test_close();


#ifdef __cplusplus
}
#endif


#endif /* _IRQ_TEST_H_ */
