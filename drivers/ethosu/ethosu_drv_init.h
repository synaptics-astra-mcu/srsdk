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

#ifndef _ETHOSU_DRV_INIT_H_
#define _ETHOSU_DRV_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

/**
 * @brief Initialize EthosU driver, reset the sticky bit, register to IRQ interrupt handler
 *
 * @return none
 */
int ethosu_drv_init(uint32_t sem_max_timeout);

/**
 * @brief EthosU NPU core reset (set sticky bit to 1)
 *
 * @return none
 */
void ethosu_reset(void);

/**
 * @brief Wait till Ethos reset is complete
 *
 * @return 0 - timed-out on waiting for reset status, 1 - reset succeeded
 */
bool ethosu_drv_wait_for_reset(void);

void ethosu_semaphore_set_sem_timeout(uint32_t timeout);
void ethosu_semaphore_set_mutex_timeout(uint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif  /// _ETHOSU_DRV_INIT_H_
