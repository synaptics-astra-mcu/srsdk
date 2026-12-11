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
* @file  	lp_sense_data_flow.c
*
* @brief	High level API for the LP Sense
*
* @details	Contains the following built in scenarios
* 			1. ECHO -- Source is lp sense memory FMOUT, Destination is lp sense memory FMIN1
*
*/

#include "syna_device.h"

#include "lp_sense.h"
#include "image_sense.h"
#include "fvf_sense.h"
#include "memory_if_sense.h"
#include "sense_data_flow.h"
#include "logger.h"
#include "syna_device.h"
#include "programmer_sense.h"
#include "block2x2_sense.h"
#include "cdm_sense.h"
#include "missing_api.h"
#include "dw_mipi_csi_wrapper.h"
#include "dw_mipi_wrapper.h"
#include "img_gbl_registers.h"
#include "clk.h"
#include "iif_sense.h"
#include "jpeg_encoder.h"
#include "pinmux.h"
#include "board.h"

//**************************** Macro definitions *******************************

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED

#define AUDIO_MIN_DM_SAMP_GAP 			3

#define LPS_LPSENSE_DDF_CFG1_OFFSET 		0x0
#define LPS_LPSENSE_DDF_CFG2_OFFSET 		0x4
#define LPS_LPSENSE_DDF_STAT_OFFSET 		0x8
#define LPS_LPSENSE_DDF_FIR_DC_OFST_OFFSET	0xC

#define LPS_DDF_REG_ADDR_SIZE 			(MEMMAP_LPS_DFF1_REG_BASE - MEMMAP_LPS_DFF0_REG_BASE)

#endif

//***************************** Type definitions *******************************

typedef enum lp_sense_data_paths{
	LP_SENSE_NOT_INITIALIZED_NO_PATH = 0,
	LP_SENSE_PATH_LOOP = 1,						///< FMOUT Memory Out --> MUX --> FVF -- Pre Processing -- FMIN1 Memory In
	LP_SENSE_PATH_CSIHOST = 2,   				///< CSIHOST ---> LP Sense ---> FMIN1
	LP_SENSE_PATH_MEM_2X2_CDM = 3,   			///< FMOUT Memory Out --> MUX --> FVF -- Pre Processing -- 2X2, CDM --> MUX --> FMIN0
	LP_SENSE_PATH_IMGPROC_SENSE_MEM = 4,  		///< iMAGE PROC --> MUX --> FVF -- Pre Processing -- -- FMIN1 Memory In
	LP_SENSE_PATH_MEM_WB_DEMOSAIC_RGB2YUV = 5,	///< FMOUT Memory Out --> MUX--> FVF --> Pre Processing --> WB --> Demosaic --> RGB2YUV --> FMIN1 Memory In
	LP_SENSE_PATH_CSIHOST_2X2_CDM = 6,   		///< CSIHOST ---> LP Sense ---> FMIN1 + MUX --> FVF -- Pre Processing -- 2X2, CDM --> MUX --> FMIN0
	LP_SENSE_PATH_CSIHOST_LPSENSE_G3 = 7,   	///< CSIHOST ---> LP Sense ---> FMIN1 + MUX --> FVF -- Pre Processing -- 2X2 --> MUX --> FMIN0, Pre Processing --> WB --> Demosaic --> FMIN1 Memory In
	LP_SENSE_PATH_IIF = 8,						///< IIF ---> LP Sense ---> FMIN1
	LP_SENSE_PATH_IIF_WB_DEMOSAIC_RGB2YUV = 9,   ///< IIF ---> WB --> Demosaic ---> RGB2YUV  ---> FMIN1
	LP_SENSE_PATH_CSIHOST_JPEG = 10,   			///< CSIHOST ---> LP Sense ---> FMIN1 + MUX --> FVF -- Pre Processing --> WB --> Demosaic --> RGB2YUV --> JPEG --> MUX --> FMIN0, Pre Processing --> FMIN1 Memory In
	LP_SENSE_PATH_IMGPROC_SENSE_JPEG = 11,   			///< iMAGE PROC ---> LP Sense ---> FMIN1 + MUX --> FVF -- Pre Processing --> WB --> Demosaic --> RGB2YUV --> JPEG --> MUX --> FMIN0, Pre Processing --> FMIN1 Memory In
	LP_SENSE_PATH_CSIHOST_STATISTICS = 12,			///< CSIHOST ---> LP Sense --->
	LP_SENSE_PATH_JPEG_LOOP = 13,						///< FMOUT Memory Out --> MUX --> FVF -> JPEG -> FMIN0 Memory In
	LP_SENSE_PATH_AUDIO = 14,						//DDF -->I2S
	LP_SENSE_PATH_IIF_JPEG = 15,                //< IIF ---> WB --> Demosaic ---> RGB2YUV  ---> JPEG --> FMIN0
	LP_SENSE_PATH_IMGRES_LPS_STS_DEMOSAIC_CDM = 16,  ///< iMAGE PROC -->  IMGRES---> MUX --> FVF -- Pre Processing -> Statistics/CDM, Demosaic --->Memory
	LP_SENSE_PATH_CSIHOST_LPS_STS_DEMOSAIC_CDM = 17,///<               CSIHOST ---> MUX --> FVF -- Pre Processing -> Statistics/CDM, Demosaic --->Memory
	LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED,	///< Module initialized, data path not configured yet
}en_lp_sense_data_paths;

typedef struct lp_sense_data_flow
{
	en_lp_sense_data_paths current_df;
	bool use_dma;
	en_lp_sense_csi_rx_id csi_id;
	bool use_programmer;
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
	uint8_t dmic_if_number;
	uint8_t audio_num_of_channels;
	bool vad_enable;
	uint32_t audio_block_size;
#endif
} st_lp_sense_data_flow;

//***************** Forward Declarations - locals  ******************
// Set mux for loop scenario

static void  set_scenario_mux(en_lp_sense_fmin0_in	fmin0_mux_select,
							  en_lp_sense_fmin1_in	fmin1_mux_select,
							  en_lp_sense_img_scr	sense_scr,
							  uint32_t				top_en);

// Common configuration of CSI HOST RX2
static void sense_csi_host_config(st_lp_sense_csihost_config *p_csi_host_config,
								  uint16_t					  frame_width,
								  uint16_t					  frame_height);

// check if programmer memory is overwritten by offset / size 
// offset in bytes 
// size in bytes 
// mem_2_validate   bits: 0x1 Programmer,   0x2 CDM
typedef enum sense_mem_type{
	PROGRAMMER_E 	 	= (0x1 << 0),
	CDM_E 	 			= (0x1 << 1),
}en_sense_mem_type;
static bool is_sense_mem_overwritten(en_sense_mem_type mem_2_validate, uint32_t offset, uint32_t size, uint8_t num_of_sub_buf);

// internal start stop loop scenario
static void start_loop_int(void);
static void stop_loop_int(void);

static void imgproc_sense_start();
static void imgproc_stop();

static void csi_host_start();
static void csi_host_stop();

static void iif_sense_start();
static void iif_sense_stop();

static void iif_sense_wb_demosaic_rgb2yuv_df_start(void);
static void iif_sense_wb_demosaic_rgb2yuv_df_stop(void);

static void csi_host_cdm_start();
static void csi_host_cdm_stop();

static void csi_host_lpsense_G3_start();
static void csi_host_lpsense_G3_stop();

static void csi_host_jpeg_df_start();
static void csi_host_jpeg_df_stop();

static void iif_jpeg_df_start();
static void iif_jpeg_df_stop();

static void imgproc_sense_jpeg_start();
static void imgproc_sense_jpeg_stop();

static void csi_host_lpsense_statistics_start();
static void csi_host_lpsense_statistics_stop();

static void fmout_sense_jpeg_start();
static void fmout_sense_jpeg_stop();

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
static void lpsense_audio_start(void);
static void lpsense_audio_stop(void);
#endif


// Init sense clocks
static int32_t sense_df_init_clock(en_lp_sense_df_clock_mode mode);

// internal start stop mem_2x2_cdm flow
static void sense_mem_2x2_cdm_df_start(void);
static void sense_mem_2x2_cdm_df_stop(void);

static void sense_mem_wb_demosaic_rgb2yuv_df_start(void);
static void sense_mem_wb_demosaic_rgb2yuv_df_stop(void);

static void imgres_lpsense_statistics_demosaic_cdm_start();
static void imgres_lpsense_statistics_demosaic_cdm_stop(void);

static void csi_host_lpsense_statistics_demosaic_cdm_start();
static void csi_host_lpsense_statistics_demosaic_cdm_stop(void);

//Configure JPEG flow when programmer is enabled
static void csi_host_jpeg_df_start_for_programmer();


//***************** Internal data ******************
static st_lp_sense_data_flow data_flow = {
	.current_df = LP_SENSE_NOT_INITIALIZED_NO_PATH,
	.use_dma = false,
	.use_programmer = false,
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
	.dmic_if_number = 0,
	.audio_num_of_channels = 0,
	.vad_enable = 0,
	.audio_block_size = 0,
#endif
};


//***************************************************
//***************** Implementation ******************
//***************************************************


/**
 * @brief	Initialize LP sense data flow
 *
 * @details Clocks Initialize/enable
 *
 * 			Modules Reset/take out of rest
 *
 * @param   mode: clock modes
 *
 * @return	HAL_STATUS_OK/HAL_ERROR_UNKNOWN
 * 			HAL_SENSE_ERROR_INIT_STATE
 */
int32_t hal_sense_df_init(en_lp_sense_df_clock_mode mode)
{
	if(data_flow.current_df != LP_SENSE_NOT_INITIALIZED_NO_PATH)
		return HAL_SENSE_ERROR_INIT_STATE;

	LOG_INFO(LOG_MOD_LP_SENSE, "LP Sense Init\n");

	data_flow.current_df = LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED;
	data_flow.use_programmer = false;

	if(sense_df_init_clock(mode) != HAL_STATUS_OK)
		return HAL_ERROR_UNKNOWN;

	en_image_sense_gear1_sw_reset sw_reset = IM_SENSE_RSTN | LP_SENSE_RSTN | CSI_RSTN | IM_IF_RSTN | JPEG_RSTN | STATISTICS_RSTN | PROGRAMMER_RSTN;
	lp_sense_reset(sw_reset);

	// clear all interrupt status bits
	lp_sense_lps_status_clear_bit(0xFFFFFFFF);
	img_sense_fvf_status1_clear_all();

	return HAL_STATUS_OK;
}

/**
 * @brief	Reset the IIF module
 *
 * @details Function to assert and deassert IIF reset
 *
 * @param   state : assert/deassert reset
 *
 * @return	HAL_STATUS_OK/HAL_ERROR_UNKNOWN
 * 			HAL_SENSE_ERROR_INIT_STATE
 */

int32_t hal_sense_iif_reset(bool state)
{
    lp_sense_iif_reset(state);
    return HAL_STATUS_OK;
}

/**
 * @brief	Get Fmin0 Sub buffer Index
 *
 * @details Get Sub buff index to find the active buffer from Fmin0 sub buffer array
 *
 * @param   index : To store sub buffer index
 *
 * @return	HAL_STATUS_OK/HAL_ERROR_UNKNOWN
 * 			HAL_SENSE_ERROR_INIT_STATE
 */
int32_t hal_sense_df_fmin0_get_subbuff_index(uint32_t *index)
{
	lp_sense_mif_fmin0_get_subbuff_index(index);

	return HAL_STATUS_OK;
}

/**
 * @brief	UN Initialize LP sense data flow
 *
 * @details	Disable LPS interrupts
 *
 * @param
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_UNINIT_STATE
 */
int32_t hal_sense_df_uninit(void)
{
	if(data_flow.current_df == LP_SENSE_NOT_INITIALIZED_NO_PATH)
		return HAL_SENSE_ERROR_UNINIT_STATE;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Un Init\n");

	data_flow.current_df = LP_SENSE_NOT_INITIALIZED_NO_PATH;

	// Disable interrupts
	img_sense_lps_int_set((en_image_sense_lps_int_cfg)0);

	// TODO: reset modules and disable clocks
	return HAL_STATUS_OK;
}

/**
 * @brief	Start data flow
 *
 * @details According to the active data flow, start it
 *
 * 			LP_SENSE_FVF_CFG0.FVF_ENABLE = 1
 * 			Release image interface reset signal.
 * 			If Saber is Camera master  Activate AON camera state machine.
 * 			Note that if Camera is not controlled by Saber,
 * 			an external frame indication signal (pulse) that is active prior to the first frame must be provided to Saber.
 *
 * @param
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_START_STATE
 */
int32_t hal_sense_df_start(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "hal_sense_df_start >>>\n");
	int32_t rc = HAL_STATUS_OK;

	if((data_flow.current_df == LP_SENSE_NOT_INITIALIZED_NO_PATH) || (data_flow.current_df == LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED))
		return HAL_SENSE_ERROR_START_STATE;

	// This is for various interrupt sources ,,, do not remove
	NVIC_EnableIRQ(LPSENSE_c0_IRQn );
	img_sense_fc_gen_enable(LP_SENSE_ENABLE);

	// Enable LP Sense DMA Interrupts
	if(data_flow.use_dma )
	{
		uint32_t int_cfg = DMA_ERR_SET_ALL;
		img_sense_lps_dma_int_set(int_cfg);
	}

	switch(data_flow.current_df)
	{
		case LP_SENSE_PATH_LOOP:
			start_loop_int();
		break;

		case LP_SENSE_PATH_IMGPROC_SENSE_MEM:
			imgproc_sense_start();
		break;

		case LP_SENSE_PATH_CSIHOST:
			csi_host_start();
		break;

		case LP_SENSE_PATH_IIF:
			iif_sense_start();
		break;

		case LP_SENSE_PATH_IIF_WB_DEMOSAIC_RGB2YUV:
			iif_sense_wb_demosaic_rgb2yuv_df_start();
		break;

		case LP_SENSE_PATH_MEM_2X2_CDM:
			sense_mem_2x2_cdm_df_start();
			break;

		case LP_SENSE_PATH_MEM_WB_DEMOSAIC_RGB2YUV:
			sense_mem_wb_demosaic_rgb2yuv_df_start();
			break;

		case LP_SENSE_PATH_CSIHOST_2X2_CDM:
			csi_host_cdm_start();
			break;

		case LP_SENSE_PATH_CSIHOST_LPSENSE_G3:
			csi_host_lpsense_G3_start();
			break;

		case LP_SENSE_PATH_CSIHOST_JPEG:
			if(data_flow.use_programmer) {
				csi_host_jpeg_df_start_for_programmer();
			} else {
				csi_host_jpeg_df_start();
			}
			break;

		case LP_SENSE_PATH_IMGPROC_SENSE_JPEG:
			imgproc_sense_jpeg_start();
			break;

		case LP_SENSE_PATH_CSIHOST_STATISTICS:
			csi_host_lpsense_statistics_start();
			break;

		case LP_SENSE_PATH_JPEG_LOOP:
			fmout_sense_jpeg_start();
			break;

		case LP_SENSE_PATH_IIF_JPEG:
			iif_jpeg_df_start();
			break;
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
	case LP_SENSE_PATH_AUDIO:
		lpsense_audio_start();
		break;
#endif
		case LP_SENSE_PATH_IMGRES_LPS_STS_DEMOSAIC_CDM:
			imgres_lpsense_statistics_demosaic_cdm_start();
			break;

		case LP_SENSE_PATH_CSIHOST_LPS_STS_DEMOSAIC_CDM:
			csi_host_lpsense_statistics_demosaic_cdm_start();
			break;

		default:
			LOG_DEBUG(LOG_MOD_LP_SENSE, "!!!!!Unknown flow %d\n", data_flow.current_df);
			rc = HAL_ERROR_UNKNOWN;

		break;
	}

	// Case programmer used, update programmer memory with current registers of the data flow
	if(data_flow.use_programmer)
	{
		lp_sense_programmer_init();
	}
	LOG_DEBUG(LOG_MOD_LP_SENSE, "hal_sense_df_start <<<\n");
	

	return rc;
}


