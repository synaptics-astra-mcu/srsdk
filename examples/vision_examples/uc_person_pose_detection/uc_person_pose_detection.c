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
 * \file uc_person_pose_detection.c
 *
 * \brief This file contains all use-case Detection tasks (FE, NN, PP)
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
#include "nms.h"
#include "dev_common.h"
#include "uc_person_pose_detection.h"
#if CONFIG_UC_AUTO_RUN
#define USB_CONNECT_TIMEOUT                         10000
#endif

/* **************************** Macro definitions ******************************* */

#define DEFAULT_TASK_PRIORITY							(tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY						(tskIDLE_PRIORITY + 2)
#define DEFAULT_STACK_DEPTH							(8 * configMINIMAL_STACK_SIZE)
#define RESPONSE_READY_TIMEOUT							100
#define MAX_QUEUE_MESSAGES 							4

#define USB_CDC_PORT								1
#define MIPI_CSI_TIMEOUT           						2000
#define BB_Y_SHIFT           							105
#define MAX_NUM_OF_BOXES                                                        215
#define META_DATA_LENGTH                                                        70
#define MAX_NUM_OF_DETECTIONS                                                   200
#define MAX_NUM_OF_KEYPOINTS                                                    17

/* Threshold values */
#define SIOU_THRESH                                                             0.3
#define SCONF_THRESH                                                            0.25
#if CONFIG_WQVGA_MODEL
#define BBOX_MAX_DETECTIONS                                                     60 /* Maximum Bounding Box detections */
#elif CONFIG_VGA_MODEL
#define BBOX_MAX_DETECTIONS                                                     128 /* Maximum Bounding Box detections */
#endif

/* UC flow Task Commands */
#define UC_PERSON_POSE_DETECTION_COMMAND_KILL				        0
#define UC_PERSON_POSE_DETECTION_COMMAND_RUN					1

/* Control Task Commands */
#define UC_PERSON_POSE_DETECTION_COMMAND_KILL					0
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CONFIDENCE_THRESHOLD		1
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_IOU_THRESHOLD			2
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_EXPOSURE			3
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_GAIN			4
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP		5
#define UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_FLIP			6   


#if (CONFIG_MODULE_LP_SENSE_ENABLED && !CONFIG_MODULE_M4_ACTIVATED)
#define IMAGE_SENSE_ENABLED							1	/* 0: Image Proc, 1: LP Sense */
#else
#define HIGH_FPS_OV02C210_IMAGE_PROC						1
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
static uint8_t image_frame[IMAGE_FRAME_SIZE] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));  /* Raw image */
#else
static uint8_t image_frame[IMAGE_FRAME_SIZE] SRAM_DATA_ATTRIBUTE;				          /* Raw image */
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
 * \brief Pointer to the array containing all tensor parameters used in post-processing.
 */
extern tens_params_t* g_all_tens_params;

/**
 * \brief Pointer to the structure holding NMS configuration and matrices.
 */
extern nms_params_t* g_nms_params;

/**
 * \brief Matrix to hold intermediate values during NMS processing.
 *
 * Used internally to store bounding box data before filtering.
 */
static matrix_t g_processing_matrix;

/**
 * \brief Matrix to hold filtered detections after confidence thresholding.
 *
 * Stores bounding boxes that meet the confidence threshold before applying NMS.
 */
static matrix_t g_filtered_matrix;

/**
 * \brief Matrix to store final bounding boxes after Non-Maximum Suppression.
 *
 * Used to output the final results after NMS filtering is applied.
 */
static matrix_t g_output_matrix;

/**
 * \brief Processing matrix storage for intermediate NMS computation results.
 *
 * Stored in non-initialized memory section to retain contents across resets or reduce boot time.
 */
#if defined(__ARMCC_VERSION)
static float g_processing_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest"))); 
#else
static float g_processing_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE; 
#endif

/**
 * \brief Filtered matrix to hold boxes passing the confidence threshold before NMS.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_filtered_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_filtered_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Output matrix to store final bounding boxes after NMS processing.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_output_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_output_array[BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Pointer to the top-left bounding box tensor parameters.
 *
 * Holds tensor data for the top-left (x1, y1) coordinates of the bounding boxes.
 */
