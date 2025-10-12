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
* @file fw_update.c
*
* @brief implementation of the fw update module
*/

//****************************** Include files *********************************
#include "fw_update.h"
#include "fw_update_internal.h"
#include "nvm.h"
#include "fw_update_cfg.h"
#include "logger.h"
#include "xspi_flash.h"
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "cache.h"
// #include "app_main.h"
#include "syna_system_init.h"
#include "crypto.h"

//********************************** Definitions *******************************
#define MAGIC_NUMBER_ADJ_ATTRIB 	(0x5500B05B) 					// Adjustment Attributes magic number
#define INVALID_NVM_OFF 			(-1) 							// invalid nvm offset
#define VER_NUM_SIZE_IN_BYTES 		(4) 							// version number size
#define WRITE_MAX_NUIM_BYTES 		(FW_UPDATE_PAGE_SIZE_IN_BYTES) 	// write to flash max num bytes
#define MEGA_BYTE 					(1024*1024)						// 1 mega bytes
#define ADJ_ATTRIB_A_OFFSET 		(0x0)							// adjustment attributes A offset
#define ADJ_ATTRIB_B_OFFSET 		(0x1000)						// adjustment attributes B offset
#define LOOKUP_TBL_MAX_CHARS 		(10)							// Maximum characters for lookup table item

//********************************** Variables *********************************
static const uint8_t 		VER_NUM[VER_NUM_SIZE_IN_BYTES] = {0x00, SDK_VER_MAJOR, SDK_VER_MINOR, SDK_VER_REVISION};
static st_fw_update_info 	s_st_info = {0}; 					// fw update info structure
static st_nvm_fw 			s_st_nvm = {0}; 					// nvm structure
static uint32_t 			s_written_image_size_in_bytes = 0; 	// writtem image size
static uint32_t 			s_secondary_image_offset = 0; 		// secondary image offset
static bool 				s_is_secondary_offset_set = 0; 		// flag to indicate whether secondary image offset has been set
uint8_t fw_update_buff[FW_UPDATE_BUFF_SIZE_IN_BYTES]; 			// fw update internal buffer
static const char state_lookup_tbl[FW_UPDATE_STATE_LAST][LOOKUP_TBL_MAX_CHARS] = {"READY", "WRITING", "CANDIATE", "STAGED", "TRIAL", "REJECTED", "FAILED", "UPDATED"};
static const char image_type_lookup_tbl[FW_UPDATE_IMG_TYPE_LAST][LOOKUP_TBL_MAX_CHARS] = {"SPK", "APBL", "SDK", "MODEL", "APP"};

//**************************** Functions ****************************************
static uint32_t p_calc_crc						(uint32_t crc, uint16_t size, uint8_t *p_buf);
static int32_t 	p_dependency_check				(void);
#if FW_UPDATE_ERASE_ON_CLEAN
static int32_t 	p_ers_storage_area				(uint32_t image_id);
#endif
static void 	p_dump_fw_update				(void);
static void 	p_update_secondary_info			(uint32_t image_id);
static void 	p_swap_slots					(uint32_t image_id);
static void 	p_set_primary_slot_functional	(void);
static void 	p_cancel						(uint32_t image_id, st_nvm_fw *p_st_nvm);
static int32_t 	p_fw_post						(st_nvm_fw *p_st_nvm);
static int32_t 	p_fw_post_nvm					(st_nvm_fw *p_st_nvm);
static int32_t 	p_handle_fw_post_failure		(st_nvm_fw *p_st_nvm);

//*******************************************************************************
/**
 * @fn int32_t fw_update_start(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @return
 */
int32_t	fw_update_start(uint32_t image_id)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(image_id=%d) - Enter\n",__func__, image_id);

	rc = nvm_get_data(&s_st_nvm); 													// fetch nvm data from flash
	if (rc != NVM_RC_OK)															// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 					// get component object
	if (p_component->state != FW_UPDATE_STATE_READY) 								// is it a valid component state transition ?
	{
		rc = FW_UPDATE_RC_START_OPCODE_BAD_STATE;
		goto exit_func;
	}

	s_written_image_size_in_bytes = 0; 												// zero the written image size
	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_WRITING;						// set global state into WRITING
	p_component->state = FW_UPDATE_STATE_WRITING;									// set component state into WRITING

	crypto_AXIcryptOTF_disable(0);

exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 									// set global failure reason
	p_component->failure_cause = rc;												// set component failure reason
	if (rc != FW_UPDATE_RC_OK) 														// in-case of any error cancel the update
	{
		p_cancel(image_id, &s_st_nvm);
	}
	nvm_set_data(&s_st_nvm);														// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_write(uint32_t, uint32_t, uint8_t*)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @param num_bytes
 * @param p_data
 * @return
 */
