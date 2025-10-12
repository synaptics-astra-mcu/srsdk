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
 * \file	spi_test.h
 *
 * \brief	This file contains exported definitions and function declarations
 * 		 	of the SPI driver unit test
 *
 * \details
 */

#ifndef _SPI_TEST_H_
#define _SPI_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include "spi.h"

//**************************** Macro definitions *******************************

#define MAX_TRANSFER_SIZE                          4096
#define SPI_TEST_FRAME_SIZE                        32
#define SPI_TEST_CLOCK_FREQ                        1000             /* 1 MHz */
#define SPI_TEST_TRANSFER_TIMEOUT                  1000             /* 1 MHz */
#define SPI_TEST_CLOCK_MODE                        SPI_CPHA0_CPOL0
#define SPI_TEST_PERIPHERAL_NUM                    1
#define SPI_PORT_SELECT_PORT_B                     0x07

enum spi_test_rc
{
    SPI_TEST_RC_OK = 0,
    SPI_TEST_RC_FAIL = 1
};

//*************************** Function declarations ****************************

/**
 * \brief	Configure the SPI Pin mux
 * \return	none
 */
void spi_test_config_mux(void);

/**
 * \brief   Initialize and immediately deinitialize the SPI module.
 *
 * \details This test verifies that SPI initialization and deinitialization APIs
 *          work without errors, and that the driver handles repeated calls safely.
 *
 * \return  SPI_TEST_RC_OK on success, SPI_TEST_RC_FAIL otherwise.
 */
uint32_t spi_test_init_uninit(void);

/**
 * \brief   Enable and disable the SPI module.
 *
 * \details This test checks the behavior of the SPI driver when enabling and
 *          disabling the SPI controller and peripheral, ensuring the driver
 *          transitions states correctly.
 *
 * \return  SPI_TEST_RC_OK on success, SPI_TEST_RC_FAIL otherwise.
 */
uint32_t spi_test_enable_disable(void);

/**
 * \brief   Set and get SPI controller configuration.
 *
 * \details This test sets the SPI controller configuration parameters and
 *          verifies them using the corresponding get APIs to ensure correct
 *          register updates.
 *
 * \return  SPI_TEST_RC_OK on success, SPI_TEST_RC_FAIL otherwise.
 */
uint32_t spi_test_set_get_config(void);

/**
 * \brief   Perform transmit and receive SPI transfer.
 *
 * \details This test performs a standard blocking transfer using the current
 *          SPI test configuration and validates the data integrity between
 *          controller and peripheral.
 *
 * \return  SPI_TEST_RC_OK on success, SPI_TEST_RC_FAIL otherwise.
 */
uint32_t spi_test_send_receive(void);

/**
 * \brief	select the SPI transfer type and length to test
 * \return	UART_TEST_RC_OK/FAIL
 */
uint32_t spi_test_set_params(spi_xfer_mode_en contoller_transfer_type,\
    spi_xfer_mode_en peripheral_transfer_type, uint32_t transfer_length, bool ctrl_non_blocking);

/**
 * \brief	Test initialize and prepare environment
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_init_setup(void);

/**
 * \brief	Test de-initialize SPI instance
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_deinit_setup(void);

/**
 * \brief	select the SPI instance to test
 * \return	SPI_TEST_RC_OK/FAIL
 */
void spi_test_set_instance(spi_instance_en inst_id);

/**
 * \brief	select the SPI clk mode to test
 * \return	SPI_TEST_RC_OK/FAIL
 */
void spi_test_set_clock_mode(spi_sclk_mode_en clk_mode);

/**
 * \brief	Test SPI API with invalid parameters
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif

#endif	// _SPI_TEST_H_
