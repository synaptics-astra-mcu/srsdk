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
 * @file	lp_sense.h
 *
 * @brief	This file contains part of the the lp_sense driver
 *
 * @details
 */

#ifndef _LP_SENSE_H_
#define _LP_SENSE_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include "dev_common.h"
#include "hal_common.h"
#include "syna_device.h"
#include "lps_lpsense_registers.h"
#include "lps_g1_regs_registers.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED

//**************************** Macro definitions *******************************

#define LPS_MEM_BASE_ADDRESS						MEMMAP_LPS_MEM_BASE_ADDRESS
#define	LPS_MEM_END_ADDRESS							MEMMAP_LPS_MEM_END_ADDRESS

#define ARM_LP_SENSE_DRV_VERSION			ARM_DRIVER_VERSION_MAJOR_MINOR(0, 1)	///< driver version


// LP Sense module memory blocks definition
#define LPS_MEM_BLOCK_0_ADDRESS                     (LPS_MEM_BASE_ADDRESS + 0x0)
#define LPS_MEM_BLOCK_0_SIZE                     	(128 * 1024)

#define LPS_MEM_BLOCK_1_ADDRESS                     (LPS_MEM_BASE_ADDRESS + 0x20000)
#define LPS_MEM_BLOCK_1_SIZE                     	(256 * 1024)

#define LPS_MEM_BLOCK_2_ADDRESS                     (LPS_MEM_BASE_ADDRESS + 0x60000)
#define LPS_MEM_BLOCK_2_SIZE						(96 * 1024)

#define LPS_MEM_CDM_MEM_ADDR_OFFSET					0x78000
#define LPS_MEM_BLOCK_3_ADDRESS                     (LPS_MEM_BASE_ADDRESS + LPS_MEM_CDM_MEM_ADDR_OFFSET)
#define LPS_MEM_BLOCK_3_SIZE                    	(150 * 1024)

#define LPS_MEM_TOTAL_SIZE			    (LPS_MEM_BLOCK_0_SIZE+LPS_MEM_BLOCK_1_SIZE+LPS_MEM_BLOCK_2_SIZE+LPS_MEM_BLOCK_3_SIZE)

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
#define LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES			8	   //64-bit memory entries
#endif

//***************************** Type definitions *******************************

/**
 * @brief  	 When handling incoming image frames using interrupts
 */
typedef void (*lp_sense_cb_f)(uint32_t lps_status, uint32_t lps_dma, uint32_t dma_status, uint32_t fvf_status1);

typedef enum lp_sense_enable{
	LP_SENSE_DISABLE 	 = 0,			///< mode 0, gear 1 ,
	LP_SENSE_ENABLE      = 1,			///< mode 0, gear 1 ,
}en_lp_sense_enable;

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
/**
 * @brief   callback function to run when audio block interrupt occurs
 */
typedef void (*lp_sense_audio_block_rdy_cb_f) (uint32_t* p_buffer, uint32_t buf_len);
typedef void (*lp_sense_audio_thresh_cb_f) (uint32_t status);
#endif

/**
 *  @brief LP Sense Top Configuration - IMAGE_SENSE_SCR
 */
typedef enum lp_sense_img_scr
{
	LP_SENSE_IMG_SCR_IPI = 0,				///<  IPI to Pixel output
	LP_SENSE_IMG_SCR_IMGPROC = 1,			///<  Image PROC
	LP_SENSE_IMG_SCR_IMAGE_INTERFACE = 2,	///<  LP Sense Image Interface
	LP_SENSE_IMG_SCR_LP_SENSE_MEM = 3,		///<  LP Sense Memory
} en_lp_sense_img_scr;

/**
 *  @brief submodule state
 *
 *  @details Image sense is comprised of several submodules
 *  		 these are the states a module can be in
 */
typedef enum lp_sense_module_state
{
	LP_SENSE_MDL_STOPPED 	= 0,		///<  Stopped
	LP_SENSE_MDL_WAIT_FRAME = 1,		///<  Waiting for next frame
	LP_SENSE_MDL_PROCESSING = 2,		///<  processing current frame
	LP_SENSE_MDL_ERROR      = 3,		///<  Error reading state
} en_lp_sense_module_state;

#define IPI_HALT_SRC_FVF		0
//#define IPI_HALT_SRC_IMAGE_PROC	1

