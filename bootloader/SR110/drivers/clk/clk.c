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
 * @file 	clk.c
 *
 * @brief   This file contains clock driver function implementations
 *
 */


//****************************** Include files *********************************

#include "hardware_reg.h"
#include "clk.h"
#include "clk_internal.h"

//**************************** Macro definitions *******************************

	#define CTRL_A_BYPASS_ADDRESS			(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET)
	#define PLL_CLK_BASE_ADDRESS			AON_MAIN_BASE_ADDRESS

	#define CTRL_A_REFDIV_OFFSET			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_POS
	#define CTRL_A_FBDIV_OFFSET				AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_POS
	#define CTRL_A_BYPASS					AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_MASK
	#define CRTL_A_DACPD					AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_MASK
	#define CTRL_A_DSMPD					AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_MASK
	#define CTRL_A_FOUTPOSTDIVPD			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_MASK
	#define CTRL_A_FOUTVCOPD				AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_MASK


#define SYSPLL1_CTRLA_ENABLE_MASK			((0xF << 1) | (0xE << 7))
#define SYSPLL1_CTRLA_DISABLE_MASK			((0xE << 1) | (0xE << 7))
#define FIELD_WIDTH_SINGLE_BIT 				1
#define FIELD_WIDTH_TWO_BITS 				2
#define FIELD_WIDTH_THREE_BITS 				3

//*************************** Variable Definitions *****************************


	st_clk_pll_pre_calc_config pll_rates[CLK_PLL_RATES_MAX] =
	{
	// 	  Total FOUT[0] post divide is POSTDIV0+1
	//	  in rate ,	out rate , ref_div, fbdiv, frac, postdiv0, postdiv1
		{ 24000000, 24000000,  	 1,		 1,  	0, 		1, 		1 }, 		// CLK_PLL_CFG_OFF TODO: Update dividers
		{ 24000000, 120000000, 	 1,		 40, 	0, 		7, 		1 },		// CLK_PLL_CFG_LOW TODO: Update dividers
		{ 24000000, 192000000, 	 1,		 40, 	0, 		4, 		1 },		// CLK_PLL_CFG_MID TODO: Update dividers
		{ 24000000, 200000000, 	 2,		 100, 	0, 		5, 		1 },		// CLK_PLL_CFG_MID_PLUS
		{ 24000000, 400000000, 	 2,		 100, 	0, 		2, 		1 }			// CLK_PLL_CFG_HIGH
	};

	typedef struct clock_divider_pair
	{
		en_hal_clk_ids clk_id;
		uint32_t base_addr;
		uint32_t reg_offset;
		uint32_t field_offset;
		uint32_t divider_val;
	} st_clock_divider_pair;


	const st_clock_divider_pair clock_divider_array[] =
	{
		{GEAR3_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL_OFFSET, LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_POS, 2},
		/*Todo: fill info about clocks: {LPS_IMG_CLK, Add register, add field,  Add divider register, 2},
		{LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, add field, Add divider register, 2}, */
	};
//*************************** External Variable Definitions ****************************

extern st_clk_info clocks[MAX_CLOCKS_CLK];


//******************************* Function definitions *******************************

/**
 * @brief	get clk struct from clock ID
 * 
 * @return	pointer to clock struct / NULL for invalid clock ID
 */
static st_clk_info* clk_get_clk_from_id(en_hal_clk_ids clk_id)
{
	if (clk_id >= MAX_CLOCKS_CLK || clk_id < 0)
	{
		return NULL;
	}
	return &clocks[clk_id];
}

/**
 * @brief	    Get oscillator clock rate
 * @param[in]   clk_id - The clock ID
 * @return	   	Clock rate
 */
static int32_t clk_osc_get_rate(uint8_t  clk_id)
{
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	return p_clk->rate;
}

/**
 * @brief	    Get mux for select pll mux
 * @param[in]   clk_id  - The clock ID
 * @return	    0 -> use pll
 * 				1 -> bypass pll
 */
static int32_t clk_pll_get_mux(uint8_t  clk_id)
{
	uint32_t mux_out;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	mux_out = hw_reg_read_field(CTRL_A_BYPASS_ADDRESS, p_clk->position, FIELD_WIDTH_SINGLE_BIT); // return the external pll bypass switch
	return mux_out;
}


/**
 * @brief	    Set mux for select pll mux
 *              0 - use pll, 1 - bypass pll
 * @param[in]   clk_id  - The clock ID
 * @param[in]   clk_in  - mux value to set
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_pll_set_mux(uint8_t  clk_id, uint8_t clk_in)
{
	st_clk_info *p_clk;
	uint32_t temp_reg;
	
	// set both muxes - pll internal mux and outside switch 
	// internal PLL mux
	p_clk = clk_get_clk_from_id(clk_id);
	temp_reg = hw_reg_read(PLL_CLK_BASE_ADDRESS + p_clk->reg_addr);
	temp_reg &= (~(0x1 << PLL_BYPASS_POS));			 						// clear the BYPASS[0] bit
	temp_reg |= ((((uint32_t)clk_in) & 0x1) << PLL_BYPASS_POS);  	 		// set clk_in to select pll bypass mode
	hw_reg_write(PLL_CLK_BASE_ADDRESS + p_clk->reg_addr, temp_reg); 		// write the new register
	// external mux syspll0/1_clkout

	temp_reg = hw_reg_read(CTRL_A_BYPASS_ADDRESS);
	temp_reg &= (~(0x1 << p_clk->position));			 					// clear System PLL Bypass switch bit
	temp_reg |= ((((uint32_t)clk_in) & 0x1) << p_clk->position);  	 		// set clk_in to select pll bypass mode


	hw_reg_write(CTRL_A_BYPASS_ADDRESS, temp_reg); 		// write the new register

	return ARM_DRIVER_OK;
}

/**
 * @brief	    Get PLL clock rate 
 * @param[in]   clk_id - The clock ID
 * @return	   	Clock rate / CLK_INVALID_VALUE
 */
