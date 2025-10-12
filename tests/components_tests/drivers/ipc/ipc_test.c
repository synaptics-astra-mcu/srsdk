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
 * @file	i2s_test.c
 *
 * @brief	This file contains functions to unit test the I2S driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************
#include "ipc_test.h"
#include "ipc.h"
#include "ipc_internal.h"
#include "lp_top_registers.h"
#include "clk.h"
#include "region_defs.h"

//**************************** Macro definitions *******************************

#define TOTAL_NUM_OF_INTERRUPTS                           (IPC_NUM_OF_INTERRUPTS_PER_CORE * 2)

//************************ Local Variable Definitions **************************

static uint8_t triggers_list[TOTAL_NUM_OF_INTERRUPTS] = {0};

//**************************** Static function definitions ****************************

/**
 * @brief IRQ function for testing - writes the trigger that wakes it in a list
 */
void ipc_test_irq(uint32_t trigger_num)
{
    triggers_list[trigger_num] = 1;
}

/**
 * @brief Looping over all triggers and verify all of them woke
 */
static void ipc_test_init_all_triggers()
{
    for(int i = 0 ; i < TOTAL_NUM_OF_INTERRUPTS ; i++)
    {
        NVIC_DisableIRQ((IRQn_Type)(IPC_REGULAR_TRIGGERn + i));
        NVIC_ClearPendingIRQ((IRQn_Type)(IPC_REGULAR_TRIGGERn + i));
        IPC_CLEAR_TRIGGER_NUM(IPC_REGULAR_TRIGGER_NUMBER+i);
        NVIC_EnableIRQ((IRQn_Type)(IPC_REGULAR_TRIGGERn + i));
    }
}

/**
 * @brief Returns the pointer of the specified mailbox
 */
static t_mailbox_st *ipc_test_get_self_mb_pointer(uint32_t core, en_ipc_msg_prio prio)
{
    if (prio == ipc_msg_prio_regular && core == IPC_OTHER_CORE)
        return ipc_params.receive_mb.regular;
    if (prio == ipc_msg_prio_urgent && core == IPC_OTHER_CORE)
        return ipc_params.receive_mb.urgent;
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
    if (prio == ipc_msg_prio_regular && core == CORE_LX7)
        return ipc_params.receive_lx7_mb.regular;
    if (prio == ipc_msg_prio_urgent && core == CORE_LX7)
        return ipc_params.receive_lx7_mb.urgent;
#endif
    return NULL;
}

/**
 * @brief 	Sets new IRQ function to the IPC
 */
static void ipc_test_register_irq_func(ipc_irq_func func)
{
    ipc_params.irq_func = func;
}

/**
 * @brief Sets the ipc IRQ function to deafult function in ipc.c
 */
static void ipc_test_set_irq_to_default()
{
    ipc_params.irq_func = ipc_default_isr;
}

//**************************** Function definitions ****************************

/**
 * Full header in ipc_test.h
 */
uint32_t ipc_test_init()
{
    uint32_t rc = IPC_TEST_RC_OK;
    if(ipc_init() != IPC_RC_OK)
        rc = IPC_TEST_RC_FAIL;
    return rc;
}

/**
 * Full header in ipc_test.h
 */
uint32_t ipc_test_test_all_triggers()
{
    uint32_t rc = IPC_TEST_RC_OK;
    uint8_t i;

    // set test IRQ func
    ipc_test_register_irq_func(ipc_test_irq);
    ipc_test_init_all_triggers();

    // Trigger all interrupts
    for (i = 0 ; i < TOTAL_NUM_OF_INTERRUPTS ; i++)
    {
        hw_reg_write_field(IPC_TRIGGER_ADDR_RECEIVE(i), IPC_TRIGGER_REG_POS, IPC_TRIGGER_REG_WIDTH, ipc_trigger_stat_set);
        vTaskDelayUs(100);		// time to handle interrupts
    }

    // Verify all triggers calls succeed
    for(i = 0 ; i < TOTAL_NUM_OF_INTERRUPTS ; i++)
    {
        if(triggers_list[i] != 1)
            rc = IPC_TEST_RC_FAIL;
    }
    ipc_test_set_irq_to_default();
    return rc;
}

/**
 * Full header in ipc_test.h
 */
uint32_t ipc_test_check_mb_pointer_validity()
{
    uint32_t rc = IPC_TEST_RC_OK;
    t_mailbox_st *mb;
    uint32_t mb_addr;			// to avoid warnings

    // Test if regular mailbox is in the limits of VM shared memory
    mb = ipc_test_get_self_mb_pointer(IPC_OTHER_CORE, ipc_msg_prio_regular);
    mb_addr = (uint32_t)mb;								// to avoid warnings

#if IPC_SELF_CORE == SR100_CORE_CM55
    if (mb_addr < VM0_BASE_ADDRESS || mb_addr > VM1_END_ADDRESS)
        rc = IPC_TEST_RC_FAIL;
    mb = ipc_test_get_self_mb_pointer(IPC_OTHER_CORE, ipc_msg_prio_urgent);
    mb_addr = (uint32_t)mb;								// to avoid warnings
    if (mb_addr < VM0_BASE_ADDRESS || mb_addr > VM1_END_ADDRESS)
        rc = IPC_TEST_RC_FAIL;

#elif IPC_SELF_CORE == SR100_CORE_CM4_FP
    if (mb_addr < LP_PROC_MEM0_START || mb_addr >= LP_PROC_MEM1_LIMIT)
        rc = IPC_TEST_RC_FAIL;
    mb = ipc_test_get_self_mb_pointer(IPC_OTHER_CORE, ipc_msg_prio_urgent);
    mb_addr = (uint32_t)mb;								// to avoid warnings
    if (mb_addr < LP_PROC_MEM0_START || mb_addr >= LP_PROC_MEM1_LIMIT)
        rc = IPC_TEST_RC_FAIL;
#endif
    return rc;
}
