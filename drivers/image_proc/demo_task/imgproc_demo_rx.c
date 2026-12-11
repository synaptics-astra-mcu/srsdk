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

/// @file imgproc_demo.c




/**
 *  MIPI DEMO for RX
 */

#include "pinmux.h"
#include "imgproc_wrapper.h"
#include "img_sensor_common.h"
#include "io_expander.h"
#include "logger.h"
#include "dw_csi_device.h"
#include "csi_host.h"

#define TEST_VIA_TRIGGER	  1
/* Enable macro to switch power during sensing test*/
#define ENB_POWER_CTL         0

/* Choose Sensor */
#define SENSOR_TYPE           OV2C10
#define EXPANDER_TYPE         PI4IOE5V6416

static io_exp_configs i2c_exp_config = {0};

typedef struct _IMG_Config {
    int num_of_lane;
    int vc;
    int hdr;
    int freq;
    int format;
    int dt_value;
    int hres;
    int vres;
    int sensor;
    int sensor_i2c;
    int path;
    int ipi_interface;

    int imgres_scale_factor;
    int imgres_oprn;
    int imgres_crop_x_st;
    int imgres_crop_x_end;
    int imgres_crop_y_st;
    int imgres_crop_y_end;
    int imgres_path;

    int pt_num_of_lane;
    int pt_freq;
    int pt_format;
    int pt_dt_value;
    int pt_hres;
    int pt_vres;
    int pt_sensor;
    int pt_sensor_i2c;
    int pt_path;
    int pt_ipi_interface;
    int pt_num_of_lane_tx;
    int pt_freq_tx;
}IMG_Config;

enum {
    OV2C10 = 0,
    OV5647 = 1,
    K251   = 2,
    H63   = 3,
    SENSOR_MAX
};

enum {
    LPS_OFF = 0,
    LPS_ON = 1,
};

enum {
    TX_OUT_OFF = 0,
    TX_OUT_ON = 1,
};

enum {
    SCALE_OFF = 0,
    SCALE_ON = 1,
};

enum {
    SCALE_SUBSAMPLING = 0,
    SCALE_BINNING = 1,
};

enum {
    IPI_48_BIT = 0,
    IPI_16_BIT = 1,
};
enum {
    IMGRES_DH_OUT = 1,
    IMGRES_LPS_OUT = 2,
};

IMG_Config *pImgCfg = NULL;

