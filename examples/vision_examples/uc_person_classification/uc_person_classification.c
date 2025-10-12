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
 * \file uc_person_classification.c
 *
 * \brief This file contains all use-case Classification tasks (FE, NN, PP)
 */

/* ****************************** Include files ********************************* */

#include "aon.h"
#include "service_uc_manager.h"
#include "infer.hpp"
#include "imgproc_wrapper.h"
#include "input_image.h"
#include "pinmux.h"
#include "io_expander.h"
#include "cache.h"
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#include "img_sensor_common.h"
#endif
#include <semphr.h>
#include "usb_cdc.h"
#include "usb.h"
#include "syna_system_init.h"
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif
#if CONFIG_MODULE_LP_SENSE_ENABLED
#include "programmer_sense.h"
#endif
#include "demosaic.h"
#include "pre_process.h"
#include "dev_common.h"
#include "uc_person_classification.h"

/* **************************** Macro definitions ******************************* */

#define DEFAULT_TASK_PRIORITY						         (tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY						 (tskIDLE_PRIORITY + 2)
#define DEFAULT_STACK_DEPTH							 (8 * configMINIMAL_STACK_SIZE)
#define RESPONSE_READY_TIMEOUT							 100
#define MAX_QUEUE_MESSAGES 							 4

#define USB_CDC_PORT							         1
#define MIPI_CSI_TIMEOUT           					         2000

#define NUM_CLASSES                                                              2
#define META_DATA_LENGTH                                                         100
#define MAX_CLASS_NAME_LENGTH                                                    50

/* UC flow Task Commands */
                                                                  
#define UC_PERSON_CLASSIFICATION_COMMAND_KILL			                 0
#define UC_PERSON_CLASSIFICATION_COMMAND_RUN			                 1

/* Control Task Commands */
#define UC_PERSON_CLASSIFICATION_COMMAND_KILL					 0
#define UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_EXPOSURE			 1
#define UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_GAIN			 2
#define UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP	         3
#define UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_FLIP			 4

#if (CONFIG_MODULE_LP_SENSE_ENABLED && !CONFIG_MODULE_M4_ACTIVATED)
#define IMAGE_SENSE_ENABLED							 1	/* 0: Image Proc, 1: LP Sense */
#else
#define HIGH_FPS_OV02C210_IMAGE_PROC						 1
#endif
#if CONFIG_UC_AUTO_RUN
#define USB_CONNECT_TIMEOUT                         10000
#endif

/* *************************** Variable Definitions ***************************** */

extern uint8_t tensor_arena[];

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED

#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
#include "memory_if_sense.h"
#include "sense_data_flow.h"
uint8_t *image_frame = (uint8_t *) (LPS_MEM_BASE_ADDRESS + 0x1000);
#else
#if defined(__ARMCC_VERSION)
static uint8_t image_frame[IMAGE_FRAME_SIZE] __attribute__((section(".bss.NoInit.imgproc_frame_dest"))); /* Raw image */
#else
static uint8_t image_frame[IMAGE_FRAME_SIZE] SRAM_DATA_ATTRIBUTE; /* Raw image */
#endif
#endif

#endif	/* CONFIG_MODULE_IMAGE_SENSOR_ENABLED */

