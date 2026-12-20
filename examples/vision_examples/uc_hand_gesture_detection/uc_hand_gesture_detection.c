/*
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
 * \file uc_hand_gesture_detection.c
 *
 * \brief This file contains all use-case Detection tasks (FE, NN, PP)
 */

/* ****************************** Include files ********************************* */

#include "aon.h"
#include "service_uc_manager.h"
#include "service_uc_manager_interface.h"
#include "infer.hpp"
#include "imgproc_wrapper.h"
#include "input_image.h"
#include "pinmux.h"
#include "io_expander.h"
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#include "img_sensor_common.h"
#endif
#include <semphr.h>
#include "usb_cdc.h"
#include "usb.h"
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
#include "flash_aux.h"
#include "flash.h"
#include "uc_hand_gesture_detection.h"
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

/* **************************** Macro definitions ******************************* */

#define DEFAULT_TASK_PRIORITY                                (tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY                             (tskIDLE_PRIORITY + 3)
#define DEFAULT_STACK_DEPTH                                  (8 * configMINIMAL_STACK_SIZE)


/* Threshold values */
#define INTER_TAB_SIZE                                      (1 << CONFIG_APP_INTER_BITS)
#define INTER_ROUNDING                                      (1 << (CONFIG_APP_INTER_BITS - 1))

/* UC task/control commands */
#define UC_HAND_GESTURE_DETECTION_COMMAND_KILL              0
#define UC_HAND_GESTURE_DETECTION_COMMAND_RUN               1
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CONFIDENCE_THRESHOLD   1
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_IOU_THRESHOLD          2
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_EXPOSURE        3
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_GAIN            4
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP   5
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_FLIP            6
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_IMAGE_SEND             7
#define UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_AEC_CONTROL            8


/* *************************** Variable Definitions ***************************** */

extern uint8_t tensor_arena[];

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#if defined(__ARMCC_VERSION)
static uint8_t image_frame[IMAGE_FRAME_SIZE] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static uint8_t image_frame[IMAGE_FRAME_SIZE] SRAM_DATA_ATTRIBUTE; 
#endif
#endif	/* CONFIG_MODULE_IMAGE_SENSOR_ENABLED */

static int8_t *rgb = NULL;
extern uint8_t* output_buffer;
extern uint8_t* second_model_weights;
static StackType_t  xStackFE[DEFAULT_STACK_DEPTH];
static StackType_t  xStackNN[DEFAULT_STACK_DEPTH];
static StackType_t  xStackPP[DEFAULT_STACK_DEPTH];
static StackType_t  xStackControl[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferFE;
static StaticTask_t xTaskBufferNN;
static StaticTask_t xTaskBufferPP;
static StaticTask_t xTaskBufferControl;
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
static float g_processing_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest"))); 
#else
static float g_processing_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE; 
#endif

/**
 * \brief Filtered matrix to hold boxes passing the confidence threshold before NMS.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_filtered_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_filtered_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Output matrix to store final bounding boxes after NMS processing.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_output_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_output_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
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
 * Contains confidence scores for hand gesture detection associated with each bounding box.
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
    float x1;   	/* Top-left x-coordinate of the bounding box. */
    float y1;   	/* Top-left y-coordinate of the bounding box. */
    float x2;   	/* Bottom-right x-coordinate of the bounding box. */
    float y2;   	/* Bottom-right y-coordinate of the bounding box. */
    float cls;  	/* Confidence score of the detection. */
    bool keep;  	/* Flag indicating if the bounding box is kept after NMS. */
    unsigned short idx; /* Index of the bounding box, used for reference. */
    int class_id; 	/* Class ID of the detected object. */
    float kptx; 	/* X-coordinate of a landmark keypoint. */
    float kpty; 	/* Y-coordinate of a landmark keypoint. */
    float kpt_conf; 	/* Confidence score of the landmark keypoint. */
} bounding_box_t;

/**
 * \brief Array of bounding boxes to store detection results.
 *
 * Stores up to CONFIG_APP_MAX_NUM_OF_BOXES bounding boxes used during detection post-processing.
 */
bounding_box_t bbox[CONFIG_APP_MAX_NUM_OF_BOXES];

/**
 * \brief Structure to hold the state of the single tracked bounding box.
 *
 * This variable stores the coordinates and other relevant information
 * for the object currently being tracked. Its 'keep' member indicates
 * whether a valid object is currently being tracked.
 */
bounding_box_t tracked_box = {0};

/**
 * \brief Array to store dequantized class probabilities for a single detection.
 */
float class_prob[CONFIG_APP_MAX_CLASSES];

/**
 * \brief An array to store a blank (all black) image frame.
 */
uint8_t blank_image[CONFIG_APP_BLANK_IMAGE_SIZE];

/**
 * \brief Static array of constant string literals mapping class IDs to human-readable names.
 */
static const char *class_labels[CONFIG_APP_MAX_CLASSES] = {
    "Other",        /* Corresponds to CLASS_ID_OTHER (0) */
    "Thumbs-up",    /* Corresponds to CLASS_ID_THUMBS_UP (1) */
    "Thumbs-down",  /* Corresponds to CLASS_ID_THUMBS_DOWN (2) */
    "One",          /* Corresponds to CLASS_ID_ONE (3) */
    "Two",          /* Corresponds to CLASS_ID_TWO (4) */
    "Three",        /* Corresponds to CLASS_ID_THREE (5) */
    "Four",         /* Corresponds to CLASS_ID_FOUR (6) */
    "Palm",         /* Corresponds to CLASS_ID_PALM (7) */
    "Pinch",        /* Corresponds to CLASS_ID_PINCH (8) */
    "Fist"          /* Corresponds to CLASS_ID_FIST (9) */
};

/**
 * \brief Structure to hold bounding box threshold configurations.
 */
typedef struct cmd_config_params {
    uint8_t thresh_small_bb;
    uint8_t thresh_mid_bb;
    uint8_t thresh_large_bb;
} cmd_config_params;

int bayer_patern_type;
static int num_bbox = 0;
static int usecase_id = 5;
static int image_send = 1;
float box_area = 0.0f; /* Area of the bounding box */
bool disable_roi_tracking = false; /*flag to disable roi tracking*/
bool roi_tracking_enabled = false; /*flag to enable roi tracking*/
float iou_threshold = CONFIG_APP_IOU_THRESHOLD;   /* intersection over union threshold */
float confidence_threshold = CONFIG_APP_CONFIDENCE_THRESHOLD; /* confidence threshold */
static SemaphoreHandle_t g_irq_mutex;
static StaticSemaphore_t g_irq_mutex_buf;
static int missing_count = 0;
static uint8_t handle_rx;
static int frame_id = 0;
uint32_t START_ADDR = CONFIG_APP_START_ADDRESS; /* Start address for flash dump */
uint32_t END_ADDR = CONFIG_APP_END_ADDRESS;   /* End address for flash dump */
static int flash_read_st;   /*Flag to read model weights*/
int parallel_capture_count = 0; /* Count of parallel captures */
extern int parallel_frame_check;
#if UC_PROFILING_INFO
static TickType_t  second_crop_time,capture_time,res_time, image_send_time;;
#endif

/* **************************** Function definitions **************************** */

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED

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
    /* 0: continuous, 1: single_hw, 2: single_sw, 3: Nth_hw, 4: Nth_sw */
    config_rx.capture_behave.capture_frame_mode = SINGLE_CAPTURE_HW; 
    config_rx.capture_behave.capture_frame_interval = 0;
    config_rx.capture_behave.hblank =  0;

    /* clear destination buffer */
    memset((void *)image_frame, 0x0, IMAGE_FRAME_SIZE);
    LOG_INFO(LOG_MOD_GENERIC,"size of image %d\n",IMAGE_FRAME_SIZE);

    /* HOST0 to DHUB */
    /* IMGP SETUP_PL 0 1 -- source=0   sink=1 */
    if (image_proc_datapath_select(handle_rx, IMG_PROC_PATH_CSI2HOST0_TO_DH,  \
		(uint32_t)image_frame, image_frame_size, &config_rx ) != IMAGE_PROC_RC_OK) {
        return -1;
    }

    /* IMGP START */
    if(image_proc_start_capture(*handle_rx, ready_cb) != IMAGE_PROC_RC_OK) {
        return -1;
    }

    return 0;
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

    image_w = CONFIG_APP_MODEL_INPUT_WIDTH;
    image_h = CONFIG_APP_MODEL_INPUT_HEIGHT;
    frame_size = image_w * image_h;
    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    sent = usb_cdc_write_bytes(p_cdc_dev, image, image_w * image_h);

    if (sent != frame_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "Send size mismatch %ul bytes instead of %ul\n", \
				    sent, frame_size);
    }
}

/**
 * \brief Sends a 320x320 image over USB using the CDC interface.
 *
 * This function transmits a 320x320 8-bit image buffer to the host over USB,
 * using a predefined message header and frame metadata. It first sends a magic
 * identifier string, followed by the image dimensions, and then the raw image
 * data. A size mismatch is logged if the number of bytes sent does not match
 * the expected frame size.
 *
 * \param p_cdc_dev Pointer to the USB CDC device structure used for communication.
 * \param image Pointer to the 8-bit grayscale image buffer of size 320x320 to be sent.
 */
