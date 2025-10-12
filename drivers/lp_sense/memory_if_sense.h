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
 * @file	memory_if_sense.h
 *
 * @brief	This file contains memory interface of LP Sense Driver
 *
 * @details
 */

#ifndef _MEMORY_IF_LP_SENSE_H_
#define _MEMORY_IF_LP_SENSE_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdint.h>
#include <stdbool.h>
#include "dev_common.h"
#include "hal_common.h"
#include "lps_lpsense_registers.h"

//**************************** Macro definitions *******************************

#define FMIN0_SUB_BUF_INDEX_ADR_OFFSET  0x54



//***************************** Type definitions *******************************


/**
 * @brief
 *
 * @details
 *
 */

/**
 * 					FRAME MEMORY INPUT 0
 *
 * @brief LP_SENSE_MIF_FMIN0_CFG
 *
 * 		  Frame Memory Input 0 Configuration
 *
 * 		  During the Frame processing state, a frame is stored in a frame sub-buffer
 *		  Consecutive frame processing is totally decoupled with a single critical exception:
 *		  The index of the relevant sub-buffer must be available for the current frame processing to ensure storing at the correct sub-buffer
 *		  If the memory interface is powered down between frames, then,
 *		  after power on and reset, it would start storing to sub buffer number SUB_BUF_INDEX after powering up and enabling the frame pre-store
 *
 *
*/
typedef struct lp_sense_mif_fmin0_cfg
{
	bool		fps0_en; 				//< Frame Pre-Store Enable,  0->1 Storing enabled, 1->0 disable/stop command
										//< Once enalbed/started can process frames forever
	uint8_t		fmin_line_padding; 		//<	Line padding for FMIn 0
	uint8_t		num_of_fmin_sub_buff;	//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
} st_lp_sense_mif_fmin0_cfg;

/**
 * @brief 	Sum of all settings for frame memory input 1
 *
 */
typedef struct lp_sense_min0_gen_cfg
{
	st_lp_sense_mif_fmin0_cfg 	fmin0_cfg;				///< LP_SENSE_MIF_FMIN0_CFG
	uint32_t 					fmin_buff_start;    	///< LP_SENSE_MIF_FMIN0_BUFF_START
	uint32_t 					fmin_sub_buff_size;	   	///< LP_SENSE_MIF_FMIN0_SUB_BUFF_SIZE
	uint8_t 					initial_sub_buf_index;		///< LP_SENSE_MIF_FMIN0_INITIAL_SUB_BUF_INDEX
	uint32_t 					sub_buf_index_adr;		///< LP_SENSE_MIF_FMIN0_SUB_BUF_INDEX_ADR
							    						///< Memory address for storing INITIAL_SUB_BUF_INDEX in LP sense
														///<  memory. Counts 32-bit memory entries
	uint32_t 					buff_block_len;			///< LP_SENSE_MIF_FMIN0_BUFF_BLOCK_LEN
} st_lp_sense_min0_gen_cfg;





/**
 *
 * 					FRAME MEMORY INPUT 1
 *
 * @brief 	LP_SENSE_MIF_FMIN1_CFG
 *
 * 			Frame Memory Input 1 Configuration
 *
 *			Frames are stored in consecutive sub buffers start with FIRST_SUB_BUF_INDEX
 *			End of frame signal means next frame should be stored in the next sub-buffer
 *
 * 			The frame buffer is split into several
 * 				sub buffers NUM_OF_FMIN_SUB_BUFF
 * 					sub buffer is of length SUB_BUFF_SIZE
 * 						Staring address of the first sub buffer is defined by FMIN_BUFF_START
 * 							Can be in Local LP sense memory or in global AHB memory
 */
typedef struct lp_sense_mif_fmin1_cfg
{
	uint8_t		fmin1_b0_line_padding; 		//<	Line padding for FMIn 1 buffer 0.
	uint8_t		fmin1_b1_b2_line_padding;  	//<	Line padding for FMIn 1 buffers 1 and 2.
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1

} st_lp_sense_mif_fmin1_cfg;


/**
 * @brief 	Sum of all settings for frame memory input 1
 *
 */
typedef struct lp_sense_min1_gen_cfg
{
	st_lp_sense_mif_fmin1_cfg 	fmin1_cfg;				///< LP_SENSE_MIF_FMIN1_CFG
	uint32_t 					buff0_start;    		///< LP_SENSE_MIF_FMIN1_BUFF0_START  			Counts 64-bit memory entries.
	uint32_t 					buff1_start;			///< LP_SENSE_MIF_FMIN1_BUFF1_START  			Counts 64-bit memory entries.
	uint32_t 					buff2_start;    		///< LP_SENSE_MIF_FMIN1_BUFF2_START 		 	Counts 64-bit memory entries.
	uint32_t 					fmin1_b0_sub_size;		///< LP_SENSE_MIF_FMIN1_B0_SUB_BUFF_SIZE 		Counts 64-bit memory entries.
	uint32_t 					fmin1_b1_2_sub_size; 	///< LP_SENSE_MIF_FMIN1_B1_B2_SUB_BUFF_SIZE 	Counts 64-bit memory entries.
	uint8_t 					initial_buf_index;		///< LP_SENSE_MIF_FMIN1_INITIAL_SUB_BUF_INDEX
	uint32_t 					sub_buf_index_adr;		///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR    	Counts 32-bit memory entries
	uint32_t 					buff0_block_len;		///< LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN		For interrupt
	uint32_t 					buff1_2_block_len;		///< LP_SENSE_MIF_FMIN1_B1_B2_BUFF_BLOCK_LEN
} st_lp_sense_min1_gen_cfg;


