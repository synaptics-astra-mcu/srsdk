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
 * @file xspi_flash.c
 *
 * @brief This file contains functions that handle instantiation of a xSPI flash
 *
 * @details The SR100 chip contains xSPI controller and xSPI PHY which are used to communicate with the external flash device.
 */

//****************************** Include files *********************************

#include "syna_device.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "logger.h"
#include "xspi_flash.h"
#include "xspi_flash_internal.h"
#include "xspic.h"
#include "timer.h"

//**************************** Macro definitions *******************************


//*************************** Variable Definitions *****************************

/**
 * Local variables
 */
/// Driver version
static const ARM_DRIVER_VERSION xspi_flash_driver_version =
{
	XSPI_FLASH_API_VERSION,
	XSPI_FLASH_DRV_VERSION,
};

/**
\brief Flash Driver Capabilities.
*/
static const ARM_FLASH_CAPABILITIES xspi_flash_capabilities =
{
	0, 														///< Signal Flash Ready event
	2,											            ///< Data width: 0=8-bit, 1=16-bit, 2=32-bit
	0,											            ///< Supports EraseChip operation
	0,          											///< Reserved (must be zero)
};



/// xSPI flash function pointers handle
static const st_xspi_flash_api_funcs xspi_flash =
{
	{
		xspi_flash_GetVersion,
		xspi_flash_GetCapabilities,
		xspi_flash_Initialize,
		xspi_flash_Uninitialize,
		NULL,																	///< Pointer to \ref ARM_Flash_PowerControl : not supported
		xspi_flash_ReadData,
		xspi_flash_ProgramData,
		NULL,																	///< Pointer to \ref ARM_Flash_EraseSector (non-blocking) : not supported
		NULL,                                        							///< Pointer to \ref ARM_Flash_EraseChip : not supported
		xspi_flash_GetStatus,
		NULL,																	///< Pointer to \ref ARM_Flash_GetInfo : not supported
	},
	{
		xspi_flash_is_initialized,
		xspi_flash_erase_sector_blocking,
		xspi_flash_set_rw_sectors,
		xspi_flash_lock,
		xspi_flash_unlock,
		xspi_flash_read_id,
		xspi_flash_init_without_flash_attr,
		xspi_flash_lock_continuous_read,
		xspi_flash_unlock_continuous_read,
	}
};

/**
 * Global variables
 */
const st_xspi_flash_api_funcs *p_xspi_flash = &xspi_flash;						///< pointer to access functions for xSPI flash instance

/**
 * brief Flash status.
 */
static ARM_FLASH_STATUS flash_status = {0};

static bool xspi_flash_initialized = false;

/**
 *brief xspi flash access mutual exclusion semaphore
 */
static SemaphoreHandle_t xspi_flash_lock_sem;

/**
 *brief xspi flash sectors attribute: RO/RW
 *      0=RO (default)
 *      1=RW
 */
static uint8_t* p_xspi_flash_sectors_rw=NULL;

static uint32_t num_of_flash_sectors=0;

//**************************** Function definitions ****************************

static bool xspi_flash_is_sector_rw( uint32_t sector_number)
{
	if( (p_xspi_flash_sectors_rw == NULL) || (sector_number >= num_of_flash_sectors))
		return false;
	return( (*(p_xspi_flash_sectors_rw+(sector_number>>3))  & ( 1<<(sector_number%8))) != 0);
}

//****************************** API functions *********************************

/**
 * @brief	Get API and driver versions
 *
 * @details	This function returns version information of the driver implementation in \ref ARM_DRIVER_VERSION
 *			- API version is the version of the CMSIS-Driver specification used to implement this driver.
 *			- Driver version is source code version of the actual driver implementation
 *			Can be called at any time
 *
 * @param	none
 * @return	Version details
 */
static ARM_DRIVER_VERSION xspi_flash_GetVersion(void)
{
	return xspi_flash_driver_version;
}

/**
 * @brief	Get API and driver versions
 * @details	This function returns the HW capabilities of the xSPI flash.
 *			Can be called at any time
 *
 * @param	none
 * @return	xSPI flash supported capabilities
 */
