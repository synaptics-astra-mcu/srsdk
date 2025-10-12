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


#ifndef _IMGL_SRC_CONFIG_H
#define _IMGL_SRC_CONFIG_H

#include <stdint.h>
#include "imgproc_wrapper.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef struct mipi_proc_sense_config {

    // sense width height
    int sense_width;
    int sense_height;
    int fmt;
    int timing;
    int virt_ch;
    int lanes;
    int dphy_freq;
    int interface;
    int auto_flush;
    

    int single_shot_enable;

    // image proc width / height
    int proc_width;
    int proc_height;
    image_proc_data_path_t proc_data_path;

    int window_en;
    int frame_drop_ratio;
    int win_start_h;
    int win_start_v;

    double imgres_scale_factor;
	int imgres_oprn ;
	int imgres_crop_x_st;
	int imgres_crop_x_end ;
	int imgres_crop_y_st ;
	int imgres_crop_y_end ;
	int imgres_path ;

} mipi_proc_sense_config_t;

#ifdef __cplusplus
}
#endif

#endif