/**
 * @brief  	LP_SENSE_MIF_FMOUT_CFG and LP_SENSE_MIF_MOUT_BUFF_START
 * 			Frame Memory Output Configuration
 */
typedef struct st_lp_sense_mif_fmout_cfg
{
	//bool		fpl_en; 					//< Frame Post Load Enable  true Streaming from FMout buffer is enabled
	uint16_t	mout_buff_line_len;			//< The length of a line in the frame contained in FMOUT Must be a multiple of 8.
	uint16_t	mout_buff_num_of_lines;		//< The number of lines in the frame contained in FMOUT
	// The line gap should be long enough to ensure that image sense processing has a sufficient time interval between lines to conclude the current line processing
	uint16_t	mout_line_gap;				//< The gap in LP Sense operational clock cycles between consecutive
											//< FMout lines. A gap of at least (MOUT_LINE_GAP+4) operational clock cycles is insertet
	uint32_t	mout_buff_start;			//< LP_SENSE_MIF_MOUT_BUFF_START Start address of Mout Buffer. 		Counts 64-bit memory entries
} st_lp_sense_mif_fmout_cfg;



typedef enum lp_sense_mif_status1_en_cfg
{
	MIF_STATUS1_ALL_FRAMES_STORED = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__ALL_FRAMES_STORED_MASK, ///< Indication that frames was stored in all active FMIN buffers
	MIF_STATUS1_FMIN0_FRAME_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN0_FRAME_RDY_MASK, ///< Indication that the FMIN0 frame was stored in the buffer
	MIF_STATUS1_FMIN1_B0_FRAME_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B0_FRAME_RDY_MASK, ///< Indication that the FMIN1_B0 frame was stored in the buffer
	MIF_STATUS1_FMIN1_B1_FRAME_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B1_FRAME_RDY_MASK, ///< Indication that the FMIN1_B1 frame was stored in the buffer
	MIF_STATUS1_FMIN1_B2_FRAME_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B2_FRAME_RDY_MASK, ///< Indication that the FMIN1_B2 frame was stored in the buffer
	MIF_STATUS1_FMIN0_BLOCK_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN0_BLOCK_RDY_MASK, ///< Indication that an FMin block was stored in the buffer
	MIF_STATUS1_FMIN1_B0_BLOCK_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B0_BLOCK_RDY_MASK, ///< Indication that an FMIN1_B0 block was stored in the buffer
	MIF_STATUS1_FMIN1_B1_BLOCK_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B1_BLOCK_RDY_MASK, ///< Indication that an FMIN1_B1 block was stored in the buffer
	MIF_STATUS1_FMIN1_B2_BLOCK_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMIN1_B2_BLOCK_RDY_MASK, ///< Indication that an FMIN1_B0 block was stored in the buffer
	MIF_STATUS1_AMIN_BLOCK_RDY = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__AMIN_BLOCK_RDY_MASK, ///< Indication that an AMin block was stored in the buffer
	MIF_STATUS1_SWITCH_OCCURED = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__SWITCH_OCCURED_MASK, ///< Indication that a switch to a new set of active channels
	MIF_STATUS1_FMOUT_STREAMING_DONE = LPS_LPSENSE_LP_SENSE_MIF_STATUS1__FMOUT_STREAMING_DONE_MASK, ///< Indication that FMout frame streaming is conclude
} en_lp_sense_mif_status1_en_cfg;




/**
 * @brief  	LP_SENSE_MIF_FMIN1_B0_BUFF_WRITE_PTR
 * 			FMIN1_B0 write pointer
 */

/**
 * @brief  LP_SENSE_MIF_FMIN1_B1_BUFF_WRITE_PTR
 * FMIN1_B1 write pointer
*/


/**
 * @brief  LP_SENSE_MIF_FMIN1_B2_BUFF_WRITE_PTR
 * FMIN1_B2 write pointer
*/






//*************************** Function Declarations ****************************

/**
 * @brief		memory interface reset
 *
 * @details     default not in reset state
 *
 * @param		out_of_reset=true to take out of reset
 * 				false reset the module
 */
int32_t lp_sense_reset_memory_interface(bool out_of_reset);


/**
 * @brief		get MIF status
 *
 * @details
 *
 * @param
 *
 */
