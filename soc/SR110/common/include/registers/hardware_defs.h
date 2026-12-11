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
 * @file	hardware_defs.h
 *
 * @brief	This file contains HW definitions for SR100-B0 chip main SoC peripherals
 *
 * @details
 */

#ifndef _HARDWARE_DEFS_H_
#define _HARDWARE_DEFS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 *  I2C FIFO sizes
 */
#define I2CM_TX_FIFO_LEN						32			///< I2C0/1 Tx FIFO size in bytes
#define I2CM_RX_FIFO_LEN						32			///< I2C0/1 Rx FIFO size in bytes
#define I2CS_TX_FIFO_LEN						64			///< I2C2 Tx FIFO size in bytes
#define I2CS_RX_FIFO_LEN						64			///< I2C2 Rx FIFO size in bytes

/**
 *  I2C0 pin-mux registers
 */
#define I2C_SDACNTL_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_OFFSET)
#define I2C_SCLCNTL_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_OFFSET)

/**
 *  HW semaphore definitions
 */
#define HW_SEM_NUMBER_OF_SEMAPHORES				4

/**
 *  AON definitions
 */
#define AON_I2CS_DEFAULT_OWN_ADDR				0x41

#ifdef __cplusplus
}
#endif

#endif // _HARDWARE_DEFS_H_