static int32_t clk_pll_get_rate(uint8_t  clk_id)
{
	st_clk_info *p_clk;
	int32_t ret;
	int32_t pll_mux;
	uint32_t out_rate;

	p_clk = clk_get_clk_from_id(clk_id);
	pll_mux = clk_pll_get_mux(clk_id); // 0 - use pll, 1- bypass pll
	// if bypass pll -> get parent rate
	if (pll_mux == BYPASS_PLL)
	{
		ret = clk_get_rate(p_clk->parent_id, &out_rate);
		if (ret != ARM_DRIVER_OK)
		{
			out_rate = CLK_INVALID_VALUE;
		}
	}
	else
	{
		// if use pll -> get pll rate
		out_rate = p_clk->rate;
	}
	return out_rate;
}

/**
 * @brief	    Enable gate clock by clock id
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_gate_enable(uint8_t  clk_id)
{
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// clear the old bit, set 1 to enable the clock, write the new register
	hw_reg_write_field(p_clk->reg_base + p_clk->reg_addr, p_clk->position, FIELD_WIDTH_SINGLE_BIT, 1);

	return ARM_DRIVER_OK;
}

/**
 * @brief	    Disable gate clock by clock id
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_gate_disable(uint8_t  clk_id)
{
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// clear the old bit to disable the clock, write the new register
	hw_reg_write_field(p_clk->reg_base + p_clk->reg_addr, p_clk->position, FIELD_WIDTH_SINGLE_BIT, 0);
	return ARM_DRIVER_OK;
}

/**
 * @brief	    Query if specific gate clock is enable
 * @param[in]   clk_id - The clock ID
 * @return	    0 - disable
 * 				1 - enable
 */
static int32_t clk_gate_is_enabled(uint8_t  clk_id)
{

	uint32_t is_enabled;
	st_clk_info *p_clk;
	
	// if the clock is reference clock it doesn't have a register to read from and it's always on
	if (IS_CLK_REF_CLK(clk_id))
	{
		p_clk = clk_get_clk_from_id(clk_id);
		if (p_clk->position == 1)
		{
			if (p_clk->ref_count == 1)
			{
				is_enabled = 1;
			}
			else
			{
				is_enabled = 0;
			}
		}
		else
		{
			is_enabled = 1;
		}
	}
	else	// read the register value
	{
		p_clk = clk_get_clk_from_id(clk_id);
		is_enabled = (((hw_reg_read(p_clk->reg_base + p_clk->reg_addr)) & (0x1 << p_clk->position)) >> p_clk->position); // return the enable bit
	}
	return is_enabled;
}

/**
 * @brief	    Enable clock generation logic clock by clock id
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_cgl_enable(uint8_t  clk_id)
{
	uint32_t temp_reg;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
	temp_reg &= (~(0x1)); 											// clear the old bit
	temp_reg |= 0x1;  	 											// set 1 to enable the clock
	hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register
	return ARM_DRIVER_OK;
}

/**
 * @brief	    Disable clock generation logic clock by clock id
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_cgl_disable(uint8_t  clk_id)
{
	uint32_t temp_reg;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
	temp_reg &= (~(0x1)); 											// clear the old bit
	hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg); 		// write the new register
	return ARM_DRIVER_OK;
}

/**
 * @brief	    Query if specific cgl clock is enable
 * @param[in]   clk_id - The clock ID
 * @return	    0 - disable
 * 				1 - enable
 */
static int32_t clk_cgl_is_enabled(uint8_t  clk_id)
{
	uint32_t is_enabled;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	is_enabled = hw_reg_read_field(p_clk->reg_base + p_clk->reg_addr, CGL_ENABLE_POS, FIELD_WIDTH_SINGLE_BIT); // read the enable bit
	return is_enabled;
}

/**
 * @brief	    Get input PLL mux for cgl clock
 * @param[in]   clk_id  - The clock ID
 * @return	    0 -> PLL0 
 * 				1 -> PLL1
 */
static int32_t clk_cgl_get_mux(uint8_t  clk_id)
{
	uint32_t mux_out;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	mux_out = hw_reg_read_field(p_clk->reg_base + p_clk->reg_addr, CGL_PLL_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT); // return the enable bit

	return mux_out;
}

/**
 * @brief	    Set mux for sellect input PLL for cgl clock
 *              Can be sellect between CLK_PLL0/1
 * @param[in]   clk_id  - The clock ID
 * @param[in]   clk_in  - mux value to set
 * @return	    ARM_DRIVER_OK
 */
static int32_t clk_cgl_set_mux(uint8_t  clk_id, uint8_t clk_in)
{
	uint32_t temp_reg;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
	temp_reg &= (~(0x1 << CGL_PLL_SWITCH_POS)); 					// clear the old bit
	temp_reg |= (((uint32_t)clk_in) & 0x1) << CGL_PLL_SWITCH_POS;	// set clk_in to select pll
	hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register
	return ARM_DRIVER_OK;
}

/**
 * @brief	    Get divider of cgl clock
 * @param[in]   clk_id - The clock ID
 * @return	    Clock divider
 */
static int32_t clk_cgl_get_divider(uint8_t  clk_id)
{
	uint32_t div_switch, div3_switch, sel_val;
	int32_t out_div = 1;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// read div3 switch value
	div3_switch = hw_reg_read_field(p_clk->reg_base + p_clk->reg_addr, CGL_DIV3_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT);

	if (div3_switch)
	{
		out_div = 3;
	}
	else
	{
		// read div switch value
		div_switch = hw_reg_read_field(p_clk->reg_base + p_clk->reg_addr, CGL_DIV_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT);

		if (div_switch)
		{
			// read sel value
			sel_val = hw_reg_read_field(p_clk->reg_base + p_clk->reg_addr, CGL_DIV_SEL_POS, FIELD_WIDTH_THREE_BITS);

			switch (sel_val)
			{
				case 1:
				{
					out_div = 2;
					break;
				}
				case 2:
				{
					out_div = 4;
					break;
				}
				case 3:
				{
					out_div = 6;
					break;
				}
				case 4:
				{
					out_div = 8;
					break;
				}
				case 5:
				{
					out_div = 12;
					break;
				}
			}
		}
		else
		{
			// no divider
			out_div = 1; 
		}
	}

	if (clk_id == GEAR2_BASE_CLK)
	{
		out_div = 4;
	}

	return out_div;
}

