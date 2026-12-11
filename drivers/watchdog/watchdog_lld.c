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
 * @file    watchdog_lld.c
 *
 * @brief    This file contains the implementation of the watchdog timer rom functions
 *
 * @details
 */

/****************************** Include files *********************************/
#include "watchdog_lld.h"
#include "syna_device.h"
#include "hw_reg_macro.h"

ROM_FUNC void wdg_lld_init(uint32_t base_addr)
{
    if(HW_REG_FIELD_READ(base_addr, SYSCOUNT_CTRL_CNTCR, EN)){
        return;
    }
    /* Documentation @ https://developer.arm.com/documentation/101370/0000/System-time-components/System-Counter/Counter-operation?lang=en */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, EN, 0)                /* Disable the system counter by clearing CNTCR.EN */
    hw_reg_write(base_addr + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET, 0);    /* Set counter value to zero by clearing CNTCV_LOW & CNTCV_HIGH */
    hw_reg_write(base_addr + SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET, 0);
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, INTRMASK, 0)            /* Disable interrupt by clearing CNTCR.INTRCLR */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, SCEN, 0)                /* Disable scale by clearing CNTCR.SCEN */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, EN, 1)                /* Enable the counter by setting CNTCR.EN = 1 */
}

ROM_FUNC void wdg_lld_start(uint32_t base_addr, uint32_t timeout_ticks)
{
    hw_reg_write(base_addr + WATCHDOG_CTRL_WOR_OFFSET, timeout_ticks);    /* Set timeout value */
    HW_REG_FIELD_WRITE(base_addr, WATCHDOG_CTRL_WCS, Enable, 1)            /* Enable & Start the watchdog timer */
}

ROM_FUNC void wdg_lld_stop(uint32_t base_addr)
{
    HW_REG_FIELD_WRITE(base_addr, WATCHDOG_CTRL_WCS, Enable, 0)            /* Disable & Stop the watchdog timer */
}

ROM_FUNC void wdg_lld_refresh(uint32_t base_addr)
{
    hw_reg_write(base_addr + WATCHDOG_REF_WRR_OFFSET, 1);    /* Refresh watchdog by writing any value to this register */
}
