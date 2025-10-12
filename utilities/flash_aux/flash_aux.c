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
* @file flash_aux.c
*
* @brief implementation of the flash auxiliary module
*/

#include "flash_aux.h"
#include "logger.h"
#include "xspi_flash.h"
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "cache.h"
#include "crypto.h"
#if CONFIG_UC_AUTO_RUN
#include "service_uc_manager_opcodes.h"
#endif /* CONFIG_UC_AUTO_RUN */

//******************* Local defines****************************

#define FLASH_AUX_DISABLE 				0
#define FLASH_AUX_ENABLE				1

//#define BLOCK_SIZE_IN_BITS				(32 * 1024)
#define BLOCK_SIZE_IN_BITS				(64 * 1024)
#define NUM_OF_SECTORS_IN_BLOCK			(BLOCK_SIZE_IN_BITS / SECTOR_SIZE_IN_BYTES)

//************ Local variables and structures *****************

static uint8_t flash_aux_flag = FLASH_AUX_DISABLE;

//***************** Static functions **************************

/**
 * @brief CRC calculate on a block of data. can be used for accumulate calculation on multiple data chunks.
 *
 * @param crc		the current value to accumulate with
 * @param size		data chunk size in bytes
 * @param c			pointer to data chunk
 */
static uint32_t update_crc_32( uint32_t crc, uint16_t size, uint8_t *p_buf )
{
	int i;

	crc ^= 0xFFFFFFFF;
	for(i = 0; i < size ; i++)
	{
		crc ^= p_buf[i]; // XOR the next byte with the current CRC value
		for (int j = 0; j < 8; ++j)
		{
			if (crc & 1)
				crc = (crc >> 1) ^ FLASH_AUX_CRC32_POLY;
			else
				crc >>= 1;
		}
	}
	return crc ^ 0xFFFFFFFF; // Final XOR operation
}

