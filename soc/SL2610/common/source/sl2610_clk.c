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
 * \file 	 sl2610_clk.c
 *
 * \brief	 This file contains clock definitions and operations for SL2610
 *
 */

/*******************************************************************************
*                           Include files
******************************************************************************/

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "sl2610_clk.h"
#include "logger.h"

/**
 * \brief Provides a microsecond delay using a simple busy-wait loop
 *
 * \param us Number of microseconds to delay
 *
 * \return void
 *
 * \details This function implements a basic delay mechanism using a decrementing
 *          counter loop. Each iteration represents approximately one microsecond
 *          of delay, though actual timing may vary based on CPU frequency and
 *          compiler optimizations.
 */
static void clk_delay_us(uint32_t us) {
    while (us--) {
        /* Busy-wait loop for delay */
    }
}

/*******************************************************************************
*                          Clock structs - moved after function declarations
******************************************************************************/

/*******************************************************************************
*                        Clock Initializer Macros
*******************************************************************************/

#define CLK_OSC(_name, _clk_id, _rate)   \
{                                        \
    .clk_id = (_clk_id),                 \
    .clk_type = OSC,                     \
    .name = #_name,                      \
    .parent_id = MAX_CLOCKS_CLK,         \
    .parent_id2 = MAX_CLOCKS_CLK,        \
    .num_children = 0,                   \
    .ref_count = 1,                      \
    .reg_base = 0,                       \
    .reg_offset = 0,                     \
    .position = 1,                       \
    .rate = (_rate),                     \
    .p_clk_ops = &clk_osc_ops,           \
    .flags.value = 0,                    \
    .divider_mask = 0,                   \
}

#define CLK_PLL(_name, _clk_id, _parent, _reg_offset, _position) \
{                                                                \
    .clk_id = (_clk_id),                                     	 \
    .clk_type = PLL,                                         	 \
    .name = #_name,                                          	 \
    .parent_id = (_parent),                                  	 \
    .parent_id2 = NULL_CLK,                                  	 \
    .num_children = 0,                                       	 \
    .ref_count = 1,                                          	 \
    .reg_base = 0,                                           	 \
    .reg_offset = (_reg_offset),                             \
    .position = (_position),                                	 \
    .rate = 0,                                               	 \
    .p_clk_ops = &clk_pll_ops,                               	 \
    .flags.value = 0,				         	                  \
    .divider_mask = 0,                                            \
}

#define CLK_GATE(_name, _clk_id, _parent, _reg_base, _reg_offset, _position, _flags) \
{                                                                                  \
    .clk_id = (_clk_id),               				   	   \
    .clk_type = GATE, 							   	   \
    .name = #_name,                    				   	   \
    .parent_id = (_parent),    		  		   	   \
    .parent_id2 = NULL_CLK,    					   	   \
    .num_children = 0,   						   \
    .ref_count = 0,   			           	   \
    .reg_base = (_reg_base), 					   	   \
    .reg_offset = (_reg_offset),                        \
    .position = (_position),   					   	   \
    .rate = 0,                                                                 	   \
    .p_clk_ops = &clk_gate_ops,          				   \
    .flags = (_flags),  			                   \
    .divider_mask = 0,                                          \
}

#define CLK_GATE_ENABLED(_name, _clk_id, _parent, _reg_base, _reg_offset, _flags) \
{ 										 \
    .clk_id = (_clk_id), 						 \
    .clk_type = GATE, 						 	 \
    .name = #_name,              					 	 \
    .parent_id = (_parent), 					 	 \
    .parent_id2 = NULL_CLK, 					 	 \
    .num_children = 0, 			   	 	 \
    .ref_count = 1, 						 	 \
    .reg_base = (_reg_base), 					 	 \
    .reg_offset = (_reg_offset),                      \
    .position = 1, 			 			 \
    .rate = 0, 						   	 \
    .p_clk_ops = &clk_gate_ops, 					 \
    .flags.value = (_flags), 					 	 \
    .divider_mask = 0,                                          \
}

#define CLK_CGL(_name, _clk_id, _parent1, _parent2, _reg_base, _reg_offset, _divider_mask) \
{                                                                           \
    .clk_id = (_clk_id),                                                    \
    .clk_type = CGL,                                                        \
    .name = #_name,                                                         \
    .parent_id = (_parent1),                                                \
    .parent_id2 = (_parent2),                                               \
    .num_children = 0,                                                      \
    .ref_count = 0,                                                         \
    .child_ref_count = 0,                                                    \
    .reg_base = (_reg_base),                                                \
    .reg_offset = (_reg_offset),                                          \
    .position = 0,                                                          \
    .rate = 0,                                                              \
    .p_clk_ops = &clk_cgl_ops,                                              \
    .flags.value = 0,                                                       \
    .divider_mask = (_divider_mask),                                         \
}


/*******************************************************************************
*                       Internal Clock info
******************************************************************************/
/* clk_info_t is defined in sl2610_clk.h */

/* Clock array will be defined after clock operations structures */



/*******************************************************************************
*                       	  Variables declarations
*******************************************************************************/

/**
 * \brief PLL pre-calculated configuration structure
 *        Contains all necessary parameters for PLL configuration
 */
typedef struct {
    uint32_t input_rate;    /**< Input reference rate in Hz */
    uint32_t output_rate;   /**< Target output rate in Hz */
    uint32_t ref_div;       /**< Reference divider (DIVR) */
    uint32_t fbdiv;         /**< Feedback divider (DIVFI) */
    uint32_t frac;          /**< Fractional divider (DIVFF) */
    uint32_t postdiv0;      /**< Post divider 0 (DIVQ) */
    uint32_t postdiv1;      /**< Post divider 1 (DIVQF) */
    uint32_t range;         /**< PLL filter range (RANGE[2:0]) */
    uint32_t out_div0;      /**< Output divider 0 */
    uint32_t out_div1;      /**< Output divider 1 */
} clk_pll_pre_calc_config_t;

/**
 * \brief Unified PLL rate configurations
 *        Contains all available frequencies for both MCU and IO PLLs
 *        VCO = 25MHz * 4 * 12 = 1200MHz
 *        Uses standard PLL configuration indices
 *
 *        For MCU PLL (CLK_PLL0): Uses PLLOUTF (postdiv1)
 *        - LOW: 100MHz, MID: 200MHz, MID_PLUS/HIGH: 400MHz
 *
 *        For IO PLL (CLK_PLL1): Uses PLLOUT (postdiv0)
 *        - LOW: 150MHz, MID: 300MHz, MID_PLUS: 300MHz, HIGH: 600MHz
 */
clk_pll_pre_calc_config_t unified_pll_rates[CLK_PLL_RATES_MAX] = {
    /* in rate, out rate, ref_div, fbdiv, frac, postdiv0, postdiv1, range */
    /* Integer mode (frac=0) - User selects based on PLL and frequency requirement */
    {0, 0, 1, 1, 0, 1, 1, 0x0, 0, 0},					/**< CLK_PLL_CFG_OFF */
    {25000000, 25000000, 1, 1, 0, 1, 1, 0x0, 0, 1},			/**< CLK_PLL_CFG_BYPASS */

    /* CLK_PLL_CFG_LOW: MCU=100MHz(PLLOUTF), IO=150MHz(PLLOUT) */
    {25000000, 100000000, 0, 11, 0, 2, 3, 0x3, 3, 3}, 		/**< CLK_PLL_CFG_LOW: MCU=100MHz(1200/12), IO=150MHz(1200/8) */

    /* CLK_PLL_CFG_MID: MCU=200MHz(PLLOUTF), IO=300MHz(PLLOUT) */
    {25000000, 200000000, 0, 11, 0, 2, 3, 0x3, 1, 1}, 		/**< CLK_PLL_CFG_MID: MCU=200MHz(1200/6), IO=300MHz(1200/4) */

    /* CLK_PLL_CFG_MID_PLUS: MCU=400MHz(PLLOUTF), IO=300MHz(PLLOUT) */
    {25000000, 400000000, 0, 11, 0, 2, 3, 0x3, 0, 1}, 		/**< CLK_PLL_CFG_MID_PLUS: MCU=400MHz(1200/3), IO=300MHz(1200/2) */

    /* CLK_PLL_CFG_HIGH: MCU=400MHz(PLLOUTF), IO=600MHz(PLLOUT) */
    {25000000, 400000000, 1, 11, 0, 2, 3, 0x2, 2, 2}			/**< CLK_PLL_CFG_HIGH: MCU=400MHz(1200/3), IO=600MHz(1200/2) */
};

/*******************************************************************************
*                          Function Declarations
******************************************************************************/
static clk_info_t *clk_get_info(clk_ids_en clk_id);
static void clk_cgl_set_divider(clk_ids_en clk_id, int32_t divider);

static uint32_t clk_osc_get_rate(clk_ids_en clk_id);

static uint32_t clk_pll_get_rate(clk_ids_en clk_id);
static int32_t clk_pll_get_mux(clk_ids_en clk_id);
static clk_status_en clk_pll_set_mux(clk_ids_en clk_id, uint8_t clk_in);

static clk_status_en clk_gate_enable(clk_ids_en clk_id);
static clk_status_en clk_gate_disable(clk_ids_en clk_id);
static int32_t clk_gate_is_enabled(clk_ids_en clk_id);
static uint32_t clk_gate_get_rate(clk_ids_en clk_id);

static clk_status_en clk_cgl_enable(clk_ids_en clk_id);
static clk_status_en clk_cgl_disable(clk_ids_en clk_id);
static int32_t clk_cgl_is_enabled(clk_ids_en clk_id);
static int32_t clk_cgl_get_divider(clk_ids_en clk_id);
static int32_t clk_cgl_get_mux(clk_ids_en clk_id);
static clk_status_en clk_cgl_set_mux(clk_ids_en clk_id, uint8_t clk_in);
static uint32_t clk_cgl_get_rate(clk_ids_en clk_id);
static uint32_t clk_cgl_set_rate(clk_ids_en clk_id, uint32_t rate);
static uint32_t clk_cgl_get_parent_rate(clk_ids_en clk_id);