tens_params_t* g_box1_params;

/**
 * \brief Pointer to the bottom-right bounding box tensor parameters.
 *
 * Holds tensor data for the bottom-right (x2, y2) coordinates of the bounding boxes.
 */
tens_params_t* g_box2_params;

/**
 * \brief Pointer to the box confidence tensor parameters.
 *
 * Contains confidence scores for person pose detection associated with each bounding box.
 */
tens_params_t* g_cls_params;

/**
 * \brief Pointer to the keypoint tensor parameters.
 *
 * Contains keypoint coordinates and associated scores for each detected person
 * in the pose detection model.
 */
tens_params_t* g_kpt_params;

/**
 * \brief Pointer to the keypoint presence score tensor parameters.
 *
 * Contains presence probabilities (confidence values) for each keypoint,
 * indicating the likelihood of the keypoint being visible or valid.
 */
tens_params_t* g_pres_params;

/**
 * \brief Structure representing a bounding box with coordinates and metadata.
 */
typedef struct {
    float x1;   /* Top-left x-coordinate of the bounding box. */
    float y1;   /* Top-left y-coordinate of the bounding box. */
    float x2;   /* Bottom-right x-coordinate of the bounding box. */
    float y2;   /* Bottom-right y-coordinate of the bounding box. */
    float cls;  /* Confidence score of the detection. */
    bool keep;  /* Flag indicating if the bounding box is kept after NMS. */
    unsigned short idx; /* Index of the bounding box, used for reference. */
} bounding_box_t;

/**
 * \brief Array of bounding boxes to store detection results.
 *
 * Stores up to MAX_NUM_OF_BOXES bounding boxes used during detection post-processing.
 */
bounding_box_t bbox[MAX_NUM_OF_BOXES];

/**
 * \brief Structure to hold individual keypoint information.
 *
 * Represents the (x, y) coordinates of a detected keypoint, along with its
 * confidence score and a validity flag indicating whether the confidence
 * exceeds a predefined threshold.
 */
typedef struct {
    float x;             /* X-coordinate of the keypoint */
    float y;             /* Y-coordinate of the keypoint */
    float confidence;    /* Confidence score of the keypoint */
    bool valid;          /* True if confidence exceeds threshold */
} keypoint_t;

/**
 * \brief Structure to represent detected person with keypoints.
 *
 * Extends a bounding box detection by associating an array of keypoints
 * with each detected person, typically used in human pose estimation.
 */
typedef struct {
    keypoint_t keypoints[MAX_NUM_OF_KEYPOINTS];  /* Array of keypoints for the detection */
} detection_t;

/**
 * \brief Array of detected persons with associated keypoints.
 *
 * Holds the results of pose detection, where each entry corresponds to
 * one detected person and their keypoints. Memory placement may differ
 * depending on compiler attributes to avoid initialization.
 */
