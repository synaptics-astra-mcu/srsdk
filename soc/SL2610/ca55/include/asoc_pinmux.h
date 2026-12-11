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
#ifndef ASOC_PINMUX_H
#define ASOC_PINMUX_H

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

/*******************************************************************************
*                               Function declarations
*******************************************************************************/
/**
 * \brief Configure a GPIO pin function in pinmux
 * 
 * Supports GPIO 0-59 across multiple pinmux register blocks.
 * 
 * \param gpio_num GPIO number (0-59)
 * \param func_sel Function select value (0 = GPIO mode)
 * \return 0 on success, -1 on invalid GPIO number
 */
int32_t asoc_pinmux_set_gpio_function(uint32_t gpio_num, uint8_t func_sel);

#ifdef __cplusplus
}
#endif

#endif // ASOC_PINMUX_H