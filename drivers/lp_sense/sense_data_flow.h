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
 * @file	sense_data_flow.h
 *
 * @brief	High level API for the LP Sense
*
*
* @details	Contains the following built in scenarios
* 			1. ECHO -- Memory to Memory
*
*/

#ifndef _LP_SENSE_DATA_FLOW_H_
#define _LP_SENSE_DATA_FLOW_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include "dev_common.h"
#include "hal_common.h"
#include "lp_sense.h"
#include "sense_error_codes.h"
#include "image_sense.h"
#include "jpeg_encoder.h"
#include "block2x2_sense.h"

//***************************** Type definitions *******************************


/**
 * @brief  LP sense clock Image processing modes
 *
 * 		   G1: Clocks are derived from XTAL
 * 		   G2/3: Clocks are derived from PLL
 */
typedef enum lp_sense_df_clock_mode{
	LP_SENSE_CLOCK_MD_G1_MODE0 = 0,			///< mode 0, gear 1 ,
	LP_SENSE_CLOCK_MD_G1_MODE1 = 1,			///< mode 1, gear 1 ,
	LP_SENSE_CLOCK_MD_G2_3_MODE2 = 2,		///< mode 2, gear 2 3 ,
	LP_SENSE_CLOCK_MD_G2_3_MODE3 = 3,		///< mode 3, gear 2 3
	LP_SENSE_CLOCK_MD_INVALID,				///< INVALID MODE
}en_lp_sense_df_clock_mode;

/**
 * @brief	IIF DATA PATH: Image interface type
 */
typedef enum lp_sense_iif_type{
	LP_SENSE_IIF_PARALLEL 			= 0,	///< parallel interface
	LP_SENSE_IIF_SERIAL  			= 1,	///< serial interface
	LP_SENSE_IIF_INVALID 		    = 2
}en_lp_sense_iif_type;

/**
 * @brief	IIF BIT DEPTH
 */
typedef enum lp_sense_iif_bit_depth{
	LP_SENSE_IIF_ONE_BIT 			= 0,
	LP_SENSE_IIF_FOUR_BIT  			= 1,
	LP_SENSE_IIF_EIGHT_BIT 		    = 2
}en_lp_sense_iif_bit_depth;

/**
 * @brief	DATA PATH: Loop configuration
 *
 */
typedef struct lp_sense_df_loop{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	// FMOUT
	uint32_t  	mout_start_offset_in_bytes; ///< start address of Mout Buffer.

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt
}st_lp_sense_df_loop;

/**
 * @brief	DATA PATH: memory 2x2 cdm configuration
 *
 */
typedef struct lp_sense_df_mem_2x2_cdm{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	// FMIN0
	uint8_t		num_of_fmin0_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint8_t		fmin0_line_padding; 			//<	Line padding for FMIn 0
	uint32_t	fmin0_offset_in_bytes;

	// FMOUT
	uint32_t  	mout_start_offset_in_bytes; ///< start address of Mout Buffer.

	//2x2
	uint32_t  	block_2x2_out0_mode;

	//CDM
	uint32_t	bypass_erosion;
	uint32_t	min_dist;
	uint32_t	reactance;
	uint32_t	relaxation;
	uint32_t	tolerance;
	uint32_t	erose_thresh;
	uint32_t	hot_pix_thresh;
	uint32_t	num_hot_pix_bin_x_thresh;
	uint32_t	num_hot_pix_bin_y_thresh;
	uint32_t	consec_hot_bins_x;
	uint32_t	consec_hot_bins_y;

	lp_sense_cb_f sense_callback;			///< callback for CDM status and DMA

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	void* 		p_cdm_threshold_buffer;
	uint32_t 	cdm_threshold_buffer_size;
}st_lp_sense_df_mem_2x2_cdm;


/**
 * @brief	DATA PATH: CSI HOST RX 2 to sense memory  configuration
 */
typedef enum lp_sense_csi_rx_id{
	LP_SENSE_CSI_RX1 			= 0,	///< csi host RX 1
	LP_SENSE_CSI_RX2 			= 1,	///< csi host RX 2
	LP_SENSE_CSI_RX_INVALID		= 2
}en_lp_sense_csi_rx_id;

