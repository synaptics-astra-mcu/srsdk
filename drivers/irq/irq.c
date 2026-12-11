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
#include "arch_irq.h"

//**************************** Macro Definitions *******************************

//*************************** Variable Definitions *****************************

//**************************** Function definitions ****************************

extern int soc_register_handler(uint32_t irq, irq_func_t handler, unsigned int param);

/* SoC-owned hook for architecture-specific IRQ defaults (e.g. PendSV/SysTick on ARM).
 * Keep generic IRQ driver free of core-specific IRQ symbols. */
__attribute__((weak)) void soc_irq_arch_init(void)
{
}

static int soc_unregister_handler(uint32_t irq)
{
	return soc_register_handler(irq, NULL, 0U);
}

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
	uint32_t primask = arch_irq_disable_save();

	// sub priority always zero
	(void)arch_irq_set_priority_grouping(0);

	for (i = 2; i < IRQ_NUMBER_OF_INTERRUPTS_ENTRIES; i++) {
		arch_irq_set_priority(i, IRQ_DEFAULT_INT_PRIORITY);
	}

	soc_irq_arch_init();

	arch_irq_restore(primask);
}

int irq_request(unsigned int irq, unsigned int priority,
                irq_func_t cb_func, unsigned int cb_param)
{
	if (!cb_func) {
		return -1;
	}

	if (soc_register_handler(irq, cb_func, cb_param) != 0) {
		return -1;
	}

	arch_irq_set_priority(irq, priority);
	return 0;
}

int irq_release(unsigned int irq)
{
	(void)soc_unregister_handler(irq);
	arch_irq_disable(irq);
	return 0;
}

int irq_enable(unsigned int irq)
{
	return arch_irq_enable(irq);
}

int irq_disable(unsigned int irq)
{
	return arch_irq_disable(irq);
}

int irq_clear_pending(unsigned int irq)
{
	return arch_irq_clear_pending(irq);
}

ISR_CODE int irq_set_priority(uint32_t irq, uint32_t priority)
{
	NVIC_SetPriority((IRQn_Type)irq, priority);
	return 0;
}

/**
 * @brief	Function that disable all interrupts
 *
 * @return	The current state of the priority mask bit from the Priority Mask Register.
 */
ISR_CODE uint32_t irq_disable_all(void)
{
	/* Backward-compatible alias for architecture-abstracted API. */
	return arch_irq_disable_save();
}

/**
 * @brief	Function that enable interrupts of given priority
 *
 * @return	no return value.
 */
ISR_CODE void irq_restore_all(uint32_t primask)
{
	/* Backward-compatible alias for architecture-abstracted API. */
	arch_irq_restore(primask);
}

uint32_t irq_disable_save(void)
{
	return arch_irq_disable_save();
}

void irq_restore(uint32_t val)
{
	arch_irq_restore(val);
}
