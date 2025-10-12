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
* @file ipc_service_ipc.h
* @brief ipc service for the ipc module
*/

#ifndef _IPC_SERVICE_IPC_H_
#define _IPC_SERVICE_IPC_H_

/******************  Include files  ***********************/
#include "ipc.h"

/****************** Service opcodes ***********************/
#define IPC_SERVICE_IPC_OPCODE_CHANGE_IN_STATUS				0
#define IPC_SERVICE_IPC_MAX_OPCODES							1

/********************* Functions **************************/
/**
 * @brief 	ipc service handler function for the ipc module - gets ipc msg and refer the msg data to the relevant opcode function
 * @param 	*msg - pointer to ipc msg
 */
void ipc_service_ipc_handler(st_ipc_msg *msg);

#endif  //	_IPC_SERVICE_IPC_H_
