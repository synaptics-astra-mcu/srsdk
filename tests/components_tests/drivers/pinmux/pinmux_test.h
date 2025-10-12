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
 * \file	pinmux_test.h
 *
 * \brief	This file contains function declarations of the GPIO driver unit tests
 */
#ifndef _PINMUX_TEST_H_
#define _PINMUX_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "pinmux.h"

//**************************** Macro definitions *******************************

enum pinmux_test_rc
{
    PINMUX_TEST_RC_OK = 0,
    PINMUX_TEST_RC_FAIL = 1
};

/* Constants and macros */
#define TEST_PIN_NAME                    CIU_VSYNC
#define TEST_PIN_FUNCTION                CIU_VSYNC__GPIO4
#define TEST_GPIO_PORT                   GPIO_PORT0
#define TEST_GPIO_PIN                    GPIO_4
#define INVALID_PIN_NUM                  PINMUX_BALL_NAME_LAST

/* Invalid pinmux electrical configurations */
#define PINMUX_INVALID_DRIVE_STRENGTH    4U
#define PINMUX_INVALID_PULL_TYPE         4U
#define PINMUX_INVALID_ELEC_PARAM        (pinmux_elec_params_en)99

#define TEST_GPIO_OUT_EN_TRUE            true
#define TEST_GPIO_OUT_EN_FALSE           false
#define TEST_GPIO_INT_EN_TRUE            true
#define TEST_GPIO_INT_EN_FALSE           false
#define TEST_GPIO_INT_MASK_TRUE          true
#define TEST_GPIO_INT_MASK_FALSE         false
#define TEST_GPIO_EDGE_INT_TRUE          true
#define TEST_GPIO_EDGE_INT_FALSE         false
#define TEST_GPIO_BOTH_EDGE_INT_TRUE     true
#define TEST_GPIO_BOTH_EDGE_INT_FALSE    false
#define TEST_GPIO_LEVEL_HIGH             GPIO_INT_LEVEL_HIGH
#define TEST_GPIO_LEVEL_LOW              GPIO_INT_LEVEL_LOW
#define TEST_GPIO_DEBOUNCE_TRUE          true
#define TEST_GPIO_DEBOUNCE_FALSE         false

//*************************** Function Declarations ****************************

/**
 * \brief Test setting a function for a single pin
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_set_func(void);

/**
 * \brief Test setting an attribute for a single pin
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_set_config(void);

/**
 * \brief Test getting a certain pin's current function
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_get_func(void);

/**
 * \brief Test getting different attributes of a single pin
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_get_config(void);


/**
 * \brief Test configuring a pin using pinmux_config_all
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_set_config_all(void);

/**
 * \brief Test configuring multiple pins using pinmux_config_all_mult
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_set_config_all_mult(void);

/**
 * \brief Test: Set/Get enable_hold + GPIO write/read (Output)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_hold_enable(void);

/**
 * \brief Test: Set/Get drive_strength + GPIO write/toggle (Output)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_drive_strength(void);

/**
 * \brief Test: Set/Get enable_input + GPIO read (Input)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_input_enable(void);

/**
 * \brief Test: Set/Get pull_type (pull-up) + GPIO read (Input)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_pull_up(void);

/**
 * \brief Test: Set/Get pull_type (pull-down) + GPIO read (Input)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_pull_down(void);

/**
 * \brief Test: Set/Get pull_type (disabled) + GPIO read (Input)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_pull_disabled(void);

/**
 * \brief Test: Set/Get slew rate + GPIO toggle (Output)
 *
 * \return Pass/fail status
 */
int32_t pinmux_test_slew_rate(void);

/**
 * \brief Test: Invalid parameter handling in pinmux APIs
 *
 * \details This test verifies that the pinmux driver correctly detects and returns
 *          errors when provided with invalid pin or function parameters.
 *          Scenarios include mismatched pin-function encodings and unsupported function indices.
 *
 * \return Pass/fail status
 */
uint32_t pinmux_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif


#endif /* _PINMUX_TEST_H_ */
