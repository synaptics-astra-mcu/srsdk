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

#include "tracker_manager.h"

short g_active_trackers;
short g_enable_module;

st_tracker g_trackers_array[MAX_TRACKERS];

int trackers_norm_l(int var1)
{
    int var_out;

    if (var1 == 0)
    {
        var_out = 31;
    }
    else
    {
        if (var1 == (int)0xffffffff)
        {
            var_out = 31;
        }
        else
        {
            if (var1 < 0)
            {
                var1 = -var1;
            }
            for (var_out = 0; var1 < 0x40000000; var_out++)
            {
                var1 <<= 1;
            }
        }
    }
    return (var_out);
}

/* get the first active tracker from the input bit vector */
short trackers_get_active_tracker(int active_trackers)
{
    int i;
    for (i = 0; i < BYTE_SIZE * sizeof(active_trackers); i++)
    {
        if (active_trackers & (1 << i))
        {
            return i;
        }
    }
    /* should not arrive here */
    return -1;
}

/* get the index or the next free tracker in the bit vector */
short trackers_get_next_available_tracker(int active_trackers)
{
    int i;
    for (i = 0; i < BYTE_SIZE * sizeof(active_trackers); i++)
    {
        if (!(active_trackers & (1 << i)))
        {
            return i;
        }
    }
    /* should not arrive here */
    return -1;
}


/* return the bit at tracker_idx at the bit vector tracker_bit_vector */
short trackers_get_tracker_state(int tracker_bit_vector, short tracker_idx)
{
    return (tracker_bit_vector & (1 << tracker_idx)) >> tracker_idx;
}

/* set the bit at index tracker_idx to 1 */
int trackers_activate_tracker(int tracker_bit_vector, short tracker_idx)
{
    return (tracker_bit_vector | (1 << tracker_idx));
}

/* set the bit at index tracker_idx to 0 */
int trackers_reset_tracker(int tracker_bit_vector, short tracker_idx)
{
    return (tracker_bit_vector & ~(1 << tracker_idx));
}

/* set the bit vector to 0 -> no active trackers */
void trackers_init()
{
    g_active_trackers    = 0;
    g_enable_module      = 1;
}

/* return bit vector of the tracker that doesn't updated compare to the global bit vector */
int trackers_get_missing_trackers(int tracker_bit_vector)
{
    int i;
    short global_tracker_state, tmp_tracker_state;
    int rtn_bit_vector = 0;

    for (i = 0; i < MAX_TRACKERS; i++)
    {
        global_tracker_state = trackers_get_tracker_state(g_active_trackers, i);
        tmp_tracker_state    = trackers_get_tracker_state(tracker_bit_vector, i);
        /* get missing trackers */
        if (global_tracker_state == 1 && tmp_tracker_state == 0)
        {
            /* set the i bit at the return vector to 1 */
            rtn_bit_vector = trackers_activate_tracker(rtn_bit_vector, i);
        }
    }
    return rtn_bit_vector;
}


short trackers_get_number_of_active_trackers(int tracker_bit_vector)
{
    int i, mask, bit_status;
    short num_trackers;

    num_trackers = 0;
    for (i = 0; i < MAX_TRACKERS; i++)
    {
        mask = 1 << i;
        bit_status = tracker_bit_vector & mask;
        if (bit_status)
        {
            num_trackers++;
        }
    }
    return num_trackers;
}

/*
 * Function: trackers_swap_rows
 * ----------------------------
 * @details         Swap between 2 element in array.
 *
 * @param[in]       Mat   - pointer to the array
 * @param[in]       idx1  - first index
 * @param[in]       idx2  - second index
 *
 * @return          N/A.
 *
 */
void trackers_swap_rows(st_closest_tracker* p_closest_trackers_preds, short idx1, short idx2)
{
    st_closest_tracker tmp;

    tmp = p_closest_trackers_preds[idx1];
    p_closest_trackers_preds[idx1] = p_closest_trackers_preds[idx2];
    p_closest_trackers_preds[idx2] = tmp;
}

/*
 * Function: trackers_partition
 * ----------------------------
 * @details         function to find the partition position in quick sort.
 *
 * @param[in]       p_closest_trackers_preds    - pointer to the closest tracker prediction
 * @param[in]       low                         - position of the first row in the matrix
 * @param[in]       high                        - position of the last element in the array
 *
 * @return          N/A.
 *
 */
