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

#pragma once

#include "dev_common.h"
#include "logger.h"
#include <stdint.h>

/*******************************************************************************
*                             Macro definitions
*******************************************************************************/

#define NMS_X_TOP                           0   /* X coordinate of the top-left corner of the bounding box */
#define NMS_Y_TOP                           1   /* Y coordinate of the top-left corner of the bounding box */
#define NMS_X_BOTTOM                        2   /* X coordinate of the bottom-right corner of the bounding box */
#define NMS_Y_BOTTOM                        3   /* Y coordinate of the bottom-right corner of the bounding box */
#define NMS_CONF                            4   /* Confidence score of the detection */
#define NMS_CLS_IDX                         5   /* Index of the detected class */
#define NMS_ORG_IDX                         6   /* Original index of the detection before NMS */
#define NMS_KPT_X                           7   /* x coordinate of keypoint*/
#define NMS_KPT_Y                           8   /* y coordinate of keypoint*/
#define NMS_KPT_CONF                        9   /* confidence score of the keypoint*/
#define NMS_COLOMNS                         10  /* Total number of columns in the NMS output matrix */

#define X1_POS          		    0
#define Y1_POS          		    1
#define X2_POS          		    2
#define Y2_POS          		    3
#define BOX_POINTS			    4
#define CONF_POS			    4
#define CLS_POS		    		    5

#define MAX_DETECTION			    20


/* post process parameters and structs */

/* Model in use */
#define KPTS_V3_0_4_0			    0
#define PERSON_PET_SYNET_V1_5_19_0	    1

#if KPTS_V3_0_4_0
	#define KPTS_NUM		    17
	#define CONF_THRESH		    0.195
	#define IOU_THRESH		    0.4
#elif PERSON_PET_SYNET_V1_5_19_0
	#define KPTS_NUM		    0
	#define CONF_THRESH		    0.45
	#define IOU_THRESH		    0.2
#endif

/* tmp defines */
#define MAX_NMS		        	    30000
#define MAX_WH		        	    7680

/* trackers parameters and structs */

#define MAX_TRACKERS            	    31
#define BYTE_SIZE               	    8
#define DISTANCE_THRESH         	    80
#define HOLD_DECISION_FRAMES    	    0

#define BAYER_STRIDE_STEP	            2 
#define MOTION_IMAGE_SIZE		    ((IMAGE_WIDTH * IMAGE_HEIGHT) / 4)

#define STATIC_CONF_THRESH	            (float)0.74
#define MOTION_BOX_MOVMENT_THRESH	    (float)0.002
#define MOTION_DIFF_THRESH	            (float)0.06		/* need to change to int8 threshold */
#define MOTION_OPEN_CLOSE_THRESH	    (float)0.4
#define KERNEL_SIZE			    3
#define ILLUMINATION_THRESH	            (float)0.5
#define MOTION_DIFF_THRESH_INT8		    (int8_t)(MOTION_DIFF_THRESH * 255); /* inverse float threshold to 0-255 range */

#define ABS_DIFF(a,b)		            ((a>b)?(a-b):(b-a))


/*******************************************************************************
*                             Enumerations
*******************************************************************************/

/**
 * \brief Enumeration of supported classes.
 */
typedef enum 
{
    none,   /* No class detected */
    type1   /* Represents a specific class (type1) */
} classes_t;

/*******************************************************************************
*                             Structure definitions
*******************************************************************************/

/**
 * \brief Structure to represent an input matrix of int8_t values
 *
 * This structure holds a pointer to the input data array along with
 * its dimensions (rows and columns).
 */
typedef struct 
{
    int8_t*     p_array;                /* Pointer to input data array */
    int         rows;                   /* Number of rows */
    int         cols;                   /* Number of columns */
} input_matrix_t;

/**
 * \brief Structure to represent a matrix of float values
 *
 * This structure holds a pointer to the float data array along with
 * its dimensions (rows and columns).
 */

typedef struct
{
    float*      p_array;                /* Pointer to float data array */
    int         rows;                   /* Number of rows */
    int         cols;                   /* Number of columns */
} matrix_t;

/**
 * \brief Parameters used for Non-Maximum Suppression (NMS) post-processing.
 */
typedef struct
{
    double          conf_thresh;           /* Confidence threshold (floating-point) */
    int8_t          conf_thresh_int8;      /* Confidence threshold (int8 format) */
    double          iou_thresh;            /* Intersection over Union threshold */
    classes_t       class_type;            /* Class type for detection */
    bool            agnostic;              /* If true, class-agnostic NMS is applied */
    bool            multi_label;           /* If true, allows multi-label classification */
    bool            allocate_mem;          /* Indicates if memory should be allocated for matrices */
    int             max_detections;        /* Maximum number of detections to keep */
    int             kpts_number;           /* Number of keypoints expected */
    int             num_of_classes;        /* Total number of classes supported */
    float           scale;                 /* Scale factor applied to detections */
    float           smoothing_factor;      /* Smoothing factor used during processing */
    int8_t          shift;                 /* Bit shift used for fixed-point calculations */
    matrix_t        *p_processing_matrix;   /* Pointer to matrix used for intermediate processing */
    matrix_t        *p_filtered_matrix;     /* Pointer to matrix used after filtering results */
} nms_params_t;

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/*
 * Function: nms
 * ----------------------------
 * \details    itereate over the detection tensor and find the relevant bounding boxes.
 *             update the relevant boxes in the output tensor.
 *
 * \param      p_output_matrix - when row is (x1,y1,x2,y2,score,cls) where the maximum rowsof the tensor is max_det
 *
 * \return     None.
 *
 */
void nms(matrix_t* p_output_matrix);

/*
 * Function: nms_find_max_score_box
 * ----------------------------
 * \details     find the row with the maximum score in tensor
 *
 * \param       matrix - input matrix
 *
 * \return      row index of the max score
 *
 */
int nms_find_max_score_box(matrix_t* matrix);

/*
 * Function: nms_calculate_IOU
 * ----------------------------
 * \details     calculate the Intersection Over Union
 *
 * \param       InputTensor - the tensor that include the boxes
 * \param       box_1_index   - row of the first box at the input tensor
 * \param       box_2_index   - row of the second box at the input tensor
 *
 * \return      IOU(Box1, Box2) = Intersection_Size(Box1, Box2) / Union_Size(Box1, Box2)
 *
 */
double nms_calculate_IOU(matrix_t* input_matrix, int box_1_index, int box_2_index);

/*
 * Function: nms_filter_rows_by_iou
 * ----------------------------
 * \details     create new tensor that is smaller or equal to the input tensor.
 *              the filtering is based on the IoU with a given box.
 *
 * \param       output_tensor - will include the filtered tensor based on the iou
 * \param       input_tensor  - input tensor
 * \param       index_row     - the row of box that we want to calc the iou with
 *
 * \return      None.
 *
 */
void nms_filter_rows_by_iou(matrix_t* OutputTensor, matrix_t* InputTensor, int index_row);

/*
 * Function: swap_matrixes
 * ----------------------------
 * \details     Swap between the 2 pointers.
 *
 * \param       m1   - matrix 1
 * \param       m2   - matrix 2
 *
 * \return      None.
 *
 */
void swap_matrixes(matrix_t** m1, matrix_t** m2);
