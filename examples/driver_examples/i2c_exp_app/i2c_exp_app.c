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

#include <stdio.h>
#include <stdint.h>
#include "logger.h"
#include "board.h"
#include "i2c_exp_app.h"
#include "io_expander.h"

/**
 * \brief Task function that continuously toggles GPIO 5 of the I2C expander
 *
 * This function runs in a FreeRTOS task and toggles GPIO pin 5 between
 * high (1) and low (0) states with a configurable delay.
 *
 * \param pvParameters Task parameters (unused)
 */
void i2c_exp_toggle_task(void *pvParameters)
{
    (void)pvParameters;  /* Suppress unused parameter warning */

#if CONFIG_APP_I2C_EXP_FXL6408
    io_exp_configs fxl6408_exp_config =
    {
        .i2c_instance = board_get_i2c_instance(),
        .expander_type = FXL6408,
        .exp_slv_addr = 0x43,
        .gpio_id = 5,
        .value = 0,
        .port = 0
    };
    uint32_t fxl_result;
#endif


#if CONFIG_APP_I2C_EXP_TCA6416A
    io_exp_configs tca6416a_exp_config =
    {
        .i2c_instance = board_get_i2c_instance(),
        .expander_type = TCA6416A,
        .exp_slv_addr = 0x20,
        .gpio_id = 4,
        .value = 0,
        .port = 1
    };
    uint32_t tca_result;
#endif

    uint32_t gpio_state = 0;  /* Start with GPIO low */

    io_exp_configs *expanders[] = {
#if CONFIG_APP_I2C_EXP_FXL6408
        &fxl6408_exp_config,
#endif
#if CONFIG_APP_I2C_EXP_TCA6416A
        &tca6416a_exp_config,
#endif
    };

    const char *exp_type_names[] = { "FXL6408", "PI4IOE5V6416", "TCA9534", "TCA6416A" };
    const uint8_t num_expanders = sizeof(expanders) / sizeof(expanders[0]);

    LOG_INFO(LOG_MOD_GENERIC, "I2C Expander GPIO Toggle Task Started\n");
    LOG_INFO(LOG_MOD_GENERIC, "Controlling %d expander(s)\n", num_expanders);

    while (1)
    {
        /* Set GPIO state for both expanders */
        for (uint8_t i = 0; i < num_expanders; i++) {
            expanders[i]->value = gpio_state;

            /* Call expander GPIO set functions and track results */
            uint32_t result = io_exp_gpio_out_set(expanders[i]);

            const char* name = exp_type_names[expanders[i]->expander_type];
            if (result == IO_EXP_OK) {
            LOG_INFO(LOG_MOD_GENERIC, "%s set to %d: %s pin %d, %s pin %d\n",
                     name, gpio_state, exp_type_names[i], expanders[i]->gpio_id, exp_type_names[i], expanders[i]->gpio_id);
            }
        }

        /* Toggle state for next iteration */
        gpio_state ^= 1;

        /* Wait for specified delay */
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TOGGLE_DELAY_MS));
    }
}
