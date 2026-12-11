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
* \file    pm_wakeup.c
*
* \brief   Lightweight Wakeup Policy Manager.
*
* Tracks wakeup source configuration, policy state, and wakeup reason.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "pm_wakeup.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "sys_mng.h"
#include "sm_rt_module.h"
#include "gpio.h"
#include "uart.h"
#include "timer.h"
#include "sl2610_clk.h"
#include "global.h"
#include "logger.h"
#include <string.h>
#include <limits.h>
#include "pm_domain.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/
/** \brief Task priority for the wakeup task. */
#define TASK_PRIORITY_1		( tskIDLE_PRIORITY + 1 )
/** \brief Static stack size for wakeup task. */
#define GPIO_STACK_SIZE  ((uint16_t)512)
/** \brief Notification bit used for UART wake events. */
#define WAKEUP_NOTIFY_UART_RX  (1UL << 31)
/** \brief Notification bit used for timer wake events. */
#define WAKEUP_NOTIFY_TIMER    (1UL << 30)
/** \brief Notification mask for GPIO-based wake events. */
#define WAKEUP_NOTIFY_GPIO_MASK ((1UL << PM_WAKEUP_SOURCE_WIFI) | \
                                 (1UL << PM_WAKEUP_SOURCE_WOL)  | \
                                 (1UL << PM_WAKEUP_SOURCE_BUTTON))

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

/** \brief Wakeup configuration table by wakeup type. */
static pm_wakeup_src_t s_wakeup_tbl[PM_WAKEUP_MAX];
/** \brief Last wakeup reason captured by PM wakeup manager. */
static pm_wakeup_reason_t s_wakeup_reason;

static TaskHandle_t s_gpio_wake_task_handle = NULL;
static TaskHandle_t s_uart_task_handle = NULL;
static char s_uart_rx_buf[1];
static bool s_uart_wakeup_armed = false;

static StackType_t s_wakeup_task_stack[GPIO_STACK_SIZE];
static StaticTask_t s_wakeup_task_tcb;

static int32_t s_wmdn_timer_enable = 0;
static int32_t s_wmup_timer_enable = 0;
static uint32_t s_wmdn_timer_begin;
static uint32_t s_wmup_timer_begin;
static int32_t s_wmdn_timer_interval;
static int32_t s_wmup_timer_interval;
static TimerHandle_t s_wmup_timer = NULL;
static TimerHandle_t s_wmdn_timer = NULL;
static int32_t s_wmup_timer_id = -1;
static bool s_wmup_timer_is_aon = false;
static int32_t s_wakeup_time = INT_MAX;
static bool s_wakeup_tasks_created = false;
static int32_t (*s_aon_gpio_enable_fn)(void) = NULL;
static int32_t (*s_aon_gpio_disable_fn)(void) = NULL;

/*******************************************************************************
*                          Function declarations
*******************************************************************************/

static void pm_wakeup_task(void *para);
static int32_t pm_wakeup_enable_uart_cb(void);
static int32_t pm_wakeup_disable_uart_cb(void);
static int32_t pm_wakeup_disable_timer_cb(void);
static int32_t pm_wakeup_get_warmup_remain_time(void) __attribute__((unused));
static int32_t pm_wakeup_setup_power_up_timer(int32_t msg, bool aon_timer);
static int32_t pm_wakeup_setup_power_down_timer(int32_t msg) __attribute__((unused));
static void pm_wakeup_init_default_sources(void);
static void pm_wakeup_timer_timeout_handler(void);
static void pm_wakeup_aon_timer_cb(uint32_t timer_id, timer_event event);

void pm_domain_register_aon_gpio_wakeup_fns(mcu_domain_aon_gpio_fn_t enable_fn,
                                          mcu_domain_aon_gpio_fn_t disable_fn)
{
    s_aon_gpio_enable_fn  = enable_fn;
    s_aon_gpio_disable_fn = disable_fn;
    LOG_DEBUG(LOG_MOD_SYSTEM, "pm_wakeup: registered AON GPIO wakeup functions\n");
}

