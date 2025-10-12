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
 * \file    pinmux_test.c
 *
 * \brief   This file contains implementation of unit tests for the Pinmux driver.
 *
 * The tests validate configuration and functional correctness of the Pinmux driver,
 * including pin function setting, electrical configuration (pull, slew rate, etc.),
 * and GPIO-based verification.
 */

#include <string.h>
#include "gpio.h"
#include "pinmux.h"
#include "logger.h"
#include "pinmux_test.h"
#include "clk.h"

/**
* \brief Electrical Configuration for SPI_SLV_CLK
*/
static pinmux_elec_config_t pin_cfg_spi_clk = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_2,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DOWN,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
* \brief Electrical Configuration for I2C_SLV_SDA
*/
static pinmux_elec_config_t pin_cfg_i2c_sda = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_1,
    .enable_input        = false,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
* \brief Electrical Configuration for SPI_MSTR_CS
*/
static pinmux_elec_config_t elec_cfg = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = true,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

static pinmux_config_all_t cfg_all = {
    .pin_name    = SPI_MSTR_CS,
    .elec_config = &elec_cfg,
    .function    = SPI_MSTR_CS__UART0_TX,
};

/**
* \brief Electrical Configuration for SPI_SLV_CLK and I2C_SLV_SDA
*/
static const pinmux_config_all_t test_specific_pins[] = {
    { .pin_name = SPI_SLV_CLK,  .function = SPI_SLV_CLK__GPIO2,  .elec_config = &pin_cfg_spi_clk },
    { .pin_name = I2C_SLV_SDA,  .function = I2C_SLV_SDA__GPIO44, .elec_config = &pin_cfg_i2c_sda }
};

/**
 * \brief Apply default GPIO configuration to the test pin using pinmux_config_all().
 *
 * \note This is a helper function used internally in test cases.
 */

static void pinmux_test_apply_default_config(void)
{
    static pinmux_elec_config_t elec_cfg_gpio = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = true,
        .enable_schmitt_trig = false,
    };

    static pinmux_config_all_t cfg_gpio_pins = {
        .pin_name    = TEST_PIN_NAME,
        .elec_config = &elec_cfg_gpio,
        .function    = TEST_PIN_FUNCTION,
    };

    pinmux_config_all(&cfg_gpio_pins);
}

