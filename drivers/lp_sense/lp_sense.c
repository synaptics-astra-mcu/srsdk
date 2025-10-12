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
 * @file	lp_sense.c
 *
 * @brief	LP Sense driver
 *
 * @details	Implements:
 * 			Reset
 * 			MUX configuration
 * 			Register callbacks
 * 			ISR
 */

#include "lp_sense.h"
#include <stdbool.h>
#include "hw_reg_macro.h"
#include "img_gbl_registers.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED
#include "logger.h"
#include "fvf_sense.h"
#include "pinmux.h"
#include "programmer_sense.h"

//TODO:Reset flow not clear, Programmer waking from hibernation? on first reset? without programmer?

//***************************** Macro definitions ******************************

// TODO: Should be removed to formal when pinmux driver changes
#define CIU_VSYNC_PIN_NUM	38
#define CIU_HSYNC_PIN_NUM	41
#define CIU_BCLK_PIN_NUM	102
#define CIU_D0_PIN_NUM		103
#define CIU_D1_PIN_NUM		40
#define CIU_D2_PIN_NUM		39
#define CIU_D3_PIN_NUM		42
#define CIU_D4_PIN_NUM		98
#define CIU_D5_PIN_NUM		93
#define CIU_D6_PIN_NUM		90
#define CIU_D7_PIN_NUM		91


//***************************** LOCALS *******************************

typedef struct lp_sense_members
{
	lp_sense_cb_f 		g_lp_sense_callback;	 ///<
	uint32_t 			g_dma_channel; 	    	///<
	dma_instance_en		g_instance; 	    	///<
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
	lp_sense_audio_thresh_cb_f g_lp_sense_thresh_callback;
	lp_sense_audio_block_rdy_cb_f g_lp_sense_block_rdy_callback;  ///<
#endif
} st_lp_sense_members;

static st_lp_sense_members lp_sense_members = {
		.g_lp_sense_callback = NULL,
		.g_dma_channel = 0,
		.g_instance = DMA_0,
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
		.g_lp_sense_thresh_callback = NULL,
		.g_lp_sense_block_rdy_callback = NULL
#endif
};

/**
 * @brief		GEAR1_CFG_STICKY_RSTN REGISTER
 *
 * @details  	SW Reset Procedure of LP Sense
 *  			1. lp_sense_rstn rest: Write �1� to the relevant register field
 *  			2. Other LP Sense reset: Write zero and then write one.
 *
 *
 *
 * @param		sw_reset - set bit for each block needs a reset
 *
 * @return	HAL_STATUS_OK
 *
 */
