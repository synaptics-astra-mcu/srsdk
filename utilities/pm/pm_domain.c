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
* \file    pm_domain.c
*
* \brief   This file contains APIs and local functions for domain power management.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "pm_domain.h"
#include "pm_core_internal.h"
#include "pm_runtime.h"
#include "syna_device.h"
#include "secure_definition.h"
#if CONFIG_MODULE_DHL_DDR_ENABLED
#include "dhl_lib.h"
#endif
#include <FreeRTOS.h>
#include <queue.h>
#include <semphr.h>
#include <stdio.h>
#include <string.h>
#include "arch_pwr.h"
#include "board.h"
#include "fw_tasks.h"
#include "irq.h"
#include "seclib/seclib.h"
#include "logger.h"
#include "pcsm.h"
#include "ppu.h"
#include "timer.h"
#include "pm_wakeup.h"
#include "registers/mcs_sec_registers.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/* MCU low-power sequencer implementation (moved from mcu_lp.c). */

#define PM_VALID_DOMAIN(id)   ((uint32_t)(id) < (uint32_t)PD_INSTANCE_COUNT)
#define PM_CORE_MAX_WAKEUP_SRCS  ((uint32_t)PM_WAKEUP_COUNT)
#define PM_DDR_READY_TIMEOUT_MS 20U

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

typedef enum {
    MCU_PLL_OFF = 0,
    MCU_PLL_LOW,
    MCU_PLL_HIGH,
} mcu_pll_mode_t;

typedef enum {
    MCU_LP_MSG_ADD_WAKEUP_SRC,
    MCU_LP_MSG_CLEAR_WAKEUP_SRC,
    MCU_LP_MSG_SET_POWER_MODE,
    MCU_LP_MSG_ENTER_SLEEP,
} mcu_domain_msg_type_e;

typedef struct {
    mcu_domain_msg_type_e type;
    union {
        struct {
            pm_wakeup_event_e src;
            bool              polarity;
        } wakeup;
        struct {
            power_state_e pstate;
        } mode;
        struct {
            uint32_t timeout_ticks;
        } sleep;
    };
} mcu_domain_msg_t;

static mcu_domain_wakeup_cb_t s_wakeup_cb = NULL;
static SemaphoreHandle_t s_pm_domain_mutex = NULL;

/** Last AON GPIO wakeup source recorded from ISR; readable by LP task. */
static volatile pm_wakeup_source_t s_aon_gpio_wakeup_source = (pm_wakeup_source_t)-1;

/* User configuration on mcu deepsleep mode */
static int32_t mcu_domain_deepsleep_mode = CONFIG_MCU_SLEEP_MODE;
static bool s_sleep_in_progress = false;


pm_domain_registry_t s_domain_registry[DEV_PM_DOMAIN_COUNT];

/** \brief Linker-section start symbol for domain PM descriptors. */
extern domain_pm_desc_t __domain_pm_descs_start__;

/** \brief Linker-section end symbol for domain PM descriptors. */
extern domain_pm_desc_t __domain_pm_descs_end__;


/*******************************************************************************
*                         Local Function Prototypes
*******************************************************************************/

static void pm_domain_aon_timer_callback(uint32_t timer_id, timer_event event);
static int32_t pm_domain_start_aon_timer(uint32_t timeout_ticks, uint32_t *timer_id);
static void pm_domain_mcu_pll_force_set(mcu_pll_mode_t mode);
static int32_t pm_domain_mcu_pre_dsleep(pd_instance_en pd_id);
static int32_t pm_domain_mcu_post_dsleep(pd_instance_en pd_id);
static int32_t pm_domain_get_power_state(pd_instance_en pd_id,
                                pm_domain_power_state_t *state);
static BaseType_t pm_domain_request_clear_wakeup_source(pm_wakeup_event_e src,
                                               BaseType_t from_isr);
static int32_t pm_domain_asoc_enter(asoc_domain_state_t target);
static int32_t pm_domain_asoc_exit(asoc_domain_state_t from);
static int32_t wait_for_ddr_hw_ready(uint32_t timeout_ms);
static int32_t pm_domain_board_enter(board_pm_state_t target);
static int32_t pm_domain_board_exit(board_pm_state_t from);
static pm_status_t pm_domain_mcu_enter(mcu_pm_state_t mcu_state);
static BaseType_t pm_domain_request_add_wakeup_source(pm_wakeup_event_e src,
                                               bool polarity,
                                               BaseType_t from_isr);
static BaseType_t pm_domain_request_set_power_mode(power_state_e pstate,
                                               BaseType_t from_isr);
static BaseType_t pm_domain_mcu_suspend(uint32_t timeout_ticks,
                                        BaseType_t from_isr);
static pm_status_t pm_domain_lock(void);
static void pm_domain_unlock(void);

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/******************************************************************************
 * STATIC INTERNAL IMPLEMENTATION
 ******************************************************************************/

/**
* \brief Find one registered device entry by module identifier.
*
* \param domain
* Runtime PM domain registry to search.
*
* \param id
* Module identifier to match.
*
* \return Entry index on success, -1 if not found.
*/
static int32_t pm_domain_find_by_id(const pm_domain_registry_t *domain, pm_module_id_t id)
{
    for (uint32_t i = 0U; i < domain->count; i++) {
        if (domain->entries[i].module_id == id)
            return (int32_t)i;
    }
    return -1;
}

/**
* \brief Return the next free registry slot using current domain count.
*
* \param domain
* Runtime PM domain registry.
*
* \return Free slot index, or -1 if registry is full.
*/
static int32_t pm_domain_find_free(const pm_domain_registry_t *domain)
{
    if (domain->count >= CONFIG_PM_MAX_DOMAIN_DEVICES)
        return -1;
    return (int32_t)domain->count;
}