static int32_t clk_i2s_ctrl_get_divider(clk_ids_en clk_id);
static uint32_t clk_i2s_ctrl_get_rate(clk_ids_en clk_id);
static uint32_t clk_i2s_ctrl_set_rate(clk_ids_en clk_id, uint32_t rate);

/*******************************************************************************
*                          Clock Operations Structures
******************************************************************************/

const clk_ops_t clk_osc_ops = {
    .get_rate = clk_osc_get_rate,
};

const clk_ops_t clk_pll_ops = {
    .get_rate = clk_pll_get_rate,
    .get_mux = clk_pll_get_mux,
    .set_mux = clk_pll_set_mux,
};

const clk_ops_t clk_gate_ops = {
    .enable = clk_gate_enable,
    .disable = clk_gate_disable,
    .is_enabled = clk_gate_is_enabled,
};

const clk_ops_t clk_cgl_ops = {
    .enable = clk_cgl_enable,
    .disable = clk_cgl_disable,
    .is_enabled = clk_cgl_is_enabled,
    .get_divider = clk_cgl_get_divider,
    .get_mux = NULL,
    .set_mux = NULL,
    .get_rate = clk_cgl_get_rate,
    .set_rate = clk_cgl_set_rate,
    .get_parent_rate = clk_cgl_get_parent_rate,
};

/*******************************************************************************
*                          Clock Array Declaration
*******************************************************************************/

clk_info_t clocks[MAX_CLOCKS_CLK] = {
    /* Base clocks */
    [NULL_CLK]                = CLK_OSC(null, NULL_CLK, 0),
    [RCOSC_CLK]               = CLK_OSC(RC oscillator, RCOSC_CLK, 32768),
    [XTAL_CLK]                = CLK_OSC(Crystal oscillator, XTAL_CLK, 25000000),
    [HP_RC]                   = CLK_OSC(High Performance RC, HP_RC, 25000000),
    [LP_RC]                   = CLK_OSC(Low Power RC, LP_RC, 32000),
    [CLK32K_IN]               = CLK_OSC(32KHz input, CLK32K_IN, 32000),
    [CLK_REF]                 = CLK_OSC(ref, CLK_REF, 25000000),

    /* PLL clocks */
    [MCUPLL_CLK]              = CLK_PLL(MCU PLL, MCUPLL_CLK, XTAL_CLK, MCU_GBL_CFG_SEC_MCU_PLL_CTRL_OFFSET,MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_POS),
    [IOPLL_CLK]               = CLK_PLL(IO PLL, IOPLL_CLK, XTAL_CLK, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL_OFFSET,MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_POS),

    /* Main SoC clocks */
    [SOC_BASE_CLK]            = CLK_CGL(mcu_main, SOC_BASE_CLK, MCUPLL_CLK, NULL_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL_OFFSET, 0xFF),
    [CPU_CLK]                 = CLK_GATE(cpu, CPU_CLK, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_MCU_REF]             = CLK_GATE(mcu_ref, CLK_MCU_REF, CLK_REF, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CPU_CNT_CLK]             = CLK_GATE(mcu_cnt, CPU_CNT_CLK, CLK_MCU_REF, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CPU_CNT_CLK_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_POW]                 = CLK_GATE(pow, CLK_POW, CLK_MCU_REF, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_MCU_AXI]             = CLK_GATE(mcu_axi, CLK_MCU_AXI, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_MCU_AHB]             = CLK_CGL(mcu_ahb, CLK_MCU_AHB, SOC_BASE_CLK, NULL_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL_OFFSET, 0xF),
    [CLK_MCU_APB]             = CLK_GATE(mcu_apb, CLK_MCU_APB, CLK_MCU_AHB, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_MCU_EWIC]            = CLK_GATE(mcu_ewic, CLK_MCU_EWIC, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_MCU_DEBUG]           = CLK_GATE(mcu_debug, CLK_MCU_DEBUG, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),

    /* SPROT clocks */
    [CLK_SYS_SPROT]           = CLK_GATE(sys_sprot, CLK_SYS_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_M3_SPROT]            = CLK_GATE(m3_sprot, CLK_M3_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_AES_SPROT]           = CLK_GATE(aes_sprot, CLK_AES_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_SHA_SPROT]           = CLK_GATE(sha_sprot, CLK_SHA_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_PKSE_SPROT]          = CLK_GATE(pkse_sprot, CLK_PKSE_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_DBG_SPROT]           = CLK_GATE(dbg_sprot, CLK_DBG_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_TRNG_SPROT]          = CLK_GATE(trng_sprot, CLK_TRNG_SPROT, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_POS, PROPAGATE_STATUS_FLAG),

    [CLK_CFG_LFRCOSC]         = CLK_GATE(cfg_lfrcosc, CLK_CFG_LFRCOSC, LP_RC, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL_OFFSET, MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_POS, ALWAYS_ON_FLAG),

    /* Other main clocks */
    [CLK_OTP_REF]             = CLK_GATE(otp_ref, CLK_OTP_REF, CLK_REF, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_POS, 0),
    [CLK_OTF_CRYPTO]          = CLK_GATE(otf_crypto, CLK_OTF_CRYPTO, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_POS, 0),
    [CLK_PDMA]                = CLK_GATE(pdma, CLK_PDMA, CLK_MCU_AHB, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_POS, 0),
    [CLK_SDMA]                = CLK_GATE(sdma, CLK_SDMA, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_POS, 0),
    [CLK_APP_CRYPTO]          = CLK_GATE(app_crypto, CLK_APP_CRYPTO, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_POS, 0),
    [CLK_LCS]                 = CLK_GATE(lcs, CLK_LCS, SOC_BASE_CLK, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_POS, 0),
    [CLK_TRNG]                = CLK_GATE(trng, CLK_TRNG, CLK_MCU_AHB, GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_POS, 0),

    /* Configuration clocks (APB-based) */
    [CLK_CFG_UART0]           = CLK_GATE(cfg_uart0, CLK_CFG_UART0, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_UART0_CLK_EN_POS, 0),
    [CLK_SER_UART0]           = CLK_GATE(ser_uart0, CLK_SER_UART0, CLK_REF, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_SER_UART0_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CLK_CFG_UART1]           = CLK_GATE(cfg_uart1, CLK_CFG_UART1, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_UART1_CLK_EN_POS, 0),
    [CLK_SER_UART1]           = CLK_CGL(ser_uart1, CLK_SER_UART1, CLK_REF, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_UART1_CTRL_OFFSET, 0xF),
    [CLK_CFG_UART2]           = CLK_GATE(cfg_uart2, CLK_CFG_UART2, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_UART2_CLK_EN_POS, 0),
    [CLK_SER_UART2]           = CLK_CGL(ser_uart2, CLK_SER_UART2, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_UART2_CTRL_OFFSET, 0xF),
    [CLK_CFG_UART3]           = CLK_GATE(cfg_uart3, CLK_CFG_UART3, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_UART3_CLK_EN_POS, 0),
    [CLK_SER_UART3]           = CLK_CGL(ser_uart3, CLK_SER_UART3, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_UART3_CTRL_OFFSET, 0xF),
    [CLK_CFG_GPIO]            = CLK_GATE(cfg_gpio, CLK_CFG_GPIO, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_GPIO_CLK_EN_POS, 0),
    [CLK_DEB_GPIO]            = CLK_CGL(deb_gpio, CLK_DEB_GPIO, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_DEB_GPIO_CTRL_OFFSET, 0xF),
    [CLK_CFG_I2C0]            = CLK_GATE(cfg_i2c0, CLK_CFG_I2C0, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_I2C0_CLK_EN_POS, 0),
    [CLK_SER_I2C0]            = CLK_CGL(ser_i2c0, CLK_SER_I2C0, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_I2C0_CTRL_OFFSET, 0xF),
    [CLK_CFG_I2C1]            = CLK_GATE(cfg_i2c1, CLK_CFG_I2C1, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_I2C1_CLK_EN_POS, 0),
    [CLK_SER_I2C1]            = CLK_CGL(ser_i2c1, CLK_SER_I2C1, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_I2C1_CTRL_OFFSET, 0xF),
    [CLK_CFG_SPIM]            = CLK_GATE(cfg_spim, CLK_CFG_SPIM, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_SPIM_CLK_EN_POS, 0),
    [CLK_SER_SPIM]            = CLK_CGL(ser_spim, CLK_SER_SPIM, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_SPIM_CTRL_OFFSET, 0xF),
    [CLK_CFG_SPIS]            = CLK_GATE(cfg_spis, CLK_CFG_SPIS, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_SPIS_CLK_EN_POS, 0),
    [CLK_SER_SPIS]            = CLK_CGL(ser_spis, CLK_SER_SPIS, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_SPIS_CTRL_OFFSET, 0xF),
    [CLK_CFG_I3C]             = CLK_GATE(cfg_i3c, CLK_CFG_I3C, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_I3C_CLK_EN_POS, 0),
    [CLK_SER_I3C]             = CLK_CGL(ser_i3c, CLK_SER_I3C, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_I3C_CTRL_OFFSET, 0xF),
    [CLK_CFG_XSPI]            = CLK_GATE(cfg_xspi, CLK_CFG_XSPI, CLK_MCU_AHB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_XSPI_CLK_EN_POS, 0),
    [CLK_AXI_XSPI]            = CLK_GATE(axi_xspi, CLK_AXI_XSPI, CLK_MCU_AXI, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_AXI_XSPI_CLK_EN_POS, 0),
    [CLK_SER_XSPI]            = CLK_CGL(ser_xspi, CLK_SER_XSPI, IOPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_XSPI_CTRL_OFFSET, 0xF),
    [CLK_CFG_PVT]             = CLK_GATE(cfg_pvt, CLK_CFG_PVT, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_PVT_CLK_EN_POS, 0),
    [CLK_HS_PVT]              = CLK_CGL(hs_pvt, CLK_HS_PVT, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_HS_PVT_CTRL_OFFSET, 0xF),
    [CLK_CFG_ADC]             = CLK_GATE(cfg_adc, CLK_CFG_ADC, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_ADC_CLK_EN_POS, 0),
    [CLK_CORE_ADC]            = CLK_CGL(core_adc, CLK_CORE_ADC, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_CORE_ADC_CTRL_OFFSET, 0xFF),
    [CLK_CFG_PWM]             = CLK_GATE(cfg_pwm, CLK_CFG_PWM, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_PWM_CLK_EN_POS, 0),
    [CLK_PER_PWM]             = CLK_CGL(per_pwm, CLK_PER_PWM, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_PER_PWM_CTRL_OFFSET, 0xF),
    [CLK_BUS_CAN0]            = CLK_GATE(bus_can0, CLK_BUS_CAN0, CLK_MCU_AXI, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_BUS_CAN0_CLK_EN_POS, 0),
    [CLK_SER_CAN0]            = CLK_CGL(ser_can0, CLK_SER_CAN0, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_CAN0_CTRL_OFFSET, 0xF),
    [CLK_BUS_CAN1]            = CLK_GATE(bus_can1, CLK_BUS_CAN1, CLK_MCU_AXI, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_BUS_CAN1_CLK_EN_POS, 0),
    [CLK_SER_CAN1]            = CLK_CGL(ser_can1, CLK_SER_CAN1, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_CAN1_CTRL_OFFSET, 0xF),
    [CLK_CFG_PDM]             = CLK_GATE(cfg_pdm, CLK_CFG_PDM, CLK_MCU_APB, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0_OFFSET, MCU_GBL_CFG_CLK_GEN_CLK_GATE_CTRL0__CLK_CFG_PDM_CLK_EN_POS, 0),
    [CLK_SER_PDM]             = CLK_CGL(ser_pdm, CLK_SER_PDM, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_SER_PDM_CTRL_OFFSET, 0x1FF),
    [CLK_REF_CALIB]           = CLK_CGL(ref_calib, CLK_REF_CALIB, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_CLK_GEN_CLK_REF_CALIB_CTRL_OFFSET, 0xF),

    /* Test clocks */
    [TEST_CLK_MCU_AHB]        = CLK_CGL(test_mcu_ahb, TEST_CLK_MCU_AHB, MCUPLL_CLK, NULL_CLK, GLOBAL_BASE_ADDRESS, MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL_OFFSET, 0xF),

};