void lp_sense_reset(uint32_t sw_reset)
{

	//////////////////////////////////////////////////////
	// lp_sense_rstn rest: Write 1 to the relevant register field
	// reset bus matrix and lp sense registers

	// read current status
	volatile uint32_t g1_sticky_rst =  hw_reg_read((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET));

	if( sw_reset & LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_MASK)
	{
		// lp_sense_rstn rest: Write 1 to the relevant register field
		// Full lp sense reset - usually not needed
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_STICKY_RSTN, LP_SENSE_RSTN, 0x1);

		// clear reset bit
		sw_reset = sw_reset & LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_CLEAR;
	}

	// Other LP Sense reset: Write zero and then write one.
	// Set to Zero except lp sense and old settings
	hw_reg_write((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET), (g1_sticky_rst & ~sw_reset));
	// write one to new and old settings... only release from reset
	hw_reg_write((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET), (g1_sticky_rst | sw_reset) );


	//TODO: ethan remove -- from diag code
	/*  Release all lpsense module from reset */
	//hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET, 0x1FFFF);

	//TODO: ethan remove from diag code
	//  Reset image lpsense pipe
	// IMG_GBL_BASE_ADDRESS 0x50210800 IMG_GBL  lpsense_rstn
	// imageProcGbl_SWRST_CTRL  IMG_GBL_IMAGEPROCGBL_SWRST_CTRL_OFFSET
	HW_REG_FIELD_WRITE(IMG_GBL_BASE_ADDRESS, IMG_GBL_IMAGEPROCGBL_SWRST_CTRL, LPSENSE_RSTN, 0 );
	HW_REG_FIELD_WRITE(IMG_GBL_BASE_ADDRESS, IMG_GBL_IMAGEPROCGBL_SWRST_CTRL, LPSENSE_RSTN, 1 );

	// NOT SURE NEEDED // TODO: ethan 
	//IMG_GBL_BASE_ADDRESS   IMG_GBL_IMAGEPROCGBL_SWRST_CTRL_OFFSET   RESETN_CSIRX0   RESETN_CSIRX1
	// Reset for CSI RX0    1: de-assert reset
	HW_REG_FIELD_WRITE(IMG_GBL_BASE_ADDRESS, IMG_GBL_IMAGEPROCGBL_SWRST_CTRL, RESETN_CSIRX0, 0x0);
	HW_REG_FIELD_WRITE(IMG_GBL_BASE_ADDRESS, IMG_GBL_IMAGEPROCGBL_SWRST_CTRL, RESETN_CSIRX0, 0x1);
	
	//TODO: ethan remove from diag code

	// disable all lp sense interrupts
	img_sense_lps_int_set(0);

}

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
void lp_sense_iif_reset(uint32_t state)
{
	if(state ==  true)
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_STICKY_RSTN, IM_IF_RSTN, 0)
	else
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_STICKY_RSTN, IM_IF_RSTN, 1)
}


/****************************************
 * Register callback
 ***************************************/
/**
* @brief	Register callback function
*
* @param
*
* @return	none
*/
void lp_sense_register_callback(lp_sense_cb_f event_cb_func)
{
	lp_sense_members.g_lp_sense_callback = event_cb_func;
}


#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
/****************************************
 * Register callback for audio
 ***************************************/
/**
* @brief	Register audio callback function
*
* @param
*
* @return	none
*/
void lp_sense_register_audio_block_rdy_callback(lp_sense_audio_block_rdy_cb_f audio_event_cb_func)
{
	lp_sense_members.g_lp_sense_block_rdy_callback = audio_event_cb_func;
}
void lp_sense_register_audio_thresh_callback(lp_sense_audio_thresh_cb_f audio_event_cb_func)
{
	lp_sense_members.g_lp_sense_thresh_callback = audio_event_cb_func;
}
#endif


/****************************************
 * LP_SENSE_IS_CFG REGISTER
 * Image Sense Top Configuration
 ***************************************/
/**
 * @brief	Configure FMIN mux from LP_SENSE_IS_CFG register
 *
 * @details Selects the pixel stream that is passed from image sense FMin0 / Fmin1
 *
 * @param	p_lp_sense_is_cfg
 *
 * @return
 */
void lp_sense_is_cfg_mux_select(st_lp_sense_is_cfg *p_lp_sense_is_cfg)
{
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IS, FMIN0_MUX_SELECT, p_lp_sense_is_cfg->fmin0_mux_select);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IS, FMIN1_MUX_SELECT, p_lp_sense_is_cfg->fmin1_mux_select);
}


/****************************************
 * 	GEAR1_REF_PLL REGISTER
 ***************************************/
 /**
  * Only set here the source of ipi clk, 
  * Default is core clk, otherwise image proc
  * 0 : core_clk_buf
  * 1 : image_proc_ipi_clk
 */
 void lp_sense_ipi_clk_sel(en_lp_sense_img_scr	sense_scr)
 {
	if(sense_scr == LP_SENSE_IMG_SCR_IPI)
	{
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, LPS_IPI_CLK_SEL, 0);
	}
	else if(sense_scr == LP_SENSE_IMG_SCR_IMGPROC)
	{
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, LPS_IPI_CLK_SEL, 1);
	}
 }



