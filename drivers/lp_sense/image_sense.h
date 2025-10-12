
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
 * @file	image_sense.h
 *
 * @brief	Header file for Image sense block
 *
 * @details Contains low level driver for:
 *
 * 			FVF - frame validation
 * 			Pre processing
 * 			Demosaic
 * 			2*2 block
 * 			CDM
 * 			rgb2yuv
 *
 */

#ifndef _IMAGE_SENSE_H
#define _IMAGE_SENSE_H


#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "hal_common.h"
#include "lp_sense.h"


//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************


/**
 * @brief LP_SENSE_FC_GEN_CFG frame Conversion General Configuration
 */
typedef struct image_sense_fc_gen_cfg
{
	uint8_t		single_shot_en;	    ///< Single Shot Mode enable, true -  = 1 After frame processing return to idle state
	uint16_t	frame_width; 	    ///< The width of the Frame/window. 	FRAME_WIDTH must be a non-zero even number.
	uint16_t	frame_heigth; 	    ///< 	The height of the Frame/window.	FRAME_HEIGHT must be a non-zero even number.
} st_image_sense_fc_gen_cfg;

/**
 * @brief LP_SENSE_FC_PRE_PROC_CFG 		Pre-Processing Configuration
 */
typedef struct image_sense_pre_proc_cfg
{
	uint8_t		frame_drop_ratio;		///<  ratio between the original frame rate and the frame rate after frame dropping
	bool		window_en; 				///<  true = windowing enabled Enable windowing. Window dimensions are defined by FRAME_WIDTH and FRAME_HEIGHT.
	uint16_t	win_start_h;			///< The horizontal coordinate
	uint16_t	win_start_v;	        ///<  The vertical coordinate
} st_image_sense_pre_proc_cfg;

/**
 * @brief 2 x 2 Block Configuration
 */
typedef struct image_sense_fc_block_2by2_cfg
{
	uint8_t		block_2by2_out0_mode;	///< 2x2 block output 0 mode of operation
	uint8_t		block_2by2_out1_mode;	///< 2x2 block output 1 mode of operation
} st_image_sense_fc_block_2by2_cfg;

/**
 * @brief  	LP_SENSE_FC_WB_CFG LP_SENSE_FC_WB_MAN_EXP_CFG
 *
 * @details  White Balance Configuration
 */
typedef enum lp_sense_white_bl_mode
{
	LP_SENSE_WHITE_BL_MODE_BYPASS 	= 0,	///< Bypass Mode: Bypass mode. Output = Input.
	LP_SENSE_WHITE_BL_MODE_CONDUCT 	= 1,	///< Conduct white balancing
} en_lp_sense_white_bl_mode;

typedef struct image_sense_wb_cfg
{
	en_lp_sense_enable			enable;		// en_lp_sense_enable Enable white balancing Operation
	en_lp_sense_white_bl_mode	mode;		// en_lp_sense_white_bl_mode WB mode of operation
}st_image_sense_wb_cfg;

// LP_SENSE_FC_WB_MAN_EXP_CFG
typedef union image_sense_wb_man_exp_cfg{
	struct
	{
		uint32_t wb_p00_mantissa	:6;
		uint32_t wb_p00_exponent	:2;
		uint32_t wb_p01_mantissa	:6;
		uint32_t wb_p01_exponent	:2;
		uint32_t wb_p10_mantissa	:6;
		uint32_t wb_p10_exponent	:2;
		uint32_t wb_p11_mantissa	:6;
		uint32_t wb_p11_exponent	:2;
	}bit_reg;
	uint32_t man_exp;
}un_image_sense_wb_man_exp_cfg;



/**
 * @brief  	LP_SENSE_FC_DEMOSAIC_CFG
 *
 * @details  DEMOSAIC_MODE
 */
typedef enum img_sense_demosaic_mode
{
	LP_SENSE_DEMOSAIC_MODE_BYPASS = 0,	///< Bypass Mode: Input RAW8 to output R
	LP_SENSE_DEMOSAIC_MODE_BGbGrR = 1,	///< BGbGrR Bayer pattern mode
	LP_SENSE_DEMOSAIC_MODE_GbBRGr = 2,	///< GbBRGr Bayer pattern mode
	LP_SENSE_DEMOSAIC_MODE_GrRBGb = 3,	///< GrRBGb Bayer pattern mode
	LP_SENSE_DEMOSAIC_MODE_RGrGbB = 4,	///< RGrGbB Bayer pattern mode
} en_img_sense_demosaic_mode;

typedef struct image_sense_demosaic_cfg
{
	en_lp_sense_enable			enable;		// en_lp_sense_enable
	en_img_sense_demosaic_mode	mode;		// en_lp_sense_demosaic_mode
}st_image_sense_demosaic_cfg;



