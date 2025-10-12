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
* @file  csi_hsot.h
*
* @brief
*
* @details Flow:
*
*/

#ifndef _CSI_HOST_H
#define _CSI_HOST_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>
//ethan
#include <stdbool.h>

typedef enum csi_host_return_code
{
	CSI_HOST_RC_OK = 0,						///<  return code success
	CSI_HOST_RC_INVALID_HOST_ID,
	CSI_HOST_RC_INVALID_HOST_CTRL_VER,
	CSI_HOST_RC_ALREADY_INITIALIZED,
	CSI_HOST_RC_NOT_INITIALIZED,
	CSI_HOST_RC_NOT_STARTED,
	CSI_HOST_INVALID_NUM_LANES,
	CSI_HOST_RC_FAIL,
}csi_host_return_code_t;

typedef enum csi_host_controller_id
{
	CSI_HOST_CONTROLLER_0 = 0,
	CSI_HOST_CONTROLLER_1 = 1,
	CSI_HOST_CONTROLLER_INVALID,
}csi_host_controller_id_t;

/** @short IPI Data Types */
typedef enum csi_mipi_data_type {
    CSI_2_YUV420_8 = 0x18,
    CSI_2_YUV420_10 = 0x19,
    CSI_2_YUV420_8_LEG = 0x1A,
    CSI_2_YUV420_8_SHIFT = 0x1C,
    CSI_2_YUV420_10_SHIFT = 0x1D,
    CSI_2_YUV422_8 = 0x1E,
    CSI_2_YUV422_10 = 0x1F,
    CSI_2_RGB444 = 0x20,
    CSI_2_RGB555 = 0x21,
    CSI_2_RGB565 = 0x22,
    CSI_2_RGB666 = 0x23,
    CSI_2_RGB888 = 0x24,
    CSI_2_RAW6 = 0x28,
    CSI_2_RAW7 = 0x29,
    CSI_2_RAW8 = 0x2A,
    CSI_2_RAW10 = 0x2B,
    CSI_2_RAW12 = 0x2C,
    CSI_2_RAW14 = 0x2D,
    CSI_2_RAW16 = 0x2E,
}csi_mipi_data_type_t;


/* CSI specific configuration */
typedef struct csi_data_st {
    uint32_t num_lanes;
    uint32_t dphy_freq;
    uint32_t pclk;
    uint32_t fps;
    uint32_t bpp;
    uint32_t output;
    uint32_t ipi_mode;
    uint32_t ipi_adv_features;
    uint32_t ipi_cut_through;
    uint32_t ipi_color_mode;
    uint32_t ipi_auto_flush;
    uint32_t virtual_ch;
    uint32_t hsa;
    uint32_t hbp;
    uint32_t hsd;
    uint32_t htotal;
    uint32_t vsa;
    uint32_t vbp;
    uint32_t vfp;
    uint32_t vactive;
}csi_host_data_t;


typedef struct csi_host_pattern_gen{
	uint32_t	vertical_res; 		///< vertical resolution of the pattern.
	uint32_t	horizontal_res;		///< horizontal resolution of the pattern
	uint32_t	p2p_time; 		 	///< packet-to-packet time nsec of the PPI PG.
	bool		is_vertical;		///< pattern as vertical or horizontal
	uint32_t	data_type;			///<
	uint32_t	virtual_channel;	///<
	uint32_t	virtual_channel_ex;	///<
}csi_host_pattern_gen_t;

/**
 * @brief   callback
 *
 * @details event callback
 *
 *  		called from interrupt context, defer work to a task
 *  @param status -- INT_ST_MAIN
 */
typedef uint32_t (*csi_host_cb_f)(uint32_t status);


////////////////////////////////////////////////////////////////////////
/////////////////////// API ////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


uint32_t csi_host_init(csi_host_controller_id_t host_id);
uint32_t csi_host_deinit(csi_host_controller_id_t host_id);
uint32_t csi_host_configure(csi_host_controller_id_t host_id, csi_host_data_t *p_csi_data);
uint32_t csi_host_start(csi_host_controller_id_t host_id, csi_host_cb_f cb_func);
uint32_t csi_host_stop(csi_host_controller_id_t host_id);

// PATTERN GENERATOR
uint32_t csi_host_pattern_generator_start(csi_host_controller_id_t host_id, csi_host_cb_f cb_func,csi_host_pattern_gen_t *pattern_gen);
uint32_t csi_host_pattern_generator_stop(csi_host_controller_id_t host_id);
bool 	 csi_host_pattern_generator_is_active(csi_host_controller_id_t host_id);


#ifdef __cplusplus
}
#endif

#endif
