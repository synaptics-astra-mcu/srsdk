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
 * \file	uart_test.h
 * \brief	This file contains exported definitions and function declarations
 * 		 	of the UART driver unit test
 */

#ifndef _UART_TEST_H_
#define _UART_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "uart.h"

//**************************** Macro definitions *******************************

enum uart_test_rc
{
    UART_TEST_RC_OK = 0,
    UART_TEST_RC_FAIL = 1
};

#define UART_BAUD_RATE_MAX_DEVIATION        0.02        ///< 2% deviation
#define UART_TEST_TX_TIMEOUT                4000       // 4 sec
#define UART_TEST_RX_TIMEOUT                4000       // 4 sec
#define UART_TEST_DEFAULT_DATA_BITS         UART_CHAR_LEN_EIGHT
#define UART_TEST_DEFAULT_STOP_BITS         UART_STOP_BITS_ONE
#define UART_TEST_DEFAULT_PARITY            UART_PARITY_NONE
#define UART_TEST_DEFAULT_BAUD_RATE         CONFIG_MODULE_UART_HIGH_BAUD_RATE
#define UART_TEST_INVALID_UART_ID           0xF
#define UART_RX_SIZE                        2500
#define UART_TEST_DATA_RECIEVE_SIZE         1892

#define LP_UART_TX_FIFO_LEN                 256         ///< LP module Tx FIFO size in bytes
#define LP_UART_RX_FIFO_LEN                 256         ///< LP module Rx FIFO size in bytes

/* Invalid test parameter values */
#define UART_TEST_VALID_INSTANCE_ID         UART0
#define UART_TEST_ERROR_STOP_BITS           3                /* Valid range: 0 to 2 */
#define UART_TEST_ERROR_PARITY              3                /* Valid range: 0 to 2 */
#define UART_TEST_ERROR_CHAR_LEN            3                /* Valid range: 0 to 2 */
#define UART_TEST_ERROR_BAUD_RATE           7250000          /* Valid range: as per supported baud rates */

//*************************** Function declarations ****************************

/**
 * @brief	Configure the UART pin muxing
 * @return	none
 */
void uart_test_config_mux(void);

/**
 * \brief Set the baud rate for a specific UART instance
 * \param inst_id UART instance ID (e.g., UART0, UART1)
 * \param baud_rate Desired baud rate to configure (e.g., 115200, 3000000)
 * \return UART_OK on success, error code otherwise
 */
uint32_t uart_set_inst_baud_rate(uint32_t inst_id, uint32_t baud_rate);

/**
 * \brief Initialize and deinitialize the UART instance to test basic setup/teardown
 * \return UART_OK on success, UART_TEST_RC_FAIL on failure
 */
uint32_t uart_test_init_uninit(void);

/**
 * \brief Perform a blocking transmit test on the selected UART instance
 * \return UART_OK on success, UART_TEST_RC_FAIL on failure
 */
uint32_t uart_test_tx_blocking(void);

/**
 * \brief Perform a blocking receive test on the selected UART instance
 * \return UART_OK on success, UART_TEST_RC_FAIL on failure
 */
uint32_t uart_test_rx_blocking(void);

/**
 * \brief Perform a non-blocking transmit test on the selected UART instance
 * \return UART_OK on success, UART_TEST_RC_FAIL on failure
 */
uint32_t uart_test_tx_nonblocking(void);

/**
 * \brief Perform a non-blocking receive test on the selected UART instance
 * \return UART_OK on success, UART_TEST_RC_FAIL on failure
 */
uint32_t uart_test_rx_nonblocking(void);

/**
 * \brief Run all defined UART test cases in sequence
 * \return UART_OK if all cases pass, UART_TEST_RC_FAIL if any fail
 */
uint32_t uart_test_run_all_cases(void);

/**
 * \brief   Test UART API behavior with invalid parameters
 * \return  UART_TEST_RC_OK if all error conditions are handled correctly,
 *          UART_TEST_RC_FAIL if any error check fails
 */
uint32_t uart_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif
#endif	// _UART_TEST_H_
