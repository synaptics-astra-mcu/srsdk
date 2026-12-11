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
 * \file	asoc_gpio.c
 *
 * \brief	ASOC GPIO Driver
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "asoc_gpio.h"

/******************************************************************************
*                             Function definitions
******************************************************************************/
int32_t asoc_gpio_set_output(uint32_t port, uint32_t pin, bool level)
{
    uint32_t asoc_gpio_reg_base;
    uintptr_t asoc_gpio_reg;
    uint32_t asoc_gpio_reg_val;

    if (pin >= ASOC_GPIO_PINS_PER_PORT) {
        LOG_ERROR(LOG_MOD_GPIO, "Invalid GPIO pin %u for port %u\n", pin, port);
        return -1;
    }

    switch (port) {
        case ASOC_GPIO_PORT0:
            asoc_gpio_reg_base = MEMMAP_GPIO0_REG_BASE_ADDRESS;
            break;
        case ASOC_GPIO_PORT1:
            asoc_gpio_reg_base = MEMMAP_GPIO1_REG_BASE_ADDRESS;
            break;
        default:
            LOG_ERROR(LOG_MOD_GPIO, "Unsupported ASOC GPIO port %u\n", port);
            return -1;
    }

    /* Set DDR to output */
    asoc_gpio_reg = SOCREG_REGION(asoc_gpio_reg_base + ASOC_GPIO_DDR_OFFSET);
    asoc_gpio_reg_val = hw_reg_read(asoc_gpio_reg);
    asoc_gpio_reg_val |= (1 << pin);
    hw_reg_write(asoc_gpio_reg, asoc_gpio_reg_val);

    /* Set DR to level */
    asoc_gpio_reg = SOCREG_REGION(asoc_gpio_reg_base + ASOC_GPIO_DR_OFFSET);
    asoc_gpio_reg_val = hw_reg_read(asoc_gpio_reg);
    if (level) {
        asoc_gpio_reg_val |= (1 << pin);
    } else {
        asoc_gpio_reg_val &= ~(1 << pin);
    }
    hw_reg_write(asoc_gpio_reg, asoc_gpio_reg_val);

    LOG_DEBUG(LOG_MOD_GPIO, "Set ASOC GPIO port %u pin %u to level %u\n", port, pin, level);
    
    return 0;
}