/*******************************************************************************
*                          Function Definitions
*******************************************************************************/
/**
 * \brief Calculate the VCO frequency based on the reference frequency and PLL dividers.
 *
 * This function calculates the VCO frequency by applying the PLL dividers to the
 * reference frequency.
 *
 * \param ref_freq_hz Reference frequency in Hz
 * \param divr_val    PLL divider value for the reference frequency
 * \param divf_val    PLL divider value for the feedback frequency
 *
 * \return uint64_t  VCO frequency in Hz
 */

__STATIC_INLINE uint64_t calculate_vco_freq(uint32_t ref_freq_hz, uint32_t divr_val, uint32_t divf_val)
{
    /* Use uint64_t for the calculation to prevent potential overflow, as VCO
     * frequencies can exceed the limit of a 32-bit integer (4.29 GHz).
     */
    uint64_t vco_freq = ((uint64_t)ref_freq_hz / (divr_val + 1)) * 4 * (divf_val + 1);

    return vco_freq;
}

/**
* \brief Enable clocks based on the enable flag
*
* \return clk_status_en Status code indicating overall success or failure
*/
static void enable_clocks(void)
{
    clk_info_t *p_clk;

    /* Iterate through all clocks in the clock table */
    for (clk_ids_en clk_id = 0; clk_id < MAX_CLOCKS_CLK; clk_id++) {
        p_clk = clk_get_info(clk_id);

        /* Skip invalid clock entries */
        if (p_clk == NULL) {
            continue;
        }

        /* Enable CGL and gate clocks */
        clk_soc_enable(clk_id);
    }
}

/**
* \brief Sets the output rate of the specified PLL based on the given configuration.
* 	 Maps the PLL identifier to its corresponding clock, retrieves the clock info,
* 	 and updates its output rate accordingly.
*
* \param pll
* PLL identifier (e.g., MCUPLL_CLK, IOPLL_CLK).
*
* \param pll_config
* Desired PLL output configuration (e.g., high, mid+, mid, low).
*
* \return void
*/
static void set_pll_rate(clk_ids_en clk_id, clk_pll_config_en pll_config)
{
    clk_info_t *p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return; /**< Failed to get clock info */
    }

    /* Set the rate based on the PLL configuration */
    switch (pll_config) {
        case CLK_PLL_CFG_HIGH:
            p_clk->rate = CLK_PLL_HIGH_RATE;
            break;
        case CLK_PLL_CFG_MID_PLUS:
            p_clk->rate = CLK_PLL_MID_PLUS_RATE;
            break;
        case CLK_PLL_CFG_MID:
            p_clk->rate = CLK_PLL_MID_RATE;
            break;
        case CLK_PLL_CFG_LOW:
            p_clk->rate = CLK_PLL_LOW_RATE;
            break;
        default:
            return; /**< Invalid config */
    }
}


/**
* \brief Decrements the reference count of the specified clock if it was previously incremented.
*
* \param clk_id
* Clock identifier whose reference count is to be decremented.
*
* \return void
*/
static void decrement_ref_count_if_one(clk_ids_en clk_id)
{
    clk_info_t *p_clk = clk_get_info(clk_id);

    if (p_clk->ref_count == 1) {
        p_clk->ref_count--;
    }
}

/**
* \brief Checks if the specified clock is enabled and updates the path to the root clock.
*
* \param clk_id
* The clock identifier to check and update.
*
* \return void
*/
static void clk_recursive_enable_check_and_update(clk_ids_en clk_id)
{
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /* check is enable */
    if (p_clk->p_clk_ops->is_enabled &&
            p_clk->p_clk_ops->is_enabled(clk_id)) {
        if (p_clk->ref_count != 1 || p_clk->num_children != 0) {
            p_clk->ref_count++;
        }

        clk_soc_get_rate(clk_id, &p_clk->rate);
    }
    /* update parent if needed */
    if (p_clk->flags.propagate_status) {
        clk_recursive_enable_check_and_update(p_clk->parent_id);
    }
}

/**
* \brief  Synchronizes the hardware clock status with the software clock tree representation.
*
* \return void
*/
static void clk_sync_tree()
{
    int i;
    clk_info_t *p_clk;

    for (i = 0; i < MAX_CLOCKS_CLK; i++) {
        p_clk = clk_get_info(i);
        if (p_clk->num_children == 0) {
            clk_recursive_enable_check_and_update(i);
        }
    }
}

/**
* \brief  Updates the number of children for each clock in the clock tree structure.
*
* \return void
*/
static void clk_populate_tree()
{
    int i;
    clk_info_t *p_clk, *p_parent1, *p_parent2;

    for (i = 0; i < MAX_CLOCKS_CLK; i++) {
        p_clk = clk_get_info(i);

        /* if it is a root clock, do nothing */
        if (p_clk->parent_id == MAX_CLOCKS_CLK) {
            continue;
        }
        p_parent1 = clk_get_info(p_clk->parent_id);
        p_parent1->num_children++;
        if (p_clk->parent_id2 != NULL_CLK) {
            p_parent2 = clk_get_info(p_clk->parent_id2);
            p_parent2->num_children++;
        }
    }
}

/**
* \brief  Prepares the clock tree for initialization by resetting values from
* 	  previous initialization.
*
* \return void
*/
static void clk_prepare_for_init(void)
{
    int i;
    clk_info_t *p_clk;

    for (i = 0; i < MAX_CLOCKS_CLK; i++) {
        p_clk = clk_get_info(i);

        /* Reset clock's reference count and number of children */
        if ((p_clk->ref_count != 0 || p_clk->num_children != 0) && \
        !(IS_CLK_REF_CLK(i)) && (p_clk->clk_type != OSC && p_clk->clk_type != PLL)) {
            p_clk->num_children = 0;
            p_clk->ref_count = 0;
        }
        if (IS_CLK_REF_CLK(i) || p_clk->clk_type == OSC || p_clk->clk_type == PLL) {
            p_clk->num_children = 0;
        }
    }
}

/**
* \brief  Sets the Vcore voltage to 0.9V if it has not been set previously.
*
* \param  void
*
* \return void
*/
static void clk_set_vcore(void)
{
}

static void update_pll_settings(clk_pll_config_en pll_config, clk_ids_en clk_id)
{
    if (clk_id == MCUPLL_CLK) {
        if (pll_config == CLK_PLL_CFG_BYPASS) {
            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_BYP_MUX_SEL, 0);
        } else {
            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_BYP_MUX_SEL, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_REF_SEL, 1);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_OUT_DIV_UPDATE, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_OUT_DIV, unified_pll_rates[pll_config].out_div0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_OUT_SEL, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_OUT_DIV_UPDATE, 1);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_OUT_DIV_UPDATE, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_PLL_CTRL, PLL_BYP_MUX_SEL, 1);
        }
    } else if (clk_id == IOPLL_CLK) {
        if (pll_config == CLK_PLL_CFG_BYPASS) {
            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_BYP_MUX_SEL, 0);
        } else {
            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_BYP_MUX_SEL, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_OUT_DIV_UPDATE, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_OUT_DIV,  unified_pll_rates[pll_config].out_div1);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_OUT_SEL, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_OUT_DIV_UPDATE, 1);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_OUT_DIV_UPDATE, 0);

            HW_REG_FIELD_WRITE(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL, PLL_BYP_MUX_SEL, 1);
        }
    }
}

