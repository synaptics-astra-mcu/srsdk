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
 * @file	memory_if_sense.c
 *
 * @brief
 *
 * @details
 *
 */

#include "memory_if_sense.h"
#include "hw_reg_macro.h"
#include "lps_lpsense_registers.h"
#include "sense_error_codes.h"
#include "logger.h"

/**
 * @brief		memory interface reset
 *
 * @details     default not in reset state
 *
 * @param		out_of_reset=true to take out of reset
 * 				false reset the module
 */
int32_t lp_sense_reset_memory_interface(bool out_of_reset)
{
	return HAL_STATUS_OK;
}

/**
 * @brief		get MIF status
 *
 * @details		Memory Interface Status 0 and 1 
 *
 * @param		out
 */
void lp_sense_mif_get_status(uint32_t *p_status0, uint32_t *p_status1)
{
	*p_status0 = hw_reg_read((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_STATUS0_OFFSET));
	*p_status1 = hw_reg_read((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_STATUS1_OFFSET));
}

/**
 * @brief		Clear LP Sense STATUS1 
 *
 * @details		Memory Interface Status 0 and 1 
 *
 * @param		out
 */
void lp_sense_mif_clear_mif_status1(uint32_t clr_bits)
{
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_STATUS1_OFFSET), clr_bits);
}

/**
 * @brief		Frame Memory Input 0 general configuration
 *
 * @details
 *
 * @param
 *
 */
int32_t lp_sense_mif_fmin0_general_cfg(st_lp_sense_min0_gen_cfg *p_lp_sense_min0_gen_cfg)
{
	// Must stop module before configure
	lp_sense_mif_fmin0_stop_cmd();

	if( p_lp_sense_min0_gen_cfg->fmin0_cfg.num_of_fmin_sub_buff ==0 )
		return HAL_SENSE_ERROR_NUM_Of_SUB_BUF;

	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, FMIN_LINE_PADDING, p_lp_sense_min0_gen_cfg->fmin0_cfg.fmin_line_padding);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, NUM_OF_FMIN_SUB_BUFF, p_lp_sense_min0_gen_cfg->fmin0_cfg.num_of_fmin_sub_buff);


	// FMin0 Buffer Start Address
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_BUFF_START_OFFSET),
			 (p_lp_sense_min0_gen_cfg->fmin_buff_start & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_BUFF_START__FMIN_BUFF_START_MASK));

	// FMin0 Sub Buffer Size
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUFF_SIZE_OFFSET),
			 (p_lp_sense_min0_gen_cfg->fmin_sub_buff_size & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUFF_SIZE__FMIN_SUB_BUFF_SIZE_MASK));
#if CONFIG_UC_JPEG_PREROLL_ENABLED || CONFIG_UC_DOORBELL_ENABLED
	// FMin0 Initial sub buf Index
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_INITIAL_SUB_BUF_INDEX_OFFSET),
			 (p_lp_sense_min0_gen_cfg->initial_sub_buf_index & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_INITIAL_SUB_BUF_INDEX__INITIAL_SUB_BUF_INDEX_MASK));

	// FMin0 Initial sub buf Index Adr
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUF_INDEX_ADR_OFFSET),
			 (p_lp_sense_min0_gen_cfg->sub_buf_index_adr & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUF_INDEX_ADR__SUB_BUF_INDEX_ADR_MASK));
#else
	// FMin0 Initial sub buf Index
	//hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_INITIAL_SUB_BUF_INDEX_OFFSET),
	//		 (p_lp_sense_min0_gen_cfg->initial_sub_buf_index & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_INITIAL_SUB_BUF_INDEX__INITIAL_SUB_BUF_INDEX_MASK));

	// FMin0 Initial sub buf Index Adr
	//hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUF_INDEX_ADR_OFFSET),
	//		 (p_lp_sense_min0_gen_cfg->sub_buf_index_adr & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_SUB_BUF_INDEX_ADR__SUB_BUF_INDEX_ADR_MASK));
