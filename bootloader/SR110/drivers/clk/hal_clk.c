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
 * @file 	hal_clk.c
 * @brief	This file implements the HAL API for the clock driver
 */


//****************************** Include files *********************************

#include <stdint.h>
#include <stdio.h>

#include "hal_clk.h"
#include "clk.h"
#include "clk_internal.h"


//*************************** Variable Definitions *****************************


//**************************** Function definitions ****************************

/**
 * @brief Initialize the Clock driver
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_global_init(void *p_drv_config)
{
	st_hal_clk_drv_config* p_clk_config;

	if (p_drv_config == NULL)
	{
		return HAL_ERROR_PARAMETER;
	}

	p_clk_config = (st_hal_clk_drv_config *) p_drv_config;

	return clk_init_tree((en_clk_pll_config) p_clk_config->config);
}

/**
 * @brief Initialize a clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_init(uint32_t instance, void *p_inst_config)
{
	if (instance >= MAX_CLOCKS_CLK || p_inst_config == NULL)
	{
		return HAL_ERROR_PARAMETER;
	}

	return hal_clk_config(instance, p_inst_config);
}

/**
 * @brief Enable the specified clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_enable(uint32_t instance)
{
	if (instance >= MAX_CLOCKS_CLK)
	{
		return HAL_ERROR_PARAMETER;
	}

	return clk_enable(instance);
}

/**
 * @brief Disable the specified clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_disable(uint32_t instance)
{
	if (instance >= MAX_CLOCKS_CLK)
	{
		return HAL_ERROR_PARAMETER;
	}

	return clk_enable(instance);
}

/**
 * @brief Set configuration for a specific clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_config(uint32_t instance, void *p_inst_config)
{
	st_hal_clk_inst_config* p_clk_config;
	int32_t rc;
	uint32_t out_rate;

	if (instance >= MAX_CLOCKS_CLK || p_inst_config == NULL)
	{
		return HAL_ERROR_PARAMETER;
	}

	p_clk_config = (st_hal_clk_inst_config*) p_inst_config;

	rc = clk_set_rate(instance, p_clk_config->rate, &out_rate);
	if (rc != HAL_STATUS_OK)
	{
		return rc;
	}

	return  clk_set_mux(instance, p_clk_config->mux_out);
}

/**
 * @brief Set a parameter for a specified clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_set_param(uint32_t instance, uint32_t param_type, uint32_t param_val)
{
	uint32_t* out_rate = NULL;

	if (instance >= MAX_CLOCKS_CLK)
	{
		return HAL_ERROR_PARAMETER;
	}

	switch (param_type)
	{
		case HAL_CLK_PARAM_RATE:
			return clk_set_rate(instance, param_val, out_rate);
		case HAL_CLK_PARAM_MUX:
			return clk_set_mux(instance, param_val);
		case HAL_CLK_PARAM_PLL_CONFIG:
			if (instance > 1 || param_val >= HAL_CLK_PLL_RATE_MAX)
			{
				return HAL_ERROR_PARAMETER;
			}
			return clk_set_pll_config(instance, param_val);
		default:
			return HAL_ERROR_PARAMETER;
	}

	return HAL_STATUS_OK;
}

/**
 * @brief Get values of a specified clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_get_param(uint32_t instance, en_hal_clk_param_type param_type, uint32_t *p_param_val)
{
	if (instance >= MAX_CLOCKS_CLK)
	{
		return HAL_ERROR_PARAMETER;
	}

	switch (param_type)
	{
		case HAL_CLK_PARAM_IS_ENABLED:
			return clk_is_enabled(instance, (en_clk_status*) p_param_val);
		case HAL_CLK_PARAM_RATE:
			return clk_get_rate(instance, p_param_val);
		case HAL_CLK_PARAM_PARENT_RATE:
			return clk_get_parent_rate(instance, p_param_val);
		case HAL_CLK_PARAM_MUX:
			return clk_get_mux(instance, (uint8_t*) p_param_val);
		case HAL_CLK_PARAM_DIVIDER:
			return clk_get_divider(instance, (int*) p_param_val);
		case HAL_CLK_PARAM_PLL_CONFIG:
			return clk_get_pll_config(instance, (en_clk_pll_config*) p_param_val);
		default:
			return HAL_ERROR_PARAMETER;
	}

	return HAL_STATUS_OK;
}

/**
 * @brief	Perform an operation on a specified clock
 * @see See documentation in hal_clk.h for more details
 */
int32_t hal_clk_cmd(uint32_t instance, uint32_t cmd)
{
	switch (cmd)
	{
		case HAL_CLK_CMD_DUMP_INFO:
			clk_dump_info(instance);
			break;
		case HAL_CLK_CMD_DUMP_TREE:
			clk_dump_tree();
			break;

		default:
			return HAL_ERROR_PARAMETER;
	}

	return HAL_STATUS_OK;
}
