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

#if CONFIG_VISION_SAMPLE_APP_ENABLED
#include "post_process.h"

extern nms_params_t* g_nms_params;

/*
 * Function: swap_rows
 * ----------------------------
 * @details         Swap between 2 rows at the matrix.
 *
 * @param[in]       mat   - pointer to the matrix
 * @param[in]       row1  - first row
 * @param[in]       row2  - second row
 *
 * @return          N/A.
 *
 */
void swap_rows(float* mat, int row1, int row2)
{
    int i, Pos1, Pos2, TensorCols;
    float Tmp;
    TensorCols = g_nms_params->p_filtered_matrix->cols;
    Pos1 = row1 * TensorCols;
    Pos2 = row2 * TensorCols;
    for (i = 0; i < TensorCols; i++)
    {
        Tmp = mat[Pos1 + i];
        mat[Pos1 + i] = mat[Pos2 + i];
        mat[Pos2 + i] = Tmp;
    }
}

/*
 * Function: partition
 * ----------------------------
 * @details         function to find the partition position in quick sort.
 *
 * @param[in]       Mat   - pointer to the matrix
 * @param[in]       Low   - position of the first row in the matrix
 * @param[in]       High  - position of the last row in the matrix
 *
 * @return          N/A.
 *
 */
int partition(float* Mat, int Low, int High)
{

    int i, j, TensorCols;
    float Pivot;
    TensorCols = g_nms_params->p_filtered_matrix->cols;
    /* select the rightmost element as pivot */
    Pivot = Mat[High * TensorCols + NMS_CONF];

    /* pointer for leftmost element */
    i = (Low - 1);

    /* traverse each element of the array */
    /* compare them with the pivot */
    for (j = Low; j < High; j++)
    {
        if (Mat[j * TensorCols + NMS_CONF] > Pivot)
        {
            /* if element greater than pivot is found */
            /* swap it with the greater element pointed by row i */
            i++;

            /* swap element at row i with element at row j */
            swap_rows(Mat, i, j);
        }
    }
    /* swap the pivot element with the greater element at row i */
    swap_rows(Mat, i + 1, High);
    /* return the partition point */
    return (i + 1);
}

/*
 * Function: quick_sort
 * ----------------------------
 * @details         quick sort in matrix by confidence,
 *                  first row is with the highest confidence.
 *
 * @param[in]       Mat   - pointer to the matrix
 * @param[in]       Low   - position of the first row in the matrix
 * @param[in]       High  - position of the last row in the matrix
 *
 * @return          N/A.
 *
 */

void quick_sort(float* Mat, int Low, int High)
{
    int Pivot;
    if (Low < High)
    {
        /* find the pivot row such that */
        /* elements smaller than pivot are on left of pivot */
        /* elements greater than pivot are on right of pivot */
        Pivot = partition(Mat, Low, High);

        /* recursive call on the left of pivot */
        quick_sort(Mat, Low, Pivot - 1);

        /* recursive call on the right of pivot */
        quick_sort(Mat, Pivot + 1, High);
    }
}



/*
 * Function: xywh2xyxy
 * ----------------------------
 * @details         Convert matrix box cordinates from [x_center, y_center, width, height,...] to box
 *                  in shape [x1, y1, x2, y2,...] where xy1=bottom-left point, xy2=top-right point
 *
 * @return          N/A.
 *
 */