#if defined(__ARMCC_VERSION)
detection_t detections[MAX_NUM_OF_DETECTIONS] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
detection_t detections[MAX_NUM_OF_DETECTIONS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Structure to hold bounding box threshold configurations.
 */
typedef struct cmd_config_params {
    uint8_t	thresh_small_bb;
    uint8_t	thresh_mid_bb;
    uint8_t	thresh_large_bb;
} cmd_config_params;

int bayer_patern_type;
static int usecase_id = 4;
float siou_thresh = SIOU_THRESH; /* intersection over union threshold */
float sconf_thresh = SCONF_THRESH; /* confidence threshold */
const float KEYPOINT_CONFIDENCE_THRESHOLD = 0.5f; /* keypoints confidence threshold */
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
static uint32_t g_cb_handler_lps_status = 0;  /* lp sense status */
static uint32_t g_cb_handler_dma_status = 0;  /*  dma status */
static uint32_t g_cb_handler_fvf_status1 = 0; /*  fvf status */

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

    LOG_DEBUG(LOG_MOD_LP_SENSE, "CSI HOST RX to LP Sense start FMIN<0x%x> FMINEND<<0x%x>>\n",
        LPS_MEM_BASE_ADDRESS,
        (LPS_MEM_BASE_ADDRESS+IMAGE_FRAME_SIZE) );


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

    /* LP_SENSE_MIF_FMIN1_SUB_BUF_INDEX_ADR */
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
    

    if(wake_cause == 0)	/* Power up, not from HBM */
    {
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
			    LOG_INFO(LOG_MOD_USB, "UC PERSON POSE DETECTION: CDC CONNECTED\n");
			    xSemaphoreGive(g_cdc_1_irq_mutex);
			    break;
            case USB_CDC_DISCONNECTED_EVENT:
			    LOG_INFO(LOG_MOD_USB, "UC PERSON POSE DETECTION:CDC DISCONNECTED\n");
			    break;
            case USB_CDC_LINE_STATE_EVENT:
			    LOG_INFO(LOG_MOD_USB, "UC PERSON POSE DETECTION: CDC LINE STATE: dtr: %u, rts: %u\n",\
                        data->line_state.dtr, data->line_state.rts);
                break;
            case USB_CDC_LINE_CODING_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC PERSON POSE DETECTION: CDC LINE CODING: bit_rate: %u,  \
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
 * \brief Initializes the parameters required for Non-Maximum Suppression (NMS).
 *
 * This function sets the default values for NMS parameters such as confidence threshold,
 * IoU threshold, and maximum detections.
 *
 * \param  None
 * 
 * \return Always returns 0.
 */
static int32_t initialize_nms_params()
{
    if (!g_nms_params) {
        LOG_ERROR(LOG_MOD_GENERIC, "initialize_nms_params: g_nms_params is NULL.\n");
        return -1;
    }

    if (!g_cls_params || g_cls_params->scale == 0.0f) {
        LOG_ERROR(LOG_MOD_GENERIC, "initialize_nms_params: g_cls_params is NULL or scale is zero.\n");
        return -1;
    }

    /* Initialize NMS parameters */
    g_nms_params->conf_thresh     = sconf_thresh;
    g_nms_params->iou_thresh      = siou_thresh;
    g_nms_params->max_detections  = BBOX_MAX_DETECTIONS;
    g_nms_params->allocate_mem    = false;
    g_nms_params->num_of_classes  = 1;
    g_nms_params->kpts_number     = 0;
    g_nms_params->agnostic        = false;
    g_nms_params->multi_label     = false;
    g_nms_params->scale           = 1.0f;
    g_nms_params->shift           = 0;
    g_nms_params->smoothing_factor = 1.0f;

    /* Set up static matrices */
    g_processing_matrix.p_array   = g_processing_array;
    g_processing_matrix.rows      = 0;
    g_processing_matrix.cols      = NMS_COLOMNS;

    g_filtered_matrix.p_array     = g_filtered_array;
    g_filtered_matrix.rows        = 0;
    g_filtered_matrix.cols        = NMS_COLOMNS;

    g_output_matrix.p_array       = g_output_array;
    g_output_matrix.rows          = 0;
    g_output_matrix.cols          = NMS_COLOMNS;

    g_nms_params->p_processing_matrix = &g_processing_matrix;
    g_nms_params->p_filtered_matrix   = &g_filtered_matrix;

    /* Convert float confidence threshold to int8_t safely */
    g_nms_params->conf_thresh_int8 =
        (int8_t)((g_nms_params->conf_thresh / g_cls_params->scale) + g_cls_params->offset);

    return 0;
}

/**
 * \brief Retrieves and dequantizes the box coordinates from the model output.
 *
 * This function reads the quantized x and y values at the given index from the output buffer,
 * dequantizes them using the offset and scale from the provided parameters, and stores
 * the resulting floating-point coordinates in x and y.
 *
 * \param params Pointer to the structure containing output data, offset, and scale.
 * \param index Index in the output buffer to read the quantized box coordinates.
 * \param x Pointer to a float where the dequantized x-coordinate will be stored.
 * \param y Pointer to a float where the dequantized y-coordinate will be stored.
 *
 * \return Always returns 0.
 */
static int32_t get_box_coords(tens_params_t *params, int index, float *x, float *y)
{
    if (!params || !params->output || !x || !y) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_box_coords(): Null pointer argument.\n");
        return -1;
    }

    if (params->dim_len < 2 || index < 0 || index >= params->dim[1]) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_box_coords(): Index %d out of bounds or invalid dimensions.\n", index);
        return -1;
    }

    int8_t *data = params->output;
    *x = ((float)data[index * 2 + 0] - params->offset) * params->scale;
    *y = ((float)data[index * 2 + 1] - params->offset) * params->scale;

    return 0;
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
 */static int32_t get_cls(tens_params_t *params, int index, float *cls)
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
 * \brief Retrieves and dequantizes the keypoint coordinates from the model output.
 *
 * This function extracts the quantized keypoint x and y values for a specific box and keypoint index
 * from the output buffer, dequantizes them using the offset and scale from the provided parameters,
 * and stores the resulting floating-point coordinates in x and y.
 *
 * \param params Pointer to the structure containing output data, offset, and scale.
 * \param box_index Index of the bounding box to which the keypoint belongs.
 * \param keypoint_index Index of the keypoint within the bounding box.
 * \param x Pointer to a float where the dequantized x-coordinate will be stored.
 * \param y Pointer to a float where the dequantized y-coordinate will be stored.
 *
 * \return Always returns 0.
 */
static int32_t get_keypoint_coords(tens_params_t *params, int box_index, int keypoint_index, float *x, float *y)
{
    if (!params || !params->output || !x || !y) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_coords: Null input.\n");
        return -1;
    }

    if (box_index < 0 || keypoint_index < 0 || keypoint_index >= 17) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_coords: Invalid indices.\n");
        return -1;
    }

    int base_offset = box_index * 17 * 2 + keypoint_index * 2;
    *x = ((float)params->output[base_offset] - params->offset) * params->scale;
    *y = ((float)params->output[base_offset + 1] - params->offset) * params->scale;
    return 0;
}

