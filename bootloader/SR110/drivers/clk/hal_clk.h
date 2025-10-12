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
 * @file	hal_clk.h
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Clock driver HAL API
 */

#ifndef _HAL_CLK_H_
#define _HAL_CLK_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>

//#include "hal_common.h"
#include "clk_ids_b0.h"

//**************************** Macro definitions *******************************

#define HAL_STATUS_OK						 0				///< operation succeeded
#define HAL_ERROR_PARAMETER					-5				///< parameter type or value error
#define HAL_ERROR_LAST						-31

/**
 * PLL performance configurations (Hz)
 */
#define HAL_CLK_HIGH_RATE       	400000000
#define HAL_CLK_MID_RATE        	192000000
#define HAL_CLK_MID_PLUS_RATE       200000000
#define HAL_CLK_LOW_RATE        	120000000
#define HAL_CLK_HW_RATE       24000000
#define HAL_CLK_HW_USB_RATE   	24000000
#define HAL_CLK_BYPASS_BOOT_RATE	24000000
#define HAL_CLK_PLL_BOOT_RATE		200000000

/**
 * Clock parameter types
 */
typedef enum hal_clk_param_type
{
	HAL_CLK_PARAM_IS_ENABLED,
	HAL_CLK_PARAM_RATE,
	HAL_CLK_PARAM_PARENT_RATE,
	HAL_CLK_PARAM_MUX,
	HAL_CLK_PARAM_DIVIDER,
	HAL_CLK_PARAM_PLL_CONFIG
} en_hal_clk_param_type;

/**
 * Clock commands
 */
typedef enum hal_clk_cmd_type
{
	HAL_CLK_CMD_DUMP_INFO,			///< Dump single clock info
	HAL_CLK_CMD_DUMP_TREE			///< Dump full clock-tree info
} en_hal_clk_cmd_type;

/**
 * @brief 	Clock PLL options
 */
typedef enum hal_clk_pll_select
{
    HAL_CLK_PLL0 = 0,
    HAL_CLK_PLL1
} en_hal_clk_pll_select;

/**
 * @brief	PLL rates
 */
typedef enum en_hal_clk_pll_rate
{
    HAL_CLK_PLL_RATE_OFF  = 0,
	HAL_CLK_PLL_RATE_LOW  = 1,
	HAL_CLK_PLL_RATE_MID  = 2,
	HAL_CLK_PLL_RATE_MID_PLUS = 3,
	HAL_CLK_PLL_RATE_HIGH = 4,
	HAL_CLK_PLL_RATE_MAX = 5
} en_hal_clk_pll_rate;

/**
 * Clock specific error codes
 */
#define HAL_CLK_ERROR_INVALID_MUX				(HAL_ERROR_LAST  - 1)	///< Clock doesn't have mux
#define HAL_CLK_ERROR_CHILDREN_ENABLED			(HAL_ERROR_LAST  - 2)	///< Clock can't be disabled when there are active children


//***************************** Type definitions *******************************

/**
 * @brief 	Clock driver configuration structure
 */
typedef struct hal_clk_drv_config
{
	en_hal_clk_pll_rate config;				///< PLL configuration setting
} st_hal_clk_drv_config;

/**
 * @brief 	Clock configuration structure
 */
typedef struct st_hal_clk_inst_config
{
	uint32_t rate;							///< Clock rate
	uint8_t mux_out;						///< Mux output
} st_hal_clk_inst_config;


//*************************** Function Declarations ****************************

/**
 * @brief	Initialize the clock tree with default clock configuration
 *
 * @details	Function initializes and populates the clock tree
 * @param	config_struct 	- Pointer to the configuration structure (st_hal_clk_drv_config)
 *
 * @return	Success/failure code
 * @note	@b MUST be called during system initialization
 */
int32_t hal_clk_global_init(void *p_drv_config);

/**
 * @brief	Initialize a clock
 *
 * @param	instance		- Clock to initialize
 * @param	config_struct	- Pointer to the clock configuration structure (st_hal_gpio_inst_config)
 * @return	Success/failure code
 */
int32_t hal_clk_init(uint32_t instance, void *p_inst_config);

/**
 * @brief	Enable the specified clock
 *
 * @param	instance		- Clock to enable (en_hal_clk_ids)
 * @note	Assume that clock with propagate has only 1 parent (never 2 parents)
 *
 * @return	Success/failure code
 */
int32_t hal_clk_enable(uint32_t instance);

/**
 * @brief	Disable the specified clock
 *
 * @param	instance		- Clock to disable (en_hal_clk_ids)
 * @note	Assume that clock with propagate has only 1 parent (never 2 parents)
 *
 * @return	Success/failure code
 */
int32_t hal_clk_disable(uint32_t instance);

/**
 * @brief	Set clock configurations
 * @param	instance		- Clock to configure
 * @param	config_struct	- Configuration structure for the clock (st_hal_clk_inst_config)
 * @return	Success/failure code
 */
int32_t hal_clk_config(uint32_t instance, void *p_inst_config);

/**
 * @brief	Set a parameter for a specified clock/clocks
 *
 * @details	Function sets a specific parameter for a clock in the clock tree
 *
 * @param	instance		- Clock to set value/parameter of (en_hal_clk_ids)
 * @param	param_type		- The type of parameter to set according to the en_hal_clk_param_type enum
 * @param	param_val		- Value to set for the specified parameter
 *
 * @return	Success/failure code
 */
int32_t hal_clk_set_param(uint32_t instance, uint32_t param_type, uint32_t param_val);

/**
 * @brief	Get the value of the specified clock
 *
 * @param	instance		- Clock to get value/parameter of (en_hal_clk_ids)
 * @param	param_type		- The type of parameter to set (en_hal_clk_param_type)
 * @param	p_param_val		- Pointer to store the parameter value
 * @return	Success/failure code
 */
int32_t hal_clk_get_param(uint32_t instance, en_hal_clk_param_type param_type, uint32_t *p_param_val);

/**
 * @brief	Perform an operation on the specified clock/on the clock tree
 *
 * @details	Function executes an operation on the clock tree
 *
 * @param	instance		- Clock to perform operation on in case id is relevant, parameter ignored otherwise (en_hal_clk_ids)
 * @param	cmd				- The type of command to execute (en_hal_clk_cmd_type)
 * @return	Success/failure code
 */
int32_t hal_clk_cmd(uint32_t instance, uint32_t cmd);


#ifdef __cplusplus
}
#endif

#endif     // _HAL_CLK_H_
