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
* @file  image_proce_test.c
*
* @brief unit test for image processing
*
*/

//****************************** Include files *********************************

#include "image_proc_test.h"



/**
 *  MIPI DEMO for RX
 */
#define TEST_VIA_TRIGGER	  0
#define MIPI_DEMO_ACTIVE	  0
#define IMGRES_TEST			  1
#define LPS_LITE_TEST		  0
/* Enable macro to switch power during capture test*/
#define ENB_POWER_CTL         0

#if MIPI_DEMO_ACTIVE

#include "pinmux.h"
#include "imgproc_wrapper.h"
#include "../../../ext_drivers/img_sensors/common/include/img_sensor_common.h"
#include "io_expander.h"
#include "logger.h"
#include "../csi_device/include/dw_csi_device.h"
#include "csi_host.h"
#if CONFIG_MODULE_IMAGE_PROC_LITE_ENABLED
#include "imgproc_wrapper_lite.h"
#endif

#define HRES_MAX 480 /*Must be multiple of 24*/
#define VRES_MAX 270
#define FRAM_SIZE_LOOP (HRES_MAX * VRES_MAX)
unsigned  char volatile frame_dest[FRAM_SIZE_LOOP] __attribute__((section("imgproc_frame_dest")));	// frame destination for image proc


/**
 * @brief	IMAGE PROC to LP SENSE memory FMIN1 B0
 *
 *
 * @details CSI HOST RX 0 to Image proc Image RES scaing
 *			and back to LP Sense
 *
 *			Endless
 */

#include "lp_sense/include/lp_sense_test.h"

int32_t image_proc_imgres_downscale(uint8_t *p_handle_rx, mipi_proc_sense_config_t *p_config, frame_ready_cb_f ready_cb)
{
    int32_t lps_status;
    uint32_t dma_status;
    uint32_t fvf_status1;

    // ************ Config RX
    image_proc_configure_t config_rx;

    memset(&config_rx, 0, sizeof(config_rx));

    // IMGP SETPARAM
    config_rx.image_prop.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config_rx.image_prop.interface = 0 ;     // 0 - 48-bit interface, 1 - 16-bit interface
    config_rx.image_prop.virt_ch = 0;       // virtual channel  - 3
    config_rx.image_prop.auto_flush = 1;    // auto flush

    // IMGP SETINFO OV8 OV08_Sensor_480x270_RAW8_2_lanes_dphy_140.ttl
    config_rx.image_prop.fmt = p_config->fmt; //COLOR_FMT_BAYER8;
    config_rx.image_prop.width = p_config->proc_width;		// hres
    config_rx.image_prop.height = p_config->proc_height;		// vres
    config_rx.image_prop.lanes = p_config->lanes;
    config_rx.image_prop.dphy_freq = p_config->dphy_freq;

    //Configure Capture frame: [skip_frame] [capture_mode 0:continuous 1:single_hw 2:single_sw 3:n_hw 4:n_sw] [capture_interval]
    config_rx.capture_behave.skip_frame_num = 0 ;
    config_rx.capture_behave.capture_frame_mode = CONTINUOUS_CAPTURE_SW;
    config_rx.capture_behave.capture_frame_interval = 0 ;
    config_rx.capture_behave.hblank =  0  ;
    
    LOG_INFO(LOG_MOD_CSI,"Sensing operates in %s Mode frame_addr:%x \n",
            TEST_VIA_TRIGGER? "One shot": "Continuous", frame_dest);

    config_rx.capture_behave.scale =    	p_config->imgres_scale_factor;
    config_rx.capture_behave.crop_x_st =   	p_config->imgres_crop_x_st ;
    config_rx.capture_behave.crop_x_end =  	p_config->imgres_crop_x_end;
    config_rx.capture_behave.crop_y_st =   	p_config->imgres_crop_y_st;
    config_rx.capture_behave.crop_y_end =  	p_config->imgres_crop_y_end;
    config_rx.capture_behave.imgres_oprn = 	p_config->imgres_oprn ;
    config_rx.capture_behave.imgres_paths = p_config->imgres_path;

    // clear destination buffer
    memset((void *)frame_dest, 0x0, FRAM_SIZE_LOOP);

    // HOST0 to DHUB
    // IMGP SETUP_PL 0 1 -- source=0   sink=1
    if (image_proc_datapath_select(p_handle_rx, p_config->proc_data_path, (uint32_t)frame_dest, FRAM_SIZE_LOOP, &config_rx ) != IMAGE_PROC_RC_OK)
        return -1;
    // IMGP START
    if(image_proc_start_capture(*p_handle_rx, ready_cb) != IMAGE_PROC_RC_OK )
        return -1;

    return 0;   
}

#endif // MIPI_DEMO_ACTIVE