#endif


	// FMin0 Initial buf block len
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_BUFF_BLOCK_LEN_OFFSET),
			 (p_lp_sense_min0_gen_cfg->buff_block_len & LPS_LPSENSE_LP_SENSE_MIF_FMIN0_BUFF_BLOCK_LEN__BUFF_BLOCK_LEN_MASK));

	return HAL_STATUS_OK;
}



/**
 * @brief		Enable Fmin0 Buffer
 *
 * @details
 *
 * @param
 *
 */
void lp_sense_mif_fmin0_buff_start_cmd(void)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, FPS0_EN, 0x0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, FPS0_EN, 0x1);
}

/**
 * @brief	Stop Fmin0 Buffer
 *
 * @details By disable B0 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin0_stop_cmd(void)
{
	//	A Stop Command is defined as high to low transition of the module FPS_EN signal
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, FPS0_EN, 0x1);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN0, FPS0_EN, 0x0);
}

/****************************************
 * Memory Interface
 * LP_SENSE_MIF_FMIN1_CFG
 * Frame Memory Input 1 Configuration
  ***************************************/
/**
 * @brief	LP_SENSE_MIF_FMIN1_CFG
 *
 * @details Frame Memory Input 1 Configuration
 *
 *
 * @param
 *
 * @return 	HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_STATUS_OK
 */
static int32_t lp_sense_mif_fmin1_cfg(st_lp_sense_mif_fmin1_cfg *p_lp_sense_mif_fmin1_cfg)
{
	// Must stop module before configure
	lp_sense_mif_fmin1_b012_stop_cmd();

	if( p_lp_sense_mif_fmin1_cfg->num_of_fmin_sub_buff==0 )
		return HAL_SENSE_ERROR_NUM_Of_SUB_BUF;

	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FMIN1_B0_LINE_PADDING, p_lp_sense_mif_fmin1_cfg->fmin1_b0_line_padding);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FMIN1_B1_B2_LINE_PADDING, p_lp_sense_mif_fmin1_cfg->fmin1_b1_b2_line_padding);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, NUM_OF_FMIN_SUB_BUFF, p_lp_sense_mif_fmin1_cfg->num_of_fmin_sub_buff);

	return HAL_STATUS_OK;
}


/**
 * @brief	LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN
 *
 * @details Length of FMin1 buffer 0 block
 * 			The number of frame buffer entries that constitute a buffer
 * 			block. Each time BUFF_BLOCK_LEN entries are written to the
 * 			buffer and status indication/interrupt is generated.
 *
 * @param
 *
 * @return
 */
int32_t lp_sense_mif_fmin1_buf0_block_len(uint32_t buff0_block_len)
{
	return HAL_ERROR_UNKNOWN;
}



