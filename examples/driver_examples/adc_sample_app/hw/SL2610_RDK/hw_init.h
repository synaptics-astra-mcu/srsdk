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

#ifndef __HW_INIT_H__
#define __HW_INIT_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include <stdint.h>
#include "sl2610_device.h"
#include "pinmux.h"

/*******************************************************************************
 *                             Function Prototypes
 ******************************************************************************/

/**
 * \brief Configure GPIO pin multiplexing for the ADC sample application.
 *
 * Programs the base pin configuration table (UART, XSPI) and then applies
 * board-revision-specific UART remaps based on the SW_STRAP0 bit.
 */
void app_pinmux_init(void);

/**
 * \brief Configure hardware mux routing (board-level).
 */
void app_hw_mux_init(void);

/**
 * \brief Full board initialization: pinmux + board_init().
 *
 * Must be called from main() before starting the RTOS scheduler.
 */
void app_board_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __HW_INIT_H__ */
