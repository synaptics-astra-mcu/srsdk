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
* \file    pm_domain.h
*
* \brief   ASOC (CA55) and MCU-domain power management API declarations.
*
*/

#ifndef __DOMAIN_PM_H__
#define __DOMAIN_PM_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include <FreeRTOS.h>
#include "syna_device.h"
#include "pm_runtime.h"
#include "pm_wakeup.h"
#include "pm_core.h"

#define PM_DOMAIN_MODULE_NAME_MAX_LEN  32U

#ifndef CONFIG_PM_MAX_DOMAIN_DEVICES
/** \brief Maximum number of PM-managed devices that can be registered per domain. */
#define CONFIG_PM_MAX_DOMAIN_DEVICES   8U
#endif

/**
 * @brief ASOC (CA55) power states.
 *
 * Used as the @p target / @p from argument for the unified
 * pm_domain_asoc_enter() / pm_domain_asoc_exit() interface.
 */
typedef enum {
    DOMAIN_PM_ACTIVE   = 0, /**< CA55 running, DDR active                           */
    DOMAIN_PM_SUSPEND,      /**< CA55 held in reset, DDR controller in self-refresh  */
    DOMAIN_PM_POWEROFF,     /**< CA55 isolated, DDR fully powered down               */
} asoc_domain_state_t;

/**
 * @brief Board power states.
 *
 * Used as the @p target / @p from argument for the unified
 * pm_domain_board_enter() / pm_domain_board_exit() interface.
 */
typedef enum {
    BOARD_PM_ACTIVE     = 0, /**< All rails on, full power                          */
    BOARD_PM_DDR_RETAIN,     /**< VCORE on, DDR VDDM/VTT on, GPIO wakeup armed      */
    BOARD_PM_SUSPEND,        /**< VCORE off, DDR rails off (DDR in self-refresh)     */
    BOARD_PM_POWEROFF,       /**< VCORE off, DDR rails off (DDR fully removed)       */
} board_pm_state_t;

/**
* \brief Linker-discoverable descriptor for one PM-managed device.
*/
typedef struct {
    pm_module_id_t   module_id;
    char      name[PM_DOMAIN_MODULE_NAME_MAX_LEN];
    dev_pm_domain_t  domain;
    int  (*suspend)(asoc_domain_state_t state);
    int  (*resume)(asoc_domain_state_t state);
} pm_domain_entry_t;

/**
* \brief Linker-discoverable descriptor for one PM-managed device.
*/
typedef struct {
    pm_module_id_t   module_id;
    const char      *name;
    dev_pm_domain_t  domain;
    int  (*suspend)(asoc_domain_state_t state);
    int  (*resume)(asoc_domain_state_t state);
} domain_pm_desc_t;

/**
* \brief Runtime PM registry for one MCU power domain.
*/
typedef struct {
    domain_pm_desc_t  entries[CONFIG_PM_MAX_DOMAIN_DEVICES];
    uint32_t        count;
} pm_domain_registry_t;

#define DECLARE_DOMAIN_PM(_sym, _mod_id, _name, _domain, _suspend_ptr, _resume_ptr) \
    static const domain_pm_desc_t __domain_pm_desc_##_sym                   \
        __attribute__((__section__("domain_pm")))                           \
        __attribute__((__used__)) = {                                        \
            .module_id = (pm_module_id_t)(_mod_id),                         \
            .name      = (_name),                                            \
            .domain    = (_domain),                                          \
            .suspend   = (_suspend_ptr),                                     \
            .resume    = (_resume_ptr),                                      \
        }

/*******************************************************************************
*                               API Groups
*******************************************************************************/

/**
 * @defgroup DOMAIN_PM ASOC Power Management
 * @brief Power management for the CA55 application processor complex and DDR.
 * @{
 */

/**
* \brief Suspend all registered domain modules.
*
* \param pd_id
* Power-domain instance identifier.
*
* \return PM_OK on success, first PM_ERR_* encountered otherwise.
*/
pm_status_t pm_domain_suspend_devices(dev_pm_domain_t domain_id, asoc_domain_state_t state);

/**
* \brief Resume all registered modules in reverse order.
*
* \param pd_id
* Power-domain instance identifier.
*
* \return PM_OK on success, first PM_ERR_* encountered otherwise.
*/
pm_status_t pm_domain_resume_devices(dev_pm_domain_t domain_id, asoc_domain_state_t state);


/**
 * @defgroup MCU_DOMAIN MCU Domain Low-Power Sequencer
 * @brief FreeRTOS-based deep-sleep sequencer and peripheral PM registry
 *        for the CM52 MCU domain.
 * @{
 */

/**
* \brief Return the MCU domain identifier used by low-power services.
*
* \return Domain identifier.
*/
int32_t pm_domain_domain_self(void);

/**
* \brief Return the configured MCU sleep mode.
*
* \return One of the MCU sleep mode values configured at build/runtime.
*/
int32_t pm_domain_get_sleep_mode(void);

/**
* \brief Enter PM domain sequencing for ASOC+board.
*
* \param name    Human-readable PM state name for logging.
* \param board   Board PM target state.
* \param domain  ASOC domain PM target state.
* \param mcu     MCU PM target state value.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_domain_enter(const char *name,
                            board_pm_state_t board,
                            asoc_domain_state_t domain,
                            int32_t mcu);

/**
* \brief Exit PM domain sequencing for board+ASOC.
*
* \param name    Human-readable PM state name for logging.
* \param board   Board PM source state.
* \param domain  ASOC domain PM source state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_domain_exit(const char *name,
                           board_pm_state_t board,
                           asoc_domain_state_t domain);

/**
* \brief Re-initialize board buses after MCU wakeup (for example IO-expander I2C).
*/
void board_pm_post_wakeup(void);

/**
* \brief Dump PM registry and domain state information.
*/
void pm_domain_dump_mcu_status(void);

typedef void (*mcu_domain_wakeup_cb_t)(uint32_t wakeup_flags);

/**
* \brief Register callback invoked after wake from deep sleep.
*
* \param cb  Callback function, NULL to clear.
*/
void pm_domain_register_wakeup_cb(mcu_domain_wakeup_cb_t cb);

typedef int32_t (*mcu_domain_aon_gpio_fn_t)(void);

/**
* \brief Register board-specific AON GPIO wakeup arm/disarm callbacks.
*
* \param enable_fn   Callback used to arm AON GPIO wakeups.
* \param disable_fn  Callback used to disarm AON GPIO wakeups.
*/
void pm_domain_register_aon_gpio_wakeup_fns(mcu_domain_aon_gpio_fn_t enable_fn,
                                              mcu_domain_aon_gpio_fn_t disable_fn);

/**
* \brief GPIO ISR callback used to process MCU-domain wakeup pins.
*
* \param port  GPIO port.
* \param pin   GPIO pin.
* \param type  Wakeup source type.
*/
void pm_domain_gpio_wakeup_callback(uint32_t port, uint32_t pin,
                                     pm_wakeup_source_t type);

/**
* \brief Initialize PM runtime registry and domain transition settings.
*
* \param pd_id  Power-domain identifier.
* \param enable_dynamic_transition  Dynamic transition enable flag.
*/
void pm_domain_init(pd_instance_en pd_id, bool enable_dynamic_transition);;

/** @} */ /* end of MCU_DOMAIN group */

/** @} */ /* end of DOMAIN_PM group */

#ifdef __cplusplus
}
#endif

#endif /* __DOMAIN_PM_H__ */
