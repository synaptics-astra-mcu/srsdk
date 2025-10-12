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


#ifndef _OPCODES_H_
#define _OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdint.h>

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/

// Opcode header
#define CMD_SYNC						(0x5A5B) 	// in LE format it is 0x5B5A according to Boot API protocol
#define CMD_SRV_ID						(0x33) 		// Boot API Command SErvice ID

// Opcodes List
#define OPCODE_RD_VER 					(0x0A)
#define OPCODE_SET_JUMP_ADDR 			(0x0B)
#define OPCODE_RUN_APBL_IMG 			(0x0C)
#define OPCODE_RUN_FW_IMG 				(0x0D)
#define OPCODE_FLASH_SRV 				(0x0E)
#define OPCODE_DWNLD_SPK_IMG 			(0x11)
#define OPCODE_DWNLD_SCR_IMG_DEC_IP 	(0x12) // Decryption In Place (SRAM)
#define OPCODE_DWNLD_SCR_IMG_DEC_NOT_IP (0x13) // Decryption Not In Place (ITCM/DTCM)

// Flash Service Number
#define FLASH_SRV_INIT 					(0x0)
#define FLASH_SRV_ES 					(0x1)
#define FLASH_SRV_PP 					(0x2)
#define FLASH_SRV_READ 					(0x3)
#define FLASH_SRV_READ_JEDCEC_ID 		(0x4)
#define FLASH_SRV_CHIP_ERS 				(0x5)

/**
 * @enum
 * @brief Device interfaces
 *
 */
typedef enum
{
	DEVICE_I3CS = 0,/**< DEVICE_I3CS */
	DEVICE_I2CS,    /**< DEVICE_I2CS */
	DEVICE_SPIS,    /**< DEVICE_SPIS */
	DEVICE_UART,    /**< DEVICE_UART */
	DEVICE_XSPI,    /**< DEVICE_XSPI */
	DEVICE_MAX      /**< DEVICE_MAX */
}t_en_DEVICE;

/**
 * @union
 * @brief Boot ROM data passed to APBL
 *
 */
typedef union
{
	struct //__attribute__ ((packed))
	{
		uint32_t device;
		uint32_t param_1;
		uint32_t param_2;
		uint32_t param_3;
	};
	uint32_t data[4];
}t_st_M55_BOOT_ROM_INFO;

/**
 * @union
 * @brief Union type to access the message header Flags field.
 *
 */
typedef union
{
  struct
  {
    uint32_t warm_boot:1;   	// bit: 0 // Skip loading image in warm boot
    uint32_t jump_addr:1;   	// bit: 1 // Jump address (at Boot API Header Bytes 4-7)
    uint32_t last_img:1;   		// bit: 2 // Last SDK image to load
    uint32_t reserved1:29;  	// bit: 3..31
  } bits;                   	// Structure used for bit  access
  uint32_t word;            	// Type      used for word access
} t_st_MSG_HDR_FLAGS;

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
void 		p_opcode_rd_ver						(void);
void 		p_opcode_run_img					(void);
void 		p_opcode_flash_srv					(void);
void 		p_opcode_dwnld_secure_img_dec_ip	(void);
void 		p_opcode_dwnld_secure_img_dec_not_ip(void);
void 		p_opcode_jump_into_img_entry_point	(uint32_t u32_addr);
void 		p_opcode_gen_tx_msg					(uint32_t u32_opcode, uint32_t *u32_data, uint32_t size);
uint32_t 	p_opcode_get_apbl_ver				(void);

#ifdef __cplusplus
}
#endif

#endif /* _OPCODES_H_ */
