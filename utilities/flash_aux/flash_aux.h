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
* @file flash_aux.h
* @brief implementation of flash auxiliary module
* @details	Using the host API to access the flash via xSPI module.
* @bug No know bugs.
*/

#ifndef _FLASH_AUX_H
#define _FLASH_AUX_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>

//******************************* Defines *********************************
/// fw file start address in flash
#define FLASH_AUX_FW_LOCATION 						0x0
#define SECTOR_SIZE_IN_BYTES						(4 * 1024)		// every sector is 4096 bytes
#define FLASH_AUX_START_SECTOR_NUM					(FLASH_AUX_FW_LOCATION / SECTOR_SIZE_IN_BYTES)

/// in use as parameter for erase function
#define FLASH_AUX_ERASE_BLOCK						0
#define FLASH_AUX_ERASE_SECTOR						1

/// flash memory page size in bytes
#define FLASH_AUX_PAGE_SIZE							256				// bytes

/// values for crc calculations
#define FLASH_AUX_CRC32_POLY						0xEDB88320
#define FLASH_AUX_CRC32_START_VAL					0x0

//*************************** Public structures ***************************
enum 
{
	FLASH_AUX_RC_OK = 						0,
	FLASH_AUX_RC_CALLED_WITHOUT_START_CMD = 1,
	FLASH_AUX_RC_OFFSET_OUT_OF_RANGE=		2,
	FLASH_AUX_RC_XSPI_NOT_INITIALIZED=		3,
	FLASH_AUX_RC_INVALID_DATA_SIZE= 		4,
	FLASH_AUX_RC_CRC_FAIL_ON_RECEIVE= 		5,
	FLASH_AUX_RC_CRC_FAIL_ON_READ=			6,
	FLASH_AUX_RC_FAIL_RW_COMMAND= 			7,
	FLASH_AUX_RC_ERASE_SECTOR_FAIL=			8,
	FLASH_AUX_RC_PROGRAM_DATA_FAIL=			9,
	FLASH_AUX_RC_READ_DATA_FAIL=			10,
	FLASH_AUX_RC_NOT_SUPPORTED= 			11
};

//************************* Function declarations *************************
/**
 * @brief Initiate fw update process:
 * 			* stops all fw activities
 * 			* raise fw_update flag
 * @return error code
 */
int32_t flash_aux_start(void);

/**
 * @brief Erase chunk of space from the flash
 *
 * @param type:   0 - block (64Kb)
 * 				  1 - sector (4kb)
 * @param offset  the offset in flash to eraser - calculated in response to FW_UPDATE_FW_LOCATION define
 * @return error code
 */
int32_t flash_aux_erase(uint8_t type, uint32_t offset);

/**
 * @brief writes single flash of data into the flash
 *
 * @param offset  offset in flash memory to write to
 * @param size	   data size
 * @param p_data   pointer to data buffer
 * @param p_crc32  calculated CRC32 - accumulated on all previous data chunks
 * @return
 */
int32_t  flash_aux_write(uint32_t offset, uint16_t size, uint8_t *p_data, uint32_t input_crc32);

/**
 * @brief stop command for the fw update sequence - reboot via HW registers
 * @return error code
 */
int32_t flash_aux_reboot(void);

/**
 * @brief For debug - reading a page (256 bytes) from the flash memory
 *

 * @param offset	offset of the offset to read
 * @param p_page	pointer to buffer to return page to.
 * @return
 */
int32_t flash_aux_read_page(uint32_t offset, uint16_t size, uint8_t *p_page);

/**
 * @brief returns flash ID
 *
 * @param id 		pointer to where to write flash id to
*/
int32_t flash_aux_read_flash_id(uint32_t *id);

/**
 * @brief init the flash driver without attributes
 */
int32_t flash_aux_init_without_attributes(void);

/**
 * @brief	Host command that informs the service that the FW update is completed.
 *			In current implementation - empty
 */
int32_t flash_aux_completed_successfully	(void);

/**
 * @brief CRC calculate on a block of data. can be used for accumulate calculation on multiple data chunks.
 *
 * @param crc		the current value to accumulate with
 * @param size		data chunk size in bytes
 * @param p_buf		pointer to data chunk
 */
uint32_t update_crc_32( uint32_t crc, uint16_t size, uint8_t *p_buf);

/**
 * @fn uint32_t fw_update_stop_all_activities(void)
 * @brief weak function to be replaced by user. stops all FW activities but the hostAPI, and logger.
 *
 * @return 0 on success, eror code as negative value
 */
__attribute__((weak	)) uint32_t flash_aux_stop_all_activities(void);


__attribute__((weak	)) uint32_t flash_aux_resume_all_activities(void);
#ifdef __cplusplus
}
#endif

#endif // _FLASH_AUX_H





