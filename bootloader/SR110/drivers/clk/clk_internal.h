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
 * @file	clk_internal.h
 *
 * @brief	Clock header file for internal structs macros and enums
 *
 */

#ifndef _CLK_INTERNAL_H_
#define _CLK_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

#define PROPAGATE_STATUS_FLAG	(1<<0)

// PLL ctrlA fields
#define PLL_RESET_POS			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_POS				// 1 bit
#define PLL_BYPASS_POS			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS			// 4 bits
#define PLL_DACPD_POS			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_POS				// 1 bit
#define PLL_DSMPD_POS			AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_POS				// 1 bit
#define PLL_FOUTPOSTDIVPD_POS	AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_POS		// 4 bits
#define PLL_FOUTVCOPD_POS		AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_POS			// 1 bit

#define PLL_CGL_MUX_MAX_VAL			1

#define CGL_ENABLE_POS 				0	// 1 bit
#define CGL_PLL_SWITCH_POS 			1	// 1 bit
#define CGL_DIV_SWITCH_POS 			2	// 1 bit
#define CGL_DIV3_SWITCH_POS			3	// 1 bit
#define CGL_DIV_SEL_POS 			4 	// 3 bits

#define I2S_PLL_SWITCH_POS 			1	// 2 bit
#define I2S_DIV_SEL_POS 			3	// 13 bit
	#define I2S_DIV_ENABLE_POS  		LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_POS	// 1 bit
	#define I2S_CLK_FRAC_DIVIDER		LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_POS
	#define I2S_CLK_INT_DIVIDER			LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_POS
	#define I2S_CLK_FRAC_WIDTH			LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_WIDTH
	#define I2S_CLK_INT_WIDTH			LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_WIDTH

	#define DM_DIV_ENABLE_POS  			LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_POS	// 1 bit
	#define DM_CLK_FRAC_DIVIDER			LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_POS
	#define DM_CLK_INT_DIVIDER			LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_POS
	#define DM_CLK_FRAC_WIDTH			LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_WIDTH
	#define DM_CLK_INT_WIDTH			LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_WIDTH
#define I2S_MAX_DIVIDER_VAL			8191	// max value in 13 bits
#define I2S_MUX_MAX_VAL				3

#define CLK_INVALID_VALUE			-1

#define USE_PLL						0
#define BYPASS_PLL					1
#define XTAL						2

#define CLOCK_COMMON_DIVISOR		4

#define CLOCK_CORE_DIVISOR		4


typedef enum clk_type
{
	OSC,
	PLL,
	GATE,
	CGL, 		// clock generation logic
	I2S_CTRL,	// i2s bclk control
} en_clk_type;


typedef union
{
	uint8_t value;
	struct
	{
		uint8_t 	propagate_status	: 1;		// 0
		uint8_t     reserved1			: 7;		// 1-7
	};
} un_clk_flags;

typedef struct clk_ops
{
	int32_t (*enable)(uint8_t  clk_id);
	int32_t (*disable)(uint8_t  clk_id);
	int32_t (*set_rate)(uint8_t  clk_id, int32_t rate);
	int32_t (*get_rate)(uint8_t  clk_id);
	int32_t (*get_parent_rate)(uint8_t  clk_id);
	int32_t (*set_mux)(uint8_t  clk_id, uint8_t mux_out);
	int32_t (*get_mux)(uint8_t  clk_id);
	int32_t (*get_divider)(uint8_t  clk_id);
	int32_t (*is_enabled)(uint8_t  clk_id);
} st_clk_ops;

typedef struct clk_info
{
	en_hal_clk_ids      clk_id;
	en_clk_type     	clk_type;
	uint8_t         	parent_id;
	uint8_t         	parent_id2;
	uint8_t         	num_children;
	uint16_t        	ref_count;
	uint32_t        	reg_base;
	uint32_t        	reg_addr;
	uint8_t				position;
	uint32_t        	rate;
	const st_clk_ops*	p_clk_ops;
	un_clk_flags    	flags;
} st_clk_info;

typedef struct clk_pll_pre_calc_config
{
	uint32_t input_rate;
	uint32_t output_rate;
	uint32_t ref_div;
	uint32_t fbdiv;
	uint32_t frac;
	uint32_t postdiv0;
	uint32_t postdiv1;
} st_clk_pll_pre_calc_config;


