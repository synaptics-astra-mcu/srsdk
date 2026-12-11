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
 * @file    timer_internal.h
 *
 * @brief    This file contains exported definitions, variable and function declarations
 *              of the Timer driver
 *
 * @details
 */

#ifndef _TIMER_INTERNAL_H_
#define _TIMER_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "timer.h"
#include "syna_device.h"

/* The System Counter runs on the CPU_CNT_CLK, FPGA: 3MHz, Chip: 24MHz */
#define TIMER_TICK_TO_MS(tick,clock_freq)       ((tick * 1000) / clock_freq)
#define TIMER_MS_TO_TICK(ms,clock_freq)         ((ms) * ((clock_freq) / 1000))
#define TIMER_MIN_US                            50
#define TIMER_MAX_TVALUE                        (INT32_MAX)     /* Defines maximum number of ticks available. */
#define TIMER_MAX_WAIT                          10              /* Defines up to how many loop arounds are acceptable for wait syscount low value */

#define TIMER_SYSTEM_TIMER_ENABLE_IMASK         0x3         /* CNTP_CTL.IMASK = 1 & CNTP_CTL.ENABLE = 1 */
#define TIMER_SYSTEM_TIMER_DISABLE              0x2         /* CNTP_CTL.IMASK = 1 & CNTP_CTL.ENABLE = 0 */
#define TIMER_SYSTEM_TIMER_DISABLE_IMASK        0x1         /* CNTP_CTL.IMASK = 0 & CNTP_CTL.ENABLE = 1 */
#define TIMER_CMSDK_TIMER_CLEAR_TIMERINTEN      0x1         /* TimerIntEn = 0 & Enable = 1 */

/* The timebased Timer register field CNTP_TVAL defines the timeout value and is signed 32-bit
*  The clock frequency divided by 1,000,000 gives us the number of ticks per us
*/
#define MAX_DELAY_US(clock_freq)                ((((uint64_t)TIMER_MAX_TVALUE * 1000000) / (clock_freq)))
#define TIMER_CLK_RATIO                         0.125               /* CPU_CNT_CLK is 1/8 of CPU_CLK */
#define TIMER_OVERHEAD_TICKS                    (uint32_t)((TIMER_OVERHEAD_CPU_TICKS) * (TIMER_CLK_RATIO))
#define TIMER_OVERHEAD_CPU_TICKS                700                 /* Amount of overhead ticks in CPU_CLK ticks */

#define US_TO_TVALUE(us, clk_freq)                 (((uint64_t)us * clk_freq) / 1000000)
#define TVALUE_TO_US(reload_value, clk_freq)       (((uint64_t)reload_value * 1000000) / (clk_freq))
#define TICKS_TO_TVALUE(ticks, clk_freq)           (((uint64_t)ticks * clk_freq) / configTICK_RATE_HZ)
#define TVALUE_TO_TICKS(reload_value, clk_freq)    (((uint64_t)(reload_value) * configTICK_RATE_HZ) / (clk_freq))
#define TIMER_GET_BASE_BY_ID(timer_hw, _id)         (timer_hw->sys_timer_dev[_id].base_addr )
#define TIMER_GET_IRQ_BY_ID(timer_hw, _id)          (timer_hw->sys_timer_dev[_id].irq_num)
#define TIMER_GET_CLK_ID(timer_hw, _id)             (timer_hw->sys_timer_dev[_id].clk_id)
#define GET_SYS_COUNTER_BASE_ADDRESS(timer_hw)      (timer_hw->counter_dev.base_addr)
#define GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, _id)    (timer_hw->slowclk_timer_dev[(_id - TIMER_HW_MAX_SYS_TIMERS)].base_addr)
#define SLOWCLK_TIMER_GET_IRQ(timer_hw, _id)             (timer_hw->slowclk_timer_dev[(_id - TIMER_HW_MAX_SYS_TIMERS)].irq_num)
#define SLOWCLK_TIMER_GET_CLK_ID(timer_hw, _id)          (timer_hw->slowclk_timer_dev[(_id - TIMER_HW_MAX_SYS_TIMERS)].clk_id)
#define MAX_SYSTEM_TIMER_INSTANCES(timer_hw)        (timer_hw->max_system_timer_instances)
#define MAX_SLOWCLK_TIMER_INSTANCES(timer_hw)       (timer_hw->max_slowclk_timer_instances)
#define MAX_TIMER_INSTANCES(timer_hw)               (MAX_SYSTEM_TIMER_INSTANCES(timer_hw) + MAX_SLOWCLK_TIMER_INSTANCES(timer_hw))

/* Contains information for each individual timer */
typedef struct timer_inst_t {
    uint32_t usg_cnt;               /* Number of times the timer is used */
    timer_event event;              /* Current timer event */
    timer_callback callback;        /* Callback function */
    volatile timer_status status;   /* Current status of the timer */
    uint32_t clk_freq;              /* clock frequency */
    timer_mode mode;                 /* whether the timer is one shot or periodic */
} timer_inst_t;

/* hw_context_t holds timer_dev hw device context */
typedef struct {
    int initialized;
    int timer_all_busy_count;
    uint32_t max_system_timer_instances;
    uint32_t max_slowclk_timer_instances;
    device_base_t sys_timer_dev[TIMER_HW_MAX_SYS_TIMERS];
    device_base_t counter_dev;
    device_base_t slowclk_timer_dev[TIMER_HW_MAX_CMSDK_TIMERS];
    timer_inst_t timer_inst_list[TIMER_HW_MAX_TIMERS];
} timer_dev_t;


#ifdef __cplusplus
}
#endif

#endif  /* _TIMER_INTERNAL_H_ */