/**
 * @brief  	LP_SENSE_FC_RGB2YUV_CFG
 *
 * @details RGB to YUV Configuration
 */

typedef enum lp_sense_rgb2yuv_out0_mode
{
	LP_SENSE_RGB2YUV_OUT0_DISABLE 	= 0,	///< Disable output 0
	LP_SENSE_RGB2YUV_OUT0_BYPASS 	= 1,	///< Bypass Mode: Input R to output0 Y (used for monochrome)
	LP_SENSE_RGB2YUV_OUT0_YUV444 	= 2,	///<  YUV444
	LP_SENSE_RGB2YUV_OUT0_YUV422	= 3,	///< YUV422
	LP_SENSE_RGB2YUV_OUT0_YUV420 	= 4,	///< YUV420
	LP_SENSE_RGB2YUV_OUT0_YONLY 	= 5,	///< Y only output
} en_lp_sense_rgb2yuv_out0_mode;

typedef enum lp_sense_rgb2yuv_out1_mode
{
	LP_SENSE_RGB2YUV_OUT1_DISABLE 	= 0,	///< Disable output 1
	LP_SENSE_RGB2YUV_OUT1_BYPASS 	= 1,	///< Bypass Mode: Input R to output0 Y (used for monochrome)
	LP_SENSE_RGB2YUV_OUT1_YUV444 	= 2,	///<  YUV444
	LP_SENSE_RGB2YUV_OUT1_YUV422	= 3,	///< YUV422
	LP_SENSE_RGB2YUV_OUT1_YONLY 	= 5,	///< Y only output
} en_lp_sense_rgb2yuv_out1_mode;


typedef struct image_sense_rgb2yuv_cfg
{
	uint8_t							rgb2yuv_avg_on;		// Enable averaging for YUV422 and YUV420
	en_lp_sense_rgb2yuv_out0_mode	rgb2yuv_out0_mode;	// RGB2YUV mode of operation for output 0
	en_lp_sense_rgb2yuv_out1_mode	rgb2yuv_out1_mode;	// RGB2YUV mode of operation for output 1

}st_image_sense_rgb2yuv_cfg;



/**
 * @brief  	STATISTICS_FRAME_TYPE (for LP_SENSE_STAT_CFG register)
 *
 * @details The frame type for statistics calculation
 */
typedef enum lp_sense_frame_type
{
	LP_SENSE_MONOCHROME 	= 0,		///0 - Monochrome frame statistics
	LP_SENSE_COLOR 	= 1,				///1 - Color frame statistics
} en_lp_sense_frame_type;

/**
 * @brief  	Statistics Configuration
 *
 * @details All parameters for configuring Statistics module of LP Sense
 */
typedef struct image_sense_statistics_cfg
{
	en_lp_sense_frame_type	statistics_frame_type;	//< The frame type for statistics calculation
	uint8_t	avg_mantissa;			//< Mantissa for average scaling. Format: U0.6
	uint8_t	avg_exponent;			//< Exponent for average scaling

	uint8_t	statistics_thresh_low_00;	//< Lower statistics threshold value for average 00
	uint8_t	statistics_thresh_high_00;	//< Higher statistics threshold value for average 00
	uint8_t	statistics_thresh_low_01;	//< Lower statistics threshold value for average 01
	uint8_t	statistics_thresh_high_01; //< Higher statistics threshold value for average 01

	uint8_t	statistics_thresh_low_10;	//< Lower statistics threshold value for average 10
	uint8_t	statistics_thresh_high_10;	//< Higher statistics threshold value for average 10
	uint8_t	statistics_thresh_low_11;	//< Lower statistics threshold value for average 11
	uint8_t	statistics_thresh_high_11; //< Higher statistics threshold value for average 01

	uint8_t	statistics_thresh_low_c;	//< Lower statistics threshold value for average c
	uint8_t	statistics_thresh_high_c;	//< Higher statistics threshold value for average c
}st_image_sense_statistics_cfg;

/**
 * @brief  	Statistics Configuration
 *
 * @details All parameters for configuring Statistics module of LP Sense
 */
