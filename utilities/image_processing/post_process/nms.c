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
#include "nms.h"
#include <math.h>

/**
 * \brief Global instance of NMS parameters used in post-processing.
 */
static nms_params_t g_nms_params_instance;

/**
 * \brief Pointer to the global NMS parameters instance.
 *
 * Used throughout the application for accessing and modifying NMS settings.
 */
nms_params_t* g_nms_params = &g_nms_params_instance;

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
void nms(matrix_t* p_output_matrix)
{
    int MaxRow, MaxPos, OutPos, OutNumElements;
    int DetCols = g_nms_params->p_filtered_matrix->cols;
    int i;

    /* find the box with the maximum confidence score */
    MaxRow = nms_find_max_score_box(g_nms_params->p_filtered_matrix);

    /* insert the box with the maximum confidence score to the output tensor */
    MaxPos = MaxRow * DetCols;
    OutNumElements = 1;
    for (OutPos = 0; OutPos < DetCols; OutPos++)
    {
        p_output_matrix->p_array[OutPos] = g_nms_params->p_filtered_matrix->p_array[MaxPos + OutPos];
    }

    /* remove boxes based on the IoU and the threshold  */
    nms_filter_rows_by_iou(g_nms_params->p_processing_matrix, g_nms_params->p_filtered_matrix, MaxRow);

    /* continue till we have no more elements in the tensor */
    while (g_nms_params->p_processing_matrix->rows > 0 && OutNumElements < g_nms_params->max_detections)
    {
        swap_matrixes(&g_nms_params->p_processing_matrix, &g_nms_params->p_filtered_matrix);
        MaxRow = nms_find_max_score_box(g_nms_params->p_filtered_matrix);
        nms_filter_rows_by_iou(g_nms_params->p_processing_matrix, g_nms_params->p_filtered_matrix, MaxRow);

        MaxPos = MaxRow * DetCols;

        for (i = 0; i < DetCols; i++)
        {
            p_output_matrix->p_array[OutPos + i] = g_nms_params->p_filtered_matrix->p_array[MaxPos + i];
        }
        OutPos += DetCols;
        OutNumElements++;
    }
    p_output_matrix->rows = OutNumElements;
    p_output_matrix->cols = DetCols;
}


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
int nms_find_max_score_box(matrix_t* matrix)
{
    int max_index = 0, position;
    double max_score = matrix->p_array[NMS_CONF];
    int i;
    for (i = 1; i < matrix->rows; i++)
    {
        position = i * matrix->cols;
        if (matrix->p_array[position + NMS_CONF] >= max_score)
        {
            max_score = matrix->p_array[position + NMS_CONF];
            max_index = i;
        }
    }
    return max_index;
}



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
double nms_calculate_IOU(matrix_t* input_matrix, int box_1_index, int box_2_index)
{
    double box1_area, box2_area, xx, yy, aa, bb, w, h, intersection_area, union_area;
    float* p_input_array = input_matrix->p_array;

    box1_area = (p_input_array[box_1_index + NMS_X_BOTTOM] - p_input_array[box_1_index + NMS_X_TOP]) *
        (p_input_array[box_1_index + NMS_Y_BOTTOM] - p_input_array[box_1_index + NMS_Y_TOP]);
    box2_area = (p_input_array[box_2_index + NMS_X_BOTTOM] - p_input_array[box_2_index + NMS_X_TOP]) *
        (p_input_array[box_2_index + NMS_Y_BOTTOM] - p_input_array[box_2_index + NMS_Y_TOP]);

    /* find the intersection box */
    xx = fmax(p_input_array[box_1_index + NMS_X_TOP]     , p_input_array[box_2_index + NMS_X_TOP]);
    yy = fmax(p_input_array[box_1_index + NMS_Y_TOP]     , p_input_array[box_2_index + NMS_Y_TOP]);
    aa = fmin(p_input_array[box_1_index + NMS_X_BOTTOM]  , p_input_array[box_2_index + NMS_X_BOTTOM]);
    bb = fmin(p_input_array[box_1_index + NMS_Y_BOTTOM]  , p_input_array[box_2_index + NMS_Y_BOTTOM]);

    /* compute the width and height of the intersection bounding box */
    w = fmax(0.0, aa - xx); /* Use 0.0 to ensure floating-point comparison */
    h = fmax(0.0, bb - yy); /* Use 0.0 to ensure floating-point comparison */

    /* calc the intersection area */
    intersection_area = w * h;

    /* calc the union area of both boxes */
    union_area = box1_area + box2_area - intersection_area;

    /* return the IoU */
    return (intersection_area / union_area);
}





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
void nms_filter_rows_by_iou(matrix_t* output_matrix, matrix_t* input_matrix, int index_row)
{
    double iou;
    int CurrentBox, output_rows, output_pos, BoxIndex, cols;
    float* pOutputArray, * pInputArray;
    int i, j;

    pOutputArray = output_matrix->p_array;
    pInputArray = input_matrix->p_array;
    cols = input_matrix->cols;
    output_rows = 0;
    BoxIndex = index_row * input_matrix->cols;
    for (i = 0; i < input_matrix->rows; i++)
    {
        CurrentBox = i * cols;
        if (BoxIndex == CurrentBox)
        {
            continue;
        }
        iou = nms_calculate_IOU(input_matrix, BoxIndex, CurrentBox);
        if (iou <= g_nms_params->iou_thresh)
        {
            output_pos = output_rows * cols;
            /* copy row */
            for (j = 0; j < cols; j++)
            {
                pOutputArray[output_pos + j] = pInputArray[CurrentBox + j];
            }
            output_rows++;
        }
    }
    output_matrix->rows = output_rows;
    output_matrix->cols = cols;
}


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
void swap_matrixes(matrix_t** m1, matrix_t** m2)
{
    matrix_t* tmp_matrix;

    tmp_matrix = *m1;
    *m1 = *m2;
    *m2 = tmp_matrix;
}
#endif
