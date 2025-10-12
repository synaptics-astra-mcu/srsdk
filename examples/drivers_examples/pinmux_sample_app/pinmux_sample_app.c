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
 * \file	pinmux_sample_app.c
 *
 * \brief	Pinmux Driver sample application
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "pinmux_sample_app.h"
#include "logger.h"

/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/

#define PINMUX_TASK_STACK_DEPTH        2048
#define PINMUX_TASK_PRIORITY           1

static StaticTask_t xTaskBufferPinmux;
static StackType_t xStackPinmux[PINMUX_TASK_STACK_DEPTH];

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
* \brief Electrical Configuration which is used to set pin's electrical parameters
*  drive_strength, enable_input, enable_hold, pull_type, enable_slew_rate, enable_schmitt_trig
*/

static pinmux_elec_config_t elec_cfg = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
* \brief Structure which is used to configure electrical parameters and function for a pin
*/

static pinmux_config_all_t cfg_all=
{
    .pin_name    = SPI_MSTR_CS,
    .elec_config = &elec_cfg,
    .function    = SPI_MSTR_CS__UART0_TX,
};

/**
* \brief Array of structures which contains both electrical configuration and function for 
* multiple pins
*/

static const pinmux_config_all_t test_specific_pins[] = {
    { .pin_name = SPI_SLV_CLK,  .function = SPI_SLV_CLK__GPIO2,  .elec_config = &pin_cfg_spi_clk },
    { .pin_name = I2C_SLV_SDA,  .function = I2C_SLV_SDA__GPIO44, .elec_config = &pin_cfg_i2c_sda }
 
};

/**
* Calls all Pinmux APIs which are responsible for configuring pins electrical parameters 
* and functions
* \brief Calls various Pinmux APIs like: pinmux_set_pin_elec_config(), pinmux_get_pin_elec_config(),
*        pinmux_set_pin_elec_param(), pinmux_get_pin_elec_param(), pinmux_set_pin_function(), 
*        pinmux_get_pin_function(), pinmux_config_all(), pinmux_config_all_mult()
* \return int
* Returns 0 on success, or a negative error code on failure
*/

int pinmux_sample_test()
{
    pinmux_status_en err; 
    pinmux_elec_config_t read_cfg;
    int32_t val;
    pinmux_functions_en read_func;
    /* Set all electrical parameters for a single pin */
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin electrical characteristics test start\n");
    err = pinmux_set_pin_elec_config(I3C_SLV_SDA, &elec_cfg);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_config failed with %d\n",err);
        return err;
    }
 
    err = pinmux_get_pin_elec_config(I3C_SLV_SDA, &read_cfg);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_config failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Drive strength: %d, Enable_input: %d, Enable_hold :%d, Pull_state:%d, "
        "slew_rate:%d, schmitt_trigger:%d\n", read_cfg.drive_str, read_cfg.enable_input,
        read_cfg.enable_hold, read_cfg.pull_type, 
        read_cfg.enable_slew_rate, read_cfg.enable_schmitt_trig);
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin electrical characteristics test end\n");

    /* DRIVE STRENGTH Electrical attribute*/
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin electrical parameter test start\n");
    err = pinmux_set_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_DRIVE_STRENGTH,\
                                     PINMUX_DRIVE_STRENGTH_3);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for drive strength failed with %d\n",
                                  err);
        return err;
    }
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_DRIVE_STRENGTH, &val);
    if (err != PINMUX_OK)
    {	
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for drive strength failed with %d\n",
                                  err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Driver strength: %d\n", val);

    /* ENABLE INPUT Electrical attribute*/
    err = pinmux_set_pin_elec_param(I2S_BCLK,PINMUX_ELEC_PARAM_ENABLE_INPUT, 1);
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for enable_input failed with %d\n",
                                  err);
        return err;
    }
    
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_ENABLE_INPUT, &val);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for enable_input failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "input enable: %d\n", val);

    /* ENABLE HOLD Electrical attribute*/
    err = pinmux_set_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_ENABLE_HOLD, 1);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for enable_hold failed with %d\n",err);
        return err;
    }
 
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_ENABLE_HOLD, &val);
    if (err != PINMUX_OK)
    {	
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for enable_hold failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Hold enable: %d\n", val);
 
   
    /* PULL STATE Electrical attribute*/
    err = pinmux_set_pin_elec_param(I2S_BCLK,PINMUX_ELEC_PARAM_PULL_TYPE,PINMUX_PULL_DISABLED);
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for pull_type failed with %d\n",err);
        return err;
    }
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_PULL_TYPE, &val);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for pull_type failed with %d\n",err);
	return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "pull state: %d\n", val);

    /* SLEW RATE Electrical attribute*/
    err = pinmux_set_pin_elec_param(I2S_BCLK,PINMUX_ELEC_PARAM_SLEW_RATE, 0);
    if(err != PINMUX_OK)
    {    
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for slew_rate failed with %d\n",err);
        return err;
    }
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_SLEW_RATE, &val);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for slew_rate failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "slew rate: %d\n", val);

    /* SCHMITT TRIGGER Electrical attribute*/
    err = pinmux_set_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_SCHMITT_TRIG, 1);
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_elec_param for schmitt trigger failed with %d\n",err);    
        return err;
    }
    err = pinmux_get_pin_elec_param(I2S_BCLK, PINMUX_ELEC_PARAM_SCHMITT_TRIG, &val);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_elec_param for schmitt trigger failed with %d\n"
                                  ,err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "schmitt trigger: %d\n", val);
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin electrical parameter test end\n");
    /* Set the function for a pin*/
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin function test start\n");
    err = pinmux_set_pin_function(I2S_BCLK, I2S_BCLK__I2S_BCLK);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_set_pin_function failed with %d\n",err);
        return err;
    }
    err = pinmux_get_pin_function(I2S_BCLK, &read_func);
    if (err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_get_pin_function failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Pin function: %d\n", read_func & PINMUX_DECODE_FUNCTION_NUM);
    LOG_INFO(LOG_MOD_PINMUX,"Pinmux set pin function test end\n");

    /* Configure both the electrical parameters and function for a pin */
    err = pinmux_config_all(&cfg_all);
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_config_all failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Pinmux configuring both electrical characteristics and "
                             "function for a pin is successful\n");

    /* Configure both the electrical parameters and function for multiple pins*/
    err = pinmux_config_all_mult(test_specific_pins,sizeof(test_specific_pins)\
                                 /sizeof(test_specific_pins[0]));
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_config_all_mult failed with %d\n",err);
        return err;
    }
    LOG_INFO(LOG_MOD_PINMUX, "Pinmux configuring both electrical characteristics and function " 
                              "for multiple pins is successful\n");
    LOG_INFO(LOG_MOD_PINMUX, "All Pinmux Driver APIs functionalities are verified "
                              "successfully!\n");
    return 0;
}
/**
 * \brief   Function to call pinmux_sample_test 
 * \return  None
 */
void pinmux_sample_task(void *pvParameters)
{
    pinmux_sample_test();     
    vTaskDelete(NULL);        
}
/**
 * \brief   Function to create task and call pinmux_sample_task
 * \return  None
 */

void pinmux_sample_app_task(void){
    xTaskCreateStatic(
    pinmux_sample_task,          /* Task function */
    "PINMUX_SAMPLE_APP",         /* Task name */
    PINMUX_TASK_STACK_DEPTH,     /* Stack Depth */
    NULL,                        /* Task Parameter */
    PINMUX_TASK_PRIORITY,        /* Task Priority */
    xStackPinmux,                /* Stack buffer */
    &xTaskBufferPinmux           /* Task control block (TCB) */
);
}