/**
 * \brief Retrieves and dequantizes the keypoint precision/confidence from the model output.
 *
 * This function extracts the quantized keypoint precision (often representing confidence or score)
 * for a specific box and keypoint index from the output buffer. It then dequantizes this value
 * using the offset and scale provided in the parameters, storing the resulting floating-point
 * precision in the `precision` pointer.
 *
 * \param params Pointer to the structure containing output data, offset, and scale.
 * \param box_index Index of the bounding box to which the keypoint belongs.
 * \param keypoint_index Index of the keypoint within the bounding box.
 * \param precision Pointer to a float where the dequantized precision/confidence value will be stored.
 *
 * \return Always returns 0.
 */
static int32_t get_keypoint_precision(tens_params_t *params, int box_index, int keypoint_index, float *precision)
{
    if (!params || !params->output || !precision) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_precision: Null input.\n");
        return -1;
    }

    if (box_index < 0 || keypoint_index < 0 || keypoint_index >= 17) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_precision: Invalid indices.\n");
        return -1;
    }

    int base_offset = box_index * 17 + keypoint_index;
    *precision = ((float)params->output[base_offset] - params->offset) * params->scale;
    return 0;
}

/**
 * \brief Post-processes pose detection model outputs.
 *
 * Filters detections based on confidence, applies Non-Maximum Suppression (NMS),
 * and extracts valid keypoints for each retained bounding box.
 *
 * \param None
 * 
 * \return Number of valid detections after NMS.
 */
