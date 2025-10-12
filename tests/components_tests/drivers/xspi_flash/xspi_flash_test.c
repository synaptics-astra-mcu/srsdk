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
* @file  xspi_flash_test.c
*
* @brief unit test for xspi_flash
*
*/

//#define ENABLE_RUN_FROM_FLASH
#ifdef ENABLE_RUN_FROM_FLASH

#include <stdint.h>

#define i_gpio_0_DW_apb_gpio_addr_block_BaseAddress 0x58110000
#define i_gpio_0_GPIO_SWPORTA_DR				(i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x0)
#define i_gpio_0_GPIO_SWPORTA_DDR				(i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x4)

#define FLASH_CODE								__attribute__( ( section( "flash_code" ) ) )


FLASH_CODE void enable_GPIO(uint32_t gpio_num)
{
    uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR;

    *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR = reg_value | (1 << gpio_num);      //0x1 (OUT): Output Direction
}

FLASH_CODE void toggle_GPIO(uint32_t gpio_num)
{
    uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR;

    reg_value ^= 1 << gpio_num;
    *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR = reg_value;
}


FLASH_CODE uint32_t test_func1(void)
{
    uint32_t i;

    enable_GPIO(2);
    for (i = 0; i < 5; i++)
    {
        toggle_GPIO(2);
    }
    return 1;
}

/*
 This code should be added in scatter file sr100_hw_s.sct

LR_FLASH 0x60030000 ALIGN 16
{
    ER_CODE_FLASH +0 ALIGN 16
    {
         *.o  (flash_code)
    }
}

XSPI area should be defined with attribute "EXECUTE_PERMITTED" in mpu_regions_table
    {   (XSPI_XIP_BASE_ADDRESS & MPU_ADDR_MASK)         |   MPU_NON_SHAREABLE   |   MPU_RW_ANY  |   MPU_EXECUTE_PERMITTED,      (XSPI_XIP_END_ADDRESS & MPU_ADDR_MASK)          |   MPU_ATTR_INDX(MPU_ATTR_2)   |	MPU_PRIVILEGED_EXECUTE_PERMITTED        |	MPU_REGION_ENABLED},
//	{   (XSPI_XIP_BASE_ADDRESS & MPU_ADDR_MASK)         |   MPU_NON_SHAREABLE   |   MPU_RW_ANY  |   MPU_EXECUTE_NEVER,      (XSPI_XIP_END_ADDRESS & MPU_ADDR_MASK)              |   MPU_ATTR_INDX(MPU_ATTR_2)   |	MPU_PRIVILEGED_EXECUTE_NEVER        |	MPU_REGION_ENABLED},

*/
#endif // ENABLE_RUN_FROM_FLASH


/*************************************************************************************************************************/

//****************************** Include files *********************************

#include "xspi_flash_internal.h"
#include "xspic.h"
#include "xspi_flash_test.h"
#include "logger.h"
#include "xspi_flash.h"
#include "cache.h"

//**************************** Macro definitions *******************************

//Erase and Program tests
#define RW_SECTOR								0x70


//**************************** Function definitions ****************************

/**
 * @brief test xspi flash API functions
 *
 * @return ARM_DRIVER_OK
 */
void xspi_flash_test(void)
{
    int32_t sts;
    volatile uint32_t readflashdata_XIP[24];
    volatile uint32_t readword;
    volatile uint32_t readwordXIP=0x12345678;
    volatile uint32_t readwordXIP1=0x98765432;
    volatile uint32_t readwordXIP_unlock=0x12345678;
    volatile uint32_t readwordXIP1_unlock=0x98765432;
    //volatile uint8_t readbyteXip;
    uint8_t readflashdata256[256] = {0};
    uint8_t flashdata256[256];
    uint32_t i;

    cache_disable(CACHE_TYPE_DATA);
    
    for (i = 0; i <= 255; i++)
        flashdata256[i]=(uint8_t)i;

    sts = p_xspi_flash->aux.set_rw_sectors(0, 512);

    LOG_INFO(LOG_MOD_XSPI, "xspi_flash_test XIP\n");

    //read in regular mode
    memset(readflashdata256, 0, sizeof(readflashdata256));
    sts = p_xspi_flash->cmsis.ReadData(0, readflashdata256, 24);

    readword = hw_reg_read(XSPI_XIP_BASE_ADDRESS);

    //erase_sector_blocking
    {
        memset(readflashdata256, 0, sizeof(readflashdata256));
        sts = p_xspi_flash->cmsis.ReadData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, readflashdata256, 256);

        sts = p_xspi_flash->aux.erase_sector_blocking(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE);

        if (sts == ARM_DRIVER_OK)
        {
            sts = p_xspi_flash->cmsis.ReadData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, readflashdata256, 256);	//read FF

            sts = p_xspi_flash->cmsis.ProgramData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, flashdata256, 256);
            if (sts == ARM_DRIVER_OK)
            {
                memset(readflashdata256, 4, sizeof(readflashdata256));
                sts = p_xspi_flash->cmsis.ReadData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, readflashdata256, 256);
            }
        }
    }
#if 0
    //switch to continuous
    sts = p_xspi_flash->aux.lock_continuous_read();

    readwordXIP = hw_reg_read(XSPI_XIP_BASE_ADDRESS);
    readwordXIP1 = hw_reg_read(XSPI_XIP_BASE_ADDRESS);

    memset(readflashdata_XIP, 0, sizeof(readflashdata_XIP));
    memcpy(readflashdata_XIP, (void*)(0x60000000), sizeof(readflashdata_XIP));

    sts = p_xspi_flash->aux.unlock_continuous_read();

    //read in regular mode
    memset(readflashdata, 0, sizeof(readflashdata));
    sts = p_xspi_flash->cmsis.ReadData(0, readflashdata, 24);

    readwordXIP_unlock = hw_reg_read(XSPI_XIP_BASE_ADDRESS+0x5C);
    readwordXIP1_unlock = hw_reg_read(XSPI_XIP_BASE_ADDRESS+0x34);

    //erase_sector_blocking
    sts = p_xspi_flash->aux.erase_sector_blocking(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE);

    if (sts == ARM_DRIVER_OK)
    {
        sts = p_xspi_flash->cmsis.ReadData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, readflashdata, 24);	//readflashdata16 FF
        sts = p_xspi_flash->cmsis.ProgramData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, flashdata256, 256);
        memset(readflashdata256, 4, sizeof(readflashdata256));
        sts = p_xspi_flash->cmsis.ReadData(RW_SECTOR*XSPI_FLASH_SECTOR_SIZE, readflashdata256, 48);
    }
#endif
    cache_enable(CACHE_TYPE_DATA);
}