/**
* \brief       Configures the specified Phase Locked Loop (PLL) according to the provided
* 	       configuration mode. This may involve disabling the PLL, enabling bypass mode,
* 	       or setting a specific PLL multiplier/divider configuration based on predefined values.
*
* \param       pll
*              The PLL identifier to configure (e.g., CLK_PLL0 or CLK_PLL1).
*
* \param       pll_config
*              The configuration mode for the PLL:
*              - CLK_PLL_CFG_OFF:     Turns the PLL off.
*              - CLK_PLL_CFG_BYPASS:  Enables bypass mode for the PLL.
*              - Others:              Applies a specific PLL configuration
*                                     using predefined settings.
*
* \return      CLK_OK on successful configuration,
*              CLK_ERROR_PARAMETER if an invalid PLL ID or pll_config is passed,
*              or an appropriate error code on failure.
*
* \details     This function interacts with hardware registers to apply the
*              desired PLL mode and ensures the PLL stabilizes before it is used.
*/
/**
 * \brief       Static helper function to configure PLL registers
 *              Configures both PLLOUT and PLLOUTF outputs simultaneously
 *              User selects appropriate unified_pll_rates index for desired frequencies
 *
 * \param       pll_rate        Pointer to specific PLL rate configuration
 * \param       ctrl_base       Base address for PLL control registers
 * \param       ctrl_base        Base address for PLL configuration registers
 * \param       lock_reg        Address of PLL lock status register
 * \param       lock_mask       Mask for PLL lock status bit
 *
 * \return      CLK_OK on success, CLK_ERROR_TIMEOUT on lock failure
 */
static clk_status_en clk_configure_pll_registers(const clk_pll_pre_calc_config_t *pll_rate,
                                                 uint32_t ctrl_base)
{
    uint32_t timeout_count = 0;
    uint32_t lock_status = 0;
    const uint32_t PLL_LOCK_TIMEOUT = 10000; /* 10ms timeout for PLL lock */

    /* Step 1: Enable PLL bypass */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
                   MCU_PLL_CFG_CTRLA__BYPASS_MASK,
                   0x1);

    /* Step 2: Hold PLL in reset */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
                   MCU_PLL_CFG_CTRLA__RESET_MASK,
                   0x1);

    /* Step 4: Configure VCO parameters */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLD_OFFSET,
                   MCU_PLL_CFG_CTRLD__DIVFI_MASK,
                   pll_rate->fbdiv);

    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLC_OFFSET,
                   MCU_PLL_CFG_CTRLC__DIVR_MASK,
                   pll_rate->ref_div);

    /*
     * PLL Output Frequency Calculation Formulas
     *
     * Formula for PLLOUT (Integer mode):
     * PLLOUT = REF / DIVR_VAL * 4 * DIVF_VAL / DIVQ_VAL
     * Where DIVF_VAL = 1 + DIVFI
     *
     * Example for 1200MHz:
     * RANGE[2:0] = 110
     * DIVFI[8:0] = 000101111
     *
     * DIVF_VAL = 1 + 47 = 48
     *
     * REF = 25 (MHz)
     * DIVR[5:0] = 000001, so DIVR_VAL=1
     * DIVQ[4:0] = 00100, so DIVQ_VAL=4
     *
     * PLLOUT = 25 / 1 * (4) * 48 / 4 = 1200 (MHz)
     */

    /* Configure fractional divider if present */
    if (pll_rate->frac != 0) {

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
            MCU_PLL_CFG_CTRLA__NEWDIV_MASK,
            0x1);

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLE_OFFSET,
                       MCU_PLL_CFG_CTRLE__DIVFF_MASK,
                       pll_rate->frac);

        /*
         * Step 5a: Configure SSC (Spread Spectrum Clocking)
         *
         * SSC enabled for fractional mode
         *
         * Formula for PLLOUT (Fractional mode):
         * PLLOUT = REF / DIVR_VAL * 4 * DIVF_VAL / DIVQ_VAL
         * Where DIVF_VAL = 1 + DIVFI + (DIVFF/2^24)
         *
         * Example:
         * RANGE[2:0] = 000
         * DIVFI[8:0] = 001010101
         * DIVFF[23:0] = 100000011110110100110110110
         *
         * DIVF_VAL = 1 + 85 + (8514774/2^24) = 1 + 85 + 0.50752 = 86.50752
         *
         * REF = 156.25 (MHz)
         * DIVR[5:0] = 011000, so DIVR_VAL=25
         * DIVQ[4:0] = 10101, so DIVQ_VAL=44
         *
         * PLLOUT = 156.25 / 25 * (4) * 86.50752 / 44 = 49.152 (MHz)
         *
         * SSC Frequency Selection Table (SSMF field)
         * Based on reference implementation
         *
         * SSC_freq = Fpfd / SSC_DIV, where Fpfd = 25MHz/4 = 6.25MHz (typical)
         *
         * SSMF | SSC_DIV | SSC_Freq(KHz) | Typical Use Case
         * -----|---------|---------------|------------------
         * 0x0  |   32    |    195.3      | Reserved
         * 0x1  |   42    |    148.8      | Reserved
         * 0x2  |   50    |    125.0      | Reserved
         * 0x3  |   64    |     97.7      | Reserved
         * 0x4  |   84    |     74.4      | Reserved
         * 0x5  |  102    |     61.3      | Very High Freq (>1500MHz)
         * 0x6  |  128    |     48.8      | High Freq (≥1200MHz)
         * 0x7  |  170    |     36.8      | Medium-High Freq (≥800MHz)
         * 0x8  |  204    |     30.6      | Medium Freq (≥400MHz) - Default
         * 0x9  |  256    |     24.4      | Low Freq (<400MHz)
         * 0xA  |  340    |     18.4      | Reserved
         * 0xB  |  408    |     15.3      | Reserved
         * 0xC  |  512    |     12.2      | Reserved
         * 0xD  |  682    |      9.2      | Reserved
         * 0xE  |  818    |      7.6      | Reserved
         * 0xF  | 1024    |      6.1      | Reserved
         *
         * Lower SSC frequencies provide better EMI spreading but may affect
         * PLL stability at higher output frequencies.
         */
        uint32_t ssc_freq_val = 0x8; /* Default SSMF (modulation frequency) */
        uint32_t ssc_amp_val = 0x2;   /* Default SSMD (modulation depth/amplitude) */

        /*
         * Frequency-dependent SSC configuration
         *
         * Adjust SSC parameters based on target PLL output frequency.
         * Lower SSC frequencies provide better EMI spreading but may affect
         * PLL stability at higher output frequencies.
         */
        if (pll_rate->output_rate >= 1200000000) {
            ssc_freq_val = 0x6; ssc_amp_val = 0x1; /* Low amplitude for high freq */
        } else if (pll_rate->output_rate >= 800000000) {
            ssc_freq_val = 0x7; ssc_amp_val = 0x2; /* Medium amplitude */
        } else if (pll_rate->output_rate >= 400000000) {
            ssc_freq_val = 0x8; ssc_amp_val = 0x3; /* Higher amplitude for lower freq */
        } else {
            ssc_freq_val = 0x9; ssc_amp_val = 0x4; /* Max amplitude for low freq */
        }

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLB_OFFSET,
                       MCU_PLL_CFG_CTRLB__SSMF_MASK,
                       ssc_freq_val);

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLB_OFFSET,
                       MCU_PLL_CFG_CTRLB__SSMD_MASK,
                       ssc_amp_val);

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLB_OFFSET,
                       MCU_PLL_CFG_CTRLB__SSDS_MASK,
                       0x1);

        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLB_OFFSET,
                       MCU_PLL_CFG_CTRLB__SSE_MASK,
                       0x1);
    } else {
        /* SSC disabled for integer mode */
        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLB_OFFSET,
                       MCU_PLL_CFG_CTRLB__SSE_MASK,
                       0x0);
    }

    /* Step 5b: Configure PFD range (from PLL rate structure)
    * Range values from hardware table:
    * 0x0: 5-7.5MHz   0x1: 7.5-11MHz   0x2: 11-18MHz   0x3: 18-30MHz
    * 0x4: 30-50MHz   0x5: 50-80MHz    0x6: 80-130MHz  0x7: 130-200MHz
    */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
                   MCU_PLL_CFG_CTRLA__RANGE_MASK,
                   pll_rate->range);

    /* Step 5c: Configure both output dividers simultaneously
    * Configure DIVQ for PLLOUT output (postdiv0 from rate array)
    * Hardware expects 0-based values (0=div1, 1=div2, etc.)
    */
    uint32_t divq_val = pll_rate->postdiv0;
    if (divq_val < 1) divq_val = 1;
    if (divq_val > 64) divq_val = 64; /* Max DIVQ value from table */

    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLF_OFFSET,
                   MCU_PLL_CFG_CTRLF__DIVQ_MASK,
                   (divq_val - 1));

    /* Configure DIVQF for PLLOUTF output (postdiv1 from rate array)
    * Hardware expects 0-based values (0=div1, 1=div2, etc.)
    */
    uint32_t divqf_val = pll_rate->postdiv1;
    if (divqf_val < 1) divqf_val = 1;
    if (divqf_val > 7) divqf_val = 7; /* Max DIVQF value from table */

    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLG_OFFSET,
                   MCU_PLL_CFG_CTRLG__DIVQF_MASK,
                   (divqf_val - 1));

    /* Step 7: Wait for configuration to settle */
    clk_delay_us(1);

    /* Step 8: Release PLL reset */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
        MCU_PLL_CFG_CTRLA__RESET_MASK,0x0);

    /* Step 9: Disable bypass */
    HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
        MCU_PLL_CFG_CTRLA__BYPASS_MASK,0x0);

    /* Step 10: Wait for PLL lock */
    clk_delay_us(120);

    /* Step 11: Verify PLL lock with timeout */
    timeout_count = 0;
    do {
        lock_status = HW_REG_READ(ctrl_base + MCU_PLL_CFG_STATUS_OFFSET) & MCU_PLL_CFG_STATUS__LOCK_MASK;
        if (lock_status) {
            break;
        }
        clk_delay_us(1);
        timeout_count++;
    } while (timeout_count < PLL_LOCK_TIMEOUT);

    if (!lock_status) {
        /* PLL failed to lock, return to bypass mode for safety */
        HW_REG_WRITE_MASK(ctrl_base + MCU_PLL_CFG_CTRLA_OFFSET,
                       MCU_PLL_CFG_CTRLA__BYPASS_MASK,0x1);
        return CLK_ERROR_TIMEOUT;
    }

    return CLK_OK;
}

