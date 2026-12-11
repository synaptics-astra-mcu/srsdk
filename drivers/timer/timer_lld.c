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
 * @file    timer_lld.c
 *
 * @brief    This file contains the implementation of the system timer rom functions
 *
 * @details
 */

/****************************** Include files *********************************/
#include <stdbool.h>
#include "syna_device.h"
#include "timer_lld.h"
#include "hw_reg_macro.h"

/**
 * @brief        Initializes system timer register sequence
 * @param[in]    base_addr base address of specific system timer
 * @return        None
 */
ROM_FUNC void timer_lld_system_timer_init(uint32_t base_addr, uint32_t clk_freq)
{

    /* Disable interrupt by setting CNTP_CTL.IMASK = 1 (IMPORTANT - otherwise the interrupt will constantly trigger) */
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_CTL, IMASK, 1);
    /* Disable autoinc by clearing CNTP_AIVAL_CTL.EN */
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_AIVAL_CTL, EN, 0);
    /* Set counter frequency by setting CNTFRQ with a Hz value (does not actually affect the timer) */
    hw_reg_write(base_addr + TIMER0_CNTFRQ_OFFSET, clk_freq);
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_CTL, ENABLE, 1);
}

/**
 * @brief        Configures set of registers to start system timer.
 * @param[in]    base_addr base address of system timer
 * @param[in]    timeout_value    timeout value in clock cycles
 * @param[in]    value    value to be loaded into CNTP_CTL offset.
 * @return        None
 */
ROM_FUNC void timer_lld_system_timer_start(uint32_t base_addr, uint32_t timeout_value, uint32_t value)
{
    /* Set timeout value in clock cycles by setting CNTP_TVAL */
    hw_reg_write(base_addr + TIMER0_CNTP_TVAL_OFFSET, timeout_value);
    hw_reg_write(base_addr + TIMER0_CNTP_CTL_OFFSET, value);
}

/**
 * @brief        Configures registers to clear the auto increment bit.
 * @param[in]    base_addr base address of system timer
 * @return    None
 */
ROM_FUNC void timer_lld_system_timer_autoinc_clear(uint32_t base_addr)
{
    HW_REG_FIELD_CLEAR(base_addr, TIMER0_CNTP_AIVAL_CTL, CLR);
}

/**
 * @brief        Configures set of registers to start system timer in auto inc mode.
 * @param[in]    base_addr base address of system timer
 * @param[in]    timeout_value    timeout value in clock cycles
 * @param[in]    value    value to be loaded into CNTP_AIVAL_RELOAD offset.
 * @return        None
 */
ROM_FUNC void timer_lld_system_timer_autoinc_start(uint32_t base_addr, uint32_t timeout_value, uint32_t value)
{
    /* Set timeout value in clock cycles by setting CNTP_AIVAL_RELOAD */
    hw_reg_write(base_addr + TIMER0_CNTP_AIVAL_RELOAD_OFFSET, timeout_value);
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_AIVAL_CTL, EN, 1);
    hw_reg_write(base_addr + TIMER0_CNTP_CTL_OFFSET, value);
}

/**
 * @brief        Configures registers to stop the system timer.
 * @param[in]    base_addr base address of system timer
 * @return    None
 */
ROM_FUNC void timer_lld_system_timer_stop(uint32_t base_addr)
{
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_CTL, IMASK, 1);
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_AIVAL_CTL, EN, 0);     /* Disable autoinc by clearing CNTP_AIVAL_CTL.EN */
    HW_REG_FIELD_WRITE(base_addr, TIMER0_CNTP_CTL, ENABLE, 0);
    HW_REG_FIELD_CLEAR(base_addr, TIMER0_CNTP_AIVAL_CTL, CLR);
}

/**
 * @brief        Sets the CTRL register of system timer.
 * @param[in]    base_addr base address of system timer
 * @param[in]    status value to be set in CTRL register
 * @return        None
 */
ROM_FUNC void timer_lld_system_timer_set_ctrl_register(uint32_t base_addr, uint32_t status)
{
    hw_reg_write(base_addr + TIMER0_CNTP_CTL_OFFSET, status);
}

/**
 * @brief        Retrieves remaining timer value in the system timer.
 * @param[in]    base_addr base address of system timer
 * @return         remaining timeout value
 */
ROM_FUNC uint32_t timer_lld_system_timer_get_tvalue(uint32_t base_addr)
{
    /* Get remaining timeout value in clock cycles by getting CNTP_TVAL */
    return hw_reg_read(base_addr + TIMER0_CNTP_TVAL_OFFSET);
}

/**
 * @brief        Retrieves remaining reload value in the auto inc mode.
 * @param[in]    base_addr base address of system timer
 * @return         remaining timeout value
 */
ROM_FUNC uint32_t timer_lld_system_timer_get_rvalue(uint32_t base_addr)
{
    /* Get remaining timeout value in clock cycles by getting CNTP_AIVAL */
    uint32_t pct_low, pct_high, aival_low, aival_high;

    pct_low = hw_reg_read(base_addr + TIMER0_CNTPCT_31_0_OFFSET);
    pct_high = hw_reg_read(base_addr + TIMER0_CNTPCT_63_32_OFFSET);
    uint64_t pct = ((uint64_t)pct_high << 32) | pct_low;
    aival_low = hw_reg_read(base_addr + TIMER0_CNTP_AIVAL_31_0_OFFSET);
    aival_high = hw_reg_read(base_addr + TIMER0_CNTP_AIVAL_63_32_OFFSET);
    uint64_t aival = ((uint64_t)aival_high << 32) | aival_low;
    return (uint32_t)(aival - pct);
}

