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

/// @file imgproc.h

#ifndef __IMG_PROC_MODULE_H__
#define __IMG_PROC_MODULE_H__
#include "errors.h"

#define IMGP_MAX_PL IMGP_SRC_MAX
#define IS_FMT_RAW(fmt) ( ((fmt >= FMT_BAYER8) && (fmt <= FMT_BAYER16)) || (fmt == FMT_GRAYSCALE) )

typedef void* IMGP_HANDLE;
typedef void* IMGP_PIPE_HANDLE;

typedef enum IMGP_CAPTURE_TYPE_e
{
    CONTINUOUS_CAPTURE_SW,
    SINGLE_CAPTURE_HW,
    SINGLE_CAPTURE_SW,
    NTH_CAPTURE_HW,
    NTH_CAPTURE_SW,
} IMGP_CAPTURE_TYPE_t;

typedef enum IMGP_COLOR_FMT_e {
    FMT_BAYER8 = 0,
    FMT_BAYER10,
    FMT_BAYER12,
    FMT_BAYER14,
    FMT_BAYER16,
    FMT_RGB565,
    FMT_RGB888,
    FMT_UYVY8,
    FMT_UYVY10,
    FMT_YUYV8,
    FMT_YUYV10,
    FMT_GRAYSCALE
}IMGP_COLOR_FMT_t;

/**
 * Element Id for source element
 * Only one element can be provided as source for a pipeline
 */
typedef enum IMGP_SRC_TYPE_e
{
    IMGP_SRC_MIN = 0,
    IMGP_SRC_CSI_RX1 = IMGP_SRC_MIN,
    IMGP_SRC_CSI_RX2,
    IMGP_SRC_DHUB,
    IMGP_SRC_MAX
} IMGP_SRC_TYPE_t;

/**
 * Element Id for ImageRes Sink
 * Multiple elements can be provided as sink
 */
typedef enum IMGRES_DHUB_SINK_TYPE_e
{
   IMGRES_DHUB = 0x00000001,
   IMGRES_LPS = 0x00000002,
}IMGRES_DHUB_SINK_TYPE_t;

/**
 * Element Id for sink element
 * Multiple element can be provided as sink for a pipeline
 */
typedef enum IMGP_SINK_TYPE_e
{
    IMGP_SINK_MIN = 0x00000001,
    IMGP_SINK_DHUB = IMGP_SINK_MIN,
    IMGP_SINK_DEV = IMGP_SINK_DHUB << 1,
    IMGP_SINK_IMGRES = IMGP_SINK_DEV << 1,
    IMGP_SINK_LPSENSE = IMGP_SINK_IMGRES << 1,
    IMGP_SINK_MAX = IMGP_SINK_LPSENSE << 1,
} IMGP_SINK_TYPE_t;

/**
 * Structure for holding CSI parameters
 */
typedef struct IMGP_SRC_CONFIG_s {
    int  width;
    int height;
    int fmt;
    union {
        struct Csi {
            int timing;
            int virt_ch;
            int lanes;
            int dphy_freq;
            int interface;
        } csi;
        struct Dhub {
            int num_of_frames;
            int fps;
        } dhub;
    };
} IMGP_SRC_CONFIG_t;

/**
 * Structure for holding Image proc parameters
 */
typedef struct IMGP_CONFIG_s {
    int skip_frame_num;
    int capture_frame_interval; /// for Nth frame capture mode - value of N
    IMGP_CAPTURE_TYPE_t capture_frame_mode;
    int hblank;
    // Parameters related to ImageRes config
    int scale;
    int imgres_oprn; // subsampling / binning
    int crop_x_st;
    int crop_x_end;
    int crop_y_st;
    int crop_y_end;
    int imgres_paths; // enabled o/p paths - Dhub, LPS
} IMGP_CONFIG_t;

typedef enum IMGP_EVENT_CODE_s
{
    EVENT_EXIT, /// exit event triggered by any failure in pipeline
    EVENT_PIPELINE_ERROR, /// any error which need reset of pipeline or user notification
    EVENT_CODE_BUFFER_EMPTY, /// empty buffer
    EVENT_CODE_BUFFER_WIP, /// frame write in progress
    EVENT_CODE_BUFFER_FULL, /// completed buffer event
    EVENT_CODE_RELEASE_BUFFER, /// release buffer event
}IMGP_EVENT_CODE_t;

typedef struct IMGP_EVENT_PAYLOAD_s
{
    IMGP_SINK_TYPE_t sink;
    IMGP_PIPE_HANDLE handle;
    union {
         void *frame;
         int err_num;
    };
}IMGP_EVENT_PAYLOAD_t;

typedef struct IMPG_EVENT_s
{
    IMGP_EVENT_CODE_t code;
    IMGP_EVENT_PAYLOAD_t payload;
}IMGP_EVENT_t;

typedef struct FRAME_BUF_s
{
    void *phy_addr;
} FRAME_BUF_t;

/**
 * Function callback prototype
 */
typedef void (*IMGP_EventCallback) (IMGP_EVENT_t event, void* cbContext);

// ethan
RESULT IMGP_RegisterForEventCallback(IMGP_HANDLE handle, IMGP_EventCallback callback,void* cbContext);

#endif