/****************************************
 * LP_SENSE_LPS_CFG
 ***************************************/
/**
 * @brief	LP_SENSE_LPS_CFG
 * 			Set LP Sense top configuration
 *			source of Image Sense input frame
 * 				0 - IPI to Pixel output
 * 				,,,	
 *			source of IPI Halt 
 *			Power Down JPEG memory
 *			Enable DMA requests
 *
 * @param
 *
 * @return
 */
void lp_sense_top_config(st_lp_sense_lps_cfg *p_lpsense_lps_cfg)
{
	volatile uint32_t lpsense_top;
	lpsense_top = p_lpsense_lps_cfg->sense_scr | p_lpsense_lps_cfg->top_en;
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_OFFSET), lpsense_top);
}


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
void lp_sense_lps_status(uint32_t	*p_status)
{
	*p_status = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS +  LPS_LPSENSE_LP_SENSE_LPS_STATUS_OFFSET);
}


/**
 * @brief	clear interrupt status bits according to mask
 */
void lp_sense_lps_status_clear_bit(uint32_t bit_mask)
{
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS +  LPS_LPSENSE_LP_SENSE_LPS_STATUS_OFFSET, bit_mask);
}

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
void img_sense_lps_int_set(en_image_sense_lps_int_cfg imgsense_lps_int_cfg)
{
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_INT_EN_OFFSET), (uint32_t)imgsense_lps_int_cfg);
}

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
 * @param	imgsense_dma_int_cfg use en_image_sense_lps_dma_int_cfg for set bit fields
 *
 * @return  none
 */
void img_sense_lps_dma_int_set(uint32_t imgsense_dma_int_cfg)
{
	hw_reg_write((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_DMA_INT_EN_OFFSET), (uint32_t)imgsense_dma_int_cfg);
}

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
void img_sense_lps_dma_status_get(uint32_t *dma_status)
{
	*dma_status = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS +  LPS_LPSENSE_LP_SENSE_DMA_STATUS2_OFFSET);
}

/**
 * @brief	clear interrupt status bits according to mask
 */
void lp_sense_lps_dma_clear_bit(uint32_t bit_mask)
{
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS +  LPS_LPSENSE_LP_SENSE_DMA_STATUS2_OFFSET, bit_mask);
}


void img_sense_lps_int_get(uint32_t *int_en_cfg)
{
	*int_en_cfg = hw_reg_read((LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_INT_EN_OFFSET));
}


/*********** ISR ****************/
/**
 * ISR handles the event
 * ISR acknowledge the interrupt (Write 1 to clear)
 *
 * Interrupts are enabled via LPS_INT_EN_CFG register
 *
 *
 *	FRAME_PROCESSING_DONE, FMIN1_FRAME_STORED, AMIN_THRESHOLD_IND, AMIN_BLOCK_RDY,
 *	IMAGE_CHANGE_DETECTED, VOICE_ACTIVITY_DETECTED get each a unique ICU input.
 *	All the rest of the interrupt sources share the same ICU input.
 *	INVALID_FRAME interrupt combines multiple frame error indications from FVF according to FVF_INT_EN_CFG register.
 *
 */
ISR_CODE void LPSENSE_frm_prcssing_done_Handler(void)
{
	//TODO: clear interrupts
	uint32_t	status = 0;
	lp_sense_lps_status(&status);

	//TODO: clear status bits
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__FRAME_PROCESSING_DONE_STAT_MASK) {
		__asm("isb");
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__FRAME_PROCESSING_DONE_STAT_MASK);
		__asm("dsb");
	}

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(status, 0, 0, 0);

}

ISR_CODE void LPSENSE_fmin1_frm_stored_Handler(void)
{
	//TODO: clear interrupts
	uint32_t	status = 0;
	lp_sense_lps_status(&status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(status, 0, 0, 0);

	//TODO: clear status bits
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMIN1_FRAME_STORED_STAT_MASK)
			lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMIN1_FRAME_STORED_STAT_MASK);
}

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED

