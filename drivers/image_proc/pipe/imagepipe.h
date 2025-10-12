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

/// @file imagepipe.h

#ifndef __IMAGE_PIPELINE_MODULE_H__
#define __IMAGE_PIPELINE_MODULE_H__

#include "errors.h"
#include "imageProcDhub.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_bcmbuf_queue.h"

#define MAX_CSI_HOST 2

#define SECURE_REG_BASE 1

#ifdef SECURE_REG_BASE
#define IMG_PIPE_REG_BASE MEMMAP_IMG_PIPE_BASE_ADDRESS
#define IMG_GBL_REG_BASE MEMMAP_IMG_GBL_BASE_ADDRESS
#else
#define IMG_PIPE_REG_BASE (MEMMAP_IMG_PIPE_BASE_ADDRESS - 0x10000000)
#define IMG_GBL_REG_BASE  (MEMMAP_IMG_GBL_BASE_ADDRESS - 0x10000000)
#endif

#define DHUB_CHANNEL uint32_t //SIE_imageProcDhubChMap
#define DHUB_CHNL_1R imageProcDhubChMap_imageProc64b_imageProc_R
#define DHUB_CHNL_3W imageProcDhubChMap_imageProc64b_imageProc_W0
#define DHUB_CHNL_5W imageProcDhubChMap_imageProc64b_imageProc_W1
#define DHUB_CHNL_7W imageProcDhubChMap_imageProc64b_imageRes_W
#define CHNL2_BURST_SZ       8
#define DMA_CMD_BUFFER_SIZE (100 * 8)
#define BCM_BUFFER_LEN      2

#define TG_BYPASS 0

typedef enum IMGRES_OPRN_MODE_e {
    IMGRES_OPRN_MIN,
    IMGRES_OPRN_SUBSAMPLE = IMGRES_OPRN_MIN,
    IMGRES_OPRN_BINNING,
    IMGRES_OPRN_MAX
}IMGRES_OPRN_MODE_t;

void IMGP_PIPE_csi_dev_ctlr_reset();
void IMGP_PIPE_imageres_reset();

#endif