/**
* \brief Suspend one registry entry according to its PM callbacks and policy.
*
* \param e
* Registry entry to suspend.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_entry_suspend(pm_domain_entry_t *e, asoc_domain_state_t state)
{
    if (e->suspend != NULL) {
        if (e->suspend(state) != 0) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: suspend failed for '%s'\n", e->name);
            return PM_ERR_OP_FAILED;
        }
    }
    return PM_OK;
}

/**
* \brief Resume one domain registry entry according to its PM callbacks and policy.
*
* \param e
* Registry entry to resume.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_entry_resume(pm_domain_entry_t *e, asoc_domain_state_t state)
{
    if (e->resume != NULL) {
        int32_t rc = e->resume(state);
        if (rc != 0) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: resume failed for '%s' (rc=%d)\n", e->name, rc);
            return PM_ERR_OP_FAILED;
        }
    }
    return PM_OK;
}

/**
* \brief Register one PM-managed device into current domain registry.
*
* \param module_id
* Module identifier.
*
* \param name
* Device name.
*
* \param dev_ctx
* Device PM context pointer.
*
* \param dev_ops
* Device PM operations table pointer.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
pm_status_t pm_domain_module_register(dev_pm_domain_t domain_id, const domain_pm_desc_t *desc)
{

    if ((desc == NULL) || (desc->name == NULL) ||
        (desc->suspend == NULL) || (desc->resume == NULL) ||
        (desc->module_id == PM_MODULE_ID_INVALID) || (domain_id >= DEV_PM_DOMAIN_COUNT)) {
        LOG_WARNING(LOG_MOD_SYSTEM, "pm_runtime_domain_register: invalid arguments\n");
        return PM_ERR_INVALID_ARGS;
    }

    pm_domain_registry_t *domain = &s_domain_registry[domain_id];

    if (pm_domain_find_by_id(domain, desc->module_id) >= 0) {
        LOG_INFO(LOG_MOD_SYSTEM, "pm_runtime_domain_register: id=%d already registered\n",
                    (int)desc->module_id);
        return PM_OK;
    }

    int32_t slot = pm_domain_find_free(domain);
    if (slot < 0) {
        LOG_WARNING(LOG_MOD_SYSTEM, "pm_runtime_domain_register: registry full (max=%u)\n",
                  (unsigned)CONFIG_PM_MAX_DOMAIN_DEVICES);
        return PM_ERR_REGISTRY_FULL;
    }

    pm_domain_entry_t *entry = &domain->entries[slot];
    entry->module_id = desc->module_id;
    entry->domain    = desc->domain;
    entry->suspend   = desc->suspend;
    entry->resume    = desc->resume;
    (void)strncpy(entry->name, desc->name, PM_DOMAIN_MODULE_NAME_MAX_LEN - 1U);
    entry->name[PM_DOMAIN_MODULE_NAME_MAX_LEN - 1U] = '\0';
    domain->count++;

    LOG_DEBUG(LOG_MOD_SYSTEM, "pm_domain_register: [%u] registered '%s' (id=%d)\n",
              (unsigned)(domain->count - 1U), entry->name, (int)entry->module_id);
    return PM_OK;
}

/**
* \brief Auto-register all domain callbacks declared in linker section \c domain_pm.
*/
void pm_register_domain_cb(void)
{
    static bool s_registered = false;

    if (s_registered)
        return;

    s_registered = true;

    domain_pm_desc_t *desc = &__domain_pm_descs_start__;
    domain_pm_desc_t *end  = &__domain_pm_descs_end__;

    for (; desc < end; desc++) {
        int32_t rc = pm_domain_module_register(desc->domain, desc);
        if (rc != PM_OK) {
            LOG_WARNING(LOG_MOD_SYSTEM,
                      "mcu_lp: register failed for '%s' (rc=%d)\n",
                      desc->name, rc);
        }
    }
}

/**
* \brief Suspend all registered devices in one power domain.
*
* \param pd_id
* Power domain identifier.
*
* \return First non-busy error seen, or PM_OK.
*/
pm_status_t pm_domain_suspend_devices(dev_pm_domain_t domain_id, asoc_domain_state_t state)
{
    pm_status_t first_err = PM_OK;
    pm_domain_registry_t *domain = &s_domain_registry[domain_id];

    for (uint32_t i = 0U; i < domain->count; i++) {
        int32_t r = pm_domain_entry_suspend(&domain->entries[i], state);
        if (r != PM_OK && r != PM_ERR_BUSY && first_err == PM_OK)
            first_err = r;
    }
    return first_err;
}

/**
* \brief Resume all registered devices in one power domain.
*
* Devices are resumed in reverse registration order.
*
* \param pd_id
* Power domain identifier.
*
* \return First error seen, or PM_OK.
*/
pm_status_t pm_domain_resume_devices(dev_pm_domain_t domain_id, asoc_domain_state_t state)
{
    pm_status_t first_err = PM_OK;

    pm_domain_registry_t *domain = &s_domain_registry[domain_id];

    for (int32_t i = (int32_t)domain->count - 1; i >= 0; i--) {
        int32_t r = pm_domain_entry_resume(&domain->entries[i], state);
        if (r != PM_OK && first_err == PM_OK)
            first_err = r;
    }

    return first_err;
}

/**
* \brief Convert PM Core MCU state to PCSM power state.
*
* \param mcu_state
* PM Core MCU state.
*
* \return Corresponding PCSM power state.
*/
static power_state_e pm_domain_mcu_state_to_pcsm(mcu_pm_state_t mcu_state)
{
    switch (mcu_state) {
    case MCU_PM_DS_MRET:     return PM_STATE_MEM_RET;
    case MCU_PM_DS_FRET:     return PM_STATE_FULL_RET;
    case MCU_PM_DS_STANDBY:  return PM_STATE_STANDBY;
    default:                 return PM_STATE_FULL_RET;
    }
}

