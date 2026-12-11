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


/**
* @file  mem_attrib_tt.h
*
* @brief get memory attribute by test target functions
*
* @details Flow:
*/

#ifndef _MEM_ATTRIB_TT_H_
#define _MEM_ATTRIB_TT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#include "syna_device.h"

#include <arm_cmse.h>
#include <stdint.h>

struct dma350_memattr
{
    bool nonsecure;
    bool unprivileged;
    uint8_t mpu_attribute;
    uint8_t mpu_shareability;
};

enum dma350_lib_error_t
{
    DMA350_LIB_ERR_NONE = 0,                /*!< No error */
    DMA350_LIB_ERR_CMD_ERR,                 /*!< Error while executing command */
    DMA350_LIB_ERR_CH_NOT_INIT,             /*!< Error Channel not initialized */
    DMA350_LIB_ERR_CH_NOT_READY,            /*!< Error Channel not ready */
    DMA350_LIB_ERR_RANGE_NOT_ACCESSIBLE,    /*!< Error Range cannot be accessed from this security level */
    DMA350_LIB_ERR_INVALID_CONFIG_TYPE,     /*!< Error Config type is invalid */
    DMA350_LIB_ERR_CHANNEL_INVALID,         /*!< Error Channel number is invalid */
    DMA350_LIB_ERR_DEVICE_INVALID,          /*!< Error Device pointer is invalid */
    DMA350_LIB_ERR_INVALID_EXEC_TYPE,       /*!< Error Execution type is invalid */
    DMA350_LIB_ERR_CFG_ERR,                 /*!< Error Invalid config */
};

enum dma350_lib_error_t dma_get_memattr(void* address, struct dma350_memattr* memattr, bool writable);


#ifdef __cplusplus
}
#endif

#endif // _MEM_ATTRIB_TT_H_