/**
* \brief Initializes default clock settings for the SoC.
*  	 Prepares clocks for initialization,initializes reference counters,
*        and stores CPU clock rate.
*
* \param None
*
* \return void
*/
static void clk_prepare_clks_init(clk_pll_config_en pll_config)
{
    clk_status_en result;

    clk_prepare_for_init();

    result = clk_configure_pll_registers(
        &unified_pll_rates[pll_config],
        GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET);

    if (result != CLK_OK) {
        return;
    }

    result = clk_soc_set_pll_config(CLK_PLL0, pll_config);
    if (result != CLK_OK) {
        return;
    }

    result = clk_soc_set_pll_config(CLK_PLL1, pll_config);
    if (result != CLK_OK) {
        return;
    }

    /* Configure CGL clock dividers for optimal frequencies */

    clk_cgl_set_divider(SOC_BASE_CLK, 2);        /* 200.000 MHz [mcu_pll_clk(400)/2] */
    clk_cgl_set_divider(CLK_MCU_AHB, 2);         /* 100.000 MHz [mcu_main(200)/2] */
    clk_cgl_set_divider(TEST_CLK_MCU_AHB, 4);    /* 100.000 MHz [mcu_pll_clk(400)/4] */

    clk_cgl_set_divider(CLK_SER_UART1, 4);      /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_UART2, 4);      /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_UART3, 4);      /* 100.000 MHz [mcu_pll_clk(400)/4] */

    clk_cgl_set_divider(CLK_DEB_GPIO, 8);       /*  50.000 MHz [mcu_pll_clk(400)/8] */
    clk_cgl_set_divider(CLK_SER_I2C0, 4);       /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_I2C1, 4);       /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_SPIM, 4);       /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_SPIS, 4);       /* 100.000 MHz [mcu_pll_clk(400)/4] */

    clk_cgl_set_divider(CLK_SER_I3C, 4);        /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_SER_XSPI, 2);       /* 150.000 MHz [mcu_io_pll_clk(300)/2] */

    clk_cgl_set_divider(CLK_HS_PVT, 4);         /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_CORE_ADC, 4);       /* 100.000 MHz [mcu_pll_clk(400)/4] */
    clk_cgl_set_divider(CLK_PER_PWM, 4);        /* 100.000 MHz [mcu_pll_clk(400)/4] */

    clk_cgl_set_divider(CLK_SER_CAN0, 2);       /* 200.000 MHz [mcu_pll_clk(400)/2] */
    clk_cgl_set_divider(CLK_SER_CAN1, 2);       /* 200.000 MHz [mcu_pll_clk(400)/2] */

    clk_cgl_set_divider(CLK_SER_PDM, 65);       /*   6.154 MHz [mcu_pll_clk(400)/65] */
    clk_cgl_set_divider(CLK_REF_CALIB, 4);      /* 100.000 MHz [mcu_pll_clk(400)/4] */


    clk_info_t *p_clk;
    p_clk = clk_get_info(SOC_BASE_CLK);
    p_clk->ref_count = 1;
    clk_soc_get_rate(SOC_BASE_CLK, &p_clk->rate);

    p_clk = clk_get_info(CLK_MCU_AHB);
    p_clk->ref_count = 1;
    clk_soc_get_rate(CLK_MCU_AHB, &p_clk->rate);
}

/**
* \brief Retrieves the clock information structure corresponding to the given clock ID.
*
* \param clk_id
* The clock identifier.
*
* \return clk_info_t
* Pointer to the clock information structure, or NULL if the clock ID is invalid.
*/
static clk_info_t *clk_get_info(clk_ids_en clk_id)
{
    if (clk_id >= MAX_CLOCKS_CLK || clk_id < 0) {
        return NULL;
    }
    return &clocks[clk_id];
}


/**
* \brief  Gets the current output rate of the specified oscillator clock.
*
* \param  clk_id
* The identifier of the oscillator clock whose rate is to be retrieved.
*
* \return uint32_t
* Returns the current clock rate in Hz.
*/
static uint32_t clk_osc_get_rate(clk_ids_en clk_id)
{
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    return p_clk->rate;
}

/**
* \brief      Retrieves the effective output rate (frequency) of a gated SoC clock.
*
* \param      clk_id
*             Identifier of the clock whose rate is to be determined.
*
* \return     Retrieved clock rate in Hz
*
* \details    This function calculates the current output rate of a specific gated clock
*             based on its source clock, divider settings, and mux selection logic.
*/
static uint32_t clk_gate_get_rate(clk_ids_en clk_id)
{
    uint32_t ret;
    clk_status_en status;
    clk_info_t *p_clk;
    uint32_t parent_rate;

    p_clk = clk_get_info(clk_id);

    status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);

    if (status != CLK_OK) {
        return CLK_INVALID_VALUE;
    }

    ret = parent_rate;

    return ret;
}

/**
* \brief      Gets the mux setting used to select between PLL output and bypass for a given PLL.
*
* \param      clk_id
*             The clock ID whose PLL mux setting is to be retrieved.
*
* \return     0 if the PLL output is selected,
*             1 if the PLL is bypassed.
*
* \details    This function reads the hardware register that controls the PLL mux
*             for the specified clock and returns the current selection state.
*/
static int32_t clk_pll_get_mux(clk_ids_en clk_id)
{
    int32_t mux_out;
    clk_info_t *p_clk;
    uint32_t pll_bypass_address;

    p_clk = clk_get_info(clk_id);

    if (clk_id == MCUPLL_CLK) {
        pll_bypass_address = GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MCU_PLL_CTRL_OFFSET;
    }
    else {
        pll_bypass_address = GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL_OFFSET;
    }

    mux_out = HW_REG_READ_FIELD(pll_bypass_address, MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_POS, \
         FIELD_WIDTH_SINGLE_BIT);

    return mux_out;
}

/**
* \brief      Enables the clock generation logic for the specified clock ID.
*
* \param      clk_id
*             The clock ID for which clock generation logic is to be enabled.
*
* \return     CLK_OK on success.
*
* \details    This function activates the clock generation circuitry associated
*             with the given clock ID to allow the clock signal to be produced.
*/
static clk_status_en clk_cgl_enable(clk_ids_en clk_id)
{
    uint32_t temp_reg;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_offset);
    temp_reg |= (0x1 << p_clk->position);
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_offset, temp_reg);
    return CLK_OK;
}

/**
* \brief      Disables the clock generation logic for the specified clock ID.
*
* \param      clk_id
*             The clock ID for which clock generation logic is to be disabled.
*
* \return     CLK_OK on success.
*
* \details    This function deactivates the clock generation circuitry associated
*             with the given clock ID to stop the clock signal output.
*/
static clk_status_en clk_cgl_disable(clk_ids_en clk_id)
{
    uint32_t temp_reg;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_offset);
    temp_reg &= (~(0x1 << p_clk->position));			       /**< clear the old bit*/
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_offset, temp_reg); /**< write the new register */
    return CLK_OK;
}

/**
* \brief      Queries whether a specific Clock Generation Logic (CGL) clock is currently enabled.
*
* \param      clk_id
*             The clock ID to query.
*
* \return     0 if the clock is disabled,
*             1 if the clock is enabled.
*
* \details    This function checks the status of the CGL for the specified clock ID
*             and returns whether it is actively generating a clock signal.
*/
static int32_t clk_cgl_is_enabled(clk_ids_en clk_id)
{
    uint32_t is_enabled;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    /* Main, AHB and ref clock are always on without any enable bit */
    if (clk_id == SOC_BASE_CLK || clk_id == CLK_MCU_AHB || IS_CLK_REF_CLK(clk_id)) {
        return 1;
    }

    /**< read the enable bit */
    is_enabled = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_offset, \
        p_clk->position, FIELD_WIDTH_SINGLE_BIT);
    return (is_enabled >> p_clk->position);
}

/**
* \brief      Retrieves the current divider value for a specified Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID for which the divider is to be obtained.
*
* \return     The clock divider value currently configured for the specified CGL clock.
*
* \details    This function reads the hardware register associated with the given
*             clock ID and returns the current divider value applied to the clock signal.
*/
static int32_t clk_cgl_get_divider(clk_ids_en clk_id)
{
    int32_t out_div = 1;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /* read div switch value */
    out_div = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_offset, \
        CGL_DIV_SEL_POS, p_clk->divider_mask);
    out_div += 1;

    return out_div;
}

