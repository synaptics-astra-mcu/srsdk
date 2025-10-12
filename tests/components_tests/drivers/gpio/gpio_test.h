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
 * \file	gpio_test.h
 *
 * \brief	This file contains function declarations of the GPIO driver unit tests
 */
#ifndef _GPIO_TEST_H_
#define _GPIO_TEST_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "gpio.h"

enum en_gpio_test_return_code
{
    GPIO_TEST_RC_OK = 0,
    GPIO_TEST_RC_FAIL
};

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/
/**
 * \addtogroup group_gpio_sample_app_macro_definitions
 * \{
 * \brief Macro Definitions for GPIO sample application
 */
#define READ_PORT0_PIN                                  GPIO_14
#define READ_PORT1_PIN                                  GPIO_41
#define WRITE_PORT0_PIN                                 GPIO_19
#define WRITE_PORT1_PIN                                 GPIO_40

#define READ_PORT0_PIN_NAME                             CIU_D7
#define READ_PORT1_PIN_NAME                             CLKOUT0
#define WRITE_PORT0_PIN_NAME                            I2S_DO
#define WRITE_PORT1_PIN_NAME                            CLK32K_IN_PIN

#define READ_PORT0_PIN_FUNCTION                         CIU_D7__GPIO14
#define READ_PORT1_PIN_FUNCTION                         CLKOUT0__GPIO41
#define WRITE_PORT0_PIN_FUNCTION                        I2S_DO__GPIO19
#define WRITE_PORT1_PIN_FUNCTION                        CLK32K_IN_PIN__GPIO40

#define DAP_TEST_PIN_COUNT                              2
#define GPIO_PIN_TEST_COUNT                             4            /* Number of GPIO pins to test */
#define TOGGLE_COUNT                                    4
#define FIVE_PIN_TOGGLE                                 5
#define DEFAULT_STACK_DEPTH                             (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY                        (tskIDLE_PRIORITY + 1)

#define GPIO_TEST_OUT_EN_TRUE                           true
#define GPIO_TEST_OUT_EN_FALSE                          false
#define GPIO_TEST_INT_EN_TRUE                           true
#define GPIO_TEST_INT_EN_FALSE                          false
#define GPIO_TEST_INT_MASK_TRUE                         true
#define GPIO_TEST_INT_MASK_FALSE                        false
#define GPIO_TEST_EDGE_INT_TRUE                         true
#define GPIO_TEST_EDGE_INT_FALSE                        false
#define GPIO_TEST_BOTH_EDGE_INT_TRUE                    true
#define GPIO_TEST_BOTH_EDGE_INT_FALSE                   false
#define GPIO_TEST_LEVEL_HIGH                            GPIO_INT_LEVEL_HIGH
#define GPIO_TEST_LEVEL_LOW                             GPIO_INT_LEVEL_LOW
#define GPIO_TEST_DEBOUNCE_TRUE                         true
#define GPIO_TEST_DEBOUNCE_FALSE                        false

#define GPIO_TEST_VALID_INSTANCE_ID                     GPIO_PORT1
#define GPIO_TEST_INVALID_LEVEL                         2
#define GPIO_TEST_VALID_PIN                             GPIO_41
#define GPIO_TEST_INVALID_PIN                           GPIO_28

//*************************** Function Declarations ****************************

/**
 * \brief	Test toggle of sinlge pin
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_toggle(void);

/**
 * \brief	Test togglr of 5 pins
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_five_pin_toggle(void);

/**
 * \brief	Test read/write of dap pattern
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_dap_pattern(void);

/**
 * \brief	Set gpio port under test
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_set_test_port(gpio_instance_en port_id);

/**
 * \brief	test setup pinmux for gpio pins under  test
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_setup();

/**
 * \brief	Test single pin toggle
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_init_setup();

/**
 * \brief 	Open GPIO device (With set available pins)
 * \return 	GPIO_TEST_RC_OK
 */
uint32_t gpio_deinit_setup();

/**
 * \brief 	test pin init and deinit
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_init_deinit(void);

/**
 * \brief 	test pin config
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_pin_config(void);

/**
 * \brief 	test pin Input/output
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_pin_io(void);

/**
 * \brief 	test port Input/output
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_port_io(void);

/**
 * \brief 	test control function of GPIO driver with all control commands
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_pin_interrupt(void);


/**
 * \brief 	test control function of GPIO driver with all control commands
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_port_interrupt(void);

/**
 * \brief 	test setup function of GPIO driver with control commands
 * \return 	GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_setup();

/**
 * \brief   Test GPIO driver APIs with invalid parameters.
 * \return  GPIO_TEST_RC_OK/GPIO_TEST_RC_FAIL
 */
uint32_t gpio_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif


#endif /* _GPIO_TEST_H_ */
