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
 * @file	service_fw_update_opcodes.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the FW update service opcodes
 */

#ifndef _SERVICE_FWU_OPCODES_H_
#define _SERVICE_FWU_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

//********************************** Definitions *******************************
#define FW_UPDATE_RC_SIZE_IN_BYTES				(4) 	// return code size in bytes

#define FW_UPDATE_OPCODE_START 					(0x01) 	// Start a FW update operation
#define FW_UPDATE_OPCODE_WRITE 					(0x02) 	// Write all or part of the FW image
#define FW_UPDATE_OPCODE_FINISH 				(0x03) 	// Completed preparation of a candidate FW image
#define FW_UPDATE_OPCODE_INSTALL 				(0x04) 	// Start installation of a candidate FW image
#define FW_UPDATE_OPCODE_CANCEL 				(0x05) 	// Abandon a FW image that is being prepared
#define FW_UPDATE_OPCODE_REBOOT 				(0x06) 	// SW reboot of the system
#define FW_UPDATE_OPCODE_ACCEPT 				(0x07) 	// Accept a new FW image
#define FW_UPDATE_OPCODE_REJECT 				(0x08) 	// Abandon an installation
#define FW_UPDATE_OPCODE_CLEAN 					(0x09) 	// Erase the NVM storage
#define FW_UPDATE_OPCODE_GET_INFO 				(0x0A) 	// Information like version
#define FW_UPDATE_OPCODE_GET_STATE 				(0x0B) 	// Current global state of the firmware update
#define FW_UPDATE_OPCODE_GET_COMPONENT_STATE 	(0x0C) 	// Current component state of the firmware update
#define FW_UPDATE_OPCODE_GET_FAILURE 			(0x0D) 	// Firmware global update failure reason
#define FW_UPDATE_OPCODE_GET_COMPONENT_FAILURE 	(0x0E) 	// Firmware component update failure reason

//*************************** Function Declarations ****************************
int	service_fw_update_opcode_start					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_write					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_finish					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_install				(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_cancel					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_reboot					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_accept					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_reject					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_clean					(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_get_info				(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_get_state				(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_get_component_state	(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_get_failure			(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_fw_update_opcode_get_component_failure	(uint8_t id, uint8_t* p_input, uint8_t* p_output);

#ifdef __cplusplus
}
#endif

#endif // _SERVICE_FWU_OPCODES_H_