int32_t	fw_update_write(uint32_t image_id, uint32_t num_bytes, uint8_t *p_data)
{
	int32_t rc = FW_UPDATE_RC_OK;
	uint8_t rd_back_buff[FW_UPDATE_PAGE_SIZE_IN_BYTES];
	uint32_t input_crc = 0, rd_back_crc = 0;
	st_nvm_fw_update_component *p_component;
	st_nvm_image_slot *p_slot;

	//LOG_INFO(LOG_MOD_FW_UPDATE, "%s(image_id=%d) - Enter\n",__func__, image_id);

	rc = nvm_get_data(&s_st_nvm); 															// fetch nvm data from flash
	if (rc != NVM_RC_OK)																// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 							// get component object
	p_slot = &p_component->slots[p_component->secondary_slot];								// get slot object
	if ((s_st_nvm.data.sw_update.state != FW_UPDATE_STATE_WRITING) &&						// is it a valid component state transition?
		(p_component->state != FW_UPDATE_STATE_WRITING))
	{
		rc = FW_UPDATE_RC_WRITE_OPCODE_BAD_STATE;
		goto exit_func;
	}

	if (!s_is_secondary_offset_set)															// must not called twice for the same image id
	{
		p_update_secondary_info(image_id);
		s_secondary_image_offset = p_slot->slot_address;
		s_is_secondary_offset_set = 1;
	}

	if (0 == (s_secondary_image_offset % FW_UPDATE_SECTOR_SIZE_IN_BYTES)) 					// address is sector aligned?
	{
		rc = p_xspi_flash->aux.set_rw_sectors((s_secondary_image_offset / FW_UPDATE_SECTOR_SIZE_IN_BYTES), 1); 	// mark sector on the flash as RW
		if (rc != ARM_DRIVER_OK)															// check rc
		{
			LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - Set RW sectors failure\n", __func__);
			rc = FW_UPDATE_RC_WRITE_ERR;
			goto exit_func;
		}
		cache_disable(CACHE_TYPE_DATA);														// disable cache to allow xSPI STIG mode
		rc = p_xspi_flash->aux.erase_sector_blocking(s_secondary_image_offset);				// erase the sector
		cache_enable(CACHE_TYPE_DATA);														// re-enable cache
		if (rc != ARM_DRIVER_OK) 															// check rc
		{
			LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - Erase sectors failure\n", __func__);
			rc = FW_UPDATE_RC_WRITE_ERR;
			goto exit_func;
		}
	}

	if (num_bytes > FW_UPDATE_PAGE_SIZE_IN_BYTES)											// validity check for num bytes to write
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - num bytes (0x%08X) bigger than allowed (0x%08X)\n", __func__, num_bytes, FW_UPDATE_PAGE_SIZE_IN_BYTES);
		rc = FW_UPDATE_RC_WRITE_ERR;
		goto exit_func;
	}

	memset(rd_back_buff, 0 , sizeof(uint8_t) * FW_UPDATE_PAGE_SIZE_IN_BYTES);				// clear the read back buffer
	input_crc = p_calc_crc(FW_UPDATE_CRC32_START_VAL, num_bytes, p_data);					// calculating crc on the input data
	cache_disable(CACHE_TYPE_DATA);															// disable cache to allow xSPI STIG mode
	rc = p_xspi_flash->cmsis.ProgramData(s_secondary_image_offset, p_data, num_bytes);		// write data to flash
	cache_enable(CACHE_TYPE_DATA); 															// re-enable cache
	if (rc != ARM_DRIVER_OK) 																// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - Page Program failure\n", __func__);
		rc = FW_UPDATE_RC_WRITE_ERR;
		goto exit_func;
	}

	rc = p_xspi_flash->cmsis.ReadData(s_secondary_image_offset, rd_back_buff, num_bytes); 	// read back data from flash
	if (rc != ARM_DRIVER_OK)																// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - Read from flash failure\n", __func__);
		rc = FW_UPDATE_RC_WRITE_ERR;
		goto exit_func;
	}

	rd_back_crc = p_calc_crc(FW_UPDATE_CRC32_START_VAL, num_bytes, rd_back_buff);			// calculating crc on the read back data
	if (input_crc != rd_back_crc)															// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - crc comparison failure: Transport crc=0x%08X VS. Flash crc=0x%08X\n", __func__, input_crc, rd_back_crc);
		rc = FW_UPDATE_RC_WRITE_ERR;
		goto exit_func;
	}

	s_written_image_size_in_bytes += num_bytes; 											// Accumulate the written image size chunk by chunk
	s_secondary_image_offset += num_bytes; 													// update secondary image offset

exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 											// set failure reason
	p_component->failure_cause = rc;
	if (rc != FW_UPDATE_RC_OK)																// in-case of any error cancel the update
	{
		p_cancel(image_id, &s_st_nvm);
		nvm_set_data(&s_st_nvm);															// write nvm data to flash
	}

	//LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_finish(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @return
 */
int32_t	fw_update_finish(uint32_t image_id)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(image_id=%d) - Enter\n",__func__, image_id);

	rc = nvm_get_data(&s_st_nvm); 															// fetch nvm data from flash
	if (rc != NVM_RC_OK)															// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		if (s_is_secondary_offset_set)													// turn off the g_is_secondary_offset_set flag to be ready for next update
		{
			s_is_secondary_offset_set = 0;
		}
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id];						// get component object
	if ((s_st_nvm.data.sw_update.state != FW_UPDATE_STATE_WRITING) &&					// is it a valid component state transition?
		(p_component->state != FW_UPDATE_STATE_WRITING))
	{
		rc = FW_UPDATE_RC_FINISH_OPCODE_BAD_STATE;
		goto exit_func;
	}

	p_component->state = FW_UPDATE_STATE_CANDIATE;										// set component state into CANDIDATE
	if (s_is_secondary_offset_set)														// turn off the g_is_secondary_offset_set flag to be ready for next update
	{
		s_is_secondary_offset_set = 0;
	}

	crypto_AXIcryptOTF_enable(0);
exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 										// set global failure reason
	p_component->failure_cause = rc;													// set component failure reason
	if (rc != FW_UPDATE_RC_OK)															// in-case of any error cancel the update
	{
		p_cancel(image_id, &s_st_nvm);													// in error case, cancel fw update for each component
		if (s_is_secondary_offset_set)													// turn off the g_is_secondary_offset_set flag to be ready for next update
		{
			s_is_secondary_offset_set = 0;
		}
	}
	nvm_set_data(&s_st_nvm);															// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(written image size=0x%08XBytes) - Exit rc=0x%08X\n",__func__, s_written_image_size_in_bytes, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_install(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param auto_reset
 * @return
 */
int32_t	fw_update_install(uint32_t auto_reset)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;
	en_crypto_spk_indicator otp_spk_slot;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(auto_reset=%d) - Enter\n",__func__, auto_reset);

	rc = nvm_get_data(&s_st_nvm); 										// fetch nvm data from flash
	if (rc != NVM_RC_OK)												// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	if (s_st_nvm.data.sw_update.state != FW_UPDATE_STATE_WRITING)		// is it a valid global state transition?
	{
		rc = FW_UPDATE_RC_INSTALL_OPCODE_BAD_STATE;
		s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_FAILED;			// set global state into FAILED
		goto exit_func;
	}

	rc = p_dependency_check();											// do inter component dependency checks...
	if (rc != FW_UPDATE_RC_OK)											// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - dependency check failure\n",__func__);
		s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_FAILED;			// set global state into FAILED
		goto exit_func;
	}

	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_CANDIATE; 			// set global state into CANDIDTAE
	if (s_st_nvm.data.sw_update.num_components > FW_UPDATE_MAX_COMPONENTS)
		s_st_nvm.data.sw_update.num_components = FW_UPDATE_MAX_COMPONENTS;
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++) 	// for rest of the components who ever in CANDIDTAE state move into STAGED
	{
		p_component = &s_st_nvm.data.sw_update.components[i]; 			// get component object
		if (p_component->state == FW_UPDATE_STATE_CANDIATE)
		{
			if (i == FW_UPDATE_IMG_TYPE_SPK)							// check image_id for SPK and inform BCM that SPK has been updated
			{
				otp_spk_slot = crypto_get_boot_partition(); 			// query current SPK slot from OTP
				if (otp_spk_slot != p_component->secondary_slot)		// is current SPK slot from OTP differ than the intended SPK component?
				{
					rc = crypto_update_boot_partition_indicator_otp(); 	// update intended SPK slot (0/1) in OTP
					if (CRYPTO_OK != rc)
					{
						LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - crypto update intended SPK slot failure\n",__func__);
						rc = FW_UPDATE_RC_SPK_UPDATE_INTENDED_SPK_ERR;
						s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_FAILED;	// set global state into FAILED
						goto exit_func;
					}
				}
				else
				{
					LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Intended & Current SPK are of the same slot/partition\n",__func__);
				}
			}
			else if (i == FW_UPDATE_IMG_TYPE_APBL) 						// check image_id for APBL
			{
				s_st_nvm.data.apbl_slot = p_component->secondary_slot; 	// update intended APBL address in nvm
			}
			p_component->state = FW_UPDATE_STATE_STAGED; 				// set component state into STAGED
			p_swap_slots(i); 											// SWAP primary & secondary slots
		}
	}
	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_STAGED; 			// set global state into STAGED

exit_func:
	if (rc != FW_UPDATE_RC_OK)
	{
		for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++)// for rest of the components who ever in CANDIDTAE state execute cancel() and update the failure reason
		{
			p_component = &s_st_nvm.data.sw_update.components[i];		// get component object
			if (p_component->state == FW_UPDATE_STATE_CANDIATE) 		// check for CANDIDATE components only
			{
				p_cancel(i, &s_st_nvm); 								// do cancel
				p_component->failure_cause = rc; 						// set component failure reason
			}
		}
	}
	s_st_nvm.data.sw_update.failure_cause = rc; 						// set global failure reason
	nvm_set_data(&s_st_nvm); 											// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_cancel(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @return
 */
int32_t	fw_update_cancel(uint32_t image_id)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(image_id=%d) - Enter\n",__func__, image_id);

	rc = nvm_get_data(&s_st_nvm); 		// fetch nvm data from flash
	if (rc != NVM_RC_OK)				// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_cancel(image_id, &s_st_nvm); 		// do cancel
	nvm_set_data(&s_st_nvm);			// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_reboot(void)
 * @brief
 * see fw_update.h function declaration
 * @return
 */
int32_t	fw_update_reboot(void)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm); 											// fetch nvm data from flash
	if (rc != NVM_RC_OK)													// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	s_st_nvm.data.sw_update.reset_cause = FW_UPDATE_M55_SW_RST_CAUSE;		// set global reset cause
	s_st_nvm.data.sw_update.failure_cause = rc; 							// set global failure reason
	rc = nvm_set_data(&s_st_nvm); 											// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_accept(void)
 * @brief
 * see fw_update.h function declaration
 * @return
 */