void xywh2xyxy()
{
    float x_center, y_center, width, height;
    float *p_detection_array, *p_filltered_array;
    int det_rows, det_cols, filter_cols, i, j, det_pos, filter_pos, nc;
    p_detection_array = g_nms_params->p_filtered_matrix->p_array;
    p_filltered_array = g_nms_params->p_processing_matrix->p_array;
    det_rows = g_nms_params->p_filtered_matrix->rows;
    det_cols = g_nms_params->p_filtered_matrix->cols;
    filter_cols = g_nms_params->p_processing_matrix->cols;
    nc = g_nms_params->num_of_classes;


    for (i = 0; i < det_rows; i++)
    {
        det_pos = i * det_cols;
        x_center = p_detection_array[det_pos + X_CENTER];
        y_center = p_detection_array[det_pos + Y_CENTER];
        width    = p_detection_array[det_pos + WIDTH];
        height   = p_detection_array[det_pos + HEIGHT];

        filter_pos = i * filter_cols;
        p_filltered_array[filter_pos + NMS_X_TOP]    = x_center - (width / 2);  /* top left x */
        p_filltered_array[filter_pos + NMS_Y_TOP]    = y_center - (height / 2);  /* top left y */
        p_filltered_array[filter_pos + NMS_X_BOTTOM] = x_center + (width / 2);  /* bottom right x */
        p_filltered_array[filter_pos + NMS_Y_BOTTOM] = y_center + (height / 2);  /* bottom right y */

        /* copy kpts to filtered matrix */
        for (j = CLS_FIRST_POS + nc; j < det_cols; j++)
        {
            p_filltered_array[filter_pos + j] = p_detection_array[det_pos + j];
        }
    }
}


/*
 * Function: select_max_confidence
 * ----------------------------
 * @details         Update filtered matrix in confidece and class positions.
 *                  where confidence position contains the maximum confidence score
 *                  and class positions contains the position of that score.
 *
 * @return          N/A.
 *
 */
void select_max_confidence()
{
    int i, j;
    int max_pos, filter_pos, proc_pos, cls_pos, kpts_pos_old, kpts_pos_new;
    float max_conf;
    float *p_filtered_array = g_nms_params->p_filtered_matrix->p_array;
    float *p_proc_array = g_nms_params->p_processing_matrix->p_array;
    int filter_rows = g_nms_params->p_filtered_matrix->rows;
    int filter_cols = g_nms_params->p_filtered_matrix->cols;
    int proc_cols = g_nms_params->p_processing_matrix->cols;
    int nc = g_nms_params->num_of_classes;
    int kpts_num = g_nms_params->kpts_number;
    int redundent_cls = g_nms_params->num_of_classes - 1;

    for (i = 0; i < filter_rows; i++)
    {
        filter_pos = i * filter_cols;
        max_conf = p_filtered_array[filter_pos + CLS_FIRST_POS];
        max_pos = 0;
        /* Start finding the maximum from 5th position */
        for (j = 0; j < nc; j++)
        {
            cls_pos = filter_pos + CLS_FIRST_POS + j;
            if (max_conf < p_filtered_array[cls_pos])
            {
                max_conf = p_filtered_array[cls_pos];
                max_pos  = j;
            }
        }
        proc_pos = i * proc_cols;
        p_proc_array[proc_pos + NMS_CONF]    = max_conf;
        p_proc_array[proc_pos + NMS_CLS_IDX] = (float)max_pos;

        if (nc > 1 && kpts_num != 0)        /* did not check! - need model with kpts and multiple classes */
        {
            /* remove the unnecessery classes - Shrink the matrix */
            for (j = CLS_FIRST_POS + nc; j < filter_cols; j++)
            {
                kpts_pos_new = (i * proc_cols) + j - redundent_cls;
                kpts_pos_old = (i * filter_cols) + j;
                p_proc_array[kpts_pos_new] = p_filtered_array[kpts_pos_old];
            }
        }
    }
}


/*
 * Function: filter_by_confidence
 * ----------------------------
 * @details         Check if evey box in the matrix is passing the conf_thres and update filtered matrix
 *
 * @return          N/A.
 *
 */
void filter_by_confidence()
{
    int i, j;
    int num_of_rows, filtered_pos, proc_pos;
    int proc_rows = g_nms_params->p_processing_matrix->rows;
    int proc_cols = g_nms_params->p_processing_matrix->cols;
    float *p_proc_array = g_nms_params->p_processing_matrix->p_array;

    num_of_rows = 0;
    for (i = 0; i < proc_rows; i++)
    {
        if (p_proc_array[i * proc_cols + NMS_CONF] > g_nms_params->conf_thresh)
        {
            proc_pos = i * proc_cols;
            filtered_pos = num_of_rows * proc_cols;
            /* copy rows */
            for (j = 0; j < proc_cols; j++)
            {
                p_proc_array[filtered_pos + j] = p_proc_array[proc_pos + j];
            }
            num_of_rows++;
        }
    }
    g_nms_params->p_processing_matrix->rows = num_of_rows;
    /* swap matrixes to keep valid data at filtered matrix */
    swap_matrixes(&g_nms_params->p_processing_matrix, &g_nms_params->p_filtered_matrix);
}


