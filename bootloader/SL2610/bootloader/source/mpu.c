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
 * @file    mpu.c
 *
 * @brief   This file contains API and local functions of the Memory protection unit (MPU) driver
 */
#include "syna_device.h"
#include "mpu.h"
#include "logger.h"
#include "utils.h"

#define ARMV8M_MPU_TYPE        0xE000ED90      // MPU Type Register
#define ARMV8M_MPU_CTRL        0xE000ED94      // MPU Control Register
#define ARMV8M_MPU_RNR         0xE000ED98      // MPU Region Number Register
#define ARMV8M_MPU_RBAR        0xE000ED9C      // MPU Region Base Address Register
#define ARMV8M_MPU_RLAR        0xE000EDA0      // MPU Region Limit Address Register
#define ARMV8M_MPU_RBAR_An     0xE000EDA4      // MPU Region Base Address Register Alias n
#define ARMV8M_MPU_RLAR_An     0xE000EDA8      // MPU Region Limit Address Register Alias n
#define ARMV8M_MPU_MAIR0       0xE000EDC0      // MPU Memory Attribute Indirection Register 0
#define ARMV8M_MPU_MAIR1       0xE000EDC4      // MPU Memory Attribute Indirection Register 1

mpu_region_t mpu_regions[] =
{
    // for memory region not covered by mpu, please check ARMv8m "B8.1 System address map"
    // id  base               Share    Acc_Perm   XN,    limit       PXN     AttrIndx                en
    {/*0*/ 0x00000000        | (0<<3) | (1<<1) |   0,    0x17FFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   //
    {/*1*/ 0x18000000        | (0<<3) | (1<<1) |   0,    0x18FFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   //
    {/*2*/ 0x20000000        | (0<<3) | (1<<1) |   0,    0x2FFFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   //
    {/*3*/ 0x30000000        | (0<<3) | (1<<1) |   0,    0x37FFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   //
    {/*4*/ 0x38000000        | (0<<3) | (1<<1) |   0,    0x3FFFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   //
    {/*5*/ 0xB0000000        | (0<<3) | (1<<1) |   0,    0xB5FFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   // ddr, NC
    {/*6*/ 0xB6000000        | (0<<3) | (1<<1) |   0,    0xB6FFFFE0  |(0<<4)| (MT_NORMAL_C     <<1  )| 1},   // ddr, cachable
    {/*7*/ 0xB7000000        | (0<<3) | (1<<1) |   0,    0xBFFFFFE0  |(0<<4)| (MT_NORMAL_NC    <<1  )| 1},   // ddr, NC
};

int mpu_enable_default(int enable, mpu_region_t *mpu_regions, int regions_num)
{
    int i;

    if (enable)
    {
        *(volatile unsigned int*)ARMV8M_MPU_CTRL = 0;

        for (i = 0; i < regions_num; i++)
        {
            unsigned int mpu_rbar = mpu_regions[i].mpu_rbar;
            unsigned int mpu_rlar = mpu_regions[i].mpu_rlar;

            // LOG_INFO(LOG_MOD_SYSTEM," [%d] 0x%08x - 0x%08x, S:%d, AP:%d, XN:%d, PXN:%d, AttrIndx:%d, En:%d\n", i,
            //    mpu_rbar&(~0x1f), mpu_rlar|0x1f, (mpu_rbar>>3)&2, (mpu_rbar>>1)&3, (mpu_rbar>>0)&1,
            //    (mpu_rlar>>4)&1, (mpu_rlar>>1)&7, (mpu_rlar>>0)&1);
            *(volatile unsigned int*)ARMV8M_MPU_RNR = i;
            __DSB();
            __ISB();
            *(volatile unsigned int*)ARMV8M_MPU_RBAR = mpu_regions[i].mpu_rbar;
            *(volatile unsigned int*)ARMV8M_MPU_RLAR = mpu_regions[i].mpu_rlar;
        }

        *(volatile unsigned int*)ARMV8M_MPU_MAIR0 = MAIR0_VALUE;
        *(volatile unsigned int*)ARMV8M_MPU_MAIR1 = MAIR1_VALUE;
        *(volatile unsigned int*)ARMV8M_MPU_CTRL = 7;
    }
    else
    {
        *(volatile unsigned int*)ARMV8M_MPU_CTRL = 0;
    }
    //LOG_INFO(LOG_MOD_SYSTEM, "MPU cfg done\n");
    return 0;
}

int mpu_enable_default_wrap(int enable)
{
    return mpu_enable_default(enable, mpu_regions, ARRAY_NUM(mpu_regions));
}