IMG_Config imgp_config_array[SENSOR_MAX] = {
        {
         //Sensing
         .num_of_lane = 1, .freq = 160000, .format =  COLOR_FMT_BAYER8, .dt_value = CSI_2_RAW8,
         .hres = 480, .vres = 270, .sensor = ov02c10_sensor_e, .sensor_i2c = IMG_SENSOR_OV2C10_I2C_ADDRESS, .path = IMG_PROC_PATH_CSI2HOST0_TO_DH,
         .ipi_interface = IPI_48_BIT,
         //Down scale (ImageRes)
         .imgres_scale_factor = 4, .imgres_oprn = SCALE_BINNING, .imgres_crop_x_st = 0, .imgres_crop_x_end = 1919,
         .imgres_crop_y_st = 0, .imgres_crop_y_end = 1079, .imgres_path = IMGRES_LPS_OUT|IMGRES_DH_OUT,
         //Pass through
         .pt_num_of_lane = 1, .pt_freq = 1500000,
         .pt_format = COLOR_FMT_BAYER10, .pt_dt_value = CSI_2_RAW10, .pt_hres = 1920, .pt_vres = 1080,
         .pt_sensor = ov02c10_4_sensor_e, .pt_sensor_i2c = IMG_SENSOR_OV2C10_I2C_ADDRESS, .pt_path = IMG_PROC_PATH_CSI2HOST0_TO_DV,
         .pt_ipi_interface = IPI_48_BIT
        }, /*OV2C10*/
        {.num_of_lane = 2, .freq = 280000, .format =  COLOR_FMT_BAYER10, .dt_value = CSI_2_RAW10,
         .hres = 480, .vres = 270, .sensor = ov05647_sensor_e, .sensor_i2c = IMG_SENSOR_OV5647_I2C_ADDRESS,
         .path = IMG_PROC_PATH_CSI2HOST0_TO_DH, .ipi_interface = IPI_48_BIT, .imgres_scale_factor = 4,
         .imgres_oprn = SCALE_BINNING, .imgres_crop_x_st = 0, .imgres_crop_x_end = 639, .imgres_crop_y_st = 0,
         .imgres_crop_y_end = 479, .imgres_path = IMGRES_LPS_OUT|IMGRES_DH_OUT, .pt_num_of_lane = 2,
         .pt_freq = 280000, .pt_format = COLOR_FMT_BAYER10, .pt_dt_value = CSI_2_RAW10, .pt_hres = 640, .pt_vres = 480,
         .pt_sensor = ov05647_4_sensor_e, .pt_sensor_i2c = IMG_SENSOR_OV5647_I2C_ADDRESS, .pt_path = IMG_PROC_PATH_CSI2HOST0_TO_DV,
         .pt_ipi_interface = IPI_48_BIT
        }, /*OV5647*/
        {.num_of_lane = 2, .freq = 864000, .format =  COLOR_FMT_BAYER10, .dt_value = CSI_2_RAW10,
         .hres = 2000, .vres = 2000, .sensor = k251_4_sensor_e, .sensor_i2c = IMG_SENSOR_K251_I2C_ADDRESS,
         .path = IMG_PROC_PATH_CSI2HOST0_TO_DH, .ipi_interface = IPI_48_BIT, .imgres_scale_factor = 8,
         .imgres_oprn = 0, .imgres_crop_x_st = 0, .imgres_crop_x_end = 1919, .imgres_crop_y_st = 0,
         .imgres_crop_y_end = 1919, .imgres_path = IMGRES_LPS_OUT|IMGRES_DH_OUT, .pt_num_of_lane = 2, .pt_freq = 864000,
         .pt_format = COLOR_FMT_BAYER10, .pt_dt_value = CSI_2_RAW10, .pt_hres = 2000, .pt_vres = 2000,
         .pt_sensor = k251_4_sensor_e, .pt_sensor_i2c = IMG_SENSOR_K251_I2C_ADDRESS, .pt_path = IMG_PROC_PATH_CSI2HOST0_TO_DV,
         .pt_ipi_interface = IPI_48_BIT
        }, /*K251*/
        {.num_of_lane = 1, .freq = 432000, .format =  COLOR_FMT_BAYER10, .dt_value = CSI_2_RAW10,
         .hres = 640, .vres = 360, .sensor = h63_sensor_e, .sensor_i2c = IMG_SENSOR_H63_I2C_ADDRESS,
         .path = IMG_PROC_PATH_CSI2HOST0_TO_DH, .ipi_interface = IPI_48_BIT, .imgres_scale_factor = 4,
         .imgres_oprn = SCALE_BINNING, .imgres_crop_x_st = 0, .imgres_crop_x_end = 1279, .imgres_crop_y_st = 0,
         .imgres_crop_y_end = 719, .imgres_path = IMGRES_LPS_OUT|IMGRES_DH_OUT, .pt_num_of_lane = 1, .pt_freq = 864000,
         .pt_format = COLOR_FMT_BAYER10, .pt_dt_value = CSI_2_RAW10, .pt_hres = 1280, .pt_vres = 720,
         .pt_sensor = h63_4_sensor_e, .pt_sensor_i2c = IMG_SENSOR_H63_I2C_ADDRESS, .pt_path = IMG_PROC_PATH_CSI2HOST0_TO_DV,
         .pt_ipi_interface = IPI_48_BIT, .hdr=0
        }, /*H63*/

};


#define HRES_MAX 648 /*Must be multiple of 24*/
#define VRES_MAX 360

volatile uint32_t g_eof_received_interrupts = 0; // count number of interrupts received EOF
volatile uint32_t g_eof_handled_interrupts = 0;  // count number of handled interrupts by the client


/*****************************DEMO APP **************************/

#define FRAM_SIZE_LOOP (HRES_MAX * VRES_MAX)
unsigned  char volatile frame_dest[FRAM_SIZE_LOOP] __attribute__((section("imgproc_frame_dest")));	// frame destination for image proc

/**
 *	@brief  Configure, select data path and START the stream
 *
 *	@return 0 on success
 */
