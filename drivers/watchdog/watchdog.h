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
 * @file	watchdog.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Watchdog driver
 *
 * @details
 */

#ifndef _WATCHDOG_H_
#define _WATCHDOG_H_

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files *********************************/
#include <stdbool.h>
#include <stdint.h>

/**************************** Macro definitions *******************************/

#define WATCHDOG_NUM_INTERRUPTS                     2
#define WATCHDOG_MIN_SECONDS                        1
#define WATCHDOG_UART_TX_TIMEOUT                    100
#define WATCHDOG_HW_UART_BAUD_RATE                  57600
#define WATCHDOG_MSG1_PREFIX                        8
#define WATCHDOG_MSG1_LENGTH                        16
#define WATCHDOG_MSG2_PREFIX                        12
#define WATCHDOG_MSG2_LENGTH                        20
#define WATCHDOG_MSG3_PREFIX                        35
#define WATCHDOG_MSG3_LENGTH                        38
#define WATCHDOG_HEADER_LENGTH                      17
#define WATCHDOG_FOOTER_LENGTH                      22

/* Additional error codes */
typedef enum {
    WATCHDOG_STATUS_OK = 0,
    WATCHDOG_ERROR_INVALID_TIMEOUT  =    -1,                /* Invalid timeout value */
    WATCHDOG_ERROR_BUSY             =    -2,                /* Watchdog timer already busy */
    WATCHDOG_ERROR_NOT_RUNNING      =    -3,                /* Watchdog timer not running, nothing to stop */
    WATCHDOG_ERROR_CLK              =    -4,                /* Encountered an issue with clock */
    WATCHDOG_ERROR_INVALID_ID       =    -5,                /* Invalid Instance */
    WATCHDOG_ERROR_UNKNOWN          =    -6,                /* Unknown Error */
    WATCHDOG_ERROR_NULL_PTR         =    -7,                /* NULL pointer argument */
} wdg_error_status;

/***************************** Type definitions *******************************/
/**
 * @brief   en_watchdog_status - watchdog watchdog status
 */
typedef enum {
    WATCHDOG_IDLE,
    WATCHDOG_RUNNING
} en_watchdog_status;

typedef enum {
    SYS_WDT = 0,
    CMSDK_WDT = 1
} wdg_type_en;

/* Watchdog event type*/
typedef enum {
    E_WATCHDOG_START = 0,
    E_WATCHDOG_STOP = 1,
    E_WATCHDOG_REFRESH = 2,
    E_WATCHDOG_REBOOT = 3,
} e_watchdog_event;

/*************************** Variable Declarations ****************************/
/* wdg_event_t holds event_id and event_msg */
typedef struct {
    e_watchdog_event event_id;
    void *p_msg;
} wdg_event_t;

/*************************** Function Declarations ****************************/

/**
 * @brief        Initialize the watchdog driver
 * @return       WATCHDOG_STATUS_OK on success
 * @return       WATCHDOG_ERROR_UNKNOWN on failure
 */
int32_t watchdog_init(void);

/**
 * @brief        Deinitialize the watchdog driver
 * @return       WATCHDOG_STATUS_OK on success
 * @return       WATCHDOG_ERROR_UNKNOWN on failure
 */
int32_t watchdog_deinit(void);

/**
 * @brief        Start a watchdog timer
 * @param[in]    id - watchdog instance
 * @param[out]   timeout_seconds - caller defined timeout value in seconds
 * @return       WATCHDOG_STATUS_OK
 * @return       WATCHDOG_ERROR_BUSY
 * @return       WATCHDOG_ERROR_INVALID_TIMEOUT
 */
int32_t watchdog_start(int32_t id, uint32_t timeout_seconds);

/**
 * @brief       Stop a running watchdog timer
 * @param[in]   id - watchdog instance
 * @return      WATCHDOG_STATUS_OK
 * @return      WATCHDOG_ERROR_NOT_RUNNING
*/
int32_t watchdog_stop(int32_t id);

/**
 * @brief        Get the status of the watchdog timer
 * @param[in]    id - watchdog instance
 * @param[out]   p_watchdog_status - pointer to watchdog status
 * @return       WATCHDOG_STATUS_OK
 */
int32_t watchdog_get_status(int32_t id, en_watchdog_status* p_watchdog_status);

/**
 * @brief       Refresh (pet) the watchdog
 * @param[in]   id - watchdog instance
 * @return      WATCHDOG_STATUS_OK
 * @return      WATCHDOG_ERROR_NOT_RUNNING
 */
int32_t watchdog_refresh(int32_t id);

/**
 * @brief   Store the active stack pointer captured by the SoC ISR.
 *
 * @param[in] sp  Active stack pointer value (MSP or PSP)
 */
void watchdog_set_isr_sp(uint32_t sp);

/**
 * @brief   Returns true if a debugger is currently attached and has halted the CPU
 *
 * @return  true if debugger attached, false otherwise
 */
bool debugger_is_attached(void);

#ifdef __cplusplus
}
#endif

#endif    /* _WATCHDOG_H_ */
