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
* @file fw_update.h
* @brief implementation of system update module
* @details	Using the host API to get data chunks from host, and writing them into flash via xSPI module.
* 			including crc32 calculation and API for erasing data chunks in the flash.
* @bug No know bugs.
*/

#ifndef _FW_UPDATE_H
#define _FW_UPDATE_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>

//********************************** Definitions *******************************
#define FW_UPDATE_PAGE_SIZE_IN_BYTES	(256)									// page size in bytes
#define FW_UPDATE_SECTOR_SIZE_IN_BYTES	(4 * 1024)								// sector size in bytes
#define FW_UPDATE_BUFF_SIZE_IN_BYTES	(FW_UPDATE_SECTOR_SIZE_IN_BYTES + 4) 	// internal buff
#define FW_UPDATE_CRC32_POLY			(0xEDB88320) 							// crc polynom
#define FW_UPDATE_CRC32_START_VAL		(0x0) 									// crc start val
#define FW_UPDATE_NVM_MAGIC_NUM 		(0x46574E56) 							// maqgic num (ASCII of "NVFW")
#define FW_UPDATE_M55_SW_RST_CAUSE 		(0x3) 									// fw update m55 sw reset cause
#define FW_UPDATE_MAX_COMPONENTS 		(5)										// maximum aloowe components in w update
#define FW_UPDATE_MAX_SLOTS 			(2) 									// maximum allowed slots per fw update components
#define FW_UPDATE_IMG_NOT_BOOTABLE 		(0)										// Can't Boot from image
#define FW_UPDATE_IMG_BOOTABLE 			(1)										// Can Boot from image
#define FW_UPDATE_IMG_NOT_FUNCTIONAL 	(0)										// Image isn't function
#define FW_UPDATE_IMG_FUNCTIONAL 		(1)										// Image is function
#define FW_UPDATE_SPK_A_ADDR 			(0x2000)								// SPK A flash offset
#define FW_UPDATE_SPK_B_ADDR 			(0x26000)								// SPK B flash offset
#define FW_UPDATE_APBL_A_ADDR 			(0x16000)								// APBL A flash offset
#define FW_UPDATE_APBL_B_ADDR 			(0x3A000)								// APBL B flash offset
#define FW_UPDATE_SDK_A_ADDR 			(0x0004D000)							// SDK A flash offset
#define FW_UPDATE_SDK_B_ADDR 			(0x00338000)							// SDK B flash offset
#define FW_UPDATE_MODEL_A_ADDR 			(0x00626000)							// Model A flash offset
#define FW_UPDATE_MODEL_B_ADDR 			(0xFFFFFFFF)							// Model B flash offset
#define FW_UPDATE_APP_A_ADDR 			(0xFFFFFFFF)							// App A flash offset
#define FW_UPDATE_APP_B_ADDR 			(0xFFFFFFFF)							// App B flash offset

/**
 * @enum fw_update_rc
 * @brief
 *
 */
typedef enum fw_update_rc 							// FW UPDATE Return Cause
{
	FW_UPDATE_RC_OK = 0,							// 0x00 - Success
	FW_UPDATE_RC_START_OPCODE_BAD_STATE,			// 0x01 - Start opcode issued from invalid state
	FW_UPDATE_RC_WRITE_OPCODE_BAD_STATE,			// 0x02 - Write opcode issued from invalid state
	FW_UPDATE_RC_FINISH_OPCODE_BAD_STATE,			// 0x03 - Finish opcode issued from invalid state
	FW_UPDATE_RC_INSTALL_OPCODE_BAD_STATE,			// 0x04 - Install opcode issued from invalid state
	FW_UPDATE_RC_ACCEPT_OPCODE_BAD_STATE,			// 0x05 - Accept opcode issued from invalid state
	FW_UPDATE_RC_REJECT_OPCODE_BAD_STATE,			// 0x06 - Reject opcode issued from invalid state
	FW_UPDATE_RC_CLEAN_OPCODE_BAD_STATE,			// 0x07 - Clean opcode issued from invalid state
	FW_UPDATE_RC_DEPENDENCY_CHECK_ERR,				// 0x08 - Dependency check failed
	FW_UPDATE_RC_FW_POST_ERR, 						// 0x09 - SDK POST test has failed
	FW_UPDATE_RC_APP_POST_ERR, 						// 0x0A - APP POST test has failed
	FW_UPDATE_RC_GET_NVM_ERR, 						// 0x0B - Get NVM failure
	FW_UPDATE_RC_SET_NVM_ERR,						// 0x0C - Set NVM failure
	FW_UPDATE_RC_WRITE_ERR,							// 0x0D - Write opcode failure
	FW_UPDATE_RC_ERS_STORAGE_ERR,					// 0x0E - Erase storage failure
	FW_UPDATE_RC_APBL_POST_ERR, 					// 0x0F - APBL POST test has failed
	FW_UPDATE_RC_DECRYPTION_ERR, 					// 0x10 - SPK decryption error
	FW_UPDATE_RC_BCM_LOAD_INTENDED_SPK_ERR, 		// 0x11 - BCM failed in loading the intended SPK
	FW_UPDATE_RC_SPK_LOAD_INTENDED_APBL_ERR,		// 0x12 - SPK failed in loading the intended APBL
	FW_UPDATE_RC_SPK_UPDATE_INTENDED_SPK_ERR,		// 0x13 - Update intended SPK in OTP error
	FW_UPDATE_RC_SPK_UPDATE_ROLLBACK_COUNTER_ERR,	// 0x14 - Update Anti Rollback counter error
	FW_UPDATE_RC_NOT_SUPPORTED						// 0x15 - Not supported
} en_fw_update_rc;

