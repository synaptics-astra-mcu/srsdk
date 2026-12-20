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
 * \file uc_fid_hgd.c
 *
 * \brief This file contains all use-case person count tasks (FE, NN, PP)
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
#include "cache.h"
#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif
#if CONFIG_MODULE_LP_SENSE_ENABLED
#include "programmer_sense.h"
#endif
#include "usb.h"
#include "usb_cdc.h"
#include "dev_common.h"
#include "flash_aux.h"
#include "flash.h"
#include "uc_fid_hgd.h"
#include "demosaic.h"
#include "pre_process.h"
#include "nms.h"
#include <float.h>
#include <stdio.h>
#include <math.h>

/* **************************** Macro definitions ******************************* */

#define DEFAULT_TASK_PRIORITY    (tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY (tskIDLE_PRIORITY + 4)
#define DEFAULT_STACK_DEPTH      (8 * configMINIMAL_STACK_SIZE)


/* ---------------- Face ID + Hand Gesture Detection Thresholds & Parameters ---------------- */

#define MODEL_INPUT_SIZE  	      (CONFIG_APP_MODEL_INPUT_WIDTH * CONFIG_APP_MODEL_INPUT_HEIGHT)
/* Flash addresses for model weights */
#define INTER_TAB_SIZE                (1 << CONFIG_APP_INTER_BITS)
#define INTER_ROUNDING                (1 << (CONFIG_APP_INTER_BITS - 1))
/* Hand Gesture Detection Min and Max Frame Limits with no hands */
/* Visualization Modes */
/* UC flow Task Commands */
#define UC_FID_HGD_COMMAND_KILL                 0
#define UC_FID_HGD_COMMAND_RUN                  1
/* Control Task Commands */
#define UC_FID_HGD_COMMAND_KILL 				      0
#define UC_FID_HGD_COMMAND_CONFIG_CONFIDENCE_THRESHOLD 	              1
#define UC_FID_HGD_COMMAND_CONFIG_IOU_THRESHOLD 		      2
#define UC_FID_HGD_COMMAND_RESET_EMBEDDINGS 		              3
#define UC_FID_HGD_COMMAND_CONFIG_CAMERA_EXPOSURE 		      4
#define UC_FID_HGD_COMMAND_CONFIG_CAMERA_GAIN 		              5
#define UC_FID_HGD_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP 	              6
#define UC_FID_HGD_COMMAND_CONFIG_CAMERA_FLIP                         7
#define UC_FID_HGD_COMMAND_CONFIG_COS_SIM_THRESHOLD       	      8
#define UC_FID_HGD_COMMAND_CONFIG_EMBEDDINGS_TIMEOUT       	      9
#define UC_FID_HGD_COMMAND_CONFIG_MATCH_COUNT 		              10
#define UC_FID_HGD_COMMAND_CONFIG_BOX_SIZE_THRESH 		      11
#define UC_FID_HGD_COMMAND_CONFIG_SIDE_THRESH 		              12
#define UC_FID_HGD_COMMAND_CONFIG_MAE_THRESH 		              13
#define UC_FID_HGD_COMMAND_CONFIG_TEMPLATE_UPDATE_THRESH 	      14
#define UC_FID_HGD_COMMAND_CONFIG_NORM 			              15
#define UC_FID_HGD_COMMAND_CONFIG_BORDER_THRESH 		      16
#define UC_FID_HGD_COMMAND_CONFIG_SATURATION_THRESH 	              17
#define UC_FID_HGD_COMMAND_BORDER_CUTOFF_FLAG_ENABLE 	              18
#define UC_FID_HGD_COMMAND_SATURATION_FLAG_ENABLE 		      19
#define UC_FID_HGD_COMMAND_CONFIG_SYNATOOL 			      20
#define UC_FID_HGD_COMMAND_CONFIG_ENROLL_SIZE 		              21
#define UC_FID_HGD_COMMAND_CONFIG_CDC0_LOGS 		              22
#define UC_FID_HGD_COMMAND_AUTO_ENROL_ENABLE_DISABLE 	              23
#define UC_FID_HGD_COMMAND_ONE_FACE_ENROL 			      24
#define UC_FID_HGD_COMMAND_GET_INFO 			              25
#define UC_FID_HGD_COMMAND_CONFIG_IMAGE_SEND                          26
#define UC_FID_HGD_COMMAND_CONFIG_AEC_CONTROL                         27
#define UC_FID_HGD_COMMAND_CONFIG_FID_HGD_MODE_CONTROL                28
#define UC_FID_HGD_COMMAND_CONFIG_FRAME_THRESHOLD_SWITCH              29
#define UC_FID_HGD_COMMAND_CONFIG_MAX_FACES_TO_VERIFY                 30

/* *************************** Variable Definitions ***************************** */

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#if defined(__ARMCC_VERSION)
static uint8_t image_frame[IMAGE_FRAME_SIZE]
    __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static uint8_t image_frame[IMAGE_FRAME_SIZE] SRAM_DATA_ATTRIBUTE;
#endif
#endif

/**************************************************************
 * Tensor Arena Buffers
 **************************************************************/

extern uint8_t tensor_arena_fd[];     /**< Tensor arena for face detection */
extern uint8_t tensor_arena_kpt[];    /**< Tensor arena for keypoint model */

static int8_t *rgb     = (int8_t *) tensor_arena_fd;   /**< Face detection input buffer */
static int8_t *rgb_kpt = (int8_t *) tensor_arena_kpt;  /**< Keypoint model input buffer */
extern uint8_t* output_buffer;
extern uint8_t* second_model_weights;
/** Crop offset for centering face in input frame */
int crop_offset = (IMAGE_HEIGHT - CONFIG_APP_MODEL_INPUT_HEIGHT) / 2;

/**************************************************************
 * Global Flags and Counters
 **************************************************************/

int static_image_run_count = 0;         /**< Count of static image runs */
int infer_error_flag       = 0;         /**< Inference error flag */
int hgd_to_face_id_frame_threshold = 3; /**< Frames threshold for mode switch */

/**************************************************************
 * Face Enrolment Tracking
 **************************************************************/

int auto_enrol_flag      = 1;   /**< Flag to enable/disable enrolment */
int enrol_time           = 0;   /**< Custom enrolment duration */
int enroled_count        = 0;   /**< Count of enrolled faces (one_face_enrol) */
int status_flag          = 1;   /**< Face enrol status flag */
int num_faces            = 0;   /**< Number of faces to enrol (customizable) */
int face_enrol_count     = 0;   /**< Count of faces enrolled */
int enrol_flag           = 0;   /**< Name assigned flag */
int detect_flag          = 0;   /**< Face identified flag */
int frame_reg_count      = 0;   /**< Enrolment frame counter */
int frame_det_count      = 0;   /**< Detection frame counter */
int face_enrol_duration  = 0;   /**< Accumulated enrolment time */
int face_detect_duration = 0;   /**< Accumulated detection time */
int face_detect_flag     = 0;   /**< Detection timing flag */;
bool face_matched_in_frame = false; /**< Flag to indicate if a face matched in the current frame */
int max_faces_to_verify = CONFIG_APP_DEFAULT_NO_FACES_FOR_VERIFICATION;  /**< Max faces to verify per frame */

/** Face presence flags */
bool unnamed_face_present = false; /**< Flag for unnamed (no label) face */
bool known_face_present   = false; /**< Flag for known face */

/** Pointers for external configuration */
uint8_t *num_faces_ptr  = NULL; /**< Pointer for number of faces */
uint8_t *enrol_time_ptr = NULL; /**< Pointer for enrolment time */

/**************************************************************
 * Face Detection and Identification Parameters
 **************************************************************/

int num_nms_boxes          = 0;  /**< Number of NMS boxes */
int num_bbox               = 0;  /**< Number of detected bounding boxes */
int face_id_usecase_id     = 6;  /**< Use-case ID for Face ID + Hand Gesture Detection */

/**************************************************************
 * Thresholds & Hyperparameters
 **************************************************************/

float iou_threshold           = CONFIG_APP_IOU_THRESHOLD;         
float confidence_threshold    = CONFIG_APP_CONF_THRESHOLD;        
int abs_diff_thresh           = CONFIG_APP_ABS_DIFF_THRESHOLD; 
float enroll_cos              = CONFIG_APP_ENROLL_COS_THRESHOLD;
float detect_min_cos          = CONFIG_APP_DETECT_MIN_COS_THRESHOLD;
float enrol_min_cos           = CONFIG_APP_ENROL_MIN_COS_THRESHOLD;
float beta                    = CONFIG_APP_EMBEDDING_UPDATE_BETA;
float size_thresh             = CONFIG_APP_MIN_BOX_SIZE_THRESHOLD;
float enroll_size             = CONFIG_APP_MIN_ENROLL_SIZE;
int match_count_thresh        = CONFIG_APP_MATCH_COUNT_THRESHOLD;
int initial_timeout           = CONFIG_APP_INITIAL_TIMEOUT_FRAMES;
float mae_thresh              = CONFIG_APP_MAE_THRESHOLD;
float side_thresh             = CONFIG_APP_SIDE_RATIO_THRESHOLD;
float template_update_thresh  = CONFIG_APP_TEMPLATE_UPDATE_THRESHOLD;
float border_thresh           = CONFIG_APP_FACE_BORDER_THRESHOLD;
float saturation_thresh       = CONFIG_APP_SATURATION_THRESHOLD;
uint8_t min_pixel_value       = CONFIG_APP_PIXEL_MIN_CLIP_VALUE;
uint8_t max_pixel_value       = CONFIG_APP_PIXEL_MAX_CLIP_VALUE;

/**************************************************************
 * Runtime Control Flags
 **************************************************************/

int do_norm_flag          = 1;         /**< Enable normalization */
int border_flag           = 1;         /**< Enable border thresholding */
int saturation_flag       = 1;         /**< Enable saturation thresholding */
int synatool_enable       = 1;         /**< Enable image send via synatool */
int auto_exp_flag         = 0;         /**< Disable auto exposure */
int cdc0_logs_enable      = 0;         /**< Enable CDC0 logs */
/**< Enrollment/Verification Mode control flag for face id and HGD */
int face_id_hgd_mode_control_flag = 0; /*by default enrollment mode*/
bool face_id_to_hgd_flag = false;      /**< Flag to indicate face ID to HGD mode switch */
bool img_cdc_log_sync_flag = true;  /**< Flag to sync image send with CDC logs */

/**************************************************************
 * Flow Tracking
 **************************************************************/

int flow_time = 0;                    /**< Usecase flow time per frame */
int get_info_face_identification = 0; /**< FW info flag */
int top = -1;                         /**< Index for faceID embeddings */

/**************************************************************
 * Hand gesture detection parameters and flags
 **************************************************************/
extern int parallel_frame_check;     /*Parallel frame capture check flag*/
static int missing_count = 0;
uint32_t START_ADDR = CONFIG_APP_START_ADDRESS; /* Start address for flash dump */
uint32_t END_ADDR = CONFIG_APP_END_ADDRESS;     /* End address for flash dump */
static int flash_read_flag;          /* Flag to read model weights*/
int parallel_capture_count = 0;      /* Count of parallel captures */
static int hgd_usecase_id = 7;       /* HGD usecase ID */
static int image_send = 1;           /* Flag to check visualisation modes */
int no_hand_count = 0;               /* Number of times no hands are detected */
int class_id;                        /* Class ID for HGD */
int face_id_hgd_mode_flag;           /* Flag to switch between Face ID and HGD modes */
int face_match_found_check_flag;     /* Flag to check matched face */
int hand_gesture_completion_flag = 0;/* Flag to check the completion of HGD Pipeline */
int face_off_check;                  /* Flag to check No Face Detected */
int face_count;                      /* Number of faces detected */
#if UC_PROFILING_INFO
static TickType_t  second_crop_time, res_time, image_send_time, uc_flow_time = 0, capture_time = 0;
#endif

/** Coordinates of current face box */
float fx1, fy1, fx2, fy2;

/**************************************************************
 * Face ID + Hand Gesture Detection Status Enum
 **************************************************************/

/**
 * \brief Status codes for Face ID + Hand Gesture Detection process.
 */
typedef enum {
    FACE_IDENTIFICATION_STATUS_NO_FACE_DETECTED      = 0, /**< No face detected */
    FACE_IDENTIFICATION_STATUS_FACE_DETECTED         = 1, /**< Face detected */
    FACE_IDENTIFICATION_STATUS_FACE_TOO_BIG          = 2, /**< Face too big */
    FACE_IDENTIFICATION_STATUS_FACE_TOO_SMALL        = 3, /**< Face too small */
    FACE_IDENTIFICATION_STATUS_FACE_OVER_SATURATED   = 4, /**< Face over-saturated */
    FACE_IDENTIFICATION_STATUS_IMPROPER_FACE         = 5, /**< Improper face detected */
    FACE_IDENTIFICATION_STATUS_NOT_ENROLED           = 6, /**< Face not enrolled */
    FACE_IDENTIFICATION_STATUS_FACE_REGISTERED       = 7  /**< Face registered */
} status_msg;

/** Global status flag for Face ID + Hand Gesture Detection */
status_msg face_identification_status = FACE_IDENTIFICATION_STATUS_NO_FACE_DETECTED;

/**************************************************************
 * FreeRTOS Task Stacks, Buffers, and Handles
 **************************************************************/

/* Task stack allocations */
static StackType_t xStackFE[DEFAULT_STACK_DEPTH];         /**< Face extraction task stack */
static StackType_t xStackNN[DEFAULT_STACK_DEPTH];         /**< Neural network task stack */
static StackType_t xStackPP[DEFAULT_STACK_DEPTH];         /**< Preprocessing task stack */
static StackType_t xStackControl[DEFAULT_STACK_DEPTH];    /**< Control task stack */

/* Task control blocks (TCBs) */
static StaticTask_t xTaskBufferFE;       /**< TCB for FE task */
static StaticTask_t xTaskBufferNN;       /**< TCB for NN task */
static StaticTask_t xTaskBufferPP;       /**< TCB for PP task */
static StaticTask_t xTaskBufferControl;  /**< TCB for Control task */

/* Task handles */
static TaskHandle_t fe_handle;       /**< Handle for FE task */
static TaskHandle_t nn_handle;       /**< Handle for NN task */
static TaskHandle_t pp_handle;       /**< Handle for PP task */
static TaskHandle_t control_handle;  /**< Handle for Control task */

/* Message queues */
static QueueHandle_t fe_message_queue      = NULL;  /**< Queue for FE task messages */
static QueueHandle_t nn_message_queue      = NULL;  /**< Queue for NN task messages */
static QueueHandle_t pp_message_queue      = NULL;  /**< Queue for PP task messages */
static QueueHandle_t control_message_queue = NULL;  /**< Queue for Control task messages */

/**************************************************************
 * Model Parameters
 **************************************************************/

/** 
 * \brief Bayer pattern type for image input (-1 = unset) 
 */
int bayer_patern_type = -1;

/** 
 * \brief Global tensor parameters (extern from model init) 
 */
extern tens_params_t *g_all_tens_params;

/**
 * \brief Pointer to the structure holding NMS configuration and matrices.
 */
extern nms_params_t* g_nms_params;

/**
 * \brief Matrix to hold intermediate values during NMS processing.
 */
static matrix_t g_processing_matrix;

/**
 * \brief Matrix to hold filtered detections after confidence thresholding.
 */
static matrix_t g_filtered_matrix;

/**
 * \brief Matrix to store final bounding boxes after Non-Maximum Suppression.
 */
static matrix_t g_output_matrix;

/**
 * \brief Processing matrix storage for intermediate NMS computation results.
 *
 * Stored in non-initialized memory section to retain contents across resets or reduce boot time.
 */
#if defined(__ARMCC_VERSION)
static float g_processing_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] \
             __attribute__((section(".bss.NoInit.imgproc_frame_dest"))); 
#else
static float g_processing_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE; 
#endif

/**
 * \brief Filtered matrix to hold boxes passing the confidence threshold before NMS.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_filtered_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] \
             __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_filtered_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Output matrix to store final bounding boxes after NMS processing.
 *
 * Stored in non-initialized memory section.
 */
#if defined(__ARMCC_VERSION)
static float g_output_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] \
             __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
static float g_output_array[CONFIG_APP_BBOX_MAX_DETECTIONS * NMS_COLOMNS] NO_INIT_ATTRIBUTE;
#endif

/* Common tensor parameter pointers for Face ID and HGD */
tens_params_t *g_box1_params = NULL;  /**< Box1 head params */
tens_params_t *g_box2_params = NULL;  /**< Box2 head params */
tens_params_t *g_cls_params  = NULL;  /**< Classification head params */

/* Individual Face ID tensor parameter pointers */
tens_params_t *g_kpt_params  = NULL;  /**< Keypoint head params */
tens_params_t *g_mae_params  = NULL;  /**< MAE head params */
tens_params_t *g_fe_params   = NULL;  /**< Face embedding params */

/* Individual HGD tensor parameter pointers */
tens_params_t* g_kpt_params;
tens_params_t* g_pres_params;

/**************************************************************
 * Synchronization & Timing
 **************************************************************/

static SemaphoreHandle_t g_irq_mutex;       /**< IRQ mutex */
static StaticSemaphore_t g_irq_mutex_buf;   /**< IRQ mutex buffer */
static uint8_t handle_rx = 0;               /**< RX handler flag */

static int frame_id = 0;        /**< Frame ID counter */
static TickType_t nn_time = 0;  /**< NN inference time */
TickType_t led_time = 0;        /**< LED timing */

/**************************************************************
 * Command Configuration Parameters
 **************************************************************/

/**
 * \brief Command parameters for bounding box thresholds.
 */
typedef struct cmd_config_params {
    int thresh_small_bb; /**< Threshold for small bounding boxes */
    int thresh_mid_bb;   /**< Threshold for medium bounding boxes */
    int thresh_large_bb; /**< Threshold for large bounding boxes */
} cmd_config_params;

/**************************************************************
 * Face Data and Embeddings
 **************************************************************/

/**
 * \brief Structure to store face metadata.
 */
#if defined(__ARMCC_VERSION)
struct face_data {
    char name[CONFIG_APP_FACE_NAME_MAX];        /**< Face name/label */
    int match_count;      	     /**< Match counter */
    int timeout;        	     /**< Timeout for clearing face */
} faceid[CONFIG_APP_MAX_SIZE] __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else 
struct face_data {
    char name[CONFIG_APP_FACE_NAME_MAX];        /**< Face name/label */
    int match_count;    	     /**< Match counter */
    int timeout;       		     /**< Timeout for clearing face */
} faceid[CONFIG_APP_MAX_SIZE] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Structure to store embedding vectors for each face.
 */
