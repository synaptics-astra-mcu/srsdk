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
 * @file	watchdog_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the Watchdog driver
 *
 * @details
 */

#ifndef _WATCHDOG_INTERNAL_H_
#define _WATCHDOG_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files *********************************/
#include <stdint.h>
#include "syna_device.h"
#include "watchdog.h"

/**************************** Macro definitions *******************************/

#define MAX_DELAY_SECONDS(clk_freq)                     ((UINT32_MAX) / (clk_freq))
#define SECONDS_TO_TICKS(seconds, clk_freq)             ((seconds) * (clk_freq))
#define GET_WATCHDOG_SYS_CNTR_BASE_ADDRESS(wdg_hw)      (wdg_hw->counter_dev.base_addr)
#define GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, _id)     (wdg_hw->wdg_dev[_id].base_addr)
#define GET_WATCHDOG_REF_BASE_ADDRESS(wdg_hw, _id)      (GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, _id) + wdg_hw->wdg_dev[_id].device_size)
#define GET_WATCHDOG_MAX_INSTANCES(wdg_hw)              (wdg_hw->max_wdg_instances)
#define GET_WATCHDOG_IRQ_BY_ID(wdg_hw, _id)             (wdg_hw->wdg_dev[_id].irq_num)
#define GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, _id)       (wdg_hw->wdg_dev[_id].reset_irq_num)

/* hw_context_t holds wdg_dev_t hw device context */
typedef struct {
    int initialized;
    int32_t max_wdg_instances;
    device_base_t counter_dev;
    device_base_t wdg_dev[WDG_MAX_INSTANCES];
    en_watchdog_status watchdog_status[WDG_MAX_INSTANCES];
} wdg_dev_t;

int32_t wdg_driver_event(e_driver_event event_id, void *msg);

#ifdef __cplusplus
}
#endif

#endif	// _WATCHDOG_INTERNAL_H_
