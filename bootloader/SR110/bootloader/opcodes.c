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
 * @file	opcodes.c
 *
 * @brief	This file implements the opcodes
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <string.h>
#include "opcodes.h"
// internal common definitions
#include "internal_common.h"
// Flash Services
#include "xspi_flash_srv.h"
// Devices
#include "dev_xspi.h"
#include "dev_i2cs.h"
#include "dev_i3cs.h"
#include "dev_spis.h"
// Hardware Registers
#include "spis_registers.h"
// Utilities
#include "utils.h"
// Security
#include "crypto.h"
#if WARM_BOOT_USING_HIBERNATION
#include "aon_por_registers.h"
#endif

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define VER_NUM_SIZE_IN_BYTES 	(4)

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
#if MANUAL_CHIP_SABRE_C0
const uint8_t VER_NUM[VER_NUM_SIZE_IN_BYTES] = {0x5B,0xC0,0x00,0x03}; 	// holds the APBL version number. [sabre prefix][chip][major num][minor num]
#else
const uint8_t VER_NUM[VER_NUM_SIZE_IN_BYTES] = {0x5B,0xB0,0x01,0x40}; 	// holds the APBL version number. [sabre prefix][chip][major num][minor num]
#endif
__attribute__((section(".bss.NoInit"))) uint32_t g_u32_jump_addr; 		// holds the the FW entry point address to jump into
extern t_st_M55_BOOT_ROM_INFO g_st_boot_rom_info; 						// holds info passed from BooROM into APBL during boot from External Host
extern uint8_t flash_srv_buff[FLASH_SRV_RD_MAX_BUFF_SIZE_IN_BYTES]; 	// buffer for flash services operation

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
extern int 	(*g_fp_dev_rx_word)(void);									// Read 4bytes from the interface Rx FIFO
extern void	(*g_fp_dev_tx_data)(void*, uint32_t); 						// Write byte into the interface Tx FIFO
static uint32_t p_get_word(void);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn void p_opcode_rd_ver(void)
 * @brief Handle opcode 0x0A
 *
 */
void p_opcode_rd_ver(void)
{
#if MANUAL_CHIP_SABRE_C0
	uint32_t num_rsrvd = 7;
#endif
	uint32_t u32_val = ((VER_NUM[0] << 24) | (VER_NUM[1] << 16) | (VER_NUM[2] << 8) | (VER_NUM[3]));

#if MANUAL_CHIP_SABRE_C0
	while (num_rsrvd--) 									// read reserved header fields
		p_get_word();
#endif

	p_opcode_gen_tx_msg((OPCODE_RD_VER & 0xFF), &u32_val, sizeof(uint32_t));
}

/**
 * @fn void p_opcode_run_img(void)
 * @brief Handle opcode 0x0C and 0x0D
 *
 */
void p_opcode_run_img(void)
{
#if MANUAL_CHIP_SABRE_C0
	uint32_t num_rsrvd = 5;
#endif

	p_get_word(); 											// read reserved word (part of the Host API)
	g_u32_jump_addr = p_get_word(); 						// read the jump address

#if MANUAL_CHIP_SABRE_C0
	while (num_rsrvd--) 									// read reserved header fields
		p_get_word();
#endif

	p_opcode_jump_into_img_entry_point(g_u32_jump_addr); 	// Branch to Application start address
}

/**
 * @fn void p_opcode_flash_srv(void)
 * @brief Handle opcode 0x0E
 *
 */