/**
 * @brief	    write divider of cgl clock to registers
 * @param[in]   clk_id 	 - The clock ID
 * @param[in]   divider  - The desire divider to set, can be 2,4,6,8,12 
 * @param[in]   mux_out  - pll mux 0/1
 * @param[in]   pll_mode - old pll mode - bypass pll or use pll
 * @return	    N\A.
 */
static void clk_cgl_write_divider(uint8_t  clk_id, int32_t divider, int32_t mux_out, int32_t pll_mode)
{
	uint32_t temp_reg;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// set div switch to output 0
	temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
	temp_reg &= (~(0x1 << CGL_DIV_SWITCH_POS));						// set div switch to 0
	hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);	// write the new register
	// set sel to divide by 2
	temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
	temp_reg &= (~(0x7 << CGL_DIV_SEL_POS));						// clear sel
	switch (divider)
	{
		case 2:
		{
			temp_reg |= (0x1 << CGL_DIV_SEL_POS);					// set sel to 1 -> divide by 2
			break;
		}
		case 4:
		{
			temp_reg |= (0x2 << CGL_DIV_SEL_POS);					// set sel to 2 -> divide by 4
			break;
		}
		case 6:
		{
			temp_reg |= (0x3 << CGL_DIV_SEL_POS);					// set sel to 3 -> divide by 6
			break;
		}
		case 8:
		{
			temp_reg |= (0x4 << CGL_DIV_SEL_POS);					// set sel to 4 -> divide by 8
			break;
		}
		case 12:
		{
			temp_reg |= (0x5 << CGL_DIV_SEL_POS);					// set sel to 5 -> divide by 12
			break;
		}

	}
	hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register
	// set div3 switch to output 0
	hw_reg_write_field(p_clk->reg_base + p_clk->reg_addr, CGL_DIV3_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT, 0);
	// reset pll mode 
	if (mux_out == CLK_PLL0)
	{
		clk_pll_set_mux(SYSPLL0_CLKOUT, pll_mode);
	}
	else // mux_out == CLK_PLL1
	{
		clk_pll_set_mux(SYSPLL1_CLKOUT, pll_mode);
	}
	// set div switch to output 1
	hw_reg_write_field(p_clk->reg_base + p_clk->reg_addr, CGL_DIV_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT, 1);
}

/**
 * @brief	    Set divider of cgl clock
 * @param[in]   clk_id 	- The clock ID
 * @param[in]   divider - The desire divider to set
 * @return	    N\A.
 */
static void clk_cgl_set_divider(uint8_t  clk_id, int32_t divider)
{
	uint32_t temp_reg;
	int32_t mux_out, pll_mode;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// get pll mux
	mux_out = clk_cgl_get_mux(clk_id);
	// save old pll mode and set it to bypass
	if (mux_out == CLK_PLL0)
	{
		pll_mode = clk_pll_get_mux(SYSPLL0_CLKOUT);
		clk_pll_set_mux(SYSPLL0_CLKOUT, BYPASS_PLL);
	}
	else // mux_out == CLK_PLL1
	{
		pll_mode = clk_pll_get_mux(SYSPLL1_CLKOUT);
		clk_pll_set_mux(SYSPLL1_CLKOUT, BYPASS_PLL);
	}
	switch (divider)
	{
		case 1:
		{
			// set div switch to output 0
			temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
			temp_reg &= (~(0x1 << CGL_DIV_SWITCH_POS));						// set div switch to 0
			hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register

			// set div3 switch to output 0
			temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
			temp_reg &= (~(0x1 << CGL_DIV3_SWITCH_POS));					// set div3 switch to 0
			hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register

			// reset pll mode 
			if (mux_out == CLK_PLL0)
			{
				clk_pll_set_mux(SYSPLL0_CLKOUT, pll_mode);
			}
			else // mux_out == CLK_PLL1
			{
				clk_pll_set_mux(SYSPLL1_CLKOUT, pll_mode);
			}
			break;
		}
		case 3:
		{
			// set div3 switch to output 1
			temp_reg = hw_reg_read(p_clk->reg_base + p_clk->reg_addr);
			temp_reg &= (~(0x1 << CGL_DIV3_SWITCH_POS));					// clear div3 switch
			temp_reg |= (0x1 << CGL_DIV3_SWITCH_POS);						// set div3 switch to 1
			hw_reg_write(p_clk->reg_base + p_clk->reg_addr, temp_reg);		// write the new register

			// reset pll mode 
			if (mux_out == CLK_PLL0)
			{
				clk_pll_set_mux(SYSPLL0_CLKOUT, pll_mode);
			}
			else // mux_out == CLK_PLL1
			{
				clk_pll_set_mux(SYSPLL1_CLKOUT, pll_mode);
			}
			break;
		}
		default: // divider = 2 or 4 or 6 or 8 or 12
		{
			clk_cgl_write_divider(clk_id, divider, mux_out, pll_mode);
		}
		
	}
}

/**
 * @brief	    Get CGL parent clock rate
 * @param		clk_id - Clock ID
 * @return	   	Clock rate or CLK_INVALID_VALUE error code
 */