int32_t	fw_update_accept(void)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;
	int8_t otp_status;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm); 											// fetch nvm data from flash
	if (rc != NVM_RC_OK)											// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	if (s_st_nvm.data.sw_update.state != FW_UPDATE_STATE_TRIAL)			// is it a valid global state transition?
	{
		rc = FW_UPDATE_RC_ACCEPT_OPCODE_BAD_STATE;
		goto exit_func;
	}

	p_set_primary_slot_functional(); 									// set primary slot into functional and update component state into UPDATED
	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_UPDATED; 			// change global state into UPDATED

	if (s_st_nvm.data.sw_update.num_components > FW_UPDATE_MAX_COMPONENTS)
		s_st_nvm.data.sw_update.num_components = FW_UPDATE_MAX_COMPONENTS;
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++) 	// If host is not going to do fw_update_clean() post accept
	{																	// then for each of the images which are in UPDATED state we call fw_update_clean()
		p_component = &s_st_nvm.data.sw_update.components[i]; 			// get component object
		if (p_component->state == FW_UPDATE_STATE_UPDATED)
		{
#if !FW_UPDATE_POST_ACCEPT_CLEAN
			fw_update_clean(i); 										// do clean()
#endif
			if (FW_UPDATE_IMG_TYPE_SPK == i)
				rc = crypto_update_otp_version(1, 0, 0, 0, &otp_status);// set SPK security rollback counter
			else if (FW_UPDATE_IMG_TYPE_APBL == i)
				rc = crypto_update_otp_version(0, 1, 0, 0, &otp_status);// set APBL security rollback counter
			else if (FW_UPDATE_IMG_TYPE_SDK == i)
				rc = crypto_update_otp_version(0, 0, 1, 0, &otp_status);// set SDK security rollback counter
			if (rc != CRYPTO_OK)										// check rc
			{
				LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - update security rollback counter failure\n",__func__);
				rc = FW_UPDATE_RC_SPK_UPDATE_ROLLBACK_COUNTER_ERR;
				goto exit_func;
			}
		}
	}

exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 						// set failure reason
	nvm_set_data(&s_st_nvm); 											// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_reject(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param auto_reset
 * @return
 */
int32_t	fw_update_reject(uint32_t auto_reset)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(auto_reset=%d) - Enter\n",__func__, auto_reset);

	rc = nvm_get_data(&s_st_nvm); 												// fetch nvm data from flash
	if (rc != NVM_RC_OK)														// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	if (s_st_nvm.data.sw_update.state != FW_UPDATE_STATE_TRIAL)					// is it a valid global state transition?
	{
		rc = FW_UPDATE_RC_REJECT_OPCODE_BAD_STATE;
		goto exit_func;
	}

	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_REJECTED; 					// change global state into REJECTED
	if (s_st_nvm.data.sw_update.num_components > FW_UPDATE_MAX_COMPONENTS)
		s_st_nvm.data.sw_update.num_components = FW_UPDATE_MAX_COMPONENTS;
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++) 			// for rest of the components who ever in TRIAL state move into REJECTED
	{
		p_component = &s_st_nvm.data.sw_update.components[i]; 					// get component object
		if (p_component->state == FW_UPDATE_STATE_TRIAL)
		{
			p_component->state = FW_UPDATE_STATE_REJECTED; 						// set component state into REJECTED
			p_swap_slots(i); 													// SWAP primary & secondary slots
		}
	}
	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_REJECTED; 					// set global state into REJECTED

#if !FW_UPDATE_POST_REJECT_CLEAN
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++) 			// If host is not going to do fw_update_clean() post accept
	{																			// then for each of the images which are in UPDATED state we call fw_update_clean()
		p_component = &s_st_nvm.data.sw_update.components[i];					// get component object
		if (p_component->state == FW_UPDATE_STATE_REJECTED)
		{
			fw_update_clean(i); 												// do clean()
		}
	}
#endif

exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 								// set global failure reason
	nvm_set_data(&s_st_nvm); 													// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_clean(uint32_t)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @return
 */
int32_t	fw_update_clean(uint32_t image_id)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	// you expect application to call this for each of the component where previusly a request for update was made

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(image_id=%d) - Enter\n",__func__, image_id);

	rc = nvm_get_data(&s_st_nvm); 												// fetch nvm data from flash
	if (rc != NVM_RC_OK)												// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 			// get component object
	if ( (p_component->state != FW_UPDATE_STATE_FAILED) &&					// is it a valid component state transition?
		 (p_component->state != FW_UPDATE_STATE_UPDATED) &&
		 (p_component->state != FW_UPDATE_STATE_REJECTED))
	{
		rc = FW_UPDATE_RC_CLEAN_OPCODE_BAD_STATE;
		goto exit_func;
	}

#if FW_UPDATE_ERASE_ON_CLEAN
	// TODO: Need to understand how to get the size for the erase operation?
	rc = p_ers_storage_area(image_id);										// erase the storage area ...
	if (FW_UPDATE_RC_OK != rc)												// check rc
	{
		goto exit_func;
	}
