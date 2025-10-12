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
 * @file	dev_spis.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the SPI slave Device
 *
 * @details
 */

#ifndef _DEV_SPIS_H_
#define _DEV_SPIS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdint.h>

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define IOMUX_SPI_SLV_MISO 	(0x2)
#define IOMUX_SPI_SLV_MOSI 	(0x2)
#define IOMUX_SPI_SLV_CLK 	(0x1)
#define IOMUX_SPI_SLV_CS 	(0x1)

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
uint32_t 	dev_spis_open		(void*);
uint32_t 	dev_spis_close		(void);
void 		dev_spis_tx_data	(void*, uint32_t);
uint32_t 	dev_spis_rx_byte 	(void);
uint32_t 	dev_spis_rx_word	(void);

#ifdef __cplusplus
}
#endif

#endif /* _DEV_SPIS_H_ */