void p_opcode_flash_srv(void)
{
	uint32_t u32_ret_val = 0, u32_param_1 = 0, u32_param_2 = 0, u32_param_3 = 0, u32_param_4 = 0;
	uint32_t u32_flash_opcode = 0;
	t_st_MSG_HDR_FLAGS msg_hdr_flags;

	p_get_word(); 											// read reserved word (part of the Host API)
	u32_flash_opcode = p_get_word(); 						// get flash operation number
	u32_param_1 = p_get_word(); 							// get flash service parameter 1
	u32_param_2 = p_get_word();								// get flash service parameter 2
	u32_param_3 = p_get_word();								// get flash service parameter 3
	u32_param_4 = p_get_word();								// get flash service parameter 4
	msg_hdr_flags.word = p_get_word(); 						// read flags word

	if (FLASH_SRV_PP == u32_flash_opcode) 					// pre-hanling for Flash Service Page Program opcode
	{
		uint32_t *p_addr = (uint32_t*)&flash_srv_buff;		// get the flash service buffer address
		uint32_t num_words = u32_param_2 >> 2; 				// convert bytes into words

		while (num_words--)									// fill the flash service buffer with data given over the selected interface
			*p_addr++ = p_get_word();
	}

	u32_ret_val = dev_xspi_set_opcode( 	u32_flash_opcode, 	// Execute the selected flash service operation
										u32_param_1,
										u32_param_2,
										u32_param_3,
										u32_param_4);
	if (FLASH_SRV_READ == u32_flash_opcode) 				// post-handling for Flash Service Read opcode
	{
		if (0 != u32_ret_val)
		{
			p_opcode_gen_tx_msg(OPCODE_FLASH_SRV, 			// Generate operation result
								&u32_ret_val,				// transmit flash service operation result
								sizeof(uint32_t));
		}
		else
		{
		p_opcode_gen_tx_msg(OPCODE_FLASH_SRV, 				// Generate operation result
							(uint32_t*)&flash_srv_buff,		// transmit the data read from flash into the flash service buffer
							u32_param_2);
		}
	}
	else													// other flash services
	{
		p_opcode_gen_tx_msg(OPCODE_FLASH_SRV, 				// Generate operation result
							&u32_ret_val,					// transmit flash service operation result
							sizeof(uint32_t));
	}
}

/**
 * @fn void p_opcode_dwnld_secure_img_dec_ip(void)
 * @brief Handle opcode 0x12 for boot from Ext Host
 *
 */
void p_opcode_dwnld_secure_img_dec_ip(void)
{
	uint32_t u32_ret_val = CRYPTO_OK, u32_data = 0;
	uint32_t u32_exe_addr_body = 0, u32_im_addr_hdr = 0;
	uint32_t u32_num_words_hdr = 0, u32_num_words_body = 0, u32_img_type = 0;
	uint32_t *p_exe_addr_body = NULL, *p_im_addr_hdr_sig = NULL;
	uint32_t num_words = 0;
	t_st_MSG_HDR_FLAGS msg_hdr_flags;

	p_get_word(); 																		// read reserved word (part of the Host API)
	u32_num_words_hdr = p_get_word(); 													// read number of header + signature
	u32_num_words_body = p_get_word(); 													// read number of body
	u32_exe_addr_body = p_get_word(); 													// read body address
	u32_im_addr_hdr = p_get_word(); 													// read header address
	u32_img_type = p_get_word(); 														// read image type
	msg_hdr_flags.word = p_get_word(); 													// read flags word
	p_exe_addr_body = (uint32_t*)u32_exe_addr_body;
	p_im_addr_hdr_sig = (uint32_t*)u32_im_addr_hdr;

	num_words = u32_num_words_hdr;
	while (num_words--)																	// save header + signature to intermediate address
	{
		u32_data = p_get_word();
		*p_im_addr_hdr_sig++ = u32_data;
	}

	num_words = u32_num_words_body;
	while (num_words--)																	// save encrypted payload to execution address
	{
		u32_data = p_get_word();
		*p_exe_addr_body++ = u32_data;
	}

	u32_ret_val = crypto_verify_image(	(uint32_t*)u32_im_addr_hdr, 					// SPK verify
										(uint32_t*)u32_exe_addr_body,
										((u32_num_words_hdr + u32_num_words_body) << 2),
										u32_img_type);
	if(CRYPTO_OK != u32_ret_val)
	{
		memset(	(uint32_t*)u32_exe_addr_body,											// clear the SRAM on Crypto drv failure respond
				0x0,
				(u32_num_words_body << 2));
	}

	p_opcode_gen_tx_msg(OPCODE_DWNLD_SCR_IMG_DEC_IP, &u32_ret_val, sizeof(uint32_t)); 	// generate response
}

