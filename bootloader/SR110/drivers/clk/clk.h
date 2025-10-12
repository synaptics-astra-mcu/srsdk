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
* @file  clk.h
*
* @brief Clock Driver
*
* @details This file contains exported definitions, variable and function declarations
* 		   of the clock driver.
* 		   SR100 clock driver controls clock gates, PLL, dividers, and muxes of the Global Control Registers (GCR).
*
*/

#ifndef _CLK_H_
#define _CLK_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "clk_ids_b0.h"
#include "hw_reg_macro.h"
#include "Driver_Common.h"
//#include "dev_common.h"
#include "hal_clk.h"
#include "hardware_reg.h"


//**************************** Macro definitions *******************************

/// Additional error codes
#define CLK_ERROR_INVALID_MUX			HAL_CLK_ERROR_INVALID_MUX        		// clock does not have mux
#define CLK_ERROR_INVALID_VALUE			(ARM_DRIVER_ERROR_SPECIFIC - 21)        // invalid value
#define CLK_ERROR_CHILDREN_ENABLED		(ARM_DRIVER_ERROR_SPECIFIC - 22)        // clock can't be disabled when there are active children


//***************************** Type definitions *******************************

typedef enum en_clk_status_t
{
    CLK_RC_CLK_DISABLE = 0,
    CLK_RC_CLK_ENABLE
} en_clk_status;

typedef enum en_clk_pll_t 
{
    CLK_PLL0 = 0,
    CLK_PLL1
} en_clk_pll;

typedef enum en_clk_pll_config_t 
{
    CLK_PLL_CFG_OFF  = 0,
    CLK_PLL_CFG_LOW  = 1,
    CLK_PLL_CFG_MID  = 2,
	CLK_PLL_CFG_MID_PLUS = 3,
    CLK_PLL_CFG_HIGH = 4,
	CLK_PLL_RATES_MAX = 5
} en_clk_pll_config;

#define CLK_CPU_RATE_HIGH					400000000
#define CLK_CPU_RATE_MID					200000000
#define CLK_CPU_RATE_LOW					100000000
#define HW_PLATFORM_RATE			24000000
#define HW_PLATFORM_USB_RATE			24000000
#define BYPASS_BOOT_RATE				12000000
#define PLL_BOOT_RATE					200000000
#define CLK_PLL_HIGH_RATE				400000000

//*************************** Function Declarations ****************************

/**
 * @brief	Initialize default clock configuration
 * @return	ARM_DRIVER_OK
 * @note	@b MUST be called during system initialization
 */
int32_t clk_init_tree(en_clk_pll_config config);

/**
 * @brief	    Enable specific clock by clock id
 * @param[in]   clk_id - The clock ID
 * @note		Assume that clock with propagate never has 2 parents 
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER
 */
int32_t clk_enable(en_hal_clk_ids clk_id);

/**
 * @brief	    Disable specific clock by clock id
 * @param[in]   clk_id - The clock ID
 * @note		Assume that clock with propagate never has 2 parents 
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER
 */
int32_t clk_disable(en_hal_clk_ids clk_id);

/**
 * @brief	    Query if specific clock is enable
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / ARM_DRIVER_ERROR
 *              if success update out param out_status with the current enable status
 */
int32_t clk_is_enabled(en_hal_clk_ids clk_id, en_clk_status *out_status);

/**
 * @brief	    Set clock rate for specific clock
 * @param[in]   clk_id   - The clock ID
 * @param[in]   rate     - Desire rate
 * @param[out]  out_rate - Pointer to clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / ARM_DRIVER_ERROR
 *              if success update out param out_rate with the current clock rate
 * @details     This function should perform any necessary rounding to ensure that the 
 *              actual set rate is as close as possible to the desired rate.
 */
int32_t clk_set_rate(en_hal_clk_ids clk_id, uint32_t rate, uint32_t* out_rate);

/**
 * @brief	    Get clock rate for specific clock
 * @param[in]   clk_id 	 - The clock ID
 * @param[out]  out_rate - Pointer to clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_INVALID_VALUE
 *              if success update out param out_rate with the current clock rate
 */
int32_t clk_get_rate(en_hal_clk_ids clk_id, uint32_t* out_rate);

/**
 * @brief	    Get clock rate of parent clock
 * @param		clk_id		Clock ID
 * @param		out_rate	Pointer to current parent clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK/ARM_DRIVER_ERROR_PARAMETER/CLK_ERROR_INVALID_VALUE
 * 				Function sets out_rate as the parent rate
 */
int32_t clk_get_parent_rate(en_hal_clk_ids clk_id, uint32_t* out_rate);
/**
 * @brief	    Set mux output configuration
 *              Mux configurations: 0/1
 * @param[in]   clk_id  - The clock ID
 * @param[in]   mux_out - The desired muxing configuration
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_MUX
 * @note		There is PLL mux in PLL clock / CGL clock
 */
int32_t clk_set_mux(en_hal_clk_ids clk_id, uint8_t mux_out);

/**
 * @brief	    Get mux output configuration
 * @param[in]   clk_id  - The clock ID
 * @param[out]  out_pll - Pointer to the output muxing configuration that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_MUX
 *              if success update out param mux_out with the current mux output: 0/1
 * @note		There is PLL mux in PLL clock / CGL clock
 */
 int32_t clk_get_mux(en_hal_clk_ids clk_id, uint8_t *mux_out);

/**
 * @brief	    Get clock divider
 * @param[in]   clk_id      - The clock ID
 * @param[out]  out_divider - Pointer to the clock divider that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / ARM_DRIVER_ERROR
 *              if success update out param out_divider with the current clock divider
 */
int32_t clk_get_divider(en_hal_clk_ids clk_id, int *out_divider);

/**
 * @brief	    Set PLL configuration for specific PLL - CLK_PLL0/1
 *              PLL configurations: PLL_OFF/HIGH/MID/LOW
 * @param[in]   pll         - The PLL ID
 * @param[in]   pll_config  - Configuration for the PLL
 * @return	   ARM_DRIVER_OK
 */
int32_t clk_set_pll_config(en_clk_pll pll, en_clk_pll_config pll_config);

/**
 * @brief	    Get PLL configuration for specific PLL
 * @param[in]   pll         - The PLL ID
 * @param[out]  out_config  - Pointer to the PLL configuration that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR
 * 				if success update out param out_config to: CLK_PLL_CFG_OFF/CLK_PLL_CFG_LOW/MID/HIGH
 */
int32_t clk_get_pll_config(en_clk_pll pll, en_clk_pll_config *out_config);

/**
 * @brief	Print clock information for debug:
 *          Clock ID, Rate, Ref Counter, Parent 1 ID, Parent 2 ID, Type, Num Of Children, flags
 * @return	N/A.
 */
void clk_dump_info(uint8_t  clk_id);

void clk_dump_tree(void);

#ifdef __cplusplus
}
#endif

#endif //_CLK_H_
