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
 * @file	fvf_sense.h
 *
 * @brief	This file contains part of the the fvf_sense driver
 *
 * @details
 */

#ifndef _FVF_SENSE_H_
#define _FVF_SENSE_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include <stdbool.h>
#include "dev_common.h"
#include "hal_common.h"
#include "lp_sense.h"

//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************

/**
 * @brief LP_SENSE_FVF_INT_EN_CFG
 *        FVF Interrupt Enable
 *
 *        Use as bit fields when attempting to set couple
 *
 *        WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN | ...
 */
typedef enum image_sense_fvf_int_cfg
{
	WRONG_FRAME_WIDTH_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__WRONG_FRAME_WIDTH_INT_EN_MASK,		///< 
	WRONG_FRAME_HEIGHT_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__WRONG_FRAME_HEIGHT_INT_EN_MASK,
	MIN_LINE_GAP_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__MIN_LINE_GAP_SUCCEEDED_INT_EN_MASK,		 ///<  Minimal gap between frames succeeded interrupt enable
	MIN_FRAME_GAP_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__MIN_FRAME_GAP_SUCCEEDED_INT_EN_MASK,	 ///< Minimal gap between frames succeeded interrupt enable
	MAX_DURATION_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__MAX_DURATION_EXCEEDED_INT_EN_MASK,		 ///< Frame duration exceeded its specified max value interrupt enable
	FRAME_START_AFTER_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__FRAME_START_AFTER_START_INT_EN_MASK, ///< Start of frame followed by start of frame without end of frame
	LINE_START_AFTER_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__LINE_START_AFTER_START_INT_EN_MASK,	 ///< Start of line followed by start of line without end of line
	FRAME_END_AFTER_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__FRAME_END_AFTER_END_INT_EN_MASK,		 ///< End of frame followed by end of frame without end of line
	LINE_END_AFTER_EN = LPS_LPSENSE_LP_SENSE_FVF_INT_EN__LINE_END_AFTER_END_INT_EN_MASK, 	     ///< End of line followed by end of line without start of line

	IMAGE_SENSE_FVF_INT_EN_ALL = 0x0FF ///< 8 bits 

} en_image_sense_fvf_int_cfg;

/**
 * @brief LP_SENSE_FVF_STATUS1
 * 		   Frame Validation and Formatting Status
 * 		   Use as bit fields when attempting to set couple
 */
typedef enum image_sense_fvf_status1
{
	WRONG_FRAME_WIDTH = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__WRONG_FRAME_WIDTH_MASK,		 ///<
	WRONG_FRAME_HEIGHT = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__WRONG_FRAME_HEIGHT_MASK, 	 ///<
	MIN_LINE_GAP = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__MIN_LINE_GAP_SUCCEEDED_MASK,	 	///<  Minimal gap between frames succeeded interrupt enable
	MIN_FRAME_GAP = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__MIN_FRAME_GAP_SUCCEEDED_MASK,		///< Minimal gap between frames succeeded interrupt enable
	MAX_DURATION = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__MAX_DURATION_EXCEEDED_MASK,	 	///< Frame duration exceeded its specified max value interrupt enable
	FRAME_START_AFTER = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__FRAME_START_AFTER_START_MASK,	///< Start of frame followed by start of frame without end of frame
	LINE_START_AFTER = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__LINE_START_AFTER_START_MASK, 	///< Start of line followed by start of line without end of line
	FRAME_END_AFTER = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__FRAME_END_AFTER_END_MASK,	 	///< End of frame followed by end of frame without end of line
	LINE_END_AFTER = LPS_LPSENSE_LP_SENSE_FVF_STATUS1__LINE_END_AFTER_END_MASK,  	 	///< End of line followed by end of line without start of line
} en_image_sense_fvf_status1;

/**
 * @brief Frame Validation and Monitoring Configuration 0
 */
typedef struct image_sense_fvf_cfg0
{
	//uint8_t		fvf_enable;			 ///< 1 - Module is enabled, This field may change while module is active
	uint16_t	frame_width;		 ///< expected number of columns in the frame
	uint16_t	frame_height;		 ///< Expected number of rows in the frame
	uint8_t		ignore_line_ctl;	 ///< Defines if FVF observes line_start and line_end of input stream//  1 - Ignore line_start and line_end
	uint8_t		frame_counters_en;   ///< Enable Frame Counters, 0x1 enable
} st_image_sense_fvf_cfg0;

