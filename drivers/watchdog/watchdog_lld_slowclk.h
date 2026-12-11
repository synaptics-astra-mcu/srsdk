/* SPDX-License-Identifier: Apache-2.0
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
 * @file    watchdog_lld_slowclk.h
 *
 * @brief   Slowclk/CMSDK watchdog low-level function declarations
 */

#ifndef _WATCHDOG_LLD_SLOWCLK_H
#define _WATCHDOG_LLD_SLOWCLK_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief        Sets timeout value and enables watchdog timer.
 * @param[in]    base_addr ctrl base address of watchdog timer
 * @param[in]    timeout_ticks timeout value in ticks
 * @return       None
 */
void wdg_lld_start_slowclk(uint32_t base_addr, uint32_t timeout_ticks);


/**
 * @brief        Disables the watchdog timer.
 * @param[in]    base_addr control base address of slowclk/CMSDK watchdog timer
 * @return       None
 */
void wdg_lld_stop_slowclk(uint32_t base_addr);

/**
 * @brief        Refreshes the watchdog timer using slow clock
 * @param[in]    base_addr control base address of slowclk/CMSDK watchdog timer
 * @return       None
 */
void wdg_lld_refresh_slowclk(uint32_t base_addr);

#ifdef __cplusplus
}
#endif

#endif /* _WATCHDOG_LLD_SLOWCLK_H */