#if defined(__ARMCC_VERSION)
struct face_embedding_data {
    float embedding[CONFIG_APP_TOTAL_EMBEDDINGS_COUNT]; /**< Embedding vector */
} embedding_templates[CONFIG_APP_MAX_SIZE][CONFIG_APP_NUMBER_OF_TEMPLATES] \
  __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
struct face_embedding_data {
    float embedding[CONFIG_APP_TOTAL_EMBEDDINGS_COUNT]; /**< Embedding vector */
} embedding_templates[CONFIG_APP_MAX_SIZE][CONFIG_APP_NUMBER_OF_TEMPLATES] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Structure to store embedding vectors for enrollment/verification.
 */
#if defined(__ARMCC_VERSION)
struct face_embedding_data comparision_embedding_templates[1][CONFIG_APP_NUMBER_OF_TEMPLATES] \
  __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
struct face_embedding_data comparision_embedding_templates[1][CONFIG_APP_NUMBER_OF_TEMPLATES] \
 NO_INIT_ATTRIBUTE;
#endif

/** Predefined name list */
char *name_list[CONFIG_APP_MAX_SIZE] = {
    "Alfa", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"
};

/**************************************************************
 * Detection Output Structures
 **************************************************************/

/** Destination stream (keypoints, landmarks) */
uint16_t dst_stream[CONFIG_APP_MAX_KEYPOINT_PAIRS][2];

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
 * \brief Structure representing information about a detected box.
 */
typedef struct {
    int index;   /**< Index of the detected box, used for identification or reference. */
    float area;  /**< Area of the detected box, representing its size. */
} BoxInfo;

/**
 * \brief Structure to store detected face boxes for streaming.
 */
#if defined(__ARMCC_VERSION)
struct detected_boxes {
    float x1;   		/* Top-left x-coordinate of the bounding box. */
    float y1;   		/* Top-left y-coordinate of the bounding box. */
    float x2;   		/* Bottom-right x-coordinate of the bounding box. */
    float y2;   		/* Bottom-right y-coordinate of the bounding box. */
    float cls;  		/* Confidence score of the detection. */
    char name[CONFIG_APP_FACE_NAME_MAX];   /**< Associated name (if known) */
} face_box[CONFIG_APP_MAX_FACE_COUNT], streaming_face_data[CONFIG_APP_MAX_FACE_COUNT] \
  __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
struct detected_boxes {
    float x1;   		/* Top-left x-coordinate of the bounding box. */
    float y1;   		/* Top-left y-coordinate of the bounding box. */
    float x2;   		/* Bottom-right x-coordinate of the bounding box. */
    float y2;   		/* Bottom-right y-coordinate of the bounding box. */
    float cls;  		/* Confidence score of the detection. */
    char name[CONFIG_APP_FACE_NAME_MAX];   /**< Associated name (if known) */
} face_box[CONFIG_APP_MAX_FACE_COUNT], streaming_face_data[CONFIG_APP_MAX_FACE_COUNT] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Structure to store averaged keypoint positions.
 */
struct kpt_averaging {
    float x1; /**< Averaged keypoint coordinate x1 */
    float y1; /**< Averaged keypoint coordinate y1 */
} kpt_avg[CONFIG_APP_KPT_AVG_COUNT];

/**
 * \brief Array of bounding boxes to store detection results.
 *
 * Stores up to MAX_NUM_OF_BOXES bounding boxes used during detection post-processing.
 */
#if defined(__ARMCC_VERSION)
bounding_box_t bbox[CONFIG_APP_BBOX_MAX_DETECTIONS] \
               __attribute__((section(".bss.NoInit.imgproc_frame_dest")));
#else
bounding_box_t bbox[CONFIG_APP_BBOX_MAX_DETECTIONS] NO_INIT_ATTRIBUTE;
#endif

/**
 * \brief Structure to hold the state of the single tracked bounding box.
 *
 * This variable stores the coordinates and other relevant information
 * for the object currently being tracked. Its 'keep' member indicates
 * whether a valid object is currently being tracked.
 */
bounding_box_t tracked_box = {0};

/**
 * \brief Structure to store the matched face's bounding box region.
 *
 * This variable holds the ROI (Region of Interest) coordinates of the
 * detected face that has been successfully matched. The stored face ROI
 * is then used to determine and extract the corresponding hand ROI region
 * for performing hand gesture detection.
 */
bounding_box_t final_boxes = {0};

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


/***************************** Function definitions *****************************/

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
/**
 * \brief Configure and start image capture from CSI to memory.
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
    LOG_INFO(LOG_MOD_GENERIC, "size of image %d\n", IMAGE_FRAME_SIZE);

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
#endif /* IMAGE_SENSOR_ENABLED */

/**
 * \brief EOF interrupt callback to release the IRQ mutex.
 *
 * \param status Interrupt status value.
 * 
 * \return None
 */
static void eof_interrupt_cb(uint32_t status) 
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (xPortIsInsideInterrupt()) {
        xSemaphoreGiveFromISR(g_irq_mutex, &xHigherPriorityTaskWoken);
    } else {
        xSemaphoreGive(g_irq_mutex);
    }
#if UC_PROFILING_INFO
    capture_time = xTaskGetTickCount() - capture_time;
#endif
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
 * \brief Send an image over USB CDC interface.
 *
 * \param p_cdc_dev Pointer to the USB CDC device handle.
 * \param image     Pointer to the image buffer (size = CONFIG_APP_MODEL_INPUT_WIDTH * CONFIG_APP_MODEL_INPUT_HEIGHT).
 * 
 * \return None
 */
void usb_send_image(usb_cdc *p_cdc_dev, uint8_t image[]) 
{
    uint32_t image_w, image_h, frame_size, sizes;
    size_t sent;

    if ((p_cdc_dev == NULL) || (image == NULL)) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid argument: NULL pointer\n");
        return;
    }
  
    image_w = CONFIG_APP_MODEL_INPUT_WIDTH;
    image_h = CONFIG_APP_MODEL_INPUT_HEIGHT;
    frame_size = image_w * image_h;

    /* Step 1: Send magic header */
    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");

    /* Step 2: Send encoded width/height */ 
    sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;

    /* Step 3: Send raw image buffer */
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    sent = usb_cdc_write_bytes(p_cdc_dev, image, image_w * image_h);
    if (sent != frame_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "Send size mismatch %lu bytes instead of %ul\n", \
                 sent, frame_size);
    }
}

/**
 * \brief Send a raw + demosaiced image over USB CDC interface.
 *
 * \param p_cdc_dev  Pointer to the USB CDC device handle.
 * \param image      Pointer to RGB demosaiced buffer (size = width * height * 3).
 * \param image_raw  Pointer to raw grayscale buffer (size = width * height).
 * 
 * \return None
 */
static void usb_send_demosaiced_image(usb_cdc *p_cdc_dev, int8_t image[], uint8_t image_raw[]) 
{
    uint32_t image_w, image_h, sizes, rgb_size, raw_size;
    size_t sent;

    if ((p_cdc_dev == NULL) || (image == NULL) || (image_raw == NULL)) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid argument: NULL pointer\n");
        return;
    }

    image_w = CONFIG_APP_MODEL_INPUT_WIDTH;
    image_h = CONFIG_APP_MODEL_INPUT_HEIGHT;
    raw_size = image_w * image_h;
    rgb_size = image_w * image_h * 3;

    /* Step 1: Send magic header */
    sent = usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    if (sent == 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to send USB image header\n");
        return;
    }

    /* Step 2: Send encoded width/height (16-bit each) */
    sizes = ((uint32_t)image_h << 16) | (uint32_t)image_w;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    if (sent != sizeof(uint32_t)) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to send USB image size field\n");
        return;
    }

    /* Step 3: Send raw grayscale buffer */
    sent = usb_cdc_write_bytes(p_cdc_dev, image_raw, raw_size);
    if ((uint32_t)sent != raw_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "USB raw image send size mismatch: %zu bytes sent, \
                 expected %u\n", sent, raw_size);
        return;
    }

    /* Step 4: Send demosaiced RGB buffer */
    sent = usb_cdc_write_bytes(p_cdc_dev, (const uint8_t*)image, rgb_size);
    if ((uint32_t)sent != rgb_size) {
        LOG_ERROR(LOG_MOD_GENERIC, "USB RGB image send size mismatch: %zu bytes sent, \
                 expected %u\n", sent, rgb_size);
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
    g_nms_params->conf_thresh      = confidence_threshold;
    if(face_id_to_hgd_flag == false) {
        g_nms_params->iou_thresh   = iou_threshold;
    } else if (face_id_to_hgd_flag == true) {
        g_nms_params->iou_thresh   = 0.5f; /*For HGD use-case*/
    }
    g_nms_params->max_detections   = CONFIG_APP_BBOX_MAX_DETECTIONS;
    g_nms_params->allocate_mem     = false;
    g_nms_params->num_of_classes   = 1;
    g_nms_params->kpts_number      = 0;
    g_nms_params->agnostic         = false;
    g_nms_params->multi_label      = false;
    g_nms_params->scale            = 1.0f;
    g_nms_params->shift            = 0;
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
    g_nms_params->conf_thresh_int8 = (int8_t)((g_nms_params->conf_thresh / g_cls_params->scale) + \
                                               g_cls_params->offset);

    return 0;
}

/**
 * \brief Retrieve normalized bounding box coordinates from tensor output.
 *
 * \param params Pointer to tensor parameters containing output, offset, and scale.
 * \param index  Index of the bounding box in the output array.
 * \param x      Pointer to store the computed x-coordinate.
 * \param y      Pointer to store the computed y-coordinate.
 *
 * \return
 *   0 on success,
 *  -1 on invalid arguments (NULL pointers or negative index).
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
 * \brief Retrieve classification score from tensor output.
 *
 * \param params Pointer to tensor parameters containing output, offset, and scale.
 * \param index  Index of the class score in the output array.
 * \param cls    Pointer to store the computed classification score.
 *
 * \return
 *   0 on success,
 *  -1 on invalid arguments (NULL pointers or negative index).
 */