/**
 * @brief	Frame Memory Input 1
 *
 * @details Frame Memory Input 1 general configuration
 *
 * @param	p_lp_sense_min1_gen_cfg
 *
 * @return  HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t lp_sense_mif_fmin1_general_cfg(st_lp_sense_min1_gen_cfg *p_lp_sense_min1_gen_cfg)
{
	int32_t rc = HAL_STATUS_OK;

	rc = lp_sense_mif_fmin1_cfg(&p_lp_sense_min1_gen_cfg->fmin1_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// FMin1 Buffer0 Start Address, 17 bits
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF0_START_OFFSET),
			 (p_lp_sense_min1_gen_cfg->buff0_start & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF0_START__FMIN_BUFF_START_MASK));

	// FMin1 Buffer1 Start Address LP_SENSE_MIF_FMIN1_BUFF1_START
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF1_START_OFFSET),
				 (p_lp_sense_min1_gen_cfg->buff1_start & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF1_START__FMIN_BUFF_START_MASK));

	// FMin1 Buffer2 Start Address LP_SENSE_MIF_FMIN1_BUFF2_START
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF2_START_OFFSET),
				 (p_lp_sense_min1_gen_cfg->buff2_start & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_BUFF2_START__FMIN_BUFF_START_MASK));


	// LP_SENSE_MIF_FMIN1_B0_SUB_BUFF_SIZE -- FMin1 Buffer 0 Sub-Buffer Size
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B0_SUB_BUFF_SIZE_OFFSET),
					 (p_lp_sense_min1_gen_cfg->fmin1_b0_sub_size & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B0_SUB_BUFF_SIZE__FMIN_SUB_BUFF_SIZE_MASK));


	// LP_SENSE_MIF_FMIN1_B1_B2_SUB_BUFF_SIZE -- FMin1 Buffer 1 and 2 Sub-Buffer Size
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B1_B2_SUB_BUFF_SIZE_OFFSET),
					 (p_lp_sense_min1_gen_cfg->fmin1_b1_2_sub_size & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B1_B2_SUB_BUFF_SIZE__FMIN_SUB_BUFF_SIZE_MASK));


	//LP_SENSE_MIF_FMIN1_INITIAL_SUB_BUF_INDEX --  FMin1 Initial Sub-Buffer Index
	//hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_INITIAL_SUB_BUF_INDEX_OFFSET),
	//					 (p_lp_sense_min1_gen_cfg->initial_buf_index & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_INITIAL_SUB_BUF_INDEX__INITIAL_SUB_BUF_INDEX_MASK));


	// LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR  Address for storing MFIn1 sub buffer index
	//hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR_OFFSET),
	//						 (p_lp_sense_min1_gen_cfg->sub_buf_index_adr & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR__SUB_BUF_INDEX_ADR_MASK));


	// LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN Length of FMin1 buffer 0 block Length of FMin1 buffer 0 block
	// 			The number of frame buffer entries that constitute a buffer	block. Each time BUFF_BLOCK_LEN entries are written to the
	// 			buffer and status indication/interrupt is generated.
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN_OFFSET),
								 (p_lp_sense_min1_gen_cfg->buff0_block_len & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN__BUFF_BLOCK_LEN_MASK));


	// LP_SENSE_MIF_FMIN1_B1_B2_BUFF_BLOCK_LEN Length of FMin1 buffers 1 and 2 block
	hw_reg_write((LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B1_B2_BUFF_BLOCK_LEN_OFFSET),
									 (p_lp_sense_min1_gen_cfg->buff1_2_block_len & LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B1_B2_BUFF_BLOCK_LEN__BUFF_BLOCK_LEN_MASK));


	return rc;
}




/**
 * @brief	Enable B0 only  LP_SENSE_MIF_FMIN1_CFG
 *
 * @details By enable B0 Pre store FSM is waiting for next frame to process
 *			FPS1_B0_EN
 *
 *			A Start Command is defined as low to high transition of the FPS_EN signal.
 * @param
 *
 * @return  none
 */
void lp_sense_mif_fmin1_b0_start_cmd(void)
{
	//A Start Command is defined as low to high transition of the FPS_EN signal.
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B0_EN, 0x0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B0_EN, 0x1);
}

/**
 * @brief	Get Fmin0 Sub Buff Index
 *
 * @details Get Sub buff index to find the active buffer from Fmin0 sub buffer array
 *
 * @param
 *
 * @return
 */

void lp_sense_mif_fmin0_get_subbuff_index(uint32_t *index)
{
	*index = hw_reg_read(MEMMAP_LPS_MEM_BASE_ADDRESS + FMIN0_SUB_BUF_INDEX_ADR_OFFSET);
	LOG_INFO(LOG_MOD_GENERIC, "index mem addr:%x mem_index:%x\n", MEMMAP_LPS_MEM_BASE_ADDRESS + FMIN0_SUB_BUF_INDEX_ADR_OFFSET, *index);
}

