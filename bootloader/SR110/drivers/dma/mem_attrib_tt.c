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
 * @file mem_attrib_tt.c
 *
 * @brief
 */

#include <stdbool.h>

#include "syna_device.h"
#include "hardware_reg.h"
#include "hw_reg_macro.h"
#include "mem_attrib_tt.h"


static uint8_t get_default_memattr(uint32_t address)
{
    uint8_t mpu_attribute;
    switch ((address >> 29) & 0x7) /* Get top 3 bits */
    {
    case (0): // CODE region, WT-RA
        // Use same attribute for inner and outer
        mpu_attribute = ARM_MPU_ATTR((ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0)), (ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0))); // NT=0, WB=0, RA=1, WA=0
        break;
    case (1): // SRAM region, WB-WA-RA
        // Use same attribute for inner and outer
        mpu_attribute = ARM_MPU_ATTR((ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1)), (ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1))); // NT=0, WB=1, RA=1, WA=1
        break;
    case (2): // Peripheral region (Shareable)
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        break;
    case (3): // SRAM region, WB-WA-RA
        // Use same attribute for inner and outer
        mpu_attribute = ARM_MPU_ATTR((ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1)), (ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1))); // NT=0, WB=1, RA=1, WA=1
        break;
    case (4): // SRAM region, WT-RA
        // Use same attribute for inner and outer
        mpu_attribute = ARM_MPU_ATTR((ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0)), (ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0))); // NT=0, WB=0, RA=1, WA=0
        break;
    case (5): // Device region (Shareable)
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        break;
    case (6): // Device region (Shareable)
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        break;
    default: // System / Vendor specific
        if ((address < 0xE0100000UL))
        {
            mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRnE); // PPB
        } else {
            mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE); // Vendor
        }
        break;
    } /* end switch */
    return mpu_attribute;
}


enum dma350_lib_error_t dma_get_memattr(void* address,
                                           struct dma350_memattr* memattr,
                                           bool writable)
{
    cmse_address_info_t address_info;
    MPU_Type *Selected_MPU; /* Pointer to selected MPU (MPU / MPU_NS) */
    uint32_t mpu_attri_raw, saved_MPU_RNR;
    uint8_t mpu_attr_idx;
    memattr->mpu_attribute = 0;
    memattr->mpu_shareability = 0;
#if defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
    /* Check if address is readable by non-secure, then if by unprivileged */
    /* Secure state - alternate (NS) MPU alias availabe */
    /* Check if address is readable by privileged (NS) */
    address_info = cmse_TTA(address);
    if(writable ? address_info.flags.nonsecure_readwrite_ok
                : address_info.flags.nonsecure_read_ok) {
        memattr->nonsecure = true;
        Selected_MPU = MPU_NS; /* Use non-secure MPU for attr lookup */
        /* Check if address is readable by unprivileged (NS) */
        /* Updating address_info is OK, as MPU region and its validity is set
         * regardless of whether the address is accessible by unprivileged */
        address_info = cmse_TTAT(address);
        if(writable ? address_info.flags.nonsecure_readwrite_ok
                    : address_info.flags.nonsecure_read_ok)
        {
            memattr->unprivileged = true;
        } else {
            memattr->unprivileged = false;
        }
    } else {
        /* Target memory only readable by secure */
        memattr->nonsecure = false;
        Selected_MPU = MPU; /* Use secure MPU for attr lookup */
        /* Check if address is readable by unprivileged (S) */
        /* Update address_info, as Alternate lookup provided no valid region */
        /* Unprivileged lookup is OK as MPU region and its validity is set
         * regardless of whether the address is accessible by unprivileged */
        address_info = cmse_TTT(address);
        if(writable ? address_info.flags.readwrite_ok
                    : address_info.flags.read_ok) {
            memattr->unprivileged = true;
        } else {
            memattr->unprivileged = false;
        }
    }
#else
    /* Non-secure state */
    /* Check if address is readable by privileged (NS) */
    address_info = cmse_TT(address);
    if(writable ? address_info.flags.readwrite_ok
                : address_info.flags.read_ok) {
        memattr->nonsecure = true;
        Selected_MPU = MPU; /* Only non-aliased MPU available (== MPU_NS) */
        /* Check if address is readable by unprivileged (NS) */
        /* Updating address_info is OK, as MPU region and its validity is set
         * regardless of whether the address is accessible by unprivileged */
        address_info = cmse_TTT(address);
        if(writable ? address_info.flags.readwrite_ok
                    : address_info.flags.read_ok)
        {
            memattr->unprivileged = true;
        } else {
            memattr->unprivileged = false;
        }
    } else {
        /* Target memory not readable by non-secure */
        return DMA350_LIB_ERR_RANGE_NOT_ACCESSIBLE;
    }
#endif
    if ((Selected_MPU->CTRL & MPU_CTRL_ENABLE_Msk) &&
            address_info.flags.mpu_region_valid) {
        /* MPU is enabled, lookup attributes */
        saved_MPU_RNR = Selected_MPU->RNR;                 /* Save MPU_RNR */
        Selected_MPU->RNR = address_info.flags.mpu_region; /* Select Region */
        mpu_attr_idx = (Selected_MPU->RLAR & MPU_RLAR_AttrIndx_Msk)
                        >> MPU_RLAR_AttrIndx_Pos;
        memattr->mpu_shareability = (Selected_MPU->RBAR & MPU_RBAR_SH_Msk)
                        >> MPU_RBAR_SH_Pos;
        if (mpu_attr_idx > 3)
        {
            mpu_attri_raw = Selected_MPU->MAIR[1];         /* ATTR4 - ATTR7 */
        }
        else
        {
            mpu_attri_raw = Selected_MPU->MAIR[0];         /* ATTR0 - ATTR3 */
        }
        Selected_MPU->RNR = saved_MPU_RNR;                 /* Restore MPU_RNR */
        /* Extract 8-bit attribute */
        memattr->mpu_attribute = (mpu_attri_raw >> ((mpu_attr_idx & 0x3) << 3)) & 0xFFUL;
    } else {
        /* If MPU is not enabled, use privileged access */
        memattr->unprivileged = false;
        /* Default memory map lookup for attributes */
        memattr->mpu_attribute = get_default_memattr((uint32_t)address);
    }

    return DMA350_LIB_ERR_NONE;
}
