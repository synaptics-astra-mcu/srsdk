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
 * @file	image_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "image_sense.h"
#include "logger.h"

/****************************************
 * Frame Conversion
 *
 * LP_SENSE_FC_GEN_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_FC_GEN_CFG
 *
 * @details Frame Conversion General Configuration
 *
 * @param
 *
 * @return
 */
void img_sense_fc_gen_cfg(st_image_sense_fc_gen_cfg *p_image_sense_fc_gen_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_GEN, FC_ENABLE, 0x0); // TODO: check if must be disabled ?????
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_GEN, SINGLE_SHOT_MODE_EN, p_image_sense_fc_gen_cfg->single_shot_en);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_GEN, FRAME_WIDTH, p_image_sense_fc_gen_cfg->frame_width);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_GEN, FRAME_HEIGHT, p_image_sense_fc_gen_cfg->frame_heigth);
}

// LP_SENSE_ENABLE  enable //    LP_SENSE_DISABLE disable
void img_sense_fc_gen_enable(uint8_t enable)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_GEN, FC_ENABLE, enable);
}

/****************************************
 * LP_SENSE_FC_PRE_PROC_CFG REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FC_PRE_PROC_CFG
 *
 * @details Pre-Processing Configuration
 *
 * @param
 *
 * @return
 */
void  img_sense_pre_proc_cfg(st_image_sense_pre_proc_cfg *p_image_sense_pre_proc_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_PRE_PROC, FRAME_DROP_RATIO, p_image_sense_pre_proc_cfg->frame_drop_ratio);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_PRE_PROC, WINDOW_EN, p_image_sense_pre_proc_cfg->window_en);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_PRE_PROC, WIN_START_H, p_image_sense_pre_proc_cfg->win_start_h);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_PRE_PROC, WIN_START_V, p_image_sense_pre_proc_cfg->win_start_v);
}


/****************************************
 *	LP_SENSE_FC_STATUS
 ***************************************/
/**
 * @brief	LP_SENSE_FC_STATUS
 *
 * @details Frame Conversion Status
 *
 *
 * @param	none
 *
 * @return
 */
void img_sense_fc_status_get(en_lp_sense_module_state *p_status)
{
	(*p_status) = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_FC_STATUS_OFFSET);
}


/****************************************
* Demosaicing Configuration
*
* LP_SENSE_FC_DEMOSAIC_CFG
***************************************/
/**
* @brief	LP_SENSE_FC_DEMOSAIC_CFG
*
* @details Enable Demosaic Operation
* 			0 - Demosaic is disabled
* 			1 - Demosaic is Enabled
*
* 			Demosaic mode of operation
* 			0 - Bypass Mode: Input RAW8 to output R
* 			1 - BGbGrR Bayer pattern mode
* 			2 - GbBRGr Bayer pattern mode
* 			3 - GrRBGb Bayer pattern mode
* 			4 - RGrGbB Bayer pattern mode
*
* @param
*
* @return
*/
void img_sense_demosaic_cfg(st_image_sense_demosaic_cfg *p_image_sense_demosaic_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_DEMOSAIC, DEMOSAIC_ENABLE, p_image_sense_demosaic_cfg->enable);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_DEMOSAIC, DEMOSAIC_MODE, p_image_sense_demosaic_cfg->mode);
}


/****************************************
 * White Balance Configuration
 *
 * LP_SENSE_FC_WB_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_FC_WB_CFG
 *
 * @details Enable white balancing Operation
 *
 * @param
 *
 * @return
 */
void img_sense_white_bl_cfg(st_image_sense_wb_cfg *p_image_sense_wb_cfg, un_image_sense_wb_man_exp_cfg *p_image_sense_wb_man_exp_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_WB, WB_EN, LP_SENSE_DISABLE);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_WB, WB_MODE, p_image_sense_wb_cfg->mode);
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_FC_WB_MAN_EXP_OFFSET), p_image_sense_wb_man_exp_cfg->man_exp);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_WB, WB_EN, p_image_sense_wb_cfg->enable);
}


/****************************************
 * RGB to YUV Configuration
 *
 * LP_SENSE_FC_RGB2YUV_CFG
 ***************************************/
/**
 * @brief  	LP_SENSE_FC_RGB2YUV_CFG
 *
 * @details RGB to YUV Configuration
 */
void img_sense_rgb2yuv_cfg(st_image_sense_rgb2yuv_cfg *p_image_sense_rgb2yuv_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_RGB2YUV , RGB2YUV_AVG_ON, p_image_sense_rgb2yuv_cfg->rgb2yuv_avg_on);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_RGB2YUV , RGB2YUV_OUT0_MODE, p_image_sense_rgb2yuv_cfg->rgb2yuv_out0_mode);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_RGB2YUV , RGB2YUV_OUT1_MODE, p_image_sense_rgb2yuv_cfg->rgb2yuv_out1_mode);
}



/****************************************
 * 	LP_SENSE_STAT_CFG
 *
 * Statistics Configuration
 ***************************************/
/**
 * @brief  	Statistics enable/disable
 */
void img_sense_statistics_enable(en_lp_sense_enable enable)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT , STATISTICS_ENABLE, enable);
}

/**
 * @brief  	Statistics module configuration
 */