int32_t pm_wakeup_enable_aon_gpio_wakeup(void)
{
    if (s_aon_gpio_enable_fn != NULL) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "pm_wakeup: enabling AON GPIO wakeup\n");
        return s_aon_gpio_enable_fn();
    }
    return 0;
}

int32_t pm_wakeup_disable_aon_gpio_wakeup(void)
{
    if (s_aon_gpio_disable_fn != NULL) {
        return s_aon_gpio_disable_fn();
    }
    return 0;
}

/*******************************************************************************
*                         Board override weak hooks
*******************************************************************************/

/**
 * \brief Weak board hook to enable GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_enable_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to disable GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_disable_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to enable AON GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_enable_aon_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to disable AON GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_disable_aon_gpio_wakeup(void)
{
    return 0;
}

/*******************************************************************************
*                             Local helper functions
*******************************************************************************/

/**
 * \brief Get wakeup table entry for a wakeup source type.
 *
 * \param type Wakeup source type.
 * \return Pointer to table entry, or NULL when type is out of range.
 */
static pm_wakeup_src_t* pm_wakeup_get_entry(pm_wakeup_type_t type)
{
    if (type >= PM_WAKEUP_MAX)
    {
        return NULL;
    }

    return &s_wakeup_tbl[type];
}

/**
 * \brief Check whether a wakeup source is currently enabled.
 *
 * \param src Wakeup source type.
 * \return true if enabled, false otherwise.
 */
static bool pm_wakeup_src_enabled(pm_wakeup_type_t src)
{
    const pm_wakeup_src_t *entry = pm_wakeup_get_entry(src);
    return (entry != NULL) ? entry->enabled : false;
}

static void pm_wakeup_init_default_sources(void)
{
    s_wakeup_tbl[PM_WAKEUP_GPIO] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_GPIO,
        .enabled = true,
        .gpio = {
            .mode = PM_GPIO_WAKE_GROUP,
            .gpio_mask = GPIO_0 | GPIO_1 | GPIO_26,
        },
    };

    s_wakeup_tbl[PM_WAKEUP_UART] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_UART,
        .enabled = true,
        .uart = {
#if CONFIG_MODULE_UART_ENABLED
            .uart_id = UART0,
#else
            .uart_id = 0U,
#endif
            .rx_wakeup = true,
        },
    };

    s_wakeup_tbl[PM_WAKEUP_TIMER] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_TIMER,
        .enabled = true,
        .timer = {
            .timeout_ms = 0U,
            .aon_timer = (PM_WAKEUP_TIMER_AON != 0),
        },
    };
}

/**
 * \brief Lazily create wakeup task when any task-driven source is enabled.
 */
static void pm_wakeup_try_create_task(void)
{
    if (s_wakeup_tasks_created) {
        return;
    }

    if (!(pm_wakeup_src_enabled(PM_WAKEUP_GPIO) ||
          pm_wakeup_src_enabled(PM_WAKEUP_UART) ||
          pm_wakeup_src_enabled(PM_WAKEUP_TIMER))) {
        return;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup: creating wakeup task (gpio=%d uart=%d)\n",
              pm_wakeup_src_enabled(PM_WAKEUP_GPIO),
              pm_wakeup_src_enabled(PM_WAKEUP_UART));

    s_gpio_wake_task_handle = xTaskCreateStatic(pm_wakeup_task,
                                                "wakeup",
                                                GPIO_STACK_SIZE,
                                                NULL,
                                                TASK_PRIORITY_1,
                                                s_wakeup_task_stack,
                                                &s_wakeup_task_tcb);
    if (s_gpio_wake_task_handle != NULL) {
        s_wakeup_tasks_created = true;
        LOG_DEBUG(LOG_MOD_SYSTEM, "pm_wakeup: wakeup task created\n");
    } else {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_wakeup: wakeup task creation failed\n");
    }
}

/**
 * \brief Flush UART RX path used for wakeup reception.
 *
 * \param id UART instance identifier.
 */