/**
 * @brief	Stop data flow
 *
 * @details Stop data flow
 *
 * 			LP_SENSE_FVF_CFG0.FVF_ENABLE = 1
 *
 * @param
 *
 * @return	HAL_STATUS_OK
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_df_stop(void)
{
	int32_t rc = HAL_STATUS_OK;

	if((data_flow.current_df == LP_SENSE_NOT_INITIALIZED_NO_PATH) || (data_flow.current_df == LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED))
		return HAL_SENSE_ERROR_STOP_STATE;

	img_sense_fc_gen_enable(LP_SENSE_DISABLE); //  Module is not enabled

	NVIC_DisableIRQ(LPSENSE_c0_IRQn );

	// disable all interrupts for lp sense
	img_sense_lps_int_set((en_image_sense_lps_int_cfg)0);

	if(data_flow.use_dma )
	{
		uint32_t int_cfg = DMA_ERR_SET_ALL;
		img_sense_lps_dma_int_set(int_cfg);
	}

	switch(data_flow.current_df)
	{
		case LP_SENSE_PATH_LOOP:
			stop_loop_int();
		break;

		case LP_SENSE_PATH_IMGPROC_SENSE_MEM:
			imgproc_stop();
		break;

		case LP_SENSE_PATH_CSIHOST:
			csi_host_stop();
		break;
		
		case LP_SENSE_PATH_IIF:
			iif_sense_stop();
		break;

		case LP_SENSE_PATH_IIF_WB_DEMOSAIC_RGB2YUV:
			iif_sense_wb_demosaic_rgb2yuv_df_stop();
		break;

		case LP_SENSE_PATH_MEM_2X2_CDM:
			sense_mem_2x2_cdm_df_stop();
		break;

		case LP_SENSE_PATH_MEM_WB_DEMOSAIC_RGB2YUV:
			sense_mem_wb_demosaic_rgb2yuv_df_stop();
			break;

		case LP_SENSE_PATH_CSIHOST_2X2_CDM:
			csi_host_cdm_stop();
			break;

		case LP_SENSE_PATH_CSIHOST_LPSENSE_G3:
			csi_host_lpsense_G3_stop();
			break;

		case LP_SENSE_PATH_CSIHOST_JPEG:
			csi_host_jpeg_df_stop();
			break;
			
		case LP_SENSE_PATH_IMGPROC_SENSE_JPEG:
			imgproc_sense_jpeg_stop();
			break;

		case LP_SENSE_PATH_CSIHOST_STATISTICS:
			csi_host_lpsense_statistics_stop();
			break;

		case LP_SENSE_PATH_JPEG_LOOP:
			fmout_sense_jpeg_stop();
			break;

		case LP_SENSE_PATH_IIF_JPEG:
			iif_jpeg_df_stop();
			break;
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
	case LP_SENSE_PATH_AUDIO:
		lpsense_audio_stop();
		break;
#endif
		case LP_SENSE_PATH_IMGRES_LPS_STS_DEMOSAIC_CDM:
			imgres_lpsense_statistics_demosaic_cdm_stop();
			break;

		case LP_SENSE_PATH_CSIHOST_LPS_STS_DEMOSAIC_CDM:
			csi_host_lpsense_statistics_demosaic_cdm_stop();
			break;

		default:
			rc = HAL_ERROR_UNKNOWN;

		break;

		}

	//TODO: clean up for DMA transaction ?????????????????????????????????
	if(data_flow.use_dma )
		rc = lpsense_dma_stop(); // HAL_ERROR_CONFIG_DMA

	return rc;
}

/**
 * @brief re trigger one shot 
 * 
 * 		  in case of one shot enable, disable 
 * 		  enable the FC frame conversion for restarting 
 * 		  the FSM to wait for capture
*/
void hal_sense_one_shot_retrigger(void)
{
	img_sense_fc_gen_enable(LP_SENSE_DISABLE);	
	img_sense_fc_gen_enable(LP_SENSE_ENABLE);
}


void hal_sense_fmout_retrigger(void)
{
	lp_sense_mif_fmout_start();
}


////////////////////////////////////////////////////////////////////////////
/////////////////// SCENARIOS Configuration ////////////////////////////////
////////////////////////////////////////////////////////////////////////////

/**
 * @brief	Image Proc to LP Sense memory
 *
 * @details Data flow from Image PROC  To Sense memory - no use of DMA
 *
 * @param	p_df_csi_imgproc_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t hal_sense_imgproc_to_sense_dfconfig(st_csi_imgproc_sense *p_df_csi_imgproc_sense)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Improc 2 Sense Width<%d> Height<%d> Continous\n", p_df_csi_imgproc_sense->frame_width, p_df_csi_imgproc_sense->frame_height);

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_IMGPROC_SENSE_MEM;
	data_flow.use_dma = p_df_csi_imgproc_sense->use_dma;

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_csi_imgproc_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_csi_imgproc_sense->frame_height;
	//FVM_CFG0. IGNORE_LINE_CTL = 1: pixel stream at the input of the FVF does not include active line line_start and line_end controls.
	//One case where this may happen is  if no LS (Line Start) or LE (Line End) packets are transferred as part of CSI2 protocol (these packets are optional).
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = true;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_csi_imgproc_sense->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_csi_imgproc_sense->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = p_df_csi_imgproc_sense->is_single_shot;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Using FMIN1, Memory in, must stop before configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_csi_imgproc_sense->num_of_fmin_sub_buff;  //Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_csi_imgproc_sense->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_csi_imgproc_sense->frame_height*p_df_csi_imgproc_sense->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_csi_imgproc_sense->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;

	lp_sense_min1_gen_cfg.buff1_2_block_len = 0;
	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_csi_imgproc_sense->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	LOG_DEBUG(LOG_MOD_LP_SENSE, "num_of_fmin_sub_buff<%d> fmin1_b0_sub_siz<%d> buff0_block_len<%d> \n",
								 p_df_csi_imgproc_sense->num_of_fmin_sub_buff, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.buff0_block_len );

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if( rc != HAL_STATUS_OK)
		return rc;

	if(data_flow.use_dma)
	{
		uint32_t size = p_df_csi_imgproc_sense->frame_width * p_df_csi_imgproc_sense->frame_height;
		rc = lpsense_dma_start(	DMA_0,
								(lp_sense_min1_gen_cfg.buff0_start + LPS_MEM_BASE_ADDRESS),
								p_df_csi_imgproc_sense->dma_dest_addr,
								size,
								lp_sense_min1_gen_cfg.buff0_block_len,
								DMA_TRIG_LPSENSE_RDY1);
		if(rc != HAL_STATUS_OK)
			return rc;
	}


	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_PREPROCESS,
					 LP_SENSE_IMG_SCR_IMGPROC,
					 JPEG_MEM_PD | IPI_HALT_SRC_IMAGE_PROC);

	en_sense_mem_type mem_2_validate = 0;	// no PROGRAMMER_E, no CDM_E
	if( is_sense_mem_overwritten(mem_2_validate, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_csi_imgproc_sense->sense_callback);

	return HAL_STATUS_OK;
}


////////////////////////////////////////////////////////////////////////////
/////////////////// SCENARIOS Configuration ////////////////////////////////
////////////////////////////////////////////////////////////////////////////

/**
 * @brief	Image Proc -> JPEG -> LP Sense memory
 *
 * @details Data flow from Image PROC  To Sense memory - no use of DMA
 *
 * @param	st_lp_sense_df_jpeg
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
int32_t hal_sense_imgproc_to_sense_jpeg_dfconfig(st_csi_imgproc_jpeg_sense *p_df_cfg)
{
	int32_t rc = HAL_STATUS_OK;
	uint32_t frame_size = p_df_cfg->frame_height*p_df_cfg->frame_width;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure IMGPROC -> JPEG -> memory flow frame_size:%x\n", frame_size);

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_IMGPROC_SENSE_JPEG;
	data_flow.use_dma = p_df_cfg->use_dma;


	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_JPEG_CLK);
	clk_enable(LPS_JPEG_WRAP_CLK);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width = p_df_cfg->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_cfg->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 1;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1;
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_cfg->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_cfg->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = p_df_cfg->is_single_shot;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Set LP sense MUXes
	set_scenario_mux(LP_SENSE_FMIN0_JPEG, LP_SENSE_FMIN1_PREPROCESS, LP_SENSE_IMG_SCR_IMGPROC, IPI_HALT_SRC_IMG_PROC);

	// configure FMIN1 (raw image)
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;
	lp_sense_min1_gen_cfg.buff0_start = p_df_cfg->frame_raw_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = 0;
	lp_sense_min1_gen_cfg.buff2_start = 0;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  frame_size / 8;  	//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  0;  	//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; 		// LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0; 	// LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries

	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// configure FMIN0 (output of JPEG encoder)
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = 1;

	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_cfg->frame_jpeg_offset_in_bytes / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  frame_size / 8;  	//Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// White Balance
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = /*LP_SENSE_WHITE_BL_MODE_CONDUCT*/LP_SENSE_WHITE_BL_MODE_BYPASS;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 45;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 38;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;

	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	// Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_cfg->demosaic_mode;
	img_sense_demosaic_cfg(&demosaic_mode);

	// RGB2YUV
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = p_df_cfg->rgb2yuv_avg_on;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = p_df_cfg->rgb2yuv_out0_mode;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = p_df_cfg->rgb2yuv_out1_mode;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);

	// JPEG encoder
	st_image_sense_jpeg_encoder_cfg jpeg_encoder_cfg;
	jpeg_encoder_cfg.image_size = p_df_cfg->image_size;
	jpeg_encoder_cfg.input_type = p_df_cfg->input_type;

	rc = img_sense_jpeg_encoder_cfg(&jpeg_encoder_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_cfg->sense_callback);

	return HAL_STATUS_OK;
}
#endif

/**
 * @brief	Memory loop data flow: select and configure
 *
 * @details Configure loop data flow
 *
 * @param	p_df_echo
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_mem_loop_dfconfig(st_lp_sense_df_loop *p_df_loop)
{
	int32_t rc = HAL_STATUS_OK;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure LOOP\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_LOOP;
	data_flow.use_dma = p_df_loop->use_dma;

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_loop->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_loop->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_loop->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_loop->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = LP_SENSE_ENABLE;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Using FMIN1, Memory in, must stop before configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_loop->num_of_fmin_sub_buff; 		//Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_loop->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_loop->frame_height*p_df_loop->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_loop->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;

	lp_sense_min1_gen_cfg.buff1_2_block_len = 0;
	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_loop->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense buff0_block_len<%d> \n",lp_sense_min1_gen_cfg.buff0_block_len );

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	/**
	 *
	 * 	@details 	Write the frame that should be transmitted to FMout buffer
	 * 				Note: Do not enable FMout yet (keep LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 0)
	 * 				Enabling FMout will initiate transmitted the frame via FMout.
	 */
	st_lp_sense_mif_fmout_cfg	mif_fmout_cfg = {0};
	mif_fmout_cfg.mout_buff_start = p_df_loop->mout_start_offset_in_bytes / 8;
	mif_fmout_cfg.mout_buff_line_len = p_df_loop->frame_width;
	mif_fmout_cfg.mout_buff_num_of_lines = p_df_loop->frame_height;
	mif_fmout_cfg.mout_line_gap = 512; // The line gap should be long enough to ensure that image sense processing has a sufficient time interval between lines to conclude the current line processing
	rc = lp_sense_mif_fmout_cfg(&mif_fmout_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	if(data_flow.use_dma)
	{
		uint32_t size = p_df_loop->frame_width * p_df_loop->frame_height;
		rc = lpsense_dma_start(	DMA_0,
								(lp_sense_min1_gen_cfg.buff0_start + LPS_MEM_BASE_ADDRESS),
								p_df_loop->dma_dest_addr,
								size,
								lp_sense_min1_gen_cfg.buff0_block_len,
								DMA_TRIG_LPSENSE_RDY1);
		if(rc != HAL_STATUS_OK)
			return rc;
	}

	// Init image sense top, Set MUX to support simple echo/loop from out to in
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
			LP_SENSE_FMIN1_PREPROCESS,
			LP_SENSE_IMG_SCR_LP_SENSE_MEM,
			(JPEG_MEM_PD | CSI_MEM_PD));


	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_loop->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	Memory loop data flow for jpeg: select and configure
 *
 * @details Configure loop data flow
 *
 * @param	p_df_echo
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
int32_t hal_sense_mem_loop_jpeg_dfconfig(st_csi_imgproc_jpeg_sense *p_df_loop)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "hal_sense_mem_loop_jpeg_dfconfig >>> \n");
	int32_t rc = HAL_STATUS_OK;

	uint32_t frame_size = p_df_loop->frame_height*p_df_loop->frame_width;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure FMOUT -> JPEG -> FMIN0 flow frame_size:%x\n", frame_size);

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_JPEG_LOOP;
	data_flow.use_dma = p_df_loop->use_dma;


	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_JPEG_CLK);
	clk_enable(LPS_JPEG_WRAP_CLK);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width = p_df_loop->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_loop->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1;
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_loop->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_loop->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = p_df_loop->is_single_shot;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Set LP sense MUXes
	set_scenario_mux(LP_SENSE_FMIN0_JPEG, LP_SENSE_FMIN1_PREPROCESS, LP_SENSE_IMG_SCR_LP_SENSE_MEM, IPI_HALT_SRC_IMG_PROC);

	// Disable Fmin1 path
	lp_sense_mif_fmin1_b0_stop_cmd();
	lp_sense_mif_fmin1_b012_stop_cmd();

	// configure FMIN0 (output of JPEG encoder)
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = 1;

	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_loop->frame_jpeg_offset_in_bytes / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  frame_size / 8;  	//Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;


	/**
	 *
	 * 	@details 	Write the frame that should be transmitted to FMout buffer
	 * 				Note: Do not enable FMout yet (keep LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 0)
	 * 				Enabling FMout will initiate transmitted the frame via FMout.
	 */
	st_lp_sense_mif_fmout_cfg	mif_fmout_cfg = {0};
	mif_fmout_cfg.mout_buff_start = p_df_loop->mout_start_offset_in_bytes / 8;
	mif_fmout_cfg.mout_buff_line_len = p_df_loop->frame_width;
	mif_fmout_cfg.mout_buff_num_of_lines = p_df_loop->frame_height;
	mif_fmout_cfg.mout_line_gap = 512; // The line gap should be long enough to ensure that image sense processing has a sufficient time interval between lines to conclude the current line processing
	rc = lp_sense_mif_fmout_cfg(&mif_fmout_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// White Balance
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = LP_SENSE_WHITE_BL_MODE_BYPASS;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 45;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 38;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;

	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	// Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_loop->demosaic_mode;
	img_sense_demosaic_cfg(&demosaic_mode);

	// RGB2YUV
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = p_df_loop->rgb2yuv_avg_on;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = p_df_loop->rgb2yuv_out0_mode;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = p_df_loop->rgb2yuv_out1_mode;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);

	// JPEG encoder
	st_image_sense_jpeg_encoder_cfg jpeg_encoder_cfg;
	jpeg_encoder_cfg.image_size = p_df_loop->image_size;
	jpeg_encoder_cfg.input_type = p_df_loop->input_type;

	rc = img_sense_jpeg_encoder_cfg(&jpeg_encoder_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_loop->sense_callback);

	LOG_DEBUG(LOG_MOD_LP_SENSE, "hal_sense_mem_loop_jpeg_dfconfig <<< \n");

	return HAL_STATUS_OK;
}
#endif

/**
 * @brief	IIF sensor path flow for jpeg: select and configure
 *
 * @details Configure IIF -> JPEG path
 *
 * @param	p_df_iif_jpeg
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 * */
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
int32_t hal_sense_iif_sense_jpeg_dfconfig(st_lp_sense_df_iif_jpeg_mem *p_df_iif_jpeg)
{
	int32_t rc;
	uint32_t frame_size = p_df_iif_jpeg->frame_height * p_df_iif_jpeg->frame_width;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure IIF to JPEG\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;
	data_flow.current_df = LP_SENSE_PATH_IIF_JPEG;
	data_flow.use_dma = p_df_iif_jpeg->use_dma;
	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMGIFC_CLK);
	clk_enable(LPS_JPEG_CLK);
	clk_enable(LPS_JPEG_WRAP_CLK);

	// configure pinmux for iif
	board_configure_iif_pinmux();

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_iif_jpeg->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_iif_jpeg->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = false;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
													FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_iif_jpeg->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_iif_jpeg->frame_height;
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	//To capture frames continuously in G1
	image_sense_fc_gen_cfg.single_shot_en = false;
#else
	image_sense_fc_gen_cfg.single_shot_en = p_df_iif_jpeg->is_single_shot;
