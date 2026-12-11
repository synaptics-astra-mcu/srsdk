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
* \file    pm_wakeup.h
*
* \brief   Public API for PM wakeup policy management.
*
*/

#ifndef PM_WAKEUP_H
#define PM_WAKEUP_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/***************************************************************************//**
* \defgroup group_pm_wakeup PM Wakeup
* \ingroup  api_ref
* \{
*
* PM wakeup manager APIs used to configure wakeup sources and query wakeup
* reason state.
*
*/

/*******************************************************************************
*                              Enumerations
*******************************************************************************/

/**
 * \brief Wakeup source types managed by PM wakeup policy.
 */
typedef enum
{
    PM_WAKEUP_GPIO = 0,
    PM_WAKEUP_UART,
    PM_WAKEUP_TIMER,
    PM_WAKEUP_RTC,
    PM_WAKEUP_MAX
} pm_wakeup_type_t;

/**
 * \brief GPIO wakeup configuration mode.
 */

typedef enum
{
    PM_GPIO_WAKE_SINGLE = 0,
    PM_GPIO_WAKE_GROUP
} pm_gpio_wakeup_mode_t;

/**
 * \brief Enumeration of wake-up source types.
 */
typedef enum
{
    PM_WAKEUP_SOURCE_INVALID = -1, /**< Invalid wake-up source */
    PM_WAKEUP_SOURCE_IR = 0,       /**< IR wake-up */
    PM_WAKEUP_SOURCE_WIFI,         /**< WiFi wake-up */
    PM_WAKEUP_SOURCE_WOL,          /**< WOL wake-up */
    PM_WAKEUP_SOURCE_VGA,          /**< VGA wake-up */
    PM_WAKEUP_SOURCE_CEC,          /**< CEC wake-up */
    PM_WAKEUP_SOURCE_TIMER,        /**< Timer wake-up */
    PM_WAKEUP_SOURCE_BUTTON,       /**< Button wake-up */
    PM_WAKEUP_SOURCE_BT,           /**< BT wake-up */
    PM_WAKEUP_SOURCE_NUM,          /**< Number of wake-up sources */
} pm_wakeup_source_t;

/*******************************************************************************
*                                  Type Definitions
*******************************************************************************/

/**
 * \brief GPIO wakeup configuration.
 */

typedef struct
{
    pm_gpio_wakeup_mode_t mode;
    union
    {
        uint32_t gpio_num;        /* Single GPIO wakeup */
        uint32_t gpio_mask;       /* GPIO bitmap wakeup */
    };
} pm_gpio_wakeup_cfg_t;

/**
 * \brief UART wakeup configuration.
 */

typedef struct
{
    uint32_t uart_id;
    bool rx_wakeup;
} pm_uart_wakeup_cfg_t;

/**
 * \brief Timer wakeup configuration.
 */

typedef struct
{
    uint32_t timeout_ms;
    bool aon_timer;
} pm_timer_wakeup_cfg_t;

/**
 * \brief Unified wakeup source configuration entry.
 */

typedef struct
{
    pm_wakeup_type_t type;
    bool enabled;
    union
    {
        pm_gpio_wakeup_cfg_t gpio;
        pm_uart_wakeup_cfg_t uart;
        pm_timer_wakeup_cfg_t timer;
    };
} pm_wakeup_src_t;

/**
 * \brief Captured wakeup reason.
 */
typedef struct
{
    pm_wakeup_type_t type;
    uint32_t data;
} pm_wakeup_reason_t;

/** Brief Compile-time timer backend selection for PM wakeup timer. */
#define PM_WAKEUP_TIMER_AON 0
#define PM_WAKEUP_TIMER_RTOS 1

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/**
 * \brief Initialize PM wakeup manager state and callback registration.
 */
void pm_wakeup_init(void);

/**
 * \brief Enable a single GPIO wakeup source.
 *
 * \param gpio GPIO number used as wakeup source.
 */
void pm_wakeup_enable_gpio_single(uint32_t gpio);

/**
 * \brief Enable GPIO wakeup using a bitmask.
 *
 * \param gpio_mask Bitmask of GPIO wakeup sources.
 */
void pm_wakeup_enable_gpio_group(uint32_t gpio_mask);

/**
 * \brief Enable UART wakeup source.
 *
 * \param uart_id UART instance used for wakeup.
 */
void pm_wakeup_enable_uart(uint32_t uart_id);

/**
 * \brief Set timer wakeup timeout (backend selected by PM_WAKEUP_TIMER_* macro).
 *
 * This API only updates timeout configuration. Timer start is performed when
 * PM domain calls pm_wakeup_enable(PM_WAKEUP_TIMER) during suspend entry.
 *
 * \param timeout_ms Wakeup timeout in milliseconds.
 */
void pm_wakeup_config_timer_timeout_s(uint32_t timeout_ms);

/**
 * \brief Enable a wakeup source.
 *
 * \param type Wakeup source type.
 */
void pm_wakeup_enable(pm_wakeup_type_t type);

/**
 * \brief Disable a wakeup source.
 *
 * \param type Wakeup source type.
 */
void pm_wakeup_disable(pm_wakeup_type_t type);

/**
 * \brief Query wakeup configuration.
 *
 * \param type Wakeup source type.
 * \return Pointer to wakeup source configuration.
 */
const pm_wakeup_src_t* pm_wakeup_get(pm_wakeup_type_t type);

/**
 * \brief Set wakeup reason state.
 *
 * \param type Wakeup source type.
 * \param data Source-specific wakeup data.
 */
void pm_wakeup_set_reason(pm_wakeup_type_t type, uint32_t data);

/**
 * \brief Get last wakeup reason.
 *
 * \return Wakeup reason structure.
 */
pm_wakeup_reason_t pm_wakeup_get_reason(void);

/**
 * \brief Notify PM wakeup module from GPIO ISR.
 *
 * \param port GPIO port index.
 * \param pin GPIO pin index.
 * \param source Wakeup source identifier.
 */
void pm_wakeup_gpio_notify_from_isr(uint32_t port,
                                    uint32_t pin,
                                    pm_wakeup_source_t source);

/**
 * \brief Board hook to arm GPIO wakeup hardware (weak, overridable).
 *
 * \return 0 on success.
 */
int32_t pm_board_enable_gpio_wakeup(void);

/**
 * \brief Board hook to disarm GPIO wakeup hardware (weak, overridable).
 *
 * \return 0 on success.
 */
int32_t pm_board_disable_gpio_wakeup(void);

/**
 * \brief Enable AON GPIO wakeup via registered board callback.
 *
 * \return Callback return value, or 0 if no callback is registered.
 */
int32_t pm_wakeup_enable_aon_gpio_wakeup(void);

/**
 * \brief Disable AON GPIO wakeup via registered board callback.
 *
 * \return Callback return value, or 0 if no callback is registered.
 */
int32_t pm_wakeup_disable_aon_gpio_wakeup(void);

/** \} group_pm_wakeup */

#ifdef __cplusplus
}
#endif

#endif