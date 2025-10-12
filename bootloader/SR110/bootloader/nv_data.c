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
 * @file nvm.c
 *
 * @brief This file contains functions that implements the NVM data access (read/write NVM area from/to flash)
 *
 * @details
 *
 */

//#if CONFIG_MODULE_NVM_ENABLED

//****************************** Include files *********************************

#include "RTE_Components.h"
#include CMSIS_device_header

#include <string.h>
#include "Driver_Common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hardware_defs.h"
#include "nvm.h"
#include "xspi_flash_srv.h"

//************************ Local function declarations *************************
static int32_t 	p_get_nvm_b_data		(st_nvm_fw *p_st_nvm);
static uint32_t p_calc_crc(uint32_t crc, uint32_t size, uint8_t *p_buf);

//**************************** Macro definitions *******************************
#define NVM_CRC32_POLY				(0xEDB88320) 	// crc polynom
#define NVM_CRC32_START_VAL			(0x0) 		 	// crc start val
#define NVM_APP_IMG_A_OFFSET 		(0xFFFFFFF) 	// App A flash offset 
#define NVM_APP_IMG_B_OFFSET 		(0xFFFFFFF) 	// App B flash offset 
#define NVM_MODEL_IMG_A_OFFSET 		(0x626000) 		// Model A flash offset 
#define NVM_MODEL_IMG_B_OFFSET 		(0x626000) 		// Model B flash offset 
#define NVM_SDK_IMG_A_OFFSET 		(0x4C000) 		// SDK A flash offset 
#define NVM_SDK_IMG_B_OFFSET 		(0x33800) 		// SDK B flash offset 
#define NVM_SECTOR_SIZE_IN_BYTES	(4 * 1024)		// sector size in bytes
#define NVM_PAGE_SIZE_IN_BYTES		(256)			// page size in bytes

//************************ Local function declarations *************************
static int32_t p_set_default_nvm_data(void);

//*************************** Variable Definitions *****************************
/**
 * Local variables
 */
static unsigned char default_nvm_secured[508] =
{
		0x56, 0x4E, 0x57, 0x46, 0xF8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x04, 0x00,
		0x00, 0xB0, 0x33, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x90, 0x62, 0x00,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x03, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x04, 0x00, 0xFF, 0xAF, 0x33, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xB0, 0x33, 0x00,
		0xFF, 0x8F, 0x62, 0x00, 0x00, 0x20, 0xD1, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x90, 0x62, 0x00, 0xFF, 0x0F, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x60, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x60, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0xA0, 0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0xB0, 0x33, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x90, 0x62, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x90, 0x62, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x56, 0xA0, 0x81, 0x2D,
};

//************************* Local Function definitions *************************
/**
 * @fn int32_t nvm_get_data(st_nv_data*)
 * @brief
 * see nvm.h function declaration
 * @param p_st_nvm
 * @return
 */
int32_t nvm_get_data(st_nvm_fw *p_st_nvm)
{
	int32_t rc = NVM_RC_OK;
	uint32_t crc_val;

	memcpy((char*)p_st_nvm, (char*)(XSPI_XIP_BASE_ADDRESS + FW_NVM_DATA_A), sizeof(st_nvm_fw)); 	// read nvm A from flash
	if (p_st_nvm->data.magic_number != FW_NVM_MAGIC_NUM) 											// verify magic num existence
	{
		//__asm ("b .");
		rc = NVM_RC_MAGIC_NUM_ERR;
		goto exit_func;
	}
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(p_st_nvm->data), (uint8_t*)&p_st_nvm->data);	// crc calculation
	if (crc_val != p_st_nvm->crc32) 																// crc comparison
	{
		//__asm ("b .");
		rc = NVM_RC_CRC_ERR;
		goto exit_func;
	}

exit_func:
	if (rc != NVM_RC_OK)
	{
		rc = p_get_nvm_b_data(p_st_nvm); 															// read nvm B from flash
		if (rc != NVM_RC_OK)
		{
			rc = p_set_default_nvm_data(); 															// set default nvm data to A & B
			rc = NVM_RC_NVM_A_B_ERR;
		}
		else
		{
			rc = NVM_RC_NVM_A_ERR;
		}
	}

	return rc;
}

/**
 * @fn int32_t nvm_Set_data(st_nv_data*)
 * @brief
 * see nvm.h function declaration
 * @param p_st_nvm
 * @return
 */
