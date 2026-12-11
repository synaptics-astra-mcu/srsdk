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
 * @file image_stitching.c
 *
 */

//****************************** Include files *********************************
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
#include "service_uc_manager.h"
#include "imgproc_wrapper.h"
#include "pinmux.h"
#include "io_expander.h"
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#include "img_sensor_common.h"
#endif
#include <semphr.h>
#include <semphr.h>
#include "projdefs.h"
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif
#include "host_api.h"
#if CONFIG_MODULE_USB_ENABLED
#include "usb_cdc.h"
#include "usb.h"
#endif
#include "cache.h"
#include <math.h>
#include "memory_if_sense.h"
#include "sense_data_flow.h"

#include "infer.hpp"
#include "pre_process.h"
#include "demosaic.h"
#include "tracker_manager.h"
#include "motion_detector.h"
#include "post_process.h"
#include "uc_jpeg_preroll.h"

//**************************** Macro definitions *******************************

#define DEFAULT_TASK_PRIORITY                               (tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY                            (tskIDLE_PRIORITY + 1)
#define DEFAULT_STACK_DEPTH                                 (8 * configMINIMAL_STACK_SIZE)

#define JPEG_FRAME_SIZE                                     (IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD / 6)

// UC flow Task Commands
#define IMAGE_STICHING_COMMAND_KILL                      	0
#define IMAGE_STICHING_COMMAND_RUN                       	1
#define IMAGE_STICHING_COMMAND_CONFIG                    	2

extern uint8_t tensor_arena[];
uint8_t* image_frame = tensor_arena;
static uint8_t *jpeg_lpsense_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS + (IMAGE_FRAME_SIZE_HD/4));
static uint8_t *raw_lpsense_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS);

static io_exp_configs pi4ioe5v6416_exp_config = {0};

#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
extern int8_t* rgb;

extern nms_params_t* g_nms_params;
extern short g_enable_module;
extern short g_active_trackers;
extern st_tracker g_trackers_array[MAX_TRACKERS];

extern int bayer_patern_type;
extern int8_t* g_infer_output;
extern st_tens_params* g_tens_params;
extern input_matrix_t g_input_matrix;
extern matrix_t g_output_matrix;

extern int conf_thresh_size;            // number of conf thresholds
extern int CONF_BOX_AREA[];             // detections bounding box area
extern float conf_thresh[];             // thresholds that match each box area

extern int motion_detection_enable;     // Default configuration: activated
extern int num_of_detections;
#endif

extern uint8_t tensor_arena[];
extern int frame_id;

static StackType_t  xStackFE[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferFE;
static TaskHandle_t fe_handle;
static QueueHandle_t fe_message_queue = NULL;

static SemaphoreHandle_t g_imgproc_irq_mutex;
static StaticSemaphore_t g_imgproc_irq_mutex_buf;

static SemaphoreHandle_t g_lpsense_irq_mutex;
static StaticSemaphore_t g_lpsense_irq_mutex_buf;

static uint8_t handle_rx;
#if CONFIG_APP_UC_PROFILING_INFO
static TickType_t capture_time,encode_time;
static TickType_t start_recv_time,img_proc_time;
#endif

static uint32_t g_cb_handler_lps_status = 0;     // lp sense status
static uint32_t g_cb_handler_dma_status = 0;     // dma status
static uint32_t g_cb_handler_fvf_status1 = 0;    // fvf status

static void eof_imgproc_cb(uint32_t status)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(xPortIsInsideInterrupt()) {
        xSemaphoreGiveFromISR(g_imgproc_irq_mutex, &xHigherPriorityTaskWoken);
    } else {
        xSemaphoreGive(g_imgproc_irq_mutex);
    }
#if CONFIG_APP_UC_PROFILING_INFO
    capture_time = xTaskGetTickCount() - capture_time;
#endif
}

static void eof_lpsense_cb(uint32_t status)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (status & CONFIG_APP_FRAME_PROCESSING_DONE_MASK) {
        if(xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(g_lpsense_irq_mutex, &xHigherPriorityTaskWoken);
        } else {
            xSemaphoreGive(g_lpsense_irq_mutex);
        }
    }