static int32_t clk_cgl_get_parent_rate(uint8_t  clk_id)
{
	st_clk_info *p_clk;
	int32_t ret, pll_mux;
	uint32_t parent_rate;

	p_clk = clk_get_clk_from_id(clk_id);
	pll_mux = clk_cgl_get_mux(clk_id); 						// Mux options - 0: PLL0 , 1: PLL1

	if (pll_mux == CLK_PLL0)
	{
		// PLL0: get first parent's rate
		ret = clk_get_rate(p_clk->parent_id, &parent_rate);
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}
	else
	{
		// PLL1: get second parent's rate
		ret = clk_get_rate(p_clk->parent_id2, &parent_rate);
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}

	return parent_rate;
}

/**
 * @brief	    Get CGL clock rate 
 * @param[in]   clk_id - The clock ID
 * @return	   	Clock rate / CLK_INVALID_VALUE
 * @note		There is assumption that cgl parents is PLL0 and PLL1
 */
static int32_t clk_cgl_get_rate(uint8_t  clk_id)
{
	st_clk_info *p_clk;
	int32_t ret;
	int32_t pll_mux, divider, out_rate;
	uint32_t parent_rate;
	p_clk = clk_get_clk_from_id(clk_id);
	pll_mux = clk_cgl_get_mux(clk_id);						// 0 -> PLL0, 1 -> PLL1

	if (pll_mux == CLK_PLL0)											// if PLL0 -> get parent rate
	{
		ret = clk_get_rate(p_clk->parent_id, &parent_rate); 
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}
	else													// if PLL1 -> get parent2 rate
	{
		ret = clk_get_rate(p_clk->parent_id2, &parent_rate); 
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}
	//get cgl divider
	divider = clk_cgl_get_divider(clk_id);
	// calc out rate
	out_rate = parent_rate / divider;
	return out_rate;
}

/**
 * @brief	    Set CGL clock rate
 * @param[in]   clk_id - The clock ID
 * @param[in]   rate   - Desire rate
 * @return	    Actual clock rate that was set / CLK_INVALID_VALUE for failure
 * @details     This function should perform any necessary rounding to ensure that the 
 *              actual set rate is as close as possible to the desired rate.
 * @note		There is assumption that cgl parents is PLL0 and PLL1
 */
static int32_t clk_cgl_set_rate(uint8_t  clk_id, int32_t rate)
{
	st_clk_info *p_clk;
	int32_t ret;
	int32_t pll_mux, divider;
	uint32_t parent_rate;

	p_clk = clk_get_clk_from_id(clk_id);
	pll_mux = clk_cgl_get_mux(clk_id);						// 0 -> PLL0 , 1 -> PLL1

	if (pll_mux == CLK_PLL0)									// if PLL0 -> get parent rate
	{
		ret = clk_get_rate(p_clk->parent_id, &parent_rate); 
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}
	else													// if PLL1 -> get parent2 rate
	{
		ret = clk_get_rate(p_clk->parent_id2, &parent_rate); 
		if (ret != ARM_DRIVER_OK)
		{
			return CLK_INVALID_VALUE;
		}
	}

	if (rate > parent_rate)									// if desired rate is greater than parent -> can't set the new rate
	{
		return CLK_INVALID_VALUE;
	}
	else if (rate == parent_rate)							// parent = rate
	{
		divider = 1;										// no need to divide
	}
	else if (rate >= (parent_rate / 2)) 					// parent > rate >= parent/2
	{
		divider = 2;
	}
	else if (rate >= (parent_rate / 3))						// parent/2 > rate >= parent/3
	{
		divider = 3;
	}
	else if (rate >= (parent_rate / 4))						// parent/3 > rate >= parent/4
	{
		divider = 4;
	}
	else if (rate >= (parent_rate / 6))						// parent/4 > rate >= parent/6
	{
		divider = 6;
	}
	else if (rate >= (parent_rate / 8))						// parent/6 > rate >= parent/8
	{
		divider = 8;
	}
	else													// parent/8 > rate
	{
		divider = 12;
	}

	clk_cgl_set_divider(clk_id, divider);					// write the new divider value to registers
	p_clk->rate = parent_rate / divider;					// calc out rate
	return p_clk->rate;
}

static int32_t get_divider_pre_clock(uint8_t  clk_id)
{
	int i;
	int32_t divider_mux, divider = 1;

	for (i = 0; i < sizeof(clock_divider_array) / sizeof(clock_divider_array[0]); i++)
	{
		if (clock_divider_array[i].clk_id == clk_id)
		{
			// Clock has a divider, read the mux value from the register address to set the clock input according to it
			divider_mux = hw_reg_read_field(clock_divider_array[i].base_addr + clock_divider_array[i].reg_offset, clock_divider_array[i].field_offset, FIELD_WIDTH_SINGLE_BIT);
			if (divider_mux == 1)
			{
				divider = clock_divider_array[i].divider_val;
			}
			break;
		}
	}

	return divider;
}
//**************************** clock structs functions ****************************

const st_clk_ops clk_osc_ops = 
{
	.get_rate = clk_osc_get_rate,
};

const st_clk_ops clk_pll_ops = 
{
	.get_rate = clk_pll_get_rate,
	.get_mux = clk_pll_get_mux,
	.set_mux = clk_pll_set_mux,
};

const st_clk_ops clk_gate_ops = 
{
	.enable = clk_gate_enable,
	.disable = clk_gate_disable,
	.is_enabled = clk_gate_is_enabled,
};

const st_clk_ops clk_cgl_ops = 
{
	.enable = clk_cgl_enable,
	.disable = clk_cgl_disable,
	.is_enabled = clk_cgl_is_enabled,
	.get_divider = clk_cgl_get_divider,
	.get_mux = clk_cgl_get_mux,
	.set_mux = clk_cgl_set_mux,
	.get_rate = clk_cgl_get_rate,
	.set_rate = clk_cgl_set_rate,
	.get_parent_rate = clk_cgl_get_parent_rate,
};



//**************************** Functions definitions ****************************


/**
 * @brief	Initialize clock configurations of PLL and CPU clock
 *
 * @return	N/A.
 */
