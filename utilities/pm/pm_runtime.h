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
* \file    pm_runtime.h
*
* \brief   This file contains PM runtime registry public declarations.
*
*/

#ifndef PM_RUNTIME_H
#define PM_RUNTIME_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include "syna_device.h"
#include "pm_core.h"

/** \brief Local module-name storage size used by PM runtime registry entries. */
#define PM_RUNTIME_MODULE_NAME_MAX_LEN  32U

#ifndef CONFIG_PM_MAX_DEVICES
/** \brief Maximum number of PM-managed devices that can be registered per domain. */
#define CONFIG_PM_MAX_DEVICES   8U
#endif

/** \brief Opaque PM module identifier type. */
typedef int32_t pm_module_id_t;

/** @brief PM DEV Register API return: success. */
#define PM_OK                   ( 0)
/** @brief PM API return: invalid argument. */
#define PM_ERR_INVALID_ARGS     (-1)
/** @brief PM API return: registry is full. */
#define PM_ERR_REGISTRY_FULL    (-2)
/** @brief PM API return: item not found. */
#define PM_ERR_NOT_FOUND        (-3)
/** @brief PM API return: operation callback failed. */
#define PM_ERR_OP_FAILED        (-4)
/** @brief PM API return: resource/device busy. */
#define PM_ERR_BUSY             (-5)

/*******************************************************************************
*                              Enumerations
*******************************************************************************/
/**
* \brief Well-known PM module identifiers for built-in drivers.
*/
typedef enum {
    PM_MODULE_I2C0  = 0,
    PM_MODULE_I2C1,
    PM_MODULE_UART0,
    PM_MODULE_UART1,
    PM_MODULE_UART2,
    PM_MODULE_UART3,
    PM_MODULE_ID_LP_DISP,
    PM_MODULE_ID_MAX
} pm_module_id_en;

/** \brief Sentinel module ID value for an invalid/unregistered registry entry. */
#define PM_MODULE_ID_INVALID    (-1)

/**
* \brief Runtime PM state for one managed device/module.
*/
typedef enum {
    DEV_OFF,
    DEV_SUSPENDED,
    DEV_IDLE,
    DEV_ACTIVE,
    DEV_OVERRUN,
} dev_pm_state_t;

/**
* \brief PM capability flags for one device.
*/
typedef enum {
    CAP_CLK_GATING   = (1 << 0),
    CAP_CONTEXT_SAVE = (1 << 1),
} dev_pm_caps_t;

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
* \brief Per-device PM context owned by PM-enabled drivers.
*/
typedef struct {
    dev_pm_state_t  state;
    dev_pm_caps_t   caps;
    dev_pm_domain_t power_domain;
    uint8_t         clk_id;
    void           *saved_ctx;
    bool            busy;
} dev_pm_ctx_t;

/**
* \brief Driver-provided PM callbacks used by runtime registry.
*/
typedef struct {
    int  (*init)(dev_pm_ctx_t *ctx);
    int  (*suspend)(dev_pm_ctx_t *ctx);
    int  (*resume)(dev_pm_ctx_t *ctx);
    int  (*save_context)(dev_pm_ctx_t *ctx);
    int  (*restore_context)(dev_pm_ctx_t *ctx);
    bool (*is_busy)(dev_pm_ctx_t *ctx);
} dev_pm_ops_t;

/**
* \brief One slot in the per-domain device registry
*/
typedef struct {
    pm_module_id_t  module_id;                      /**< PM_MODULE_ID_INVALID == free */
    char            name[PM_RUNTIME_MODULE_NAME_MAX_LEN];
    dev_pm_ctx_t   *ctx;
    dev_pm_ops_t   *ops;
} pm_dev_entry_t;

/**
* \brief Runtime PM registry for one MCU power domain.
*/
typedef struct {
    pm_dev_entry_t  entries[CONFIG_PM_MAX_DEVICES];
    uint32_t        count;
} pm_runtime_registry_t;

/**
* \brief Linker-discoverable descriptor for one PM-managed device.
*/
typedef struct {
    pm_module_id_t   module_id;
    const char      *name;
    dev_pm_ctx_t    *ctx;
    dev_pm_ops_t    *ops;
} device_pm_desc_t;

/**
* \brief Declare a static PM descriptor in linker section \c device_pm.
*
* All descriptors declared with this macro are auto-discovered by
* pm_runtime_register_all_devices() during startup.
*/
#define DECLARE_DEVICE_PM(_sym, _mod_id, _name, _ctx_ptr, _ops_ptr)         \
    static const device_pm_desc_t __device_pm_desc_##_sym                   \
        __attribute__((__section__("device_pm")))                           \
        __attribute__((__used__)) = {                                        \
            .module_id = (pm_module_id_t)(_mod_id),                         \
            .name      = (_name),                                            \
            .ctx       = (_ctx_ptr),                                         \
            .ops       = (_ops_ptr),                                         \
        }

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/

/**
* \brief Register all PM devices declared via DECLARE_DEVICE_PM.
*/
void pm_runtime_register_all_devices(void);

/**
* \brief Clear one domain registry and reset runtime count.
*
* \param pd_id
* Power-domain instance identifier.
*/
pm_status_t pm_runtime_init(pd_instance_en pd_id);

/**
* \brief Suspend all registered devices for one domain.
*
* \param pd_id
* Power-domain instance identifier.
*
* \return PM_OK on success, first PM_ERR_* encountered otherwise.
*/
pm_status_t pm_runtime_suspend_devices(pd_instance_en pd_id);

/**
* \brief Resume all registered devices for one domain in reverse order.
*
* \param pd_id
* Power-domain instance identifier.
*
* \return PM_OK on success, first PM_ERR_* encountered otherwise.
*/
pm_status_t pm_runtime_resume_devices(pd_instance_en pd_id);

/**
* \brief Read number of registered PM devices for one domain.
*
* \param pd_id
* Power-domain instance identifier.
*
* \return Number of registered devices.
*/
uint32_t pm_runtime_device_count(pd_instance_en pd_id);

/**
* \brief Get one registry entry by index for a domain.
*
* \param pd_id
* Power-domain instance identifier.
*
* \param index
* Registry slot index.
*
* \return Entry pointer when valid, NULL otherwise.
*/
pm_dev_entry_t *pm_runtime_device_entry(pd_instance_en pd_id, uint32_t index);

/**
* \brief Runtime PM registry storage for all MCU power domains.
*/
extern pm_runtime_registry_t s_runtime_registry[PD_INSTANCE_COUNT];

#ifdef __cplusplus
}
#endif

#endif /* PM_RUNTIME_H */