#endif
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Set LP sense MUXes
	set_scenario_mux(LP_SENSE_FMIN0_JPEG, LP_SENSE_FMIN1_PREPROCESS, LP_SENSE_IMG_SCR_IMAGE_INTERFACE, 0);

	// configure FMIN1 (raw image)
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;

	//Capture only raw frame for Preroll usecase
	lp_sense_min1_gen_cfg.buff0_start = p_df_iif_jpeg->frame_raw_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = 0;
	lp_sense_min1_gen_cfg.buff2_start = 0;

	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  frame_size / 8;      //Counts 64-bit memory entries
	//Capture only raw frame for Preroll usecase
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  0;
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0;      // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0;   // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries

	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// configure FMIN0 (output of JPEG encoder)
	lp_sense_mif_fmin0_stop_cmd();
	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;

	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = p_df_iif_jpeg->fmin0_sub_buff_count;
	lp_sense_min0_gen_cfg.fmin_buff_start = (p_df_iif_jpeg->frame_raw_offset_in_bytes + frame_size)  / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  (p_df_iif_jpeg->fmin0_sub_buff_size/8); //Counts 64-bit memory entries.
	lp_sense_min0_gen_cfg.sub_buf_index_adr = (FMIN0_SUB_BUF_INDEX_ADR_OFFSET)/0x4; //Counts 32 bit memory entries
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// White Balance
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = p_df_iif_jpeg->wb_mode;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = p_df_iif_jpeg->wb_p00_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = p_df_iif_jpeg->wb_p00_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = p_df_iif_jpeg->wb_p01_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = p_df_iif_jpeg->wb_p01_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = p_df_iif_jpeg->wb_p10_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = p_df_iif_jpeg->wb_p10_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = p_df_iif_jpeg->wb_p11_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = p_df_iif_jpeg->wb_p11_exponent;

	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	// Demosaic
	st_image_sense_demosaic_cfg demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_iif_jpeg->demosaic_mode;
	img_sense_demosaic_cfg(&demosaic_mode);

	// RGB2YUV
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = p_df_iif_jpeg->rgb2yuv_avg_on;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = p_df_iif_jpeg->rgb2yuv_out0_mode;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = p_df_iif_jpeg->rgb2yuv_out1_mode;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);

	// JPEG encoder
	st_image_sense_jpeg_encoder_cfg jpeg_encoder_cfg;
	jpeg_encoder_cfg.image_size = p_df_iif_jpeg->image_size;
	jpeg_encoder_cfg.input_type = p_df_iif_jpeg->input_type;

	rc = img_sense_jpeg_encoder_cfg(&jpeg_encoder_cfg);
	if(rc != HAL_STATUS_OK) {
		LOG_DEBUG(LOG_MOD_GENERIC,"img_sense_jpeg_encoder_cfg failed \n");
		return rc;
	}

	//configure image interface
	st_image_sense_iif_cfg image_sense_iif_cfg;
	if (p_df_iif_jpeg->iif_type == LP_SENSE_IIF_SERIAL)
	{
		LOG_DEBUG(LOG_MOD_GENERIC,"Inside interface type serial\n");
		image_sense_iif_cfg.iif_cfg0.interface_type = p_df_iif_jpeg->iif_type; // serial
		image_sense_iif_cfg.iif_cfg0.input_width  = p_df_iif_jpeg->iif_bit_depth;
		image_sense_iif_cfg.iif_cfg0.pack_mode  = p_df_iif_jpeg->pack_mode;
		image_sense_iif_cfg.iif_cfg0.start_of_frame_header_exist = p_df_iif_jpeg->start_of_frame_header_exist;
		image_sense_iif_cfg.iif_cfg0.end_of_frame_header_exist = p_df_iif_jpeg->end_of_frame_header_exist;
		image_sense_iif_cfg.iif_cfg0.data_header_exist = p_df_iif_jpeg->data_header_exist;
		image_sense_iif_cfg.iif_cfg0.data_header_last_index = p_df_iif_jpeg->data_header_last_index;
		image_sense_iif_cfg.iif_cfg0.error_check_enable = p_df_iif_jpeg->error_check_enable;

		image_sense_iif_cfg.iif_cfg1.start_of_frame_header_last_index = p_df_iif_jpeg->start_of_frame_header_last_index;
		image_sense_iif_cfg.iif_cfg1.end_of_frame_header_last_index = p_df_iif_jpeg->end_of_frame_header_last_index;

	}
	else {
		LOG_DEBUG(LOG_MOD_GENERIC,"Inside interface type parallel\n");
		image_sense_iif_cfg.iif_cfg0.interface_type = p_df_iif_jpeg->iif_type;
		image_sense_iif_cfg.iif_cfg0.input_width  = p_df_iif_jpeg->iif_bit_depth;
	}

	image_sense_iif_cfg.iif_cfg1.last_col_index = p_df_iif_jpeg->frame_width - 1;
	image_sense_iif_cfg.iif_cfg1.last_row_index = p_df_iif_jpeg->frame_height - 1;

	img_sense_iif_configure(&image_sense_iif_cfg);

	st_image_sense_iif_header image_sense_iif_header;
	if (image_sense_iif_cfg.iif_cfg0.interface_type == LP_SENSE_IIF_SERIAL)
	{
		LOG_DEBUG(LOG_MOD_GENERIC, "Calling img_sense_iif_header API\n");
		image_sense_iif_header.start_of_frame_header_value_096_127_cfg = p_df_iif_jpeg->start_of_frame_header_value_096_127_cfg;
		image_sense_iif_header.start_of_frame_header_value_064_095_cfg = p_df_iif_jpeg->start_of_frame_header_value_064_095_cfg;
		image_sense_iif_header.start_of_frame_header_value_032_063_cfg = p_df_iif_jpeg->start_of_frame_header_value_032_063_cfg;
		image_sense_iif_header.start_of_frame_header_value_000_031_cfg = p_df_iif_jpeg->start_of_frame_header_value_000_031_cfg;

		image_sense_iif_header.end_of_frame_header_value_096_127_cfg = p_df_iif_jpeg->end_of_frame_header_value_096_127_cfg;
		image_sense_iif_header.end_of_frame_header_value_064_095_cfg = p_df_iif_jpeg->end_of_frame_header_value_064_095_cfg;
		image_sense_iif_header.end_of_frame_header_value_032_063_cfg = p_df_iif_jpeg->end_of_frame_header_value_032_063_cfg;
		image_sense_iif_header.end_of_frame_header_value_000_031_cfg = p_df_iif_jpeg->end_of_frame_header_value_000_031_cfg;

		image_sense_iif_header.data_header_value_096_127_cfg = p_df_iif_jpeg->data_header_value_096_127_cfg;
		image_sense_iif_header.data_header_value_064_095_cfg = p_df_iif_jpeg->data_header_value_064_095_cfg;
		image_sense_iif_header.data_header_value_032_063_cfg = p_df_iif_jpeg->data_header_value_032_063_cfg;
		image_sense_iif_header.data_header_value_000_031_cfg = p_df_iif_jpeg->data_header_value_000_031_cfg;

		image_sense_iif_header.start_of_frame_header_mask_096_127_cfg = p_df_iif_jpeg->start_of_frame_header_mask_096_127_cfg;
		image_sense_iif_header.start_of_frame_header_mask_064_095_cfg = p_df_iif_jpeg->start_of_frame_header_mask_064_095_cfg;
		image_sense_iif_header.start_of_frame_header_mask_032_063_cfg = p_df_iif_jpeg->start_of_frame_header_mask_032_063_cfg;
		image_sense_iif_header.start_of_frame_header_mask_000_031_cfg = p_df_iif_jpeg->start_of_frame_header_mask_000_031_cfg;

		image_sense_iif_header.end_of_frame_header_mask_096_127_cfg = p_df_iif_jpeg->end_of_frame_header_mask_096_127_cfg;
		image_sense_iif_header.end_of_frame_header_mask_064_095_cfg = p_df_iif_jpeg->end_of_frame_header_mask_064_095_cfg;
		image_sense_iif_header.end_of_frame_header_mask_032_063_cfg = p_df_iif_jpeg->end_of_frame_header_mask_032_063_cfg;
		image_sense_iif_header.end_of_frame_header_mask_000_031_cfg = p_df_iif_jpeg->end_of_frame_header_mask_000_031_cfg;

		image_sense_iif_header.data_header_mask_096_127_cfg = p_df_iif_jpeg->data_header_mask_096_127_cfg;
		image_sense_iif_header.data_header_mask_064_095_cfg = p_df_iif_jpeg->data_header_mask_064_095_cfg;
		image_sense_iif_header.data_header_mask_032_063_cfg = p_df_iif_jpeg->data_header_mask_032_063_cfg;
		image_sense_iif_header.data_header_mask_000_031_cfg = p_df_iif_jpeg->data_header_mask_000_031_cfg;

		img_sense_iif_header_update(&image_sense_iif_header);
	}

	data_flow.use_programmer = p_df_iif_jpeg->use_programmer;
	if(data_flow.use_programmer)
	{
		// Validate offset and size of block
		if (is_sense_mem_overwritten(PROGRAMMER_E, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
			return HAL_ERROR_UNKNOWN;
	}

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_iif_jpeg->sense_callback);

	return HAL_STATUS_OK;

}
#endif

/**
 * @brief	Memory loop data flow: select and configure
 *
 * @details Configure IIF wb_demosaic_RGB2YUV FMin1 data flow
 *
 * @param	p_df_iif_sense - structure including all required configurable parameters for this flow
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_iif_sense_wb_rgb2yuv_dfconfig(st_lp_sense_df_iif_mem *p_df_iif_sense)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure IIF to RGB2YUV\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_IIF_WB_DEMOSAIC_RGB2YUV;
	data_flow.use_dma = p_df_iif_sense->use_dma;


	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_IMGIFC_CLK);

	// configure pinmux for iif
	board_configure_iif_pinmux();

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_iif_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_iif_sense->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = false;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_iif_sense->fc_block_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_iif_sense->fc_block_height;
	image_sense_fc_gen_cfg.single_shot_en = false;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg;
	image_sense_pre_proc_cfg.window_en = p_df_iif_sense->is_window_enable;
	image_sense_pre_proc_cfg.frame_drop_ratio = 0;
	image_sense_pre_proc_cfg.win_start_h = 0;
	image_sense_pre_proc_cfg.win_start_v = 0;
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	//configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_iif_sense->num_of_fmin_sub_buff; 		//Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_iif_sense->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = p_df_iif_sense->fmin1_b1_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff2_start = p_df_iif_sense->fmin1_b2_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_iif_sense->fc_block_width*p_df_iif_sense->fc_block_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  (p_df_iif_sense->fc_block_width*p_df_iif_sense->fc_block_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_iif_sense->fc_block_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff1_2_block_len = p_df_iif_sense->fc_block_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff1_2_block_len = lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size;

	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_iif_sense->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// Init image sense top, Set MUX to support FMIN1 RGB2YUV and IIF
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_RGB2YUV,
					 LP_SENSE_IMG_SCR_IMAGE_INTERFACE,
					 JPEG_MEM_PD | IPI_HALT_SRC_FVF);

	//WB
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = LP_SENSE_WHITE_BL_MODE_BYPASS;

	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;
	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	//Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;

	img_sense_demosaic_cfg(&demosaic_mode);

	//rgb2yuv
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = 0;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_DISABLE;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);


	//configure image interface
	st_image_sense_iif_cfg image_sense_iif_cfg;
	image_sense_iif_cfg.iif_cfg0.interface_type = p_df_iif_sense->iif_type;
	image_sense_iif_cfg.iif_cfg0.input_width    = p_df_iif_sense->iif_bit_depth;

	image_sense_iif_cfg.iif_cfg1.last_col_index = p_df_iif_sense->frame_width - 1;
	image_sense_iif_cfg.iif_cfg1.last_row_index = p_df_iif_sense->frame_height - 1;

	img_sense_iif_configure(&image_sense_iif_cfg);

	data_flow.use_programmer = p_df_iif_sense->use_programmer;

	en_sense_mem_type mem_2_validate=0;
	if(data_flow.use_programmer)
	{	// Validate offset and size of block
		mem_2_validate = PROGRAMMER_E;
	}
	if( is_sense_mem_overwritten(mem_2_validate, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_iif_sense->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	IIF to LP Sense memory
 *
 * @details Data flow from IIF using direct API
 *
 * @param	p_df_iif_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t hal_sense_iif_sense_dfconfig(st_lp_sense_df_iif_mem *p_df_iif_sense)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure IIF to Sense\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_IIF;
	data_flow.use_dma = p_df_iif_sense->use_dma;


	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_IMGIFC_CLK);

	// configure pinmux for iif
	board_configure_iif_pinmux();

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_iif_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_iif_sense->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = false;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_iif_sense->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_iif_sense->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = false;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Using FMIN1, Memory in, must stop before configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_iif_sense->num_of_fmin_sub_buff; 		//Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_iif_sense->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_iif_sense->frame_height*p_df_iif_sense->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	lp_sense_min1_gen_cfg.buff1_2_block_len = 0;
	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_iif_sense->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	if(data_flow.use_dma)
	{
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_iif_sense->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
		//lp_sense_min1_gen_cfg.buff1_2_block_len = p_df_csi_sense->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	}
	else
	{
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;
		//lp_sense_min1_gen_cfg.buff1_2_block_len = lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size;
	}

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense buff0_block_len<%d> \n",lp_sense_min1_gen_cfg.buff0_block_len );

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0;
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if( rc != HAL_STATUS_OK)
		return rc;

	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_PREPROCESS,
					 LP_SENSE_IMG_SCR_IMAGE_INTERFACE,
					 JPEG_MEM_PD | IPI_HALT_SRC_FVF); // IPI_HALT_SRC_FVF to emphasis we use SRC as FVF

	//configure image interface
	st_image_sense_iif_cfg image_sense_iif_cfg;
	image_sense_iif_cfg.iif_cfg0.interface_type = p_df_iif_sense->iif_type;
	image_sense_iif_cfg.iif_cfg0.input_width    = p_df_iif_sense->iif_bit_depth;

	image_sense_iif_cfg.iif_cfg1.last_col_index = p_df_iif_sense->frame_width - 1;
	image_sense_iif_cfg.iif_cfg1.last_row_index = p_df_iif_sense->frame_height - 1;

	img_sense_iif_configure(&image_sense_iif_cfg);

	data_flow.use_programmer = p_df_iif_sense->use_programmer;
	en_sense_mem_type mem_2_validate = 0;
	if(data_flow.use_programmer)
	{	// Validate offset and size of block
		mem_2_validate = PROGRAMMER_E;
	}
	if( is_sense_mem_overwritten(mem_2_validate, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_iif_sense->sense_callback);

	return HAL_STATUS_OK;
}


/**
 * @brief	CSI HOST to LP Sense memory
 *
 * @details Data flow from CSI HOST RX2 using direct API
 * 			of dw_mipi* via the LP Sense and to the LP sense memory
 * 			CSI HOST To Sense memory - no use of DMA
 *
 * @param	p_df_csi_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t hal_sense_csihost_sense_dfconfig(st_lp_sense_df_csihost_mem *p_df_csi_sense)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure CSI HOST to Sense\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST;
	data_flow.use_dma = p_df_csi_sense->use_dma;


	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);

	// Disalbe IPI to pixel while configuring 
	lp_sense_ipi_enable(false);	
	
	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_csi_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_csi_sense->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = false;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_csi_sense->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_csi_sense->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = false;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Using FMIN1, Memory in, must stop before configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_csi_sense->num_of_fmin_sub_buff; 		//Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_csi_sense->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_csi_sense->frame_height*p_df_csi_sense->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	lp_sense_min1_gen_cfg.buff1_2_block_len = 0;
	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_csi_sense->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	if(data_flow.use_dma)
	{
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_csi_sense->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
		//lp_sense_min1_gen_cfg.buff1_2_block_len = p_df_csi_sense->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	}
	else
	{
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;
		//lp_sense_min1_gen_cfg.buff1_2_block_len = lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size;
	}
		
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense buff0_block_len<%d> \n",lp_sense_min1_gen_cfg.buff0_block_len );

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0;
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if( rc != HAL_STATUS_OK)
		return rc;

	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_PREPROCESS,
					 LP_SENSE_IMG_SCR_IPI,
					 (JPEG_MEM_PD | IPI_HALT_SRC_FVF)); // IPI_HALT_SRC_FVF to emphasis we use SRC as FVF

	lp_sense_ipi_enable(true);

	// CSI HOST
	sense_csi_host_config(&p_df_csi_sense->csi_host_config, p_df_csi_sense->frame_width, p_df_csi_sense->frame_height);

	data_flow.use_programmer = p_df_csi_sense->use_programmer;
	en_sense_mem_type mem_2_validate=0;
	if(data_flow.use_programmer)
	{	// Validate offset and size of block
		mem_2_validate = PROGRAMMER_E;
	}
	if( is_sense_mem_overwritten(mem_2_validate, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;


	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_csi_sense->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	CSI HOST to LP Sense memory + CDM
 *
 * @details Data flow from CSI HOST RX2 using direct API
 * 			of dw_mipi* via the LP Sense and to the LP sense memory
 * 			CSI HOST To Sense memory - no use of DMA
 *
 * @param	p_df_csi_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t hal_sense_csihost_sense_cdm_dfconfig(st_lp_sense_df_csihost_cdm_mem *p_df_csi_sense)
{
	int32_t rc;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure CSI HOST to Sense\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST_2X2_CDM;
	data_flow.use_dma = p_df_csi_sense->use_dma;

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);

	// Disalbe IPI to pixel while configuring
	lp_sense_ipi_enable(false);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_csi_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_csi_sense->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_csi_sense->pre_proc_frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_csi_sense->pre_proc_frame_height;
	image_sense_fc_gen_cfg.single_shot_en = false;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	image_sense_pre_proc_cfg.window_en = p_df_csi_sense->window_en;
	image_sense_pre_proc_cfg.win_start_h = p_df_csi_sense->win_start_h;
	image_sense_pre_proc_cfg.win_start_v = p_df_csi_sense->win_start_v;
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);


	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_PREPROCESS,
					 LP_SENSE_IMG_SCR_IPI,
					 (JPEG_MEM_PD | IPI_HALT_SRC_FVF)); // IPI_HALT_SRC_FVF to emphasis we use SRC as FVF

	lp_sense_ipi_enable(true);

	// CSI HOST
	sense_csi_host_config(&p_df_csi_sense->csi_host_config, p_df_csi_sense->frame_width, p_df_csi_sense->frame_height);

	// initiate 2x2 block
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};

	lp_sense_block_2x2_cfg.block_2x2_out0_mode = p_df_csi_sense->block_2x2_out0_mode;
	lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;			//no output to Statistics module
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);

	//Init CDM registers
	st_image_sense_cdm_cfg  image_sense_cdm_config = {0};
	if(lp_sense_block_2x2_cfg.block_2x2_out0_mode == BLOCK_2X2_OUT0_MODE_BYPASS)
	{
		image_sense_cdm_config.frame_width = p_df_csi_sense->pre_proc_frame_width - 1;
		image_sense_cdm_config.frame_height = p_df_csi_sense->pre_proc_frame_height - 1;
	}
	else
	{
		image_sense_cdm_config.frame_width = p_df_csi_sense->pre_proc_frame_width/2 - 1;
		image_sense_cdm_config.frame_height = p_df_csi_sense->pre_proc_frame_height/2 - 1;
	}

	image_sense_cdm_config.bypass_erosion = p_df_csi_sense->bypass_erosion;
	image_sense_cdm_config.min_dist = p_df_csi_sense->min_dist;
	image_sense_cdm_config.reactance = p_df_csi_sense->reactance;
	image_sense_cdm_config.relaxation = p_df_csi_sense->relaxation;
	image_sense_cdm_config.tolerance = p_df_csi_sense->tolerance;
	image_sense_cdm_config.erose_thresh = p_df_csi_sense->erose_thresh;
	image_sense_cdm_config.hot_pix_thresh = p_df_csi_sense->hot_pix_thresh;
	image_sense_cdm_config.num_hot_pix_bin_x_thresh = p_df_csi_sense->num_hot_pix_bin_x_thresh;
	image_sense_cdm_config.num_hot_pix_bin_y_thresh = p_df_csi_sense->num_hot_pix_bin_y_thresh;
	image_sense_cdm_config.consec_hot_bins_x = p_df_csi_sense->consec_hot_bins_x;
	image_sense_cdm_config.consec_hot_bins_y = p_df_csi_sense->consec_hot_bins_y;

	image_sense_cdm_config.cdm_enable = LP_SENSE_ENABLE;
	img_sense_cdm_configure(&image_sense_cdm_config, NULL, 0);

	//=============
	// Using FMIN0, Memory in, must stop before configure FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = 1;

	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_csi_sense->fmin0_offset_in_bytes / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  (image_sense_cdm_config.frame_width*image_sense_cdm_config.frame_height) / 8;  //Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min0_gen_cfg.buff_block_len = image_sense_cdm_config.frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min0_gen_cfg.buff_block_len = lp_sense_min0_gen_cfg.fmin_sub_buff_size;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	data_flow.use_programmer = p_df_csi_sense->use_programmer;

	uint8_t mem_type = CDM_E;	// validate CDM mem is not overwritten
	if(data_flow.use_programmer)
		mem_type |= PROGRAMMER_E; // validate Programmer mem is not overwritten
	
	if( is_sense_mem_overwritten(mem_type, lp_sense_min0_gen_cfg.fmin_buff_start, lp_sense_min0_gen_cfg.fmin_sub_buff_size, lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;

	//=============
	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_csi_sense->sense_callback);

	return HAL_STATUS_OK;
}


/**
 * @brief	hal_sense_programmer_init
 *
 * @details Configure programmer, based on current configured data flow
 * @param	void
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_NOT_INITIAZLIZED
 */
