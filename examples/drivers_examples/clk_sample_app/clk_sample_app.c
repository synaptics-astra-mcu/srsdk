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
 * \file	clock_sample_app.c
 *
 * \brief	Clock Driver sample application
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "clk_sample_app.h"
#include "logger.h" 

/*******************************************************************************
*                   Integer and enum variables                   
*******************************************************************************/

clk_status_en ret;

clk_ids_en clk_id = CPU_CLK; /**< Set to CPU_CLK */

clk_pll_en pll = CLK_PLL0;          /**< PLL for CPU */

clk_pll_config_en config = CLK_PLL_CFG_HIGH; 

uint32_t actual_rate = 0;
uint32_t out_rate = 0;
uint32_t parent_rate = 0;
int32_t out_divider = 0;

clk_enable_status_en status;
clk_pll_config_en pll_config_out;

/*******************************************************************************
*                               Clock Sample App 
*******************************************************************************/

void clk_sample_app(void)
{

    /**
     * \brief Enable Clock 
     */
    ret = clk_enable(clk_id);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d enabled. \n", clk_id);
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to enable clock %d. Error: %d \n", clk_id, ret);
    }

    /**
     * \brief Check if Clock is Enabled 
     */
    ret = clk_is_enabled(clk_id, &status);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d is %s \n", clk_id,
                 (status == CLK_STATUS_ENABLED ? "ENABLED" : "DISABLED"));
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to get clock %d status. Error: %d \n", clk_id, ret);
    }
     /**
     * \brief Get Current Clock Rate
     */
    ret = clk_get_rate(clk_id, &out_rate);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d current rate: %u Hz \n", clk_id, out_rate);
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to get clock %d rate. Error: %d \n", clk_id, ret);
    }
    
    /**
     * \brief Get Clock Divider
     */
    ret = clk_get_divider(clk_id, &out_divider);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d divider: %d \n", clk_id, out_divider);
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to get divider for clock %d. Error: %d \n", clk_id, ret);
    }

    /**
     * \brief Set PLL Config 
     */
    ret = clk_set_pll_config(pll, CLK_PLL_CFG_HIGH);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "PLL %d config set to HIGH \n", pll);
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to set PLL %d config. Error: %d \n", pll, ret);
    }

    /**
     * \brief Get PLL Config 
     */
    ret = clk_get_pll_config(pll, &pll_config_out);
    if (ret == CLK_OK) {
        LOG_INFO(LOG_MOD_CLOCK, "PLL %d current config: %d \n", pll, pll_config_out);
    } else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to get PLL %d config. Error: %d \n", pll, ret);
    }

    /**
     * \brief Disable Clock 
     */
    ret = clk_disable(clk_id);
    if (ret == CLK_ERROR_BUSY) {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d cannot be disabled its a system clock. \n", clk_id);
    }
    else if(ret == CLK_ERROR_PARAMETER){
        LOG_INFO(LOG_MOD_CLOCK, "No such Clock, Invalid Parameter given");
    }
    else if (ret == CLK_OK)
    {
        LOG_INFO(LOG_MOD_CLOCK, "Clock %d disabled successfully. \n", clk_id);
    }
    else if (ret == CLK_ERROR_CHILDREN_ENABLED){
        LOG_INFO(LOG_MOD_CLOCK, "Child clocks are still enabled so clock %d cannot be disabled");
    }
     else {
        LOG_ERROR(LOG_MOD_CLOCK, "Failed to disable clock %d. Error: %d \n", clk_id, ret);
    }

    LOG_INFO(LOG_MOD_CLOCK, "Clock test completed. \n");
}