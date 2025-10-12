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
* @file ipc_service_ipc.c
* @brief ipc service for the ipc module
*/

#include "ipc_service_ipc.h"
#include "ipc_internal.h"

//********* Static functions ****************//

static int32_t ipc_module_ipc_change_in_status(uint32_t sender_id, uint8_t payload_size, uint8_t *payload);

//*********   Opcodes list   ****************//

typedef int32_t (*opcode_handler)(uint32_t sender_id, uint8_t payload_size, uint8_t *payload);
typedef struct opcode_handler
{
	uint8_t opcode_id;
	opcode_handler handler;
} st_opcode_handler;

//*********      Opcodes     ****************//
static st_opcode_handler opcode_list[IPC_SERVICE_IPC_MAX_OPCODES] =
{
		{IPC_SERVICE_IPC_OPCODE_CHANGE_IN_STATUS,		ipc_module_ipc_change_in_status}
};

//************* Handlers *******************//

/**
 * @brief 	This is end of an ipc init sequence of other core - means that a mailbox is available. the function read the mailbox pointers and saves them into the ipc_param struct
 * @param	sender_id		sender core
 * @param	payload size	size of data
 * @param	*payload		pointer to data
 * @return 	success / error code
 */
static int32_t ipc_module_ipc_change_in_status(uint32_t sender_id, uint8_t payload_size, uint8_t *payload)
{
	LOG_INFO(LOG_MOD_IPC,"Got successfully change in status msg from %d\n", sender_id);
	ipc_get_mb_pointers();

	return IPC_RC_OK;
}

/**
 * See full header in ipc_service_ipc.h
 */
void ipc_service_ipc_handler(st_ipc_msg *msg)
{
	uint8_t opcode_id, i;
	int32_t rc;

	opcode_id = msg->payload[0];							// internal module convention - the first byte is opcode. not a must

	for (i = 0 ; i < IPC_SERVICE_IPC_MAX_OPCODES ; i++)
	{
		if (opcode_id == opcode_list[i].opcode_id)
		{
			rc = opcode_list[i].handler(msg->header.part.sender, msg->header.part.payload_size, msg->payload);
			if (rc != IPC_RC_OK)
				LOG_WARNING(LOG_MOD_IPC, "Module: %d opcode: %d error code: %d", msg->header.part.service, opcode_id, rc);
			return;
		}
	}
}