#if CONFIG_APP_UC_PROFILING_INFO
    encode_time = xTaskGetTickCount() - encode_time;
#endif
}

static void lp_sense_df_cb_handler(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{

    g_cb_handler_lps_status |= status;
    g_cb_handler_dma_status |= dma_status;
    g_cb_handler_fvf_status1 |= fvf_status1;
    eof_lpsense_cb(status);
}

static void lp_sense_set_params(st_csi_imgproc_jpeg_sense* p_df_cfg)
{
    memset((void*)p_df_cfg, 0, sizeof(st_csi_imgproc_jpeg_sense));
// Frame size
    // lpsense is expected to receive the quarter of the captured frame. IMAGE_FRAME_WIDTH_HD - 1920, IMAGE_FRAME_HEIGHT_HD - 1080
    p_df_cfg->frame_width  = IMAGE_FRAME_WIDTH_HD / 2;
    p_df_cfg->frame_height = IMAGE_FRAME_HEIGHT_HD / 2;

    // Buffer location
    p_df_cfg->mout_start_offset_in_bytes = 0;
    p_df_cfg->frame_jpeg_offset_in_bytes = p_df_cfg->frame_width*p_df_cfg->frame_height;

    // Demosaic
    p_df_cfg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;        // BGGR

    // RGB2YUV
    p_df_cfg->rgb2yuv_avg_on = 0;                                   // Enable averaging, only for YUV422 / YUV420
    p_df_cfg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;     // RGB2YUV mode for memory MUX (output 0)
    p_df_cfg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;     // RGB2YUV mode for JPEG encoder (output 1)

    // JPEG encoder
    p_df_cfg->input_type = LP_SENSE_JPEG_INPUT_YUV422;              // JPEG encoder input type 	(Disabled / YUV444 / YUV422 / MONO)
    p_df_cfg->image_size = LP_SENSE_IMAGE_SIZE_960_540;             // Valid image size 		(480x270 / 640x480 / 500x500 / 960x540)

    p_df_cfg->is_single_shot = LP_SENSE_DISABLE;                    // LP_SENSE_ENABLE for single shot

    p_df_cfg->sense_callback = lp_sense_df_cb_handler;              // Callback for status result of SENSE and DMA

    // DMA
    p_df_cfg->use_dma = false;                                      // true: use DMA, false: use interrupt
}

/**
 * Imgproc to Sense using h63_sensor_4_e
 * One shot (trigger like)
 */
static int32_t  lp_sense_fmout_to_jpeg_df(frame_ready_cb_f ready_cb)
{
    LOG_DEBUG(LOG_MOD_LP_SENSE, "lp_sense_fmout_to_jpeg_df >>> \n");
    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if( hal_sense_df_init(mode) != HAL_STATUS_OK)
        return -1;

    LOG_DEBUG(LOG_MOD_LP_SENSE, "FMOUT to LP Sense start FMINOUT<0x%x> FMIN0<<0x%x>>\n",
                LPS_MEM_BASE_ADDRESS, (LPS_MEM_BASE_ADDRESS+ ((IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD)/4)));

    // Configure Data flow, one shot
    st_csi_imgproc_jpeg_sense df_jpeg_sense = {0};
    lp_sense_set_params(&df_jpeg_sense);
    // Set JPEG buffer location in LP Sense memory
    uint32_t* jpeg_buffer_address = (uint32_t*)(LPS_MEM_BASE_ADDRESS + df_jpeg_sense.frame_jpeg_offset_in_bytes);
    memset((uint32_t*)jpeg_buffer_address, 0x0, (CONFIG_APP_LP_MEM_SIZE - (IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD/4)));

    LOG_DEBUG(LOG_MOD_LP_SENSE, "Jpeg buffer address is %p size:%x\n", jpeg_buffer_address,
            (CONFIG_APP_LP_MEM_SIZE - (IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD/4)));
    if(hal_sense_mem_loop_jpeg_dfconfig(&df_jpeg_sense) != HAL_STATUS_OK)
        return -1;

    hal_sense_df_start();
    LOG_DEBUG(LOG_MOD_LP_SENSE, "lp_sense_fmout_to_jpeg_df <<< \n");
    return 0;
}


static uint32_t image_process_config_start_receive(uint8_t *handle_rx, frame_ready_cb_f ready_cb)
{
    LOG_DEBUG(LOG_MOD_LP_SENSE, "image_process_config_start_receive >>> \n");
    image_proc_configure_t config_rx;
    int image_frame_size = IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD;
    image_proc_data_path_t data_path;

    memset(&config_rx, 0, sizeof(config_rx));

    //Configure Capture frame: [skip_frame] [capture_mode] [capture_interval]
    config_rx.capture_behave.skip_frame_num = 0;
    config_rx.capture_behave.capture_frame_mode = SINGLE_CAPTURE_HW; // 0: continuous, 1: single_hw, 2: single_sw, 3: Nth_hw, 4: Nth_sw
    config_rx.capture_behave.capture_frame_interval = 0;
    config_rx.capture_behave.hblank =  0;
    // -------------------------- //

    // ----- IMGP SET PARAM ----- //
    config_rx.image_prop.timing = 0;        // 0: camera timing, 1: controller timing
    config_rx.image_prop.interface = 0;     // 0: 48-bit interface, 1: 16-bit interface
    config_rx.image_prop.virt_ch = 0;       // virtual channel - 3
    config_rx.image_prop.auto_flush = 1;    // auto flush

#if CONFIG_SENSOR_H63
    config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
    config_rx.image_prop.width = IMAGE_FRAME_WIDTH_HD;
    config_rx.image_prop.height = IMAGE_FRAME_HEIGHT_HD;
    config_rx.image_prop.lanes = 1;
    config_rx.image_prop.dphy_freq = 864000;
#elif CONFIG_SENSOR_OV02C
    config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
    config_rx.image_prop.width = IMAGE_FRAME_WIDTH_HD;
    config_rx.image_prop.height = IMAGE_FRAME_HEIGHT_HD;
    config_rx.image_prop.lanes = 1;
    config_rx.image_prop.dphy_freq = 1500000;
#endif

    data_path = IMG_PROC_PATH_CSI2HOST0_TO_DH;

    // clear destination buffer
    memset((void *)image_frame, 0x0, IMAGE_FRAME_SIZE_HD);

    // HOST0 to DHUB
    // IMGP SETUP_PL 0 1 -- source=0   sink=1
    if (image_proc_datapath_select(handle_rx, data_path, (uint32_t)image_frame, image_frame_size, &config_rx ) != IMAGE_PROC_RC_OK)
        return -1;

    // IMGP START
#if CONFIG_APP_UC_PROFILING_INFO
    img_proc_time = xTaskGetTickCount();
#endif
    if(image_proc_start_capture(*handle_rx, ready_cb) != IMAGE_PROC_RC_OK)
        return -1;
    LOG_DEBUG(LOG_MOD_LP_SENSE, "image_process_config_start_receive <<< \n");
    return 0;
}

#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
void resize_inplace(uint8_t *buffer, int input_width, int input_height, int output_width, int output_height) {
    int x, y;
    float x_ratio = (float)input_width / output_width;
    float y_ratio = (float)input_height / output_height;

    // Iterate over output dimensions
    for (y = 0; y < output_height; y++) {
        for (x = 0; x < output_width; x++) {
            // Map output pixel to input coordinates
            float src_x = x * x_ratio;
            float src_y = y * y_ratio;

            int x0 = (int)src_x;
            int y0 = (int)src_y;

            // Calculate weights for interpolation
            float dx = src_x - x0;
            float dy = src_y - y0;

            // Get the 4 surrounding pixels
            int x1 = (x0 + 1 < input_width) ? x0 + 1 : x0;
            int y1 = (y0 + 1 < input_height) ? y0 + 1 : y0;

            uint8_t p0 = buffer[y0 * input_width + x0]; // Top-left
            uint8_t p1 = buffer[y0 * input_width + x1]; // Top-right
            uint8_t p2 = buffer[y1 * input_width + x0]; // Bottom-left
            uint8_t p3 = buffer[y1 * input_width + x1]; // Bottom-right

            // Interpolate the pixel value
            float top = p0 * (1 - dx) + p1 * dx;
            float bottom = p2 * (1 - dx) + p3 * dx;
            float value = top * (1 - dy) + bottom * dy;

            // Store the result in the buffer (overwriting earlier)
            buffer[y * output_width + x] = (uint8_t)value;
        }
    }
}
#endif // CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE

#if CONFIG_MODULE_USB_ENABLED
static void usb_send_image(usb_cdc* p_cdc_dev, uint8_t* image)
{
    size_t sent = 0;
    sent = usb_cdc_write_string(p_cdc_dev, "JPEG");
    uint8_t bytes[4] = {
        (uint8_t)(CONFIG_APP_IMAGE_STITCHING_COL_SIZE >> 8),		// Higher byte of column size (960)
        (uint8_t)(CONFIG_APP_IMAGE_STITCHING_COL_SIZE & 0xFF),		// Lower byte of column size
        (uint8_t)(CONFIG_APP_IMAGE_STITCHING_ROW_SIZE >> 8),		// Higher byte of row size (540)
        (uint8_t)(CONFIG_APP_IMAGE_STITCHING_ROW_SIZE & 0xFF)		// Lower byte of row size
    };
    sent = usb_cdc_write_bytes(p_cdc_dev, bytes, 4);
    uint8_t sense_temp[8];				//64 bit for a line
    for(int inx = 0; inx < CONFIG_APP_IMAGE_STITCHING_QUAD_JPEG_FRAME_SIZE; inx += 8) {
        memcpy((void *)sense_temp, (void *)&image[inx], 8);
        sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
    }
}
#endif

int32_t uc_image_stitching_start()
{
    uc_message_t message;
    message.command = IMAGE_STICHING_COMMAND_RUN;

    if (fe_handle) {
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        } else
            return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
        return UC_MANAGER_RC_OK;
    }
}

