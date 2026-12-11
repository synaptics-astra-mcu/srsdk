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

#ifndef __FWTASKS_H__
#define __FWTASKS_H__

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

/// Used to define all tasks stack depth
#define DEFAULT_TASK_STACK_DEPTH				300
#define SAMPLE_APP_STACK_DEPTH					(DEFAULT_TASK_STACK_DEPTH * 4)
#define DFM_RECORDER_STACK_DEPTH				(DEFAULT_TASK_STACK_DEPTH * 4)
#define ASRP_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH * 4)
#define UC_MANAGER_STACK_DEPTH					(DEFAULT_TASK_STACK_DEPTH * 4)
#define VR_STACK_DEPTH							(DEFAULT_TASK_STACK_DEPTH * 2)
#define HOST_API_STACK_DEPTH					(DEFAULT_TASK_STACK_DEPTH * 2)
#define IPC_TASK_STACK_DEPTH 					(DEFAULT_TASK_STACK_DEPTH)
#define LOGGER_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH)
#define DECINT_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH)
#if defined(__ARMCC_VERSION)
#define IDLE_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH)
#else
#define IDLE_STACK_DEPTH						(DEFAULT_TASK_STACK_DEPTH *4)
#endif

/// timeout for logger UART blocking send
#define  LOGGER_TIMEOUT_MS						10

#define IDLE_TASK_DEMO1_DELAY_MS             	500		// Delay in milliseconds (default: 500 ms)
#define IDLE_TASK_DEMO2_DELAY_MS             	1000	// Delay in milliseconds (default: 1000 ms)

/// Idle Task Delay for watchdog refresh
#define IDLE_TASK_WATCHDOG_DELAY_MS             500		// Delay in milliseconds (default: 500 ms)

/// FW tasks priorities in descending order
#define HOST_API_TASK_PRIORITY					(tskIDLE_PRIORITY + 6)
#define FW_UPDATE_TASK_PRIORITY					(tskIDLE_PRIORITY + 5)
#define IPC_URGENT_TASK_PRIORITY				(tskIDLE_PRIORITY + 5)
#define DECINT_TASK_PRIORITY					(tskIDLE_PRIORITY + 5)
#define ASRP_TASK_PRIORITY						(tskIDLE_PRIORITY + 4)
#define VR_TASK_PRIORITY                        (tskIDLE_PRIORITY + 3)
#define WATCHDOG_REFRESH_TASK_PRIORITY			(tskIDLE_PRIORITY + 2)
#define DFM_RECORDER_TASK_PRIORITY				(tskIDLE_PRIORITY + 2)
#define INFER_TASK_PRIORITY						(tskIDLE_PRIORITY + 2)
#define LOGGER_TASK_PRIORITY					(tskIDLE_PRIORITY + 1)
#define SAMPLE_APP_TASK_PRIORITY				(tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY				(tskIDLE_PRIORITY + 1)
#define IPC_REGULAR_TASK_PRIORITY				(tskIDLE_PRIORITY + 1)
#define FW_IDLE_TASK_PRIORITY					(tskIDLE_PRIORITY)

#define QUEUE_NOTIFICATION							(0x100)						// FW notify 0x100 when there's a new item on the queue
#define QUEUE_HAS_ONE_WORD_CMD						(0x100)
#define QUEUE_HAS_REGISTER_READ_REQ					(0x200)

#define TASK_CONFIG_CREATE_CMD_AND_DATA(cmd, data)	( ((cmd & 0xFF)<<24) | (data & 0x00FFFFFF) )

typedef union
{
	unsigned int val;
	struct
	{
		unsigned data : 24;
		unsigned cmd : 8;
	} part;
 } queue_cmd_and_data_t;


void fw_idle_task_create(void);

void syna_logger_init(void);

void syna_service_init(void);

#ifdef __cplusplus
}
#endif
#endif /* __FWTASKS_H__ */