static void usb_send_image_320_320(usb_cdc * p_cdc_dev, uint8_t image[])
{
    uint32_t image_w, image_h, frame_size, sizes;
    size_t sent;

    image_w = CONFIG_APP_SECOND_MODEL_INPUT_WIDTH;
    image_h = CONFIG_APP_SECOND_MODEL_INPUT_HEIGHT;
    frame_size = image_w * image_h;
    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    sent = usb_cdc_write_bytes(p_cdc_dev, image, image_w * image_h);

    if (sent != frame_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "Send size mismatch %ul bytes instead of %ul\n", \
				    sent, frame_size);
    }
}

/**
 * \brief Sends a placeholder 2x2 blank image over USB using the CDC interface.
 *
 * This function transmits a 2x2 zero-filled image buffer to the host over USB,
 * typically used when no valid image is available. It sends a predefined header
 * string, the image dimensions, and the zeroed image data. A size mismatch is
 * logged if the number of bytes sent does not match the expected frame size.
 *
 * \param p_cdc_dev Pointer to the USB CDC device structure used for communication.
 * \param image Pointer to a 4-byte buffer that will be filled with zeros and sent as 
 * the placeholder image.
 */
static void usb_send_blank_image(usb_cdc * p_cdc_dev, uint8_t image[])
{
    uint32_t image_w, image_h, frame_size, sizes;
    size_t sent;

    image_w = 2;
    image_h = 2;
    frame_size = image_w * image_h;
    /* Zero the image buffer */
    memset(image, 0, frame_size);
    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    sent = usb_cdc_write_bytes(p_cdc_dev, image, image_w * image_h);

    if (sent != frame_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "Send size mismatch %ul bytes instead of %ul\n", \
				    sent, frame_size);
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
        LOG_ERROR(LOG_MOD_GENERIC,   \
		"initialize_nms_params: g_cls_params is NULL or scale is zero.\n");
        return -1;
    }

    /* Initialize NMS parameters */
    g_nms_params->conf_thresh     = confidence_threshold;
    g_nms_params->iou_thresh      = iou_threshold;
    g_nms_params->max_detections  = CONFIG_APP_BBOX_MAX_DETECTIONS;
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
 * \brief Reads the second model's weights from flash memory into a character array.
 *
 * This function reads a specified flash memory range, assumed to contain the second
 * model's weights, in 256-byte chunks. Each chunk is copied into the provided
 * character array. A CRC check is performed after each read to ensure data integrity.
 *
 * \param base_start_offset_address The starting offset address in flash memory from 
 * which to read the model weights.
 * \param base_end_offset_address The ending offset address in flash memory up to which 
 * the weights will be read.
 * \param char_array Pointer to a character array where the model weights will be stored. 
 * The array must be large enough to hold all bytes in the specified range.
 */
void auto_read_second_model_weights_from_flash(uint32_t base_start_offset_address,
                                               uint32_t base_end_offset_address,
                                               char* char_array)
{
    const uint32_t chunk_size = 256;  /* Read in 256-byte chunks */
    uint8_t read_buff[chunk_size];
    uint32_t calc_crc;
    int32_t rc;
    logger_set_level(LOG_LVL_INFO);

    /* Sanity check: validate address range and output buffer */
    if ((char_array == NULL) ||
        (base_start_offset_address > base_end_offset_address)) {
        return;
    }

    uint32_t total_bytes_to_read = base_end_offset_address - base_start_offset_address + 1;
    uint32_t read_offset = 0;

    for (uint32_t current_address = base_start_offset_address;
         current_address <= base_end_offset_address;
         current_address += chunk_size) {

        /* Adjust the final chunk size if remaining bytes are less than chunk_size */
        uint32_t bytes_remaining = base_end_offset_address - current_address + 1;
        uint32_t current_chunk_size = (bytes_remaining < chunk_size) ? bytes_remaining : chunk_size;

        memset(read_buff, 0, chunk_size);  /* Clear buffer */

        rc = flash_aux_read_page(current_address, current_chunk_size, read_buff);
        if (rc != FLASH_AUX_RC_OK) {
            LOG_ERROR(LOG_MOD_FLASH_AUX,
                      "Flash read failed at address 0x%x with error code %d\n",
                      current_address, rc);
            return;
        }

        /* Optional: CRC check */
        calc_crc = update_crc_32(FLASH_AUX_CRC32_START_VAL, current_chunk_size, read_buff);
        if (calc_crc != update_crc_32(FLASH_AUX_CRC32_START_VAL, current_chunk_size, read_buff)) {
            LOG_ERROR(LOG_MOD_FLASH_AUX,
                      "Data verification failed at address 0x%x\n", current_address);
            return;
        }

        /* Copy read bytes into the output character array */
        memcpy(&char_array[read_offset], read_buff, current_chunk_size);
        read_offset += current_chunk_size;
    }
}

/**
 * \brief Computes square crop coordinates centered around a bounding box.
 *
 * This function calculates the coordinates of a square crop region centered
 * on the input bounding box. The side length of the crop is determined by
 * scaling the longer side of the bounding box by a given factor. The resulting
 * crop coordinates are returned through the output parameters.
 *
 * \param box The input bounding box from which to compute the crop region.
 * \param frame_w Width of the input frame (not used in this function but typically 
 * useful for clamping).
 * \param frame_h Height of the input frame (not used in this function but typically 
 * useful for clamping).
 * \param factor The scaling factor to apply to the longer side of the bounding box.
 * \param x_min Pointer to an integer where the left boundary (x_min) of the crop will be stored.
 * \param y_min Pointer to an integer where the top boundary (y_min) of the crop will be stored.
 * \param x_max Pointer to an integer where the right boundary (x_max) of the crop will be stored.
 * \param y_max Pointer to an integer where the bottom boundary (y_max) of the crop will be stored.
 */
void compute_square_crop_coords(bounding_box_t box, int frame_w, int frame_h, float factor,
                                 int* x_min, int* y_min, int* x_max, int* y_max)
{
    /* Sanity check: ensure output pointers are valid */
    if (x_min == NULL || y_min == NULL || x_max == NULL || y_max == NULL) {
        return;
    }

    /* Sanity check: ensure factor is positive */
    if (factor <= 0.0f) {
        return;
    }

    float w = box.x2 - box.x1;
    float h = box.y2 - box.y1;
    float longest = (w > h) ? w : h;
    float side = longest * factor;

    float cx = (box.x1 + box.x2) / 2.0f;
    float cy = (box.y1 + box.y2) / 2.0f;
    float half = side / 2.0f;

    *x_min = (int)roundf(cx - half);
    *y_min = (int)roundf(cy - half);
    *x_max = (int)roundf(cx + half);
    *y_max = (int)roundf(cy + half);
}

/**
 * \brief Resizes a GBRG Bayer image using bilinear interpolation.
 *
 * This function performs a resizing operation on a raw Bayer image
 * with a GBRG pattern. The image is processed in 2×2 blocks for
 * improved cache locality. The interpolation is performed on a
 * per-channel basis using bilinear interpolation in fixed-point
 * arithmetic, ensuring efficient scaling while preserving accuracy.
 *
 * Input and output dimensions must be even numbers to maintain
 * proper Bayer alignment.
 *
 * \param bayer_in Pointer to the input Bayer image buffer.
 * \param w_in Width of the input Bayer image (must be even).
 * \param h_in Height of the input Bayer image (must be even).
 * \param bayer_out Pointer to the output Bayer image buffer where the resized image will be stored.
 * \param out_w Desired output image width (must be even).
 * \param out_h Desired output image height (must be even).
 */