static void fe_task()
{
    uc_message_t message;
    uint8_t* image = image_frame;
    uint8_t i;
    uint32_t rc;
#if CONFIG_MODULE_USB_ENABLED
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
#endif
#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
    in_out_sizes_t size = {.input_width = 1920, .input_height = 1080,
                            .output_width = 512, .output_height = 384};
#endif
#if CONFIG_APP_UC_PROFILING_INFO
    TickType_t cpy_time,total_time;
#endif
    LOG_DEBUG(LOG_MOD_GENERIC, "RawFrame Vm Addr:%p Jpeg Frame lpsense Addr:%p\n", image_frame, jpeg_lpsense_frame);
    while (1) {
        if (xQueueReceive(fe_message_queue, &message, portMAX_DELAY) == pdPASS)							// Wait for a new frame
        {
            switch (message.command) {
                case IMAGE_STICHING_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill Image Stiching - FE task\n");
                    fe_handle = NULL;
                    vTaskDelete(0);
                    break;
                case IMAGE_STICHING_COMMAND_CONFIG:
                    g_imgproc_irq_mutex = xSemaphoreCreateBinaryStatic(&g_imgproc_irq_mutex_buf);
                    g_lpsense_irq_mutex = xSemaphoreCreateBinaryStatic(&g_lpsense_irq_mutex_buf);
                    uint8_t* ptr = tensor_arena;
                    cache_invalidate_addr(CACHE_TYPE_DATA, (void *)ptr, IMAGE_FRAME_SIZE_HD);

                    pi4ioe5v6416_exp_config.i2c_instance = board_get_i2c_instance();
                    pi4ioe5v6416_exp_config.expander_type = PI4IOE5V6416;
                    pi4ioe5v6416_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
                    pi4ioe5v6416_exp_config.gpio_id = 0;
                    pi4ioe5v6416_exp_config.port = 1;
#if CONFIG_SENSOR_H63

                    // shutdown of sensor via expander GPIO, I2C address is 0x20
                    pi4ioe5v6416_exp_config.value = 0;
                    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander
                    pi4ioe5v6416_exp_config.gpio_id = 5;
                    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#else
                    pi4ioe5v6416_exp_config.value = 1;
                    // shutdown of sensor via expander GPIO, I2C address is 0x20
                    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander
                    pi4ioe5v6416_exp_config.gpio_id = 5;
                    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#endif	//CONFIG_SENSOR_H63
#if CONFIG_SENSOR_H63
                        rc = sensor_init_control(cold_wake_up_reason_e, h63_4_sensor_e);
#elif CONFIG_SENSOR_OV02C
                        rc = sensor_init_control(cold_wake_up_reason_e, ov02c10_4_sensor_e);
#endif
                    if (rc != SENSOR_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, "%s: sensor_init_control failed.\n",  __func__);
                        break;
                    }
                    rc = lp_sense_fmout_to_jpeg_df(eof_lpsense_cb);
                    if (rc != IMAGE_PROC_RC_OK) {
                        LOG_ERROR(LOG_MOD_GENERIC, "%s: lpsense config failed.\n",  __func__);
                        break;
                    } else {
                        LOG_DEBUG(LOG_MOD_GENERIC, "%s: lpsense config success.\n",  __func__);
                    }
#if CONFIG_APP_UC_PROFILING_INFO
                    start_recv_time = xTaskGetTickCount();
#endif
                    rc = image_process_config_start_receive(&handle_rx, eof_imgproc_cb);
                    if (rc != IMAGE_PROC_RC_OK) {
                        LOG_ERROR(LOG_MOD_GENERIC, "%s: MIPI CSI configuration failed.\n",  __func__);
                        break;
                    } else {
                        LOG_DEBUG(LOG_MOD_GENERIC, "Imgproc config success handle_rx:%x\n", handle_rx);
                    }
#if CONFIG_APP_UC_PROFILING_INFO
                    start_recv_time = xTaskGetTickCount()-start_recv_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- start_recv time: %d msec\n", start_recv_time);
#endif
#if CONFIG_SENSOR_H63
                        if (sensor_set_reg_value(0x12, 0x00) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_SENSOR, "Error configuring sensor start for h63 \n");
                            break;
                        } else {
                            LOG_DEBUG(LOG_MOD_SENSOR, "Successfully configured start for h63 \n");
                        }
#endif
                    LOG_DEBUG(LOG_MOD_GENERIC, "image_stitching_create <<< \n");
                    LOG_DEBUG(LOG_MOD_GENERIC, "Image Stitching - use case flow was created.\n");
                    break;
                case IMAGE_STICHING_COMMAND_RUN:
#if !CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
                    frame_id = 0;
                    for(i = 0; i < CONFIG_APP_IMAGE_STITCHING_HIGH_RES_FRAME; i++) {
#else
                    while(1) {
#endif
#if CONFIG_APP_UC_PROFILING_INFO
                        total_time = xTaskGetTickCount();
                        capture_time = xTaskGetTickCount();
#endif
                        image_proc_trigger_capture(handle_rx); // Image PROC
                        if (xSemaphoreTake(g_imgproc_irq_mutex, CONFIG_APP_MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != pdPASS)	// Wait until camera frame is ready
                        {
                            LOG_ERROR(LOG_MOD_GENERIC, "IMGPROC EOF IS STUCK\r\n");									// MIPI CSI error, reset the EVB to recover
                            continue;
                        }
#if CONFIG_APP_UC_PROFILING_INFO
                        img_proc_time = xTaskGetTickCount() - img_proc_time;
                        LOG_DEBUG(LOG_MOD_GENERIC, "----- img_proc_time : %d msec\n", img_proc_time);
#endif
                        ++frame_id;
                        LOG_DEBUG(LOG_MOD_GENERIC, "Got ImgProc Interrupt frame location:%x\r, frame_id : %d\n", image, frame_id);
                        cache_invalidate_addr(CACHE_TYPE_DATA, (void *)image, IMAGE_FRAME_SIZE_HD);
                        memset((void*)raw_lpsense_frame, 0, CONFIG_APP_LP_MEM_SIZE);

                        int quadWidth = IMAGE_FRAME_WIDTH_HD / 2;
                        int quadHeight = IMAGE_FRAME_HEIGHT_HD / 2;
                        int srcIndex, dstIndex;
                        int even_offset = 0;
                        int odd_offset = quadWidth;
                        int offset = quadWidth;

                        /* Copy first quarter of raw image to lpsense */
                        for (int k = 0 ; k < 4 ; ++k) {
                            /* First quarter (Top-Left):
                            No horizontal or vertical offset needed, so the offset is 0. */
                            if (k == 0) {
                                offset = 0;
                            }
                            /* Third quarter (Bottom-Left):
                            The vertical offset is calculated as quadWidth * FRAME_HEIGHT (total number of pixels in the upper half of the frame). */
                            else if (k % 2 == 0) {
                                even_offset = quadWidth * IMAGE_FRAME_HEIGHT_HD;
                                offset = even_offset;
                            }
                            /* Second quarter (Top-Right) and Fourth quarter (Bottom-Right):
                            Second quarter has a horizontal offset (quadWidth), while the Fourth quarter has both vertical and horizontal offsets. */
                            else {
                                offset = odd_offset + even_offset;
                            }

                            /* Copy first quarter of raw image to lpsense */
#if CONFIG_APP_UC_PROFILING_INFO
                            cpy_time = xTaskGetTickCount();
#endif
                            for (int i = 0; i < quadHeight; ++i) {
                                for (int j = 0; j < quadWidth; ++j) {
                                    srcIndex = ((i * IMAGE_FRAME_WIDTH_HD + j))+offset;
                                    dstIndex = (i * quadWidth + j);
                                    raw_lpsense_frame[dstIndex] = image[srcIndex];
                                }
                            }
#if CONFIG_APP_UC_PROFILING_INFO
                            cpy_time = xTaskGetTickCount() - cpy_time;
                            encode_time = xTaskGetTickCount();
#endif
                            /* Initiate FMOUT-> JPEG transfer */
                            hal_sense_fmout_retrigger();
                            if (xSemaphoreTake(g_lpsense_irq_mutex, CONFIG_APP_MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != pdPASS)	// Wait until camera frame is ready
                            {
                                LOG_ERROR(LOG_MOD_GENERIC, "LPSENSE EOF IS STUCK\r\n");									// MIPI CSI error, reset the EVB to recover
                                continue;
                            }
                            LOG_DEBUG(LOG_MOD_GENERIC, "Got lpsense Interrupt for %d quarter. jpeg frame addr:%x\r\n", k+1 ,jpeg_lpsense_frame);
#if CONFIG_MODULE_USB_ENABLED
                            if (usb_cdc_is_online(p_cdc_dev)) {
                                LOG_DEBUG(LOG_MOD_GENERIC, " Sending 960x540 jpeg capture for the %d quarter of 2k via cdc port\n",k+1);
                                usb_send_image(p_cdc_dev, jpeg_lpsense_frame);
                            } else {
                                LOG_ERROR(LOG_MOD_GENERIC, " USB CDC Device is offline\n");
                            }
#endif
#if CONFIG_APP_UC_PROFILING_INFO
                            //TODO: Stitching logic and sending remaining quarters
                            LOG_DEBUG(LOG_MOD_GENERIC, "----- Memcopy time: %d msec\n", cpy_time);
                            LOG_DEBUG(LOG_MOD_GENERIC, "----- Encoding time: %d msec\n", encode_time);
#endif
                        }
                        cache_clean_addr(image, IMAGE_FRAME_SIZE_HD);
#if CONFIG_APP_UC_PROFILING_INFO
                        total_time = xTaskGetTickCount() - total_time;
                        LOG_DEBUG(LOG_MOD_GENERIC, "----- Frame capture time: %d msec\n", capture_time);
                        LOG_DEBUG(LOG_MOD_GENERIC, "----- Total time: %d msec\n", total_time);
                        LOG_DEBUG(LOG_MOD_GENERIC,"Frame id : %d\n", frame_id);
#endif
#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
                        resize_inplace(image, CONFIG_APP_IMAGE_STITCHING_INPUT_WIDTH, CONFIG_APP_IMAGE_STITCHING_INPUT_HEIGHT, CONFIG_APP_IMAGE_STITCHING_OUTPUT_WIDTH, CONFIG_APP_IMAGE_STITCHING_OUTPUT_HEIGHT);
                        demosaic(image, rgb, FAST_DEMOSAIC);

                        infer_setup();

                        infer_run(rgb, NULL);								// Run inference on the new frame received

                        get_model_output_params();
                        post_process(&g_input_matrix, &g_output_matrix);

                        motion_detector_filter(motion_detection_enable, &g_output_matrix);

                        // Track each detected object and keep its detection (even when score gets a little bit lower than confidence threshold)
                        trackers_update(g_output_matrix.p_array, g_output_matrix.rows, g_output_matrix.cols, conf_thresh_size, CONF_BOX_AREA, conf_thresh);

                        num_of_detections = (g_enable_module ? trackers_get_number_of_active_trackers(g_active_trackers) : g_output_matrix.rows);
                        LOG_DEBUG(LOG_MOD_GENERIC, "UC image stitching - [Frame %d]: %d detections found.\n", frame_id, num_of_detections);
                        if(num_of_detections > 0) {
                            continue;
                        } else {
                            LOG_DEBUG(LOG_MOD_GENERIC, " No detections found in image stitching, Going into Hibernation\n");
                            break;
                        }
                    }
#endif // CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
#if !CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
                        if ( frame_id == CONFIG_APP_IMAGE_STITCHING_HIGH_RES_FRAME ) {
                            LOG_INFO(LOG_MOD_GENERIC, " Sent %d FHD Frame. Going into Hibernation\n", CONFIG_APP_IMAGE_STITCHING_HIGH_RES_FRAME);
#endif
                            hal_sense_df_uninit();
                            uc_jpeg_preroll_config_programmer();
                            uc_image_preroll_switch_gear();
#if !CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
                        }
#endif
                    }
#if !CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
            }
#endif
        }
    }
}

