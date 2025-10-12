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
 * @brief
 * This file contains functions that implements the NVM data access (read/write NVM area from/to flash)
 * Note:
 * The NVM driver is not Thread Safe.
 * This is under the Application responsibility to manage the access (read/write) to the NVM structure
 * in flash
 * The NVM driver assumes the xSPI flash driver is already initialized thus accessing the flash is allowed.
 *
 * @details
 *
 */

//****************************** Include files *********************************

#include "syna_device.h"

#include <string.h>
#include "Driver_Common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hardware_defs.h"
#include "nvm.h"
#include "xspi_flash.h"
#include "cache.h"
//#include "logger.h"

//************************ Local function declarations *************************
static uint32_t p_calc_crc				(uint32_t crc, uint32_t size, uint8_t *p_buf);
static int32_t 	p_get_nvm_b_data		(st_nvm_fw *p_st_nvm);
static int32_t 	p_set_default_nvm_data	(void);
static uint32_t p_write_page_chunks		(uint32_t offset, const void *buffer, uint32_t size_in_bytes);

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

	rc = p_xspi_flash->cmsis.ReadData(FW_NVM_DATA_A, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw)); 		// read nvm data A from flash
	if (ARM_DRIVER_OK != rc) 																		// check rc
	{
		rc = NVM_RC_RD_FLASH_ERR;
		goto exit_func;
	}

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
			p_set_default_nvm_data(); 																// set default nvm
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

	rc = p_xspi_flash->aux.set_rw_sectors((FW_NVM_DATA_A / NVM_SECTOR_SIZE_IN_BYTES), 1); 					// mark sector on the flash as RW
	if (rc != ARM_DRIVER_OK)
	{
		rc = NVM_MARK_SEC_RW_ERR;
		goto exit_func;
	}
	cache_disable(CACHE_TYPE_DATA);																			// disable cache to allow xSPI STIG mode
	rc = p_xspi_flash->aux.erase_sector_blocking(FW_NVM_DATA_A);											// erase nvm data A sector
	cache_enable(CACHE_TYPE_DATA);																			// re-enable cache
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		rc = NVM_SE_ERR;
		goto exit_func;
	}
	p_st_nvm->crc32 = p_calc_crc(NVM_CRC32_START_VAL, sizeof(p_st_nvm->data), (uint8_t*)&p_st_nvm->data); 	// calc CRC on data of nvm struct
	rc = p_write_page_chunks(FW_NVM_DATA_A, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw)); 						// program flash with the updated nvm data structure
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		goto exit_func;
	}

	rc = p_xspi_flash->cmsis.ReadData(FW_NVM_DATA_A, (uint32_t*)&read_back_nvm, sizeof(read_back_nvm)); 	// read nvm data A from flash
	if (ARM_DRIVER_OK != rc) 																				// check rc
	{
		rc = NVM_RC_RD_FLASH_ERR;
		goto exit_func;
	}
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(read_back_nvm.data), (uint8_t*)&read_back_nvm.data);	// crc calculation
	if (crc_val != read_back_nvm.crc32) 																	// crc comparison
	{
		rc = NVM_RC_CRC_ERR;
		goto exit_func;
	}

	// Start procedure to overwrite NV_data_B with NV_data_A content

	rc = p_xspi_flash->aux.set_rw_sectors((FW_NVM_DATA_B / NVM_SECTOR_SIZE_IN_BYTES), 1); 					// mark sector on the flash as RW
	if (rc != ARM_DRIVER_OK)
	{
		rc = NVM_MARK_SEC_RW_ERR;
		goto exit_func;
	}
	cache_disable(CACHE_TYPE_DATA);																			// disable cache to allow xSPI STIG mode
	rc = p_xspi_flash->aux.erase_sector_blocking(FW_NVM_DATA_B);											// erase nvm data B sector
	cache_enable(CACHE_TYPE_DATA);																			// re-enable cache
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		rc = NVM_SE_ERR;
		goto exit_func;
	}
	rc = p_write_page_chunks(FW_NVM_DATA_B, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw)); 						// overwrite nvm data B with updated nvm data A
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		goto exit_func;
	}
	rc = p_xspi_flash->cmsis.ReadData(FW_NVM_DATA_B, (uint32_t*)&read_back_nvm, sizeof(st_nvm_fw)); 		// read nvm data B from flash
	if (ARM_DRIVER_OK != rc) 																				// check rc
	{
		rc = NVM_RC_RD_FLASH_ERR;
		goto exit_func;
	}
	crc_val = p_calc_crc(NVM_CRC32_START_VAL, sizeof(st_nvm_data), (uint8_t*)&read_back_nvm.data);			// crc calculation
	if (crc_val != read_back_nvm.crc32) 																	// crc comparison
	{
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

	rc = p_xspi_flash->cmsis.ReadData(FW_NVM_DATA_B, (uint32_t*)p_st_nvm, sizeof(st_nvm_fw));
	if (ARM_DRIVER_OK != rc) 																		// check rc
	{
		rc = NVM_RC_RD_FLASH_ERR;
		goto exit_func;
	}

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

/**
 * @fn uint32_t p_write_page_chunks(uint32_t, const void*, uint32_t)
 * @brief
 *
 * @param offset
 * @param buffer
 * @param size_in_bytes
 * @return
 */
static uint32_t p_write_page_chunks(uint32_t offset, const void *buffer, uint32_t size_in_bytes)
{
	uint32_t rc = NVM_RC_OK, i;
	uint32_t bytes_left = size_in_bytes;
	uint32_t num_chunks = (bytes_left / NVM_PAGE_SIZE_IN_BYTES); 						// how many chunks we have to fetch from flash?

	for (i = 0; i < num_chunks; i++)
	{
		bytes_left -= NVM_PAGE_SIZE_IN_BYTES;
		cache_disable(CACHE_TYPE_DATA);													// disable cache to allow xSPI STIG mode
		rc = p_xspi_flash->cmsis.ProgramData(offset, buffer, NVM_PAGE_SIZE_IN_BYTES);	// write data to flash
		cache_enable(CACHE_TYPE_DATA); 													// re-enable cache
		if (rc != ARM_DRIVER_OK) 														// check rc
		{
			rc = NVM_PP_ERR;
			goto exit_func;
		}
		offset += NVM_PAGE_SIZE_IN_BYTES;
		buffer += NVM_PAGE_SIZE_IN_BYTES;
	}

	if (bytes_left > 0) 																// do we have leftovers to fetch?
	{
		cache_disable(CACHE_TYPE_DATA);													// disable cache to allow xSPI STIG mode
		rc = p_xspi_flash->cmsis.ProgramData(offset, buffer, bytes_left);				// write data to flash
		cache_enable(CACHE_TYPE_DATA); 													// re-enable cache
		if (rc != ARM_DRIVER_OK) 														// check rc
		{
			rc = NVM_PP_ERR;
			goto exit_func;
		}
	}

exit_func:
	return rc;
}