typedef struct lp_sense_csihost_config{
	en_lp_sense_csi_rx_id 	csi_id; 	///< MUST BE LP_SENSE_CSI_RX2
	int32_t 				timing;
	int32_t 				interface;
	int32_t 				virt_ch;
	int32_t 				auto_flush;

	int32_t					code;
	int32_t					lanes;
	int32_t					dphy_freq;

}st_lp_sense_csihost_config;

typedef struct lp_sense_df_iif_mem{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	en_lp_sense_iif_type iif_type;
	en_lp_sense_iif_bit_depth iif_bit_depth;

	bool		is_single_shot;				//< 1 for single shot
	uint16_t 	fc_block_width;
	uint16_t 	fc_block_height;
	uint8_t 	is_window_enable;

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer,  Counts 64-bit memory entries
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	bool		use_programmer;

}st_lp_sense_df_iif_mem;

typedef struct lp_sense_df_iif_jpeg_mem{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	en_lp_sense_iif_type iif_type;
	en_lp_sense_iif_bit_depth iif_bit_depth;

	bool		is_single_shot;				//< 1 for single shot
	uint16_t 	fc_block_width;
	uint16_t 	fc_block_height;
	uint8_t 	is_window_enable;

	uint32_t frame_raw_offset_in_bytes;
	uint32_t frame_r_offset_in_bytes;
	uint32_t frame_g_offset_in_bytes;
	uint32_t frame_b_offset_in_bytes;

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer,  Counts 64-bit memory entries
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	bool		use_programmer;

	// White Balance
	en_lp_sense_white_bl_mode   wb_mode;                // WB mode of operation
	uint32_t                    wb_p00_mantissa;
	uint32_t                    wb_p00_exponent;
	uint32_t                    wb_p01_mantissa;
	uint32_t                    wb_p01_exponent;
	uint32_t                    wb_p10_mantissa;
	uint32_t                    wb_p10_exponent;
	uint32_t                    wb_p11_mantissa;
	uint32_t                    wb_p11_exponent;

	// Demosaic
	en_img_sense_demosaic_mode demosaic_mode;           // Demosaic mode

	// RGB2YUV
	uint8_t                         rgb2yuv_avg_on;     // Enable averaging for YUV422 and YUV420
	en_lp_sense_rgb2yuv_out0_mode   rgb2yuv_out0_mode;  // RGB2YUV mode of operation for output 0
	en_lp_sense_rgb2yuv_out1_mode   rgb2yuv_out1_mode;  // RGB2YUV mode of operation for output 1

	// JPEG encoder
	en_jpeg_input_type      input_type;                 // JPEG encoder input type  (Disabled / YUV444 / YUV422 / MONO)
	en_lp_sense_image_size  image_size;                 // Valid image size         (480x270 / 640x480 / 500x500)

	// Output from mux to FMIN1
	en_lp_sense_fmin1_in fmin1_mux_select;              // define the source content of FMIN1: PREPROCESS, DEMOSAIC, RGB2YUV

	uint32_t fmin0_sub_buff_count;
	uint32_t fmin0_sub_buff_size;

	//IIF Config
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

	uint8_t pack_mode;
	uint8_t start_of_frame_header_exist;
	uint8_t end_of_frame_header_exist;
	uint8_t data_header_exist;
	uint8_t data_header_last_index;
	uint8_t error_check_enable;
	uint8_t start_of_frame_header_last_index;
	uint8_t end_of_frame_header_last_index;

}st_lp_sense_df_iif_jpeg_mem;

typedef struct lp_sense_df_csihost_mem{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	bool		is_single_shot;				//< 1 for single shot

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer,  Counts 64-bit memory entries
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	bool		use_programmer;

	// CSI HOST
	st_lp_sense_csihost_config csi_host_config;
}st_lp_sense_df_csihost_mem;

typedef struct lp_sense_df_csihost_cdm_mem{
	// RES (for FVF)
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	// RES (for FC pre-processing)
	uint16_t  	pre_proc_frame_width;
	uint16_t  	pre_proc_frame_height;

	// FC pre-processing,in case windowing enabled
	bool		window_en; 			///<  true = windowing enabled Enable windowing. Window dimensions are defined by FRAME_WIDTH and FRAME_HEIGHT.
	uint16_t	win_start_h;			///< The horizontal coordinate
	uint16_t	win_start_v;


	// FMIN0
	uint8_t		num_of_fmin0_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t	fmin0_offset_in_bytes;

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	bool		use_programmer;

	// CSI HOST
	st_lp_sense_csihost_config csi_host_config;

	//2x2
	uint32_t  	block_2x2_out0_mode;

	//CDM
	uint32_t	bypass_erosion;
	uint32_t	min_dist;
	uint32_t	reactance;
	uint32_t	relaxation;
	uint32_t	tolerance;
	uint32_t	erose_thresh;
	uint32_t	hot_pix_thresh;
	uint32_t	num_hot_pix_bin_x_thresh;
	uint32_t	num_hot_pix_bin_y_thresh;
	uint32_t	consec_hot_bins_x;
	uint32_t	consec_hot_bins_y;

}st_lp_sense_df_csihost_cdm_mem;