static int32_t get_cls(tens_params_t *params, int index, float *cls)
{
    if (!params || !cls || !params->output) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_cls(): Null pointer received.\n");
        return -1;
    }

    if (index < 0 || index >= params->dim[1]) {
        LOG_ERROR(LOG_MOD_GENERIC, "get_cls(): Index %d out of bounds (max %d).\n", \
                  index, params->dim[1] - 1);
        return -1;
    }

    int8_t *data = params->output;
    *cls = ((float)data[index] - params->offset) * params->scale;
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
void auto_read_second_model_weights_from_flash(uint32_t base_start_offset_address, \
                                               uint32_t base_end_offset_address,   \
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

    for (uint32_t current_address = base_start_offset_address; \
         current_address <= base_end_offset_address;  \
         current_address += chunk_size) {

        /* Adjust the final chunk size if remaining bytes are less than chunk_size */
        uint32_t bytes_remaining = base_end_offset_address - current_address + 1;
        uint32_t current_chunk_size = (bytes_remaining < chunk_size) ? bytes_remaining \
				       : chunk_size;

        memset(read_buff, 0, chunk_size);  /* Clear buffer */

        rc = flash_aux_read_page(current_address, current_chunk_size, read_buff);
        if (rc != FLASH_AUX_RC_OK) {
            LOG_ERROR(LOG_MOD_FLASH_AUX, \
                      "Flash read failed at address 0x%x with error code %d\n",
                      current_address, rc);
            return;
        }

        /* Optional: CRC check */
        calc_crc = update_crc_32(FLASH_AUX_CRC32_START_VAL, current_chunk_size, read_buff);
        if (calc_crc != update_crc_32(FLASH_AUX_CRC32_START_VAL, current_chunk_size, read_buff)) {
            LOG_ERROR(LOG_MOD_FLASH_AUX, \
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
void compute_square_crop_coords(bounding_box_t box, int frame_w, int frame_h, float factor, \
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
void resize_bayer_gbrg(const uint8_t *bayer_in, int w_in, int h_in, \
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
                    int result = (v0 * (INTER_TAB_SIZE - fy) + v1 * fy + INTER_ROUNDING) \
                                  >> CONFIG_APP_INTER_BITS;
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
int detect_with_crop(uint8_t* frame, int frame_w, int frame_h,               \
                     bounding_box_t box, float track_factor, int track_size, \
                     int* original_side,                                     \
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
int simple_tracker(bounding_box_t boxes[], int num_boxes, bounding_box_t* tracked_box, \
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
    return 0;
}

/**
 * \brief Clamp an integer value to a specified range.
 *
 * \param x        Input value to clamp.
 * \param min_val  Minimum allowed value.
 * \param max_val  Maximum allowed value.
 *
 * \return Clamped integer within [min_val, max_val].
 */
static int32_t clip(int x, int min, int max) 
{
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x; /* return the value if it is within the range */
}

/**
 * \brief Inverts a square matrix using Gaussian elimination with partial pivoting.
 *
 * \param A       Input matrix (modified during computation).
 * \param n       Dimension of the square matrix (must be > 0).
 * \param A_inv   Resulting inverted matrix.
 *
 * \return None
 */
static void matrix_invert(double A[][3], int n, double A_inv[][3]) 
{
    int ipiv[n];
    double temp[n * n];

    if (A == NULL || A_inv == NULL || n <= 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid arguments to matrix_invert\n");
        return;
    }
 
    /* Initialize the identity matrix for the inverse */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp[i * n + j] = (i == j) ? 1.0 : 0.0;
        }
    }
    for (int i = 0; i < n; i++) {
        ipiv[i] = i;
    }
 
    /* Perform Gaussian elimination with partial pivoting */
    for (int i = 0; i < n; i++) {
        int max = i;
        for (int k = i + 1; k < n; k++) {
            if (fabs(A[k][i]) > fabs(A[max][i])) {
                max = k;
            }
        }
        if (fabs(A[max][i]) < CONFIG_APP_TOLERANCE) {
            LOG_ERROR(LOG_MOD_GENERIC, "Matrix is singular!\n");
            exit(1);
        }
        if (i != max) {
            /* Swap rows in matrix A */
            for (int k = 0; k < n; k++) {
                double tmp = A[i][k];
                A[i][k] = A[max][k];
                A[max][k] = tmp;
            }
            /* Swap rows in temp (identity matrix) */
            for (int k = 0; k < n; k++) {
                double tmp = temp[i * n + k];
                temp[i * n + k] = temp[max * n + k];
                temp[max * n + k] = tmp;
            }
        }
 
        for (int j = i + 1; j < n; j++) {
            double factor = A[j][i] / A[i][i];
            for (int k = i; k < n; k++) {
                A[j][k] -= factor * A[i][k];
            }
            for (int k = 0; k < n; k++) {
                temp[j * n + k] -= factor * temp[i * n + k];
            }
        }
    }
 
    /* Back substitution */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            double sum = 0.0;
            for (int k = i + 1; k < n; k++) {
                sum += A[i][k] * A_inv[k][j];
            }
            A_inv[i][j] = (temp[i * n + j] - sum) / A[i][i];
        }
    }
}
 
/**
 * \brief Multiplies two matrices A and B, storing the result in C.
 *
 * \param  A       Left-hand matrix of size (A_rows × A_cols).
 * \param  A_rows  Number of rows in matrix A (must be > 0).
 * \param  A_cols  Number of columns in matrix A (must match B_rows).
 * \param  B       Right-hand matrix of size (B_rows × B_cols).
 * \param  B_rows  Number of rows in matrix B (must equal A_cols).
 * \param  B_cols  Number of columns in matrix B (must be > 0).
 * \param  C       Result matrix of size (A_rows × B_cols).
 *
 * \return None
 */
static void matrix_multiply(double A[][3], int A_rows, int A_cols, double B[][3], int B_rows, \
                            int B_cols, double C[][3]) 
{
    if (A == NULL || B == NULL || C == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid NULL matrix pointer in matrix_multiply\n");
        return ;
    }
    for (int i = 0; i < A_rows; i++) {
        for (int j = 0; j < B_cols; j++) {
            C[i][j] = 0;
            for (int k = 0; k < A_cols; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}
 
/**
 * \brief Compute cosine similarity between two embedding vectors.
 *
 * \param fe         Pointer to first embedding vector.
 * \param stored_emb Pointer to stored embedding vector.
 * 
 * \return Cosine similarity value, or 0 if invalid.
 */
static float cos_sim_fn(float *fe, float *stored_emb) 
{
    double dotProduct = 0.0;
    double normVec1 = 0.0;
    double normVec2 = 0.0;

    if (fe == NULL || stored_emb == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "NULL pointer passed to cos_sim_fn\n");
        return 0;
    }
    for (int i = 0; i < CONFIG_APP_TOTAL_EMBEDDINGS_COUNT; ++i) {
        dotProduct += fe[i] * stored_emb[i];
        normVec1 += fe[i] * fe[i];
        normVec2 += stored_emb[i] * stored_emb[i];
    }
    if (normVec1 == 0.0 || normVec2 == 0.0) {
        return 0;
    }
    float cos_sim = dotProduct / (sqrt(normVec1) * sqrt(normVec2));
    if (sqrt(normVec1) > CONFIG_APP_COS_SIM_NORM_EPSILON && sqrt(normVec2) > CONFIG_APP_COS_SIM_NORM_EPSILON ) {
        return cos_sim;
    } else {
        return 0;
    }
}
 
/**
 * \brief  Compute the template index based on bounding box size.
 *
 * \param  box_size Bounding box size.
 * 
 * \return Index of the template, clipped to valid range.
 */
static int32_t get_template_index(float box_size) 
{
    if (box_size <= 0.0f) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid box_size passed to get_template_index\n");
        return 0;
    }
    int x = (int)((CONFIG_APP_NUMBER_OF_TEMPLATES + 1) * log(box_size) / log(size_thresh * size_thresh)) - 1;
    return clip(x, 0, CONFIG_APP_NUMBER_OF_TEMPLATES - 1);
}
 
/**
 * \brief  Update timeout values for all stored face embeddings.
 *
 * \param  None
 * 
 * \return None
 */
static void update_embeddings_timeout() 
{
    if (top < 0) {
        LOG_INFO(LOG_MOD_GENERIC, "update_embeddings_timeout: No embeddings to update\n");
        return;
    }
    for (int i = 0; i <= top; i++) {
        if (faceid[i].timeout > 0) {
            faceid[i].timeout--;
        }
    }
}
 
/**
 * \brief Find index of stray face embedding (embedding without a name).
 *
 * \param None
 * \return Index of stray embedding if found, -1 otherwise.
 */
static int32_t get_stray_face_index()
{
    if (top < 0) {
        LOG_INFO(LOG_MOD_GENERIC, "get_stray_face_index: No embeddings present\n");
        return -1;
    }
    for (int i = top; i >= 0; i--) {
        if (strcmp(faceid[i].name, " ") == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * \brief Perform face matching and handle enrollment/update.
 *
 * \param fe        Input face embedding (float array of size CONFIG_APP_TOTAL_EMBEDDINGS_COUNT).
 * \param box_size  Bounding box size of detected face (used for enrollment filtering).
 *
 * \return
 *   - 1 : Face identified successfully
 *   - 0 : Face not identified / not enrolled
 */
static int32_t do_face_match_enrollment(float fe[], float box_size) 
{
    /* ---------------- Variable Declarations ---------------- */
    int ret_value = 1;         		     /* return value: 1 = identified, 0 = not identified */
    int match_flag = 0;        		     /* whether the face matched an existing one */
    int index = -1;            		     /* matched face index (default invalid) */
    int template_index = 0;    		     /* index into embedding templates */
    int stray_index = -1;      		     /* index of stray face if any */
    int iter_index = 0;        		     /* index for insertion/replacement */
    int update_flag = 0;       		     /* embedding update status */
    float best_sim = enroll_cos; 	     /* cos_sim threshold to enroll a new face */
    float dynamic_min_cos = detect_min_cos;  /* To change the min_cos dynamically */


    struct face_data faceid_temp;  /* temp copy of face data */
    /* temp copy of embeddings */
    static struct face_embedding_data emb_temp[CONFIG_APP_NUMBER_OF_TEMPLATES];

    /* ---------------- Step 1: Compare embeddings ---------------- */
    for (int j = 0; j <= top; j++) {
	for (int k = 0; k < CONFIG_APP_NUMBER_OF_TEMPLATES; k++) {
	    float sim = cos_sim_fn(fe, embedding_templates[j][k].embedding); 
	    if (sim > best_sim) {
		best_sim = sim;
                index = j;
                match_flag = 1; /* known face found */
	    }
	}
    }
  
    /* --------- Step 2: Adjust threshold based on match ---------- */
    if (match_flag == 1) {
        if (strcmp(faceid[index].name, " ") == 0 && faceid[index].match_count < \
            match_count_thresh) {
	    dynamic_min_cos = enrol_min_cos;
        } else {
	      dynamic_min_cos = detect_min_cos;
        }
    } else {
          dynamic_min_cos = enrol_min_cos;
    }

    /* ---------------- Step 3: Enrollment ---------------- */
    template_index = get_template_index(box_size); 
    if (match_flag == 0 && box_size > enroll_size) {
	if (auto_enrol_flag == 1) { 
        /* lower the min_cos for new face  */
	    dynamic_min_cos = enrol_min_cos; 
	    stray_index = get_stray_face_index(); /* oldest stray embedding index */
	    if (stray_index == -1) {
		if (top < CONFIG_APP_MAX_SIZE - 1) {
		    top++; /* increment top index */
		}
#if UC_PROFILING_INFO
		else if (strcmp(faceid[top].name, " ") != 0) {
		    LOG_INFO(LOG_MOD_GENERIC, "Data Base full. \
                             Removing Oldest ID: %s\n", faceid[top].name);
		}
#endif
		iter_index = top; 
	    } else {
		iter_index = stray_index; /* overwrite the stray embedding */
	    }

            /* rearrange the embeddings to keep the latest one at 0th index */ 
	    for (int j = iter_index - 1; j >= 0; j--) {
		faceid[j + 1] = faceid[j];
		for(int k=0; k < CONFIG_APP_NUMBER_OF_TEMPLATES ;k++) {
		    embedding_templates[j+1][k] = embedding_templates[j][k];
		}
            }
            /* set the templates to 0s */
	    memset(embedding_templates[0], 0, sizeof(embedding_templates[0])); 
	    
	    for (int j = 0; j < CONFIG_APP_TOTAL_EMBEDDINGS_COUNT; j++) {
		embedding_templates[0][template_index].embedding[j] = beta * fe[j];
            }
            faceid[0].match_count = 1; /* initial match count */
            faceid[0].timeout = initial_timeout;
            strncpy(faceid[0].name, " ", CONFIG_APP_FACE_NAME_MAX - 1);
            faceid[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
            ret_value = 0; /* since name is not yet allocated */
	} else {
	    ret_value = 0;
            status_flag = 0;
            face_identification_status = FACE_IDENTIFICATION_STATUS_NOT_ENROLED;
#if UC_PROFILING_INFO
            LOG_INFO(LOG_MOD_GENERIC, "Auto-enrollment is disabled. Face not enrolled.\n");
#endif
	}
    } else if (best_sim > dynamic_min_cos) {
	/* ---------------- Step 4: Updating existing embedding ---------------- */
        int update_flag = 0;
        if(match_flag == 1) {
	    if (best_sim > template_update_thresh) {
		for (int j = 0; j < CONFIG_APP_TOTAL_EMBEDDINGS_COUNT; j++) {
		    embedding_templates[index][template_index].embedding[j] *= \
				       (1 - beta);
		    embedding_templates[index][template_index].embedding[j] += fe[j] * beta;
		}
		update_flag = 1;
            }

            faceid_temp = faceid[index];
            for(int k=0; k < CONFIG_APP_NUMBER_OF_TEMPLATES; k++) {
		emb_temp[k] = embedding_templates[index][k];
            }

            /* rearrange the embeddings and store the latest updated embedding at 0th */
            for (int j = index - 1; j >= 0; j--) {
		faceid[j + 1] = faceid[j];
                for(int k=0; k < CONFIG_APP_NUMBER_OF_TEMPLATES ;k++) {
		    embedding_templates[j+1][k] = embedding_templates[j][k];
		}
	    }
    
            faceid[0] = faceid_temp;
            for(int k=0; k < CONFIG_APP_NUMBER_OF_TEMPLATES; k++) {
		embedding_templates[0][k] = emb_temp[k];
            }
	    faceid[0].match_count++; /* increment match count */
	}
#if UC_PROFILING_INFO
        if (strcmp(faceid[0].name, " ") != 0) {
	    /* Send the Indentified name through UART0 */ 
	    if (update_flag == 0) {
		LOG_INFO(LOG_MOD_GENERIC, "ID Identified: %s\n", faceid[0].name);
	    } else {
		LOG_INFO(LOG_MOD_GENERIC, "ID Identified and updated: %s\n", \
                         faceid[0].name);
            }
        }
#endif
          if(strcmp(faceid[0].name, " ")!=0) {
	      detect_flag=1;
          }
    } else {
	ret_value = 0;
#if UC_PROFILING_INFO
        LOG_INFO(LOG_MOD_GENERIC, "Not a new face and doesn't meet the conditions \
                 yet to be identified as existing person\n");
#endif
    }

    /* ---------------- Step 5: Timeout cleanup ---------------- */
    for (int i = 0; i <= top; i++) {
	if (faceid[i].match_count <= match_count_thresh && faceid[i].timeout < 0) {
	    for (int k = i; k <= top; k++) {
		faceid[k] = faceid[k + 1];
		for(int j=0; j < CONFIG_APP_NUMBER_OF_TEMPLATES; j++) {
		    embedding_templates[k][j] = embedding_templates[k+1][j];
		}
	    }
	    top--;
	    i--;
	}
    }

    /* ---------------- Step 6: Assign new name ---------------- */
    if (faceid[0].match_count > match_count_thresh && strcmp(faceid[0].name, " ") == 0) {
    /* Assign new name to the embedding */
	for (int i = 0; i < CONFIG_APP_MAX_SIZE; i++) {
	    int name_flag = 0;
	    for (int j = 0; j <= top; j++) {
		if (strcmp(faceid[j].name, name_list[i]) == 0) {
		    name_flag = 1;
                    break;
		}
	    }
	    if (name_flag == 0) {
		strncpy(faceid[0].name, name_list[i], CONFIG_APP_FACE_NAME_MAX - 1);
		faceid[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
                /* flag to start the detection time computation */
		face_detect_flag = 1; 
                enrol_flag = 1;
                if(face_enrol_count == 1) {
		    enroled_count++;
#if UC_PROFILING_INFO
		    LOG_INFO(LOG_MOD_GENERIC, "Number of persons enrolled: %d\n", \
                             enroled_count);
#endif
		}
		break;
	    }
	}
        face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_REGISTERED;
#if UC_PROFILING_INFO
        /* Send the Added name through UART0 */
        LOG_INFO(LOG_MOD_GENERIC, "New ID registered: %s\n", faceid[0].name);
#endif
    }
    if (ret_value == 0) {
	return 0;
    }
    return 1;
}

/**
* \brief Verify face match by comparing input embedding with stored templates.
*
* Compares the input face embedding with existing templates using cosine similarity.
* Updates the best-matched template if similarity exceeds the threshold.
*
* \param fe        Pointer to input face embedding array.
* \param box_size  Detected face bounding box size for template selection.
*
* \return 
* 1 if match found, 0 otherwise.
*/
int do_face_match_verification(float fe[], float box_size) {
    /* ---------------- Variable Declarations ---------------- */
    int ret_value = 1;
    int match_flag = 0;
    int index = -1;
    int template_index = 0;
    int stray_index = -1;
    int iter_index = 0;
    int update_flag = 0;
    float best_sim = detect_min_cos;
    float match_sim = 0;

    /* ---------------- Step 1: Compare embeddings ---------------- */

    for (int k = 0; k < CONFIG_APP_NUMBER_OF_TEMPLATES; k++) {
        float sim = cos_sim_fn(fe, embedding_templates[0][k].embedding);
        if (sim > best_sim) {
            match_sim = sim;
            index = k;
            match_flag = 1;
        }
    }
    if (match_flag == 1) {
        template_index = get_template_index(box_size);
        if (template_index < 0 || template_index >= CONFIG_APP_NUMBER_OF_TEMPLATES) {
            LOG_ERROR(LOG_MOD_GENERIC, "Invalid template_index computed\n");
            return 0;
        }
        if (match_sim > template_update_thresh) {
            for (int j = 0; j < CONFIG_APP_TOTAL_EMBEDDINGS_COUNT; j++) {
                embedding_templates[0][template_index].embedding[j] *= (1 - beta);
                embedding_templates[0][template_index].embedding[j] += fe[j] * beta;
            }
        }
        memcpy(comparision_embedding_templates[0], \
               embedding_templates[0],             \
               sizeof(comparision_embedding_templates[0]));
        face_id_to_hgd_flag = true; 
        face_matched_in_frame = true;
    }
    if (!match_flag) {
        face_id_to_hgd_flag = false;
        return 0; /* no match at all */
    }
    return 1;
}

/**
 * \brief Apply an affine warp with bilinear interpolation to an input RGB image.

 * \param  image           Pointer to input RGB image buffer (size = width * height * 3).
 * \param  warpedImage     Pointer to output warped RGB image buffer 
 * 						   (size = outputWidth * outputHeight * 3).
 * \param  width           Width of the input image.
 * \param  height          Height of the input image.
 * \param  transformMatrix Affine transformation matrix (array of 6 floats).
 * \param  outputWidth     Width of the output warped image.
 * \param  outputHeight    Height of the output warped image.
 *
 * \return None
 */
static void warpImage(int8_t image[], int8_t warpedImage[], int width, int height, \
             float transformMatrix[], int outputWidth, int outputHeight) 
{
    int x, y, c;
    int x0, y0, x1, y1;
    float dx, dy, value;
    int p00, p01, p10, p11;

    if (image == NULL || warpedImage == NULL || transformMatrix == NULL) {
        return;
    }
    if (width <= 1 || height <= 1 || outputWidth <= 0 || outputHeight <= 0) {
        return;
    }

    /* Loop through each pixel of the output image */
    for (y = 0; y < outputHeight; ++y) {
        for (x = 0; x < outputWidth; ++x) {
            /* Apply the inverse affine transformation to find the corresponding pixel */
            /* in the input image */
            float srcX = (transformMatrix[0] * x + transformMatrix[1] * y + transformMatrix[2]);
            float srcY = (transformMatrix[3] * x + transformMatrix[4] * y + transformMatrix[5]);

            /* Check if the source pixel is within the bounds of the input image */
            x0 = (int)srcX;
            y0 = (int)srcY;
            x1 = x0 + 1;
            y1 = y0 + 1;

            dx = srcX - x0;
            dy = srcY - y0;

            /* Boundary checks to avoid accessing outside the image */
            if (x0 >= 0 && x0 < width - 1 && y0 >= 0 && y0 < height - 1) {
                for (c = 0; c < 3; ++c) {
            /* Compute bilinear interpolation */
                    p00 = image[(y0 * width + x0) * 3 + c];
                    p01 = image[(y0 * width + x1) * 3 + c];
                    p10 = image[(y1 * width + x0) * 3 + c];
                    p11 = image[(y1 * width + x1) * 3 + c];

                    value = (p00 * (1 - dx) * (1 - dy)) + (p01 * dx * (1 - dy)) + \
                            (p10 * (1 - dx) * dy) + (p11 * dx * dy);

                    warpedImage[(y * outputWidth + x) * 3 + c] = (int8_t)value;
                }
            } else {
                /* Set to black if outside bounds */
                for (c = 0; c < 3; ++c) {
                    warpedImage[(y * outputWidth + x) * 3 + c] = 0;
                }
            }
        }
    }
} 

/**
 * \brief  Center and normalize a set of points for numerical stability.
 *
 * \param  points      Input points (n x d array).
 * \param  n           Number of points.
 * \param  d           Dimensionality of points (typically 2).
 * \param  matrix      Output normalization transform (d+1 x d+1 matrix).
 * \param  new_points  Transformed normalized points (n x d array).
 * 
 * \return None
 */
static void center_and_normalize(double points[][2], int n, int d, double matrix[][3], \
                        double new_points[][2])
{
    double centroid[d];
    double rms = 0.0;
    double norm_factor;
    double part_matrix[d + 1][d + 1];
    double points_h[n][d + 1];
    double new_points_h[n][d + 1];
    double centered_points[n][d];
    /* Calculate centroid */
    for (int i = 0; i < d; i++) {
        centroid[i] = 0;
        for (int j = 0; j < n; j++) {
            centroid[i] += points[j][i];
        }
        centroid[i] /= n;
    }
   
    /* Center the points */
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < d; i++) {
            centered_points[j][i] = points[j][i] - centroid[i];
        }
    }
   
    /* Calculate RMS */
    rms = 0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < d; i++) {
            rms += centered_points[j][i] * centered_points[j][i];
        }
    }
     
    rms = sqrt(rms / n);
    /* If all the points are the same, return NaN matrix and points */
    if (rms == 0) {
        for (int i = 0; i < d + 1; i++) {
            for (int j = 0; j < d + 1; j++) {
                matrix[i][j] = NAN;
            }
        }
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < d; i++) {
                new_points[j][i] = NAN;
            }
        }
        return;
    }
   
    /* Calculate normalization factor */
    norm_factor = sqrt(d) / rms;
   
    /* Construct part_matrix */
    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            if (i == j) {
                part_matrix[i][j] = norm_factor;
            } else {
                part_matrix[i][j] = 0;
            }
        }
        part_matrix[i][d] = -(norm_factor * centroid[i]);
    }
    part_matrix[d][d] = 1;
    part_matrix[d][1] = 0;
    part_matrix[d][0] = 0;
   
    /* Construct full matrix */
    for (int i = 0; i < d + 1; i++) {
        for (int j = 0; j < d + 1; j++) {
            matrix[i][j] = part_matrix[i][j];
        }
    }
   
    /* Construct homogeneous points */
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < d; i++) {
            points_h[j][i] = points[j][i];
        }
        points_h[j][d] = 1;
    }
   
    /* Transform points */
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < d + 1; i++) {
            new_points_h[j][i] = 0;
            for (int k = 0; k < d + 1; k++) {
                new_points_h[j][i] += matrix[i][k] * points_h[j][k];
            }
        }
    }
 
    /* Normalize transformed points */
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < d; i++) {
            new_points[j][i] = new_points_h[j][i] / new_points_h[j][d];
        }
    }
}

/**
 * \brief  Estimate a 2D homography from point correspondences using DLT.
 *
 * \param  src    Source points (n x 2). Overwritten with normalized coords.
 * \param  dst    Destination points (n x 2). Overwritten with normalized coords.
 * \param  n      Number of correspondences (>= 4).
 * \param  d      Dimensionality (must be 2).
 * \param  params Output homography (3 x 3).
 * 
 * \return None.
 */
static void estimate(double src[][2], double dst[][2], int n, int d, double params[][3]) 
{
    static double src_matrix[3][3];
    static double dst_matrix[3][3];
    static double dst_matrix_inv[3][3];
    static double H[3][3];
    static double A[10][9];
    double At[7][n * d];         /* A transpose */
    static double AAt[7][7];     /* At X A */
    static double V[7][7] = {0}; /* SVD output 7X7 */
    static double V_f[7][7];

    if (src == NULL || dst == NULL || params == NULL) {
        return;
    }
    if (d != 2) { /* implementation targets 2D homography */
        return;
    }
    if (n < 4) { /* at least 4 correspondences required */
        return;
    }
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < (d + 1) * (d + 1); j++) {
            A[i][j] = 0;
        }
    }

    /* Center and normalize points */
    center_and_normalize(src, n, d, src_matrix, src);
    center_and_normalize(dst, n, d, dst_matrix, dst);
    for (int ddim = 0; ddim < d; ddim++) {
        for (int i = 0; i < n; i++) {
            /* Fill A with src */
            for (int j = 0; j < d; j++) {
                A[ddim * n + i][ddim * (d + 1) + j] = src[i][j];
            }
            /* Set the specific column to 1 */
            A[ddim * n + i][ddim * (d + 1) + d] = 1;
            /* Fill another part of A with src */
            for (int j = 0; j < d; j++) {
                A[ddim * n + i][d * (d + 1) + j] = src[i][j];
            }
            /* Set the specific column to -1 */
            A[ddim * n + i][d * (d + 1) + d] = -1;
            /* Scale values by -dst */
            for (int j = 0; j <= d; j++) {
                A[ddim * n + i][d * (d + 1) + j] *= -dst[i][ddim];
            }
        }
    }
  
    /* copy the last column elements to 7th column and process with the array dim of A[n*d][7] */
    for (int i = 0; i < n * d; i++) {
        A[i][6] = A[i][8];
    }
    
    /* initialize V matrix as identity */
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            V[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }

    /* Compute transpose */
    for (int i = 0; i < n * d; i++) {
        for (int j = 0; j < 7; j++) {
            At[j][i] = A[i][j];
        }
    }

    /* Compute At x A */
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            AAt[i][j] = 0;
            for (int k = 0; k < n * d; ++k) {
                AAt[i][j] += At[i][k] * A[k][j];
            }
        }
    }

    /* SVD computation */
    for (int iter = 0; iter < CONFIG_APP_MAX_ITER; ++iter) {
        for (int p = 0; p < 6; ++p) {
            for (int q = p + 1; q < 7; ++q) {
                double app = AAt[p][p];
                double aqq = AAt[q][q];
                double apq = AAt[p][q];
                double theta = 0.5 * atan2(2.0 * apq, aqq - app);
                double c = cos(theta);
                double s = sin(theta);
                for (int k = 0; k < 7; ++k) {
                    double vkp = V[k][p];
                    double vkq = V[k][q];
                    V[k][p] = c * vkp - s * vkq;
                    V[k][q] = s * vkp + c * vkq;
                }
                for (int k = 0; k < 7; ++k) {
                    double akp = AAt[k][p];
                    double akq = AAt[k][q];
                    AAt[k][p] = c * akp - s * akq;
                    AAt[k][q] = s * akp + c * akq;
                }

                for (int k = 0; k < 7; ++k) {
                    double apk = AAt[p][k];
                    double aqk = AAt[q][k];
                    AAt[p][k] = c * apk - s * aqk;
                    AAt[q][k] = s * apk + c * aqk;
                }
            }
        }
    }

    /* Rotate the V matrix by 90 degree */
    int k = 0;
    for (int ii = 6; ii >= 0; ii--) {
        for (int jj = 0; jj < 7; jj++) {
            V_f[k][jj] = V[jj][ii];
        }
        k++;
    }
    
    /* Initialize params matrix 3x3 */
    for (int ii = 0; ii < d + 1; ii++) {
        for (int jj = 0; jj < d + 1; jj++) {
            params[ii][jj] = 0;
        }
    }

    /* Compute the params matrix */
    for (int ii = 0; ii < (d * 2 + 3) - 1; ii++) {
        params[ii / 3][ii % 3] = -V_f[6][ii] / V_f[6][6];
    }
    params[d][d] = 1;
    matrix_invert(dst_matrix, d + 1, dst_matrix_inv);
    matrix_multiply(dst_matrix_inv, d + 1, d + 1, params, d + 1, d + 1, H);
    matrix_multiply(H, d + 1, d + 1, src_matrix, d + 1, d + 1, params);

    /* Ensure that the last value of params is 1 */
    for (int i = 0; i < d + 1; i++) {
        for (int j = 0; j < d + 1; j++) {
            params[i][j] /= params[d][d];
        }
    }
}