/**
 * @brief        Initializes slow clock timer register sequence
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_init(uint32_t base_addr)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_CTRL_OFFSET, 0);
    hw_reg_write(base_addr + TIMER_SLOWCLK_VALUE_OFFSET, 0);
    hw_reg_write(base_addr + TIMER_SLOWCLK_RELOAD_OFFSET, 0);
    hw_reg_write(base_addr + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);
}

/**
 * @brief        Configures set of registers to start slow clock timer
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    timeout_value   timeout value in clock cycles
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_start(uint32_t base_addr, uint32_t timeout_value)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_VALUE_OFFSET, timeout_value);    /* Set value to same as reload */
    hw_reg_write(base_addr + TIMER_SLOWCLK_RELOAD_OFFSET, timeout_value);    /* Program reload to the same value as value before starting the timer */
    HW_REG_FIELD_WRITE(base_addr, TIMER_SLOWCLK_CTRL, TimerIntEn, 1);       /* Enable interrupt by setting TimerIntEn */
    HW_REG_FIELD_WRITE(base_addr, TIMER_SLOWCLK_CTRL, Enable, 1);            /* Enable timer by setting Enable */
}

/**
 * @brief        Sets slow clock timer's INTCLEAR register to 1 to clear/disable interrupt.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_disable_interrupt(uint32_t base_addr)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);    /* INTCLEAR - Timer interrupt. Write one to clear. */
}

/**
 * @brief        Retrieves current status of slow clock timer interrupt.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
ROM_FUNC uint32_t timer_lld_slowclk_timer_get_interrupt_status(uint32_t base_addr)
{
    return hw_reg_read(base_addr + TIMER_SLOWCLK_INTCLEAR_OFFSET);
}

/**
 * @brief        Sets the RELOAD register of slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    reloadValue value to be loaded into RELAOD register
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_set_reload_register(uint32_t base_addr, uint32_t reloadValue)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_RELOAD_OFFSET, reloadValue);    /* Program reload to the same value as value before starting the timer */
}

/**
 * @brief        Sets the VALUE register of slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    reloadValue value to be loaded into VALUE register
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_set_value_register(uint32_t base_addr, uint32_t reloadValue)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_VALUE_OFFSET, reloadValue);    /* Set value to same as reload (must for Free running) */
}

/**
 * @brief        Sets the enable bit of CTRL register that momentiarly stops/ restarts the slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @param[in]    status    status to set the enable bit.
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_set_ctrl_register_enable_bit(uint32_t base_addr, int status)
{
    HW_REG_FIELD_WRITE(base_addr, TIMER_SLOWCLK_CTRL, Enable, status);
}

/**
 * @brief        Resets the CTRL register to zero.
 * @param[in]    base_addr base address of slow clock timer
 * @return        None
 */
ROM_FUNC void timer_lld_slowclk_timer_reset_ctrl_register(uint32_t base_addr)
{
    hw_reg_write(base_addr + TIMER_SLOWCLK_CTRL_OFFSET, 0);
}

/**
 * @brief        Retrieves remaining timer value  in the slow clock timer.
 * @param[in]    base_addr base address of slow clock timer
 * @return         remaining timeout value
 */
ROM_FUNC uint32_t timer_lld_slowclk_timer_get_tvalue(uint32_t base_addr)
{
    return hw_reg_read(base_addr + TIMER_SLOWCLK_VALUE_OFFSET);        /* Get remaining timeout value in clock cycles by getting CNTP_TVAL */
}

/**
 * @brief        Initializes system counter register sequence
 * @param[in]    base_addr base address of system counter
 * @return        TIMER_LLD_STATUS_OK    -    Operation Success
 */
ROM_FUNC timer_lld_status timer_lld_system_counter_init(uint32_t base_addr)
{

    /* Check if the System Counter has already been initialized */
    if (HW_REG_FIELD_READ(base_addr, SYSCOUNT_CTRL_CNTCR, EN)) {
        return TIMER_LLD_STATUS_OK;
    }

    /* Documentation @ https://developer.arm.com/documentation/101370/0000/System-time-components/System-Counter/Counter-operation?lang=en */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, EN, 0);                /* Disable the system counter by clearing CNTCR.EN */
    hw_reg_write(base_addr + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET, 0);            /* Set counter value to zero by clearing CNTCV_LOW & CNTCV_HIGH */
    hw_reg_write(base_addr + SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET, 0);
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, INTRMASK, 0);    /* Disable interrupt by clearing CNTCR.INTRCLR */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, SCEN, 0);            /* Disable scale by clearing CNTCR.SCEN */
    HW_REG_FIELD_WRITE(base_addr, SYSCOUNT_CTRL_CNTCR, EN, 1);                /* Enable the counter by setting CNTCR.EN = 1 */

    return TIMER_LLD_STATUS_OK;
}

/**
 * @brief        Get the current system count
 * @param[in]    base_addr base address of system counter
 * @param[out]    p_syscount_low pointer to system count (low)
 * @param[out]    p_syscount_high pointer to system count (high)
 * @return        TIMER_LLD_STATUS_OK        -    Operation Success
 * @return        TIMER_LLD_ERROR_NOT_INITIALIZED    -    Timer Error Not Initialized
 */
ROM_FUNC timer_lld_status timer_lld_get_system_count(uint32_t base_addr, uint32_t* p_syscount_low, uint32_t* p_syscount_high)
{
    bool initialized = HW_REG_FIELD_READ(base_addr, SYSCOUNT_CTRL_CNTCR, EN);

    if (!initialized)
        return TIMER_LLD_ERROR_NOT_INITIALIZED;

    *p_syscount_low = hw_reg_read(base_addr + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET);
    *p_syscount_high = hw_reg_read(base_addr + SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET);

    return TIMER_LLD_STATUS_OK;
}