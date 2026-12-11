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
 * @file    watchdog_lld_slowclk.c
 *
 * @brief   This file contains the slowclk/CMSDK watchdog low-level functions
 *
 * @details
 */

/****************************** Include files *********************************/
#include "watchdog_lld_slowclk.h"
#include "syna_device.h"
#include "hw_reg_macro.h"

ROM_FUNC void wdg_lld_start_slowclk(uint32_t base_addr, uint32_t timeout_ticks)
{
    /* Clear retained state before (re)start to avoid reset-loop on post-reboot slowclk path. */
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_CTRL_OFFSET, 0);
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_INTCLR_OFFSET, 1);
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_LOAD_OFFSET, timeout_ticks);
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_CTRL_OFFSET,
                 WATCHDOG_SLOWCLK_CTRL_INTEN_MASK |
                 WATCHDOG_SLOWCLK_CTRL_RESEN_MASK);
}

ROM_FUNC void wdg_lld_stop_slowclk(uint32_t base_addr)
{
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_CTRL_OFFSET, 0);
}

ROM_FUNC void wdg_lld_refresh_slowclk(uint32_t base_addr)
{
    hw_reg_write(base_addr + WATCHDOG_SLOWCLK_INTCLR_OFFSET, 1);
}
