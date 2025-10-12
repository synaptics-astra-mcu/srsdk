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
 * @file	default_event_loop.c
 *
 * @brief	This file contains implementation default event loop of SysEvent
 *
 * @details
 *
 * Based on ESP_EVENT by:
 * Changed name
 * 2018-2021 Espressif Systems (Shanghai) CO LTD
 *
 * License-Identifier: Apache-2.0
 */

#include "sys_event.h"
#include "sys_event_internal.h"
#include "fw_error.h"

/* ------------------------- Static Variables ------------------------------- */

static sys_event_loop_handle_t s_default_loop = NULL;

/* ---------------------------- Public API ---------------------------------- */

fw_err_t sys_event_handler_register(sys_event_base_t event_base, int32_t event_id,
        sys_event_handler_t event_handler, void* event_handler_arg)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_handler_register_with(s_default_loop, event_base, event_id,
            event_handler, event_handler_arg);
}

fw_err_t sys_event_handler_instance_register(sys_event_base_t event_base,
                                              int32_t event_id,
                                              sys_event_handler_t event_handler,
                                              void *event_handler_arg,
                                              sys_event_handler_instance_t *context)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_handler_instance_register_with(s_default_loop,
                                                    event_base,
                                                    event_id,
                                                    event_handler,
                                                    event_handler_arg,
                                                    context);
}

fw_err_t sys_event_handler_unregister(sys_event_base_t event_base, int32_t event_id,
        sys_event_handler_t event_handler)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_handler_unregister_with(s_default_loop, event_base, event_id,
            event_handler);
}

fw_err_t sys_event_handler_instance_unregister(sys_event_base_t event_base,
                                                int32_t event_id,
                                                sys_event_handler_instance_t context)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_handler_instance_unregister_with(s_default_loop, event_base, event_id, context);
}

fw_err_t sys_event_post(sys_event_base_t event_base, int32_t event_id,
        const void* event_data, size_t event_data_size, TickType_t ticks_to_wait)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_post_to(s_default_loop, event_base, event_id,
            event_data, event_data_size, ticks_to_wait);
}


#if CONFIG_ESP_EVENT_POST_FROM_ISR
fw_err_t sys_event_isr_post(sys_event_base_t event_base, int32_t event_id,
        const void* event_data, size_t event_data_size, BaseType_t* task_unblocked)
{
    if (s_default_loop == NULL) {
        return FW_ERR_INVALID_STATE;
    }

    return sys_event_isr_post_to(s_default_loop, event_base, event_id,
            event_data, event_data_size, task_unblocked);
}
#endif

#ifdef SYS_EVENT_LOOP_TASK_STATIC
StackType_t  xStackDefaultEventLoop[SYS_TASKD_EVENT_STACK_SIZE];
StaticTask_t xTaskDefaultEventLoop;
#endif

fw_err_t sys_event_loop_create_default(void)
{
    if (s_default_loop) {
    	sys_event_loop_delete_default();
    }

    if (s_default_loop) {
    	return FW_ERR_INVALID_STATE;
    }

    sys_event_loop_args_t loop_args = {
        .queue_size = CONFIG_SYS_SYSTEM_EVENT_QUEUE_SIZE,
        .task_name = "sys_evt",
        .task_stack_size = SYS_TASKD_EVENT_STACK_SIZE,
        .task_priority = SYS_TASKD_EVENT_PRIO,
        .task_core_id = 0,
#ifdef SYS_EVENT_LOOP_TASK_STATIC
        .task_stack_buffer = xStackDefaultEventLoop,
        .task_buffer = &xTaskDefaultEventLoop,
#endif

    };

    fw_err_t err;

    err = sys_event_loop_create(&loop_args, &s_default_loop);
    if (err != FW_OK) {
        return err;
    }

    return FW_OK;
}

fw_err_t sys_event_loop_delete_default(void)
{
    if (!s_default_loop) {
        return FW_ERR_INVALID_STATE;
    }

    fw_err_t err;

    err = sys_event_loop_delete(s_default_loop);

    if (err != FW_OK) {
        return err;
    }

    s_default_loop = NULL;

    return FW_OK;
}
