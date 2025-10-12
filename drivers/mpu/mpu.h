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
 * @file	mpu.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the MPU driver
 *
 * @details
 */

#ifndef _MPU_H_
#define _MPU_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition

//**************************** Macro definitions *******************************

/// Additional error codes
#define MPU_ERROR_MEMORY_UNDEFINED		    (ARM_DRIVER_ERROR_SPECIFIC - 20)		///< Memory address not defined in MPU
#define MPU_REGION_INDEX_INVALID		    (ARM_DRIVER_ERROR_SPECIFIC - 21)		///< Region index invalid

//***************************** Type definitions *******************************

#define MPU_NUM_OF_REGIONS                  (8)     // MPU can support 0, 4, 8, 12, or 16 regions, depending on configuration. In our case, it is set to 8 (cannot be modified)

/**
 * @brief   MPU Memory Address Mask
 * @details MPU RBAR & RLAR registers utilize bits 31:5 to define base & limit addresses, so we must clear bits 4:0 when defining regions
 */
#define MPU_ADDR_MASK                   0xFFFFFFE0

/**
 * @brief   MPU RBAR Shareability
 * @details Defines the Shareability domain of this region for Normal memory
 *          SH, bits [4:3]
 */
#define MPU_NON_SHAREABLE                   (0<<3)  // Non-shareable
#define MPU_OUTER_SHAREABLE                 (2<<3)  // Outer shareable
#define MPU_INNER_SHAREABLE                 (3<<3)  // Inner shareable

/**
 * @brief   MPU RBAR Access Permissions
 * @details Defines the access permissions for this region
 *          AP, bits [2:1]
 */
#define MPU_RW_PRIVILEGED_ONLY              (0<<1)  // Read/write by privileged code only
#define MPU_RW_ANY                          (1<<1)  // Read/write by any privileged level
#define MPU_RO_PRIVILEGED_ONLY              (2<<1)  // Read-only by privileged code only
#define MPU_RO_ANY                          (3<<1)  // Read-only by any privileged level

/**
 * @brief   MPU RBAR Execute Never
 * @details Defines whether code can be executed from this region
 *          XN, bit [0]
 */
#define MPU_EXECUTE_PERMITTED               (0) // Execution only permitted if read permitted
#define MPU_EXECUTE_NEVER                   (1) // Execution not permitted

/**
 * @brief   MPU RLAR Privileged Execute Never
 * @details Defines whether code can be executed from this privileged region
 *          PXN, bit [4]
 */
#define MPU_PRIVILEGED_EXECUTE_PERMITTED    (0<<4)  // Execution only permitted if read permitted
#define MPU_PRIVILEGED_EXECUTE_NEVER        (1<<4)  // Execution from a privileged mode is not permitted

/**
 * @brief   MPU RLAR Attribute Index
 * @details Associates a set of arributes in the MPU_MAIR0 and MPU_MAIR1 fields
 *          AttrIndx, bits [3:1]
 */
#define MPU_ATTR_INDX(x)                    ((x)<<1)    // Attribute index

/**
 * @brief   MPU RLAR Enable
 * @details Region enable
 *          EN, bit [0]
 */
#define MPU_REGION_DISABLED                 (0) // Region disabled
#define MPU_REGION_ENABLED                  (1) // Region enabled

/**
 * @brief   MPU Attribute Selection
 */
#define MPU_ATTR_CACHED                     (0) // Normal memory, cached (non transient, write back, read allocate, write allocate)
#define MPU_ATTR_NON_CACHED                 (1) // Normal memory, non-cached (transient, write back, no read allocate, no write allocate)
#define MPU_ATTR_DEVICE_nGnRnE              (2) // Device memory (non Gathering, non Re-ordering, non Early Write Acknowledgement)
#define MPU_ATTR_DEVICE_nGnRE               (3) // Device memory (non Gathering, non Re-ordering, Early Write Acknowledgement)
#define MPU_ATTR_DEVICE_nGRE                (4) // Device memory (non Gathering, Re-ordering, Early Write Acknowledgement)
#define MPU_ATTR_DEVICE_GRE                 (5) // Device memory (Gathering, non Re-ordering, Early Write Acknowledgement)

/**
 * @brief   mpu_memattr_t - MPU memory attributes
 */
typedef struct mpu_memattr
{
    bool nonsecure;
    bool unprivileged;
    uint8_t mpu_attribute;
    uint8_t mpu_shareability;
} mpu_memattr_t;

/**
 * @brief   mpu_region_t - MPU region configuration
 */
typedef struct
{
    uint32_t rbar;  // Region Base Address Register value
    uint32_t rlar;  // Region Limit Address Register value
} mpu_region_t;

