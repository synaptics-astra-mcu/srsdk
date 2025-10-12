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
 * @file	jpeg_encoder.h
 *
 * @brief	This file contains the JPEG encoder driver macros, type definitions and function declarations
 *
 * @details
 */

#ifndef _JPEG_ENCODER_H_
#define _JPEG_ENCODER_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "hal_common.h"
#include "logger.h"

//**************************** Macro definitions *******************************

#define JPEGRBC_BASE 					0xb4830000

#define JPEGENC_CFGADR_HDFTAB			0x4000
#define JPEGENC_CFGADR_HDFLEN   	    0x4800
#define JPEGENC_CFGADR_HDF_SEL			0x503c
#define JPEGENC_CFGADR_QUATAB       	0x2000
#define JPEGENC_CFGADR_HUFFTAB     		0x0000
#define JPEGENC_CFGADR_MAGIC_T1   		0x5800
#define JPEGENC_CFGADR_MAGIC_T2   		0x5c00
#define JPEGENC_CFGADR_MAGIC_T3   		0x5d00
#define JPEGENC_CFGADR_MAGIC_T41 		0x5d40
#define JPEGENC_CFGADR_MAGIC_T42 		0x5d80
#define JPEGENC_CFGADR_FIR_LPF      	0x5e00
#define JPEGENC_CFGADR_HRC_TROW 		0x5010
#define JPEGENC_CFGADR_HRC_BPR     		0x5014
#define JPEGENC_CFGADR_HRC_TAVG  		0x5018
#define JPEGENC_CFGADR_SRC_BSFC    		0x501c
#define JPEGENC_CFGADR_SRC_SIZE     	0x5020
#define JPEGENC_CFGADR_SRC_MT_SZ 		0x5024
#define JPEGENC_CFGADR_SRC_BUFEA 		0x5028
#define JPEGENC_CFGADR_SRC_BUFSZ 		0x502c
#define JPEGENC_CFGADR_SRC_RBITS 		0x5030
#define JPEGENC_CFGADR_SRC_DIV_N 		0x5034
#define JPEGENC_CFGADR_RC_MODE   		0x500c
#define JPEGENC_CFGADR_HDFSTS       	0x5100
#define JPEGENC_CFGADR_FLOW         	0x6000
#define JPEGENC_CFGADR_TST_NUM    		0x5038
#define JPEGENC_CFGADR_HDFMODE   		0x5000

/* RBC registers */
#define JER2BC_CFGADR_INIT              0x00
#define JER2BC_CFGADR_ENABLE            0x04
#define JER2BC_CFGADR_SWITCH            0x08
#define JER2BC_CFGADR_FRAME_W           0x0c
#define JER2BC_CFGADR_FRAME_H           0x10
#define JER2BC_CFGADR_PIXEL_N           0x14
#define JER2BC_CFGADR_FORMAT            0x18
#define JER2BC_CFGADR_CMP_NAMES         0x1c
#define JER2BC_CFGADR_MEM_C0_START      0x20
#define JER2BC_CFGADR_MEM_C0_END        0x24
#define JER2BC_CFGADR_MEM_C1_START      0x28
#define JER2BC_CFGADR_MEM_C1_END        0x2c
#define JER2BC_CFGADR_MEM_C2_START      0x30
#define JER2BC_CFGADR_MEM_C2_END        0x34

#define JER2BC_CFGADR_ARST              0x38
#define JER2BC_CFGADR_PPE_N             0x3c
#define JER2BC_CFGADR_DAT_I_W           0x40
#define JER2BC_CFGADR_AXI_AW            0x44
#define JER2BC_CFGADR_AXI_DW            0x48
#define JER2BC_CFGADR_AXI_MAX_BURST     0x4c
#define JER2BC_CFGADR_BUF_ADR_W         0x50
#define JER2BC_CFGADR_AXI_SAMP_NUM      0x54
#define JER2BC_CFGADR_AXI_SAMP_W        0x58

#define JER2BC_CFGADR_BLKS_S0           0x60
#define JER2BC_CFGADR_BLKS_S12			0x64
#define JER2BC_CFGADR_MCU_RWS_S0		0x68
#define JER2BC_CFGADR_MCU_RWS_S12		0x6c
#define JER2BC_CFGADR_H_HALF_C0			0x70
#define JER2BC_CFGADR_BLK_L_STRD_S0		0x74
#define JER2BC_CFGADR_BLK_L_STRD_S12	0x78
#define JER2BC_CFGADR_BLKS_MCU_RW_S0	0x7c
#define JER2BC_CFGADR_BLKS_MCU_RW_S12	0x80


enum lp_sense_rc
{
	LP_SENSE_RC_OK = 0,
	LP_SENSE_RC_FAIL = 1
};

//***************************** Type definitions *******************************

typedef enum lp_sense_image_size
{
	LP_SENSE_IMAGE_SIZE_480_270	= 0,	// 480x270
	LP_SENSE_IMAGE_SIZE_640_480 = 1,	// 640x480
	LP_SENSE_IMAGE_SIZE_500_500 = 2,	// 500x500
	LP_SENSE_IMAGE_SIZE_640_360 = 3,    // 640x360
	LP_SENSE_IMAGE_SIZE_320_180 = 4,    // 640x360
	LP_SENSE_IMAGE_SIZE_960_540 = 5,    // 960x540
} en_lp_sense_image_size;


typedef enum jpeg_input_type
{
	LP_SENSE_JPEG_INPUT_DISABLE = 0,	// Disable
	LP_SENSE_JPEG_INPUT_YUV444 	= 1,	// YUV444
	LP_SENSE_JPEG_INPUT_YUV422	= 2,	// YUV422
	LP_SENSE_JPEG_INPUT_MONO 	= 3,	// Mono
} en_jpeg_input_type;


typedef struct image_sense_jpeg_encoder_cfg
{
	en_lp_sense_image_size	image_size;	// Image size 				(480x270 / 640x480 / 500x500)
	en_jpeg_input_type		input_type;	// JPEG encoder input type 	(Disabled / YUV444 / YUV422 / MONO)

}st_image_sense_jpeg_encoder_cfg;

//*************************** Function Declarations ****************************

int32_t img_sense_jpeg_encoder_cfg(st_image_sense_jpeg_encoder_cfg *p_jpeg_encoder_cfg);


#ifdef __cplusplus
}
#endif

#endif	//_JPEG_ENCODER_H_
