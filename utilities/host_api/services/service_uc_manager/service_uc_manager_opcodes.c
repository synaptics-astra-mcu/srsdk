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
 * @file service_uc_manager_opcodes.c
 *
 * @brief This file contains all supported opcodes of use-case manager service
 */

//****************************** Include files *********************************

#include "service_uc_manager.h"
#include "service_uc_manager_interface.h"
#include "host_api_utils.h"

//***************************** Macro definitions *******************************

/* Maximum number of use cases that can be registered */
#define MAX_REGISTERED_USECASES 10

//***************************** Type definitions *******************************

/* Registry entry */
typedef struct {
    uint8_t usecase_id;
    uc_operations_t ops;
    bool is_registered;
} uc_registry_entry_t;

/* Use case registry */
static uc_registry_entry_t g_uc_registry[MAX_REGISTERED_USECASES];

/* Input structure remains the same */
#pragma pack(push, 1)
typedef struct input {
    h_api_header_t header;
    uint8_t usecase_id;
    uc_message_t message;
} input_t;
#pragma pack(pop)

//**************************** Function definitions ****************************

/**
 * @brief Register a use case with the manager
 */
int uc_manager_register_usecase(uint8_t usecase_id, const uc_operations_t *ops)
{
    if (!ops) {
        LOG_ERROR(LOG_MOD_GENERIC, "NULL operations provided for usecase %d\n", usecase_id);
        return UC_MANAGER_RC_ERROR;
    }

    /* Find free slot or existing registration */
    for (int i = 0; i < MAX_REGISTERED_USECASES; i++) {
        if (!g_uc_registry[i].is_registered) {
            g_uc_registry[i].usecase_id = usecase_id;
            g_uc_registry[i].ops = *ops;
            g_uc_registry[i].is_registered = true;
            LOG_INFO(LOG_MOD_GENERIC, "Registered usecase ID %d\n", usecase_id);
            return UC_MANAGER_RC_OK;
        }
        
        /* Update if already registered */
        if (g_uc_registry[i].usecase_id == usecase_id) {
            g_uc_registry[i].ops = *ops;
            LOG_INFO(LOG_MOD_GENERIC, "Updated usecase ID %d\n", usecase_id);
            return UC_MANAGER_RC_OK;
        }
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Registry full, cannot register usecase %d\n", usecase_id);
    return UC_MANAGER_RC_ERROR;
}

/**
 * @brief Unregister a use case
 */
int uc_manager_unregister_usecase(uint8_t usecase_id)
{
    for (int i = 0; i < MAX_REGISTERED_USECASES; i++) {
        if (g_uc_registry[i].is_registered && 
            g_uc_registry[i].usecase_id == usecase_id) {
            g_uc_registry[i].is_registered = false;
            LOG_INFO(LOG_MOD_GENERIC, "Unregistered usecase ID %d\n", usecase_id);
            return UC_MANAGER_RC_OK;
        }
    }
    
    LOG_WARNING(LOG_MOD_GENERIC, "Usecase ID %d not found\n", usecase_id);
    return UC_MANAGER_RC_ERROR;
}

/**
 * @brief Find registered use case operations
 */
static const uc_operations_t* find_usecase_ops(uint8_t usecase_id)
{
    for (int i = 0; i < MAX_REGISTERED_USECASES; i++) {
        if (g_uc_registry[i].is_registered && 
            g_uc_registry[i].usecase_id == usecase_id) {
            return &g_uc_registry[i].ops;
        }
    }
    return NULL;
}

/**
 * @brief  Create a use case data flow by configuring the required hardware
 * 		   and connecting tasks via queues (FE --> NN --> PP)
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_create_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->create) {
        return ops->create();
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no create function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Start running a use case
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_start_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->start) {
        return ops->start();
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no start function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Stop running a use case (it could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_stop_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->stop) {
        ops->stop();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no stop function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_OK; /* Return OK to match original behavior */
}



/**
 * @brief  Resume a suspended use case
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_resume_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->resume) {
        ops->resume();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no resume function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Kill use case and free memory
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_kill_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->kill) {
        ops->kill();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no kill function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Configure use case supported parameters
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_config_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->config) {
        ops->config(p_input.message);
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no config function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}

int uc_manager_gearswitch_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->switch_gear) {
        ops->switch_gear();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no gear switch function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}

int uc_manager_sendjpeg_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->send_jpeg) {
        ops->send_jpeg();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no send jpeg function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}

int uc_manager_configprogrammer_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
    input_t p_input;
    memcpy(&p_input, input_data, sizeof(input_t));

    const uc_operations_t *ops = find_usecase_ops(p_input.usecase_id);
    if (ops && ops->config_programmer) {
        ops->config_programmer();
        return UC_MANAGER_RC_OK;
    }

    LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d not registered or no config programmer function\n", 
              p_input.usecase_id);
    return UC_MANAGER_RC_ERROR;
}

#if CONFIG_UC_AUTO_RUN
/**
 * @brief  Stop use case in auto run (it could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_auto_stop_usecase(void)
{
    for (int i = 0; i < MAX_REGISTERED_USECASES; i++) {
        if (g_uc_registry[i].is_registered) {
            const uc_operations_t *ops = &g_uc_registry[i].ops;
            if (ops->stop) {
                return ops->stop();
            }
        }
    }
    return UC_MANAGER_RC_ERROR;
}
#endif /* CONFIG_UC_AUTO_RUN */

void uc_get_loaded_application(void)
{
    for (int i = 0; i < MAX_REGISTERED_USECASES; i++) {
        if (g_uc_registry[i].is_registered) {
            const uc_operations_t *ops = &g_uc_registry[i].ops;
            if (ops->get_loaded_application) {
                ops->get_loaded_application();
            }
        }
    }
}
