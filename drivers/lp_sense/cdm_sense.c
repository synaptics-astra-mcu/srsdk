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
 * @file	cdm_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "string.h"
#include "hw_reg_macro.h"
#include "lps_lpsense_registers.h"
#include "sense_error_codes.h"
#include "logger.h"
#include "cdm_sense.h"
#include "lp_sense.h"

#define CDM_LOW_THRESH           					(0x0A)
#define CDM_HIGH_THRESH          					(0xF5)

#define LPS_MEM_BASE_ADDRESS						MEMMAP_LPS_MEM_BASE_ADDRESS
#define LPS_MEM_CDM_MEM_ADDR_OFFSET					0x78000
#define LPS_MEM_BLOCK_3_ADDRESS                     (LPS_MEM_BASE_ADDRESS + LPS_MEM_CDM_MEM_ADDR_OFFSET)

/**
 * @brief
 *
 *
 * @details
 *
 * @param
 *
 * @return
 */
int32_t img_sense_cdm_configure(st_image_sense_cdm_cfg *p_image_sense_cdm_config, void* p_cdm_threshold_buffer, uint32_t cdm_threshold_buffer_size)
{
	uint32_t lps_int_cfg;
	uint32_t reg_val;

	//Configuration can be applied only when module is disabled
	img_sense_cdm_enable(LP_SENSE_DISABLE);

	//LP_SENSE_CDM_CFG
	reg_val = p_image_sense_cdm_config->frame_width << LPS_LPSENSE_LP_SENSE_CDM__FRAME_WIDTH_POS;
	reg_val |= p_image_sense_cdm_config->frame_height << LPS_LPSENSE_LP_SENSE_CDM__FRAME_HEIGHT_POS;
	reg_val |= p_image_sense_cdm_config->bypass_erosion << LPS_LPSENSE_LP_SENSE_CDM__BYPASS_EROSION_POS;
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_OFFSET, reg_val);

	//LP_SENSE_CDM_HOT_PIX_DETECT_CFG
	reg_val = p_image_sense_cdm_config->min_dist << LPS_LPSENSE_LP_SENSE_CDM_HOT_PIX_DETECT__MIN_DIST_POS;
	reg_val |= p_image_sense_cdm_config->reactance << LPS_LPSENSE_LP_SENSE_CDM_HOT_PIX_DETECT__REACTANCE_POS;
	reg_val |= p_image_sense_cdm_config->relaxation << LPS_LPSENSE_LP_SENSE_CDM_HOT_PIX_DETECT__RELAXATION_POS;
	reg_val |= p_image_sense_cdm_config->tolerance << LPS_LPSENSE_LP_SENSE_CDM_HOT_PIX_DETECT__TOLERANCE_POS;
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_HOT_PIX_DETECT_OFFSET, reg_val);

	//LP_SENSE_CDM_THRESH_CFG0
	reg_val = p_image_sense_cdm_config->erose_thresh << LPS_LPSENSE_LP_SENSE_CDM_THRESH0__EROSE_THRESH_POS;
	reg_val |= p_image_sense_cdm_config->hot_pix_thresh << LPS_LPSENSE_LP_SENSE_CDM_THRESH0__HOT_PIX_THRESH_POS;
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_CDM_THRESH0_OFFSET, reg_val);

	//LP_SENSE_CDM_THRESH_CFG1
	reg_val = p_image_sense_cdm_config->num_hot_pix_bin_x_thresh << LPS_LPSENSE_LP_SENSE_CDM_THRESH1__NUM_HOT_PIX_BIN_X_THRESH_POS;
	reg_val |= p_image_sense_cdm_config->num_hot_pix_bin_y_thresh << LPS_LPSENSE_LP_SENSE_CDM_THRESH1__NUM_HOT_PIX_BIN_Y_THRESH_POS;
	reg_val |= p_image_sense_cdm_config->consec_hot_bins_x << LPS_LPSENSE_LP_SENSE_CDM_THRESH1__CONSEC_HOT_BINS_X_POS;
	reg_val |= p_image_sense_cdm_config->consec_hot_bins_y << LPS_LPSENSE_LP_SENSE_CDM_THRESH1__CONSEC_HOT_BINS_Y_POS;
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_THRESH1_OFFSET, reg_val);

	//add CDM interrupt
	img_sense_lps_int_get(&lps_int_cfg);
	lps_int_cfg |= IMAGE_CHANGE_DETECTED_INT_EN;
	img_sense_lps_int_set(lps_int_cfg);

	//initialize CDM threshold buffer
	if(cdm_threshold_buffer_size > LPS_MEM_BLOCK_3_SIZE)
		return HAL_SENSE_ERROR_INPUT_CDM_THLD_BUF_TOO_BIG;
	if(cdm_threshold_buffer_size != 0)
	{
		memcpy((void*)LPS_MEM_BLOCK_3_ADDRESS, p_cdm_threshold_buffer, cdm_threshold_buffer_size);
	}
	else
	{
		//initialize with defaults
		uint8_t *p_cdm_threshold;
		uint32_t i;
		p_cdm_threshold= (uint8_t*)(LPS_MEM_BLOCK_3_ADDRESS);

		for(i=0; i<(p_image_sense_cdm_config->frame_width*p_image_sense_cdm_config->frame_height); i++)
		{
			//low threshold
			*p_cdm_threshold = CDM_LOW_THRESH;
			p_cdm_threshold++;

			//high threshold
			*p_cdm_threshold = CDM_HIGH_THRESH;
			p_cdm_threshold++;
		}
	}

	if(p_image_sense_cdm_config->cdm_enable == LP_SENSE_ENABLE)
		img_sense_cdm_enable(LP_SENSE_ENABLE);

	return HAL_STATUS_OK;
}