static int32_t person_pose_detection_post_process() 
{
    /* Variable Declarations */
    int num_boxes;
    static bool is_initialized = false;
    int valid_detections = 0;
    int box, i, pos;
    float x1, y1, x2, y2, cls;
    int num_nms_bbox;
    int original_box_index, kpt_idx;
    float x, y, precision;

    /* Sanity check for tensor array */
    if (!g_all_tens_params) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_all_tens_params is NULL\n");
        return -1;
    }

    /* Initialize pointers to input tensors */
    g_box1_params = &g_all_tens_params[1];
    g_box2_params = &g_all_tens_params[3];
    g_cls_params  = &g_all_tens_params[4];
    g_pres_params = &g_all_tens_params[0];
    g_kpt_params  = &g_all_tens_params[2];

    /* Check all tensor pointers */
    if (!g_box1_params || !g_box2_params || !g_cls_params ||
        !g_pres_params || !g_kpt_params) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process: One or more tensor pointers are NULL\n");
        return -1;
    }

    /* Check for valid box dimension length */
    if (g_box1_params->dim_len < 2 || g_box1_params->dim[1] <= 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process: Invalid box tensor dimensions\n");
        return -1;
    }

    num_boxes = g_box1_params->dim[1];
    
    if (!is_initialized) {
        if (initialize_nms_params() != 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: NMS init failed\n");
            return -1;
        }
        is_initialized = true;
    }
    
    /* Ensure NMS parameters are initialized */
    if (!g_nms_params || !g_nms_params->p_filtered_matrix || !g_nms_params->p_processing_matrix) {
        LOG_ERROR(LOG_MOD_GENERIC, "post_process: NMS structures not initialized\n");
        return -1;
    }
    /* Reset matrices for new batch of detections */
    g_nms_params->p_filtered_matrix->rows = 0;
    g_nms_params->p_processing_matrix->rows = 0;
    g_output_matrix.rows = 0;
    memset(detections, 0, sizeof(detections));

    /* Fill the filtered_matrix with valid detections */
    for (box = 0; box < num_boxes; box++) {
        if (get_cls(g_cls_params, box, &cls) != 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_cls failed for box %d\n", box);
            continue;
        }

        if (cls > g_nms_params->conf_thresh) {
            if (get_box_coords(g_box1_params, box, &x2 ,&y2) != 0 ||
                get_box_coords(g_box2_params, box, &x1, &y1) != 0) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_box_coords failed for box %d\n", box);
                continue;
            }

            pos = valid_detections * NMS_COLOMNS;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_TOP] = x1;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_TOP] = y1;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_BOTTOM] = x2;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_BOTTOM] = y2;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_CONF] = cls;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_CLS_IDX] = 0;
            g_nms_params->p_filtered_matrix->p_array[pos + NMS_ORG_IDX] = box;
            valid_detections++;

            if (valid_detections >= g_nms_params->max_detections) {
                break;
            }
        }
    }

    g_nms_params->p_filtered_matrix->rows = valid_detections;
    g_nms_params->p_filtered_matrix->cols = NMS_COLOMNS;

    if (valid_detections == 0) {
        return 0;
    }

    nms(&g_output_matrix);

    num_nms_bbox = g_output_matrix.rows;

    for (i = 0; i < num_nms_bbox; i++) {
        pos = i * NMS_COLOMNS;
        bbox[i].x1 = g_output_matrix.p_array[pos + NMS_X_TOP];
        bbox[i].y1 = g_output_matrix.p_array[pos + NMS_Y_TOP];
        bbox[i].x2 = g_output_matrix.p_array[pos + NMS_X_BOTTOM];
        bbox[i].y2 = g_output_matrix.p_array[pos + NMS_Y_BOTTOM];
        bbox[i].cls = g_output_matrix.p_array[pos + NMS_CONF];
        bbox[i].idx = g_output_matrix.p_array[pos + NMS_ORG_IDX];
        bbox[i].keep = true;
    }

    for (i = 0; i < num_nms_bbox; i++) {
        original_box_index = bbox[i].idx;
        for (kpt_idx = 0; kpt_idx < 17; kpt_idx++) {
            if (get_keypoint_coords(g_kpt_params, original_box_index , kpt_idx, &x, &y) != 0 ||
                get_keypoint_precision(g_pres_params, original_box_index, kpt_idx, &precision) != 0) {
                detections[i].keypoints[kpt_idx].valid = false;
                continue;
            }

            if (precision > KEYPOINT_CONFIDENCE_THRESHOLD &&
                x >= bbox[i].x1 && x <= bbox[i].x2 &&
                y >= bbox[i].y1 && y <= bbox[i].y2)
            {
                detections[i].keypoints[kpt_idx].x = x;
                detections[i].keypoints[kpt_idx].y = y;
                detections[i].keypoints[kpt_idx].confidence = precision;
                detections[i].keypoints[kpt_idx].valid = true;
            } else {
                detections[i].keypoints[kpt_idx].valid = false;
            }
        }
    }

    return num_nms_bbox;
}