static void uart_flush_rx(uart_instance_en id)
{
    uart_abort_get(id);

    while (uart_get_num_in_rx_fifo(id) > 0U) {
        (void)uart_get_char(id);
    }

    s_uart_rx_buf[0] = '\0';
}

/**
 * \brief UART RX ISR callback used to notify wakeup task.
 *
 * \param event_mask UART event bitmask (unused).
 * \param user_data User callback data (unused).
 */
static void uart_rx_callback(uint32_t event_mask, void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    (void)event_mask;
    (void)user_data;

    if (s_uart_task_handle != NULL) {
        xTaskNotifyFromISR(s_uart_task_handle,
                           WAKEUP_NOTIFY_UART_RX,
                           eSetBits,
                           &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/**
 * \brief Stop and clear active wakeup timer resources.
 */
static void disable_timer_interrupts(void)
{
    NVIC_DisableIRQ(SLOWCLK_TIMER_IRQn);

    if (s_wmup_timer) {
        if (xTimerDelete(s_wmup_timer, 0) == pdFAIL) {
            LOG_ERROR(LOG_MOD_SYSTEM, "can't delete the wake up timer\n");
        } else {
            s_wmup_timer = NULL;
        }
    }

    if (s_wmup_timer_id >= 0) {
        if (timer_stop((uint32_t)s_wmup_timer_id) != TIMER_NO_ERROR) {
            LOG_INFO(LOG_MOD_SYSTEM, "wake up timer can't be stopped!\n");
        }
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "no wake up timer to be stopped!\n");
    }

    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;
}

/**
 * \brief Wakeup timer callback handler.
 *
 * \param xTimer FreeRTOS timer handle (unused).
 */
static void pm_wakeup_timer_timeout_handler(void)
{
    if (s_wmup_timer) {
        if (xTimerDelete(s_wmup_timer, 0) == pdFAIL) {
            LOG_ERROR(LOG_MOD_SYSTEM, "can't delete the wake up timer\n");
        } else {
            s_wmup_timer = NULL;
        }
    }

    if (s_wmup_timer_id >= 0) {
        if (timer_stop((uint32_t)s_wmup_timer_id) != TIMER_NO_ERROR) {
            LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be stopped!\n");
        }
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "no wake up timer to be stopped!\n");
    }

    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;

    sys_mng_record_wakeup_time();
    if (pm_core_get_state() == PM_SLEEP_STATE_OFF ||
        pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
        sys_mng_resume_from_standby();
    } else {
        sys_mng_resume_from_suspend();
    }
}

/**
 * \brief FreeRTOS software timer callback.
 *
 * \param xTimer FreeRTOS timer handle (unused).
 */
static void pm_wakeup_timer_cb(TimerHandle_t xTimer)
{
    (void)xTimer;

    if (s_gpio_wake_task_handle != NULL) {
        xTaskNotify(s_gpio_wake_task_handle,
                    WAKEUP_NOTIFY_TIMER,
                    eSetBits);
    }
}

/**
 * \brief AON slow-clock timer callback (ISR context).
 *
 * \param timer_id Timer ID.
 * \param event Timer event.
 */
static void pm_wakeup_aon_timer_cb(uint32_t timer_id, timer_event event)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    (void)timer_id;

    if (event != TIMER_EXPIRED) {
        return;
    }

    /* One-shot AON timer already disabled by timer driver in ISR path. */
    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;
    s_wmup_timer_id = -1;

    if (s_gpio_wake_task_handle != NULL) {
        xTaskNotifyFromISR(s_gpio_wake_task_handle,
                           WAKEUP_NOTIFY_TIMER,
                           eSetBits,
                           &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/**
 * \brief Power-down timer callback handler.
 *
 * \param xTimer FreeRTOS timer handle (unused).
 */
static void pm_wakeup_powerdown_timer(TimerHandle_t xTimer)
{
    uint32_t cur;

    (void)xTimer;

    cur = xTaskGetTickCount();
    s_wmdn_timer_enable = 0;
    s_wmdn_timer_begin = 0;
    s_wmdn_timer_interval = 0;

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "power down time out. time begin is %d, interval is %d current is %d\n",
              s_wmdn_timer_begin,
              s_wmdn_timer_interval,
              cur);

    if (xTimerDelete(s_wmdn_timer, 0) == pdFAIL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "can't delete the wake up timer\n");
    } else {
        s_wmdn_timer = NULL;
    }
}

/**
 * \brief Configure, start, or stop wakeup timer.
 *
 * When aon_timer is true, uses slow-clock one-shot timer for deep-sleep wake.
 * When aon_timer is false, uses FreeRTOS software timer.
 *
 * \param msg Wakeup interval in seconds; 0 stops active timer.
 * \param aon_timer Selects AON slow-clock timer path when true.
 * \return PM_STATUS_OK on success, PM_STATUS_ERROR on timer operation failure.
 */
static int32_t pm_wakeup_setup_power_up_timer(int32_t msg, bool aon_timer)
{
    int32_t rc;

    if (!pm_wakeup_src_enabled(PM_WAKEUP_TIMER)) {
        return PM_STATUS_OK;
    }

    if (aon_timer) {
        rc = timer_init();
        if (rc != TIMER_NO_ERROR) {
            LOG_ERROR(LOG_MOD_SYSTEM, "timer init failed: %d\n", rc);
            return PM_STATUS_ERROR;
        }
    }

    if ((msg != 0) && s_wmup_timer_enable && (s_wmup_timer_is_aon != aon_timer)) {
        /* Switch timer backend (SW <-> AON) by stopping the active timer first. */
        if (s_wmup_timer) {
            if (xTimerDelete(s_wmup_timer, 0) == pdFAIL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be switched (delete failed)!\n");
                return PM_STATUS_ERROR;
            }
            s_wmup_timer = NULL;
        }

        if (s_wmup_timer_id >= 0) {
            if (timer_stop((uint32_t)s_wmup_timer_id) != TIMER_NO_ERROR) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be switched (stop failed)!\n");
                return PM_STATUS_ERROR;
            }
            s_wmup_timer_id = -1;
        }

        s_wmup_timer_enable = 0;
        s_wmup_timer_begin = 0;
        s_wmup_timer_interval = 0;
        s_wmup_timer_is_aon = false;
    }

    if ((msg == 0) && s_wmup_timer_enable) {
        if (s_wmup_timer) {
            if (xTimerDelete(s_wmup_timer, 0) == pdFAIL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be stopped!\n");
                return PM_STATUS_ERROR;
            }
            s_wmup_timer = NULL;
            s_wmup_timer_enable = 0;
            s_wmup_timer_begin = 0;
            s_wmup_timer_interval = 0;
        }

        if (s_wmup_timer_id >= 0) {
            if (timer_stop((uint32_t)s_wmup_timer_id) != TIMER_NO_ERROR) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be stopped!\n");
                return PM_STATUS_ERROR;
            }
            s_wmup_timer_id = -1;
            s_wmup_timer_enable = 0;
            s_wmup_timer_begin = 0;
            s_wmup_timer_interval = 0;
        }
        s_wmup_timer_is_aon = false;
    } else if (msg != 0) {
        if ((s_wmup_timer_enable == 0) && !aon_timer) {
            s_wmup_timer_enable = 1;
            s_wmup_timer_is_aon = false;
            s_wmup_timer_begin = xTaskGetTickCount();
            s_wmup_timer_interval = msg * 1000;
            s_wmup_timer = xTimerCreate("wmupTimer",
                                        pdMS_TO_TICKS(s_wmup_timer_interval),
                                        pdFALSE,
                                        0,
                                        pm_wakeup_timer_cb);
            if (s_wmup_timer == NULL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "xTimerCreate failed\n");
                s_wmup_timer_enable = 0;
                return PM_STATUS_ERROR;
            }

            if (xTimerStart(s_wmup_timer, 0) == pdFAIL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be start!\n");
                s_wmup_timer_enable = 0;
                s_wmup_timer_begin = 0;
                s_wmup_timer_interval = 0;
                return PM_STATUS_ERROR;
            }
        } else if ((s_wmup_timer_enable == 0) && aon_timer) {
            s_wmup_timer_enable = 1;
            s_wmup_timer_is_aon = true;
            rc = timer_start_us_slowclk((uint32_t)msg * 1000000U,
                                        pm_wakeup_aon_timer_cb,
                                        &s_wmup_timer_id,
                                        TIMER_MODE_ONE_SHOT);
            if (rc != TIMER_NO_ERROR) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be start! rc=%d\n", rc);
                s_wmup_timer_enable = 0;
                s_wmup_timer_begin = 0;
                s_wmup_timer_interval = 0;
                return PM_STATUS_ERROR;
            }
        }
    }

    return PM_STATUS_OK;
}