int trackers_partition(st_closest_tracker* p_closest_trackers_preds, int low, int high)
{
    /* Choose the leftmost element as the pivot */
    float pivot = p_closest_trackers_preds[low].iou;

    /* 'i' will be the index of the last element that is greater than or equal to the pivot */
    /* Initialize it to 'low' as the pivot itself is initially considered part of this "greater" section */
    int i = low;

    /* Iterate from the element *after* the pivot to the end of the current segment */
    for (int j = low + 1; j <= high; j++) /* Corrected loop: start from low + 1, go up to high */
    {
        /* If the current element is GREATER than the pivot, */
        /* it belongs in the "greater" section (to the left of 'i') */
        if (p_closest_trackers_preds[j].iou > pivot)
        {
            i++; /* Increment 'i' to make space for the new element */
            trackers_swap_rows(p_closest_trackers_preds, i, j); /* Swap it into its correct position */
        }
    }

    /* Finally, swap the pivot (which is still at 'low') with the element at 'i' */
    /* This places the pivot in its correct sorted position, with all */
    /* elements to its left being greater than or equal to it, */
    /* and all elements to its right being less than it. */
    trackers_swap_rows(p_closest_trackers_preds, low, i); /* Corrected swap: low with i */

    /* Return the final position of the pivot */
    return i;
}

/*
 * Function: trackers_quick_sort
 * ----------------------------
 * @details         quick sort in p_closest_trackers_preds by dist,
 *                  first index is with the smallest distance.
 *
 * @param[in]       p_closest_trackers_preds - pointer to the closest tracker prediction
 * @param[in]       low                      - position of the first element in the array
 * @param[in]       high                     - position of the last element in the array
 *
 * @return          N/A.
 *
 */

void trackers_quick_sort(st_closest_tracker* closestTrackersPreds, int low, int high)
{
    int pivot;
    if (low < high)
    {
        /* find the pivot row such that */
        /* elements smaller than pivot are on left of pivot */
        /* elements greater than pivot are on right of pivot */
        pivot = trackers_partition(closestTrackersPreds, low, high);

        /* recursive call on the left of pivot */
        trackers_quick_sort(closestTrackersPreds, low, pivot - 1);

        /* recursive call on the right of pivot */
        trackers_quick_sort(closestTrackersPreds, pivot + 1, high);
    }
}


/* set the p_box of tracker at g_trackers_array at index tracker_idx and no_detection_frames to 0 */
void trackers_update_tracker_data(float* p_box, float score, short tracker_idx, short cls_idx)
{
    g_trackers_array[tracker_idx].box[X1_POS] = p_box[X1_POS];
    g_trackers_array[tracker_idx].box[Y1_POS] = p_box[Y1_POS];
    g_trackers_array[tracker_idx].box[X2_POS] = p_box[X2_POS];
    g_trackers_array[tracker_idx].box[Y2_POS] = p_box[Y2_POS];

    g_trackers_array[tracker_idx].no_detection_frames = 0;

    g_trackers_array[tracker_idx].score = score;
    g_trackers_array[tracker_idx].cls_idx = cls_idx;
}


/* calculate euclidean distance between the center of 2 boxes */
float trackers_get_euclidean_distance(float* box1, float* box2)
{
    float squere_dist, dist, center_x1, center_y1, center_x2, center_y2, x_dist, y_dist;

    center_x1 = box1[X2_POS] - box1[X1_POS];
    center_y1 = box1[Y2_POS] - box1[Y1_POS];
    center_x2 = box2[X2_POS] - box2[X1_POS];
    center_y2 = box2[Y2_POS] - box2[Y1_POS];

    x_dist = center_x1 - center_x2;

    y_dist = center_y1 - center_y2;

    squere_dist = x_dist * x_dist + y_dist * y_dist;
#if SIMULATION
    dist = (sqrt(squere_dist));
#else /* m55 sqrt */
    __asm volatile("VSQRT.F32 %0,%1" : "=t"(dist) : "t"(squere_dist));
#endif
    return dist;
}


/* search for the closet tracker to given p_box coordinates */
en_return_value trackers_find_closest_tracker(st_min_tracker* p_min_tracker, float* p_box)
{
    int tmp_active_trackers;
    short idx;
    float dist;
    tmp_active_trackers = g_active_trackers;
    idx = 0;
    /* check if there are active trackers */
    if (g_active_trackers != 0)
    {
        idx = trackers_get_active_tracker(tmp_active_trackers);
        dist = trackers_get_euclidean_distance(p_box, g_trackers_array[idx].box);
        p_min_tracker->dist = dist;
        p_min_tracker->idx = idx;
        tmp_active_trackers &= ~(1 << idx); /* reset bit at idx */
        idx = trackers_get_active_tracker(tmp_active_trackers); /* get the next tracker index */
    }

    while (idx)
    {
        dist = trackers_get_euclidean_distance(p_box, g_trackers_array[idx].box);
        if (dist < p_min_tracker->dist)
        {
            p_min_tracker->dist = dist;
            p_min_tracker->idx = idx;
        }
        tmp_active_trackers &= ~(1 << idx); /* reset bit at idx */
        idx = trackers_get_active_tracker(tmp_active_trackers); /* get the next tracker index */
    }

    if (g_active_trackers != 0 && p_min_tracker->dist < DISTANCE_THRESH)
    {
        return VALID;
    }
    return INVALID;
}


