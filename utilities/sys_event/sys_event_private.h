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
 * @file	sys_event_private.h
 *
 * @brief	This file contains System Event Private exported definitions, variable and function declarations
 *
 * @details
 *
 * Based on ESP_EVENT by:
 * Changed name
 * 2018-2021 Espressif Systems (Shanghai) CO LTD
 *
 * License-Identifier: Apache-2.0
 */


#ifndef SYS_EVENT_PRIVATE_H_
#define SYS_EVENT_PRIVATE_H_

#include <stdbool.h>
#include "sys_event.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Searches handlers registered with an event loop to see if it has been registered.
 *
 * @param[in] event_loop the loop to search
 * @param[in] event_base the event base to search
 * @param[in] event_id the event id to search
 * @param[in] event_handler the event handler to look for
 *
 * @return true handler registered
 * @return false handler not registered
 *
 * @return
 *  - true: Handler registered
 *  - false:  Handler not registered
 */
bool sys_event_is_handler_registered(sys_event_loop_handle_t event_loop, sys_event_base_t event_base, int32_t event_id, sys_event_handler_t event_handler);

/**
 * @brief Deinitializes the event loop library
 *
 * @return
 *  - SYS_OK: Success
 *  - Others: Fail
 */
fw_err_t sys_event_loop_deinit(void);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* SYS_EVENT_PRIVATE_H_ */
