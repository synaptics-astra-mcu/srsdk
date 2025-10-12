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
 * \file    clk.c
 *
 * \brief   This file contains API and local functions of the generic Clk 
 *          driver for Synaptics SoC based Clock Peripherals.
 *
 */

#include <stdbool.h>
#include "clk.h"

/*******************************************************************************
*                             Function definitions
*******************************************************************************/

/**
* \brief Initializes the clock tree with the specified PLL configuration.
*
* \param pll_config PLL configuration to apply. Valid values:
*                   - CLK_PLL_CFG_OFF (0 MHz)
*                   - CLK_PLL_CFG_BYPASS (24 MHz)
*                   - CLK_PLL_CFG_LOW (100 MHz)
*                   - CLK_PLL_CFG_MID (200 MHz)
*                   - CLK_PLL_CFG_MID_PLUS (300 MHz)
*                   - CLK_PLL_CFG_HIGH (400 MHz)
*
* \return CLK_OK if successful, otherwise CLK_ERROR_PARAMETER.
*/
clk_status_en clk_init_tree(clk_pll_config_en pll_config)
{
    return clk_soc_init_tree(pll_config);
}

/**
* \brief  Enables the specified clock.
*
* \param  clk_id Clock ID to enable.
*
* \return CLK_OK if the clock was enabled successfully, otherwise error code.
*/
clk_status_en clk_enable(clk_ids_en clk_id)
{
    return clk_soc_enable(clk_id);
}

/**
* \brief  Disables the specified clock.
* \note   If any downstream clocks are enabled, this function will not disable the
*         clock. Disable downstream clocks first or use clk_force_disable().
*
* \param  clk_id Clock ID to disable.
*
* \return CLK_OK if the clock was disabled successfully, otherwise error code.
*/
clk_status_en clk_disable(clk_ids_en clk_id)
{
    return clk_soc_disable(clk_id);
}

/**
* \brief  Forcibly disables the specified clock regardless of downstream dependencies.
*
* \param  clk_id Clock ID to forcibly disable.
*
* \return CLK_OK if the clock was forcibly disabled, otherwise error code.
*/
clk_status_en clk_force_disable(clk_ids_en clk_id)
{
    return clk_soc_force_disable(clk_id);
}

/**
* \brief  Checks whether the specified clock is currently enabled.
*
* \param  clk_id Clock ID to check.
*
* \param  out_status Pointer to store the clock enable status. Returns:
*                   - CLK_STATUS_ENABLED
*                   - CLK_STATUS_DISABLED
*
* \return CLK_OK if the status was retrieved successfully, otherwise error code.
*/
clk_status_en clk_is_enabled(clk_ids_en clk_id, clk_enable_status_en *out_status)
{
    return clk_soc_is_enabled(clk_id, out_status);
}

/**
* \brief  Retrieves the current operating frequency of the specified clock.
*
* \param  clk_id Clock ID.
*
* \param  rate Pointer to store the current rate in Hz.
*
* \return CLK_OK if the rate was retrieved successfully, otherwise error code.
*/
clk_status_en clk_get_rate(clk_ids_en clk_id, uint32_t *rate)
{
    return clk_soc_get_rate(clk_id, rate);
}

/**
* \brief  Sets the frequency of the specified clock.
*         The behavior depends on the clock type:
*
*         - If clk_id is CPU_CLK, valid rates are:
*                - CPU_CLK_RATE_HIGH (400 MHz)
*                - CPU_CLK_RATE_MID (200 MHz)
*                - CPU_CLK_RATE_LOW (100 MHz)
*
*         - If clk_id is SYSPLL0_CLKOUT or SYSPLL1_CLKOUT, valid configurations are:
*                - CLK_PLL_CFG_OFF (0 MHz)
*                - CLK_PLL_CFG_BYPASS (24 MHz)
*                - CLK_PLL_CFG_LOW (100 MHz)
*                - CLK_PLL_CFG_MID (200 MHz)
*                - CLK_PLL_CFG_MID_PLUS (300 MHz)
*                - CLK_PLL_CFG_HIGH (400 MHz)
*
*         - For other clocks, the closest supported frequency not exceeding the requested rate
*          will be set based on divider configuration computed internally.
*
* \param  clk_id Clock ID to configure.
*
* \param  requested_rate Desired frequency in Hz.
*
* \param  actual_rate Pointer to store the actual configured rate in Hz.
*
* \return CLK_OK if the rate was set successfully, otherwise error code.
*/
clk_status_en clk_set_rate(clk_ids_en clk_id, uint32_t requested_rate, uint32_t *actual_rate)
{
    return clk_soc_set_rate(clk_id, requested_rate, actual_rate);
}


/**
* \brief  Configures the specified PLL with a predefined frequency setup.
*         This involves writing appropriate values to the PLL's reference divider, feedback
*         divider, fractional divider, and post-dividers to achieve the target frequency.
*         Special configurations like bypass and power-down modes are also supported.
*
* \param  pll Clock PLL to configure. Valid values:
*            - CLK_PLL0
*            - CLK_PLL1
*
* \param  pll_config PLL configuration to apply. Valid values:
*            - CLK_PLL_CFG_OFF (0 MHz)
*            - CLK_PLL_CFG_BYPASS (24 MHz)
*            - CLK_PLL_CFG_LOW (100 MHz)
*            - CLK_PLL_CFG_MID (200 MHz)
*            - CLK_PLL_CFG_MID_PLUS (300 MHz)
*            - CLK_PLL_CFG_HIGH (400 MHz)
*
* \return CLK_OK if the configuration was applied successfully, otherwise error code.
*/
clk_status_en clk_set_pll_config(clk_pll_en pll, clk_pll_config_en pll_config)
{
    return clk_soc_set_pll_config(pll, pll_config);
}

/**
* \brief  Retrieves the current configuration of the specified PLL.
* 	  This is done by reading the PLL's hardware divider settings - 
* 	  reference divider, feedback divider, fractional divider, and post-dividers
* 	  and matching them against known PLL configuration presets.
* 	  The function also detects if the PLL is operating in bypass mode or is powered down.
*
* \param  pll Clock PLL to query.
*
* \param  pll_config Pointer to store the current PLL configuration.
*
* \return CLK_OK if the configuration was retrieved successfully, otherwise error code.
*/
clk_status_en clk_get_pll_config(clk_pll_en pll, clk_pll_config_en *pll_config)
{
    return clk_soc_get_pll_config(pll, pll_config);
}

/**
* \brief  Retrieves the current divider value for the specified clock.
*
* \param  clk_id Clock ID.
*
* \param  divider Pointer to store the current divider value.
*
* \return CLK_OK if the divider was retrieved successfully, otherwise error code.
*/
clk_status_en clk_get_divider(clk_ids_en clk_id, int32_t *divider)
{
    return clk_soc_get_divider(clk_id, divider);
}

/**
* \brief  Sets the mux output configuration for the specified clock.
*
*         This function configures the clock source selection (mux)
*         for a given clock ID. It applies to clocks that support
*         mux switching, such as PLL muxes or CGL clock muxes.
*
* \param  clk_id
*         The clock ID for which the mux configuration is to be set.
*
* \param  mux_out
*         The desired mux output configuration.
*         Valid values:
*         - 0
*         - 1
*
* \return CLK_OK if the mux was set successfully,
*         CLK_ERROR_PARAMETER if invalid parameters are passed,
*         CLK_ERROR_INVALID_MUX if the clock does not support mux selection..
*/

clk_status_en clk_set_mux(clk_ids_en clk_id, uint8_t mux_out)
{
    return clk_soc_set_mux(clk_id, mux_out);
}


