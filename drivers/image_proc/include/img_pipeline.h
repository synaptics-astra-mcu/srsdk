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

#ifndef __IMG_PROC_PRIV_MODULE_H__
#define __IMG_PROC_PRIV_MODULE_H__

#include "imageProcDhub.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_bcmbuf_queue.h"
#include "imgproc_frmq.h"


// TODO: ethan remove
#include "imgproc.h"



#define SINK_DHUB   0
#define SINK_DEV    1
#define SINK_IMGRES 2
#define SINK_LPSENSE 3
#define MAX_PL_SINK 4
#define ENABLE_CHANNEL_INTR

typedef enum IMGP_PIPELINES_e
{
    IMGP_PIPELINE_INVALID = 0,
    IMGP_DHUB_TO_DV,
    IMGP_CSI2HOST_TO_DV,
    IMGP_CSI2HOST_TO_DH,
    IMGP_CSI2IMGRES_TO_DH_LPSENSE,
    IMGP_CSI2HOST_TO_LPSENSE,

    MAX_PIPELINE
} IMGP_PIPELINES_t;

typedef enum IMGP_PIPELINE_STATE_e
{
    IMGP_PIPELINE_STATE_INVALID = 0,
    IMGP_PIPELINE_STATE_INIT,
    IMGP_PIPELINE_STATE_RUNNING,
    IMGP_PIPELINE_STATE_STREAMING,
    IMGP_PIPELINE_STATE_SUSPEND,
    MAX_PIPELINE_STATE
} IMGP_PIPELINE_STATE_t;
typedef struct IMG_PL_ELEMENTS_s
{
    uint32_t id;
    void *handle;
} IMGP_PL_ELEMENTS_t;


/**
 * Structure for pipeline parameters
 * Possible pipelines - with parallel existence
 * CSIRx1 -> Dhub + Dev
 * CSIRx2 -> Dhub + Dev
 * Dhub -> Dev
 */
typedef struct IMG_PL_CROP_WINDOW_s
{
    uint32_t x_st;
    uint32_t x_end;
    uint32_t y_st;
    uint32_t y_end;
    uint32_t scale;
    uint32_t imgres_oprn;
    uint8_t imgres_paths;
} IMG_PL_CROP_WINDOW_t;

/**
 * Structure for pipeline parameters
 * Possible pipelines - with parallel existance
 * CSIRx1 -> Dhub + Dev
 * CSIRx2 -> Dhub + Dev
 * Dhub -> Dev
 */
typedef struct IMG_PL_CTX_s
{
    // IP variables
    uint32_t hres;
    uint32_t vres;
    uint32_t src_fmt;
    IMG_PL_CROP_WINDOW_t crop;
    uint32_t stride_len;
    uint8_t capture_mode;
    uint32_t capture_frame_interval;
    uint32_t skip_frame_num;
    uint32_t dev_hblank; // dev & dhub can exist together
    uint32_t dev_vblank; // dev & dhub can exist together
    uint8_t bcm_q_upd_on;
    IMGP_BCMBUF_QUEUE bcmbuf_q[MAX_PL_SINK];
    IMGP_BCMBUF_ITEM *p_curr_bcmq[MAX_PL_SINK];
    IMGP_FRMQ frmq;
    void *curr_frame;
    void *next_frame;
    IMGP_PIPELINE_STATE_t state;
    int32_t exit_count;
    uint32_t prgmd_sink;
    uint32_t is_frame_available;

#ifdef ENABLE_CHANNEL_INTR
    uint32_t frameCount[3]; //[0]h2dh,[1]h2dv, [2]imgres
    uint8_t triggerCapture;
    uint8_t triggerCount;
#endif
#ifdef OVFLOW_DEBUG
    uint32_t imgResOvflow[2];
#endif
    // Pipeline Elements
    uint32_t pipe_base_addr;
    IMGP_PL_ELEMENTS_t src;
    IMGP_PL_ELEMENTS_t sink[MAX_PL_SINK];

    //To keep IMG_PROC pointer in Cb
    void *parent;
} IMG_PL_CTX_t;

#endif