int32_t hal_sense_programmer_init(void)
{
	lp_sense_programmer_init();

	return HAL_STATUS_OK;
}

/**
 * @brief	Debug scenario: LP Sense memory FMout -> mux -> FVF -> PreProcessing -> 2x2 -> mux - FMin0
 * 																						-> CDM
 *
 * @details Configure data flow
 *
 * @param	p_df_mem_2x2_cdm
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_mem_2x2_cdm_dfconfig(st_lp_sense_df_mem_2x2_cdm *p_df_mem_2x2_cdm)
{
	int32_t rc = HAL_STATUS_OK;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure path: memory, 2x2, cdm\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_MEM_2X2_CDM;
	data_flow.use_dma = p_df_mem_2x2_cdm->use_dma;

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_mem_2x2_cdm->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_mem_2x2_cdm->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_mem_2x2_cdm->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_mem_2x2_cdm->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = LP_SENSE_DISABLE;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// initiate 2x2 block
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};

	lp_sense_block_2x2_cfg.block_2x2_out0_mode = p_df_mem_2x2_cdm->block_2x2_out0_mode;
	lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;			//no output to Statistics module
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);

	// Using FMIN0, Memory in, must stop before configure FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = p_df_mem_2x2_cdm->fmin0_line_padding;
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = p_df_mem_2x2_cdm->num_of_fmin0_sub_buff;

	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_mem_2x2_cdm->fmin0_offset_in_bytes / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  (p_df_mem_2x2_cdm->frame_height*p_df_mem_2x2_cdm->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min0_gen_cfg.buff_block_len = p_df_mem_2x2_cdm->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min0_gen_cfg.buff_block_len = lp_sense_min0_gen_cfg.fmin_sub_buff_size;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	/**
	 *
	 * 	@details 	Write the frame that should be transmitted to FMout buffer
	 * 				Note: Do not enable FMout yet (keep LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 0)
	 * 				Enabling FMout will initiate transmitted the frame via FMout.
	 */
	st_lp_sense_mif_fmout_cfg	mif_fmout_cfg = {0};
	mif_fmout_cfg.mout_buff_start = p_df_mem_2x2_cdm->mout_start_offset_in_bytes / 8;
	mif_fmout_cfg.mout_buff_line_len = p_df_mem_2x2_cdm->frame_width;
	mif_fmout_cfg.mout_buff_num_of_lines = p_df_mem_2x2_cdm->frame_height;
	mif_fmout_cfg.mout_line_gap = 0x3ff; // The line gap should be long enough to ensure that image sense processing has a sufficient time interval between lines to conclude the current line processing
	rc = lp_sense_mif_fmout_cfg(&mif_fmout_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	if(data_flow.use_dma)
	{
		uint32_t size = p_df_mem_2x2_cdm->frame_width * p_df_mem_2x2_cdm->frame_height;
		rc = lpsense_dma_start(	DMA_0,
								(lp_sense_min0_gen_cfg.fmin_buff_start + LPS_MEM_BASE_ADDRESS),
								p_df_mem_2x2_cdm->dma_dest_addr,
								size,
								lp_sense_min0_gen_cfg.buff_block_len,
								DMA_TRIG_LPSENSE_RDY1);
		if(rc != HAL_STATUS_OK)
			return rc;
	}

	// Init image sense top, Set FVF source and FMIN0/1 source muxes
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
			LP_SENSE_FMIN1_PREPROCESS,
			LP_SENSE_IMG_SCR_LP_SENSE_MEM,
			(JPEG_MEM_PD | CSI_MEM_PD | IPI_HALT_SRC_FVF));


	//Init CDM registers
	st_image_sense_cdm_cfg  image_sense_cdm_config = {0};
	if(lp_sense_block_2x2_cfg.block_2x2_out0_mode == BLOCK_2X2_OUT0_MODE_BYPASS)
	{
		image_sense_cdm_config.frame_width = p_df_mem_2x2_cdm->frame_width - 1;
		image_sense_cdm_config.frame_height = p_df_mem_2x2_cdm->frame_height - 1;
	}
	else
	{
		image_sense_cdm_config.frame_width = p_df_mem_2x2_cdm->frame_width/2 - 1;
		image_sense_cdm_config.frame_height = p_df_mem_2x2_cdm->frame_height/2 - 1;
	}

	image_sense_cdm_config.bypass_erosion = p_df_mem_2x2_cdm->bypass_erosion;
	image_sense_cdm_config.min_dist = p_df_mem_2x2_cdm->min_dist;
	image_sense_cdm_config.reactance = p_df_mem_2x2_cdm->reactance;
	image_sense_cdm_config.relaxation = p_df_mem_2x2_cdm->relaxation;
	image_sense_cdm_config.tolerance = p_df_mem_2x2_cdm->tolerance;
	image_sense_cdm_config.erose_thresh = p_df_mem_2x2_cdm->erose_thresh;
	image_sense_cdm_config.hot_pix_thresh = p_df_mem_2x2_cdm->hot_pix_thresh;
	image_sense_cdm_config.num_hot_pix_bin_x_thresh = p_df_mem_2x2_cdm->num_hot_pix_bin_x_thresh;
	image_sense_cdm_config.num_hot_pix_bin_y_thresh = p_df_mem_2x2_cdm->num_hot_pix_bin_y_thresh;
	image_sense_cdm_config.consec_hot_bins_x = p_df_mem_2x2_cdm->consec_hot_bins_x;
	image_sense_cdm_config.consec_hot_bins_y = p_df_mem_2x2_cdm->consec_hot_bins_y;

	image_sense_cdm_config.cdm_enable = 0;
	img_sense_cdm_configure(&image_sense_cdm_config, p_df_mem_2x2_cdm->p_cdm_threshold_buffer, p_df_mem_2x2_cdm->cdm_threshold_buffer_size);

	//Enable CDM (LP_SENSE_CDM_CFG.CDM_ENABLE).
	img_sense_cdm_enable(LP_SENSE_ENABLE);

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_mem_2x2_cdm->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	Memory loop data flow: select and configure
 *
 * @details Configure FMout wb_demosaic_RGB2YUV FMin1 data flow
 *
 * @param	p_df_cfg - structure including all required configurable parameters for this flow
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_wb_demosaic_RGB2YUV_dfconfig(st_lp_sense_df_WB_Demosaic_RGB2YUV *p_df_cfg)
{
	int32_t rc = HAL_STATUS_OK;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure FMout wb_demosaic_RGB2YUV FMin1 data flow\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_MEM_WB_DEMOSAIC_RGB2YUV;
	data_flow.use_dma = p_df_cfg->use_dma;

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_cfg->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_cfg->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_cfg->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_cfg->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = LP_SENSE_DISABLE;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	//configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = p_df_cfg->num_of_fmin_sub_buff; 		//Only one buffer used RAW8 here
	lp_sense_min1_gen_cfg.buff0_start = p_df_cfg->fmin1_b0_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = p_df_cfg->fmin1_b1_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff2_start = p_df_cfg->fmin1_b2_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  (p_df_cfg->frame_height*p_df_cfg->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  (p_df_cfg->frame_height*p_df_cfg->frame_width) / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff0_block_len = p_df_cfg->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff0_block_len = lp_sense_min1_gen_cfg.fmin1_b0_sub_size;

	if(data_flow.use_dma)
		lp_sense_min1_gen_cfg.buff1_2_block_len = p_df_cfg->frame_width/8; //   in units of 64-bit buffer entries BLOCK_LEN = Line length
	else
		lp_sense_min1_gen_cfg.buff1_2_block_len = lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size;

	lp_sense_min1_gen_cfg.sub_buf_index_adr = p_df_cfg->fmin1_sub_buf_offset_adr / 4; // Counts in 32bit memory entries

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	//configure FMOUT
	st_lp_sense_mif_fmout_cfg	mif_fmout_cfg = {0};
	mif_fmout_cfg.mout_buff_start = p_df_cfg->mout_start_offset_in_bytes / 8;
	mif_fmout_cfg.mout_buff_line_len = p_df_cfg->frame_width;
	mif_fmout_cfg.mout_buff_num_of_lines = p_df_cfg->frame_height;
	mif_fmout_cfg.mout_line_gap = 512; // The line gap should be long enough to ensure that image sense processing has a sufficient time interval between lines to conclude the current line processing
	rc = lp_sense_mif_fmout_cfg(&mif_fmout_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	if(data_flow.use_dma)
	{
		uint32_t size = p_df_cfg->frame_width * p_df_cfg->frame_height;
		rc = lpsense_dma_start(	DMA_0,
								(lp_sense_min1_gen_cfg.buff0_start + LPS_MEM_BASE_ADDRESS),
								p_df_cfg->dma_dest_addr,
								size,
								lp_sense_min1_gen_cfg.buff0_block_len,
								DMA_TRIG_LPSENSE_RDY1);

		if(rc != HAL_STATUS_OK)
			return rc;
	}

	// Init image sense top, Set MUX to support simple echo/loop from out to in
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
			p_df_cfg->fmin1_mux_select,
			LP_SENSE_IMG_SCR_LP_SENSE_MEM,
			(JPEG_MEM_PD | CSI_MEM_PD | IPI_HALT_SRC_FVF));

	//WB
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = p_df_cfg->wb_mode;

	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = p_df_cfg->wb_p00_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = p_df_cfg->wb_p00_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = p_df_cfg->wb_p01_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = p_df_cfg->wb_p01_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = p_df_cfg->wb_p10_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = p_df_cfg->wb_p10_exponent;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = p_df_cfg->wb_p11_mantissa;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = p_df_cfg->wb_p11_exponent;
	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	//Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_cfg->demosaic_mode;

	img_sense_demosaic_cfg(&demosaic_mode);

	//rgb2yuv
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = p_df_cfg->rgb2yuv_avg_on;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = p_df_cfg->rgb2yuv_out0_mode;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = p_df_cfg->rgb2yuv_out1_mode;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_cfg->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	Memory loop data flow: select and configure
 *
 * @details Configure FMout wb_demosaic_RGB2YUV FMin1 data flow
 *
 * @param	p_df_cfg - structure including all required configurable parameters for this flow
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 * 			HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8
 * 			HAL_ERROR_CONFIG_DMA
 */
int32_t hal_sense_csihost_G3_dfconfig(st_lp_sense_df_csihost_lpsense_G3 *p_df_cfg)
{
	int32_t rc = HAL_STATUS_OK;
	uint32_t frame_size = p_df_cfg->frame_height*p_df_cfg->frame_width;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure CSI HOST to Sense G3 flow\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST_LPSENSE_G3;
	data_flow.use_dma = p_df_cfg->use_dma;

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);

	// Disalbe IPI to pixel while configuring
	lp_sense_ipi_enable(false);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_cfg->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_cfg->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_cfg->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_cfg->frame_height;
	image_sense_fc_gen_cfg.single_shot_en = LP_SENSE_DISABLE;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Init image sense top, Set MUXes
	set_scenario_mux(LP_SENSE_FMIN0_2X2, LP_SENSE_FMIN1_DEMOSAIC, LP_SENSE_IMG_SCR_IPI, (JPEG_MEM_PD | IPI_HALT_SRC_FVF));

	//configure FMIN1 (output of Demosaic)
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;
	lp_sense_min1_gen_cfg.buff0_start = p_df_cfg->frame_r_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = p_df_cfg->frame_g_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff2_start = p_df_cfg->frame_b_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  frame_size / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  frame_size / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries

	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// configure FMIN0 (RAW data: output of 2x2 in bypass mode)
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = 1;

	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_cfg->frame_raw_offset_in_bytes/8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  frame_size / 8;  //Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	//WB - bypass configuration
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = LP_SENSE_WHITE_BL_MODE_CONDUCT;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;
	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	//Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_cfg->demosaic_mode;
	img_sense_demosaic_cfg(&demosaic_mode);

	// initiate 2x2 block
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};

	lp_sense_block_2x2_cfg.block_2x2_out0_mode = BLOCK_2X2_OUT0_MODE_BYPASS;
	lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;			//no output to Statistics module
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);

	lp_sense_ipi_enable(true);

	// CSI HOST
	sense_csi_host_config(&p_df_cfg->csi_host_config, p_df_cfg->frame_width, p_df_cfg->frame_height);


	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_cfg->sense_callback);

	return HAL_STATUS_OK;
}