/**
 * \brief Configure, start, or stop power-down timer.
 *
 * Uses FreeRTOS timer to schedule deferred power-down handling.
 *
 * \param msg Power-down interval in seconds; 0 stops active timer.
 * \return PM_STATUS_OK on success, PM_STATUS_ERROR on timer operation failure.
 */
static int32_t pm_wakeup_setup_power_down_timer(int32_t msg)
{
    if (!pm_wakeup_src_enabled(PM_WAKEUP_TIMER)) {
        return PM_STATUS_OK;
    }

    if ((msg == 0) && s_wmdn_timer_enable) {
        if (s_wmdn_timer) {
            if (xTimerDelete(s_wmdn_timer, 0) == pdFAIL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "wake up timer can't be stopped!\n");
                return PM_STATUS_ERROR;
            }
            s_wmdn_timer = NULL;
            s_wmdn_timer_enable = 0;
            s_wmdn_timer_begin = 0;
            s_wmdn_timer_interval = 0;
        }
    } else if (msg != 0) {
        if (s_wmdn_timer_enable == 0) {
            s_wmdn_timer_enable = 1;
            s_wmdn_timer_begin = xTaskGetTickCount();
            s_wmdn_timer_interval = msg * 1000;
            s_wmdn_timer = xTimerCreate("wmdnTimer",
                                        pdMS_TO_TICKS(s_wmdn_timer_interval),
                                        pdFALSE,
                                        0,
                                        pm_wakeup_powerdown_timer);
            if (xTimerStart(s_wmdn_timer, 0) == pdFAIL) {
                LOG_ERROR(LOG_MOD_SYSTEM, "power down timer can't be start!\n");
                s_wmdn_timer_enable = 0;
                s_wmdn_timer_begin = 0;
                s_wmdn_timer_interval = 0;
                return PM_STATUS_ERROR;
            }
        }
    }

    return PM_STATUS_OK;
}