#endif

	p_component->state = FW_UPDATE_STATE_READY; 							// set component state into READY
	s_st_nvm.data.sw_update.state = FW_UPDATE_STATE_READY;					// set global state into READY
	s_written_image_size_in_bytes = 0; 										// zero the written image size
	s_secondary_image_offset = 0; 											// zero secondary offset

exit_func:
	s_st_nvm.data.sw_update.failure_cause = rc; 							// set global failure reason
	nvm_set_data(&s_st_nvm); 												// write nvm data to flash

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_get_info(st_fw_update_info*)
 * @brief
 * see fw_update.h function declaration
 * @param p_st_info
 * @return
 */
int32_t	fw_update_get_info(st_fw_update_info *p_st_info)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm);											// fetch nvm data from flash
	if (rc != NVM_RC_OK)													// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	memcpy(&s_st_info.fw_version, VER_NUM, VER_NUM_SIZE_IN_BYTES);  	// set ver num
	s_st_info.write_max_num_bytes = WRITE_MAX_NUIM_BYTES; 				// set max write num bytes
	memcpy(p_st_info, &s_st_info, sizeof(st_fw_update_info)); 			// return info

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_get_state(uint32_t*)
 * @brief
 * see fw_update.h function declaration
 * @param p_state
 * @return
 */
int32_t	fw_update_get_state(uint32_t *p_state)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm);											// fetch nvm data from flash
	if (rc != NVM_RC_OK)													// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	*p_state = s_st_nvm.data.sw_update.state; 							// return global state
	p_dump_fw_update(); 												// dump fw update main info to log

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(state=0x%08X) - Exit rc=0x%08X\n",__func__, *p_state, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_get_component_state(uint32_t, uint32_t*)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @param p_state
 * @return
 */
int32_t	fw_update_get_component_state(uint32_t image_id, uint32_t *p_state)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm);											// fetch nvm data from flash
	if (rc != NVM_RC_OK)											// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 		// get component object
	*p_state = p_component->state; 										// return current global state

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(state=0x%08X) - Exit rc=0x%08X\n",__func__, *p_state, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_get_failure(uint32_t*)
 * @brief
 * see fw_update.h function declaration
 * @param p_failure
 * @return
 */
int32_t	fw_update_get_failure(uint32_t *p_failure)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm); 							// fetch nvm data from flash
	if (rc != NVM_RC_OK)							// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		goto exit_func;
	}

	*p_failure = s_st_nvm.data.sw_update.failure_cause; // return global failure

exit_func:
	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(failure_cause=0x%08X) - Exit rc=0x%08X\n",__func__, *p_failure, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_get_component_failure(uint32_t, uint32_t*)
 * @brief
 * see fw_update.h function declaration
 * @param image_id
 * @param p_failure
 * @return
 */
int32_t	fw_update_get_component_failure(uint32_t image_id, uint32_t *p_failure)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Enter\n",__func__);

	rc = nvm_get_data(&s_st_nvm); 											// fetch nvm data from flash
	if (rc != NVM_RC_OK)													// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		goto exit_func;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 			// get component object
	*p_failure = p_component->failure_cause; 								// return component failure

exit_func:
	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(failure_cause=0x%08X) - Exit rc=0x%08X\n",__func__, *p_failure, rc);
	return rc;
}

//*******************************************************************************

/**
 * @fn uint32_t fw_update_app_verify(void)
 * @brief
 * see fw_update.h function declaration
 * POST (Power On Self Test call for the Application)
 * @return FW_UPDATE_RC_OK or FW_UPDATE_RC_APP_POST_ERR
 */
__attribute__((weak)) uint32_t fw_update_app_verify(void)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(Weak Func) - Enter\n",__func__);

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn uint32_t fw_post_uart(void)
 * @brief
 * see fw_update.h function declaration
 * POST (Power On Self Test call for the Application)
 * @return FW_UPDATE_RC_OK or FW_UPDATE_RC_FW_POST_ERR
 */
__attribute__((weak)) uint32_t fw_post_uart(void)
{
	int32_t rc = FW_UPDATE_RC_OK;

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s(Weak Func) - Enter\n",__func__);

	LOG_INFO(LOG_MOD_FW_UPDATE, "%s() - Exit rc=0x%08X\n",__func__, rc);
	return rc;
}

/**
 * @fn int32_t fw_update_post(void)
 * @brief
 * Perform POST (Power On Self Test) tests for sdk and application
 * for components whom in TRIAL state
 * @return
 */
int32_t	fw_update_post(void)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	rc = nvm_get_data(&s_st_nvm); 												// fetch nvm data from flash
	if (rc != NVM_RC_OK)														// check rc
	{
		rc = FW_UPDATE_RC_GET_NVM_ERR;
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[FW_UPDATE_IMG_TYPE_SDK]; 	// get SDK component object
	if (p_component->state == FW_UPDATE_STATE_TRIAL)							// do post only for components whom in TRIAL state
	{
		rc = p_fw_post(&s_st_nvm);												// sdk post tests
		if (rc != FW_UPDATE_RC_OK) 												// check rc
		{
			return rc; 															// skip application posts tests in case sdk post has failed
		}
		rc = fw_update_app_verify(); 											// application post tests
	}

	return rc;
}