static ARM_FLASH_CAPABILITIES xspi_flash_GetCapabilities(void)
{
	return xspi_flash_capabilities;
}


/**
 * @brief	Initialize the xSPI Flash interface
 * @details This function initializes the xSPI Flash interface.
 *			The function performs the following operations:
 *			- Initializes the xSPI controller and xSPI PHY.
 *			- Initializes the resources needed for the xSPI Flash interface.
 *			After initialization is completed, xSPI controller is configured to operate in DIRECT mode and supports READ and WRITE transactions.
 * @param	cb_event not supported (pointer to the SignalEvent callback function; use a NULL pointer when no callback signals are required)
 * @return	Success/error code
 */
static int32_t xspi_flash_Initialize(ARM_Flash_SignalEvent_t cb_event)
{
	int32_t ret_sts=ARM_DRIVER_OK;
	bool use_flash_attr=true;

	if( xspi_flash_initialized )
		return ARM_DRIVER_OK;


	xspi_flash_lock_sem = xSemaphoreCreateMutex();
	if (NULL == xspi_flash_lock_sem)
		return ARM_DRIVER_ERROR;

	if( (ret_sts=xspic_init(&num_of_flash_sectors, use_flash_attr )) != ARM_DRIVER_OK)
	{
		LOG_INFO(LOG_MOD_XSPI, "xspic_init failed, sts=%d\n", ret_sts);
		return ret_sts;
	}
	if(num_of_flash_sectors == 0)
		num_of_flash_sectors = XSPI_FLASH_NUM_OF_SECTORS;

	p_xspi_flash_sectors_rw = (uint8_t *)malloc(num_of_flash_sectors>>3);		///Assumption: number of flash sectors is multiple of 8
	memset(p_xspi_flash_sectors_rw, 0, (num_of_flash_sectors>>3));

	xspi_flash_initialized = true;
	LOG_INFO(LOG_MOD_XSPI, "xspi_flash_initialized = true\n");
	return ARM_DRIVER_OK;
}

/**
 * @brief	De-initialize the resources of the xSPI flash interface
 * @details
 *
 * @param	none
 * @return	Success/error code
 */
static int32_t xspi_flash_Uninitialize(void)
{
	if(!xspi_flash_initialized)
		return ARM_DRIVER_OK;

	xspi_flash_initialized = false;

	free(p_xspi_flash_sectors_rw);

	p_xspi_flash_sectors_rw=NULL;

	vSemaphoreDelete(xspi_flash_lock_sem);

	return ARM_DRIVER_OK;
}

/**
 * @brief	ReadData (blocking) from the xSPI flash
 * @details Data from specified address and of specified length is read from flash in DIRECT mode.
 *			Start address alignment is handled according to AXI bus requirements.
 * @param	addr  Data address
 *  		data  Pointer to a buffer storing the data read from Flash
 *			cnt   Number of bytes to read
 * @return	Success/error code
 */
static int32_t xspi_flash_ReadData(uint32_t addr, void *data, uint32_t cnt)
{
	if ( (addr & 0x3) != 0 )
	{
	    // The address is not 4-byte aligned
		return XSPI_FLASH_ERROR_ADDR_NOT_ALIGNED4;
	}

	if (!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if (flash_status.busy)
		return ARM_DRIVER_ERROR_BUSY;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
	{
		return ARM_DRIVER_ERROR;
	}

	if(xspic_engine_busy())
	{
		xSemaphoreGive(xspi_flash_lock_sem);
		return ARM_DRIVER_ERROR_BUSY;
	}

	flash_status.busy = 1;

    memcpy(data, (char*)(XSPI_XIP_BASE_ADDRESS+addr), cnt);

    if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR)
    {
    	return ARM_DRIVER_ERROR;
    }

    flash_status.busy = 0;
	xSemaphoreGive(xspi_flash_lock_sem);
	return ARM_DRIVER_OK;
}

