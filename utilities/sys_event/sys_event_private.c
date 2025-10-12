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
 * @file	sys_event_private.c
 *
 * @brief	This file contains System Event Private API implementation
 *
 * @details
 *
 * Based on ESP_EVENT by:
 * Changed name
 * 2018-2021 Espressif Systems (Shanghai) CO LTD
 *
 * License-Identifier: Apache-2.0
 */

#include "sys_event_private.h"
#include "sys_event_internal.h"

#include "logger.h"

bool sys_event_is_handler_registered(sys_event_loop_handle_t event_loop, sys_event_base_t event_base, int32_t event_id, sys_event_handler_t event_handler)
{
    sys_event_loop_instance_t* loop = (sys_event_loop_instance_t*) event_loop;

    bool result = false;

    sys_event_loop_node_t* loop_node;
    sys_event_base_node_t* base_node;
    sys_event_id_node_t* id_node;
    sys_event_handler_node_t* handler;

    SLIST_FOREACH(loop_node, &(loop->loop_nodes), next) {
        SLIST_FOREACH(handler, &(loop_node->handlers), next) {
            if(event_base == SYS_EVENT_ANY_BASE && event_id == SYS_EVENT_ANY_ID && handler->handler_ctx->handler == event_handler)
            {
                result = true;
                goto out;
            }
        }

        SLIST_FOREACH(base_node, &(loop_node->base_nodes), next) {
            if (base_node->base == event_base) {
                SLIST_FOREACH(handler, &(base_node->handlers), next) {
                    if(event_id == SYS_EVENT_ANY_ID && handler->handler_ctx->handler == event_handler)
                    {
                        result = true;
                        goto out;
                    }
                }

                SLIST_FOREACH(id_node, &(base_node->id_nodes), next) {
                    if(id_node->id == event_id) {
                        SLIST_FOREACH(handler, &(id_node->handlers), next) {
                            if(handler->handler_ctx->handler == event_handler)
                            {
                                result = true;
                                goto out;
                            }
                        }
                    }
                }
            }
        }
    }

out:
    xSemaphoreGive(loop->mutex);
    return result;
}