/* create a new tracker at index */
void trackers_create_new_tracker(float* p_box, float score, short tracker_idx, short cls_idx)
{
    /* update tracker information */
    trackers_update_tracker_data(p_box, score, tracker_idx, cls_idx);

    /* g_trackers_array[tracker_idx].new_idx = 1; */
}



/*
 * Function: trackers_calc_iou
 * ----------------------------
 * @details         calculate the Intersection Over Union
 *
 * @param[in]       p_input_array - the tensor that include the boxes
 * @param[in]       BoxIndex1   - row of the first p_box at the input tensor
 * @param[in]       BoxIndex2   - row of the second p_box at the input tensor
 *
 * @return          IOU(Box1, Box2) = Intersection_Size(Box1, Box2) / Union_Size(Box1, Box2)
 *
 */
double trackers_calc_iou(float* p_input_array, short box_idx, short *p_tracker_idx)
{
    double  box1_area, box2_area, xx, yy, aa, bb, w, h, intersection_area, union_area;
    double  tmp_iou, iou = 0;
    int local_active_trackers;
    short  tracker_id = -1;
    float* p_tracker_box;

    local_active_trackers = g_active_trackers;

    box1_area = (p_input_array[box_idx + X2_POS] - p_input_array[box_idx + X1_POS]) * (p_input_array[box_idx + Y2_POS] - p_input_array[box_idx + Y1_POS]);

    while (local_active_trackers)
    {
        tracker_id = 30 - trackers_norm_l(local_active_trackers);
        p_tracker_box = g_trackers_array[tracker_id].box;
        local_active_trackers ^= (1 << tracker_id);

        box2_area = (p_tracker_box[X2_POS] - p_tracker_box[X1_POS]) * (p_tracker_box[Y2_POS] - p_tracker_box[Y1_POS]);

        /* find the intersection p_box */
        xx = MAX(p_input_array[box_idx + X1_POS], p_tracker_box[X1_POS]);
        yy = MAX(p_input_array[box_idx + Y1_POS], p_tracker_box[Y1_POS]);
        aa = MIN(p_input_array[box_idx + X2_POS], p_tracker_box[X2_POS]);
        bb = MIN(p_input_array[box_idx + Y2_POS], p_tracker_box[Y2_POS]);

        /* compute the width and height of the intersection bounding p_box */
        w = MAX(0, aa - xx);
        h = MAX(0, bb - yy);

        /* calc the intersection area */
        intersection_area = w * h;

        /* calc the union area of both boxes */
        union_area = box1_area + box2_area - intersection_area;

        tmp_iou = intersection_area / union_area;

        if (tmp_iou > iou)
        {
            iou = tmp_iou;
            *p_tracker_idx = tracker_id;
        }
    }
    /* return the IoU */
    return iou;
}

/* xyxy */
int trackers_get_confidence_index_by_area(float* p_box, int conf_thresh_size, int* p_conf_box_area)
{
    int box_area, i;
    float width, height;
    width = p_box[X2_POS] - p_box[X1_POS];
    height = p_box[Y2_POS] - p_box[Y1_POS];
    box_area = (int)(width * height);
    for (i = 1; i < conf_thresh_size; i++)
    {
        if ((p_conf_box_area[i - 1] < box_area) && (box_area < p_conf_box_area[i]))
        {
            return i - 1;
        }
    }
    return (i - 1);
}


