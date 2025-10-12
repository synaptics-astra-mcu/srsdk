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
  * @file lp_sense_unity_test.c
  * @brief Unit test API for LP Sense
  *
  */

#include "sense_data_flow.h"
#include "lp_sense_test.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include <assert.h>
#include "unity.h"
#include "fvf_sense.h"
#include "logger.h"
#include "memory_if_sense.h"
#include "dw_csi_device.h"
#include "dw_mipi_wrapper.h"
#include "img_sensor_common.h"
#include "imgproc_wrapper.h"
#include "lp_sense_test.h"
#include "image_proc_test.h"
#include "clk.h"
#include "programmer_sense.h"

#define	OV2C10  		1
#define	OV5647  		0
#define	OV08    		0
#define K251_PARALLEL 	0
#define H63				0

// Externals
uint32_t image_proc_init(void);

// Supported CAMERAS and basic configuration
#if OV5647
#define NUM_OF_LANE       2
#define FREQ              280000
#define FORMAT            1  // COLOR_FMT_BAYER10
#define DT_VALUE          CSI_2_RAW10
#define HRES              480          // hres
#define VRES              270          // vres
#define SENSOR 			  ov05647_sensor_e
#elif OV2C10
#define NUM_OF_LANE       1
#define FREQ              160000
#define FORMAT            0  // COLOR_FMT_BAYER8
#define DT_VALUE          CSI_2_RAW8
#define HRES              480          // hres
#define VRES              270          // vres
#define SENSOR 			  ov02c10_sensor_e
#elif K251_PARALLEL
#define HRES              500          // hres
#define VRES              500          // vres
#define SENSOR 			  k251_parallel_sensor_e
#define FRAME_WIDTH		  400
#define FRAME_HEIGHT 	  400
#elif H63
#define NUM_OF_LANE       1
#define FREQ              860000
#define FORMAT            1  // COLOR_FMT_BAYER10
#define DT_VALUE          CSI_2_RAW10
#define HRES              1280          // hres
#define VRES              720          // vres
#define SENSOR 			  h63_4_sensor_e
#endif

// TEST RUNNING
#define ET_LPSENSE_TEST							0
#define ET_IMGRES_LPSENSE_TEST					0
#define LPSENSE_CDM_TEST						0
#define IMGPROC_START_STOP_TEST					0
#define LPSENSE_G3_TEST							0
#define LPSENSE_G1_FLOW_IN_G3_TEST				0
#define IIF_PARALLEL_LPSENSE_TEST   			0
#define IIF_PARALLEL_LPSENSE_WB_RGB2YUV_TEST	0

/**
 * Initialize drviers needed as we run from unity test
*/
void lp_sense_preparation(void)
{
    static bool preperation_done = false;

    if(preperation_done == false) {
        preperation_done = true;

        uint32_t rc;
        rc = dma_init(DMA_INSTANCE_1);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 1 init Error");

        rc = dma_init(DMA_INSTANCE_0);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 0 init Error");

        #if CONFIG_MODULE_I2C_ENABLED==0
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(0, 1, "Missing I2C master");
        #endif
/* Initiliazed as part imgproc unity test*/
        // sys_clk_init();
        pinmux_init();
        board_pinmux_init();
        clk_init_tree(CLK_PLL_CFG_HIGH);
        //rc = sys_uart_init();
        //TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, ARM_DRIVER_OK, "sys_uart_init Error");
        rc = sys_i2c_init();
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, ARM_DRIVER_OK, "sys_i2c_init Error");


        rc = image_proc_init();
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, ARM_DRIVER_OK, "image_proc_init Error");

    }
}

static uint32_t g_eof_received_interrupts = 0; // count number of interrupts received EOF
static uint32_t g_eof_handled_interrupts = 0;  // count number of handled interrupts by the client

// Callback to counter interrutps received
static void eof_interrupt_cb(uint32_t status)
{
    g_eof_received_interrupts++;
}