/**
 * @brief CRC calculate on a block of data. can be used for accumulate calculation on multiple data chunks.
 *
 * @param crc		the current value to accumulate with
 * @param size		data chunk size in bytes
 * @param c			pointer to data chunk
 */
static uint32_t p_calc_crc(uint32_t crc, uint16_t size, uint8_t *p_buf)
{
	int i;

	crc ^= 0xFFFFFFFF;
	for(i = 0; i < size ; i++)
	{
		crc ^= p_buf[i]; 	// XOR the next byte with the current CRC value
		for (int j = 0; j < 8; ++j)
		{
			if (crc & 1)
				crc = (crc >> 1) ^ FW_UPDATE_CRC32_POLY;
			else
				crc >>= 1;
		}
	}
	return crc ^ 0xFFFFFFFF; // Final XOR operation
}

/**
 * @fn int32_t p_fw_update_dependency_check(void)
 * @brief
 *
 * @return
 */
static int32_t p_dependency_check(void)
{
	int32_t rc = FW_UPDATE_RC_OK;

	/*
	 * Here are a suggested dependency checks:
	 * 1. compare written file size with the given file size at Start opcode
	 * 2. 1st word of the Flash Attributes consists of a valid Magic Number (0x5BB00055)
	 * 3. 1st word of the updated image consists of Boot API Sync word (5B5A33XX)
	 * 4. other ...
	 *
	 * in case of an error change rc into FW_UPDATE_RC_DEPENDENCY_CHECK_ERR
	 */

	return rc;
}

#if FW_UPDATE_ERASE_ON_CLEAN
/**
 * @fn int32_t p_fw_update_ers_storage_area(void)
 * @brief
 *
 * @return
 */
static int32_t p_ers_storage_area(uint32_t image_id)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;
	st_nvm_image_slot *p_slot_primary;
	st_nvm_image_slot *p_slot_secondary;
	
	rc = p_get_nvm(&s_st_nvm); 																				// fetch nvm data from flash
	if (rc != FW_UPDATE_RC_OK)																				// check rc
	{
		return rc;
	}

	p_component = &s_st_nvm.data.sw_update.components[image_id]; 											// get component object
	p_slot_primary = &p_component->slots[p_component->primary_slot]; 										// get primary slot object
	p_slot_secondary = &p_component->slots[p_component->secondary_slot]; 									// get secondary slot object
	if (p_slot_secondary->slot_address == p_slot_primary->slot_address) 									// protect from erasing the running image (in case primary offset is equal to secondary offset)
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - primary slot address (0x%08X) equals to secondary slot address (0x%08X)\n", __func__, p_slot_primary->slot_address, p_slot_secondary->slot_address);
		rc = FW_UPDATE_RC_ERS_STORAGE_ERR;
		return rc;
	}

	s_secondary_image_offset = p_slot_secondary->slot_address; 												// set secondary offset
	rc = p_xspi_flash->aux.set_rw_sectors((s_secondary_image_offset / FW_UPDATE_SECTOR_SIZE_IN_BYTES), 1); 	// mark sector on the flash as RW
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - mark sector as RW failure\n", __func__);
		rc = FW_UPDATE_RC_ERS_STORAGE_ERR;
		goto exit_func;
	}

	cache_disable(CACHE_TYPE_DATA);																			// disable cache to allow xSPI STIG mode
	rc = p_xspi_flash->aux.erase_sector_blocking(s_secondary_image_offset);									// erase the sector
	cache_enable(CACHE_TYPE_DATA);																			// re-enable cache
	if (rc != ARM_DRIVER_OK) 																				// check rc
	{
		LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - sector erase failure\n", __func__);
		rc = FW_UPDATE_RC_ERS_STORAGE_ERR;
		goto exit_func;
	}

exit_func:
	return rc;
}
#endif

/**
 * @fn void p_update_secondary_info(uint32_t)
 * @brief
 *
 * @param image_id
 */
static void p_update_secondary_info(uint32_t image_id)
{
	st_nvm_fw_update_component *p_component = &s_st_nvm.data.sw_update.components[image_id];
	st_nvm_image_slot *p_secondary_slot = &p_component->slots[p_component->secondary_slot];

	if (p_component->num_slots > FW_UPDATE_MAX_SLOTS)
		p_component->num_slots = FW_UPDATE_MAX_SLOTS;
	if (p_component->num_slots > 1)
	{
		if (p_component->primary_slot == 0)
		{
			p_component->secondary_slot = 1;
		}
		else
		{
			p_component->secondary_slot = 0;
		}
	}
	else
	{
		p_component->secondary_slot = 0;
	}

	p_secondary_slot->image_is_bootable = FW_UPDATE_IMG_NOT_BOOTABLE;
	p_secondary_slot->image_is_functional = FW_UPDATE_IMG_NOT_FUNCTIONAL;
}

/**
 * @fn void p_swap_slots(uint32_t)
 * @brief
 *
 * @param image_id
 */
static void p_swap_slots(uint32_t image_id)
{
	st_nvm_fw_update_component *p_component = &s_st_nvm.data.sw_update.components[image_id];

	uint32_t tmp_slot = p_component->primary_slot;
	p_component->primary_slot = p_component->secondary_slot;
	p_component->secondary_slot = tmp_slot;
}