/**
 * Use enum to set to 1 the corresponding bit
 * e.g 	Set source IPI halt to image proce, use IMAGE_PROC, for IPI HALT SRC
 * 			FVF, the default applies, 0 - Source is FVF, so no need setting anything
 *   	
 *
 */
typedef enum lp_sense_top_en_cfg
{
	IPI_HALT_SRC_IMG_PROC = LPS_LPSENSE_LP_SENSE_LPS__IPI_HALT_SRC_MASK, ///< The source of IPI Halt, 0 - Source is FVF  1 - Source is Image PROC
	JPEG_MEM_PD = LPS_LPSENSE_LP_SENSE_LPS__JPEG_MEM_PD_MASK, ///< Power Down JPEG memory true=JPEG memory is powered down, This field may change while module is active
	CSI_MEM_PD = LPS_LPSENSE_LP_SENSE_LPS__CSI_MEM_PD_MASK,///< Power Down CSI memory true=CSI memory is powered down, This field may change while module is active
	FMIN0_DMA_EN = LPS_LPSENSE_LP_SENSE_LPS__FMIN0_BLOCK_RDY_DMA_EN_MASK,///< Enable DMA requests derived from FMIN0_BLOCK_RDY  true=DMA Requests are enabled, This field may change while module is active
	FMIN1_B0_DMA_EN = LPS_LPSENSE_LP_SENSE_LPS__FMIN1_B0_BLOCK_RDY_DMA_EN_MASK,///< Enable DMA requests derived from FMIN1_B0_BLOCK_RDY  true=DMA Requests are enabled, This field may change while module is active
	FMIN1_B1_DMA_EN = LPS_LPSENSE_LP_SENSE_LPS__FMIN1_B1_BLOCK_RDY_DMA_EN_MASK,///< Enable DMA requests derived from FMIN1_B1_BLOCK_RDY  true=DMA Requests are enabled, This field may change while module is active
	FMIN1_B2_DMA_EN = LPS_LPSENSE_LP_SENSE_LPS__FMIN1_B2_BLOCK_RDY_DMA_EN_MASK,///< Enable DMA requests derived from FMIN1_B2_BLOCK_RDY  true=DMA Requests are enabled, This field may change while module is active
	AMIN1_DMA_EN = LPS_LPSENSE_LP_SENSE_LPS__AMIN_DMA_REQ_DMA_EN_MASK,///< Enable DMA requests derived from AMIN_DMA_REQ  true=DMA Requests are enabled, This field may change while module is active
} en_lp_sense_top_en_cfg;

/**
 * @brief  	 LP_SENSE_LPS_CFG
 *
 * @details  LP Sense Top Configuration
 */
typedef struct lp_sense_lps_cfg
{
	en_lp_sense_img_scr	 	sense_scr;	///< The source of Image Sense input frame.
	uint32_t				top_en;	    ///< build from en_lp_sense_top_en_cfg
} st_lp_sense_lps_cfg;

/**
 * @brief  	 LP_SENSE_IS_CFG FMIN0_MUX_SELECT
 *
 * @details  FMIN0_MUX_SELECT
 */
typedef enum lp_sense_fmin0_in
{
	LP_SENSE_FMIN0_JPEG 	= 0,		///<  JPEG Wrapper output
	LP_SENSE_FMIN0_2X2 	= 1,			///<  2x2 Block output 0
} en_lp_sense_fmin0_in;

/**
 * @brief  	 LP_SENSE_IS_CFG FMIN1_MUX_SELECT
 *
 * @details  FMIN1_MUX_SELECT
 */
typedef enum lp_sense_fmin1_in
{
	LP_SENSE_FMIN1_PREPROCESS 	= 0,		///<  Pre-Processing output
	LP_SENSE_FMIN1_DEMOSAIC 	= 1,		///<  Demosaic output
	LP_SENSE_FMIN1_RGB2YUV 		= 2,		///<  RGB2YUV output 0
} en_lp_sense_fmin1_in;

/**
 * @brief Image Sense Top Configuration
 *        LP_SENSE_IS_CFG
 */
typedef struct lp_sense_is_cfg
{
	en_lp_sense_fmin0_in	fmin0_mux_select; ///<  Selects the pixel stream that is passed from image sense FMin0 Mux to Memory Interface
	en_lp_sense_fmin1_in	fmin1_mux_select; ///< Selects the pixel stream that is passed from image sense FMin1 Mux to Memory Interface
} st_lp_sense_is_cfg;