#if  IMGPROC_START_STOP_TEST
/**
 * 	IMG PROC test
 * 		Continous mode
 * 		loop for start stop flow
*/
static void imgproc_test_start_stop_loop()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    uint8_t handle_rx = -1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;
    uint16_t width  = HRES;
    uint16_t height = VRES;
    uint32_t loop_count = 1000;

    lp_sense_preparation();

    if(lp_sense_test_start_sensor(SENSOR) != LP_SENSE_TEST_RC_OK)
        return ;

    /**
     *	LP Sense settings are different than image proc
     *	As we use the ImageRes which scales down the image
     */
    mipi_proc_sense_config_t config;
    config.proc_width = width;
    config.proc_height  = height ;
    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE ;
    config.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 0;     // 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       // virtual channel  - 3
    config.auto_flush = 1;    // auto flush
    config.single_shot_enable = 0;
    config.window_en = 0;
    config.frame_drop_ratio = 0;
    config.dphy_freq = FREQ;
    config.proc_data_path = IMG_PROC_PATH_CSI2HOST0_TO_DH;
    config.imgres_scale_factor = 0; // DO NOT SCALE


    while(loop_count) {
        image_proc_imgres_downscale(&handle_rx, &config, eof_interrupt_cb);

        LOG_INFO(LOG_MOD_CSI, "lp_sense_test_csirx_imgproc_sense_start image_process\n");
        for(int i=0;i<10;i++) {
            while(g_eof_received_interrupts == g_eof_handled_interrupts) {
                image_proc_status(handle_rx);
            }
            g_eof_handled_interrupts = g_eof_received_interrupts;
            image_proc_status(handle_rx);
        }

        image_proc_stop_capture(handle_rx);
        image_proc_datapath_release(handle_rx);
        LOG_INFO(LOG_MOD_CSI, "imgproc_test_start_stop_loop g_eof_received_interrupts %d \
            Stopping \n", g_eof_received_interrupts);
        vTaskDelay(200);
    }
}
#endif

#if IIF_PARALLEL_LPSENSE_WB_RGB2YUV_TEST
static void lp_sense_test_paralleliif_sense_wb_rgb2yuv_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();

    bool is_dma = false;
    mipi_proc_sense_config_t config;
    config.sense_width = HRES;
    config.sense_height = VRES;

    config.single_shot_enable = 0;
    config.sense_width = HRES;
    config.sense_height = VRES;
    config.window_en = 1;
    config.frame_drop_ratio = 0;
    config.proc_width 	= FRAME_WIDTH;
    config.proc_height	= FRAME_HEIGHT;

    rc = lp_sense_test_iif_parallel_to_sense_wb_rgb2yuv_df(is_dma, &config, SENSOR);

    while(1) {
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test host to sense frame_count<%d> processed_frame_count<%d> \
            lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);
        uint32_t mif_status0;
        uint32_t mif_status1;
        lp_sense_mif_get_status(&mif_status0, &mif_status1);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",
            mif_status0,mif_status1);

        uint32_t fmin0_wptr;
        uint32_t fmin1_b0_wptr;
        uint32_t fmin1_b1_wptr;
        uint32_t fmin1_b2_wptr;
        lp_sense_mif_fmin0_get_write_ptr(&fmin0_wptr);
        lp_sense_mif_fmin1_b012_get_write_ptr(&fmin1_b0_wptr, &fmin1_b1_wptr, &fmin1_b2_wptr);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test fmin0_wptr<0x%x> fmin1_b0_wptr<0x%x> fmin1_b1_wptr<0x%x> \
            fmin1_b2_wptr<0x%x> \n", fmin0_wptr, fmin1_b0_wptr, fmin1_b1_wptr, fmin1_b2_wptr);

        lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN1_B0_FRAME_RDY);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}

#endif

