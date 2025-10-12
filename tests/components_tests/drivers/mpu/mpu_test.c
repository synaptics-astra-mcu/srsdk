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
 * @file	mpu_test.c
 *
 * @brief	This file contains functions to unit test the MPU driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */


//****************************** Include files *********************************

#include <stdint.h>
#include "Driver_Common.h"
#include "mpu.h"
#include "mpu_test.h"
#include "sr110_cm55_memmap.h"


//**************************** Macro definitions *******************************

//************************ Local Variable Definitions **************************

//**************************** Function definitions ****************************

/**
 * @brief   Creates an MPU Region Table
 * @details Each region is configured using 2 registers:
 * 			1. RBAR (Region Base Address Register)
 * 				a. Base address				- bits [31:5]
 * 				b. Shareability				- bits [4:3]
 * 				c. Access Permissions		- bits [2:1]
 * 				d. Execute Never			- bit [0]
 * 			2. RLAR (Region Limit Address Register)
 * 				a. Limit address			- bits [31:5]
 * 				b. Privileged Execute Never	- bit [4]
 * 				c. Attribute Index			- bits [3:1]
 * 				d. Region enable			- bit [0]
 */
void mpu_test_create_mpu_table(mpu_region_t* mpu_regions_table)
{
    // Region #1 - ITCM + ROM (0x00000000 - 0x1100FFFF)
    mpu_regions_table[0].rbar = (/*ITCM_BASE_ADDRESS*/0x00000000 & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RO_ANY | MPU_EXECUTE_PERMITTED;
    mpu_regions_table[0].rlar = (/*ROM_END_ADDRESS*/0x1100FFFF & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_PERMITTED | MPU_REGION_ENABLED;

    // Region #2 - DTCM (0x30000000 - 0x3001FFFF)
    mpu_regions_table[1].rbar = (/*DTCM_BASE_ADDRESS*/0x30000000 & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RW_ANY | MPU_EXECUTE_NEVER;
    mpu_regions_table[1].rlar = (/*DTCM_END_ADDRESS*/0x3001FFFF & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_NEVER | MPU_REGION_ENABLED;
}

/**
 * @brief	Test MPU init
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_init(void)
{
    int32_t rc;

    // Create test mpu table
    mpu_region_t mpu_regions_table[MPU_NUM_OF_REGIONS] = {NULL};
    mpu_test_create_mpu_table(mpu_regions_table);

    // Initialize & enable MPU
    rc = mpu_init(mpu_regions_table);
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU enable
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_enable(void)
{
    int32_t rc;

    // Enable MPU
    rc = mpu_enable();
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU disable
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_disable(void)
{
    int32_t rc;

    // Disable MPU
    rc = mpu_disable();
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU disable and clean
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_disable_and_clean(void)
{
    int32_t rc;

    // Disable and clean MPU
    rc = mpu_disable_and_clean();
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU enable region
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_enable_region(void)
{
    int32_t rc;
    mpu_region_t mpu_region;

    // Configure new mpu region
    mpu_region.rbar = (/*ITCM_BASE_ADDRESS*/0x00000000 & MPU_ADDR_MASK) | MPU_NON_SHAREABLE | MPU_RO_ANY | MPU_EXECUTE_PERMITTED;
    mpu_region.rlar = (/*ROM_END_ADDRESS*/0x1100FFFF & MPU_ADDR_MASK) | MPU_ATTR_INDX(MPU_ATTR_CACHED) | MPU_PRIVILEGED_EXECUTE_PERMITTED | MPU_REGION_ENABLED;

    // Enable the MPU region (overwrite previous one)
    rc = mpu_enable_region(&mpu_region, 0); 
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU disable region
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_disable_region(void)
{
    int32_t rc;

    // Disable MPU region
    rc = mpu_disable_region(0);
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test MPU dump
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_dump(void)
{
    int32_t rc;

    // #1 - Dump MPU info
    rc = mpu_dump();
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}

/**
 * @brief	Test getting MPU memory attribute
 * @param	none
 * @return	Success/error code
 */
uint32_t mpu_test_get_mem_attr(void)
{
    int32_t rc;
    void* p_mem_addr = (void*)0x00000000;
    uint8_t non_transient;
    uint8_t write_back;
    uint8_t read_allocate;
    uint8_t write_allocate;
    uint8_t shareability;
    uint8_t access_permission;
    uint8_t xn;
    uint8_t pxn;

    // #1 - Get MPU memory attribute
    rc = mpu_get_mem_attr(p_mem_addr, &non_transient, &write_back, &read_allocate, &write_allocate, &shareability, &access_permission, &xn, &pxn);
    if (rc != ARM_DRIVER_OK)
        return MPU_TEST_RC_FAIL;

    return MPU_TEST_RC_OK;
}