/**
 * \brief Perform post-processing for Face ID + Hand Gesture Detection
 *
 * \param None
 * 
 * \return
 * - Number of faces detected after NMS (>= 1) if a valid face is found.
 * - 0 if no face is detected or face is rejected (too small, cutoff, etc.).
 * - 1 in some rejection cases (e.g., high MAE, side face, oversaturated face).
 */
static int32_t face_id_hgd_post_process() 
{
    int num_boxes = 0;
    int valid_detections = 0;
    int track_size = CONFIG_APP_TRACKED_SIZE;
    /* Adjust this factor to control how far the box can move before being considered lost */
    float move_factor = CONFIG_APP_MOVE_FACTOR; 
    int tracked_box_idx;
    int i, pos, box = 0;
    uint8_t pixel_value = 0;
    float x1 = 0, y1 = 0, x2 = 0, y2 = 0, cls = 0;
    int box_index = -1; /* box index of biggest face */
    float box_size = 0;
    float box_area = 0;
    float kptx, kpty, kpt_conf;
    int num_fe = 0;
    float box_scale;
    int num_kpt = 0;
    int num_nms_bbox;
    float box_area_temp = 0;
    int dark_pixel_count = 0;
    int bright_pixel_count = 0;
    uint8_t min_pixel_value = 1; 
    uint8_t max_pixel_value = 254; 
    float eye_to_eye_dist = 0;
    float mouth_to_eye_dist = 0;
    int faces_to_check;
    float mae_estimate = 0;
    float saturation_max_count = 0; 
    static bool is_initialized = false;
    static float kpt[CONFIG_APP_MAX_NUM_OF_KEYPOINTS];
    double params_emb[3][3];
    float transformationMatrix_emb[6];
    float fe[CONFIG_APP_TOTAL_EMBEDDINGS_COUNT];
    TickType_t nn_time_fe, pp_time_fe;
    usb_cdc *p_cdc_dev_320 = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
#if UC_PROFILING_INFO
    TickType_t pp_time_fd = xTaskGetTickCount();
    TickType_t hd_pp_time, second_pp_time, tracker_time, second_infer_time , second_prep_time, \
    read_time;
#endif
    if (face_id_hgd_mode_control_flag == 0 || (face_id_to_hgd_flag == false && \
        face_id_hgd_mode_control_flag == 1)) {
        if (!g_all_tens_params) {
            LOG_ERROR(LOG_MOD_GENERIC, "post_process: g_all_tens_params is NULL.\n");
            return -1;
        }

        g_box1_params = &g_all_tens_params[0];
        g_box2_params = &g_all_tens_params[2];
        g_cls_params = &g_all_tens_params[1];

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
            if (get_cls(g_cls_params, box, &cls)) {
                LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_cls failed at index %d\n", box);
                continue;
            }

            if (cls > confidence_threshold) {
                if(get_box_coords(g_box1_params, box, &x1, &y1) != 0 || \
                   get_box_coords(g_box2_params, box, &x2, &y2) != 0) {
                    LOG_ERROR(LOG_MOD_GENERIC, "post_process: get_box_coords \
                        failed at index %d\n", box);
                    continue;
                }
                pos = valid_detections * NMS_COLOMNS;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_TOP]    =  x1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_TOP]    =  y1;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_X_BOTTOM] =  x2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_Y_BOTTOM] =  y2;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_CONF]     =  cls;
                g_nms_params->p_filtered_matrix->p_array[pos + NMS_ORG_IDX]  =  box;
            
                valid_detections++;
                
                if (valid_detections >= g_nms_params->max_detections) {
                    break;
                }
            }
        }

        g_nms_params->p_filtered_matrix->rows = valid_detections;
        g_nms_params->p_filtered_matrix->cols = NMS_COLOMNS;

        if (valid_detections == 0) {
            face_off_check = 1;
            face_match_found_check_flag = 0;
            return 0;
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
                bbox[i].class_id = 0; 
                bbox[i].kptx = 0;
                bbox[i].kpty = 0;
                bbox[i].kpt_conf = 0;   
                bbox[i].keep = true;
            }
        }

        if (num_nms_bbox != 0) {
            face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_DETECTED;
        }
        if (num_nms_bbox != 0) {
            /* Check if the detected face does NOT have a name assigned */
            if (strcmp(faceid[0].name, " ") == 0) {
                /* If a new face appears after a reset, restart the count */
                if (!unnamed_face_present) {
                    frame_reg_count = 0; 
                }
                frame_reg_count++;
                /* Mark that an unnamed face is currently present */
                unnamed_face_present = true;
                /* Reset known face tracking when an unnamed face appears */
                known_face_present = false;
            } else if (face_detect_flag == 1) {
                /* If a new known face appears after no detection, restart the count */
                if (!known_face_present) {
                    frame_det_count = 0; 
                }
                frame_det_count++;
                known_face_present = true; 
                /* Reset unnamed face tracking when a known face appears */
                unnamed_face_present = false;
            }
        } else {
            /* If no face is detected, check if the last face was unnamed */
            if (unnamed_face_present) {
                frame_reg_count = 0; 
                face_enrol_duration = 0;
            }
            /* If no face is detected, check if the last face was known */
            if (known_face_present) {
                frame_det_count = 0; 
                face_detect_duration = 0;
            }
            /* No face is detected now, reset the flag */
            unnamed_face_present = false;
            known_face_present = false;
        }
        face_count = num_nms_bbox;
        if (face_count == 0 && face_id_hgd_mode_control_flag == 1) {
            flash_read_flag = 1;
        }
#if UC_PROFILING_INFO
        pp_time_fd = xTaskGetTickCount() - pp_time_fd;
        LOG_DEBUG(LOG_MOD_GENERIC, "----- Post-process time for Face detection: %d msec\n", \
                  pp_time_fd);
        LOG_INFO(LOG_MOD_GENERIC, "----- Number of Faces detected: %d ----\n", num_nms_bbox);