/**
* \brief Transition ASOC domain into a lower-power state.
*
* DOMAIN_PM_SUSPEND  - DDR self-refresh; CA55 held in reset.
* DOMAIN_PM_POWEROFF - DDR full power-down + CA55 isolation.
*
* \param target  Requested ASOC low-power state.
*
* \return 0 on success, -1 on failure.
*/
static int32_t pm_domain_asoc_enter(asoc_domain_state_t target)
{
    if (target != DOMAIN_PM_ACTIVE &&
        (pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_SUSPEND || pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_OFF)) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: suspend - target state %d\n", (int)target);
        pm_wakeup_enable(PM_WAKEUP_GPIO);
        pm_wakeup_enable(PM_WAKEUP_UART);
        pm_wakeup_enable(PM_WAKEUP_TIMER);
    }
    pm_domain_suspend_devices(DEV_PM_DOMAIN_ASOC, target);
    switch (target) {
    case DOMAIN_PM_SUSPEND:
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: suspend - DDR self-refresh\n");

        if (sys_ddr_suspend() != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "domain_pm: DDR self-refresh failed\n");
            return -1;
        }
        break;

    case DOMAIN_PM_POWEROFF:
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: suspend - DDR power-down + CA55 off\n");

        sys_ddr_power_down();
        if (!pm_core_get_asoc_powered_on()) {
            asoc_chip_ctrl_poweroff();
        }
        break;

    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "asoc_domain_suspend: unexpected target %d\n",
                  (int)target);
        return -1;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: suspend complete (state=%d)\n", (int)target);
    return 0;
}

/**
* \brief Bring ASOC back to active from a lower-power state.
*
* DOMAIN_PM_SUSPEND  - warm DDR init, restore clocks, release CA55.
* DOMAIN_PM_POWEROFF - power on CA55, cold DDR init, restore clocks.
*
* \param from  Previous ASOC low-power state.
*
* \return 0 on success, -1 on failure.
*/
static int32_t pm_domain_asoc_exit(asoc_domain_state_t from)
{
    if (from != DOMAIN_PM_ACTIVE &&
        (pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_SUSPEND || pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_OFF)) {
       LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: resume - from state %d\n", (int)from);
        pm_wakeup_disable(PM_WAKEUP_GPIO);
        pm_wakeup_disable(PM_WAKEUP_UART);
        pm_wakeup_disable(PM_WAKEUP_TIMER);
    }
    else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: resume - from active state\n");
    }
    switch (from) {
    case DOMAIN_PM_SUSPEND:
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: resume from self-refresh\n");
        if(pm_core_get_asoc_powered_on()) {
            acpu_power_off(true);
            vTaskDelay(pdMS_TO_TICKS(1));
            acpu_power_off(false);
        }

        set_secure_attributes();
        asoc_init_clock();
        vTaskDelay(pdMS_TO_TICKS(2));
#if CONFIG_MODULE_DHL_DDR_ENABLED
        if (wait_for_ddr_hw_ready(PM_DDR_READY_TIMEOUT_MS) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "domain_pm: DDR hw not ready before warm init\n");
            return -1;
        }
        {
            /*
             * CACHE COHERENCY WORKAROUND: Warm DDR initialization
             * 
             * The ARM Cortex-M52 has a micro-architectural cache coherency issue
             * where high I-cache activity during warm DDR initialization can delay
             * DMC register writes beyond timing limits, causing hard faults.
             * 
             * Root cause: When I-cache is under high pressure (large code size),
             * victim cache fills are prioritized over peripheral register writes
             * in the write buffer arbitration logic.
             * 
             * Fix: Use explicit __ISB()/__DSB() barriers before warm init to ensure
             * cache coherency and prevent register write timing violations.
             */
            __ISB();  /* Instruction synchronization barrier */
            __DSB();  /* Data synchronization barrier */
            
            ddr_config_t ddr_config = {};
            DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, true); /* warm init */
            if (sys_ddr_init(&ddr_config) != 0) {
                LOG_ERROR(LOG_MOD_SYSTEM, "domain_pm: DDR warm init failed\n");
                return -1;
            }
            
            __ISB();  /* Instruction synchronization barrier */
            __DSB();  /* Data synchronization barrier */
        }
#endif
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: asoc chip ctrl power on\n");
        break;

    case DOMAIN_PM_POWEROFF:
        LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: resume from power-off (cold boot)\n");
        if(pm_core_get_asoc_powered_on()) {
            acpu_power_off(true);
            vTaskDelay(pdMS_TO_TICKS(1));
            acpu_power_off(false);
        }
        setup_soc();
        set_secure_attributes();
        asoc_init_clock();

#if CONFIG_MODULE_DHL_DDR_ENABLED
        if (wait_for_ddr_hw_ready(PM_DDR_READY_TIMEOUT_MS) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "domain_pm: DDR hw not ready before cold init\n");
            return -1;
        }
        {
            /*
             * Cache synchronization for DDR cold initialization
             * See warm init above for detailed explanation of cache coherency issue
             */
            __ISB();  /* Instruction synchronization barrier */
            __DSB();  /* Data synchronization barrier */
            
            ddr_config_t ddr_config = {};
            DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, false); /* cold init */
            if (sys_ddr_init(&ddr_config) != 0) {
                LOG_ERROR(LOG_MOD_SYSTEM, "domain_pm: DDR cold init failed\n");
                return -1;
            }
            
            __ISB();  /* Instruction synchronization barrier */
            __DSB();  /* Data synchronization barrier */
        }
