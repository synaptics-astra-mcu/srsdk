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
 * @file	utils.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the Memory protection unit (MPU) driver
 *
 * @details
 */

#ifndef __MPU_H__
#define __MPU_H__

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Memory types
 */
#define MT_DEVICE_NGNRNE    0               // Device non-Gathering, non-Reordering, No Early write acknowledgement. (strongly-ordered)
#define MT_DEVICE_NGNRE     1               // Device non-Gathering, non-Reordering, Early Write Acknowledgement. (Device type)
#define MT_NORMAL_NC        2               // Normal Memory, un-cacheable
#define MT_NORMAL_C         3               // Normal Memory, cacheable
#define MT_NORMAL_C_1       4               // for test
#define MT_NORMAL_C_2       5               // for test
#define MT_NORMAL_C_3       6               // for test
#define MT_NORMAL_C_4       7               // for test

#define MT_DEVICE_NGNRNE_ATTR    0x00
#define MT_DEVICE_NGNRE_ATTR     0x04
#define MT_NORMAL_NC_ATTR        0x44
#define MT_NORMAL_C_ATTR         0xff   // Normal Memory, Write-back non-transient, r/w allocate
#define MT_NORMAL_C_1_ATTR       0xEE   // Normal Memory, Write-back non-transient, r allocate, w no allocate
#define MT_NORMAL_C_2_ATTR       0xBB   // Normal Memory, Write-through non-transient, r/w allocate
#define MT_NORMAL_C_3_ATTR       0xAA   // Normal Memory, Write-through non-transient, w no allocate
#define MT_NORMAL_C_4_ATTR       0x33   // Normal Memory, Write-through transient, r/w allocate

#define MAIR0_VALUE        ((MT_DEVICE_NGNRNE_ATTR << (MT_DEVICE_NGNRNE*8)) |\
                            (MT_DEVICE_NGNRE_ATTR << (MT_DEVICE_NGNRE*8))   |\
                            (MT_NORMAL_NC_ATTR << (MT_NORMAL_NC*8))         |\
                            (MT_NORMAL_C_ATTR << (MT_NORMAL_C*8)))

#define MAIR1_VALUE        ((MT_NORMAL_C_4_ATTR << ((MT_NORMAL_C_4-4)*8))   |\
                            (MT_NORMAL_C_3_ATTR << ((MT_NORMAL_C_3-4)*8))   |\
                            (MT_NORMAL_C_2_ATTR << ((MT_NORMAL_C_2-4)*8))   |\
                            (MT_NORMAL_C_1_ATTR << ((MT_NORMAL_C_1-4)*8)))

typedef struct
{
    unsigned int mpu_rbar;
    unsigned int mpu_rlar;
} mpu_region_t;

//                         MPU default setting
// Address range          | Memory region          |  Memory type | Shareability |  Cache policy
// ---------------------- | -----------------------|--------------|--------------|-----------------
// 0x00000000-0x1FFFFFFF  | Code                   |  Normal      |      -       |  WT
// 0x20000000-0x3FFFFFFF  | SRAM                   |  Normal      |      -       |  WBWA
// 0x40000000-0x5FFFFFFF  | Peripheral             |  Device      | Shareable    |  -
// 0x60000000-0x7FFFFFFF  | RAM                    |  Normal      |      -       |  WBWA
// 0x80000000-0x9FFFFFFF  | RAM                    |  Normal      |      -       |  WT
// 0xA0000000-0xDFFFFFFF  | External device        |  Device      | Shareable    |  -
// 0xE0000000-0xE003FFFF  | Private Peripheral Bus |  Device      | Shareable    |  -
// 0xE0040000-0xE0043FFF  | Device                 |  Device      | Shareable    |  -
// 0xE0044000-0xE00EFFFF  | Private Peripheral Bus |  -           | Shareable    |  Device
// 0xF0000000-0xFFFFFFFF  | Vendor_SYS             |  Device      | Shareable    |  Device

#define MPU_REGION_NUM         16

int mpu_info(void);
int mpu_enable_default_wrap(int enable);
int mpu_enable_default(int enable, mpu_region_t *mpu_regions, int region_num);

#ifdef __cplusplus
}
#endif

#endif // __MPU_H__