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
 * @file io_access_files.c
 * @brief file path and names for simulation registers that use them
 *
 */

#ifndef IO_ACCESS_FILES_H
#define IO_ACCESS_FILES_H

#define IO_ACCESS_UART_0_TX_FILE_NAME			"c:\\temp\\uart_0_tx_output.bin"
#define IO_ACCESS_UART_0_RX_FILE_NAME			"c:\\temp\\uart_0_rx_input.bin"
#define IO_ACCESS_UART_1_TX_FILE_NAME			"c:\\temp\\uart_1_tx_output.bin"
#define IO_ACCESS_UART_1_RX_FILE_NAME			"c:\\temp\\uart_1_rx_input.bin"
#define IO_ACCESS_UART_LP_TX_FILE_NAME			"c:\\temp\\uart_lp_tx_output.bin"
#define IO_ACCESS_UART_LP_RX_FILE_NAME			"c:\\temp\\uart_lp_rx_input.bin"

#define IO_ACCESS_I2C_M0_TX_FILE_NAME			"c:\\temp\\i2c_m0_tx_output.bin"
#define IO_ACCESS_I2C_M0_RX_FILE_NAME			"c:\\temp\\i2c_m0_rx_input.bin"
#define IO_ACCESS_I2C_M1_TX_FILE_NAME			"c:\\temp\\i2c_m1_tx_output.bin"
#define IO_ACCESS_I2C_M1_RX_FILE_NAME			"c:\\temp\\i2c_m1_rx_input.bin"
#define IO_ACCESS_I2C_S_TX_FILE_NAME			"c:\\temp\\i2c_s_tx_output.bin"
#define IO_ACCESS_I2C_S_RX_FILE_NAME			"c:\\temp\\i2c_s_rx_input.bin"

#define IO_ACCESS_I2S_TX_FILE_NAME			    "c:\\temp\\i2s_tx_output.bin"
#define IO_ACCESS_I2S_RX_FILE_NAME			    "c:\\temp\\i2s_rx_input.bin"

#define IO_ACCESS_SPI_TX_FILE_NAME			    "c:\\temp\\spi_tx_output.bin"
#define IO_ACCESS_SPI_RX_FILE_NAME			    "c:\\temp\\spi_rx_input.bin"

#endif // IO_ACCESS_FILES_H
