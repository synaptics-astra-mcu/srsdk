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
 * @file irq.c
 *
 * @brief Implementation of general IRQ functionalities
 *
 * @details The SR100 chip will use the ARM Cortex-M55 NVIC (Nested Vector Interrupt Controller).
 * The FW BSP includes the CMSIS core layer with the following functions to enable & disable interrupts,
 * register interrupt handlers and specify their priority.
 *
 */

//****************************** Include files *********************************

// #include "RTE_Components.h"
#include "syna_device.h"
#include "irq.h"
#include "dev_common.h"


//**************************** Macro Definitions *******************************

#define IRQ_CORTEX_LOWEST_PRIORITY				((1UL <<__NVIC_PRIO_BITS) - 1UL)
#define IRQ_DEFAULT_INT_PRIORITY				(IRQ_CORTEX_LOWEST_PRIORITY - 1)	// 1 above the lowest


//*************************** Variable Definitions *****************************

//**************************** Function definitions ****************************

/**
 * @brief	Function initialize IRQ component
 * @return	no return value
 * @note	MUST be called during system initialization
 *
 * 		We do not use sub priority - not recommended by FreeRTOS
 * 		__NVIC_PRIO_BITS -- this is the number of priority bits we have ( 3 bits MSB, 8 priorities )
 * 		Initialize all interrupts ( beside watch dog ) to IRQ_DEFAULT_INT_PRIORITY(6)
 *
 * 		configMAX_SYSCALL_INTERRUPT_PRIORITY - is used by Free RTOS to mask BASEPRI,
 * 		for us 159  = 9F
 * 		3 MSB are 101 - so priority 4,5,6,7 can be masked by RTOS
 * 		7 is the lowest
 * 		6 default for all interrupts
 *
 */
INIT_CODE void irq_init(void)
{
	uint32_t i;

	__disable_irq();

	//sub priority always zero
	NVIC_SetPriorityGrouping(0);

	//
	for (i = 2; i < IRQ_NUMBER_OF_INTERRUPTS_ENTRIES; i++)
	{
		NVIC_SetPriority((IRQn_Type)i, IRQ_DEFAULT_INT_PRIORITY);
	}

	NVIC_SetPriority(PendSV_IRQn,  IRQ_CORTEX_LOWEST_PRIORITY);
	NVIC_SetPriority(SysTick_IRQn, IRQ_CORTEX_LOWEST_PRIORITY);

	__enable_irq();
}

/**
 * @brief	Function that disable all interrupts
 *
 * @return	The current state of the priority mask bit from the Priority Mask Register.
 */
ISR_CODE uint32_t irq_disable_all(void)
{
	uint32_t primask = __get_PRIMASK();

	__disable_irq();
	return primask;
}

/**
 * @brief	Function that enable interrupts of given priority
 *
 * @return	no return value.
 */
ISR_CODE void irq_restore_all(uint32_t primask)
{
	__set_PRIMASK(primask);
}