void img_sense_statistics_config(st_image_sense_statistics_cfg* p_statistics_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT, STATISTICS_FRAME_TYPE, p_statistics_cfg->statistics_frame_type);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT, AVG_MANTISSA, p_statistics_cfg->avg_mantissa);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT, AVG_EXPONENT, p_statistics_cfg->avg_exponent);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH0, STATISTICSS_THRESH_LOW_00, p_statistics_cfg->statistics_thresh_low_00);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH0, STATISTICSS_THRESH_HIGH_00, p_statistics_cfg->statistics_thresh_high_00);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH0, STATISTICSS_THRESH_LOW_01, p_statistics_cfg->statistics_thresh_low_01);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH0, STATISTICSS_THRESH_HIGH_01, p_statistics_cfg->statistics_thresh_high_01);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH1, STATISTICSS_THRESH_LOW_10, p_statistics_cfg->statistics_thresh_low_10);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH1, STATISTICSS_THRESH_HIGH_10, p_statistics_cfg->statistics_thresh_high_10);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH1, STATISTICSS_THRESH_LOW_11, p_statistics_cfg->statistics_thresh_low_11);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH1, STATISTICSS_THRESH_HIGH_11, p_statistics_cfg->statistics_thresh_high_11);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH2, STATISTICSS_THRESH_LOW_C, p_statistics_cfg->statistics_thresh_low_c);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_THRESH2, STATISTICSS_THRESH_HIGH_C, p_statistics_cfg->statistics_thresh_high_c);
}

/**
 * @brief  	Statistics  - get status info
 */
void img_sense_statistics_status_get(st_image_sense_statistics_status* p_statistics_status)
{
	p_statistics_status->statistics_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS0, STATISTICS_STATE);
	p_statistics_status->storage_read_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS0, STORAGE_READ_STATE);
	p_statistics_status->above_range_00_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, ABOVE_RANGE_00_STATE);
	p_statistics_status->below_range_00_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, BELOW_RANGE_00_STATE);
	p_statistics_status->above_range_01_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, ABOVE_RANGE_01_STATE);
	p_statistics_status->below_range_01_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, BELOW_RANGE_01_STATE);
	p_statistics_status->above_range_10_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, ABOVE_RANGE_10_STATE);
	p_statistics_status->below_range_10_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, BELOW_RANGE_10_STATE);
	p_statistics_status->above_range_11_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, ABOVE_RANGE_11_STATE);
	p_statistics_status->below_range_11_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, BELOW_RANGE_11_STATE);
	p_statistics_status->above_range_c_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, ABOVE_RANGE_C_STATE);
	p_statistics_status->below_range_c_state = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT_STATUS1, BELOW_RANGE_C_STATE);
}

/**
 * @brief  	Statistics  - get pointer to the data structure containing histograms and averages
 */
st_image_sense_statistics_memory* img_sense_statistics_get_data(void)
{
	return ((st_image_sense_statistics_memory*)(MEMMAP_LPS_STATISTICS_BASE_ADDRESS));
}

void img_sense_statistics_print(void)
{
	uint32_t i;
	uint32_t statistics_module_status;
	st_image_sense_statistics_status statistics_status;
	st_image_sense_statistics_memory *p_statistics;

	statistics_module_status = HW_REG_FIELD_READ(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_STAT , STATISTICS_ENABLE);
	if(statistics_module_status == LP_SENSE_ENABLE)
		img_sense_statistics_enable(LP_SENSE_DISABLE);

	img_sense_statistics_status_get(&statistics_status);
	if (statistics_status.storage_read_state == 0)
	{
		LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Statistics Storage is not available for reading ?????????????????????????????\n");
		//write back the Statistics module status
		img_sense_statistics_enable(statistics_module_status);
		return;
	}

	p_statistics = img_sense_statistics_get_data();


/*	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Statistics =====================================================\n");

	for(i=0; i<MAX_PIXEL_VALUE; i++)
	{
		if(p_statistics->histogram00[i].value != 0)
			LOG_DEBUG(LOG_MOD_LP_SENSE, "histogram00 %d	= %d\n", i, p_statistics->histogram00[i].value);
	}
	vTaskDelay(50);
	for(i=0; i<MAX_PIXEL_VALUE; i++)
	{
		if(p_statistics->histogram01[i].value != 0)
			LOG_DEBUG(LOG_MOD_LP_SENSE, "histogram01 %d	= %d\n", i, p_statistics->histogram01[i].value);
	}
	vTaskDelay(50);
	for(i=0; i<MAX_PIXEL_VALUE; i++)
	{
		if(p_statistics->histogram10[i].value != 0)
			LOG_DEBUG(LOG_MOD_LP_SENSE, "histogram10 %d	= %d\n", i, p_statistics->histogram10[i].value);
	}
	vTaskDelay(50);
	for(i=0; i<MAX_PIXEL_VALUE; i++)
	{
		if(p_statistics->histogram11[i].value != 0)
			LOG_DEBUG(LOG_MOD_LP_SENSE, "histogram11 %d	= %d\n", i, p_statistics->histogram11[i].value);
	}
	vTaskDelay(50);
	*/
	LOG_DEBUG(LOG_MOD_LP_SENSE, "avg00 %d	avg01 %d\n", p_statistics->avarageABC.avg00, p_statistics->avarageABC.avg01);
	LOG_DEBUG(LOG_MOD_LP_SENSE, "avg10 %d	avg11 %d\n", p_statistics->avarageABC.avg10, p_statistics->avarageABC.avg11);
	LOG_DEBUG(LOG_MOD_LP_SENSE, "avgC  %d\n", p_statistics->avarageABC.avgC);

	//write back the Statistics module status
	img_sense_statistics_enable(statistics_module_status);
}
