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
 * @file	fvf_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "fvf_sense.h"
#include "hw_reg_macro.h"
#include "lps_lpsense_registers.h"


/****************************************
 * LP_SENSE_FVF_STATUS1	REGISTER
 * Frame Validation and Formatting Status
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_STATUS1
 * 			Frame Validation and Formatting Status
 *
 * @param	p_status out 
 *
 */
void img_sense_fvf_status1_get(uint32_t	*p_status)
{
	*p_status =  hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_FVF_STATUS1_OFFSET);
}

/**
 * @brief	LP_SENSE_FVF_STATUS1
 *
 * 			Clear all status bit
 *
 * @return	none
 */
void img_sense_fvf_status1_clear_all(void)
{
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS +LPS_LPSENSE_LP_SENSE_FVF_STATUS1_OFFSET), 0xFFFFFFFF);
}

/****************************************
 * LP_SENSE_FVF_CFG0	REGISTER
 ***************************************/
/**
 * @brief	FVF - LP_SENSE_FVF_CFG0
 *
 * @details Frame Validation and Monitoring Configuration 0
 *
 * @param
 *
 * @return
 */
static void img_sense_fvf_cfg0_set(st_image_sense_fvf_cfg0 *p_imgsense_fvf_cfg0)
{
	// Disable FVF before configure
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, FVF_ENABLE, 0x0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, FVF_FRAME_WIDTH,p_imgsense_fvf_cfg0->frame_width);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, FVF_FRAME_HEIGHT,p_imgsense_fvf_cfg0->frame_height);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, IGNORE_LINE_CTL, p_imgsense_fvf_cfg0->ignore_line_ctl);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, FRAME_COUNTERS_EN, p_imgsense_fvf_cfg0->frame_counters_en);
}

/**
 * @brief	FVF - LP_SENSE_FVF_CFG0
 *
 * @details enable module, 0x1 enable
 *
 * @param enable true to enable module
 *
 * @return
 */
void img_sense_fvf_enable(uint8_t enable)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF0, FVF_ENABLE, enable);
}

/****************************************
 * LP_SENSE_FVF_CFG1	REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_CFG1
 *
 * @details Frame Validation and Formatting Configuration 1
 *
 * @param
 *
 * @return
 */
static void img_sense_fvf_cfg1_set(st_image_sense_fvf_cfg1 *p_imgsense_fvf_cfg1)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF1, MIN_FRAME_GAP, p_imgsense_fvf_cfg1->min_frame_gap);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF1, MIN_LINE_GAP, p_imgsense_fvf_cfg1->min_line_gap);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF1, HALT_EN, p_imgsense_fvf_cfg1->halt_en);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF1, HALT_PERIOD, p_imgsense_fvf_cfg1->halt_period);
}

/****************************************
 * LP_SENSE_FVF_MAX_FRM_CFG	REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_MAX_FRM_CFG
 *
 * @details Frame Validity Max Frame Duration Configuration
 *
 * @param
 * @return
 */
static void img_sense_fvf_max_frm_cfg_set(st_image_sense_fvf_max_cfg *p_imgsense_fvf_max_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF_MAX_FRM, MAX_FRAME_DURATION_EN, p_imgsense_fvf_max_cfg->max_frame_duration_en);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF_MAX_FRM, MAX_FRAME_DURATION_VALUE, p_imgsense_fvf_max_cfg->max_frame_duration_value);
}

/****************************************
 * LP_SENSE_FVF_CNT_CLEAR	REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_CNT_CLEAR
 *
 * @details clear frame counters
 *
 * @param	none
 *
 * @return  none
 */
int32_t img_sense_fvf_cnt_clear_count(void)
{
	return HAL_STATUS_OK;
}

/****************************************
 * LP_SENSE_FVF_STATUS	REGISTER
 ***************************************/
/**
 * @brief	 LP_SENSE_FVF_STATUS
 *
 * @details  Frame Validation and Formatting Status
 * 		FVF state
 * 			0 - Stopped
 * 			1 - Waiting for next frame
 * 			2 - Processing current frame
 *
 * @param
 *
 * @return
 */
int32_t img_sense_fvf_status_get(en_lp_sense_module_state *p_status)
{
	return HAL_STATUS_OK;
}

/****************************************
 * LP_SENSE_FVF_COUNT REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_COUNT
 *
 * @details  Get count Values of Counter register
 *
 * @param	p_image_sense_fvf_count out
 *
 */
void img_sense_fvf_count(st_image_sense_fvf_count *p_image_sense_fvf_count)
{
	p_image_sense_fvf_count->frame_count = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF_COUNT,  FRAME_COUNT);
	p_image_sense_fvf_count->processed_frame_count = p_image_sense_fvf_count->frame_count = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FVF_COUNT,  PROCESSED_FRAME_COUNT);
}

/**
 * @brief	Configure FVF Block
 *
 * @details
 *
 * @param	st_image_sense_fvf_config
 *
 * @return
 */
void img_sense_fvf_configure(st_image_sense_fvf_config *p_image_sense_fvf_config)
{
	//LP_SENSE_FVF_INT_EN_CFG	FVF Interrupt Enable
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_FVF_INT_EN_OFFSET),p_image_sense_fvf_config->imgsense_fvf_int_cfg);

	img_sense_fvf_cfg0_set(&p_image_sense_fvf_config->imgsense_fvf_cfg0);
	img_sense_fvf_cfg1_set(&p_image_sense_fvf_config->imgsense_fvf_cfg1);
	img_sense_fvf_max_frm_cfg_set(&p_image_sense_fvf_config->imgsense_fvf_max_cfg);
}

