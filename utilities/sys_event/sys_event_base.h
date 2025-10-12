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
 * @file	sys_event_base.h
 *
 * @brief	This file contains System Event Base exported definitions, variable and function declarations
 *
 * @details
 *
 * Based on ESP_EVENT by:
 * Changed name
 * 2018-2021 Espressif Systems (Shanghai) CO LTD
 *
 * License-Identifier: Apache-2.0
 */

#ifndef SYS_EVENT_BASE_H_
#define SYS_EVENT_BASE_H_

#ifdef __cplusplus
extern "C" {
#endif

// Defines for declaring and defining event base
#define SYS_EVENT_DECLARE_BASE(id) extern sys_event_base_t const id
#define SYS_EVENT_DEFINE_BASE(id) sys_event_base_t const id = #id

// Event loop library types
typedef const char*  sys_event_base_t; /**< unique pointer to a subsystem that exposes events */
typedef void*        sys_event_loop_handle_t; /**< a number that identifies an event with respect to a base */
typedef void         (*sys_event_handler_t)(void* event_handler_arg,
                                        sys_event_base_t event_base,
                                        int32_t event_id,
                                        void* event_data); /**< function called when an event is posted to the queue */
typedef void*        sys_event_handler_instance_t; /**< context identifying an instance of a registered event handler */

// Defines for registering/unregistering event handlers
#define SYS_EVENT_ANY_BASE     NULL             /**< register handler for any event base */
#define SYS_EVENT_ANY_ID       -1               /**< register handler for any event id */

#ifdef __cplusplus
}
#endif

#endif // #ifndef SYS_EVENT_BASE_H_