/**
 * @brief	ProgramData (blocking) in the xSPI flash
 * @details Data from specified address and of specified length is written to the flash in DIRECT mode.
 *			Start address alignment is handled according to AXI bus requirements.
 * @param	addr  Data address
 *  		data  Pointer to a buffer containing the data to be programmed to Flash.
 *			cnt   Number of bytes to write
 * @return	Success/error code
 */
static int32_t xspi_flash_ProgramData(uint32_t addr, const void *data, uint32_t cnt)
{
	int32_t ret_sts=ARM_DRIVER_OK;

	if ( (addr & 0x3) != 0 )
	{
	    // The address is not 4-byte aligned
		return XSPI_FLASH_ERROR_ADDR_NOT_ALIGNED4;
	}

	if ( cnt < 4)
	{
		return ARM_DRIVER_ERROR;
	}

	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if( flash_status.busy )
		return ARM_DRIVER_ERROR_BUSY;

	if(! xspi_flash_is_sector_rw(addr/XSPI_FLASH_SECTOR_SIZE))
		return XSPI_FLASH_ERROR_SECTOR_RO;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
		return ARM_DRIVER_ERROR;

	if(xspic_engine_busy())
	{
		xSemaphoreGive(xspi_flash_lock_sem);
		return ARM_DRIVER_ERROR_BUSY;
	}

	flash_status.busy = 1;

	if( (ret_sts=xspic_stig_cmd_write_data( addr, data, cnt) != ARM_DRIVER_OK) )
	{
		LOG_INFO(LOG_MOD_XSPI, "xspic_stig_cmd_write_data failed, sts=%d\n", ret_sts);
		xSemaphoreGive(xspi_flash_lock_sem);
		return ret_sts;
	}

    if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR)
    {
    	return ARM_DRIVER_ERROR;
    }

	flash_status.busy = 0;
	xSemaphoreGive(xspi_flash_lock_sem);
	return ARM_DRIVER_OK;

}

/**
 * @brief	GetStatus Get Flash status.
 * @details The function ARM_Flash_GetStatus returns the current Flash interface status stored in the structure ARM_FLASH_STATUS.
 *
 * @param	none
 * @return	ARM_FLASH_STATUS
 */
static ARM_FLASH_STATUS xspi_flash_GetStatus(void)
{
	return flash_status;
}

/**
 * @brief	Get Flash initialization status.
 * @details
 *
 * @param	none
 * @return	ARM_FLASH_STATUS
 */
static bool xspi_flash_is_initialized(void)
{
	return xspi_flash_initialized;
}
/**
 * @brief	erase_sector (blocking)
 * @details This function erases a flash sector specified by the parameter addr
 *			Any address inside the sector is a valid address for the Sector Erase (SE) command
 * @param	addr  Sector address
 * @return	Success/error code
 */
static int32_t xspi_flash_erase_sector_blocking(uint32_t addr)
{

	int32_t ret_sts;

	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if( flash_status.busy )
		return ARM_DRIVER_ERROR_BUSY;

	if(! xspi_flash_is_sector_rw(addr/XSPI_FLASH_SECTOR_SIZE))
		return XSPI_FLASH_ERROR_SECTOR_RO;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
		return ARM_DRIVER_ERROR;

	if(xspic_engine_busy())
	{
		xSemaphoreGive(xspi_flash_lock_sem);
		return ARM_DRIVER_ERROR_BUSY;
	}

	flash_status.busy = 1;


	ret_sts = xspic_stig_cmd_erase(addr);

	if(ret_sts == ARM_DRIVER_OK)
	{
	    if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR)
	    	return ARM_DRIVER_ERROR;
	}

	flash_status.busy = 0;
	xSemaphoreGive(xspi_flash_lock_sem);
	return ret_sts;

}

/**
 * @brief	set_rw_sectors
 * @details All sectors from start_sector, (start_sector +num_of_sectors-1) sectors are marked as RW
 * @param	 start_sector            First sector of RW region
 *           num_of_sectors          RW region size (in sectors)
 * @return	Success/error code
 */
