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

#ifndef _IMGP_COMMON_H_
#define _IMGP_COMMON_H_

/* maximum number of IMGP objects */
#ifdef MAX_NUM_OBJECTS
#error "duplicated MACRO definition of MAX_NUM_OBJECTS."
#else
#define MAX_NUM_OBJECTS  1
#endif

/* maximum number of integer parameters of callback functions */
#ifdef MAX_NUM_PARAMS
#error "duplicated MACRO definition of MAX_NUM_PARAMS."
#else
#define MAX_NUM_PARAMS    10
#endif

/* maximum number of frames in frame buffer queue */
#ifdef MAX_NUM_FRAMES
#error "duplicated MACRO definition of MAX_NUM_FRAMES"
#else
#define MAX_NUM_FRAMES    20
#endif

/* maximum number of commands in command queue */
#ifdef MAX_NUM_CMDS
#error "duplicated MACRO definition of MAX_NUM_CMDS"
#else
#define MAX_NUM_CMDS      500
#endif

/* maximum number of events */
#ifdef MAX_NUM_EVENTS
#error "duplicated MACRO definition of MAX_NUM_EVENTS"
#else
#define MAX_NUM_EVENTS    32
#endif

/* BCM buffer size */
#ifdef BCM_BUFFER_SIZE
#error "duplicated MACRO definition of BCM_BUFFER_SIZE"
#else
/* DV1_BCM_BUFFER_SIZE + DV2_BCM_BUFFER_SIZE + DV3_BCM_BUFFER_SIZE = BCM_BUFFER_SIZE */
#define BCM_BUFFER_SIZE       0x600
#define DV1_BCM_BUFFER_SIZE   0x200
#define DV2_BCM_BUFFER_SIZE   0x200
#define DV3_BCM_BUFFER_SIZE   0x200
#define VDE_BCM_BUFFER_SIZE   	0x800
#endif

/* 3D De-interlacer field buffer size */
#ifdef DEINT_BUFFER_SIZE
#error "duplicated MACRO definition of DEINT_BUFFER_SIZE"
#else
//#define DEINT_BUFFER_SIZE   (1920*1082*26*3/16) // 3 1080I field (26-bit per pixel)
//#define DEINT_BUFFER_SIZE   (1920*1081*26*2/8) // 2 1080P frame (26-bit per pixel)
#define DEINT_BUFFER_SIZE   (1920*1081*26*3/8) // 6 1080I frame (26-bit per pixel)
#endif

/* CC data queue size */
#ifdef CC_DATA_QUEUE_SIZE
#error "duplicated MACRO definition of CC_DATA_QUEUE_SIZE"
#else
#define CC_DATA_QUEUE_SIZE   (100)
#endif

/* WSS data queue size */
#ifdef WSS_DATA_QUEUE_SIZE
#error "duplicated MACRO definition of WSS_DATA_QUEUE_SIZE"
#else
#define WSS_DATA_QUEUE_SIZE   (10)
#endif

/* CGMS data queue size */
#ifdef CGMS_DATA_QUEUE_SIZE
#error "duplicated MACRO definition of CGMS_DATA_QUEUE_SIZE"
#else
#define CGMS_DATA_QUEUE_SIZE   (10)
#endif

/* TT data length per frame */
#ifdef TT_DATA_LEN_PER_FRAME
#error "duplicated MACRO definition of TT_DATA_LEN_PER_FRAME"
#else
#define TT_DATA_LEN_PER_FRAME   (40 * 4)
#endif

/* TT data queue size */
#ifdef TT_DATA_QUEUE_SIZE
#error "duplicated MACRO definition of TT_DATA_QUEUE_SIZE"
#else
#define TT_DATA_QUEUE_SIZE   (TT_DATA_LEN_PER_FRAME * 10)
#endif

/* DMA command buffer size */
#ifdef DMA_CMD_BUFFER_SIZE
#error "duplicated MACRO definition of DMA_CMD_BUFFER_SIZE"
#else
#define DMA_CMD_BUFFER_SIZE   (100 * 8)
#endif

#ifndef DOLBY_HDMI_MDS_SIZE
#define DOLBY_HDMI_MDS_SIZE          0x1400 // 4.3K size DM_Metadata_SZ/(packet body size) * packet size = 4K * 128/120
#endif

#ifndef DOLBY_CVM_LUT_SIZE
#define DOLBY_CVM_LUT_SIZE           0x1000 // 4K size
#define DOLBY_CVM_TmLUTI_OFFSET      0x0000
#define DOLBY_CVM_SmLUTI_OFFSET      0x0100
#define DOLBY_CVM_TmLUTS_OFFSET      0x0200
#define DOLBY_CVM_SmLUTS_OFFSET      0x0300
#define DOLBY_G2L_LUT_SIZE           0x400 // 1K size
#endif
/* Hardware interface constants */

/* Register width in Berlin is 32 bits */
typedef unsigned int REG_WIDTH;
#define SIZE_OF_REG     sizeof(REG_WIDTH)

// Packed structure and packed array attributes
#ifndef PACKED_STRUCT
    #ifdef __LINUX__
        #define PACKED_STRUCT __attribute__((packed))
        #define PACKED_ARRAY  __attribute__((aligned(1)))
    #else
        #define PACKED_STRUCT
        #define PACKED_ARRAY
    #endif
#endif

// IMGP debug handling
#ifdef IMGP_DEBUG
#define DbgEnterFunction(para)  DBGPRINTF(para);
#define DbgExitFunction(para)   DBGPRINTF(para);
#define DbgAssert(para)         ASSERT (para)
#define assert_static(cond)
#else
#define DbgEnterFunction(para)
#define DbgExitFunction(para)
#define DbgAssert(para)
#define assert_static(cond)
#endif

#ifdef AARCH64
#define MV_OSAL_dataMemBarrier() __asm__ __volatile__ (    \
            "DMB  sy"           "\n\t"                     \
            )
#else
#define MV_OSAL_dataMemBarrier() __asm__ __volatile__ (    \
            "DMB"           "\n\t"                         \
            )
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* callback function type definition */
typedef int (*FUNCPTR)(void *, void *);
#ifdef __cplusplus
}
#endif

#endif