typedef struct lp_sense_df_csihost_lpsense_G3{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	uint32_t	frame_raw_offset_in_bytes;
	uint32_t  	frame_r_offset_in_bytes;
	uint32_t  	frame_g_offset_in_bytes;
	uint32_t  	frame_b_offset_in_bytes;

	//Demosaic
	en_img_sense_demosaic_mode	demosaic_mode;			// demosaic_mode

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	// CSI HOST
	st_lp_sense_csihost_config csi_host_config;

}st_lp_sense_df_csihost_lpsense_G3;

typedef struct csi_imgproc_sense{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer,  Counts 64-bit memory entries
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	bool is_single_shot;								// 1 for single shot

}st_csi_imgproc_sense;


typedef struct csi_imgproc_jpeg_sense
{
	// Resolution
	uint16_t frame_width;
	uint16_t frame_height;

	uint32_t frame_jpeg_offset_in_bytes;
	uint32_t frame_raw_offset_in_bytes;
	uint32_t frame_r_offset_in_bytes;
	uint32_t frame_g_offset_in_bytes;
	uint32_t frame_b_offset_in_bytes;

	// FMIN1
	uint8_t	num_of_fmin_sub_buff;						// The number of FMin sub buffers (NUM_OF_FMIN_SUB_BUFF >= 1)
	uint32_t fmin1_b0_offset_in_bytes;					// Start offset of FMin Buffer
	uint32_t fmin1_b1_offset_in_bytes;
	uint32_t fmin1_b2_offset_in_bytes;
	uint32_t fmin1_sub_buf_offset_adr;					// LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	// FMOUT
	uint32_t mout_start_offset_in_bytes; 				// start address of Mout Buffer

	lp_sense_cb_f sense_callback;						// callback for status result of SENSE and DMA

	// DMA
	uint32_t dma_dest_addr;								// when DMA is being used, copy fmin to destination address
	bool use_dma; 		 								// true: use DMA, false: use interrupt

	bool is_single_shot;								// 1 for single shot

	// White Balance
	en_lp_sense_white_bl_mode	wb_mode;				// WB mode of operation
	uint32_t 					wb_p00_mantissa;
	uint32_t 					wb_p00_exponent;
	uint32_t 					wb_p01_mantissa;
	uint32_t 					wb_p01_exponent;
	uint32_t 					wb_p10_mantissa;
	uint32_t 					wb_p10_exponent;
	uint32_t 					wb_p11_mantissa;
	uint32_t 					wb_p11_exponent;

	// Demosaic
	en_img_sense_demosaic_mode demosaic_mode;			// Demosaic mode

	// RGB2YUV
	uint8_t							rgb2yuv_avg_on;		// Enable averaging for YUV422 and YUV420
	en_lp_sense_rgb2yuv_out0_mode	rgb2yuv_out0_mode;	// RGB2YUV mode of operation for output 0
	en_lp_sense_rgb2yuv_out1_mode	rgb2yuv_out1_mode;	// RGB2YUV mode of operation for output 1

	// JPEG encoder
	en_jpeg_input_type		input_type;					// JPEG encoder input type	(Disabled / YUV444 / YUV422 / MONO)
	en_lp_sense_image_size	image_size;					// Valid image size 		(480x270 / 640x480 / 500x500)

	// Output from mux to FMIN1
	en_lp_sense_fmin1_in fmin1_mux_select;				// define the source content of FMIN1: PREPROCESS, DEMOSAIC, RGB2YUV

}st_csi_imgproc_jpeg_sense;

