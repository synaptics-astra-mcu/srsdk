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
 * @file	dev_uart.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the Uart Device
 *
 * @details
 */

#ifndef _DEV_UART_H_
#define _DEV_UART_H_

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

/**
 * @enum
 * @brief UART0 PIN MUX
 *
 */
typedef enum
{
	UART_PIN_MUX_RX_ONLY = 0,/**< UART_PIN_MUX_RX_ONLY */
	UART_PIN_MUX_RX_AND_TX   /**< UART_PIN_MUX_RX_AND_TX */
} t_en_UART_PIN_MUX;

/**
 * @struct
 * @brief UART0 Configuration
 *
 */
typedef struct
{
	uint32_t int_div;
	uint32_t frac_div;
}t_st_UART_CFG;

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
uint32_t 	dev_uart_open		(void*);
uint32_t 	dev_uart_close		(void);
void 		dev_uart_tx_data	(void*, uint32_t);
uint32_t 	dev_uart_rx_byte 	(void);
uint32_t 	dev_uart_rx_word	(void);

#ifdef __cplusplus
}
#endif

#endif /* _DEV_UART_H_ */