static int8_t *rgb = NULL;	
static StackType_t  xStackFE[DEFAULT_STACK_DEPTH];
static StackType_t  xStackNN[DEFAULT_STACK_DEPTH];
static StackType_t  xStackPP[DEFAULT_STACK_DEPTH];
static StackType_t  xStackControl[DEFAULT_STACK_DEPTH];
static StackType_t  xStackAutonrun[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferFE;
static StaticTask_t xTaskBufferNN;
static StaticTask_t xTaskBufferPP;
static StaticTask_t xTaskBufferControl;
static StaticTask_t xTaskBufferAutorun;
static TaskHandle_t fe_handle;
static TaskHandle_t nn_handle;
static TaskHandle_t pp_handle;
static TaskHandle_t control_handle;
static QueueHandle_t fe_message_queue = NULL;
static QueueHandle_t nn_message_queue = NULL;
static QueueHandle_t pp_message_queue = NULL;
static QueueHandle_t control_message_queue = NULL;

/**
 * \brief Pointer to all tensor parameters used globally
 */
extern tens_params_t* g_all_tens_params;

/**
 * \brief Pointer to tensor parameters specific to classification
 */
tens_params_t *g_class_params;

int bayer_patern_type;
static int usecase_id = 1;
float class_prob[NUM_CLASSES];

static SemaphoreHandle_t g_irq_mutex;
static StaticSemaphore_t g_irq_mutex_buf;
#if CONFIG_UC_AUTO_RUN
static SemaphoreHandle_t g_cdc_1_irq_mutex;
static StaticSemaphore_t g_cdc_1_irq_mutex_buf;
#endif
static uint8_t handle_rx;
static int frame_id;
#if UC_PROFILING_INFO
static TickType_t capture_time;
#endif

/* **************************** Function definitions **************************** */

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED

#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)

static void eof_interrupt_cb(uint32_t status);
static uint32_t g_cb_handler_lps_status = 0;	/* lp sense status */
static uint32_t g_cb_handler_dma_status = 0;    /*  dma status */
static uint32_t g_cb_handler_fvf_status1 = 0;   /*  fvf status */

/**
 * \brief Callback handler for LP Sense data flow
 *
 * Updates global status variables and triggers EOF interrupt callback.
 *
 * \param status         LP Sense status
 * \param lps_dma_status LP Sense DMA status (currently unused)
 * \param dma_status     General DMA status
 * \param fvf_status1    Frame validation status
 * 
 * \return None
 */
static void lp_sense_df_cb_handler(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{

    g_cb_handler_lps_status |= status;
    g_cb_handler_dma_status |= dma_status;
    g_cb_handler_fvf_status1 |= fvf_status1;
    eof_interrupt_cb(status);
}

/**
 * \brief Initialize and configure LP Sense data flow from CSI Host RX
 *
 * This function sets up the LP Sense data flow using CSI Host RX, including memory layout,
 * CSI parameters, and sense configurations. It handles wake-up causes and optionally initializes
 * CDM thresholds on cold boot.
 *
 * \param ready_cb Callback function for frame ready event
 * 
 * \return 0 on success, -1 on failure
 */
static int32_t lp_sense_hostrx_to_sense_df(frame_ready_cb_f ready_cb)
{
    uint32_t wake_cause;
    uint32_t programmer_size;

    /* Read wake cause */
    aon_main_sm_get_wake_cause(&wake_cause);
    /* Initialize Data flow */
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if( hal_sense_df_init(mode) != HAL_STATUS_OK) {
        return -1;
    }

    /* Get Programmer size; */
    programmer_size = lp_sense_programmer_size() * 8;
    LOG_DEBUG(LOG_MOD_GENERIC, "lp_sense_hostrx_to_sense_df() Programmer size=0x%x\n",programmer_size);

    LOG_DEBUG(LOG_MOD_LP_SENSE, "CSI HOST RX to LP Sense start FMIN<0x%x> FMINEND<<0x%x>>\n", LPS_MEM_BASE_ADDRESS,
        (LPS_MEM_BASE_ADDRESS + IMAGE_FRAME_SIZE));

    /* Configure Data flow, one shot */
    st_lp_sense_df_csihost_mem df_csi_sense;
    df_csi_sense.frame_width  = IMAGE_WIDTH; 
    df_csi_sense.frame_height  = IMAGE_HEIGHT;
    df_csi_sense.is_single_shot = LP_SENSE_ENABLE; 

    /* FMIN1 */
    df_csi_sense.num_of_fmin_sub_buff = 1; 		
    df_csi_sense.fmin1_b0_offset_in_bytes = 0x1000;	/* Start from after the programmer */
    df_csi_sense.fmin1_b1_offset_in_bytes = 0;  	/* not used in this scenario */
    df_csi_sense.fmin1_b2_offset_in_bytes = 0;  	/* not used in this scenario */

    /* /< LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR */
    df_csi_sense.fmin1_sub_buf_offset_adr = (IMAGE_FRAME_SIZE * 2);
    df_csi_sense.sense_callback = lp_sense_df_cb_handler;

    /* DMA */
    df_csi_sense.use_dma = false;
    df_csi_sense.use_programmer = false;

    /* CSI HOST  */
    df_csi_sense.csi_host_config.csi_id	 = LP_SENSE_CSI_RX1 ;					
    df_csi_sense.csi_host_config.timing = 0;
    df_csi_sense.csi_host_config.interface = 1;

    df_csi_sense.csi_host_config.virt_ch = 0;
    df_csi_sense.csi_host_config.auto_flush = 1;
    df_csi_sense.csi_host_config.lanes = 1;
    df_csi_sense.csi_host_config.dphy_freq = 160000;
    df_csi_sense.csi_host_config.code =  0; /* COLOR_FMT_BAYER8; */
    

    if(wake_cause == 0) { /* Power up, not from HBM */
        /* initialize with defaults */
        uint8_t *p_cdm_threshold;
        uint32_t i;

        p_cdm_threshold= (uint8_t*)(LPS_MEM_BLOCK_3_ADDRESS);

        for(i=0; i < (df_csi_sense.frame_width * df_csi_sense.frame_height); i++) {
            /* low threshold */
            *p_cdm_threshold = 0xA;
            p_cdm_threshold++;

            /* high threshold */
            *p_cdm_threshold = 0XF5;
            p_cdm_threshold++;
        }
        LOG_DEBUG(LOG_MOD_GENERIC, "lp_sense_hostrx_to_sense_df() Power up, not from HBM %d\n", wake_cause);
    }

    if(hal_sense_csihost_sense_dfconfig(&df_csi_sense) != HAL_STATUS_OK) {
        return -1;
    }

    return 0;
}
#else
/**
 * \brief Configure and start image capture from CSI to memory.
 *
 * Initializes image processing parameters and triggers frame capture
 * using the specified image sensor and callback handler.
 *
 * \param handle_rx Pointer to handle used for image processing path.
 * \param ready_cb Callback function triggered when the frame is ready.
 *
 * \return 0 on success, -1 on failure.
 */
static uint32_t image_process_config_start_receive(uint8_t *handle_rx, frame_ready_cb_f ready_cb)
{
    image_proc_configure_t config_rx;
    int image_frame_size = IMAGE_WIDTH * IMAGE_HEIGHT;

    memset(&config_rx, 0, sizeof(config_rx));

    /* ----- IMGP SET PARAM ----- */
    config_rx.image_prop.timing = 0;        /* 0: camera timing, 1: controller timing */
    config_rx.image_prop.interface = 0;     /* 0: 48-bit interface, 1: 16-bit interface */
    config_rx.image_prop.virt_ch = 0;       /* virtual channel - 3 */
    config_rx.image_prop.auto_flush = 1;    /* auto flush */

#if CONFIG_SENSOR_OV5647
    /* IMGP SETINFO OV05647_Sensor_480x270 */
    config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
    config_rx.image_prop.width = IMAGE_WIDTH;
    config_rx.image_prop.height = IMAGE_HEIGHT;
    config_rx.image_prop.lanes = 2;
    config_rx.image_prop.dphy_freq = 280000;
#elif CONFIG_SENSOR_OV02C
    #if HIGH_FPS_OV02C210_IMAGE_PROC
        /* IMGP SETINFO OV02C_Sensor_480x270 */
        config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
        config_rx.image_prop.width = IMAGE_WIDTH;
        config_rx.image_prop.height = IMAGE_HEIGHT;
        config_rx.image_prop.lanes = 1;
        config_rx.image_prop.dphy_freq = 1500000;
    #else /* LOW_FPS_OV02C2_IMAGE_PROC */
        /* IMGP SETINFO OV02C_Sensor_480x270 */
        config_rx.image_prop.fmt = COLOR_FMT_BAYER8;
        config_rx.image_prop.width = IMAGE_WIDTH;
        config_rx.image_prop.height = IMAGE_HEIGHT;
        config_rx.image_prop.lanes = 1;
        config_rx.image_prop.dphy_freq = 160000;
    #endif /* HIGH_FPS_OV02C210_IMAGE_PROC */
#endif /* CONFIG_SENSOR_OV02C */

    /* Configure Capture frame: [skip_frame] [capture_mode] [capture_interval] */
    config_rx.capture_behave.skip_frame_num = 0;
    config_rx.capture_behave.capture_frame_mode = SINGLE_CAPTURE_HW; /* 0: continuous, 1: single_hw, 2: single_sw, 3: Nth_hw, 4: Nth_sw */
    config_rx.capture_behave.capture_frame_interval = 0;
    config_rx.capture_behave.hblank =  0;
    /* -------------------------- */

    /* clear destination buffer */
    memset((void *)image_frame, 0x0, IMAGE_FRAME_SIZE);
    LOG_INFO(LOG_MOD_GENERIC,"size of image %d\n",IMAGE_FRAME_SIZE);

    /* HOST0 to DHUB */
    /* IMGP SETUP_PL 0 1 -- source=0   sink=1 */
    if (image_proc_datapath_select(handle_rx, IMG_PROC_PATH_CSI2HOST0_TO_DH, (uint32_t)image_frame, image_frame_size, &config_rx ) != IMAGE_PROC_RC_OK) {
        return -1;
    }
    /* IMGP START */
    if(image_proc_start_capture(*handle_rx, ready_cb) != IMAGE_PROC_RC_OK) {
        return -1;
    }

    return 0;
}
#endif /* IMAGE_SENSE_ENABLED */
#endif

#if CONFIG_UC_AUTO_RUN
static void usb_cdc_1_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id,
                                    void* event_data)
{
    if(event_base == USB_CDC_1_EVENTS) {
        usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

        switch (event_id) {
            case USB_CDC_CONNECTED_EVENT:
			    LOG_INFO(LOG_MOD_USB, "UC PERSON CLASSIFICATION: CDC CONNECTED\n");
			    xSemaphoreGive(g_cdc_1_irq_mutex);
			    break;
            case USB_CDC_DISCONNECTED_EVENT:
			    LOG_INFO(LOG_MOD_USB, "UC PERSON CLASSIFICATION:CDC DISCONNECTED\n");
			    break;
            case USB_CDC_LINE_STATE_EVENT:
			    LOG_INFO(LOG_MOD_USB, "UC PERSON CLASSIFICATION: CDC LINE STATE: dtr: %u, rts: %u\n", \
                        data->line_state.dtr, data->line_state.rts);
                break;
            case USB_CDC_LINE_CODING_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC PERSON CLASSIFICATION: CDC LINE CODING: bit_rate: %u,      \
                        data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, \
                        data->line_coding.data_bits, data->line_coding.stop_bits,
                        data->line_coding.parity);
                break;
            default:
                break;
        }
    }
}
#endif

