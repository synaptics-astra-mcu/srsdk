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
 * @file	dev_i3cs.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the I3C slave Device
 *
 * @details
 */

#ifndef _DEV_I3CS_H_
#define _DEV_I3CS_H_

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
#define I3CS_LEGACY_I2CS_ADDRESS 	(0x48) // I3CS static address
#define IOMUX_I3C_SLV_SDA 			(0x1)  // Data pin
#define IOMUX_I3C_SLV_SCL 			(0x1)  // Clock pin
/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
uint32_t 	dev_i3cs_open					(void*);
uint32_t 	dev_i3cs_close					(void);
void 		dev_i3cs_tx_data				(void*, uint32_t);
uint32_t 	dev_i3cs_rx_byte 				(void);
uint32_t 	dev_i3cs_rx_word				(void);
uint32_t 	dev_i3cs_is_lock				(void);
void 		dev_i3cs_send_tx_response_cmd	(void);

#ifdef __cplusplus
}
#endif

#endif /* _DEV_I3CS_H_ */