void resize_bayer_gbrg(const uint8_t *bayer_in, int w_in, int h_in,
                       uint8_t *bayer_out, int out_w, int out_h)
{
    if (w_in % 2 != 0 || h_in % 2 != 0 || out_w % 2 != 0 || out_h % 2 != 0) {
        return;
    }

    int padded_side = (w_in > h_in) ? w_in : h_in;
    int blocks_w_out = out_w / 2;
    int blocks_h_out = out_h / 2;
    float scale = (float)padded_side / (float)(blocks_w_out * 2);
    
    /* Process in 2x2 blocks for better cache locality */
    for (int block_y = 0; block_y < blocks_h_out; block_y++) {
        for (int block_x = 0; block_x < blocks_w_out; block_x++) {
            
            int out_base_x = block_x * 2;
            int out_base_y = block_y * 2;
            
            /* For each pixel in the 2x2 output block */
            for (int py = 0; py < 2; py++) {
                for (int px = 0; px < 2; px++) {
                    int dst_x = out_base_x + px;
                    int dst_y = out_base_y + py;
                    
                    float src_x = block_x * 2 * scale + px;
                    float src_y = block_y * 2 * scale + py;
                    
                    /* Determine channel offset for GRBG pattern */
                    int ch_x_offset, ch_y_offset;
                    if (dst_y % 2 == 0) {  /* Even rows */
                        ch_x_offset = (dst_x % 2 == 0) ? 0 : 1;
                        ch_y_offset = 0;
                    } else {  /* Odd rows */
                        ch_x_offset = (dst_x % 2 == 0) ? 0 : 1;
                        ch_y_offset = 1;
                    }
                    
                    /* Convert to channel grid */
                    float ch_grid_x = (src_x - ch_x_offset) / 2.0f;
                    float ch_grid_y = (src_y - ch_y_offset) / 2.0f;
                    
                    int x0 = (int)ch_grid_x;
                    int y0 = (int)ch_grid_y;
                    int x1 = x0 + 1;
                    int y1 = y0 + 1;
                    
                    /* Convert back to image coordinates */
                    int img_x0 = x0 * 2 + ch_x_offset;
                    int img_y0 = y0 * 2 + ch_y_offset;
                    int img_x1 = x1 * 2 + ch_x_offset;
                    int img_y1 = y1 * 2 + ch_y_offset;
                    
                    /* Clamp bounds */
                    img_x0 = (img_x0 < 0) ? 0 : (img_x0 >= w_in) ? w_in-1 : img_x0;
                    img_y0 = (img_y0 < 0) ? 0 : (img_y0 >= h_in) ? h_in-1 : img_y0;
                    img_x1 = (img_x1 < 0) ? 0 : (img_x1 >= w_in) ? w_in-1 : img_x1;
                    img_y1 = (img_y1 < 0) ? 0 : (img_y1 >= h_in) ? h_in-1 : img_y1;
                    
                    /* Get pixel values */
                    const uint8_t* row0 = bayer_in + img_y0 * w_in;
                    const uint8_t* row1 = bayer_in + img_y1 * w_in;
                    int I00 = row0[img_x0];
                    int I01 = row0[img_x1];
                    int I10 = row1[img_x0];
                    int I11 = row1[img_x1];
                    
                    /* Fixed-point interpolation fractions */
                    int fx = (img_x1 != img_x0) ? 
                        (int)((ch_grid_x - x0) * INTER_TAB_SIZE + 0.5f) : 0;
                    int fy = (img_y1 != img_y0) ? 
                        (int)((ch_grid_y - y0) * INTER_TAB_SIZE + 0.5f) : 0;
                    
                    /* Bilinear interpolation */
                    int v0 = (I00 * (INTER_TAB_SIZE - fx) + I01 * fx) >> CONFIG_APP_INTER_BITS;
                    int v1 = (I10 * (INTER_TAB_SIZE - fx) + I11 * fx) >> CONFIG_APP_INTER_BITS;
                    int result = (v0 * (INTER_TAB_SIZE - fy) + v1 * fy + INTER_ROUNDING) >> CONFIG_APP_INTER_BITS;
                    
                    bayer_out[dst_y * out_w + dst_x] = (int8_t)(result - CONFIG_APP_IMAGE_ZERO_POINT);
                }
            }
        }
    }
}

/**
 * \brief Crops and resizes a region of interest around a bounding box from the input frame.
 *
 * This function computes a square crop region around the given bounding box using
 * the specified tracking factor and ensures the region is clamped within the input
 * frame boundaries. The crop is performed in-place, followed by resizing the cropped
 * Bayer GRBG image to the specified tracking size. Output coordinates and crop size
 * are also returned to the caller.
 *
 * \param frame Pointer to the input Bayer GRBG image data. Cropped and resized result 
 * is stored in-place.
 * \param frame_w Width of the original input frame.
 * \param frame_h Height of the original input frame.
 * \param box The bounding box around which the crop region is computed.
 * \param track_factor The scaling factor used to expand the crop region around the bounding box.
 * \param track_size The desired size to which the cropped region is resized
 * (both width and height).
 * \param original_side Pointer to an integer where the larger of the crop 
 * width or height will be stored. Set to -1 on failure.
 * \param x_min_out Optional pointer to store the left boundary (x_min) of the crop region.
 * \param y_min_out Optional pointer to store the top boundary (y_min) of the crop region.
 * \param x_max_out Optional pointer to store the right boundary (x_max) of the crop region.
 * \param y_max_out Optional pointer to store the bottom boundary (y_max) of the crop region.
 *
 * \return Returns 0 on successful crop and resize, or -1 if the crop region is invalid.
 */
int detect_with_crop(uint8_t* frame, int frame_w, int frame_h,
                     bounding_box_t box, float track_factor, int track_size,
                     int* original_side,
                     int* x_min_out, int* y_min_out, int* x_max_out, int* y_max_out)
{
    /* Sanity checks */
    if (frame == NULL) {
        if (original_side) {
            *original_side = -1;
        }
        return -1;
    }

    if (frame_w <= 0 || frame_h <= 0 || track_size <= 0 || track_factor <= 0.0f) {
        if (original_side) {
            *original_side = -1;
        }
        return -1;
    }

    int x_min, y_min, x_max, y_max;
    compute_square_crop_coords(box, frame_w, frame_h, track_factor, &x_min, &y_min, &x_max, &y_max);

    /* Clamp to image bounds */
    if (x_min < 0) {
        x_min = 0;
    }
    if (y_min < 0) {
        y_min = 0;
    }
    if (x_max > frame_w) {
        x_max = frame_w;
    }
    if (y_max > frame_h) {
        y_max = frame_h;
    }

    x_min &= ~1;
    y_min &= ~1;
    if ((x_max - x_min) % 2) {
        --x_max;   
    } 
    if ((y_max - y_min) % 2) {
        --y_max;
    }

    int crop_w = x_max - x_min;
    int crop_h = y_max - y_min;

    if (crop_w < 1 || crop_h < 1) {
        if (original_side) *original_side = -1;
        return -1;
    }

    if (x_min_out) {
        *x_min_out = x_min;
    }
    if (y_min_out) {
        *y_min_out = y_min;
    }
    if (x_max_out) {
        *x_max_out = x_max;
    }
    if (y_max_out) {
        *y_max_out = y_max;
    }

    if (original_side) {
        *original_side = (crop_w > crop_h) ? crop_w : crop_h;
    }

    in_out_sizes_t crop_size_fn = {
        .input_width = CONFIG_APP_MODEL_INPUT_WIDTH,
        .input_height = CONFIG_APP_MODEL_INPUT_HEIGHT,
        .output_width = crop_w,
        .output_height = crop_h
    };

#if UC_PROFILING_INFO
    second_crop_time = xTaskGetTickCount();
#endif

    /* Step 1: Crop in-place */
    image_cropxy(crop_size_fn, frame, x_min, y_min);

#if UC_PROFILING_INFO
    second_crop_time = xTaskGetTickCount() - second_crop_time;
    LOG_INFO(LOG_MOD_GENERIC, "- second model crop time: %d msec\n", second_crop_time);
    res_time = xTaskGetTickCount();
#endif
    /* Step 2: Resize (in-place) */
    resize_bayer_gbrg(frame, crop_w, crop_h, output_buffer, track_size, track_size);

#if UC_PROFILING_INFO
    res_time = xTaskGetTickCount() - res_time;
    LOG_INFO(LOG_MOD_GENERIC, "- second model resize time: %d msec\n", res_time);
#endif

    return 0;
}
/**
 * \brief Implements a simple object tracker based on bounding box detections.
 *
 * This function attempts to track a single object across frames using detected bounding boxes.
 * It handles cases where no detections are present, initializes tracking for the largest
 * detected box if no object is currently tracked, and tries to re-acquire a lost track
 * based on proximity. If an object is missed for more than 'max_missing' consecutive frames,
 * the track is cleared or reinitialized.
 *
 * \param boxes Array of detected bounding boxes in the current frame.
 * \param num_boxes The number of detected bounding boxes in the 'boxes' array.
 * \param tracked_box Pointer to the bounding_box_t structure representing the state 
 * of the tracked object.
 * This is an input/output parameter: it holds the previous state and is updated with the new state.
 * \param missing_count Pointer to an integer that tracks the number of consecutive frames
 * the tracked object has been missing. This is an input/output parameter.
 * \param max_missing The maximum number of consecutive frames an object can be missed before
 * its track is considered lost and cleared or reinitialized.
 * \param move_factor A float factor used to determine the maximum allowed movement distance
 * for re-acquiring a tracked box based on its mean size.
 *
 * \return Returns 1 if a box is currently being tracked and should be drawn, 0 otherwise.
 */
