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
* \file    timer.c
*
* \brief   This file contains API and local functions of the generic Timer driver.
*
*/
#if CONFIG_MODULE_TIMER_ENABLED
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <string.h>
#include <stdint.h>
#include "timer_lld.h"
#include "irq.h"
#include "timer_internal.h"
#include "clk.h"
#include "FreeRTOS.h"
#include "task.h"
#include "irq.h"

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
/* Static Memory reserved for RAM Timer driver */
static timer_dev_t TIMER_DRIVER_ctx = { \
                .initialized = 0, .sys_timer_dev = SET_SYS_TIMER_HW(), \
                .counter_dev = SET_SYS_COUNTER_HW(), .slowclk_timer_dev = SET_SLOWCLK_TIMER_HW(), .max_system_timer_instances = TIMER_HW_MAX_SYS_TIMERS, .max_slowclk_timer_instances = TIMER_HW_MAX_CMSDK_TIMERS\
                };

#define TIMER_IRQ_DEFAULT_PRIORITY 6U

static int timer_irq_wrapper(unsigned int param)
{
    timer_isr_handler(param);
    return 0;
}

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/
/**
 * \brief Handle one-shot timer interrupt completion.
 *
 * Stops the corresponding timer instance, updates the callback event to
 * expired, invokes the registered callback if present, and returns the timer
 * instance to the idle state.
 *
 * \param timer_id Timer instance identifier that triggered the interrupt.
 */
static void timer_oneshot_isr_handler(uint32_t timer_id){
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer = &timer_hw->timer_inst_list[timer_id];

    if(timer_id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw)) {
        CALL_FUNC_NO_RETURN(irq_disable(TIMER_GET_IRQ_BY_ID(timer_hw, timer_id)));
        timer_lld_system_timer_set_ctrl_register((uint32_t)(TIMER_GET_BASE_BY_ID(timer_hw, timer_id)), TIMER_SYSTEM_TIMER_DISABLE);
        __ISB();
        __DSB();
        timer_lld_system_timer_set_ctrl_register((uint32_t)(TIMER_GET_BASE_BY_ID(timer_hw, timer_id)), TIMER_SYSTEM_TIMER_ENABLE_IMASK);
    }
    else {
        CALL_FUNC_NO_RETURN(irq_disable(SLOWCLK_TIMER_GET_IRQ(timer_hw, timer_id)));
        timer_lld_slowclk_timer_disable_interrupt((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)));
        __ISB();
        __DSB();
        timer_lld_slowclk_timer_reset_ctrl_register((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)));
    }
    timer->event = TIMER_EXPIRED;
    if (timer->callback) {
        timer->callback(timer_id, timer->event);
        timer->callback = NULL;
    }
    timer->status = TIMER_IDLE;
}

/**
 * \brief Handle a periodic timer interrupt.
 *
 * Clears the active interrupt source for the timer instance and invokes the
 * registered callback without returning the timer instance to idle.
 *
 * \param timer_id Timer instance identifier that triggered the interrupt.
 */
static void timer_periodic_isr_handler(uint32_t timer_id)
{
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer = &timer_hw->timer_inst_list[timer_id];
    if(timer_id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw)) {
        timer_lld_system_timer_autoinc_clear((uint32_t)(TIMER_GET_BASE_BY_ID(timer_hw, timer_id)));
        __ISB();
        __DSB();
    }
    else {
        do{
            timer_lld_slowclk_timer_disable_interrupt((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)));
            __ISB();
            __DSB();
        } while(timer_lld_slowclk_timer_get_interrupt_status((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id))));
    }
    if (timer->callback) {
        timer->callback(timer_id, timer->event);
    }
}

/**
 * \brief Top-level timer ISR dispatcher.
 *
 * Routes the interrupt to the one-shot or periodic handler based on the
 * configured timer mode.
 *
 * \param timer_id Timer instance identifier that triggered the interrupt.
 */
ROM_FUNC void timer_isr_handler(uint32_t timer_id)
{
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer = &timer_hw->timer_inst_list[timer_id];

    if(timer->mode == TIMER_MODE_PERIODIC){
        timer_periodic_isr_handler(timer_id);
    }
    else if (timer->mode == TIMER_MODE_ONE_SHOT){
        timer_oneshot_isr_handler(timer_id);
    }
}

/**
 * \brief Initialize the timer driver and all timer instances.
 *
 * Initializes the system counter, system timers, and slow-clock timers, then
 * marks the driver context as ready for use.
 *
 * \return int32_t `TIMER_NO_ERROR` on success.
 */
