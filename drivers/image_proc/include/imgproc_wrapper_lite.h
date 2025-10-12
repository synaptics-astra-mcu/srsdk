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

#ifndef COMMON_COMPONENTS_DRIVERS_IMAGE_PROC_INCLUDE_IMGPROC_WRAPPER_LITE_H_
#define COMMON_COMPONENTS_DRIVERS_IMAGE_PROC_INCLUDE_IMGPROC_WRAPPER_LITE_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
/**
 * Structure for holding CSI0 parameters in M4
 */
typedef struct IMGL_SRC_CONFIG_s {
    int width;
    int height;
    int fmt;
    int timing;
    int virt_ch;
    int lanes;
    int dphy_freq;
    int interface;
    int auto_flush;

    int single_shot_enable;
    int frame_width;
    int frame_height;

    int window_en;
    int frame_drop_ratio;
    int win_start_h;
    int win_start_v;

} IMGL_SRC_CONFIG_t;

uint32_t imgproc_lite_init(void);
uint32_t imgproc_lite_deinit(void);
uint32_t imgproc_lite_configure(IMGL_SRC_CONFIG_t *pSrcCfg);
uint32_t imgproc_lite_start(void);
uint32_t imgproc_lite_stop(void);
uint32_t imgproc_lite_status(void);

#endif /* COMMON_COMPONENTS_DRIVERS_IMAGE_PROC_INCLUDE_IMGPROC_WRAPPER_LITE_H_ */
