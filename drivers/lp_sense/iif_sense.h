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
 * @file	iif_sense.h
 *
 * @brief	This file contains part of the the Image Interface.
 *
 * @details
 */

#ifndef _IIF_SENSE_H_
#define _IIF_SENSE_H_

//****************************** Include files *********************************
#include <stdint.h>

//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************

/**
 * @brief Image Interface Configuration 0
 */
typedef struct image_sense_iif_cfg0
{	uint8_t 	interface_type;      ///< 0 for parallel and 1 for serial
	uint8_t		input_width;		 ///< width of incoming data. 0 - 1 bit, 1 - 4 bit, 2 - 8 bit
	uint8_t		pack_mode;
	uint8_t		input_flip;
	uint8_t		pclk_polarity;
	uint8_t     vsync_polarity;
	uint8_t     hsync_polarity;
	uint8_t 	calc_crc;
	uint8_t 	raw10_frame;
	uint8_t		start_of_frame_header_exist;
	uint8_t 	end_of_frame_header_exist;
	uint8_t 	data_header_exist;
	uint8_t		data_header_last_index;
	uint8_t 	error_check_enable;
	uint8_t		first_vsync_en;
	uint8_t		reset_pclk_sync_en;
	uint8_t		frame_ind_en;
} st_image_sense_iif_cfg0;

/**
 * @brief Image Interface Configuration 1
 */

typedef struct image_sense_iif_cfg1
{
	uint16_t last_col_index;
	uint16_t last_row_index;
	uint8_t  start_of_frame_header_last_index;
	uint8_t  end_of_frame_header_last_index;

} st_image_sense_iif_cfg1;

/**
 * @brief Image Interface Configuration 1
 */

typedef struct image_sense_iif_cfg
{
	st_image_sense_iif_cfg0 iif_cfg0;
	st_image_sense_iif_cfg1 iif_cfg1;
} st_image_sense_iif_cfg;

/**
 * @brief Image Interface Header Configuration
 */

typedef struct image_sense_iif_header
{
    uint32_t start_of_frame_header_value_096_127_cfg;
    uint32_t start_of_frame_header_value_064_095_cfg;
    uint32_t start_of_frame_header_value_032_063_cfg;
    uint32_t start_of_frame_header_value_000_031_cfg;
    uint32_t end_of_frame_header_value_096_127_cfg;
    uint32_t end_of_frame_header_value_064_095_cfg;
    uint32_t end_of_frame_header_value_032_063_cfg;
    uint32_t end_of_frame_header_value_000_031_cfg;
    uint32_t data_header_value_096_127_cfg;
    uint32_t data_header_value_064_095_cfg;
    uint32_t data_header_value_032_063_cfg;
    uint32_t data_header_value_000_031_cfg;
    uint32_t start_of_frame_header_mask_096_127_cfg;
    uint32_t start_of_frame_header_mask_064_095_cfg;
    uint32_t start_of_frame_header_mask_032_063_cfg;
    uint32_t start_of_frame_header_mask_000_031_cfg;
    uint32_t end_of_frame_header_mask_096_127_cfg;
    uint32_t end_of_frame_header_mask_064_095_cfg;
    uint32_t end_of_frame_header_mask_032_063_cfg;
    uint32_t end_of_frame_header_mask_000_031_cfg;
    uint32_t data_header_mask_096_127_cfg;
    uint32_t data_header_mask_064_095_cfg;
    uint32_t data_header_mask_032_063_cfg;
    uint32_t data_header_mask_000_031_cfg;
} st_image_sense_iif_header;


//*************************** Function Declarations ****************************


/****************************************
 * IIF
 *
 ***************************************/
/**
 * @brief	Configure IIF Block
 *
 * @details
 *
 * @param	p_image_sense_iif_config
 *
 * @return
 */
void img_sense_iif_configure(st_image_sense_iif_cfg *p_image_sense_iif_config);

/**
 * @brief	Configure IIF Header
 *
 * @details
 *
 * @param	st_image_sense_iif_header
 *
 * @return
 */
void img_sense_iif_header_update(st_image_sense_iif_header *p_df_iif_header);

#endif	//_IIF_SENSE_H_