/**
* \brief      Sets the divider value for a specified Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID for which the divider is to be set.
*
* \param      divider
*             The desired divider value to configure.
*
* \return     None
*
* \details    This function updates the clock divider setting for the given CGL clock
*             by writing the appropriate value to the hardware register.
*/
static void clk_cgl_set_divider(clk_ids_en clk_id, int32_t divider)
{
    uint32_t clk_ctrl;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    /* Validate divider range */
    if (divider <= 0) {
        return; /* Invalid divider */
    }

    /* 1) Program divider */
    clk_ctrl = HW_REG_READ(p_clk->reg_base + p_clk->reg_offset);

    clk_ctrl &= (1 << 0); /* Keep the enable bit */
    clk_ctrl &= ~(1 << 1); /* Clear update bit */
    clk_ctrl |= ((divider - 1) << 2); /* Set divider value */

    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_offset, clk_ctrl);

    /* 2) Update divider */
    clk_ctrl |= (1 << 1); /* Set update bit */
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_offset, clk_ctrl);

    /* 3) Enable if not enabled */
    if ((clk_ctrl & (1 << 0)) == 0) { /* If not enabled */
        clk_ctrl |= (1 << 0); /* Enable clock */
        HW_REG_WRITE(p_clk->reg_base + p_clk->reg_offset, clk_ctrl);
    }
    return;
}

/**
* \brief      Retrieves the clock rate of the parent clock for a specified Clock
*             Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID whose parent clock rate is to be obtained.
*
* \return     The parent clock rate in Hz.
*
* \details    This function reads and returns the current frequency of the parent clock
*             source feeding the specified CGL clock.
*/
static uint32_t clk_cgl_get_parent_rate(clk_ids_en clk_id)
{
    clk_info_t *p_clk;
    uint32_t parent_rate;
    clk_status_en status;

    p_clk = clk_get_info(clk_id);
    /* get second parent's rate */
    status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
    if (status != CLK_OK) {
        return CLK_INVALID_VALUE;
    }
    return parent_rate;
}

/**
* \brief      Retrieves the output clock rate of a specified Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID of the CGL clock.
*
* \return     The clock rate in Hz, or CLK_INVALID_VALUE if the rate cannot be determined.
*
* \note       Assumes the parent clocks of CGL are PLL0 and PLL1.
*
* \details    This function calculates the CGL clock rate based on the selected PLL parent
*             clock and the configured divider settings.
*/
static uint32_t clk_cgl_get_rate(clk_ids_en clk_id)
{
    clk_info_t *p_clk;
    uint32_t divider, ret;
    uint32_t parent_rate;

    p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_INVALID_VALUE;
    }

    clk_status_en status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
    if (status != CLK_OK) {
        return CLK_INVALID_VALUE;
    }

    /* get cgl divider */
    divider = clk_cgl_get_divider(clk_id);

    /* calc out rate */
    ret = parent_rate / divider;

    return ret;
}

/**
* \brief      Sets the output clock rate of a specified Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID of the CGL clock.
*
* \param      rate
*             The desired clock rate to set in Hz.
*
* \return     Clock rate being set in Hz.
*
* \details    This function configures the CGL clock divider and PLL mux settings
*             to achieve a clock rate as close as possible to the desired rate.
*             It performs any necessary rounding and updates the hardware registers
*             accordingly.
*
* \note       Assumes the parent clocks of CGL are PLL0 and PLL1.
*/
static uint32_t clk_cgl_set_rate(clk_ids_en clk_id, uint32_t rate)
{
    clk_info_t *p_clk;
    uint32_t divider;
    uint32_t parent_rate;
    clk_status_en status;

    p_clk = clk_get_info(clk_id);

    status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
    if (status != CLK_OK) {
        return CLK_INVALID_VALUE;
    }
    /**< if desired rate is greater than parent -> can't set the new rate */
    if (rate > parent_rate) {
        return CLK_INVALID_VALUE;
    }

    divider = parent_rate / rate;

    clk_cgl_set_divider(clk_id, divider); /**< write the new divider value to registers */

    p_clk->rate = parent_rate / divider;  /**< calc out rate */

    return p_clk->rate;
}

/**
* \brief      Queries whether a specific gated clock is currently enabled.
*
* \param      clk_id
*             The clock ID of the gated clock to query.
*
* \return     1 if the clock is enabled,
*             0 if the clock is disabled.
*
* \details    This function checks the hardware register or control bit
*             associated with the specified gated clock to determine its
*             enablement status.
*/
static int32_t clk_gate_is_enabled(clk_ids_en clk_id)
{

    int32_t is_enabled;
    clk_info_t *p_clk;

    /* if the clock is reference clock it doesn't have a register to read from and it's always on */
    if (IS_CLK_REF_CLK(clk_id)) {
        p_clk = clk_get_info(clk_id);
        if (p_clk->position == 1) {
            if (p_clk->ref_count == 1) {
                is_enabled = 1;
            }
            else {
                is_enabled = 0;
            }
        }
        else {
            is_enabled = 1;
        }
    }
    /* read the register value */
    else {
        p_clk = clk_get_info(clk_id);
        /* return the enable bit */
        is_enabled = (((HW_REG_READ(p_clk->reg_base + p_clk->reg_offset)) & \
                 (0x1 << p_clk->position)) >> p_clk->position);
    }
    return is_enabled;
}

/**
* \brief      Retrieves the output frequency of the specified Phase-Locked Loop (PLL) clock.
*
* \param      clk_id
*             The clock ID corresponding to the PLL clock.
*
* \return     The PLL clock rate in Hz,
*             or CLK_INVALID_VALUE if the clock ID is invalid or rate cannot be determined.
*
* \details    This function reads the appropriate configuration registers
*             for the specified PLL and calculates its current operating frequency.
*/
static uint32_t clk_pll_get_rate(clk_ids_en clk_id)
{
    clk_info_t *p_clk;
    clk_status_en status;
    int32_t pll_mux, ret;
    uint32_t parent_rate;

    p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_INVALID_VALUE;
    }

    pll_mux = clk_pll_get_mux(clk_id);    /**< 0 - use pll, 1- bypass pll */

    /* if bypass pll -> get parent rate */
    if (pll_mux == BYPASS_PLL) {
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
        if (status != CLK_OK) {
            ret = CLK_INVALID_VALUE;
        } else {
            ret = parent_rate;
        }
    }
    else {
        /* if use pll -> get pll rate */
        ret = p_clk->rate;
    }

    return ret;
}

/**
* \brief      Enables the specified gated clock by its clock ID.
*
* \param      clk_id
*             The clock ID corresponding to the gated clock to be enabled.
*
* \return     CLK_OK on success,
*             or an appropriate error code if enabling fails.
*
* \details    This function writes to the appropriate control register to enable
*             the gated clock identified by clk_id. It is used to start the clock
*             signal for the corresponding functional block.
*/
static clk_status_en clk_gate_enable(clk_ids_en clk_id)
{
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /* clear the old bit, set 1 to enable the clock, write the new register */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_offset, \
		       p_clk->position, FIELD_WIDTH_SINGLE_BIT, 1);

    return CLK_OK;
}

/**
* \brief      Disables the specified gated clock by its clock ID.
*
* \param      clk_id
*             The clock ID corresponding to the gated clock to be disabled.
*
* \return     CLK_OK on success,
*             or an appropriate error code if disabling fails.
*
* \details    This function writes to the appropriate control register to disable
*             the gated clock identified by clk_id. It is used to stop the clock
*             signal for the corresponding functional block.
*/
static clk_status_en clk_gate_disable(clk_ids_en clk_id)
{
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    /* clear the old bit to disable the clock, write the new register */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_offset, \
		           p_clk->position, FIELD_WIDTH_SINGLE_BIT, 0);

    return CLK_OK;
}

/**
* \brief      Sets the PLL mux selection for the specified PLL.
*
* \param      clk_id
*             The clock ID whose PLL mux selection is to be configured.
*
* \param      clk_in
*             Mux value to set:
*               - 0: Use PLL as the clock source.
*               - 1: Bypass PLL and use alternate source.
*
* \return     CLK_OK on success,
*             or an appropriate error code if the operation fails.
*
* \details    This function updates the PLL mux control register to route the
*             input clock through the PLL or bypass it based on the provided mux value.
*/
static clk_status_en clk_pll_set_mux(clk_ids_en clk_id, uint8_t clk_in)
{
    clk_info_t *p_clk;
    uint32_t temp_reg;

    /* set both muxes - pll internal mux and outside switch */
    /* internal PLL mux */
    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    temp_reg = HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + p_clk->reg_offset);
    temp_reg &= (~(0x1 << p_clk->position));
    temp_reg |= ((((uint32_t)clk_in) & 0x1) << p_clk->position);
    HW_REG_WRITE(GLOBAL_SEC_BASE_ADDRESS + p_clk->reg_offset, temp_reg);

    return CLK_OK;
}

/**
* \brief  Initializes or configures the specified PLL based on the given mode.
*
*         Depending on the configuration, this function handles bypass,
*         off, or normal operation, sets the PLL frequency, and updates
*         hardware registers accordingly.
*
* \param  pll_config
*         The PLL configuration mode to apply.
*         Valid values:
*         - CLK_PLL_CFG_OFF (0 MHz)
*         - CLK_PLL_CFG_BYPASS (25 MHz)
*         - CLK_PLL_CFG_LOW (100 MHz)
*         - CLK_PLL_CFG_MID (200 MHz)
*         - CLK_PLL_CFG_MID_PLUS (400 MHz)
*         - CLK_PLL_CFG_HIGH (600 MHz)
*
* \return CLK_OK if the configuration was applied successfully,
*         CLK_ERROR_PARAMETER if invalid parameters were passed,
*         or another appropriate error code.
*/
static clk_status_en clk_pll_init(clk_pll_config_en pll_config)
{
    clk_info_t *p_clk;
    uint32_t strap0_val, test_val;
    clk_enable_status_en enable_status;

    if (pll_config == CLK_PLL_CFG_OFF) {
        return CLK_OK;
    }

    if (pll_config == CLK_PLL_CFG_BYPASS) {

        p_clk = clk_get_info(MCUPLL_CLK);

        if (p_clk == NULL) {
            return CLK_ERROR_PARAMETER;
        }
        clk_pll_set_mux(MCUPLL_CLK, BYPASS_PLL);

        p_clk->rate = BYPASS_BOOT_RATE;


        p_clk = clk_get_info(IOPLL_CLK);

        if (p_clk == NULL) {
            return CLK_ERROR_PARAMETER;
        }
        clk_pll_set_mux(IOPLL_CLK, BYPASS_PLL);

        p_clk->rate = BYPASS_BOOT_RATE;

        return CLK_OK;
    }

    set_pll_rate(MCUPLL_CLK, pll_config);
    set_pll_rate(IOPLL_CLK, pll_config);

    return CLK_OK;
}

