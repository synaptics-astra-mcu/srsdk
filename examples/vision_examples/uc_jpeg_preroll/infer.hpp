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


#ifndef __INFER_H__
#define __INFER_H__

#ifdef __cplusplus
extern "C" {
#endif

#if CONFIG_MODULE_ARM_NPU_ENABLED

//****************************** Include files *********************************

#include <stdint.h>

// UC macros and defines
#define IMAGE_FRAME_WIDTH_HD			1920
#define IMAGE_FRAME_HEIGHT_HD			1080

#if CONFIG_SENSOR_K351_SERIAL
#define IMAGE_FRAME_WIDTH				  500
#define IMAGE_FRAME_HEIGHT				500
#define RAW_FRAME_WIDTH					  500
#define RAW_FRAME_HEIGHT				  500
#else
#define IMAGE_FRAME_WIDTH				  480
#define IMAGE_FRAME_HEIGHT				270
#define RAW_FRAME_WIDTH					  480
#define RAW_FRAME_HEIGHT				  270
#endif
#define MODEL_INPUT_WIDTH				  512
#define MODEL_INPUT_HEIGHT			  384
#define IMAGE_FRAME_SIZE_HD			  (IMAGE_FRAME_WIDTH_HD * IMAGE_FRAME_HEIGHT_HD)
#define IMAGE_FRAME_SIZE				  (IMAGE_FRAME_WIDTH * IMAGE_FRAME_HEIGHT)


//*************************** Function Declarations ****************************

#define TENSOR_MAX_DIMENSION	4

typedef struct
{
  float scale;
  int8_t offset;
  int8_t dim_len;
  int32_t dim[TENSOR_MAX_DIMENSION];
} st_tens_params;


void infer_setup(void);
void infer_run(int8_t *model_input, void *argument);


#endif //CONFIG_MODULE_ARM_NPU_ENABLED

#ifdef __cplusplus
}
#endif
#endif /* __INFER_H__ */

