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
 * @file	xspi_flash.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the xSPI flash driver
 *
 * @details
 */

#ifndef _XSPI_FLASH_H_
#define _XSPI_FLASH_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "Driver_Common.h"									// from CMSIS-Drivers pack
#include "Driver_Flash.h"									// from CMSIS pack
#include "dev_common.h"


//**************************** Macro definitions *******************************

#define XSPI_FLASH_ERROR_NOT_INITIALIZED		(ARM_DRIVER_ERROR_SPECIFIC - 20)  ///< xspi flash driver not initialized
#define XSPI_FLASH_ERROR_SECTOR_RO				(ARM_DRIVER_ERROR_SPECIFIC - 21)  ///< tried to erase/write of RO sector
#define XSPI_FLASH_ERROR_NO_MAGIC_NUM		    (ARM_DRIVER_ERROR_SPECIFIC - 22)  ///< no valid magic number found in flash
#define XSPI_FLASH_ERROR_NO_FLASH		     	(ARM_DRIVER_ERROR_SPECIFIC - 23)  ///< no flash found
#define XSPI_FLASH_ERROR_ADDR_NOT_ALIGNED4		(ARM_DRIVER_ERROR_SPECIFIC - 24)  ///< address not 4-byte aligned

#define XSPI_FLASH_API_VERSION					ARM_DRIVER_VERSION_MAJOR_MINOR(0, 1)	///< API version
#define XSPI_FLASH_DRV_VERSION					ARM_DRIVER_VERSION_MAJOR_MINOR(0, 1)	///< driver version

//***************************** Type definitions *******************************

/**
 * @brief Access structure of xSPI Flash driver auxiliary functions (in addition to CMSIS API functions)
 */
typedef struct xspi_flash_aux_funcs
{
	bool    (*is_initialized)(void);															///< Pointer to function returning whether xspi was initialized
	int32_t (*erase_sector_blocking) 	(uint32_t addr);										///< Pointer to erase_sector_blocking
    int32_t (*set_rw_sectors) 			(uint32_t start_sector, uint32_t num_of_sectors);		///< Pointer to xspi_flash_set_rw_sectors
    int32_t (*lock)						(void);													///< Pointer to xspi_flash_lock
    int32_t (*unlock)					(void);													///< Pointer to xspi_flash_unlock
    int32_t (*read_id)					(uint32_t* p_id);										///< Pointer to xspi_flash_read_id
    int32_t (*init_without_flash_attr)	(void);													///< Pointer to xspi_flash_init_without_flash_attr
    int32_t (*lock_continuous_read)		(void);													///< Pointer to xspi_flash_lock_continuous_read
    int32_t (*unlock_continuous_read)	(void);													///< Pointer to xspi_flash_unlock_continuous_read
} const st_xspi_flash_aux_funcs;

/**
 * @brief Structure containing pointers to all xSPI flash driver (single instance) API functions
 */
typedef struct xspi_flash_api_funcs
{
	ARM_DRIVER_FLASH			cmsis; 														///< pointers to CMSIS API functions
	st_xspi_flash_aux_funcs		aux;   														///< pointers to auxiliary API functions
} st_xspi_flash_api_funcs;


//*************************** Variable Declarations ****************************

/**
 * @brief xSPI flash instance handle to access functions
 */
extern const st_xspi_flash_api_funcs *p_xspi_flash;											///< pointer to access functions for xSPI flash instance

#ifdef __cplusplus
}
#endif

#endif	// _XSPI_FLASH_H_