extern const st_clk_ops clk_pll_ops;
extern const st_clk_ops clk_osc_ops;
extern const st_clk_ops clk_gate_ops;
extern const st_clk_ops clk_cgl_ops;


#define CLK_OSC(_name, _clk_id, _rate)						   		    \
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = OSC,													\
	.parent_id = MAX_CLOCKS_CLK,										\
	.parent_id2 = MAX_CLOCKS_CLK,										\
	.num_children = 0,													\
	.ref_count = 1,														\
	.reg_base = 0,											            \
	.reg_addr = 0,										                \
	.position = 0,								                        \
    .rate = (_rate),										            \
	.p_clk_ops = &clk_osc_ops,											\
	.flags.value = 0,													\
}

#define CLK_PLL(_name, _clk_id, _parent, _reg_addr, _position)			\
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = PLL,													\
	.parent_id = (_parent),												\
	.parent_id2 = NULL_CLK,												\
	.num_children = 0,													\
	.ref_count = 1,														\
	.reg_base = 0,											            \
	.reg_addr = (_reg_addr),								            \
	.position = (_position),						                    \
    .rate = 0,       										            \
	.p_clk_ops = &clk_pll_ops,											\
	.flags.value = 0,													\
}

#define CLK_GATE(_name, _clk_id, _parent, _reg_base, _reg_addr, _position, _flags)	\
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = GATE,													\
	.parent_id = (_parent),												\
	.parent_id2 = NULL_CLK,												\
	.num_children = 0,													\
	.ref_count = 0,														\
	.reg_base = (_reg_base),								            \
    .reg_addr = (_reg_addr),								            \
	.position = (_position),								            \
    .rate = 0,										                    \
	.p_clk_ops = &clk_gate_ops,											\
	.flags.value = (_flags),											\
}

#define CLK_GATE_TWO_PARENTS(_name, _clk_id, _parent1, _parent2, _reg_base, _reg_addr, _position, _flags)	\
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = GATE,													\
	.parent_id = (_parent1),											\
	.parent_id2 = (_parent2),											\
	.num_children = 0,													\
	.ref_count = 0,														\
	.reg_base = (_reg_base),								            \
    .reg_addr = (_reg_addr),								            \
	.position = (_position),								            \
    .rate = 0,										                    \
	.p_clk_ops = &clk_gate_ops,											\
	.flags.value = (_flags),											\
}

#define CLK_GATE_ENABLED(_name, _clk_id, _parent, _reg_base, _reg_addr, _position, _flags)	\
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = GATE,													\
	.parent_id = (_parent),												\
	.parent_id2 = NULL_CLK,												\
	.num_children = 0,													\
	.ref_count = 1,														\
	.reg_base = (_reg_base),								            \
	.reg_addr = (_reg_addr),								            \
	.position = (_position),								            \
    .rate = 0,										                    \
	.p_clk_ops = &clk_gate_ops,											\
	.flags.value = (_flags),											\
}

// clock generation logic
#define CLK_CGL(_name, _clk_id, _parent1, _parent2, _reg_base, _reg_addr)			\
{															            \
	.clk_id = (_clk_id),								  				\
	.clk_type = CGL,													\
	.parent_id = (_parent1),											\
	.parent_id2 = (_parent2),											\
	.num_children = 0,	 												\
	.ref_count = 0,														\
	.reg_base = (_reg_base),								            \
	.reg_addr = (_reg_addr),										    \
	.position = 0,								                        \
    .rate = 0,										                    \
	.p_clk_ops = &clk_cgl_ops,											\
	.flags.value = 0,													\
}


	#define IS_CLK_REF_CLK(clk_id)		(clk_id == SOC_REF_CLK			||		\
										 clk_id == CPU_CNT_CLK			||		\
										 clk_id == AON_BASE_CLK)

#define IS_CONST_DIV_2(clk_id)		(clk_id == IMG_SYS_CLK)

#define IS_CLK_POST_DIVIDER(clk_id)		(clk_id == GEAR3_BASE_CLK)

#ifdef __cplusplus
}
#endif

#endif // _CLK_INTERNAL_H_
