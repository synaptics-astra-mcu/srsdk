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
#ifndef ASOC_GPIO_H
#define ASOC_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "logger.h"
#include "global.h"
#include "klamath_memmap.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/
#define ASOC_GPIO_DR_OFFSET 0x0
#define ASOC_GPIO_DDR_OFFSET 0x4
#define ASOC_GPIO_PINS_PER_PORT 32

typedef enum {
    ASOC_GPIO_PORT0 = 0,
    ASOC_GPIO_PORT1 = 1,
    ASOC_GPIO_COUNT
} asoc_gpio_port;

/*******************************************************************************
*                               Function declarations
*******************************************************************************/
/**
 * \brief Set GPIO pin as output and drive HIGH or LOW
 * 
 * \param port GPIO port (ASOC_GPIO_PORT0 or ASOC_GPIO_PORT1)
 * \param pin GPIO pin bit position (0-31)
 * \param level 1 = HIGH, 0 = LOW
 * \return 0 on success, -1 on error
 */
int32_t asoc_gpio_set_output(uint32_t port, uint32_t pin, bool level);

#ifdef __cplusplus
}
#endif

#endif // ASOC_GPIO_H