/**
 * \brief End-of-frame interrupt callback.
 *
 * Releases the IRQ semaphore depending on context (ISR or task) and
 * optionally logs capture time if profiling is enabled.
 *
 * \param status Status code of the interrupt.
 *
 * \return None.
 */
static void eof_interrupt_cb(uint32_t status)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(xPortIsInsideInterrupt()) {
	xSemaphoreGiveFromISR(g_irq_mutex, &xHigherPriorityTaskWoken);
    } else {
	xSemaphoreGive(g_irq_mutex);
    }
#if UC_PROFILING_INFO
    capture_time = xTaskGetTickCount() - capture_time;
#endif
}

/**
 * \brief Sends grayscale image data over USB CDC.
 *
 * Sends a fixed magic header, image dimensions, and pixel data to the USB CDC device.
 * Handles alignment requirements if image sensing is enabled.
 *
 * \param p_cdc_dev Pointer to the USB CDC device instance.
 * \param image     Pointer to the image buffer (grayscale, uint8_t).
 *
 * \return None.
 */
static void usb_send_image(usb_cdc * p_cdc_dev, uint8_t image[])
{
    uint32_t image_w, image_h, frame_size, sizes;
    size_t sent;

    image_w = MODEL_INPUT_WIDTH;
    image_h = MODEL_INPUT_HEIGHT;
    frame_size = image_w * image_h;

    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
    {
        /**
        * Read from LP Sense must be aligned to 64 bit
        */
        uint8_t sense_temp[8]; /* 64 bit for a line */
        sent = 0;
        for(int inx = 0; inx < (image_w * image_h); inx += 8) {
            memcpy((void *)sense_temp, (void *)&(image[inx]), 8);
            sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
        }
    }
#else
    sent = usb_cdc_write_bytes(p_cdc_dev, image, image_w * image_h);
#endif

    if (sent != frame_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "Send size mismatch %ul bytes instead of %ul\n", sent, frame_size);
    }
}