typedef struct image_sense_statistics_status
{
	uint32_t statistics_state:2;		//Statistics state 	0 - Stopped; 	1 - Waiting for next frame; 	2 - Processing current frame
	uint32_t storage_read_state:1;		//Specifies if it is possible to read statistics results 	0 - Storage is not available for reading; 	1 - Storage is available for reading
	uint32_t above_range_00_state:1;	//Indication of average 00 is above range 	0 - Average is not above range; 1 - Average is above range
	uint32_t below_range_00_state:1; 	//Indication of average 00 is below range	0 - Average is not below range;	1 - Average is below range
	uint32_t above_range_01_state:1;	//Indication of average 01 is above range 	0 - Average is not above range; 1 - Average is above range
	uint32_t below_range_01_state:1; 	//Indication of average 01 is below range	0 - Average is not below range;	1 - Average is below range
	uint32_t above_range_10_state:1;	//Indication of average 10 is above range 	0 - Average is not above range; 1 - Average is above range
	uint32_t below_range_10_state:1; 	//Indication of average 10 is below range	0 - Average is not below range;	1 - Average is below range
	uint32_t above_range_11_state:1;	//Indication of average 11 is above range 	0 - Average is not above range; 1 - Average is above range
	uint32_t below_range_11_state:1; 	//Indication of average 11 is below range	0 - Average is not below range;	1 - Average is below range
	uint32_t above_range_c_state:1;		//Indication of average C is above range 	0 - Average is not above range; 1 - Average is above range
	uint32_t below_range_c_state:1; 	//Indication of average C is below range	0 - Average is not below range;	1 - Average is below range
}st_image_sense_statistics_status;

/**
 * @brief  	LP_SENSE STATISTICS memory map
 *
 * @details STATISTICS memory map
 */
typedef struct bin00
{
	uint32_t value	:19;
	uint32_t spare	:13;
}st_bin00;

typedef struct binNot00
{
	uint32_t value	:17;
	uint32_t spare	:15;
}st_binNot00;

typedef struct avarage_A_B_C
{
	uint32_t avg00	:8;
	uint32_t avg01	:8;
	uint32_t spare0	:16;

	uint32_t avg10	:8;
	uint32_t avg11	:8;
	uint32_t spare1	:16;

	uint32_t avgC	:8;
	uint32_t spareC	:24;
}st_avarage_A_B_C;

#define MAX_PIXEL_VALUE	256
typedef struct image_sense_statistics_memory
{
	st_bin00 			histogram00[MAX_PIXEL_VALUE];
	st_binNot00 		histogram01[MAX_PIXEL_VALUE];
	st_binNot00 		histogram10[MAX_PIXEL_VALUE];
	st_binNot00 		histogram11[MAX_PIXEL_VALUE];
	st_binNot00 		histogramC[MAX_PIXEL_VALUE];
	st_avarage_A_B_C 	avarageABC;
	uint32_t			status_register;
}st_image_sense_statistics_memory;

//*************************** Function Declarations ****************************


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
void img_sense_fc_gen_cfg(st_image_sense_fc_gen_cfg *p_image_sense_fc_gen_cfg);

void img_sense_fc_gen_enable(uint8_t enable);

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
void  img_sense_pre_proc_cfg(st_image_sense_pre_proc_cfg *p_image_sense_pre_proc_cfg);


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
void img_sense_fc_status_get(en_lp_sense_module_state *p_status);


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
void img_sense_demosaic_cfg(st_image_sense_demosaic_cfg *p_image_sense_demosaic_cfg);



/****************************************
 * White Balance Configuration
 *
 * LP_SENSE_FC_WB_CFG LP_SENSE_FC_WB_MAN_EXP_CFG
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
void img_sense_white_bl_cfg(st_image_sense_wb_cfg *p_image_sense_wb_cfg, un_image_sense_wb_man_exp_cfg *p_image_sense_wb_man_exp_cfg);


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
void img_sense_rgb2yuv_cfg(st_image_sense_rgb2yuv_cfg *p_image_sense_rgb2yuv_cfg);




/****************************************
 * 	LP_SENSE_STAT_CFG
 *
 * Statistics Configuration
 ***************************************/
/**
 * @brief  	Statistics enable/disable
 */
void img_sense_statistics_enable(en_lp_sense_enable enable);

/**
 * @brief  	Statistics module configuration
 *
 */
void img_sense_statistics_config(st_image_sense_statistics_cfg* p_statistics_cfg);

/**
 * @brief  	Statistics Status
 *
 * 			LP_SENSE_STAT_STATUS0  LP_SENSE_STAT_STATUS1
 *
 * @param	ptr to structure st_image_sense_statistics_status
 * @return	all parameters of statistics_status
 */
void img_sense_statistics_status_get(st_image_sense_statistics_status* p_statistics_status);

/**
 * @brief  	Statistics Data
 * 			get pointer to the data structure containing histograms and averages
 * @param	none
 * @return	ptr to structure st_image_sense_statistics_memory
 */
st_image_sense_statistics_memory* img_sense_statistics_get_data(void);

/**
 * @brief  	Print Statistics memory content (parsed)
 *
 * @return	print statistics_memory that includes histograms and averages
 */
void img_sense_statistics_print(void);

#ifdef __cplusplus
}
#endif

#endif // _IMAGE_SENSE_H 