int simple_tracker(bounding_box_t boxes[], int num_boxes, bounding_box_t* tracked_box,
                   int* missing_count, int max_missing, float move_factor) 
{
    if (tracked_box == NULL || missing_count == NULL || max_missing < 0 || move_factor < 0.0f) {
        return 0;
    }
    /* --- Case A: No detections this frame */
    if (num_boxes == 0) {
        (*missing_count)++;
        tracked_box->keep = false;
        if (*missing_count > max_missing) {
            *tracked_box = (bounding_box_t){0};  /* clear tracking */
        }
        return 0; /* nothing to draw */
    }

    /* --- Case B: No prior tracked box (start tracking the largest) */
    if (tracked_box->keep == false) {
        float max_area = -1.0f;
        int largest_idx = -1;

        for (int i = 0; i < num_boxes; i++) {
            float w = boxes[i].x2 - boxes[i].x1;
            float h = boxes[i].y2 - boxes[i].y1;
            float area = w * h;
            if (area > max_area) {
                max_area = area;
                largest_idx = i;
            }
        }

        if (largest_idx >= 0) {
            *tracked_box = boxes[largest_idx];
            tracked_box->keep = true;
            *missing_count = 0;
            return 1; /* draw this box */
        }
        return 0;
    }

    /* --- Case C: Try to re-acquire based on distance */
    float prev_cx = (tracked_box->x1 + tracked_box->x2) / 2.0f;
    float prev_cy = (tracked_box->y1 + tracked_box->y2) / 2.0f;
    float w = tracked_box->x2 - tracked_box->x1;
    float h = tracked_box->y2 - tracked_box->y1;
    float mean_size = (w + h) / 2.0f;
    float allowed_move = move_factor * mean_size;

    int closest_idx = -1;   
    float closest_dist = FLT_MAX;

    for (int i = 0; i < num_boxes; i++) {
        float cx = (boxes[i].x1 + boxes[i].x2) / 2.0f;
        float cy = (boxes[i].y1 + boxes[i].y2) / 2.0f;
        float dist = sqrtf((cx - prev_cx)*(cx - prev_cx) + (cy - prev_cy)*(cy - prev_cy));
        if (dist < closest_dist) {
            closest_dist = dist;
            closest_idx = i;
        }
    }

    if (closest_dist <= allowed_move && closest_idx >= 0) {
        *tracked_box = boxes[closest_idx];
        tracked_box->keep = true;
        *missing_count = 0;
        return 1;
    }

    /* --- Case D: Missed this frame */
    (*missing_count)++;
    if (*missing_count <= max_missing) {
        return 0; /* hold current box, don't draw */
    }

    /* --- Case E: Too many misses -> reset or reacquire */
    float max_area = -1.0f;
    int largest_idx = -1;

    for (int i = 0; i < num_boxes; i++) {
        float w_box = boxes[i].x2 - boxes[i].x1; /* Renamed to avoid conflict with outer 'w' */
        float h_box = boxes[i].y2 - boxes[i].y1; /* Renamed to avoid conflict with outer 'h' */
        float area = w_box * h_box;
        if (area > max_area) {
            max_area = area;
            largest_idx = i;
        }
    }

    if (largest_idx >= 0) {
        *tracked_box = boxes[largest_idx];
        tracked_box->keep = true;
        *missing_count = 0;
        return 1;
    }

    /* fallback (shouldn’t hit here normally) */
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
 * \return Returns 0 on successful retrieval and dequantization, or -1 if failure occurs.
 */
static int32_t get_box_coords(tens_params_t *params, int index, float *x, float *y)
{
    if (!params || !params->output || !x || !y) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_box_coords(): Null pointer argument.\n");
        return -1;
    }

    if (params->dim_len < 2 || index < 0 || index >= params->dim[1]) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_box_coords():  \
		  Index %d out of bounds or invalid dimensions.\n", index);
        return -1;
    }

    int8_t *data = params->output;
    *x = ((float)data[index * 2 + 0] - params->offset) * params->scale;
    *y = ((float)data[index * 2 + 1] - params->offset) * params->scale;

    return 0;
}

/**
 * \brief Retrieves and dequantizes all class probabilities for a specific bounding box 
 * from the model output.
 *
 * This function reads the quantized class confidence scores for a given
 * bounding box at the specified index from the output buffer. It then
 * dequantizes each score using the offset and scale provided in the
 * `tens_params_t` structure, storing the resulting floating-point
 * probabilities in the `class_probs` array.
 *
 * \param params Pointer to the `tens_params_t` structure containing the raw
 * output data buffer (`params->output`), the quantization `offset`, and `scale`.
 * \param box_index The zero-based index of the bounding box within the model's
 * output for which to retrieve the class probabilities.
 * \param num_classes The total number of output classes the model predicts.
 * \param class_probs Pointer to a float array where the dequantized class
 * probabilities will be stored. This array must be pre-allocated by the caller
 * to a size of at least `num_classes`.
 *
 * \return Returns 0 on successful retrieval and dequantization, or -1 if failure occurs.
 */
static int32_t get_all_cls(tens_params_t *params, int box_index, \
			   int num_classes, float *class_probs)
{
    if (!params || !params->output || !class_probs) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_all_cls(): Null pointer argument.\n");
        return -1;
    }

    if (params->dim_len < 3 || 
        params->dim[0] != 1 || 
        params->dim[2] != num_classes) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_all_cls(): Invalid tensor shape.\n");
        return -1;
    }

    int num_boxes = params->dim[1];

    if (box_index < 0 || box_index >= num_boxes) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_all_cls(): Invalid box index %d.\n", box_index);
        return -1;
    }

    const int8_t *data = params->output;
    int base_index = box_index * num_classes;

    for (int c = 0; c < num_classes; c++) {
        int8_t qval = data[base_index + c];
        class_probs[c] = ((float)qval - params->offset) * params->scale;
    }

    return 0;
}

/**
 * \brief Retrieves and dequantizes keypoint coordinates for a specific bounding box.
 *
 * This function extracts the quantized X and Y keypoint values from the model's output
 * buffer for the specified bounding box index. It then applies the dequantization
 * process using the offset and scale from the `tens_params_t` structure to compute
 * the floating-point coordinates.
 *
 * \param params Pointer to the `tens_params_t` structure containing the raw output
 * buffer (`params->output`), quantization `offset`, and `scale`.
 * \param box_index The zero-based index of the bounding box for which to retrieve
 * the keypoint coordinates.
 * \param x Pointer to a float variable where the dequantized X coordinate will be stored.
 * \param y Pointer to a float variable where the dequantized Y coordinate will be stored.
 *
 * \return Returns 0 on successful extraction and dequantization, or -1 if any input is invalid.
 */
static int32_t get_keypoint_coords(tens_params_t *params, int box_index, float *x, float *y)
{
    if (!params || !params->output || !x || !y) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_coords: Null input.\n");
        return -1;
    }

    if (box_index < 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_coords: Invalid box index.\n");
        return -1;
    }

    int base_offset = box_index * 2;
    *x = ((float)params->output[base_offset] - params->offset) * params->scale;
    *y = ((float)params->output[base_offset + 1] - params->offset) * params->scale;
    return 0;
}

/**
 * \brief Retrieves and dequantizes the precision value for a specific keypoint.
 *
 * This function reads the quantized precision value associated with a given
 * keypoint index from the model's output buffer. It then dequantizes the value
 * using the offset and scale defined in the `tens_params_t` structure and stores
 * the result in the provided `precision` variable.
 *
 * \param params Pointer to the `tens_params_t` structure containing the raw output
 * buffer (`params->output`), quantization `offset`, and `scale`.
 * \param box_index The zero-based index of the keypoint whose precision is to be retrieved.
 * \param precision Pointer to a float variable where the dequantized precision 
 * value will be stored.
 *
 * \return Returns 0 on successful extraction and dequantization, or -1 if any input is invalid.
 */
static int32_t get_keypoint_precision(tens_params_t *params, int box_index, float *precision)
{
    if (!params || !params->output || !precision) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_precision: Null input.\n");
        return -1;
    }

    if (box_index < 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_keypoint_precision: Invalid box index.\n");
        return -1;
    }

    int base_offset = box_index;
    *precision = ((float)params->output[base_offset] - params->offset) * params->scale;
    return 0;
}

/**
 * \brief Post-processes the output tensors to extract final bounding boxes using NMS.
 *
 * This function takes the raw output tensors (bounding box and confidence scores) from the
 * inference engine, filters the boxes based on a confidence threshold, and applies
 * Non-Maximum Suppression (NMS) to eliminate redundant detections. The function supports
 * HD model configurations.
 *
 * \param None
 * 
 * \return The number of bounding boxes remaining after NMS.
 */