#if IIF_PARALLEL_LPSENSE_TEST
static void lp_sense_test_paralleliif_sense_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();

    bool is_dma = false;
    mipi_proc_sense_config_t config;
    config.sense_width = HRES;
    config.sense_height = VRES;

    config.single_shot_enable = 0;
    config.sense_width = HRES;
    config.sense_height = VRES;
    config.window_en = 0;
    config.frame_drop_ratio = 0;

    rc = lp_sense_test_iif_parallel_to_sense_df(is_dma, &config, SENSOR);

    while(1) {
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test host to sense frame_count<%d> \
            processed_frame_count<%d> lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);
        uint32_t mif_status0;
        uint32_t mif_status1;
        lp_sense_mif_get_status(&mif_status0, &mif_status1);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",
            mif_status0,mif_status1);

        uint32_t fmin0_wptr;
        uint32_t fmin1_b0_wptr;
        uint32_t fmin1_b1_wptr;
        uint32_t fmin1_b2_wptr;
        lp_sense_mif_fmin0_get_write_ptr(&fmin0_wptr);
        lp_sense_mif_fmin1_b012_get_write_ptr(&fmin1_b0_wptr, &fmin1_b1_wptr, &fmin1_b2_wptr);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test fmin0_wptr<0x%x> fmin1_b0_wptr<0x%x> fmin1_b1_wptr<0x%x> \
            fmin1_b2_wptr<0x%x> \n", fmin0_wptr, fmin1_b0_wptr, fmin1_b1_wptr, fmin1_b2_wptr);

        lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN1_B0_FRAME_RDY);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}
#endif

#if ET_LPSENSE_TEST
static void lp_sense_test_csirx_sense_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();

    bool is_dma = false;
    mipi_proc_sense_config_t config;
    uint16_t width  = HRES;
    uint16_t height = VRES;

    config.sense_width = width;
    config.sense_height = height;
    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE;
    config.timing = 0;        		// CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 1;     		// 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       		// virtual channel  - 3
    config.auto_flush = 1;    		// auto flush
    config.single_shot_enable = 0;
    config.sense_width = width;
    config.sense_height = height;
    config.window_en = 0;
    config.frame_drop_ratio = 0;
    config.dphy_freq = FREQ;
    rc = lp_sense_test_hostrx_to_sense_df(is_dma, &config, SENSOR);

    while(1) {
        dw_mipi_csi_status(LP_SENSE_CSI_RX1);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test host to sense frame_count<%d> \
            processed_frame_count<%d> lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);
        uint32_t mif_status0;
        uint32_t mif_status1;
        lp_sense_mif_get_status(&mif_status0, &mif_status1);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",
            mif_status0,mif_status1);

        uint32_t fmin0_wptr;
        uint32_t fmin1_b0_wptr;
        uint32_t fmin1_b1_wptr;
        uint32_t fmin1_b2_wptr;
        lp_sense_mif_fmin0_get_write_ptr(&fmin0_wptr);
        lp_sense_mif_fmin1_b012_get_write_ptr(&fmin1_b0_wptr, &fmin1_b1_wptr, &fmin1_b2_wptr);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test fmin0_wptr<0x%x> fmin1_b0_wptr<0x%x> fmin1_b1_wptr<0x%x> \
            fmin1_b2_wptr<0x%x> \n", fmin0_wptr, fmin1_b0_wptr, fmin1_b1_wptr, fmin1_b2_wptr);

        lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN1_B0_FRAME_RDY);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}
#endif

#if ET_IMGRES_LPSENSE_TEST



/**
 * @brief 		CSI RX HOST towards IMGPROC for IMGRES downscale
 *
 * @details  	IMGPROC activation of
 * 				CSI RX HOST towards IMGPROC for IMGRES downscale
 * 				LPSENSE activation of
 * 				lP Sense path to memory
*/
static void lp_sense_test_csirx_imgproc_sense_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    uint8_t handle_rx = -1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;
    uint32_t imgres_scale_factor = 4;
    uint16_t width  = HRES;
    uint16_t height = VRES;

    lp_sense_preparation();

    if(lp_sense_test_start_sensor(SENSOR) != LP_SENSE_TEST_RC_OK)
        return ;

    /**
     *	LP Sense settings are different than image proc
     *	As we use the ImageRes which scales down the image
     */
    mipi_proc_sense_config_t config;
    config.sense_width = width / imgres_scale_factor;
    config.proc_width = width;
    config.sense_height = height / imgres_scale_factor;
    config.proc_height  = height ;
    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE ;
    config.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 0;     // 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       // virtual channel  - 3
    config.auto_flush = 1;    // auto flush
    config.single_shot_enable = 0;
    config.window_en = 0;
    config.frame_drop_ratio = 0;
    config.dphy_freq = FREQ;

    config.proc_data_path = IMG_PROC_PATH_CSI2HOST0_TO_IMGRES;
    config.imgres_scale_factor = 4;
    config.imgres_oprn = 0;
    config.imgres_crop_x_st = 0;
    config.imgres_crop_x_end = 1279 ;
    config.imgres_crop_y_st = 0;
    config.imgres_crop_y_end = 719;
    config.imgres_path = 2;  // IMGRES_DHUB = 0x00000001,   IMGRES_LPS = 0x00000002,

    config.sense_width = (config.imgres_crop_x_end + 1)/imgres_scale_factor;
    config.sense_height = (config.imgres_crop_y_end + 1)/imgres_scale_factor;

    // Start lp sense from Image Res / image proc
    lp_sense_test_imgaproc_sense_df(true, &config);
    image_proc_imgres_downscale(&handle_rx, &config, eof_interrupt_cb);
