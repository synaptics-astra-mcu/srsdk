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
 * @file	dev_i2cs.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the I2C slave Device
 *
 * @details
 */

#ifndef _DEV_I2CS_H_
#define _DEV_I2CS_H_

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
#define I2CS_ADDRESS 		(0x42) 	// Static address of the I2CS module
#define IOMUX_I2C_SLV_SDA 	(0x1) 	// IO MUX for Data pin
#define IOMUX_I2C_SLV_SCL 	(0x1) 	// IO MUX for Clock pin

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
uint32_t 	dev_i2cs_open			(void*);
uint32_t 	dev_i2cs_close			(void);
void 		dev_i2cs_tx_data		(void*, uint32_t);
uint32_t 	dev_i2cs_rx_byte 		(void);
uint32_t 	dev_i2cs_rx_word		(void);
void 		dev_i2cs_clr_rd_req_int	(void);
uint32_t 	dev_i2cs_is_lock		(void);
void 		i2cs_Handler			(void);

#ifdef __cplusplus
}
#endif

#endif /* _DEV_I2CS_H_ */