#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
int32_t hal_sense_config_df_sensor_to_memory(st_lp_sense_df_jpeg *p_df_cfg)
{
	int32_t rc = HAL_STATUS_OK;
	uint32_t frame_size = p_df_cfg->frame_height*p_df_cfg->frame_width;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure MIPI CSI to memory flow\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST_JPEG;
	data_flow.use_dma = p_df_cfg->use_dma;

	// Disable IPI to pixel while configuring
	lp_sense_ipi_enable(false);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width = p_df_cfg->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_cfg->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1;
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_cfg->frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_cfg->frame_height;
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	//To capture frames continuously in G1
	image_sense_fc_gen_cfg.single_shot_en = false;
#else
	image_sense_fc_gen_cfg.single_shot_en = p_df_cfg->is_single_shot;
#endif
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	// Configure Pre-processing Configuration
	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	// Set LP sense MUXes
	set_scenario_mux(LP_SENSE_FMIN0_JPEG, LP_SENSE_FMIN1_PREPROCESS, LP_SENSE_IMG_SCR_IPI, IPI_HALT_SRC_FVF);

	// configure FMIN1 (raw image)
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	//Capture only raw frame for Preroll usecase
	lp_sense_min1_gen_cfg.buff0_start = p_df_cfg->frame_raw_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = 0;
	lp_sense_min1_gen_cfg.buff2_start = 0;
#else
	lp_sense_min1_gen_cfg.buff0_start = p_df_cfg->frame_r_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff1_start = p_df_cfg->frame_g_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.buff2_start = p_df_cfg->frame_b_offset_in_bytes / 8;
#endif

	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  frame_size / 8;  	//Counts 64-bit memory entries
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	//Capture only raw frame for Preroll usecase
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  0;
#else
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size =  frame_size / 8;  	//Counts 64-bit memory entries
#endif
	lp_sense_min1_gen_cfg.initial_buf_index = 0;

	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; 		// LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 0; 	// LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries

	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// configure FMIN0 (output of JPEG encoder)
	lp_sense_mif_fmin0_stop_cmd();

	st_lp_sense_min0_gen_cfg lp_sense_min0_gen_cfg = {0};
	lp_sense_min0_gen_cfg.fmin0_cfg.fmin_line_padding = 0;
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = p_df_cfg->fmin0_sub_buff_count;
	lp_sense_min0_gen_cfg.fmin_buff_start = (p_df_cfg->frame_raw_offset_in_bytes + frame_size)  / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  (p_df_cfg->fmin0_sub_buff_size/8); //Counts 64-bit memory entries.
	lp_sense_min0_gen_cfg.sub_buf_index_adr = (FMIN0_SUB_BUF_INDEX_ADR_OFFSET)/0x4; //Counts 32 bit memory entries
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;
#else
	lp_sense_min0_gen_cfg.fmin0_cfg.num_of_fmin_sub_buff = 1;


	lp_sense_min0_gen_cfg.fmin_buff_start = p_df_cfg->frame_raw_offset_in_bytes / 8;
	lp_sense_min0_gen_cfg.fmin_sub_buff_size =  frame_size / 8;  	//Counts 64-bit memory entries
	lp_sense_min0_gen_cfg.sub_buf_index_adr = 0;
	lp_sense_min0_gen_cfg.initial_sub_buf_index = 0;
#endif

	rc = lp_sense_mif_fmin0_general_cfg(&lp_sense_min0_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// White Balance
	st_image_sense_wb_cfg image_sense_wb_cfg;
	un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

	image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
	image_sense_wb_cfg.mode = LP_SENSE_WHITE_BL_MODE_BYPASS;;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 45;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 38;
	image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;

	img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);

	// Demosaic
	st_image_sense_demosaic_cfg	demosaic_mode;
	demosaic_mode.enable = LP_SENSE_ENABLE;
	demosaic_mode.mode = p_df_cfg->demosaic_mode;
	img_sense_demosaic_cfg(&demosaic_mode);

	// RGB2YUV
	st_image_sense_rgb2yuv_cfg image_sense_rgb2yuv_cfg;
	image_sense_rgb2yuv_cfg.rgb2yuv_avg_on = p_df_cfg->rgb2yuv_avg_on;
	image_sense_rgb2yuv_cfg.rgb2yuv_out0_mode = p_df_cfg->rgb2yuv_out0_mode;
	image_sense_rgb2yuv_cfg.rgb2yuv_out1_mode = p_df_cfg->rgb2yuv_out1_mode;
	img_sense_rgb2yuv_cfg(&image_sense_rgb2yuv_cfg);

	// JPEG encoder
	st_image_sense_jpeg_encoder_cfg jpeg_encoder_cfg;
	jpeg_encoder_cfg.image_size = p_df_cfg->image_size;
	jpeg_encoder_cfg.input_type = p_df_cfg->input_type;

	rc = img_sense_jpeg_encoder_cfg(&jpeg_encoder_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// Binning 2x2 block
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};
	lp_sense_block_2x2_cfg.block_2x2_out0_mode = BLOCK_2X2_OUT0_MODE_BYPASS;
	lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;	// no output to Statistics module
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);

	// Enable IPI to pixel
	// It allows data propagation into LP Sense blocks
	// All configurations must be done before enabling it
	lp_sense_ipi_enable(true);

	// MIPI CSI
	sense_csi_host_config(&p_df_cfg->csi_host_config, p_df_cfg->frame_width, p_df_cfg->frame_height);


	data_flow.use_programmer = p_df_cfg->use_programmer;
	if(data_flow.use_programmer)
	{	// Validate offset and size of block
		if( is_sense_mem_overwritten(PROGRAMMER_E, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size,lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
			return HAL_ERROR_UNKNOWN;
	}

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_cfg->sense_callback);

	return HAL_STATUS_OK;
}
#endif

/**
 * @brief	CSI HOST to LP Sense memory + statistics
 *
 * @details Data flow from CSI HOST RX2 using direct API
 * 			of dw_mipi* via the LP Sense and to the LP sense memory + Statistics
 * 			no use of DMA
 *
 * @param	p_df_csi_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_NUM_Of_SUB_BUF
 */
int32_t hal_sense_csihost_statistics_dfconfig(st_lp_sense_df_csihost_statistics *p_df_csi_sense)
{
	int32_t rc;
	uint32_t frame_size = p_df_csi_sense->frame_height * p_df_csi_sense->frame_width;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure CSI HOST to Sense\n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST_STATISTICS;

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_STS_MEM_CLK);

	// Disalbe IPI to pixel while configuring
	lp_sense_ipi_enable(false);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_csi_sense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_csi_sense->frame_height;
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = 0;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1; // TODO: verify Enable Frame Counters
	image_sense_fvf_config.imgsense_fvf_int_cfg = /*WRONG_FRAME_WIDTH_EN | WRONG_FRAME_HEIGHT_EN |*/ MAX_DURATION_EN |
												  FRAME_START_AFTER_EN  |  LINE_START_AFTER_EN | FRAME_END_AFTER_EN | LINE_END_AFTER_EN;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_csi_sense->pre_proc_frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_csi_sense->pre_proc_frame_height;
	image_sense_fc_gen_cfg.single_shot_en = false;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	//configure FMIN1
	lp_sense_mif_fmin1_b012_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;
	lp_sense_min1_gen_cfg.buff0_start = p_df_csi_sense->fmin1_offset_in_bytes / 8;
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size =  frame_size / 8;  //Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.initial_buf_index = 0;
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 0; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if(rc != HAL_STATUS_OK)
		return rc;

	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(LP_SENSE_FMIN0_2X2,
					 LP_SENSE_FMIN1_PREPROCESS,
					 LP_SENSE_IMG_SCR_IPI,
					 (JPEG_MEM_PD | IPI_HALT_SRC_FVF)); // IPI_HALT_SRC_FVF to emphasis we use SRC as FVF

	lp_sense_ipi_enable(true);

	// CSI HOST
	sense_csi_host_config(&p_df_csi_sense->csi_host_config, p_df_csi_sense->frame_width, p_df_csi_sense->frame_height);

	//Statistics
	img_sense_statistics_config(&(p_df_csi_sense->statistics_cfg));

	//2x2
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};
	lp_sense_block_2x2_cfg.block_2x2_out0_mode = p_df_csi_sense->block_2x2_out0_mode;

	if(p_df_csi_sense->statistics_cfg.statistics_frame_type == LP_SENSE_COLOR)
		lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_BINNING;			//output to Statistics module
	else
		lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);


	data_flow.use_programmer = true;


	//=============
	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_csi_sense->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	Configure LP Sense part for
 * 				hal_sense_imgres_to_lpsense_statistics_demosaic_cdm_dfconfig
 * 				hal_sense_csihost_to_lpsense_statistics_demosaic_cdm_dfconfig
 *
 * @details Statistics module always enabled
 *			Demosaic, CDM - configurable
 *			When Demosaic enabled - RGB frames stored in memory, otherwise raw8 format is used
 * @param	p_df_lpsense structure, including configuration parameters of all relevant LPSense blocks
 * 			demosaic_enable (true/false)
 * 			cdm_enable (true/false)
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED
 */
static int32_t lpsense_statistics_demosaic_cdm_config(st_lp_sense_df_sts_demosaic_cdm *p_df_lpsense, bool demosaic_enable, bool cdm_enable)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "FVF Width<%d> Height<%d> \n", p_df_lpsense->frame_width, p_df_lpsense->frame_height);
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Frame conversion Width<%d> Height<%d> \n", p_df_lpsense->pre_proc_frame_width, p_df_lpsense->pre_proc_frame_height);
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Single Shot Mode = %d\n", p_df_lpsense->single_shot_en);
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Statistics Enabled\n");
	LOG_DEBUG(LOG_MOD_LP_SENSE, "CDM %s\n", ( cdm_enable ) ? "enabled":"disabled");
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Demosaic %s\n", ( demosaic_enable ) ? "enabled":"disabled");


	// Enable statistics memory clock
	clk_enable(LPS_STS_MEM_CLK);

	// Initialized FVF attributes
	st_image_sense_fvf_config image_sense_fvf_config = {0};
	image_sense_fvf_config.imgsense_fvf_cfg1.halt_en = false;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_frame_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg1.min_line_gap = 4;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_width =  p_df_lpsense->frame_width;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_height = p_df_lpsense->frame_height;
	//FVM_CFG0. IGNORE_LINE_CTL = 1: pixel stream at the input of the FVF does not include active line line_start and line_end controls.
	//One case where this may happen is  if no LS (Line Start) or LE (Line End) packets are transferred as part of CSI2 protocol (these packets are optional).
	image_sense_fvf_config.imgsense_fvf_cfg0.ignore_line_ctl = true;
	image_sense_fvf_config.imgsense_fvf_cfg0.frame_counters_en = 1;
	image_sense_fvf_config.imgsense_fvf_int_cfg = MAX_DURATION_EN | FRAME_START_AFTER_EN | FRAME_END_AFTER_EN ;
	img_sense_fvf_configure(&image_sense_fvf_config);

	// Configure Frame Conversion General Configuration
	st_image_sense_fc_gen_cfg image_sense_fc_gen_cfg = {0};
	image_sense_fc_gen_cfg.frame_width = p_df_lpsense->pre_proc_frame_width;
	image_sense_fc_gen_cfg.frame_heigth = p_df_lpsense->pre_proc_frame_height;
	image_sense_fc_gen_cfg.single_shot_en = p_df_lpsense->single_shot_en;
	img_sense_fc_gen_cfg(&image_sense_fc_gen_cfg);

	st_image_sense_pre_proc_cfg image_sense_pre_proc_cfg = {0};
	image_sense_pre_proc_cfg.window_en = p_df_lpsense->window_en;
	image_sense_pre_proc_cfg.win_start_h = p_df_lpsense->win_start_h;
	image_sense_pre_proc_cfg.win_start_v = p_df_lpsense->win_start_v;
	img_sense_pre_proc_cfg(&image_sense_pre_proc_cfg);

	//2x2
	st_image_sense_block_2x2_cfg lp_sense_block_2x2_cfg = {0};
	lp_sense_block_2x2_cfg.block_2x2_out0_mode = p_df_lpsense->block_2x2_out0_mode;			//output to CDM module

	if(p_df_lpsense->statistics_cfg.statistics_frame_type == LP_SENSE_COLOR)
		lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_BINNING;			//output to Statistics module
	else
		lp_sense_block_2x2_cfg.block_2x2_out1_mode = BLOCK_2X2_OUT1_MODE_DISABLED;
	img_sense_block_2x2_cfg(&lp_sense_block_2x2_cfg);

	//Statistics
	img_sense_statistics_config(&(p_df_lpsense->statistics_cfg));


	if( cdm_enable )
	{
		//Init CDM registers
		st_image_sense_cdm_cfg  image_sense_cdm_config = {0};
		if(lp_sense_block_2x2_cfg.block_2x2_out0_mode == BLOCK_2X2_OUT0_MODE_BYPASS)
		{
			image_sense_cdm_config.frame_width = p_df_lpsense->pre_proc_frame_width - 1;
			image_sense_cdm_config.frame_height = p_df_lpsense->pre_proc_frame_height - 1;
		}
		else
		{
			image_sense_cdm_config.frame_width = p_df_lpsense->pre_proc_frame_width/2 - 1;
			image_sense_cdm_config.frame_height = p_df_lpsense->pre_proc_frame_height/2 - 1;
		}

		image_sense_cdm_config.bypass_erosion = p_df_lpsense->bypass_erosion;
		image_sense_cdm_config.min_dist = p_df_lpsense->min_dist;
		image_sense_cdm_config.reactance = p_df_lpsense->reactance;
		image_sense_cdm_config.relaxation = p_df_lpsense->relaxation;
		image_sense_cdm_config.tolerance = p_df_lpsense->tolerance;
		image_sense_cdm_config.erose_thresh = p_df_lpsense->erose_thresh;
		image_sense_cdm_config.hot_pix_thresh = p_df_lpsense->hot_pix_thresh;
		image_sense_cdm_config.num_hot_pix_bin_x_thresh = p_df_lpsense->num_hot_pix_bin_x_thresh;
		image_sense_cdm_config.num_hot_pix_bin_y_thresh = p_df_lpsense->num_hot_pix_bin_y_thresh;
		image_sense_cdm_config.consec_hot_bins_x = p_df_lpsense->consec_hot_bins_x;
		image_sense_cdm_config.consec_hot_bins_y = p_df_lpsense->consec_hot_bins_y;

		image_sense_cdm_config.cdm_enable = LP_SENSE_ENABLE;
		img_sense_cdm_configure(&image_sense_cdm_config, NULL, 0);
	}

	//Demosaic
	if(demosaic_enable)
	{
		st_image_sense_demosaic_cfg	demosaic_mode;
		demosaic_mode.enable = LP_SENSE_ENABLE;
		demosaic_mode.mode = p_df_lpsense->demosaic_mode;
		img_sense_demosaic_cfg(&demosaic_mode);

		//White balance should be enabled in bypass mode
		st_image_sense_wb_cfg image_sense_wb_cfg;
		un_image_sense_wb_man_exp_cfg image_sense_wb_man_exp_cfg;

		image_sense_wb_cfg.enable = LP_SENSE_ENABLE;
		image_sense_wb_cfg.mode = LP_SENSE_WHITE_BL_MODE_BYPASS;

		image_sense_wb_man_exp_cfg.bit_reg.wb_p00_mantissa = 32;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p00_exponent = 1;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p01_mantissa = 32;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p01_exponent = 1;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p10_mantissa = 32;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p10_exponent = 1;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p11_mantissa = 32;
		image_sense_wb_man_exp_cfg.bit_reg.wb_p11_exponent = 1;
		img_sense_white_bl_cfg(&image_sense_wb_cfg, &image_sense_wb_man_exp_cfg);
	}

	// Using FMIN1, Memory in, must stop before configure FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	st_lp_sense_min1_gen_cfg lp_sense_min1_gen_cfg = {0};
	//fmin1_cfg
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b0_line_padding = 1; // LINE_PADDING >= 1 so a line is stored in an integer number of 64-bit buffer entries
	lp_sense_min1_gen_cfg.fmin1_cfg.fmin1_b1_b2_line_padding = 1;
	lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff = 1;

	lp_sense_min1_gen_cfg.buff0_start = p_df_lpsense->fmin1_b0_offset_in_bytes >> 3;			//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.buff1_start = p_df_lpsense->fmin1_b1_offset_in_bytes >> 3;			//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.buff2_start = p_df_lpsense->fmin1_b2_offset_in_bytes >> 3;			//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b0_sub_size = p_df_lpsense->fmin1_b0_size_in_bytes >> 3;  	//Counts 64-bit memory entries
	lp_sense_min1_gen_cfg.fmin1_b1_2_sub_size = p_df_lpsense->fmin1_b1_2_size_in_bytes >> 3; //Counts 64-bit memory entries

	rc = lp_sense_mif_fmin1_general_cfg(&lp_sense_min1_gen_cfg);
	if( rc != HAL_STATUS_OK)
		return rc;

	en_sense_mem_type mem_2_validate=0;
	if( cdm_enable )
		mem_2_validate |= CDM_E;
	if( data_flow.use_programmer)
		mem_2_validate |= PROGRAMMER_E;
	if( is_sense_mem_overwritten(mem_2_validate, lp_sense_min1_gen_cfg.buff0_start, lp_sense_min1_gen_cfg.fmin1_b0_sub_size, lp_sense_min1_gen_cfg.fmin1_cfg.num_of_fmin_sub_buff) == true)
		return HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED;

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_callback(p_df_lpsense->sense_callback);

	return HAL_STATUS_OK;
}

/**
 * @brief	Image Res to LP Sense memory
 *
 * @details Data flow from Image PROC -> ImgRes -> LP Sense memory - no use of DMA
 *			Statistics module always enabled
 *			Demosaic, CDM - configurable
 *			When Demosaic enabled - RGB frames stored in memory, otherwise raw8 format is used
 *			LPSense Input: ImgRes
 *			camera, ImgProc and ImgRes initialization is not part of this flow
 * @param	p_df_lpsense structure, including configuration parameters of all relevant LPSense blocks
 * 			demosaic_enable (true/false)
 * 			cdm_enable (true/false)
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED
 */
int32_t hal_sense_imgres_to_lpsense_statistics_demosaic_cdm_dfconfig(st_lp_sense_df_sts_demosaic_cdm *p_df_lpsense, bool demosaic_enable, bool cdm_enable)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "*****************ImgRes 2 LPSense \n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_IMGRES_LPS_STS_DEMOSAIC_CDM;

	data_flow.use_programmer = false; //This flow can run in G3 only

	en_lp_sense_fmin1_in fmin1_mux_select;
	if(demosaic_enable)
		fmin1_mux_select = LP_SENSE_FMIN1_DEMOSAIC;		///<  Demosaic output
	else
		fmin1_mux_select = LP_SENSE_FMIN1_PREPROCESS;	///<  Pre-Processing output

	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(	LP_SENSE_FMIN0_2X2,
						fmin1_mux_select,
						LP_SENSE_IMG_SCR_IMGPROC,
						(JPEG_MEM_PD | IPI_HALT_SRC_IMAGE_PROC) );

	rc = lpsense_statistics_demosaic_cdm_config(p_df_lpsense, demosaic_enable, cdm_enable);

	return rc;
}

/**
 * @brief	CSIHost to LP Sense memory
 *
 * @details Data flow from CSI Host -> LP Sense memory, no use of DMA
 *			Statistics module always enabled
 *			Demosaic, CDM - configurable
 *			When Demosaic enabled - RGB frames stored in memory, otherwise raw8 format is used
 * @param	p_csi_host_config CSI configuiration
 * 			p_csi_host_config structure, including configuration parameters of all relevant LPSese blocks
 * 			demosaic_enable (true/false)
 * 			cdm_enable (true/false)
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 * 			HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED
 */