void trackers_update(float* p_detections, short num_of_rows, short num_of_cols, int conf_thresh_size, int* p_conf_box_area, float* p_conf_thresh)
{
    int i, conf_idx;
    short pos, tracker_idx, closest_elements, tracker_state, pred_idx, cls_idx;
    float box[BOX_POINTS];
    float score;
    double iou;
    int tmp_active_trackers, missing_trackers;
    st_closest_tracker closest_trackers_preds[MAX_TRACKERS];


    closest_elements = 0;
    tmp_active_trackers = 0;
    if (num_of_rows < (int)(MAX_TRACKERS * 0.5))
    {
        if (g_enable_module)
        {
            for (i = 0; i < num_of_rows; i++)
            {
                pos = i * num_of_cols;
                box[X1_POS] = p_detections[pos + X1_POS];
                box[Y1_POS] = p_detections[pos + Y1_POS];
                box[X2_POS] = p_detections[pos + X2_POS];
                box[Y2_POS] = p_detections[pos + Y2_POS];
                score = p_detections[pos + CONF_POS];
                cls_idx = (short)p_detections[pos + CLS_POS];

                tracker_idx = -1;
                iou = trackers_calc_iou(p_detections, pos, &tracker_idx);

                /* If there are no fitted trackers create new tracker */
                if (iou > 0)    /* there is a tracker that fit */
                {
                    /* update closest trackers prediction list - closest_trackers_preds.append((dist, tracker_id, pred_i)) */
                    closest_trackers_preds[closest_elements].dist = -1;
                    closest_trackers_preds[closest_elements].iou = (float)iou;
                    closest_trackers_preds[closest_elements].tracker_idx = tracker_idx;
                    closest_trackers_preds[closest_elements].predIdx = i;
                    closest_elements++;
                }
                else       /* there is not tracker that fitted to the prediction -> need to create new tracker */
                {
                    conf_idx = trackers_get_confidence_index_by_area(box, conf_thresh_size, p_conf_box_area);
                    if (score > p_conf_thresh[conf_idx])
                    {
                        /* new_id = self._add_new_tracker(xyxy_box, conf, cls) */
                        tracker_idx = trackers_get_next_available_tracker(g_active_trackers | tmp_active_trackers);
                        trackers_create_new_tracker(box, score, tracker_idx, cls_idx);
                        /* update the tmp active tracker to update the current tracker */
                        tmp_active_trackers = trackers_activate_tracker(tmp_active_trackers, tracker_idx);
                    }
                }
            }

            /* sort distances from min to max at p_closest_trackers_preds */
            if (closest_elements != 0)
            {
                trackers_quick_sort(closest_trackers_preds, 0, closest_elements - 1);

                for (i = 0; i < closest_elements; i++)
                {
                    pred_idx = closest_trackers_preds[i].predIdx;
                    pos = pred_idx * num_of_cols;
                    box[X1_POS] = p_detections[pos + X1_POS];
                    box[Y1_POS] = p_detections[pos + Y1_POS];
                    box[X2_POS] = p_detections[pos + X2_POS];
                    box[Y2_POS] = p_detections[pos + Y2_POS];
                    score = p_detections[pos + CONF_POS];
                    cls_idx = (short)p_detections[pos + CLS_POS];

                    /* update tracker if not already updated - update tmp */
                    tracker_idx = closest_trackers_preds[i].tracker_idx;
                    tracker_state = trackers_get_tracker_state(tmp_active_trackers, tracker_idx);
                    if (tracker_state == 0) /* not updated yet */
                    {
                        trackers_update_tracker_data(box, score, tracker_idx, cls_idx);
                    }
                    else /*   tracker_state == 1 -> updated -> need to create new tracker */
                    {
                        /* new_id = self._add_new_tracker(xyxy_box, conf, cls) */
                        tracker_idx = trackers_get_next_available_tracker(g_active_trackers | tmp_active_trackers);
                        trackers_create_new_tracker(box, score, tracker_idx, cls_idx);
                    }
                    /* update the tmp active tracker to update the current tracker */
                    tmp_active_trackers = trackers_activate_tracker(tmp_active_trackers, tracker_idx);
                }
            }
            missing_trackers = trackers_get_missing_trackers(tmp_active_trackers);
            /* need to update no_detection_frames for the missing trackers */
            while (missing_trackers)
            {
                i = trackers_get_active_tracker(missing_trackers);
                g_trackers_array[i].no_detection_frames++;
                /* check which missing tracker pass the hold decision frames */
                if (g_trackers_array[i].no_detection_frames > HOLD_DECISION_FRAMES)
                {
                    /* remove missing trackers */
                    g_active_trackers = trackers_reset_tracker(g_active_trackers, i);
                }
                missing_trackers = trackers_reset_tracker(missing_trackers, i);
            }
            g_active_trackers = g_active_trackers | tmp_active_trackers;

        }
        else
        {
            g_active_trackers = 0;

            for (i = 0; i < num_of_rows; i++)
            {
                pos = i * num_of_cols;
                g_trackers_array[i].box[X1_POS] = p_detections[pos + X1_POS];
                g_trackers_array[i].box[Y1_POS] = p_detections[pos + Y1_POS];
                g_trackers_array[i].box[X2_POS] = p_detections[pos + X2_POS];
                g_trackers_array[i].box[Y2_POS] = p_detections[pos + Y2_POS];
                g_trackers_array[i].score = p_detections[pos + CONF_POS];
                g_trackers_array[i].cls_idx = (short)p_detections[pos + CLS_POS];
                g_trackers_array[i].no_detection_frames = 1;
                /* g_trackers_array[i].new_idx = 1; */


                g_active_trackers |= (1 << i);

            }
        }
    }
    else /* (num_of_rows < (int)(MAX_TRACKERS*0.5)) */
    {
        /* ERROR */
    }
}
#endif