/**
 * @enum fw_update_state
 * @brief
 *
 */
typedef enum fw_update_state
{
	FW_UPDATE_STATE_READY = 0, 	// 0x00 - State Machine is Ready
	FW_UPDATE_STATE_WRITING, 	// 0x01 - State Machine is Writing
	FW_UPDATE_STATE_CANDIATE, 	// 0x02 - State Machine is Candidate
	FW_UPDATE_STATE_STAGED, 	// 0x03 - State Machine is Staged
	FW_UPDATE_STATE_TRIAL, 		// 0x04 - State Machine is Trial
	FW_UPDATE_STATE_REJECTED, 	// 0x05 - State Machine is Rejected
	FW_UPDATE_STATE_FAILED, 	// 0x06 - State Machine is Failed
	FW_UPDATE_STATE_UPDATED, 	// 0x07 - State Machine is Updated
	FW_UPDATE_STATE_LAST		// 0x08 - End of list
} en_fw_update_state;

/**
 * @enum fw_update_fail_reason
 * @brief
 *
 */
typedef enum fw_update_fail_reason
{
	FW_UPDATE_FAIL_REASON_NO_FAILURE = 0, 	// no failure
	FW_UPDATE_FAIL_REASON_START, 			// start failure
	FW_UPDATE_FAIL_REASON_WRITE,			// write failure
	FW_UPDATE_FAIL_REASON_FINISH,			// finish failure
	FW_UPDATE_FAIL_REASON_INSTALL, 			// install failure
	FW_UPDATE_FAIL_REASON_CANCEL, 			// cancel failure
	FW_UPDATE_FAIL_REASON_REBOOT, 			// reboot failure
	FW_UPDATE_FAIL_REASON_ACCEPT, 			// accept failure
	FW_UPDATE_FAIL_REASON_REJECT, 			// reject failure
	FW_UPDATE_FAIL_REASON_CLEAN, 			// clean failure
	FW_UPDATE_FAIL_REASON_GET_INFO, 		// get info failure
	FW_UPDATE_FAIL_REASON_GET_STATE, 		// get state failure
	FW_UPDATE_FAIL_REASON_LAST				// End of list
} en_fw_update_fail_reason;

/**
 * @struct fw_update_info
 * @brief
 *
 */
typedef struct fw_update_info
{
	uint32_t fw_version; 			// FW version
	uint32_t write_max_num_bytes;  	// Maximum num bytes device can accept per write transfer (max chunk size to write)
} st_fw_update_info;

/**
 * @enum fw_update_image_type
 * @brief
 *
 */
typedef enum fw_update_image_type
{
    FW_UPDATE_IMG_TYPE_SPK = 0, // 0
	FW_UPDATE_IMG_TYPE_APBL, 	// 1
	FW_UPDATE_IMG_TYPE_SDK, 	// 2
	FW_UPDATE_IMG_TYPE_MODEL, 	// 3
	FW_UPDATE_IMG_TYPE_APP, 	// 4
	FW_UPDATE_IMG_TYPE_LAST
} en_fw_update_image_type;

//*************************** Function Declarations ****************************

/**
 * @fn int32_t fw_update_start(uint32_t)
 * @brief
 * Start a Firmware Update operation
 * @param image_id - sw component identification
 * @return en_fw_update_rc
 */
int32_t	fw_update_start(uint32_t image_id);