static void clk_default_init(en_clk_pll_config config)
{

	st_clk_info *p_clk;
	uint32_t strap0_val, test_val;
	uint32_t pll_config = CLK_PLL_HIGH_RATE;

	// set PLL0/1 configuration: CLK_PLL_CFG_LOW/MID/HIGH
	test_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, TEST);
	strap0_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP0);
	
	if (config == CLK_PLL_CFG_OFF)		// Bypass PLL
	{
		//set PLL to bypass mode
		clk_pll_set_mux(CLK_PLL0, BYPASS_PLL);
		clk_pll_set_mux(CLK_PLL1, BYPASS_PLL);
		pll_config = BYPASS_BOOT_RATE;
	}
	
	p_clk = clk_get_clk_from_id(SYSPLL0_CLKOUT);
	p_clk->rate = pll_config; // Set SYSPLL0_CLKOUT as high rate in the clock tree
	p_clk = clk_get_clk_from_id(SYSPLL1_CLKOUT);
	p_clk->rate = pll_config; // Set SYSPLL1_CLKOUT as high rate in the clock tree
	
	if ((strap0_val && test_val) && config != CLK_PLL_CFG_OFF)
	{
		// HW bypass mode, set strap values to PLL mode (No bypass)
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_FORCE_RESOURCE, STRAP0, 0);
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_UPDATE, ALL_CLK_CFG, 1);
	}

	if (config == CLK_PLL_CFG_HIGH)
	{
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0); // Close divider before gear3_base_clk
		HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 0); // close CPU clock divider
	}
	else if (config == CLK_PLL_CFG_MID)
	{
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0); // Close divider before gear3_base_clk
		HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1); // enable CPU clock divider
	}
	else if (config == CLK_PLL_CFG_LOW)
	{
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1) // enable divider before gear3_base_clk
		HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1) // enable CPU clock divider
	}

	// Set reference clock ref_counter to 1
	p_clk = clk_get_clk_from_id(SOC_REF_CLK);
	p_clk->ref_count++;
	p_clk = clk_get_clk_from_id(CPU_CNT_CLK);
	p_clk->ref_count++;


	// Set CPU clock reference counter to 1 - CPU clock is always on
	p_clk = clk_get_clk_from_id(CPU_CLK);
	p_clk->ref_count++;

	// Set CPU clock rate
	clk_get_rate(CPU_CLK, &p_clk->rate);
}




/**
 * @brief		check if current clock is enable and update path to root
 * @param[in]   clk_id - The clock ID
 * @return		N/A.
 */
static void clk_recursive_enable_check_and_update(uint8_t  clk_id)
{
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	// check is enable
	if (p_clk->p_clk_ops->is_enabled && 
		p_clk->p_clk_ops->is_enabled(clk_id))
	{
		p_clk->ref_count++;
		clk_get_rate(clk_id, &p_clk->rate);
	}
	// update parent if needed
	if (p_clk->flags.propagate_status)
	{
		clk_recursive_enable_check_and_update(p_clk->parent_id);
	}
}

/**
 * @brief Decrement the ref_count of a clock if it's previously incremented
 *
 * @param clk_id Clock ID to check and decrement its ref_count
 */
static void decrement_ref_count_if_one(uint8_t clk_id)
{
    st_clk_info *p_clk = clk_get_clk_from_id(clk_id);
    if (p_clk->ref_count == 1)
    {
        p_clk->ref_count--;
    }
}

/**
 * @brief	sync the hardware status with the clock tree
 * 
 * @return	N/A.
 */
static void clk_sync_tree(void)
{
	uint8_t i;
	st_clk_info *p_clk;

	// TODO: Confirm that 'ref_count' is incremented at the correct location (Remove next function calls if not)
	decrement_ref_count_if_one(CPU_CNT_CLK);

	// iterate over all the leafs clocks read the hardware status and update accordingly 
	for (i = 0; i < MAX_CLOCKS_CLK; i++)
	{
		p_clk = clk_get_clk_from_id(i);
		// check if leaf
		if (p_clk->num_children == 0)
		{
			clk_recursive_enable_check_and_update(i);
		}
	}
}

/**
 * @brief	update the num of children for every clock in the tree
 * 
 * @return	N/A.
 */
static void clk_populate_tree(void)
{
	int i;
	st_clk_info *p_clk, *p_parent1, *p_parent2;

	for (i = 0; i < MAX_CLOCKS_CLK; i++)
	{
		p_clk = clk_get_clk_from_id((en_hal_clk_ids)i);

	    // if it is a root clock, do nothing 
		if (p_clk->parent_id == MAX_CLOCKS_CLK)
		{
			continue;
		}
		p_parent1 = clk_get_clk_from_id(p_clk->parent_id);
		p_parent1->num_children++;
		if (p_clk->parent_id2 != NULL_CLK)
		{
			p_parent2 = clk_get_clk_from_id(p_clk->parent_id2);
			p_parent2->num_children++;
		}
	}
}

/**
 * @brief	Print clock information for debug:
 *          Clock ID, Rate, Ref Counter, Parent 1 ID, Parent 2 ID, Type, Num Of Children, flags
 * @return	N/A.
 */
void clk_dump_info(uint8_t  clk_id)
{
	st_clk_info* p_clk;
	
	p_clk = clk_get_clk_from_id(clk_id);
	clk_get_rate(clk_id, &p_clk->rate);
}

/**
 * @brief	Print all clock tree information for debug:
 *			for each clock:
 *          Clock ID, Rate, Ref Counter, Parent 1 ID, Parent 2 ID, Type, Num Of Children, flags
 * @return	N/A.
 */
void clk_dump_tree(void)
{
	uint8_t i;
	for (i = 0; i < MAX_CLOCKS_CLK; i++)
	{
		clk_dump_info(i);
	}
}

/**
 * @brief	Initialize default clock configuration and populate the tree
 * @return	ARM_DRIVER_OK
 * @note	@b MUST be called during system initialization
 */
