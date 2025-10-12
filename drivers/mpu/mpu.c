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
 * @brief   This file contains the implementation of the MPU driver
 *
 * @details 
 */

//****************************** Include files *********************************

#include "mpu.h"
#include "mpu_internal.h"
#include "Driver_Common.h"									// from CMSIS-Drivers pack
#include "syna_device.h"
#include "logger.h" 
#include "syna_device.h"
#include <arm_cmse.h>

//**************************** Macro definitions *******************************

//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

/**
 * Global variables
 */

//**************************** Function definitions ****************************

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

/**
 * @brief	See full documentation in mpu_internal.h
 */
void mpu_create_attribute_presets(void)
{
    uint8_t attr;

    // Attribute 0 - Normal memory, cached (non transient, write back, read allocate, write allocate)
    attr = ARM_MPU_ATTR_MEMORY_(MPU_ATTR_NON_TRANSIENT, MPU_ATTR_WRITE_BACK, MPU_ATTR_READ_ALLOCATE, MPU_ATTR_WRITE_ALLOCATE);
    ARM_MPU_SetMemAttr(MPU_ATTR_CACHED, ARM_MPU_ATTR(attr, attr));

    // Attribute 1 - Normal memory, non-cached (transient, write back, no read allocate, no write allocate)
    attr = ARM_MPU_ATTR_MEMORY_(MPU_ATTR_TRANSIENT, MPU_ATTR_WRITE_BACK, MPU_ATTR_NO_READ_ALLOCATE, MPU_ATTR_NO_WRITE_ALLOCATE);
    ARM_MPU_SetMemAttr(MPU_ATTR_NON_CACHED, ARM_MPU_ATTR(attr, attr));
    
    // Attribute 2 - Device memory (non Gathering, non Re-ordering, non Early Write Acknowledgement)
    ARM_MPU_SetMemAttr(MPU_ATTR_DEVICE_nGnRnE, ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRnE));
    
    // Attribute 3 - Device memory (non Gathering, non Re-ordering, Early Write Acknowledgement)
    ARM_MPU_SetMemAttr(MPU_ATTR_DEVICE_nGnRE, ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE));

    // Attribute 4 - Device memory (non Gathering, Re-ordering, Early Write Acknowledgement)
    ARM_MPU_SetMemAttr(MPU_ATTR_DEVICE_nGRE, ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE));

    // Attribute 5 - Device memory (Gathering, non Re-ordering, Early Write Acknowledgement)
    ARM_MPU_SetMemAttr(MPU_ATTR_DEVICE_GRE, ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE));
}

/**
 * @brief	See full documentation in mpu_internal.h
 */
