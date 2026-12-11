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
 * @file    watchdog.c
 *
 * @brief   This file contains the implementation of the Watchdog driver (currently only supports Secure System Watchdog)
 *
 * @details
 */
#if CONFIG_MODULE_WATCHDOG_ENABLED

/****************************** Include files *********************************/
#include "watchdog_internal.h"
#include "watchdog_lld.h"
#if CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
#include "watchdog_lld_slowclk.h"
#endif
#include "clk.h"
#include "syna_device.h"
#include "irq.h"
#if CONFIG_MODULE_AON_ENABLED
#include "aon.h"
#endif


wdg_dev_t WDT_DRIVER_ctx = { .initialized = 0, .max_wdg_instances=WDG_MAX_INSTANCES, .counter_dev = SET_SYS_COUNTER_HW(), .wdg_dev = SET_WATCHDOG_HW()};

static wdg_type_en watchdog_get_type_from_ctx(wdg_dev_t *wdg_hw, int32_t id)
{
    return (wdg_type_en)wdg_hw->wdg_dev[id].wdg_type;
}


#define WATCHDOG_IRQ_DEFAULT_PRIORITY 6U

static volatile uint32_t g_watchdog_isr_sp;

/* Forward declarations for IRQ wrapper functions */
static int watchdog_irq_wrapper(unsigned int param);
static int watchdog_rst_irq_wrapper(unsigned int param);

void watchdog_set_isr_sp(uint32_t sp)
{
    g_watchdog_isr_sp = sp;
}

ROM_FUNC int32_t watchdog_init(void)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    if (!wdg_hw)
        return WATCHDOG_ERROR_UNKNOWN;

    if (wdg_hw->initialized > 0)
        return WATCHDOG_STATUS_OK;

    int32_t id = 0;
    for (id = 0; id < GET_WATCHDOG_MAX_INSTANCES(wdg_hw); ++id) {
        if (GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id) >= 0) {
            if (irq_request(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id), WATCHDOG_IRQ_DEFAULT_PRIORITY,
                            watchdog_irq_wrapper, (unsigned int)id) == 0) {
                irq_disable(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id));
            }
        }
        if (GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id) >= 0) {
            if (irq_request(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id), WATCHDOG_IRQ_DEFAULT_PRIORITY,
                            watchdog_rst_irq_wrapper, (unsigned int)id) == 0) {
                irq_disable(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id));
            }
        }
    }

    wdg_hw->initialized = 1;
    return WATCHDOG_STATUS_OK;
}

ROM_FUNC int32_t watchdog_deinit(void)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    if (!wdg_hw)
        return WATCHDOG_ERROR_UNKNOWN;

    if (!wdg_hw->initialized)
        return WATCHDOG_STATUS_OK;

    wdg_hw->initialized = -1;

    int32_t id = 0;
    for (id = 0; id < GET_WATCHDOG_MAX_INSTANCES(wdg_hw); ++id) {
        if (wdg_hw->watchdog_status[id] == WATCHDOG_RUNNING) {
            if (watchdog_get_type_from_ctx(wdg_hw, id) == CMSDK_WDT) {
#if CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
                wdg_lld_stop_slowclk(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id));
#endif
            } else {
                wdg_lld_stop(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id));
            }
            wdg_hw->watchdog_status[id] = WATCHDOG_IDLE;
        }

        if (GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id) >= 0) {
            CALL_FUNC(irq_disable(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
            CALL_FUNC(irq_clear_pending(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
            irq_release(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id));
        }
        if (GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id) >= 0) {
            CALL_FUNC(irq_disable(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
            CALL_FUNC(irq_clear_pending(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
            irq_release(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id));
        }
    }

    wdg_hw->initialized = 0;
    return WATCHDOG_STATUS_OK;
}

static int watchdog_irq_wrapper(unsigned int param)
{
    int32_t id = (int32_t)param;
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    if (!wdg_hw) {
        return 0;
    }
    uint32_t irq = GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id);
    if ((int32_t)irq >= 0) {
        irq_disable(irq);
    }
    if (id == 0) {
        watchdog_isr_handler(id, g_watchdog_isr_sp);
    }
    return 0;
}

static int watchdog_rst_irq_wrapper(unsigned int param)
{
    int32_t id = (int32_t)param;
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    if (!wdg_hw) {
        return 0;
    }
    uint32_t irq = GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id);
    if ((int32_t)irq >= 0) {
        irq_disable(irq);
    }
    return 0;
}

ROM_FUNC void watchdog_isr_handler(int32_t watchdog_id, uint32_t sp)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    device_base_t wdg_device;
    wdg_event_t intr_event;

    if (wdg_hw == NULL) {
        return;
    }

    /* Validate watchdog_id to prevent out-of-bounds access */
    if(watchdog_id < 0 || watchdog_id >= GET_WATCHDOG_MAX_INSTANCES(wdg_hw)) {
        return;
    }

    wdg_device = wdg_hw->wdg_dev[watchdog_id];
    intr_event.event_id = E_WATCHDOG_REBOOT;
    intr_event.p_msg = (void *)sp;
    CALL_DEVICE_EVENT(wdg_device, DRIVER_EVENT_MSG, (void*)&intr_event);
}

