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

//**************************** Macro definitions *******************************

#define PRIO_GROUP								2
#define IRQ_NUMBER_OF_INTERRUPTS_ENTRIES 		128


//*************************** Function Declarations ****************************

/**
 * @brief	Initialize the IRQ component
 *
 * @note	MUST be called during system initialization
 */
void irq_init(void);

/**
 * @brief	disables all interrupts
 * @detais	This function disables all interrupts
 *
 * @return	interrupt mask of previously enabled interrupts
 */
uint32_t irq_disable_all(void);

/**
 * @brief	restore interrupts
 * @detais	This function restores interrupts
 *
 * @param	prio - mask of interrupts to restore
 */
void irq_restore_all(uint32_t primask);


#ifdef __cplusplus
}
#endif

#endif     // _IRQ_H_
