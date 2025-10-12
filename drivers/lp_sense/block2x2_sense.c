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
 * @file block2x2_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "block2x2_sense.h"
#include "lp_sense.h"
#include "hw_reg_macro.h"
#include "lps_lpsense_registers.h"

void img_sense_block_2x2_cfg(st_image_sense_block_2x2_cfg *p_image_sense_block_2x2_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_BLOCK_2X2, BLOCK_2X2_OUT0_MODE, p_image_sense_block_2x2_cfg->block_2x2_out0_mode);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_FC_BLOCK_2X2, BLOCK_2X2_OUT1_MODE, p_image_sense_block_2x2_cfg->block_2x2_out1_mode);
}
