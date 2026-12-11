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
 * @file	hw_sem.h
 *
 * @brief	This file containes all hardware semphores functions prototypes and related defines
 *
 */

#ifndef _HW_SEM_H_
#define _HW_SEM_H_

#ifdef __cplusplus
extern "C" {
#endif

/// Core ID:
#define HW_SEM_CORE_ID						SR100_CORE

/// Semaphores ID (0-3) allocation:
typedef enum hw_semaphore{
	HW_SEM_ID_UART = 0,
	HW_SEM_ID_PLL_SW = 1,
	/* Max of HW_SEM_NUMBER_OF_SEMAPHORES */
}en_hw_semaphore;

/// Return codes:
#define HW_SEM_REQ_SUCCESS					0
#define HW_SEM_TIMEOUT						1
#define HW_SEM_INVALID_SEM_ID				2

/**
 * @brief	request hardware semaphore
 * @param 	sem_id		Any ID between 0-(HW_SEM_NUMBER_OF_SEMAPHORES - 1)
 * @param	core_id		Any ID between 1-15
 * @param	timeout		timeout in rtos ticks resolution
 *
 * @return	0 when success in obtaining the semaphore, error code in case of invalid ID or timeout
 */
uint32_t hw_sem_req(uint8_t sem_id,uint8_t core_id, uint32_t timeout);

/**
 * @brief	Release the hardware semaphore
 * @param 	sem_id		Any ID between 0-(HW_SEM_NUMBER_OF_SEMAPHORES - 1)
 * @param	core_id		Any ID between 1-15s
 */
void hw_sem_rel(uint8_t sem_id, uint8_t core_id);

/**
 * @brief	request hardware semaphore
 * @param 	sem_id		Any ID between 0-(HW_SEM_NUMBER_OF_SEMAPHORES - 1)
 *
 * @return	0 when semaphore is free, else holders ID (1-15)
 */
uint32_t hw_sem_status(uint8_t sem_id);

#ifdef __cplusplus
}
#endif

#endif	// _HW_SEM_H_