int32_t hal_sense_csihost_to_lpsense_statistics_demosaic_cdm_dfconfig(st_lp_sense_csihost_config *p_csi_host_config, st_lp_sense_df_sts_demosaic_cdm *p_df_lpsense, bool demosaic_enable, bool cdm_enable)
{
	int32_t rc;
	LOG_DEBUG(LOG_MOD_LP_SENSE, "*****************CSI 2 LPSense \n");

	if(data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_CSIHOST_LPS_STS_DEMOSAIC_CDM;

	data_flow.use_programmer = false; //possible to enable Programmer in this flow

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	clk_enable(IMG_DPHYRX2_TXCLKESC);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_IMG_CLK);
	clk_enable(LPS_STS_MEM_CLK);

	// Disable IPI to pixel while configuring
	lp_sense_ipi_enable(false);

	en_lp_sense_fmin1_in fmin1_mux_select;
	if(demosaic_enable)
		fmin1_mux_select = LP_SENSE_FMIN1_DEMOSAIC;		///<  Demosaic output
	else
		fmin1_mux_select = LP_SENSE_FMIN1_PREPROCESS;	///<  Pre-Processing output

	// Init image sense top, Set MUX to support FMIN1 and CSI2 RX IPI
	set_scenario_mux(	LP_SENSE_FMIN0_2X2,
						fmin1_mux_select,
						LP_SENSE_IMG_SCR_IPI,
						(JPEG_MEM_PD | IPI_HALT_SRC_FVF) ); // IPI_HALT_SRC_FVF to emphasis we use SRC as FVF


	rc = lpsense_statistics_demosaic_cdm_config(p_df_lpsense, demosaic_enable, cdm_enable);

	lp_sense_ipi_enable(true);

	// CSI HOST
	sense_csi_host_config(p_csi_host_config, p_df_lpsense->frame_width, p_df_lpsense->frame_height);

	return rc;
}

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
// file: ddf_064_16_4_48k.h
// ddf_16_4_FIR_48k[]
//  fadc = 3072.000000KHz
//  FDF =  16
//  IDF =  4
static void lpsense_audio_load_ddf_064_16_4_48k(uint32_t ddf_base)
{
	hw_reg_write(ddf_base + 0x00000014, 0x00006874); // BQ1_B0 - BQ_B		Bi-Quad 1 B0 Register		+ gain (*2)
	hw_reg_write(ddf_base + 0x00000018, 0x00039412); // BQ1_B1 - BQ_B 	Bi-Quad 1 B1 Register		+ gain (*2)
	hw_reg_write(ddf_base + 0x0000001c, 0x00006874); // BQ1_B2 - BQ_B		Bi-Quad 1 B2 Register		+ gain (*2)
	hw_reg_write(ddf_base + 0x00000020, 0x00017a3b); // BQ1_A1N � BQ_AN	Bi-Quad 1 -A1 Register
	hw_reg_write(ddf_base + 0x00000024, 0x00032f0c); // BQ1_A2N � BQ_AN	Bi-Quad 1 -A2 Register
	hw_reg_write(ddf_base + 0x00000028, 0x00002492); // BQ2_B0 � BQ_B		Bi-Quad 2 B0 Register
	hw_reg_write(ddf_base + 0x0000002c, 0x0003ef9a); // BQ2_B1 � BQ_B		Bi-Quad 2 B1 Register
	hw_reg_write(ddf_base + 0x00000030, 0x00002492); // BQ2_B2 � BQ_B		Bi-Quad 2 B2 Register
	hw_reg_write(ddf_base + 0x00000034, 0x00017825); // BQ2_A1N � BQ_AN	Bi-Quad 2 -A1 Register
	hw_reg_write(ddf_base + 0x00000038, 0x000353e9); // BQ2_A2N � BQ_AN	Bi-Quad 2 -A2 Register
	hw_reg_write(ddf_base + 0x0000003c, 0x00000ccb); // 3
	hw_reg_write(ddf_base + 0x00000040, 0x0000109c); // 3
	hw_reg_write(ddf_base + 0x00000044, 0x00000ccb); // 3
	hw_reg_write(ddf_base + 0x00000048, 0x000178c7); // 3
	hw_reg_write(ddf_base + 0x0000004c, 0x000370d7); // 3
	hw_reg_write(ddf_base + 0x00000050, 0x000088cc); // 4
	hw_reg_write(ddf_base + 0x00000054, 0x00035b2a); // 4
	hw_reg_write(ddf_base + 0x00000058, 0x000088cc); // 4
	hw_reg_write(ddf_base + 0x0000005c, 0x000183b1); // 4
	hw_reg_write(ddf_base + 0x00000060, 0x00030eea); // 4
	hw_reg_write(ddf_base + 0x00000200, 0x00000000); // FIR_COEFF0
	hw_reg_write(ddf_base + 0x00000204, 0x00000000); // FIR_COEFF1
	hw_reg_write(ddf_base + 0x00000208, 0x00000000); // FIR_COEFF2
	hw_reg_write(ddf_base + 0x0000020c, 0x00000000); // FIR_COEFF3
	hw_reg_write(ddf_base + 0x00000210, 0x00000000); // FIR_COEFF4
	hw_reg_write(ddf_base + 0x00000214, 0x00000000); // FIR_COEFF5
	hw_reg_write(ddf_base + 0x00000218, 0x00000000); // FIR_COEFF6
	hw_reg_write(ddf_base + 0x0000021c, 0x00000000); // FIR_COEFF7
	hw_reg_write(ddf_base + 0x00000220, 0x00000000); // FIR_COEFF8
	hw_reg_write(ddf_base + 0x00000224, 0x00000000); // FIR_COEFF9
	hw_reg_write(ddf_base + 0x00000228, 0x00000000); // FIR_COEFF10
	hw_reg_write(ddf_base + 0x0000022c, 0x00000000); // FIR_COEFF11
	hw_reg_write(ddf_base + 0x00000230, 0x00000000); // FIR_COEFF12
	hw_reg_write(ddf_base + 0x00000234, 0x00000000); // FIR_COEFF13
	hw_reg_write(ddf_base + 0x00000238, 0x00000000); // FIR_COEFF14
	hw_reg_write(ddf_base + 0x0000023c, 0x00000000); // FIR_COEFF15
	hw_reg_write(ddf_base + 0x00000240, 0x00000000); // FIR_COEFF16
	hw_reg_write(ddf_base + 0x00000244, 0x00000000); // FIR_COEFF17
	hw_reg_write(ddf_base + 0x00000248, 0x00000000); // FIR_COEFF18
	hw_reg_write(ddf_base + 0x0000024c, 0x00000000); // FIR_COEFF19
	hw_reg_write(ddf_base + 0x00000250, 0x00000000); // FIR_COEFF20
	hw_reg_write(ddf_base + 0x00000254, 0x00000000); // FIR_COEFF21
	hw_reg_write(ddf_base + 0x00000258, 0x00000000); // FIR_COEFF22
	hw_reg_write(ddf_base + 0x0000025c, 0x00000000); // FIR_COEFF23
	hw_reg_write(ddf_base + 0x00000260, 0x00000000); // FIR_COEFF24
	hw_reg_write(ddf_base + 0x00000264, 0x00000000); // FIR_COEFF25
	hw_reg_write(ddf_base + 0x00000268, 0x00000007); // FIR_COEFF26
	hw_reg_write(ddf_base + 0x0000026c, 0x00000021); // FIR_COEFF27
	hw_reg_write(ddf_base + 0x00000270, 0x00000064); // FIR_COEFF28
	hw_reg_write(ddf_base + 0x00000274, 0x000000ea); // FIR_COEFF29
	hw_reg_write(ddf_base + 0x00000278, 0x000001d3); // FIR_COEFF30
	hw_reg_write(ddf_base + 0x0000027c, 0x00000349); // FIR_COEFF31
	hw_reg_write(ddf_base + 0x00000280, 0x00000579); // FIR_COEFF32
	hw_reg_write(ddf_base + 0x00000284, 0x0000089a); // FIR_COEFF33
	hw_reg_write(ddf_base + 0x00000288, 0x00000ce7); // FIR_COEFF34
	hw_reg_write(ddf_base + 0x0000028c, 0x000012a4); // FIR_COEFF35
	hw_reg_write(ddf_base + 0x00000290, 0x00001a18); // FIR_COEFF36
	hw_reg_write(ddf_base + 0x00000294, 0x00002396); // FIR_COEFF37
	hw_reg_write(ddf_base + 0x00000298, 0x00002f72); // FIR_COEFF38
	hw_reg_write(ddf_base + 0x0000029c, 0x00003e0b); // FIR_COEFF39
	hw_reg_write(ddf_base + 0x000002a0, 0x00004fc6); // FIR_COEFF40
	hw_reg_write(ddf_base + 0x000002a4, 0x0000650b); // FIR_COEFF41
	hw_reg_write(ddf_base + 0x000002a8, 0x00007e2d); // FIR_COEFF42
	hw_reg_write(ddf_base + 0x000002ac, 0x00009b5f); // FIR_COEFF43
	hw_reg_write(ddf_base + 0x000002b0, 0x0000bcbe); // FIR_COEFF44
	hw_reg_write(ddf_base + 0x000002b4, 0x0000e248); // FIR_COEFF45
	hw_reg_write(ddf_base + 0x000002b8, 0x00010be3); // FIR_COEFF46
	hw_reg_write(ddf_base + 0x000002bc, 0x0001395a); // FIR_COEFF47
	hw_reg_write(ddf_base + 0x000002c0, 0x00016a5c); // FIR_COEFF48
	hw_reg_write(ddf_base + 0x000002c4, 0x00019e80); // FIR_COEFF49
	hw_reg_write(ddf_base + 0x000002c8, 0x0001d53f); // FIR_COEFF50
	hw_reg_write(ddf_base + 0x000002cc, 0x00020df9); // FIR_COEFF51
	hw_reg_write(ddf_base + 0x000002d0, 0x000247f3); // FIR_COEFF52
	hw_reg_write(ddf_base + 0x000002d4, 0x00028258); // FIR_COEFF53
	hw_reg_write(ddf_base + 0x000002d8, 0x0002bc38); // FIR_COEFF54
	hw_reg_write(ddf_base + 0x000002dc, 0x0002f487); // FIR_COEFF55
	hw_reg_write(ddf_base + 0x000002e0, 0x00032a20); // FIR_COEFF56
	hw_reg_write(ddf_base + 0x000002e4, 0x00035bc3); // FIR_COEFF57
	hw_reg_write(ddf_base + 0x000002e8, 0x00038857); // FIR_COEFF58
	hw_reg_write(ddf_base + 0x000002ec, 0x0003aeec); // FIR_COEFF59
	hw_reg_write(ddf_base + 0x000002f0, 0x0003ceba); // FIR_COEFF60
	hw_reg_write(ddf_base + 0x000002f4, 0x0003e720); // FIR_COEFF61
	hw_reg_write(ddf_base + 0x000002f8, 0x0003f7a7); // FIR_COEFF62
	hw_reg_write(ddf_base + 0x000002fc, 0x0003ffff); // FIR_COEFF63
	hw_reg_write(ddf_base + 0x00000300, 0x00000000);

	// CleanDCacheRegion(ddf_base, 0xffff);
}

// support for 2 types of DM HW configuration:
// 1. without cable connecting J27(DM0_CLK)->J6(D6) and J27(DM0_DA)->J6(CLK_OUT), AUDIO_CLK_SR=0 (base clock 100MHz)
// 2. with cable connecting J27(DM0_CLK)->J6(D6) and J27(DM0_DA)->J6(CLK_OUT), AUDIO_CLK_SR=1 (XTAL 24MHz)
#define DM_NO_CABLE // configuration (1)
#define FRAC_CLK 1

#ifdef DM_NO_CABLE
// DM0 Port Mux sel (dm0_data_port_sel)
#define DM0_DATA_A 0
#define DM0_DATA_B 1
#define DM0_DATA_C 2
#define RSVD 3

// DM0 Port Mux sel (dm0_clk_port_sel)
#define DM0_CLK_A 0
#define DM0_CLK_B 1
#define DM0_CLK_C 2
#define DM0_CLK_D 3

// DM1 Port Mux sel (dm1_data_port_sel)
#define DM1_DATA_A 0
#define DM1_DATA_B 1

// DM1 Port Mux sel (dm1_clk_port_sel)
#define DM1_CLK_A 0
#define DM1_CLK_B 1

// DM0/1 Clock in Master mode (dm0_clk_mstr_mode/dm1_clk_mstr_mode)
#define CHIP_MASTER_TO_RECEIVE_DM_CLK 0 // Chip is master to receive DM0/1_CLK
#define CHIP_MASTER_TO_DRIVE_DM_CLK 1	// Chip is master to drive DM0/1_CLK

#endif

/*AUDIO_CLK_SRC  Audio clock source selection
0 � base clock
1 - XTAL
2 - HP RC OSC
3 - SowdWire Clcok
4 - I2S
5 - G2 Clock
*/
static void lpsense_audio_hw_config(uint8_t dmic_if_number, uint8_t num_of_active_mics)
{
	uint8_t clk_src;

#if CONFIG_SR110_RDK_REV_C || CONFIG_SR110_RDK_REV_E
	pinmux_set_pin_function(I2C0_MS_SDA, I2C0_MS_SDA__DM0_DATA);
	pinmux_set_pin_function(I2C0_MS_SCL, I2C0_MS_SCL__DM0_CLK);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, I2C0_MS_SDA, 3);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, I2C0_MS_SCL, 3);
#elif CONFIG_SR110_RDK_REV_B
	pinmux_set_pin_function(CIU_D7, CIU_D7__DM0_DATA);
	pinmux_set_pin_function(CIU_D6, CIU_D6__DM0_CLK);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, CIU_D6, 2);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS, CIU_D7, 2);
#else
	pinmux_set_pin_function(SD0_D0,SD0_D0__DM0_DATA);
	pinmux_set_pin_function(SD0_CLK,SD0_CLK__DM0_CLK);
	pinmux_set_pin_function(SD0_D1,SD0_D1__GPIO28);
	pinmux_set_pin_function(SD0_D2,SD0_D2__DM1_CLK);
	pinmux_set_pin_function(SD0_D3,SD0_D3__DM1_DATA);
#endif

#if CONFIG_SR110_RDK_REV_C || CONFIG_SR110_RDK_REV_E
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_GEAR1_PORT_MUX_OFFSET,
				 LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_SET(DM0_DATA_C) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_SET(DM0_CLK_C) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_SET(DM1_DATA_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_SET(DM1_CLK_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK));
#elif CONFIG_SR110_RDK_REV_B
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_GEAR1_PORT_MUX_OFFSET,
				 LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_SET(DM0_DATA_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_SET(DM0_CLK_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_SET(DM1_DATA_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_SET(DM1_CLK_B) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK));
#else
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_GEAR1_PORT_MUX_OFFSET,
				 LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_SET(DM0_DATA_A) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_SET(DM0_CLK_A) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_SET(DM1_DATA_A) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_SET(DM1_CLK_A) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK) |
					 LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_SET(CHIP_MASTER_TO_DRIVE_DM_CLK));
#endif
#if CONFIG_SR110_RDK_REV_C || CONFIG_SR110_RDK_REV_E
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_CLK_SEL, DM0_CLK_C);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_DATA_SEL, DM0_DATA_C);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_CLK_SEL, DM1_CLK_B);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_DATA_SEL, DM1_DATA_B);
#elif CONFIG_SR110_RDK_REV_B
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_CLK_SEL, DM0_CLK_B);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_DATA_SEL, DM0_DATA_B);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_CLK_SEL, DM1_CLK_B);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_DATA_SEL, DM1_DATA_B);
#else
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_CLK_SEL, DM0_CLK_A);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM0_DATA_SEL, DM0_DATA_A);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_CLK_SEL, DM1_CLK_A);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_DM_PORT_CTRL, DM1_DATA_SEL, DM1_DATA_A);
#endif

	// Config audio clock
	// disable clock
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET, 0);

	// configure Audio clock source
#ifdef DM_NO_CABLE
	clk_src = 0; // 0 - base clock	100MHz
#else
	clk_src = 1; // 1 - XTAL			24MHz
#endif
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, AUDIO_CLK_SRC, clk_src)

// config INT and FRAC dividers
#define I2S_48_BCLK 0x07 // 100Mhz/0x82 = 3072Khz
#define TDM_48_BCLK (I2S_48_BCLK / 2)
#define I2S_DIV_FRAC_1 0xD00000 // 13631488
#ifdef DM_NO_CABLE
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_INT, 0x20);
#if FRAC_CLK
	// HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_FRAC, 0x8D5555);
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_FRAC, 0x827F2A);
#else
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_FRAC, 0);
#endif
#else
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_INT, (num_of_channels == 4) ? TDM_48_BCLK : I2S_48_BCLK); //????????
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_DM_DIV, DM_CLK_DIV_FRAC, I2S_DIV_FRAC_1);
#endif
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_SOF_CTL, DM_DIV_CFG_UPD, 1);

	// Audio Sense Top Configuration:disable all: DM i/f, Tvalid, DDF mux --- fix: default configuration is removed??
	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_AS_OFFSET, 0);

	// Minimal gap in operational clock samples between samples popped from DM interface FIFO
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, MIN_DM_SAMP_GAP, AUDIO_MIN_DM_SAMP_GAP);
}

