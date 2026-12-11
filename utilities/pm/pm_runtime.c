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
* \file    pm_runtime.c
*
* \brief   This file contains PM runtime registry API implementations.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "pm_runtime.h"
#include "pm_domain.h"
#include "logger.h"
#include "secure_definition.h"
#include <string.h>

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

/** \brief Runtime PM registry storage for each power domain instance. */
pm_runtime_registry_t s_runtime_registry[PD_INSTANCE_COUNT];

static bool s_initialized;

/** \brief Linker-section start symbol for device PM descriptors. */
extern device_pm_desc_t __device_pm_descs_start__;

/** \brief Linker-section end symbol for device PM descriptors. */
extern device_pm_desc_t __device_pm_descs_end__;

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/*******************************************************************************
 * Local helpers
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
static int32_t pm_runtime_find_by_id(const pm_runtime_registry_t *domain, pm_module_id_t id)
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
static int32_t pm_runtime_find_free(const pm_runtime_registry_t *domain)
{
    if (domain->count >= CONFIG_PM_MAX_DEVICES)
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
static int32_t pm_runtime_entry_suspend(pm_dev_entry_t *e)
{
    dev_pm_ctx_t *ctx = e->ctx;
    dev_pm_ops_t *ops = e->ops;
    bool is_aon = (ctx->power_domain == DEV_PM_DOMAIN_AON);

    if ((ops->is_busy != NULL) && ops->is_busy(ctx)) {
        LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: module '%s' busy - skipping suspend\n", e->name);
        return PM_ERR_BUSY;
    }
    if ((ctx->caps & CAP_CONTEXT_SAVE) && (ops->save_context != NULL)) {
        if (ops->save_context(ctx) != 0) {
            return PM_ERR_OP_FAILED;
        }
    }
    if (is_aon) {
        ctx->state = DEV_IDLE;
    } else {
        if (ops->suspend != NULL) {
            if (ops->suspend(ctx) != 0) {
                LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: suspend failed for '%s'\n", e->name);
                return PM_ERR_OP_FAILED;
            }
            ctx->state = DEV_SUSPENDED;
        }
    }
    return PM_OK;
}

/**
* \brief Resume one registry entry according to its PM callbacks and policy.
*
* \param e
* Registry entry to resume.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_runtime_entry_resume(pm_dev_entry_t *e)
{
    dev_pm_ctx_t *ctx = e->ctx;
    dev_pm_ops_t *ops = e->ops;
    bool is_aon = (ctx->power_domain == DEV_PM_DOMAIN_AON);

    if (is_aon && (ctx->state == DEV_ACTIVE))
        return PM_OK;

    if (ops->resume != NULL) {
        int32_t rc = ops->resume(ctx);
        if (rc != 0) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: resume failed for '%s' (rc=%d)\n", e->name, rc);
            return PM_ERR_OP_FAILED;
        }
    }
    if ((ctx->caps & CAP_CONTEXT_SAVE) && (ops->restore_context != NULL)) {
        if (ops->restore_context(ctx) != 0) {
            LOG_WARNING(LOG_MOD_SYSTEM, "mcu_lp: restore_context failed for '%s'\n", e->name);
            return PM_ERR_OP_FAILED;
        }
    }
    ctx->state = DEV_ACTIVE;
    return PM_OK;
}

/*******************************************************************************
 * Public APIs
 ******************************************************************************/

