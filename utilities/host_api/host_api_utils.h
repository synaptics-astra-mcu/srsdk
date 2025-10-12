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
 * @file 	host_api_utils.h
 *
 * @brief 	host API utilities for services
 *
 * @details This file contains structures for service use.
 * 			It was created separately from host_api.h to avoid circularity of includes.
 * 			(host_api.h includes service_x.h and vice versa)
 */

#ifndef _HOST_API_UTILS_H_
#define _HOST_API_UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"


//***************************** Host API format ********************************
#define HOST_API_NEW_FORMAT						1

//**************************** Macro definitions *******************************

#define RC_TO_HOST_API_OK				0

//***************************** Type definitions *******************************



typedef int (*h_api_request_handler_t)(uint8_t id, uint8_t* p_input, uint8_t* p_output);


/**
 * @brief Structure contains service/opcode ID and its matching function pointer.
 */
typedef struct handler_entry
{
	uint16_t id;
	h_api_request_handler_t handler;
} h_api_handler_entry_t;

/**
 * @brief Structure contains request/response header format.
 * 		  Must be aligned to host API HLD protocol format.
 */
#if HOST_API_NEW_FORMAT
typedef struct header
{
	uint8_t sync_byte1;				//MSb
	uint8_t sync_byte2;
	unsigned service_id:		6;
	unsigned no_response:		1;
	unsigned ack:				1;
	uint8_t  opcode;
	uint32_t data_length;			//LSb
} h_api_header_t;
#else
#pragma pack(push, 1)
typedef struct header
{
	unsigned opcode:			6; // LSb
	unsigned service_id:		6;
	unsigned no_response:		1;
	unsigned ack:				1;
	unsigned reserved:			2; // MSb
	uint16_t data_length;
	uint16_t header_crc;
} h_api_header_t;

#pragma pack(pop)
#endif

/**
 * @brief Structure contains all request information that should be
 * 		  transmitted to a service for opcode execution and response.
 * 		  p_input and p_output are allocated already.
 * 		  p_output buffer size is MAX_RESPONSE_BUFFER_SIZE bytes.
 */
typedef struct h_api_message
{
	uint8_t opcode_id;
	uint8_t* p_input;
	uint8_t* p_output;
} h_api_message_t;


//*************************** Function Declarations ****************************

h_api_request_handler_t h_api_find_handler(uint8_t id, h_api_handler_entry_t* list, int list_len);

#endif

#ifdef __cplusplus
}

#endif /// _HOST_API_UTILS_H_