/**
 * \brief Get remaining warmup time for the software wakeup timer.
 *
 * \return Remaining time in seconds.
 */
static int32_t pm_wakeup_get_warmup_remain_time(void)
{
    int32_t remain_time;

    remain_time = xTaskGetTickCount() - s_wmup_timer_begin;
    remain_time = s_wmup_timer_interval - remain_time;
    remain_time /= 1000;
    return remain_time;
}

/**
 * \brief Decode UART wake command from single received character.
 *
 * \return 1 for wake request, 2 for power-status request, 0 otherwise.
 */
static int pm_wakeup_decode_uart_signal(void)
{
    if ((s_uart_rx_buf[0] == 'W') || (s_uart_rx_buf[0] == 'w') || (s_uart_rx_buf[0] == ' ')) {
        return 1;
    }

    if ((s_uart_rx_buf[0] == 'P') || (s_uart_rx_buf[0] == 'p')) {
        return 2;
    }

    return 0;
}

/**
 * \brief Arm non-blocking UART receive for wakeup command detection.
 */
static void pm_wakeup_arm_uart_wakeup_receive(void)
{
    uint32_t received_chars = 0;
    uart_get_config_t get_config = {
        .get_buff  = s_uart_rx_buf,
        .num       = 1,
        .callback  = uart_rx_callback,
        .user_data = NULL,
    };

    uart_flush_rx(UART0);
    uart_get_non_blocking(UART0, &get_config, &received_chars);
    s_uart_wakeup_armed = true;
}

