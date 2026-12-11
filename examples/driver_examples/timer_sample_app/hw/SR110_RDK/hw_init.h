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
 * \file\tboard.h
 *
 * \brief\tContains board related initalizations
 */

#ifndef __HW_INIT_H__
#define __HW_INIT_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <stdint.h>
#include "sr110_device.h"
#include "pinmux.h"
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#if CONFIG_SERVICE_HOST_API_ENABLED
#include "host_api.h"
#endif /* CONFIG_SERVICE_HOST_API_ENABLED */

/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/
void app_pinmux_init(void);
void app_hw_mux_init(void);
void app_board_init(void);

#ifdef __cplusplus
}
#endif

#endif // __HW_INIT_H__
