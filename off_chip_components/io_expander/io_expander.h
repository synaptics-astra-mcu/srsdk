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
 * @file	io_expander.h
 *
 * @brief
 *
 *
 * @details
 */

#ifndef _IO_EXPANDERC_H_
#define _IO_EXPANDERC_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "dev_common.h"
#include "board.h"

//**************************** Macro definitions *******************************

#define IO_EXPANDER_SLV_ADDR    CONFIG_IO_EXPANDER_SLV_ADDR



/// Parameter types for get_param functions

/// Additional control codes

typedef struct {
    uint32_t gpio_id;
    uint32_t value;
    uint32_t port;
} i2c_expander_configs;

int32_t i2c_exp_gpio_output_set_pi4ioe5v6416(i2c_expander_configs*);
int32_t i2c_exp_gpio_output_set_tca9534(i2c_expander_configs*);

uint32_t i2c_exp_gpio_output_set(i2c_expander_configs*);


//*************************** Variable Declarations ****************************



//*************************** Function Declarations ****************************


#ifdef __cplusplus
}
#endif

#endif	// _IO_EXPANDERC_H_