/**
 * @brief   mpu_status_en - MPU status codes
 */
typedef enum
{
    MPU_OK = 0,                      /**< No error */
    MPU_ERROR_CMD_ERR,               /**< Error while executing command */
    MPU_ERROR_CH_NOT_INIT,           /**< Error Channel not initialized */
    MPU_ERROR_CH_NOT_READY,          /**< Error Channel not ready */
    MPU_ERROR_RANGE_NOT_ACCESSIBLE,  /**< Error Range cant be accessed
                                            from this security level */
    MPU_ERROR_INVALID_CONFIG_TYPE,   /**< Error Config type is invalid */
    MPU_ERROR_CHANNEL_INVALID,       /**< Error Channel number is invalid */
    MPU_ERROR_DEVICE_INVALID,        /**< Error Device pointer is invalid */
    MPU_ERROR_INVALID_EXEC_TYPE,     /**< Error Execution type is invalid */
    MPU_ERROR_CFG_ERR,               /**< Error Invalid config */
} mpu_status_en;

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	MPU driver initialization & enable
 * @details Loads a memory region table into the MPU defining attributes for each region and enables the MPU
 * @param	mpu_regions_table - MPU regions table which describes each regions' attributes
 * @return	Success/error code
 */
int32_t mpu_init(mpu_region_t* mpu_regions_table);

/**
 * @brief	Enable the MPU
 * @param	none
 * @return	Success/error code
 */
int32_t mpu_enable(void);

/**
 * @brief	Disable the MPU
 * @param	none
 * @return	Success/error code
 */
int32_t mpu_disable(void);

/**
 * @brief	Disable and clean the MPU
 * @details The MPU regions table will be cleared
 * @param	none
 * @return	Success/error code
 */
int32_t mpu_disable_and_clean(void);

/**
 * @brief   Enable a specific region in the MPU using a provided configuration
 * @param   p_mpu_region - pointer to MPU region configuration
 * @param   region_idx - MPU region index to be enabled
 * @return  Success/error code
 */
int32_t mpu_enable_region(mpu_region_t* p_mpu_region, uint32_t region_idx);

/**
 * @brief   Disable a specific region in the MPU
 * @param   region_idx - MPU region index to be disabled
 * @return  Success/error code
 */
int32_t mpu_disable_region(uint32_t region_idx);

/**
 * @brief	Prints the current MPU status and configuration
 * @details Uses the logger to display all of the attributes for each configured region
 * @param	none
 * @return	Success/error code
 */
int32_t mpu_dump(void);

/**
 * @brief		Get all of the attributes for a memory address
 * @details     Possible to retreive only if the memory address is included within a configured MPU region
 * @param		p_mem_addr - the memory address that the user wants to get information about
 * @param[OUT]	p_non_transient         - pointer to non transient attribute
 * @param[OUT]	p_write_back            - pointer to write back attribute
 * @param[OUT]	p_read_allocate         - pointer to read allocate attribute
 * @param[OUT]	p_write_allocate        - pointer to write allocate attribute
 * @param[OUT]	p_shareability          - pointer to shareability attribute
 * @param[OUT]	p_access_permission     - pointer to access permission attribute
 * @param[OUT]	p_xn                    - pointer to execute never attribute
 * @param[OUT]	p_pxn                   - pointer to privileged execute never attribute
 * @return		Success/error code
 */
int32_t mpu_get_mem_attr(void* p_mem_addr, uint8_t* p_non_transient, uint8_t* p_write_back, uint8_t* p_read_allocate, uint8_t* p_write_allocate, uint8_t* p_shareability, uint8_t* p_access_permission, uint8_t* p_xn, uint8_t* p_pxn);

/*******************************************************************************
* Function Name: mpu_get_default_memattr
****************************************************************************//**
*
* Returns the default MPU memory attributes for a given address.
*
* \param addr
* Address for which the default attributes are to be determined.
*
* \return
* Combined Lo and Hi memory attribute byte (8-bit).
*******************************************************************************/
uint8_t mpu_get_default_memattr(uint32_t addr);

/*******************************************************************************
* Function Name: mpu_get_memattr
****************************************************************************//**
*
* Retrieves the memory attribute metadata for the given address, including
* security, privilege, MPU attributes, and shareability.
*
* \param addr
* Address to inspect.
*
* \param memattr
* Pointer to structure that will be populated with memory attributes.
*
* \param writable
* Indicates whether the memory will be written to (used to determine access).
*
* \return
* Status code indicating success or appropriate error.
*******************************************************************************/
mpu_status_en mpu_get_memattr(void* addr, mpu_memattr_t* memattr, bool writable);


#ifdef __cplusplus
}
#endif

#endif	// _MPU_H_
