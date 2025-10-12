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
 * @file lp_sense_test.c
 *
 * @brief	This file contains functions for unit test of the LP Sense driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include <string.h>
#include "Driver_Common.h"
#include "dev_common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hardware_defs.h"
#include "logger.h"
#include "hal_common.h"
#include "imgl_src_config.h"
#include "lp_sense_test.h"
#include "sense_data_flow.h"
#include "lp_sense.h"
#include "syna_device.h"
#include "block2x2_sense.h"
#include "cdm_sense.h"
#include "image_sense.h"
#include "programmer_sense.h"
#include "io_expander.h"

//**************************** Macro Definitions *******************************

#define HEIGTH_DMA								134
#define WIDTH_DMA								240


//************************ Local Variable Definitions **************************

static uint8_t dma_dest_buffer[(WIDTH_DMA*HEIGTH_DMA)]		__attribute__((section("dma_test_buffers")));


//************************ Global Variable Definitions *************************

volatile uint32_t g_cb_handler_lps_status = 0;	// lp sense status
volatile uint32_t g_cb_handler_dma_status = 0; //  dma status
volatile uint32_t g_cb_handler_fvf_status1 = 0; //  fvf status
static i2c_expander_configs i2c_exp_cfg={0};


//**************************** Function Definitions ****************************



/**
 * @brief   lp_sense_df_cb_handler
 *
 * @details ISR context - call back lp sense ISR
 *
 * @param	status - lp sense operation status
 * 			lps_dma_status - lp sense dma operation status
 * 			dma_status - dma operation status
 *
 * @return	none
 */