static int32_t hand_gesture_detection_post_process()
{
    int num_boxes;
    int valid_detections = 0;
    int track_size = CONFIG_APP_TRACKED_SIZE;
    /* Adjust this factor to control how far the box can move before being considered lost */
    float move_factor = CONFIG_APP_MOVE_FACTOR; 
    int box, pos, i, tracked_box_idx;
    float x1, y1, x2, y2, cls;
    float kptx, kpty, kpt_conf;
    float box_scale;
    int class_id;
    int num_nms_bbox;
    static bool is_initialized = false;
    usb_cdc *p_cdc_dev_320 = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
#if UC_PROFILING_INFO
    TickType_t hd_pp_time, second_pp_time, tracker_time, second_infer_time , second_prep_time, \
	read_time;
#endif

    if (disable_roi_tracking || !tracked_box.keep) {
#if UC_PROFILING_INFO
        hd_pp_time = xTaskGetTickCount();
#endif
        if (!g_all_tens_params) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_all_tens_params is NULL.\n");
            return -1;
        }

        g_box1_params = &g_all_tens_params[1];
        g_box2_params = &g_all_tens_params[3];
        g_cls_params  = &g_all_tens_params[4];
        g_pres_params = &g_all_tens_params[0];
        g_kpt_params  = &g_all_tens_params[2];

        if (!g_box1_params || !g_box2_params || !g_cls_params) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: One or more tensor pointers are NULL.\n");
            return -1;
        }

        if (g_box1_params->dim_len < 2 || g_box1_params->dim[1] <= 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: Invalid box tensor dimensions.\n");
            return -1;
        }

        num_boxes = g_box1_params->dim[1];

        if (!is_initialized) {
            if (!g_nms_params) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_nms_params is NULL.\n");
                return -1;
            }

            initialize_nms_params();
            is_initialized = true;
        }

        if (!g_nms_params->p_filtered_matrix || !g_nms_params->p_processing_matrix) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: NMS matrices not initialized.\n");
            return -1;
        }

        g_nms_params->p_filtered_matrix->rows = 0;
        g_nms_params->p_processing_matrix->rows = 0;
        g_output_matrix.rows = 0;

        for (box = 0; box < num_boxes; box++) {
            if (get_all_cls(g_cls_params, box, CONFIG_APP_MAX_CLASSES, class_prob) != 0) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_cls failed at index %d\n", box);
                continue;
            }
            cls = class_prob[0];
            class_id = 0;
            for(int class = 0; class < CONFIG_APP_MAX_CLASSES; class++) {
                if(class_prob[class] > cls) {
                    cls = class_prob[class];
                    class_id = class;
                }
            }

            if (cls > g_nms_params->conf_thresh) {
                if (get_box_coords(g_box1_params, box, &x2, &y2) != 0 ||
                    get_box_coords(g_box2_params, box, &x1, &y1) != 0) {
                    LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_box_coords \
		              failed at index %d\n", box);
                    continue;
                }
                if (get_keypoint_coords(g_kpt_params, box, &kptx, &kpty) != 0 ||
                    get_keypoint_precision(g_pres_params, box, &kpt_conf) != 0) {
                    LOG_ERROR(LOG_MOD_GENERIC, "post_process: keypoint extraction \
                              failed at box index %d\n", box);
                    continue;
                }

                pos = valid_detections * NMS_COLOMNS;

                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_TOP]    =  x1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_TOP]    =  y1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_BOTTOM] =  x2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_BOTTOM] =  y2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_CONF]     =  cls;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_ORG_IDX]  =  box;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_CLS_IDX]  =  class_id;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_X]    =  kptx;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_Y]    =  kpty;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_CONF] =  kpt_conf;

                valid_detections++;

                if (valid_detections >= g_nms_params->max_detections) {
                    break;
		}
            }
        }

        g_nms_params->p_filtered_matrix->rows = valid_detections;
        g_nms_params->p_filtered_matrix->cols = NMS_COLOMNS;

        if (valid_detections == 0) {
            num_nms_bbox = 0;
            g_nms_params->p_filtered_matrix->rows = 0;
        }
        if (valid_detections != 0){
            nms(&g_output_matrix);
            num_nms_bbox = g_output_matrix.rows;
            num_bbox = num_nms_bbox;

            for (i = 0; i < num_nms_bbox; i++) {
                pos = i * NMS_COLOMNS;
                bbox[i].x1 = g_output_matrix.p_array[pos + NMS_X_TOP];
                bbox[i].y1 = g_output_matrix.p_array[pos + NMS_Y_TOP];
                bbox[i].x2 = g_output_matrix.p_array[pos + NMS_X_BOTTOM];
                bbox[i].y2 = g_output_matrix.p_array[pos + NMS_Y_BOTTOM];
                bbox[i].cls = g_output_matrix.p_array[pos + NMS_CONF];
                bbox[i].idx = g_output_matrix.p_array[pos + NMS_ORG_IDX];
                bbox[i].class_id = g_output_matrix.p_array[pos + NMS_CLS_IDX];
                bbox[i].kptx = g_output_matrix.p_array[pos + NMS_KPT_X];
                bbox[i].kpty = g_output_matrix.p_array[pos + NMS_KPT_Y];
                bbox[i].kpt_conf = g_output_matrix.p_array[pos + NMS_KPT_CONF];
                bbox[i].keep = true;
            }
        }
        flash_read_st = 1;
#if UC_PROFILING_INFO
        hd_pp_time = xTaskGetTickCount() - hd_pp_time;
#endif
    /* 320x320 Model Processing */ 
    } else {
	/* Load Model Weights from Flash to SRAM */
        if(flash_read_st) {

#if UC_PROFILING_INFO
            read_time = xTaskGetTickCount();
#endif

            auto_read_second_model_weights_from_flash(START_ADDR, END_ADDR, second_model_weights);

#if UC_PROFILING_INFO
            LOG_INFO(LOG_MOD_FLASH_AUX, "Flash read time: %d ms\n", \
		     xTaskGetTickCount() - read_time);
#endif

            flash_read_st = 0;
        }
#if UC_PROFILING_INFO
        second_prep_time = xTaskGetTickCount(); 
#endif
        int original_side, x_min, y_min, x_max, y_max;
        int status = detect_with_crop(image_frame, CONFIG_APP_MODEL_INPUT_WIDTH, CONFIG_APP_MODEL_INPUT_HEIGHT,     \
			              tracked_box, CONFIG_APP_MOVE_FACTOR, CONFIG_APP_TRACKED_SIZE, &original_side, \
				      &x_min, &y_min, &x_max, &y_max);
        if (status < 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "detect_with_crop failed with status %d\n", status);
            return 0;
        }

#if UC_PROFILING_INFO
        LOG_INFO(LOG_MOD_GENERIC, "next second model image send \n");
#endif


#if UC_PROFILING_INFO
        second_prep_time = xTaskGetTickCount() - second_prep_time;
        LOG_INFO(LOG_MOD_GENERIC, "- Preprocess time second model: %d msec\n", second_prep_time);
#endif
        if(image_send == CONFIG_APP_LOW_RESOLUTION_MODE) {
#if UC_PROFILING_INFO
            image_send_time = xTaskGetTickCount();
#endif
            if (usb_cdc_is_online(p_cdc_dev_320)) {
		/* image frame should be sent to host before padding */
                usb_send_image_320_320(p_cdc_dev_320, output_buffer);
            }

#if UC_PROFILING_INFO
            image_send_time = xTaskGetTickCount() - image_send_time;
            LOG_INFO(LOG_MOD_GENERIC,"320x320 image send time %d\n",image_send_time);
#endif
        }

#if UC_PROFILING_INFO
        second_infer_time = xTaskGetTickCount();
        LOG_INFO(LOG_MOD_GENERIC,"second model inference profiling\n");
#endif

        if(infer_run_320_320(output_buffer, NULL) != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection - infer_run_320_320 failed\n");
            return 0;
        }
#if UC_PROFILING_INFO
        capture_time = xTaskGetTickCount();
#endif     
        image_proc_trigger_capture(handle_rx);
        if(infer_320_320_complete() != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection - \
                      infer_run_320_320_complete failed\n");
            return 0;
        }

#if UC_PROFILING_INFO
        second_infer_time = xTaskGetTickCount() - second_infer_time;
        LOG_INFO(LOG_MOD_GENERIC, "- Infer time second model: %d msec\n", second_infer_time);

#endif

#if UC_PROFILING_INFO
        second_pp_time = xTaskGetTickCount();
#endif
        if (!g_all_tens_params) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_all_tens_params is NULL.\n");
            return -1;
        }

        g_box1_params = &g_all_tens_params[1];
        g_box2_params = &g_all_tens_params[3];
        g_cls_params  = &g_all_tens_params[4];
        g_pres_params = &g_all_tens_params[0];
        g_kpt_params  = &g_all_tens_params[2];

        if (!g_box1_params || !g_box2_params || !g_cls_params) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: One or more tensor pointers are NULL.\n");
            return -1;
        }

        if (g_box1_params->dim_len < 2 || g_box1_params->dim[1] <= 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: Invalid box tensor dimensions.\n");
            return -1;
        }

        num_boxes = g_box1_params->dim[1];

        if (!is_initialized) {
            if (!g_nms_params) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_nms_params is NULL.\n");
                return -1;
            }

            initialize_nms_params();
            is_initialized = true;
        }

        if (!g_nms_params->p_filtered_matrix || !g_nms_params->p_processing_matrix) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: NMS matrices not initialized.\n");
            return -1;
        }

        g_nms_params->p_filtered_matrix->rows = 0;
        g_nms_params->p_processing_matrix->rows = 0;
        g_output_matrix.rows = 0;

        for (box = 0; box < num_boxes; box++) {
            if (get_all_cls(g_cls_params, box, CONFIG_APP_MAX_CLASSES, class_prob) != 0) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_cls failed at index %d\n", box);
                continue;
            }
            class_id = 0;
            cls = class_prob[0];
            for(int class = 0; class < CONFIG_APP_MAX_CLASSES; class++) {
                if(class_prob[class] > cls) {
                    cls = class_prob[class];
                    class_id = class;
                }
            }

            if (cls > g_nms_params->conf_thresh) {
                if (get_box_coords(g_box1_params, box, &x2, &y2) != 0 ||
                    get_box_coords(g_box2_params, box, &x1, &y1) != 0) {
                    LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_box_coords \
			      failed at index %d\n", box);
                    continue;
                }
                if (get_keypoint_coords(g_kpt_params, box, &kptx, &kpty) != 0 ||
                    get_keypoint_precision(g_pres_params, box, &kpt_conf) != 0) {
                    LOG_ERROR(LOG_MOD_GENERIC, "post_process: keypoint extraction \
			      failed at box index %d\n", box);
                    continue;
                }

                pos = valid_detections * NMS_COLOMNS;

                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_TOP]    = x1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_TOP]    = y1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_BOTTOM] = x2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_BOTTOM] = y2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_CONF]     = cls;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_ORG_IDX] =  box;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_CLS_IDX] =  class_id;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_X]    =  kptx;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_Y]    =  kpty;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_KPT_CONF]  =  kpt_conf;
                valid_detections++;

                if (valid_detections >= g_nms_params->max_detections) {
                    break;
		}
            }
        }

        g_nms_params->p_filtered_matrix->rows = valid_detections;
        g_nms_params->p_filtered_matrix->cols = NMS_COLOMNS;

        if (valid_detections == 0) {
            num_nms_bbox = 0;
            g_nms_params->p_filtered_matrix->rows = 0;
        }

        if (valid_detections != 0) {

            nms(&g_output_matrix);
    
            num_nms_bbox = g_output_matrix.rows;
            num_bbox = num_nms_bbox;
    
            for (i = 0; i < num_nms_bbox; i++) {
                pos = i * NMS_COLOMNS;
                bbox[i].x1 = g_output_matrix.p_array[pos + NMS_X_TOP];
                bbox[i].y1 = g_output_matrix.p_array[pos + NMS_Y_TOP];
                bbox[i].x2 = g_output_matrix.p_array[pos + NMS_X_BOTTOM];
                bbox[i].y2 = g_output_matrix.p_array[pos + NMS_Y_BOTTOM];
                bbox[i].cls = g_output_matrix.p_array[pos + NMS_CONF];
                bbox[i].idx = g_output_matrix.p_array[pos + NMS_ORG_IDX];
                bbox[i].class_id = g_output_matrix.p_array[pos + NMS_CLS_IDX];
                bbox[i].kptx = g_output_matrix.p_array[pos + NMS_KPT_X];
                bbox[i].kpty = g_output_matrix.p_array[pos + NMS_KPT_Y];
                bbox[i].kpt_conf = g_output_matrix.p_array[pos + NMS_KPT_CONF];
                bbox[i].keep = true;
            }
            box_scale = original_side / (float)track_size;
            for(int i=0; i < num_nms_bbox; i++) {
                bbox[i].x1 = bbox[i].x1 * box_scale + x_min;
                bbox[i].y1 = bbox[i].y1 * box_scale + y_min;
                bbox[i].x2 = bbox[i].x2 * box_scale + x_min;
                bbox[i].y2 = bbox[i].y2 * box_scale + y_min;
                bbox[i].kptx = bbox[i].kptx * box_scale + x_min;
                bbox[i].kpty = bbox[i].kpty * box_scale + y_min;
            }
            roi_tracking_enabled = true; /* Enable tracking after processing the second model */
        }