/**
 * \brief Set the pinmux function for a specific pin and verify it.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_set_func(void)
{
    pinmux_status_en rc;
    pinmux_functions_en func_val;

    rc = pinmux_set_pin_function(TEST_PIN_NAME, TEST_PIN_FUNCTION);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_function(TEST_PIN_NAME, &func_val);
    if (rc != PINMUX_OK || func_val != TEST_PIN_FUNCTION) {
        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Configure electrical attributes (hold and pull type) of a pin and verify.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_set_config(void)
{
    pinmux_status_en rc;
    int32_t read_val, read_pull;

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_HOLD, \
                                                elec_cfg.enable_hold);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_HOLD, &read_val);
    if (rc != PINMUX_OK || read_val != elec_cfg.enable_hold) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, elec_cfg.pull_type);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, &read_pull);
    if (rc != PINMUX_OK || read_pull != elec_cfg.pull_type) {
        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Set pinmux configuration using the pinmux_config_all() API.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_set_config_all(void)
{
    pinmux_status_en rc;

    rc = pinmux_config_all(&cfg_all);

    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Configure multiple pins at once using pinmux_config_all_mult().
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_set_config_all_mult(void)
{
    pinmux_status_en rc;

    rc = pinmux_config_all_mult(test_specific_pins,
        sizeof(test_specific_pins) / sizeof(test_specific_pins[0]));

    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Retrieve and verify the current pinmux function of a configured pin.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_get_func(void)
{
    pinmux_functions_en func_val;
    pinmux_status_en rc = pinmux_get_pin_function(TEST_PIN_NAME, \
                                                &func_val);

    return (rc == PINMUX_OK && func_val == TEST_PIN_FUNCTION) ? \
                        PINMUX_TEST_RC_OK : PINMUX_TEST_RC_FAIL;
}

/**
 * \brief Retrieve and verify electrical configuration attributes of a pin.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_get_config(void)
{
    pinmux_status_en rc;
    int32_t val_bool, val_uint;

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_INPUT, &val_bool);
    if (rc != PINMUX_OK || val_bool != elec_cfg.enable_input) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, &val_uint);
    if (rc != PINMUX_OK || val_uint != elec_cfg.pull_type) {
        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Test enabling the HOLD feature on a pin and verify output using GPIO.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_hold_enable(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    uint32_t pin_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_HOLD, true);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_HOLD, &read_val);
    if (rc != PINMUX_OK || read_val != true) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(TEST_GPIO_PORT);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_TRUE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 1);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &pin_val);
    if (grc != GPIO_OK || pin_val != 1) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 0);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &pin_val);
    if (grc != GPIO_OK || pin_val != false) {
        return PINMUX_TEST_RC_FAIL;
    }

    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Iterate through all drive strength modes and verify via GPIO output toggle.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_drive_strength(void)
{
    pinmux_status_en rc;
    uint32_t ds[4] = { PINMUX_DRIVE_STRENGTH_0,    /**< Drive strength mode 0 */
                    PINMUX_DRIVE_STRENGTH_1,       /**< Drive strength mode 1 */
                    PINMUX_DRIVE_STRENGTH_2,       /**< Drive strength mode 2 */
                    PINMUX_DRIVE_STRENGTH_3  };

    gpio_status_en grc;
    int32_t read_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    for (int i = 0; i < 4; i++) {
        rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_DRIVE_STRENGTH, ds[i]);
        if (rc != PINMUX_OK) {
            return PINMUX_TEST_RC_FAIL;
        }

        rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_DRIVE_STRENGTH, &read_val);
        if (rc != PINMUX_OK || read_val != ds[i]) {
            return PINMUX_TEST_RC_FAIL;
        }

        grc = gpio_init(TEST_GPIO_PORT);
        if (grc != GPIO_OK) {
            return PINMUX_TEST_RC_FAIL;
        }

        cfg.out_en        = TEST_GPIO_OUT_EN_TRUE;
        cfg.int_en        = TEST_GPIO_INT_EN_FALSE;
        cfg.int_mask      = TEST_GPIO_INT_MASK_TRUE;
        cfg.edge_int      = TEST_GPIO_EDGE_INT_FALSE;
        cfg.both_edge_int = TEST_GPIO_BOTH_EDGE_INT_FALSE;
        cfg.level         = TEST_GPIO_LEVEL_HIGH;
        cfg.debounce      = TEST_GPIO_DEBOUNCE_FALSE;

        grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
        if (grc != GPIO_OK) {
            return PINMUX_TEST_RC_FAIL;
        }

        gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 1);
        gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 0);

        gpio_deinit(TEST_GPIO_PORT);
    }

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Enable input on a pin and verify its state via GPIO read.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_input_enable(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    uint32_t read_gpio_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_INPUT, 1);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_ENABLE_INPUT, &read_val);
    if (rc != PINMUX_OK || read_val != true) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(TEST_GPIO_PORT);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_FALSE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &read_gpio_val);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Enable internal pull-up and validate via GPIO read.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_pull_up(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    uint32_t read_gpio_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, PINMUX_PULL_UP);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, &read_val);
    if (rc != PINMUX_OK || read_val != PINMUX_PULL_UP) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(GPIO_PORT0);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_FALSE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &read_gpio_val);
    if (grc != GPIO_OK || read_gpio_val != 1) {
        return PINMUX_TEST_RC_FAIL;
    }
    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Enable internal pull-down and validate via GPIO read.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_pull_down(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    uint32_t read_gpio_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, PINMUX_PULL_DOWN);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, &read_val);
    if (rc != PINMUX_OK || read_val != PINMUX_PULL_DOWN) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(TEST_GPIO_PORT);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_FALSE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &read_gpio_val);
    if (grc != GPIO_OK || read_gpio_val != 0) {
        return PINMUX_TEST_RC_FAIL;
    }

    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Disable internal pull and check for undefined/floating behavior via GPIO.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_pull_disabled(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    uint32_t read_gpio_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, \
                                                PINMUX_PULL_DISABLED);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_PULL_TYPE, &read_val);
    if (rc != PINMUX_OK || read_val != PINMUX_PULL_DISABLED) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(TEST_GPIO_PORT);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_FALSE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_pin_read(TEST_GPIO_PORT, TEST_GPIO_PIN, &read_gpio_val);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

/**
 * \brief Enable slew rate on a pin and verify output toggle behavior via GPIO.
 *
 * \return PINMUX_TEST_RC_OK on success, PINMUX_TEST_RC_FAIL on failure
 */