/**
 * @brief 	 LP_SENSE_LPS_INT_EN_CFGLP
 *
 * 			 Sense Interrupt Enable
 *
 * 			  Use as bit fields when attempting to set couple
 */
typedef enum image_sense_lps_int_cfg
{
	 FRAME_PROCESSING_DONE_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__FRAME_PROCESSING_DONE_INT_EN_MASK,
	 FMIN0_FRAME_STORED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__FMIN0_FRAME_STORED_INT_EN_MASK,
	 FMIN1_FRAME_STORED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__FMIN1_FRAME_STORED_INT_EN_MASK,
	 FMOUT_STREAMING_DONE_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__FMOUT_STREAMING_DONE_INT_EN_MASK,
	 AMIN_TRESH_IND_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__AMIN_TRESH_IND_INT_EN_MASK ,
	 AMIN_BLOCK_RDY_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__AMIN_BLOCK_RDY_INT_EN_MASK,
	 IMAGE_CHANGE_DETECTED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_CHANGE_DETECTED_INT_EN_MASK,
	 VOICE_ACTIVITY_DETECTED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__VOICE_ACTIVITY_DETECTED_INT_EN_MASK,
	 STAT_RANGE_EXEEDED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__STAT_RANGE_EXEEDED_INT_EN_MASK,
	 AMIN_SWITCH_OCCURED_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__AMIN_SWITCH_OCCURED_INT_EN_MASK,
	 PROG_COPY_DONE_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__PROG_COPY_DONE_INT_EN_MASK,
	 DM_FIFO_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__DM_FIFO_ERROR_INT_EN_MASK,
	 IMAGE_IF_START_FRAME_HEADER_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_IF_START_FRAME_HEADER_ERROR_INT_EN_MASK,
	 IMAGE_IF_DATA_HEADER_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_IF_DATA_HEADER_ERROR_INT_EN_MASK,
	 IMAGE_IF_END_FRAME_HEADER_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_IF_END_FRAME_HEADER_ERROR_INT_EN_MASK,
	 IMAGE_IF_FIFO_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_IF_FIFO_ERROR_INT_EN_MASK,
	 IMAGE_IF_VSYNC_WRAP_HSYNC_EROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__IMAGE_IF_VSYNC_WRAP_HSYNC_EROR_INT_EN_MASK,
	 JPEG_INPUT_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__JPEG_INPUT_ERROR_INT_EN_MASK,
	 LPS_REGS_AHB_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__LPS_REGS_AHB_ERROR_INT_EN_MASK,
	 CSI_AHB_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__CSI_AHB_ERROR_INT_EN_MASK,
	 HWVAD_ERROR_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__HWVAD_ERROR_INT_EN_MASK,
	 DDF0_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__DDF0_INT_EN_MASK,
	 DDF1_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__DDF1_INT_EN_MASK,
	 DDF2_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__DDF2_INT_EN_MASK,
	 DDF3_INT_EN = LPS_LPSENSE_LP_SENSE_LPS_INT_EN__DDF3_INT_EN_MASK,
} en_image_sense_lps_int_cfg;


/**
 * @brief 	 LP_SENSE_DMA_INT_EN_CFG
 *
 * 			 DMA Interrupt Enable
 *
 * 			  Use as bit fields when attempting to set couple
 */
typedef enum image_sense_lps_dma_int_cfg
{
	 DMA_FMIN0_BLOCK_RDY_DMA_ERR_EN = 			LPS_LPSENSE_LP_SENSE_DMA_INT_EN__FMIN0_BLOCK_RDY_DMA_ERR_INT_EN_MASK,
	 DMA_FMIN1_B0_BLOCK_RDY_DMA_ERR_INT_EN = 	LPS_LPSENSE_LP_SENSE_DMA_INT_EN__FMIN1_B0_BLOCK_RDY_DMA_ERR_INT_EN_MASK,
	 DMA_FMIN1_B1_BLOCK_RDY_DMA_ERR_INT_EN = 	LPS_LPSENSE_LP_SENSE_DMA_INT_EN__FMIN1_B1_BLOCK_RDY_DMA_ERR_INT_EN_MASK,
	 DMA_FMIN1_B2_BLOCK_RDY_DMA_ERR_INT_EN = 	LPS_LPSENSE_LP_SENSE_DMA_INT_EN__FMIN1_B2_BLOCK_RDY_DMA_ERR_INT_EN_MASK,
	 DMA_AMIN_DMA_REQ_DMA_ERR_INT_EN_EN = 		LPS_LPSENSE_LP_SENSE_DMA_INT_EN__AMIN_DMA_REQ_DMA_ERR_INT_EN_MASK,

	 DMA_ERR_SET_ALL					=       0x1F // enable all the above interrupts
} en_image_sense_lps_dma_int_cfg;