void lp_sense_mif_get_status(uint32_t *p_status0, uint32_t *p_status1);

/**
 * @brief		clear mif status1 bits
 *
 * @details		use en_lp_sense_mif_status1_en_cfg to clear correct bits
 *
 * @param
 *
 */
void lp_sense_mif_clear_mif_status1(uint32_t clr_bits);

/*********************  Frame Memory Input 0  *********************/
/**
 * @brief	Frame Memory Input 0
 *
 * @details Frame Memory Input 0 general configuration
 *
 * @param	p_lp_sense_min0_gen_cfg
 *
 * @return  HAL_STATUS_OK
 */
int32_t lp_sense_mif_fmin0_general_cfg(st_lp_sense_min0_gen_cfg *p_lp_sense_min0_gen_cfg);

/**
 * @brief	Enable Fmin0 Buffer
 *
 * @details By enable Fmin0 Pre store FSM is waiting for next frame to process
 *
 * @param
 *
 * @return  none
 */
void lp_sense_mif_fmin0_buff_start_cmd(void);

/**
 * @brief	Stop Fmin0 Buffer
 *
 * @details By disable B0 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin0_stop_cmd(void);



/*********************  Frame Memory Input 1  *********************/
/**
 * @brief	Frame Memory Input 1
 *
 * @details Frame Memory Input 1 general configuration
 *
 * @param	p_lp_sense_min1_gen_cfg
 *
 * @return  HAL_STATUS_OK
 */
int32_t lp_sense_mif_fmin1_general_cfg(st_lp_sense_min1_gen_cfg *p_lp_sense_min1_gen_cfg);


/**
 * @brief	Enable B0 only
 *
 * @details By enable B0 Pre store FSM is waiting for next frame to process
 *
 * @param
 *
 * @return  none
 */
void lp_sense_mif_fmin1_b0_start_cmd(void);

/**
 * @brief	Enable B0 only
 *
 * @details Get Fmin0 sub buffer index to find the active frame buffer from lpsense memory
 *
 * @param
 *
 * @return  none
 */
void lp_sense_mif_fmin0_get_subbuff_index(uint32_t *index);

/**
 * @brief	Stop B0 only
 *
 * @details By disable B0 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b0_stop_cmd(void);

/**
 * @brief	Enable B0 B1 B2
 *
 * @details By enable B0/B1/B2 Pre store FSM is waiting for next frame to process
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b012_start_cmd(void);

/**
 * @brief	Disable B0 B1 B2
 *
 * @details By disable B0/B1/B2 Pre store FSM is moving to IDLE
 *
 * @param
 *
 * @return
 */
void lp_sense_mif_fmin1_b012_stop_cmd(void);

/**
 * @brief	Get FMIN0 Write PTR
 *
 * @param	out 
 *
 */
void lp_sense_mif_fmin0_get_write_ptr(uint32_t *p_fmin0_wptr);

/**
 * @brief	Get FMIN1 all Write PTR's
 *
 * @param	out 
 *
 */
void lp_sense_mif_fmin1_b012_get_write_ptr(uint32_t *p_fmin1_b0_wptr, uint32_t *p_fmin1_b1__wptr, uint32_t *p_fmin1_b2__wptr);


/*********************  Frame Memory OUT  *********************/

/**
 * @brief	LP_SENSE_MIF_FMOUT_CFG
 *
 * @details Frame Memory Output Configuration
 *
 *
 * 			Streaming Procedure
 * 			1.	Host initiates the frame streaming configuration
 * 			2.	Host stores a frame in FMout buffer
 * 			3.	Host Enable Post-Load
 * 			4.	Data is streamed via FMout.
 * 			 Additional control signals of the pixel stream are generated
 * 			 (start of frame, end of frame, start of line, end of line, enable).
 * 			 A gap of MOUT_LINE_GAP is inserted between lines.
 * 			5.	After MOUT_BUFF_LINE_LEN x MOUT_BUFF_NUM_OF_LINES  elements frame streaming is concluded.
 * 			6.	Host disables post load
 *
 * 			�Start Command� FPL_EN = 0->1
 * 			STREAM_DONE indication may to wake up the processor
 * 			To stream an additional stream it is first required to set FPL_EN = 0 and then FPL_EN = 1..
 *
 *
 *
 * @param
 *
 * @return
 */
int32_t lp_sense_mif_fmout_cfg(st_lp_sense_mif_fmout_cfg *p_lp_sense_mif_fmout_cfg);

/**
 * @brief	fmout start stream
 *
 * @details  Generate the �Start Command� FPL_EN = 0->1
 */
void lp_sense_mif_fmout_start(void);



/**
 * @brief	fmout stop stream
 *
 * @details  Generate the �Stop Command� FPL_EN = 1->0
 */
void lp_sense_mif_fmout_stop(void);






#ifdef __cplusplus
}
#endif

#endif	//_MEMORY_IF_LP_SENSE_H_