#endif
        break;

    default:
        LOG_WARNING(LOG_MOD_SYSTEM, "asoc_domain_resume: unexpected state %d\n",
                  (int)from);
        return -1;
    }
    pm_domain_resume_devices(DEV_PM_DOMAIN_ASOC, from);
    LOG_DEBUG(LOG_MOD_SYSTEM, "domain_pm: resume complete (from=%d)\n", (int)from);
    return 0;
}

static int32_t wait_for_ddr_hw_ready(uint32_t timeout_ms)
{
    TickType_t start_ticks;
    TickType_t timeout_ticks;
    volatile uint32_t *ppc_int_clr =
        (volatile uint32_t *)(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET);
    volatile uint32_t *ppc_int_stat =
        (volatile uint32_t *)(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_STAT_OFFSET);

    timeout_ticks = pdMS_TO_TICKS(timeout_ms);
    if (timeout_ticks == 0U) {
        timeout_ticks = 1U;
    }

    start_ticks = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_ticks) < timeout_ticks) {
        uint32_t asoc_pwr_strs;
        uint32_t ppc_status;

        *ppc_int_clr = 0xFFFFFFFFU;
        *ppc_int_clr = 0U;

        asoc_pwr_strs = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET);
        ppc_status = *ppc_int_stat;
        if ((asoc_pwr_strs & MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK) != 0U &&
            ppc_status == 0U) {
            return 0;
        }

        vTaskDelay(pdMS_TO_TICKS(1));
    }

    LOG_ERROR(LOG_MOD_SYSTEM,
              "domain_pm: timeout waiting DDR hw ready (asoc_pwr_strs=0x%08X, ppc_int_stat=0x%08X)\n",
              hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET),
              *ppc_int_stat);
    return -1;
}

/**
* \brief Transition board power rails into a lower-power state.
*
* BOARD_PM_DDR_RETAIN - keep VDDM, cut VTT only.
* BOARD_PM_SUSPEND    - DDR self-refresh: cut VTT, gate VCORE.
* BOARD_PM_POWEROFF   - full rail removal: VDDM + VTT + VCORE off.
*
* \param target  Requested board low-power state.
*
* \return 0 on success, -1 on unsupported target.
*/
static int32_t pm_domain_board_enter(board_pm_state_t target)
{
    switch (target) {
    case BOARD_PM_DDR_RETAIN:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: suspend - DDR retain (VTT off, VDDM kept)\n");
        board_sdram_refresh();
        break;

    case BOARD_PM_SUSPEND:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: suspend - DDR self-refresh (VTT off, VCORE gated)\n");
        if (!pm_core_get_asoc_powered_on()) {
            board_soc_poweroff();
            acpu_power_off(true);
        }
        board_sdram_refresh();
        break;

    case BOARD_PM_POWEROFF:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: suspend - full poweroff (VDDM + VTT + VCORE off)\n");
        board_sdram_poweroff();
        if (!pm_core_get_asoc_powered_on()) {
            board_soc_poweroff();
            acpu_power_off(true);
        }
        break;

    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_domain_board_enter: unexpected target %d\n",
                  (int)target);
        return -1;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: suspend complete (state=%d)\n", (int)target);
    return 0;
}

/**
* \brief Bring board power rails back to active from a lower-power state.
*
* BOARD_PM_DDR_RETAIN - restore VTT.
* BOARD_PM_SUSPEND    - restore VCORE then DDR rails.
* BOARD_PM_POWEROFF   - restore all rails.
*
* \param from  Previous board low-power state.
*
* \return 0 on success, -1 on unsupported state.
*/
static int32_t pm_domain_board_exit(board_pm_state_t from)
{
    switch (from) {
    case BOARD_PM_DDR_RETAIN:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: resume from DDR retain (restore VTT)\n");
        board_sdram_poweron();
        break;

    case BOARD_PM_SUSPEND:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: resume from self-refresh (VCORE + DDR rails on)\n");
        board_soc_poweron();
        acpu_power_off(false);
        board_sdram_poweron();
        break;

    case BOARD_PM_POWEROFF:
        LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: resume from poweroff (all rails on)\n");
        board_sdram_poweron();
        board_soc_poweron();
        acpu_power_off(false);
        break;

    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "pm_domain_board_exit: unexpected state %d\n",
                  (int)from);
        return -1;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "board_pm: resume complete (from=%d)\n", (int)from);
    return 0;
}