typedef struct lp_sense_df_WB_Demosaic_RGB2YUV{
	// RES
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	// FMIN1
	uint8_t		num_of_fmin_sub_buff;		//<	The number of FMin sub buffers. NUM_OF_FMIN_SUB_BUFF >=1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< Start offset of FMin Buffer
	uint32_t  	fmin1_b1_offset_in_bytes;
	uint32_t  	fmin1_b2_offset_in_bytes;
	uint32_t 	fmin1_sub_buf_offset_adr;	///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	// FMOUT
	uint32_t  	mout_start_offset_in_bytes; ///< start address of Mout Buffer.

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

	//DMA
	uint32_t	dma_dest_addr;				///< when DMA used, copy fmin to dest addr
	bool	  	use_dma; 		 			///< true=use DMA, false use interrupt

	//WB
	en_lp_sense_white_bl_mode	wb_mode;	// WB mode of operation
	uint32_t 					wb_p00_mantissa;
	uint32_t 					wb_p00_exponent;
	uint32_t 					wb_p01_mantissa;
	uint32_t 					wb_p01_exponent;
	uint32_t 					wb_p10_mantissa;
	uint32_t 					wb_p10_exponent;
	uint32_t 					wb_p11_mantissa;
	uint32_t 					wb_p11_exponent;

	//Demosaic
	en_img_sense_demosaic_mode	demosaic_mode;			// demosaic_mode

	//RGB2YUV
	uint8_t							rgb2yuv_avg_on;		// Enable averaging for YUV422 and YUV420
	en_lp_sense_rgb2yuv_out0_mode	rgb2yuv_out0_mode;	// RGB2YUV mode of operation for output 0
	en_lp_sense_rgb2yuv_out1_mode	rgb2yuv_out1_mode;	// RGB2YUV mode of operation for output 1

	//Output from mux to FMIN1
	en_lp_sense_fmin1_in	fmin1_mux_select;	//define the source content of FMIN1 : PREPROCESS, DEMOSAIC, RGB2YUV

}st_lp_sense_df_WB_Demosaic_RGB2YUV;

typedef struct lp_sense_df_csihost_statistics{
	uint16_t  						frame_width;
	uint16_t  						frame_height;

	// RES (for FC pre-processing)
	uint16_t  						pre_proc_frame_width;
	uint16_t  						pre_proc_frame_height;

	// FC pre-processing,in case windowing enabled
	bool							window_en; 				///<  true = windowing enabled Enable windowing. Window dimensions are defined by FRAME_WIDTH and FRAME_HEIGHT.
	uint16_t						win_start_h;			///< The horizontal coordinate
	uint16_t						win_start_v;

	uint32_t						fmin1_offset_in_bytes;
	st_image_sense_statistics_cfg 	statistics_cfg;
	uint32_t						block_2x2_out0_mode;
	st_lp_sense_csihost_config 		csi_host_config;
	lp_sense_cb_f 					sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet
}st_lp_sense_df_csihost_statistics;