ISR_CODE void LPSENSE_amin_threshold_ind_Handler(void)
{
	uint32_t	status = 0;
	lp_sense_lps_status(&status);

	if(lp_sense_members.g_lp_sense_thresh_callback)
		lp_sense_members.g_lp_sense_thresh_callback(status);

	//clear status bits
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__AMIN_TRESH_IND_STAT_MASK)
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__AMIN_TRESH_IND_STAT_MASK);
}

uint32_t audio_block_rdy_cnt = 0;
ISR_CODE void LPSENSE_amin_block_rdy_Handler(void)
{
    uint32_t status = 0;

    // Disable audio block interrupt
    HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_LPS_STATUS, AMIN_BLOCK_RDY_STAT, 0);

    lp_sense_lps_status(&status);

    audio_block_rdy_cnt++;

    if(lp_sense_members.g_lp_sense_block_rdy_callback)
    {
        uint32_t read_ptr;
	uint32_t buffer_base;
	uint32_t buffer_size;
	uint32_t* p_buffer;
	uint32_t block_len;
	uint32_t block_len_in_bytes;

        // Get current read pointer position
        read_ptr = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_READ_POINTER_OFFSET);
        read_ptr &= LPS_LPSENSE_LP_SENSE_MIF_AMIN_READ_POINTER__READ_POINTER_MASK;
        
        // Get buffer base address
        buffer_base = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_START_OFFSET);
        buffer_base &= LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_START__AMIN_BUFF_START_MASK;
        
        // Get buffer size for wrap-around handling
        buffer_size = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_SIZE_OFFSET);
        buffer_size &= LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_SIZE__AMIN_BUFF_SIZE_MASK;
        
        // Calculate buffer pointer and length
        p_buffer = (uint32_t*)(buffer_base + read_ptr);
        block_len =  (hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_THRESHOLD_OFFSET) & LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_THRESHOLD__BUFF_BLOCK_LEN_MASK);
	block_len_in_bytes = block_len * 8;
         
        // Call callback with buffer pointer and length
        lp_sense_members.g_lp_sense_block_rdy_callback(p_buffer, block_len_in_bytes);
        

        read_ptr += block_len;
        
        // Handle wrap-around condition
        if (read_ptr >= buffer_size)
        {
            read_ptr -= buffer_size; // Wrap around by subtracting buffer size
        }
        
        // Update the hardware read pointer register 
        hw_reg_write(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_READ_POINTER_OFFSET, read_ptr);
    }

    if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__AMIN_BLOCK_RDY_STAT_MASK)
    {
        lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__AMIN_BLOCK_RDY_STAT_MASK);
    }
    
    // Enable audio block interrupt
    HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_LPS_STATUS, AMIN_BLOCK_RDY_STAT, 1);
}
#endif

ISR_CODE void LPSENSE_imag_chng_dtct_Handler(void)
{
	//TODO: clear interrupts
	uint32_t	status = 0;
	lp_sense_lps_status(&status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(status, 0, 0, 0);

	//TODO: clear status bits
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_MASK)
			lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_MASK);
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK)
			lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK);

}

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED

uint32_t intrVadCnt=0;
ISR_CODE void LPSENSE_voice_activity_Handler(void)
{
	//TODO: clear interrupts
	uint32_t	status = 0;
	uint32_t 	g1_sticky_rst;
	lp_sense_lps_status(&status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(status, 0, 0, 0);

	//TODO: clear status bits
	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__VOICE_ACTIVITY_DETECTED_STAT_MASK)
	{
		//keep VAD in reset, clear interrupt status, release from reset
		g1_sticky_rst =  hw_reg_read((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET));
		hw_reg_write((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET), g1_sticky_rst & ~(LP_VAD_SAD_RSTN) );
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__VOICE_ACTIVITY_DETECTED_STAT_MASK);
		hw_reg_write((LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET), g1_sticky_rst);
		++intrVadCnt;
	}
}
#endif