/**
* \brief Initializes the complete SoC clock tree including PLLs and clock hierarchy.
* 	 Sets voltage core, configures PLL, initializes default clocks, populates
* 	 the clock tree structure, and syncs with hardware state.
*
* \param pll_config
* The PLL configuration mode (e.g., OFF, BYPASS, HIGH, MID, LOW).
*
* \return clk_status_en
* Status code indicating success (CLK_OK) or failure.
*/
clk_status_en clk_soc_init_tree(clk_pll_config_en pll_config)
{
    clk_status_en rc;

    if (pll_config < CLK_PLL_CFG_OFF || pll_config >= CLK_PLL_RATES_MAX) {
        return CLK_ERROR_PARAMETER;
    }

    clk_set_vcore();

    if ((rc = clk_pll_init(pll_config)) != CLK_OK) {
       return rc;
    }

    clk_prepare_clks_init(pll_config);

    clk_populate_tree();    /* Update no. of children for each clock */

    clk_sync_tree();        /* The ref count of all the clocks will be updated */

    enable_clocks();     /* Configure the clocks to default state */

    return CLK_OK;
}

/**
* \brief Enables a specified SoC clock and its parent clock if required.
*
* \param clk_id
* Identifier of the clock to enable.
*
* \return clk_status_en
* Returns CLK_OK on success,
* CLK_ERROR_PARAMETER if the clock ID is invalid,
* or an error code from parent clock enable operation if it fails.
*
* \details
* This function enables the clock identified by \p clk_id.
* - For CPU or reference clocks (always-on), it increments the reference count only.
* - For other clocks:
*   - Retrieves the clock info structure.
*   - If status propagation is supported, ensures the parent clock is enabled first.
*   - If the clock has an enable operation and no active references or
*     children, calls the enable operation.
*   - Increments the reference count to track enable calls.
*
* It ensures hierarchical enablement and avoids redundant enables.
*/
clk_status_en clk_soc_enable(clk_ids_en clk_id)
{
    clk_status_en ret = CLK_OK;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER; /* Invalid clock ID */
    }

    /* Main, AHB and ref clock are always on */
    if (clk_id == CLK_MCU_AHB || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
        if (p_clk->position == 1 && p_clk->ref_count == 0) {
            p_clk->ref_count++;
        }
        return ret;
    }

    clk_info_t *p_parent_clk1 = NULL;
    clk_info_t *p_parent_clk2 = NULL;

    /* Enable parent clocks if needed */
    if (p_clk->flags.propagate_status) {
        /* Enable first parent */
        ret = clk_soc_enable(p_clk->parent_id);

        if (ret != CLK_OK) {
            return ret;
        }
    }

    if ((p_clk->p_clk_ops->enable && p_clk->ref_count == 0)
            || (p_clk->p_clk_ops->enable && p_clk->num_children == 0)) {
        ret = p_clk->p_clk_ops->enable(clk_id);
    }

    /* Increment ref_count of this clock */
    p_clk->ref_count++;

    return ret;
}

/**
* \brief  Disables the specified clock identified by clk_id.
*
* \param  clk_id
* The clock ID of the clock to be disabled.
*
* \note
* Assumes clocks with propagation never have more than two parents.
*
* \return clk_status_en
* Returns CLK_OK on success, or CLK_ERROR_PARAMETER if the clock ID is invalid.
*/

clk_status_en clk_soc_disable(clk_ids_en clk_id)
{
    clk_status_en ret = CLK_OK;
    clk_info_t *p_clk = clk_get_info(clk_id);

    /* Validate clock */
    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    /* Main, AHB and reference clocks are always on */
    if (clk_id == CLK_MCU_AHB || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
        if (p_clk->position == 1) {
	    if (p_clk->ref_count == 1 && p_clk->num_children > 0) {
		p_clk->ref_count--;
	    }
	}
	return ret;
    }

    if ((p_clk->ref_count > 1) && (p_clk->num_children > 0)) {
		/* Clock has enabled children */
	return CLK_ERROR_CHILDREN_ENABLED;
    }

    /* If clock is already disabled, do nothing */
    if (p_clk->ref_count == 0) {
        return CLK_OK;
    }

    /* Decrement ref_count */
    p_clk->ref_count--;

    if (p_clk->p_clk_ops->disable) {
	ret = p_clk->p_clk_ops->disable(clk_id);
	if (ret != CLK_OK) {
	    return ret;
	}
    }

    if (p_clk->flags.propagate_status) {
	ret = clk_soc_disable(p_clk->parent_id);
	/* If parent clock can't be disabled because it has active children, return ok */
	if (ret == CLK_ERROR_CHILDREN_ENABLED) {
	    ret = CLK_OK;
	}
    }
    return ret;
}

/**
* \brief  Forcefully disables the specified SoC clock regardless of active users.
*
* \param  clk_id
* The clock ID of the clock to be force-disabled.
*
* \return clk_status_en
* Returns CLK_OK on success,
* CLK_ERROR_BUSY if the clock cannot be force-disabled,
* or CLK_ERROR_PARAMETER if the clock ID is invalid.
*/
clk_status_en clk_soc_force_disable(clk_ids_en clk_id)
{
    clk_status_en ret = CLK_OK;
    clk_info_t *p_clk;

    /* Main, AHB and ref clock are always on - cannot be force-disabled */
    if (clk_id == CLK_MCU_AHB || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
        return CLK_ERROR_BUSY;
    }

    p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    /* If clock is already disabled, do nothing */
    if (p_clk->ref_count == 0) {
        return CLK_OK;
    }

    /* Forcefully decrement the ref counter */
    p_clk->ref_count = 0;

    /* Call the clock's disable operation if available */
    if (p_clk->p_clk_ops && p_clk->p_clk_ops->disable) {
        ret = p_clk->p_clk_ops->disable(clk_id);

        if (ret != CLK_OK) {
            return ret;
        }
    }

    return ret;
}

/**
* \brief  Queries whether a specific clock is enabled.
*
* \param  clk_id
* The clock identifier to query.
*
* \param out_status
* Pointer to store the enable status of the clock.
*
* \return clk_status_en
* Returns CLK_OK on success,
* CLK_ERROR_PARAMETER if parameters are invalid,
* or CLK_ERROR for other errors.
*/
clk_status_en clk_soc_is_enabled(clk_ids_en clk_id, clk_enable_status_en *out_status)
{
    if (out_status == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    clk_info_t *p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }
    /* Use hardware check via ops pointer: */
    int32_t enabled = -1;
    if (p_clk->p_clk_ops && p_clk->p_clk_ops->is_enabled) {
        enabled = p_clk->p_clk_ops->is_enabled(clk_id);
        if (enabled == 1) {
            *out_status = CLK_STATUS_ENABLED;
        }
        else if (enabled == 0) {
            *out_status = CLK_STATUS_DISABLED;
        }
    }
    else {
        if (p_clk->ref_count > 0) {
            *out_status = CLK_STATUS_ENABLED;
        }
        else {
            *out_status = CLK_STATUS_DISABLED;
        }
    }
    return CLK_OK;
}