ROM_FUNC int32_t timer_init(void)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer;
    uint32_t id = 0;
    uint32_t clk_freq = 0;

    if (timer_hw->initialized)
        return TIMER_NO_ERROR;

    for (id = 0; id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw); id++) {
        irq_request(TIMER_GET_IRQ_BY_ID(timer_hw, id), TIMER_IRQ_DEFAULT_PRIORITY,
                    timer_irq_wrapper, id);
    }

    timer_lld_system_counter_init(GET_SYS_COUNTER_BASE_ADDRESS(timer_hw));
    for (id = 0; id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw); id++) {
        timer = &timer_hw->timer_inst_list[id];
        timer->status  =   TIMER_IDLE;
        timer->usg_cnt =   0;
        timer->event   =   TIMER_EXPIRED;
        timer->callback=   NULL;
        CALL_FUNC(irq_disable(TIMER_GET_IRQ_BY_ID(timer_hw, id)));
        CALL_FUNC(clk_get_rate(TIMER_GET_CLK_ID(timer_hw, id), &clk_freq));
        timer->clk_freq = clk_freq;
        timer_lld_system_timer_init(TIMER_GET_BASE_BY_ID(timer_hw, id), clk_freq);
    }
    for (; id < MAX_TIMER_INSTANCES(timer_hw); id++) {
        timer = &timer_hw->timer_inst_list[id];
        timer->status  =   TIMER_IDLE;
        timer->usg_cnt =   0;
        timer->event   =   TIMER_EXPIRED;
        timer->callback=   NULL;
        CALL_FUNC(clk_get_rate(SLOWCLK_TIMER_GET_CLK_ID(timer_hw, id), &clk_freq));
        timer->clk_freq = clk_freq;
        CALL_FUNC(irq_disable(SLOWCLK_TIMER_GET_IRQ(timer_hw, id)));
        timer_lld_slowclk_timer_init(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, id));
    }
    timer_hw->timer_all_busy_count = 0;
    timer_hw->initialized  = 1;
    return TIMER_NO_ERROR;
}

/**
 * \brief Get an idle system-timer instance.
 *
 * Searches the system timer pool for an idle timer, marks it running, and
 * returns its identifier.
 *
 * \param timer_id Output pointer for the selected timer instance identifier.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
static int32_t timer_get_idle_timer(int32_t *timer_id)
{
    uint32_t id = 0;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    CALL_FUNC(vTaskSuspendAll());
    for(id = 0; id < MAX_TIMER_INSTANCES(timer_hw); id++) {
        timer_inst_t *timer = &timer_hw->timer_inst_list[id];
        if (timer->status == TIMER_IDLE) {
            timer->status = TIMER_RUNNING;
            *timer_id = id;
            CALL_FUNC(xTaskResumeAll());
            return TIMER_NO_ERROR;
        }
    }
    CALL_FUNC(xTaskResumeAll());
    timer_hw->timer_all_busy_count++;
    return TIMER_ERROR_TIMER_BUSY;
}

/**
 * \brief Program and start a timer instance with a reload value.
 *
 * Configures callback, mode, usage statistics, and hardware start sequence for
 * either a system timer or slow-clock timer instance.
 *
 * \param id            Timer instance identifier.
 * \param val_reload    Reload value expressed in timer counts.
 * \param callback_func Callback invoked on timer event.
 * \param mode          Timer operating mode.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
static int32_t timer_start_reload(int32_t id, uint32_t val_reload, timer_callback callback_func, timer_mode mode)
{
    int32_t ret;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer = &timer_hw->timer_inst_list[id];

    if (!val_reload || val_reload >= INT32_MAX)
    {
        timer->status = TIMER_IDLE;
        return TIMER_ERROR_INVALID_TIMEOUT;
    }

    timer->mode = mode;
    timer->callback = callback_func;
    timer->usg_cnt++;

    if (id < (int32_t)MAX_SYSTEM_TIMER_INSTANCES(timer_hw)) {
        CALL_FUNC(irq_clear_pending(TIMER_GET_IRQ_BY_ID(timer_hw, id)));
        if (timer->mode == TIMER_MODE_ONE_SHOT) {
            timer_lld_system_timer_start(TIMER_GET_BASE_BY_ID(timer_hw, id), val_reload, TIMER_SYSTEM_TIMER_DISABLE_IMASK);
        }
        else {
            timer_lld_system_timer_autoinc_start(TIMER_GET_BASE_BY_ID(timer_hw, id), val_reload, TIMER_SYSTEM_TIMER_DISABLE_IMASK);
        }
        CALL_FUNC(irq_enable(TIMER_GET_IRQ_BY_ID(timer_hw, id)));
    }
    else {
        CALL_FUNC(irq_clear_pending(SLOWCLK_TIMER_GET_IRQ(timer_hw, id)));
        timer_lld_slowclk_timer_start(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, id), val_reload);
        CALL_FUNC(irq_enable(SLOWCLK_TIMER_GET_IRQ(timer_hw, id)));
    }

    return TIMER_NO_ERROR;
}

/**
 * \brief Wait for a running timer instance to complete.
 *
 * Polls timer status until the instance leaves the running state or a maximum
 * wait threshold is exceeded.
 *
 * \param timer_id Timer instance identifier to wait on.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
static int32_t timer_wait_aux(int32_t timer_id)
{
    int32_t ret;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer;
    int32_t status = 0;
    uint32_t syscount_low_start, syscount_high_start;
    uint32_t syscount_low_end, syscount_high_end;
    timer = &timer_hw->timer_inst_list[timer_id];

    timer_get_system_count(&syscount_low_start, &syscount_high_start);
    while (timer->status == TIMER_RUNNING) {
        timer_get_system_count(&syscount_low_end, &syscount_high_end);
        if ((syscount_high_end - syscount_high_start) > TIMER_MAX_WAIT) {
            status = 1;
            break;
        }
    }

    if(!status)
        ret = TIMER_NO_ERROR;
    else
        ret = TIMER_ERROR_TIMEOUT_WAIT;
    return ret;
}

/**
 * \brief Get an idle slow-clock timer instance.
 *
 * Searches the slow-clock timer pool for an idle timer, marks it running, and
 * returns its identifier.
 *
 * \param timer_id Output pointer for the selected timer instance identifier.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
static int32_t timer_slowclk_get_idle_timer(int32_t *timer_id)
{
    uint32_t id;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    CALL_FUNC(vTaskSuspendAll());
    for(id = MAX_SYSTEM_TIMER_INSTANCES(timer_hw); id < MAX_TIMER_INSTANCES(timer_hw); id++) {
        timer_inst_t *timer = &timer_hw->timer_inst_list[id];
        if (timer->status == TIMER_IDLE) {
            timer->status = TIMER_RUNNING;
            *timer_id = id;
            CALL_FUNC(xTaskResumeAll());
            return TIMER_NO_ERROR;
        }
    }
    CALL_FUNC(xTaskResumeAll());
    return TIMER_ERROR_TIMER_BUSY;
}

/**
 * \brief Wait for a slow-clock timer event using hardware interrupt status.
 *
 * Starts the slow-clock timer, polls until it expires or times out, then
 * resets the slow-clock timer control state.
 *
 * \param timer_id   Slow-clock timer instance identifier.
 * \param val_reload Reload value expressed in timer counts.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
static int32_t timer_slowclk_wait_aux(int32_t timer_id, uint32_t val_reload)
{
    int32_t status = 0;
    int32_t ret;
    uint32_t syscount_low_start, syscount_high_start;
    uint32_t syscount_low_end, syscount_high_end;
    timer_inst_t *timer;
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);

    timer = &timer_hw->timer_inst_list[timer_id];
    timer_lld_slowclk_timer_start(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id), val_reload);
    timer_get_system_count(&syscount_low_start, &syscount_high_start);
    while (timer_lld_slowclk_timer_get_interrupt_status(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) == 0) {
        timer_get_system_count(&syscount_low_end, &syscount_high_end);
        if ((syscount_high_end - syscount_high_start) > TIMER_MAX_WAIT) {
            status = 1;
            break;
        }
    }
    timer_lld_slowclk_timer_disable_interrupt((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)));
    timer_lld_slowclk_timer_reset_ctrl_register((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)));
    timer->status = TIMER_IDLE;

    if(!status)
        ret = TIMER_NO_ERROR;
    else
        ret = TIMER_ERROR_TIMEOUT_WAIT;
    return ret;
}

/**
 * \brief Read the remaining raw timer value from a timer instance.
 *
 * Returns the remaining hardware timer count for system or slow-clock timers,
 * using the appropriate low-level register access path.
 *
 * \param id               Timer instance identifier.
 * \param remaining_tvalue Output pointer for the remaining timer value.
 *
 * \return int32_t `TIMER_NO_ERROR` on success.
 */