#if UC_PROFILING_INFO
        second_pp_time = xTaskGetTickCount() - second_pp_time; 
#endif
    }
#if UC_PROFILING_INFO
    tracker_time = xTaskGetTickCount();
#endif
    tracked_box_idx = simple_tracker(bbox, num_nms_bbox, &tracked_box, &missing_count, 
		     		     CONFIG_APP_MAX_MISSING_FRAMES, CONFIG_APP_MOVE_FACTOR);
#if UC_PROFILING_INFO
    tracker_time = xTaskGetTickCount() - tracker_time;
    LOG_INFO(LOG_MOD_GENERIC, "----- tracker time: %d msec\n", tracker_time);
    hd_pp_time = hd_pp_time +   tracker_time;
    LOG_INFO(LOG_MOD_GENERIC, "- First model PP time: %d msec\n", hd_pp_time);
    second_pp_time = second_pp_time + tracker_time; 
    LOG_INFO(LOG_MOD_GENERIC, "- Second model PP time: %d msec\n", second_pp_time);
#endif
    if (tracked_box.keep) {
        parallel_capture_count++;
        return 1;  
    } else {
        parallel_capture_count = 0;
        return 0;
    }
}

/**
 * \brief Sends hand gesture detection result metadata over USB CDC.
 *
 * \param num_of_detections
 *
 * \return None.
 */
static void application_post_process(int num_of_detections)
{
    char void_metadata[CONFIG_APP_META_DATA_LENGTH] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    char void_metadata_1[CONFIG_APP_META_DATA_LENGTH];
    char void_metadata_2[CONFIG_APP_META_DATA_LENGTH];
    char void_metadata_3[CONFIG_APP_META_DATA_LENGTH];
    /* CONFIG_APP_META_DATA_LENGTH represents the length of the metadata */
    char metadata[CONFIG_APP_META_DATA_LENGTH] = {0}; 
    char class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH]; 
    int j;
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
    const char* no_detection_metadata = NULL;

    snprintf(void_metadata_1, sizeof(void_metadata_1),
             "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0] END",
             CONFIG_APP_FRAME_ID_SMART_TV_CONTROL_MODE, usecase_id);

    snprintf(void_metadata_2, sizeof(void_metadata_2),
             "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0] END",
             CONFIG_APP_FRAME_ID_TEXT_ONLY_MODE, usecase_id);

    snprintf(void_metadata_3, sizeof(void_metadata_3),
             "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0] END",
             CONFIG_APP_FRAME_ID_320_MODE, usecase_id);

    if (num_of_detections < 0) {
        return;
    }
    if (num_of_detections == 0) {
        LOG_INFO(LOG_MOD_GENERIC, "No hand detected.\n");
        const char* metadata = NULL;

        if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
            no_detection_metadata = void_metadata;
        } else if (image_send == CONFIG_APP_LOW_RESOLUTION_MODE) {
            no_detection_metadata = void_metadata_3;
        } else if (image_send == CONFIG_APP_SMART_TV_MODE) {
            no_detection_metadata = void_metadata_1;
        } else if (image_send == CONFIG_APP_TEXT_MODE) {
            no_detection_metadata = void_metadata_2;
        }

        if (no_detection_metadata != NULL) {
            usb_cdc_write_string(p_cdc_dev, no_detection_metadata);

            if (image_send == CONFIG_APP_SMART_TV_MODE || image_send == CONFIG_APP_HIGH_RESOLUTION_MODE || \
		image_send == CONFIG_APP_LOW_RESOLUTION_MODE || image_send == CONFIG_APP_TEXT_MODE) {
                return;
            }
        }
    }
    if (tracked_box.class_id >= 0 && tracked_box.class_id < CONFIG_APP_MAX_CLASSES) {
        strncpy(class_name, class_labels[tracked_box.class_id], CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1);
        class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1] = '\0';  /* Ensure null-termination */
    } else {
        strncpy(class_name, " ", CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1);
        class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1] = '\0';
    }
    LOG_INFO(
        LOG_MOD_GENERIC,
        "Hand Gesture Detection: %s | %3.3f | [%3.3f, %3.3f]\n",
        class_name, tracked_box.cls, tracked_box.kptx, tracked_box.kpty
    );
    
    usb_cdc_write_string(p_cdc_dev, "BoundingBox ");
    if(image_send == CONFIG_APP_HIGH_RESOLUTION_MODE || image_send == CONFIG_APP_LOW_RESOLUTION_MODE){
        snprintf(
            metadata, sizeof(metadata),
            "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s, %3.3f, %3.3f, %3.3f] ",
            frame_id,
            tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2,
            tracked_box.cls, tracked_box.class_id, usecase_id, class_name, tracked_box.kptx, \
	    tracked_box.kpty, tracked_box.kpt_conf
        );
    }
    else if (image_send == CONFIG_APP_SMART_TV_MODE) {
        snprintf(
            metadata, sizeof(metadata),
            "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s, %3.3f, %3.3f, %3.3f] ",
            CONFIG_APP_FRAME_ID_SMART_TV_CONTROL_MODE,
            tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2,
            tracked_box.cls, tracked_box.class_id, usecase_id, class_name, tracked_box.kptx, \
	    tracked_box.kpty, tracked_box.kpt_conf
        ); 
    }
    else if (image_send == CONFIG_APP_TEXT_MODE) {
        snprintf(
            metadata, sizeof(metadata),
            "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s, %3.3f, %3.3f, %3.3f] ",
            CONFIG_APP_FRAME_ID_TEXT_ONLY_MODE,
            tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2,
            tracked_box.cls, tracked_box.class_id, usecase_id, class_name, tracked_box.kptx, \
	    tracked_box.kpty, tracked_box.kpt_conf
        );
    }
    metadata[CONFIG_APP_META_DATA_LENGTH - 1] = '\0';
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
    int rgb_size = 0;
    uc_message_t message;
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
        
#if CONFIG_HD_MODEL
    in_out_sizes_t crop_size = {.input_width = CONFIG_APP_CAPTURE_FRAME_WIDTH, .input_height = IMAGE_HEIGHT,
        .output_width = CONFIG_APP_MODEL_INPUT_WIDTH , .output_height = CONFIG_APP_MODEL_INPUT_HEIGHT};
#endif


#if UC_PROFILING_INFO
    TickType_t fe_time, crop_time, first_quantization_time, uc_flow_time;