uint32_t image_process_config_start_receive(uint8_t *handle_rx, frame_ready_cb_f ready_cb , bool downscale, bool lps, bool Tx)
{
    // ************ Config RX
    image_proc_configure_t config_rx;
    image_proc_data_path_t data_path;

    memset(&config_rx, 0, sizeof(config_rx));

    // IMGP SETPARAM
    config_rx.image_prop.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config_rx.image_prop.interface = pImgCfg->ipi_interface;     // 0 - 48-bit interface, 1 - 16-bit interface
    config_rx.image_prop.virt_ch = 0;       // virtual channel  - 3
    config_rx.image_prop.auto_flush = 1;    // auto flush


    config_rx.image_prop.fmt = pImgCfg->format; //COLOR_FMT_BAYER8;
    config_rx.image_prop.width = pImgCfg->hres;		// hres
    config_rx.image_prop.height = pImgCfg->vres;		// vres
    config_rx.image_prop.lanes = pImgCfg->num_of_lane;
    config_rx.image_prop.dphy_freq = pImgCfg->freq;

    //Configure Capture frame: [skip_frame] [capture_mode 0:continuous 1:single_hw 2:single_sw 3:n_hw 4:n_sw] [capture_interval]
    config_rx.capture_behave.skip_frame_num = 0 ;

#if TEST_VIA_TRIGGER
    config_rx.capture_behave.capture_frame_mode = SINGLE_CAPTURE_HW;
#else
    config_rx.capture_behave.capture_frame_mode = CONTINUOUS_CAPTURE_SW;
#endif
    config_rx.capture_behave.capture_frame_interval = 0 ;
    config_rx.capture_behave.hblank =  0  ;

    LOG_INFO(LOG_MOD_CSI,"Sensing operates in %s Mode frame_addr:%x \n",
            TEST_VIA_TRIGGER? "One shot": "Continuous", frame_dest);

    data_path = pImgCfg->path;

    if (downscale) {
        // Sense + Pass through with higher resolution and  scaling
        // ************ Configure Device: RX
        config_rx.image_prop.fmt = pImgCfg->pt_format;
        config_rx.image_prop.width = pImgCfg->pt_hres;
        config_rx.image_prop.height = pImgCfg->pt_vres;
        config_rx.image_prop.lanes = pImgCfg->pt_num_of_lane;
        config_rx.image_prop.dphy_freq = pImgCfg->pt_freq;
        config_rx.image_prop.interface = pImgCfg->pt_ipi_interface;


        if (lps) {
            /* Use continous mode output for LP sense output */
            config_rx.capture_behave.capture_frame_mode = CONTINUOUS_CAPTURE_SW;
            data_path =  IMG_PROC_PATH_CSI2HOST0_TO_IMGRES;
        }

        // ************ Configure Image Res (downscale)
        config_rx.capture_behave.scale =    	pImgCfg->imgres_scale_factor;
        config_rx.capture_behave.crop_x_st =   	pImgCfg->imgres_crop_x_st;
        config_rx.capture_behave.crop_x_end =  	pImgCfg->imgres_crop_x_end;
        config_rx.capture_behave.crop_y_st =   	pImgCfg->imgres_crop_y_st;
        config_rx.capture_behave.crop_y_end =  	pImgCfg->imgres_crop_y_end;
        config_rx.capture_behave.imgres_oprn = 	pImgCfg->imgres_oprn;
        config_rx.capture_behave.imgres_paths = pImgCfg->imgres_path;

        // ************ Configure Device: Tx
        if (Tx) {
            config_rx.config.pkt_size = pImgCfg->pt_hres;
            config_rx.config.hsa_time = 44;
            config_rx.config.hbp_time = 88;
            config_rx.config.hfp_time = 148;
            config_rx.config.vsa_lines = 5;
            config_rx.config.vbp_lines = 36;
            config_rx.config.vfp_lines = 4;
            config_rx.config.vactive_lines = pImgCfg->pt_vres;
            config_rx.config.lanes = pImgCfg->pt_num_of_lane;
            config_rx.config.mbps = pImgCfg->pt_freq/1000;
            config_rx.config.dt = pImgCfg->pt_dt_value;
            config_rx.config.pat_sel = 0;
            config_rx.config.hsync = 1;
            config_rx.config.phy_gen = 3;
            config_rx.config.vc = 0;
            config_rx.config.clk_mode = 1;
            config_rx.config.f_num = 1;
            data_path = IMG_PROC_PATH_CSI2HOST0_TO_IMGRES_DV; //Path for ImageRes to memory and DV
        }
    }	else if (Tx) {
        // Sense + Pass through with low resolution and no scaling
            config_rx.config.pkt_size = pImgCfg->hres;
            config_rx.config.hsa_time = 44;
            config_rx.config.hbp_time = 88;
            config_rx.config.hfp_time = 148;
            config_rx.config.vsa_lines = 5;
            config_rx.config.vbp_lines = 36;
            config_rx.config.vfp_lines = 4;
            config_rx.config.vactive_lines = pImgCfg->vres;
            config_rx.config.lanes = pImgCfg->num_of_lane;
            config_rx.config.mbps = pImgCfg->freq/1000;
            config_rx.config.dt = pImgCfg->dt_value;
            config_rx.config.pat_sel = 0;
            config_rx.config.hsync = 1;
            config_rx.config.phy_gen = 3;
            config_rx.config.vc = 0;
            config_rx.config.clk_mode = 1;
            config_rx.config.f_num = 1;
            data_path = IMG_PROC_PATH_CSI2HOST0_TO_DH_DV;
    }

    // clear destination buffer
    memset((void *)frame_dest, 0x0, FRAM_SIZE_LOOP);

    if (image_proc_datapath_select(handle_rx, data_path, (uint32_t)frame_dest, FRAM_SIZE_LOOP, &config_rx ) != IMAGE_PROC_RC_OK)
        return -1;

    // IMGP START
    if(image_proc_start_capture(*handle_rx, ready_cb) != IMAGE_PROC_RC_OK )
        return -1;

    return 0;
}

/**
 * @brief Start transmit for HOST TX
 */
