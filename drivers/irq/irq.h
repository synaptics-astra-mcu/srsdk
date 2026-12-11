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
 * @file	irq.h
 * @brief	General irq functionalities
 * @details	Header file of IRQ driver, contains definitions, function declarations for IRQ
 */

#ifndef _IRQ_H_
#define _IRQ_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "dev_common.h"
#include "syna_device.h"

//**************************** Macro definitions *******************************

#define PRIO_GROUP								2

#define IRQ_CORTEX_LOWEST_PRIORITY				((1UL << __NVIC_PRIO_BITS) - 1UL)
#define IRQ_DEFAULT_INT_PRIORITY				(IRQ_CORTEX_LOWEST_PRIORITY - 1U)	// 1 above the lowest

//*************************** Function Declarations ****************************

typedef int (*irq_func_t)(unsigned int param);

/**
 * @brief	Initialize the IRQ component
 *
 * @note	MUST be called during system initialization
 */
void irq_init(void);

/**
 * @brief	Set IRQ priority for a given IRQ number
 *
 * @param	irq      - IRQ number
 * @param	priority - new priority value
 *
 * @return	0 on success
 */
ISR_CODE int irq_set_priority(uint32_t irq, uint32_t priority);

/**
 * @brief	Register an IRQ with callback and parameter
 *
 * @param	irq      IRQ number
 * @param	priority IRQ priority
 * @param	cb_func  Callback function
 * @param	cb_param Callback parameter
 *
 * @return	0 on success, negative on failure
 */
int irq_request(unsigned int irq, unsigned int priority,
                irq_func_t cb_func, unsigned int cb_param);

/**
 * @brief	Release a previously requested IRQ
 *
 * @param	irq IRQ number
 *
 * @return	0 on success, negative on failure
 */
int irq_release(unsigned int irq);

/**
 * @brief	Enable a specific IRQ
 */
int irq_enable(unsigned int irq);

/**
 * @brief	Disable a specific IRQ
 */
int irq_disable(unsigned int irq);

/**
 * @brief	Disable all interrupts (legacy compatibility API).
 * @detais	Equivalent to irq_disable_save(). Kept for backward compatibility.
 *
 * @return	interrupt mask of previously enabled interrupts
 */
uint32_t irq_disable_all(void);

/**
 * @brief	Restore interrupts (legacy compatibility API).
 * @detais	Equivalent to irq_restore(). Kept for backward compatibility.
 *
 * @param	prio - mask of interrupts to restore
 */
void irq_restore_all(uint32_t primask);

/**
 * @brief	clear pending interrupt state for a given IRQ
 *
 * @param	irq - IRQ number to clear pending state
 */
int irq_clear_pending(unsigned int irq);

/**
 * @brief	Disable global IRQ and return previous IRQ status
 */
uint32_t irq_disable_save(void);

/**
 * @brief	Restore global IRQ based on saved status
 */
void irq_restore(uint32_t val);


#ifdef __cplusplus
}
#endif

#endif     // _IRQ_H_
