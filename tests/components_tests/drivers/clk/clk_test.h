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
 * \file    clk_test.h
 *
 * \brief   This file contains exported definitions and function declarations
 * 	        of the clock driver unit test
 *
 * \details
 */

#ifndef _CLK_TEST_H_
#define _CLK_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "clk.h"

//**************************** Macro definitions *******************************

enum clk_test_rc
{
    CLK_TEST_RC_OK = 0,
    CLK_TEST_RC_FAIL = 1
};

#define HIGH_RATE                                       400000000
#define LOW_RATE                                        100000000

#define HALF_HIGH_RATE                                  HIGH_RATE/2
#define ONE_THIRD_HIGH_RATE                             HIGH_RATE/3
#define CLK_MUX_OUT_ONE                                 1
#define CLK_MUX_OUT_ZERO                                0
#define CLK_INVALID_MUX_OUT                             2
#define XTAL_RATE                                       24000000
#define INVALID_CLK_ID                                  MAX_CLOCKS_CLK + 10

//*************************** Function Declarations ****************************

/**
 * \brief	Test init of the clock tree
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_init_tree(void);

/**
 * \brief	Enable/Disable different clocks and check edge cases
 *          Checks enable, disable, is_enabled functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_enable_disable(void);

/**
 * \brief	set/get different clock mux and check edge cases
 *          Checks set_mux, get_mux functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_mux(void);

/**
 * \brief	set/get different pll config and check edge cases
 *          Checks clk_get_pll_config, clk_set_pll_config functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_pll_config(void);

/**
 * \brief	set/get clock rate and check edge cases
 *          Checks clk_set_rate, clk_get_rate, clk_get_divider functions
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_set_get_rate(void);

/**
 * \brief	Test function for clk_get_parent_rate
 *
 * \return	CLK_TEST_RC_OK/FAIL
 */
uint32_t clk_test_clk_get_rate(void);

#ifdef __cplusplus
}
#endif

#endif	// _CLK_TEST_H_
