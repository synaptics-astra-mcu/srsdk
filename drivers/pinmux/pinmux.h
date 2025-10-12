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


#ifndef PINMUX_H
#define PINMUX_H

/*
 *                                 Include Files
 ******************************************************************************
 */

#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"

/*
 * \defgroup group_pinmux_driver Pinmux
 * \addtogroup group_pinmux_driver
 * \{
 * Driver for the Pinmux peripheral
 *
 * The Pinmux driver configures electrical characteristics and function routing
 * for physical device pins, including:
 * - Drive strength, input enable, pull-up/down, slew rate, Schmitt trigger
 * - Multiplexing of peripheral functions to pads
 *
 * ********************************************************************************
 * \section group_pinmux_configuration Configuration Considerations
 * ********************************************************************************
 * To initialize and use the Pinmux driver:
 * - Call ::pinmux_set_pin_function to route desired peripheral functions to pins.
 * - Use ::pinmux_set_pin_elec_config to configure electrical parameters for pins.
 * - For multiple pins, ::pinmux_config_all_mult can be used.
 *
 * Example usage:
 *
 * \subsection snippet_elec_cfg Electrical Configuration Structure
 * This snippet shows how to define a structure to configure all electrical parameters for a pin.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_ELEC_CFG
 *
 * \subsection snippet_cfg_all Combined Configuration Structure
 * This snippet demonstrates how to define a structure for configuring both electrical parameters
 *  and function for a single pin.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_CFG_ALL
 *
 * \subsection snippet_set_elec_config Setting All Electrical Parameters
 * This snippet illustrates how to set all electrical characteristics for a specific pin and then
 *  retrieve them for verification.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_SET_ELEC_CONFIG
 *
 * \subsection snippet_get_elec_param Getting a Single Electrical Parameter
 * This snippet provides an example of how to retrieve a single electrical parameter, such as drive
 *  strength, for a pin.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_GET_ELEC_PARAM
 *
 * \subsection snippet_set_function Setting Pin Function
 * This snippet shows how to assign a specific peripheral function to a pin and then read back the
 *  configured function.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_SET_FUNCTION
 *
 * \subsection snippet_config_all_mult Configuring Multiple Pins
 * This snippet demonstrates how to configure electrical characteristics and functions for multiple
 * pins efficiently using a single API call.
 * \snippet snippets/pinmux_snippet.c PINMUX_SAMPLE_APP_CONFIG_ALL_MULT
 * ********************************************************************************
 * \defgroup group_pinmux_enums Enumerated Types
 * \defgroup group_pinmux_data_structures Data Structures
 * \defgroup group_pinmux_general_functions General Functions
 */

/*
 *                                Enumerated Types
 ******************************************************************************
 */

/*
 * \addtogroup group_pinmux_enums
 * \{
 * \brief Enumerated types for Pinmux driver
 */

/*
 * \brief Enumeration for driver return statuses.
 *
 * This enumeration defines various return and error codes used by
 * the Pinmux driver to indicate success, failure, and specific error conditions.
 */
typedef enum {
/* Pinmux Driver */
    PINMUX_OK                       = 0,   /**< Successful */
    PINMUX_ERROR                    = 1,   /**< Non-specific error code */
    PINMUX_ERROR_UNSUPPORTED        = 2,   /**< The module (or part of it) is not supported */
    PINMUX_ERROR_PARAMETER          = 3,   /**< Invalid driver electrical parameter */
    PINMUX_ERROR_INVALID_FUNCTION   = 4,   /**< Invalid Function */
    PINMUX_ERROR_PIN_NOT_AVAILABLE  = 50   /**< Pin not available */
} pinmux_status_en;

/*
 * \brief Electrical parameters for pinmux_set_pin_elec_param / get.
 *
 * This enumeration defines the various electrical parameters that can be
 * configured or queried for a pin.
 */
typedef enum {
    PINMUX_ELEC_PARAM_DRIVE_STRENGTH,      /**< Drive strength parameter */
    PINMUX_ELEC_PARAM_ENABLE_INPUT,        /**< Input enable parameter */
    PINMUX_ELEC_PARAM_ENABLE_HOLD,         /**< Output hold enable parameter */
    PINMUX_ELEC_PARAM_PULL_TYPE,           /**< Pull type parameter */
    PINMUX_ELEC_PARAM_SLEW_RATE,           /**< Slew rate enable parameter */
    PINMUX_ELEC_PARAM_SCHMITT_TRIG         /**< Schmitt trigger enable parameter */
} pinmux_elec_params_en;

/*
 * \brief Pull configuration types.
 *
 * This enumeration defines the available pull-up/pull-down configurations
 * for a pin.
 */
typedef enum {
    PINMUX_PULL_DISABLED = 0x00,                  /**< Pull resistor disabled */
    PINMUX_PULL_DOWN     = 0x01,                  /**< Pull-down resistor enabled */
    PINMUX_PULL_UP       = 0x03                   /**< Pull-up resistor enabled */
} pinmux_pull_type_en;

/*
 * \brief Drive strength options.
 *
 * This enumeration defines the different drive strength modes available for a pin.
 */
typedef enum {
    PINMUX_DRIVE_STRENGTH_0,       /**< Drive strength mode 0 */
    PINMUX_DRIVE_STRENGTH_1,       /**< Drive strength mode 1 */
    PINMUX_DRIVE_STRENGTH_2,       /**< Drive strength mode 2 */
    PINMUX_DRIVE_STRENGTH_3        /**< Drive strength mode 3 */
} pinmux_drive_str_en;