int32_t nvm_set_data(st_nvm_fw *p_st_nvm)
{
	int32_t rc = NVM_RC_OK;
	uint32_t crc_val;
	st_nvm_fw read_back_nvm;
	st_nvm_fw *p_read_back_nvm;

	p_read_back_nvm = &read_back_nvm;
	if (xspic_wait_for_idle() != ARM_DRIVER_OK) 															// wait for xspic idle
	{
		//__asm ("b .");
		rc = ARM_DRIVER_ERROR;
		goto exit_func;
	}
	rc = xspic_stig_cmd_erase(0, FW_NVM_DATA_A); 															// erase nvm data A sector
	if(rc == ARM_DRIVER_OK)
	{
		rc = xspic_wait_for_engine_idle();																	// pending to idle
		if(rc != ARM_DRIVER_OK)
		{
			//__asm ("b .");
			goto exit_func;
		}
	}
	else
	{
		//__asm ("b .");
		goto exit_func;
	}
	p_st_nvm->crc32 = p_calc_crc(NVM_CRC32_START_VAL, sizeof(p_st_nvm->data), (uint8_t*)&p_st_nvm->data); 	// calc CRC on data of nvm struct
	rc = xspic_stig_write(FW_NVM_DATA_A, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw)); 							// write nvm data A with updated nvm struct
	if(rc != ARM_DRIVER_OK)
	{
		//__asm ("b .");
		goto exit_func;
	}
	memset(p_read_back_nvm, 0, sizeof(read_back_nvm)); 														// zero the nvm data struct
	memcpy((char*)p_read_back_nvm, (char*)(XSPI_XIP_BASE_ADDRESS + FW_NVM_DATA_A), sizeof(read_back_nvm)); 	// read back nvm data A from flash to check CRC
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(read_back_nvm.data), (uint8_t*)&read_back_nvm.data);	// crc calculation
	if (crc_val != read_back_nvm.crc32) 																	// crc comparison
	{
		//__asm ("b .");
		rc = NVM_RC_CRC_ERR;
		goto exit_func;
	}

	// Start procedure to overwrite NV_data_B with NV_data_A content

	rc = xspic_stig_cmd_erase(0, FW_NVM_DATA_B); 															// erase nvm data B sector
	if(rc == ARM_DRIVER_OK)
	{
		rc = xspic_wait_for_engine_idle();																	// pending to idle
		if(rc != ARM_DRIVER_OK)
		{
			//__asm ("b .");
			goto exit_func;
		}
	}
	else
	{
		//__asm ("b .");
		goto exit_func;
	}
	rc = xspic_stig_write(FW_NVM_DATA_B, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw));          					// write nvm data B with updated nvm struct
	if(rc != ARM_DRIVER_OK)
	{
		//__asm ("b .");
		goto exit_func;
	}
	memset(p_read_back_nvm, 0, sizeof(read_back_nvm)); 														// zero the nvm data struct
	memcpy((char*)p_read_back_nvm, (char*)(XSPI_XIP_BASE_ADDRESS + FW_NVM_DATA_B), sizeof(read_back_nvm)); 	// read back nvm data B from flash to check CRC
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(read_back_nvm.data), (uint8_t*)&read_back_nvm.data);			// crc calculation
	if (crc_val != read_back_nvm.crc32) 																	// crc comparison
	{
		//__asm ("b .");
		rc = NVM_RC_CRC_ERR;
		goto exit_func;
	}

	// at this stage NV data B was also updated with the new st_nvm_fw data and crc of NV data B was verified
	// so NV data A = NV data B with new st_nvm_fw data

exit_func:
	return rc;
}

/**
 * @brief CRC calculate on a block of data. can be used for accumulate calculation on multiple data chunks.
 *
 * @param crc		the current value to accumulate with
 * @param size		data chunk size in bytes
 * @param c			pointer to data chunk
 */
static uint32_t p_calc_crc(uint32_t crc, uint32_t size, uint8_t *p_buf)
{
	int i;

	crc ^= 0xFFFFFFFF;
	for(i = 0; i < size ; i++)
	{
		crc ^= p_buf[i]; // XOR the next byte with the current CRC value
		for (int j = 0; j < 8; ++j)
		{
			if (crc & 1)
				crc = (crc >> 1) ^ NVM_CRC32_POLY;
			else
				crc >>= 1;
		}
	}
	return crc ^ 0xFFFFFFFF; // Final XOR operation
}

/**
 * @fn int32_t p_get_nvm_b_data(st_nvm*)
 * @brief
 *
 * @param p_st_nvm
 * @return
 */
static int32_t p_get_nvm_b_data(st_nvm_fw *p_st_nvm)
{
	int32_t rc = NVM_RC_OK;
	uint32_t crc_val;

	memset(p_st_nvm, 0, sizeof(st_nvm_fw)); 														// zero the nvm data struct
	memcpy((char*)p_st_nvm, (char*)(XSPI_XIP_BASE_ADDRESS + FW_NVM_DATA_B), sizeof(st_nvm_fw)); 	// read nvm B from flash
	if (p_st_nvm->data.magic_number != FW_NVM_MAGIC_NUM) 											// verify magic num existence
	{
		//__asm ("b .");
		rc = NVM_RC_MAGIC_NUM_ERR;
		goto exit_func;
	}
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(p_st_nvm->data), (uint8_t*)&p_st_nvm->data);	// crc calculation
	if (crc_val != p_st_nvm->crc32) 																// crc comparison
	{
		//__asm ("b .");
		rc = NVM_RC_CRC_ERR;
		goto exit_func;
	}

exit_func:
	return rc;
}

/**
 * @fn int32_t p_set_default_nvm_data(void)
 * @brief
 *
 * @return
 */
static int32_t p_set_default_nvm_data(void)
{
	int32_t rc = NVM_RC_OK;

	rc = nvm_set_data((st_nvm_fw*)&default_nvm_secured); // write default nvm data to flash

	return rc;
}