static int32_t timer_get_remaining_tvalue(uint32_t id, uint32_t *remaining_tvalue)
{
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer = &timer_hw->timer_inst_list[id];

    if(id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw)){
        if(timer->mode == TIMER_MODE_PERIODIC) {
            *remaining_tvalue = timer_lld_system_timer_get_rvalue(TIMER_GET_BASE_BY_ID(timer_hw, id)); /* Get remaining timeout value in clock cycles by getting CNTP_AIVAL_RELOAD */
        }
        else{
            *remaining_tvalue = timer_lld_system_timer_get_tvalue(TIMER_GET_BASE_BY_ID(timer_hw, id));
        }
    }
    else
        *remaining_tvalue = timer_lld_slowclk_timer_get_tvalue(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, id));
    return TIMER_NO_ERROR;
}

/**
 * \brief Start a system timer using a timeout expressed in ticks.
 *
 * \param timeout_ticks Timeout duration in scheduler ticks.
 * \param callback_func Callback invoked on timer event.
 * \param timer_id      Output pointer for the allocated timer identifier.
 * \param mode          Timer operating mode.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_start_ticks(uint32_t timeout_ticks, timer_callback callback_func, uint32_t *timer_id, timer_mode mode)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    int32_t id = -1;
    int32_t ret = TIMER_ERROR_TIMER_BUSY;
    timer_inst_t *timer;
    uint64_t timer_div = 0;
    uint64_t max_timeout_div = (uint64_t)TIMER_MAX_TVALUE;
    if ((ret = timer_get_idle_timer(&id)) < 0)
        return ret;

    timer = &timer_hw->timer_inst_list[id];
    timer_div = TICKS_TO_TVALUE(timeout_ticks, timer->clk_freq);
    *timer_id = id;
    if(timer_div <= 0 || timer_div >= max_timeout_div) {
        timer->status = TIMER_IDLE;
        return TIMER_ERROR_INVALID_TIMEOUT;
    }
    return timer_start_reload(id, (uint32_t)timer_div, callback_func, mode);
}

/**
 * \brief Start a system timer using a timeout expressed in microseconds.
 *
 * \param timeout_us    Timeout duration in microseconds.
 * \param callback_func Callback invoked on timer event.
 * \param timer_id      Output pointer for the allocated timer identifier.
 * \param mode          Timer operating mode.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_start_us(uint32_t timeout_us, timer_callback callback_func, uint32_t *timer_id, timer_mode mode)
{
    int32_t ret;
    int32_t id = -1;
    uint64_t timer_div;
    uint64_t max_timeout_div, min_timeout_div;
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    if ((ret = timer_get_idle_timer(&id)) < 0)
        return ret;

    timer = &timer_hw->timer_inst_list[id];
    *timer_id = id;

    max_timeout_div = (uint64_t)TIMER_MAX_TVALUE;
    min_timeout_div = US_TO_TVALUE(TIMER_MIN_US, timer->clk_freq);

    timer_div = US_TO_TVALUE(timeout_us, timer->clk_freq);
    if ((timer_div < min_timeout_div) || (timer_div >= max_timeout_div)) {
        timer->status = TIMER_IDLE;
        return TIMER_ERROR_INVALID_TIMEOUT;
    }

    return timer_start_reload(id, (uint32_t)timer_div, callback_func, mode);
}

/**
 * \brief Perform a blocking wait using a tick-based timeout.
 *
 * \param timeout_ticks Timeout duration in scheduler ticks.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_wait_ticks(uint32_t timeout_ticks)
{
    int32_t ret;
    int32_t id = -1;

    ret = timer_start_ticks(timeout_ticks, NULL, &id, TIMER_MODE_ONE_SHOT);
    if(ret != TIMER_NO_ERROR)
        return ret;
    return timer_wait_aux(id);
}

/**
 * \brief Perform a blocking wait using a microsecond timeout.
 *
 * \param timeout_us Timeout duration in microseconds.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_wait_us(uint32_t timeout_us)
{
    int32_t id = -1;
    int32_t ret;

    ret = timer_start_us(timeout_us, NULL, &id, TIMER_MODE_ONE_SHOT);
    if(ret != TIMER_NO_ERROR)
        return ret;
    return timer_wait_aux(id);
}

/**
 * \brief Stop an active timer instance.
 *
 * Disables the corresponding interrupt source, stops the underlying hardware
 * timer, and marks the timer as idle with a cancelled event state.
 *
 * \param id Timer instance identifier.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_stop(uint32_t id)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    if (id >= MAX_TIMER_INSTANCES(timer_hw))
        return TIMER_ERROR_INVALID_ID;

    timer_inst_t *timer = &timer_hw->timer_inst_list[id];
    if (timer->status == TIMER_UNINITIALIZED)
        return TIMER_ERROR_NOT_INITIALIZED;
    if(id < MAX_SYSTEM_TIMER_INSTANCES(timer_hw)) {
        CALL_FUNC_NO_RETURN(irq_clear_pending(TIMER_GET_IRQ_BY_ID(timer_hw, id)));
        timer_lld_system_timer_stop(TIMER_GET_BASE_BY_ID(timer_hw, id));
    }
    else {
        CALL_FUNC_NO_RETURN(irq_clear_pending(SLOWCLK_TIMER_GET_IRQ(timer_hw, id)));
        timer_lld_slowclk_timer_disable_interrupt((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, id)));
        __ISB();
        __DSB();
        timer_lld_slowclk_timer_reset_ctrl_register((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, id)));
    }
    timer->status = TIMER_IDLE;
    timer->event = TIMER_CANCELLED;
    return TIMER_NO_ERROR;
}

/**
 * \brief Get the current status of a timer instance.
 *
 * \param id           Timer instance identifier.
 * \param timer_status Output pointer for the current timer status.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_get_status(uint32_t id, timer_status* timer_status)
{
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    if (id >= MAX_TIMER_INSTANCES(timer_hw))
        return TIMER_ERROR_INVALID_ID;
    timer = &timer_hw->timer_inst_list[id];
    *timer_status = timer->status;
    return TIMER_NO_ERROR;
}

/**
 * \brief Get the remaining timeout of a timer instance in ticks.
 *
 * \param id              Timer instance identifier.
 * \param remaining_ticks Output pointer for the remaining timeout in ticks.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_get_remaining_ticks(uint32_t id, uint32_t *remaining_ticks)
{
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    uint32_t remaining_tvalue;
    uint64_t rem_ticks;

    if (id >= MAX_TIMER_INSTANCES(timer_hw))
        return TIMER_ERROR_INVALID_ID;

    timer = &timer_hw->timer_inst_list[id];
    if (timer->status == TIMER_UNINITIALIZED)
        return TIMER_ERROR_NOT_INITIALIZED;

    timer_get_remaining_tvalue(id, &remaining_tvalue);
    rem_ticks = TVALUE_TO_TICKS(remaining_tvalue, timer->clk_freq);
    if(rem_ticks > UINT32_MAX)
        *remaining_ticks = UINT32_MAX;
    else
        *remaining_ticks = (uint32_t)rem_ticks;

    return TIMER_NO_ERROR;
}

/**
 * \brief Get the remaining timeout of a timer instance in microseconds.
 *
 * \param id           Timer instance identifier.
 * \param remaining_us Output pointer for the remaining timeout in microseconds.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_get_remaining_us(uint32_t id, uint32_t *remaining_us)
{
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    uint32_t remaining_tvalue;
    uint64_t rem_us;

    if (id >= MAX_TIMER_INSTANCES(timer_hw))
        return TIMER_ERROR_INVALID_ID;

    timer = &timer_hw->timer_inst_list[id];
    if (timer->status == TIMER_UNINITIALIZED)
        return TIMER_ERROR_NOT_INITIALIZED;

    timer_get_remaining_tvalue(id, &remaining_tvalue);
    rem_us = TVALUE_TO_US(remaining_tvalue, timer->clk_freq);
    if(rem_us > UINT32_MAX)
        *remaining_us = UINT32_MAX;
    else
        *remaining_us = (uint32_t)rem_us;

    return TIMER_NO_ERROR;
}

/**
 * \brief Get the usage count statistics for a timer instance.
 *
 * \param id      Timer instance identifier.
 * \param usg_cnt Output pointer for the usage count.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_get_statistics(uint32_t id, uint32_t* usg_cnt)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    if (id >= MAX_TIMER_INSTANCES(timer_hw))
        return TIMER_ERROR_INVALID_ID;

    *usg_cnt = timer_hw->timer_inst_list[id].usg_cnt;
    return TIMER_NO_ERROR;
}

/**
 * \brief Clear timer usage statistics for all timer instances.
 *
 * \return int32_t `TIMER_NO_ERROR` on success.
 */