ISR_CODE void LPSENSE_csi_Hander(void)
{
	//
	//TODO: clear interrupts
	uint32_t	status = 0;
	lp_sense_lps_status(&status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(status, 0, 0, 0);

	if(status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__CSI_AHB_ERROR_STAT_MASK)
			lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__CSI_AHB_ERROR_STAT_MASK);
}

/**
 *  Various LP Sense Events
 * 	FMIN0_FRAME_STORED - FMin0 frame stored in memory
 * 	FMOUT_STREAMING_DONE - FMout frame was streamed
 * 	PROG_COPY_DONE - Indication that the Programmer cocnluded the configuration copy
 * 	INVALID_FRAME - Frame is corrupted
 * 	DM_FIFO ERROR - Full indication in digital microphone FIFO0 and/or FIFO1
 * 	IMAGE_IF_FIFO_ERROR - Full indication in digital microphone FIFO0 and/or FIFO1
 * 	JPEG_INPUT_ERROR - JPEG tried to apply backpressure to RGB2YUV
 * 	AHB_ERROR - AHB interface error occurred in memory interface
 * 	HW_VAD_EVENT_INTERRUPT - HW-VAD event interrupt signal
 * 	DDF0_INTERRUPT - DDF0 IP  interrupt signal
 * 	DDF1_INTERRUPT - DDF1 IP  interrupt signal
 * 	DDF2_INTERRUPT - DDF2 IP  interrupt signal
 * 	DDF3_INTERRUPT - DDF3 IP  interrupt signal
 */
 void LPSENSE_c0_Handler(void)
{
	//TODO: clear interrupts
	uint32_t	lps_status = 0;
	uint32_t	dma_status = 0;
	uint32_t	fvf_status = 0;



	// TODO: LP_SENSE_DMA_STATUS2 shuold readl also DMA status for errors here ??????????? and handle !!!!!!!
	img_sense_lps_dma_status_get(&dma_status);
	lp_sense_lps_status(&lps_status);
	img_sense_fvf_status1_get(&fvf_status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(lps_status, dma_status, 0, fvf_status);

	lp_sense_lps_dma_clear_bit(DMA_ERR_SET_ALL);

	//TODO: clear status bits -- all ???????
	if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMOUT_STREAMING_DONE_STAT_MASK)
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMOUT_STREAMING_DONE_STAT_MASK);

	if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__PROG_COPY_DONE_STAT_MASK)
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__PROG_COPY_DONE_STAT_MASK);

	if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMIN0_FRAME_STORED_STAT_MASK)
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__FMIN0_FRAME_STORED_STAT_MASK);

	if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__STAT_RANGE_EXEEDED_STAT_MASK)
		lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__STAT_RANGE_EXEEDED_STAT_MASK);

	if(fvf_status)
		img_sense_fvf_status1_clear_all(); // TODO: might want to clear only bit that are set here

}


 /****************************************
  *  LP_SENSE_IPI2P_CFG
  * 	IPI to Pixel Configuration
  */
 /**
  * @brief	LP_SENSE_IPI2P_CFG
  * 		IPI to Pixel Configuration
  *
  * @details enable / disable ipi to pixel
  *
  * @param	en_lp_sense_enable enable / disable
  *
  * @return  HAL_STATUS_OK
  */
 void  lp_sense_ipi_enable(uint8_t enable)
 {
	 HW_REG_FIELD_WRITE(LPS_LPSENSE_S_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_IPI2P, IPI2P_EN, enable);
 }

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
 void  lp_sense_configure_iif_pinmux()
 {
#if CONFIG_IIF_SENSING
	 pinmux_set_pin_function(GPIO6, GPIO6__CIU_BCLK);
	 pinmux_set_pin_function(GPIO7, GPIO7__CIU_D0);
#else
	 pinmux_set_pin_function(CIU_VSYNC, CIU_VSYNC__CIU_VSYNC);
	 pinmux_set_pin_function(GPIO5, GPIO5__CIU_HSYNC);
	 pinmux_set_pin_function(GPIO6, GPIO6__CIU_BCLK);
	 pinmux_set_pin_function(GPIO7, GPIO7__CIU_D0);
	 pinmux_set_pin_function(GPIO8, GPIO8__CIU_D1);
	 pinmux_set_pin_function(GPIO9, GPIO9__CIU_D2);
	 pinmux_set_pin_function(CIU_D3, CIU_D3__CIU_D3);
	 pinmux_set_pin_function(SPI_MSTR_CS, SPI_MSTR_CS__CIU_D4);
	 pinmux_set_pin_function(SPI_MSTR_CLK, SPI_MSTR_CLK__CIU_D5);
	 pinmux_set_pin_function(CIU_D6, CIU_D6__CIU_D6);
	 pinmux_set_pin_function(CIU_D7, CIU_D7__CIU_D7);
#endif
 }



