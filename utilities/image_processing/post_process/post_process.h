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

#ifndef APPLICATIONS_USECASES_UC_JPEG_PREROLL_POST_PROCESS_H_
#define APPLICATIONS_USECASES_UC_JPEG_PREROLL_POST_PROCESS_H_

#include "nms.h"
#include "demosaic.h"

/* NMS algorithm - https://learnopencv.com/non-maximum-suppression-theory-and-implementation-in-pytorch */
#define X_CENTER						0
#define Y_CENTER						1
#define WIDTH							2
#define HEIGHT							3
#define	NOT_CLS_ITEMS					        5
#define DETECTION_COLS					        6
#define KEY_POINTS_CATEGORIES			                3
#define CLS_FIRST_POS					        5
#define X_KPTS							0
#define Y_KPTS							1
#define VISIBILITY_KPTS					        2
#define KPTS_INDICIES					        3

/*
 * Function: post_process_init
 * ----------------------------
 * @details         initiate gNMS struct with default values and allocate memory
 *
 * @return          N/A.
 *
 */
void post_process_init();
void post_process(input_matrix_t* p_input_matrix, matrix_t* p_output_matrix);

#endif /*APPLICATIONS_USECASES_UC_JPEG_PREROLL_POST_PROCESS_H_*/