/**
 * \brief Abort UART wakeup receive operation.
 */
static void pm_wakeup_disable_uart_wakeup(void)
{
    uart_abort_get(UART0);
    s_uart_wakeup_armed = false;
}

/**
 * \brief Domain callback to enable UART wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_enable_uart_cb(void)
{
    return 0;
}

/**
 * \brief Domain callback to disable UART wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_disable_uart_cb(void)
{
    pm_wakeup_disable_uart_wakeup();
    return 0;
}

/**
 * \brief Domain callback to disable timer wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_disable_timer_cb(void)
{
    disable_timer_interrupts();
    return 0;
}

/**
 * \brief Wakeup manager task handling GPIO/UART wake notifications.
 *
 * \param para Task parameter (unused).
 */
static void pm_wakeup_task(void *para)
{
    uint32_t wakeup_bits;
    uint32_t gpio_bits;
    pm_sleep_state_t state;
    int32_t val;
    bool in_low_power_state;

    (void)para;
    s_uart_task_handle = xTaskGetCurrentTaskHandle();

    while (1) {
        wakeup_bits = 0U;
        (void)xTaskNotifyWait(0UL,
                              ULONG_MAX,
                              &wakeup_bits,
                              pdMS_TO_TICKS(1000));

        if ((wakeup_bits & WAKEUP_NOTIFY_TIMER) != 0U &&
            pm_wakeup_src_enabled(PM_WAKEUP_TIMER)) {
            pm_wakeup_timer_timeout_handler();
        }

        state = pm_core_get_state();
        in_low_power_state = ((PM_SLEEP_STATE_OFF == state) ||
                              (PM_SLEEP_STATE_STANDBY == state) ||
                              (PM_SLEEP_STATE_SUSPEND == state));

        if (pm_wakeup_src_enabled(PM_WAKEUP_UART)) {
            if (!in_low_power_state) {
                if (s_uart_wakeup_armed) {
                    pm_wakeup_disable_uart_wakeup();
                }
            } else if (!s_uart_wakeup_armed) {
                pm_wakeup_arm_uart_wakeup_receive();
            }
        }

        if (in_low_power_state) {

            if ((wakeup_bits & WAKEUP_NOTIFY_UART_RX) != 0U &&
                pm_wakeup_src_enabled(PM_WAKEUP_UART)) {
                s_uart_wakeup_armed = false;
                val = pm_wakeup_decode_uart_signal();
                if (val == 1) {
                    sys_mng_record_wakeup_time();
                    if (pm_core_get_state() == PM_SLEEP_STATE_OFF || 
                        pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
                        sys_mng_resume_from_standby();
                    } else {
                        sys_mng_resume_from_suspend();
                    }
                } else if (val == 2) {
                    board_power_status();
                }
            }

            gpio_bits = (wakeup_bits & WAKEUP_NOTIFY_GPIO_MASK);
            if (gpio_bits != 0U) {
                sys_mng_record_wakeup_time();
                if (pm_core_get_state() == PM_SLEEP_STATE_OFF || 
                    pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
                    sys_mng_resume_from_standby();
                } else {
                    sys_mng_resume_from_suspend();
                }
            }

            if (pm_wakeup_src_enabled(PM_WAKEUP_UART) && !s_uart_wakeup_armed) {
                pm_wakeup_arm_uart_wakeup_receive();
            }
        }
    }
}

/* wakeup task is created by pm_wakeup_init() */

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Initialize wakeup manager.
 *
 * Resets wakeup table and reason state, then registers wakeup callbacks
 * with power domain manager.
 */

void pm_wakeup_init(void)
{
    memset(s_wakeup_tbl,
           0,
           sizeof(s_wakeup_tbl));

    pm_wakeup_init_default_sources();

    memset(&s_wakeup_reason,
           0,
           sizeof(s_wakeup_reason));

    pm_domain_register_aon_gpio_wakeup_fns(pm_board_enable_aon_gpio_wakeup, 
                                            pm_board_disable_aon_gpio_wakeup);

    LOG_DEBUG(LOG_MOD_SYSTEM, "pm_wakeup_init: callbacks registered\n");

    pm_wakeup_try_create_task();
}

