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

#ifndef SERVICE_UC_MANAGER_INTERFACE_H
#define SERVICE_UC_MANAGER_INTERFACE_H

#include <stdint.h>

/* Use case operation function pointer types */
typedef int32_t (*uc_create_fn)(void);
typedef int32_t (*uc_start_fn)(void);
typedef int32_t (*uc_stop_fn)(void);
typedef int32_t (*uc_resume_fn)(void);
typedef int32_t (*uc_kill_fn)(void);
typedef int32_t (*uc_config_fn)(uc_message_t message);
typedef int32_t (*uc_switch_gear_fn)(void);
typedef int32_t (*uc_send_jpeg_fn)(void);
typedef uint32_t (*uc_config_programmer_fn)(void);
typedef void (*uc_get_loaded_application_fn)(void);

/* Use case operations structure */
typedef struct {
    uc_create_fn create;
    uc_start_fn start;
    uc_stop_fn stop;
    uc_resume_fn resume;
    uc_kill_fn kill;
    uc_config_fn config;
    uc_switch_gear_fn switch_gear;
    uc_send_jpeg_fn send_jpeg;
    uc_config_programmer_fn config_programmer;
    uc_get_loaded_application_fn get_loaded_application;
} uc_operations_t;

/* Registration API - called by applications */
int uc_manager_register_usecase(uint8_t usecase_id, const uc_operations_t *ops);
int uc_manager_unregister_usecase(uint8_t usecase_id);

#endif /* SERVICE_UC_MANAGER_INTERFACE_H */