uint32_t image_process_config_start_transmit(uint8_t *handle_tx)
{

    image_proc_configure_t config_tx;

    memset(&config_tx, 0, sizeof(config_tx));
    // ************ Configure Device: TX
    config_tx.config.pkt_size = pImgCfg->pt_hres;
    config_tx.config.hsa_time = 44;
    config_tx.config.hbp_time = 88;
    config_tx.config.hfp_time = 148;
    config_tx.config.vsa_lines = 5;
    config_tx.config.vbp_lines = 36;
    config_tx.config.vfp_lines = 4;
    config_tx.config.vactive_lines = pImgCfg->pt_vres;
    config_tx.config.lanes = pImgCfg->pt_num_of_lane;
    config_tx.config.mbps = pImgCfg->pt_freq/1000;
    config_tx.config.dt = pImgCfg->pt_dt_value;
    config_tx.config.pat_sel = 0;
    config_tx.config.hsync = 1;
    config_tx.config.phy_gen = 3;
    config_tx.config.vc = 0;
    config_tx.config.clk_mode = 1;
    config_tx.config.f_num = 1;

    // For Aggregation case
    if (pImgCfg->pt_num_of_lane_tx != 0)
        config_tx.config.lanes = pImgCfg->pt_num_of_lane_tx;
    if (pImgCfg->pt_freq_tx != 0)
        config_tx.config.mbps = pImgCfg->pt_freq_tx/1000;

    // IMGP SETPARAM  0 0 0 1
    config_tx.image_prop.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    config_tx.image_prop.interface = 0;     // 0 - 48-bit interface, 1 - 16-bit interface
    config_tx.image_prop.virt_ch = pImgCfg->vc;       //virtual channel 0 - 3
    config_tx.image_prop.auto_flush = 1;    // auto flush

    // IMGP SETINFO  0 480 360 2 160000
    config_tx.image_prop.fmt = pImgCfg->pt_format;
    config_tx.image_prop.width = pImgCfg->pt_hres;		// hres
    config_tx.image_prop.height = pImgCfg->pt_vres;		// vres
    config_tx.image_prop.lanes = pImgCfg->pt_num_of_lane;
    config_tx.image_prop.dphy_freq = pImgCfg->pt_freq;

    if (image_proc_datapath_select(handle_tx, pImgCfg->pt_path, (uint32_t)0, 0, &config_tx ) != IMAGE_PROC_RC_OK)
        return -1;

    if (image_proc_start_capture(*handle_tx, NULL) != IMAGE_PROC_RC_OK )
        return -1;

    return 0;
}

/**
 * @brief Start sense and passthru
 */


/**
 * interrupt callback - just count
 */
void eof_interrupt_cb(uint32_t status)
{
    g_eof_received_interrupts++;
}