int32_t clk_init_tree(en_clk_pll_config config)
{
	clk_default_init(config);

	clk_populate_tree();

	clk_sync_tree();
	


	return ARM_DRIVER_OK;
}

/**
 * @brief	    Enable specific clock by clock id
 * @param[in]   clk_id - The clock ID
 * @note		Assume that clock with propagate never has 2 parents 
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER
 */
int32_t clk_enable(en_hal_clk_ids clk_id)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;
	
	// cpu clock and ref clock are always on
	if (clk_id == CPU_CLK ||
	 	clk_id <= SOC_REF_CLK || 
		IS_CLK_REF_CLK(clk_id))
	{
		p_clk = clk_get_clk_from_id(clk_id);
		if (p_clk->position == 1 && p_clk->ref_count == 0)
		{
			// if position equals 1 - clock is ref clock, and clock enable default is OFF
			// Increment ref_count to enable clock
			p_clk->ref_count++;
		}
		return ret;
	}
	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL) 
	{
		return ARM_DRIVER_ERROR_PARAMETER;		// invalid clock ID
	}
	// first switch on the parent if possible
	if (p_clk->flags.propagate_status) 
	{
		ret = clk_enable(p_clk->parent_id);
		if (ret != ARM_DRIVER_OK)
		{
			return ret;
		}
	}
	// now switch on the clk
	if (p_clk->p_clk_ops->enable &&
		p_clk->ref_count == 0)
	{
		ret = p_clk->p_clk_ops->enable(clk_id);
	}
	p_clk->ref_count++;
	return ret;
}

/**
 * @brief	    Disable specific clock by clock id
 * @param[in]   clk_id - The clock ID
 * @note		Assume that clock with propagate never has 2 parents 
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER
 */
int32_t clk_disable(en_hal_clk_ids clk_id)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	// cpu clock and ref clock are always on 
	if (clk_id == CPU_CLK ||
	 	clk_id <= SOC_REF_CLK || 
		IS_CLK_REF_CLK(clk_id))
	{
		p_clk = clk_get_clk_from_id(clk_id);
		if (p_clk->position == 1)
		{
			if (p_clk->ref_count == 1)
			{
				p_clk->ref_count--;
			}
		}
		return ret;
	}

	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL)		
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}

   // Check if the clock has enabled children, do not disable clock in this case
	if (p_clk->ref_count > 1)
	{
		// Clock has enabled children
		return CLK_ERROR_CHILDREN_ENABLED;
	}
	// If clock is disabled already, do not do anything
	if (p_clk->ref_count == 0)		
	{
		return ARM_DRIVER_OK;
	}

	// decrement the ref counter
	p_clk->ref_count--;

	// Determine if the clock can be disabled based on its type
	if (p_clk->p_clk_ops->disable)
	{
		ret = p_clk->p_clk_ops->disable(clk_id);
		if (ret != ARM_DRIVER_OK)
		{
			return ret;
		}
	}

	// switch off parent as well
	if (p_clk->flags.propagate_status)
	{
		ret = clk_disable(p_clk->parent_id);
		// If parent clock can't be disabled because it has active children, return ok
		if (ret == CLK_ERROR_CHILDREN_ENABLED)
		{
			ret = ARM_DRIVER_OK;
		}
	}

	return ret;
}

/**
 * @brief	    Query if specific clock is enable
 * @param[in]   clk_id - The clock ID
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / ARM_DRIVER_ERROR
 *              if success update out param out_status with the current enable status
 */
int32_t clk_is_enabled(en_hal_clk_ids clk_id, en_clk_status *out_status)
{
	int32_t ret = ARM_DRIVER_OK;
	int refcount_ret = 1;
	st_clk_info *p_clk;
	
	// check ref counter for enable status
	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (p_clk->ref_count > 0)
	{
		refcount_ret = 1;
	}
	else
	{
		refcount_ret = 0;
	}
	if (refcount_ret == 1)
	{
		*out_status = CLK_RC_CLK_ENABLE;
	}
	else
	{
		*out_status = CLK_RC_CLK_DISABLE;
	}

	return ret;
}

/**
 * @brief	    Set clock rate for specific clock
 * @param[in]   clk_id   - The clock ID
 * @param[in]   rate     - Desire rate
 * @param[out]  out_rate - Pointer to clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_VALUE
 * 				if success update out param out_rate with the current clock rate
 * @details     This function should perform any necessary rounding to ensure that the 
 *              actual set rate is as close as possible to the desired rate.
 */
int32_t clk_set_rate(en_hal_clk_ids clk_id, uint32_t rate, uint32_t* out_rate)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (p_clk->p_clk_ops->set_rate)
	{
		if (clk_id == CPU_CLK)
		{
			if (rate == CLK_CPU_RATE_HIGH)
			{
				HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0) // Close divider before gear3_base_clk
				HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 0) // close CPU clock divider

			}
			else if (rate == CLK_CPU_RATE_MID)
			{
				HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0) // Close divider before gear3_base_clk
				HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1) // enable CPU clock divider
			}
			else if (rate == CLK_CPU_RATE_LOW)
			{
				HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1) // enable divider before gear3_base_clk
				HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1) // enable CPU clock divider
			}
		}
		*out_rate = (uint32_t)p_clk->p_clk_ops->set_rate(clk_id, rate);
		if (*out_rate == CLK_INVALID_VALUE)
		{
			return CLK_ERROR_INVALID_VALUE;
		}
	}
	else
	{
		return CLK_ERROR_INVALID_VALUE;
	}

	return ret;
}

/**
 * @brief	    Get clock rate for specific clock
 * @param[in]   clk_id 	 - The clock ID
 * @param[out]  out_rate - Pointer to clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_VALUE
 * 				if success update out param out_rate with the current clock rate
 */