/**
 * \brief Initialize wakeup manager.
 *
 * Resets wakeup table and reason state.
 */

void pm_wakeup_clear(void)
{
    memset(s_wakeup_tbl, 0, sizeof(s_wakeup_tbl));
}

/**
 * \brief Enable a single GPIO wakeup source.
 *
 * \param gpio GPIO number to arm as wakeup source.
 */
void pm_wakeup_enable_gpio_single(uint32_t gpio)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_GPIO);
    if (src == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_wakeup_enable_gpio_single: invalid GPIO source entry\n");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_GPIO;
    src->gpio.mode = PM_GPIO_WAKE_SINGLE;
    src->gpio.gpio_num = gpio;

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup_enable_gpio_single: enabled gpio=%u\n",
              gpio);

    pm_board_enable_gpio_wakeup();

    pm_wakeup_try_create_task();
}

/**
 * \brief Enable a GPIO wakeup group by bitmask.
 *
 * \param gpio_mask Bitmask of GPIO wake sources.
 */
void pm_wakeup_enable_gpio_group(uint32_t gpio_mask)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_GPIO);
    if (src == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_wakeup_enable_gpio_group: invalid GPIO source entry\n");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_GPIO;
    src->gpio.mode = PM_GPIO_WAKE_GROUP;
    src->gpio.gpio_mask = gpio_mask;

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup_enable_gpio_group: enabled gpio_mask=0x%08x\n",
              gpio_mask);

    pm_board_enable_gpio_wakeup();

    pm_wakeup_try_create_task();
}

/**
 * \brief Enable UART wakeup source.
 *
 * \param uart_id UART instance id used for wakeup.
 */
void pm_wakeup_enable_uart(uint32_t uart_id)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_UART);
    if (src == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_wakeup_enable_uart: invalid UART source entry\n");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_UART;
    src->uart.uart_id = uart_id;
    src->uart.rx_wakeup = true;

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup_enable_uart: enabled uart_id=%u\n",
              uart_id);

    pm_wakeup_enable_uart_cb();
    pm_wakeup_try_create_task();
}

/**
 * \brief Set timer wakeup timeout (backend selected by compile-time macro).
 *
 * \param timeout_ms Timer wakeup timeout in milliseconds.
 */
void pm_wakeup_config_timer_timeout_s(uint32_t timeout_ms)
{
    if (pm_domain_get_sleep_mode() != 0) {
        pm_domain_config_aon_timer(pdMS_TO_TICKS(timeout_ms * 1000U));
        return;
    }
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_TIMER);
    if (src == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_wakeup_config_timer_timeout_s: invalid TIMER source entry\n");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_TIMER;
    src->timer.timeout_ms = timeout_ms;
    src->timer.aon_timer = (PM_WAKEUP_TIMER_AON != 0);

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup_config_timer_timeout_s: set timeout_ms=%u aon_timer=%d\n",
              timeout_ms,
              src->timer.aon_timer);
}

/**
 * \brief Disable wakeup source by type.
 *
 * \param type Wakeup source type to disable.
 */
