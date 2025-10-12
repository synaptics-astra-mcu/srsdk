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
 * @file	cdm_sense.h
 *
 * @brief	This file contains part of the the cdm_sense driver
 *
 * @details
 */

#ifndef _CDM_SENSE_H_
#define _CDM_SENSE_H_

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
 * CDM General configuration
 */
typedef struct st_image_sense_cdm_cfg {
    uint32_t cdm_enable;
    uint32_t frame_width;
    uint32_t frame_height;
    uint32_t bypass_erosion;

    uint32_t min_dist;
	uint32_t reactance;
	uint32_t relaxation;
	uint32_t tolerance;

	uint32_t erose_thresh;
	uint32_t hot_pix_thresh;

	uint32_t num_hot_pix_bin_x_thresh;
	uint32_t num_hot_pix_bin_y_thresh;
	uint32_t consec_hot_bins_x;
	uint32_t consec_hot_bins_y;
}st_image_sense_cdm_cfg;



/**
 * CDM Status
 */
typedef struct image_sense_cdm_status {
	uint32_t num_of_hotpix;
	uint32_t num_of_eros_hotpix;

	union cdm_status{
		struct cdm_status_bits {
			uint32_t	cdm_state:2;			/// [1:0] CDM_STATE
			uint32_t	change_detected:1;		/// [2:2] CHANGE_DETECTED
			uint32_t	x_porj_seq:1;			/// [3:3] X_PORJ_SEQ
			uint32_t	y_porj_seq:1;			/// [4:4] Y_PORJ_SEQ
			uint32_t	hot_pix_num_above_th:1;	/// [5:5] HOT_PIX_NUM_ABOVE_TH (0 - Threshold was not exceeded;	1 - Threshold was exceeded)
		}cdm_status_bits;

		uint32_t cdm_status_val;
	}u_cdm_status;

	bool lps_status_cdm_conversion_done_stat;
	bool lps_status_image_change_detected_stat;

}st_image_sense_cdm_status;


//*************************** Function Declarations ****************************


/**
 * @brief	Configure CDM module
 *
 * @details
 *
 * @param	p_image_sense_cdm_config
 *
 * @return  HAL_STATUS_OK
 */

int32_t img_sense_cdm_configure(st_image_sense_cdm_cfg *p_image_sense_cdm_config, void* p_cdm_threshold_buffer, uint32_t cdm_threshold_buffer_size);


/**
 * @brief	LP_SENSE_CDM_STATUS
 * 			LP_SENSE_CDM_HOTPIX_CNT
 *			LP_SENSE_CDM_EROS_HOTPIX_CNT
 * @details Read all status-related info of CDM module
 *
 * @param
 *
 * @return HAL_STATUS_OK
 */
int32_t img_sense_cdm_get_status(st_image_sense_cdm_status *p_image_sense_cdm_status);


/**
 * @brief
 *
 * @details enable module
 *
 * @param  *
 * @return HAL_STATUS_OK
 */
int32_t img_sense_cdm_enable(uint8_t enable);

/**
 * @brief
 *
 * @details set CDM threshold buffer
 *
 * @param  *
 * @return HAL_STATUS_OK
 */
int32_t img_sense_cdm_init_threshold_buffer(void* p_cdm_threshold);

/**
 * @brief Init CDM threshold according to image height and width
 *
 *
 * @param  height	image height
 * @param  width	image width
 * @return none
 */
void img_sense_cdm_thresh_init(int32_t height, int32_t width);


//clear indications
//CDM buffer???
//DETECTED indication - by interrupt???


#ifdef __cplusplus
}
#endif

#endif	//_CDM_SENSE_H_

