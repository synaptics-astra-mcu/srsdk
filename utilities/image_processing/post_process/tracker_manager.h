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

#include "dev_common.h"
#include "nms.h"


#define ACTIVE_TRACKER_1		(0)
#define ACTIVE_TRACKER_2		(1)
#define ACTIVE_TRACKER_3		(2)
#define ACTIVE_TRACKER_4		(3)
#define ACTIVE_TRACKER_5		(4)
#define ACTIVE_TRACKER_6		(5)
#define ACTIVE_TRACKER_7		(6)
#define ACTIVE_TRACKER_8		(7)
#define ACTIVE_TRACKER_9		(8)
#define ACTIVE_TRACKER_10		(9)
#define ACTIVE_TRACKER_11		(10)
#define ACTIVE_TRACKER_12		(11)
#define ACTIVE_TRACKER_13		(12)
#define ACTIVE_TRACKER_14		(13)
#define ACTIVE_TRACKER_15		(14)

#define RESET_BIT(value, bit)           value & ~(1 << bit)


typedef struct st_tracker_t
{
    int 	no_detection_frames;	
    float 	box[BOX_POINTS];
    float 	score;
    float 	iou;                    
/*  short 	new_idx;                 */
    short 	cls_idx;
}st_tracker;

typedef struct st_tracker_manager_t
{
    int 	    no_detection_frames;
    st_tracker  tracker;
}st_tracker_manager;

typedef struct st_min_tracker_t {
    float 	dist;
    int 	idx;
}st_min_tracker;

typedef struct st_closest_tracker_t {
    float 	dist;
    float 	iou;
    int 	tracker_idx;
    int 	predIdx;
}st_closest_tracker;

typedef enum {
    VALID,
    INVALID
}en_return_value;

/* initiate g_active_trackers to 0 */
void trackers_init();

/* Update trackers by the detections */
void trackers_update(float* p_detections, short num_of_rows, short num_of_cols, int conf_thresh_size, int* p_conf_box_area, float* p_conf_thresh);

/* get the first active tracker from the input bit vector */
short trackers_get_active_tracker(int active_trackers);

/* get the total number of active trackers */
short trackers_get_number_of_active_trackers(int tracker_bit_vector);

double trackers_calc_iou(float* p_input_array, short box_idx, short *p_tracker_idx);
