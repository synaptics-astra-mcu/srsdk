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
 * \file    i2c_test.h
 *
 * \brief   This file contains exported definitions and function declarations
 *          of the I2C driver unit test
 */

#ifndef _I2C_TEST_H_
#define _I2C_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "i2c.h"

//**************************** Macro definitions *******************************

typedef enum
{
    I2C_TEST_RC_OK = 0,
    I2C_TEST_RC_FAIL = 1
}i2c_test_rc;

#define I2C_TEST_VALID_INSTANCE                 I2CM0

#define I2C_TEST_TX_TIMEOUT                     1000000	// 10000	// 10 sec
#define I2C_TEST_RX_TIMEOUT                     1000000	// 10000	// 10 sec
/* Used with i2c slave test cases */
#define I2C_TEST_DEFAULT_TARGET_ADDR            0x42
#define I2C_TEST_10BIT_TARGET_ADDR              0x221
#define I2C_TEST_RESERVED_TARGET_ADDR           0x3E

#define I2C_TEST_TARGET_ADDRESS                 0x20
#define NUM_TEST_CASES                          6

//*************************** Function declarations ****************************

/**
 * @brief	Configure the I2C master pin muxing
 * @return	none
 */
void i2c_test_config_mux(void);

/**
 * \brief	Test init/deinit of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_init_uninit(void);

/**
 * \brief	Set transfer speed for the selected I²C instance
 * \param	inst_id - I²C instance ID
 * \param	transfer_speed - Desired I²C transfer speed
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_set_inst_transfer_speed(i2c_instance_en inst_id, i2c_speed_en transfer_speed);

/**
 * \brief	Test I²C initialization and setup
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_init_setup(void);

/**
 * \brief	Test I²C deinitialization and cleanup
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_deinit_setup(void);

/**
 * \brief	Test enabling and disabling the I²C controller
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_enable_disable(void);

/**
 * \brief	Test setting and getting I²C controller configuration
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_set_get_controller_config(void);

/**
 * \brief	Test setting and getting I²C target address
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_set_get_target_address(void);

/**
 * \brief	Test single-byte read/write in blocking mode
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_single_byte_read_write_blocking(void);

/**
 * \brief	Test single-byte read/write in non-blocking mode
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_single_byte_read_write_non_blocking(void);

/**
 * \brief	Test multi-byte read/write in blocking mode with buffer
 * \param	buffer - Pointer to data buffer
 * \param	size - Number of bytes to transfer
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_read_write_blocking(uint8_t *buffer, uint32_t size);

/**
 * \brief	Test multi-byte read/write in non-blocking mode with buffer
 * \param	buffer - Pointer to data buffer
 * \param	size - Number of bytes to transfer
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_read_write_non_blocking(uint8_t *buffer, uint32_t size);

/**
 * \brief	Test multi-byte transfer using blocking mode
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_blocking(void);

/**
 * \brief	Test multi-byte transfer using non-blocking mode
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_non_blocking(void);

/**
 * \brief	Test scanning I²C bus for active devices
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_scan_bus(void);

/**
 * \brief	Test I²C API with invalid parameters
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif

#endif	// _I2C_TEST_H_