/**
 * \brief Retrieves and dequantizes the class score from the model output.
 *
 * This function reads the quantized value at the given index from the output buffer,
 * dequantizes it using the offset and scale from the provided parameters, and stores
 * the resulting floating-point value in cls.
 *
 * \param params Pointer to the structure containing output data, offset, and scale.
 * \param index Index in the output buffer to read the quantized class value.
 * \param cls Pointer to a float where the dequantized class score will be stored.
 *
 * \return Always returns 0.
 */
static int32_t get_cls(tens_params_t *params, int index, float *cls)
{
    if (!params || !cls || !params->output) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_cls(): Null pointer received.\n");
        return -1;
    }

    if (index < 0 || index >= params->dim[1]) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_cls(): Index %d out of bounds (max %d).\n", index, params->dim[1] - 1);
        return -1;
    }

    int8_t *data = params->output;
    *cls = ((float)data[index] - params->offset) * params->scale;
    return 0;
}

/**
 * \brief Performs post-processing for person classification.
 *
 * Extracts class probabilities from the output tensor and compares
 * the "person" and "not a person" scores. Determines if a person is
 * detected based on which probability is higher.
 *
 * \param None
 *
 * \return 1 if a person is detected, otherwise 0.
 */
static int32_t person_classification_post_process()
{
    if (!g_all_tens_params) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process(): g_all_tens_params is NULL.\n");
        return -1;
    }

    g_class_params = &g_all_tens_params[0];

    if (!g_class_params || !g_class_params->output) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process(): Invalid tensor parameters.\n");
        return -1;
    }

    int num_class = g_class_params->dim[1];

    if (num_class < NUM_CLASSES) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process(): num_class (%d) less than required.\n", num_class);
        return -1;
    }

#if UC_PROFILING_INFO
    LOG_DEBUG(LOG_MOD_GENERIC, "----- Number of classes - post_process : %d\n", num_class);
#endif

    for (int k = 0; k < num_class; k++) {
        if (get_cls(g_class_params, k, &class_prob[k]) != 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process(): get_cls() failed at index %d.\n", k);
            return -1;
        }
    }

#if UC_PROFILING_INFO
    LOG_DEBUG(LOG_MOD_GENERIC, "----- Probability of not a person and person: %.3f, %.3f\n",
        class_prob[0], class_prob[1]);
#endif

    return (class_prob[1] > class_prob[0]) ? 1 : 0;
}

/**
 * \brief Sends classification result metadata over USB CDC.
 *
 * Constructs metadata indicating whether a person was detected or not,
 * then sends the metadata string to the USB CDC device using the required format.
 *
 * \param num_of_detections
 *
 * \return None.
 */