/**
 * @fn int32_t fw_update_write(uint32_t, uint32_t, uint8_t*)
 * @brief
 * Write all or part of the firmware image
 * Note:
 * 1. In-case offset is sector aligned, SE command is issued,
 * 	  when finished, PP is performed.
 * 2. First Write opcode should contain 4K aligned offset parameter
 * @param image_id - sw component identification
 * @param num_bytes - number of bytes to write
 * @param p_data - pointer to data buffer
 * @return en_fw_update_rc
 */
int32_t	fw_update_write(uint32_t image_id, uint32_t num_bytes, uint8_t *p_data);

/**
 * @fn int32_t fw_update_finish(uint32_t)
 * @brief
 * Completed the preparation of the candidate firmware image
 * (System is functional we have a new image on the flash,
 * update can be triggered immediately or later)
 * @param image_id - sw component identification
 * @return en_fw_update_rc
 */
int32_t	fw_update_finish(uint32_t image_id);

/**
 * @fn int32_t fw_update_install(uint32_t)
 * @brief
 * Start installation of a candidate firmware image (apply
 * update).
 * Check image for any version, inter component dependency.
 * Note:
 * 1. In-case of dependency failure, change state
 *    into FWU_STATE_FAILED and boot with old active image
 * 2. In-case of dependency success, change state
 *    into FWU_STATE_STAGED and boot with new installed image
 * @param auto_reset - trigger a sw reset on completion?
 * @return en_fw_update_rc
 */
int32_t	fw_update_install(uint32_t auto_reset);

/**
 * @fn int32_t fw_update_cancel(uint32_t)
 * @brief
 * Abandon a firmware image that is being prepared
 * @param image_id - sw component identification
 * @return en_fw_update_rc
 */
int32_t	fw_update_cancel(uint32_t image_id);

/**
 * @fn int32_t fw_update_reboot(void)
 * @brief
 * Trigger a sw reset
 * @return en_fw_update_rc
 */
int32_t	fw_update_reboot(void);

/**
 * @fn int32_t fw_update_accept(void)
 * @brief
 * Accept a new firmware image
 * @return en_fw_update_rc
 */
int32_t	fw_update_accept(void);

/**
 * @fn int32_t fw_update_reject(uint32_t)
 * @brief
 * Abandon an installation
 * @param auto_reset - trigger a sw reset on completion?
 * @return en_fw_update_rc
 */
int32_t	fw_update_reject(uint32_t auto_reset);

/**
 * @fn int32_t fw_update_clean(uint32_t)
 * @brief
 * Erase the NVM storage (clean the area of
 * the secondary image / storage area)
 * @param image_id - sw component identification
 * @return en_fw_update_rc
 */
int32_t	fw_update_clean	(uint32_t image_id);

/**
 * @fn int32_t fw_update_get_info(st_fw_update_info*)
 * @brief
 * Query the running Firmware Info (version num etc.)
 * @param p_st_info
 * @return en_fw_update_rc
 */
int32_t	fw_update_get_info(st_fw_update_info *p_st_info);

/**
 * @fn int32_t fw_update_get_state(uint32_t*)
 * @brief
 * Query the global Firmware update State
 * @param p_state - pointer for global fw update service current state
 * @return en_fw_update_rc
 */
int32_t	fw_update_get_state(uint32_t *p_state);

/**
 * @fn int32_t fw_update_get_component_state(uint32_t, uint32_t*)
 * @brief
 * Query the component Firmware update State
 * @param image_id
 * @param p_state - pointer for component fw update service current state
 * @return en_fw_update_rc
 */
int32_t	fw_update_get_component_state(uint32_t image_id, uint32_t *p_state);

/**
 * @fn int32_t fw_update_get_failure(uint32_t*)
 * @brief
 * get the global cause of failure when a firmware upgrade fails
 * @param p_failure - pointer for global fw update service failure cause
 * @return en_fw_update_rc
 */
int32_t	fw_update_get_failure(uint32_t *p_failure);

/**
 * @fn int32_t fw_update_get_component_failure(uint32_t, uint32_t*)
 * @brief
 * get the component cause of failure when a firmware upgrade fails
 * @param image_id - sw component identification
 * @param p_failure - pointer for component fw update service failure cause
 * @return en_fw_update_rc
 */
int32_t	fw_update_get_component_failure(uint32_t image_id, uint32_t *p_failure);

/**
 * @fn uint32_t fw_update_app_verify(void)
 * @brief
 * POST (Power On Self Test call for the Application)
 * @return en_fw_update_rc
 */
__attribute__((weak)) uint32_t fw_update_app_verify(void);

/**
 * @fn uint32_t fw_post_uart(void)
 * @brief
 *
 * @return
 */
__attribute__((weak)) uint32_t fw_post_uart(void);

#ifdef __cplusplus
}
#endif

#endif // _FW_UPDATE_H