void doSensePassthrough(int downscale)
{
    uint8_t handle = -1;
    int num_frames = 30;
    int powerState = 0;

    g_eof_handled_interrupts = 0xFFFF;
    g_eof_received_interrupts = 0;

    LOG_INFO(LOG_MOD_CSI, "Task do_Sense_Passthrough \n");


    image_process_config_start_receive(&handle, eof_interrupt_cb, downscale, LPS_OFF, TX_OUT_ON);
    vTaskDelay(500);

    while(num_frames)
    {
        g_eof_handled_interrupts = g_eof_received_interrupts;

#if TEST_VIA_TRIGGER
        if (!powerState) {
            image_proc_trigger_capture(handle);
        }

#endif  /*TEST_VIA_TRIGGER*/
        while (!powerState && (g_eof_received_interrupts == g_eof_handled_interrupts)) {
            vTaskDelay(30);
            image_proc_status(handle);
        }

        num_frames--;
        vTaskDelay(200);
        image_proc_status(handle);
    }

    if(image_proc_stop_capture(handle) != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

    if(image_proc_datapath_release(handle)  != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");

    vTaskDelay(200);
    LOG_INFO(LOG_MOD_CSI, "Exit from doTrigger \n");
}


void doTrigger()
{
    uint8_t handle_rx = -1;
    int num_frames = 30;
    int powerState = 0;

    g_eof_handled_interrupts = 0xFFFF;
    g_eof_received_interrupts = 0;

    LOG_INFO(LOG_MOD_CSI, "Task doTrigger \n");
    g_eof_handled_interrupts = g_eof_received_interrupts;
    image_process_config_start_receive(&handle_rx, eof_interrupt_cb, SCALE_OFF, LPS_OFF, TX_OUT_OFF);
    vTaskDelay(500);

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    while(num_frames)
    {
         g_eof_handled_interrupts = g_eof_received_interrupts;
#if TEST_VIA_TRIGGER
        if (!powerState) {
            image_proc_trigger_capture(handle_rx);
        }
#if ENB_POWER_CTL
        if (num_frames == 20) {
            LOG_ERROR(LOG_MOD_CSI, "Power off the sensor \n", num_frames);
            //power off the sensor
            vTaskDelay(5);

            sensor_reg_write_control(0x100, 0);

            i2c_exp_config.gpio_id = 0;
            i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
            i2c_exp_config.port = 1;
            io_exp_gpio_out_set(&i2c_exp_config);
#else
            io_exp_gpio_out_set(&i2c_exp_config);
#endif
            if(image_proc_stop_capture(handle_rx) != IMAGE_PROC_RC_OK )
                LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");
            if(image_proc_datapath_release(handle_rx)  != IMAGE_PROC_RC_OK )
                LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");
            image_proc_deinit();

            powerState = 1;
        }
#endif /*ENB_POWER_CTL*/
        while (!powerState && (g_eof_received_interrupts == g_eof_handled_interrupts)) {
             vTaskDelay(100);
             image_proc_status(handle_rx);
        }

#if ENB_POWER_CTL

        if (num_frames == 10) {

            LOG_ERROR(LOG_MOD_CSI, "Power on the sensor \n", num_frames);
            image_proc_init();
            handle_rx = -1;
            g_eof_handled_interrupts = 0xFFFF;
            g_eof_received_interrupts = 0;

            sensor_reg_write_control(0x100, 1);
            vTaskDelay(100);

            i2c_exp_config.gpio_id = 0;
            i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
            i2c_exp_config.port = 1;
            io_exp_gpio_out_set(&i2c_exp_config);
#else
            io_exp_gpio_out_set(&i2c_exp_config);
#endif
            vTaskDelay(100);


            if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->sensor))
            {
                LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg fail for sensing!!!!!! <<<\n");
            }
            vTaskDelay(200);
            image_process_config_start_receive(&handle_rx, eof_interrupt_cb, SCALE_OFF, LPS_OFF, TX_OUT_OFF);
            vTaskDelay(500);
            powerState = 0;
        }
#endif  /*ENB_POWER_CTL*/
#else
        while (!powerState && (g_eof_received_interrupts == g_eof_handled_interrupts)) {
            vTaskDelay(100);
            image_proc_status(handle_rx);
        }
#endif  /*TEST_VIA_TRIGGER*/


        num_frames--;
        vTaskDelay(200);
        image_proc_status(handle_rx);
    }

    if(image_proc_stop_capture(handle_rx) != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

    if(image_proc_datapath_release(handle_rx)  != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");

    vTaskDelay(200);
    LOG_INFO(LOG_MOD_CSI, "Exit from doTrigger \n");
}

void doPassthrough()
{
    uint8_t handle_tx = -1;
    int num_frames = 30;

    LOG_INFO(LOG_MOD_CSI, "Task doPassthrough \n");
    image_process_config_start_transmit(&handle_tx);

    while(num_frames)
    {
        vTaskDelay(100);
        image_proc_status(handle_tx);
        num_frames --;
    }

    if(image_proc_stop_capture(handle_tx) != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

    if(image_proc_datapath_release(handle_tx)  != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");

    vTaskDelay(200);
    LOG_ERROR(LOG_MOD_CSI, "Exiting from dopassthrough \n");
}

/**
 * Aggregation
 * Activate Camera for both CSIRx0 + CSIRx1
 * Create passthrough data path
 */
void vTaskMipiAggregation(void *pvParameters)
{
    uint8_t handle_tx[2] = {-1, -1};
    int loop = 100;
    int i;
    int aggregated_tx_dphy = 0;

    pImgCfg = &imgp_config_array[SENSOR_TYPE];
    //  shutdown of sensor via expander gpio, i2c address 0x27
    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
    i2c_exp_config.gpio_id = 0;
    i2c_exp_config.port = 1;
    io_exp_gpio_out_set(&i2c_exp_config);
    i2c_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&i2c_exp_config);
#else
    i2c_exp_config.gpio_id = 0;
    io_exp_gpio_out_set(&i2c_exp_config);
    i2c_exp_config.gpio_id = 1;
    io_exp_gpio_out_set(&i2c_exp_config);
#endif

    LOG_INFO(LOG_MOD_CSI, "Task vTaskMipiAggregation image_process\n");
    if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->pt_sensor))
    {
        LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
        while(1);
    }
    vTaskDelay(100);

    // Calculate aggregated MIPI TX lane and frequency.
    if (pImgCfg->hdr == 0) {
        aggregated_tx_dphy = (imgp_config_array[SENSOR_TYPE].pt_freq * imgp_config_array[SENSOR_TYPE].pt_num_of_lane) * 2;
        if (aggregated_tx_dphy > (1500000 * 2)) { // > ~3000Mbps
            LOG_ERROR(LOG_MOD_CSI, "TX cannot aggregate and send data with DPhy Rate: %d\n", aggregated_tx_dphy);
            return;
        } else if (aggregated_tx_dphy > (1500000)) { // > 1500Mbps
            imgp_config_array[SENSOR_TYPE].pt_num_of_lane_tx = 2;
        }
        imgp_config_array[SENSOR_TYPE].pt_freq_tx =
                    aggregated_tx_dphy / imgp_config_array[SENSOR_TYPE].pt_num_of_lane_tx;
    }

    for (i = 0; i < 2; i++) {
        pImgCfg->pt_path = (i == 0) ? IMG_PROC_PATH_CSI2HOST0_TO_DV : IMG_PROC_PATH_CSI2HOST1_TO_DV;
        pImgCfg->vc = (pImgCfg->hdr == 1) ? i : 0; // 0 = VC0,  1 = VC1 for HDR
        image_process_config_start_transmit(&handle_tx[i]);
    }

    while (loop > 0)
    {
        vTaskDelay(100);
        image_proc_status(handle_tx[0]);
        image_proc_status(handle_tx[1]);
        loop--;
    }
    pImgCfg->pt_path = IMG_PROC_PATH_CSI2HOST0_TO_DV; // Restore the original params
    for(i=0; i < 2; i++) {
        if(image_proc_stop_capture(handle_tx[i]) != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

        if(image_proc_datapath_release(handle_tx[i])  != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");
    }
}

/**
 * Passthrough
 * Activate Camera
 * Create passthrough data path
 */
void vTaskMipiImgresSensePassthru(void *pvParameters)
{
    uint8_t handle = -1;
    int loop = 30;
    pImgCfg = &imgp_config_array[SENSOR_TYPE];

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    //  shutdown of sensor via expander gpio, i2c address 0x27
    if (SENSOR_TYPE == K251) {
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    } else {
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    }

    LOG_INFO(LOG_MOD_CSI, "Task vTaskMipiImgresSensePassthrough image_process\n");

    g_eof_handled_interrupts = 0xFFFF;
    g_eof_received_interrupts = 0;

    // configure sensor

    if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->pt_sensor))
    {
        LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
        while(1);
    }

    while (loop > 0) {

        int num_frames = 30;
        image_process_config_start_receive(&handle, eof_interrupt_cb, SCALE_ON, LPS_OFF, TX_OUT_ON);

        /* In Continuous clock mode sensor has to be started
         * after configuring imageproc.*/
        if (SENSOR_TYPE == K251) {
            if (sensor_set_reg_value(0x12, 0x00) != SENSOR_SUCCESS) {
                LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start for k251 \n");
                while(1);
            }
        }

        vTaskDelay(500);
        while (num_frames > 0) {
            g_eof_handled_interrupts = g_eof_received_interrupts;

    #if TEST_VIA_TRIGGER
            image_proc_trigger_capture(handle);
    #endif  /*TEST_VIA_TRIGGER*/
            int retryCount = 20;
            while (g_eof_received_interrupts == g_eof_handled_interrupts) {
                vTaskDelay(30);
                image_proc_status(handle);
                retryCount --;
                if (retryCount == 0) {
                    LOG_INFO(LOG_MOD_SENSOR, "Exiting from while loop after timeout \n");
                    break;
                }
            }
            num_frames--;
            vTaskDelay(200);
            image_proc_status(handle);
        }

        if(image_proc_stop_capture(handle) != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

        if(image_proc_datapath_release(handle)  != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");
        loop --;

        /* Stop sensor streaming */
        if (SENSOR_TYPE == K251) {
            if (sensor_set_reg_value(0x12, 0x40) != SENSOR_SUCCESS) {
                LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start for k251 \n");
                while(1);
            }
        }
    }

}

/**
 * Passthrough
 * Activate Camera
 * Create passthrough data path
 */
void vTaskMipiPassThrough(void *pvParameters)
{
    uint8_t handle_tx = -1;
    int loop = 30;
    pImgCfg = &imgp_config_array[SENSOR_TYPE];

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    //  shutdown of sensor via expander gpio, i2c address 0x27
    if ( (SENSOR_TYPE == K251) || (SENSOR_TYPE == H63) ) {
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    } else {
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    }

    LOG_INFO(LOG_MOD_CSI, "Task vTaskMipiPassThrough image_process\n");

    // configure sensor
    if (SENSOR_SUCCESS != sensor_init_control(0, ov02c10_4_sensor_e))
    {
        LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
        // while(1);
    }

    image_process_config_start_transmit(&handle_tx);
    /* In Continuous clock mode sensor has to be started
     * after configuring imageproc.*/
    if ( (SENSOR_TYPE == K251) || (SENSOR_TYPE == H63) ) {
        if (sensor_set_reg_value(0x12, 0x00) != SENSOR_SUCCESS) {
            LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start\n");
            while(1);
        }
    }


    while (loop > 0)
    {
        vTaskDelay(100);
        image_proc_status(handle_tx);
        loop--;
    }

    if(image_proc_stop_capture(handle_tx) != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

    if(image_proc_datapath_release(handle_tx)  != IMAGE_PROC_RC_OK )
        LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");
}


/**
 * Activate Camera
 * Capture to memory
 */
void vTaskMipiRxCamera(void *pvParameters)
{
    uint8_t loop = 5;
    pinmux_set_pin_function(SPI_SLV_CLK, 0);
    pImgCfg = &imgp_config_array[SENSOR_TYPE];

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    //  shutdown of sensor via expander gpio, i2c address 0x27
    if ( (SENSOR_TYPE == K251) || (SENSOR_TYPE == H63) ) {
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    } else {
        LOG_DEBUG(LOG_MOD_SENSOR, "adding sample print 2<<<\n");
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    }

    // configure sensor
    LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Enter!!!!!! <<<\n");
    if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->sensor))
    {
        LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
        while(1);
    }
    LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Exit!!!!!! <<<\n");

    uint8_t handle_rx = -1;

    while(loop)
    {
        int num_frames = 10;

        LOG_INFO(LOG_MOD_CSI, "Task vTaskMipiRxCamera image_process\n");

        image_process_config_start_receive(&handle_rx, eof_interrupt_cb, SCALE_OFF, LPS_OFF, TX_OUT_OFF);
        if (SENSOR_TYPE == H63) {
            if (sensor_set_reg_value(0x12, 0x02) != SENSOR_SUCCESS) {
                LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start for h63 \n");
                while(1);
            }
        }

        vTaskDelay(500);
        loop--;

        while(num_frames)
        {
            g_eof_handled_interrupts = g_eof_received_interrupts;

#if TEST_VIA_TRIGGER
            vTaskDelay(100);
            image_proc_trigger_capture(handle_rx);
#endif

            while(g_eof_received_interrupts == g_eof_handled_interrupts)
            {
                vTaskDelay(100);
                image_proc_status(handle_rx);
            }

            // detected
            image_proc_status(handle_rx);
            vTaskDelay(30);
            num_frames--;
        }

        if(image_proc_stop_capture(handle_rx) != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

        if(image_proc_datapath_release(handle_rx)  != IMAGE_PROC_RC_OK )
            LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");

    }
}

/**
 * Pass through + Sense -> Sense -> Pass through
 * Activate Camera
  */
void vTaskMipiDataPathChange(void *pvParameters)
{
    pImgCfg = &imgp_config_array[SENSOR_TYPE];
    uint8_t loop = 2;

    pinmux_set_pin_function(SPI_SLV_CS, 0);

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    //enable_GPIO(GPIO_NUM);
    i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
    i2c_exp_config.gpio_id = 0;
    i2c_exp_config.port = 1;
    io_exp_gpio_out_set(&i2c_exp_config);
    i2c_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&i2c_exp_config);
#else
    i2c_exp_config.gpio_id = 0;
    io_exp_gpio_out_set(&i2c_exp_config);
    i2c_exp_config.gpio_id = 1;
    io_exp_gpio_out_set(&i2c_exp_config);
#endif

    LOG_DEBUG(LOG_MOD_CSI, ">>> Enter  vTaskMipiDataPathChange  <<<\n");

    while (loop > 0)
    {
        LOG_DEBUG(LOG_MOD_CSI, "Executing loop :%d \n", loop);
        loop--;
        LOG_DEBUG(LOG_MOD_CSI, ">>> doSensePassthru!!!!!!! <<<\n");

        if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->sensor))
        {
            LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail for trigger!!!!!! \n");
        }
        vTaskDelay(200);
        /* Sense & pass through with low frame resolution*/
        doSensePassthrough(0);
        sensor_reg_write_control(0x100, 0);
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);

        LOG_DEBUG(LOG_MOD_CSI, ">>> doSensePassthru with down scale!!!!!!! <<<\n");
        //use higher resolution which is part of pass through configuration.
        if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->pt_sensor))
        {
            LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail for trigger!!!!!! \n");
        }
        vTaskDelay(200);

        doSensePassthrough(1);
        sensor_reg_write_control(0x100, 0);
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);


        LOG_DEBUG(LOG_MOD_CSI, ">>> do Trigger!!!!!!! <<<\n");


        if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->sensor))
        {
            LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail for trigger!!!!!! \n");
        }
        vTaskDelay(200);

        doTrigger();
        sensor_reg_write_control(0x100, 0);
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);

        LOG_DEBUG(LOG_MOD_CSI, ">>> do pass through !!!!! <<<\n");

        if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->pt_sensor))
        {
            LOG_DEBUG(LOG_MOD_CSI, ">>> Sensor Default Cfg Fail for pass thru!!!!!! <<<\n");
        }
        doPassthrough();
        sensor_reg_write_control(0x100, 0);
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
        vTaskDelay(100);

    }

    LOG_DEBUG(LOG_MOD_CSI, ">>> Exit  vTaskMipiDataPathChange  <<<\n");

}