#if CONFIG_MODULE_DMA_ENABLED

 /**
  * @brief		callback function for DMA event
  *
  * @details	Called from DMA Interrupt context
  *
  * @param	status - DMA CH_STATUS
  *
  * @return	0 success
  */
 ISR_CODE static void lpsense_dma_callback_isr(dma_instance_en instance, uint32_t channel,
											   uint32_t event, void *user_data)
 {

	// TODO: ethan we miss here the status from the DMA ??????????????????????????????
	uint32_t dma_status, lps_status;
	img_sense_lps_dma_status_get(&dma_status);
	lp_sense_lps_status(&lps_status);

	if(lp_sense_members.g_lp_sense_callback)
		lp_sense_members.g_lp_sense_callback(lps_status, dma_status, event, 0);

	// TODO: ethan verify
	//dma_release_channel(lp_sense_members.g_instance, lp_sense_members.g_dma_channel);
 }



/**
 * @brief	Configure a DMA channel
 *
 * @details  request a channel from DMA
 * 			 configure channel parameters
 * 			 configure trigger specific params
 *
 * @param
 *			dma_id -   dma instance
 * 			source address
 * 			dest 
 * 			size - bytes size of receive or transmit
 * 			num64_entries for trigger
 * 			sel - select trigger line
 * 
 * @return	HAL_STATUS_OK - success
 * 			HAL_ERROR_CONFIG_DMA - error
 */