/**
 * @brief	Stop B0 only
 *
 * @details By disable B0 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b0_stop_cmd(void)
{
	//	A Stop Command is defined as high to low transition of the module FPS_EN signal
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B0_EN, 0x1);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B0_EN, 0x0);
}

/**
 * @brief	Enable B0 B1 B2
 *
 * @details By enable B0/B1/B2 Pre store FSM is waiting for next frame to process
 *			FPS1_B0_EN and 	FPS1_B1_B2_EN
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b012_start_cmd(void)
{
	lp_sense_mif_fmin1_b0_start_cmd();
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B1_B2_EN, 0x0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B1_B2_EN, 0x1);
}

/**
 * @brief	Disable B0 B1 B2
 *
 * @details By disable B0/B1/B2 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b012_stop_cmd(void)
{
	lp_sense_mif_fmin1_b0_stop_cmd();
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B1_B2_EN, 0x1);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMIN1, FPS1_B1_B2_EN, 0x0);
}


void lp_sense_mif_fmin0_get_write_ptr(uint32_t *p_fmin0_wptr)
{
	*p_fmin0_wptr = hw_reg_read(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN0_BUFF_WRITE_PTR_OFFSET);
}

void lp_sense_mif_fmin1_b012_get_write_ptr(uint32_t *p_fmin1_b0_wptr, uint32_t *p_fmin1_b1__wptr, uint32_t *p_fmin1_b2__wptr)
{
	*p_fmin1_b0_wptr = hw_reg_read(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B0_BUFF_WRITE_PTR_OFFSET);
	*p_fmin1_b1__wptr = hw_reg_read(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B1_BUFF_WRITE_PTR_OFFSET );
	*p_fmin1_b2__wptr = hw_reg_read(LPS_LPSENSE_S_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_FMIN1_B2_BUFF_WRITE_PTR_OFFSET);
}

/**
 * @brief	LP_SENSE_MIF_FMOUT_CFG and LP_SENSE_MIF_MOUT_BUFF_START
 *
 * @details Frame Memory Output Configuration
 *
 * @param   p_lp_sense_mif_fmout_cfg
 *
 * @return	HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 */
int32_t lp_sense_mif_fmout_cfg(st_lp_sense_mif_fmout_cfg *p_lp_sense_mif_fmout_cfg)
{
	//LP_SENSE_MIF_FMOUT_CFG MOUT_BUFF_LINE_LEN The length of a line in the frame contained in FMOUT Must be a multiple of 8. !!!
	if(p_lp_sense_mif_fmout_cfg->mout_buff_line_len % 8)
		return HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8;

	// Disable before configure // TODO: verify if needed
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, FPL_EN, 0x0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, MOUT_BUFF_LINE_LEN, p_lp_sense_mif_fmout_cfg->mout_buff_line_len);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, MOUT_BUFF_NUM_OF_LINES, p_lp_sense_mif_fmout_cfg->mout_buff_num_of_lines);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, MOUT_LINE_GAP, p_lp_sense_mif_fmout_cfg->mout_line_gap);

	//  LP_SENSE_MIF_MOUT_BUFF_START Start address of Mout Buffer. Counts 64-bit memory entries
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_MOUT_BUFF_START, MOUT_BUFF_START, p_lp_sense_mif_fmout_cfg->mout_buff_start);

	return HAL_STATUS_OK;
}

/**
 * @brief	fmout start stream
 *
 * @details  Enable post load
 * 			 Generate the �Start Command� FPL_EN = 0->1
 * 			 Would stream a single frame from fmout
 */
void lp_sense_mif_fmout_start(void)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, FPL_EN, 0x0); //
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, FPL_EN, 0x1); // Streaming from FMout buffer is enabled
}


void lp_sense_mif_fmout_stop(void)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, FPL_EN, 0x1);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_FMOUT, FPL_EN, 0x0);
}