/**
 * @fn void p_opcode_dwnld_secure_img_dec_not_ip(void)
 * @brief Handle opcode 0x13 for boot from Ext Host
 *
 */
void p_opcode_dwnld_secure_img_dec_not_ip(void)
{
	uint32_t u32_ret_val = CRYPTO_OK, u32_data = 0;
	uint32_t u32_dst_addr_body = 0, u32_im_addr_img = 0;
	uint32_t u32_num_words_hdr = 0, u32_num_words_body = 0, u32_img_type = 0;
	uint32_t *p_dst_addr_body = NULL, *p_im_addr_hdr = NULL;
	uint32_t num_words = 0;
	t_st_MSG_HDR_FLAGS msg_hdr_flags;

	p_get_word(); 																			// read reserved word (part of the Host API)
	u32_num_words_hdr = p_get_word(); 														// read number of header + signature
	u32_num_words_body = p_get_word(); 														// read number of body
	u32_dst_addr_body = p_get_word(); 														// read destination of clear image body in main SoC memory space
	u32_im_addr_img = p_get_word(); 														// read intermediate address of image (header + sig + body) in main SoC SRAM
	u32_img_type = p_get_word(); 															// read image type
	msg_hdr_flags.word = p_get_word(); 														// read flags word
	p_dst_addr_body = (uint32_t*)u32_dst_addr_body;
	p_im_addr_hdr = (uint32_t*)u32_im_addr_img;

	num_words = u32_num_words_hdr;
	while (num_words--)																		// save header + signature to intermediate address
	{
		u32_data = p_get_word();
		*p_im_addr_hdr++ = u32_data;
	}

	num_words = u32_num_words_body;
	while (num_words--)																		// save encrypted payload to (continues) intermediate address
	{																						// payload data loaded in continues to header
		u32_data = p_get_word();
		*p_im_addr_hdr++ = u32_data;
	}

	u32_ret_val = crypto_verify_image(	(uint32_t*)u32_im_addr_img,  						// SPK verify
										(uint32_t*)u32_im_addr_img + u32_num_words_hdr,
										((u32_num_words_hdr + u32_num_words_body) << 2),
										u32_img_type);
	if (CRYPTO_OK == u32_ret_val)
	{
		memcpy(	p_dst_addr_body, 															// copy payload to destination address
				(uint32_t*)u32_im_addr_img + u32_num_words_hdr,
				(u32_num_words_body << 2));
	}
	else
	{
		memset((uint32_t*)u32_im_addr_img + u32_num_words_hdr, 								// clear the SRAM on Crypto drv failure respond
				0x0,
				(u32_num_words_body << 2));
	}

	p_opcode_gen_tx_msg(OPCODE_DWNLD_SCR_IMG_DEC_NOT_IP, &u32_ret_val, sizeof(uint32_t)); 	// Generate operation result
}

/**
 * @fn uint32_t p_opcode_get_apbl_ver(void)
 * @brief Set char array in a 4-Bytes variable
 *
 * @return APBL version number
 */
uint32_t p_opcode_get_apbl_ver(void)
{
	uint32_t u32_ver = ((VER_NUM[0] << 24) | (VER_NUM[1] << 16) | (VER_NUM[2] << 8) | (VER_NUM[3]));
	return u32_ver;
}

/**
 * @fn void p_jump_into_img_entry_point(uint32_t)
 * @brief Branch into a given address
 *
 * @param u32_addr - branch address
 */
