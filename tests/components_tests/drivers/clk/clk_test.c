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
 * \file clk_test.c
 *
 * \brief   This file contains functions to unit test the clock driver
 *
 * \details The tests are divided into 2 types:
 *          positive tests - check functionality, expected to pass
 *	        negative tests - check error conditions, expected to fail
 */

/* ****************************** Include files ********************************* */

#include <string.h>
#include "logger.h"
#include "clk.h"
#include "syna_device.h"
#include "clk_test.h"
#include "syna_system_init.h"

/* *************************** External Variable Definitions **************************** */

extern clk_info_t clocks[MAX_CLOCKS_CLK];

/* **************************** Function definitions **************************** */

/**
 * \brief	Test init of the clock tree
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_init_tree(void)
{
    clk_status_en rc;

    if ((rc = clk_init_tree(CLK_PLL_CFG_HIGH)) != CLK_OK) {
        return CLK_TEST_RC_FAIL;
    }

    return CLK_TEST_RC_OK;
}

/**
 * \brief	Enable/Disable different clocks and check edge cases
 *			Checks enable, disable, is_enabled functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_enable_disable(void)
{
    clk_enable_status_en enable_status;
    uint32_t rc = CLK_TEST_RC_OK;

    /* Test CPU clock */
    if (clk_enable(CPU_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_enable(CPU_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* enable_status should be CLK_STATUS_ENABLED */
    if (clk_is_enabled(CPU_CLK, &enable_status) != CLK_OK || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(CPU_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* cpu clock can't be disabled */
    if (clk_disable(CPU_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(CPU_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* cpu should still be enabled, enable_status should be CLK_STATUS_ENABLED */
    if (clk_is_enabled(CPU_CLK, &enable_status) != CLK_OK || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(CPU_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* I3C cfg default value is disable */
    if (clk_enable(I3C0_CFG_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_enable(I3C0_CFG_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_is_enabled(I3C0_CFG_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "enable_status is %d\n", enable_status);
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(I3C0_CFG_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* check that APB_CLK is also enabled */
    if (clk_is_enabled(APB_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(APB_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* close I3C0_CORE_CLK - should NOT close also parent APB_CLK */
    if (clk_disable(I3C0_CFG_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(I3C0_CFG_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* I3C0_CFG_CLK should be disabled */
    if (clk_is_enabled(I3C0_CFG_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_DISABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(I3C0_CFG_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* APB_CLK should be enabled */
    if (clk_is_enabled(APB_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(APB_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* Re-enable I3C0_CFG_CLK */
    if (clk_enable(I3C0_CFG_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_enable(I3C0_CFG_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* disable should not affect the status */
    if (clk_disable(SOC_BASE_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(SOC_BASE_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }
    /* disable should not affect the status */
    if (clk_disable(CPU_CNT_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(CPU_CNT_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_is_enabled(IMG_DPHY_CFG_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(IMG_DPHY_CFG_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* disable should not affect the status */
    if (clk_disable(IMG_DPHY_CFG_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(IMG_DPHY_CFG_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* should stay enabled */
    if (clk_is_enabled(IMG_DPHY_CFG_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(IMG_DPHY_CFG_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* USB2_REF_CLK */
    if (clk_is_enabled(USB2_REF_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(USB2_REF_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* disable should not affect the status */
    if (clk_disable(USB2_REF_CLK) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(USB2_REF_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* should stay enabled */
    if (clk_is_enabled(USB2_REF_CLK, &enable_status) != CLK_OK \
    || enable_status != CLK_STATUS_ENABLED) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(USB2_REF_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* check invalid value */
    if (clk_enable(INVALID_CLK_ID) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_enable(INVALID_CLK_ID)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_enable(MAX_CLOCKS_CLK) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_enable(MAX_CLOCKS_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_disable(INVALID_CLK_ID) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(INVALID_CLK_ID)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_disable(MAX_CLOCKS_CLK) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_disable(MAX_CLOCKS_CLK)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_is_enabled(INVALID_CLK_ID, &enable_status) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(INVALID_CLK_ID, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    if (clk_is_enabled(MAX_CLOCKS_CLK, &enable_status) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_is_enabled(MAX_CLOCKS_CLK, &enable_status)  Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    return rc;
}

/**
 * \brief	set/get different clock mux and check edge cases
 *			Checks set_mux, get_mux functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_mux(void)
{
    uint32_t rc = CLK_TEST_RC_OK;
    uint8_t mux_out;
    uint8_t ret;

    /* set cpu_clk input mux to invalid pll 2 */
    mux_out = CLK_INVALID_MUX_OUT;
    if (clk_set_mux(CPU_CLK, mux_out) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(CPU_CLK, mux_out(2)) Fail -rc : %d\n",rc);
        rc = CLK_TEST_RC_FAIL;
    }

    /* set cpu_clk input mux to pll 0 */
    mux_out = CLK_MUX_OUT_ZERO;
    if (clk_set_mux(CPU_CLK, mux_out) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(CPU_CLK, mux_out(0)) Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* set invalid clock mux - NPU_CLK does not have mux */
    if (clk_set_mux(NPU_CLK, mux_out) != CLK_ERROR_INVALID_MUX) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(NPU_CLK, mux_out(0)) Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* pass invalid clock id */
    if (clk_set_mux(INVALID_CLK_ID, mux_out) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(INVALID_CLK_ID, mux_out) Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    /* set pll0 input mux to 1 - bypass pll */
    mux_out = CLK_MUX_OUT_ONE;
    if (clk_set_mux(SYSPLL0_CLKOUT, mux_out) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(SYSPLL0_CLKOUT, mux_out) Fail\n");
        rc = CLK_TEST_RC_FAIL;
    }

    return rc;
}

/**
 * \brief	set/get different pll config and check edge cases
 *			Checks clk_get_pll_config, clk_set_pll_config functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_pll_config(void)
{
    uint32_t rc = CLK_TEST_RC_OK;
    int32_t clk_config;
    clk_pll_config_en out_config;
    uint8_t mux_out;
    uint32_t out_rate;

    /* set pll0 to bypass */
    if (clk_set_pll_config(CLK_PLL0, CLK_PLL_CFG_BYPASS) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* pll rate should be as xtal rate -> 24000000 */
    if (clk_get_rate(SYSPLL0_CLKOUT, &out_rate) != CLK_OK || out_rate != 24000000) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get config */
    if (clk_get_pll_config(CLK_PLL0, &out_config) != CLK_OK || out_config != CLK_PLL_CFG_BYPASS) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set pll1 to low power mode */
    if (clk_set_pll_config(CLK_PLL1, CLK_PLL_CFG_LOW) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* pll rate should be low power rate -> LOW_RATE */
    if (clk_get_rate(SYSPLL1_CLKOUT, &out_rate) != CLK_OK || out_rate != LOW_RATE) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get config */
    if (clk_get_pll_config(CLK_PLL1, &out_config) != CLK_OK || out_config != CLK_PLL_CFG_LOW) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* validate that pll0 still in bypass mode */
    if (clk_get_pll_config(CLK_PLL0, &out_config) != CLK_OK || out_config != CLK_PLL_CFG_BYPASS) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set pll0 to high power mode */
    if (clk_set_pll_config(CLK_PLL0, CLK_PLL_CFG_HIGH) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* pll rate should be high power rate -> HIGH_RATE */
    if (clk_get_rate(SYSPLL0_CLKOUT, &out_rate) != CLK_OK || out_rate != HIGH_RATE) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get config */
    if (clk_get_pll_config(CLK_PLL0, &out_config) != CLK_OK || out_config != CLK_PLL_CFG_HIGH) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* validate that pll1 still in low power mode */
    if (clk_get_pll_config(CLK_PLL1, &out_config) != CLK_OK || out_config != CLK_PLL_CFG_LOW) {
        rc = CLK_TEST_RC_FAIL;
    }

    return rc;
}

/**
 * \brief	set/get clock rate and check edge cases
 *			Checks clk_set_rate, clk_get_rate, clk_get_divider functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_rate(void)
{
    uint32_t rc = CLK_TEST_RC_OK;
    uint32_t out_rate;
    uint32_t clk_config;
    uint8_t mux_out;

    /* set pll0 to high power mode */
    if (clk_set_pll_config(CLK_PLL0, CLK_PLL_CFG_HIGH) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* pll rate should be high power rate -> HIGH_RATE */
    if (clk_get_rate(SYSPLL0_CLKOUT, &out_rate) != CLK_OK || out_rate != HIGH_RATE) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set cpu mux to pll0 */
    mux_out = CLK_MUX_OUT_ZERO;
    if (clk_set_mux(CPU_CLK, mux_out) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set cpu clock rate to HIGH_RATE */
    if (clk_set_rate(CPU_CLK, HIGH_RATE, &out_rate) != CLK_OK || out_rate != HIGH_RATE) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get cpu clock rate */
    if (clk_get_rate(CPU_CLK, &out_rate) != CLK_OK || out_rate != HIGH_RATE) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set uart0 mux to pll0 */
    mux_out = CLK_MUX_OUT_ZERO;
    if (clk_set_mux(UART0_CORE_CLK, mux_out) != CLK_OK) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set uart0 clock rate to (HIGH_RATE - 100), actual rate should set to HALF_HIGH_RATE */
    if (clk_set_rate(UART0_CORE_CLK, (HIGH_RATE - 100), &out_rate) != CLK_OK \
    || out_rate != (HALF_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get uart0 clock rate */
    if (clk_get_rate(UART0_CORE_CLK, &out_rate) != CLK_OK || out_rate != (HALF_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set uart0 clock rate to (HALF_HIGH_RATE), actual rate should set to HALF_HIGH_RATE */
    if (clk_set_rate(UART0_CORE_CLK, (HALF_HIGH_RATE), &out_rate) != CLK_OK \
    || out_rate != (HALF_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get uart0 clock rate */
    if (clk_get_rate(UART0_CORE_CLK, &out_rate) != CLK_OK || out_rate != (HALF_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* set uart0 clock rate to ((HALF_HIGH_RATE)-1), actual rate should set to
       ONE_THIRD_HIGH_RATE */
    if (clk_set_rate(UART0_CORE_CLK, ((HALF_HIGH_RATE) - 1), &out_rate) != CLK_OK \
    || out_rate != (ONE_THIRD_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    /* get uart0 clock rate */
    if (clk_get_rate(UART0_CORE_CLK, &out_rate) != CLK_OK || out_rate != (ONE_THIRD_HIGH_RATE)) {
        rc = CLK_TEST_RC_FAIL;
    }

    return rc;
}

/**
 * \brief	Test function for clk_get_rate
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_get_rate(void)
{
    uint32_t out_rate;
    uint8_t mux_out;
    uint32_t clk_config;

    /* Test invalid parameter case */
    if (clk_get_rate(INVALID_CLK_ID, &out_rate) != CLK_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_get_rate(INVALID_CLK_ID, &out_rate) Fail\n");

        return CLK_TEST_RC_FAIL;
    }

    /* Set PLL0 to high power mode */
    if (clk_set_pll_config(CLK_PLL0, CLK_PLL_CFG_HIGH) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_pll_config(CLK_PLL0, CLK_PLL_CFG_HIGH) Fail\n");

        return CLK_TEST_RC_FAIL;
    }

    /* Positive test - set UART0 mux to PLL0 */
    mux_out = CLK_MUX_OUT_ZERO;
    if (clk_set_mux(UART0_CORE_CLK, mux_out) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(UART0_CORE_CLK, mux_out(0)) Fail\n");

        return CLK_TEST_RC_FAIL;
    }

    /* get UART0 parent clock rate */
    if (clk_get_rate(UART0_CORE_CLK, &out_rate) != CLK_OK || out_rate != ONE_THIRD_HIGH_RATE) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_get_rate(UART0_CORE_CLK, &out_rate %d ) Fail\n", out_rate);

        return CLK_TEST_RC_FAIL;
    }

    /* Positive test with PLL1 */
    if (clk_set_pll_config(CLK_PLL1, CLK_PLL_CFG_HIGH) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_pll_config(CLK_PLL1, CLK_PLL_CFG_HIGH) Fail\n");

        return CLK_TEST_RC_FAIL;
    }

    /* Positive test - set UART0 mux to PLL1 */
    mux_out = CLK_MUX_OUT_ONE;
    if (clk_set_mux(UART0_CORE_CLK, mux_out) != CLK_OK) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_set_mux(UART0_CORE_CLK, mux_out(1)) Fail\n");

        return CLK_TEST_RC_FAIL;
    }

    /* get UART0 parent clock rate */
    if (clk_get_rate(UART0_CORE_CLK, &out_rate) != CLK_OK || out_rate != ONE_THIRD_HIGH_RATE) {
        LOG_DEBUG(LOG_MOD_CLOCK, "clk_get_rate(UART0_CORE_CLK, &out_rate %d ) Fail\n", out_rate);

        return CLK_TEST_RC_FAIL;
    }

    return CLK_TEST_RC_OK;
}