ROM_FUNC int32_t watchdog_start(int32_t id, uint32_t timeout_seconds)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    device_base_t wdg_device;
    int32_t rc = WATCHDOG_STATUS_OK;
    uint32_t timeout_ticks;
    uint32_t max_seconds;
    uint32_t clk_freq;
    wdg_event_t event;
    uint32_t temp_reg;
    uint32_t primask;

    if (!wdg_hw || wdg_hw->initialized <= 0)
        return WATCHDOG_ERROR_UNKNOWN;

    if(id < 0 || id >= GET_WATCHDOG_MAX_INSTANCES(wdg_hw))
        return WATCHDOG_ERROR_INVALID_ID;

    wdg_device = wdg_hw->wdg_dev[id];

#if !CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
    if (watchdog_get_type_from_ctx(wdg_hw, id) == CMSDK_WDT) {
        return WATCHDOG_ERROR_UNKNOWN;
    }
#endif

    /* Validate clock and timeout before entering the critical section to avoid
     * holding interrupts disabled during slow clock API calls. */
    CALL_FUNC(clk_get_rate(wdg_device.clk_id, &clk_freq));

    max_seconds = MAX_DELAY_SECONDS(clk_freq);

    if ((timeout_seconds < WATCHDOG_MIN_SECONDS) || (timeout_seconds > max_seconds))
        return WATCHDOG_ERROR_INVALID_TIMEOUT;

    timeout_ticks = SECONDS_TO_TICKS(timeout_seconds, clk_freq);

    /* Critical section: Atomically check and reserve the slot to close the window
     * where two concurrent callers could both observe IDLE and both proceed to start. */
    primask = __get_PRIMASK();
    __disable_irq();

    if (wdg_hw->watchdog_status[id] == WATCHDOG_RUNNING) {
        __set_PRIMASK(primask);
        return WATCHDOG_ERROR_BUSY;
    }

    wdg_hw->watchdog_status[id] = WATCHDOG_RUNNING;
    __set_PRIMASK(primask);

    /* Clear any pending IRQs before enabling to avoid spurious interrupts.
     * Note: For the Secure System Watchdog, the first timeout fires NonMaskableInt_IRQn,
     * which cannot be controlled via NVIC; irq_clear_pending/irq_enable are effectively
     * no-ops for that IRQ. For the Non-Secure watchdog both IRQs are NVIC-managed. */
    if (GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id) >= 0) {
        CALL_FUNC(irq_clear_pending(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
        CALL_FUNC(irq_enable(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
    }
    if (GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id) >= 0) {
        CALL_FUNC(irq_clear_pending(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
        CALL_FUNC(irq_enable(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
    }

    if (watchdog_get_type_from_ctx(wdg_hw, id) == SYS_WDT) {
        wdg_lld_init(GET_WATCHDOG_SYS_CNTR_BASE_ADDRESS(wdg_hw));
    }

#if CONFIG_MODULE_AON_ENABLED
	aon_por_get_reset_events(&temp_reg);
	/* Add M55_WATCHDOG event as trigger POR. Select which events
	   Trigger POR: bit#9 - M55 WD (Active High) */
	aon_por_set_reset_events(temp_reg | AON_POR_RST_EVENT_M55_WATCHDOG_MASK);
#endif

    /* Start hardware first, then fire event ΓÇö consistent with stop which fires after hardware stop */
    if (watchdog_get_type_from_ctx(wdg_hw, id) == CMSDK_WDT) {
#if CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
        wdg_lld_start_slowclk(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id), timeout_ticks);
#else
        return WATCHDOG_ERROR_UNKNOWN;
#endif
    } else {
        wdg_lld_start(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id), timeout_ticks);
    }

    event.event_id = E_WATCHDOG_START;
    event.p_msg = NULL;
    CALL_DEVICE_EVENT(wdg_device, DRIVER_EVENT_MSG, (void*)&event);

    /*    Notes :
        Secure System Watchdog:
            * First timeout (INT0)      - Triggers NonMaskableInt_IRQn (NMI cannot be enabled/disabled
                                          via NVIC; irq_clear_pending/EnableIRQ are no-ops for this IRQ)
            * Second timeout (INT1)     - Triggers immediate reset and masked using the global register @ 0x58130610
        Non Secure System Watchdog:
            * First timeout (INT0)      - Triggers NONSEC_WATCHDOG_IRQn
            * Second timeout (INT1)     - Triggers NONSEC_WATCHDOG_RESET_REQ_IRQn
    */

    return rc;
}

ROM_FUNC int32_t watchdog_stop(int32_t id)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    device_base_t wdg_device;
    int32_t rc = WATCHDOG_STATUS_OK;
    wdg_event_t event;
    uint32_t temp_reg;
    uint32_t primask;

    if (!wdg_hw || wdg_hw->initialized <= 0)
        return WATCHDOG_ERROR_UNKNOWN;

    if(id < 0 || id >= GET_WATCHDOG_MAX_INSTANCES(wdg_hw))
        return WATCHDOG_ERROR_INVALID_ID;

    wdg_device = wdg_hw->wdg_dev[id];

    /* Critical section: Atomically check and update status to prevent a concurrent
     * start from seeing IDLE after we have already decided to stop. */
    primask = __get_PRIMASK();
    __disable_irq();

    if (wdg_hw->watchdog_status[id] == WATCHDOG_IDLE) {
        __set_PRIMASK(primask);
        return WATCHDOG_ERROR_NOT_RUNNING;
    }

    wdg_hw->watchdog_status[id] = WATCHDOG_IDLE;
    __set_PRIMASK(primask);

    /* Stop hardware first to prevent further interrupts */
    if (watchdog_get_type_from_ctx(wdg_hw, id) == CMSDK_WDT) {
#if CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
        wdg_lld_stop_slowclk(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id));
#else
        return WATCHDOG_ERROR_UNKNOWN;
#endif
    } else {
        wdg_lld_stop(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id));
    }

#if CONFIG_MODULE_AON_ENABLED
	aon_por_get_reset_events(&temp_reg);
	aon_por_set_reset_events(temp_reg & ~AON_POR_RST_EVENT_M55_WATCHDOG_MASK);
#endif

    /* Disable and clear IRQs after hardware is stopped */
    if (GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id) >= 0) {
        CALL_FUNC(irq_disable(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
        CALL_FUNC(irq_clear_pending(GET_WATCHDOG_IRQ_BY_ID(wdg_hw, id)));
    }
    if (GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id) >= 0) {
        CALL_FUNC(irq_disable(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
        CALL_FUNC(irq_clear_pending(GET_WATCHDOG_RESET_IRQ_BY_ID(wdg_hw, id)));
    }

    event.event_id = E_WATCHDOG_STOP;
    event.p_msg = NULL;
    CALL_DEVICE_EVENT(wdg_device, DRIVER_EVENT_MSG, (void*)&event);

    return rc;
}

ROM_FUNC int32_t watchdog_get_status(int32_t id, en_watchdog_status* p_watchdog_status)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);

    if (p_watchdog_status == NULL)
        return WATCHDOG_ERROR_NULL_PTR;

    if(id < 0 || id >= GET_WATCHDOG_MAX_INSTANCES(wdg_hw))
        return WATCHDOG_ERROR_INVALID_ID;

    /* Critical section: Read status atomically */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    *p_watchdog_status = wdg_hw->watchdog_status[id];
    __set_PRIMASK(primask);

    return WATCHDOG_STATUS_OK;
}

ROM_FUNC int32_t watchdog_refresh(int32_t id)
{
    wdg_dev_t *wdg_hw = GET_DRIVER_CONTEXT(WDT_DRIVER);
    uint32_t primask;
    wdg_type_en wdg_type;
    int32_t rc = WATCHDOG_STATUS_OK;

    if (!wdg_hw || wdg_hw->initialized <= 0)
        return WATCHDOG_ERROR_UNKNOWN;

    if(id < 0 || id >= GET_WATCHDOG_MAX_INSTANCES(wdg_hw))
        return WATCHDOG_ERROR_INVALID_ID;

    /* Critical section: Check status and refresh atomically to prevent a concurrent
     * stop from halting the watchdog between the status check and the refresh call. */
    primask = __get_PRIMASK();
    __disable_irq();

    if (wdg_hw->watchdog_status[id] == WATCHDOG_IDLE) {
        __set_PRIMASK(primask);
        return WATCHDOG_ERROR_NOT_RUNNING;
    }

    wdg_type = watchdog_get_type_from_ctx(wdg_hw, id);
    if (wdg_type == CMSDK_WDT) {
#if CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED
        wdg_lld_refresh_slowclk(GET_WATCHDOG_CTRL_BASE_ADDRESS(wdg_hw, id));
#else
        rc = WATCHDOG_ERROR_UNKNOWN;
#endif
    } else {
        wdg_lld_refresh(GET_WATCHDOG_REF_BASE_ADDRESS(wdg_hw, id));
    }

    __set_PRIMASK(primask);

    return rc;
}

bool debugger_is_attached(void)
{
    /* C_DEBUGEN bit is set when CPU is under debugger control */
    return ((DCB->DHCSR & DCB_DHCSR_C_DEBUGEN_Msk) != 0U);
}

#endif /* CONFIG_MODULE_WATCHDOG_ENABLED */