/**
 * @brief  Frame Validation and Monitoring Configuration 1
 */
typedef struct image_sense_fvf_cfg1
{
	uint16_t	min_frame_gap;		 ///<
	uint16_t	min_line_gap;		 ///< Minimal number of operational clocks between lines
	uint8_t		halt_en;	 		 ///< Enable halt signal at the end of a line, 0x1 for enable
	uint8_t		halt_period;   		 ///< The width of the HALT signal in operational clock cycles. The actual width is (HALT_PERIOD+1)
} st_image_sense_fvf_cfg1;

/**
 * @brief Frame Validity Max Frame Duration Configuration
 */
typedef struct image_sense_fvf_max_cfg
{
	uint8_t		max_frame_duration_en;	  ///< Enable max frame duration test
	uint32_t	max_frame_duration_value; ///< Max number of operational clocks between start of frame and end
										  ///< of frame. Exceeding this value will result in an error	indication
} st_image_sense_fvf_max_cfg;

/**
 * @brief Count Values of Counters
 */
typedef struct image_sense_fvf_count
{
	uint16_t	frame_count;	  		///< Current Value of In Frame Counter
	uint32_t	processed_frame_count;  ///< Current Value of Processed Frames Counter
} st_image_sense_fvf_count;


/**
 * @brief  Frame Validation and Monitoring Configuration
 */
typedef struct image_sense_fvf_config
{
	en_image_sense_fvf_int_cfg 	imgsense_fvf_int_cfg;
	st_image_sense_fvf_cfg0 	imgsense_fvf_cfg0;
	st_image_sense_fvf_cfg1 	imgsense_fvf_cfg1;
	st_image_sense_fvf_max_cfg 	imgsense_fvf_max_cfg;
} st_image_sense_fvf_config;

//*************************** Function Declarations ****************************


/****************************************
 * FVF
 *
 * LP_SENSE_FVF_INT_EN_CFG	REGISTER
 * FVF Interrupt Enable
 ***************************************/
/**
 * @brief	Configure FVF Block
 *
 * @details
 *
 * @param	p_image_sense_fvf_config
 *
 * @return
 */
void img_sense_fvf_configure(st_image_sense_fvf_config *p_image_sense_fvf_config);


/****************************************
 * LP_SENSE_FVF_STATUS1	REGISTER
 * Frame Validation and Formatting Status
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_STATUS1
 * 			Frame Validation and Formatting Status
 *
 * @details
 *
 * @param
 *
 * @return LP_SENSE_FVF_STATUS1
 */
void img_sense_fvf_status1_get(uint32_t	*p_status);

/**
 * @brief	LP_SENSE_FVF_STATUS1
 *
 * 			Clear all status bit
 *
 * @return	none
 */
void img_sense_fvf_status1_clear_all(void);


/****************************************
 * LP_SENSE_FVF_CFG0	REGISTER
 ***************************************/
/**
 * @brief	FVF - LP_SENSE_FVF_CFG0
 *
 * @details enable module
 *
 * @param enable true to enable module
 *
 * @return
 */
void img_sense_fvf_enable(uint8_t enable);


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
int32_t img_sense_fvf_cnt_clear_count(void);


/****************************************
 * LP_SENSE_FVF_STATUS	REGISTER
 ***************************************/
/**
 * @brief	 LP_SENSE_FVF_STATUS
 *
 * @details  Frame Validation and Formatting Status / STATE
 * 		FVF state
 * 			0 - Stopped
 * 			1 - Waiting for next frame
 * 			2 - Processing current frame
 *
 * @param
 *
 * @return
 */
int32_t img_sense_fvf_status_get(en_lp_sense_module_state *p_status);


/****************************************
 * LP_SENSE_FVF_COUNT REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FVF_COUNT
 *
 * @details  Get count Values of Counters register
 *
 * @param
 *
 * @return
 */
void  img_sense_fvf_count(st_image_sense_fvf_count *p_image_sense_fvf_count);


#ifdef __cplusplus
}
#endif

#endif	//_FVF_SENSE_H_