void mpu_load_region_table(mpu_region_t* mpu_regions_table)
{
    uint8_t idx;

    for (idx = 0; idx < MPU_NUM_OF_REGIONS; idx++)
    {
        ARM_MPU_SetRegion(idx, mpu_regions_table[idx].rbar, mpu_regions_table[idx].rlar);
    }
}

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_init(mpu_region_t* mpu_regions_table)
{
    // Prepare attributes presets that can be assigned to each region in the region table
    mpu_create_attribute_presets();

    // Configure each region using the received table input
    mpu_load_region_table(mpu_regions_table);

    // Enable the MPU
    mpu_enable();

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_enable(void)
{
    // Set the MPU_CTRL_PRIVDEFENA bit to 1 in order to configure default priv access to all regions
    uint32_t mpu_ctrl = (1 << MPU_CTRL_PRIVDEFENA_Pos) & MPU_CTRL_PRIVDEFENA_Msk;

    // Enable the MPU (set MPU_CTRL_ENABLE bit to 1) in additon to any other bits in input 
    ARM_MPU_Enable(mpu_ctrl);

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_disable(void)
{
    ARM_MPU_Disable();
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_disable_and_clean(void)
{
    uint32_t current_region;
    uint32_t num_mpu_regions = (MPU->TYPE & MPU_TYPE_DREGION_Msk) >> MPU_TYPE_DREGION_Pos;

    // Disable MPU before making changes
    ARM_MPU_Disable();

    // Iterate over all regions and overwrite their configurations with zeroes to clean them all
    for (current_region = 0; current_region < num_mpu_regions; current_region++) 
    {
        MPU->RNR = current_region;
        MPU->RBAR = 0;
        MPU->RLAR = 0;
    }
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_enable_region(mpu_region_t* p_mpu_region, uint32_t region_idx)
{
    if (region_idx > MPU_NUM_OF_REGIONS)
    {
        return MPU_REGION_INDEX_INVALID;
    }

    // Disable MPU before making changes
    ARM_MPU_Disable();

    // Overwrite any pre-existing configuration on the specified region index with input values
    ARM_MPU_SetRegion(region_idx, p_mpu_region[0].rbar, p_mpu_region[0].rlar);

    // Enable the MPU again
    ARM_MPU_Enable(MPU->CTRL);

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_disable_region(uint32_t region_idx)
{
    if (region_idx > MPU_NUM_OF_REGIONS)
    {
        return MPU_REGION_INDEX_INVALID;
    }
    
    // Disable MPU before making changes
    ARM_MPU_Disable();

    // Overwrite any pre-existing configuration on the specified region index with empty values
    ARM_MPU_SetRegion(region_idx, 0, 0);

    // Enable the MPU again
    ARM_MPU_Enable(MPU->CTRL);

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_dump(void)
{
    uint32_t current_region;
    uint32_t num_mpu_regions = (MPU->TYPE & MPU_TYPE_DREGION_Msk) >> MPU_TYPE_DREGION_Pos;

    LOG_DEBUG(LOG_MOD_MPU, "MPU Dump:\n");
    LOG_DEBUG(LOG_MOD_MPU, "ENABLE: %u\n",          ((MPU->CTRL & MPU_CTRL_ENABLE_Msk) >> MPU_CTRL_ENABLE_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "HFNMIENA: %u\n",        ((MPU->CTRL & MPU_CTRL_HFNMIENA_Msk) >> MPU_CTRL_HFNMIENA_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "PRIVDEFENA: %u\n",      ((MPU->CTRL & MPU_CTRL_PRIVDEFENA_Msk) >> MPU_CTRL_PRIVDEFENA_Pos));

    // Print Attribute presets
    LOG_DEBUG(LOG_MOD_MPU, "MAIR0:0x%08x\n", MPU->MAIR0);
    LOG_DEBUG(LOG_MOD_MPU, "Attr0:0x%02x\n", ((MPU->MAIR0 & MPU_MAIR0_Attr0_Msk) >> MPU_MAIR0_Attr0_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr1:0x%02x\n", ((MPU->MAIR0 & MPU_MAIR0_Attr1_Msk) >> MPU_MAIR0_Attr1_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr2:0x%02x\n", ((MPU->MAIR0 & MPU_MAIR0_Attr2_Msk) >> MPU_MAIR0_Attr2_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr3:0x%02x\n", ((MPU->MAIR0 & MPU_MAIR0_Attr3_Msk) >> MPU_MAIR0_Attr3_Pos));

    LOG_DEBUG(LOG_MOD_MPU, "MAIR1:0x%08x\n", MPU->MAIR1);
    LOG_DEBUG(LOG_MOD_MPU, "Attr4:0x%02x\n", ((MPU->MAIR1 & MPU_MAIR1_Attr4_Msk) >> MPU_MAIR1_Attr4_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr5:0x%02x\n", ((MPU->MAIR1 & MPU_MAIR1_Attr5_Msk) >> MPU_MAIR1_Attr5_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr6:0x%02x\n", ((MPU->MAIR1 & MPU_MAIR1_Attr6_Msk) >> MPU_MAIR1_Attr6_Pos));
    LOG_DEBUG(LOG_MOD_MPU, "Attr7:0x%02x\n", ((MPU->MAIR1 & MPU_MAIR1_Attr7_Msk) >> MPU_MAIR1_Attr7_Pos));

    // Print Regions and all of their attributes
    LOG_DEBUG(LOG_MOD_MPU, "Num of Regions: %u\n\n",  num_mpu_regions);
    for (current_region = 0; current_region < num_mpu_regions; current_region++) 
    {
        MPU->RNR = current_region;
        LOG_DEBUG(LOG_MOD_MPU, "Region %u - RBAR:0x%08x, RLAR:0x%08x\n", current_region, MPU->RBAR, MPU->RLAR);
        LOG_DEBUG(LOG_MOD_MPU, "Base Address:0x%08x\n", (MPU->RBAR & MPU_RBAR_BASE_Msk));
        LOG_DEBUG(LOG_MOD_MPU, "SH:0x%02x\n", ((MPU->RBAR & MPU_RBAR_SH_Msk) >> MPU_RBAR_SH_Pos));
        LOG_DEBUG(LOG_MOD_MPU, "AP:0x%02x\n", ((MPU->RBAR & MPU_RBAR_AP_Msk) >> MPU_RBAR_AP_Pos));
        LOG_DEBUG(LOG_MOD_MPU, "XN:0x%02x\n", ((MPU->RBAR & MPU_RBAR_XN_Msk) >> MPU_RBAR_XN_Pos));
        LOG_DEBUG(LOG_MOD_MPU, "Limit Address:0x%08x\n", (MPU->RLAR & MPU_RLAR_LIMIT_Msk));
        LOG_DEBUG(LOG_MOD_MPU, "PXN:0x%02x\n", ((MPU->RLAR & MPU_RLAR_PXN_Msk) >> MPU_RLAR_PXN_Pos));
        LOG_DEBUG(LOG_MOD_MPU, "AttrIndx:0x%02x\n", ((MPU->RLAR & MPU_RLAR_AttrIndx_Msk) >> MPU_RLAR_AttrIndx_Pos));
        LOG_DEBUG(LOG_MOD_MPU, "EN:0x%02x\n\n", ((MPU->RLAR & MPU_RLAR_EN_Msk) >> MPU_RLAR_EN_Pos));
    }
    LOG_DEBUG(LOG_MOD_MPU, "End of MPU Dump\n");

    return ARM_DRIVER_OK; 
}

/**
 * @brief	See full documentation in mpu.h
 */
int32_t mpu_get_mem_attr(void* p_mem_addr, uint8_t* p_non_transient, uint8_t* p_write_back, uint8_t* p_read_allocate, uint8_t* p_write_allocate, uint8_t* p_shareability, uint8_t* p_access_permission, uint8_t* p_xn, uint8_t* p_pxn)
{
    uint32_t current_region = 0;
    uint32_t num_mpu_regions = (MPU->TYPE & MPU_TYPE_DREGION_Msk) >> MPU_TYPE_DREGION_Pos;
    uint32_t base_address, limit_address;
    uint32_t attr_idx;
    uint32_t mair_attr_position, mair_attr_mask;
    uint32_t mair_value;
    uint8_t mair_idx;
    uint8_t attr_val;

    for (current_region = 0; current_region < num_mpu_regions; current_region++) 
    {
        MPU->RNR = current_region;
        base_address = (MPU->RBAR & MPU_RBAR_BASE_Msk);
        limit_address = (MPU->RLAR & MPU_RLAR_LIMIT_Msk);
        if ((base_address <= ((uint32_t)p_mem_addr)) && (((uint32_t)p_mem_addr) <= limit_address)) // Input memory region found
        {
            attr_idx                = ((MPU->RLAR & MPU_RLAR_AttrIndx_Msk) >> MPU_RLAR_AttrIndx_Pos);   // Get which attribute index is applies to this region
            mair_idx                = attr_idx / MPU_MAIR_NUM_OF_ATTR_PER_REGISTER;    // Calculate which MAIR register contains the attribute information (MAIR0 or MAIR1)
            mair_value              = (mair_idx > 0 ? MPU->MAIR1 : MPU->MAIR0);     // Get correct MAIR register data
            mair_attr_position      = ((attr_idx % MPU_MAIR_NUM_OF_ATTR_PER_REGISTER) * MPU_MAIR_SIZE_OF_ATTR);
            mair_attr_mask          = MPU_MAIR_ATTR_MASK << mair_attr_position;
            attr_val                = ((mair_value & mair_attr_mask) >> mair_attr_position);
            *p_non_transient        = ((attr_val & MPU_MAIR_TRANS_MASK) >> MPU_MAIR_TRANS_POS);
            *p_write_back           = ((attr_val & MPU_MAIR_WB_MASK) >> MPU_MAIR_WB_POS);
            *p_read_allocate        = ((attr_val & MPU_MAIR_RA_MASK) >> MPU_MAIR_RA_POS);
            *p_write_allocate       = ((attr_val & MPU_MAIR_WA_MASK) >> MPU_MAIR_WA_POS);
            *p_shareability         = ((MPU->RBAR & MPU_RBAR_SH_Msk) >> MPU_RBAR_SH_Pos);
            *p_access_permission    = ((MPU->RBAR & MPU_RBAR_AP_Msk) >> MPU_RBAR_AP_Pos);
            *p_xn                   = ((MPU->RBAR & MPU_RBAR_XN_Msk) >> MPU_RBAR_XN_Pos);
            *p_pxn                  = ((MPU->RLAR & MPU_RLAR_PXN_Msk) >> MPU_RLAR_PXN_Pos);
            return ARM_DRIVER_OK; 
        }
    }
    return MPU_ERROR_MEMORY_UNDEFINED;
}

/**
 * \brief   Get default MPU memory attributes for a given address.
 * \details Determines memory attributes based on address region using top
 *          3 bits of the address (region ID). Used when MPU is disabled.
 * \param   addr 32-bit address for which to retrieve default attributes.
 * \return  8-bit MPU attribute encoding based on the memory region.
 */
uint8_t mpu_get_default_memattr(uint32_t addr)
{
    uint8_t mpu_attribute;

    switch ((addr >> 29) & 0x7) /* Get top 3 bits for region ID */
    {
    case (0): /* CODE region: WT-RA */
        /* Use same attribute for inner and outer: NT=0, WB=0, RA=1, WA=0 */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0),
                                    ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0));
        break;

    case (1): /* SRAM region: WB-WA-RA */
        /* Use same attribute for inner and outer: NT=0, WB=1, RA=1, WA=1 */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1),
                                    ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1));
        break;

    case (2): /* Peripheral region (Shareable) */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        break;

    case (3): /* SRAM region: WB-WA-RA */
        /* Same attribute for inner and outer: NT=0, WB=1, RA=1, WA=1 */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1),
                                    ARM_MPU_ATTR_MEMORY_(0, 1, 1, 1));
        break;

    case (4): /* SRAM region: WT-RA */
        /* Same attribute for inner and outer: NT=0, WB=0, RA=1, WA=0 */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0),
                                    ARM_MPU_ATTR_MEMORY_(0, 0, 1, 0));
        break;

    case (5): /* Device region (Shareable) */
    case (6): /* Device region (Shareable) */
        mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        break;

    default: /* System / Vendor specific */
        if (addr < 0xE0100000UL)
        {
            /* PPB: Private Peripheral Bus */
            mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRnE);
        }
        else
        {
            /* Vendor-specific region */
            mpu_attribute = ARM_MPU_ATTR(ARM_MPU_ATTR_DEVICE, ARM_MPU_ATTR_DEVICE_nGnRE);
        }
        break;
    }

    return mpu_attribute;
}

/**
 * \brief   Get MPU attributes for the given address.
 * \details Determines the MPU memory attributes, shareability, and access
 *          rights (secure/unprivileged) for a specific memory address using
 *          CMSE and MPU register lookups. Falls back to default attributes
 *          if MPU is disabled.
 * \param   addr       Memory address to evaluate.
 * \param   memattr    Pointer to structure where attributes are stored.
 * \param   writable   Whether the access is for write (true) or read (false).
 * \return  \ref MPU_LIB_ERR_NONE if attributes were fetched successfully.
 *          \ref MPU_LIB_ERR_RANGE_NOT_ACCESSIBLE if access is not permitted.
 */
mpu_status_en mpu_get_memattr(void* addr,
                                struct mpu_memattr* memattr,
                                bool writable)
{
    cmse_address_info_t address_info;
    MPU_Type *Selected_MPU; /* Pointer to selected MPU (MPU / MPU_NS) */
    uint32_t mpu_attri_raw, saved_MPU_RNR;
    uint8_t mpu_attr_idx;

    memattr->mpu_attribute    = 0;
    memattr->mpu_shareability = 0;

#if defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
    /* Check if address is readable by non-secure, then unprivileged */
    address_info = cmse_TTA(addr);
    if (writable ? address_info.flags.nonsecure_readwrite_ok
        : address_info.flags.nonsecure_read_ok) {
        memattr->nonsecure = true;
        Selected_MPU        = MPU_NS;

        address_info = cmse_TTAT(addr);
        memattr->unprivileged = (writable ? address_info.flags.nonsecure_readwrite_ok :
                                 address_info.flags.nonsecure_read_ok);
    } else {
        memattr->nonsecure = false;
        Selected_MPU        = MPU;

        address_info = cmse_TTT(addr);
        memattr->unprivileged = (writable ? address_info.flags.readwrite_ok :
                                 address_info.flags.read_ok);
    }
#else
    address_info = cmse_TT(addr);
    if (writable ? address_info.flags.readwrite_ok : address_info.flags.read_ok) {
        memattr->nonsecure = true;
        Selected_MPU        = MPU;

        address_info = cmse_TTT(addr);
        memattr->unprivileged = (writable ? address_info.flags.readwrite_ok :
                                 address_info.flags.read_ok);
    } else {
        return MPU_LIB_ERR_RANGE_NOT_ACCESSIBLE;
    }
#endif

    if ((Selected_MPU->CTRL & MPU_CTRL_ENABLE_Msk) &&
        address_info.flags.mpu_region_valid) {
        saved_MPU_RNR         = Selected_MPU->RNR;
        Selected_MPU->RNR     = address_info.flags.mpu_region;
        mpu_attr_idx          = (Selected_MPU->RLAR &
                                 MPU_RLAR_AttrIndx_Msk) >>
                                 MPU_RLAR_AttrIndx_Pos;
        memattr->mpu_shareability = (Selected_MPU->RBAR &
                                     MPU_RBAR_SH_Msk) >>
                                     MPU_RBAR_SH_Pos;

        mpu_attri_raw = (mpu_attr_idx > 3) ?
                        Selected_MPU->MAIR[1] :
                        Selected_MPU->MAIR[0];

        Selected_MPU->RNR = saved_MPU_RNR;

        memattr->mpu_attribute = (mpu_attri_raw >>
                                    ((mpu_attr_idx & 0x3) << 3)) & 0xFFUL;
    } else {
        memattr->unprivileged  = false;
        memattr->mpu_attribute = mpu_get_default_memattr((uint32_t)addr);
    }

    return MPU_OK;
}