ROM_FUNC int32_t timer_clear_statistics(void)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    for (int id = 0; id < MAX_TIMER_INSTANCES(timer_hw); id++){
        timer_hw->timer_inst_list[id].usg_cnt = 0;
    }
    timer_hw->timer_all_busy_count = 0;
    return TIMER_NO_ERROR;
}

/**
 * \brief Read the current free-running system counter value.
 *
 * \param p_syscount_low  Output pointer for the low 32 bits of the counter.
 * \param p_syscount_high Output pointer for the high 32 bits of the counter.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_get_system_count(uint32_t* p_syscount_low, uint32_t* p_syscount_high)
{
    uint32_t syscnt[2];
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);

    int32_t rc = timer_lld_get_system_count(GET_SYS_COUNTER_BASE_ADDRESS(timer_hw), &syscnt[0], &syscnt[1]);
    if(rc != TIMER_NO_ERROR)
        return TIMER_ERROR_NOT_INITIALIZED;
    *p_syscount_low = syscnt[0];
    *p_syscount_high = syscnt[1];
    return TIMER_NO_ERROR;
}

/**
 * \brief Start a slow-clock timer using a timeout expressed in ticks.
 *
 * \param timeout_ticks Timeout duration in scheduler ticks.
 * \param callback_func Callback invoked on timer event.
 * \param timer_id      Output pointer for the allocated timer identifier.
 * \param mode          Timer operating mode.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_start_ticks_slowclk(uint32_t timeout_ticks, timer_callback callback_func, uint32_t *timer_id, timer_mode mode)
{
    timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);
    int32_t ret = TIMER_ERROR_TIMER_BUSY;
    timer_inst_t *timer;
    uint64_t timer_div, max_timeout_div;

    if (MAX_SLOWCLK_TIMER_INSTANCES(timer_hw) <= 0)
        return TIMER_ERROR_INVALID_ID;

    ret = timer_slowclk_get_idle_timer(timer_id);
    if(ret != TIMER_NO_ERROR)
        return ret;

    timer = &timer_hw->timer_inst_list[*timer_id];
    timer_div = TICKS_TO_TVALUE(timeout_ticks, timer->clk_freq);
    max_timeout_div = (uint64_t)TIMER_MAX_TVALUE;

    if(timer_div <= 0 || timer_div >= max_timeout_div) {
        timer->status = TIMER_IDLE;
        return TIMER_ERROR_INVALID_TIMEOUT;
    }
    return timer_start_reload(*timer_id, (uint32_t)timer_div, callback_func, mode);
}

/**
 * \brief Perform a blocking wait using a slow-clock timer and tick-based timeout.
 *
 * \param timeout_ticks Timeout duration in scheduler ticks.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_wait_ticks_slowclk(uint32_t timeout_ticks)
{
    int32_t ret;
    int32_t id = -1;

    ret = timer_start_ticks_slowclk(timeout_ticks, NULL, &id, TIMER_MODE_ONE_SHOT);
    if(ret != TIMER_NO_ERROR)
        return ret;
    return timer_wait_aux(id);
}

/**
 * \brief Start a slow-clock timer using a timeout expressed in microseconds.
 *
 * \param timeout_us    Timeout duration in microseconds.
 * \param callback_func Callback invoked on timer event.
 * \param timer_id      Output pointer for the allocated timer identifier.
 * \param mode          Timer operating mode.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_start_us_slowclk(uint32_t timeout_us, timer_callback callback_func, uint32_t *timer_id, timer_mode mode)
{
    int32_t ret;
    int32_t id = -1;
    uint64_t timer_div, max_timeout_div, min_timeout_div;
    timer_inst_t *timer;
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);

    if (MAX_SLOWCLK_TIMER_INSTANCES(timer_hw) <= 0)
        return TIMER_ERROR_INVALID_ID;

    ret = timer_slowclk_get_idle_timer(timer_id);
    if(ret != TIMER_NO_ERROR)
        return ret;

    timer = &timer_hw->timer_inst_list[*timer_id];
    max_timeout_div = (uint64_t)TIMER_MAX_TVALUE;
    min_timeout_div = US_TO_TVALUE(TIMER_MIN_US, timer->clk_freq);

    timer_div = US_TO_TVALUE(timeout_us, timer->clk_freq);
    if ((timer_div < min_timeout_div) || (timer_div >= max_timeout_div)) {
        timer->status = TIMER_IDLE;
        return TIMER_ERROR_INVALID_TIMEOUT;
    }

    return timer_start_reload(*timer_id, (uint32_t)timer_div, callback_func, mode);
}

/**
 * \brief Perform a blocking wait using a slow-clock timer and microsecond timeout.
 *
 * \param timeout_us Timeout duration in microseconds.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_wait_us_slowclk(uint32_t timeout_us)
{
    int32_t id = -1;
    int32_t ret;

    ret = timer_start_us_slowclk(timeout_us, NULL, &id, TIMER_MODE_ONE_SHOT);
    if(ret != TIMER_NO_ERROR)
        return ret;
    return timer_wait_aux(id);
}

/**
 * \brief Deinitialize the timer driver and reset timer instance state.
 *
 * Stops all timer instances and clears runtime state in the driver context.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
ROM_FUNC int32_t timer_deinit(void)
{
    timer_dev_t *timer_hw = GET_DRIVER_CONTEXT(TIMER_DRIVER);
    timer_inst_t *timer;
    uint32_t id = 0;

    if (!timer_hw->initialized)
        return TIMER_ERROR_NOT_INITIALIZED;

    for (id = 0; id < MAX_TIMER_INSTANCES(timer_hw); id++) {
        timer = &timer_hw->timer_inst_list[id];
        timer_stop(id);
        timer->status  =   TIMER_IDLE;
        timer->usg_cnt =   0;
        timer->event   =   TIMER_EXPIRED;
        timer->callback=   NULL;
        timer->mode = TIMER_MODE_ONE_SHOT;
    }

    timer_hw->initialized = 0;
    return TIMER_NO_ERROR;
}

#if ( configUSE_TICKLESS_IDLE == 2 )

#define portMISSED_COUNTS_FACTOR                        ( 94UL )                /* Used the same value Free RTOS is using + 10 cycles */
#define portMAX_24_BIT_NUMBER                           ( 0xffffffffUL )        /* https://developer.arm.com/documentation/ddi0479/d/apb-components/apb-timer/programmers-model?lang=en */