#endif
        if (face_id_hgd_mode_control_flag == 0) {   
            box_area = size_thresh; 
            for (int i = 0; i < num_nms_bbox; i++) {
            /* Normalize the box coordinates */
                x1 = (bbox[i].x1) / IMAGE_WIDTH;
                y1 = (bbox[i].y1 + crop_offset) / IMAGE_HEIGHT;
                x2 = (bbox[i].x2) / IMAGE_WIDTH;
                y2 = (bbox[i].y2 + crop_offset) / IMAGE_HEIGHT;
                box_area_temp = sqrt((x2 - x1) * (y2 - y1));

                if (box_area_temp > box_area) {
                    box_area = box_area_temp;
		    /* compute box_size which will play a role in */
                    box_size = box_area * box_area; 
                    box_index = i;
                }
            }
            
            if (box_index == -1 && num_nms_bbox != 0) {
                face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_TOO_SMALL;
#if UC_PROFILING_INFO
                LOG_INFO(LOG_MOD_GENERIC, "Face is more than 1.5m away\n"); 
#endif
            }
            
            if (box_index == -1 || num_nms_bbox == 0) {
                return 0;
            }

            if (border_flag == 1) {
            /* Normalize box coordinates */
                x1 = (bbox[box_index].x1) / IMAGE_WIDTH;
                y1 = (bbox[box_index].y1 + crop_offset) / IMAGE_HEIGHT;
                x2 = (bbox[box_index].x2) / IMAGE_WIDTH;
                y2 = (bbox[box_index].y2 + crop_offset) / IMAGE_HEIGHT;

                if (!(x1 > border_thresh && y1 > border_thresh && x2 < \
		      (1 - border_thresh) && y2 < (1 - border_thresh))) {
#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "Ignoring cut off faces\n");
#endif
                    return 0;
                }
            }
#if UC_PROFILING_INFO
            TickType_t pre_time_kpt = xTaskGetTickCount();
#endif
            /* Store the bounding boxes */
            streaming_face_data[0].x1 = face_box[0].x1 = (bbox[box_index].x1);
            streaming_face_data[0].y1 = face_box[0].y1 = (bbox[box_index].y1);
            streaming_face_data[0].x2 = face_box[0].x2 = (bbox[box_index].x2);
            streaming_face_data[0].y2 = face_box[0].y2 = (bbox[box_index].y2);
            streaming_face_data[0].cls = face_box[0].cls = bbox[box_index].cls;
            strncpy(streaming_face_data[0].name, " ", CONFIG_APP_FACE_NAME_MAX - 1);
            streaming_face_data[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
            memset(dst_stream, 0, sizeof(dst_stream));
            /* Calculate x, y, w, h */
            float xt, yt, wt, ht, bt;
            xt = (face_box[0].x1 + face_box[0].x2) / 2;
            yt = (face_box[0].y1 + face_box[0].y2) / 2;
            wt = face_box[0].x2 - face_box[0].x1;
            ht = face_box[0].y2 - face_box[0].y1;
            bt = MAX(wt, ht) * 1.3; /* increasing the box size by 30 percent */
            fx1 = face_box[0].x1 = xt - bt / 2;
            fy1 = face_box[0].y1 = yt - bt / 2;
            fx2 = face_box[0].x2 = xt + bt / 2;
            fy2 = face_box[0].y2 = yt + bt / 2;

#if CONFIG_HD_MODEL
            int px1, px2, py1, py2;
            px1 = MAX((int)(face_box[0].x1/2)*2, 0);
            py1 = MAX((int)(face_box[0].y1/2)*2, 0);
            px2 = MIN((int)(face_box[0].x2/2)*2, CONFIG_APP_MODEL_INPUT_WIDTH);
            py2 = MIN((int)(face_box[0].y2/2)*2, CONFIG_APP_MODEL_INPUT_HEIGHT);
            fx1 = (float)px1;
            fy1 = (float)py1;
            fx2 = (float)px2;
            fy2 = (float)py2;
            face_box[0].x1 = face_box[0].x1 - px1;
            face_box[0].y1 = face_box[0].y1 - py1;
            face_box[0].x2 = face_box[0].x2 - px1;
            face_box[0].y2 = face_box[0].y2 - py1;
            in_out_sizes_t crop_size = {.input_width = CONFIG_APP_MODEL_INPUT_WIDTH, .input_height =  \
                                        CONFIG_APP_MODEL_INPUT_HEIGHT, .output_width = (px2) -  (px1), \
                                        .output_height = (py2) - (py1)};
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
            image_cropxy(crop_size, image_frame, px1, py1);
#endif
            if ((px2 - px1) * (py2 - py1) * 3 > CONFIG_APP_MODEL_INPUT_WIDTH*CONFIG_APP_MODEL_INPUT_HEIGHT) {
                face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_TOO_BIG;
                LOG_INFO(LOG_MOD_GENERIC, "Very Big face!!!!!!!!!\n");
                return num_nms_bbox;
            }

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED 
            demosaic_w_h(image_frame, rgb, FAST_DEMOSAIC, px2-px1, py2-py1);
#endif

#endif
            double dst_kpt[4][2] = {{face_box[0].x1, face_box[0].y1}, \
                                    {face_box[0].x2, face_box[0].y1}, 
                                    {face_box[0].x1, face_box[0].y2},\
                                    {face_box[0].x2, face_box[0].y2}};

            /* 56x56x3 is the keypoint model input size */
            double src_kpt[4][2] = {{0, 0}, {CONFIG_APP_KPT_MODEL_INPUT_WIDTH, 0},\
                                            {0, CONFIG_APP_KPT_MODEL_INPUT_HEIGHT}, \
                                            {CONFIG_APP_KPT_MODEL_INPUT_WIDTH, CONFIG_APP_KPT_MODEL_INPUT_HEIGHT}}; 
            float transformationMatrix_kpt[6];

            double params_kpt[3][3] = {0};
            int n = 4, d = 2;
            estimate(src_kpt, dst_kpt, n, d, params_kpt);

            /* Store the params values to tranformation matrix */
            transformationMatrix_kpt[0] = params_kpt[0][0];
            transformationMatrix_kpt[1] = params_kpt[0][1];
            transformationMatrix_kpt[2] = params_kpt[0][2];
            transformationMatrix_kpt[3] = params_kpt[1][0];
            transformationMatrix_kpt[4] = params_kpt[1][1];
            transformationMatrix_kpt[5] = params_kpt[1][2];

#if CONFIG_HD_MODEL
            warpImage(rgb, rgb_kpt, px2 - px1, py2 - py1, \
                      transformationMatrix_kpt, CONFIG_APP_KPT_MODEL_INPUT_WIDTH, 
                      CONFIG_APP_KPT_MODEL_INPUT_HEIGHT);
#endif
            
            if (do_norm_flag == 1) {
                unsigned long int sum = 0;
                float mean;
                float scaling_factor;
                for (int i = 0; i < CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3; i++) {
                    /* add 128 to shift the int8 values to range 0-255 */
                    sum = sum + (uint8_t)(rgb_kpt[i] + 128); 
                }
                mean = ((float)sum) / (CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3);
                scaling_factor = 100.0 / mean;
                for (int i = 0; i < CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3; i++) {
                    int x = (int)((rgb_kpt[i] + 128) * scaling_factor);
                    if (x > 255) {
                        x = 255; /* clip the value if exceeds 255 */
                    }
                    /* shif the values again to range -128 to 127 */
                    rgb_kpt[i] = (int8_t)(x - 128); 
                }
            }

#if UC_PROFILING_INFO
            pre_time_kpt = xTaskGetTickCount() - pre_time_kpt;
            LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre-process time for Keypoint detection: %d msec\n", \
                      pre_time_kpt);
            TickType_t nn_time_kpt = xTaskGetTickCount();
#endif

            if (infer_run_kpt(rgb_kpt, NULL) != INFER_SUCCESS) {
                LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection \
                          - infer_run_kpt failed\n");
                return 0;
            }

#if UC_PROFILING_INFO
            nn_time_kpt = xTaskGetTickCount() - nn_time_kpt;
            LOG_INFO(LOG_MOD_GENERIC, "----- Inference time for Keypoint model: %d msec\n", \
                     nn_time_kpt);
            TickType_t pp_time_kpt = xTaskGetTickCount();
#endif
            /* extract the raw keypoint tensors */
            g_kpt_params = &g_all_tens_params[0];
            num_kpt = g_kpt_params->dim[1];

            /* extract raw mae value tensor */
            g_mae_params = &g_all_tens_params[1];
            get_cls(g_mae_params, 0, &mae_estimate);

            if (mae_estimate > mae_thresh) {
                face_identification_status = FACE_IDENTIFICATION_STATUS_IMPROPER_FACE;
#if UC_PROFILING_INFO
                LOG_INFO(LOG_MOD_GENERIC, "High Mae value: %1.3f\n", mae_estimate);
#endif    
                return 1;
            }
            for (int k = 0; k < num_kpt; k++) {
                get_cls(g_kpt_params, k, &kpt[k]); /* apply dequantization */
                kpt[k] /= 56.0;                    /* normalize the keypoints */
            }
            
            /* Keypoint averaging */
            
            kpt_avg[0].x1 = (kpt[72] + kpt[74] + kpt[76] + kpt[78] + kpt[80] + kpt[82]) / 6.0;
            kpt_avg[0].y1 = (kpt[73] + kpt[75] + kpt[77] + kpt[79] + kpt[81] + kpt[83]) / 6.0;
            kpt_avg[1].x1 = (kpt[84] + kpt[86] + kpt[88] + kpt[90] + kpt[92] + kpt[94]) / 6.0;
            kpt_avg[1].y1 = (kpt[85] + kpt[87] + kpt[89] + kpt[91] + kpt[93] + kpt[95]) / 6.0;
            kpt_avg[2].x1 = kpt[60];
            kpt_avg[2].y1 = kpt[61];
            kpt_avg[3].x1 = kpt[96];
            kpt_avg[3].y1 = kpt[97];
            kpt_avg[4].x1 = kpt[108];
            kpt_avg[4].y1 = kpt[109];

            eye_to_eye_dist = ((kpt_avg[0].x1 - kpt_avg[1].x1) * \
                               (kpt_avg[0].x1 - kpt_avg[1].x1)) + 
                               ((kpt_avg[0].y1 - kpt_avg[1].y1) * (kpt_avg[0].y1 - kpt_avg[1].y1));
            mouth_to_eye_dist = ((kpt_avg[4].x1 - kpt_avg[1].x1) *\
                                (kpt_avg[4].x1 - kpt_avg[1].x1)) + \
                                 ((kpt_avg[4].y1 - kpt_avg[1].y1) * \
				  (kpt_avg[4].y1 - kpt_avg[1].y1));

            if ((eye_to_eye_dist / mouth_to_eye_dist) <= side_thresh) {
                face_identification_status = FACE_IDENTIFICATION_STATUS_IMPROPER_FACE;
#if UC_PROFILING_INFO
                LOG_INFO(LOG_MOD_GENERIC, "High Ratio of eye distance \
                         over eye to mouth distance\n");
#endif
                return 1;
            }
#if UC_PROFILING_INFO
            pp_time_kpt = xTaskGetTickCount() - pp_time_kpt;
            LOG_DEBUG(LOG_MOD_GENERIC, "----- Post-process time \
                      for Keypoint detection: %d msec\n", \
                      pp_time_kpt);
            TickType_t pre_time_fe = xTaskGetTickCount();
#endif
            
            n = 5; /* process 5 landmarks from the keypoint averaging */

            /* Landmark template provided */
            double src_emb[5][2] = {{38.2946, 51.6963}, {73.5318, 51.5014}, {56.0252, 71.7366}, \
                                    {41.5493, 92.3655}, {70.729904, 92.2041}};
            double dst_emb[5][2];

            for (int k = 0; k < 5; k++) {
            /* Scale the keypoints (average) */
                dst_emb[k][0] = kpt_avg[k].x1 * bt + face_box[0].x1;
                dst_emb[k][1] = kpt_avg[k].y1 * bt + face_box[0].y1;
            }
#if CONFIG_HD_MODEL
            for (int k = 0, i = 0; k < 68; k++, i += 2) {
                dst_stream[k][0] = (uint16_t) (kpt[i] * bt + px1);      /* x-coordinate */
                dst_stream[k][1] = (uint16_t) (kpt[i + 1] * bt + py1);  /* y-coordinate */
            }
#endif
            
            estimate(src_emb, dst_emb, n, d, params_emb);
            /* store the values to transformation matrix */
            transformationMatrix_emb[0] = params_emb[0][0];
            transformationMatrix_emb[1] = params_emb[0][1];
            transformationMatrix_emb[2] = params_emb[0][2];
            transformationMatrix_emb[3] = params_emb[1][0];
            transformationMatrix_emb[4] = params_emb[1][1];
            transformationMatrix_emb[5] = params_emb[1][2];

#if CONFIG_HD_MODEL
            warpImage(rgb, rgb_kpt, px2-px1, py2-py1, transformationMatrix_emb, \
                      CONFIG_APP_EMB_MODEL_INPUT_WIDTH, CONFIG_APP_EMB_MODEL_INPUT_HEIGHT);
#endif
            memcpy(rgb, rgb_kpt, CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3 * \
                   sizeof(rgb[0]));

            if (saturation_flag == 1) {
                saturation_max_count = CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3 * \
                saturation_thresh; /* Limit for number of saturated pixels */

                /* consider the center portion(56x56) of the 112x112 image */
                for (int i = 28; i < CONFIG_APP_FACE_CROP_START_Y; i++) {
                    for (int j = 28; j < CONFIG_APP_FACE_CROP_END_Y; j++) {
                        int base_index = (i * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT + j) * 3;
                        for (int c = 0; c < 3; c++) {
                            pixel_value = (uint8_t)(rgb[base_index + c] + 128); /* scale to 0-255 */
                            if (pixel_value < min_pixel_value) {
                                dark_pixel_count++; /* increment dark pixel count */
                            }
                            if (pixel_value > max_pixel_value) {
                                bright_pixel_count++; /* increment bright pixel count */
                            }
                        }
                    }
                }
            
                if (dark_pixel_count > saturation_max_count || \
                    bright_pixel_count > saturation_max_count) {
                    face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_OVER_SATURATED;

#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "Ignoring Junk Face ");
                    if (dark_pixel_count > saturation_max_count) {
                        LOG_INFO(LOG_MOD_GENERIC, "More Dark pixels: %d \n", dark_pixel_count);
                    }
                    if (bright_pixel_count > saturation_max_count) {
                        LOG_INFO(LOG_MOD_GENERIC, "More bright pixels: %d\n", bright_pixel_count);
                    }
#endif 
                    return 1;
                }
            }
            
            /* Normalization part */
            if (do_norm_flag == 1) {
                unsigned long int sum = 0;
                float mean;
                float scaling_factor;
                for (int i = 0; i < CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3; i++) {
                    sum = sum + (uint8_t)(rgb[i] + 128);
                }
            
                mean = ((float)sum) / (CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3);
                scaling_factor = 100.0 / mean;
                for (int i = 0; i < CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3; i++) {
                    int x = (int)((rgb[i] + 128) * scaling_factor);
                    if (x > 255) {
                        x = 255;
                    }
                    rgb[i] = (int8_t)(x - 128);
                }
            }

#if UC_PROFILING_INFO
            pre_time_fe = xTaskGetTickCount() - pre_time_fe;
            LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre-process time for Face embedding: %d msec\n", \
                      pre_time_fe);
            nn_time_fe = xTaskGetTickCount();
#endif
            if (infer_run_emb(rgb, NULL) != INFER_SUCCESS) {
                LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection - \
                          infer_run_emb failed\n");
                return 0;
            }

#if UC_PROFILING_INFO
            nn_time_fe = xTaskGetTickCount() - nn_time_fe;
            LOG_INFO(LOG_MOD_GENERIC, "----- Inference time for Face Embedding model: %d msec\n", \
                     nn_time_fe);
            pp_time_fe = xTaskGetTickCount();
#endif
            /* Extract face embedding tensors and apply dequantization */
            g_fe_params = &g_all_tens_params[0];
            num_fe = g_fe_params->dim[1];

            for (int k = 0; k < num_fe; k++) {
                get_cls(g_fe_params, k, &fe[k]);
            }
            /* Face Enrollment Mode */
            if (do_face_match_enrollment(fe, box_size)) {
                strncpy(streaming_face_data[0].name, faceid[0].name, CONFIG_APP_FACE_NAME_MAX - 1);
                streaming_face_data[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
            }
            if (streaming_face_data[0].name[0] != '\0' && \
                strcmp(streaming_face_data[0].name, " ") != 0) {
                memcpy(comparision_embedding_templates[0], \
                embedding_templates[0], \
                sizeof(comparision_embedding_templates[0]));
            }
            if (enroled_count == 1) {
                auto_enrol_flag = 0;
            }

        } else if (face_id_hgd_mode_control_flag == 1 && face_id_to_hgd_flag == false) {
            BoxInfo sorted_boxes[CONFIG_APP_MAX_SORTED_BOXES];
            int valid_count = 0;
            for (int i = 0; i < num_nms_bbox && valid_count < CONFIG_APP_MAX_SORTED_BOXES; i++) {
                float w = bbox[i].x2 - bbox[i].x1;
                float h = bbox[i].y2 - bbox[i].y1;

                if (w > 0 && h > 0) {
                    sorted_boxes[valid_count].index = i;
                    sorted_boxes[valid_count].area = w * h;
                    valid_count++;
                }
            }

            for (int i = 0; i < valid_count - 1; i++) {
                for (int j = 0; j < valid_count - i - 1; j++) {
                    if (sorted_boxes[j].area < sorted_boxes[j + 1].area) {
                        BoxInfo temp = sorted_boxes[j];
                        sorted_boxes[j] = sorted_boxes[j + 1];
                        sorted_boxes[j + 1] = temp;
                    }
                }
            }
            /* Reset the flag at the start of every frame */
            face_id_to_hgd_flag = false; 

            faces_to_check = (valid_count < max_faces_to_verify) ? valid_count : \
            max_faces_to_verify;
            for (int i = 0; i < faces_to_check; i++) {
                int idx = sorted_boxes[i].index;
#if UC_PROFILING_INFO
                LOG_INFO(LOG_MOD_GENERIC, "Face %d: Box index = %d, \
                         Area = %.2f\n", i + 1, idx, sorted_boxes[i].area);
#endif
            }

            for (int i = 0; i < faces_to_check; ++i) {
                int box_index_ver = sorted_boxes[i].index; 

                /* Calculate normalized box size for the current face */
                float x1_norm = (bbox[box_index_ver].x1) / IMAGE_WIDTH;
                float y1_norm = (bbox[box_index_ver].y1 + crop_offset) / IMAGE_HEIGHT;
                float x2_norm = (bbox[box_index_ver].x2) / IMAGE_WIDTH;
                float y2_norm = (bbox[box_index_ver].y2 + crop_offset) / IMAGE_HEIGHT;
                box_size = (x2_norm - x1_norm) * (y2_norm - y1_norm);
                if (border_flag == 1) {
                    if (!(x1_norm > border_thresh && y1_norm > border_thresh &&
                          x2_norm < (1 - border_thresh) && y2_norm < (1 - border_thresh))) {
#if UC_PROFILING_INFO
                            LOG_INFO(LOG_MOD_GENERIC, "Ignoring cut off faces\n");
#endif
                            img_cdc_log_sync_flag = false;
                    }
                }
#if UC_PROFILING_INFO
                TickType_t pre_time_kpt = xTaskGetTickCount();
#endif
                /* Store the bounding boxes */
                streaming_face_data[0].x1 = face_box[0].x1 = (bbox[box_index_ver].x1);
                streaming_face_data[0].y1 = face_box[0].y1 = (bbox[box_index_ver].y1);
                streaming_face_data[0].x2 = face_box[0].x2 = (bbox[box_index_ver].x2);
                streaming_face_data[0].y2 = face_box[0].y2 = (bbox[box_index_ver].y2);
                streaming_face_data[0].cls = face_box[0].cls = bbox[box_index_ver].cls;
                strncpy(streaming_face_data[0].name, " ", CONFIG_APP_FACE_NAME_MAX - 1);
                streaming_face_data[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
                memset(dst_stream, 0, sizeof(dst_stream));
                memset(&final_boxes, 0, sizeof(bounding_box_t));
                
                /* Take right ROI and store in final_boxes for face recognition */
                float roi_width = (bbox[box_index_ver].x2 - bbox[box_index_ver].x1);
                float roi_height = (bbox[box_index_ver].y2 - bbox[box_index_ver].y1);

                final_boxes.x1 = (bbox[box_index_ver].x1 + 1.5 * roi_width);
                final_boxes.y1 = (bbox[box_index_ver].y1 - 1.2 * roi_height);
                /* Clamp x1, y1 */
                final_boxes.x1 = fmax(final_boxes.x1, 0.0f);
                final_boxes.y1 = fmax(final_boxes.y1, 0.0f);

                final_boxes.x2 = final_boxes.x1 + (2.5f * roi_width);   
                final_boxes.y2 = final_boxes.y1 + (2.9f * roi_height);

                /* Clamp x2, y2 to image boundaries */
                final_boxes.x2 = fmin(final_boxes.x2, (float)CONFIG_APP_MODEL_INPUT_WIDTH  - 1.0f);
                final_boxes.y2 = fmin(final_boxes.y2, (float)CONFIG_APP_MODEL_INPUT_HEIGHT - 1.0f);

                /* Ensure box has valid area */
                if (final_boxes.x2 <= final_boxes.x1) {
                    final_boxes.x2 = final_boxes.x1 + 1.0f;
                }
                if (final_boxes.y2 <= final_boxes.y1) {
                    final_boxes.y2 = final_boxes.y1 + 1.0f;
                }

                final_boxes.cls = bbox[box_index_ver].cls;
                final_boxes.idx = bbox[box_index_ver].idx;
                final_boxes.keep = bbox[box_index_ver].keep;
                final_boxes.class_id = 0;
                final_boxes.kptx      = 0.0f;
                final_boxes.kpty      = 0.0f;
                final_boxes.kpt_conf  = 0.0f;
                float xt, yt, wt, ht, bt;
                /* Calculate x, y, w, h */
                xt = (face_box[0].x1 + face_box[0].x2) / 2;
                yt = (face_box[0].y1 + face_box[0].y2) / 2;
                wt = face_box[0].x2 - face_box[0].x1;
                ht = face_box[0].y2 - face_box[0].y1;
                bt = MAX(wt, ht) * 1.3; /* increasing the box size by 30 percent */
                fx1 = face_box[0].x1 = xt - bt / 2;
                fy1 = face_box[0].y1 = yt - bt / 2;
                fx2 = face_box[0].x2 = xt + bt / 2;
                fy2 = face_box[0].y2 = yt + bt / 2;

#if CONFIG_HD_MODEL
                int px1, px2, py1, py2;
                px1 = MAX((int)(face_box[0].x1/2)*2, 0);
                py1 = MAX((int)(face_box[0].y1/2)*2, 0);
                px2 = MIN((int)(face_box[0].x2/2)*2, CONFIG_APP_MODEL_INPUT_WIDTH);
                py2 = MIN((int)(face_box[0].y2/2)*2, CONFIG_APP_MODEL_INPUT_HEIGHT);

                fx1 = (float)px1;
                fy1 = (float)py1;
                fx2 = (float)px2;
                fy2 = (float)py2;
                
                face_box[0].x1 = face_box[0].x1 - px1;
                face_box[0].y1 = face_box[0].y1 - py1;
                face_box[0].x2 = face_box[0].x2 - px1;
                face_box[0].y2 = face_box[0].y2 - py1;

                in_out_sizes_t crop_size = {.input_width = CONFIG_APP_MODEL_INPUT_WIDTH, .input_height = \
                                            CONFIG_APP_MODEL_INPUT_HEIGHT, .output_width = (px2) -  (px1), \
                                            .output_height = (py2) - (py1)};
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                image_cropxy(crop_size, image_frame, px1, py1);
#endif
                
                if ((px2-px1) * (py2-py1) * 3 > CONFIG_APP_MODEL_INPUT_WIDTH*CONFIG_APP_MODEL_INPUT_HEIGHT) {
                    face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_TOO_BIG;
                    LOG_INFO(LOG_MOD_GENERIC, "Very Big face!!!!!!!!!\n");
                    img_cdc_log_sync_flag = false;
                    continue;
                }

#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED 
                demosaic_w_h(image_frame, rgb, FAST_DEMOSAIC, px2-px1, py2-py1);
#endif

#endif
                double dst_kpt[4][2] = {{face_box[0].x1, face_box[0].y1}, \
                                        {face_box[0].x2, face_box[0].y1}, \
                                        {face_box[0].x1, face_box[0].y2}, \
                                        {face_box[0].x2, face_box[0].y2}};

                /* 56x56x3 is the keypoint model input size */
                double src_kpt[4][2] = {{0, 0}, {CONFIG_APP_KPT_MODEL_INPUT_WIDTH, 0}, \
                                        {0, CONFIG_APP_KPT_MODEL_INPUT_HEIGHT}, \
                                        {CONFIG_APP_KPT_MODEL_INPUT_WIDTH, CONFIG_APP_KPT_MODEL_INPUT_HEIGHT}}; 
                float transformationMatrix_kpt[6];
                double params_kpt[3][3] = {0};
                int n = 4, d = 2; /* d -> columns of src & dst, n-> rows of src & dst */ 
                estimate(src_kpt, dst_kpt, n, d, params_kpt);

                /* Store the params values to tranformation matrix */
                transformationMatrix_kpt[0] = params_kpt[0][0];
                transformationMatrix_kpt[1] = params_kpt[0][1];
                transformationMatrix_kpt[2] = params_kpt[0][2];
                transformationMatrix_kpt[3] = params_kpt[1][0];
                transformationMatrix_kpt[4] = params_kpt[1][1];
                transformationMatrix_kpt[5] = params_kpt[1][2];

#if CONFIG_HD_MODEL
                memset(rgb_kpt, 0, CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3);
                warpImage(rgb, rgb_kpt, px2-px1, py2-py1, transformationMatrix_kpt, \
                          CONFIG_APP_KPT_MODEL_INPUT_WIDTH, \
                          CONFIG_APP_KPT_MODEL_INPUT_HEIGHT);
#endif
                
                if (do_norm_flag == 1) {
                    unsigned long int sum = 0;
                    float mean;
                    float scaling_factor;
                    for (int i = 0; i < CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3; i++) {
                        /* add 128 to shift the int8 values to range 0-255 */
                        sum = sum + (uint8_t)(rgb_kpt[i] + 128); 
                    }
                    mean = ((float)sum) / (CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3);
                    scaling_factor = 100.0 / mean;
                    for (int i = 0; i < CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3; i++) {
                        int x = (int)((rgb_kpt[i] + 128) * scaling_factor);
                        if (x > 255) {
                            x = 255; /* clip the value if exceeds 255 */
                        }
                        /* shif the values again to range -128 to 127 */
                        rgb_kpt[i] = (int8_t)(x - 128); 
                    }
                }

#if UC_PROFILING_INFO
                pre_time_kpt = xTaskGetTickCount() - pre_time_kpt;
                LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre-process time \
                          for Keypoint detection: %d msec\n", \
                          pre_time_kpt);
                TickType_t nn_time_kpt = xTaskGetTickCount();
#endif
                if (infer_run_kpt(rgb_kpt, NULL) != INFER_SUCCESS) {
                    LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection \
                              - infer_run_kpt failed\n");
                    return 0;
                }

#if UC_PROFILING_INFO
                nn_time_kpt = xTaskGetTickCount() - nn_time_kpt;
                LOG_INFO(LOG_MOD_GENERIC, "----- Inference time for Keypoint model: %d msec\n", \
                         nn_time_kpt);
                TickType_t pp_time_kpt = xTaskGetTickCount();
#endif
                /* extract the raw keypoint tensors */
                g_kpt_params = &g_all_tens_params[0];
                num_kpt = g_kpt_params->dim[1];

                /* extract raw mae value tensor */
                g_mae_params = &g_all_tens_params[1];
                get_cls(g_mae_params, 0, &mae_estimate);

                if (mae_estimate > mae_thresh) {
                    face_identification_status = FACE_IDENTIFICATION_STATUS_IMPROPER_FACE;
#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "High Mae value: %1.3f\n", mae_estimate);
#endif
                    img_cdc_log_sync_flag = false;  
                }
                for (int k = 0; k < num_kpt; k++) {
                    get_cls(g_kpt_params, k, &kpt[k]); /* apply dequantization */
                    kpt[k] /= 56.0;                    /* normalize the keypoints */
                }
                /* Keypoint averaging */ 
                kpt_avg[0].x1 = (kpt[72] + kpt[74] + kpt[76] + kpt[78] + kpt[80] + kpt[82]) / 6.0;
                kpt_avg[0].y1 = (kpt[73] + kpt[75] + kpt[77] + kpt[79] + kpt[81] + kpt[83]) / 6.0;
                kpt_avg[1].x1 = (kpt[84] + kpt[86] + kpt[88] + kpt[90] + kpt[92] + kpt[94]) / 6.0;
                kpt_avg[1].y1 = (kpt[85] + kpt[87] + kpt[89] + kpt[91] + kpt[93] + kpt[95]) / 6.0;
                kpt_avg[2].x1 = kpt[60];
                kpt_avg[2].y1 = kpt[61];
                kpt_avg[3].x1 = kpt[96];
                kpt_avg[3].y1 = kpt[97];
                kpt_avg[4].x1 = kpt[108];
                kpt_avg[4].y1 = kpt[109];
                eye_to_eye_dist = ((kpt_avg[0].x1 - kpt_avg[1].x1) * \
                                   (kpt_avg[0].x1 - kpt_avg[1].x1)) + \
                                   ((kpt_avg[0].y1 - kpt_avg[1].y1) * \
                                   (kpt_avg[0].y1 - kpt_avg[1].y1));
                mouth_to_eye_dist = ((kpt_avg[4].x1 - kpt_avg[1].x1) * \
                                     (kpt_avg[4].x1 - kpt_avg[1].x1)) + \
                                     ((kpt_avg[4].y1 - kpt_avg[1].y1) * \
                                     (kpt_avg[4].y1 - kpt_avg[1].y1));
                if ((eye_to_eye_dist / mouth_to_eye_dist) <= side_thresh) {
                    face_identification_status = FACE_IDENTIFICATION_STATUS_IMPROPER_FACE;
#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "High Ratio of eye distance \
                             over eye to mouth distance\n");
#endif
                    img_cdc_log_sync_flag = false;
                }
#if UC_PROFILING_INFO
                pp_time_kpt = xTaskGetTickCount() - pp_time_kpt;
                LOG_DEBUG(LOG_MOD_GENERIC, "----- Post-process time \
                          for Keypoint detection: %d msec\n", \
                          pp_time_kpt);
                TickType_t pre_time_fe = xTaskGetTickCount();
#endif

                n = 5; /* process 5 landmarks from the keypoint averaging */

                /* Landmark template provided */
                double src_emb[5][2] = {{38.2946, 51.6963},\
                                        {73.5318, 51.5014}, {56.0252, 71.7366}, \
                                        {41.5493, 92.3655}, {70.729904, 92.2041}};
                double dst_emb[5][2];

                for (int k = 0; k < 5; k++) {
                /* Scale the keypoints (average) */
                    dst_emb[k][0] = kpt_avg[k].x1 * bt + face_box[0].x1;
                    dst_emb[k][1] = kpt_avg[k].y1 * bt + face_box[0].y1;
                }
#if CONFIG_HD_MODEL
                for (int k = 0, i = 0; k < 68; k++, i += 2) {
                    dst_stream[k][0] = (uint16_t) (kpt[i] * bt + px1);      /* x-coordinate */
                    dst_stream[k][1] = (uint16_t) (kpt[i + 1] * bt + py1);  /* y-coordinate */
                }
#endif
                
                estimate(src_emb, dst_emb, n, d, params_emb);
                /* store the values to transformation matrix */
                transformationMatrix_emb[0] = params_emb[0][0];
                transformationMatrix_emb[1] = params_emb[0][1];
                transformationMatrix_emb[2] = params_emb[0][2];
                transformationMatrix_emb[3] = params_emb[1][0];
                transformationMatrix_emb[4] = params_emb[1][1];
                transformationMatrix_emb[5] = params_emb[1][2];

#if CONFIG_HD_MODEL
                warpImage(rgb, rgb_kpt, px2-px1, py2-py1, transformationMatrix_emb, \
                    	  CONFIG_APP_EMB_MODEL_INPUT_WIDTH, CONFIG_APP_EMB_MODEL_INPUT_HEIGHT);
#endif
                memcpy(rgb, rgb_kpt, CONFIG_APP_EMB_MODEL_INPUT_WIDTH * \
                       CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3 * sizeof(rgb[0]));

                if (saturation_flag == 1) {
		    /* Limit for number of saturated pixels */
                    saturation_max_count = CONFIG_APP_KPT_MODEL_INPUT_WIDTH * CONFIG_APP_KPT_MODEL_INPUT_HEIGHT * 3 * \
                    			   saturation_thresh;
                    /* consider the center portion(56x56) of the 112x112 image */
                    for (int i = 28; i < CONFIG_APP_FACE_CROP_START_Y; i++) {
                        for (int j = 28; j < CONFIG_APP_FACE_CROP_END_Y; j++) {
                            int base_index = (i * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT + j) * 3;
                            for (int c = 0; c < 3; c++) {
                                /* scale to 0-255 */
                                pixel_value = (uint8_t)(rgb[base_index + c] + 128); 
                                if (pixel_value < min_pixel_value) {
                                    dark_pixel_count++; /* increment dark pixel count */
                                }
                                if (pixel_value > max_pixel_value) {
                                    bright_pixel_count++; /* increment bright pixel count */
                                }
                            }
                        }
                    }
                    if (dark_pixel_count > saturation_max_count || \
                        bright_pixel_count > saturation_max_count) {
                        face_identification_status = FACE_IDENTIFICATION_STATUS_FACE_OVER_SATURATED;

#if UC_PROFILING_INFO
                        LOG_INFO(LOG_MOD_GENERIC, "Ignoring Junk Face ");
                        if (dark_pixel_count > saturation_max_count) {
                            LOG_INFO(LOG_MOD_GENERIC, "More Dark pixels: %d \n", dark_pixel_count);
                        }
                        if (bright_pixel_count > saturation_max_count) {
                            LOG_INFO(LOG_MOD_GENERIC, "More bright pixels: %d\n", \
                                     bright_pixel_count);
                        }
#endif
                        img_cdc_log_sync_flag = false;
                    }
                }
                
                /* Normalization part */
                if (do_norm_flag == 1) {
                    unsigned long int sum = 0;
                    float mean;
                    float scaling_factor;
                    for (int i = 0; i < CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3; i++) {
                        sum = sum + (uint8_t)(rgb[i] + 128);
                    }
                
                    mean = ((float)sum) / (CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3);
                    scaling_factor = 100.0 / mean;
                    for (int i = 0; i < CONFIG_APP_EMB_MODEL_INPUT_WIDTH * CONFIG_APP_EMB_MODEL_INPUT_HEIGHT * 3; i++) {
                        int x = (int)((rgb[i] + 128) * scaling_factor);
                        if (x > 255) {
                            x = 255;
                        }
                        rgb[i] = (int8_t)(x - 128);
                    }
                }

#if UC_PROFILING_INFO
                pre_time_fe = xTaskGetTickCount() - pre_time_fe;
                LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre-process time for Face embedding: %d msec\n", \
                        pre_time_fe);
                nn_time_fe = xTaskGetTickCount();
#endif
                if (infer_run_emb(rgb, NULL) != INFER_SUCCESS) {
                    LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection - \
                            infer_run_emb failed\n");
                    return 0;
                }

#if UC_PROFILING_INFO
                nn_time_fe = xTaskGetTickCount() - nn_time_fe;
                LOG_INFO(LOG_MOD_GENERIC, "----- Inference time \
                         for Face Embedding model: %d msec\n", \
                         nn_time_fe);
                pp_time_fe = xTaskGetTickCount();
#endif
                /* Extract face embedding tensors and apply dequantization */
                g_fe_params = &g_all_tens_params[0];
                num_fe = g_fe_params->dim[1];

                for (int k = 0; k < num_fe; k++) {
                    get_cls(g_fe_params, k, &fe[k]);
                }
                /* Face Verification Mode */
                if (do_face_match_verification(fe, box_size)) {
                    strncpy(streaming_face_data[0].name, "Alfa", CONFIG_APP_FACE_NAME_MAX - 1);
                    face_match_found_check_flag = 1;
                    streaming_face_data[0].name[CONFIG_APP_FACE_NAME_MAX - 1] = '\0';
                    LOG_DEBUG(LOG_MOD_GENERIC, "--Verified ID: %s --------\n", \
                            streaming_face_data[0].name);
                    flash_read_flag = 1;
                    face_off_check = 0;
                    img_cdc_log_sync_flag = true;
                    break;
                } else {
                    face_match_found_check_flag = 0;
                    flash_read_flag = 1;
                    face_off_check = 0;
                    img_cdc_log_sync_flag = false;
                }
            }
            if (!face_matched_in_frame) {
#if UC_PROFILING_INFO
                LOG_INFO(LOG_MOD_GENERIC,"Not recognizable faces found in this frame.\n");
#endif
            }
        }
    } 
    
#if UC_PROFILING_INFO
    pp_time_fe = xTaskGetTickCount() - pp_time_fe;
    LOG_DEBUG(LOG_MOD_GENERIC, "----- Post-process time for Face embedding: %d msec\n", \
              pp_time_fe);
#endif
    if (face_id_hgd_mode_control_flag == 0) {
        return num_nms_bbox;
    }
    /* Hand Gesture Detection Mode */
    if ((face_id_hgd_mode_control_flag == 1 && face_id_to_hgd_flag == true)) {
        /* Load Model Weights from Flash to SRAM */
        if (flash_read_flag) {

#if UC_PROFILING_INFO
            read_time = xTaskGetTickCount();
#endif

            auto_read_second_model_weights_from_flash(START_ADDR, END_ADDR, second_model_weights);

#if UC_PROFILING_INFO
            LOG_INFO(LOG_MOD_FLASH_AUX, "Flash read time: %d ms\n", \
             	     xTaskGetTickCount() - read_time);
#endif

            flash_read_flag = 0;
        }
#if UC_PROFILING_INFO
        second_prep_time = xTaskGetTickCount();
#endif
        int original_side, x_min, y_min, x_max, y_max;
        int status = detect_with_crop(image_frame, 1280, 704, final_boxes, 1.0f, 320,
                                      &original_side, &x_min, &y_min, &x_max, &y_max);
        if (status < 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "detect_with_crop failed with status %d\n", status);
            return 0;
        }
#if UC_PROFILING_INFO
        second_prep_time = xTaskGetTickCount() - second_prep_time;
        LOG_INFO(LOG_MOD_GENERIC, "- Preprocess time second model: %d msec\n", second_prep_time);
#endif
        if (image_send == CONFIG_APP_LOW_RESOLUTION_MODE) {
#if UC_PROFILING_INFO
            image_send_time = xTaskGetTickCount();
#endif
            if (usb_cdc_is_online(p_cdc_dev_320)) {
        /* image frame should be sent to host before padding */
                usb_send_image_320_320(p_cdc_dev_320, output_buffer);
            }

#if UC_PROFILING_INFO
            image_send_time = xTaskGetTickCount() - image_send_time;
            LOG_INFO(LOG_MOD_GENERIC, "320x320 image send time %d\n", image_send_time);
#endif
        }
#if UC_PROFILING_INFO
        second_infer_time = xTaskGetTickCount();
        LOG_INFO(LOG_MOD_GENERIC, "second model inference profiling\n");
#endif

        if (infer_run_320_320(output_buffer, NULL) != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_GENERIC, "UC Hand gesture detection - infer_run_320_320 failed\n");
            return 0;
        }
#if UC_PROFILING_INFO
        capture_time = xTaskGetTickCount();
#endif     
        image_proc_trigger_capture(handle_rx);
        if (infer_320_320_complete() != INFER_SUCCESS) {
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
        valid_detections = 0;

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
            for (int class = 0; class < CONFIG_APP_MAX_CLASSES; class++) {
                if (class_prob[class] > cls) {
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
            for (int i=0; i < num_nms_bbox; i++) {
                bbox[i].x1 = bbox[i].x1 * box_scale + x_min;
                bbox[i].y1 = bbox[i].y1 * box_scale + y_min;
                bbox[i].x2 = bbox[i].x2 * box_scale + x_min;
                bbox[i].y2 = bbox[i].y2 * box_scale + y_min;
                bbox[i].kptx = bbox[i].kptx * box_scale + x_min;
                bbox[i].kpty = bbox[i].kpty * box_scale + y_min;
            }
        }
        if (num_nms_bbox > 0) {
            no_hand_count = 0; /* reset no hand count if hand is detected */
        }
#if UC_PROFILING_INFO
        second_pp_time = xTaskGetTickCount() - second_pp_time; 
#endif
#if UC_PROFILING_INFO
        tracker_time = xTaskGetTickCount();
#endif
        tracked_box_idx = simple_tracker(bbox, num_nms_bbox, &tracked_box, &missing_count, 
                                          CONFIG_APP_MAX_MISSING_FRAMES, CONFIG_APP_MOVE_FACTOR);
#if UC_PROFILING_INFO
        tracker_time = xTaskGetTickCount() - tracker_time;
        LOG_INFO(LOG_MOD_GENERIC, "----- tracker time: %d msec\n", tracker_time);
        second_pp_time = second_pp_time + tracker_time; 
        LOG_INFO(LOG_MOD_GENERIC, "- Second model PP time: %d msec\n", second_pp_time);
#endif 
        if (num_nms_bbox == 0){
            no_hand_count++;
        } 
        if (no_hand_count > hgd_to_face_id_frame_threshold) {
            face_id_to_hgd_flag = false;
            no_hand_count = 0;  
        }
        hand_gesture_completion_flag = 1;
        if (tracked_box.keep) {
            parallel_capture_count++;
            return 1;  
        } else {
            parallel_capture_count = 0;
            return 0;
        }

    }

}

/**
 * \brief Post-process detected faces and stream metadata over USB.
 *
 * \param num_of_detections Number of faces detected in the current frame.
 * 
 * \return None
 *
 */
static void application_post_process(int num_of_detections)
{
    /* Consider moving these to static/global if CONFIG_APP_METADATA_SIZE is large */
    static char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    static char void_kp_metadata[] = "Keypoints [ ] END";
    static char metadata[CONFIG_APP_METADATA_SIZE];
    static char kp_metadata[CONFIG_APP_KPT_METADATA_SIZE];
    static char metadata_0[CONFIG_APP_METADATA_SIZE];
    char void_metadata_1[CONFIG_APP_META_DATA_LENGTH];
    char void_metadata_2[CONFIG_APP_META_DATA_LENGTH];
    char void_metadata_3[CONFIG_APP_META_DATA_LENGTH];
    char void_metadata_4[CONFIG_APP_META_DATA_LENGTH];
    char class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH];
    const char* no_detection_metadata = NULL;
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
    usb_cdc *p_cdc_dev_0 = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT0);

    if (face_id_to_hgd_flag == false) {
        face_id_hgd_mode_flag = 0;
    } else if (face_id_to_hgd_flag == true) {
        face_id_hgd_mode_flag = 1;
    }

    if (face_id_hgd_mode_control_flag == 0) {
        if (num_of_detections < 0) {
            LOG_ERROR(LOG_MOD_GENERIC, "Invalid number of detections: %d\n", num_of_detections);
            return;
        }

        if (synatool_enable == 1) {
            if (p_cdc_dev == NULL) {
                LOG_ERROR(LOG_MOD_GENERIC, "cdc device NULL\n");
                return;
            }

            if (num_of_detections == 0) {
                usb_cdc_write_string(p_cdc_dev, (const char *)void_metadata);
                return;
            }

            usb_cdc_write_string(p_cdc_dev, "BoundingBox ");
            (void)snprintf(metadata, sizeof(metadata), \
                           "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s] ", \
                           frame_id,                                               \
                           streaming_face_data[0].x1, streaming_face_data[0].y1,   \
                           streaming_face_data[0].x2, streaming_face_data[0].y2,   \
                           streaming_face_data[0].cls,                             \
                           0, face_id_usecase_id,                                  \
                           streaming_face_data[0].name[0] != '\0' ?                \
                           streaming_face_data[0].name : "0");                     
            usb_cdc_write_string(p_cdc_dev, (const char *)metadata);

            /* Prepare Keypoint metadata */
            usb_cdc_write_string(p_cdc_dev, "Keypoints [");

            /* Safety: ensure dst_stream has at least 68 entries */
            for (int k = 0; k < 68; k++) {
                int x = dst_stream[k][0];
                int y = dst_stream[k][1];

                (void)snprintf(kp_metadata, sizeof(kp_metadata), "%d, %d", x, y);
                usb_cdc_write_string(p_cdc_dev, (const char *)kp_metadata);

                if (k < 67) {
                    usb_cdc_write_string(p_cdc_dev, ", ");
                }
            }

            /* End of message */
            usb_cdc_write_string(p_cdc_dev, "] END");
        }

        if (streaming_face_data[0].name[0] != '\0' && \
            strcmp(streaming_face_data[0].name, " ") != 0) {
            LOG_DEBUG(LOG_MOD_GENERIC, "--Enrolled ID: %s --------\n", streaming_face_data[0].name);
        }
    } else if (face_id_hgd_mode_control_flag  == 1) {
        snprintf(void_metadata_1, sizeof(void_metadata_1),
                 "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0, %d, %d, %d] \
                 END", CONFIG_APP_FRAME_ID_SMART_TV_CONTROL_MODE, hgd_usecase_id, face_id_hgd_mode_flag,   \
                 face_match_found_check_flag, face_off_check);

        snprintf(void_metadata_2, sizeof(void_metadata_2),
                 "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0, %d, %d, %d] \
                 END", CONFIG_APP_FRAME_ID_TEXT_ONLY_MODE, hgd_usecase_id, face_id_hgd_mode_flag,           \
                 face_match_found_check_flag, face_off_check);

        snprintf(void_metadata_3, sizeof(void_metadata_3),
                 "BoundingBox [%d, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0, %d, %d, %d] \
                 END", CONFIG_APP_FRAME_ID_320_MODE, hgd_usecase_id, face_id_hgd_mode_flag,                 \
                 face_match_found_check_flag, face_off_check);

        snprintf(void_metadata_4, sizeof(void_metadata_4),
                 "BoundingBox [0, 0.0, 0.0, 0.0, 0.0, 0.0, 0, %d, 0, 0.0, 0.0, 0.0, %d, %d, %d] \
                 END", hgd_usecase_id, face_id_hgd_mode_flag, face_match_found_check_flag,      \
                 face_off_check);

        if (num_of_detections < 0) {
            return;
        }
        if (num_of_detections == 0 || img_cdc_log_sync_flag == false) {
            LOG_INFO(LOG_MOD_GENERIC, "No hand detected.\n");
            memset(&tracked_box, 0, sizeof(bounding_box_t));
            const char* metadata = NULL;

            if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                no_detection_metadata = void_metadata_4;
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
        if (face_id_to_hgd_flag == true && tracked_box.keep) {
            if (tracked_box.class_id >= 0 && tracked_box.class_id < CONFIG_APP_MAX_CLASSES) {
                strncpy(class_name, class_labels[tracked_box.class_id], CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1);
                class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1] = '\0';  /* Ensure null-termination */
            } else {
                strncpy(class_name, " ", CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1);
                class_name[CONFIG_APP_MAX_CLASS_NAME_LENGTH - 1] = '\0';
            }
            LOG_INFO(
                LOG_MOD_GENERIC,                                                \
                "Hand Gesture Detection: %s | %3.3f | [%3.3f, %3.3f]\n",        \
                class_name, tracked_box.cls, tracked_box.kptx, tracked_box.kpty \
            );
            usb_cdc_write_string(p_cdc_dev, "BoundingBox ");
            if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE || image_send == CONFIG_APP_LOW_RESOLUTION_MODE) {
                snprintf(                                                              \
                    metadata, sizeof(metadata),                                        \
                    "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s, %3.3f, %3.3f, \
                    %3.3f, %d, %d, %d] ", frame_id,                                    \
                    tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2,    \
                    tracked_box.cls, tracked_box.class_id,                             \
                    hgd_usecase_id, class_name, tracked_box.kptx,                      \
                    tracked_box.kpty, tracked_box.kpt_conf, face_id_hgd_mode_flag,     \
                    face_match_found_check_flag, face_off_check);
            }
            else if (image_send == CONFIG_APP_SMART_TV_MODE) {
                snprintf( \
                    metadata, sizeof(metadata),                                               \
                    "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s, %3.3f, %3.3f, %3.3f, \
                     %d, %d, %d] ", CONFIG_APP_FRAME_ID_SMART_TV_CONTROL_MODE,                           \
                    tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2,           \
                    tracked_box.cls, tracked_box.class_id,                                    \
                    hgd_usecase_id, class_name, tracked_box.kptx,                             \
                    tracked_box.kpty, tracked_box.kpt_conf, face_id_hgd_mode_flag,            \
                    face_match_found_check_flag, face_off_check); 
            }
            else if (image_send == CONFIG_APP_TEXT_MODE) {
                snprintf(                                                          \
                    metadata, sizeof(metadata),                                    \
                    "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d, %s,           \
                    %3.3f, %3.3f, %3.3f, %d, %d, %d] ",                            \
                    CONFIG_APP_FRAME_ID_TEXT_ONLY_MODE,                                       \
                    tracked_box.x1, tracked_box.y1, tracked_box.x2, tracked_box.y2, \
                    tracked_box.cls, tracked_box.class_id,                         \
                    hgd_usecase_id, class_name, tracked_box.kptx,                  \
                    tracked_box.kpty, tracked_box.kpt_conf, face_id_hgd_mode_flag, \
                    face_match_found_check_flag, face_off_check);
            }
            metadata[sizeof(metadata) - 1] = '\0';
            usb_cdc_write_string(p_cdc_dev, metadata);
            usb_cdc_write_string(p_cdc_dev, "END");
        }
    }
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
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
    in_out_sizes_t crop_size = {.input_width = CONFIG_APP_CAPTURE_FRAME_WIDTH, .input_height = IMAGE_HEIGHT, \
                                .output_width = CONFIG_APP_MODEL_INPUT_WIDTH ,                               \
                                .output_height = CONFIG_APP_MODEL_INPUT_HEIGHT};