static void application_post_process(int num_of_detections)
{
    char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    char metadata[META_DATA_LENGTH] = {0};  // assuming META_DATA_LENGTH is already defined properly
    usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
    char class_name[MAX_CLASS_NAME_LENGTH];

    if (num_of_detections == 1) {
        strcpy(class_name, "Person");
        snprintf(metadata, sizeof(metadata),"[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s] ",
            frame_id, 0.0, 0.0, 0.0, 0.0, class_prob[1], 0, usecase_id, class_name);
    } else {
        strcpy(class_name, "Not a Person");
        snprintf(metadata, sizeof(metadata),"[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s] ",
            frame_id, 0.0, 0.0, 0.0, 0.0, class_prob[0], 0, usecase_id, class_name);
    }

    usb_cdc_write_string(p_cdc_dev, "BoundingBox ");
    usb_cdc_write_string(p_cdc_dev, metadata);
    usb_cdc_write_string(p_cdc_dev, "END");	
}


/**
 * \brief  Executes feature extraction to create the model's input
 *
 * \param None
 * 
 * \return None
 */
static void fe_task()
{
    int first_frame = 1;
    uc_message_t message;
    usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
#if CONFIG_WQVGA_MODEL
    in_out_sizes_t crop_size = {.input_width = IMAGE_WIDTH, .input_height = IMAGE_HEIGHT,
        .output_width = MODEL_INPUT_WIDTH , .output_height = MODEL_INPUT_HEIGHT};
#elif CONFIG_VGA_MODEL
    in_out_sizes_t crop_size = {.input_width = CAPTURE_FRAME_WIDTH, .input_height = IMAGE_HEIGHT,
        .output_width = MODEL_INPUT_WIDTH , .output_height = MODEL_INPUT_HEIGHT};
#endif


#if UC_PROFILING_INFO
    TickType_t fe_time, demosaic_time, image_send_time, crop_time, uc_flow_time;
#endif

    while (1) {
        if (xQueueReceive(fe_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a new frame */
            switch (message.command) {
                case UC_PERSON_CLASSIFICATION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person classification - FE task\n");
                    fe_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_CLASSIFICATION_COMMAND_RUN:
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (first_frame) {
                        cache_clean_addr((void *)&image_frame, sizeof(image_frame));
                        /* Capture first camera frame */
#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
                        hal_sense_df_start(); /* LP Sense start */
#else
                        image_proc_trigger_capture(handle_rx); /* Image PROC */
#endif
                        first_frame = 0;
                    }

                    if (xSemaphoreTake(g_irq_mutex, MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != pdPASS) { /* Wait until camera frame is ready */
                        LOG_ERROR(LOG_MOD_GENERIC, "EOF IS STUCK\r\n"); /* MIPI CSI error, reset the EVB to recover */
                        continue;
                    }

#if UC_PROFILING_INFO
                    uc_flow_time = xTaskGetTickCount() - uc_flow_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Total use case flow time: %d msec\n", uc_flow_time);
                    uc_flow_time = xTaskGetTickCount();
                    LOG_INFO(LOG_MOD_GENERIC, "Profiling information:\n");
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Frame capture time: %d msec\n", capture_time);
                    crop_time = xTaskGetTickCount();
                    fe_time = xTaskGetTickCount();
#endif
                    cache_clean_addr((void *)&image_frame, sizeof(image_frame));
                    cache_invalidate_addr(CACHE_TYPE_DATA, (void *)&image_frame, sizeof(image_frame));
                    image_crop(crop_size, image_frame);
#if UC_PROFILING_INFO
                    crop_time = xTaskGetTickCount() - crop_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Crop time: %d msec\n", crop_time);
                    image_send_time = xTaskGetTickCount();
#endif
                    if (usb_cdc_is_online(p_cdc_dev)) {
                        usb_send_image(p_cdc_dev, image_frame);	/* image frame should be sent to host before padding */
                    }
#if UC_PROFILING_INFO
                    image_send_time = xTaskGetTickCount() - image_send_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- USB Image send time: %d msec\n", image_send_time);
#endif
                    int rgb_size = 0;
                    rgb = infer_init(&rgb_size);
                    LOG_INFO(LOG_MOD_GENERIC,"Address for rgb_data:%p\n",(void *)rgb);
#if UC_PROFILING_INFO
                    demosaic_time = xTaskGetTickCount();
#endif 
                    demosaic(image_frame, rgb, FAST_DEMOSAIC);
                    cache_clean_addr((void *)&rgb, (MODEL_INPUT_WIDTH*MODEL_INPUT_HEIGHT*3));

#if UC_PROFILING_INFO
                    demosaic_time = xTaskGetTickCount() - demosaic_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Demosaic time: %d msec\n", demosaic_time);
#endif
#if UC_PROFILING_INFO
                    fe_time = xTaskGetTickCount() - fe_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Total Pre process time: %d msec\n", fe_time);
#endif /* UC_PROFILING_INFO */

#if UC_PROFILING_INFO
                    capture_time = xTaskGetTickCount();
#endif
#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
                    hal_sense_one_shot_retrigger();
#else
                    image_proc_trigger_capture(handle_rx); /* Image PROC */
#endif

#elif !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (usb_cdc_is_online(p_cdc_dev)) {
                        usb_send_image(p_cdc_dev, static_image);
                    }
                    int rgb_size = 0;
                    rgb = infer_init(&rgb_size);
                    LOG_INFO(LOG_MOD_GENERIC,"Address for rgb_data:%p\n",(void *)rgb);
                    demosaic(static_image, rgb, FAST_DEMOSAIC);
#endif
                    message.command = UC_PERSON_CLASSIFICATION_COMMAND_RUN;
                    if (xQueueSend(nn_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) { /* Run Neural Network task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - FE: xQueueSend() failed, reached timeout.\n");
                        return;
                    } 
                    break;
                default:
                    break;
            }
        }
    }
}


/**
 * \brief  Executes neural network to create the model's output for post processing
 *
 * \param None
 * 
 * \return None
 */
static void nn_task()
{
    uc_message_t message;

#if UC_PROFILING_INFO
    TickType_t nn_time;
#endif

    /*  Create infer task and all other required infrastructure + uNPU initialization */
    if(infer_setup() != INFER_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - infer_setup failed\n");
        return;
    }

    while (1) {
        if (xQueueReceive(nn_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a new model input */
            switch (message.command) {
                case UC_PERSON_CLASSIFICATION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person classification - NN task\n");
                    nn_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_CLASSIFICATION_COMMAND_RUN:
#if UC_PROFILING_INFO
                    nn_time = xTaskGetTickCount();
#endif  /* UC_PROFILING_INFO */
                    if(infer_run(rgb, NULL) != INFER_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - infer_run failed\n");
                        return;
                    }			
#if UC_PROFILING_INFO
                    nn_time = xTaskGetTickCount() - nn_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Total Inference time: %d msec\n", nn_time);
#endif

                    message.command = UC_PERSON_CLASSIFICATION_COMMAND_RUN;
                    if (xQueueSend(pp_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {		/* Run Post Process task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - NN: xQueueSend() failed, reached timeout.\n");
                        return;
                    }
                    break;
                default:
                    break;
            }
        }
    }
}


/**
 * \brief  Executes post processing to determine if there is detection
 *
 * \param None
 * 
 * \return None
 */
static void pp_task()
{
    uc_message_t message;
    int num_of_detections;
#if UC_PROFILING_INFO
    TickType_t pp_time;
#endif

    while (1) {
        if (xQueueReceive(pp_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a new model output */
            switch (message.command) {
                case UC_PERSON_CLASSIFICATION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person classification - PP task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    pp_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_CLASSIFICATION_COMMAND_RUN:
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount();
#endif
                    num_of_detections = person_classification_post_process();
                    application_post_process(num_of_detections);
                    ++frame_id;
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount() - pp_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Post process time: %d msec\n", pp_time);
#endif

#if !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                break;
#endif

                    message.command = UC_PERSON_CLASSIFICATION_COMMAND_RUN;
                    if (xQueueSend(fe_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {		/* Run Feature Extraction task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - NN: xQueueSend() failed, reached timeout.\n");
                        return;
                    }
                    break;
                default:
                    break;
            }
        }
    }
}


/**
 * \brief  Controls use case configurations by runtime command from host
 *
 * \param None
 * 
 * \return None
 */
static void control_task()
{
    uc_message_t message;
    uint8_t enable_disable;
    int error_detected = 0;
    int flip_value = 0, flipped = 0;

    while (1) {
        if (xQueueReceive(control_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a runtime user command */
            switch (message.command) {
                case UC_PERSON_CLASSIFICATION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person classification - Control task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    control_handle = NULL;
                    vTaskDelete(0);
                    return;
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                case UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_EXPOSURE: /* Change camera exposure */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, OV5647_DEFAULT_VALUE_CAMERA_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Default camera exposure was restored.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, message.data[0]) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Camera exposure was set to %d.\n", message.data[0]);
                        }
                    }
                    break;

                case UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_GAIN: /* Change camera gain */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, OV5647_DEFAULT_VALUE_CAMERA_GAIN) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Default camera gain was restored.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_MSB, ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >> OV5647_CAMERA_GAIN_MSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Camera gain MSb was set to %d.\n", ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >> OV5647_CAMERA_GAIN_MSB_SHIFT));
                        }
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) << OV5647_CAMERA_GAIN_LSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Camera gain LSb was set to %d.\n", ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) << OV5647_CAMERA_GAIN_LSB_SHIFT));
                        }
                    }
                    break;

                case UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP: /* Enable / Disable auto camera gain & exposure */
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    error_detected = 0;	
                    if (enable_disable == 0) {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE, OV5647_DISABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            error_detected = 1;
                        }
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_MSB_GAIN, OV5647_CAMERA_BASE_VALUE_GAIN) != SENSOR_SUCCESS) {
                            error_detected = 1;
                        }
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_MSB_EXPOSURE, OV5647_CAMERA_BASE_VALUE_EXPOSURE) != SENSOR_SUCCESS) {
                            error_detected = 1;
                        }

                        if (error_detected) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Disable auto camera gain & exposure.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE, OV5647_ENABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Enable auto camera gain & exposure.\n");
                        }
                    }
                    break;

                case UC_PERSON_CLASSIFICATION_COMMAND_CONFIG_CAMERA_FLIP: /* Flip camera image */
                    flip_value = (flipped ? OV5647_DISABLE_FLIP : OV5647_ENABLE_FLIP);
                    flipped = !flipped;
                    if(flipped) {
                        bayer_patern_type = INPUT_GRBG; /* Change input pattern for demosaic */
                    } else {
                        bayer_patern_type = INPUT_BGGR;
                    }
                    LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Camera image was flipped.\n");
                    break;
#endif
                default:
                    break;
            }
        }
    }
}


/**
 * \brief Create use case Person classification data flow by configuring the required hardware 
 *        and connecting tasks via queues (FE --> NN --> PP)
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_create()
{
    uint32_t wake_cause;
    uint32_t rc;
    frame_id = 0;
#if CONFIG_UC_AUTO_RUN
    usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
#endif
    if (fe_handle && nn_handle && pp_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Person classification was created already.\n");
        return HOST_API_RC_OK;
    }

    if ((rc = sys_usb_init()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_USB,"sys_usb_init() failed! rc = %d\n",rc);
        return HOST_API_RC_OK;
    }
    usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);
    demosaic_bayer_init();
    g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);
#if CONFIG_UC_AUTO_RUN
    g_cdc_1_irq_mutex = xSemaphoreCreateBinaryStatic(&g_cdc_1_irq_mutex_buf);
#endif

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED

    i2c_expander_configs i2c_exp_cfg={0};
    i2c_exp_cfg.value = 1;
#if CONFIG_BOARD_SR110_RDK
    i2c_exp_cfg.gpio_id = 0;
    i2c_exp_cfg.port = 1;
    i2c_exp_gpio_output_set(&i2c_exp_cfg); /* 3.3v en pin from expander */
    i2c_exp_cfg.gpio_id = 5;
    i2c_exp_gpio_output_set(&i2c_exp_cfg); /* shutdown pin from expander */
#else
    /* Sensor shutdown via expander GPIO */
    i2c_exp_cfg.gpio_id = 0;
    i2c_exp_gpio_output_set(&i2c_exp_cfg);
    i2c_exp_cfg.gpio_id = 1;
    i2c_exp_gpio_output_set(&i2c_exp_cfg);
#endif

/* configure sensors */

#if CONFIG_SENSOR_OV5647
    rc = sensor_init_control(cold_wake_up_reason_e, ov05647_sensor_e); /* High FPS */
#elif CONFIG_SENSOR_OV02C
#if HIGH_FPS_OV02C210_IMAGE_PROC
    LOG_INFO(LOG_MOD_GENERIC,"inside high fps 0v02c10 - ov02c10_4_sensor_e\n");
    rc = sensor_init_control(cold_wake_up_reason_e, ov02c10_4_sensor_e); /* High FPS */
#else
    /* Get the event(s) that caused the Main SM to wake up */
    aon_main_sm_get_wake_cause(&wake_cause);
    if (wake_cause == 0) {
        rc = sensor_init_control(cold_wake_up_reason_e, ov02c10_sensor_e); /* Low FPS */
        LOG_INFO(LOG_MOD_GENERIC,"inside  - ov02c10_sensor_e\n");
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "%s: The sensor is already initialized. (%d)\n",  __func__, wake_cause);
    }
#endif
#endif

    if (rc != SENSOR_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_OK;
    }

    vTaskDelay(100);
    bayer_patern_type = INPUT_BGGR;
    handle_rx = -1;
    LOG_INFO(LOG_MOD_GENERIC, "Start MIPI CSI configuration\n");

#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
    rc = lp_sense_hostrx_to_sense_df(eof_interrupt_cb);
#else
    rc = image_process_config_start_receive(&handle_rx, eof_interrupt_cb);
#endif

    if (rc != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: MIPI CSI configuration failed.\n",  __func__);
        return HOST_API_RC_OK;
    }
    vTaskDelay(1000);
#else
    bayer_patern_type = INPUT_BGGR;
    LOG_WARNING(LOG_MOD_GENERIC, "%s: Sensor was not configured!\n",  __func__);
#endif /* CONFIG_MODULE_IMAGE_SENSOR_ENABLED */

#if CONFIG_UC_AUTO_RUN
	usb_cdc_on_event(p_cdc_dev, usb_cdc_1_event_callback);
    /* Waiting to connect with the USB CDC. Waits until 10 seconds */
    if (xSemaphoreTake(g_cdc_1_irq_mutex, USB_CONNECT_TIMEOUT / portTICK_PERIOD_MS) != pdPASS) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to connect with the USB CDC\r\n");
    }
#endif

    if (fe_message_queue == NULL) {
        fe_message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(fe_message_queue);
    }

    if (nn_message_queue == NULL) {
        nn_message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(nn_message_queue);
    }

    if (pp_message_queue == NULL) {
        pp_message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(pp_message_queue);
    }

    if (control_message_queue == NULL) {
        control_message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(control_message_queue);
    }

    fe_handle = xTaskCreateStatic(
        fe_task,                                         /* Task function */
        "UC Person classification - Feature Extraction", /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackFE,                                        /* Stack buffer */
        &xTaskBufferFE                                   /* Task control block (TCB) */
    );

    nn_handle = xTaskCreateStatic(
        nn_task,                                         /* Task function */
        "UC Person classification - Neural Network",     /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackNN,                                        /* Stack buffer */
        &xTaskBufferNN                                   /* Task control block (TCB) */
    );

    pp_handle = xTaskCreateStatic(
        pp_task,                                         /* Task function */
        "UC Person classification - Post Processing",    /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackPP,                                        /* Stack buffer */
        &xTaskBufferPP                                   /* Task control block (TCB) */
    );

    control_handle = xTaskCreateStatic(
        control_task,                                    /* Task function */
        "UC Person classification - Control",            /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackControl,                                   /* Stack buffer */
        &xTaskBufferControl                              /* Task control block (TCB) */
    );
    
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - use case flow was created.\n");
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification creation Failed.\n");
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * \brief Start running data flow
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_start()
{
    uc_message_t message;
    message.command = UC_PERSON_CLASSIFICATION_COMMAND_RUN;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(fe_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {	/* Start data flow (FE --> NN --> PP) */
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        } else {
            return UC_MANAGER_RC_OK;
        }
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
        return UC_MANAGER_RC_ERROR;
    }
}


/**
 * \brief Stop all tasks associated with person detection
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_stop()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Stop all running tasks.\n");
        vTaskSuspend(fe_handle);
        vTaskSuspend(nn_handle);
        vTaskSuspend(pp_handle);
        return UC_MANAGER_RC_OK;
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case is not available.\n", __func__);
        return UC_MANAGER_RC_ERROR;
    }
}


/**
 * \brief Resume all tasks
 *
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_resume()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Resume all running tasks.\n");
        vTaskResume(fe_handle);
        vTaskResume(nn_handle);
        vTaskResume(pp_handle);
        vTaskResume(control_handle);
        return UC_MANAGER_RC_OK;
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case is not available.\n", __func__);
        return UC_MANAGER_RC_ERROR;
    }
}


/**
 * \brief Kill all tasks
 *
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_kill()
{
    uc_message_t message;
    message.command = UC_PERSON_CLASSIFICATION_COMMAND_KILL;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person classification - Kill all running tasks.\n");

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
        if (image_proc_stop_capture(handle_rx) != IMAGE_PROC_RC_OK) {
            LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");
            return UC_MANAGER_RC_ERROR;
        }
        if (image_proc_datapath_release(handle_rx) != IMAGE_PROC_RC_OK) {
            LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");
            return UC_MANAGER_RC_ERROR;
        }
#endif

        if (xQueueSend(fe_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to FE task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(nn_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to NN task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(pp_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to PP task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(control_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }

        return UC_MANAGER_RC_OK;
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case is not available.\n", __func__);
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * \brief Configure Vision supported parameters
 *
 * Sends a configuration message to the control task if all required task handles are valid.
 *
 * \param message Configuration message containing command and associated data
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_config(uc_message_t message)
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(control_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person classification is not running.\n");
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * \brief Automatically creates and starts the person classification use case.
 *
 * This function initializes the use case by calling the create and start routines
 * and then deletes itself once completed.
 *
 * \param None
 *
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_autorun()
{
    LOG_INFO(LOG_MOD_SYSTEM, "Auto-running UC Person classification usecase\n");

    if (uc_person_classification_create() != UC_MANAGER_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "UC creation failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }

    vTaskDelay(500);

    if (uc_person_classification_start() != UC_MANAGER_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "UC start failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }

    vTaskDelete(0);
    return UC_MANAGER_RC_OK;
}

/**
 * \brief  Auto create and start the usecase person_classification
 *
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_classification_autorun_task()
{
    if(xTaskCreateStatic(
        (void*)uc_person_classification_autorun,   /* Task function */
        "UC Person_classification - Auto run",     /* Task name */
        DEFAULT_STACK_DEPTH,                       /* Stack depth (in words) */
        NULL,                                      /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                  /* Task priority */
        xStackAutonrun,                            /* Stack buffer */
        &xTaskBufferAutorun                        /* Task control block (TCB) */
    ))
    {
        return UC_MANAGER_RC_OK;
    } else {
        return UC_MANAGER_RC_ERROR;
    }
}
