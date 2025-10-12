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

/// @file imgproc_bcmbuf_prv.h
#ifndef _BCMBUF_PRV_H_
#define _BCMBUF_PRV_H_

#include "OSAL_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IMGP_BCM_SCHED_TRIG_IMGP_INTR=0x00,
    IMGP_BCM_SCHED_TRIG_MI_INTR,
    IMGP_BCM_SCHED_TRIG_MIPI0_INTR,
    IMGP_BCM_SCHED_TRIG_MIPI1_INTR,
    IMGP_BCM_SCHED_TRIG_FDET_INTR0,
    IMGP_BCM_SCHED_TRIG_FDET_INTR1,
    IMGP_BCM_SCHED_TRIG_SCLDN_INTR0,
    IMGP_BCM_SCHED_TRIG_SCLDN_INTR1,
    IMGP_BCM_SCHED_TRIG_SCLDN_INTR2,
    IMGP_BCM_SCHED_TRIG_DWP_INTR,
    IMGP_BCM_SCHED_TRIG_ROT_INTR,
    IMGP_BCM_SCHED_TRIG_TILE_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH10_INTR, //0x0C
    IMGP_BCM_SCHED_TRIG_TSB_CH11_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH12_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH13_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH14_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH15_INTR,
    IMGP_BCM_SCHED_TRIG_TSB_CH16_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH10_INTR, //0x13
    IMGP_BCM_SCHED_TRIG_FWR_CH11_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH12_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH13_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH14_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH15_INTR,
    IMGP_BCM_SCHED_TRIG_FWR_CH16_INTR, //0x1E
    IMGP_BCM_SCHED_TRIG_RESERVED_INTR, //0x1F
} ENUM_IMGP_BCM_SCHED_TRIG_EVENT;


#ifdef __cplusplus
}
#endif

#endif