static int32_t lpsense_config_dma_channel(dma_instance_en 			dma_id,
										  uint32_t 					source_offset_addr,
										  uint32_t 					dest_addr,
										  uint32_t 					size,
										  uint8_t 					num64_entries,
										  dma_trigger_in_sel_en 	sel)
{
	dma_channel_config_t   	config;
	dma_channel_attr_t 	attr;
	dma_sw_trigger_config_t trig_in;

	attr.required_fifo_depth 	= DMA_CHANNEL_FIFO_DEPTH_ANY;
	attr.trig_in_sel 			= 1;			// MUST support trigger
	attr.privilege				= DMA_PRIVILEGE_PRIVILEGED;
	attr.security 				= DMA_SECURITY_SECURE;

	if (dma_channel_request(dma_id, &lp_sense_members.g_dma_channel, &attr) != DMA_OK)
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "dma_request_channel FAIL\n");
		return HAL_ERROR_CONFIG_DMA;
	}

	config.mode 					 					= DMA_TRANSFER_MODE_1D,
	config.config_1d .x_type         					= DMA_OP_CONTINUE,
	config.config_1d .src_addr       					= (uint32_t)source_offset_addr,
	config.config_1d .dest_addr      					= (uint32_t)dest_addr,
	config.config_1d .transfer_size  					= size / 8,
	config.config_1d .unit_size      					= DMA_UNIT_SIZE_8BYTES,
	config.config_1d .src_burst_size 					= DMA_BURST_SIZE_1,
	config.config_1d .dest_burst_size					= DMA_BURST_SIZE_1,
	config.config_1d .src_x_increment					= 1,
	config.config_1d .dest_x_increment					=1,
	config.config_1d .fill_value     					= 0,
	config.config_1d .template_config.enable_template 	= false,
	config.config_1d .link_addr      					= 0,
	config.priority        								= 0,
	config.auto_restart.enable_auto_restart    			= false,
	config.callback        								= lpsense_dma_callback_isr,
	config.user_data       								= NULL,

	// TODO: add support for all hw triggers
	#if 0
	trig_in.is_source = 1;   							///< Trigger in from SOURCE
	trig_in.sel = sel; 									///< Source/dest Trigger Input Select SRCTRIGINSEL
	#endif

	trig_in.trig_type = DMA_TRIG_HW_REQ;							///< Source/dest Trigger Input Type 0=SW, 2=HW Trigger
	trig_in.mode = DMA_TRIG_MODE_FLOW; 				///< TRIG_IN_MODE_CMD; // TRIG_IN_MODE_PER_FLOW; 				///< Source/dest Trigger Input Mode SRCTRIGINMODE
	trig_in.block_size = num64_entries - 1;				///< to define the trigger block size for flow control trigger modes

	LOG_DEBUG(LOG_MOD_LP_SENSE, "dma config src_x_size in64bits<%d> \
              trig_in.blksize in64bits<%d>\n", config.config_1d.transfer_size, trig_in.block_size);
	if (dma_prepare_transfer(dma_id, lp_sense_members.g_dma_channel, &config) != DMA_OK)
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "dma_channel_config FAIL\n");
		return HAL_ERROR_CONFIG_DMA;
	}

	if (dma_sw_trig_config(dma_id, lp_sense_members.g_dma_channel, &trig_in) != DMA_OK)
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "dma_channel_config_trigger_in FAIL\n");
		return HAL_ERROR_CONFIG_DMA;
	}

	return HAL_STATUS_OK;
}

/**
 *	@brief	Start a DMA Transaction
 *
 *	@param	*lpsense_mem_offset
 *	@param	vm_addr
 *	@param	num_items number of bytes
 *	@param	num64_entries how many entries copied each trigger
 *
 *	@return	HAL_STATUS_OK / Error
 */
int32_t lpsense_dma_start(dma_instance_en instance, uint32_t source_offset_addr,
						uint32_t dest_addr, uint32_t num_items, uint8_t num64_entries,
						dma_trigger_in_sel_en sel)
{

	lp_sense_members.g_instance = instance;
	if (lpsense_config_dma_channel(lp_sense_members.g_instance, source_offset_addr, dest_addr, num_items, num64_entries, sel) != HAL_STATUS_OK)
	{
		return HAL_ERROR_CONFIG_DMA;
	}

	// start the channel
	if (dma_start_transfer(lp_sense_members.g_instance, lp_sense_members.g_dma_channel) != DMA_OK)
	{
		return HAL_ERROR_CONFIG_DMA;
	}

	return HAL_STATUS_OK;
}

/**
 *	@brief	Stop DMA
 *
 *	@return	HAL_STATUS_OK / Error
 *			HAL_ERROR_CONFIG_DMA
 */
int32_t lpsense_dma_stop(void)
{

	if(dma_stop_transfer(lp_sense_members.g_instance, lp_sense_members.g_dma_channel) != DMA_OK)
		return HAL_ERROR_CONFIG_DMA;

	if(dma_free_channel(lp_sense_members.g_instance, lp_sense_members.g_dma_channel) != DMA_OK)
		return HAL_ERROR_CONFIG_DMA;

	lp_sense_members.g_dma_channel = 0;

	return HAL_STATUS_OK;
}
#else
int32_t lpsense_dma_start(dma_instance_t instance, uint32_t source_offset_addr, uint32_t dest_addr,
						  uint32_t num_items, uint8_t num64_entries, trig_in_req_t 	sel)
{
	return HAL_ERROR_UNKNOWN;
}