static void lp_sense_ddf_channel_config(uint32_t ddf_reg_base, uint8_t channel_number, en_lp_sense_sample_size bits_per_sampl)
{
	// disable DDF
	hw_reg_write(ddf_reg_base + 0x00000004, 0x00003400); // CFG2 bit31: enable/disable

	// write cfg
	hw_reg_write(ddf_reg_base + 0x00000000, 0x3c600000); // CFG1
	hw_reg_write(ddf_reg_base + 0x0000000c, 0x00953882); // FIR_DC_OFFSET

	// load DDF coefficients
	lpsense_audio_load_ddf_064_16_4_48k(ddf_reg_base);

	// config DDF mux
	hw_reg_write_field(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_AS_OFFSET,
					   LPS_LPSENSE_LP_SENSE_AS__DDF0_IN_MUX_POS + channel_number * LPS_LPSENSE_LP_SENSE_AS__DDF0_IN_MUX_WIDTH,
					   LPS_LPSENSE_LP_SENSE_AS__DDF0_IN_MUX_WIDTH,
					   channel_number);

	// config DDF output sample size
	hw_reg_write_field(ddf_reg_base + LPS_LPSENSE_DDF_CFG1_OFFSET, 5, 1, bits_per_sampl); // CFG1 		bit5: OUT_16_24 (0:24-bit sample; 1:16-bit sample)

	// enable DDF
	hw_reg_write_field(ddf_reg_base + LPS_LPSENSE_DDF_CFG2_OFFSET, 31, 1, LP_SENSE_ENABLE); // CFG2 		bit31: enable/disable
}

void lpsense_audio_ddf_config(uint8_t dmic_if_number, uint8_t num_of_active_mics, en_lp_sense_sample_size bits_per_sample)
{
	uint8_t start_channel = (dmic_if_number == 0) ? 0 : 2;
	uint8_t end_channel = (dmic_if_number == 0) ? num_of_active_mics : num_of_active_mics * 2;

	for (uint8_t channel = start_channel; channel < end_channel; channel++)
		lp_sense_ddf_channel_config(MEMMAP_LPS_DFF0_REG_BASE + LPS_DDF_REG_ADDR_SIZE * channel, channel, bits_per_sample);

	return;
}

void lpsense_audio_memory_config(uint8_t dmic_if_number, uint8_t num_of_active_mics, en_lp_sense_sample_size bits_per_sample, uint32_t audio_buf_offset_in_bytes, uint32_t audio_buf_size_in_bytes, uint32_t audio_buf_block_size_in_bytes)
 {
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_START, AMIN_BUFF_START, audio_buf_offset_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_SIZE, AMIN_BUFF_SIZE, audio_buf_size_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_THRESHOLD, BUFF_THRESHOLD, (audio_buf_size_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES) / 2);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN_BUFF_THRESHOLD, BUFF_BLOCK_LEN, audio_buf_block_size_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES);

	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN_READ_POINTER, READ_POINTER, audio_buf_offset_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES);

	hw_reg_write(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_MIF_AMIN_OFFSET,
				LPS_LPSENSE_LP_SENSE_MIF_AMIN__APS_EN_SET(0) |
				LPS_LPSENSE_LP_SENSE_MIF_AMIN__CHANEL0_ON_SET(1) |
				LPS_LPSENSE_LP_SENSE_MIF_AMIN__CHANEL1_ON_SET(1) |
				LPS_LPSENSE_LP_SENSE_MIF_AMIN__AMIN_BITS_PER_SAMPLE_SET((bits_per_sample == LP_SENSE_SAMPLE_SIZE_24BIT) ? 1 : 0));
	return;
}

struct REG_PAIR
{
	uint32_t addr;
	uint32_t data;
};

static struct REG_PAIR vad_reg[] = {
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0000, 0x00016000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0004, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0008, 0x4d5804b0},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x000C, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0010, 0x00000020},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0014, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0018, 0x028004B6},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x001C, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0020, 0xC1233EDD},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0024, 0x0000C245},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0028, 0xC0004000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x002C, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0030, 0x0000400},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0034, 0x00000000},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0038, 0x05140003},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x003C, 0x05140003},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0040, 0x05140003},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0044, 0x000023FD},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0048, 0x000025A5},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x004C, 0x000025A5},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0050, 0x3C3903C7},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0054, 0x33330CCD},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0058, 0x3FAE0052},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x005C, 0x3C3903C7},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0060, 0x33330CCD},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0064, 0x3FDA0026},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0068, 0x3C3903C7},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x006C, 0x33330CCD},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0070, 0x3FAE0052},
	{MEMMAP_LPS_HWVAD_REG_BASE + 0x0074, 0x00EF0089},
};

/*
 * HWVAD CFG1
31-17	Reserved	RW	0x0	Reserved, always write as �0�
16	SAD_RST_N	RW	0x1	Active low asynchronous reset to SAD
15	SAD_EN	RW	0x0	Enable clock to SAD block 0: SAD clock disabled 1: SAD clock enabled
14	LPSD_DC_BLK_EN	RW	0x1	Enable LPSD DC block mechanism 0: LSPD DC block disabled 1: LSPD DC block enabled Should not be changed when HWVAD_EN=1
13	LPSD_RST_N	RW	0x1	Active low asynchronous reset to LPSD
12	LPSD_EN	RW	0x0	Enable clock to LPSD block 0: LSPD clock disabled 1: LSPD clock enabled
11-10	Reserved	RW	0x0	Reserved, always write as �0�
9-8	Reserved	RW	0x0	Reserved, always write as �0�
7	Reserved	RW	0x0	Reserved, always write as �0�
6-4	GAIN_CTL	RW	0x0	Input stream gain control GAIN_CTL range is 0 to 4. 0: 0dB, 1: -6dB, 2: -12dB, 3: +6dB, 4: +12dB
3-1	IN_SEL	RW	0x0	Select the input stream to be processed by HW_DDF. IN_SEL range is 0 to 7. Should not be changed when HWVAD_EN = 1
0	HWVAD_EN	RW	0x0	0: HW VAD is disabled 1: HW VAD is enabled

 */
void lpsense_audio_vad_config(uint8_t vad_input_channel_number)
{
	uint32_t count = 0;
	for (count = 0; count < sizeof(vad_reg) / sizeof(struct REG_PAIR); count++)
	{
		hw_reg_write(vad_reg[count].addr, vad_reg[count].data);
	}

	// HWVAD_EN=1; IN_SEL=0 (DDF0 input stream); GAIN_CTL=1 (1: -6dB); SAD_EN=1; SAD_RST_N=1
	// IN_SEL = vad_input_channel_number
	hw_reg_write(MEMMAP_LPS_HWVAD_REG_BASE + 0x0000, 0x18111 | ((uint32_t)(vad_input_channel_number << 1)));
}

/**
 * @brief	DM, DDF, VAD to LP Sense memory
 *
 * @details Data flow digital mic to LP Sense memory
 * 			no use of DMA
 *
 * @param	p_df_csi_sense
 *
 * @return	HAL_STATUS_OK
 * 			HAL_SENSE_ERROR_PATH_NOT_CONFIGURED
 */
int32_t hal_sense_audio_dfconfig(st_lp_sense_df_audio *p_df_audio)
{
	int32_t rc = HAL_STATUS_OK;
	uint32_t sw_reset;

	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Configure Audio\n");

	if (data_flow.current_df != LP_SENSE_INITIALIZED_PATH_NOT_CONFIGURED)
		return HAL_SENSE_ERROR_PATH_NOT_CONFIGURED;

	data_flow.current_df = LP_SENSE_PATH_AUDIO;

	// get out of reset audio modules
	sw_reset = AD_SENSE_RSTN;
	if(p_df_audio->dmic_if_number == 0)	{	/* dmic0 */
		sw_reset |= DDF0_RSTN;
		if (p_df_audio->num_of_active_mics == 2)
			sw_reset |= DDF1_RSTN;
	}
	else {	/* dmic1 */
		sw_reset |= DDF2_RSTN;
		if (p_df_audio->num_of_active_mics == 2)
			sw_reset |= DDF3_RSTN;
	}

	lp_sense_reset(sw_reset);

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_RES_CLK);
	clk_enable(CFG_CLK);
	clk_enable(IPI_CLK);
	clk_enable(LP_BASE_CLK);
	clk_enable(LPS_AUDSENSE_CLK);
	clk_enable(AUDIO_CLK);

	// assume at least 1 channel active
	if(p_df_audio->dmic_if_number == 0)	{	//dmic0
		clk_enable(LPS_DDF0_CLK);
		if (p_df_audio->num_of_active_mics == 2)
			clk_enable(LPS_DDF1_CLK);
	}
	else {	//dmic1
		sw_reset = DDF2_RSTN;
		if (p_df_audio->num_of_active_mics == 2)
			sw_reset |= DDF3_RSTN;
	}

	// disable Audio Sense Top Configuration
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF0_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID0_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID1_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF1_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID2_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID3_EN, 0);

	// MF_COUNT_VAL = 0
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS_FRAME_CNT, MF_COUNT_VAL, 0);

	// DM clock is gated off at G1 top level and does not reach audio sense
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, DM_CLK_EN, 0);

	data_flow.dmic_if_number = p_df_audio->dmic_if_number;
	data_flow.audio_num_of_channels = p_df_audio->num_of_active_mics;
	data_flow.vad_enable = p_df_audio->vad_enable;
	data_flow.audio_block_size = p_df_audio->audio_buf_block_size_in_bytes;

	lpsense_audio_hw_config(p_df_audio->dmic_if_number, p_df_audio->num_of_active_mics);

	lpsense_audio_ddf_config(p_df_audio->dmic_if_number, p_df_audio->num_of_active_mics, p_df_audio->bit_depth);

	if (p_df_audio->vad_enable)
	{
		sw_reset = HW_VAD_RSTN | HW_VAD_LPSD_RSTN | LP_VAD_SAD_RSTN;
		lp_sense_reset(sw_reset);

		clk_enable(LPS_HW_VAD_CLK);

		lpsense_audio_vad_config(p_df_audio->vad_input_channel_number);
	}

	//audio buffer configuration is 64bit alligned
	uint32_t audio_block_size_in_bytes = (p_df_audio->audio_buf_block_size_in_bytes / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES) * LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES;
	uint32_t audio_buffer_start_in_bytes = ((p_df_audio->audio_buf_offset_in_bytes + LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES - 1) / LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES) * LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES ;
	//audio buffer should be a multiple of audio_block_size
	uint32_t audio_buffer_size_in_bytes = ((p_df_audio->audio_buf_size_in_bytes/audio_block_size_in_bytes)*audio_block_size_in_bytes);

	lpsense_audio_memory_config(p_df_audio->dmic_if_number, p_df_audio->num_of_active_mics, p_df_audio->bit_depth, audio_buffer_start_in_bytes, audio_buffer_size_in_bytes, audio_block_size_in_bytes);

	// Callback is used for both interrupts and DMA callbacks
	lp_sense_register_audio_callback(p_df_audio->audio_sense_callback);
	lp_sense_set_audio_buffer_and_block_size(audio_buffer_start_in_bytes, audio_buffer_size_in_bytes, audio_block_size_in_bytes);

	return rc;
}
#endif

//***************************** Local/Internal Functions *******************************

/**
 * fmin0_mux_select: mux for FMIN0 
 * 		2*2(raw8) or JPEG
 * fmin1_mux_select: mux for FMIN1
 * 		preprocess(raw8), demosaic or RGB
*/
static void  set_scenario_mux(en_lp_sense_fmin0_in	fmin0_mux_select,
							  en_lp_sense_fmin1_in	fmin1_mux_select,
							  en_lp_sense_img_scr	sense_scr,
							  uint32_t				top_en)
{
	st_lp_sense_is_cfg	lp_sense_is_cfg;

	// Select mux for FMIN0 / 1 
	lp_sense_is_cfg.fmin1_mux_select = fmin1_mux_select;
	lp_sense_is_cfg.fmin0_mux_select = 	fmin0_mux_select;
	lp_sense_is_cfg_mux_select(&lp_sense_is_cfg);

	// Select image source 
	st_lp_sense_lps_cfg lpsense_lps_cfg = {0};
	lpsense_lps_cfg.sense_scr = sense_scr;
	lpsense_lps_cfg.top_en =  top_en ;
	if(data_flow.use_dma)	// enable all for DMA
		lpsense_lps_cfg.top_en |= (FMIN0_DMA_EN | FMIN1_B0_DMA_EN | FMIN1_B1_DMA_EN | FMIN1_B2_DMA_EN | AMIN1_DMA_EN );
	lp_sense_top_config(&lpsense_lps_cfg);

	// Select lps_ipi_clk source	
	// If image source is IPI Set ps_ipi_clk_sel in  gear1_cfg_ref_pll 0 : core_clk_buf
	// If image source is Image proc set to  1 : image_proc_ipi_clk
	lp_sense_ipi_clk_sel(sense_scr);
}

static void sense_csi_host_config(st_lp_sense_csihost_config *p_csi_host_config, uint16_t	frame_width, uint16_t	frame_height)
{
	
	// int index, int timing, int interface, int virt_ch, int auto_flush
	// TODO: add include file for dw mipi for that !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
#if 1
	dw_mipi_csi_set_csi2param(p_csi_host_config->csi_id,
							  p_csi_host_config->timing,
							  p_csi_host_config->interface,
							  p_csi_host_config->virt_ch,
							  p_csi_host_config->auto_flush);

	 dw_mipi_csi_set_info(p_csi_host_config->csi_id,
						  p_csi_host_config->code,
						  frame_width,
						  frame_height,
						  p_csi_host_config->lanes,
						  p_csi_host_config->dphy_freq);

	 dw_mipi_csi_init(p_csi_host_config->csi_id);
#else
     dw_mipi_csi_set_csi2param(p_csi_host_config->csi_id, p_csi_host_config->timing, p_csi_host_config->interface,
    		 p_csi_host_config->virt_ch, p_csi_host_config->auto_flush);
     dw_mipi_csi_set_info(p_csi_host_config->csi_id, p_csi_host_config->code, frame_width, frame_height,
    		 p_csi_host_config->lanes,  p_csi_host_config->dphy_freq);
	 dw_mipi_csi_set_dphy_param(p_csi_host_config->csi_id, 1);

     dw_mipi_csi_init(p_csi_host_config->csi_id);
     dw_mipi_csi_host_reset(p_csi_host_config->csi_id);
     dw_mipi_dv_init_seq(p_csi_host_config->csi_id);
     csi_dphy_seteq(p_csi_host_config->csi_id, 1);
     csi_dphy_set_termination(p_csi_host_config->csi_id, config->dphy_term);
#endif
	 data_flow.csi_id = p_csi_host_config->csi_id;
}

/**
 * @brief 		Start loop internal function
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void start_loop_int()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Start LOOP\n");

	// Interrupts
	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	
	en_image_sense_lps_int_cfg imgsense_lps_int_cfg = FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | FMOUT_STREAMING_DONE_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	// This would stream a single frame from fmout
	lp_sense_mif_fmout_start();
}


static void fmout_sense_jpeg_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s >>>\n", __func__);

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn); /* LP Sense concluded processing the current Frame */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | JPEG_INPUT_ERROR_INT_EN|FMIN0_FRAME_STORED_INT_EN|FMOUT_STREAMING_DONE_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s <<<\n", __func__);

}

static void fmout_sense_jpeg_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
#if 1
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
#endif
}

/**
 * @brief 		Stop loop internal function
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void stop_loop_int(void)
{
	// Frame source is LP Sense Memory
	// LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 1. This would stream a single frame.
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Stop LOOP\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	lp_sense_mif_fmin1_b0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	//clk_disable(LPS_MEM_CLK);
	//clk_disable(LPS_CORE_CLK);
	//clk_disable(LPS_REG_CLK);
	//clk_disable(LPS_IMGSENSE_CLK);
}

/**
 * @brief 		Start mem_2x2_cdm internal function
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin0 frame stored
 * 					IMAGE_CHANGE_DETECTED indication from CDM
 * 				Enable lp sense interrupt
 * 					processing done / frame0 stored / fmout done /IMAGE_CHANGE_DETECTED
 * 				Start FMIN0
 * 				FVF Enable
 * 				START FMOUT
 */
static void sense_mem_2x2_cdm_df_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Start mem_2x2_cdm \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* image change detected by CDM module */

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg = FRAME_PROCESSING_DONE_INT_EN | FMIN0_FRAME_STORED_INT_EN | FMOUT_STREAMING_DONE_INT_EN | IMAGE_CHANGE_DETECTED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	// This would stream a single frame from fmout
	//lp_sense_mif_fmout_start();
}

static void iif_sense_wb_demosaic_rgb2yuv_df_start(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Start iif_wb_demosaic_rgb2yuv \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg = FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	lp_sense_mif_fmin1_b012_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);
}

static void sense_mem_wb_demosaic_rgb2yuv_df_start(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Start wb_demosaic_rgb2yuv \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg = FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | FMOUT_STREAMING_DONE_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	lp_sense_mif_fmin1_b012_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);
}

static void sense_mem_wb_demosaic_rgb2yuv_df_stop(void)
{

}


/**
 * @brief 		Stop mem_2x2_cdm internal function
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *					IMAGE_CHANGE_DETECTED indication from CDM
 * 				Stop FMIN0
 * 				FVF Disable
 */
static void sense_mem_2x2_cdm_df_stop(void)
{
	// Frame source is LP Sense Memory
	// LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 1. This would stream a single frame.
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Stop LOOP\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );	/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_imag_chng_dtct_IRQn );		/* image change detected by CDM module */

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);

	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	//Clear indication of CDM Done - it is not associated with any interrupt, hence cannot be cleared by interrupt handler
	lp_sense_lps_status_clear_bit(LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK);
}