/**
* \brief Enter MCU low-power state after PM domains are prepared.
*
* \param mcu_state
* Target MCU PM state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
static pm_status_t pm_domain_mcu_enter(mcu_pm_state_t mcu_state)
{
    /* Validate at least one wakeup source is registered */
    uint32_t wakeup_count = 0U;
    uint32_t timer_ticks  = 0U;

    /* deep sleep requires Domain+Board to be non-ACTIVE; auto-enter via dynamic state if needed */
    if (mcu_state != MCU_PM_ACTIVE_SLEEP) {
        const pm_core_map_entry_t *cur = pm_core_get_entry(s_current_state);
        if (cur && cur->domain == DOMAIN_PM_ACTIVE && cur->board == BOARD_PM_ACTIVE) {
            LOG_DEBUG(LOG_MOD_SYSTEM,
                     "%s: Domain+Board still ACTIVE - "
                     "entering SOC_PM_DYNAMIC first\n", __func__);
            const pm_core_map_entry_t *dyn = pm_core_get_entry(SOC_PM_DYNAMIC);
            pm_status_t ret;
            if (dyn == NULL) {
                LOG_ERROR(LOG_MOD_SYSTEM,
                          "%s: dynamic state map missing\n", __func__);
                return PM_STATUS_ERROR;
            }

            s_current_state = SOC_PM_DYNAMIC;
            ret = pm_domain_enter(dyn->name, dyn->board, dyn->domain, MCU_PM_ACTIVE);
            if (ret != 0) {
                LOG_ERROR(LOG_MOD_SYSTEM,
                          "%s: Domain+Board entry failed (%d)\n", __func__, ret);
                return (pm_status_t)ret;
            }
        }

        cur = pm_core_get_entry(s_current_state);
        if (cur && cur->domain == DOMAIN_PM_ACTIVE && cur->board == BOARD_PM_ACTIVE) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "%s: Domain+Board still ACTIVE after entry - "
                      "refusing MCU deep sleep\n", __func__);
            return PM_STATUS_ERROR;
        }
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: mcu_state=%d\n", __func__, (int)mcu_state);

    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        if (s_wakeup_table[i].valid) {
            wakeup_count++;
            if (s_wakeup_table[i].cfg.src == PM_WAKEUP_SLOWCLK_TIMER)
                timer_ticks = s_wakeup_table[i].cfg.timeout_ticks;
        }
    }
    if (wakeup_count == 0U) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: no wakeup source configured\n", __func__);
        return PM_STATUS_ERROR;
    }

    pm_core_map_entry_t *cur = pm_core_get_current_entry_mutable();
    if (cur != NULL) {
        cur->mcu = mcu_state;
    }

    if (mcu_state == MCU_PM_ACTIVE_SLEEP) {
        for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
            if (s_wakeup_table[i].valid)
                pm_domain_request_add_wakeup_source(s_wakeup_table[i].cfg.src,
                                                  s_wakeup_table[i].cfg.polarity,
                                                  pdFALSE);
        }
        pm_domain_request_set_power_mode(PM_STATE_ON, pdFALSE);
        pm_domain_mcu_suspend(timer_ticks, pdFALSE);
        return PM_STATUS_OK;
    }

    power_state_e pcsm_state = pm_domain_mcu_state_to_pcsm(mcu_state);
    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        if (s_wakeup_table[i].valid)
            pm_domain_request_add_wakeup_source(s_wakeup_table[i].cfg.src,
                                              s_wakeup_table[i].cfg.polarity,
                                              pdFALSE);
    }
    int32_t first_err = pm_runtime_suspend_devices(pm_domain_domain_self());
    if (first_err != PM_OK)
        return first_err;

    pm_domain_request_set_power_mode(pcsm_state, pdFALSE);
    pm_domain_mcu_suspend(timer_ticks, pdFALSE);
    return PM_STATUS_OK;
}

/**
* \brief AON timer callback for one-shot wakeup timer.
*
* \param timer_id  Timer instance ID.
* \param event     Timer event type.
*/
static void pm_domain_aon_timer_callback(uint32_t timer_id, timer_event event)
{
    (void)timer_id;
    (void)event;
}

/**
* \brief Start one-shot AON timer in slow-clock ticks.
*
* \param timeout_ticks  Timeout in slow-clock ticks.
* \param timer_id       Output timer ID from timer subsystem.
*
* \return Timer subsystem return code.
*/
static int32_t pm_domain_start_aon_timer(uint32_t timeout_ticks, uint32_t *timer_id)
{
    int32_t rc;

    if ((rc = timer_init()) != 0) {
        LOG_ERROR(LOG_MOD_TIMER, "mcu_lp: timer_init failed (%d)\n", rc);
        return rc;
    }

    rc = timer_start_ticks_slowclk(timeout_ticks, pm_domain_aon_timer_callback,
                                   timer_id, TIMER_MODE_ONE_SHOT);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, "mcu_lp: timer_start failed (%d)\n", rc);
    }
    return rc;
}

/**
* \brief Start one-shot AON timer in slow-clock ticks.
*
* \param timer_id       Output timer ID from timer subsystem.
*
* \return Timer subsystem return code.
*/
static int32_t pm_domain_stop_aon_timer(uint32_t timer_id)
{
    int32_t rc;

    if ((rc = timer_stop(timer_id)) != 0) {
        LOG_ERROR(LOG_MOD_TIMER, "mcu_lp: timer_stop failed (%d)\n", rc);
    }
    return rc;
}

/**
* \brief Force MCU PLL operating mode during sleep transitions.
*
* \param mode  Requested PLL mode.
*/
static void pm_domain_mcu_pll_force_set(mcu_pll_mode_t mode)
{
    switch (mode) {
    case MCU_PLL_LOW:
    case MCU_PLL_OFF:
        clk_soc_init_tree(CLK_PLL_CFG_BYPASS);
        break;
    case MCU_PLL_HIGH:
        clk_soc_init_tree(CLK_PLL_CFG_MID_PLUS);
        break;
    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "mcu_lp: invalid PLL mode %d\n", mode);
        return;
    }
    SystemCoreClockUpdate();
    __DSB();
    __ISB();
    LOG_DEBUG(LOG_MOD_SYSTEM, "mcu_lp: PLL mode %d, clk=%lu Hz\n",
              mode, SystemCoreClock);
}