int32_t uc_image_stitching_create()
{
    frame_id = 0;
#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
    motion_detection_enable = DISABLED;
    bayer_patern_type = INPUT_BGGR;
#endif
    LOG_DEBUG(LOG_MOD_GENERIC, "uc_image_stitching_create >>> \n");

    if (fe_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Image Stitching Task was already created.\n");
        return HOST_API_RC_OK;
    }

#if CONFIG_APP_IMAGE_STITCHING_FHD_INFERENCE
    demosaic_bayer_init();
    trackers_init();
    motion_detector_init(ENABLED);
    post_process_init();
    g_output_matrix.p_array = (float*)malloc(/*column*/(DETECTION_COLS + KPTS_NUM) * /*rows*/MAX_DETECTION * sizeof(float));
#endif

    if (fe_message_queue == NULL) {
        fe_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(fe_message_queue);
    }

    fe_handle = xTaskCreateStatic(fe_task,                          // Task function
                                 "Image Stiching - HD Capture",  // Task name (for debugging)
                                 DEFAULT_STACK_DEPTH,               // Stack depth (in words)
                                 NULL,                              // Task parameter
                                 UC_MANAGER_TASK_PRIORITY,          // Task priority
                                 xStackFE,                          // Stack buffer
                                 &xTaskBufferFE                     // Task control block (TCB)
                                );

    uc_message_t message;
    message.command = IMAGE_STICHING_COMMAND_CONFIG;

    if (fe_handle) {
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        } else {
            return UC_MANAGER_RC_OK;
        }
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: xTaskCreateStatic failed.\n", __func__);
        return UC_MANAGER_RC_ERROR;
    }
}

#endif	// CONFIG_MODULE_JPEG_ENCODER_ENABLED