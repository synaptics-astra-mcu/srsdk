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
 * @file	irq_test.c
 *
 * @brief	This file contains functions to unit test the IRQ driver
 * @details The tests are for the API testing only
 */

//****************************** Include files *********************************

#include <stdio.h>
#include "irq.h"
#include "irq_test.h"
#include "syna_device.h"


//**************************** Macro definitions *******************************

#define INT_GUARD_TIME							(0x5000)
#define INT_TEST_IRQ_1_ID						2
#define INT_TEST_IRQ_2_ID						5


//************************ Local Variable Definitions **************************

volatile static uint32_t interrupt_received = 0;
uint32_t int_test1_handler, int_test2_handler;


//**************************** Function definitions ****************************

/**
 * @brief	Timer interrupt handlers
 *
 * @return	None
 */
void TIMER0_Test_Handler(void)
{
    interrupt_received = 1;
    printf("Got Test 0 interrupt \n");
}

void TIMER2_Test_Handler(void)
{
    interrupt_received = 1;
    printf("Got Test 3 interrupt\n");
}


/**
 * @brief initialize IRQ driver
 *
 * @return IRQ_TEST_RC_OK
 */
uint32_t irq_test_init(void)
{
    uint32_t i;

    // set default priorities
    for (i = 0; i < 496; i++)
    {
        NVIC_SetPriority((IRQn_Type)i, 0);
        NVIC_ClearPendingIRQ((IRQn_Type)i);
        NVIC_DisableIRQ((IRQn_Type)i);
    }

    int_test1_handler = NVIC_GetVector((IRQn_Type)INT_TEST_IRQ_1_ID);
    int_test2_handler = NVIC_GetVector((IRQn_Type)INT_TEST_IRQ_2_ID);

    NVIC_SetVector((IRQn_Type)INT_TEST_IRQ_1_ID, (uint32_t)TIMER0_Test_Handler);
    NVIC_SetVector((IRQn_Type)INT_TEST_IRQ_2_ID, (uint32_t)TIMER2_Test_Handler);

    printf("%s OK\n", __func__);
    return IRQ_TEST_RC_OK;
}

/**
 * @brief initialize IRQ driver
 *
 * @return IRQ_TEST_RC_OK
 */
uint32_t irq_test_close(void)
{
    uint32_t i;

    for (i = 0; i < 496; i++)
    {
        NVIC_SetPriority((IRQn_Type)i, 0);
        NVIC_ClearPendingIRQ((IRQn_Type)i);
        NVIC_DisableIRQ((IRQn_Type)i);
    }

    NVIC_SetVector((IRQn_Type)INT_TEST_IRQ_1_ID, int_test1_handler);
    NVIC_SetVector((IRQn_Type)INT_TEST_IRQ_2_ID, int_test1_handler);

    printf("%s OK\n", __func__);
    return IRQ_TEST_RC_OK;
}

/**
 * @brief	test NVIC enable IRQ API
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_EnableIRQ(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;

    NVIC_EnableIRQ(irq_num);

    // Check that the interrupt is enabled
    if (NVIC_GetEnableIRQ(irq_num))
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test NVIC disable IRQ API
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_DisableIRQ(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;

    NVIC_DisableIRQ(irq_num);

    // Check that the interrupt is disabled
    if (NVIC_GetEnableIRQ(irq_num) == 0)
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test NVIC get enable IRQ API
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_GetEnableIRQ(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;

    NVIC_EnableIRQ(irq_num);

    // Check that the interrupt is enabled
    if (NVIC_GetEnableIRQ(irq_num))
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test NVIC set/get interrupt priority
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_SetGetPriority(void)
{
    int irq1_num = INT_TEST_IRQ_1_ID;
    uint32_t irq1_priority = 2;
    int irq2_num = INT_TEST_IRQ_2_ID;
    uint32_t irq2_priority = 7;

    NVIC_SetPriority(irq1_num, irq1_priority);
    NVIC_SetPriority(irq2_num, irq2_priority);

    if ((NVIC_GetPriority(irq1_num) == irq1_priority) && (NVIC_GetPriority(irq2_num) == irq2_priority))
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test NVIC set get pending interrupt test
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_NVIC_SetGetPendingIRQ(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;

    NVIC_DisableIRQ(irq_num);
    NVIC_ClearPendingIRQ(irq_num);
    NVIC_SetPendingIRQ(irq_num);

    if (!NVIC_GetPendingIRQ(irq_num))
    {
        return IRQ_TEST_RC_FAIL;
    }

    NVIC_ClearPendingIRQ(irq_num);

    if (!NVIC_GetPendingIRQ(irq_num))
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test NVIC interrupt triggering
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_Interrupt_trigerring(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;
    int irq_num_1 = INT_TEST_IRQ_2_ID;

    // Prepare and Enable interrupt 1
    interrupt_received = 0;
    NVIC_SetPendingIRQ(irq_num);
    NVIC_EnableIRQ(irq_num);

    while (!interrupt_received)
        ;

    // received interrupt - verify the pending was cleared or fail
    if (NVIC_GetPendingIRQ(irq_num))
        return IRQ_TEST_RC_FAIL;

    // Prepare and Enable interrupt 2
    interrupt_received = 0;
    NVIC_EnableIRQ(irq_num_1);
    NVIC_SetPendingIRQ(irq_num_1);

    while (!interrupt_received)
        ;

    // received interrupt - verify the pending was cleared else fail
    if (!NVIC_GetPendingIRQ(irq_num_1))
    {
        printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}

/**
 * @brief	test disable all interrupt
 *
 * @return	IRQ_TEST_RC_OK/FAIL
 */
uint32_t irq_test_disable_all_Interrupt(void)
{
    int irq_num = INT_TEST_IRQ_1_ID;
    uint32_t irq_restore, interrupt_guardtime = 0;

    // Disable all interrupt
    //__disable_irq();
    irq_restore = irq_disable_all();

    // Prepare and Enable interrupt 1
    interrupt_received = 0;
    NVIC_SetPendingIRQ(irq_num);
    NVIC_EnableIRQ(irq_num);

    while ((!interrupt_received) && (interrupt_guardtime++ < INT_GUARD_TIME))
        ;

    if (!NVIC_GetPendingIRQ(irq_num))
        return IRQ_TEST_RC_FAIL;

    // Enable back all interrupts
    interrupt_guardtime = 0;

    //__enable_irq();
    irq_restore_all(irq_restore);

    while ((!interrupt_received) && (interrupt_guardtime++ < INT_GUARD_TIME))
        ;

    if (!NVIC_GetPendingIRQ(irq_num))
    {
        //printf("%s OK\n", __func__);
        return IRQ_TEST_RC_OK;
    }

    return IRQ_TEST_RC_FAIL;
}
