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

////////////////////////////////////////////////////////////////////////////////
//! \file osal_shm.c
//!
//! \brief This file implement the ION based new AMP SHM functions.
//!
//! Purpose: Provide ION based AMP SHM funtions.
//!
//!
//!     Version    Date                     Author
//!     V 1.00,    Oct. 15 2013,            Justin Wu.
//!
//! Note:
////////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdio.h>
//#include <fcntl.h>
#include <errno.h>
//#include <sys/types.h>
//#include <sys/stat.h>
#include "osal_shm.h"
//#include "diag_cpu.h"
//#include "diag_misc.h"
#include "cache.h"
#include <assert.h>
#include "dev_common.h"

#define MAX_CHACHE_ITEM 32

/**
 * Static allocation for queues
 */
struct mem_str {
    unsigned int start;
    unsigned int size;
    unsigned int end;
    char isFree;
};

typedef struct st_shm_alloc{
	UINT32 		uiSize;
	UINT32 		uiAlign;
	SHM_HANDLE *phShm;
	UINT8		isFree;
}t_shm_alloc;

#if defined(__ARMCC_VERSION)
SHM_HANDLE mem_80_1[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_2[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_3[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_4[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_80_5[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_6[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_7[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_80_8[80>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#endif



SHM_HANDLE mem_88_1[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_2[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_3[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_4[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_5[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_6[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_7[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_8[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_88_9[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_10[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_11[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_12[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_13[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_14[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_15[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_88_16[88>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#endif


SHM_HANDLE mem_40_1[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_2[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_3[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_4[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_5[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_6[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_7[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_8[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_40_9[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_10[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_11[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_12[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_13[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_14[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_15[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
SHM_HANDLE mem_40_16[40>>2] __attribute__ ((section("osal_mem_zone"),aligned (1024)));
#endif

SHM_HANDLE mem_1536_1[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_2[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_3[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_4[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_5[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_6[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_7[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_8[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_9[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_10[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_11[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_12[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_13[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_14[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_15[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_16[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_1536_17[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_18[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_19[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_20[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_21[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_22[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_23[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_24[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_25[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_26[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_27[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_28[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_29[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_30[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_31[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_1536_32[1536>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
#endif

SHM_HANDLE mem_800_1[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_2[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_3[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_4[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_5[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_6[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_7[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_8[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_9[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_10[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_11[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_12[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_13[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_14[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_15[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_16[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_800_17[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_18[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_19[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_20[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_21[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_22[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_23[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_24[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_25[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_26[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_27[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_28[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_29[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_30[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_31[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
SHM_HANDLE mem_800_32[800>>2] __attribute__ ((section("osal_mem_zone"),aligned (32)));
#endif
#else //#if defined(__ARMCC_VERSION)
SHM_HANDLE mem_80_1[80>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_80_2[80>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_80_3[80>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_80_4[80>>2] NON_CACHED_ATTRIBUTE_1024;
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_80_5[80>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_80_6[80>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_80_8[80>>2] NON_CACHED_ATTRIBUTE_1024;
#endif

SHM_HANDLE mem_88_1[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_2[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_3[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_4[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_5[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_6[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_7[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_8[88>>2] NON_CACHED_ATTRIBUTE_1024;
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_88_9[88>>2]  NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_10[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_11[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_12[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_13[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_14[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_15[88>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_88_16[88>>2] NON_CACHED_ATTRIBUTE_1024;
#endif


SHM_HANDLE mem_40_1[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_2[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_3[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_4[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_5[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_6[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_7[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_8[40>>2] NON_CACHED_ATTRIBUTE_1024;
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_40_9[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_10[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_11[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_12[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_13[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_14[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_15[40>>2] NON_CACHED_ATTRIBUTE_1024;
SHM_HANDLE mem_40_16[40>>2] NON_CACHED_ATTRIBUTE_1024;
#endif

SHM_HANDLE mem_1536_1[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_2[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_3[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_4[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_5[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_6[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_7[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_8[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_9[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_10[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_11[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_12[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_13[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_14[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_15[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_16[1536>>2] NON_CACHED_ATTRIBUTE_32;
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_1536_17[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_18[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_19[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_20[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_21[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_22[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_23[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_24[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_25[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_26[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_27[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_28[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_29[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_30[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_31[1536>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_1536_32[1536>>2] NON_CACHED_ATTRIBUTE_32;
#endif

SHM_HANDLE mem_800_1[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_2[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_3[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_4[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_5[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_6[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_7[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_8[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_9[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_10[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_11[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_12[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_13[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_14[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_15[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_16[800>>2] NON_CACHED_ATTRIBUTE_32;
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
SHM_HANDLE mem_800_17[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_18[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_19[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_20[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_21[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_22[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_23[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_24[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_25[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_26[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_27[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_28[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_29[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_30[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_31[800>>2] NON_CACHED_ATTRIBUTE_32;
SHM_HANDLE mem_800_32[800>>2] NON_CACHED_ATTRIBUTE_32;
#endif
#endif //#if defined(__ARMCC_VERSION)

static t_shm_alloc shm_static_allocation[] ={

		{80, 1024, mem_80_1, 1},
		{80, 1024, mem_80_2, 1},
		{80, 1024, mem_80_3, 1},
		{80, 1024, mem_80_4, 1},
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
		{80, 1024, mem_80_5, 1},
		{80, 1024, mem_80_6, 1},
		{80, 1024, mem_80_7, 1},
		{80, 1024, mem_80_8, 1},
#endif


		{88, 1024, mem_88_1, 1},
		{88, 1024, mem_88_2, 1},
		{88, 1024, mem_88_3, 1},
		{88, 1024, mem_88_4, 1},
		{88, 1024, mem_88_5, 1},
		{88, 1024, mem_88_6, 1},
		{88, 1024, mem_88_7, 1},
		{88, 1024, mem_88_8, 1},
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
		{88, 1024, mem_88_9, 1},
		{88, 1024, mem_88_10, 1},
		{88, 1024, mem_88_11, 1},
		{88, 1024, mem_88_12, 1},
		{88, 1024, mem_88_13, 1},
		{88, 1024, mem_88_14, 1},
		{88, 1024, mem_88_15, 1},
		{88, 1024, mem_88_16, 1},
#endif


		{40, 1024, mem_40_1, 1},
		{40, 1024, mem_40_2, 1},
		{40, 1024, mem_40_3, 1},
		{40, 1024, mem_40_4, 1},
		{40, 1024, mem_40_5, 1},
		{40, 1024, mem_40_6, 1},
		{40, 1024, mem_40_7, 1},
		{40, 1024, mem_40_8, 1},
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
		{40, 1024, mem_40_9, 1},
		{40, 1024, mem_40_10, 1},
		{40, 1024, mem_40_11, 1},
		{40, 1024, mem_40_12, 1},
		{40, 1024, mem_40_13, 1},
		{40, 1024, mem_40_14, 1},
		{40, 1024, mem_40_15, 1},
		{40, 1024, mem_40_16, 1},
#endif


		{1536, 32, mem_1536_1, 1},
		{1536, 32, mem_1536_2, 1},
		{1536, 32, mem_1536_3, 1},
		{1536, 32, mem_1536_4, 1},
		{1536, 32, mem_1536_5, 1},
		{1536, 32, mem_1536_6, 1},
		{1536, 32, mem_1536_7, 1},
		{1536, 32, mem_1536_8, 1},
		{1536, 32, mem_1536_9, 1},
		{1536, 32, mem_1536_10, 1},
		{1536, 32, mem_1536_11, 1},
		{1536, 32, mem_1536_12, 1},
		{1536, 32, mem_1536_13, 1},
		{1536, 32, mem_1536_14, 1},
		{1536, 32, mem_1536_15, 1},
		{1536, 32, mem_1536_16, 1},
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
		{1536, 32, mem_1536_17, 1},
		{1536, 32, mem_1536_18, 1},
		{1536, 32, mem_1536_19, 1},
		{1536, 32, mem_1536_20, 1},
		{1536, 32, mem_1536_21, 1},
		{1536, 32, mem_1536_22, 1},
		{1536, 32, mem_1536_23, 1},
		{1536, 32, mem_1536_24, 1},
		{1536, 32, mem_1536_25, 1},
		{1536, 32, mem_1536_26, 1},
		{1536, 32, mem_1536_27, 1},
		{1536, 32, mem_1536_28, 1},
		{1536, 32, mem_1536_29, 1},
		{1536, 32, mem_1536_30, 1},
		{1536, 32, mem_1536_31, 1},
		{1536, 32, mem_1536_32, 1},
#endif

		{800, 32, mem_800_1, 1},
		{800, 32, mem_800_2, 1},
		{800, 32, mem_800_3, 1},
		{800, 32, mem_800_4, 1},
		{800, 32, mem_800_5, 1},
		{800, 32, mem_800_6, 1},
		{800, 32, mem_800_7, 1},
		{800, 32, mem_800_8, 1},
		{800, 32, mem_800_9, 1},
		{800, 32, mem_800_10, 1},
		{800, 32, mem_800_11, 1},
		{800, 32, mem_800_12, 1},
		{800, 32, mem_800_13, 1},
		{800, 32, mem_800_14, 1},
		{800, 32, mem_800_15, 1},
		{800, 32, mem_800_16, 1},
#if CONFIG_MODULE_HDR_DUAL_CSI_ENABLED
		{800, 32, mem_800_17, 1},
		{800, 32, mem_800_18, 1},
		{800, 32, mem_800_19, 1},
		{800, 32, mem_800_20, 1},
		{800, 32, mem_800_21, 1},
		{800, 32, mem_800_22, 1},
		{800, 32, mem_800_23, 1},
		{800, 32, mem_800_24, 1},
		{800, 32, mem_800_25, 1},
		{800, 32, mem_800_26, 1},
		{800, 32, mem_800_27, 1},
		{800, 32, mem_800_28, 1},
		{800, 32, mem_800_29, 1},
		{800, 32, mem_800_30, 1},
		{800, 32, mem_800_31, 1},
		{800, 32, mem_800_32, 1},
#endif
};

HRESULT SHM_Initialize(int isServer, int bEnableDebug)
{
    return SUCCESS;
}

HRESULT SHM_Allocate(SHM_TYPE eMemType, UINT32 uiSize, UINT32 uiAlign,
                         SHM_HANDLE *phShm)
{
    UINT8  arr_size = sizeof(shm_static_allocation) / sizeof(t_shm_alloc);

    *phShm = NULL;
    for(int inx=0; inx<arr_size; inx++)
    {
    	if(shm_static_allocation[inx].uiSize == uiSize &&
    	   shm_static_allocation[inx].uiAlign == uiAlign &&
    		shm_static_allocation[inx].isFree == 1 )
    	{
    		//printf("Found allocation  uiSize<%d>  Align<%d>\n",uiSize,uiAlign );
    		shm_static_allocation[inx].isFree = 0 ;
    		*phShm = (SHM_HANDLE)shm_static_allocation[inx].phShm;
    		break;
    	}
    }

    if(*phShm == NULL)
    {
    	assert(0);
    	return ERR_NOMEM;
    }
    else
        return SUCCESS;
}

HRESULT SHM_Release(SHM_HANDLE hShm)
{
	HRESULT result = ERR_NOMEM;
	UINT8  arr_size = sizeof(shm_static_allocation) / sizeof(t_shm_alloc);

	for(int inx=0; inx<arr_size; inx++)
	{
		if(shm_static_allocation[inx].phShm == (SHM_HANDLE *)hShm)
		{
			shm_static_allocation[inx].isFree = 1 ;
			result = SUCCESS;
			//printf("SHM_Release  hShm<%x> \n",hShm );
			break;
		}
	}
    return result;
}

HRESULT SHM_Ref(SHM_HANDLE hShm, void **pAddress)
{
    return SUCCESS;
}

HRESULT SHM_Unref(SHM_HANDLE hShm)
{
    return SUCCESS;
}

HRESULT SHM_GetStatus(SHM_HANDLE hShm, BOOL *pValid,
    SHM_TYPE *pType, UINT32 *pRefCnt)
{
    *pType = 0;
    return SUCCESS;
}

HRESULT SHM_CleanCache(SHM_HANDLE hShm, UINT32 uiOffset, UINT32 uiSize)
{
	uint32_t p = (uint32_t)hShm + uiOffset;
	cache_clean_addr((void *)p, uiSize);
    return SUCCESS;
}

HRESULT SHM_InvalidateCache(SHM_HANDLE hShm, UINT32 uiOffset,
                                UINT32 uiSize)
{
	uint32_t p = (uint32_t)hShm + uiOffset;
	cache_invalidate_addr(CACHE_TYPE_DATA, (void *)p, uiSize);
    return SUCCESS;
}

HRESULT SHM_GetVirtualAddress(SHM_HANDLE hShm, UINT32 uiOffset,
                                  void **pVirtAddr)
{
    UCHAR* p = (UCHAR*)hShm;
    *pVirtAddr = (p+uiOffset);
    return SUCCESS;
}

HRESULT SHM_GetPhysicalAddress(SHM_HANDLE hShm, UINT32 uiOffset,
                                   void **pPhyAddr)
{
    UCHAR* p = (UCHAR*)hShm;
    *pPhyAddr = (p+uiOffset);
    return SUCCESS;
}