int32_t lpsense_dma_stop(void)
{
	return HAL_ERROR_UNKNOWN;
}
#endif // CONFIG_MODULE_DMA_ENABLED


/**
 * @brief copy default settings to semse programmer memory
 */
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif
void lp_sense_init(void)
{
#if CONFIG_MODULE_PWR_MNG_ENABLED
	if( pwr_mng_get_g3_wake_causes_mask() == 0)	//power up
	{
		lp_sense_programmer_set_def();
	}
#endif
}

/**
 * @brief configure the signal routed to test point 1 and 2
 * The options for sygnal types are:
	60 - mem_intf_fmin0_block_req,
	59 - mem_intf_fmin1b2_block_req,
	58 - mem_intf_fmin1b1_block_req,
	57 - mem_intf_fmin1b0_block_req,
	56 - mem_intf_amin_dma_req,
	55 - clk_mem,
	54 - clk_csi,
	53 - clk_lp_sense,
	52 - lp_sen_fvf_halt,
	51 - aon_force_statistics_lock,
	50 - prog_copy_cfg_start (from reg or from AON)
	49 - ddf3_int,
	48 - ddf2_int,
	47 - ddf1_int,
	46 - ddf0_int,
	45 - hwvad_err_int,
	44 - c7_csi_interrupt,
	43 - jpeg_back_pressure_interrupt_after_sync_pulse,
	42 - image_interface_error_status[3],
	41 - async_fifo_dm0_full_sync,
	40 - async_fifo_dm1_full_sync,
	39 - fvf_invalid_frame,
	38 - prog_copy_cfg_done,
	37 - mem_intf_amin_switch_occur,
	36 - statistics_range_exceeded,
	35 - hwvad_wu_int,
	34 - cdm_change_detect_st,
	33 - mem_intf_amin_block_rdy,
	32 - mem_intf_amin_thresh_ind,
	31 - mem_intf_fmout_stream_done,
	30 - mem_intf_fmin1_frame_rdy,
	29 - mem_intf_fmin0_frame_rdy,
	28 - frame_processing_done_for_aon,
	27 - frame_processing_done,
	26 - fvf_pixel_en,
	25 - fvf_line_end,
	24 - fvf_line_start,
	23 - fvf_frame_end,
	22 - fvf_frame_start,
	21 - to_fvf_pixel_en,
	20 - to_fvf_line_end,
	19 - to_fvf_line_start,
	18 - to_fvf_frame_end,
	17 - to_fvf_frame_start,
	16 - audio3_tvalid,
	15 - audio2_tvalid,
	14 - audio1_tvalid,
	13 - audio0_tvalid,
	12 - ddf_tvalid_in_before_mux[3],
	11 - ddf_tvalid_in_before_mux[2],
	10 - ddf_tvalid_in_before_mux[1],
	9 - ddf_tvalid_in_before_mux[0],
	8 - pdm_bus[3],
	7 - pdm_bus[2],
	6 - pdm_bus[1],
	5 - pdm_bus[0],
	4 - clk_dm1,
	3 - dm1_data,
	2 - clk_dm0,
	1 - dm0_data,
	0 - 1'b0
 */

void lp_sense_config_test_points(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CHIPCNTL, DBG_SEL, 2);

	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, SPI_MSTR_CS, 7);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, SPI_MSTR_CLK, 7);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_TPOINT1, TPOINT1_CTL, 2); 	//2 - clk_dm0
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_TPOINT2, TPOINT2_CTL, 1);		//1 - dm0_data
}