/**
* \brief Execute pre-deep-sleep checks and driver suspend sequence.
*
* \param pd_id  Power-domain ID.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_mcu_pre_dsleep(pd_instance_en pd_id)
{
    pm_domain_power_state_t hw = {0};
    int32_t ret = pm_domain_get_power_state(pd_id, &hw);
    if (ret == PM_OK) {
        if (hw.curr != PM_STATE_ON) {
            LOG_WARNING(LOG_MOD_SYSTEM,
                "mcu_lp: pre_dsleep domain %d HW state is %s, expected ON\n",
                pd_id, pm_hw_state_str(hw.curr));
            return PM_ERR_OP_FAILED;
        }
        if (is_power_domain_stable((pcsm_instance_en)pd_id) != 1) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: pre_dsleep domain %d not stable\n", pd_id);
            return PM_ERR_OP_FAILED;
        }
    }
    sec_attibutes_set();
    arch_pre_dsleep();
    return PM_OK;
}

/**
* \brief Execute post-deep-sleep checks and driver resume sequence.
*
* \param pd_id  Power-domain ID.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_mcu_post_dsleep(pd_instance_en pd_id)
{
    arch_post_dsleep();

    /* Always attempt device resume after deep sleep wakeup. */
    int32_t first_err = pm_runtime_resume_devices(pd_id);

    pm_domain_power_state_t hw = {0};
    int32_t ret = pm_domain_get_power_state(pd_id, &hw);
    if (ret == PM_OK) {
        if (hw.curr != PM_STATE_ON) {
            LOG_WARNING(LOG_MOD_SYSTEM,
                "mcu_lp: post_dsleep domain %d HW state is %s after wakeup\n",
                pd_id, pm_hw_state_str(hw.curr));
            if (first_err == PM_OK)
                first_err = PM_ERR_OP_FAILED;
        }
        if (is_power_domain_stable((pcsm_instance_en)pd_id) != 1) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: post_dsleep domain %d not stable\n", pd_id);
            if (first_err == PM_OK)
                first_err = PM_ERR_OP_FAILED;
        }
    }
    sec_attibutes_clear();
    return first_err;
}

/**
* \brief Queue request to clear a wakeup source.
*
* \param src       Wakeup event source.
* \param from_isr  pdTRUE when called from ISR context.
*
* \return pdTRUE on success
*/
static BaseType_t pm_domain_request_clear_wakeup_source(pm_wakeup_event_e src,
                                               BaseType_t from_isr)
{
    LOG_DEBUG(LOG_MOD_SYSTEM,
            "mcu_lp: disarm wakeup src=%d\n", (int)src);
    NVIC_ClearPendingIRQ(src);
    NVIC_DisableIRQ(src);
    pcsm_clear_wakeup_mask(pm_domain_domain_self(),
                            1U << src);
    return pdTRUE;
}

/**
* \brief Get previous and current hardware power state for a domain.
*
* \param pd_id   Power-domain ID.
* \param state   Output structure for previous/current state.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_get_power_state(pd_instance_en pd_id,
                                pm_domain_power_state_t *state)
{
    uint32_t raw = 0U;
    struct pcsm_reg_state_sts sts;

    if ((state == NULL) || !PM_VALID_DOMAIN(pd_id) ||
        (int)pd_id >= (int)PCSM_INSTANCE_COUNT) {
        return PM_ERR_INVALID_ARGS;
    }

    int32_t rc = get_power_state(pd_id, &raw);
    if (rc != 0)
        return rc;

    sts = *(struct pcsm_reg_state_sts *)&raw;
    state->curr = (power_state_e)sts.pcsm_curr_st;
    state->prev = (power_state_e)sts.pcsm_prev_st;
    return PM_OK;
}

/**
* \brief Queue request to arm a wakeup source.
*
* \param src       Wakeup event source.
* \param polarity  Wakeup polarity for source.
* \param from_isr  pdTRUE when called from ISR context.
*
* \return pdTRUE on success
*/
static BaseType_t pm_domain_request_add_wakeup_source(pm_wakeup_event_e src,
                                             bool polarity,
                                             BaseType_t from_isr)
{
    LOG_DEBUG(LOG_MOD_SYSTEM,
            "mcu_lp: arm wakeup src=%d pol=%d\n",
            (int)src, (int)polarity);

    pcsm_set_wakeup(pm_domain_domain_self(),
                    1U << src,
                    (uint32_t)polarity << src);
    NVIC_ClearPendingIRQ(src);
    NVIC_EnableIRQ(src);
    return pdTRUE;
}

/**
* \brief Queue request to set target power mode.
*
* \param pstate    Target power state.
* \param from_isr  pdTRUE when called from ISR context.
*
* \return pdTRUE on success
*/
static power_state_e updated_pstate;
static BaseType_t pm_domain_request_set_power_mode(power_state_e pstate,
                                          BaseType_t from_isr)
{
    LOG_DEBUG(LOG_MOD_SYSTEM,
            "mcu_lp: set power mode %s\n",
            pm_hw_state_str(pstate));
    if (pcsm_ctrl_config_ds_mode(
            (pcsm_instance_en)pm_domain_domain_self(),
            pstate) != PCSM_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                    "mcu_lp: pcsm_ctrl_config_ds_mode failed pstate=%d\n",
                    (int)pstate);
    }
    ppu_set_power_mode(pm_domain_domain_self(), pstate);
    updated_pstate = pstate;
    return pdTRUE;
}