/**
 * @brief 		Start imgproc to sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void imgproc_sense_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Image Proc to memory Start\n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */
	
	en_image_sense_lps_int_cfg imgsense_lps_int_cfg = FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN ;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

}


/**
 * @brief 		Stop imgproc to sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void imgproc_stop(void)
{
	// Frame source is LP Sense Memory
	// LP_SENSE_MIF_FMOUT_CFG.FPL_EN = 1. This would stream a single frame.
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Image Proc to memory Stop\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);

	lp_sense_mif_fmin1_b0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);
}

/**
 * @brief 		Start IIF to Sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void iif_sense_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "iif_sense_start \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn ); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );  /* FMin1 frame stored in memory */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN ;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

}

/**
 * @brief 		Stop IIF -> WB -> Demosaic -> RGB2YUV -> Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void iif_sense_wb_demosaic_rgb2yuv_df_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Stop IIF to RGB2YUV to MEM\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	lp_sense_mif_fmin1_b0_stop_cmd();
	lp_sense_mif_fmin1_b012_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
}

/**
 * @brief 		Stop IIF to Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void iif_sense_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Stop IIF to MEM\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
}

/**
 * @brief 		Start CSI HOST RX to Sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void csi_host_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_start \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn ); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn );  			 /* CSI IP interrupt signal */

	// Clocks
	//clk_enable(LPS_MEM_CLK);
	//clk_enable(LPS_CORE_CLK);
	//clk_enable(LPS_REG_CLK);
	//clk_enable(LPS_IMGSENSE_CLK);
	//clk_enable(LPS_CSI_AHB_CLK);
	//clk_enable(LPS_IPI_CLK);
	

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);
	
	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id); 

}

/**
 * @brief 		Stop CSI HOST RX to Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void csi_host_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense Stop CSIHOST to MEM\n");

	NVIC_DisableIRQ(LPSENSE_csi_IRQn);
	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
}

/**
 * @brief	Initialize clocks
 *
 * @details Clocks
 *
 * @param  mode
 *
 * @return	HAL_STATUS_OK
 */
static int32_t sense_df_init_clock(en_lp_sense_df_clock_mode mode)
{
	//TODO: ethan remove can be for first stage in tests 
	/*  Enable clock for all modules in lps subsystem */
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_CLK_ENABLE_OFFSET, 0x7FFFFF);
	//TODO: ethan remove

	// TODO: ethan remove
	//hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_STICKY_RSTN_OFFSET, 0x1FFFF);

	return HAL_STATUS_OK;
}

/**
 * @brief 		Start CSI HOST RX to Sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void csi_host_cdm_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_cdm_start \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn ); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn );  			 /* CSI IP interrupt signal */
	NVIC_EnableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* image change detected by CDM module */

	// Clocks
	//clk_enable(LPS_MEM_CLK);
	//clk_enable(LPS_CORE_CLK);
	//clk_enable(LPS_REG_CLK);
	//clk_enable(LPS_IMGSENSE_CLK);
	//clk_enable(LPS_CSI_AHB_CLK);
	//clk_enable(LPS_IPI_CLK);


	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= CSI_AHB_ERROR_INT_EN | IMAGE_CHANGE_DETECTED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id);

}

/**
 * @brief 		Stop CSI HOST RX to Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void csi_host_cdm_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_cdm_stop\n");

	NVIC_DisableIRQ(LPSENSE_csi_IRQn);
	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */
	NVIC_DisableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* CDM indication */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
}

/**
 * @brief 		Start CSI HOST RX to Sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void csi_host_lpsense_G3_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_lpsense_G3_start \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn ); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn );  			 /* CSI IP interrupt signal */

	// Clocks
	//clk_enable(LPS_MEM_CLK);
	//clk_enable(LPS_CORE_CLK);
	//clk_enable(LPS_REG_CLK);
	//clk_enable(LPS_IMGSENSE_CLK);
	//clk_enable(LPS_CSI_AHB_CLK);
	//clk_enable(LPS_IPI_CLK);


	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_start_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id);

}

/**
 * @brief 		Stop CSI HOST RX to Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void csi_host_lpsense_G3_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_lpsense_G3_stop\n");

	NVIC_DisableIRQ(LPSENSE_csi_IRQn);
	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
}

static void imgproc_sense_jpeg_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn);  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn);  			 	/* CSI IP interrupt signal */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();
	//lp_sense_mif_fmin1_b012_start_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

}

static void imgproc_sense_jpeg_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_DisableIRQ(LPSENSE_csi_IRQn);
	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();
	//lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);

}

static void iif_jpeg_df_start()
{
    LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);
    NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn);  /* FMin1 frame stored in memory */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
    imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN;
    img_sense_lps_int_set(imgsense_lps_int_cfg);

    img_sense_lps_error_enable();

    // Enable / Start FMIN1
    lp_sense_mif_fmin1_b0_start_cmd();
    lp_sense_mif_fmin0_buff_start_cmd();

    img_sense_fvf_enable(LP_SENSE_ENABLE);
}

static void iif_jpeg_df_stop()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn);  /* FMin1 frame stored in memory */

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_stop_cmd();
	//lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);
}

static void csi_host_jpeg_df_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn);  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn);  			 	/* CSI IP interrupt signal */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();
#if !CONFIG_MODULE_JPEG_ENCODER_ENABLED
	lp_sense_mif_fmin1_b012_start_cmd();
#endif

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);
#if 1
	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id);
#else
	dw_mipi_csi_host_wakeup(data_flow.csi_id);
#endif
}

void hal_sense_df_status()
{
	dw_mipi_csi_status(data_flow.csi_id);
}

int32_t hal_sense_register_isr_handler(lp_sense_cb_f event_cb_func)
{
	if (event_cb_func == NULL)
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "Invalid callback function pointer\n");
		return HAL_ERROR_PARAMETER;
	}
	lp_sense_register_callback(event_cb_func);
	return HAL_STATUS_OK;
}

int32_t hal_sense_enable_isr(bool enable)
{
	if (enable)
	{
		NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn);
	}
	else
	{
		NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn);
	}
	return HAL_STATUS_OK;
}

static void csi_host_jpeg_df_start_for_programmer()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn);  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn);  			 	/* CSI IP interrupt signal */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN | PROG_COPY_DONE_INT_EN | FMIN0_FRAME_STORED_INT_EN | JPEG_INPUT_ERROR_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	/* JPEG preroll use case requires raw and jpeg capture together */
	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b0_start_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_buff_start_cmd();

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	/* CSI wakeup function call is not required since frame capture is happening in G1 */
	//dw_mipi_csi_host_wakeup(data_flow.csi_id);
}

static void csi_host_jpeg_df_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "%s\n", __func__);

	NVIC_DisableIRQ(LPSENSE_csi_IRQn);
	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable / Start FMIN0
	lp_sense_mif_fmin0_stop_cmd();

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
}

/**
 * @brief 		Start CSI HOST RX to Sense memory
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 * 				Enable lp sense interrupt
 * 					processing done / frame stored / fmout done
 * 				Start FMIN1
 * 				FVF Enable
 * 				START FMOUT
 */
static void csi_host_lpsense_statistics_start(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "csi_host_lpsense_statistics_start \n");

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn ); /* LP Sense concluded processing the current Frame */
	NVIC_EnableIRQ(LPSENSE_fmin1_frm_stored_IRQn );  /* FMin1 frame stored in memory */
	NVIC_EnableIRQ(LPSENSE_csi_IRQn );  			 /* CSI IP interrupt signal */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | FMIN1_FRAME_STORED_INT_EN | CSI_AHB_ERROR_INT_EN | STAT_RANGE_EXEEDED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_start_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_ENABLE);

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id);
}

#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
static void lpsense_audio_start(void)
{
	LOG_INFO(LOG_MOD_LP_SENSE, "%s\n", __FUNCTION__);
	if(data_flow.vad_enable)
		NVIC_EnableIRQ(LPSENSE_voice_activity_IRQn);
	NVIC_EnableIRQ(LPSENSE_amin_block_rdy_IRQn);

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	if(data_flow.vad_enable)
		imgsense_lps_int_cfg |= VOICE_ACTIVITY_DETECTED_INT_EN;
	imgsense_lps_int_cfg |= AMIN_BLOCK_RDY_INT_EN ;// | AMIN_TRESH_IND_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// enable Audio memory (pre-store)
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN, APS_EN, 1)

	// enable Audio Sense Top Configuration
	if (data_flow.dmic_if_number  == 0)
	{
		HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF0_EN, 1);
		HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID0_EN, 1);
		if (data_flow.audio_num_of_channels == 2)
			HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID1_EN, 1);
	}
	if (data_flow.dmic_if_number  == 1)
	{
		HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF1_EN, 1);
		HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID2_EN, 1);
		if (data_flow.audio_num_of_channels == 2)
			HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID3_EN, 1);
	}

	uint32_t reg_val = hw_reg_read(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET);

	reg_val &= LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_MASK; // keep clk source setting

	reg_val |= LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_SET(1) |
			   ((data_flow.dmic_if_number == 0) ? LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_SET(1) : LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_SET(0)) |
			   LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_SET(1) |
			   LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_SET(1);
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET, reg_val);
}

static void lpsense_audio_stop(void)
{
	LOG_INFO(LOG_MOD_LP_SENSE, "%s\n", __FUNCTION__);
	if(data_flow.vad_enable)
		NVIC_DisableIRQ(LPSENSE_voice_activity_IRQn);
	NVIC_DisableIRQ(LPSENSE_amin_block_rdy_IRQn);

	// disable Audio memory (pre-store)
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_MIF_AMIN, APS_EN, 0)

	// Audio Sense inactive DM_IFx_EN=0,  TVALIDx_EN=0, MF_COUNT_VAL=0. DM clock is gated off and does not reach audio sense.

	uint32_t reg_val = hw_reg_read(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET);
	reg_val &= LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_MASK; // keep clk source setting
	reg_val |= LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_SET(0) |
			   LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_SET(0) |
			   LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_SET(0) |
			   LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_SET(0) |
			   LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_SET(0);
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET, reg_val);

	// disable Audio Sense Top Configuration
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF0_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID0_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID1_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, DM_IF1_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID2_EN, 0);
	HW_REG_FIELD_WRITE(LPS_LPSENSE_BASE_ADDRESS, LPS_LPSENSE_LP_SENSE_AS, TVALID3_EN, 0);
}
#endif

/**
 * @brief 		Start imgproc - imgres to lpsense
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 				Enable lp sense interrupt
 * 					processing done
 * 				FVF Enable
 */
static void imgres_lpsense_statistics_demosaic_cdm_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "ImgRes to LPSense Start\n");
	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	//STAT_RANGE_EXEEDED interrupt is received in LPSENSE_c0_IRQn - enabled by hal_sense_df_start
	NVIC_EnableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* image change detected by CDM module */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | STAT_RANGE_EXEEDED_INT_EN | IMAGE_CHANGE_DETECTED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_start_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_ENABLE);

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);
}

/**
 * @brief 		Stop imgproc - imgres to lpsense
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void imgres_lpsense_statistics_demosaic_cdm_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "ImgRes to LPSense Stop\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* CDM indication */

	lp_sense_mif_fmin1_b0_stop_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_DISABLE);

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);
}

static void csi_host_lpsense_statistics_demosaic_cdm_start()
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Csi host to LPSense Start (statistics, CDM, demosaic)\n");

	// Clocks
	clk_enable(LPS_MEM_CLK);
	clk_enable(LPS_CORE_CLK);
	clk_enable(LPS_REG_CLK);
	clk_enable(LPS_IMGSENSE_CLK);
	clk_enable(LPS_CSI_AHB_CLK);
	clk_enable(LPS_IPI_CLK);

	NVIC_EnableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	//STAT_RANGE_EXEEDED interrupt is received in LPSENSE_c0_IRQn - enabled by hal_sense_df_start
	NVIC_EnableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* image change detected by CDM module */

	en_image_sense_lps_int_cfg imgsense_lps_int_cfg;
	uint32_t imgsense_lps_int_raw = 0;
	img_sense_lps_int_get(&imgsense_lps_int_raw);
	imgsense_lps_int_cfg = (en_image_sense_lps_int_cfg)imgsense_lps_int_raw;
	imgsense_lps_int_cfg |= FRAME_PROCESSING_DONE_INT_EN | STAT_RANGE_EXEEDED_INT_EN | IMAGE_CHANGE_DETECTED_INT_EN;
	img_sense_lps_int_set(imgsense_lps_int_cfg);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_start_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_ENABLE);

	// stop IPI to Pixel
	lp_sense_ipi_enable(true);

	// Configure FVF -- enabled
	img_sense_fvf_enable(LP_SENSE_ENABLE);

	dw_mipi_csi_host_reset(data_flow.csi_id);
	dw_mipi_dv_init_seq(data_flow.csi_id);
	dw_mipi_csi_host_wakeup(data_flow.csi_id);
}


/**
 * @brief 		Stop csihost to lpsense
 *
 * @details		Enable Vector IRQ for
 * 					processing done
 * 				Enable lp sense interrupt
 * 					processing done
 * 				FVF Enable
 */
static void csi_host_lpsense_statistics_demosaic_cdm_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Csi host to LPSense Stop (statistics, CDM, demosaic)\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_imag_chng_dtct_IRQn );/* CDM indication */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_DISABLE);

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
}
/**
 * @brief 		Stop CSI HOST RX to Sense memory
 *
 * @details		Disable Vector IRQ for
 * 					processing done
 * 					fmin1 frame stored
 *
 * 				Stop FMIN1
 * 				FVF Disable
 */
static void csi_host_lpsense_statistics_stop(void)
{
	LOG_DEBUG(LOG_MOD_LP_SENSE, "Csi host to LPSense Stop (statistics, CDM, demosaic)\n");

	NVIC_DisableIRQ(LPSENSE_frm_prcssing_done_IRQn );/* LP Sense concluded processing the current Frame */
	NVIC_DisableIRQ(LPSENSE_fmin1_frm_stored_IRQn );/* FMin1 frame stored in memory */

	// stop IPI to Pixel
	lp_sense_ipi_enable(false);

	// Enable / Start FMIN1
	lp_sense_mif_fmin1_b012_stop_cmd();

	// Enable Statistics
	img_sense_statistics_enable(LP_SENSE_DISABLE);

	// Configure FVF -- disable
	img_sense_fvf_enable(LP_SENSE_DISABLE);

	// Clocks
	clk_disable(LPS_MEM_CLK);
	clk_disable(LPS_CORE_CLK);
	clk_disable(LPS_REG_CLK);
	clk_disable(LPS_IMGSENSE_CLK);
	clk_disable(LPS_CSI_AHB_CLK);
	clk_disable(LPS_IPI_CLK);
	clk_disable(LPS_STS_MEM_CLK);

}


/**
 * check if programmer memory is overwritten by offset / size 
 * offset in  64-bit memory entries 
 * num_of_sub_buf   number of sub buffers (pre-roll)
 * size in  64-bit memory entries 
 * mem_2_validate   sense_mem_type
*/
static bool is_sense_mem_overwritten(en_sense_mem_type mem_2_validate, uint32_t offset, uint32_t size, uint8_t num_of_sub_buf)
{

	// Verify in mem sense boundary
	if( (offset + size) >= (LPS_MEM_TOTAL_SIZE / 8) )
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "LP Sense boundaries<%x>  input<%x>\n",(LPS_MEM_TOTAL_SIZE/8), (offset + size)  );
		return true;
	}

	// Verify programmer 
	if(mem_2_validate & PROGRAMMER_E)
	{
		// programmer starts from offset 0 
		if( (offset < lp_sense_programmer_size()) && size)
		{
			LOG_ERROR(LOG_MOD_LP_SENSE, "LP Sense programmer mem overwritten in offset<%x> size<%x>\n", offset, lp_sense_programmer_size());
			return true;	
		}
	}

	// Verify CDM
	if(mem_2_validate & CDM_E)
	{
		if( (offset + size) >  (LPS_MEM_CDM_MEM_ADDR_OFFSET / 8) )
		{
			LOG_ERROR(LOG_MOD_LP_SENSE, "LP Sense cdm mem overwritten in offset+size<%x>\n", (offset + size) );
			return true;	
		}
	}

	if(num_of_sub_buf > 1)  // If pre-roll enabled, verify that frame is note overwriting the addresses where INITIAL_SUB_BUF_INDEX is managed (SUB_BUF_INDEX_ADR for fmin0 and fmin1)
	{
		//buffer must start after the FMIN1 INITIAL_SUB_BUF_INDEX entry: address + entry size, in units of 64-bit
		if(offset <= ((LPS_PROGRAMMER_FMIN1_INITIAL_SUB_BUF_INDEX_ADDESS_OFFSET+4)>>2) )
		{
			LOG_ERROR(LOG_MOD_LP_SENSE, "LP Sense Sub buffer index overwritten: frame should be stored from offset <%x> and up\n", LPS_PROGRAMMER_FMIN1_INITIAL_SUB_BUF_INDEX_ADDESS_OFFSET+4 );
			return true;
		}
	}
	return false;
}

#if RUN_UNITY_TEST
 	bool g_is_sense_mem_overwritten(uint8_t mem_2_validate, uint32_t offset, uint32_t size, uint8_t num_of_sub_buf)
	{
		return is_sense_mem_overwritten((en_sense_mem_type)mem_2_validate, offset, size,  num_of_sub_buf);		
	}
#endif