typedef struct lp_sense_df_jpeg
{
	// Resolution
	uint16_t frame_width;
	uint16_t frame_height;

	// RES (for FC pre-processing)
	uint16_t  pre_proc_frame_width;
	uint16_t  pre_proc_frame_height;

	// FC pre-processing,in case windowing enabled
	bool	 window_en; 			///<  true = windowing enabled Enable windowing. Window dimensions are defined by FRAME_WIDTH and FRAME_HEIGHT.
	uint16_t win_start_h;			///< The horizontal coordinate
	uint16_t win_start_v;

	uint32_t frame_raw_offset_in_bytes;
	uint32_t frame_r_offset_in_bytes;
	uint32_t frame_g_offset_in_bytes;
	uint32_t frame_b_offset_in_bytes;

	// FMIN1
	uint8_t	num_of_fmin_sub_buff;						// The number of FMin sub buffers (NUM_OF_FMIN_SUB_BUFF >= 1)
	uint32_t fmin1_b0_offset_in_bytes;					// Start offset of FMin Buffer
	uint32_t fmin1_b1_offset_in_bytes;
	uint32_t fmin1_b2_offset_in_bytes;
	uint32_t fmin1_sub_buf_offset_adr;					// LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR

	// FMOUT
	uint32_t mout_start_offset_in_bytes; 				// start address of Mout Buffer

	lp_sense_cb_f sense_callback;						// callback for status result of SENSE and DMA

	// DMA
	uint32_t dma_dest_addr;								// when DMA is being used, copy fmin to destination address
	bool use_dma; 		 								// true: use DMA, false: use interrupt

	bool is_single_shot;								// 1 for single shot

	// White Balance
	en_lp_sense_white_bl_mode	wb_mode;				// WB mode of operation
	uint32_t 					wb_p00_mantissa;
	uint32_t 					wb_p00_exponent;
	uint32_t 					wb_p01_mantissa;
	uint32_t 					wb_p01_exponent;
	uint32_t 					wb_p10_mantissa;
	uint32_t 					wb_p10_exponent;
	uint32_t 					wb_p11_mantissa;
	uint32_t 					wb_p11_exponent;

	// Demosaic
	en_img_sense_demosaic_mode demosaic_mode;			// Demosaic mode

	// RGB2YUV
	uint8_t							rgb2yuv_avg_on;		// Enable averaging for YUV422 and YUV420
	en_lp_sense_rgb2yuv_out0_mode	rgb2yuv_out0_mode;	// RGB2YUV mode of operation for output 0
	en_lp_sense_rgb2yuv_out1_mode	rgb2yuv_out1_mode;	// RGB2YUV mode of operation for output 1

	// JPEG encoder
	en_jpeg_input_type		input_type;					// JPEG encoder input type	(Disabled / YUV444 / YUV422 / MONO)
	en_lp_sense_image_size	image_size;					// Valid image size 		(480x270 / 640x480 / 500x500)

	// Output from mux to FMIN1
	en_lp_sense_fmin1_in fmin1_mux_select;				// define the source content of FMIN1: PREPROCESS, DEMOSAIC, RGB2YUV

	// Automatically create LP Sense block configuration in G1
	bool use_programmer;

	// MIPI CSI
	st_lp_sense_csihost_config csi_host_config;

#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
	uint32_t fmin0_sub_buff_count;
	uint32_t fmin0_sub_buff_size;
#endif

}st_lp_sense_df_jpeg;

typedef struct lp_sense_df_sts_demosaic_cdm{
	// RES (for FVF) - should be exactly as received from ImgRes
	uint16_t  	frame_width;
	uint16_t  	frame_height;

	bool		single_shot_en;

	// RES (for FC pre-processing)
	uint16_t  	pre_proc_frame_width;
	uint16_t  	pre_proc_frame_height;

	// FC pre-processing,in case windowing enabled
	bool		window_en; 			///<  true = windowing enabled Enable windowing. Window dimensions are defined by FRAME_WIDTH and FRAME_HEIGHT.
	uint16_t	win_start_h;			///< The horizontal coordinate
	uint16_t	win_start_v;

	st_image_sense_statistics_cfg 	statistics_cfg;

	en_block_2x2_out0_mode	block_2x2_out0_mode;	//BLOCK_2X2_OUT0_MODE_DISABLED means CDM is disabled

	//CDM
	uint32_t	bypass_erosion;
	uint32_t	min_dist;
	uint32_t	reactance;
	uint32_t	relaxation;
	uint32_t	tolerance;
	uint32_t	erose_thresh;
	uint32_t	hot_pix_thresh;
	uint32_t	num_hot_pix_bin_x_thresh;
	uint32_t	num_hot_pix_bin_y_thresh;
	uint32_t	consec_hot_bins_x;
	uint32_t	consec_hot_bins_y;

	//Demosaic
	en_img_sense_demosaic_mode	demosaic_mode;

	// FMIN1
	uint32_t  	fmin1_b0_offset_in_bytes;	///< 8 byte aligned
	uint32_t  	fmin1_b1_offset_in_bytes;	///< 8 byte aligned
	uint32_t  	fmin1_b2_offset_in_bytes;	///< 8 byte aligned
	uint32_t 	fmin1_b0_size_in_bytes;		///< should be a multiple of 8 bytes
	uint32_t 	fmin1_b1_2_size_in_bytes;	///< should be a multiple of 8 bytes

	lp_sense_cb_f sense_callback;			///< callback for status result of SENSE and DMA TODO:???? not complete yet
}st_lp_sense_df_sts_demosaic_cdm;


#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
typedef enum lp_sense_sample_size{
	LP_SENSE_SAMPLE_SIZE_24BIT    = 0,
	LP_SENSE_SAMPLE_SIZE_16BIT    = 1,
}en_lp_sense_sample_size;