/**
 * \brief Sends person pose detection result metadata over USB CDC.
 *
 * \param num_of_detections
 *
 * \return None.
 */
static void application_post_process(int num_of_detections)
{
    char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    char metadata[META_DATA_LENGTH] = {0};
    char kpt_metadata[MAX_NUM_OF_DETECTIONS] = {0};
    int j;
    usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
    if (num_of_detections == 0) {
        usb_cdc_write_string(p_cdc_dev, (const char*)void_metadata);
        return;
    }
    usb_cdc_write_string(p_cdc_dev, "BoundingBox ");
    for (j = 0; j < num_of_detections; j++) {
        LOG_DEBUG(LOG_MOD_GENERIC,
            "UC pose_detection - [Frame %d] Detection number %d: Class [%d], Box [%3.3f, %3.3f, %3.3f, %3.3f], Score [%3.3f] \n",
             frame_id, j + 1, 0, bbox[j].x1, bbox[j].y1, bbox[j].x2, bbox[j].y2, bbox[j].cls);

        snprintf(metadata, sizeof(metadata),
            "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d] ",
            frame_id, bbox[j].x1, bbox[j].y1, bbox[j].x2, bbox[j].y2,
            bbox[j].cls, num_of_detections, usecase_id);

        usb_cdc_write_string(p_cdc_dev, (const char*)metadata);
    }
    usb_cdc_write_string(p_cdc_dev, "Posekeypoints");
    for (int i = 0; i < num_of_detections; i++) {
        usb_cdc_write_string(p_cdc_dev, "[");
        for (int j = 0; j < 17; j++) {
            if (detections[i].keypoints[j].valid) {
                snprintf(kpt_metadata, sizeof(kpt_metadata), "%3.3f, %3.3f",
                    detections[i].keypoints[j].x,
                    detections[i].keypoints[j].y);
            } else {
                snprintf(kpt_metadata, sizeof(kpt_metadata), "0, 0");
            }

            usb_cdc_write_string(p_cdc_dev, kpt_metadata);

            if (j < 16) {
                usb_cdc_write_string(p_cdc_dev, ", ");
            }
        }
        usb_cdc_write_string(p_cdc_dev, "]");
        if (i < num_of_detections - 1) {
            usb_cdc_write_string(p_cdc_dev, " ");
        }
    }
    usb_cdc_write_string(p_cdc_dev, " END");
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
    /* uint8_t* image = image_frame; */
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
                case UC_PERSON_POSE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person_pose_detection - FE task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    fe_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_POSE_DETECTION_COMMAND_RUN:
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (first_frame) {
                        cache_clean_addr((void *)&image_frame, sizeof(image_frame));
                        /* Capture first camera frame */
#if (IMAGE_SENSE_ENABLED && CONFIG_SENSOR_OV02C)
                        hal_sense_df_start();					/* LP Sense start */
#else
                        image_proc_trigger_capture(handle_rx); /* Image PROC */
#endif
                        first_frame = 0;
                    }

                    if (xSemaphoreTake(g_irq_mutex, MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != pdPASS) { /* Wait until camera frame is ready */
                        LOG_ERROR(LOG_MOD_GENERIC, "EOF IS STUCK\r\n");									                   /* MIPI CSI error, reset the EVB to recover */
                        continue;
                    }

#if UC_PROFILING_INFO
                    uc_flow_time = xTaskGetTickCount() - uc_flow_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Total use case flow time: %u msec\n", uc_flow_time);
                    uc_flow_time = xTaskGetTickCount();
                    LOG_INFO(LOG_MOD_GENERIC, "Profiling information:\n");
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Frame capture time: %u msec\n", capture_time);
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
#endif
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
                    message.command = UC_PERSON_POSE_DETECTION_COMMAND_RUN;
                    if (xQueueSend(nn_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {		/* Run Neural Network task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - FE: xQueueSend() failed, reached timeout.\n");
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
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person pose detection - infer_setup failed\n");
        return;
    }
    while (1) {
        if (xQueueReceive(nn_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a new model input */
            switch (message.command) {
                case UC_PERSON_POSE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person_pose_detection - NN task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    nn_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_POSE_DETECTION_COMMAND_RUN:
#if UC_PROFILING_INFO
                    nn_time = xTaskGetTickCount();
#endif  /* UC_PROFILING_INFO 	 */
                    if(infer_run(rgb, NULL) != INFER_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person pose detection - infer_run failed\n");
                        return;
                    }				
#if UC_PROFILING_INFO
                    nn_time = xTaskGetTickCount() - nn_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Total Inference time: %d msec\n", nn_time);
#endif

                    message.command = UC_PERSON_POSE_DETECTION_COMMAND_RUN;
                    if (xQueueSend(pp_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {		/* Run Post Process task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - NN: xQueueSend() failed, reached timeout.\n");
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
        if (xQueueReceive(pp_message_queue, &message, portMAX_DELAY) == pdPASS)	{ /* Wait for a new model output */
            switch (message.command) {
                case UC_PERSON_POSE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person_pose_detection - PP task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    pp_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_POSE_DETECTION_COMMAND_RUN:
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount();
#endif
                    num_of_detections = person_pose_detection_post_process();
                    application_post_process(num_of_detections);
                    ++frame_id;
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount() - pp_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Post process time: %d msec\n", pp_time);
#endif
#if !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                break;
#endif

                    message.command = UC_PERSON_POSE_DETECTION_COMMAND_RUN;
                    if (xQueueSend(fe_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {		/* Run Feature Extraction task */
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - NN: xQueueSend() failed, reached timeout.\n");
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
    cmd_config_params params;
    int error_detected = 0;
    int flip_value = 0, flipped = 0;

    while (1) {
        if (xQueueReceive(control_message_queue, &message, portMAX_DELAY) == pdPASS) { /* Wait for a runtime user command */
            switch (message.command) {
                case UC_PERSON_POSE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Person_pose_detection - Control task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    control_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CONFIDENCE_THRESHOLD:									/* Change confidence threshold */
                    memcpy(&params, message.data, sizeof(cmd_config_params));
                    if (params.thresh_small_bb) {
                        sconf_thresh = ((float)params.thresh_small_bb / 100);
                    }
                    LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - New confidence threshold was configured.\n");
                LOG_INFO(LOG_MOD_GENERIC, "Threshold value is: [%1.2f] .\n",sconf_thresh);
                    break;

                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_IOU_THRESHOLD:									       /* Change IOU threshold */
                    memcpy(&params, message.data, sizeof(cmd_config_params));
                    if (params.thresh_small_bb) {
                        siou_thresh = ((float)params.thresh_small_bb / 100);
                    }
                    LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - New IOU threshold was configured.\n");
                    LOG_INFO(LOG_MOD_GENERIC, "Threshold value is: [%1.2f] .\n", siou_thresh);
                    break;
                    
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_EXPOSURE:										/* Change camera exposure */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, OV5647_DEFAULT_VALUE_CAMERA_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Default camera exposure was restored.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, message.data[0]) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera exposure was set to %d.\n", message.data[0]);
                        }
                    }
                    break;

                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_GAIN:											/* Change camera gain */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, OV5647_DEFAULT_VALUE_CAMERA_GAIN) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Default camera gain was restored.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_MSB, ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >> OV5647_CAMERA_GAIN_MSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera gain MSb was set to %d.\n", ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >> OV5647_CAMERA_GAIN_MSB_SHIFT));
                        }
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) << OV5647_CAMERA_GAIN_LSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera gain LSb was set to %d.\n", ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) << OV5647_CAMERA_GAIN_LSB_SHIFT));
                        }
                    }
                    break;

                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP:									/* Enable / Disable auto camera gain & exposure */
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    error_detected = 0;
                    if (enable_disable == 0) 															/* Disable (manual) */
                    {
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
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Disable auto camera gain & exposure.\n");
                        }
                    } else {
                        if(sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE, OV5647_ENABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Enable auto camera gain & exposure.\n");
                        }
                    }
                    break;

                case UC_PERSON_POSE_DETECTION_COMMAND_CONFIG_CAMERA_FLIP:									       /* Flip camera image */
                    flip_value = (flipped ? OV5647_DISABLE_FLIP : OV5647_ENABLE_FLIP);
                    flipped = !flipped;
                    if(flipped) {
                        bayer_patern_type = INPUT_GRBG;	/* Change input pattern for demosaic */
                    } else {
                        bayer_patern_type = INPUT_BGGR;
                    }
                    LOG_INFO(LOG_MOD_GENERIC, "UC Person_pose_detection - Camera image was flipped.\n");
                    break;
#endif
                default:
                    break;
            }
        }
    }
}


/**
 * \brief Create use case person pose detection data flow by configuring the required hardware
 *        and connecting tasks via queues (FE --> NN --> PP)
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_create()
{
    uint32_t wake_cause;
    uint32_t rc;
    frame_id = 0;
#if CONFIG_UC_AUTO_RUN
    usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
#endif
    if (fe_handle && nn_handle && pp_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Person pose detection was created already.\n");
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
        "UC Person pose detection - Feature Extraction", /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackFE,                                        /* Stack buffer */
        &xTaskBufferFE                                   /* Task control block (TCB) */
    );

    nn_handle = xTaskCreateStatic(
        nn_task,                                         /* Task function */
        "UC Person pose detection - Neural Network",     /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackNN,                                        /* Stack buffer */
        &xTaskBufferNN                                   /* Task control block (TCB) */
    );

    pp_handle = xTaskCreateStatic(
        pp_task,                                         /* Task function */
        "UC Person pose detection - Post Processing",    /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackPP,                                        /* Stack buffer */
        &xTaskBufferPP                                   /* Task control block (TCB) */
    );

    control_handle = xTaskCreateStatic(
        control_task,                                    /* Task function */
        "UC Person pose detection - Control",            /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackControl,                                   /* Stack buffer */
        &xTaskBufferControl                              /* Task control block (TCB) */
    );
    
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - use case flow was created.\n");
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person pose detection creation Failed.\n");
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
usecase_status_t uc_person_pose_detection_start()
{
    uc_message_t message;
    message.command = UC_PERSON_POSE_DETECTION_COMMAND_RUN;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(fe_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS)	/* Start data flow (FE --> NN --> PP) */
        {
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
 * \brief Stop all tasks associated with person pose detection
 * 
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_stop()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - Stop all running tasks.\n");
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
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_resume()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - Resume all running tasks.\n");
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
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_kill()
{
    uc_message_t message;
    message.command = UC_PERSON_POSE_DETECTION_COMMAND_KILL;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Person pose detection - Kill all running tasks.\n");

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
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_config(uc_message_t message)
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(control_message_queue, &message, RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Person pose detection is not running.\n");
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * \brief Automatically create and start the Person Pose detection use case
 *
 * \param None
 *
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_autorun()
{
    LOG_INFO(LOG_MOD_SYSTEM, "Auto-running UC Person pose detection usecase\n");

    if (uc_person_pose_detection_create() != UC_MANAGER_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "UC creation failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }

    vTaskDelay(500);

    if (uc_person_pose_detection_start() != UC_MANAGER_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "UC start failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }

    vTaskDelete(0);
    return UC_MANAGER_RC_OK;
}

/**
 * \brief  Auto create and start the usecase person_pose_detection
 *
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_autorun_task()
{
    if(xTaskCreateStatic(
        (void*)uc_person_pose_detection_autorun,   /* Task function */
        "UC Person_pose_detection - Auto run",     /* Task name */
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