static void lp_sense_df_cb_handler(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{
    g_cb_handler_lps_status |= status;
    g_cb_handler_dma_status |= dma_status;
    g_cb_handler_fvf_status1 |= fvf_status1;
}

// For debug get last callback received status
void lp_sense_test_get_cb_status(uint32_t *lps_status, uint32_t *dma_status, uint32_t *fvf_status1)
{
    *lps_status  =  g_cb_handler_lps_status;
    *dma_status  =  g_cb_handler_dma_status;
    *fvf_status1 =  g_cb_handler_fvf_status1;
}

// For debug clear status
void lp_sense_test_clr_cb_status(void)
{
    g_cb_handler_dma_status = g_cb_handler_lps_status = 0;
}


////////////////// DATA FLOW TEST

#include "img_sensor_common.h"
#include "io_expander.h"

uint32_t lp_sense_test_start_sensor(uint8_t sensor)
{
    //  shutdown of sensor via expander gpio, i2c address 0x27
    if (sensor == k251_parallel_sensor_e || sensor == k251_4_sensor_e ||
            sensor == h63_sensor_e || sensor == h63_4_sensor_e)
    {
        i2c_exp_cfg.value = 0;
#if BOARD == SR110_RDK
        i2c_exp_cfg.gpio_id = 0;
        i2c_exp_cfg.port = 1;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
        i2c_exp_cfg.gpio_id = 5;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
#else
        i2c_exp_cfg.gpio_id = 0;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
        i2c_exp_cfg.gpio_id = 1;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
#endif
    }
    else
    {
        i2c_exp_cfg.value = 1;
#if BOARD == SR110_RDK
        i2c_exp_cfg.gpio_id = 0;
        i2c_exp_cfg.port = 1;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
        i2c_exp_cfg.gpio_id = 5;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
#else
        i2c_exp_cfg.gpio_id = 0;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
        i2c_exp_cfg.gpio_id = 1;
        i2c_exp_gpio_output_set(&i2c_exp_cfg);
#endif
    }

    // configure sensor
    if (SENSOR_SUCCESS != sensor_init_control(0, sensor))
    {
           LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
        return LP_SENSE_TEST_RC_FAIL;
    }

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	IIF Parallel -> WB -> Demosaic -> RGB2YUV -> LP Sense memory test
 *
 * @details	IIF Parallel to RGB2YUV
 *
 * 			FMIN - Uses RAW here, only 1 buffer
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using k251_parallel_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_iif_parallel_to_sense_wb_rgb2yuv_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    // Start sensor
    if (lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "PARALLEL IIF to LP Sense start FMIN<0x%x> FMINEND<<0x%x>> DMADDR<0x%x> ENDDDR<0x%x>\n",
                LPS_MEM_BASE_ADDRESS,
                (LPS_MEM_BASE_ADDRESS+(p_src_config->proc_width*p_src_config->proc_width*3)),
                dma_dest_buffer,
                (uint32_t)(dma_dest_buffer+(p_src_config->proc_width*p_src_config->proc_width)) );

    // Configure Data flow
    st_lp_sense_df_iif_mem df_iif_sense;
    df_iif_sense.frame_width  = p_src_config->sense_width;
    df_iif_sense.frame_height = p_src_config->sense_height;

    df_iif_sense.fc_block_width		= p_src_config->proc_width;
    df_iif_sense.fc_block_height 	= p_src_config->proc_height;
    df_iif_sense.is_window_enable	= p_src_config->window_en;

    df_iif_sense.iif_type = LP_SENSE_IIF_PARALLEL;
    df_iif_sense.iif_bit_depth = LP_SENSE_IIF_EIGHT_BIT;

    // FMIN1
    df_iif_sense.num_of_fmin_sub_buff = 1;
    df_iif_sense.fmin1_b0_offset_in_bytes = 0;	// Start from beginning, there is NO programmer memory in this test
    df_iif_sense.fmin1_b1_offset_in_bytes = (p_src_config->proc_width*p_src_config->proc_width);  // yuv444: TODO other color fmt
    df_iif_sense.fmin1_b2_offset_in_bytes = (p_src_config->proc_width*p_src_config->proc_width * 2);  // yuv444: TODO other color fmt

    ///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR
    df_iif_sense.fmin1_sub_buf_offset_adr = (p_src_config->proc_width*p_src_config->proc_width * 3);
    df_iif_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

    //DMA
    df_iif_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;	///< when DMA used, copy fmin to dest addr
    df_iif_sense.use_dma = is_dma; 							///< true=use DMA, false use interrupt

    df_iif_sense.use_programmer = false;

    if (hal_sense_iif_sense_wb_rgb2yuv_dfconfig(&df_iif_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	IIF Parallel to LP Sense memory test
 *
 * @details	IIF Parallel to LP Sense memory
 *
 * 			FMIN - Uses RAW here, only 1 buffer
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using k251_parallel_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_iif_parallel_to_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    // Start sensor
    if (lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "PARALLEL IIF to LP Sense start FMIN<0x%x> FMINEND<<0x%x>> DMADDR<0x%x> ENDDDR<0x%x>\n",
              LPS_MEM_BASE_ADDRESS,
            (LPS_MEM_BASE_ADDRESS+(p_src_config->sense_width*p_src_config->sense_height)),
            dma_dest_buffer,
            (uint32_t)(dma_dest_buffer+(p_src_config->sense_width*p_src_config->sense_height)) );

    // Configure Data flow
    st_lp_sense_df_iif_mem df_iif_sense;
    df_iif_sense.frame_width  = p_src_config->sense_width;
    df_iif_sense.frame_height  = p_src_config->sense_height;

    df_iif_sense.iif_type = LP_SENSE_IIF_PARALLEL;
    df_iif_sense.iif_bit_depth = LP_SENSE_IIF_EIGHT_BIT;

    // FMIN1
    df_iif_sense.num_of_fmin_sub_buff = 1;
    df_iif_sense.fmin1_b0_offset_in_bytes = 0x1000;	// Start from beginning, there is NO programmer memory in this test
    df_iif_sense.fmin1_b1_offset_in_bytes = 0;  // not used in this scenario
    df_iif_sense.fmin1_b2_offset_in_bytes = 0;  // not used in this scenario

    ///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR
    df_iif_sense.fmin1_sub_buf_offset_adr = (p_src_config->sense_width*p_src_config->sense_height * 2);
    df_iif_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

    //DMA
    df_iif_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;	///< when DMA used, copy fmin to dest addr
    df_iif_sense.use_dma = is_dma; 							///< true=use DMA, false use interrupt

    df_iif_sense.use_programmer = false;

    if (hal_sense_iif_sense_dfconfig(&df_iif_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	CSI RX to LP Sense memory test
 *
 * @details	CSI HOST RX to LP Sense memory
 * 			
 * 			FMIN - Uses RAW here, only 1 buffer 
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using ov05647_sensor_e sensor  
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_hostrx_to_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    // Start sensor 
    if (lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "CSI HOST RX to LP Sense start FMIN<0x%x> FMINEND<<0x%x>> DMADDR<0x%x> ENDDDR<0x%x>\n",
              LPS_MEM_BASE_ADDRESS,
            (LPS_MEM_BASE_ADDRESS+(p_src_config->sense_width*p_src_config->sense_height)),
            dma_dest_buffer,
            (uint32_t)(dma_dest_buffer+(p_src_config->sense_width*p_src_config->sense_height)) );

    // Configure Data flow			
    st_lp_sense_df_csihost_mem df_csi_sense;
    df_csi_sense.frame_width  = p_src_config->sense_width; 
    df_csi_sense.frame_height  = p_src_config->sense_height;

    // FMIN1
    df_csi_sense.num_of_fmin_sub_buff = 1; 		
    df_csi_sense.fmin1_b0_offset_in_bytes = 0x1000;	// Start from beginning, there is NO programmer memory in this test
    df_csi_sense.fmin1_b1_offset_in_bytes = 0;  // not used in this scenario
    df_csi_sense.fmin1_b2_offset_in_bytes = 0;  // not used in this scenario

    ///< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR
    df_csi_sense.fmin1_sub_buf_offset_adr = (p_src_config->sense_width*p_src_config->sense_height * 2); 
    df_csi_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

    //DMA
    df_csi_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;	///< when DMA used, copy fmin to dest addr
    df_csi_sense.use_dma = is_dma; 							///< true=use DMA, false use interrupt

    df_csi_sense.use_programmer = false;

    // CSI HOST 
    df_csi_sense.csi_host_config.csi_id	 = LP_SENSE_CSI_RX1 ;					
    df_csi_sense.csi_host_config.timing = p_src_config->timing;
    df_csi_sense.csi_host_config.interface = p_src_config->interface;

    df_csi_sense.csi_host_config.virt_ch = p_src_config->virt_ch;
    df_csi_sense.csi_host_config.auto_flush = p_src_config->auto_flush;
    df_csi_sense.csi_host_config.lanes = p_src_config->lanes;
    df_csi_sense.csi_host_config.dphy_freq = p_src_config->dphy_freq;
    df_csi_sense.csi_host_config.code =  p_src_config->fmt;

    if (hal_sense_csihost_sense_dfconfig(&df_csi_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	CSI RX to LP Sense memory test + CDM
 *
 * @details	CSI HOST RX to LP Sense memory
 *
 * 			FMIN - Uses RAW here, only 1 buffer
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using ov05647_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_hostrx_to_sense_cdm_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    // Start sensor
    if (lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "CSI HOST RX to LP Sense start FMIN<0x%x> FMINEND<<0x%x>> DMADDR<0x%x> ENDDDR<0x%x>\n",
              LPS_MEM_BASE_ADDRESS,
            (LPS_MEM_BASE_ADDRESS+(p_src_config->sense_width*p_src_config->sense_height)),
            dma_dest_buffer,
            (uint32_t)(dma_dest_buffer+(p_src_config->sense_width*p_src_config->sense_height)) );


    // Configure Data flow
    st_lp_sense_df_csihost_cdm_mem df_csi_sense;
    df_csi_sense.frame_width  = p_src_config->sense_width;
    df_csi_sense.frame_height  = p_src_config->sense_height;

    //Pre-processing
    df_csi_sense.pre_proc_frame_width = 480;
    df_csi_sense.pre_proc_frame_height = 240;	//in order to ensure even number of lines for CDM

    df_csi_sense.window_en = p_src_config->window_en;
    df_csi_sense.win_start_h = p_src_config->win_start_h;
    df_csi_sense.win_start_v = p_src_config->win_start_v;

    // FMIN0
    df_csi_sense.num_of_fmin0_sub_buff = 1;
    df_csi_sense.fmin0_offset_in_bytes = 0x1000; //must be after Programmer: sizeof(programmer_G1_config)

    df_csi_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

    //DMA
    df_csi_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;	///< when DMA used, copy fmin to dest addr
    df_csi_sense.use_dma = is_dma; 							///< true=use DMA, false use interrupt

    // CSI HOST
    df_csi_sense.csi_host_config.csi_id	 = LP_SENSE_CSI_RX1 ;
    df_csi_sense.csi_host_config.timing = p_src_config->timing;
    df_csi_sense.csi_host_config.interface = p_src_config->interface;

    df_csi_sense.csi_host_config.virt_ch = p_src_config->virt_ch;
    df_csi_sense.csi_host_config.auto_flush = p_src_config->auto_flush;
    df_csi_sense.csi_host_config.lanes = p_src_config->lanes;
    df_csi_sense.csi_host_config.dphy_freq = p_src_config->dphy_freq;
    df_csi_sense.csi_host_config.code =  p_src_config->fmt;

    //2x2
    df_csi_sense.block_2x2_out0_mode = BLOCK_2X2_OUT0_MODE_BINNING;

    //CDM
    df_csi_sense.bypass_erosion = 0;
    df_csi_sense.min_dist = 3;
    df_csi_sense.reactance = 2;
    df_csi_sense.relaxation = 1;
    df_csi_sense.tolerance = 3;
    df_csi_sense.erose_thresh = 4;
    df_csi_sense.hot_pix_thresh = 1000;
    df_csi_sense.num_hot_pix_bin_x_thresh = 20;
    df_csi_sense.num_hot_pix_bin_y_thresh = 20;
    df_csi_sense.consec_hot_bins_x = 10;
    df_csi_sense.consec_hot_bins_y = 10;

    df_csi_sense.use_programmer = true; // programmer is used here to configure on G1 CDM

    if (hal_sense_csihost_sense_cdm_dfconfig(&df_csi_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	CSI RX to LP Sense Statistics test
 *
 * @details	CSI HOST RX to LP Sense memory
 *
  * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_hostrx_to_sense_statistics_df(mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    // Start sensor
    if(lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if( hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Configure Data flow - fill in all configurable parameters of the data flow
    st_lp_sense_df_csihost_statistics df_csi_sense;

    df_csi_sense.frame_width  = p_src_config->sense_width;
    df_csi_sense.frame_height  = p_src_config->sense_height;

    // FMIN1
    df_csi_sense.fmin1_offset_in_bytes = lp_sense_programmer_size() * 8;

    df_csi_sense.statistics_cfg.statistics_frame_type = LP_SENSE_MONOCHROME;
    df_csi_sense.statistics_cfg.avg_mantissa = 0x21;
    df_csi_sense.statistics_cfg.avg_exponent = 0x6;
    df_csi_sense.statistics_cfg.statistics_thresh_low_00 = 60;
    df_csi_sense.statistics_cfg.statistics_thresh_high_00 = 70;
    df_csi_sense.statistics_cfg.statistics_thresh_low_01 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_high_01 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_low_10 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_high_10 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_low_11 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_high_11 = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_low_c = 0;
    df_csi_sense.statistics_cfg.statistics_thresh_high_c = 0;

    //2x2
    df_csi_sense.block_2x2_out0_mode = BLOCK_2X2_OUT0_MODE_DISABLED;

    // CSI HOST
    df_csi_sense.csi_host_config.csi_id	 = LP_SENSE_CSI_RX1 ;
    df_csi_sense.csi_host_config.timing = p_src_config->timing;
    df_csi_sense.csi_host_config.interface = p_src_config->interface;
    df_csi_sense.csi_host_config.virt_ch = p_src_config->virt_ch;
    df_csi_sense.csi_host_config.auto_flush = p_src_config->auto_flush;
    df_csi_sense.csi_host_config.lanes = p_src_config->lanes;
    df_csi_sense.csi_host_config.dphy_freq = p_src_config->dphy_freq;
    df_csi_sense.csi_host_config.code =  p_src_config->fmt;

    df_csi_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE

    if(hal_sense_csihost_statistics_dfconfig(&df_csi_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if( hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	CSI RX to LP Sense memory test + Demosaic + Row data from 2x2
 *
 * @details	CSI HOST RX to LP Sense memory
 * 			Using ov05647_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_hostrx_to_sense_G3_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor)
{
    uint32_t frame_size_in_bytes;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "CSI HOST RX to LP Sense G3 start\n");

    // Start sensor
    if (lp_sense_test_start_sensor(sensor) != LP_SENSE_TEST_RC_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    st_lp_sense_df_csihost_lpsense_G3	df_csi_sense;

    memset((void*)&df_csi_sense, 0, sizeof(st_lp_sense_df_csihost_lpsense_G3));

    //Frame size
    df_csi_sense.frame_width  = p_src_config->sense_width;
    df_csi_sense.frame_height = p_src_config->sense_height;

    frame_size_in_bytes = df_csi_sense.frame_width * df_csi_sense.frame_height;

    //buffers location
    df_csi_sense.frame_raw_offset_in_bytes = 0;
    df_csi_sense.frame_r_offset_in_bytes = df_csi_sense.frame_raw_offset_in_bytes + frame_size_in_bytes;
    df_csi_sense.frame_g_offset_in_bytes = df_csi_sense.frame_r_offset_in_bytes + frame_size_in_bytes;
    df_csi_sense.frame_b_offset_in_bytes = df_csi_sense.frame_g_offset_in_bytes + frame_size_in_bytes;

    //Demosaic
    df_csi_sense.demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;

    df_csi_sense.sense_callback = lp_sense_df_cb_handler;			///< callback for status result of SENSE and DMA TODO:???? not complete yet

    //DMA
    df_csi_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;	///< when DMA used, copy fmin to dest addr
    df_csi_sense.use_dma = is_dma; 							///< true=use DMA, false use interrupt


    // CSI HOST
    df_csi_sense.csi_host_config.csi_id	 = LP_SENSE_CSI_RX1 ;
    df_csi_sense.csi_host_config.timing = p_src_config->timing;
    df_csi_sense.csi_host_config.interface = p_src_config->interface;

    df_csi_sense.csi_host_config.virt_ch = p_src_config->virt_ch;
    df_csi_sense.csi_host_config.auto_flush = p_src_config->auto_flush;
    df_csi_sense.csi_host_config.lanes = p_src_config->lanes;
    df_csi_sense.csi_host_config.dphy_freq = p_src_config->dphy_freq;
    df_csi_sense.csi_host_config.code =  p_src_config->fmt;

    //Initialize frame memory area (just for test)
    // Initialize FMIN0 buffer
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_csi_sense.frame_raw_offset_in_bytes), 0x0, frame_size_in_bytes);

    // Initialize FMIN1 buffer 0
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_csi_sense.frame_r_offset_in_bytes), 0x10, frame_size_in_bytes);
    // Initialize FMIN1 buffer 1
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_csi_sense.frame_g_offset_in_bytes), 0x11, frame_size_in_bytes);
    // Initialize FMIN1 buffer 2
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_csi_sense.frame_b_offset_in_bytes), 0x12, frame_size_in_bytes);

    // Configure Data flow
    if (hal_sense_csihost_G3_dfconfig(&df_csi_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	Image PROC to LP Sense memory test
 *
 * @details	Image proc to FMIN1
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_imgaproc_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config)
{
    // Initialize FMIN to Zero -- 0xb4900000 incoming frame stored here
    memset((uint32_t *)LPS_MEM_BASE_ADDRESS, 0x0, (p_src_config->sense_width*p_src_config->sense_height));

    // Initialize DMA destination buffer to Zero
    memset((uint32_t *)dma_dest_buffer, 0x0, (p_src_config->sense_width*p_src_config->sense_height));

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Here we configure the LOOP data flow
    st_csi_imgproc_sense  df_imgproc_sense;
    df_imgproc_sense.frame_width  = p_src_config->sense_width;
    df_imgproc_sense.frame_height = p_src_config->sense_height;
    df_imgproc_sense.num_of_fmin_sub_buff = 1; 				// only 1 buffer for FMIN1
    df_imgproc_sense.fmin1_b0_offset_in_bytes = 0;  		// Start from beginning, there is NO programmer memory in this test
    // TODO: Decide where to place 
    df_imgproc_sense.fmin1_sub_buf_offset_adr = (p_src_config->sense_width*p_src_config->sense_height * 2);  
    df_imgproc_sense.sense_callback = lp_sense_df_cb_handler;		// Event callback
    df_imgproc_sense.use_dma = is_dma;								// Add to the scenario a DMA transaction
    df_imgproc_sense.dma_dest_addr = (uint32_t)dma_dest_buffer;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense imgage proc to sense start FMIN<0x%x> FMINEND<<0x%x>> DMADDR<0x%x> ENDDDR<0x%x>\n",
            LPS_MEM_BASE_ADDRESS,
            (LPS_MEM_BASE_ADDRESS+(p_src_config->sense_width*p_src_config->sense_height)),
            dma_dest_buffer,
            (uint32_t)(dma_dest_buffer+(p_src_config->sense_width*p_src_config->sense_height)) );

    // Configure Data flow
    if (hal_sense_imgproc_to_sense_dfconfig(&df_imgproc_sense) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	Loop data flow test
 *
 * @details	FMOUT to FMIN1
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
#define LOOP_DF_HEIGHT							270
#define LOOP_DF_WIDTH							480

uint32_t lp_sense_test_loop_df(bool is_dma)
{
    uint16_t height = LOOP_DF_HEIGHT;
    uint16_t width = LOOP_DF_WIDTH;
    volatile uint32_t *p_out_address = (uint32_t *)LPS_MEM_BASE_ADDRESS;

    // Initialize FMIN to 0x67 -- 0xb4900000 incoming frame stored here
    memset((uint32_t *)LPS_MEM_BASE_ADDRESS, 0x67, (width*height));

    // Initialize DMA destination buffer to Zero
    memset((uint32_t *)dma_dest_buffer, 0x0, (width*height));

    // Initialize Out MEMORY with the following patter...
    p_out_address += (width*height)/4;
    for (int i = 0; i < (width * height) / 4; i++)
    {
        *p_out_address = i;
        p_out_address++;
    }

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Here we configure the LOOP data flow
    st_lp_sense_df_loop	df_loop;
    df_loop.frame_width  = width;
    df_loop.frame_height = height;
    df_loop.num_of_fmin_sub_buff = 1; 						// only 1 buffer for FMIN1
    df_loop.fmin1_b0_offset_in_bytes = 0;  					// Start from beginning, there is NO programmer memory in this test
                                                            // LPS_MEM_BASE_ADDRESS;  0xA4900000
    df_loop.fmin1_sub_buf_offset_adr = (width*height * 2);  // TODO: Decide where to place
    df_loop.mout_start_offset_in_bytes = width*height; 		// Out is just after in buffer
    df_loop.sense_callback = lp_sense_df_cb_handler;		// Event callback
    df_loop.use_dma = is_dma;								// Add to the scenario a DMA transaction
    df_loop.dma_dest_addr = (uint32_t)dma_dest_buffer;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense loop test start FMIN<0x%x> FMOUT<0x%x> DMADDR<0x%x> ENDDDR<0x%x>\n",
            LPS_MEM_BASE_ADDRESS, (LPS_MEM_BASE_ADDRESS + (width*height)), dma_dest_buffer, (uint32_t)(dma_dest_buffer+(width*height)) );

    // Configure Data flow
    if (hal_sense_mem_loop_dfconfig(&df_loop) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	Print
 *
 * 			Print last word from DMA buffer and FMIN memory
 */
void lp_sense_test_loop_df_print_out(int width, int height)
{
    uint32_t *p_out_address = (uint32_t *)LPS_MEM_BASE_ADDRESS;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP lp_sense_test_loop_df_verify verified dma output DMA LAST<0x%x>  FMIN LAST<0x%x>\n",
                       *( ( (uint32_t *)dma_dest_buffer) + (width*height)/4 - 1),  *((p_out_address + (width*height)/4) - 1));
}

/**
 * @brief	Verify DMA / OUT / IN last are same
 *
 *
 */
int32_t lp_sense_test_loop_df_compare_out(void)
{
    uint32_t *p_out_address = (uint32_t *)LPS_MEM_BASE_ADDRESS;
    uint32_t *p_dma_address = (uint32_t *)dma_dest_buffer;

    if (memcmp(p_out_address, p_dma_address,  LOOP_DF_WIDTH*LOOP_DF_HEIGHT ) != 0)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

////////////////// CSIHOST2 to Memory DATA FLOW TEST
/**
 * @brief	CSIHOST RX2 To Memory
 *
 * @details
 *
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
#define CSI_DF_HEIGHT 270
#define CSI_DF_WIDTH  480
uint32_t lp_sense_test_csirx2_mem_df(bool is_dma)
{
    uint16_t height = CSI_DF_HEIGHT;
    uint16_t width = CSI_DF_WIDTH;

    // Initialize FMIN to Zero -- 0xb4900000 incoming frame stored here
    memset((uint32_t *)LPS_MEM_BASE_ADDRESS, 0x0, (width*height));

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Here we configure the LOOP data flow
    st_lp_sense_df_csihost_mem	df_csirx2;
    df_csirx2.frame_width  = width;
    df_csirx2.frame_height = height;
    df_csirx2.num_of_fmin_sub_buff = 1; 						// only 1 buffer for FMIN1
    df_csirx2.fmin1_b0_offset_in_bytes = 0; 					// Start from beginning, there is NO programmer memory in this test
                                                                // LPS_MEM_BASE_ADDRESS;  0xA4900000
    df_csirx2.fmin1_sub_buf_offset_adr = (width*height * 2);    // TODO: Decide where to place
    df_csirx2.sense_callback = lp_sense_df_cb_handler;			// Event callback
    df_csirx2.use_dma = is_dma;									// Add to the scenario a DMA transaction
    df_csirx2.dma_dest_addr = (uint32_t)dma_dest_buffer;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense csi rx2 test start  FMIN<0x%x> \n", LPS_MEM_BASE_ADDRESS );

    df_csirx2.csi_host_config.csi_id = LP_SENSE_CSI_RX2; ///
    df_csirx2.csi_host_config.timing = 0; ///
    df_csirx2.csi_host_config.interface = 0; ///
    df_csirx2.csi_host_config.virt_ch = 0; ///
    df_csirx2.csi_host_config.auto_flush = 1; ///
    df_csirx2.csi_host_config.code = 1; /// ?????????????????? TODO: COLOR_FMT_BAYER10
    df_csirx2.csi_host_config.lanes = 1; ///
    df_csirx2.csi_host_config.dphy_freq = 160000; /// ?????????????? TODO:

    df_csirx2.use_programmer = false;

    if (hal_sense_csihost_sense_dfconfig(&df_csirx2) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}


////////////////// LOOP DATA FLOW TEST mem_2x2_cdm
#define MIN_DIST	3
//Create CDM thresholds buffer according to FMIn0 (output of 2x2) or FMout
//Note: Hard coded addressese are used!!! Need to update
void lp_sense_test_init_cdm_threshold_buffer(uint8_t *p_ref_frame_memory, uint32_t width, uint32_t heigth)
{
    uint8_t *p_fm = p_ref_frame_memory;
    uint8_t *p_cdm_threshold;
    uint32_t i;

    //p_fmin0 = (uint8_t*)0xB4900040;
    p_cdm_threshold = (uint8_t*)(LPS_MEM_BLOCK_3_ADDRESS);

    for (i = 0; i < (width * heigth); i++)
    {
        if (*p_fm >=MIN_DIST)
            *p_cdm_threshold = *p_fm - MIN_DIST;
        else
            *p_cdm_threshold = 0;

        p_cdm_threshold++;
        if (*p_fm <= (255-MIN_DIST))
            *p_cdm_threshold = *p_fm + MIN_DIST;
        else
            *p_cdm_threshold = 255;
        p_cdm_threshold++;
        p_fm++;
    }
}

/**
 * @brief	Loop data flow test
 *
 * @details	FMOUT to FMIN0
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
#define CDM_HEIGTH 134
#define CDM_WIDTH  240

#define Block2x2_HEIGTH 240
#define Block2x2_WIDTH  320
uint32_t lp_sense_test_mem_2x2_cdm_df(bool is_dma)
{
    uint32_t i;
    volatile uint8_t *p_fmout;
    uint32_t heigth = Block2x2_HEIGTH;
    uint32_t width = Block2x2_WIDTH;

    // Initialize DMA destination buffer to Zero
    if (is_dma)
    {
        memset((uint32_t *)dma_dest_buffer, 0x0, (width*heigth));
    }

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Here we configure the memory 2x2 cdm data flow
    st_lp_sense_df_mem_2x2_cdm	df_mem_2x2_cdm;
    df_mem_2x2_cdm.frame_width  = width;
    df_mem_2x2_cdm.frame_height = heigth;
    df_mem_2x2_cdm.num_of_fmin0_sub_buff = 1; 				// only 1 buffer for FMIN0
    df_mem_2x2_cdm.fmin0_line_padding = 1;
    df_mem_2x2_cdm.fmin0_offset_in_bytes = 0;  				// Start from beginning, there is NO programmer memory in this test
    df_mem_2x2_cdm.mout_start_offset_in_bytes = width*heigth; 		// Out is just after in buffer
    df_mem_2x2_cdm.sense_callback = lp_sense_df_cb_handler;		// Event callback
    df_mem_2x2_cdm.use_dma = is_dma;								// Add to the scenario a DMA transaction
    df_mem_2x2_cdm.dma_dest_addr = (uint32_t)dma_dest_buffer;

    df_mem_2x2_cdm.block_2x2_out0_mode = BLOCK_2X2_OUT0_MODE_BINNING;

    //CDM
    df_mem_2x2_cdm.bypass_erosion = 0;
    df_mem_2x2_cdm.min_dist = MIN_DIST;
    df_mem_2x2_cdm.reactance = 2;
    df_mem_2x2_cdm.relaxation = 1;
    df_mem_2x2_cdm.tolerance = 3;
    df_mem_2x2_cdm.erose_thresh = 4;
    df_mem_2x2_cdm.hot_pix_thresh = 1000;
    df_mem_2x2_cdm.num_hot_pix_bin_x_thresh = 20;
    df_mem_2x2_cdm.num_hot_pix_bin_y_thresh = 20;
    df_mem_2x2_cdm.consec_hot_bins_x = 10;
    df_mem_2x2_cdm.consec_hot_bins_y = 10;

    df_mem_2x2_cdm.p_cdm_threshold_buffer = NULL;
    df_mem_2x2_cdm.cdm_threshold_buffer_size = 0;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense mem_2x2_cdm test start FMIN0<0x%x> FMOUT<0x%x> DMADDR<0x%x> ENDDDR<0x%x>\n",
            LPS_MEM_BASE_ADDRESS + df_mem_2x2_cdm.fmin0_offset_in_bytes,
            (LPS_MEM_BASE_ADDRESS + df_mem_2x2_cdm.mout_start_offset_in_bytes), dma_dest_buffer, (uint32_t)(dma_dest_buffer+(width*heigth)) );

    // Initialize FMIN to Zero -- 0xb4900000 incoming frame stored here
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_mem_2x2_cdm.fmin0_offset_in_bytes), 0x0, (width*heigth));


    // Initialize Out MEMORY with the following patter...
    volatile uint8_t *p_out_address = (uint8_t *)LPS_MEM_BASE_ADDRESS;
    p_out_address +=  (df_mem_2x2_cdm.mout_start_offset_in_bytes);
    p_fmout = (uint8_t *)p_out_address;

    for (i = 0; i < (width * heigth); i++)
    {
        *p_out_address = i * 2;
        p_out_address++;
    }

    if (df_mem_2x2_cdm.block_2x2_out0_mode == BLOCK_2X2_OUT0_MODE_BYPASS)
    {
        //init cdm threshold buffer according to fmout - only if 2x2 is in bypass - otherwise input to CDM is not taken directly from FMOUT
        //Disable CDM before configuring
        img_sense_cdm_enable(LP_SENSE_DISABLE);
        lp_sense_test_init_cdm_threshold_buffer((uint8_t *)p_fmout, width, heigth);
    }
    // Configure Data flow
    if (hal_sense_mem_2x2_cdm_dfconfig(&df_mem_2x2_cdm) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    //if (hal_sense_df_start() != HAL_STATUS_OK)
    //	return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

/**
 * @brief	Stop and un initialize data flow
 */
uint32_t lp_sense_test_df_close(void)
{

    LOG_DEBUG(LOG_MOD_LP_SENSE, "LP Sense test stop and un init\n");

    if (hal_sense_df_stop() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    if (hal_sense_df_uninit() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

//**************************** Function definitions ****************************
/**
 * @brief	Programmer test
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_programmer_df(void)
{
    //change the value of the register that programmer should overwrite
    uint32_t lps_cfg_reg_before, lps_cfg_reg_after;

    //store value that Programmer should set in this reg
    lps_cfg_reg_before = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_OFFSET);

    hal_sense_programmer_init();

    //write 0 to the reg
    hw_reg_write(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_OFFSET, 0);

    lp_sense_programmer_SW_trigger();

    //get status PROG_COPY_DONE_STAT interrupt ???
    lps_cfg_reg_after = hw_reg_read(LPS_LPSENSE_BASE_ADDRESS + LPS_LPSENSE_LP_SENSE_LPS_OFFSET);

    if (lps_cfg_reg_after == lps_cfg_reg_before)
    {
        LOG_INFO(LOG_MOD_SYSTEM, "lp_sense_test_programmer_df  TEST_RC_OK\n");
        return LP_SENSE_TEST_RC_OK;
    }
    else
    {
        LOG_INFO(LOG_MOD_SYSTEM, "lp_sense_test_programmer_df  TEST_RC_FAIL\n");
        return LP_SENSE_TEST_RC_FAIL;
    }
}

/**
 * @brief	Loop data flow, via WB, Demosaic and RGB2YUV test
 *
 * @details	FMOUT to FMIN1
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
#define WB_Demosaic_RGB2YUV_HEIGTH				240
#define WB_Demosaic_RGB2YUV_WIDTH				320

uint32_t lp_sense_test_mem_WB_Demosaic_RGB2YUV_df(bool is_dma)
{
    uint32_t heigth = WB_Demosaic_RGB2YUV_HEIGTH;
    uint32_t width = WB_Demosaic_RGB2YUV_WIDTH;
    st_lp_sense_df_WB_Demosaic_RGB2YUV	df_cfg;

    if (is_dma)
    {
        // Initialize DMA destination buffer to Zero
        memset((uint32_t *)dma_dest_buffer, 0x0, (width*heigth));
    }

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    memset((void*)&df_cfg, 0, sizeof(st_lp_sense_df_WB_Demosaic_RGB2YUV));

    //Frame size
    df_cfg.frame_width  = width;
    df_cfg.frame_height = heigth;

    //FMin0
    df_cfg.num_of_fmin_sub_buff = 1; 						// only 1 buffer for FMIN1
    df_cfg.fmin1_b0_offset_in_bytes = 0;  					// Start from beginning, there is NO programmer memory in this test
    df_cfg.fmin1_b1_offset_in_bytes = df_cfg.fmin1_b0_offset_in_bytes + width*heigth;
    df_cfg.fmin1_b2_offset_in_bytes = df_cfg.fmin1_b1_offset_in_bytes + width*heigth;
    //df_cfg.fmin1_sub_buf_offset_adr set when using programmer

    //FMout
    df_cfg.mout_start_offset_in_bytes = df_cfg.fmin1_b2_offset_in_bytes + width*heigth; 		// Out is just after in buffer(s)

    df_cfg.sense_callback = lp_sense_df_cb_handler;		// Event callback

    df_cfg.use_dma = is_dma;								// Add to the scenario a DMA transaction
    df_cfg.dma_dest_addr = (uint32_t)dma_dest_buffer;

    //White Balance
    df_cfg.wb_mode = LP_SENSE_WHITE_BL_MODE_CONDUCT;	// WB mode of operation
    df_cfg.wb_p00_mantissa = 32;
    df_cfg.wb_p00_exponent = 1;
    df_cfg.wb_p01_mantissa = 32;
    df_cfg.wb_p01_exponent = 1;
    df_cfg.wb_p10_mantissa = 32;
    df_cfg.wb_p10_exponent = 1;
    df_cfg.wb_p11_mantissa = 32;
    df_cfg.wb_p11_exponent = 1;

    //Demosaic
    df_cfg.demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR; //LP_SENSE_DEMOSAIC_MODE_BGbGrR;			// demosaic_mode

    //RGB2YUV
    df_cfg.rgb2yuv_avg_on = 0;		// Enable averaging for YUV422 and YUV420
    df_cfg.rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;	// RGB2YUV mode of operation for output 0
    df_cfg.rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;	// RGB2YUV mode of operation for output 1

    //FMIN1 MUX
    df_cfg.fmin1_mux_select = LP_SENSE_FMIN1_RGB2YUV; 			//LP_SENSE_FMIN1_PREPROCESS, LP_SENSE_FMIN1_DEMOSAIC, LP_SENSE_FMIN1_RGB2YUV

    // Initialize FMIN1 buffer 0
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_cfg.fmin1_b0_offset_in_bytes), 0x10, (width*heigth));
    // Initialize FMIN1 buffer 1
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_cfg.fmin1_b1_offset_in_bytes), 0x11, (width*heigth));
    // Initialize FMIN1 buffer 2
    memset((uint32_t *)(LPS_MEM_BASE_ADDRESS + df_cfg.fmin1_b2_offset_in_bytes), 0x12, (width*heigth));

    // Initialize fmout MEMORY
    volatile uint8_t *p_out_address = (uint8_t *)LPS_MEM_BASE_ADDRESS;
    p_out_address +=  (df_cfg.mout_start_offset_in_bytes);

    for (uint32_t i = 0; i < (width * heigth); i++)
    {
        *p_out_address = i*2;
        p_out_address++;
    }

    // Configure Data flow
    if (hal_sense_wb_demosaic_RGB2YUV_dfconfig(&df_cfg) != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_TEST_RC_FAIL;

    return LP_SENSE_TEST_RC_OK;
}

//Tasks for Tests

//Task for LOOP DATA FLOW TEST
#include "memory_if_sense.h"
#include "cdm_sense.h"
#include "clk.h"

//******************************** All tasks ***********************************

#include "fvf_sense.h"
#include "dw_mipi_wrapper.h"
#include "pwr_mng.h"

#define NUM_OF_LANE       1
#define FREQ              160000
#define FORMAT            0  // COLOR_FMT_BAYER8
#define DT_VALUE          0x2A // CSI_2_RAW8 CSI_2_RAW8 = 0x2A,
#define HRES              480          // hres
#define VRES              270          // vres
#define SENSOR 			  0 //ov02c10_sensor_e

extern void lp_sense_programmer_init(void);

void vTaskCamera2LPSenseTask(void *pvParameters)
{
    uint32_t rc;
    uint32_t lps_status;
    uint32_t dma_status, fvf_status1;
    en_lp_sense_module_state fc_state;
    st_image_sense_fvf_count image_sense_fvf_count;

    mipi_proc_sense_config_t config;

    config.fmt = FORMAT;
    config.lanes = NUM_OF_LANE;
    config.timing = 0;        		// CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config.interface = 1;     		// 0 - 48-bit interface, 1 - 16-bit interface
    config.virt_ch = 0;       		// virtual channel  - 3
    config.auto_flush = 1;    		// auto flush
    config.single_shot_enable = 0;
    config.sense_width = HRES;
    config.sense_height = VRES;
    config.window_en = 1;
    config.frame_drop_ratio = 0;
    config.win_start_h = 0;
    config.win_start_v = 0;
    config.dphy_freq = FREQ;

    uint32_t wake_cause;
    aon_main_sm_get_wake_cause(&wake_cause);
    if(wake_cause == 0)	//Power up, not from HBM
    {

//		if((rc = lp_sense_test_hostrx_to_sense_cdm_df(false, &config, SENSOR )) != LP_SENSE_TEST_RC_OK)
        if((rc = lp_sense_test_hostrx_to_sense_statistics_df(&config, SENSOR)) != LP_SENSE_TEST_RC_OK)
        {
            LOG_DEBUG(LOG_MOD_LP_SENSE, "!!!lp_sense_test_hostrx_to_sense_statistics_df failed, rc=<0x%x>\n", rc);
            return;
        }

        uint32_t i=0;
        //while(1)
        for(i=0; i<20; i++)
        {
        //	i++;
            dw_mipi_csi_status(LP_SENSE_CSI_RX1);
            lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
            img_sense_fvf_count(&image_sense_fvf_count);
            img_sense_fc_status_get(&fc_state);
            LOG_DEBUG(LOG_MOD_LP_SENSE, "Test host to sense frame_count<%d> processed_frame_count<%d> lps_status<0x%x> fvf_status1<0x%x> fc_status<%d>\n",
                            image_sense_fvf_count.frame_count ,image_sense_fvf_count.processed_frame_count, lps_status, fvf_status1, fc_state);
            uint32_t mif_status0;
            uint32_t mif_status1;
            lp_sense_mif_get_status(&mif_status0, &mif_status1);
            LOG_DEBUG(LOG_MOD_LP_SENSE, "Test mif_status0<0x%x> mif_status1<0x%x>\n",mif_status0,mif_status1);

            lp_sense_mif_clear_mif_status1(MIF_STATUS1_FMIN0_FRAME_RDY);

            vTaskDelay(50);
            img_sense_statistics_print();
        }
        LOG_DEBUG(LOG_MOD_LP_SENSE, "Completed 20 cycles, enter hibernation!!!!!!");

    }

    //pwr_mng_g3_g0_g1_wake_by_cdm();
    img_sense_statistics_print();
    vTaskDelay(500);
    pwr_mng_g3_g0_g1_wake_by_statistics();
}

/**
 * @brief	Fmout 2x2 CDM demo task1
 */
void vTaskMem2x2CdmTask(void *pvParameters)
{
    uint32_t lps_status = 0, dma_status, fvf_stats1;
#if BINNING_2x2_ENABLED
    uint32_t second_run = 0;
#endif
    vTaskDelay(100);							// Delay to ensure idle task completes configuring all tasks

    // Clocks
    clk_enable(LPS_MEM_CLK);
    clk_enable(LPS_CORE_CLK);
    clk_enable(LPS_REG_CLK);
    clk_enable(LPS_IMGSENSE_CLK);
    clk_enable(LPS_IPI_CLK);

    lp_sense_test_mem_2x2_cdm_df(false);
    lp_sense_lps_status_clear_bit(0xffffffff);

    hal_sense_df_start();

    img_sense_cdm_enable(LP_SENSE_ENABLE);
    while (1)
    {
#if BINNING_2x2_ENABLED		//in case 2x2 is enabled, initialize CDM threshold buffer using fmin0 that contains data after 2x2
           if (second_run == 0) //Do not enable CDM before CDM threshold buffer initialisation
        {
               img_sense_cdm_enable(LP_SENSE_DISABLE);
        }
        if (second_run == 1)
        {
             lp_sense_test_init_cdm_threshold_buffer((uint8_t*)0xB4900040, WIDTH, HEIGTH);
            img_sense_cdm_enable(LP_SENSE_ENABLE);
        }
#endif
        lp_sense_mif_fmout_start();

        vTaskDelay(500);

        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_stats1);
        lp_sense_test_clr_cb_status();

        lp_sense_mif_fmout_stop();

        // Clear all indications
        lp_sense_lps_status_clear_bit(0xffffffff);

#if BINNING_2x2_ENABLED
        second_run++;
#endif
    }
}


void vTaskMem_WB_Demosaic_RGB2YUV_Task(void *pvParameters)
{
    uint32_t lps_status = 0, dma_status, fvf_status1;

    vTaskDelay(100);							// Delay to ensure idle task completes configuring all tasks
    lp_sense_test_mem_WB_Demosaic_RGB2YUV_df(false);

    while (1)
    {
        lp_sense_mif_fmout_start();

        vTaskDelay(500);

        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status1);
        lp_sense_test_clr_cb_status();

        lp_sense_mif_fmout_stop();

        //Clear all indications
        lp_sense_lps_status_clear_bit(0xffffffff);
    }
}

uint32_t lp_sense_test_prog_mem_test(uint32_t offset, uint32_t size)
{
    if (g_is_sense_mem_overwritten((0x1 << 0), offset, size) == true)
        return LP_SENSE_TEST_RC_FAIL;
    return LP_SENSE_TEST_RC_OK;
}

uint32_t lp_sense_test_cdm_mem_test(uint32_t offset, uint32_t size)
{
    if (g_is_sense_mem_overwritten((0x1 << 1), offset, size) == true)
        return LP_SENSE_TEST_RC_FAIL;
    return LP_SENSE_TEST_RC_OK;
}

uint32_t lp_sense_test_prog_cdm_mem_test(uint32_t offset, uint32_t size)
{
    if (g_is_sense_mem_overwritten( (0x1 << 0) | (0x1 << 1), offset, size) == true)
        return LP_SENSE_TEST_RC_FAIL;
    return LP_SENSE_TEST_RC_OK;
}
