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
 * @file	xspi_flash_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the xSPI flash driver
 *
 * @details
 */

#ifndef _XSPI_FLASH_INTERNAL_H_
#define _XSPI_FLASH_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include "Driver_Flash.h"
#include "syna_device.h"

//**************************** Macro definitions *******************************

#define XSPI_XIP_BASE_ADDRESS		MEMMAP_XSPI_XIP_BASE_ADDRESS

#define XSPI_FLASH_SECTOR_SIZE 			0x1000

#define XSPI_FLASH_PAGE_SIZE 			256

#define XSPI_FLASH_NUM_OF_SECTORS_MX	4096  	//128M bit flash; 	512 //16M bit flash

#define XSPI_FLASH_NUM_OF_SECTORS	XSPI_FLASH_NUM_OF_SECTORS_MX

//*************************** Function Declarations ****************************

__attribute__ ((used)) static ARM_DRIVER_VERSION xspi_flash_GetVersion(void);
__attribute__ ((used)) static ARM_FLASH_CAPABILITIES xspi_flash_GetCapabilities(void);
__attribute__ ((used)) static int32_t xspi_flash_Initialize(ARM_Flash_SignalEvent_t cb_event);
__attribute__ ((used)) static int32_t xspi_flash_Uninitialize(void);
__attribute__ ((used)) static int32_t xspi_flash_ReadData(uint32_t addr, void *data, uint32_t cnt);
__attribute__ ((used)) static int32_t xspi_flash_ProgramData(uint32_t addr, const void *data, uint32_t cnt);
__attribute__ ((used)) static ARM_FLASH_STATUS xspi_flash_GetStatus(void);

__attribute__ ((used)) static bool xspi_flash_is_initialized(void);
__attribute__ ((used)) static int32_t xspi_flash_erase_sector_blocking(uint32_t addr);
__attribute__ ((used)) static int32_t xspi_flash_set_rw_sectors( uint32_t start_sector, uint32_t num_of_sectors);
__attribute__ ((used)) static int32_t xspi_flash_lock(void);
__attribute__ ((used)) static int32_t xspi_flash_unlock(void);
__attribute__ ((used)) static int32_t xspi_flash_read_id(uint32_t* p_id);
__attribute__ ((used)) static int32_t xspi_flash_init_without_flash_attr(void);
__attribute__ ((used)) static int32_t xspi_flash_lock_continuous_read(void);
__attribute__ ((used)) static int32_t xspi_flash_unlock_continuous_read(void);

#ifdef __cplusplus
}
#endif

#endif	// _XSPI_FLASH_INTERNAL
