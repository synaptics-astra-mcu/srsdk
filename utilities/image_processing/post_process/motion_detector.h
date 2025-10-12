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
#include "nms.h"
#include "demosaic.h"
#include <stdint.h>

typedef struct st_motion_params_t
{
	int image_height;
	int image_width;
	int motion_map_height;
	int motion_map_width;
	int motion_map_size;

	float p_open_close_kernel[KERNEL_SIZE * KERNEL_SIZE];
	float static_conf_thresh;
	float open_close_thresh;
	float box_movement_thresh;
	uint8_t diff_thresh;

	bool first_frame;
	bool last_frame_valid;

	uint8_t* p_motion_map;
	uint8_t* p_in_image_grayscale;
	uint8_t* p_last_frame_grayscale;
	uint8_t* p_process_image;
	uint8_t	 p_valid_detection[MAX_DETECTION];

}st_motion_params;


void motion_detector_init(int enable);
void motion_detector_calc_motion_map(int enable, uint8_t* p_image);
void motion_detector_filter(int enable, matrix_t* detection_matrix);
void motion_detector_kill(int enable);
