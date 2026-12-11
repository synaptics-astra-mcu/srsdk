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

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "board.h"
#include "hw_init.h"

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/

void app_hw_mux_init(void)
{
    /* UART mux configuration */
    board_config_uart_port();

#if CONFIG_MODULE_I2C_ENABLED
    /* Mux configuration for I2C master */
    board_config_i2c_mux();
#endif
}

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/

/**
 * \brief Call this in SDK boot to apply pinmux configuration.
 */
void app_pinmux_init(void)
{
    /* DMA sample app does not need default pinmux init, only board mux setup. */
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