/**
* \brief       Sets the desired clock rate for a specified clock ID.
* 	           This function performs necessary rounding and adjustments to achieve
* 	           the closest possible rate to the requested value.
*
* \param       clk_id
*              The clock ID of the clock whose rate is to be set.
*
* \param       rate
*              The desired clock rate in Hz.
*
* \param       out_rate
*              Pointer to a variable that will be updated with the actual
*              clock rate that was set.
*
* \return      CLK_OK on success,
*              CLK_ERROR_PARAMETER if input parameters are invalid,
*              or other clock-specific error codes on failure.
*
* \details     This function selects the appropriate configuration (such as
*              divider, PLL source, or mux) required to generate a clock rate
*              close to the requested value. The result may differ slightly
*              due to hardware limitations or rounding.
*/
clk_status_en clk_soc_set_rate(clk_ids_en clk_id, uint32_t rate, uint32_t *out_rate)
{
    clk_status_en status = CLK_OK;
    clk_info_t *p_clk;
    uint32_t ret;

    if (out_rate == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    if (clk_id == MCUPLL_CLK || clk_id == IOPLL_CLK) {
        clk_pll_config_en pll_config;

        if (rate >= CLK_PLL_HIGH_RATE) {
            pll_config = CLK_PLL_CFG_HIGH;
        }
        else if (rate >= CLK_PLL_MID_PLUS_RATE) {
            pll_config = CLK_PLL_CFG_MID_PLUS;
        }
        else if (rate >= CLK_PLL_MID_RATE) {
            pll_config = CLK_PLL_CFG_MID;
        }
        else if (rate >= CLK_PLL_LOW_RATE) {
            pll_config = CLK_PLL_CFG_LOW;
        }
        else if (rate > 0) {
            pll_config = CLK_PLL_CFG_BYPASS;
        }
        else {
            pll_config = CLK_PLL_CFG_OFF;
        }

        update_pll_settings(pll_config, clk_id);

        *out_rate = p_clk->rate;
    }
    else if (p_clk->p_clk_ops->set_rate) {

        ret = p_clk->p_clk_ops->set_rate(clk_id, rate);

        if (ret == CLK_INVALID_VALUE) {
            return CLK_ERROR;
        }

        *out_rate = ret;
    }
    else {
        return CLK_ERROR;
    }

    return CLK_OK;
}

/**
* \brief      Gets the current clock rate for a specified clock ID.
*
* \param      clk_id
*             The clock ID whose rate is to be retrieved.
*
* \param      out_rate
*             Pointer to a variable where the retrieved clock rate will be stored if successful.
*
* \return     CLK_OK on success,
*             CLK_ERROR_PARAMETER if any input parameter is invalid,
*             CLK_ERROR_INVALID_VALUE if the clock rate could not be determined.
*
* \details    This function queries the clock system to determine the current operating
*             frequency of the specified clock identified by clk_id. The rate is returned
*             via the out_rate pointer on success.
*/
clk_status_en clk_soc_get_rate(clk_ids_en clk_id, uint32_t *out_rate)
{
    uint32_t ret;
    clk_info_t *p_clk;

    if (out_rate == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    if (p_clk->p_clk_ops->get_rate) {
        ret = p_clk->p_clk_ops->get_rate(clk_id);
    }
    /* gate clock */
    else {
        ret = clk_gate_get_rate(clk_id);
    }

    if (ret == CLK_INVALID_VALUE) {
        return CLK_ERROR_INVALID_VALUE;
    }

    *out_rate = ret;

    /* update SW value every HW read */
    p_clk->rate = *out_rate;

    return CLK_OK;
}

clk_status_en clk_soc_set_pll_config(clk_pll_en pll, clk_pll_config_en pll_config)
{
    uint32_t timeout_count = 0;
    clk_ids_en clk_id;
    clk_info_t *p_clk;
    uint32_t ctrla_bypass_address;
    uint32_t ref_div_fb_div_control;
    uint32_t timeout_us;

    if (pll_config < CLK_PLL_CFG_OFF || pll_config >= CLK_PLL_RATES_MAX) {
        return CLK_ERROR_PARAMETER;
    }

    if (pll != CLK_PLL0 && pll != CLK_PLL1) {
        return CLK_ERROR_PARAMETER;
    }

    clk_id = pll == CLK_PLL0 ? MCUPLL_CLK : IOPLL_CLK;

    update_pll_settings(pll_config, clk_id);

#if PLATFORM == ASIC

    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    if (pll_config == CLK_PLL_CFG_OFF) {
        p_clk->rate = 0;
    }
    else if (pll_config == CLK_PLL_CFG_BYPASS) {
        p_clk->rate = BYPASS_BOOT_RATE;
    }
    else {
        /* Configure PLL */
        uint64_t vco_freq;
        vco_freq = calculate_vco_freq(unified_pll_rates[pll_config].input_rate,
             unified_pll_rates[pll_config].ref_div,
             unified_pll_rates[pll_config].fbdiv);
        if (clk_id == MCUPLL_CLK) {
            uint64_t outdiv0 = unified_pll_rates[pll_config].out_div0 + 1;
            p_clk->rate = (vco_freq / unified_pll_rates[pll_config].postdiv1)/ outdiv0;
        } else {
            uint64_t outdiv1 = unified_pll_rates[pll_config].out_div1 + 1;
            p_clk->rate = (vco_freq / unified_pll_rates[pll_config].postdiv0)/ outdiv1;
        }
    }

#else
    p_clk->rate = unified_pll_rates[pll_config].output_rate;
#endif
    return CLK_OK;
}

/**
* \brief       Retrieves the current configuration of a specified PLL by reading its hardware
* 	       divider settings (ref_div, fbdiv, frac, postdiv0, postdiv1) and matching them
* 	       against known configuration presets. It also detects if the PLL is in bypass
* 	       or power-down mode.
*
* \param       pll
*              The PLL identifier to query (e.g., CLK_PLL0 or CLK_PLL1).
*
* \param       out_config
*              Pointer to a variable that will be updated with the PLL configuration.
*              Possible values include:
*              - CLK_PLL_CFG_OFF
*              - CLK_PLL_CFG_BYPASS
*              - CLK_PLL_CFG_LOW
*              - CLK_PLL_CFG_MID
*              - CLK_PLL_CFG_HIGH
*              - etc.
*
* \return      CLK_OK on success,
*              CLK_ERROR_PARAMETER if invalid parameters are passed,
*              or an appropriate error code on failure.
*
* \details     This function reads PLL divider registers, interprets the current
*              PLL mode, and attempts to match it with predefined configurations
*              to return the active PLL setting.
*/
clk_status_en clk_soc_get_pll_config(clk_pll_en pll, clk_pll_config_en *out_config)
{
    /*TODO*/
    return CLK_OK;
}

/**
* \breif  Retrieves the current divider value of the specified SoC clock.
*
* \param  clk_id
* The identifier of the clock whose divider is requested.
*
* \param  out_divider
* Pointer to an integer where the current divider value will be stored upon success.
*
* \return clk_status_en
* Returns:
* - CLK_OK if the divider was successfully retrieved,
* - CLK_ERROR_PARAMETER if the input parameters are invalid,
* - CLK_ERROR if there was a failure retrieving the divider.
*
* \details
* This function reads and returns the divider associated with the specified clock.
* The divider value affects the clock output frequency.
*/
clk_status_en clk_soc_get_divider(clk_ids_en clk_id, int32_t *out_divider)
{
    clk_info_t *p_clk;

    if (out_divider == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    if (p_clk->p_clk_ops->get_divider) {
        *out_divider = (uint8_t)p_clk->p_clk_ops->get_divider(clk_id);
    }
    else {
        return CLK_ERROR;
    }

    return CLK_OK;
}

/**
* \brief       Sets the mux output configuration for the specified clock.
*
*              This function configures the clock source selection (mux)
*              for a given clock ID. It applies to clocks that support
*              mux switching, such as PLL muxes or CGL clock muxes.
*
* \param       clk_id
*              The clock ID for which the mux configuration is to be set.
*
* \param       mux_out
*              The desired mux output configuration.
*              Valid values:
*              - 0
*              - 1
*
* \return      CLK_OK if the mux was set successfully,
*              CLK_ERROR_PARAMETER if invalid parameters are passed,
*              CLK_ERROR_INVALID_MUX if the clock does not support mux selection.
*
* \details     The function validates the inputs, checks if the clock supports
*              mux switching, and then applies the configuration using
*              the SoC-specific clock operations.
*/

clk_status_en clk_soc_set_mux(clk_ids_en clk_id, uint8_t mux_out)
{
    clk_status_en ret = CLK_OK;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }
    /* all other clocks have 1bit switch */
    if (mux_out > PLL_CGL_MUX_MAX_VAL) {
        return CLK_ERROR_PARAMETER;
    }
    if (p_clk->p_clk_ops->set_mux) {
        ret = p_clk->p_clk_ops->set_mux(clk_id, mux_out);
    }
    else {
        return CLK_ERROR_INVALID_MUX;
    }

    return ret;
}

/**
* \brief Log clock information in tabular format
*
* This function logs clock information including clock ID, clock rate,
* and divider value in a clear tabular format for debugging purposes.
* Only processes CGL (Clock Generation Logic) clocks that have divider functionality.
*
* \return      void
*
* \details     This function is useful for debugging and system analysis.
*              It only processes CGL type clocks that have divider functionality.
*              The output is formatted as a table with headers and aligned columns.
*/
void clk_soc_show_tree_info(void)
{
    uint32_t clock_rate;
    int32_t divider;
    clk_status_en status;
    clk_info_t *p_clk;

    /* Table header */
    LOG_INFO(LOG_MOD_CLOCK, "\n=== SL2610 Clock Information Table ===\n");
    LOG_INFO(LOG_MOD_CLOCK, "Clock_ID | Clock_Name        | Clock_Rate_Hz | Divider\n");
    LOG_INFO(LOG_MOD_CLOCK, "---------+-------------------+---------------+--------\n");

    /* Iterate through all clock IDs */
    for (clk_ids_en clk_id = NULL_CLK; clk_id < MAX_CLOCKS_CLK; clk_id++) {
        p_clk = clk_get_info(clk_id);

        /* Skip invalid clocks */
        if (p_clk == NULL) {
            continue;
        }

        /* Only process CGL clocks, skip GATE clocks */
        if (p_clk->clk_type != CGL && p_clk->clk_type != PLL) {
            continue;
        }

        /* Get clock rate */
        status = clk_soc_get_rate(clk_id, &clock_rate);
        if (status != CLK_OK) {
            clock_rate = 0; /* Use 0 for failed rate reads */
        }

        /* Get divider value */
        status = clk_soc_get_divider(clk_id, &divider);
        if (status != CLK_OK) {
            divider = 0; /* Use 0 for failed divider reads */
        }

        /* Format and display the row */
        LOG_INFO(LOG_MOD_CLOCK, "%8d | %-17s | %13d | %7d \n",
                 (uint32_t)clk_id, p_clk->name, clock_rate, (uint32_t)divider);
    }

    LOG_INFO(LOG_MOD_CLOCK, "---------+-------------------+---------------+--------\n");
    LOG_INFO(LOG_MOD_CLOCK, "=== End of Clock Information Table ===\n");

    LOG_INFO(LOG_MOD_CLOCK, "PLL REG DUMP\n");
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLA: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLA_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLB: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLB_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLC: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLC_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLD: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLD_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLE: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLE_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLF: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLF_OFFSET));
    LOG_INFO(LOG_MOD_CLOCK, "MCUPLL CFG CTRLG: 0x%08X\n", HW_REG_READ(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_MEM_OFFSET + MCU_PLL_CFG_CTRLG_OFFSET));
}