/**
 * \brief The number of SysTick increments that make up one tick period.
 */
    PRIVILEGED_DATA static uint32_t ulTimerCountsForOneTick = 0;

/**
 * \brief The maximum number of tick periods that can be suppressed is
 * limited by the 32 bit resolution of the Slow Timer timer.
 */
    PRIVILEGED_DATA static uint32_t xMaximumPossibleSuppressedTicks = 0;

/**
 * \brief Compensate for the CPU cycles that pass while the SysTick is
 * stopped (low power functionality only).
 */
    PRIVILEGED_DATA static uint32_t ulStoppedTimerCompensation = 0;
#endif /* configUSE_TICKLESS_IDLE */

 /*****************************************************************************************************/


#if    (CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK)
int32_t slowclk_systick_instance;

/**
 * \brief Start the slow-clock timer instance used as the system tick source.
 *
 * \return int32_t `TIMER_NO_ERROR` on success, otherwise an error code.
 */
INIT_CODE int32_t timer_start_slow_clk_timer_as_systick(void)
{
    int32_t rc = TIMER_NO_ERROR;

    /* Calculate the constants required to configure the tick interrupt. */
    #if ( configUSE_TICKLESS_IDLE == 2 )
    {
        ulTimerCountsForOneTick = ( configSYSTICK_CLOCK_HZ / configTICK_RATE_HZ );
        xMaximumPossibleSuppressedTicks = portMAX_24_BIT_NUMBER / ulTimerCountsForOneTick;
        ulStoppedTimerCompensation = portMISSED_COUNTS_FACTOR / ( configCPU_CLOCK_HZ / configSYSTICK_CLOCK_HZ );
    }
    #endif /* configUSE_TICKLESS_IDLE */

    /* Start slow clock timer with 1mSec counting for SysTick. */
    rc = timer_slowclk_get_idle_timer(&slowclk_systick_instance);
    if (rc == TIMER_NO_ERROR) {
        rc = timer_start_reload(slowclk_systick_instance,
                                ((configSYSTICK_CLOCK_HZ/configTICK_RATE_HZ) - 1UL),
                                NULL,
                                TIMER_MODE_PERIODIC);
    }

    return rc;
}