/**
 * @brief 	LP Sense sw reset
 *			GEAR1_STICKY_RSTN
 * 			True for each field in order to take out of RESET
 *
 * 			 Use as bit fields when attempting to set couple
 */
typedef enum image_sense_gear1_sw_reset{
	LP_SENSE_RSTN = LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_MASK,
	IM_IF_RSTN = LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_MASK,
	IM_SENSE_RSTN = LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_MASK,
	AD_SENSE_RSTN = LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_MASK,
	MEM_IF_RSTN = LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_MASK,
	CSI_RSTN = LPS_GEAR1_STICKY_RSTN__CSI_RSTN_MASK,
	JPEG_RSTN = LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_MASK,
	DDF0_RSTN = LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_MASK,
	DDF1_RSTN = LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_MASK,
	DDF2_RSTN = LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_MASK,
	DDF3_RSTN = LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_MASK,
	HW_VAD_RSTN = LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_MASK,
	HW_VAD_LPSD_RSTN = LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_MASK,
	LP_VAD_SAD_RSTN = LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_MASK,
	LP_SENSE_TOP_GLUE_RSTN = LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_MASK,
	PROGRAMMER_RSTN = LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_MASK,
	STATISTICS_RSTN = LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_MASK,
} en_image_sense_gear1_sw_reset;


/**
 * @brief 	LP_SENSE_LPS_LPS_ERROR_EN_CFG
 *
 * 			LP Sense LPS_ERROR to AON Enable
 *
 * 			 Use as bit fields when attempting to set couple
 */
typedef enum image_sense_error_en{
	INVALID_FRAME_WRONG_FRAME_WIDTH_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_WRONG_FRAME_WIDTH_IND_EN_MASK,
	INVALID_FRAME_WRONG_FRAME_HEIGHT_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_WRONG_FRAME_HEIGHT_IND_EN_MASK,
	INVALID_FRAME_MIN_LINE_GAP_SUCCEEDED_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_MIN_LINE_GAP_SUCCEEDED_IND_EN_MASK,
	INVALID_FRAME_MIN_FRAME_GAP_SUCCEEDED_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_MIN_FRAME_GAP_SUCCEEDED_IND_EN_MASK,
	INVALID_FRAME_MAX_DURATION_EXCEEDED_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_MAX_DURATION_EXCEEDED_IND_EN_MASK,
	INVALID_FRAME_FRAME_START_AFTER_START_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_FRAME_START_AFTER_START_IND_EN_MASK,
	INVALID_FRAME_LINE_START_AFTER_START_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_LINE_START_AFTER_START_IND_EN_MASK,
	INVALID_FRAME_FRAME_END_AFTER_END_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_FRAME_END_AFTER_END_IND_EN_MASK,
	INVALID_FRAME_LINE_END_AFTER_END_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__INVALID_FRAME_LINE_END_AFTER_END_IND_EN_MASK,
	DM_FIFO_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__DM_FIFO_ERROR_IND_EN_MASK,
	IMAGE_IF_START_FRAME_HEADER_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__IMAGE_IF_START_FRAME_HEADER_ERROR_IND_EN_MASK,
	IMAGE_IF_DATA_HEADER_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__IMAGE_IF_DATA_HEADER_ERROR_IND_EN_MASK,
	IMAGE_IF_END_FRAME_HEADER_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__IMAGE_IF_END_FRAME_HEADER_ERROR_IND_EN_MASK,
	IMAGE_IF_FIFO_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__IMAGE_IF_FIFO_ERROR_IND_EN_MASK,
	IMAGE_IF_VSYNC_WRAP_HSYNC_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__IMAGE_IF_VSYNC_WRAP_HSYNC_ERROR_IND_EN_MASK,
	JPEG_INPUT_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__JPEG_INPUT_ERROR_IND_EN_MASK,
	LPS_REGS_AHB_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__LPS_REGS_AHB_ERROR_IND_EN_MASK,
	CSI_AHB_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__CSI_AHB_ERROR_IND_EN_MASK,
	CSI_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__CSI_ERROR_IND_EN_MASK,
	HW_VAD_ERROR_IND_EN = LPS_LPSENSE_LP_SENSE_LPS_LPS_ERROR_EN__HW_VAD_ERROR_IND_EN_MASK,
} en_image_sense_error_en;