/**
* \brief Initialize one runtime PM registry instance.
*
* \param pd_id
* Power domain identifier.
*/
pm_status_t pm_runtime_init(pd_instance_en pd_id)
{
    memset(&s_runtime_registry[pd_id], 0, sizeof(pm_runtime_registry_t));
    s_initialized = true;

    return PM_STATUS_OK;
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
pm_status_t pm_runtime_dev_register(pm_module_id_t module_id,
                                    const char    *name,
                                    dev_pm_ctx_t  *dev_ctx,
                                    dev_pm_ops_t  *dev_ops)
{
    pd_instance_en pd_id = pm_domain_domain_self();

    if ((name == NULL) || (dev_ctx == NULL) || (dev_ops == NULL) ||
        (module_id == PM_MODULE_ID_INVALID)) {
        LOG_WARNING(LOG_MOD_SYSTEM, "pm_runtime_dev_register: invalid arguments\n");
        return PM_ERR_INVALID_ARGS;
    }

    if (!s_initialized) {
        return PM_STATUS_NOT_INITIALIZED;
    }

    pm_runtime_registry_t *domain = &s_runtime_registry[pd_id];

    if (pm_runtime_find_by_id(domain, module_id) >= 0) {
        LOG_INFO(LOG_MOD_SYSTEM, "pm_runtime_dev_register: id=%d already registered\n",
                    (int)module_id);
        return PM_OK;
    }

    int32_t slot = pm_runtime_find_free(domain);
    if (slot < 0) {
        LOG_WARNING(LOG_MOD_SYSTEM, "pm_runtime_dev_register: registry full (max=%u)\n",
                  (unsigned)CONFIG_PM_MAX_DEVICES);
        return PM_ERR_REGISTRY_FULL;
    }

    pm_dev_entry_t *entry = &domain->entries[slot];
    entry->module_id = module_id;
    entry->ctx       = dev_ctx;
    entry->ops       = dev_ops;
    (void)strncpy(entry->name, name, PM_RUNTIME_MODULE_NAME_MAX_LEN - 1U);
    entry->name[PM_RUNTIME_MODULE_NAME_MAX_LEN - 1U] = '\0';
    domain->count++;

    if (dev_ops->init != NULL) {
        int32_t rc = dev_ops->init(dev_ctx);
        if (rc != 0) {
            entry->module_id = PM_MODULE_ID_INVALID;
            entry->ctx = NULL;
            entry->ops = NULL;
            domain->count--;

            LOG_WARNING(LOG_MOD_SYSTEM,
                      "pm_runtime_dev_register: init() failed (rc=%d) for '%s'\n",
                      rc, name);
            return PM_ERR_OP_FAILED;
        }
    }

    dev_ctx->state = DEV_ACTIVE;
    LOG_DEBUG(LOG_MOD_SYSTEM, "pm_runtime_dev_register: [%u] registered '%s' (id=%d)\n",
              (unsigned)(domain->count - 1U), entry->name, (int)module_id);
    return PM_OK;
}

/**
* \brief Auto-register all devices declared in linker section \c device_pm.
*/
void pm_runtime_register_all_devices(void)
{
    static bool s_registered = false;

    if (s_registered)
        return;

    if (!s_initialized) {
        return;
    }

    s_registered = true;

    device_pm_desc_t *desc = &__device_pm_descs_start__;
    device_pm_desc_t *end  = &__device_pm_descs_end__;

    for (; desc < end; desc++) {
        int32_t rc = pm_runtime_dev_register(desc->module_id, desc->name,
                                         desc->ctx, desc->ops);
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
pm_status_t pm_runtime_suspend_devices(pd_instance_en pd_id)
{
    pm_status_t first_err = PM_OK;

    if (!s_initialized) {
        return PM_STATUS_NOT_INITIALIZED;
    }

    pm_runtime_registry_t *domain = &s_runtime_registry[pd_id];

    for (uint32_t i = 0U; i < domain->count; i++) {
        int32_t r = pm_runtime_entry_suspend(&domain->entries[i]);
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
pm_status_t pm_runtime_resume_devices(pd_instance_en pd_id)
{
    pm_status_t first_err = PM_OK;

    if (!s_initialized) {
        return PM_STATUS_NOT_INITIALIZED;
    }

    pm_runtime_registry_t *domain = &s_runtime_registry[pd_id];

    for (int32_t i = (int32_t)domain->count - 1; i >= 0; i--) {
        int32_t r = pm_runtime_entry_resume(&domain->entries[i]);
        if (r != PM_OK && first_err == PM_OK)
            first_err = r;
    }

    return first_err;
}

/**
* \brief Return number of registered devices in one power domain.
*
* \param pd_id
* Power domain identifier.
*
* \return Number of registered device entries.
*/
uint32_t pm_runtime_device_count(pd_instance_en pd_id)
{
    if (!s_initialized) {
        return 0U;
    }
    return s_runtime_registry[pd_id].count;
}

/**
* \brief Return registry entry by index for one power domain.
*
* \param pd_id
* Power domain identifier.
*
* \param index
* Entry index within the domain registry.
*
* \return Entry pointer on success, NULL if index is out of range.
*/
pm_dev_entry_t *pm_runtime_device_entry(pd_instance_en pd_id, uint32_t index)
{
    if (!s_initialized) {
        return 0U;
    }

    if (index >= s_runtime_registry[pd_id].count) {
        return NULL;
    }

    return &s_runtime_registry[pd_id].entries[index];
}
