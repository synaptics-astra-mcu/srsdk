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
 * @file syna_system_init.c
 * @brief System initialization functions
 * @details    This file contains the system initialization functions
*/

#include <assert.h>
#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "clk.h"
#include "irq.h"
#include "syna_system_init.h"
#include "logger.h"
#include "board.h"

void clk_init(void)
{
    /* init clock tree */
    clk_init_tree(check_pll_bypass() ? CLK_PLL_CFG_BYPASS : CLK_PLL_CFG_MID_PLUS);
    SystemCoreClockUpdate();                       /* set system clock */
}

int syna_system_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* Init system clocks. */
    clk_init();

    /* Init interrupt controller. */
    irq_init();

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "System initialization complete without errors.\n");
    }

    return rc;
}

void syna_hash(void)
{
    LOG_INFO(LOG_MOD_SYSTEM, "M52:: Build Date %s Time %s Commit %s\n", BUILD_DATE, BUILD_TIME, GIT_COMMIT_HASH);
}