typedef struct lp_sense_df_audio
{
	lp_sense_audio_cb_f    		audio_sense_callback;
	uint8_t 					dmic_if_number;					//0 or 1
	uint8_t 					num_of_active_mics;
	en_lp_sense_sample_size 	bit_depth;				        //sample size LP Sense memory: 16 bit/24bit
	uint16_t 					sample_rate;
	bool						vad_enable;
	uint8_t 					vad_input_channel_number;		//0 - 3
	uint32_t 					audio_buf_offset_in_bytes;
	uint32_t 					audio_buf_size_in_bytes;
	uint32_t 					audio_buf_block_size_in_bytes;
}st_lp_sense_df_audio;
#endif

//***************************** Interface / API  *******************************
int32_t hal_sense_df_init(en_lp_sense_df_clock_mode mode);
int32_t hal_sense_df_uninit(void);
int32_t hal_sense_df_start(void);
int32_t hal_sense_df_stop(void);
void hal_sense_df_status(void);
int32_t hal_sense_iif_reset(bool state);

//Get Fmin0 Sub Buff Index for Prerolling buffer usecase
int32_t hal_sense_df_fmin0_get_subbuff_index(uint32_t *index);

// Trigger capture in case of one shot 
void hal_sense_one_shot_retrigger(void);

void hal_sense_fmout_retrigger(void);
int32_t hal_sense_register_isr_handler(lp_sense_cb_f event_cb_func);
int32_t hal_sense_enable_isr(bool enable);

//--Data flows configuration
int32_t hal_sense_mem_loop_dfconfig(st_lp_sense_df_loop *p_df_loop);
int32_t hal_sense_mem_loop_jpeg_dfconfig(st_csi_imgproc_jpeg_sense *p_df_loop);
int32_t hal_sense_iif_sense_dfconfig(st_lp_sense_df_iif_mem *p_df_iif_sense);
int32_t hal_sense_iif_sense_wb_rgb2yuv_dfconfig(st_lp_sense_df_iif_mem *p_df_iif_sense);
int32_t hal_sense_iif_sense_jpeg_dfconfig(st_lp_sense_df_iif_jpeg_mem *p_df_iif_jpeg);
int32_t hal_sense_csihost_sense_dfconfig(st_lp_sense_df_csihost_mem *p_df_csi_sense);
int32_t hal_sense_csihost_sense_cdm_dfconfig(st_lp_sense_df_csihost_cdm_mem *p_df_csi_sense);
int32_t hal_sense_programmer_init(void);
int32_t hal_sense_mem_2x2_cdm_dfconfig(st_lp_sense_df_mem_2x2_cdm *p_df_mem_2x2_cdm);
int32_t hal_sense_imgproc_to_sense_dfconfig(st_csi_imgproc_sense *p_df_csi_imgproc_sense);
int32_t hal_sense_imgproc_to_sense_jpeg_dfconfig(st_csi_imgproc_jpeg_sense *p_df_csi_imgproc_sense);
int32_t hal_sense_wb_demosaic_RGB2YUV_dfconfig(st_lp_sense_df_WB_Demosaic_RGB2YUV *p_df_cfg);
int32_t hal_sense_csihost_G3_dfconfig(st_lp_sense_df_csihost_lpsense_G3 *p_df_cfg);
int32_t hal_sense_config_df_sensor_to_memory(st_lp_sense_df_jpeg *p_df_cfg);
int32_t hal_sense_csihost_statistics_dfconfig(st_lp_sense_df_csihost_statistics *p_df_csi_sense);
int32_t hal_sense_imgres_to_lpsense_statistics_demosaic_cdm_dfconfig(st_lp_sense_df_sts_demosaic_cdm *p_df_lpsense, bool demosaic_enable, bool cdm_enable);
int32_t hal_sense_csihost_to_lpsense_statistics_demosaic_cdm_dfconfig(st_lp_sense_csihost_config *p_csi_host_config, st_lp_sense_df_sts_demosaic_cdm *p_df_lpsense, bool demosaic_enable, bool cdm_enable);
#if CONFIG_MODULE_LP_SENSE_AUDIO_ENABLED
int32_t hal_sense_audio_dfconfig(st_lp_sense_df_audio *p_df_audio);
#endif

#if RUN_UNITY_TEST
 	bool g_is_sense_mem_overwritten(uint8_t mem_2_validate, uint32_t offset, uint32_t size, uint8_t num_of_sub_buf);
#endif 

#ifdef __cplusplus
}
#endif

#endif	// _LP_SENSE_DATA_FLOW_H_
