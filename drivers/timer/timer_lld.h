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
 * @file    timer_lld.h
 *
 * @brief    This file contains the system timer rom function declarations
 *
 * @details
 */
#ifndef _TIMER_LLD_H
#define _TIMER_LLD_H

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files *********************************/
#include <stdint.h>
/***************************** Type definitions *******************************/
/**
 * @enum timer_lld_status
 * @brief Enumeration for timer status.
 */
typedef enum {
    TIMER_LLD_STATUS_OK = 0,              /* Timer Operation Success */
    TIMER_LLD_ERROR_UNKNOWN = -1,         /* Timer Unknown Error */
    TIMER_LLD_ERROR_BUSY = -2,            /* Timer Busy Error */
    TIMER_LLD_ERROR_NOT_INITIALIZED = -3, /* Timer driver not initialized */
    TIMER_LLD_ERROR_UNSUPPORTED = -4,     /* Timer Unsupported Error */
} timer_lld_status;

/*************************** Function Declarations ****************************/

/**
 * @brief        Initializes system timer register sequence
 * @param[in]    base_addr base address of specific system timer
 * @return        None
 */
void timer_lld_system_timer_init(uint32_t base_addr, uint32_t clk_freq);

/**
 * @brief        Configures set of registers to start system timer.
 * @param[in]    base_addr base address of system timer
 * @param[in]    timeout_value    timeout value in clock cycles
 * @param[in]    value    value to be loaded into CNTP_CTL offset.
 * @return        None
 */
void timer_lld_system_timer_start(uint32_t base_addr,
                                                    uint32_t timeout_value,
                                                    uint32_t value);

/**
 * @brief        Configures registers to stop the system timer.
 * @param[in]    base_addr base address of system timer
 * @return        None
 */
void timer_lld_system_timer_stop(uint32_t base_addr);

/**
 * @brief        Retrieves remaining timer value in the system timer.
 * @param[in]    base_addr base address of system timer
 * @return         remaining timeout value
 */
uint32_t timer_lld_system_timer_get_tvalue(uint32_t base_addr);

/**
 * @brief        Sets the CTRL register of system timer.
 * @param[in]    base_addr base address of system timer
 * @param[in]    status value to be set in CTRL register
 * @return        None
 */
void timer_lld_system_timer_set_ctrl_register(uint32_t base_addr,
                                            uint32_t status);

/**
 * @brief        Configures set of registers to start system timer in auto inc mode.
 * @param[in]    base_addr base address of system timer
 * @param[in]    timeout_value    timeout value in clock cycles
 * @param[in]    value    value to be loaded into CNTP_AIVAL_RELOAD offset.
 * @return        None
 */
void timer_lld_system_timer_autoinc_start(uint32_t base_addr, uint32_t timeout_value, uint32_t value);

/**
 * @brief        Retrieves remaining reload value in the auto inc mode.
 * @param[in]    base_addr base address of system timer
 * @return         remaining timeout value
 */
uint32_t timer_lld_system_timer_get_rvalue(uint32_t base_addr);

/**
 * @brief        Configures registers to clear the auto increment bit.
 * @param[in]    base_addr base address of system timer
 * @return    None
 */
void timer_lld_system_timer_autoinc_clear(uint32_t base_addr);

/**
 * @brief        Initializes slow clock timer register sequence
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
void timer_lld_slowclk_timer_init(uint32_t base_addr);

/**
 * @brief        Configures set of registers to start slow clock timer
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    timeout_value   timeout value in clock cycles
 * @return        None
 */
void timer_lld_slowclk_timer_start(uint32_t base_addr,
                                uint32_t timeout_value);

/**
 * @brief        Sets slow clock timer's INTCLEAR register to 1 to
 * clear/disable interrupt.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
void timer_lld_slowclk_timer_disable_interrupt(uint32_t base_addr);

/**
 * @brief        Retrieves current status of slow clock timer interrupt.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
uint32_t timer_lld_slowclk_timer_get_interrupt_status(uint32_t base_addr);

/**
 * @brief        Resets the CTRL register to zero.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
void timer_lld_slowclk_timer_reset_ctrl_register(uint32_t base_addr);

/**
 * @brief        Sets the enable bit of CTRL register that momentiarly
 * stops/ restarts the slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    status    status to set the enable bit.
 * @return        None
 */
void timer_lld_slowclk_timer_set_ctrl_register_enable_bit(uint32_t base_addr,
                                                        int status);

/**
 * @brief        Sets the RELOAD register of slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    reloadValue value to be loaded into RELAOD register
 * @return        None
 */
void timer_lld_slowclk_timer_set_reload_register(uint32_t base_addr,
                                                uint32_t reloadValue);

/**
 * @brief        Sets the VALUE register of slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    reloadValue value to be loaded into VALUE register
 * @return        None
 */
void timer_lld_slowclk_timer_set_value_register(uint32_t base_addr,
                                                uint32_t reloadValue);

/**
 * @brief        Retrieves remaining timer value  in the slow clock
 * timer.
 * @param[in]    base_addr base address of slow clock timer
 * @return         remaining timeout value
 */
uint32_t timer_lld_slowclk_timer_get_tvalue(uint32_t base_addr);

/**
 * @brief        Initializes system counter register sequence
 * @param[in]    base_addr base address of system counter
 * @return        TIMER_LLD_STATUS_OK    -    Operation Success
 */
timer_lld_status timer_lld_system_counter_init(uint32_t base_addr);

/**
 * @brief        Get the current system count
 * @param[in]    base_addr base address of system counter
 * @param[out]    p_syscount_low pointer to system count (low)
 * @param[out]    p_syscount_high pointer to system count (high)
 * @return        TIMER_LLD_STATUS_OK            - Operation
 * Success
 * @return        TIMER_ERROR_NOT_INITIALIZED    - Timer Error Not
 * Initialized
 */
timer_lld_status timer_lld_get_system_count(uint32_t base_addr, uint32_t *p_syscount_low,
                                            uint32_t *p_syscount_high);

#ifdef __cplusplus
}
#endif

#endif /* _TIMER_LLD_H */