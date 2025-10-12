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
 * @file	block2x2_sense.h
 *
 * @brief	This file contains API functions to configure block 2x2
 *
 * @details
 */

#ifndef _BLOCK2X2_SENSE_H_
#define _BLOCK2X2_SENSE_H_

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
 * @brief 2x2 block output 0 mode of operation
 */
typedef enum block_2x2_out0_mode
{
	BLOCK_2X2_OUT0_MODE_DISABLED = 0,					/// Out0 is disabled
	BLOCK_2X2_OUT0_MODE_BINNING,						/// Binning Mode: Monochrome binning: average 4 pixels into 1
	BLOCK_2X2_OUT0_MODE_BYPASS, 						/// Output = Input
	BLOCK_2X2_OUT0_MODE_SUBSAMPLE_TOP_LEFT_PIXEL, 		/// Subsampling: one pixel out of each 4 pixels is selected: top left pixel
	BLOCK_2X2_OUT0_MODE_SUBSAMPLE_TOP_RIGHT_PIXEL,		/// Subsampling: one pixel out of each 4 pixels is selected: top right pixel
	BLOCK_2X2_OUT0_MODE_SUBSAMPLE_BOTTOM_LEFT_PIXEL,	/// Subsampling: one pixel out of each 4 pixels is selected: bottom left pixel
	BLOCK_2X2_OUT0_MODE_SUBSAMPLE_BOTTOM_RIGHT_PIXEL,	/// Subsampling: one pixel out of each 4 pixels is selected: bottom right pixel
}en_block_2x2_out0_mode;

/**
 * @brief 2x2 block output 1 mode of operation
 */
typedef enum block_2x2_out1_mode
{
	BLOCK_2X2_OUT1_MODE_DISABLED =0,					/// Out1 is disabled
	BLOCK_2X2_OUT1_MODE_BINNING							///	Binning Mode, provides in parallel to out0 a 2x2 averaging (binning) frame to the statistics module
}en_block_2x2_out1_mode;

/**
 * @brief 2 x 2 Block Configuration
 */
typedef struct image_sense_block_2x2_cfg
{
	en_block_2x2_out0_mode		block_2x2_out0_mode;	///< 2x2 block output 0 mode of operation
	en_block_2x2_out1_mode		block_2x2_out1_mode;	///< 2x2 block output 1 mode of operation
}st_image_sense_block_2x2_cfg;



//*************************** Function Declarations ****************************


/****************************************
 * BLOCK_2X2
 *
 * LP_SENSE_FC_BLOCK_2X2_CFG REGISTER
 ***************************************/
/**
 * @brief	LP_SENSE_FC_BLOCK_2X2_CFG
 *
 * @param	2x2 Block Configuration
 *
 * @return
 */
void img_sense_block_2x2_cfg(st_image_sense_block_2x2_cfg *p_image_sense_block_2x2_cfg);


#ifdef __cplusplus
}
#endif

#endif	//_BLOCK2X2_SENSE_H_