#ifdef H63
    if (sensor_set_reg_value(0x12, 0x00) != SENSOR_SUCCESS) {
        LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start for h63 \n");
        while(1);
    }
#endif

    while(1) {
        LOG_INFO(LOG_MOD_CSI, "lp_sense_test_csirx_imgproc_sense_start image_process\n");
        while(g_eof_received_interrupts == g_eof_handled_interrupts) {
            image_proc_status(handle_rx);
            LOG_INFO(LOG_MOD_CSI,
                "lp_sense_test_csirx_imgproc_sense_start lp_sense_test_get_cb_status \
                lps_status %x dma_status %x\n",lps_status,dma_status);
        }
        g_eof_handled_interrupts = g_eof_received_interrupts;
        lp_sense_test_loop_df_print_out(config.sense_width, config.sense_height);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        lp_sense_test_clr_cb_status();
        LOG_INFO(LOG_MOD_CSI, "lps_status %x  dma_status %x  g_eof_received_interrupts %d\n",
            lps_status,dma_status, g_eof_received_interrupts);
        image_proc_status(handle_rx);

        vTaskDelay(200);

    }
}
#endif

#if LPSENSE_CDM_TEST
static void lp_sense_test_csirx_sense_cdm_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();


    bool is_dma = false;
    mipi_proc_sense_config_t config;
    uint16_t width  = HRES;
    uint16_t height = VRES;

    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE;
    config.timing = 0;        		// CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 1;     		// 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       		// virtual channel  - 3
    config.auto_flush = 1;    		// auto flush
    config.single_shot_enable = 0;
    config.sense_width = width;
    config.sense_height = height;
    config.window_en = 0;
    config.frame_drop_ratio = 0;
    config.dphy_freq = FREQ;
    rc = lp_sense_test_hostrx_to_sense_cdm_df(is_dma, &config, SENSOR);

    while(1) {
        dw_mipi_csi_status(LP_SENSE_CSI_RX1);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test host to sense frame_count<%d> processed_frame_count<%d> \
            lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);
        uint32_t mif_status0;
        uint32_t mif_status1;
        lp_sense_mif_get_status(&mif_status0, &mif_status1);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",
            mif_status0,mif_status1);

        uint32_t fmin0_wptr;
        uint32_t fmin1_b0_wptr;
        uint32_t fmin1_b1_wptr;
        uint32_t fmin1_b2_wptr;
        lp_sense_mif_fmin0_get_write_ptr(&fmin0_wptr);
        lp_sense_mif_fmin1_b012_get_write_ptr(&fmin1_b0_wptr, &fmin1_b1_wptr, &fmin1_b2_wptr);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test fmin0_wptr<0x%x> fmin1_b0_wptr<0x%x> fmin1_b1_wptr<0x%x> \
            fmin1_b2_wptr<0x%x> \n", fmin0_wptr, fmin1_b0_wptr, fmin1_b1_wptr, fmin1_b2_wptr);

        lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN1_B0_FRAME_RDY);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}
#endif

#if LPSENSE_G1_FLOW_IN_G3_TEST

extern void lp_sense_programmer_SW_trigger(void);