#if UC_PROFILING_INFO
     TickType_t crop_time = 0, fe_time = 0, hd_quantization_time = 0, \
                demosaic_time = 0;
#endif
    while (1) {
        /* Wait for a new frame */
        if (xQueueReceive(fe_message_queue, &message, portMAX_DELAY) == pdPASS) {
            switch (message.command) {
                case UC_FID_HGD_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC FID_HGD - FE task\n");
                    fe_handle = NULL;
                    vTaskDelete(0);
                    return;
                case UC_FID_HGD_COMMAND_RUN:
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (face_id_hgd_mode_control_flag == 0 && !hand_gesture_completion_flag) {
#if UC_PROFILING_INFO
                        capture_time = xTaskGetTickCount();
#endif  
                        image_proc_trigger_capture(handle_rx); /* Image PROC */ 
                    } else if (face_id_hgd_mode_control_flag ==1) {
                        if ((!tracked_box.keep || parallel_capture_count == 1) && \
                            (!parallel_frame_check)) {
#if UC_PROFILING_INFO
                            capture_time = xTaskGetTickCount();
#endif
                            image_proc_trigger_capture(handle_rx); /* Image PROC */
                        }
                    }
                    if (xSemaphoreTake(g_irq_mutex, CONFIG_APP_MIPI_CSI_TIMEOUT / \
                        portTICK_PERIOD_MS) != pdPASS) { 
                        /* MIPI CSI error, reset the EVB to recover */
                        LOG_ERROR(LOG_MOD_GENERIC, "EOF IS STUCK\r\n"); 
                        continue;
                    }
                    hand_gesture_completion_flag = 0;
#if UC_PROFILING_INFO
                    uc_flow_time = xTaskGetTickCount() - uc_flow_time;
                    flow_time = uc_flow_time; /* To calculate the enrolment and detection time */
                    LOG_INFO(LOG_MOD_GENERIC, "----- Total use case flow time: %d msec\n", \
                              uc_flow_time);
                    uc_flow_time = xTaskGetTickCount();
                    fe_time = xTaskGetTickCount();
#endif  
                    if (face_id_hgd_mode_control_flag == 0) {
                        face_enrol_count = 1;
                        auto_enrol_flag = 1;
                        if (enroled_count == 1) {
                            face_enrol_count = 0;
                            auto_enrol_flag = 0;
                        }
                    } else if (face_id_hgd_mode_control_flag == 1) {
                        face_enrol_count = 0;
                        auto_enrol_flag = 0;
                        if (enroled_count == 1) {
                            memcpy(embedding_templates[0],            \
                                   comparision_embedding_templates[0], \
                                   sizeof(embedding_templates[0]));
                        } else {
                            memset(embedding_templates, 0, sizeof(embedding_templates));
                            LOG_ERROR(LOG_MOD_GENERIC, "No enrolled face for verification\n");
                        }
                    } else {
                        LOG_ERROR(LOG_MOD_GENERIC, "Invalid FID + HGD (enrollment/verification) \
                                  mode control flag value\n");
                    }  
#if UC_PROFILING_INFO
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Frame capture time: %d msec\n", \
                              capture_time);
                    crop_time = xTaskGetTickCount();
#endif	    
                    image_crop(crop_size, image_frame); /* crop image */
#if UC_PROFILING_INFO
                    crop_time = xTaskGetTickCount() - crop_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Crop time: %d msec\n", crop_time);
                    image_send_time = xTaskGetTickCount();
#endif  
                    if (face_id_hgd_mode_control_flag == 1 && face_id_to_hgd_flag == true) {
                        if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                            if (usb_cdc_is_online(p_cdc_dev)) {
                                /* image frame should be sent to host before padding */
                                usb_send_image(p_cdc_dev, image_frame);
                            }
                        } else if (image_send == CONFIG_APP_SMART_TV_MODE || image_send == CONFIG_APP_TEXT_MODE) {
                            if (usb_cdc_is_online(p_cdc_dev)) {
                                /* image frame should be sent to host before padding */
                                usb_send_blank_image(p_cdc_dev, blank_image);
                            }
                        }
                    }
                    if (face_id_hgd_mode_control_flag ==1 && image_send == CONFIG_APP_LOW_RESOLUTION_MODE \
                        && face_id_to_hgd_flag == false) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
                            /* image frame should be sent to host before padding */
                            usb_send_blank_image(p_cdc_dev, blank_image);
                        }     
#if UC_PROFILING_INFO
                    image_send_time = xTaskGetTickCount() - image_send_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, \
                              "----- USB Image send time: %d msec\n", image_send_time);