/**
* \brief Queue request to enter deep sleep.
*
* \param timeout_ticks  Optional timer wakeup timeout in ticks.
* \param from_isr       pdTRUE when called from ISR context.
*
* \return pdTRUE on success, pdFALSE if s_sleep_in_progress is true.
*/
static BaseType_t pm_domain_mcu_suspend(uint32_t   timeout_ticks,
                                       BaseType_t from_isr)
{
    uint32_t timer_id = 0U;
    bool timer_started = false;
    int32_t post_rc;
    uint32_t wake_flags = 0U;
    if (s_sleep_in_progress) {
    LOG_WARNING(LOG_MOD_SYSTEM,
                "mcu_lp: sleep already in progress — dropping\n");
    return pdFALSE;
    }
    s_sleep_in_progress = true;

    /*SynaPRTO enter WFI */
    seclib_enter_wfi_sm();
    /* suspend drivers */
    pm_soc_drv_hook(pm_domain_domain_self(), updated_pstate);

    LOG_DEBUG(LOG_MOD_SYSTEM,
                "mcu_lp: entering deep sleep, timeout_ticks=%u\n",
                timeout_ticks);

    /* Arm AON GPIO wakeup pins just before entering deep sleep. */
    pm_wakeup_enable_aon_gpio_wakeup();

    if (timeout_ticks > 0U) {
        if (pm_domain_start_aon_timer(timeout_ticks, &timer_id) == TIMER_NO_ERROR) {
            timer_started = true;
        }
    }

    pm_domain_mcu_pll_force_set(MCU_PLL_OFF);
    int32_t rc = pm_domain_mcu_pre_dsleep(pm_domain_domain_self());
    if (rc != PM_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "mcu_lp: pre_dsleep checks failed (%d)\n", rc);
        if (timer_started) {
            pm_domain_stop_aon_timer(timer_id);
            timer_started = false;
        }
        s_sleep_in_progress = false;
        return pdFALSE;
    }

    HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS,
                        MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_REF_SEL, 0);
    HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS,
                        MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_BYP_MUX_SEL, 0);
    __DSB();
    __ISB();

    /* >>>>>>>>>> Cortex-M DEEP SLEEP <<<<<<<<<<<<<< */
    __asm volatile ("wfi");
    /* >>>>>>>>>> Cortex-M WOKE UP  <<<<<<<<<<<<<< */

    if (timeout_ticks > 0U && timer_started) {
        timer_stop(timer_id);
        timer_started = false;
    }
    /* AON GPIO wakeup pins function re-initialisation. */
    pm_wakeup_disable_aon_gpio_wakeup();

    HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS,
                        MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_REF_SEL, 1);
    HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS,
                        MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_BYP_MUX_SEL, 1);
    __DSB();
    __ISB();

    pm_domain_mcu_post_dsleep(pm_domain_domain_self());

    pm_domain_mcu_pll_force_set(MCU_PLL_HIGH);

    {
        uint32_t flags = read_rst_cause_flags(pm_domain_domain_self());
        if (s_wakeup_cb != NULL) {
            s_wakeup_cb(flags);
        }
    }

    s_sleep_in_progress = false;
    return pdTRUE;
}

/**
* \brief Acquire domain transition mutex.
*
* \return PM_STATUS_OK on success, PM_STATUS_ERROR on failure.
*/
static pm_status_t pm_domain_lock(void)
{
    if (s_pm_domain_mutex == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: mutex not initialized\n");
        return PM_STATUS_ERROR;
    }

    if (xSemaphoreTakeRecursive(s_pm_domain_mutex, portMAX_DELAY) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: failed to acquire mutex\n");
        return PM_STATUS_ERROR;
    }

    return PM_STATUS_OK;
}

/**
* \brief Release domain transition mutex.
*/
static void pm_domain_unlock(void)
{
    if (s_pm_domain_mutex != NULL) {
        (void)xSemaphoreGiveRecursive(s_pm_domain_mutex);
    }
}


/******************************************************************************
 * PUBLIC APIs
 ******************************************************************************/

pm_status_t pm_domain_enter(const char *name,
                            board_pm_state_t board,
                            asoc_domain_state_t domain,
                            int32_t mcu)
{
    pm_status_t rc;

    if (pm_domain_lock() != PM_STATUS_OK) {
        return PM_STATUS_ERROR;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "soc_pm: enter %s\n", (name != NULL) ? name : "UNKNOWN");
    LOG_DEBUG(LOG_MOD_SYSTEM, "domain: %d\n", (int)domain);
    LOG_DEBUG(LOG_MOD_SYSTEM, "board: %d\n", (int)board);
    LOG_DEBUG(LOG_MOD_SYSTEM, "mcu: %d\n", (int)mcu);

    if ((domain == DOMAIN_PM_ACTIVE) && (board == BOARD_PM_ACTIVE) && (mcu == (int32_t)MCU_PM_ACTIVE)) {
        pm_domain_unlock();
        return PM_STATUS_OK;
    }

    if (domain != DOMAIN_PM_ACTIVE) {
        if (pm_domain_asoc_enter(domain) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: Domain suspend (state=%d) failed\n",
                      (int)domain);
            rc = PM_STATUS_ERROR;
            goto out;
        }
    }

    if (board != BOARD_PM_ACTIVE) {
        if (pm_domain_board_enter(board) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: Board suspend (state=%d) failed\n",
                      (int)board);
            rc = PM_STATUS_ERROR;
            goto out;
        }
    }

    if (mcu != (int32_t)MCU_PM_ACTIVE) {
        if (pm_domain_mcu_enter((mcu_pm_state_t)mcu) != PM_STATUS_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: MCU enter (state=%d) failed\n", (int)mcu);
            rc = PM_STATUS_ERROR;
            goto out;
        }
    }

    rc = PM_STATUS_OK;

out:
    pm_domain_unlock();
    return rc;
}

pm_status_t pm_domain_exit(const char *name,
                           board_pm_state_t board,
                           asoc_domain_state_t domain)
{
    pm_status_t rc;

    if (pm_domain_lock() != PM_STATUS_OK) {
        return PM_STATUS_ERROR;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "soc_pm: resume from %s\n", (name != NULL) ? name : "UNKNOWN");

    if (board != BOARD_PM_ACTIVE) {
        if (pm_domain_board_exit(board) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: Board resume (from=%d) failed\n",
                      (int)board);
            rc = PM_STATUS_ERROR;
            goto out;
        }
    }

    if (domain != DOMAIN_PM_ACTIVE) {
        if (pm_domain_asoc_exit(domain) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: Domain resume (from=%d) failed\n",
                      (int)domain);
            rc = PM_STATUS_ERROR;
            goto out;
        }
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "soc_pm: resume complete\n");
    rc = PM_STATUS_OK;

out:
    pm_domain_unlock();
    return rc;
}