static void lp_sense_test_csirx_sense_cdm_G1_start()
{
    uint32_t rc;
    int32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();

    uint16_t width  = HRES;
    uint16_t height = VRES;


    //instead of DF init (lp_sense_test_hostrx_to_sense_cdm_df):
    //initialize Camera (it is never powered down)
    //initialize CDM Threshold buffer with defaults
    //the rest of the configurations (CSI, .., LPSENSE are done by Programmer

    // 1 Start sensor
    if(lp_sense_test_start_sensor(SENSOR) != LP_SENSE_TEST_RC_OK)
        return; // LP_SENSE_TEST_RC_FAIL;

    // 2 initialize CDM Threshold buffer with defaults
    {
        uint8_t *p_cdm_threshold;
        uint32_t i;
        p_cdm_threshold= (uint8_t*)(LPS_MEM_BLOCK_3_ADDRESS);

        for(i=0; i<(width*height); i++) {
            //low threshold
            *p_cdm_threshold = 0;
            p_cdm_threshold++;

            //high threshold
            *p_cdm_threshold = 255;
            p_cdm_threshold++;
        }
    }

    //trigger programmer to copy the configuration from memory to registers
    //make sure to initialize programmer before: create DF, call hal_sense_programmer_init
    lp_sense_programmer_SW_trigger();

    while(1) {
        dw_mipi_csi_status(LP_SENSE_CSI_RX1);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE,
            "Test host to sense frame_count<%d> processed_frame_count<%d> \
            lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);

        lps_status = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + \
            LPS_LPSENSE_LP_SENSE_LPS_STATUS_OFFSET);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "LP_SENSE_LPS_STATUS <0x%x>\n", lps_status);
        if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_MASK)
            lp_sense_lps_status_clear_bit\
            (LPS_LPSENSE_LP_SENSE_LPS_STATUS__IMAGE_CHANGE_DETECTED_STAT_MASK);
        if(lps_status & LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK)
            lp_sense_lps_status_clear_bit\
            (LPS_LPSENSE_LP_SENSE_LPS_STATUS__CDM_CONVERSION_DONE_STAT_MASK);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}
#endif

#if LPSENSE_G3_TEST
static void lp_sense_test_csirx_G3_start()
{
    uint32_t rc;
    uint32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    lp_sense_preparation();


    bool is_dma = false;
    mipi_proc_sense_config_t config;
    uint16_t width  = HRES;
    uint16_t height = VRES;

    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE;
    config.timing = 0;        		// CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 1;     		// 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       		// virtual channel  - 3
    config.auto_flush = 1;    		// auto flush
    config.single_shot_enable = 0;
    config.sense_width = width;
    config.sense_height = height;
    config.window_en = 0;
    config.frame_drop_ratio = 0;
    config.dphy_freq = FREQ;
    rc = lp_sense_test_hostrx_to_sense_G3_df(is_dma, &config, SENSOR);

    while(1) {
        dw_mipi_csi_status(LP_SENSE_CSI_RX1);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        img_sense_fvf_count(&image_sense_fvf_count);
        img_sense_fc_status_get(&fc_state);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test host to sense frame_count<%d> processed_frame_count<%d>\
            lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count,
            lps_status, fvf_status1, fc_state);
        uint32_t mif_status0;
        uint32_t mif_status1;
        lp_sense_mif_get_status(&mif_status0, &mif_status1);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",
            mif_status0,mif_status1);

        uint32_t fmin0_wptr;
        uint32_t fmin1_b0_wptr;
        uint32_t fmin1_b1_wptr;
        uint32_t fmin1_b2_wptr;
        lp_sense_mif_fmin0_get_write_ptr(&fmin0_wptr);
        lp_sense_mif_fmin1_b012_get_write_ptr(&fmin1_b0_wptr, &fmin1_b1_wptr, &fmin1_b2_wptr);
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Test fmin0_wptr<0x%x> fmin1_b0_wptr<0x%x> \
            fmin1_b1_wptr<0x%x> fmin1_b2_wptr<0x%x> \n",
            fmin0_wptr, fmin1_b0_wptr, fmin1_b1_wptr, fmin1_b2_wptr);

        lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN1_B0_FRAME_RDY);

    }

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "hostrx_sense_error");
}
#endif