/*
 * Function: get_num_of_row_pass_conf_thresh
 * ----------------------------
 * @details         Calculate the number of rows that are passing the
 *                  Confidence threshold in the input tensor
 *
 * @param[in]      p_input_matrix - input matrix
 *
 * @return          numbere of rows that passes the threshold.
 *
 */
int get_num_of_row_pass_conf_thresh(input_matrix_t* p_input_matrix)
{
    int i, num_rows_pass_thresh;
    num_rows_pass_thresh = 0;

    for (i = 0; i < p_input_matrix->rows * p_input_matrix->cols; i = i + p_input_matrix->cols)
    {
        if (p_input_matrix->p_array[i + CONF_POS] > g_nms_params->conf_thresh_int8)
        {
            num_rows_pass_thresh++;
        }
    }
    return num_rows_pass_thresh;
}

/*
 * Function: offset_boxes_by_class
 * ----------------------------
 * @details         Add offset to the desire matrix to distinguish between classes
 *
 * @param[in]       p_output_matrix - output matrix of NMS algorithm. coulnd be null if we call it before the NMS.
 * @param[in]       offset          - ofset to add to the boxes.
 *
 * @return          N/A.
 *
 */
void offset_boxes_by_class(matrix_t* p_output_matrix, int offset)
{
    int i;
    int filter_rows = g_nms_params->p_filtered_matrix->rows;
    int filter_cols = g_nms_params->p_filtered_matrix->cols;
    float *p_filtered_array = g_nms_params->p_filtered_matrix->p_array;

    if (p_output_matrix != NULL)
    {
        for (i = 0; i < p_output_matrix->rows * p_output_matrix->cols; i = i + p_output_matrix->cols)
        {
            p_output_matrix->p_array[i + NMS_X_TOP] = p_output_matrix->p_array[i + NMS_X_TOP] - MAX_WH * p_output_matrix->p_array[i + NMS_CLS_IDX];
            p_output_matrix->p_array[i + NMS_Y_TOP] = p_output_matrix->p_array[i + NMS_Y_TOP] - MAX_WH * p_output_matrix->p_array[i + NMS_CLS_IDX];
            p_output_matrix->p_array[i + NMS_X_BOTTOM] = p_output_matrix->p_array[i + NMS_X_BOTTOM] - MAX_WH * p_output_matrix->p_array[i + NMS_CLS_IDX];
            p_output_matrix->p_array[i + NMS_Y_BOTTOM] = p_output_matrix->p_array[i + NMS_Y_BOTTOM] - MAX_WH * p_output_matrix->p_array[i + NMS_CLS_IDX];
        }
    }
    else
    {
        for (i = 0; i < filter_rows * filter_cols; i = i + filter_cols)
        {
            p_filtered_array[i + NMS_X_TOP] = p_filtered_array[i + NMS_X_TOP] + offset * p_filtered_array[i + NMS_CLS_IDX];
            p_filtered_array[i + NMS_Y_TOP] = p_filtered_array[i + NMS_Y_TOP] + offset * p_filtered_array[i + NMS_CLS_IDX];
            p_filtered_array[i + NMS_X_BOTTOM] = p_filtered_array[i + NMS_X_BOTTOM] + offset * p_filtered_array[i + NMS_CLS_IDX];
            p_filtered_array[i + NMS_Y_BOTTOM] = p_filtered_array[i + NMS_Y_BOTTOM] + offset * p_filtered_array[i + NMS_CLS_IDX];
        }
    }

}