#endif
                    }
                    if (face_id_hgd_mode_control_flag == 1 && !tracked_box.keep && \
                        face_id_to_hgd_flag == false) {
                        parallel_frame_check = 0;
                    }
#if !PARALLEL_PROCESSING && !RGB_IMAGE_SEND
                    if (synatool_enable == 1) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
                            /* image frame should be sent to host */
                            usb_send_image(p_cdc_dev, image_frame); 
                        }
                    }
#endif	
#if CONFIG_HD_MODEL
#if UC_PROFILING_INFO
                    hd_quantization_time = xTaskGetTickCount();
#endif  
                    if (face_id_hgd_mode_control_flag == 0 || (face_id_hgd_mode_control_flag == 1 \
                        && face_id_to_hgd_flag == false)) {     
                        int rgb_size = 0;
                        rgb = infer_init(&rgb_size, FACE_DETECTION_MODEL);       
                        for (int i=0;i<CONFIG_APP_MODEL_INPUT_HEIGHT*CONFIG_APP_MODEL_INPUT_WIDTH;i++) {
                            rgb[i] = (int8_t)(image_frame[i]-128);
                        }
                    }
#if UC_PROFILING_INFO
                    hd_quantization_time = xTaskGetTickCount() - hd_quantization_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- HD Model Quantization Time: %d\n", \
                    hd_quantization_time);
#endif  
#endif  
#if UC_PROFILING_INFO
                    fe_time = xTaskGetTickCount() - fe_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, 			     \
                             "----- First Model Pre Process Time: %d\n", fe_time);
#endif /* UC_PROFILING_INFO */
#elif !CONFIG_MODULE_IMAGE_SENSOR_ENABLED
                    if (static_image_run_count > 2*match_count_thresh) {
                        break;
                    }

#if !PARALLEL_PROCESSING && !RGB_IMAGE_SEND
                    if (synatool_enable == 1) {
                        if (usb_cdc_is_online(p_cdc_dev)) {
                            usb_send_image(p_cdc_dev, static_image);
                        }
                    }
#elif RGB_IMAGE_SEND
                    if (synatool_enable == 1) {
                        /* Send both raw frame and rgb image */
                        if (usb_cdc_is_online(p_cdc_dev)) {
                            usb_send_demosaiced_image(p_cdc_dev, rgb, static_image);
                        }
                    }
#endif

#if CONFIG_HD_MODEL
                    for (int i=0;i<CONFIG_APP_MODEL_INPUT_HEIGHT*CONFIG_APP_MODEL_INPUT_WIDTH;i++) {
                        rgb[i] = (int8_t)(static_image[i] - CONFIG_APP_IMAGE_ZERO_POINT);
                    }
#endif   
                    static_image_run_count++;
