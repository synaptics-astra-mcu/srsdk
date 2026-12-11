/*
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

#ifndef TIMER_H
#define TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_timer_driver Timer
* \ingroup api_ref
* \addtogroup group_timer_driver
* \{
* Hardware timer driver supporting non-blocking (callback) and blocking
* (busy-wait) operation. Manages a pool of system-clock and slow-clock timer
* instances with one-shot and periodic modes.
*
********************************************************************************
* \section group_timer_configuration Configuration Considerations
********************************************************************************
* Typical usage:
* - Call ::timer_init once at startup.
* - Use ::timer_start_us / ::timer_start_ticks for non-blocking timers.
* - Use ::timer_wait_us / ::timer_wait_ticks for blocking delays.
* - Use slow-clock variants for AON timers.
* - Call ::timer_stop to cancel a running timer before expiry.
* - Call ::timer_deinit to release all resources.
*
* \defgroup group_timer_enums Enumerated Types
* \brief Enumerations for the Timer Driver.
* \defgroup group_timer_general_functions General Functions
* \brief Initialisation, control and query functions.
*/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \addtogroup group_timer_enums
 * \{
 */

/** \brief Return codes for all Timer API functions (returned as int32_t). */
typedef enum {
    TIMER_NO_ERROR              =  0,  /**< Operation successful */
    TIMER_ERROR_NOT_INITIALIZED = -1,  /**< Driver not initialised */
    TIMER_ERROR_INVALID_ID      = -2,  /**< Invalid timer ID */
    TIMER_ERROR_INVALID_TIMEOUT = -3,  /**< Invalid timeout value */
    TIMER_ERROR_TIMER_BUSY      = -4,  /**< No free hardware timer available */
    TIMER_ERROR_CLK             = -5,  /**< Clock configuration error */
    TIMER_ERROR_TIMEOUT_WAIT    = -6,  /**< Blocking wait timed out */
} timer_error_status;

/** \brief Timer operational state. */
typedef enum {
    TIMER_UNINITIALIZED,  /**< Not initialised */
    TIMER_IDLE,           /**< Initialised and idle */
    TIMER_RUNNING         /**< Actively counting down */
} timer_status;

/** \brief Reason a timer callback was invoked. */
typedef enum {
    TIMER_EXPIRED,    /**< Timer reached its timeout normally */
    TIMER_CANCELLED   /**< Timer was stopped before expiry */
} timer_event;

/** \brief Timer interrupt mode. */
typedef enum {
    TIMER_MODE_ONE_SHOT,   /**< Fire once then return to TIMER_IDLE */
    TIMER_MODE_PERIODIC,   /**< Reload and repeat until stopped */
} timer_mode;

/**
 * \brief Timer expiry callback. Invoked from ISR context — keep it short.
 *
 * \param id    Timer ID that fired.
 * \param event ::TIMER_EXPIRED or ::TIMER_CANCELLED.
 */
typedef void (*timer_callback)(uint32_t id, timer_event event);

/** \} group_timer_enums */

/*******************************************************************************
*                              General Functions
*******************************************************************************/
/**
 * \addtogroup group_timer_general_functions
 * \{
 */

/*******************************************************************************
* Function Name: timer_init
****************************************************************************//**
*
* Initializes the Timer driver and all hardware instances.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_init(void);

/*******************************************************************************
* Function Name: timer_deinit
****************************************************************************//**
*
* De-initializes the Timer driver and stops all active timers.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_deinit(void);

/*******************************************************************************
* Function Name: timer_stop
****************************************************************************//**
*
* Stop a running timer.
*
* \param timer_id
* Timer ID to stop.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_stop(uint32_t timer_id);

/*******************************************************************************
* Function Name: timer_get_status
****************************************************************************//**
*
* Get the status of a specific timer.
*
* \param timer_id
* Timer ID to query.
*
* \param p_timer_status
* Pointer to store the current ::timer_status.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_get_status(uint32_t timer_id, timer_status *p_timer_status);

/*******************************************************************************
* Function Name: timer_get_remaining_ticks
****************************************************************************//**
*
* Get the remaining clock ticks of a specific timer.
*
* \param timer_id
* Timer ID to query.
*
* \param p_remaining_ticks
* Pointer to store the remaining clock ticks.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_get_remaining_ticks(uint32_t timer_id, uint32_t *p_remaining_ticks);

/*******************************************************************************
* Function Name: timer_get_remaining_us
****************************************************************************//**
*
* Get the remaining time in microseconds of a specific timer.
*
* \param id
* Timer ID to query.
*
* \param remaining_us
* Pointer to store the remaining time in microseconds.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_get_remaining_us(uint32_t id, uint32_t *remaining_us);

/*******************************************************************************
* Function Name: timer_get_system_count
****************************************************************************//**
*
* Get the current 64-bit system counter value.
*
* \param p_syscount_low
* Pointer to store the lower 32 bits of the system counter.
*
* \param p_syscount_high
* Pointer to store the upper 32 bits of the system counter.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_get_system_count(uint32_t *p_syscount_low, uint32_t *p_syscount_high);

/*******************************************************************************
* Function Name: timer_get_statistics
****************************************************************************//**
*
* Get the usage count for a specific timer.
*
* \param id
* Timer ID to query.
*
* \param usg_cnt
* Pointer to store the usage count for the specified timer.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_get_statistics(uint32_t id, uint32_t *usg_cnt);

/*******************************************************************************
* Function Name: timer_clear_statistics
****************************************************************************//**
*
* Clear usage statistics for all timers.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_clear_statistics(void);


/*******************************************************************************
* Function Name: timer_start_ticks
****************************************************************************//**
*
* Start a non-blocking timer using system clock ticks.
*
* \param timeout_ticks
* Timeout value in system clock ticks.
*
* \param callback_func
* Callback function invoked on expiry or cancellation.
*
* \param timer_id
* Pointer to store the allocated timer ID.
*
* \param mode
* One-shot or periodic mode (::timer_mode).
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_start_ticks(uint32_t timeout_ticks, timer_callback callback_func,
                          uint32_t *timer_id, timer_mode mode);

/*******************************************************************************
* Function Name: timer_start_us
****************************************************************************//**
*
* Start a non-blocking timer using microseconds (system clock).
*
* \param timeout_us
* Timeout value in microseconds.
*
* \param callback_func
* Callback function invoked on expiry or cancellation.
*
* \param timer_id
* Pointer to store the allocated timer ID.
*
* \param mode
* One-shot or periodic mode (::timer_mode).
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_start_us(uint32_t timeout_us, timer_callback callback_func,
                       uint32_t *timer_id, timer_mode mode);

/*******************************************************************************
* Function Name: timer_start_ticks_slowclk
****************************************************************************//**
*
* Start a non-blocking timer using the slow clock timer, timeout in ticks.
*
* \param timeout_ticks
* Timeout value in clock ticks.
*
* \param callback_func
* Callback function invoked on expiry or cancellation.
*
* \param timer_id
* Pointer to store the allocated timer ID.
*
* \param mode
* One-shot or periodic mode (::timer_mode).
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_start_ticks_slowclk(uint32_t timeout_ticks, timer_callback callback_func,
                                  uint32_t *timer_id, timer_mode mode);

/*******************************************************************************
* Function Name: timer_start_us_slowclk
****************************************************************************//**
*
* Start a non-blocking timer using microseconds (slow clock).
*
* \param timeout_us
* Timeout value in microseconds.
*
* \param callback_func
* Callback function invoked on expiry or cancellation.
*
* \param timer_id
* Pointer to store the allocated timer ID.
*
* \param mode
* One-shot or periodic mode (::timer_mode).
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_start_us_slowclk(uint32_t timeout_us, timer_callback callback_func,
                               uint32_t *timer_id, timer_mode mode);

/*******************************************************************************
* Function Name: timer_wait_ticks
****************************************************************************//**
*
* Blocking wait using system clock ticks.
*
* \param timeout_ticks
* Timeout value in system clock ticks.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_wait_ticks(uint32_t timeout_ticks);

/*******************************************************************************
* Function Name: timer_wait_us
****************************************************************************//**
*
* Blocking wait using microseconds (system clock).
*
* \param timeout_us
* Timeout value in microseconds.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_wait_us(uint32_t timeout_us);

/*******************************************************************************
* Function Name: timer_wait_ticks_slowclk
****************************************************************************//**
*
* Blocking wait using the slow clock timer, timeout in ticks.
*
* \param timeout_ticks
* Timeout value in clock ticks.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_wait_ticks_slowclk(uint32_t timeout_ticks);

/*******************************************************************************
* Function Name: timer_wait_us_slowclk
****************************************************************************//**
*
* Blocking wait using microseconds (slow clock).
*
* \param timeout_us
* Timeout value in microseconds.
*
* \return int32_t (::timer_error_status)
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
int32_t timer_wait_us_slowclk(uint32_t timeout_us);

/** \} group_timer_general_functions */

/** \} group_timer_driver */

/*******************************************************************************
* Function Name: timer_isr_handler
****************************************************************************//**
*
* Timer hardware ISR handler.
*
* \param timer_id
* Hardware timer index that fired.
*
*******************************************************************************/
void timer_isr_handler(uint32_t timer_id);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_H */