/**
 * @fn void p_set_primary_slot_functional(void)
 * @brief
 *
 */
static void p_set_primary_slot_functional(void)
{
	st_nvm_fw_update_component *p_component;
	st_nvm_image_slot *p_slot;

	for (int i = 0; i < FW_UPDATE_MAX_COMPONENTS; i++)
	{
		if ((i == FW_UPDATE_IMG_TYPE_SDK) || (i == FW_UPDATE_IMG_TYPE_MODEL) || (i == FW_UPDATE_IMG_TYPE_SPK) || (i == FW_UPDATE_IMG_TYPE_APBL))
		{
			p_component = &s_st_nvm.data.sw_update.components[i];
			p_slot = &p_component->slots[p_component->primary_slot];
			if (p_component->state == FW_UPDATE_STATE_TRIAL)
			{
				p_component->state = FW_UPDATE_STATE_UPDATED; 				// change components state into UPDATED
				if ((p_slot->image_is_bootable == FW_UPDATE_IMG_BOOTABLE) &&
					(p_slot->image_is_functional == FW_UPDATE_IMG_NOT_FUNCTIONAL))
				{
					p_slot->image_is_functional = FW_UPDATE_IMG_FUNCTIONAL;
				}
				/*
				 * Note:
				 * Already in install() primary & secondary are swapped.
				 * At this stage, both should be bootable & functional.
				 */
			}
		}
		else if (i == FW_UPDATE_IMG_TYPE_APP)
		{
			// TBD
		}
	}
}

/**
 * @fn void p_dump_fw_update(void)
 * @brief
 *
 */
static void p_dump_fw_update(void)
{
	LOG_DEBUG(LOG_MOD_FW_UPDATE, "state=%s\n", state_lookup_tbl[s_st_nvm.data.sw_update.state]);
	LOG_DEBUG(LOG_MOD_FW_UPDATE, "reset_cause=0x%08X\n", s_st_nvm.data.sw_update.reset_cause);
	LOG_DEBUG(LOG_MOD_FW_UPDATE, "failure_cause=0x%08X\n", s_st_nvm.data.sw_update.failure_cause);
	LOG_DEBUG(LOG_MOD_FW_UPDATE, "num_components=0x%08X\n", s_st_nvm.data.sw_update.num_components);
	if (s_st_nvm.data.sw_update.num_components > FW_UPDATE_MAX_COMPONENTS)
		s_st_nvm.data.sw_update.num_components = FW_UPDATE_MAX_COMPONENTS;
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++)
	{
		vTaskDelay(50);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "component[%s]:\n", image_type_lookup_tbl[i]);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tstate=%s\n", state_lookup_tbl[s_st_nvm.data.sw_update.components[i].state]);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tfailure_cause=0x%08X\n", s_st_nvm.data.sw_update.components[i].failure_cause);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tmax_size=0x%08X\n", s_st_nvm.data.sw_update.components[i].max_size);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tnum_slots=0x%08X\n", s_st_nvm.data.sw_update.components[i].num_slots);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tprimary_slot=0x%08X\n", s_st_nvm.data.sw_update.components[i].primary_slot);
		LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tsecondary_slot=0x%08X\n", s_st_nvm.data.sw_update.components[i].secondary_slot);
		if (s_st_nvm.data.sw_update.components[i].num_slots > FW_UPDATE_MAX_SLOTS)
			s_st_nvm.data.sw_update.components[i].num_slots = FW_UPDATE_MAX_SLOTS;
		for (int j = 0; j < s_st_nvm.data.sw_update.components[i].num_slots; j++)
		{
			vTaskDelay(50);
			LOG_DEBUG(LOG_MOD_FW_UPDATE, "\tslot[0x%08X]:\n", j);
			LOG_DEBUG(LOG_MOD_FW_UPDATE, "\t\tslot_address=0x%08X\n", s_st_nvm.data.sw_update.components[i].slots[j].slot_address);
			LOG_DEBUG(LOG_MOD_FW_UPDATE, "\t\timage_is_bootable=0x%08X\n", s_st_nvm.data.sw_update.components[i].slots[j].image_is_bootable);
			LOG_DEBUG(LOG_MOD_FW_UPDATE, "\t\timage_is_functional=0x%08X\n", s_st_nvm.data.sw_update.components[i].slots[j].image_is_functional);
		}
	}
}

/**
 * @fn void_t p_cancel(uint32_t, st_nvm_fw*)
 * @brief
 *
 * @param image_id
 * @param p_st_nvm
 * @return
 */