#endif

    while (1) {
	/* Wait for a new frame */
        if (xQueueReceive(fe_message_queue, &message, portMAX_DELAY) == pdPASS) {
            switch (message.command) {
                case UC_HAND_GESTURE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Hand gesture detection - FE task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    fe_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_HAND_GESTURE_DETECTION_COMMAND_RUN:
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if ((disable_roi_tracking || !tracked_box.keep || \
                         parallel_capture_count == 1) && (!parallel_frame_check)) {
#if UC_PROFILING_INFO
                        capture_time = xTaskGetTickCount();
#endif                       
                        /* Capture first camera frame */
                        image_proc_trigger_capture(handle_rx); /* Image PROC */
                    }
		    /* Wait until camera frame is ready */
                    if (xSemaphoreTake(g_irq_mutex, CONFIG_APP_MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != \
			pdPASS) {
			/* MIPI CSI error, reset the EVB to recover */
                        LOG_ERROR(LOG_MOD_GENERIC, "EOF IS STUCK\r\n");
                        continue;
                    }

#if UC_PROFILING_INFO
                    uc_flow_time = xTaskGetTickCount() - uc_flow_time;
                    LOG_INFO(LOG_MOD_GENERIC, "----- Total use case flow time: %u msec\n", \
	            uc_flow_time);
                    uc_flow_time = xTaskGetTickCount();
                    LOG_INFO(LOG_MOD_GENERIC, "Profiling information:\n");
                    crop_time = xTaskGetTickCount();
                    fe_time = xTaskGetTickCount();
                    LOG_INFO(LOG_MOD_GENERIC, "----- Frame capture time: %u msec\n", capture_time);
#endif
                    image_crop(crop_size, image_frame);
#if UC_PROFILING_INFO
                    crop_time = xTaskGetTickCount() - crop_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "- First model Crop time: %d msec\n", crop_time);
                    image_send_time = xTaskGetTickCount();
#endif

                    if(image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
			    /* image frame should be sent to host before padding */
                            usb_send_image(p_cdc_dev, image_frame);
                        }
                    } else if(image_send == CONFIG_APP_SMART_TV_MODE || image_send == CONFIG_APP_TEXT_MODE) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
			    /* image frame should be sent to host before padding */
                            usb_send_blank_image(p_cdc_dev, blank_image);
                        }
                    } else if (image_send == CONFIG_APP_LOW_RESOLUTION_MODE) {
                        if (disable_roi_tracking || !tracked_box.keep) {
                            if (usb_cdc_is_online(p_cdc_dev)) {
				/* image frame should be sent to host before padding */
                                usb_send_blank_image(p_cdc_dev, blank_image);
                            }
                        }
                    }
#if UC_PROFILING_INFO
                     image_send_time = xTaskGetTickCount() - image_send_time;
                     LOG_DEBUG(LOG_MOD_GENERIC, \
			       "----- USB Image send time: %d msec\n", image_send_time);
#endif
                    if (disable_roi_tracking || !tracked_box.keep) {
#if UC_PROFILING_INFO
                        first_quantization_time = xTaskGetTickCount();
#endif
                        parallel_frame_check = 0;
                        rgb = infer_init(&rgb_size, HAND_GESTURE_DETECTION_HD_MODEL);
#if UC_PROFILING_INFO
                        LOG_INFO(LOG_MOD_GENERIC,"Address for rgb_data:%p\n",(void *)rgb); 
#endif
                        for (int i = 0; i < CONFIG_APP_MODEL_INPUT_WIDTH * CONFIG_APP_MODEL_INPUT_HEIGHT; i++) {
			    /* Copy the cropped image to rgb buffer */
                            rgb[i] = (int8_t)(image_frame[i] - CONFIG_APP_IMAGE_ZERO_POINT );
                        }
#if UC_PROFILING_INFO
                        first_quantization_time = xTaskGetTickCount() - first_quantization_time;
                        LOG_INFO(LOG_MOD_GENERIC, \
		                 "- First model Quantization time: %d msec\n", first_quantization_time);
#endif
                    }
                    
#if UC_PROFILING_INFO
                    fe_time = xTaskGetTickCount() - fe_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, \
		              "- First model Pre process time: %d msec\n", fe_time);
#endif /* UC_PROFILING_INFO */


#elif !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
                            usb_send_image(p_cdc_dev, static_image);
                        }
                    }
                    rgb = infer_init(&rgb_size,HAND_GESTURE_DETECTION_HD_MODEL);
                    for (int i = 0; i < CONFIG_APP_MODEL_INPUT_WIDTH * CONFIG_APP_MODEL_INPUT_HEIGHT; i++) {
			/* Copy the cropped image to rgb buffer */
                        rgb[i] = (int8_t)(static_image[i] - CONFIG_APP_IMAGE_ZERO_POINT); 
                    }

#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC,"Address for rgb_data:%p\n",(void *)rgb);
#endif

#endif
                    message.command = UC_HAND_GESTURE_DETECTION_COMMAND_RUN;
	    /* Run Neural Network task */
            if (xQueueSend(nn_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
		LOG_ERROR(LOG_MOD_GENERIC, \
		          "UC Hand gesture detection - FE: xQueueSend() failed, reached timeout.\n");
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
    if (infer_setup() != INFER_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection - infer_setup failed\n");
        return;
    }

    while (1) {
	/* Wait for a new model input */
        if (xQueueReceive(nn_message_queue, &message, portMAX_DELAY) == pdPASS) {
            switch (message.command) {
                case UC_HAND_GESTURE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Hand gesture detection - NN task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    nn_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_HAND_GESTURE_DETECTION_COMMAND_RUN:
#if UC_PROFILING_INFO
		    /* If ROI tracking is disabled or Tracked Box is None, HD Model will run */
                    if (disable_roi_tracking || !tracked_box.keep) {
                        nn_time = xTaskGetTickCount();
                    }
#endif  /* UC_PROFILING_INFO */
                    if (disable_roi_tracking || !tracked_box.keep) {
                        if (infer_run_hd(rgb, NULL) != INFER_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, \
				      "UC Hand gesture detection - infer_run_hd failed\n");
                            return;
                        }  	
                    }				
#if UC_PROFILING_INFO
                     if (disable_roi_tracking || !tracked_box.keep) { 
                        nn_time = xTaskGetTickCount() - nn_time;
                        LOG_DEBUG(LOG_MOD_GENERIC, \
	             	 	  "- Inference time first model: %d msec\n", nn_time);
                     }
#endif

                    message.command = UC_HAND_GESTURE_DETECTION_COMMAND_RUN;
		    /* Run Post Process task */
                    if (xQueueSend(pp_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
			LOG_ERROR(LOG_MOD_GENERIC, \
	  	        "UC Hand gesture detection - NN: xQueueSend() failed, reached timeout.\n");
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
    uint8_t reg_value = 0;
#if UC_PROFILING_INFO
    TickType_t pp_time;
#endif

    while (1) {
	/* Wait for a new model output */
        if (xQueueReceive(pp_message_queue, &message, portMAX_DELAY) == pdPASS) {
            switch (message.command) {
                case UC_HAND_GESTURE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Hand gesture detection - PP task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    pp_handle = NULL;
                    vTaskDelete(0);
                    return;

                case UC_HAND_GESTURE_DETECTION_COMMAND_RUN:
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount();
#endif
                    num_of_detections = hand_gesture_detection_post_process();
                    application_post_process(num_of_detections);
                    if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                        ++frame_id;
                    }

#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount() - pp_time;
#endif
#if !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                break;
#endif

                    message.command = UC_HAND_GESTURE_DETECTION_COMMAND_RUN;
		    /* Run Feature Extraction task */
                    if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
			LOG_ERROR(LOG_MOD_GENERIC, \
		        "UC Hand gesture detection - NN: xQueueSend() failed, reached timeout.\n");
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
	/* Wait for a runtime user command */
        if (xQueueReceive(control_message_queue, &message, portMAX_DELAY) == pdPASS) {
            switch (message.command) {
                case UC_HAND_GESTURE_DETECTION_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Hand gesture detection - Control task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    control_handle = NULL;
                    vTaskDelete(0);
                    return;

 		/* Change confidence threshold */
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CONFIDENCE_THRESHOLD:
                    memcpy(&params, message.data, sizeof(cmd_config_params));
                    if (params.thresh_small_bb) {
                        confidence_threshold = ((float)params.thresh_small_bb / 100);
                    }
                    LOG_INFO(LOG_MOD_GENERIC, \
			     "UC Hand gesture detection - New confidence threshold was configured.\n");
                    LOG_INFO(LOG_MOD_GENERIC, "Threshold value is: [%1.2f] .\n", confidence_threshold);
                    break;

		/* Change IOU threshold */
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_IOU_THRESHOLD:
                    memcpy(&params, message.data, sizeof(cmd_config_params));
                    if (params.thresh_small_bb) {
                        iou_threshold = ((float)params.thresh_small_bb / 100);
                    }
                    LOG_INFO(LOG_MOD_GENERIC, \
			     "UC Hand gesture detection - New IOU threshold was configured.\n");
                    LOG_INFO(LOG_MOD_GENERIC, "Threshold value is: [%1.2f] .\n", iou_threshold);
                    break;
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
		/* Change camera exposure */
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_EXPOSURE:
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, \
		            OV5647_DEFAULT_VALUE_CAMERA_EXPOSURE) != SENSOR_SUCCESS) {
			    LOG_ERROR(LOG_MOD_GENERIC, \
		            "UC Hand gesture detection - Camera configuration failed.\n");
                        } else {
			    LOG_INFO(LOG_MOD_GENERIC, \
			    "UC Hand gesture detection - Default camera exposure was restored.\n");
                        }
                    } else {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE, \
			    message.data[0]) != SENSOR_SUCCESS) {
			    LOG_ERROR(LOG_MOD_GENERIC, \
				      "UC Hand gesture detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, \
	 		             "UC Hand gesture detection - Camera exposure was \
				     set to %d.\n", message.data[0]);
                        }
                    }
                    break;

                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_GAIN:	/* Change camera gain */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, \
			    OV5647_DEFAULT_VALUE_CAMERA_GAIN) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, \
				      "UC Hand gesture detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, \
				     "UC Hand gesture detection - Default camera gain was restored.\n");
                        }
                    } else {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_MSB, \
			   ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >>    \
			   OV5647_CAMERA_GAIN_MSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, \
				      "UC Hand gesture detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, 						     \
				     "UC Hand gesture detection - Camera gain MSb was set to %d.\n", \
				      ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >> 	     \
				      OV5647_CAMERA_GAIN_MSB_SHIFT));
                        }
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB, \
			   ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) <<    \
			   OV5647_CAMERA_GAIN_LSB_SHIFT)) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, \
				      "UC Hand gesture detection - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC, \
				     "UC Hand gesture detection - Camera gain LSb was set to %d.\n", \
				     ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) <<  	     \
				     OV5647_CAMERA_GAIN_LSB_SHIFT));
                        }
                    }
                    break;

		/* Enable or Disable auto camera gain & exposure */
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable == 1) {
                        sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                                             OV5647_ENABLE_AUTO_GAIN_EXPOSURE);
                    } else {
                        sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                                             OV5647_DISABLE_AUTO_GAIN_EXPOSURE);
                    }
                    break;
		
		/* Flip camera image */
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_CAMERA_FLIP:
                    flip_value = (flipped ? OV5647_DISABLE_FLIP : OV5647_ENABLE_FLIP);
                    flipped = !flipped;
                    if(flipped) {
                        bayer_patern_type = INPUT_GRBG;    /* Change input pattern for demosaic */
                    } else {
                        bayer_patern_type = INPUT_BGGR;
                    }
                    LOG_INFO(LOG_MOD_GENERIC, \
			     "UC Hand gesture detection - Camera image was flipped.\n");
                    break;
