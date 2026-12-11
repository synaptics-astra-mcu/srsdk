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
 * @file    watchdog_lld.h
 *
 * @brief    This file contains the watchdog timer rom function declarations
 *
 * @details
 */
#ifndef _WATCHDOG_LLD_H
#define _WATCHDOG_LLD_H

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files *********************************/
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
/*************************** Function Declarations ****************************/

/**
 * @brief        Initializes system counter register sequence
 * @param[in]    base_addr base address of system counter
 * @return       None
 */
void wdg_lld_init(uint32_t base_addr );

/**
 * @brief        Sets timeout value and enables watchdog timer.
 * @param[in]    base_addr ctrl base address of watchdog timer
 * @param[in]    timeout_ticks timeout value in ticks
 * @return       None
 */
void wdg_lld_start(uint32_t base_addr, uint32_t timeout_ticks);

/**
 * @brief        Disables and Stops the watchdog timer
 * @param[in]    base_addr ctrl base address of watchdog timer
 * @return       None
 */
void wdg_lld_stop(uint32_t base_addr);

/**
 * @brief        Refreshes the watchdog timer
 * @param[in]    base_addr refresh base address of watchdog timer
 * @return       None
 */
void wdg_lld_refresh(uint32_t base_addr);

#ifdef __cplusplus
}
#endif

#endif    /* _WATCHDOG_LLD_H_ */
