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
 * @file irq_unity_test.c
 *
 * @brief This file contains unit tests for the IRQ driver
 *
 * @details Test basic functionality: configuration, read/write values, trigger
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "irq_test.h"
#include "unity.h"
#include "timer.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */
/**
 * @brief	Test the init function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_init()
{
    uint32_t rc = irq_test_init();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_init - failed");
}


/**
 * @brief	Test the NVIC_EnableIRQ function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_NVIC_EnableIRQ()
{
    uint32_t rc = irq_test_NVIC_EnableIRQ();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_NVIC_EnableIRQ - failed");
}


/**
 * @brief	Test the NVIC_DisableIRQ function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_NVIC_DisableIRQ()
{
    uint32_t rc = irq_test_NVIC_DisableIRQ();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_NVIC_DisableIRQ - failed");
}

/**
 * @brief	Test the irq_test_NVIC_GetEnableIRQ function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_NVIC_GetEnableIRQ()
{
    uint32_t rc = irq_test_NVIC_GetEnableIRQ();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_NVIC_GetEnableIRQ - failed");
}

/**
 * @brief	Test the irq_test_NVIC_SetGetPriority function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_NVIC_SetGetPriority()
{
    uint32_t rc = irq_test_NVIC_SetGetPriority();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_NVIC_SetGetPriority - failed");
}

/**
 * @brief	Test the irq_test_NVIC_SetGetPendingIRQ function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_NVIC_SetGetPendingIRQ()
{
    uint32_t rc = irq_test_NVIC_SetGetPendingIRQ();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_NVIC_SetGetPendingIRQ - failed");
}

/**
 * @brief	Test the irq_test_Interrupt_trigerring function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_Interrupt_trigerring()
{
    uint32_t rc = irq_test_Interrupt_trigerring();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_Interrupt_trigerring - failed");
}

/**
 * @brief	Test the irq_test_disable_all_Interrupt function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_disable_all_Interrupt()
{
    uint32_t rc = irq_test_disable_all_Interrupt();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_disable_all_Interrupt - failed");
}

/**
 * @brief	Test the test close function of IRQ driver
 *
 * @return	pass/fail status
 */
static void irq_unity_test_close()
{
    uint32_t rc = irq_test_close();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IRQ_TEST_RC_OK, "irq_test_close - failed");
}

/**
 * @brief	Run all the unit tests of the IRQ driver
 *
 * @return	pass/fail status
 */
int irq_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("IRQ test: start");

    // timer_stop(TIMER0);
    // timer_stop(TIMER2);

    /// Run the unit tests of the irq driver
    TEST_MESSAGE("IRQ tests");
    RUN_TEST(irq_unity_test_init);			        ///< test irq driver initialize
    RUN_TEST(irq_unity_test_NVIC_EnableIRQ);		///< test enable interrupt on NVIC
    RUN_TEST(irq_unity_test_NVIC_DisableIRQ);		///< test disable interrupt on NVIC
    RUN_TEST(irq_unity_test_NVIC_GetEnableIRQ);		///< test get enable interrupt on NVIC
    RUN_TEST(irq_unity_test_NVIC_SetGetPriority);	///< test get/set interrupt priority on NVIC
    RUN_TEST(irq_unity_test_NVIC_SetGetPendingIRQ);	///< test get/set pending interrupt on NVIC
    RUN_TEST(irq_unity_test_Interrupt_trigerring);	///< test interrupt triggering on NVIC
    RUN_TEST(irq_unity_test_disable_all_Interrupt);	///< test disable all interrupt
    RUN_TEST(irq_unity_test_close);			        ///< test irq driver closer

    timer_init();
    TEST_MESSAGE("IRQ test: end");
    return UNITY_END();
}