/*
 * Function: filter_input_mat_by_conf
 * ----------------------------
 * @details         Update filtered matrix with the parameters that passes the confidence threshold
 *
 * @param[in]       p_input_matrix - input matrix
 *
 * @return          N/A.
 *
 */
void filter_input_mat_by_conf(input_matrix_t* p_input_matrix)
{
    int i, j;
    int input_pos, input_conf_pos, fillter_row_pos;
    int input_rows = p_input_matrix->rows;
    int input_cols = p_input_matrix->cols;
    int nc = g_nms_params->num_of_classes;
    int8_t shift = g_nms_params->shift;
    float scale = g_nms_params->scale;
    int8_t *p_input_array = p_input_matrix->p_array;
    float *p_filtered_array = g_nms_params->p_filtered_matrix->p_array;

    /* check who is passing the confidence threshold */
    fillter_row_pos = 0;
    for (i = 0; i < input_rows; i++)
    {
        input_conf_pos = i * input_cols + CONF_POS;
        if (p_input_array[input_conf_pos] > g_nms_params->conf_thresh_int8)
        {
            input_pos = i * input_cols;
            /* convert x,y,h,w,conf */
            p_filtered_array[fillter_row_pos + X_CENTER] = scale * (p_input_array[input_pos + X_CENTER] - shift) * IMAGE_WIDTH;
            p_filtered_array[fillter_row_pos + Y_CENTER] = scale * (p_input_array[input_pos + Y_CENTER] - shift) * IMAGE_HEIGHT;
            p_filtered_array[fillter_row_pos + WIDTH]    = scale * (p_input_array[input_pos + WIDTH]    - shift) * IMAGE_WIDTH;
            p_filtered_array[fillter_row_pos + HEIGHT]   = scale * (p_input_array[input_pos + HEIGHT]   - shift) * IMAGE_HEIGHT;
            p_filtered_array[fillter_row_pos + CONF_POS] = scale * (p_input_array[input_pos + CONF_POS] - shift);
            /* convert all classes information */
            for (j = CLS_FIRST_POS; j < CLS_FIRST_POS + nc; j++)
            {
                p_filtered_array[fillter_row_pos + j] = scale * (p_input_array[input_pos + j] - shift);
            }
            /* convert all key points information */
            for (j = CLS_FIRST_POS + nc; j < input_cols; j = j + KPTS_INDICIES)
            {
                p_filtered_array[fillter_row_pos + j + X_KPTS] = scale * (p_input_array[input_pos + j + X_KPTS] - shift) * IMAGE_WIDTH;
                p_filtered_array[fillter_row_pos + j + Y_KPTS] = scale * (p_input_array[input_pos + j + Y_KPTS] - shift) * IMAGE_HEIGHT;
                p_filtered_array[fillter_row_pos + j + VISIBILITY_KPTS] = scale * (p_input_array[input_pos + j + VISIBILITY_KPTS] - shift);
            }

            fillter_row_pos = fillter_row_pos + input_cols;
        }
    }
}


/*
 * Function: compute_confidence
 * ----------------------------
 * @details         Compute the confidence by multiple the object confidence with the class confidence
 *                  in the filtered matrix
 *
 * @return          N/A.
 *
 */
void compute_confidence()
{
    int i, j;
    int filter_rows = g_nms_params->p_filtered_matrix->rows;
    int filter_cols = g_nms_params->p_filtered_matrix->cols;
    int nc = g_nms_params->num_of_classes;
    float *p_filtered_array = g_nms_params->p_filtered_matrix->p_array;

    /* compute confidence, conf = obj_conf * cls_conf */
    for (i = 0; i < filter_rows * filter_cols; i = i + filter_cols)
    {
        for (j = i + CLS_FIRST_POS; j < i + CLS_FIRST_POS + nc; j++)
        {
            p_filtered_array[j] = p_filtered_array[i + CONF_POS] * p_filtered_array[j];
        }
    }
}


/*
 * Function: post_process_memory_release
 * ----------------------------
 * @details        Release the memory that was allocated during the PostProcessingNMS
 *
 * @return          N/A.
 *
 */