/** \} group_pinmux_enums */

/*
 *                                 Type Definitions
 ******************************************************************************
 */

/*
 * \addtogroup group_pinmux_data_structures
 * \{
 * \brief Data structures for Pinmux driver
 */

/*
 * \brief Electrical characteristics configuration for a pin.
 *
 * This structure defines all configurable electrical parameters for a pin,
 * including drive strength, input/output enables, pull type, slew rate,
 * and Schmitt trigger.
 */
typedef struct {
    pinmux_drive_str_en drive_str;    /**< Drive strength as defined by \ref pinmux_drive_str_en */
    bool enable_input;                /**< Enable or disable input on the pin */
    bool enable_hold;                 /**< Enable or disable output hold in low power state */
    pinmux_pull_type_en pull_type;    /**< Select pull type: disabled, pull-up, or pull-down */
    bool enable_slew_rate;            /**< Enable or disable slew rate control */
    bool enable_schmitt_trig;         /**< Enable or disable Schmitt trigger */
} pinmux_elec_config_t;

/*
 * \brief Combined configuration for electrical parameters and function routing.
 *
 * This structure allows for configuring both the electrical characteristics
 * and the function routing of a pin in a single operation.
 */
typedef struct {
    pinmux_pin_name_en  pin_name;          /**< Name of the pin to configure */
    pinmux_elec_config_t *elec_config;     /**< Pointer to electrical configuration structure */
    pinmux_functions_en  function;         /**< Function to route to the pin */
} pinmux_config_all_t;

/** \} group_pinmux_data_structures */

/*
 *                               Function Prototypes
 ******************************************************************************
 */

/*
 * \addtogroup group_pinmux_general_functions
 * \{
 * \brief General functions for Pinmux driver
 */

/*
 *                  Function Name: pinmux_set_pin_elec_config
 ***************************************************************************
 *//**
 *
 * Configures all electrical parameters for a given pin.
 *
 * \param pin_name
 * Name of the pin to configure.
 *
 * \param elec_config
 * Pointer to electrical configuration structure.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_set_pin_elec_config(pinmux_pin_name_en pin_name,
					    pinmux_elec_config_t *elec_config);

/*
 *                 Function Name: pinmux_get_pin_elec_config
 ***************************************************************************
 *//**
 *
 * Retrieves all electrical parameters for a given pin.
 *
 * \param pin_name
 * Name of the pin to query.
 *
 * \param elec_config
 * Pointer to structure to be populated with the current electrical configuration.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_get_pin_elec_config(pinmux_pin_name_en pin_name,
					    pinmux_elec_config_t *elec_config);

/*
 *                  Function Name: pinmux_set_pin_elec_param
 ***************************************************************************
 *//**
 *
 * Configures a single electrical parameter for a pin.
 *
 * \param pin_name
 * Name of the pin.
 *
 * \param param
 * Parameter to configure (\ref pinmux_elec_params_en).
 *
 * \param value
 * Value to set for the specified parameter.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_set_pin_elec_param(pinmux_pin_name_en pin_name,
					   pinmux_elec_params_en param, uint32_t value);

/*
 *                 Function Name: pinmux_get_pin_elec_param
 ***************************************************************************
 *//**
 *
 * Reads a single electrical parameter for a pin.
 *
 * \param pin_name
 * Name of the pin.
 *
 * \param param
 * Parameter to read (\ref pinmux_elec_params_en).
 *
 * \param value
 * Pointer to receive the value of the parameter.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_get_pin_elec_param(pinmux_pin_name_en pin_name,
					   pinmux_elec_params_en param, int32_t *value);

/*
 *                  Function Name: pinmux_set_pin_function
 ***************************************************************************
 *//**
 *
 * Routes a peripheral function to a specified pin
 *
 * \param pin_name
 * Name of the pin.
 *
 * \param function
 * Function to route to the pin.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_set_pin_function(pinmux_pin_name_en pin_name,
					 pinmux_functions_en function);

/*
 *                 Function Name: pinmux_get_pin_function
 ***************************************************************************
 *//**
 * Retrieves the function currently routed to a pin.
 *
 * \param pin_name
 * Name of the pin.
 *
 * \param function
 * Pointer to receive the function enum.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_get_pin_function(pinmux_pin_name_en pin_name,
					 pinmux_functions_en *function);

/*
 *                      Function Name: pinmux_config_all
 ***************************************************************************
 *//**
 *
 * Configures electrical parameters and function for a single pin.
 *
 * \param config_all
 * Pointer to combined configuration structure (\ref pinmux_config_all_t).
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_config_all(const pinmux_config_all_t *config_all);

/*
 *                   Function Name: pinmux_config_all_mult
 ***************************************************************************
 *//**
 * Configures multiple pins in one call.
 *
 * \param config_all
 * Pointer to array of configuration structures (\ref pinmux_config_all_t).
 *
 * \param num_pins
 * Number of pins to configure.
 *
 * \return pinmux_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
pinmux_status_en pinmux_config_all_mult(const pinmux_config_all_t *config_all, uint32_t num_pins);

/** \} group_pinmux_general_functions */

/** \} group_pinmux_driver */

#endif  /* PINMUX_H */