//***************** Public functions **************************

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_start(void)
{
	int32_t rc = FLASH_AUX_RC_OK;

#if CONFIG_UC_AUTO_RUN
    /* Stop active usecase triggered during auto-run before flash start */
    rc = uc_auto_stop_usecase();
#endif /* CONFIG_UC_AUTO_RUN */

	LOG_DEBUG(LOG_MOD_FLASH_AUX, "fw_update_start\n");

	if (!p_xspi_flash->aux.is_initialized())				
		return FLASH_AUX_RC_XSPI_NOT_INITIALIZED;

	logger_set_level(LOG_LVL_ERROR);

	logger_task_blocking_mode();									// kill the logger task (logger is still active)
	rc = flash_aux_stop_all_activities();					// WEAK function to be replaced by users
	if (rc != FLASH_AUX_RC_OK)
	{
		LOG_ERROR(LOG_MOD_FLASH_AUX, "Stop all activities error\n");
		return rc;
	}
	flash_aux_flag = FLASH_AUX_ENABLE;

	cache_disable(CACHE_TYPE_DATA);

#if	CONFIG_MODULE_CRYPTO_TFM_ENABLED
	crypto_AXIcryptOTF_disable(0);
#endif

	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_erase(uint8_t type, uint32_t offset)
{
	int32_t rc = FLASH_AUX_RC_OK;
	int start_sector;

	if (flash_aux_flag == FLASH_AUX_DISABLE)
		return FLASH_AUX_RC_CALLED_WITHOUT_START_CMD;

	start_sector = FLASH_AUX_START_SECTOR_NUM + (offset / SECTOR_SIZE_IN_BYTES);

	rc = p_xspi_flash->aux.set_rw_sectors(start_sector, 1);
	if (rc != FLASH_AUX_RC_OK)
		return FLASH_AUX_RC_FAIL_RW_COMMAND;

	rc = p_xspi_flash->aux.erase_sector_blocking(FLASH_AUX_FW_LOCATION + offset);
	if (rc != FLASH_AUX_RC_OK)
		return FLASH_AUX_RC_ERASE_SECTOR_FAIL;
	LOG_DEBUG(LOG_MOD_FLASH_AUX, "fw_update erase [%d] @ 0x%x\n",type ,offset);

	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_write(uint32_t offset, uint16_t size, uint8_t *p_data, uint32_t input_crc32)
{
	int32_t rc = FLASH_AUX_RC_OK;
	uint8_t read_buff[FLASH_AUX_PAGE_SIZE];
	uint32_t calc_crc;

	if (flash_aux_flag == FLASH_AUX_DISABLE)
		return FLASH_AUX_RC_CALLED_WITHOUT_START_CMD;

	if (size > FLASH_AUX_PAGE_SIZE)
		return FLASH_AUX_RC_INVALID_DATA_SIZE;

	memset(read_buff, 0 , sizeof(uint8_t) * FLASH_AUX_PAGE_SIZE);

	calc_crc = update_crc_32(FLASH_AUX_CRC32_START_VAL, size, p_data);								// calculating crc on the input data
	if (calc_crc != input_crc32)
	{
		LOG_ERROR(LOG_MOD_FLASH_AUX, "error in input data: input crc: %ld, calculated crc: %ld\n", input_crc32, calc_crc);
		return FLASH_AUX_RC_CRC_FAIL_ON_RECEIVE;
	}

	rc = p_xspi_flash->cmsis.ProgramData(FLASH_AUX_FW_LOCATION + offset, p_data, (uint32_t)size);	// writing into flash location
	if (rc != FLASH_AUX_RC_OK)
		return FLASH_AUX_RC_PROGRAM_DATA_FAIL;

	rc = flash_aux_read_page(FLASH_AUX_FW_LOCATION + offset, size, read_buff);						// reading the same flash location
	if (rc != FLASH_AUX_RC_OK)
		return rc;

	calc_crc = update_crc_32(FLASH_AUX_CRC32_START_VAL, size, read_buff);							// calculating crc on the input data
	if (calc_crc != input_crc32){
		LOG_ERROR(LOG_MOD_FLASH_AUX, "error in read data: input crc: %ld, calculated crc: %ld\n", input_crc32, calc_crc);
		return FLASH_AUX_RC_CRC_FAIL_ON_READ;
	}
	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_reboot(void)
{
	int32_t rc = FLASH_AUX_RC_OK;

	LOG_DEBUG(LOG_MOD_FLASH_AUX, "fw_update_reboot\n");

	if (flash_aux_flag == FLASH_AUX_DISABLE)
		return FLASH_AUX_RC_CALLED_WITHOUT_START_CMD;

	cache_enable(CACHE_TYPE_DATA);

	flash_aux_flag = FLASH_AUX_DISABLE;
	hw_reg_write(GLOBAL_BASE_ADDRESS + 0x600, 0x1);					// reset register write
	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_read_page(uint32_t offset, uint16_t size, uint8_t *p_page)
{
	int32_t rc = FLASH_AUX_RC_OK;

	LOG_DEBUG(LOG_MOD_FLASH_AUX, "fw_update_read_page @ 0x%x\n", offset);

	if (flash_aux_flag == FLASH_AUX_DISABLE)
		return FLASH_AUX_RC_CALLED_WITHOUT_START_CMD;
		
	rc = p_xspi_flash->cmsis.ReadData(FLASH_AUX_FW_LOCATION + offset, p_page, size);
	if (rc != FLASH_AUX_RC_OK)
		LOG_ERROR(LOG_MOD_FLASH_AUX, "READ ERROR @ 0x%x size :%d\n", offset, size);

	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_read_flash_id(uint32_t *id)
{
	uint32_t rc = FLASH_AUX_RC_OK;
	
	rc = p_xspi_flash->aux.read_id(id);
	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_init_without_attributes(void)
{
	uint32_t rc = FLASH_AUX_RC_OK;

	rc = p_xspi_flash->aux.init_without_flash_attr();
	if (rc != FLASH_AUX_RC_OK)
		LOG_ERROR(LOG_MOD_FLASH_AUX, "Error init without attr: rc = %ld\n", rc);

	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
int32_t flash_aux_completed_successfully(void)
{
	uint32_t rc = FLASH_AUX_RC_OK;

	if (flash_aux_flag == FLASH_AUX_DISABLE)
			return FLASH_AUX_RC_CALLED_WITHOUT_START_CMD;

	return rc;
}

/**
 * @brief full header in fw_updat.h
 */
__attribute__((weak)) uint32_t flash_aux_stop_all_activities(void)
{
	LOG_INFO(LOG_MOD_FLASH_AUX, "STOP ALL FW ACTIVITIES - WEAK FUNCTION\n");
	return FLASH_AUX_RC_OK;
}

/**
 * @brief full header in fw_updat.h
 */
__attribute__((weak)) uint32_t flash_aux_resume_all_activities(void)
{
	LOG_INFO(LOG_MOD_FLASH_AUX, "RESUME ALL FW ACTIVITIES - WEAK FUNCTION\n");
	return FLASH_AUX_RC_OK;
}
