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

#ifndef _IMGP_MODULE_H_
#define _IMGP_MODULE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "imgproc_errorno.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_api_dhub.h"
#include "imgproc_shm.h"

#define IMGP_DBG_PRINT_ENABLE
#ifdef IMGP_DBG_PRINT_ENABLE
#define IMGP_DBG_PRINT(...)       printf(__VA_ARGS__)
#else
#define IMGP_DBG_PRINT(...)
#endif

#ifndef BCM_ENABLE
#define DISABLE_BCM_ENGINE
#endif

#ifdef DISABLE_BCM_ENGINE
#define START_1DDMA(dhubID, dmaID, start_addr, size, cfgQ, ptr) \
    dhub_channel_big_write_cmd(&(((HDL_dhub2d *)dhubID)->dhub), dmaID, (INT)start_addr, size, 0, 0, 0, 1, NULL, NULL)
#define CLEAR_1DDMA(dhubID, dmaID, bcmbuf) \
    do{ \
    }while(0)
#else
#define START_1DDMA(dhubID, dmaID, start_addr, size, cfgQ, ptr) \
    dhub_channel_big_write_cmd(&(((HDL_dhub2d *)dhubID)->dhub), dmaID, (INT)start_addr, size, 0, 0, 0, 1, cfgQ, ptr)
#define CLEAR_1DDMA(dhubID, dmaID, bcmbuf) \
    do{ \
    dhub_channel_clear_seq(dhubID, dmaID, bcmbuf); \
    }while(0)
#endif

#ifdef DISABLE_BCM_ENGINE
#define START_2DDMA(dhubID, dmaID, start_addr, stride, width, height, cfgQ) \
    dhub2d_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, stride, width, height, 1, 0, 0, 0, 1, 1, NULL)
#define CLEAR_2DDMA(dhubID, dmaID, bcmbuf) \
    do{ \
        dhub2d_channel_clear_seq(dhubID, dmaID); \
        dhub2d_channel_start_seq(dhubID, dmaID); \
    }while(0)
#else
#define START_2DDMA(dhubID, dmaID, start_addr, stride, width, height, cfgQ) \
    dhub2d_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, stride, width, height, 1, 0, 0, 0, 1, 1, cfgQ)
#define CLEAR_2DDMA(dhubID, dmaID, bcmbuf) \
    do{ \
        dhub2d_channel_clear_seq(dhubID, dmaID); \
        dhub2d_channel_start_seq(dhubID, dmaID); \
        dhub2d_channel_clear_seq_bcm(dhubID, dmaID, bcmbuf); \
    }while(0)
#endif

#ifdef DISABLE_BCM_ENGINE
#define START_2NDDMA(dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, cfgQ) \
    dhub2nd_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, 0, 0, 0, 1, NULL)
#define START_2NDDMA_MTRR(dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, chkSemId, updSemId, cfgQ) \
    dhub2nd_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, chkSemId, updSemId, 0, 1, NULL)
#define CLEAR_2NDDMA(dhubID, dmaID, bcmbuf) \
    do{ \
        dhub2nd_channel_clear_seq(dhubID, dmaID); \
        dhub2nd_channel_start_seq(dhubID, dmaID); \
    }while(0)
#else
#define START_2NDDMA(dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, cfgQ) \
    dhub2nd_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, 0, 0, 0, 1, cfgQ)
#define START_2NDDMA_MTRR(dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, chkSemId, updSemId, cfgQ) \
    dhub2nd_channel_cfg((HDL_dhub2d *)dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, chkSemId, updSemId, 0, 1, cfgQ)
#if 1
#define CLEAR_2NDDMA(dhubID, dmaID, bcmbuf) \
    do{ \
        dhub2nd_channel_clear_seq(dhubID, dmaID); \
        dhub2nd_channel_start_seq(dhubID, dmaID); \
        dhub2nd_channel_clear_seq_bcm(dhubID, dmaID, bcmbuf); \
    }while(0)
#else
#define CLEAR_2NDDMA(dhubID, dmaID, bcmbuf) \
    do{ \
    }while(0)
#endif
#endif

#define IMGP_SHM8_MALLOC(x, y, z)    IMGP_SHM_MALLOC(x, y, 8, z)
#define IMGP_SHM32_MALLOC(x, y, z)  IMGP_SHM_MALLOC(x, y, 32, z)
#define IMGP_SHM64_MALLOC(x, y, z)  IMGP_SHM_MALLOC(x, y, 64, z)
#define IMGP_SHM1K_MALLOC(x, y, z)  IMGP_SHM_MALLOC(x, y, 1024, z)

#ifdef __cplusplus
}
#endif

#endif