#if ( configUSE_TICKLESS_IDLE == 2 )
    /**
     * \brief Suppress ticks and enter sleep for tickless idle operation.
     *
     * Reprograms the slow-clock timer used as SysTick, enters low-power sleep,
     * then restores tick accounting after wake-up.
     *
     * \param xExpectedIdleTime Number of OS tick periods expected to remain idle.
     */
    __attribute__( ( weak ) ) void vPortSuppressTicksAndSleep(uint32_t xExpectedIdleTime )
    {
        timer_dev_t *timer_hw = (timer_dev_t *)GET_DRIVER_CONTEXT(TIMER_DRIVER);
        uint32_t timer_id = slowclk_systick_instance;
        uint32_t ulReloadValue, ulCompleteTickPeriods, ulCompletedSysTickDecrements, ulSysTickDecrementsLeft;
        TickType_t xModifiableIdleTime;
        uint8_t counted_to_zero;

        /* Make sure the SysTick reload value does not overflow the counter. */
        if( xExpectedIdleTime > xMaximumPossibleSuppressedTicks )
        {
            xExpectedIdleTime = xMaximumPossibleSuppressedTicks;
        }

        /* Enter a critical section but don't use the taskENTER_CRITICAL()
         * method as that will mask interrupts that should exit sleep mode. */
        __asm volatile ( "cpsid i" ::: "memory" );
        __asm volatile ( "dsb" );
        __asm volatile ( "isb" );

        /* If a context switch is pending or a task is waiting for the scheduler
         * to be unsuspended then abandon the low power entry. */
        if( eTaskConfirmSleepModeStatus() == eAbortSleep )
        {
            /* Re-enable interrupts - see comments above the cpsid instruction
             * above. */
            __asm volatile ( "cpsie i" ::: "memory" );
        }
        else
        {
            /* Stop the SysTick momentarily.  The time the SysTick is stopped for
             * is accounted for as best it can be, but using the tickless mode will
             * inevitably result in some tiny drift of the time maintained by the
             * kernel with respect to calendar time. */
            //portNVIC_SYSTICK_CTRL_REG = ( portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT );
            HW_REG_FIELD_WRITE((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)), TIMER_SLOWCLK_CTRL, Enable, 0);

            /* Use the SysTick current-value register to determine the number of
             * SysTick decrements remaining until the next tick interrupt.  If the
             * current-value register is zero, then there are actually
             * ulTimerCountsForOneTick decrements remaining, not zero, because the
             * SysTick requests the interrupt when decrementing from 1 to 0. */
            //ulSysTickDecrementsLeft = portNVIC_SYSTICK_CURRENT_VALUE_REG;
            ulSysTickDecrementsLeft = hw_reg_read((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET);

            if( ulSysTickDecrementsLeft == 0 )
            {
                ulSysTickDecrementsLeft = ulTimerCountsForOneTick;
            }

            /* Calculate the reload value required to wait xExpectedIdleTime
             * tick periods.  -1 is used because this code normally executes part
             * way through the first tick period.  But if the SysTick IRQ is now
             * pending, then clear the IRQ, suppressing the first tick, and correct
             * the reload value to reflect that the second tick period is already
             * underway.  The expected idle time is always at least two ticks. */
            ulReloadValue = ulSysTickDecrementsLeft + ( ulTimerCountsForOneTick * ( xExpectedIdleTime - 1UL ) );

            //if( ( portNVIC_INT_CTRL_REG & portNVIC_PEND_SYSTICK_SET_BIT ) != 0 )
            if ( (NVIC_GetPendingIRQ(SLOWCLK_TIMER_GET_IRQ(timer_hw, timer_id)) ) != 0 )
            {
                //portNVIC_INT_CTRL_REG = portNVIC_PEND_SYSTICK_CLEAR_BIT;
                irq_clear_pending(SLOWCLK_TIMER_GET_IRQ(timer_hw, timer_id));

                ulReloadValue -= ulTimerCountsForOneTick;
            }

            if( ulReloadValue > ulStoppedTimerCompensation )
            {
                ulReloadValue -= ulStoppedTimerCompensation;
            }

            /* Set the new reload value. */
            //portNVIC_SYSTICK_LOAD_REG = ulReloadValue;
            hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_RELOAD_OFFSET, ulReloadValue);    // Program reload to the same value as value before starting the timer


            /* Clear the SysTick count flag and set the count value back to
             * zero. */
            //portNVIC_SYSTICK_CURRENT_VALUE_REG = 0UL;
            hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET, ulReloadValue);    // Set value to same as reload (must for Free running)


            /* Restart SysTick. */
            //portNVIC_SYSTICK_CTRL_REG |= portNVIC_SYSTICK_ENABLE_BIT;
            HW_REG_FIELD_WRITE((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)), TIMER_SLOWCLK_CTRL, Enable, 1);

            /* Sleep until something happens.  configPRE_SLEEP_PROCESSING() can
             * set its parameter to 0 to indicate that its implementation contains
             * its own wait for interrupt or wait for event instruction, and so wfi
             * should not be executed again.  However, the original expected idle
             * time variable must remain unmodified, so a copy is taken. */
            xModifiableIdleTime = xExpectedIdleTime;
            configPRE_SLEEP_PROCESSING( xModifiableIdleTime );

            if( xModifiableIdleTime > 0 )
            {
                __asm volatile ( "dsb" ::: "memory" );
                __asm volatile ( "wfi" );
                __asm volatile ( "isb" );
            }

            configPOST_SLEEP_PROCESSING( xExpectedIdleTime );

            /* Read and save INT pending bit (if any), if it is "1" ISR will clear it, but we must know if counter passed "0" later when TimeTick is update with time passed */
            counted_to_zero = hw_reg_read((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_INTCLEAR_OFFSET);

            /* Re-enable interrupts to allow the interrupt that brought the MCU
             * out of sleep mode to execute immediately.  See comments above
             * the cpsid instruction above. */
            __asm volatile ( "cpsie i" ::: "memory" );
            __asm volatile ( "dsb" );
            __asm volatile ( "isb" );

            /* Disable interrupts again because the clock is about to be stopped
             * and interrupts that execute while the clock is stopped will increase
             * any slippage between the time maintained by the RTOS and calendar
             * time. */
            __asm volatile ( "cpsid i" ::: "memory" );
            __asm volatile ( "dsb" );
            __asm volatile ( "isb" );

            /* Disable the SysTick clock without reading the
             * portNVIC_SYSTICK_CTRL_REG register to ensure the
             * portNVIC_SYSTICK_COUNT_FLAG_BIT is not cleared if it is set.  Again,
             * the time the SysTick is stopped for is accounted for as best it can
             * be, but using the tickless mode will inevitably result in some tiny
             * drift of the time maintained by the kernel with respect to calendar
             * time*/
            //portNVIC_SYSTICK_CTRL_REG = ( portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT );
            HW_REG_FIELD_WRITE((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)), TIMER_SLOWCLK_CTRL, Enable, 0);

            /* Determine whether the SysTick has already counted to zero. */
            //if( ( portNVIC_SYSTICK_CTRL_REG & portNVIC_SYSTICK_COUNT_FLAG_BIT ) != 0 )
            if ( counted_to_zero != 0 )
            {
                uint32_t ulCalculatedLoadValue;

                /* The tick interrupt ended the sleep (or is now pending), and
                 * a new tick period has started.  Reset portNVIC_SYSTICK_LOAD_REG
                 * with whatever remains of the new tick period. */
                ulCalculatedLoadValue = ( ulTimerCountsForOneTick - 1UL ) - ( ulReloadValue - hw_reg_read((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET) );

                /* Don't allow a tiny value, or values that have somehow
                 * underflowed because the post sleep hook did something
                 * that took too long or because the SysTick current-value register
                 * is zero. */
                if( ( ulCalculatedLoadValue <= ulStoppedTimerCompensation ) || ( ulCalculatedLoadValue > ulTimerCountsForOneTick ) )
                {
                    ulCalculatedLoadValue = ( ulTimerCountsForOneTick - 1UL );
                }

                //portNVIC_SYSTICK_LOAD_REG = ulCalculatedLoadValue;
                hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_RELOAD_OFFSET, ulCalculatedLoadValue);    /* Program reload to the same value as value before starting the timer */
                hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET, ulCalculatedLoadValue);    /* Set value to same as reload */


                /* As the pending tick will be processed as soon as this
                 * function exits, the tick value maintained by the tick is stepped
                 * forward by one less than the time spent waiting. */
                ulCompleteTickPeriods = xExpectedIdleTime - 1UL;
            }
            else
            {
                uint32_t ulCalculatedLoadValue;
                /* Something other than the tick interrupt ended the sleep. */

                /* Use the SysTick current-value register to determine the
                 * number of SysTick decrements remaining until the expected idle
                 * time would have ended. */
                //ulSysTickDecrementsLeft = portNVIC_SYSTICK_CURRENT_VALUE_REG;
                ulSysTickDecrementsLeft = hw_reg_read((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET);
                #if ( portNVIC_SYSTICK_CLK_BIT_CONFIG != portNVIC_SYSTICK_CLK_BIT )
                {
                    /* If the SysTick is not using the core clock, the current-
                     * value register might still be zero here.  In that case, the
                     * SysTick didn't load from the reload register, and there are
                     * ulReloadValue decrements remaining in the expected idle
                     * time, not zero. */
                    if( ulSysTickDecrementsLeft == 0 )
                    {
                        ulSysTickDecrementsLeft = ulReloadValue;
                    }
                }
                #endif /* portNVIC_SYSTICK_CLK_BIT_CONFIG */

                /* Work out how long the sleep lasted rounded to complete tick
                 * periods (not the ulReload value which accounted for part
                 * ticks). */
                ulCompletedSysTickDecrements = ( xExpectedIdleTime * ulTimerCountsForOneTick ) - ulSysTickDecrementsLeft;

                /* How many complete tick periods passed while the processor
                 * was waiting? */
                ulCompleteTickPeriods = ulCompletedSysTickDecrements / ulTimerCountsForOneTick;

                /* The reload value is set to whatever fraction of a single tick
                 * period remains. */
                //portNVIC_SYSTICK_LOAD_REG = ( ( ulCompleteTickPeriods + 1UL ) * ulTimerCountsForOneTick ) - ulCompletedSysTickDecrements;
                ulCalculatedLoadValue =  ( ( ulCompleteTickPeriods + 1UL ) * ulTimerCountsForOneTick ) - ulCompletedSysTickDecrements;

                hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_RELOAD_OFFSET, ulCalculatedLoadValue);    /* Program reload to the same value as value before starting the timer */
                hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_VALUE_OFFSET, ulCalculatedLoadValue);    /* Set value to same as reload */

            }

            /* Restart SysTick so it runs from portNVIC_SYSTICK_LOAD_REG again,
             * then set portNVIC_SYSTICK_LOAD_REG back to its standard value.  If
             * the SysTick is not using the core clock, temporarily configure it to
             * use the core clock.  This configuration forces the SysTick to load
             * from portNVIC_SYSTICK_LOAD_REG immediately instead of at the next
             * cycle of the other clock.  Then portNVIC_SYSTICK_LOAD_REG is ready
             * to receive the standard value immediately. */
            //portNVIC_SYSTICK_CURRENT_VALUE_REG = 0UL;
            //portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT | portNVIC_SYSTICK_INT_BIT | portNVIC_SYSTICK_ENABLE_BIT;
            HW_REG_FIELD_WRITE((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)), TIMER_SLOWCLK_CTRL, Enable, 1);

            #if ( portNVIC_SYSTICK_CLK_BIT_CONFIG == portNVIC_SYSTICK_CLK_BIT )
            {
                //portNVIC_SYSTICK_LOAD_REG = ulTimerCountsForOneTick - 1UL;
                hw_reg_write((uint32_t)(GET_SLOWCLK_TIMER_BASE_ADDRESS(timer_hw, timer_id)) + TIMER_SLOWCLK_RELOAD_OFFSET, ulTimerCountsForOneTick - 1UL);
            }
            #else
            {
                /* The temporary usage of the core clock has served its purpose,
                 * as described above.  Resume usage of the other clock. */
                portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT | portNVIC_SYSTICK_INT_BIT;

                if( ( portNVIC_SYSTICK_CTRL_REG & portNVIC_SYSTICK_COUNT_FLAG_BIT ) != 0 )
                {
                    /* The partial tick period already ended.  Be sure the SysTick
                     * counts it only once. */
                    portNVIC_SYSTICK_CURRENT_VALUE_REG = 0;
                }

                portNVIC_SYSTICK_LOAD_REG = ulTimerCountsForOneTick - 1UL;
                portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT | portNVIC_SYSTICK_ENABLE_BIT;
            }
            #endif /* portNVIC_SYSTICK_CLK_BIT_CONFIG */

            /* Step the tick to account for any tick periods that elapsed. */
            vTaskStepTick( ulCompleteTickPeriods );

            /* Exit with interrupts enabled. */
            __asm volatile ( "cpsie i" ::: "memory" );
        }

    }
#endif /* configUSE_TICKLESS_IDLE */

#endif /* CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK */

#endif /* CONFIG_MODULE_TIMER_ENABLED */
