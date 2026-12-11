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
 * \file	asoc_pinmux.c
 *
 * \brief	ASOC Pinmux Driver
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "asoc_pinmux.h"

/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief Configure a GPIO pin function in pinmux
 * 
 * \param gpio_num GPIO number (0-59)
 * \param func_sel Function select value (0 = GPIO mode)
 * \return 0 on success, -1 on invalid GPIO
 */
int32_t asoc_pinmux_set_gpio_function(uint32_t gpio_num, uint8_t func_sel)
{
    uint32_t bus_offset;
    uint32_t start_gpio_in_bus;
    uintptr_t reg_addr;
    uint32_t bit_pos;
    uint32_t reg_val;
    uint32_t field_mask;

    /* Determine register block, base address, and bit position */
    switch (gpio_num) {
        case 23 ... 32:
            bus_offset = RA_Gbl_pinmux_cntl_bus;
            start_gpio_in_bus = 23;
            break;
            
        case 33 ... 42:
            bus_offset = RA_Gbl_pinmux_cntl_bus1;
            start_gpio_in_bus = 33;
            break;
            
        case 43 ... 52:
            bus_offset = RA_Gbl_pinmux_cntl_bus2;
            start_gpio_in_bus = 43;
            break;
            
        case 53 ... 59:
            bus_offset = RA_Gbl_pinmux_cntl_bus3;
            start_gpio_in_bus = 53;
            break;
            
        case 0 ... 2:
            bus_offset = RA_Gbl_pinmux_cntl_bus3;
            start_gpio_in_bus = 0;
            break;
            
        case 3 ... 12:
            bus_offset = RA_Gbl_pinmux_cntl_bus4;
            start_gpio_in_bus = 3;
            break;

        case 13 ... 22:
            bus_offset = RA_Gbl_pinmux_cntl_bus5;
            start_gpio_in_bus = 13;
            break;
            
        default:
            return -1;
    }

    /* Calculate bit position and register offset, register address*/
    bit_pos = ((gpio_num - start_gpio_in_bus) * 3) % 32;
    reg_addr = SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + bus_offset);

    /* Read-modify-write the register */
    field_mask = 0x7 << bit_pos;
    reg_val = hw_reg_read(reg_addr);
    reg_val &= ~field_mask;
    reg_val |= (func_sel & 0x7) << bit_pos;
    hw_reg_write(reg_addr, reg_val);

    LOG_DEBUG(LOG_MOD_PINMUX, "GPIO%u configured as MODE_%u\n", gpio_num, func_sel);

    return 0;
}