//*************************** Function Declarations ****************************

/****************************************
 * GEAR1_CFG_STICKY_RSTN REGISTER
 * Software sticky reset trigger register. Using this register
 * software can reset particular lp_sense module.
 ***************************************/
/**
 * @brief		GEAR1_CFG_STICKY_RSTN REGISTER
 *
 * @details  	SW Reset Procedure of LP Sense
 *  			1. lp_sense_rstn rest: Write �1� to the relevant register field
 *  			2. Other LP Sense reset: Write zero and then write one.
 *
 * @param		sw_reset , bit fields of GEAR1_CFG_STICKY_RSTN / en_image_sense_gear1_sw_reset
 *
 *
 * @return
 *
 */
void lp_sense_reset(uint32_t sw_reset);

/****************************************
 * IIF reset REGISTER
 * Software sticky reset trigger register. Using this register
 * software can reset particular lp_sense module.
 ***************************************/
/**
 * @brief		IIF reset REGISTER
 *
 * @details  	SW Reset Procedure of LP Sense
 *  			1. lp_sense_rstn rest: Write �1� to the relevant register field
 *  			2. Other LP Sense reset: Write zero and then write one.
 *
 * @param		reset , true to put the IIF block into reset and false
 *              to take block out of reset
 *
 *
 * @return
 *
 */
void lp_sense_iif_reset(uint32_t state);

/****************************************
 * Register callback
 ***************************************/
/**
* @brief	Register callback function
*
* @param
*
* @return 	none
*/
void lp_sense_register_callback(lp_sense_cb_f event_cb_func);





/****************************************
 * LP_SENSE_LPS_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_LPS_CFG
 * 			Set LP Sense top configuration
 *
 * @param	p_lpsense_lps_cfg
 *
 * @return  none
 */
void lp_sense_top_config(st_lp_sense_lps_cfg *p_lpsense_lps_cfg);


/****************************************
 * LP_SENSE_LPS_TRIG_CTL
 ***************************************/
/**
 * @brief	LP_SENSE_LPS_TRIG_CTL
 *
 * @details LP Sense SW Triggers control
 * 			Write 1 to start configuration copy
 *
 * @param
 *
 * @return  HAL_STATUS_OK
 */
int32_t lp_sense_trig_start_copy(void);

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
/****************************************
 * Register callback for audio
 ***************************************/
/**
* @brief	Register callback function for handling audio samples
*
* @param
*
* @return 	none
*/
void lp_sense_register_audio_block_rdy_callback(lp_sense_audio_block_rdy_cb_f audio_event_cb_func);
void lp_sense_register_audio_thresh_callback(lp_sense_audio_thresh_cb_f audio_event_cb_func);
#endif


/****************************************
 * LP_SENSE_LPS_LPS_ERROR_EN_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_LPS_LPS_ERROR_EN_CFG
 * 			LP Sense LPS_ERROR to AON Enable
 *
 * @param	p_image_sense_error_en
 *
 * @return  HAL_STATUS_OK
 */
int32_t lp_sense_error_config(en_image_sense_error_en image_sense_error_en);



/****************************************
 *  LPS Interrupts
 *
 *  LP_SENSE_LPS_STATUS
 * 	LP Sense Status
 ***************************************/
/**
 * @brief	LP_SENSE_LPS_STATUS
 *
 * 			The interrupt signal and the relevant interrupt status bit (LP_SENSE_LPS_STATUS, LP_SENSE_FVF_STATUS1)
 * 			are held at a high level and are cleared only after
 * 			ISR acknowledges the event by writing 1 to the relevant register field.
 *
 * 			Status bits are sticky and should be cleared by writing 1 before they can indicate a new event occurrence.
 * 			Status bits indicate events occurrence regardless of the associated interrupt configuration (disabled/enabled).
 *
 * @details LP Sense Status
 *
 * @param	p_status  LP Sense Status
 *
 * @return
 */
void lp_sense_lps_status(uint32_t	*p_status);


/**
 * @brief	clear interrupt status bits according to mask
 */
void lp_sense_lps_status_clear_bit(uint32_t bit_mask);


/****************************************
 *  LP_SENSE_LPS_INT_EN_CFG
 * 	LP Sense Interrupt Enable
 */