/**
 * @brief
 *
 * @return	none
 */
int32_t img_sense_cdm_get_status(st_image_sense_cdm_status *p_image_sense_cdm_status)
{
	uint32_t val;
	p_image_sense_cdm_status->num_of_hotpix	= hw_reg_read(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_HOTPIX_CNT_OFFSET) & LPS_LPSENSE_LP_SENSE_CDM_HOTPIX_CNT__NUM_OF_HOTPIX_MASK;
	p_image_sense_cdm_status->num_of_eros_hotpix = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_EROS_HOTPIX_CNT_OFFSET) & LPS_LPSENSE_LP_SENSE_CDM_EROS_HOTPIX_CNT__NUM_OF_EROS_HOTPIX_MASK;
	p_image_sense_cdm_status->u_cdm_status.cdm_status_val = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_CDM_STATUS_OFFSET);

	val = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS+LPS_LPSENSE_LP_SENSE_LPS_STATUS_OFFSET);
	p_image_sense_cdm_status->lps_status_cdm_conversion_done_stat = (val & LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK)>>LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_POS;
	p_image_sense_cdm_status->lps_status_image_change_detected_stat = (val & LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_MASK)>>LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_POS;

	return HAL_STATUS_OK;
}

int32_t img_sense_cdm_enable(uint8_t enable)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_CDM, CDM_ENABLE, enable);
	return HAL_STATUS_OK;
}

/**
 * @brief	Init CDM threshold
 *
 * @return	none
 */
void img_sense_cdm_thresh_init(int32_t height, int32_t width)
{
	// initialize with defaults
	uint8_t *p_cdm_threshold;
	uint32_t i;

	LOG_INFO(LOG_MOD_LP_SENSE, ">>> Starting threshold configuration...\n");
	p_cdm_threshold= (uint8_t*)(LPS_MEM_BLOCK_3_ADDRESS);

	for (i = 0; i < (height * width); i++)
	{
		// low threshold
		*p_cdm_threshold = CDM_LOW_THRESH;
		p_cdm_threshold++;

		//high threshold
		*p_cdm_threshold = CDM_HIGH_THRESH;
		p_cdm_threshold++;
	}
	LOG_INFO(LOG_MOD_LP_SENSE, "Threshold configuration done <<<\n");
}
