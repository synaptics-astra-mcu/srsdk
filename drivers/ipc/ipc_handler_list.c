/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2023 Synaptics Incorporated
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
* @file ipc_handler_list.c
*
* @brief 	Each IPC client that wants to receive incoming messages
* 			should register its handler here , compilation time
* 			Separate section for M4 / M55
*
*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "ipc.h"


/**
 *  Empty implementation for handling in M4 incoming
 *  IPC messages for power management
 */
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
__attribute__( ( weak ) ) void ipc_handler(st_ipc_msg *msg)
{

}
#endif
void ipc_management_handler(st_ipc_msg *msg);

/**
 * @brief	Called from ipc driver on initialization
 * 			before MB is ready
 */
void ipc_configure_handlers(st_ipc_module *ipc_module_list)
{
	uint8_t inx = 0;

	// Initialize IPC Table with management as first one -- common
	ipc_module_list[inx].handler = ipc_management_handler;
	ipc_module_list[inx].module_id = IPC_MOD_ID_IPC;
	inx++;

	#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	ipc_module_list[inx].handler = ipc_handler;
	ipc_module_list[inx].module_id = IPC_MOD_ID_POWER_MNGMENT;
	inx++;
	#else

	#endif

	for(; inx<IPC_SERVICE_IPC_MAX_OPCODES; inx++)
	{
		ipc_module_list[inx].handler = 0;
	}
}