static int32_t xspi_flash_set_rw_sectors(uint32_t start_sector, uint32_t num_of_sectors)
{
	uint32_t sector_number;

	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if ((start_sector + num_of_sectors) > num_of_flash_sectors)
		return ARM_DRIVER_ERROR_PARAMETER;

	for (sector_number=start_sector; sector_number < (start_sector + num_of_sectors); sector_number++)
	{
		*(p_xspi_flash_sectors_rw + (sector_number>>3)) |= 1<<(sector_number%8);
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	flash_lock
 * @details in order to ensure there is no mutual interference caused between xSPI driver Erase and Program functionality and DIRECT mode READ,
 * 			call this API before starting direct reading
 * @param	 none
 * @return	Success/error code
 */
static int32_t xspi_flash_lock(void)
{
	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if( flash_status.busy )
		return ARM_DRIVER_ERROR_BUSY;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
	{
		return ARM_DRIVER_ERROR;
	}
	flash_status.busy = 1;


	return ARM_DRIVER_OK;
}

/**
 * @brief	flash_unlock
 * @details in order to ensure there is no mutual interference caused between xSPI driver Erase and Program functionality and DIRECT mode READ,
 * 			call this API when direct reading is completed
 * @param	 none
 * @return	Success/error code
 */
static int32_t xspi_flash_unlock(void)
{
	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	flash_status.busy = 0;

	xSemaphoreGive(xspi_flash_lock_sem);

	return ARM_DRIVER_OK;
}
static int32_t xspi_flash_read_id(uint32_t* p_id)
{
	*p_id = xspic_flash_id();
	return ARM_DRIVER_OK;
}

static int32_t xspi_flash_init_without_flash_attr(void)
{
	int32_t ret_sts;
	bool use_flash_attr=false;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
	{
		return ARM_DRIVER_ERROR;
	}

	flash_status.busy = 1;

	if( (ret_sts=xspic_init(&num_of_flash_sectors, use_flash_attr)) != ARM_DRIVER_OK)
	{
		flash_status.busy = 0;
		xSemaphoreGive(xspi_flash_lock_sem);
		return ret_sts;
		}
	if(num_of_flash_sectors == 0)
		num_of_flash_sectors = XSPI_FLASH_NUM_OF_SECTORS;

	p_xspi_flash_sectors_rw = (uint8_t *)malloc(num_of_flash_sectors>>3);		///Assumption: number of flash sectors is multiple of 8
	memset(p_xspi_flash_sectors_rw, 0, (num_of_flash_sectors>>3));

	xspi_flash_initialized = true;

	flash_status.busy = 0;

	xSemaphoreGive(xspi_flash_lock_sem);

	return ARM_DRIVER_OK;
}



/**
 * @brief	flash_lock_continuous_read
 * @details in order to ensure there is no mutual interference caused between xSPI driver Erase and Program functionality and DIRECT mode READ,
 * 			call this API before starting direct reading
 * 			In addition, this API configures flash to work in "continuous read" mode, in which sending read command byte (0xEB) is omitted
 * 			and only address is sent. Until this mode is disabled, flash assumes only read commands are sent from the host
 * @param	 none
 * @return	Success/error code
 */
static int32_t xspi_flash_lock_continuous_read(void)
{
	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	if( flash_status.busy )
		return ARM_DRIVER_ERROR_BUSY;

	if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE)
	{
		return ARM_DRIVER_ERROR;
	}
	flash_status.busy = 1;

	return (xspic_direct_enter_xip());
}

/**
 * @brief	flash_unlock_continuous_read
 * @details release flash lock and also disable "continuous read" mode of the flash *
 * @param	 none
 * @return	Success/error code
 */
static int32_t xspi_flash_unlock_continuous_read(void)
{
	if(!xspi_flash_initialized)
		return XSPI_FLASH_ERROR_NOT_INITIALIZED;

	int32_t ret = xspic_direct_exit_xip();

	flash_status.busy = 0;

	xSemaphoreGive(xspi_flash_lock_sem);

	return ret;
}