void post_process_memory_release()
{
    /* It's crucial to check if g_nms_params itself has been allocated */
    /* before attempting to access its members. */
    if (g_nms_params != NULL)
    {
        /* First, free the arrays within the matrix structures */
        /* This is where g_nms_params->allocate_mem comes in handy. */
        if (g_nms_params->allocate_mem == true)
        {
            if (g_nms_params->p_processing_matrix != NULL && g_nms_params->p_processing_matrix->p_array != NULL)
            {
                free(g_nms_params->p_processing_matrix->p_array);
                g_nms_params->p_processing_matrix->p_array = NULL; /* Set to NULL after freeing */
            }

            if (g_nms_params->p_filtered_matrix != NULL && g_nms_params->p_filtered_matrix->p_array != NULL)
            {
                free(g_nms_params->p_filtered_matrix->p_array);
                g_nms_params->p_filtered_matrix->p_array = NULL; /* Set to NULL after freeing */
            }
            g_nms_params->allocate_mem = false; /* Reset the flag once memory is freed */
        }

        /* Next, free the matrix_t structures themselves */
        if (g_nms_params->p_processing_matrix != NULL)
        {
            free(g_nms_params->p_processing_matrix);
            g_nms_params->p_processing_matrix = NULL; /* Set to NULL after freeing */
        }

        if (g_nms_params->p_filtered_matrix != NULL)
        {
            free(g_nms_params->p_filtered_matrix);
            g_nms_params->p_filtered_matrix = NULL; /* Set to NULL after freeing */
        }

        /* Finally, free the main g_nms_params structure */
        free(g_nms_params);
        g_nms_params = NULL; /* Set to NULL after freeing */
    }
}


/*
 * Function: post_process
 * ----------------------------
 * @details        find the  correct bounding box of the people in the input
 *                 input tensor is in format (x_center, y_center, width, height, obj_conf, cls_conf)
 *                 out tensor is in format (x1, y1, x2, y2, conf, cls) when xy1 = bottom left, xy2 = top right
 *
 * @param[in]      pInputTensor  - input tensor
 * @param[out]     pOutputTensor - output tensor
 *
 * @return          N/A.
 *
 */