void pm_wakeup_enable(pm_wakeup_type_t type)
{
    if ((uint32_t)type == (uint32_t)(PM_WAKEUP_GPIO | PM_WAKEUP_UART | PM_WAKEUP_TIMER)) {
        pm_wakeup_init_default_sources();
        return;
    }

    {
        pm_wakeup_src_t *src = pm_wakeup_get_entry(type);
        if (src == NULL) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "pm_wakeup_enable: invalid source type=%d\n",
                      type);
            return;
        }

        if (!src->enabled) {
            pm_wakeup_src_t timer_backup = s_wakeup_tbl[PM_WAKEUP_TIMER];

            pm_wakeup_init_default_sources();

            if ((type != PM_WAKEUP_TIMER) && timer_backup.enabled) {
                s_wakeup_tbl[PM_WAKEUP_TIMER] = timer_backup;
            }

            src = pm_wakeup_get_entry(type);
            if ((src == NULL) || !src->enabled) {
                return;
            }
        }

        switch (type) {
        case PM_WAKEUP_GPIO:
            if (src->gpio.mode == PM_GPIO_WAKE_SINGLE) {
                pm_wakeup_enable_gpio_single(src->gpio.gpio_num);
            } else {
                pm_wakeup_enable_gpio_group(src->gpio.gpio_mask);
            }
            break;

        case PM_WAKEUP_UART:
            pm_wakeup_enable_uart(src->uart.uart_id);
            break;

        case PM_WAKEUP_TIMER:
            LOG_DEBUG(LOG_MOD_SYSTEM,
                      "pm_wakeup_enable: start timer timeout_ms=%u aon_timer=%d\n",
                      src->timer.timeout_ms,
                      src->timer.aon_timer);

            if (src->timer.timeout_ms > 0U) {
                (void)pm_wakeup_setup_power_up_timer((int32_t)src->timer.timeout_ms,
                                                     src->timer.aon_timer);
            } else {
                LOG_DEBUG(LOG_MOD_SYSTEM,
                          "skip timer start (timeout_ms=%u)\n",
                          src->timer.timeout_ms);
            }
            break;

        default:
            break;
        }
    }
}

/**
 * \brief Disable wakeup source by type.
 *
 * \param type Wakeup source type to disable.
 */
void pm_wakeup_disable(pm_wakeup_type_t type)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(type);
    if (src == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "pm_wakeup_disable: invalid source type=%d\n",
                  type);
        return;
    }

    (void)pm_board_disable_gpio_wakeup();
    (void)pm_wakeup_disable_uart_cb();
    (void)pm_wakeup_disable_timer_cb();

    memset(src, 0, sizeof(pm_wakeup_src_t));

    LOG_DEBUG(LOG_MOD_SYSTEM,
              "pm_wakeup_disable: disabled source type=%d\n",
              type);
}

/**
 * \brief Get wakeup source configuration by type.
 *
 * \param type Wakeup source type.
 * \return Pointer to wakeup source configuration, or NULL if out of range.
 */

const pm_wakeup_src_t* pm_wakeup_get(pm_wakeup_type_t type)
{
    return pm_wakeup_get_entry(type);
}

/**
 * \brief Record wakeup reason for later query.
 *
 * \param type Wakeup source type.
 * \param data Source-specific wakeup data.
 */
void pm_wakeup_set_reason(pm_wakeup_type_t type, uint32_t data)
{
    s_wakeup_reason.type = type;
    s_wakeup_reason.data = data;
}

/**
 * \brief Get last recorded wakeup reason.
 *
 * \return Last wakeup reason snapshot.
 */
pm_wakeup_reason_t pm_wakeup_get_reason(void)
{
    return s_wakeup_reason;
}

/**
 * \brief Notify wakeup module from GPIO ISR context.
 *
 * \param port GPIO port index.
 * \param pin GPIO pin index.
 * \param source Mapped wakeup source.
 */
void pm_wakeup_gpio_notify_from_isr(uint32_t port,
                                    uint32_t pin,
                                    pm_wakeup_source_t source)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (!pm_wakeup_src_enabled(PM_WAKEUP_GPIO)) {
        LOG_DEBUG(LOG_MOD_SYSTEM,
                  "pm_wakeup_signal_from_isr: GPIO wake disabled (port=%u pin=%u src=%d)\n",
                  port,
                  pin,
                  source);
        return;
    }

    if (s_gpio_wake_task_handle != NULL) {
        LOG_DEBUG(LOG_MOD_SYSTEM,
                  "pm_wakeup_signal_from_isr: notify (port=%u pin=%u src=%d)\n",
                  port,
                  pin,
                  source);
        xTaskNotifyFromISR(s_gpio_wake_task_handle,
                           1UL << source,
                           eSetBits,
                           &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    } else {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "pm_wakeup_signal_from_isr: wakeup task handle is NULL\n");
    }
}