int32_t pinmux_test_slew_rate(void)
{
    pinmux_status_en rc;
    gpio_status_en grc;
    int32_t read_val;
    gpio_pin_config_t cfg;

    pinmux_test_apply_default_config();

    rc = pinmux_set_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_SLEW_RATE, true);
    if (rc != PINMUX_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_ELEC_PARAM_SLEW_RATE, &read_val);
    if (rc != PINMUX_OK || read_val != true) {
        return PINMUX_TEST_RC_FAIL;
    }

    grc = gpio_init(TEST_GPIO_PORT);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    cfg.out_en          = TEST_GPIO_OUT_EN_TRUE;
    cfg.int_en          = TEST_GPIO_INT_EN_FALSE;
    cfg.int_mask        = TEST_GPIO_INT_MASK_TRUE;
    cfg.edge_int        = TEST_GPIO_EDGE_INT_FALSE;
    cfg.both_edge_int   = TEST_GPIO_BOTH_EDGE_INT_FALSE;
    cfg.level           = TEST_GPIO_LEVEL_HIGH;
    cfg.debounce        = TEST_GPIO_DEBOUNCE_FALSE;

    grc = gpio_pin_set_config(TEST_GPIO_PORT, TEST_GPIO_PIN, &cfg);
    if (grc != GPIO_OK) {
        return PINMUX_TEST_RC_FAIL;
    }

    gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 1);
    gpio_pin_write(TEST_GPIO_PORT, TEST_GPIO_PIN, 0);

    gpio_deinit(TEST_GPIO_PORT);

    return PINMUX_TEST_RC_OK;
}

uint32_t pinmux_test_invalid_parameter(void)
{
    pinmux_status_en rc;
    int32_t elec_value;

    pinmux_elec_config_t valid_elec = {
        .drive_str = PINMUX_DRIVE_STRENGTH_1,
        .pull_type = PINMUX_PULL_DISABLED,
        .enable_input = false,
        .enable_hold = false,
        .enable_slew_rate = false,
        .enable_schmitt_trig = false
    };

    /* ------------------------------
     * Invalid pin ID test cases
     * ------------------------------ */

    /* Invalid pin for set function */
    if ((rc = pinmux_set_pin_function(INVALID_PIN_NUM,
        TEST_PIN_FUNCTION)) != PINMUX_ERROR_PIN_NOT_AVAILABLE) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_function() with invalid pin ID\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* Mismatch in encoded function */
    if ((rc = pinmux_set_pin_function(TEST_PIN_NAME, GPIO9__GPIO9)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_function() with \
            mismatched encoded pin name\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* Invalid function number */
    if ((rc = pinmux_set_pin_function(TEST_PIN_NAME,(TEST_PIN_NAME << PINMUX_FUNCTION_SHIFT)\
    | MAX_NUM_OF_PIN_FUNCTIONS)) != PINMUX_ERROR_INVALID_FUNCTION) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_function() with \
            out-of-range function ID\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* ------------------------------
     * Null pointer checks
     * ------------------------------ */

    if ((rc = pinmux_get_pin_function(TEST_PIN_NAME, NULL)) != PINMUX_ERROR_PIN_NOT_AVAILABLE) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_get_pin_function() with NULL function pointer\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_get_pin_elec_param(TEST_PIN_NAME,\
        PINMUX_ELEC_PARAM_DRIVE_STRENGTH, NULL)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_get_pin_elec_param() with NULL value pointer\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_set_pin_elec_config(TEST_PIN_NAME, NULL)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_elec_config() with NULL config\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_get_pin_elec_config(TEST_PIN_NAME, NULL)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_get_pin_elec_config() with NULL config\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_config_all(NULL)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_config_all() with NULL input\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_config_all_mult(NULL, 1)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_config_all_mult() with NULL array\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_config_all_mult(&((pinmux_config_all_t){0}), 0)) != PINMUX_ERROR) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_config_all_mult() with zero pins\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* ------------------------------
     * Invalid parameter values
     * ------------------------------ */

    /* Invalid drive strength */
    pinmux_elec_config_t bad_elec = valid_elec;
    bad_elec.drive_str = PINMUX_INVALID_DRIVE_STRENGTH;
    if ((rc = pinmux_set_pin_elec_config(TEST_PIN_NAME, &bad_elec)) != PINMUX_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_elec_config() with \
            invalid drive strength\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* Invalid pull type */
    bad_elec = valid_elec;
    bad_elec.pull_type = PINMUX_INVALID_PULL_TYPE;
    if ((rc = pinmux_set_pin_elec_config(TEST_PIN_NAME, &bad_elec)) != PINMUX_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_elec_config() with invalid pull type\n");

        return PINMUX_TEST_RC_FAIL;
    }

    /* Unsupported electrical param for get/set */
    if ((rc = pinmux_get_pin_elec_param(TEST_PIN_NAME, PINMUX_INVALID_ELEC_PARAM,
        &elec_value)) != PINMUX_ERROR_UNSUPPORTED) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_get_pin_elec_param() with unsupported param\n");

        return PINMUX_TEST_RC_FAIL;
    }

    if ((rc = pinmux_set_pin_elec_param(TEST_PIN_NAME,
        PINMUX_INVALID_ELEC_PARAM, 1)) != PINMUX_ERROR_UNSUPPORTED) {
        LOG_DEBUG(LOG_MOD_PINMUX, "FAIL: pinmux_set_pin_elec_param() with unsupported param\n");

        return PINMUX_TEST_RC_FAIL;
    }

    return PINMUX_TEST_RC_OK;
}