static void lp_sense_test_loop_start()
{

    uint32_t rc;
    rc = dma_init(DMA_INSTANCE_1);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 1 init Error");

    rc = dma_init(DMA_INSTANCE_0);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 0 init Error");

    rc = lp_sense_test_loop_df(true);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "lp_sense_test_loop_df Error");

    rc = lp_sense_test_loop_df_compare_out();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK,
        "lp_sense_test_loop_df compare Error");
}

static void lp_sense_test_loop_stop()
{
    uint32_t rc;

    rc = lp_sense_test_df_close();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK, "lp_sense_test_df_close Error");

    rc = dma_deinit(DMA_INSTANCE_1);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma_deinit 1 Error");

    rc = dma_deinit(DMA_INSTANCE_0);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma_deinit 0 Error");

}

static void lp_sense_test_mem_validate()
{
    uint32_t rc;

    rc = lp_sense_test_prog_mem_test(0x4000, 0);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK,
        "lp_sense_test_prog_mem_test 1 Error");

    rc = lp_sense_test_prog_mem_test(0x0, 100); // Offset in 8 bytes entry
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_prog_mem_test 2 Error");

    rc = lp_sense_test_prog_mem_test(LPS_MEM_TOTAL_SIZE/8, 100); // out of boundary
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_prog_mem_test 3 Error");

    // shuold fail as each entry is 8 bytes
    rc = lp_sense_test_cdm_mem_test(LPS_MEM_CDM_MEM_ADDR_OFFSET, 0);  // out of boundary
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_cdm_mem_test 1 Error");

    // should fail
    rc = lp_sense_test_cdm_mem_test(LPS_MEM_CDM_MEM_ADDR_OFFSET/8, 4);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_cdm_mem_test 2 Error");

    uint32_t programmer_size = lp_sense_programmer_size();

    rc = lp_sense_test_prog_cdm_mem_test(programmer_size+10, 50);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK,
        "lp_sense_test_proc_cdm_mem_test 1  Error");

    rc = lp_sense_test_prog_cdm_mem_test(programmer_size-4, 4); // should fail on programmer size
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_proc_cdm_mem_test  2 Error");

    rc = lp_sense_test_prog_cdm_mem_test(programmer_size, 4); // OK after programmer before CDM
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_OK,
        "lp_sense_test_proc_cdm_mem_test  3 Error");

    rc = lp_sense_test_prog_cdm_mem_test(LPS_MEM_CDM_MEM_ADDR_OFFSET/8, 4); // FAIL on cdm
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LP_SENSE_TEST_RC_FAIL,
        "lp_sense_test_proc_cdm_mem_test 4 Error");
}


/**
 * @brief  Run all tests of dma
 */
int lp_sense_unity_test_main(void)
{
    UNITY_BEGIN();
    //RUN_TEST(lp_sense_test_loop_start);
    //RUN_TEST(lp_sense_test_loop_stop);
#if ET_IMGRES_LPSENSE_TEST
    RUN_TEST(lp_sense_test_csirx_imgproc_sense_start); // do not run this, need another board connected
#endif
#if ET_LPSENSE_TEST
    RUN_TEST(lp_sense_test_csirx_sense_start); // do not run this, need another board connected
#endif
#if LPSENSE_CDM_TEST
    RUN_TEST(lp_sense_test_csirx_sense_cdm_start); // do not run this, need another board connected
#endif
#if IMGPROC_START_STOP_TEST
    RUN_TEST(imgproc_test_start_stop_loop); // do not run this, need another board connected
#endif

#if LPSENSE_G3_TEST
    RUN_TEST(lp_sense_test_csirx_G3_start); // do not run this, need another board connected
#endif

#if LPSENSE_G1_FLOW_IN_G3_TEST
    RUN_TEST(lp_sense_test_csirx_sense_cdm_G1_start);
#endif

#if IIF_PARALLEL_LPSENSE_TEST
    RUN_TEST(lp_sense_test_paralleliif_sense_start);
#endif

#if IIF_PARALLEL_LPSENSE_WB_RGB2YUV_TEST
    RUN_TEST(lp_sense_test_paralleliif_sense_wb_rgb2yuv_start);
#endif


    RUN_TEST(lp_sense_test_mem_validate);

    return(UNITY_END());
}