/**
 * @brief	LP_SENSE_LPS_INT_EN_CFG
 * 			LP Sense Interrupt Enable
 *
 * @details
 *
 * @param	en_image_sense_lps_int_cfg
 *
 * @return  none
 */
void img_sense_lps_int_set(en_image_sense_lps_int_cfg imgsense_lps_int_cfg);

void img_sense_lps_int_get(uint32_t *int_en_cfg);


/****************************************
 *  LP_SENSE_DMA_INT_EN_CFG
 * 	DMA Interrupt Enable
 */
/**
 * @brief	LP_SENSE_DMA_INT_EN_CFG
 * 			DMA Interrupt Enable
 *
 * @details
 *
 * @param		use en_image_sense_lps_dma_int_cfg for set bit fields
 *
 * @return  none
 */
void img_sense_lps_dma_int_set(uint32_t imgsense_dma_int_cfg);

/**
 * @brief	LP_SENSE_DMA_STATUS2
 * 			DMA status
 *
 * @details
 *
 * @param
 *
 * @return  none
 */
void img_sense_lps_dma_status_get(uint32_t *dma_status);

/**
 * @brief	clear interrupt status bits according to mask
 */
void lp_sense_lps_dma_clear_bit(uint32_t bit_mask);


/****************************************
 * LP_SENSE_IPI2P_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_IPI2P_CFG
 * 			IPI to Pixel Configuration
 *
 * @details enable / disable ipi to pixel
 *
 * @param	is_enable=true enable module
 *
 * @return  HAL_STATUS_OK
 */
void  lp_sense_ipi_enable(uint8_t enable);

/****************************************
 * LP_SENSE_IIF_PINMUX_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_IIF_PINMUX_CFG
 * 			IPI to Pixel Configuration
 *
 * @details configure pinmux for image interface
 *
 * @return
 */
void  lp_sense_configure_iif_pinmux();


/****************************************
 * LP_SENSE_IPI2P_STATUS
 ***************************************/
//TODO: ethan check bits for the field there is a mismatch in doc
/**
 * @brief		LP_SENSE_IPI2P_STATUS
 * 				IPI to Pixel Status
 *
 * @details 	get state of ipi2p block
 * 				IPI to Pixel state
 * 				0 - Stopped
 * 				1 - Waiting for next frame
 * 				2 - Processing current frame
 * @param
 *
 * @return
 */
int32_t  lp_sense_ipi2p_get_status(en_lp_sense_module_state *status);


/****************************************
 * LP_SENSE_IS_CFG REGISTER
 * Image Sense Top Configuration
 ***************************************/
/**
 * @brief	Select FMIN0_MUX_SELECT from LP_SENSE_IS_CFG
 *
 * @details Selects the pixel stream that is passed from image sense FMin0
 * 			Mux to Memory Interface
 * 			0 - JPEG Wrapper output
 * 			1 - 2x2 Block output 0
 *
 * @param	mux_select
 *
 * @return
 */
void lp_sense_is_cfg_mux_select(st_lp_sense_is_cfg *p_lp_sense_is_cfg);

 
 /****************************************
 * 	GEAR1_REF_PLL REGISTER
 ***************************************/
 /**
  * Only set here the source of ipi clk, 
  * Default is core clk, otherwise image proc
  * 0 : core_clk_buf
  * 1 : image_proc_ipi_clk
 */
 void lp_sense_ipi_clk_sel(en_lp_sense_img_scr	sense_scr);

/**
 *	@brief	Start a DMA Transaction
 *
 *	@param	*lpsense_mem_offset
 *	@param	vm_addr
 *	@param	num_items number of bytes
 *	@param	num64_entries how many entries copied each trigger
 *	@param	trig_in_req_t trigger line used
 *
 *	@return	HAL_STATUS_OK / Error
 */
int32_t lpsense_dma_start(dma_instance_en instance, uint32_t source_offset_addr, 
                          uint32_t dest_addr, uint32_t num_items, uint8_t num64_entries,
                          dma_trigger_in_sel_en sel);

/**
 *	@brief	Stop DMA
 *
 *	@return	HAL_STATUS_OK / Error
 */
int32_t lpsense_dma_stop(void);


/**
 * @brief copy default settings to semse programmer memory
 *
 */
void lp_sense_init(void);

/**
 * @brief configure the signal routed to test point 1 and 2
 */
void lp_sense_config_test_points(void);


#ifdef __cplusplus
}
#endif

#endif	//_LP_SENSE_H_