/**
* \brief Get MCU domain identifier used by PM logic.
*
* \return MCU domain identifier.
*/
int32_t pm_domain_domain_self(void)
{
    return mcu_domain_soc_domain_self();
}

/**
* \brief Get configured MCU deep-sleep mode.
*
* \return Configured sleep mode value.
*/
int32_t pm_domain_get_sleep_mode(void)
{
    return mcu_domain_deepsleep_mode;
}

/**
* \brief Register wakeup callback invoked after deep sleep exit.
*
* \param cb  Wakeup callback function, or NULL to clear.
*/
void pm_domain_register_wakeup_cb(mcu_domain_wakeup_cb_t cb)
{
    s_wakeup_cb = cb;
}

/**
* \brief GPIO wakeup callback used by ISR path.
*
* \param port  GPIO port.
* \param pin   GPIO pin.
* \param type  Platform wakeup source type.
*/
void pm_domain_gpio_wakeup_callback(uint32_t port, uint32_t pin,
                                  pm_wakeup_source_t type)
{
    pm_wakeup_event_e src;
    const uint32_t gpio_map_len =
        (uint32_t)(sizeof(pm_wakeup_gpio_map) / sizeof(pm_wakeup_gpio_map[0]));

    /* Record the source so the LP task can read it after WFI returns. */
    s_aon_gpio_wakeup_source = type;
    LOG_INFO(LOG_MOD_SYSTEM,
             "pm_domain_gpio_wakeup_callback: port=%u pin=%u type=%d\n",
             port, pin, (int)type);

    /* Look up the pm_wakeup_event_e that matches this port + pin. */
    for (src = (pm_wakeup_event_e)0U; (uint32_t)src < gpio_map_len; src++) {
        if ((uint32_t)pm_wakeup_gpio_map[src].port == port &&
            (uint32_t)pm_wakeup_gpio_map[src].pin  == pin) {
            /* Disarm this wakeup source from ISR context. */
            LOG_INFO(LOG_MOD_SYSTEM,
                     "pm_domain_gpio_wakeup_callback: mapped to src=%d\n",
                     (int)src);
            pm_domain_request_clear_wakeup_source(src, pdTRUE);
            return;
        }
    }

    LOG_WARNING(LOG_MOD_SYSTEM,
                "pm_domain_gpio_wakeup_callback: no pm_wakeup_event_e found "
                "for port=%u pin=%u\n",
                port, pin);
}

/**
* \brief Initialize PM runtime registry and domain transition settings.
*
* \param pd_id                      Power-domain ID.
* \param enable_dynamic_transition  Dynamic transition enable flag.
*/
void pm_domain_init(pd_instance_en pd_id, bool enable_dynamic_transition)
{
    if (s_pm_domain_mutex == NULL) {
        s_pm_domain_mutex = xSemaphoreCreateRecursiveMutex();
        if (s_pm_domain_mutex == NULL) {
            LOG_ERROR(LOG_MOD_SYSTEM, "soc_pm: failed to create domain mutex\n");
        }
    }

    pm_runtime_init(pd_id);
    clear_rst_cause_flags(pd_id);

    for(int32_t i = 0; i < DEV_PM_DOMAIN_COUNT; i++ ) {
        memset(&s_domain_registry[i], 0, sizeof(pm_domain_registry_t));
    }

    ppu_set_dynamic_transition(pd_id, enable_dynamic_transition);
}

/**
* \brief Configure the AON timer wakeup source.
*
* \param timeout_ticks  Timeout in slow-clock ticks.
*/
void pm_domain_config_aon_timer(uint32_t timeout_ticks)
{
    if(s_wakeup_table[PM_WAKEUP_SLOWCLK_TIMER].valid) {
        LOG_WARNING(LOG_MOD_SYSTEM, "pm_domain_config_aon_timer: %d\n", timeout_ticks);
        s_wakeup_table[PM_WAKEUP_SLOWCLK_TIMER].cfg.timeout_ticks = timeout_ticks;
    }
}

/**
* \brief Dump MCU-domain PM registry entries and domain state.
*/
void pm_domain_dump_mcu_status(void)
{
    pd_instance_en pd_id = pm_domain_domain_self();
    uint32_t count = pm_runtime_device_count(pd_id);

    pm_domain_power_state_t hw = {0};
    if (pm_domain_get_power_state(pd_id, &hw) == PM_OK) {
        LOG_INFO(LOG_MOD_SYSTEM, "mcu_lp domain: prev=%-8s curr=%s\n",
                 pm_hw_state_str(hw.prev), pm_hw_state_str(hw.curr));
    }

    if (count == 0U) {
        LOG_INFO(LOG_MOD_SYSTEM, "mcu_lp: no devices registered\n");
        return;
    }

    LOG_INFO(LOG_MOD_SYSTEM, " %-4s  %-31s  %-10s  %-5s\n",
             "Slot", "Module (id)", "State", "Busy");
    for (uint32_t i = 0U; i < count; i++) {
        pm_dev_entry_t *e = pm_runtime_device_entry(pd_id, i);
        if (e == NULL || e->ctx == NULL) {
            continue;
        }
        const char *st;
        switch (e->ctx->state) {
        case DEV_OFF:       st = "OFF";       break;
        case DEV_SUSPENDED: st = "SUSPENDED"; break;
        case DEV_IDLE:      st = "IDLE";      break;
        case DEV_ACTIVE:    st = "ACTIVE";    break;
        case DEV_OVERRUN:   st = "OVERRUN";   break;
        default:            st = "UNKNOWN";   break;
        }
        LOG_INFO(LOG_MOD_SYSTEM, " %-4u  %-31s  %-10s  %s\n",
                 (unsigned)i, e->name, st, e->ctx->busy ? "yes" : "no");
    }
}