/**
 * @brief	IMAGE PROC to LP SENSE memory FMIN1 B0
 *
 *
 * @details CSI HOST RX 0 to Image proc Image RES scaing
 *			and back to LP Sense
 *
 *			Endless
 */

#include "lp_sense_test.h"
#include "imgl_src_config.h"

typedef struct IMGL_SRC_CONFIG_s {
    int width;
    int height;
    int fmt;
    int timing;
    int virt_ch;
    int lanes;
    int dphy_freq;
    int interface;
    int auto_flush;

    int single_shot_enable;
    int frame_width;
    int frame_height;

    int window_en;
    int frame_drop_ratio;
    int win_start_h;
    int win_start_v;

} IMGL_SRC_CONFIG_t;

IMGL_SRC_CONFIG_t img_config;
void vTaskImgProcToSense(void *pvParameters)
{
    uint8_t handle_rx = -1;
    int32_t lps_status;
    uint32_t dma_status;
    uint32_t fvf_status;

    pImgCfg = &imgp_config_array[SENSOR_TYPE];

    i2c_exp_config.i2c_instance = board_get_i2c_instance();
    i2c_exp_config.expander_type = EXPANDER_TYPE;
    i2c_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

    if (SENSOR_TYPE == K251) {
        i2c_exp_config.value = 0;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    } else {
        i2c_exp_config.value = 1;
#if CONFIG_BOARD_SR110_RDK
        i2c_exp_config.gpio_id = 0;
        i2c_exp_config.port = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 5;
        io_exp_gpio_out_set(&i2c_exp_config);
#else
        i2c_exp_config.gpio_id = 0;
        io_exp_gpio_out_set(&i2c_exp_config);
        i2c_exp_config.gpio_id = 1;
        io_exp_gpio_out_set(&i2c_exp_config);
#endif
    }

    // configure sensor
    // Use Max sensor resolution to perform ImageRes
    if (SENSOR_SUCCESS != sensor_init_control(0, pImgCfg->pt_sensor))
    {
           LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
           while(1);
    }

    /**
     *	LP Sense settings are different than image proc
     *	As we use the ImageRes which scales down the image
     */
    img_config.width = (pImgCfg->imgres_crop_x_end  + 1)/ pImgCfg->imgres_scale_factor;
    img_config.height = (pImgCfg->imgres_crop_y_end+ 1)/pImgCfg->imgres_scale_factor;
    img_config.fmt = pImgCfg->dt_value;
    img_config.lanes = pImgCfg->num_of_lane ;
    img_config.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    img_config.interface = 1;     // 0 - 48-bit interface, 1 - 16-bit interface
    img_config.virt_ch = 0;       // virtual channel  - 3
    img_config.auto_flush = 1;    // auto flush
    img_config.single_shot_enable = 0;
    img_config.frame_width = (pImgCfg->imgres_crop_x_end + 1)/pImgCfg->imgres_scale_factor;
    img_config.frame_height = (pImgCfg->imgres_crop_y_end + 1)/pImgCfg->imgres_scale_factor;
    img_config.window_en = 0;
    img_config.frame_drop_ratio = 0;
    img_config.dphy_freq = (pImgCfg->freq);
    // Start lp sense from Image Res / image proc
    mipi_proc_sense_config_t mipi_config;
    mipi_config.sense_width = img_config.frame_width;
    mipi_config.sense_height = img_config.frame_height;

    lp_sense_test_imgaproc_sense_df(true, &mipi_config);
    g_eof_handled_interrupts = g_eof_received_interrupts;
    image_process_config_start_receive(&handle_rx, eof_interrupt_cb, SCALE_ON, LPS_ON, TX_OUT_ON);
    /* In Continuous clock mode sensor has to be started
     * after configuring imageproc.*/
    if (SENSOR_TYPE == K251) {
        if (sensor_set_reg_value(0x12, 0x00) != SENSOR_SUCCESS) {
            LOG_INFO(LOG_MOD_SENSOR, "Error configuring sensor start for k251 \n");
            while(1);
        }
    }
    vTaskDelay(500);
    int num_frames = 30;
    while(1)
    {
        LOG_INFO(LOG_MOD_CSI, "Task vTaskImgProcToSense image_process\n");

        g_eof_handled_interrupts = g_eof_received_interrupts;
        lp_sense_test_loop_df_print_out(img_config.frame_width, img_config.frame_height);
        lp_sense_test_get_cb_status(&lps_status, &dma_status, &fvf_status);
        lp_sense_test_clr_cb_status();
        LOG_INFO(LOG_MOD_CSI, "lps_status %x  dma_status %x fvf_status:%x g_eof_received_interrupts %d\n",lps_status,dma_status, fvf_status, g_eof_received_interrupts);
        image_proc_status(handle_rx);

        vTaskDelay(100);

    }
}