int32_t clk_get_rate(en_hal_clk_ids clk_id, uint32_t* out_rate)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);

	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (p_clk->p_clk_ops->get_rate)
	{
		*out_rate = p_clk->p_clk_ops->get_rate(clk_id);
	}
	else 	// gate clock
	{
		ret = clk_get_rate(p_clk->parent_id, out_rate);
	}
	if (*out_rate == CLK_INVALID_VALUE)
	{
		return CLK_ERROR_INVALID_VALUE;
	}
	*out_rate /= get_divider_pre_clock(clk_id);

	// update SW value every HW read
	p_clk->rate = *out_rate;
	return ret;
}

/**
 * @brief	    Get clock rate of parent clock
 * @param		clk_id		Clock ID
 * @param		out_rate	Pointer to current parent clock rate that will be filled if success
 * @return	    ARM_DRIVER_OK/ARM_DRIVER_ERROR_PARAMETER/CLK_ERROR_INVALID_VALUE
 * 				Function sets out_rate as the parent rate
 */
int32_t clk_get_parent_rate(en_hal_clk_ids clk_id, uint32_t* out_rate)
{
	int32_t return_val = ARM_DRIVER_OK;

	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);

	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (p_clk->p_clk_ops->get_parent_rate)
	{
		*out_rate = p_clk->p_clk_ops->get_parent_rate(clk_id);
	}
	else 	// gate clock
	{
		return_val = clk_get_rate(p_clk->parent_id, out_rate);
	}
	if (*out_rate == CLK_INVALID_VALUE)
	{
		return CLK_ERROR_INVALID_VALUE;
	}
	return return_val;
}

/**
 * @brief	    Set mux output configuration
 *              Options for PLL/CGL: 0/1
 * 				Options for I2S CTRL: 0/1/2/3
 * @param[in]   clk_id  - The clock ID
 * @param[in]   mux_out - The desire muxing configuration
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_MUX
 * @note		There is PLL mux in PLL clock / CGL clock / I2S CTRl clock
 */
int32_t clk_set_mux(en_hal_clk_ids clk_id, uint8_t mux_out)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL) 
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (mux_out > PLL_CGL_MUX_MAX_VAL)			// all other clocks have 1bit switch
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if(p_clk->p_clk_ops->set_mux)
	{
		ret = p_clk->p_clk_ops->set_mux(clk_id, mux_out);
	}
	else
	{
		return CLK_ERROR_INVALID_MUX;
	}

	return ret;
}

/**
 * @brief	    Get mux output configuration
 * @param[in]   clk_id  - The clock ID
 * @param[out]  out_pll - Pointer to the output muxing configuration that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / CLK_ERROR_INVALID_MUX
 *              if success update out param mux_out with the current mux output: 0/1/2/3
 * @note		There is PLL mux in PLL clock / CGL clock / I2S CTRl clock
 */
 int32_t clk_get_mux(en_hal_clk_ids clk_id, uint8_t *mux_out)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if(p_clk->p_clk_ops->get_mux)
	{
		*mux_out = (uint8_t)p_clk->p_clk_ops->get_mux(clk_id);
	}
	else
	{
		return CLK_ERROR_INVALID_MUX;
	}

	return ret;
}

/**
 * @brief	    Get clock divider
 * @param[in]   clk_id      - The clock ID
 * @param[out]  out_divider - Pointer to the clock divider that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR_PARAMETER / ARM_DRIVER_ERROR
 * 				if success update out param out_divider with the current clock divider
 */
int32_t clk_get_divider(en_hal_clk_ids clk_id, int* out_divider)
{
	int32_t ret = ARM_DRIVER_OK;
	st_clk_info *p_clk;

	p_clk = clk_get_clk_from_id(clk_id);
	if (p_clk == NULL)
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}
	if (p_clk->p_clk_ops->get_divider)
	{
		*out_divider = (uint8_t)p_clk->p_clk_ops->get_divider(clk_id);
	}
	else
	{
		return ARM_DRIVER_ERROR;
	}

	return ret;
}

/**
 * @brief	    Set PLL configuration for specific PLL - CLK_PLL0/1
 *              Configuration options: PLL_OFF/LOW/MID/HIGH
 * @param[in]   pll         - The PLL ID
 * @param[in]   pll_config  - Configuration for the PLL
 * @return	    ARM_DRIVER_OK
 */