void p_opcode_jump_into_img_entry_point(uint32_t u32_addr)
{
#if WARM_BOOT_USING_HIBERNATION

	uint32_t* aon_spk_addr			= (uint32_t*)(MEMMAP_AON_MEM_BASE_ADDRESS);										// 0x50352000
	uint32_t* aon_apbl_addr			= (uint32_t*)(MEMMAP_AON_MEM_BASE_ADDRESS + 4);									// 0x50352004
	uint32_t* gp_sw_reg_addr		= (uint32_t*)(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_SOFTWARE_USE_OFFSET);// 0x50350C2C
	uint32_t* lp_proc_memA_addr 	= (uint32_t*)(MEMMAP_LP_MEMA_BASE_ADDRESS); 									// 0x34000000
	uint32_t* lp_proc_memB_addr 	= (uint32_t*)(MEMMAP_LP_MEMB_BASE_ADDRESS); 									// 0x34100000
	uint32_t* p_spkA_on_flash_addr	= (uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + 0x2020);							// 0x3C002020
	uint32_t* p_apblB_on_flash_addr	= (uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + 0x3A020);							// 0x3C03A020
	int  spk_size					= 0x13FE0; 																		// in flash 0x0000_2020 - 0x001_5FFF
	int	 apbl_size					= 0xFFE0; 																		// in flash 0x0001_6020 - 0x0002_5FFF

	//__asm ("b .");			// to check memories and registers values

	// copy SPK into LP_Proc memory
	memcpy(lp_proc_memA_addr, p_spkA_on_flash_addr, spk_size);
	// copy APBL into LP_PROC memory
	memcpy(lp_proc_memB_addr, p_apblB_on_flash_addr, apbl_size);
	// update AON memory
	*aon_spk_addr 	= MEMMAP_LP_MEMA_BASE_ADDRESS;
	*aon_apbl_addr 	= MEMMAP_LP_MEMB_BASE_ADDRESS;
	// update GP SW register
#if SET_WARM_BOOT_IND
		*gp_sw_reg_addr = WARM_BOOT_IND;
#else
		*gp_sw_reg_addr = COLD_BOOT_IND;
#endif

	p_utils_wait_nop(100000);
#if SET_WARM_BOOT_IND
	p_utils_dbg_msg("========== APBL-B - WARM BOOT ENABLED ==========\n");
	//p_utils_dbg_msg("========== APBL-A - BOOT FROM PoR ==========\n"); //I'm using this print in order to distinguish between APBL-A and APBL-B - for testing purpose

#else
	p_utils_dbg_msg("========== COLD BOOT ENABLED ==========\n");
#endif

	p_utils_wait_nop(100000); // to print before hibernation
#endif //WARM_BOOT_USING_HIBERNATION

	void (*pmain)(void); 				// declare pmain var as a function pointer to a int(void) function
	pmain = (void (*)(void)) u32_addr;  // load the target address in pmain and cast it to the func ptr type
	pmain();							// call the code pointed by pmain
}

/*----------------------------------------------------------------------------
 Static Functions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t p_get_word(void)
 * @brief Read 4-Bytes from the selected interface
 *
 * @return 4-bytes
 */
static uint32_t p_get_word(void)
{
	uint32_t u32_val = 0;

	u32_val = g_fp_dev_rx_word();
	return u32_val;
}

/**
 * @fn void p_gen_tx_msg(uint32_t, uint32_t*, uint32_t)
 * @brief Generate Boot command API response over the selected interface
 *
 * @param u32_opcode - Boot API Opcode
 * @param u32_data - Response payload
 * @param size - Payload size
 */
void p_opcode_gen_tx_msg(uint32_t u32_opcode, uint32_t *u32_data, uint32_t size)
{
	uint32_t u32_sync = (CMD_SYNC & 0xFFFF);
	uint32_t u32_cmd_hdr = (u32_opcode << 8) | (CMD_SRV_ID & 0xFF);
	u32_cmd_hdr =  u32_cmd_hdr << 16;
	u32_cmd_hdr =  u32_cmd_hdr & 0xFFFF0000;
	u32_cmd_hdr |= (u32_sync & 0x0000FFFF);

	g_fp_dev_tx_data((void*)&u32_cmd_hdr, sizeof(uint32_t)); 	// transmit sync word + service id + opcode (total 4B)
	g_fp_dev_tx_data((void*)u32_data, size);					// transmit data buffer

	// TODO: Handle it nicer
	if (g_st_boot_rom_info.device == DEVICE_I2CS)
		dev_i2cs_clr_rd_req_int(); 								// clear I2CS RD_REQ interrupt
	if (g_st_boot_rom_info.device == DEVICE_I3CS)
		dev_i3cs_send_tx_response_cmd(); 						// send response command to master
}

// EOF
