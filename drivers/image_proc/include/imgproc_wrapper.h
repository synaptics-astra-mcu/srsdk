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
* @file  image_wrapper.h
*
* @brief Image processing wrapper to
* 		 the diag implementation
*
* @details Flow:
*
*/

#ifndef _IMAGE_PROC_H
#define _IMAGE_PROC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "imgproc.h"
#ifdef CSI_DEV
#include "dw_csi_device.h"
#endif

enum image_proc_return_code_t
{
	IMAGE_PROC_RC_OK = 0,					///<  return code success
	IMAGE_PROC_RC_ALREADY_INITIALIZED,		///<
	IMAGE_PROC_RC_NOT_INITIALIZED,
	IMAGE_PROC_RC_DATA_PATH_NOT_INITIALIZED,
	IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED,
	IMAGE_PROC_RC_DATA_PATH_NOT_STARTED,
	IMAGE_PROC_RC_DATA_PATH_NOT_SELECTED,
	IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE,
	IMAGE_PROC_RC_DATA_PATH_INVALID,
	IMAGE_PROC_RC_DATA_PATH_ALREADY_STARTED,
	IMAGE_PROC_RC_ERROR_SET_IPI_CLK,
	IMAGE_PROC_RC_DATA_PATH_ALL_BUSY,

	IMAGE_PROC_RC_FAIL,
};


typedef enum image_proc_data_paths{
	IMG_PROC_PATH_CSI2HOST0_TO_DV = 0,
	IMG_PROC_PATH_CSI2HOST0_TO_DH,
	IMG_PROC_PATH_CSI2HOST0_TO_DH_DV,
	IMG_PROC_PATH_CSI2HOST1_TO_DV,
	IMG_PROC_PATH_CSI2HOST1_TO_DH,
	IMG_PROC_PATH_CSI2HOST1_TO_DH_DV,
	IMG_PROC_PATH_DHUB_TO_DV,
	IMG_PROC_PATH_CSI2HOST0_TO_IMGRES,
	IMG_PROC_PATH_CSI2HOST1_TO_IMGRES,
	IMG_PROC_PATH_CSI2HOST0_TO_IMGRES_DV,
	IMG_PROC_PATH_CSI2HOST1_TO_IMGRES_DV,

	IMG_PROC_PATH_INVALID_LAST,
}image_proc_data_path_t;

typedef struct image_prop_s
{
    int32_t timing;		//0 - camera timing, 1 - controller timing
    int32_t interface;  //0 - 48-bit interface, 1 - 16-bit interface
    int32_t virt_ch;    //virtual channel 0 - 3
    int32_t auto_flush;
    int32_t fmt;
    int32_t comp_en;
    int32_t lane_eq;
    int32_t dphy_term;
    int32_t width;		// hres
    int32_t height;		// vres
    int32_t lanes;
    int32_t dphy_freq;
} image_prop_t;

typedef struct image_proc_configure{
	image_prop_t  image_prop;
	IMGP_CONFIG_t capture_behave;
#ifdef CSI_DEV
	dw_csi_config config;
#endif
}image_proc_configure_t;


typedef enum imga_proc_cb_status{
	IMG_PROC_STATUS_FRAME_READY = 0, // frame ready
	IMG_PROC_STATUS_RELEASED, // released called on ongoing capture
	IMG_PROC_STATUS_STOPPED, // call stop on ongoing capture
}imga_proc_cb_status_t;

typedef enum
{
    COLOR_FMT_BAYER8 = 0,
    COLOR_FMT_BAYER10,
    COLOR_FMT_BAYER12,
    COLOR_FMT_BAYER14,
    COLOR_FMT_BAYER16,
    COLOR_FMT_RGB565,
    COLOR_FMT_RGB888,
    COLOR_FMT_UYVY8,
    COLOR_FMT_UYVY10
} en_imgproc_format;

typedef void (*frame_ready_cb_f)(uint32_t status);

////////////////////////////////////////////////////////////////////////
/////////////////////// API ////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


uint32_t image_proc_init(void);
uint32_t image_proc_deinit(void);
uint32_t image_proc_datapath_select(uint8_t *p_handle, image_proc_data_path_t data_path, uint32_t img_addr, uint32_t img_size, image_proc_configure_t *p_config);
uint32_t image_proc_datapath_release(uint8_t handle);
uint32_t image_proc_start_capture(uint8_t handle, frame_ready_cb_f ready_cb);
uint32_t image_proc_stop_capture(uint8_t handle);
uint32_t image_proc_trigger_capture(uint8_t handle);
int	 image_proc_status(uint8_t handle);
int      image_proc_get_frames_counters(uint8_t handle, uint32_t *counters);


#ifdef __cplusplus
}
#endif

#endif