int32_t clk_set_pll_config(en_clk_pll pll, en_clk_pll_config pll_config)
{
	int32_t ret = ARM_DRIVER_OK;
	uint32_t ref_div_fb_div_control;

	int32_t timeout_us;
	uint8_t  clk_id;
	st_clk_info *p_clk;

	if (pll == CLK_PLL0)
	{
		clk_id = SYSPLL0_CLKOUT;
	}
	else
	{
		if (pll == CLK_PLL1)
		{
			clk_id = SYSPLL1_CLKOUT;
		}
		else // Unsupported parameter
		{
			return ARM_DRIVER_ERROR_PARAMETER;
		}
	}

	p_clk = clk_get_clk_from_id(clk_id);
	if (pll_config == CLK_PLL_CFG_OFF)		// Bypass PLL
	{
		//set PLL to bypass mode
		clk_pll_set_mux(clk_id, BYPASS_PLL);
		// other parameters are not relevant for this configuration
	}
	else	// use PLL
	{
		ref_div_fb_div_control = (pll_rates[pll_config].ref_div << CTRL_A_REFDIV_OFFSET) | (pll_rates[pll_config].fbdiv << CTRL_A_FBDIV_OFFSET);
		// Configure PLL
		if (clk_id == SYSPLL0_CLKOUT) // set pll0
		{
			// Enable bypass
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL0, 0);
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL1, 0);

			// set the dividers
			hw_reg_write(CTRL_A_BYPASS_ADDRESS, (CTRL_A_BYPASS | CRTL_A_DACPD  | CTRL_A_DSMPD | CTRL_A_FOUTVCOPD | ref_div_fb_div_control));

			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLD, FRAC, pll_rates[pll_config].frac);
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV0, pll_rates[pll_config].postdiv0);
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV1, pll_rates[pll_config].postdiv1);

			// Disable VCO PD
			if (pll_rates[pll_config].frac == 0)
		    {
		        hw_reg_write(CTRL_A_BYPASS_ADDRESS, (CTRL_A_BYPASS | CRTL_A_DACPD  | CTRL_A_DSMPD | ref_div_fb_div_control));
		    }
		    else
		    {
				hw_reg_write(CTRL_A_BYPASS_ADDRESS, CTRL_A_BYPASS | ref_div_fb_div_control);
		    }

		    timeout_us = 1000;      // spec: lock time (freq) max 2000 cycles. (cycle = REFDIV/FREF)
		    while(timeout_us > 0)
		    {

				if (HW_REG_FIELD_READ(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_PLL_STATUS, PLL0_LOCK))
		        {
					// LOG_DEBUG(LOG_MOD_CLOCK, "PLL lock Success \n");
		            break;
		        }
		        timeout_us--;
		    }

		    if (timeout_us <= 0)
		    {
		    	// LOG_DEBUG(LOG_MOD_CLOCK, "PLL lock failed\n");
		        return ARM_DRIVER_ERROR;
		    }

		    // enable post div
			hw_reg_write(CTRL_A_BYPASS_ADDRESS, (0xF << PLL_BYPASS_POS) | (0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

			// disable bypass
			hw_reg_write(CTRL_A_BYPASS_ADDRESS, (0xE << PLL_BYPASS_POS) | (0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

			// Disable bypass on global
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL0, 1);
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL1, 1);
			p_clk->rate = pll_rates[pll_config].output_rate;

		}
		else // set pll1
		{
			// Enable bypass
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL0, 0);
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL1, 0);

			// set the dividers
			hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET, (CTRL_A_BYPASS | CRTL_A_DACPD  | CTRL_A_DSMPD  | CTRL_A_FOUTVCOPD | ref_div_fb_div_control));

			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLD, FRAC, pll_rates[pll_config].frac);
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV0, pll_rates[pll_config].postdiv0);
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV1, pll_rates[pll_config].postdiv1);

			// Disable VCO PD
			if (pll_rates[pll_config].frac == 0)
			{
				hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET, (CTRL_A_BYPASS | CRTL_A_DACPD  | CTRL_A_DSMPD | ref_div_fb_div_control));
			}
			else
			{

				hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET, (CTRL_A_BYPASS | ref_div_fb_div_control));
			}

			// check if the pll is locked
		    timeout_us = 1000;      // spec: lock time (freq) max 2000 cycles. (cycle = REFDIV/FREF)
		    while (timeout_us > 0)
		    {

		        if (HW_REG_FIELD_READ(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_PLL_STATUS, PLL1_LOCK) )

		        {
		        	// LOG_DEBUG(LOG_MOD_CLOCK, "PLL1 lock Success \n");
		            break;
		        }
		        timeout_us--;
		    }

		    if (timeout_us <= 0)
		    {
		    	// LOG_DEBUG(LOG_MOD_CLOCK, "PLL1 lock failed\n");
		        return ARM_DRIVER_ERROR;
		    }

			// enable post div
		    hw_reg_write((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET), (0xF << PLL_BYPASS_POS) | (0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

		    // disable bypass
		    hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET, (0xE << PLL_BYPASS_POS) | (0xE << PLL_FOUTPOSTDIVPD_POS) | ref_div_fb_div_control);

		    // Disable bypass on global
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL0, 1)
			HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL1, 1)

			p_clk->rate = pll_rates[pll_config].output_rate;
		}
	}

	return ret;
}

/**
 * @brief	    Get PLL configuration for specific PLL
 * @param[in]   pll         - The PLL ID
 * @param[out]  out_config  - Pointer to the PLL configuration that will be filled if success
 * @return	    ARM_DRIVER_OK / ARM_DRIVER_ERROR
 * 				if success update out param out_config to: CLK_PLL_CFG_OFF/CLK_PLL_CFG_LOW/MID/HIGH
 */
int32_t clk_get_pll_config(en_clk_pll pll, en_clk_pll_config* out_config)
{
	int32_t ret = ARM_DRIVER_OK;
	uint8_t clk_id;
	int32_t pll_mux; 
	uint32_t ref_div, fbdiv, frac, postdiv0, postdiv1;
	int i;

	if (pll == CLK_PLL0)
	{
		clk_id = SYSPLL0_CLKOUT;
	}
	else // CLK_PLL1
	{
		clk_id = SYSPLL1_CLKOUT;
	}

	// get pll mux
	pll_mux = clk_pll_get_mux(clk_id);
	if (pll_mux == BYPASS_PLL)
	{
		*out_config = CLK_PLL_CFG_OFF;
	}
	else // need to read pll cfg parameters
	{
		if (clk_id == SYSPLL0_CLKOUT) // PLL0
		{
			// read the dividers
			// read the dividers
			ref_div = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA, REFDIV);
			fbdiv = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA, FBDIV);
			frac = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLD, FRAC);
			postdiv0 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV0);
			postdiv1 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV1);
		}
		else // PLL1
		{
			// read the dividers
			// read the dividers
			ref_div = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLA, REFDIV);
			fbdiv = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLA, FBDIV);
			frac = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLD, FRAC);
			postdiv0 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV0);
			postdiv1 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV1);
		}

		for (i = 1; i < CLK_PLL_RATES_MAX; i++)
		{
			if (ref_div == pll_rates[i].ref_div 	&&
				fbdiv == pll_rates[i].fbdiv 		&&
				frac == pll_rates[i].frac 			&&
				postdiv0 == pll_rates[i].postdiv0 	&&
				postdiv1 == pll_rates[i].postdiv1)
			{
				*out_config = (en_clk_pll_config)i;
				break;
			}
		}
		// if we did not break out of the loop -> there is not matching configuration 
		if (i == CLK_PLL_RATES_MAX)
		{
			return ARM_DRIVER_ERROR;
		}
	}

	return ret;
}

