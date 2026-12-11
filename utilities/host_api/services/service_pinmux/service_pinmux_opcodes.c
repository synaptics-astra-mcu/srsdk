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
 * @file service_pinmux_opcodes.c
 *
 * @brief This file contains all supported opcodes of pin-mux service
 */

//****************************** Include files *********************************

#include "logger.h"
#include "service_pinmux_opcodes.h"
#include "service_pinmux.h"
#include "pinmux.h"
#include <string.h> // memcpy

//*************************** Variable Definitions *****************************

#pragma pack(push, 1)
typedef struct input
{
    h_api_header_t header;
    uint16_t pin_num; /* host uses numeric pin id; cast to pinmux_pin_name_en */
} st_input;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct output
{
    int rc; /* payload: function value / parameter value or error code */
} st_output;
#pragma pack(pop)


//**************************** Function definitions ****************************

/*
 * Helper: write payload and header data_length
 * - fills payload.rc
 * - sets ret_data->data_length
 */
static void prepare_ret_payload(uint8_t *p_output, int payload_value)
{
    h_api_header_t* ret_data = (h_api_header_t*)p_output;
    st_output output;
    output.rc = payload_value;
    ret_data->data_length = sizeof(st_output);
    memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));
}

/*
 * service_pinmux_get_mux_function
 *
 * On success: payload contains the encoded pinmux_functions_en value (as int).
 * Function return is RC_TO_HOST_API_OK on success, otherwise the pinmux_status_en error.
 */
int service_pinmux_get_mux_function(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_mux_function: start\n");

    pinmux_functions_en func = 0;
    pinmux_status_en status = pinmux_get_pin_function((pinmux_pin_name_en)input.pin_num, &func);

    if (status == PINMUX_OK)
    {
        /* return the encoded function value in payload, but function return is RC_TO_HOST_API_OK */
        prepare_ret_payload(p_output, (int)func);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_mux_function: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        /* return error code in payload and as function return */
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_mux_function: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_strength
 *
 * Uses pinmux_get_pin_elec_param with PINMUX_ELEC_PARAM_DRIVE_STRENGTH.
 * On success payload contains the drive strength value.
 */
int service_pinmux_get_strength(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_strength: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_DRIVE_STRENGTH,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_strength: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_strength: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_pull_mode
 *
 * Uses pinmux_get_pin_elec_param with PINMUX_ELEC_PARAM_PULL_TYPE.
 * On success payload contains the pull type value.
 */
int service_pinmux_get_pull_mode(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_pull_mode: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_PULL_TYPE,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_pull_mode: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_pull_mode: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_is_hold_enable
 *
 * Uses service_pinmux_get_is_hold_enable with PINMUX_ELEC_PARAM_ENABLE_HOLD.
 * On success payload contains the pull type value.
 */
int service_pinmux_get_is_hold_enable(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_is_hold_enable: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_ENABLE_HOLD,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_is_hold_enable: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_is_hold_enable: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_enable_input
 *
 * Uses service_pinmux_get_enable_input with PINMUX_ELEC_PARAM_ENABLE_INPUT.
 * On success payload contains the pull type value.
 */
int service_pinmux_get_enable_input(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_enable_input: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_ENABLE_INPUT,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_enable_input: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_enable_input: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_schmitt_trig
 *
 * Uses service_pinmux_get_schmitt_trig with PINMUX_ELEC_PARAM_SCHMITT_TRIG.
 * On success payload contains the pull type value.
 */
int service_pinmux_get_schmitt_trig(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_schmitt_trig: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_SCHMITT_TRIG,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_schmitt_trig: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_schmitt_trig: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * service_pinmux_get_slew_rate
 *
 * Uses service_pinmux_get_slew_rate with PINMUX_ELEC_PARAM_SLEW_RATE.
 * On success payload contains the pull type value.
 */
int service_pinmux_get_slew_rate(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    st_input input;
    memcpy(&input, p_input, sizeof(st_input));

    LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_slew_rate: start\n");

    int32_t value = 0;
    pinmux_status_en status = pinmux_get_pin_elec_param((pinmux_pin_name_en)input.pin_num,
                                                        PINMUX_ELEC_PARAM_SLEW_RATE,
                                                        &value);

    if (status == PINMUX_OK)
    {
        prepare_ret_payload(p_output, (int)value);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_slew_rate: end (OK)\n");
        return RC_TO_HOST_API_OK;
    }
    else
    {
        prepare_ret_payload(p_output, (int)status);
        LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_slew_rate: end (ERR %d)\n", (int)status);
        return (int)status;
    }
}

/*
 * Unified opcode dispatcher for service_pinmux_handler().
 *
 * This replaces the old handler table. Each opcode maps
 * to one of the service_pinmux_get_* functions above.
 */
int service_pinmux_operate(uint8_t opcode,
                           uint8_t *p_input,
                           uint8_t *p_output)
{
    switch (opcode)
    {
        case PINMUX_OPCODE_GET_MUX_FUNCTION:
            return service_pinmux_get_mux_function(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_STRENGTH:
            return service_pinmux_get_strength(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_PULL_MODE:
            return service_pinmux_get_pull_mode(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_SCHMITT_TRIG:
            return service_pinmux_get_schmitt_trig(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_HOLD_ENABLE:
            return service_pinmux_get_is_hold_enable(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_SLEW_RATE:
            return service_pinmux_get_slew_rate(opcode, p_input, p_output);

        case PINMUX_OPCODE_GET_ENABLE_INPUT:
            return service_pinmux_get_enable_input(opcode, p_input, p_output);

        default:
            prepare_ret_payload(p_output, -1);  // error code or your own
            return -1;
    }
}