void post_process(input_matrix_t* p_input_matrix, matrix_t* p_output_matrix)
{

    int nc, filtered_mat_size, filter_rows, redundent_cls, offset;
    int input_cols = p_input_matrix->cols;
    float* p_filtered_array = g_nms_params->p_filtered_matrix->p_array;

    g_nms_params->conf_thresh_int8 = (int8_t)(g_nms_params->conf_thresh / g_nms_params->scale + g_nms_params->shift); /* inverse float threshold to int8 threshold */
    g_nms_params->num_of_classes = input_cols - (NOT_CLS_ITEMS + g_nms_params->kpts_number * KEY_POINTS_CATEGORIES);
    nc = g_nms_params->num_of_classes;
    if (g_nms_params->multi_label)
    {
        /* check if there are more than 1 class */
        g_nms_params->multi_label = (nc > 1) ? true : false;
    }
    redundent_cls = g_nms_params->num_of_classes - 1;

    /* first filtering by confidence threshold */
    filter_rows = get_num_of_row_pass_conf_thresh(p_input_matrix);
    filtered_mat_size = filter_rows * input_cols * sizeof(float);
    g_nms_params->p_filtered_matrix->rows = filter_rows;
    g_nms_params->p_filtered_matrix->cols = input_cols;


    /* if the filtered matrix is empty continue to next image */
    if (filter_rows == 0)
    {
        p_output_matrix->rows = 0;
    }
    else
    {
        /* alocate matrix to work with */
        g_nms_params->allocate_mem = true;
        g_nms_params->p_filtered_matrix->p_array = (float*)malloc(filtered_mat_size);
        g_nms_params->p_processing_matrix->p_array = (float*)malloc(filtered_mat_size);

        if (g_nms_params->p_filtered_matrix->p_array == NULL)
        {
            LOG_ERROR(LOG_MOD_GENERIC, "g_nms_params->p_filtered_matrix->p_array NULL pointer, filtered_mat_size = %d\n", filtered_mat_size);
        }
        if (g_nms_params->p_processing_matrix->p_array == NULL)
        {
            LOG_ERROR(LOG_MOD_GENERIC, "g_nms_params->p_processing_matrix->p_array NULL pointer, filtered_mat_size = %d\n", filtered_mat_size);
        }

        g_nms_params->p_processing_matrix->rows = g_nms_params->p_filtered_matrix->rows;
        g_nms_params->p_processing_matrix->cols = g_nms_params->p_filtered_matrix->cols - redundent_cls;

        filter_input_mat_by_conf(p_input_matrix);

        compute_confidence();

        /* Calculate Box(x1, y1, x2, y2) - update the box values at processing matrix */
        xywh2xyxy();

        /* Select the max confidence and the correspond class - update the conf and class at processing matrix */
        select_max_confidence();

        /* Filter the boxes by confidence threshold and store the matrix (x1, y1, x2, y2, conf, cls, ...) at filtered matrix */
        filter_by_confidence();

        /* update local parameters */
        p_filtered_array = g_nms_params->p_filtered_matrix->p_array;
        filter_rows = g_nms_params->p_filtered_matrix->rows;

        /* check how many boxes there is in the image */
        if (filter_rows == 0)
        {
            p_output_matrix->rows = 0;
        }
        else
        {
            if (filter_rows > MAX_NMS)
            {
                /* Sort by confidence */
                quick_sort(p_filtered_array, 0, filter_rows - 1);
                g_nms_params->p_filtered_matrix->rows = MAX_NMS;
                filter_rows = g_nms_params->p_filtered_matrix->rows;
            }

            /* offset boxes by class */
            if (g_nms_params->agnostic == false)
            {
                offset = MAX_WH;
                offset_boxes_by_class(NULL, offset);
            }

            /* the matrix of (x1,y1,x2,y2,conf,cls) is ready */
            /* activate nms function now */
            nms(p_output_matrix);

            /* set the actual boxes location */
            if (g_nms_params->agnostic == false)
            {
                offset = -MAX_WH;
                offset_boxes_by_class(p_output_matrix, offset);
            }
        }
    }
    post_process_memory_release();
}



/*
 * Function: post_process_init
 * ----------------------------
 * @details         initiate gNMS stuct with default values and allocate memory
 *
 * @return          N/A.
 *
 */
void post_process_init()
{
    g_nms_params = NULL;
    g_nms_params = (nms_params_t*)malloc(sizeof(nms_params_t));
    if (g_nms_params == NULL)
    {
    	LOG_ERROR(LOG_MOD_GENERIC, "g_nms_params NULL pointer\n");
    }
    /* init default values */
    g_nms_params->smoothing_factor = (float)0.65;
    g_nms_params->conf_thresh = CONF_THRESH * g_nms_params->smoothing_factor;
    g_nms_params->iou_thresh = IOU_THRESH;
    g_nms_params->class_type = none;
    g_nms_params->agnostic = false;
    g_nms_params->multi_label = false;
    g_nms_params->allocate_mem = false;
    g_nms_params->max_detections = 300;
    g_nms_params->kpts_number = KPTS_NUM;
    g_nms_params->scale = 1.0f;
    g_nms_params->shift = 0;
    g_nms_params->conf_thresh_int8 = (int8_t)(g_nms_params->conf_thresh / g_nms_params->scale + g_nms_params->shift); /* inverse float threshold to int8 threshold */


    /* matrix pointers */
    g_nms_params->p_processing_matrix = (matrix_t*)malloc(sizeof(matrix_t));
    if (g_nms_params->p_processing_matrix == NULL)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "g_nms_params->p_processing_matrix NULL pointer\n");
    }
    g_nms_params->p_filtered_matrix = (matrix_t*)malloc(sizeof(matrix_t));
    if (g_nms_params->p_filtered_matrix == NULL)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "g_nms_params->p_filtered_matrix NULL pointer\n");
    }
}

#endif
