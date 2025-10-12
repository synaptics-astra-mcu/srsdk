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
 * @file service_i2s.c
 *
 * @brief This file contains i2s service
 */

//****************************** Include files *********************************

#include "service_i2s.h"
#include "service_i2s_opcodes.h"
#include "host_api_utils.h"
#include "host_api.h"

//**************************** Macro definitions *******************************

#define MAX_OPCODES						12
#define ERROR_OPCODE_NOT_FOUND			-1

//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_I2S handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{I2S_OPCODE_INIT,					service_i2s_init},
	{I2S_OPCODE_UNINIT,					service_i2s_uninit},
	{I2S_OPCODE_START,					service_i2s_start},
	{I2S_OPCODE_STOP,					service_i2s_stop},
	{I2S_OPCODE_MUTE_UNMUTE,			service_i2s_mute_unmute},
	{I2S_OPCODE_GET_STATUS,				service_i2s_get_status},
	{I2S_OPCODE_RECORD,					service_i2s_record},
	{I2S_OPCODE_TRANSMIT,				service_i2s_transmit},
	{I2S_OPCODE_SINUS_TEST,				service_i2s_sinus_test},
	{I2S_OPCODE_SEND_RECORDING_USB,		service_i2s_send_recording_usb},
	{I2S_OPCODE_STREAM_RX_USB,			service_i2s_stream_rx_usb},
	{I2S_OPCODE_STREAM_AUDIO,			service_i2s_stream_audio}
};

//**************************** Function definitions ****************************

/**
 * @brief  Executes I2S service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_i2s_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	int32_t rc;
	h_api_request_handler_t opcode;

	opcode = h_api_find_handler(opcode_id, commands, MAX_OPCODES);
	if (opcode)
	{
		rc = opcode(opcode_id, p_input, p_output);
		h_api_response_ready(&rc);
		return rc;
	}

	return ERROR_OPCODE_NOT_FOUND;
}
