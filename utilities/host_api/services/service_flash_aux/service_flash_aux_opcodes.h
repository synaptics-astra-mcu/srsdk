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
 * @file	service_flash_aux_opcodes.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the flash aux service opcodes
 */

#ifndef _SERVICE_FLASH_AUX_OPCODES_H_
#define _SERVICE_FLASH_AUX_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>

//**************************** Macro definitions *******************************

#define FLASH_AUX_RC_SIZE							4

#define FLASH_AUX_OPCODE_START						0x01
#define FLASH_AUX_OPCODE_ERASE_BLOCK				0x02
#define FLASH_AUX_OPCODE_ERASE_SECTION				0x03
#define FLASH_AUX_OPCODE_WRITE				    	0x04
#define FLASH_AUX_OPCODE_SWITCH_IMAGE    			0x05
#define FLASH_AUX_OPCODE_READ_PAGE                  0x06
#define FLASH_AUX_OPCODE_READ_FLASH_ID				0x07
#define FLASH_AUX_OPCODE_INIT_WITHOUT_ATTR			0x08
#define FLASH_AUX_OPCODE_COMPLETED_SUCCESSFULLY		0x09


//*************************** Function Declarations ****************************

/**
 * @brief
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_flash_aux_start(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_flash_aux_erase_block(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_flash_aux_erase_sector(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_flash_aux_write(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_flash_aux_switch_image(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_flash_aux_read_page(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int service_flash_aux_read_flash_id(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int service_flash_aux_init_without_attr(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int service_flash_aux_completed_successfully(uint8_t id, uint8_t* p_input, uint8_t* p_output);

#ifdef __cplusplus
}
#endif
#endif // _SERVICE_FLASH_AUX_OPCODES_H_