static void p_cancel(uint32_t image_id, st_nvm_fw *p_st_nvm)
{
	st_nvm_fw_update_component *p_component;

	p_component = &p_st_nvm->data.sw_update.components[image_id]; 						// get component object
	if (p_component->state == FW_UPDATE_STATE_WRITING) 									// is it a valid component state?
	{
		p_component->state = FW_UPDATE_STATE_FAILED; 									// set component state into FAILED
	}
	if (p_st_nvm->data.sw_update.state == FW_UPDATE_STATE_WRITING) 						// is global state WRITING?
	{
		if (p_st_nvm->data.sw_update.num_components > FW_UPDATE_MAX_COMPONENTS)
			p_st_nvm->data.sw_update.num_components = FW_UPDATE_MAX_COMPONENTS;
		for (int i = 0; i < p_st_nvm->data.sw_update.num_components; i++) 				// for rest of the components who ever in CANDIDTAE state move into FAILED
		{
			p_component = &p_st_nvm->data.sw_update.components[i];						// get component object
			if (p_component->state == FW_UPDATE_STATE_CANDIATE)
			{
				p_component->state = FW_UPDATE_STATE_FAILED;							// set component state into FAILED
			}
		}
	}
	p_st_nvm->data.sw_update.state = FW_UPDATE_STATE_FAILED; 							// set global state into FAILED
}

/**
 * @fn int32_t p_fw_post(void)
 * @brief
 * perform sdk different POST test (NVM test and other test
 * according to fw_update_cfg.h compilation flags).
 * @return
 */
static int32_t p_fw_post(st_nvm_fw *p_st_nvm)
{
	int32_t rc = FW_UPDATE_RC_OK;

	rc = p_fw_post_nvm(p_st_nvm); 	// POST NVM test
	if (rc != FW_UPDATE_RC_OK)		// check rc
	{
		goto exit_func;
	}
#if FW_UPDATE_SDK_POST_UART
	rc = fw_post_uart(); 			// weak function for POST UART test
	if (rc != FW_UPDATE_RC_OK)		// check rc
	{
		goto exit_func;
	}
#endif

exit_func:
	if (rc != FW_UPDATE_RC_OK)		// in case POST test has failed, move fw update into FAILED state
	{
		p_handle_fw_post_failure(p_st_nvm);
	}

	return rc;
}

/**
 * @fn int32_t p_fw_post_nvm(void)
 * @brief
 * Perform NVM POST test for fw update sdk component.
 * The test conduct from read, erase and write to flash.
 * crc value is calculating on the nvm data, then nvm is being written to flash and read back.
 * crc is re-calculated and then we compare the crc values.
 * @return
 */
static int32_t p_fw_post_nvm(st_nvm_fw *p_st_nvm)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;
	uint32_t crc32_val_1 = 0, crc32_val_2 = 0;

	p_component = &p_st_nvm->data.sw_update.components[FW_UPDATE_IMG_TYPE_SDK]; 	// get component object
	if (p_component->state == FW_UPDATE_STATE_TRIAL)								// do post only for components whom in TRIAL state
	{
		p_st_nvm->crc32 = crc32_val_1 = p_calc_crc(	FW_UPDATE_CRC32_START_VAL,		// calculating crc for nvm data
													sizeof(p_st_nvm->data),
													(uint8_t *)&p_st_nvm->data);
		rc = nvm_set_data(p_st_nvm); 												// write nvm data to flash
		if (rc != FW_UPDATE_RC_OK)													// check rc
		{
			rc = FW_UPDATE_RC_SET_NVM_ERR;
			return rc;
		}
		rc = nvm_get_data(p_st_nvm); 												// fetch nvm data from flash
		if (rc != NVM_RC_OK)														// check rc
		{
			rc = FW_UPDATE_RC_GET_NVM_ERR;
			return rc;
		}
		crc32_val_2 = p_calc_crc(	FW_UPDATE_CRC32_START_VAL,						// calculating crc for nvm data
									sizeof(p_st_nvm->data),
									(uint8_t *)&p_st_nvm->data);
		if (crc32_val_1 != crc32_val_2)												// compare calculated crc vs. data from flash
		{
			rc = FW_UPDATE_RC_FW_POST_ERR;
			return rc;
		}
	}

	return rc;
}

/**
 * @fn int32_t p_handle_fw_post_failure(void)
 * @brief
 *
 * @return
 */
static int32_t p_handle_fw_post_failure(st_nvm_fw *p_st_nvm)
{
	int32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw_update_component *p_component;

	LOG_ERROR(LOG_MOD_FW_UPDATE, "%s() - SDK POST failure\n", __func__);

	p_st_nvm->data.sw_update.state = FW_UPDATE_STATE_FAILED; 			// set global state into FAILED
	p_st_nvm->data.sw_update.failure_cause = FW_UPDATE_RC_FW_POST_ERR; 	// set global failure cause
	for (int i = 0; i < s_st_nvm.data.sw_update.num_components; i++) 	// for rest of the components who ever in CANDIDTAE state move into FAILED
	{
		p_component = &p_st_nvm->data.sw_update.components[i];			// get component object
		if (p_component->state == FW_UPDATE_STATE_TRIAL) 				// is it a valid component state?
		{
			p_component->state = FW_UPDATE_STATE_FAILED; 				// set component state into FAILED
			p_component->failure_cause = FW_UPDATE_RC_FW_POST_ERR; 		// set component failure cause
			if (p_component->num_slots > 1) 							// swap between primary & secondary slots (only if we have more than one slot)
			{
				p_swap_slots(i); 										// SWAP primary & secondary slots
			}
		}
	}
	rc = nvm_set_data(p_st_nvm);										// write nvm data to flash
	if (NVM_RC_OK != rc)
	{
		rc = FW_UPDATE_RC_SET_NVM_ERR;
	}

	return rc;
}