#endif  
                    message.command = UC_FID_HGD_COMMAND_RUN;
                    if (xQueueSend(nn_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT)\
                                    != pdPASS) {
                        LOG_ERROR(LOG_MOD_GENERIC,                                   \
                                  "UC FID_HGD - FE: xQueueSend() failed, \
                                  reached timeout.\n");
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
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
 
#if UC_PROFILING_INFO
    TickType_t nn_time = 0, usb_sendtime = 0;
#endif
 
    static unsigned char connect_wait = 0;
    /* Create infer task and all other required infrastructure + uNPU */
    /* initialization */
    if (infer_setup() != INFER_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection - infer_setup failed\n");
        return;
    }
    while (1) {
    if (xQueueReceive(nn_message_queue, &message, portMAX_DELAY) \
            == pdPASS) { /* Wait for a new model input */
        switch (message.command) {
            case UC_FID_HGD_COMMAND_KILL:
                LOG_INFO(LOG_MOD_GENERIC, "Kill UC FID_HGD - NN task\n");
                /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                nn_handle = NULL;
                vTaskDelete(0);
                return;
            case UC_FID_HGD_COMMAND_RUN:
#if UC_PROFILING_INFO
                nn_time = xTaskGetTickCount();
#endif /* UC_PROFILING_INFO */
                if (face_id_hgd_mode_control_flag == 0 || (face_id_hgd_mode_control_flag == 1 && \
                    face_id_to_hgd_flag == false)) {
                    if(infer_run_fd(rgb, NULL) != INFER_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection \
                                  - infer_run_fd failed\n");
                        return;
                    }
    #if UC_PROFILING_INFO
                    usb_sendtime = xTaskGetTickCount();
    #endif
                    if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                        if (synatool_enable == 1) {
                            if (usb_cdc_is_online(p_cdc_dev)) {
                                usb_send_image(p_cdc_dev, image_frame);
                            }
                        }
                    } else if(image_send == CONFIG_APP_SMART_TV_MODE || image_send == CONFIG_APP_TEXT_MODE) {
                         if (synatool_enable == 1) {
                            if (usb_cdc_is_online(p_cdc_dev)) {
                                usb_send_blank_image(p_cdc_dev, blank_image);
                            }
                        }
                    }
    #if UC_PROFILING_INFO
                    usb_sendtime = xTaskGetTickCount() - usb_sendtime;
                    LOG_INFO(LOG_MOD_GENERIC, \
                            "----- USB send time: %d msec\n", usb_sendtime);
    #endif
                    if (infer_fid_complete() != INFER_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection \
                                  - infer_fid complete failed\n");
                        return;
                    }             
    
    #if UC_PROFILING_INFO
                    nn_time = xTaskGetTickCount() - nn_time;
                    LOG_INFO(LOG_MOD_GENERIC, \
                            "---- Inference time for face detection model: %d msec\n", nn_time);
    #endif
                    }
                    message.command = UC_FID_HGD_COMMAND_RUN;
                    /* Run Post Process task */
                    if (xQueueSend(pp_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
                        LOG_ERROR(LOG_MOD_GENERIC, \
                        "UC FID_HGD - NN: xQueueSend() failed, reached timeout.\n");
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
 
    int num_of_detections = 0;
#if UC_PROFILING_INFO
    TickType_t pp_time = 0, metadata_time = 0;
#endif /* UC_PROFILING_INFO */
 
    while (1) {
        if (xQueueReceive(pp_message_queue, &message, portMAX_DELAY) == \
            pdPASS) { /* Wait for a new model output */
            
            switch (message.command) {
                case UC_FID_HGD_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC FID_HGD - PP task\n");
                        /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    pp_handle = NULL;
                    vTaskDelete(0);
                    return;
            
                case UC_FID_HGD_COMMAND_RUN:
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount();
#endif /* UC_PROFILING_INFO */
                    
                    num_of_detections = face_id_hgd_post_process();
                    /* update the timeout for embeddings */
                    update_embeddings_timeout();
                    if (face_id_hgd_mode_control_flag == 0) {
                        ++frame_id;
                    } else if (face_id_hgd_mode_control_flag == 1) {
                        if (image_send == CONFIG_APP_HIGH_RESOLUTION_MODE) {
                            ++frame_id;
                        }
                    }
#if UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount() - pp_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Post process time: %d msec\n", pp_time);
                    metadata_time = xTaskGetTickCount();
#endif  
                    application_post_process(num_of_detections); 
            /* Send meta-data to SynaToolkit for image & */
#if UC_PROFILING_INFO
                    metadata_time = xTaskGetTickCount() - metadata_time;
                    LOG_INFO(LOG_MOD_GENERIC, "----- Metadata send time: %d msec\n", \
                            metadata_time);
#endif /* UC_PROFILING_INFO */
                        /* bounding box presentation */
                    message.command = UC_FID_HGD_COMMAND_RUN;
                    if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) !=
                        pdPASS) {
                        /* Run Feature Extraction task */
                        LOG_ERROR(LOG_MOD_GENERIC, \
                        "UC FID_HGD - NN: xQueueSend() failed, reached timeout.\n");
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
    uint8_t gainvalue;
    char buffer[CONFIG_APP_CMD_BUFFER_MAX_LIMIT];
    usb_cdc *p_cdc0_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT0);    
    while (1) {
        if (xQueueReceive(control_message_queue, &message, portMAX_DELAY) == \
            pdPASS) {/* Wait for a runtime user command */
   
            switch (message.command) {
                size_t length;
               
                case UC_FID_HGD_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC FID_HGD - Control task\n");
                    /* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
                    control_handle = NULL;
                    vTaskDelete(0);
                    return;
 
                /* Change confidence Threshold for FACE_IDENTIFICATION*/
                case UC_FID_HGD_COMMAND_CONFIG_CONFIDENCE_THRESHOLD:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    confidence_threshold = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - New conf threshold %1.2f \
                             was configured.\n", confidence_threshold);
                    break;
                
                /* Change IOU threshold */
                case UC_FID_HGD_COMMAND_CONFIG_IOU_THRESHOLD: 
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    iou_threshold = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - New iou threshold %1.2f \
                             was configured.\n", iou_threshold);
                    break;
 
                case UC_FID_HGD_COMMAND_RESET_EMBEDDINGS:
                    top = -1;
                    enroled_count = 0;
                    auto_enrol_flag = 1;
            /* clear all the embeddings */
                    memset(embedding_templates, 0, sizeof(embedding_templates));
                    memset(comparision_embedding_templates, 0, \
                           sizeof(comparision_embedding_templates)); 
                    LOG_INFO(LOG_MOD_GENERIC, \
                             "UC FID_HGD - Face embeddings reset done.\n");
                    break;

                case UC_FID_HGD_COMMAND_CONFIG_CAMERA_EXPOSURE: 
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE,                  \
                            OV5647_DEFAULT_VALUE_CAMERA_EXPOSURE) != SENSOR_SUCCESS) {
                                LOG_ERROR(LOG_MOD_GENERIC,
                                      "UC FID_HGD - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC,
                                     "UC FID_HGD - Default camera exposure was         \
                                     restored.\n");
                        }
                    } else {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_EXPOSURE,                  \
                                                 message.data[0]) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC,                                             \
                                      "UC FID_HGD - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC,                                              \
                                     "UC FID_HGD - Camera exposure was set to %d.\n",  \
                                      message.data[0]);
                        }
                    }
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_CAMERA_GAIN: /* Change camera gain */
                    if (message.data[0] == OV5647_RESTORE_DEFAULT_VALUE) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB,                 \
                                                 OV5647_DEFAULT_VALUE_CAMERA_GAIN) !=             \
                                                 SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC,                                            \
                                      "UC FID_HGD - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC,
                                     "UC FID_HGD- Default camera gain \
                     was restored.\n");
                        }
                    } else {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_MSB,                 \
                                                 ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) \
                         >> OV5647_CAMERA_GAIN_MSB_SHIFT))                                        \
                                 != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC,                                            \
                                      "UC FID_HGD - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC,                                             \
                                     "UC FID_HGD - Camera gain MSb was set to %d.\n", \
                                     ((OV5647_CAMERA_GAIN_MSB_MASK & message.data[0]) >>          \
                                     OV5647_CAMERA_GAIN_MSB_SHIFT));
                        }
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_GAIN_LSB,                \
                                                ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0]) \
                                                << OV5647_CAMERA_GAIN_LSB_SHIFT))                \
                                 != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC,                                           \
                                      "UC FID_HGD - Camera configuration failed.\n");
                        } else {
                            LOG_INFO(LOG_MOD_GENERIC,                                            \
                                        "UC FID_HGD - Camera gain                    \
                                    LSb was set to %d.\n",                                       \
                                        ((OV5647_CAMERA_GAIN_LSB_MASK & message.data[0])         \
                                        << OV5647_CAMERA_GAIN_LSB_SHIFT));
                        }
                    }
                    break;

                /* Enable / Disable auto camera gain & exposure */
                case UC_FID_HGD_COMMAND_CONFIG_CAMERA_AUTO_GAIN_EXP:
                    if (auto_exp_flag== 1) {
                        sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE, \
                                             OV5647_ENABLE_AUTO_GAIN_EXPOSURE);
                    } else {
                        sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE, \
                                             OV5647_DISABLE_AUTO_GAIN_EXPOSURE);
                    }
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_CAMERA_FLIP: /* Flip camera image */
                    flip_value = (flipped ? OV5647_DISABLE_FLIP : OV5647_ENABLE_FLIP);
                    if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_FLIP, flip_value) != \
                                             SENSOR_SUCCESS) {
                        LOG_ERROR(LOG_MOD_GENERIC, 					  \
                                 "UC FID_HGD - Camera configuration failed.\n");
                    } else {
                        flipped = !flipped;
                        if (flipped){
                            bayer_patern_type = INPUT_GRBG; 
                        } else {
                            bayer_patern_type = INPUT_BGGR;
                        }
                        LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - Camera image \
                                was flipped.\n");
                    }
                    break;
 
                /* Change confidence threshold */
                case UC_FID_HGD_COMMAND_CONFIG_COS_SIM_THRESHOLD: 
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    enroll_cos = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC,
                            "UC FID_HGD - New cos sim threshold \
                            %1.2f was configured.\n",                       \
                            enroll_cos);
                    break;

                case UC_FID_HGD_COMMAND_CONFIG_EMBEDDINGS_TIMEOUT:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    initial_timeout = ((int)params.thresh_small_bb);
                    LOG_INFO(LOG_MOD_GENERIC,
                             "UC FID_HGD - New initial_timeout %d was configured.\n",
                            initial_timeout);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_MATCH_COUNT:
                    memcpy(&params, message.data,                           \
                          sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                          sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    match_count_thresh = ((int)params.thresh_small_bb);
                    LOG_INFO(LOG_MOD_GENERIC,
                            "UC FID_HGD - New match_count_thresh %d was configured.\n",
                            match_count_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_BOX_SIZE_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    size_thresh = ((float)params.thresh_small_bb / 1000);
                    LOG_INFO(LOG_MOD_GENERIC,
                             "UC FID_HGD - New box_size_thresh %f was configured.\n",
                             size_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_SIDE_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    side_thresh = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC,                                                 \
                             "UC FID_HGD - New side_thresh %f was configured.\n",  \
                             side_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_MAE_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    mae_thresh = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC,                                               \
                            "UC FID_HGD - New mae_thresh %f was configured.\n", \
                            mae_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_TEMPLATE_UPDATE_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    template_update_thresh = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC,                                            \
                            "UC FID_HGD - New template_update_thresh %f was  \
                            configured.\n", template_update_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_NORM:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    do_norm_flag = (int)params.thresh_small_bb;
                    LOG_INFO(LOG_MOD_GENERIC, 						  \
                             "UC FID_HGD - Normalisation flag is set to %d\n", \
                             do_norm_flag);
                   
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_BORDER_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    border_thresh = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC, 			                               \
                             "UC FID_HGD - New border_thresh %f was configured.\n", \
                             border_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_SATURATION_THRESH:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    saturation_thresh = ((float)params.thresh_small_bb / 100);
                    LOG_INFO(LOG_MOD_GENERIC, 							   \
                            "UC FID_HGD - New saturation_thresh %f was configured.\n", \
                            saturation_thresh);
                    break;
 
                case UC_FID_HGD_COMMAND_BORDER_CUTOFF_FLAG_ENABLE:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    border_flag = (int)params.thresh_small_bb;
                    LOG_INFO(LOG_MOD_GENERIC, 					    \
                            "UC FID_HGD - border flag is set to %d\n",  \
                            border_flag);
                    break;
 
                case UC_FID_HGD_COMMAND_SATURATION_FLAG_ENABLE:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    saturation_flag = (int)params.thresh_small_bb;
                    LOG_INFO(LOG_MOD_GENERIC,                                           \
                            "UC FID_HGD - Saturation flag is set to %d\n",  \
                            saturation_flag);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_SYNATOOL:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    synatool_enable = (int)params.thresh_small_bb;
                    LOG_INFO(LOG_MOD_GENERIC, 						    \
                            "UC FID_HGD - Synatool enable flag is set to %d\n", \
                            synatool_enable);
                    break;
                   
                case UC_FID_HGD_COMMAND_CONFIG_ENROLL_SIZE:
                    memcpy(&params, message.data,                           \
                          sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                          sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    enroll_size = ((float)params.thresh_small_bb / 10000);
                    LOG_INFO(LOG_MOD_GENERIC,                                      \
                            "UC FID_HGD - New box size for enrollment  \
                %f was configured.\n",                                             \
                            enroll_size);
                    break;
 
                case UC_FID_HGD_COMMAND_CONFIG_CDC0_LOGS:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    cdc0_logs_enable = (int)params.thresh_small_bb;
                    LOG_INFO(LOG_MOD_GENERIC, 						      \
                            "UC FID_HGD - CDC0 logs enable flag is set to %d\n",  \
                            cdc0_logs_enable);
                    break;
 
                case UC_FID_HGD_COMMAND_AUTO_ENROL_ENABLE_DISABLE:
                    memcpy(&params, message.data,                           \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    auto_enrol_flag = (int)params.thresh_small_bb;
                    if(auto_enrol_flag == 1) {
#if UC_PROFILING_INFO
                        LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - auto enrolment is \
                                 enabled\n", auto_enrol_flag);
#endif
                    } else {
#if UC_PROFILING_INFO
                        LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - auto enrolment is \
                                 disabled\n", auto_enrol_flag);
#endif
                    }
                    break;
 
                case UC_FID_HGD_COMMAND_ONE_FACE_ENROL:
                    /* points to the first_byte of the array */
                    enrol_time_ptr = (uint8_t*)(message.data);  
                    /* points to the second_byte of the array */
                    num_faces_ptr = (uint8_t*)(message.data + 1);  
                    enrol_time =* enrol_time_ptr; /* retrieves the value stored by the pointer */
                    num_faces =* num_faces_ptr; /* retrieves the value stored by the pointer */
                    TickType_t start_tick = xTaskGetTickCount(); /* starts the timer */
                    enrol_time = enrol_time * 1000;                 /* Get the enrol time in ms */
                    /* Convert enrol_time to ticks */
                    TickType_t enrol_duration_ticks = pdMS_TO_TICKS(enrol_time);  
#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD -                    \
                             One face enrolment time: %d\n", enrol_time);
                    LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - One face enrolment \
                             maximum number of faces: %d\n", num_faces);
#endif
                    enroled_count = 0;
                    face_enrol_count = 1;
                    auto_enrol_flag = 1; /* enables auto enrolment */
                    while (xTaskGetTickCount() - start_tick < enrol_duration_ticks) {
                        if (enroled_count == num_faces) {
                            /* disables the auto enrolment after achieving num_faces count */
                            auto_enrol_flag = 0;
#if UC_PROFILING_INFO
                            LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - auto enrolment \
                            for %d faces is achieved: %d\n", \
                            enroled_count, auto_enrol_flag);
#endif
                            break;
                        }
                        taskYIELD(); /* perform other operations while calculating the time */
                    }
                    auto_enrol_flag = 0;/* disables auto enrolment after the given time duration */
#if UC_PROFILING_INFO
                    LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - auto        \
                             enrolment for one face is after the enrol time: %d\n", \
                            auto_enrol_flag);
#endif
                    break;
 
                case UC_FID_HGD_COMMAND_GET_INFO:
                    memcpy(&params, message.data,                            \
                           sizeof(cmd_config_params) < MAX_TASK_PARAMETERS ? \
                           sizeof(cmd_config_params) : MAX_TASK_PARAMETERS);
                    get_info_face_identification = (int)params.thresh_small_bb;
                    if(get_info_face_identification) {
                        snprintf(buffer, sizeof(buffer), "1.0.0 Face Identification + Hand Gesture\
                                    Detection Use Case\r\n");
                        usb_cdc_write_string(p_cdc0_dev, buffer);
                        LOG_INFO(LOG_MOD_GENERIC, "Sent usecase information\n");
                    }
                    break;
                
                case UC_FID_HGD_COMMAND_CONFIG_IMAGE_SEND:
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

                case UC_FID_HGD_COMMAND_CONFIG_AEC_CONTROL:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable == 1) {
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                            OV5647_ENABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto gain exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a0f, 0x88) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration  \
                                      failed.\n");
                        }   
                        if (sensor_set_reg_value(0x3a10, 0x80) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1b, 0x88) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1e, 0x80) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        LOG_DEBUG(LOG_MOD_GENERIC, "AEC ENABLED\n");
                    } else if (enable_disable == 0) {
                        if (sensor_set_reg_value(0x3a0f, 0x58) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }   
                        if (sensor_set_reg_value(0x3a10, 0x50) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1b, 0x58) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(0x3a1e, 0x50) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto exposure configuration \
                                      failed.\n");
                        }
                        if (sensor_set_reg_value(OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE,
                            OV5647_DISABLE_AUTO_GAIN_EXPOSURE) != SENSOR_SUCCESS) {
                            LOG_ERROR(LOG_MOD_GENERIC, "Camera auto gain exposure configuration \
                                      failed.\n");
                        }
                        LOG_DEBUG(LOG_MOD_GENERIC, "AEC DISABLED\n");
                    } else {
                        LOG_DEBUG(LOG_MOD_GENERIC, "Invalid command\n");
                    }
                    break;

                case UC_FID_HGD_COMMAND_CONFIG_FID_HGD_MODE_CONTROL:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable == 0) {
                        face_id_hgd_mode_control_flag = 0;
                        image_send = CONFIG_APP_HIGH_RESOLUTION_MODE;
                        LOG_INFO(LOG_MOD_GENERIC, "Face ID + HGD mode: Enrollment\n");
                    } else if (enable_disable == 1) {
                        face_id_hgd_mode_control_flag = 1;
                        flash_read_flag = 1;
                        LOG_INFO(LOG_MOD_GENERIC, "Face ID + HGD mode: Verification\n");
                    } else {
                        LOG_INFO(LOG_MOD_GENERIC, "Mode control: Invalid command\n");
                    }
                    break;

                case UC_FID_HGD_COMMAND_CONFIG_FRAME_THRESHOLD_SWITCH:
                   memcpy(&enable_disable, message.data, sizeof(uint8_t));
                   if (enable_disable >= CONFIG_APP_HGD_MIN_FRAMES_NO_HANDS && enable_disable <= \
				         CONFIG_APP_HGD_MAX_FRAMES_NO_HANDS) {
                       hgd_to_face_id_frame_threshold = (int)enable_disable;
                       LOG_INFO(LOG_MOD_GENERIC, "Threshold for mode switch is set to %d\n",
                                hgd_to_face_id_frame_threshold);
                   } else {
                       LOG_INFO(LOG_MOD_GENERIC, "Invalid threhsold for mode shifting\n");
                   }
                   break;

                case UC_FID_HGD_COMMAND_CONFIG_MAX_FACES_TO_VERIFY:
                    memcpy(&enable_disable, message.data, sizeof(uint8_t));
                    if (enable_disable >= 1 && enable_disable <= CONFIG_APP_MAX_FACES_FOR_VERIFICATION) {
                        max_faces_to_verify = (int)enable_disable;
                        LOG_INFO(LOG_MOD_GENERIC, "Max faces to verify is set to %d\n",
                                 max_faces_to_verify);
                    } else {
                        LOG_INFO(LOG_MOD_GENERIC, "Invalid max faces to verify\n");
                    }
                    break;

                default:
                    break;
            }
        }
    }
}

/**
 * \brief Create and initialize the UC Face ID + Hand Gesture Detection use case.
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure.
 */
usecase_status_t uc_fid_hgd_create()
{
    uint32_t wake_cause;
    uint32_t rc;
    frame_id = 0;
    if (fe_handle && nn_handle && pp_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC FID_HGD was created already.\n");
        return HOST_API_RC_OK;
    }

    usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);

    demosaic_bayer_init();
    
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

    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config);

    pi4ioe5v6416_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); /* shutdown pin from expander */

/* configure sensors */
#if CONFIG_SENSOR_OV5647
    rc = sensor_init_control(cold_wake_up_reason_e, ov05647_sensor_e);
#endif /* SENSOR_INIT_CONTROL */
    if (rc != SENSOR_SUCCESS) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: sensor_init_control failed.\n", __func__);
        return HOST_API_RC_OK;
    }
    vTaskDelay(100);
    handle_rx = -1;
    LOG_INFO(LOG_MOD_GENERIC, "Start MIPI CSI configuration\n");
    rc = image_process_config_start_receive(&handle_rx, eof_interrupt_cb);
    if (rc != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: MIPI CSI configuration failed.\n", __func__);
        return HOST_API_RC_OK;
    }
    vTaskDelay(1000);
#else
    LOG_WARNING(LOG_MOD_GENERIC, "%s: Sensor was not configured!\n", __func__);
#endif /* CONFIG_MODULE_IMAGE_SENSOR_ENABLED */
    bayer_patern_type = INPUT_GBRG;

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
        fe_task,                                 /* Task function */
        "UC Face ID + HGD - Feature Extraction", /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,	                 /* Stack depth (in words) */
        NULL,				         /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,	         /* Task priority */
        xStackFE,			         /* Stack buffer */
        &xTaskBufferFE		                 /* Task control block (TCB) */
    );

    nn_handle = xTaskCreateStatic(
        nn_task,			     /* Task function */
        "UC Face ID + HGD - Neural Network", /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,		     /* Stack depth (in words) */
        NULL,				     /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,	     /* Task priority */
        xStackNN,			     /* Stack buffer */
        &xTaskBufferNN		             /* Task control block (TCB) */
    );

    pp_handle = xTaskCreateStatic(
        pp_task,			      /* Task function */
        "UC Face ID + HGD - Post Processing", /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,		      /* Stack depth (in words) */
        NULL,				      /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,	      /* Task priority */
        xStackPP,			      /* Stack buffer */
        &xTaskBufferPP			      /* Task control block (TCB) */
    );

    control_handle = xTaskCreateStatic(
        control_task,		          /* Task function */
        "UC Face ID + HGD - Control",	  /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,	          /* Stack depth (in words) */
        NULL,				  /* Task parameter */
        UC_MANAGER_TASK_PRIORITY,         /* Task priority */
        xStackControl,			  /* Stack buffer */
        &xTaskBufferControl		  /* Task control block (TCB) */
    );

    if (fe_handle && nn_handle && pp_handle && control_handle) {
        LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - use case flow was created.\n");
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC FID_HGD creation Failed.\n");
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
usecase_status_t uc_fid_hgd_start() 
{
      uc_message_t message;
      message.command = UC_FID_HGD_COMMAND_RUN;
      if (fe_handle && nn_handle && pp_handle && control_handle) {
          if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != \
              pdPASS) {
              LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
              return UC_MANAGER_RC_ERROR;
          } else {
              return UC_MANAGER_RC_OK;
          }
      } else {
          LOG_INFO(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
          return UC_MANAGER_RC_OK;
      }
}

/**
 * \brief Stop all tasks associated with Face ID + Hand Gesture Detection 
 * 
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_stop() 
{
      if (fe_handle && nn_handle && pp_handle && control_handle) {
          LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - Stop all running tasks.\n");
          vTaskSuspend(fe_handle);
          vTaskSuspend(nn_handle);
          vTaskSuspend(pp_handle);
          return UC_MANAGER_RC_OK;
      } else {
          LOG_INFO(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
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
usecase_status_t uc_fid_hgd_resume() 
{
      if (fe_handle && nn_handle && pp_handle && control_handle) {
          LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - Resume all running tasks.\n");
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
usecase_status_t uc_fid_hgd_kill() 
{
      uc_message_t message;
      message.command = UC_FID_HGD_COMMAND_KILL;

      if (fe_handle && nn_handle && pp_handle && control_handle) {
          LOG_INFO(LOG_MOD_GENERIC, "UC FID_HGD - Kill all running tasks.\n");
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
              /* Delete FE task */
              LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to FE task failed, reached \
                       timeout.\n", __func__);
              return UC_MANAGER_RC_ERROR;
          }  
          if (xQueueSend(nn_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
              /* Delete NN task */
              LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to NN task failed, reached \
                       timeout.\n", __func__);
              return UC_MANAGER_RC_ERROR;
          }
          if (xQueueSend(pp_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
              /* Delete PP task */
              LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to PP task failed, reached \
                       timeout.\n", __func__);
              return UC_MANAGER_RC_ERROR;
          }
          if (xQueueSend(control_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT != pdPASS)) {
              /* Delete Control task */
              LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed, reached \
                       timeout.\n", __func__);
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
usecase_status_t uc_fid_hgd_config(uc_message_t message) 
{
  /* Send configuration message to Control task */
    if (fe_handle && nn_handle && pp_handle && control_handle) {
        if (xQueueSend(control_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS) {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to Control task failed, \
                     reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        return UC_MANAGER_RC_OK;
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "UC FID_HGD is not running.\n");
        return UC_MANAGER_RC_ERROR;
    }
}

/**
 * \brief Automatically create and start the Face ID + Hand Gesture Detection use case
 *
 * \param None
 *
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_autorun()
{
    LOG_INFO(LOG_MOD_SYSTEM, "Auto-running UC Face ID + Hand Gesture Detection usecase\n");
    if (uc_fid_hgd_create() != UC_MANAGER_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "UC creation failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }
    vTaskDelay(500);
    if (uc_fid_hgd_start() != UC_MANAGER_RC_OK) {   
        LOG_ERROR(LOG_MOD_SYSTEM, "UC start failed in autorun.\n");
        return UC_MANAGER_RC_ERROR;
    }
    vTaskDelete(0);
    return UC_MANAGER_RC_OK;
}

/**
 * @brief Prints name of the loaded application
 */
void uc_fid_hgd_loaded_application(void)
{
    LOG_INFO(LOG_MOD_GENERIC, "UC Face ID + Hand Gesture Detection\n");
}

/**
 * @brief Register person detection use case with the manager
 */
void uc_fid_hgd_register(void)
{
    uc_operations_t ops = {
        .create = uc_fid_hgd_create,
        .start = uc_fid_hgd_start,
        .stop = uc_fid_hgd_stop,
        .resume = uc_fid_hgd_resume,
        .kill = uc_fid_hgd_kill,
        .config = uc_fid_hgd_config,
        .switch_gear = NULL,
        .send_jpeg = NULL,
        .config_programmer = NULL,
        .get_loaded_application = uc_fid_hgd_loaded_application
    };

    uc_manager_register_usecase(USECASE_FID_HGD, &ops);
}