#endif
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_IMAGE_SEND:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                        image_send = CONFIG_APP_HIGH_RESOLUTION_MODE;
                    } else if (enable_disable == CONFIG_APP_LOW_RESOLUTION_MODE) {
                        image_send = CONFIG_APP_LOW_RESOLUTION_MODE;
                    } else if (enable_disable == CONFIG_APP_SMART_TV_MODE) {
                        image_send = CONFIG_APP_SMART_TV_MODE;
                    } else if (enable_disable == CONFIG_APP_TEXT_MODE) {
                        image_send = CONFIG_APP_TEXT_MODE;
                    }
                    else {
                        LOG_DEBUG(LOG_MOD_GENERIC, "Invalid command\n");
                    }
                    break;
                case UC_HAND_GESTURE_DETECTION_COMMAND_CONFIG_AEC_CONTROL:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable == 1) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                            OV5647_ENABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
			    LOG_ERROR(LOG_MOD_GENERIC, "Camera auto gain exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a0f, 0x88) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }   
                        if (sensor_set_reg_value(0x3a10, 0x80) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1b, 0x88) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1e, 0x80) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        LOG_DEBUG(LOG_MOD_GENERIC, "AEC ENABLED\n");
                    } else if (enable_disable == 0) {
                        if (sensor_set_reg_value(0x3a0f, 0x58) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }   
                        if (sensor_set_reg_value(0x3a10, 0x50) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1b, 0x58) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1e, 0x50) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration failed.\n");
                        }
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                            OV5647_DISABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto gain exposure configuration failed.\n");
                        }
                        LOG_DEBUG(LOG_MOD_GENERIC, "AEC DISABLED\n");
                    } else {
                        LOG_DEBUG(LOG_MOD_GENERIC, "Invalid command\n");
                    }
                    break;
                default:
                    break;
            }
        }
    }
}


/**
 * \brief Create use case hand gesture detection data flow by configuring the required hardware
 *        and connecting tasks via queues (FE --> NN --> PP)
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_create()
{
    uint32_t wake_cause;
    uint32_t rc;
    uint8_t acl_val;
    frame_id = 0;
    if (fe_handle && nn_handle && pp_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Hand gesture detection was created already.\n");
        return HOST_API_RC_OK;
    }
    usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);
    g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED

    io_exp_configs pi4ioe5v6416_exp_config =
    {
        .i2c_instance = board_get_i2c_instance(),
        .expander_type = PI4IOE5V6416,
        .exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR,
        .gpio_id = 0,
        .value = 1,
        .port = 1
    };

    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); /* 3.3v en pin from expander */

    pi4ioe5v6416_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); /* shutdown pin from expander */

/* configure sensors */
#if CONFIG_SENSOR_OV5647
    rc = sensor_init_control(cold_wake_up_reason_e, ov05647_sensor_e); /* High FPS */
#endif

    if (rc != SENSOR_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_OK;
    }

    vTaskDelay(100);
    bayer_patern_type = INPUT_BGGR;
    handle_rx = -1;
    LOG_INFO(LOG_MOD_GENERIC, "Start MIPI CSI configuration\n");
    rc = image_process_config_start_receive(&handle_rx, eof_interrupt_cb);

    if (rc != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: MIPI CSI configuration failed.\n",  __func__);
        return HOST_API_RC_OK;
    }
    vTaskDelay(1000);
#else
    LOG_WARNING(LOG_MOD_GENERIC, "%s: Sensor was not configured!\n",  __func__);
#endif /* CONFIG_MODULE_IMAGE_SENSOR_ENABLED */

    if (fe_message_queue == NULL) {
        fe_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(fe_message_queue);
    }

    if (nn_message_queue == NULL) {
        nn_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(nn_message_queue);
    }

    if (pp_message_queue == NULL) {
        pp_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(pp_message_queue);
    }

    if (control_message_queue == NULL) {
        control_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    } else {
        xQueueReset(control_message_queue);
    }

    fe_handle = xTaskCreateStatic(
        fe_task,                                         /* Task function */
        "UC Hand gesture detection - Feature Extraction",/* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackFE,                                        /* Stack buffer */
        &xTaskBufferFE                                   /* Task control block (TCB) */
    );

    nn_handle = xTaskCreateStatic(
        nn_task,                                         /* Task function */
        "UC Hand gesture detection - Neural Network",    /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackNN,                                        /* Stack buffer */
        &xTaskBufferNN                                   /* Task control block (TCB) */
    );

    pp_handle = xTaskCreateStatic(
        pp_task,                                         /* Task function */
        "UC Hand gesture detection - Post Processing",   /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackPP,                                        /* Stack buffer */
        &xTaskBufferPP                                   /* Task control block (TCB) */
    );

    control_handle = xTaskCreateStatic(
        control_task,                                    /* Task function */
        "UC Hand gesture detection - Control",           /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                             /* Stack depth (in words) */
        NULL,                                            /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,                        /* Task priority */
        xStackControl,                                   /* Stack buffer */
        &xTaskBufferControl                              /* Task control block (TCB) */
    );
    
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Hand gesture detection - use case flow was created.\n");
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection creation Failed.\n");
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
usecase_status_t uc_hand_gesture_detection_start()
{
    uc_message_t message;
    message.command = UC_HAND_GESTURE_DETECTION_COMMAND_RUN;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
	/* Start data flow (FE --> NN --> PP) */
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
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
 * \brief Stop all tasks associated with hand gesture detection
 * 
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_stop()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Hand gesture detection - Stop all running tasks.\n");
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
usecase_status_t uc_hand_gesture_detection_resume()
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Hand gesture detection - Resume all running tasks.\n");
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
usecase_status_t uc_hand_gesture_detection_kill()
{
    uc_message_t message;
    message.command = UC_HAND_GESTURE_DETECTION_COMMAND_KILL;

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC Hand gesture detection - Kill all running tasks.\n");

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

        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to FE task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(nn_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to NN task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(pp_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to PP task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        if (xQueueSend(control_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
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
usecase_status_t uc_hand_gesture_detection_config(uc_message_t message)
{
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(control_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection is not running.\n");
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * @brief Prints name of the loaded application
 */
void uc_hand_gesture_detection_loaded_application(void)
{
    LOG_INFO(LOG_MOD_GENERIC, "UC Hand Gesture Detection\n");
}

/**
 * @brief Register hand gesture detection use case with the manager
 */
void uc_hand_gesture_detection_register(void)
{
    uc_operations_t ops = {
        .create = uc_hand_gesture_detection_create,
        .start = uc_hand_gesture_detection_start,
        .stop = uc_hand_gesture_detection_stop,
        .resume = uc_hand_gesture_detection_resume,
        .kill = uc_hand_gesture_detection_kill,
        .config = uc_hand_gesture_detection_config,
        .switch_gear = NULL,
        .send_jpeg = NULL,
        .config_programmer = NULL,
        .get_loaded_application = uc_hand_gesture_detection_loaded_application
    };

    uc_manager_register_usecase(USECASE_HAND_GESTURE_DETECTION, &ops);
}
