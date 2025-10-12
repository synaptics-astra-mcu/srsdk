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
 * @file	iif_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "iif_sense.h"
#include "hw_reg_macro.h"
#include "lps_lpsense_registers.h"

/****************************************
 * IIF_CFG0	REGISTER
 ***************************************/
/**
 * @brief	IIF - LP_SENSE_IIF_CFG0
 *
 * @details Image Interface Configuration 0
 *
 * @param
 *
 * @return
 */
static void img_sense_iif_cfg0_set(st_image_sense_iif_cfg0 *p_imgsense_iif_cfg0)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, INTERFACE_TYPE, p_imgsense_iif_cfg0->interface_type);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, INPUT_WIDTH, p_imgsense_iif_cfg0->input_width);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, PACK_MODE, p_imgsense_iif_cfg0->pack_mode);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, START_OF_FRAME_HEADER_EXIST, p_imgsense_iif_cfg0->start_of_frame_header_exist);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, END_OF_FRAME_HEADER_EXIST, p_imgsense_iif_cfg0->end_of_frame_header_exist);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, DATA_HEADER_EXIST, p_imgsense_iif_cfg0->data_header_exist);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, DATA_HEADER_LAST_INDEX, p_imgsense_iif_cfg0->data_header_last_index);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF0, ERROR_CHECK_ENABLE, p_imgsense_iif_cfg0->error_check_enable);
	// TODO: Configure other parameters as required by use-case
}

/****************************************
 * IIF_CFG1	REGISTER
 ***************************************/
/**
 * @brief	IIF - LP_SENSE_IIF_CFG1
 *
 * @details Image Interface Configuration 1
 *
 * @param
 *
 * @return
 */
static void img_sense_iif_cfg1_set(st_image_sense_iif_cfg1 *p_imgsense_iif_cfg1)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF1, LAST_COL_INDEX, p_imgsense_iif_cfg1->last_col_index);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF1, LAST_ROW_INDEX, p_imgsense_iif_cfg1->last_row_index);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF1, START_OF_FRAME_HEADER_LAST_INDEX, p_imgsense_iif_cfg1->start_of_frame_header_last_index);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IIF1, END_OF_FRAME_HEADER_LAST_INDEX, p_imgsense_iif_cfg1->end_of_frame_header_last_index);
	// TODO: Configure other parameters as required by use-case
}

/**
 * @brief	Configure IIF Block
 *
 * @details
 *
 * @param	st_image_sense_iif_cfg
 *
 * @return
 */
void img_sense_iif_configure(st_image_sense_iif_cfg *p_image_sense_iif_config)
{
	img_sense_iif_cfg0_set(&p_image_sense_iif_config->iif_cfg0);
	img_sense_iif_cfg1_set(&p_image_sense_iif_config->iif_cfg1);
}

/**
 * @brief	Configure IIF Header
 *
 * @details
 *
 * @param	st_image_sense_iif_header
 *
 * @return
 */
void img_sense_iif_header_update(st_image_sense_iif_header *p_df_iif_header)
{
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_VALUE_096_127_OFFSET, p_df_iif_header->start_of_frame_header_value_096_127_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_VALUE_064_095_OFFSET, p_df_iif_header->start_of_frame_header_value_064_095_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_VALUE_032_063_OFFSET, p_df_iif_header->start_of_frame_header_value_032_063_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_MASK_096_127_OFFSET, p_df_iif_header->start_of_frame_header_mask_096_127_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_MASK_064_095_OFFSET, p_df_iif_header->start_of_frame_header_mask_064_095_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_START_OF_FRAME_HEADER_MASK_032_063_OFFSET, p_df_iif_header->start_of_frame_header_mask_032_063_cfg);

	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_END_OF_FRAME_HEADER_VALUE_096_127_OFFSET, p_df_iif_header->end_of_frame_header_value_096_127_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_END_OF_FRAME_HEADER_MASK_096_127_OFFSET, p_df_iif_header->end_of_frame_header_mask_096_127_cfg);

	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_DATA_HEADER_VALUE_096_127_OFFSET, p_df_iif_header->data_header_value_096_127_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_DATA_HEADER_VALUE_064_095_OFFSET, p_df_iif_header->data_header_value_064_095_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_DATA_HEADER_MASK_096_127_OFFSET, p_df_iif_header->data_header_mask_096_127_cfg);
	hw_reg_write(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_IIF_DATA_HEADER_VALUE_064_095_OFFSET, p_df_iif_header->data_header_mask_064_095_cfg);
}

