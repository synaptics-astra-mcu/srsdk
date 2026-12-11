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


/*
 * \file	pinmux.c
 *
 * \brief	Implementation of pin-mux driver functionalities
 *
 * \details The pin-mux driver configures and controls the pin muxing functionality,
 *  including configuring electrical characteristics and pin functionality
 */

/*
 *                              Include files
 ******************************************************************************
 */

#include <stdint.h>
#include "pinmux.h"

/*******************************************************************************
*                            Variable Definitions
*******************************************************************************/

static bool is_hold_supported = PINMUX_HAS_ENABLE_HOLD;


/*
 *                             Function Definitions
 ******************************************************************************
 */

/*
 * \brief    Sets the function of a particular pin
 * \param    pin_name Name of the pin
 * \param    function to route
 * \return   pinmux_status_en Error code indicating success or validation failure
 */
pinmux_status_en pinmux_set_pin_function(pinmux_pin_name_en pin_name, pinmux_functions_en function)
{
    int16_t  pin_index;
    uint32_t register_address;
    uint32_t field_offset;
    uint16_t func_num = function & PINMUX_DECODE_FUNCTION_NUM;
    uint16_t decoded_pin_name = function >> PINMUX_FUNCTION_SHIFT;

    /* Check validity of pin number */
    if (pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    /* Check if encoded function matches the provided ball_num */
    if (decoded_pin_name != pin_name)
        return PINMUX_ERROR;

    /* Check validity of function */
    if (func_num >= MAX_NUM_OF_PIN_FUNCTIONS)
        return PINMUX_ERROR_INVALID_FUNCTION;
    /* Let SoC handle special pins (e.g. SWIRE on SR110) */
    if(pinmux_set_swire_pin(pin_name, function) == PINMUX_OK)
        return PINMUX_OK;

    pin_index = pinmux_soc_get_pin_index(pin_name);

    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    register_address = pinmux_soc_get_register_addr(pin_index);

    field_offset = pinmux_soc_get_field_offset(pin_index);

    /* Set the pin-mux function for the specified pin */
    REG_SET_FIELD(register_address, field_offset, FIELD_WIDTH_THREE_BITS, func_num);

    return PINMUX_OK;
}

/*
 * \brief   Sets an electrical parameter of a particular pin
 * \param   pin_name Name of the pin
 * \param   param Parameter to configure
 * \param   value to set
 * \return  pinmux_status_en   Error code indicating success or validation failure
 */
pinmux_status_en pinmux_set_pin_elec_param(pinmux_pin_name_en pin_name, pinmux_elec_params_en param,
                                            uint32_t value)
{
    int16_t  pin_index;
    uint32_t reg_addr;
    uint32_t shift;
    uint32_t width;

    if (pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    pin_index = pinmux_soc_get_pin_index(pin_name);
    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    /* Get reg address for pin electrical config register */
    reg_addr = pinmux_soc_get_elec_config_reg_addr(pin_index);

        switch (param) {
            case PINMUX_ELEC_PARAM_PULL_TYPE:
                if (value < PINMUX_PULL_DISABLED || value > PINMUX_PULL_UP)
                return PINMUX_ERROR_PARAMETER;
            shift = PULL_TYPE_OFFSET;
            width = FIELD_WIDTH_TWO_BITS;
                break;

            case PINMUX_ELEC_PARAM_ENABLE_INPUT:
                if (value < 0 ||  value > 1)
                return PINMUX_ERROR_PARAMETER;
                shift = INPUT_ENABLE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
                break;

            case PINMUX_ELEC_PARAM_SCHMITT_TRIG:
                if (value < 0 || value > 1)
                return PINMUX_ERROR_PARAMETER;
                shift = SCHMITT_TRIGGER_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
                break;

            case PINMUX_ELEC_PARAM_SLEW_RATE:
                if (value < 0 || value > 1)
                return PINMUX_ERROR_PARAMETER;
                shift = SLEW_RATE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
                break;
            case PINMUX_ELEC_PARAM_DRIVE_STRENGTH:
                if (value < 0 || value > PINMUX_MAX_DRIVE_STRENGTH)
                return PINMUX_ERROR_PARAMETER;
                shift = DRIVE_STRENGTH_OFFSET;
                width = PINMUX_DRIVE_STRENGTH_WIDTH;
                break;
            case PINMUX_ELEC_PARAM_ENABLE_HOLD:
                if (!is_hold_supported)
                    return PINMUX_ERROR_UNSUPPORTED;
                if (value < 0 || value > 1)
                    return PINMUX_ERROR_PARAMETER;
                shift = HOLD_ENABLE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
                break;
            default:
                return PINMUX_ERROR_UNSUPPORTED;
    }

    /* Read the register value */
    REG_SET_FIELD(reg_addr, shift, width, value);

    return PINMUX_OK;
}

/*
 * \brief   Retrieves the function of a particular pin
 * \param   Pointer to receive the function enum
 * \return  pinmux_status_en
 */

pinmux_status_en pinmux_get_pin_function(pinmux_pin_name_en pin_name,
					 pinmux_functions_en *function)
{
    int16_t pin_index;
    uint32_t register_address;
    uint16_t field_offset;
    uint32_t func_value;

    if ((pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST) || !function)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    pin_index = pinmux_soc_get_pin_index(pin_name);
    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    /* Get register address and field offset from lookup table */
    register_address = pinmux_soc_get_register_addr(pin_index);
    field_offset = pinmux_soc_get_field_offset(pin_index);

    /* Read the function value from the register (3-bit field) */
    func_value = REG_GET_FIELD(register_address, field_offset, FIELD_WIDTH_THREE_BITS);

    /* Encode pin_name and func_value into pinmux_functions_en format */
    *function = (pin_name << PINMUX_FUNCTION_SHIFT) | (func_value & PINMUX_DECODE_FUNCTION_NUM);

    return PINMUX_OK;
}

/*
 * \brief   Retrieves the electrical parameter for a single pin
 * \param   param Parameter to read
 * \param   value Pointer to receive the value
 * \return  pinmux_status_en Error code indicating success or validation failure
 */
pinmux_status_en pinmux_get_pin_elec_param(pinmux_pin_name_en pin_name, pinmux_elec_params_en param,
					   int32_t *value)
{
    int16_t pin_index;
    uint32_t reg_addr;
    uint32_t shift;
    uint32_t width;

    if (pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    if (!value)
        return PINMUX_ERROR;

    pin_index = pinmux_soc_get_pin_index(pin_name);

    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    reg_addr = pinmux_soc_get_elec_config_reg_addr(pin_index);

        switch (param) {
            case PINMUX_ELEC_PARAM_PULL_TYPE:
                shift = PULL_TYPE_OFFSET;
                width = FIELD_WIDTH_TWO_BITS;
            break;

            case PINMUX_ELEC_PARAM_ENABLE_INPUT:
                shift = INPUT_ENABLE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
            break;

            case PINMUX_ELEC_PARAM_DRIVE_STRENGTH:
                shift = DRIVE_STRENGTH_OFFSET;
                width = PINMUX_DRIVE_STRENGTH_WIDTH;
            break;
            case PINMUX_ELEC_PARAM_ENABLE_HOLD:
                if (!is_hold_supported)
                    return PINMUX_ERROR_UNSUPPORTED;
                shift = HOLD_ENABLE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
            break;
            case PINMUX_ELEC_PARAM_SCHMITT_TRIG:
                shift = SCHMITT_TRIGGER_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
            break;

            case PINMUX_ELEC_PARAM_SLEW_RATE:
                shift = SLEW_RATE_OFFSET;
                width = FIELD_WIDTH_SINGLE_BIT;
            break;

            default:
                return PINMUX_ERROR_UNSUPPORTED;
    }

    *value = REG_GET_FIELD(reg_addr, shift, width);
    return PINMUX_OK;
}

/*
 * \brief   Sets all the electrical characteristics for a single pin
 * \param   pin_name Name of the pin to configure
 * \param   elec_config Pointer to electrical configuration structure
 * \return  pinmux_status_en  Error code indicating success or validation failure
 */

pinmux_status_en pinmux_set_pin_elec_config(pinmux_pin_name_en pin_name,
					    pinmux_elec_config_t *elec_config)
{
    int16_t pin_index;
    uint32_t reg_addr;
    uint32_t reg_val = 0;

    if (pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    if (!elec_config)
        return PINMUX_ERROR;
    if ((elec_config->drive_str < PINMUX_DRIVE_STRENGTH_0 ||
        elec_config->drive_str > PINMUX_MAX_DRIVE_STRENGTH) ||
        (elec_config->pull_type < PINMUX_PULL_DISABLED ||
        elec_config->pull_type > PINMUX_PULL_UP))
        return PINMUX_ERROR_PARAMETER;

    pin_index = pinmux_soc_get_pin_index(pin_name);
    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    /* Pack the configuration into reg_val using shifts and masks */
    reg_val |=
        ((uint32_t)(elec_config->drive_str) << DRIVE_STRENGTH_OFFSET) & PINMUX_DRIVE_STR_MASK;
    reg_val |=
        ((uint32_t)(elec_config->enable_input ? true : false)
    << INPUT_ENABLE_OFFSET) & PINMUX_ENABLE_INPUT_MASK;
    if (is_hold_supported) {
        reg_val |=
            ((uint32_t)(elec_config->enable_hold ? true : false)
            << HOLD_ENABLE_OFFSET) & PINMUX_ENABLE_HOLD_MASK;
    }
    reg_val |= ((uint32_t)(elec_config->pull_type) << PULL_TYPE_OFFSET) & PINMUX_PULL_TYPE_MASK;
    reg_val |=
        ((uint32_t)(elec_config->enable_slew_rate ? true : false)
    << SLEW_RATE_OFFSET) & PINMUX_SLEW_RATE_MASK;
    reg_val |=
        ((uint32_t)(elec_config->enable_schmitt_trig ? true : false)
    << SCHMITT_TRIGGER_OFFSET) & PINMUX_SCHMITT_TRIG_MASK;

    /* Get hardware register address for this pin */
    reg_addr = pinmux_soc_get_elec_config_reg_addr(pin_index);

    /* Write the config value in one atomic register write */
    HW_REG_WRITE(reg_addr, reg_val);

    return PINMUX_OK;
}

/*
 * \brief    Retrieves all the electrical characteristics of a single pin
 * \param    pin_name Name of the pin to query
 * \param    elec_config Pointer to structure to be populated
 * \return   pinmux_status_en Error code indicating success or validation failure
 */

pinmux_status_en pinmux_get_pin_elec_config(pinmux_pin_name_en pin_name,
					    pinmux_elec_config_t *elec_config)
{
    int16_t pin_index;

    if (pin_name < 0 || pin_name >= PINMUX_BALL_NAME_LAST)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    if (!elec_config)
        return PINMUX_ERROR;

    pin_index = pinmux_soc_get_pin_index(pin_name);
    if (pin_index == PINMUX_ERROR_PIN_NOT_AVAILABLE)
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;

    /* Get register address for pin */
    uint32_t reg_addr = pinmux_soc_get_elec_config_reg_addr(pin_index);

    /* Read register value */
    uint32_t reg_val = HW_REG_READ(reg_addr);
    /* Decode each field from the register using defined masks and shifts */
    elec_config->drive_str =
        (reg_val & PINMUX_DRIVE_STR_MASK) >> DRIVE_STRENGTH_OFFSET;
    elec_config->enable_input =
        ((reg_val & PINMUX_ENABLE_INPUT_MASK) >> INPUT_ENABLE_OFFSET) ? true : false;
    if (is_hold_supported) {
        elec_config->enable_hold =
            ((reg_val & PINMUX_ENABLE_HOLD_MASK) >> HOLD_ENABLE_OFFSET) ? true : false;
    }
    elec_config->pull_type =
        (reg_val & PINMUX_PULL_TYPE_MASK) >> PULL_TYPE_OFFSET;
    elec_config->enable_slew_rate =
        ((reg_val & PINMUX_SLEW_RATE_MASK) >> SLEW_RATE_OFFSET) ? true : false;
    elec_config->enable_schmitt_trig =
        ((reg_val & PINMUX_SCHMITT_TRIG_MASK) >> SCHMITT_TRIGGER_OFFSET) ? true : false;

    return PINMUX_OK;
}

/*
 * \brief   Configures both the electrical characteristics and function of a single pin
 * \param   config_all Pointer to combined configuration structure
 * \return  pinmux_status_en Error code indicating success or validation failure.
 */

pinmux_status_en pinmux_config_all(const pinmux_config_all_t *config_all)
{
    pinmux_status_en err;

    if (!config_all || !config_all->elec_config)
        return PINMUX_ERROR;

    /* Configure electrical parameters */
    err = pinmux_set_pin_elec_config(config_all->pin_name, config_all->elec_config);
    if (err != PINMUX_OK)
        return err;

    /* Configure pin function */
    err = pinmux_set_pin_function(config_all->pin_name, config_all->function);
    if (err != PINMUX_OK)
        return err;

    return PINMUX_OK;
}

/*
 *
 * \brief    Configures both the electrical characteristics and function of a multiple pins/array
 * of pins
 * \param    config_all Pointer to array of configuration structures
 * \param    num_pins Number of pins to configure
 * \return   pinmux_status_en Error code indicating success or validation failure.
 */

pinmux_status_en pinmux_config_all_mult(const pinmux_config_all_t *config_all, uint32_t num_pins)
{
    pinmux_status_en err;

    if (!config_all || num_pins == 0)
        return PINMUX_ERROR;

    for (uint32_t i = 0; i < num_pins; i++) {
        err = pinmux_config_all(&config_all[i]);
        if (err != PINMUX_OK)
            return err;
    }

    return PINMUX_OK;
}
