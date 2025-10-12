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

/*******************************************************************************
*                           Include files 
******************************************************************************/

#include <stdbool.h>
#include <stdint.h>
#include "sr110_clk.h"

/*******************************************************************************
*                          Function Declarations 
******************************************************************************/
static clk_info_t *clk_get_info(clk_ids_en clk_id);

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
*                          Clock structs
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
    .get_mux = clk_cgl_get_mux,
    .set_mux = clk_cgl_set_mux,
    .get_rate = clk_cgl_get_rate,
    .set_rate = clk_cgl_set_rate,
    .get_parent_rate = clk_cgl_get_parent_rate,
};

const clk_ops_t clk_i2s_ctrl_ops = {
    .get_divider = clk_i2s_ctrl_get_divider,
    .get_rate = clk_i2s_ctrl_get_rate,
    .set_rate = clk_i2s_ctrl_set_rate,
};

const uint32_t gear3_divider_vals[] = {2};
const uint32_t img_divider_vals[] = {1, 2, 3, 4};
const uint32_t core_divider_vals[] = {2};

const clock_divider_pair_t clock_divider_array[] = {
  {GEAR3_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL_OFFSET, \
         LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_POS, gear3_divider_vals},
  {LPS_IMG_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G1_DIV1_OFFSET,    \
         LPS_GEAR1_G1_DIV1__VAL_POS, img_divider_vals},
  {LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G1L_DIV_OFFSET,   \
         LPS_GEAR1_G1L_DIV__VAL_POS, core_divider_vals},
};

const size_t clock_divider_array_len = sizeof(clock_divider_array)/sizeof(clock_divider_array[0]);

/*******************************************************************************
*                        Clock Initializer Macros
*******************************************************************************/

#define CLK_OSC(_name, _clk_id, _rate)   \
{                                        \
    .clk_id = (_clk_id),             	 \
    .clk_type = OSC,                 	 \
    .parent_id = MAX_CLOCKS_CLK,     	 \
    .parent_id2 = MAX_CLOCKS_CLK,    	 \
    .num_children = 0,               	 \
    .ref_count = 1,                  	 \
    .reg_base = 0,                   	 \
    .reg_addr = 0,                   	 \
    .position = 1,                   	 \
    .rate = (_rate),                 	 \
    .p_clk_ops = &clk_osc_ops,       	 \
    .flags.value = 0,                	 \
}

#define CLK_PLL(_name, _clk_id, _parent, _reg_addr, _position)   \
{                                                                \
    .clk_id = (_clk_id),                                     	 \
    .clk_type = PLL,                                         	 \
    .parent_id = (_parent),                                  	 \
    .parent_id2 = NULL_CLK,                                  	 \
    .num_children = 0,                                       	 \
    .ref_count = 1,                                          	 \
    .reg_base = 0,                                           	 \
    .reg_addr = (_reg_addr),                                 	 \
    .position = (_position),                                	 \
    .rate = 0,                                               	 \
    .p_clk_ops = &clk_pll_ops,                               	 \
    .flags.value = 0,				         	 \
}

#define CLK_GATE(_name, _clk_id, _parent, _reg_base, _reg_addr, _position, _flags) \
{                                                                                  \
    .clk_id = (_clk_id),               					   	   \
    .clk_type = GATE, 							   	   \
    .parent_id = (_parent),    				  		   	   \
    .parent_id2 = NULL_CLK,    						   	   \
    .num_children = 0,   							   \
    .ref_count = 0,   						           	   \
    .reg_base = (_reg_base), 						   	   \
    .reg_addr = (_reg_addr),  						   	   \
    .position = (_position),   						   	   \
    .rate = 0,                                                                 	   \
    .p_clk_ops = &clk_gate_ops,          					   \
    .flags = (_flags),  					                   \
}

#define CLK_GATE_ENABLED(_name, _clk_id, _parent, _reg_base, _reg_addr, _flags)  \
{ 										 \
    .clk_id = (_clk_id), 							 \
    .clk_type = GATE, 							 	 \
    .parent_id = (_parent), 						 	 \
    .parent_id2 = NULL_CLK, 						 	 \
    .num_children = 0, 						   	 	 \
    .ref_count = 1, 							 	 \
    .reg_base = (_reg_base), 						 	 \
    .reg_addr = (_reg_addr), 						 	 \
    .position = 1, 					 			 \
    .rate = 0, 								   	 \
    .p_clk_ops = &clk_gate_ops, 						 \
    .flags.value = (_flags), 						 	 \
}

#define CLK_CGL(_name, _clk_id, _parent1, _parent2, _reg_base, _reg_addr)   \
{                                                                           \
    .clk_id = (_clk_id),                                                    \
    .clk_type = CGL,                                                        \
    .parent_id = (_parent1),                                                \
    .parent_id2 = (_parent2),                                               \
    .num_children = 0,                                                      \
    .ref_count = 0,                                                         \
    .reg_base = (_reg_base),                                                \
    .reg_addr = (_reg_addr),                                                \
    .position = 0,                                                          \
    .rate = 0,                                                              \
    .p_clk_ops = &clk_cgl_ops,                                              \
    .flags.value = 0,                                                       \
}

#define CLK_I2S_CTRL(_name, _clk_id, _parent1, _parent2, _reg_addr)   \
{                                                                     \
    .clk_id = (_clk_id),                                              \
    .clk_type = I2S_CTRL,                                             \
    .parent_id = (_parent1),                                          \
    .parent_id2 = (_parent2),                                         \
    .num_children = 0,                                                \
    .ref_count = 0,                                                   \
    .reg_base = 0,                                                    \
    .reg_addr = (_reg_addr),                                          \
    .position = 0,                                                    \
    .rate = 0,                                                        \
    .p_clk_ops = &clk_i2s_ctrl_ops,                                   \
    .flags.value = 0,                                                 \
}

/*******************************************************************************
*                       Internal Clock info
******************************************************************************/

clk_info_t clocks[MAX_CLOCKS_CLK] = {
    /* oscillators and pll */
    [NULL_CLK]                = CLK_OSC(null, NULL_CLK, 0),
    [XTAL_PAD_CLK]            = CLK_OSC(osc24m, XTAL_PAD_CLK, 24000000),
    [HP_RC]                   = CLK_OSC(HP RC, HP_RC, 24000000),
    [LP_RC]                   = CLK_OSC(LP RC, LP_RC, 32000),
    [CLK32K_IN]               = CLK_OSC(32Khz In, CLK32K_IN, 32000),
    [SYSPLL0_CLKOUT]          = CLK_PLL(pll0, SYSPLL0_CLKOUT, XTAL_PAD_CLK, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS),
    [SYSPLL1_CLKOUT]          = CLK_PLL(pll1, SYSPLL1_CLKOUT, XTAL_PAD_CLK, AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET, AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_POS),
    /* System Clocks */
    [SOC_BASE_CLK]            = CLK_GATE_ENABLED(24MHz reference clock, SOC_BASE_CLK, XTAL_PAD_CLK, 0, 0, 0),
    [BCM_CLK]                 = CLK_CGL(BCM Internal clock, BCM_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_BCM_CLK_CTRL_OFFSET),
    [AHB_CLK]                 = CLK_CGL(AHB clock, AHB_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_AHB_CLK_CTRL_OFFSET),
    [APB_CLK]                 = CLK_CGL(AXI Perif Subsystem clock, APB_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_APB_CLK_CTRL_OFFSET),
    /* CPU Clocks */
    [CPU_CLK]                 = CLK_CGL(M55 Clock, CPU_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL_OFFSET),
    [NPU_CLK]                 = CLK_GATE(NPU clock, NPU_CLK, CPU_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__NPU_CLK_EN_POS, 0),
    [AXI_CLK]                 = CLK_GATE(AXI Clock, AXI_CLK, CPU_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__AXI_CLK_EN_POS, 0),
    [CPU_CNT_CLK]             = CLK_GATE_ENABLED(Watchdog Timer Clock, CPU_CNT_CLK, SOC_BASE_CLK, 0, 0, 0),
    [DMA0_CLK]                = CLK_GATE(DMA 0 clock, DMA0_CLK, CPU_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_POS, 0),
    [DMA1_CLK]                = CLK_GATE(DMA 1 clock, DMA1_CLK, CPU_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_POS, 0),
    /* Calibration Clocks */
    [CALIB_CLK]               = CLK_CGL(Delay Calibration, CALIB_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_CALIB_CLK_CTRL_OFFSET),
    /* PVT */
    [PVT_HS_CLK]              = CLK_CGL(PVT High speed Clock, PVT_HS_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PVT_HS_CLK_CTRL_OFFSET),
    [PVT_APB_CLK]             = CLK_GATE(PVT Config Clock, PVT_APB_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_POS, 0),
    /* image_proc Clocks */
    [IPI_CLK]                 = CLK_CGL(Image Processor Interface clock, IPI_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IPI_CLK_CTRL_OFFSET),
    [IMG_CFG_CLK]             = CLK_GATE(Image Processor config clock, IMG_CFG_CLK, AHB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [IMG_APB_CLK]             = CLK_GATE(Image Processor config clock, IMG_APB_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [IMG_SYS_CLK]             = CLK_GATE(Image Processor DHUB clock, IMG_SYS_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_POS, 0),
    [IMG_RES_CLK]             = CLK_CGL(Image Resolution scaler clock, IMG_RES_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_RES_CLK_CTRL_OFFSET),
    [IMG_CAM_CLK]             = CLK_GATE(Camera Clock, IMG_CAM_CLK, SOC_BASE_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_POS, 0),
    [IMG_DPHY_CFG_CLK]        = CLK_GATE_ENABLED(DPHY Config Clock, IMG_DPHY_CFG_CLK, SOC_BASE_CLK, 0, 0, 0),
    [IMG_DPHYRX1_TXCLKESC]    = CLK_CGL(DPHY pll Refclock, IMG_DPHYRX1_TXCLKESC, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL_OFFSET),
    [IMG_DPHYRX2_TXCLKESC]    = CLK_CGL(DPHY pll Refclock, IMG_DPHYRX2_TXCLKESC, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL_OFFSET),
    [IMG_SCAN_BYTE_CLK]       = CLK_CGL(DPHY pll Refclock 187.5MHz, IMG_SCAN_BYTE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_SCAN_BYTE_CLK_CTRL_OFFSET),
    [IMG_TEST_CLK150M_GRP0]   = CLK_CGL(Image Test Clock 100MHz Group0, IMG_TEST_CLK150M_GRP0, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL_OFFSET),
    [IMG_TEST_CLK312P5M_GRP0] = CLK_CGL(Image Test Clock 100MHz Group0, IMG_TEST_CLK312P5M_GRP0, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL_OFFSET),
    [IMG_TEST_CLK312P5M_GRP1] = CLK_CGL(Image Test Clock 100MHz Group1, IMG_TEST_CLK312P5M_GRP1, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL_OFFSET),
    [IMG_TEST_CLK400M_GRP0]   = CLK_CGL(Image Test Clock 400MHz Group0, IMG_TEST_CLK400M_GRP0, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL_OFFSET),
    /* Perif Clock */
    [SPI_MSTR_CFG_CLK]        = CLK_GATE(SPI Master Config Clock, SPI_MSTR_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [SPI_MSTR_SSI_CLK]        = CLK_CGL(SPI Master Core clock, SPI_MSTR_SSI_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_SPI_MSTR_SSI_CLK_CTRL_OFFSET),
    [SPI_SLV_CFG_CLK]         = CLK_GATE(SPI Slave Config Clock, SPI_SLV_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [SPI_SLV_SSI_CLK]         = CLK_CGL(SPI Slave Core clock, SPI_SLV_SSI_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_SPI_SLV_SSI_CLK_CTRL_OFFSET),
    [I3C0_CFG_CLK]            = CLK_GATE(I3C Master 0 Config clock, I3C0_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I3C0_CORE_CLK]           = CLK_CGL(I3C Master 0 core clock, I3C0_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_I3C0_CORE_CLK_CTRL_OFFSET),
    [I3C1_CFG_CLK]            = CLK_GATE(I3C Master 1 Config clock, I3C1_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I3C1_CORE_CLK]           = CLK_CGL(I3C Master 1 core clock, I3C1_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_I3C1_CORE_CLK_CTRL_OFFSET),
    [UART0_CFG_CLK]           = CLK_GATE(UART0 Config clock, UART0_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [UART0_CORE_CLK]          = CLK_CGL(UART 0 core clock, UART0_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_UART0_CORE_CLK_CTRL_OFFSET),
    [UART1_CFG_CLK]           = CLK_GATE(UART1 Config clock, UART1_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [UART1_CORE_CLK]          = CLK_CGL(UART 1 core clock, UART1_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_UART1_CORE_CLK_CTRL_OFFSET),
    [I2C0_MSTR_CFG_CLK]       = CLK_GATE(I2C 0 Master Config clock, I2C0_MSTR_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2C0_MSTR_CORE_CLK]      = CLK_CGL(I2C 0 Master core clock, I2C0_MSTR_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_I2C0_MSTR_CORE_CLK_CTRL_OFFSET),
    [I2C1_MSTR_CFG_CLK]       = CLK_GATE(I2C 1 Master Config clock, I2C1_MSTR_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2C1_MSTR_CORE_CLK]      = CLK_CGL(I2C 1 Master core clock, I2C1_MSTR_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_I2C1_MSTR_CORE_CLK_CTRL_OFFSET),
    [I2C_SLV_CFG_CLK]         = CLK_GATE(I2C Slave Config Clock, I2C_SLV_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2C_SLV_CORE_CLK]        = CLK_CGL(I2C Slave Core clock, I2C_SLV_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_I2C_SLV_CORE_CLK_CTRL_OFFSET),
    [SWIRE_CFG_CLK]           = CLK_GATE(SWIRE config clock, SWIRE_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [GPIO_CFG_CLK]            = CLK_GATE(GPIO Configuration clock, GPIO_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [GPIO_DB_CLK]             = CLK_GATE(GPIO Debouncer Clock, GPIO_DB_CLK, SOC_BASE_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_POS, 0),
    /* I2S */
    [I2S_CFG_CLK]             = CLK_GATE(I2S Config clock, I2S_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_TX0_PCLK]            = CLK_GATE(I2S TX Channel config clock, I2S_TX0_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_TX1_PCLK]            = CLK_GATE(I2S TX Channel config clock, I2S_TX1_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_TX2_PCLK]            = CLK_GATE(I2S TX Channel config clock, I2S_TX2_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_TX3_PCLK]            = CLK_GATE(I2S TX Channel config clock, I2S_TX3_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_RX0_PCLK]            = CLK_GATE(I2S RX Channel config clock, I2S_RX0_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_RX1_PCLK]            = CLK_GATE(I2S RX Channel config clock, I2S_RX1_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_RX2_PCLK]            = CLK_GATE(I2S RX Channel config clock, I2S_RX2_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_RX3_PCLK]            = CLK_GATE(I2S RX Channel config clock, I2S_RX3_PCLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_MSTR_BCLK]           = CLK_I2S_CTRL(I2S RX Channel config clock, I2S_MSTR_BCLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET),
    /* XSPI */
    [XSPI_CFG_CLK]            = CLK_GATE(XSPI Config clock, XSPI_CFG_CLK, APB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [XSPI_CORE_CLK]           = CLK_CGL(XSPI Core Clock, XSPI_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_XSPI_CORE_CLK_CTRL_OFFSET),
    [XSPI_AXI_CLK]            = CLK_GATE(XSPI AXI Clock, XSPI_AXI_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_POS, 0),
    /* SDIO 0 */
    [SD0_CORE_CLK]            = CLK_CGL(SDIO0 Controller Core Clock, SD0_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_SD0_CORE_CLK_CTRL_OFFSET),
    [SD0_AXI_CLK]             = CLK_GATE(SDIO0 AXI Clock, SD0_AXI_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_POS, 0),
    [SD0_CFG_CLK]             = CLK_GATE(SDIO0 Config clock, SD0_CFG_CLK, AHB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    /* SDIO 1 */
    [SD1_CORE_CLK]            = CLK_CGL(SDIO1 Controller Core Clock, SD1_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_SD1_CORE_CLK_CTRL_OFFSET),
    [SD1_AXI_CLK]             = CLK_GATE(SDIO1 AXI Clock, SD1_AXI_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_POS, 0),
    [SD1_CFG_CLK]             = CLK_GATE(SDIO1 Config clock, SD1_CFG_CLK, AHB_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    /* USB2.0 OTG */
    [USB2_CORE_CLK]           = CLK_CGL(USB OTG core clock, USB2_CORE_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_USB2_CORE_CLK_CTRL_OFFSET),
    [USB2_AXI_CLK]            = CLK_GATE(USB2 AXI Clock, USB2_AXI_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE1_OFFSET, GLOBAL_CLK_ENABLE1__USB_ACLK_EN_POS, 0),
    [USB2_REF_CLK]            = CLK_GATE(USB2.0 PHY Reference Clock, USB2_REF_CLK, SOC_BASE_CLK, 0, 0, 0, 0),
    [USB2_CFG_CLK]            = CLK_GATE(USB2 Config clock, USB2_CFG_CLK, AXI_CLK, GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2_OFFSET, GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [USB2_TEST_CLK]           = CLK_CGL(USB Test scan clock, USB2_TEST_CLK, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_USB_TEST_CLK_CTRL_OFFSET),
    [PERIF_TEST_CLK480M_GRP0] = CLK_CGL(USB2.0 PHY Test0 Clock 480M, PERIF_TEST_CLK480M_GRP0, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL_OFFSET),
    [PERIF_TEST_CLK480M_GRP1] = CLK_CGL(USB2.0 PHY Test1 Clock 480M, PERIF_TEST_CLK480M_GRP1, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL_OFFSET),
    [PERIF_TEST_CLK480M_GRP2] = CLK_CGL(USB2.0 PHY Test2 Clock 480M, PERIF_TEST_CLK480M_GRP2, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL_OFFSET),
    [PERIF_TEST_CLK100M_GRP0] = CLK_CGL(USB2.0 PHY Test0 Clock 100M, PERIF_TEST_CLK100M_GRP0, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL_OFFSET),
    [PERIF_TEST_CLK100M_GRP1] = CLK_CGL(USB2.0 PHY Test1 Clock 100M, PERIF_TEST_CLK100M_GRP1, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL_OFFSET),
    [PERIF_TEST_CLK100M_GRP2] = CLK_CGL(USB2.0 PHY Test2 Clock 100M, PERIF_TEST_CLK100M_GRP2, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL_OFFSET),
    [PERIF_TEST_CLK100M_GRP3] = CLK_CGL(USB2.0 PHY Test3 Clock 100M, PERIF_TEST_CLK100M_GRP3, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL_OFFSET),
    [PERIF_TEST_CLK100M_GRP4] = CLK_CGL(USB2.0 PHY Test4 Clock 100M, PERIF_TEST_CLK100M_GRP4, GEAR3_BASE_CLK, SYSPLL1_CLKOUT, GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL_OFFSET),
    /* LP PROC Clocks */
    [LPP_HCLK]                = CLK_GATE_ENABLED(AHB Clock, LPP_HCLK, GEAR2_BASE_CLK, 0, 0, 0), /* No register control for this clock */
    [LPP_MEMA_CLK]            = CLK_GATE(Mem A Clock, LPP_MEMA_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_POS, 0),
    [LPP_MEMB_CLK]            = CLK_GATE(Mem B Clock, LPP_MEMB_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_POS, 0),
    [LPP_M4CACHE_CLK]         = CLK_GATE(M4 Cache Clock, LPP_M4CACHE_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_POS, 0),
    [LPP_M4_HCLK]             = CLK_GATE(M4 Gated Clock, LPP_M4_HCLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_POS, 0),
    [LPP_M4_FCLK]             = CLK_GATE_ENABLED(M4 Free Run Clock, LPP_M4_FCLK, GEAR2_BASE_CLK, 0, 0, 0), /* No register control for this clock */
    [LPP_M4_DAP_CLK]          = CLK_GATE(M4 Debug Clock, LPP_M4_DAP_CLK, XTAL_PAD_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_POS, 0),
    [LPP_M4_CTI_CLK]          = CLK_GATE(M4 CTI Clock, LPP_M4_CTI_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_POS, 0),
    [LPP_LX7_CLK]             = CLK_GATE(LX7 Processor Clock, LPP_LX7_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_POS, 0),
    [LPP_LX7_PCLK]            = CLK_GATE(LX7 Debug Clock, LPP_LX7_PCLK, XTAL_PAD_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_POS, 0),
    [LPP_NNMSS_CLK]           = CLK_GATE(NNMSS Clock, LPP_NNMSS_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_POS, 0),
    [LPP_NNENG_CLK]           = CLK_GATE(NNENG Clock, LPP_NNENG_CLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_POS, 0),
    [LPP_APB_CLK]             = CLK_CGL(LP PROC APB Domain, LPP_APB_CLK, GEAR2_BASE_CLK, NULL, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL_OFFSET),
    [LPP_CFG_PCLK]            = CLK_GATE(Configuration PCLK, LPP_CFG_PCLK, GEAR2_BASE_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_POS, 0),
    [LPP_WDOG_PCLK]           = CLK_GATE(LPP wdog PCLK, LPP_WDOG_PCLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_TIMER1_PCLK]         = CLK_GATE(LPP timer1 PCLK, LPP_TIMER1_PCLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_TIMER2_PCLK]         = CLK_GATE(LPP timer2 PCLK, LPP_TIMER2_PCLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_TIMER1_CLK]          = CLK_GATE(LPP timer1 CLK, LPP_TIMER1_CLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_TIMER2_CLK]          = CLK_GATE(LPP timer2 CLK, LPP_TIMER2_CLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_WDOG_CLK]            = CLK_GATE(WatchDog counter clock, LPP_WDOG_CLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_GPIO_DB_CLK]         = CLK_GATE(GPIO Debouncer Clock, LPP_GPIO_DB_CLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_UART_PCLK]           = CLK_GATE(UART PCLK, LPP_UART_PCLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_GPIO_PCLK]           = CLK_GATE(GPIO Configuration clock, LPP_GPIO_PCLK, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_GPIO_PCLK_INT]       = CLK_GATE(GPIO Internal clock, LPP_GPIO_PCLK_INT, LPP_APB_CLK, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_CLK_ENABLE_OFFSET, LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPP_UART_SCLK]           = CLK_CGL(LPP UART Serial Clock, LPP_UART_SCLK, GEAR2_BASE_CLK, SYSPLL1_CLKOUT, LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_UART2_SCLK_CTRL_OFFSET),
    /* LP Sense Clocks */
    [LP_BASE_CLK]             = CLK_CGL(Base clock for Gear1/2, LP_BASE_CLK, SYSPLL0_CLKOUT, SYSPLL1_CLKOUT, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G2_DIV1_CTRL_OFFSET),
    [LP_BASE_CLK_GATE]        = CLK_GATE(Base clock for Gear1/2, LP_BASE_CLK_GATE, LP_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_POS, 0),
    [GEAR2_BASE_CLK]          = CLK_GATE(Base clock for LP Proc, GEAR2_BASE_CLK, LP_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_POS, 0),
    [LPS_MEM_CLK]             = CLK_GATE(Base clock for LP Sense, LPS_MEM_CLK, LP_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_POS, 0),
    [LPS_IMG_CLK]             = CLK_GATE(Derive Image related clocks, LPS_IMG_CLK, LP_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_POS, 0),
    [LPS_CORE_CLK]            = CLK_GATE(Divided clock, LPS_CORE_CLK, LPS_IMG_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_JPEG_CLK]            = CLK_GATE(Base clock for LP Sense, LPS_JPEG_CLK, LPS_IMG_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_CSI_AHB_CLK]         = CLK_GATE(Base clock for LP Sense, LPS_CSI_AHB_CLK, LPS_IMG_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_REG_CLK]             = CLK_GATE(Register BIU Clock, LPS_REG_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_IMGSENSE_CLK]        = CLK_GATE(Image Sense clock, LPS_IMGSENSE_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_AUDSENSE_CLK]        = CLK_GATE(Audio Sense clock, LPS_AUDSENSE_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_IMGIFC_CLK]          = CLK_GATE(Image interface clock, LPS_IMGIFC_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_JPEG_WRAP_CLK]       = CLK_GATE(JPEG Wrapper clock, LPS_JPEG_WRAP_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_STS_MEM_CLK]         = CLK_GATE(Register BIU Clock, LPS_STS_MEM_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_DDF0_CLK]            = CLK_GATE(Register BIU Clock, LPS_DDF0_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_DDF1_CLK]            = CLK_GATE(Register BIU Clock, LPS_DDF1_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_DDF2_CLK]            = CLK_GATE(Register BIU Clock, LPS_DDF2_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_DDF3_CLK]            = CLK_GATE(Register BIU Clock, LPS_DDF3_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_HW_VAD_CLK]          = CLK_GATE(Register BIU Clock, LPS_HW_VAD_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [LPS_IPI_CLK]             = CLK_GATE(Register BIU Clock, LPS_IPI_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [AUDIO_CLK]               = CLK_GATE(Digital Mic Clock, AUDIO_CLK, LP_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK_OFFSET, LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_POS, 0),
    [LPS_DM_CLK]              = CLK_GATE(Digital Mic Clock, LPS_DM_CLK, AUDIO_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK_OFFSET, LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [I2S_CORE_CLK]            = CLK_GATE(Digital Mic Clock, I2S_CORE_CLK, AUDIO_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK_OFFSET, LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [GEAR3_BASE_CLK]          = CLK_GATE(Gear3 Base Clock, GEAR3_BASE_CLK, SYSPLL0_CLKOUT, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_POS, 0),
    [GEAR3_AUX_CLK]           = CLK_GATE(Gear3 Aux Clock, GEAR3_AUX_CLK, SYSPLL1_CLKOUT, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_POS, 0),
    [LPS_RES_CLK]             = CLK_GATE(CSI_host wrapper clock, LPS_RES_CLK, LPS_CORE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_POS, PROPAGATE_STATUS_FLAG),
    [CFG_CLK]                 = CLK_GATE(CSI_host cfg_clk, CFG_CLK, SOC_BASE_CLK, LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_CLK_ENABLE_OFFSET, LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_POS, 0),
    /* AON Clocks */
    [AON_BASE_CLK]            = CLK_GATE_ENABLED(AON and system Base clock, AON_BASE_CLK, XTAL_PAD_CLK, 0, 0, 0),
    [AON_SLEEP_CLK]           = CLK_GATE(Always on Sleep clock, AON_SLEEP_CLK, LP_RC, AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_CONFIG_OFFSET, AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_POS, 0),
};

/*******************************************************************************
*                       	  Variables declarations
*******************************************************************************/

/**
 * \brief Arrays defining different configurations for PLL0
 *	  Contains configurations for PLL0 with divider configurations:
 *        reference divider, feedback divider,
 *        fractional value, and post dividers.
 */
clk_pll_pre_calc_config_t pll0_rates[CLK_PLL_RATES_MAX] = {
    /* in rate ,out rate, ref_div, fbdiv, frac, postdiv0, postdiv1 */
    {0, 0, 1, 1, 0, 1, 1},			/**< CLK_PLL_CFG_OFF */
    {24000000, 24000000, 1, 1, 0, 1, 1},	/**< CLK_PLL_CFG_BYPASS */
    {24000000, 100000000, 2, 100, 0, 7, 1}, 	/**< CLK_PLL_CFG_LOW */
    {24000000, 200000000, 2, 100, 0, 5, 1}, 	/**< CLK_PLL_CFG_MID */
    {24000000, 300000000, 2, 100, 0, 3, 1}, 	/**< CLK_PLL_CFG_MID_PLUS */
    {24000000, 400000000, 2, 100, 0, 2, 1}	/**< CLK_PLL_CFG_HIGH */
};

/**
 * \brief Arrays defining different configurations for PLL1
 *        Same format and purpose as pll0_rates but for PLL1.
 */
clk_pll_pre_calc_config_t pll1_rates[CLK_PLL_RATES_MAX] = {
    /* in rate , out rate , ref_div, fbdiv, frac, postdiv0, postdiv1 */
    {0, 0, 1, 1, 0, 1, 1},			/**< CLK_PLL_CFG_OFF */
    {24000000, 24000000, 1, 1, 0, 1, 1},	/**< CLK_PLL_CFG_BYPASS */
    {24000000, 100000000, 2, 100, 0, 7, 1},     /**< CLK_PLL_CFG_LOW */
    {24000000, 200000000, 2, 100, 0, 5, 1},     /**< CLK_PLL_CFG_MID */
    {24000000, 300000000, 2, 100, 0, 3, 1},     /**< CLK_PLL_CFG_MID_PLUS */
    {24000000, 400000000, 2, 100, 0, 2, 1}	/**< CLK_PLL_CFG_HIGH */
};

/**
 * \brief Main clock identifiers
 */
clk_ids_en main_clock_ids[] = {
    XTAL_PAD_CLK,
    SYSPLL0_CLKOUT,
    SYSPLL1_CLKOUT,
    CPU_CLK,
    UART0_CORE_CLK,
    UART1_CORE_CLK,
    LPP_UART_SCLK,
    GEAR2_BASE_CLK,
    GEAR3_BASE_CLK,
    AON_BASE_CLK
};

/*******************************************************************************
*                          Function Definitions
******************************************************************************/

/**
* \brief Sets the output rate of the specified PLL based on the given configuration.
* 	 Maps the PLL identifier to its corresponding clock, retrieves the clock info,
* 	 and updates its output rate accordingly.
*
* \param pll
* PLL identifier (e.g., CLK_PLL0, CLK_PLL1).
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

    decrement_ref_count_if_one(CPU_CNT_CLK);
    decrement_ref_count_if_one(USB2_REF_CLK);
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
* \brief  Controls the output voltage level according to the formula: Vout[mV] = 775 + trim * 25.
*
* \param  void
*
* \return void
*/
static void p_set_vcore_900mV(void)
{
    HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, VOUT, 0x5);

    /* Set delay */
    for (int i = 0; i < CLK_VCORE_DELAY; i++) {
        __NOP();
    }
}

/**
* \brief Configures the Read/Write Timing Control settings for four memory spaces:
*  	 1. AON_MAIN (currently not supported)
* 	 2. GEAR1
* 	 3. LPPROC
* 	 4. Global
*
* \param  void
*
* \return void
*/
static void p_rwtc_cfg_0p9(void)
{
    uint32_t update_sts = 0;

    /* Write 1 to clear the rwtc_update_done flag/bit */
    HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET, \
        LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_SET(1));

    /*
         0: Software to go through update procedure to take the new RWTC into effect
         make sure RWTC update process is not trigger
    */
    HW_REG_WRITE_MASK(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_CTRL_OFFSET,\
	(LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_MASK |                    \
	LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_MASK), 0x0);

    /* set LP_PROC ctrl0 */
    HW_REG_WRITE(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL0_OFFSET, \
	(LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) |         \
	LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) |                    \
	LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));

    /* set LP_PROC ctrl1 */
    HW_REG_WRITE(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL1_OFFSET, \
	(LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) |       \
	LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

    /* set GEAR1 ctrl0 */
    HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL0_OFFSET, \
	(LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) |           \
	LPS_GEAR1_G1_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) |                      \
	LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));

    /* set GEAR1 ctrl1 */
    HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL1_OFFSET, \
	(LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) |         \
	LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

    /* set GLOBAL ctrl0 */
    HW_REG_WRITE(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL0_OFFSET, \
	(GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) |      \
	GLOBAL_SOC_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) |                 \
	GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));

    /* set GLOBAL ctrl1 */
    HW_REG_WRITE(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL1_OFFSET, \
	(GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) |    \
	GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

    /* 0 to 1 transition in this bit triggers the RWTC update process */
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_RWTC_UPDATE_CTRL, UPDATE_RWTC, 1);

    /* polling on 'done' flag to ensure RWTC update ended */
    update_sts = HW_REG_READ(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET);
    while (!update_sts) {
        update_sts = HW_REG_READ(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET);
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
    uint32_t vcore_value;

    vcore_value = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, VOUT);

    if (vcore_value != VCORE_0P9_REG_FIELD_VAL) {
        /* Change EMA values to 0.9 via RWTC 
        (Read Write Timing control) configuration to 0.9V prior to clock increasing */
        p_rwtc_cfg_0p9();

        /* Set output level into 900mV */
        p_set_vcore_900mV();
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
* \brief  Enables/Disables/Configures clocks' default state for power optimization
*
* \return void
*/

static void clk_default_init(void)
{
    clk_info_t *p_clk;

    clk_soc_enable(BCM_CLK);                  /** BCM_CLK */
    clk_soc_enable(CPU_CNT_CLK);              /** CPU_CNT_CLK */
    clk_soc_enable(LPS_IMG_CLK);              /** LPS_IMG_CLK */

    clk_soc_disable(IPI_CLK);                 /** IPI_CLK */
    clk_soc_disable(PVT_APB_CLK);             /** PVT_APB_CLK */
    clk_soc_disable(IMG_CFG_CLK);             /** IMG_CFG_CLK */
    clk_soc_disable(IMG_APB_CLK);             /** IMG_APB_CLK */
    clk_soc_disable(SPI_MSTR_CFG_CLK);        /** SPI_MSTR_CFG_CLK */
    clk_soc_disable(SPI_SLV_CFG_CLK);         /** SPI_SLV_CFG_CLK */
    clk_soc_disable(I3C0_CFG_CLK);            /** I3C0_CFG_CLK */
    clk_soc_disable(I3C1_CFG_CLK);            /** I3C1_CFG_CLK */
    clk_soc_disable(UART0_CFG_CLK);           /** UART0_CFG_CLK */
    clk_soc_disable(UART1_CFG_CLK);           /** UART1_CFG_CLK */
    clk_soc_disable(I2C0_MSTR_CFG_CLK);       /** I2C0_MSTR_CFG_CLK */
    clk_soc_disable(I2C1_MSTR_CFG_CLK);       /** I2C1_MSTR_CFG_CLK */
    clk_soc_disable(I2C_SLV_CFG_CLK);         /** I2C_SLV_CFG_CLK */
    clk_soc_disable(SWIRE_CFG_CLK);           /** SWIRE_CFG_CLK */
    clk_soc_disable(GPIO_CFG_CLK);            /** GPIO_CFG_CLK */
    clk_soc_disable(I2S_TX0_PCLK);            /** I2S_TX0_PCLK */
    clk_soc_disable(I2S_TX1_PCLK);            /** I2S_TX1_PCLK */
    clk_soc_disable(I2S_TX2_PCLK);            /** I2S_TX2_PCLK */
    clk_soc_disable(I2S_TX3_PCLK);            /** I2S_TX3_PCLK */
    clk_soc_disable(I2S_RX0_PCLK);            /** I2S_RX0_PCLK */
    clk_soc_disable(I2S_RX1_PCLK);            /** I2S_RX1_PCLK */
    clk_soc_disable(I2S_RX2_PCLK);            /** I2S_RX2_PCLK */
    clk_soc_disable(I2S_RX3_PCLK);            /** I2S_RX3_PCLK */
    clk_soc_disable(XSPI_CFG_CLK);            /** XSPI_CFG_CLK */
    clk_soc_disable(XSPI_AXI_CLK);            /** XSPI_AXI_CLK */
    clk_soc_disable(SD0_CFG_CLK);             /** SD0_CFG_CLK */
    clk_soc_disable(SD1_CFG_CLK);             /** SD1_CFG_CLK */
    clk_soc_disable(USB2_CFG_CLK);            /** USB2_CFG_CLK */
    clk_soc_disable(LPP_M4CACHE_CLK);         /** LPP_M4CACHE_CLK */
    clk_soc_disable(LPP_M4_HCLK);             /** LPP_M4_HCLK */
    clk_soc_disable(LPP_M4_DAP_CLK);          /** LPP_M4_DAP_CLK */
    clk_soc_disable(LPP_M4_CTI_CLK);          /** LPP_M4_CTI_CLK */
    clk_soc_disable(LPP_UART_PCLK);           /** LPP_UART_PCLK */
    clk_soc_disable(IMG_RES_CLK);             /** IMG_RES_CLK */
    clk_soc_disable(IMG_DPHY_CFG_CLK);        /** IMG_DPHY_CFG_CLK */
    clk_soc_disable(IMG_DPHYRX1_TXCLKESC);    /** IMG_DPHYRX1_TXCLKESC */
    clk_soc_disable(IMG_SCAN_BYTE_CLK);       /** IMG_SCAN_BYTE_CLK */
    clk_soc_disable(LPP_UART_SCLK);           /** LPP_UART_SCLK */
    clk_soc_disable(I3C1_CORE_CLK);           /** I3C1_CORE_CLK */
    clk_soc_disable(UART0_CORE_CLK);          /** UART0_CORE_CLK */
    clk_soc_disable(UART1_CORE_CLK);          /** UART1_CORE_CLK */
    clk_soc_disable(I2C0_MSTR_CORE_CLK);      /** I2C0_MSTR_CORE_CLK */
    clk_soc_disable(I2C_SLV_CORE_CLK);        /** I2C_SLV_CORE_CLK */
    clk_soc_disable(XSPI_CORE_CLK);           /** XSPI_CORE_CLK */
    clk_soc_disable(USB2_CORE_CLK);           /** USB2_CORE_CLK */
    clk_soc_disable(GEAR3_AUX_CLK);           /** GEAR3_AUX_CLK */
    clk_soc_disable(LPS_JPEG_CLK);            /** LPS_JPEG_CLK */
    clk_soc_disable(LPS_CSI_AHB_CLK);         /** LPS_CSI_AHB_CLK */
    clk_soc_disable(LPS_IMGSENSE_CLK);        /** LPS_IMGSENSE_CLK */
    clk_soc_disable(LPS_AUDSENSE_CLK);        /** LPS_AUDSENSE_CLK */
    clk_soc_disable(LPS_IMGIFC_CLK);          /** LPS_IMGIFC_CLK */
    clk_soc_disable(LPS_JPEG_WRAP_CLK);       /** LPS_JPEG_WRAP_CLK */
    clk_soc_disable(LPS_STS_MEM_CLK);         /** LPS_STS_MEM_CLK */
    clk_soc_disable(LPS_DDF0_CLK);            /** LPS_DDF0_CLK */
    clk_soc_disable(LPS_DDF1_CLK);            /** LPS_DDF1_CLK */
    clk_soc_disable(LPS_DDF2_CLK);            /** LPS_DDF2_CLK */
    clk_soc_disable(LPS_DDF3_CLK);            /** LPS_DDF3_CLK */
    clk_soc_disable(LPS_HW_VAD_CLK);          /** LPS_HW_VAD_CLK */
    clk_soc_disable(LPS_IPI_CLK);             /** LPS_IPI_CLK */
    clk_soc_disable(LPS_RES_CLK);             /** LPS_RES_CLK */
    clk_soc_disable(CFG_CLK);                 /** CFG_CLK */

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
    clk_info_t *p_clk;
 
    p_clk = clk_get_info(SOC_BASE_CLK);
    if (p_clk->num_children > 0) {
        clk_prepare_for_init();
    }

    if (pll_config == CLK_PLL_CFG_HIGH || pll_config == CLK_PLL_CFG_MID_PLUS) {
        HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 0);
    }
    else if (pll_config == CLK_PLL_CFG_MID) {
        HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 0);
    }
    else if (pll_config == CLK_PLL_CFG_LOW) {
        HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1);
    }

    p_clk = clk_get_info(UART0_CORE_CLK);           /** UART0_CORE_CLK */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, CGL_DIV_SEL_POS,
        FIELD_WIDTH_THREE_BITS, CGL_SEL_DIV_BY_4);
    p_clk = clk_get_info(UART1_CORE_CLK);           /** UART1_CORE_CLK */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, CGL_DIV_SEL_POS,
        FIELD_WIDTH_THREE_BITS, CGL_SEL_DIV_BY_4);

    /* Set reference clocks' ref_counter to 1 */
    p_clk = clk_get_info(USB2_REF_CLK);
    p_clk->ref_count = 1;
    p_clk = clk_get_info(AON_SLEEP_CLK);
    p_clk->ref_count = 1;
 
    /* Set CPU clock reference counter to 1 - CPU clock is always on */
    p_clk = clk_get_info(CPU_CLK);
    p_clk->ref_count = 1;
 
    clk_soc_get_rate(CPU_CLK, &p_clk->rate);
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
* \brief  Sets the control clock rate for the specified I2S clock.
*
* \param  clk_id
* The identifier of the I2S clock whose rate is to be set.
*
* \param  rate
* The desired clock rate to be set.
*
* \return clock rate being set in Hz
*
*/
static uint32_t clk_i2s_ctrl_set_rate(clk_ids_en clk_id, uint32_t rate)
{
    return 0;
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

    p_clk = clk_get_info(clk_id);

    uint32_t parent_rate;
    int32_t clk_source_mux;

    int32_t frac_divider, int_divider;

    if (clk_id == LPS_DM_CLK) {
        status = clk_soc_get_rate(AUDIO_CLK, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        if (HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
            DM_DIV_ENABLE_POS, FIELD_WIDTH_SINGLE_BIT) == 1) {
            int_divider = HW_REG_READ_FIELD                      \
            (LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_DM_DIV_OFFSET, \
                DM_CLK_INT_DIVIDER, DM_CLK_INT_WIDTH);
            frac_divider = HW_REG_READ_FIELD                     \
            (LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_DM_DIV_OFFSET, \
                DM_CLK_FRAC_DIVIDER, DM_CLK_FRAC_WIDTH);

            if (frac_divider != 0 && int_divider == 0) {
                return CLK_INVALID_VALUE;
            }
            else if (frac_divider == 0 && int_divider == 0) {
                ret = parent_rate;
            }
            else {
                ret = (parent_rate / (int_divider + (frac_divider / (2 << 24))));
            }
        }
        else {
            ret = parent_rate;
        }
    }
    else if (clk_id == LPS_IPI_CLK) {
        /* Clock has a mux to set the source, read the mux value 
        from the register address to set the clock input according to it */
        clk_source_mux = HW_REG_READ_FIELD(p_clk->reg_base + LPS_GEAR1_REF_PLL_OFFSET, \
			 LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_POS, FIELD_WIDTH_SINGLE_BIT);
        if (clk_source_mux == 0) {
            p_clk->parent_id = LPS_CORE_CLK;
        }
        else {
            p_clk->parent_id = IPI_CLK;
        }

        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        ret = parent_rate;
    }
    else if (clk_id == AON_SLEEP_CLK) {
        /* Clock has a mux to set the source, read the mux value 
        from the register address to set the clock input according to it */
        clk_source_mux = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
				p_clk->position, FIELD_WIDTH_SINGLE_BIT);
        if (clk_source_mux == 0) {
            p_clk->parent_id = LP_RC;
        }
        else {
            p_clk->parent_id = CLK32K_IN;
        }

        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        ret = parent_rate;
    }
    else if (clk_id == I2S_CORE_CLK) {
        status = clk_soc_get_rate(AUDIO_CLK, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        if (HW_REG_READ_FIELD(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_AUDIO_CLK_OFFSET, \
            I2S_DIV_ENABLE_POS, FIELD_WIDTH_SINGLE_BIT) == 1) {
            int_divider = HW_REG_READ_FIELD(LPS_G1_REGS_BASE_ADDRESS + \
                 LPS_GEAR1_I2S_DIV_OFFSET, I2S_CLK_INT_DIVIDER, I2S_CLK_INT_WIDTH);
            frac_divider = HW_REG_READ_FIELD(LPS_G1_REGS_BASE_ADDRESS + \
                 LPS_GEAR1_I2S_DIV_OFFSET, I2S_CLK_FRAC_DIVIDER, I2S_CLK_FRAC_WIDTH);

            if (frac_divider != 0 && int_divider == 0) {
                return CLK_INVALID_VALUE;
            }
            else if (frac_divider == 0 && int_divider == 0) {
                ret = parent_rate;
            }
            else {
                ret = (parent_rate / (int_divider + (frac_divider / (2 << 24))));
            }
        }
        else {
            ret = parent_rate;
        }
    }
    else if (clk_id == AUDIO_CLK) {
        /* Clock has a mux to set the source, read the mux value 
        from the register address to set the clock input according to it */
        clk_source_mux = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
             AUDIO_CLK_SRC_POS, FIELD_WIDTH_THREE_BITS);

        /* Switch-case to set audio clock source based on mux value */
        switch (clk_source_mux) {
            case 0:
                p_clk->parent_id = LP_BASE_CLK;
                break;
            case 1:
                p_clk->parent_id = XTAL_PAD_CLK;
                break;
            case 2:
                p_clk->parent_id = HP_RC;
                break;
            case 3:
                p_clk->parent_id = LPS_DM_CLK;
                break;
            case 4:
                p_clk->parent_id = I2S_MSTR_BCLK;
                break;
            case 5:
                p_clk->parent_id = GEAR2_BASE_CLK;
                break;
            default:
                return CLK_INVALID_VALUE;
        }

        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        ret = parent_rate;
    }
    else {
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);

        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }

        ret = parent_rate;
    }
    return ret;
}

/**
* \brief      Retrieves the pre-divider value for a given clock ID.
*
* \param      clk_id
* 	          The ID of the clock whose pre-divider is to be fetched.
*
* \return     The pre-divider value corresponding to the selected clock source.
*             Defaults to 1 if no match is found or no specific divider is required.
*
* \details    This function looks up the clock divider array to determine if the
*             provided clock ID has an associated divider.
*             - For `LPS_IMG_CLK`, a 2-bit field is read from the hardware register,
*               allowing 4 possible divider values.
*             - For other clocks, a 1-bit field is read, allowing 2 possible states.
*             The function reads the current divider mux value and returns
*             the corresponding divider value.
*/
static int32_t get_divider_pre_clock(clk_ids_en clk_id)
{
    int i;
    int32_t divider_mux, divider = 1;

    for (i = 0; i < clock_divider_array_len; i++) {
        if (clock_divider_array[i].clk_id == clk_id) {
            if (clk_id == LPS_IMG_CLK) {
                /* Clock has a divider, read the mux value from 
                the register address to set the clock input according to it */
                divider_mux = HW_REG_READ_FIELD(clock_divider_array[i].base_addr + \
                     	      clock_divider_array[i].reg_offset,                   \
			      clock_divider_array[i].field_offset,                 \
                      	      FIELD_WIDTH_TWO_BITS);

                switch (divider_mux) {
                    case 0:
                        divider = clock_divider_array[i].divider_vals[0];
                        break;
                    case 1:
                        divider = clock_divider_array[i].divider_vals[1];
                        break;
                    case 2:
                        divider = clock_divider_array[i].divider_vals[2];
                        break;
                    case 3:
                        divider = clock_divider_array[i].divider_vals[3];
                        break;
                }
            }
            else {
                /* Clock has a divider, read the mux value from 
                the register address to set the clock input according to it */
                divider_mux = HW_REG_READ_FIELD(clock_divider_array[i].base_addr + \
                              clock_divider_array[i].reg_offset,                   \
			      clock_divider_array[i].field_offset,                 \
			      FIELD_WIDTH_SINGLE_BIT);

                if (divider_mux == 1) {
                    divider = clock_divider_array[i].divider_vals[0];
                }
            }
            break;
        }
    }

    return divider;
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
    uint32_t ctrla_bypass_address;

    p_clk = clk_get_info(clk_id);

    if (clk_id == SYSPLL0_CLKOUT) {
        ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS;
    }
    else {
        ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS_PLL1;
    }

    mux_out = HW_REG_READ_FIELD(ctrla_bypass_address, p_clk->position, \
         FIELD_WIDTH_SINGLE_BIT); /* return the external pll bypass switch */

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
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
    temp_reg &= (~(0x1));	 /**< clear the old bit */
    temp_reg |= 0x1;	 /**< set 1 to enable the clock */
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg); /**< write the new register */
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
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
    temp_reg &= (~(0x1));				       /**< clear the old bit*/
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg); /**< write the new register */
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
    /**< read the enable bit */
    is_enabled = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
	         CGL_ENABLE_POS, FIELD_WIDTH_SINGLE_BIT); 
    return is_enabled;
}

/**
* \brief      Gets the input PLL multiplexer selection for a specified Clock 
*             Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID whose PLL mux selection is to be retrieved.
*
* \return     0 if PLL0 is selected as the input source,
*             1 if PLL1 is selected as the input source.
*
* \details    This function reads the hardware register controlling the PLL input mux
*             for the specified CGL clock and returns the currently selected PLL input.
*/
static int32_t clk_cgl_get_mux(clk_ids_en clk_id)
{
    int32_t mux_out;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /**< return the enable bit */
    mux_out = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
	      CGL_PLL_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT); 

    return mux_out;
}

/**
* \brief      Sets the input PLL multiplexer for a specified Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID whose PLL mux selection is to be set.
*
* \param      clk_in
*             The mux value to select as input (e.g., CLK_PLL0 or CLK_PLL1).
*
* \return     CLK_OK on successful setting of the mux.
*
* \details    This function programs the hardware register to select the input PLL
*             source for the specified CGL clock.
*/
static clk_status_en clk_cgl_set_mux(clk_ids_en clk_id, uint8_t clk_in)
{
    uint32_t temp_reg;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
    temp_reg &= (~(0x1 << CGL_PLL_SWITCH_POS));		          /**< clear the old bit */
    temp_reg |= (((uint32_t)clk_in) & 0x1) << CGL_PLL_SWITCH_POS; /**< set clk_in to select pll */
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg);    /**<  write the new register */
    return CLK_OK;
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
    uint32_t div_switch, div3_switch, sel_val;
    int32_t out_div = 1;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /* read div3 switch value */
    div3_switch = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
		  CGL_DIV3_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT);

    if (div3_switch) {
        out_div = 3;
    }
    else {
        /* read div switch value */
        div_switch = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
		     CGL_DIV_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT);

        if (div_switch) {
            /* read sel value */
            sel_val = HW_REG_READ_FIELD(p_clk->reg_base + p_clk->reg_addr, \
		      CGL_DIV_SEL_POS, FIELD_WIDTH_THREE_BITS);

            switch (sel_val) {
                case 1:
                    out_div = 2;
                    break;
                case 2:
                    out_div = 4;
                    break;
                case 3:
                    out_div = 6;
                    break;
                case 4:
                    out_div = 8;
                    break;
                case 5:
                    out_div = 12;
                    break;
            }
        }
        else {
            /* no divider */
            out_div = 1;
        }
    }

    return out_div;
}

/**
* \brief      Writes the specified divider value and PLL mux settings to the hardware registers
* 	          for a given Clock Generation Logic (CGL) clock.
*
* \param      clk_id
*             The clock ID for which the divider and mux settings are to be configured.
*
* \param      divider
*             The desired divider value to set. Allowed values are 2, 4, 6, 8, or 12.
*
* \return     None
*
* \details    This function programs the hardware registers to configure the divider
*             and PLL mux settings of the specified CGL clock. It ensures the clock
*             divider and mux settings are updated according to the input parameters.
*/
static void clk_cgl_write_divider(clk_ids_en clk_id, int32_t divider)
{
    uint32_t temp_reg;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);
    /* set div switch to output 0 */
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
    temp_reg &= (~(0x1 << CGL_DIV_SWITCH_POS));		       /**< set div switch to 0 */
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg); /**< write the new register */
    /* set sel to divide by 2 */
    temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
    temp_reg &= (~(0x7 << CGL_DIV_SEL_POS)); 		       /**< clear sel */
    switch (divider) {
        case 2:
            temp_reg |= (0x1 << CGL_DIV_SEL_POS); /**< set sel to 1 -> divide by 2 */
            break;
        case 4:
            temp_reg |= (0x2 << CGL_DIV_SEL_POS); /**< set sel to 2 -> divide by 4 */
            break;
        case 6:
            temp_reg |= (0x3 << CGL_DIV_SEL_POS); /**< set sel to 3 -> divide by 6 */
            break;
        case 8:
            temp_reg |= (0x4 << CGL_DIV_SEL_POS); /**< set sel to 4 -> divide by 8 */
            break;
        case 12:
           temp_reg |= (0x5 << CGL_DIV_SEL_POS); /**< set sel to 5 -> divide by 12 */
           break;
    }
    /**< write the new register */
    HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg); 
    /* set div3 switch to output 0 */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, CGL_DIV3_SWITCH_POS, \
		      FIELD_WIDTH_SINGLE_BIT, 0);
    /* set div switch to output 1 */
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, \
	               CGL_DIV_SWITCH_POS, FIELD_WIDTH_SINGLE_BIT, 1);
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
    uint32_t temp_reg;
    clk_info_t *p_clk;

    p_clk = clk_get_info(clk_id);

    /** Go to REF CLK */
    HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, 0);

    switch (divider) {
        case 1:
            /** Set div switch to output 0 */
            temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
            temp_reg &= (~(0x1 << CGL_DIV_SWITCH_POS));      /** Set div switch to 0 */
            HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg);

            /** Set div3 switch to output 0 */
            temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
            temp_reg &= (~(0x1 << CGL_DIV3_SWITCH_POS));     /** Set div3 switch to 0 */
            HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg);

            /** Go back from REF CLK into PLL */
            HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, 1);
            break;

        case 3:

            /** Set div3 switch to output 1 */
            temp_reg = HW_REG_READ(p_clk->reg_base + p_clk->reg_addr);
            temp_reg &= (~(0x1 << CGL_DIV3_SWITCH_POS));     /** Clear div3 switch */
            temp_reg |= (0x1 << CGL_DIV3_SWITCH_POS);        /** Set div3 switch to 1 */
            HW_REG_WRITE(p_clk->reg_base + p_clk->reg_addr, temp_reg);

            /** Go back from REF CLK into PLL */
            HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, 1);
            break;

        default:

            /** Divider = 2 or 4 or 6 or 8 or 12 */
            clk_cgl_write_divider(clk_id, divider);
            /** Go back from REF CLK into PLL */
            HW_REG_WRITE(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, 1);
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
    int32_t pll_mux;
    uint32_t parent_rate;
    clk_status_en status;

    p_clk = clk_get_info(clk_id);
    pll_mux = clk_cgl_get_mux(clk_id); /**< Mux options - 0: PLL0 , 1: PLL1 */

    if (pll_mux == CLK_PLL0) {
        /* PLL0: get first parent's rate */
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
    }
    else {
        /* PLL1: get second parent's rate */
        status = clk_soc_get_rate(p_clk->parent_id2, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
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
    int32_t pll_mux, divider, ret;
    uint32_t parent_rate;
    clk_status_en status;

    p_clk = clk_get_info(clk_id);
    pll_mux = clk_cgl_get_mux(clk_id); /**< 0 -> PLL0, 1 -> PLL1 */

    /**< if PLL0 -> get parent rate */
    if (pll_mux == CLK_PLL0) {
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
    }
    /* if PLL1 -> get parent2 rate */
    else {
        status = clk_soc_get_rate(p_clk->parent_id2, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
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
    int32_t pll_mux, divider;
    uint32_t parent_rate;
    clk_status_en status;

    p_clk = clk_get_info(clk_id);

    pll_mux = clk_cgl_get_mux(clk_id); /**< 0 -> PLL0 , 1 -> PLL1 */

    /**< if PLL0 -> get parent rate */
    if (pll_mux == CLK_PLL0) {
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
    }
    /* if PLL1 -> get parent2 rate */
    else {
        status = clk_soc_get_rate(p_clk->parent_id2, &parent_rate);
        if (status != CLK_OK) {
            return CLK_INVALID_VALUE;
        }
    }

    /**< if desired rate is greater than parent -> can't set the new rate */
    if (rate > parent_rate) {
        return CLK_INVALID_VALUE;
    }
    /**< parent = rate */
    else if (rate == parent_rate) {
        divider = 1; 	      /**< no need to divide */
    }
    /**< parent > rate >= parent/2 */
    else if (rate >= (parent_rate / 2)) {
        divider = 2;
    }
    /**< parent/2 > rate >= parent/3 */
    else if (rate >= (parent_rate / 3)) {
        divider = 3;
    }
    /**< parent/3 > rate >= parent/4 */
    else if (rate >= (parent_rate / 4)) {
        divider = 4;
    }
    /**< parent/4 > rate >= parent/6 */
    else if (rate >= (parent_rate / 6)) {
        divider = 6; 
    }
    /**< parent/6 > rate >= parent/8 */
    else if (rate >= (parent_rate / 8)) {
        divider = 8;
    }
    /* parent/8 > rate */
    else {
        divider = 12;
    }

    clk_cgl_set_divider(clk_id, divider); /**< write the new divider value to registers */
    p_clk->rate = parent_rate / divider;  /**< calc out rate */

    return p_clk->rate;
}

/**
* \brief      Retrieves the clock divider value of a specified I2S control clock.
*
* \param      clk_id
*             The clock ID of the I2S control clock.
*
* \return     The clock divider value.
*
* \details    This function reads the relevant register field to determine the divider
*             value applied to the I2S control clock and returns the corresponding value.
*/
static int32_t clk_i2s_ctrl_get_divider(clk_ids_en clk_id)
{
    int32_t out_div;

    int32_t frac_divider, int_divider;

    frac_divider = HW_REG_READ_FIELD \
               (LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_I2S_DIV_OFFSET, \
                I2S_CLK_INT_DIVIDER, I2S_CLK_INT_WIDTH);
    int_divider = HW_REG_READ_FIELD \
              (LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_I2S_DIV_OFFSET, \
               I2S_CLK_FRAC_DIVIDER, I2S_CLK_FRAC_WIDTH);

    out_div = (int_divider + (frac_divider / (2 << 24)));
    return out_div;
}

/**
* \brief      Retrieves the effective output rate (frequency) of a specified I2S control clock.
*
* \param      clk_id
*             The clock ID of the I2S control clock.
*
* \return     Clock rate in Hz if successfully determined,
*             or CLK_INVALID_VALUE if the clock ID is invalid or rate can't be computed.
*
* \details    This function calculates the I2S control clock rate by:
*             - Determining the parent clock source (usually from PLL)
*             - Fetching the configured divider value
*             - Applying the divider to compute the effective output frequency
*/
static uint32_t clk_i2s_ctrl_get_rate(clk_ids_en clk_id)
{
    int32_t ret;
    uint32_t parent_rate;
    int32_t frac_divider, int_divider;
    clk_status_en status;

    clk_info_t *p_clk = clk_get_info(clk_id);

    status = clk_soc_get_rate(AUDIO_CLK, &parent_rate);
    if (status != CLK_OK) {
        return CLK_INVALID_VALUE;
    }

    if (HW_REG_READ_FIELD(p_clk->reg_addr, I2S_DIV_ENABLE_POS, FIELD_WIDTH_SINGLE_BIT) == 1) {
        int_divider = HW_REG_READ_FIELD(LPS_G1_REGS_BASE_ADDRESS + \
		      LPS_GEAR1_I2S_DIV_OFFSET,                    \
                      I2S_CLK_INT_DIVIDER, I2S_CLK_INT_WIDTH);
        frac_divider = HW_REG_READ_FIELD(LPS_G1_REGS_BASE_ADDRESS + \
		       LPS_GEAR1_I2S_DIV_OFFSET,                    \
                       I2S_CLK_FRAC_DIVIDER, I2S_CLK_FRAC_WIDTH);

        if (frac_divider != 0 && int_divider == 0) {
            return CLK_INVALID_VALUE;
        }
        else if (frac_divider == 0 && int_divider == 0) {
            ret = parent_rate;
        }
        else {
            ret = parent_rate / (int_divider + (frac_divider / (2 << 24)));
        }
    }
    else {
        ret = parent_rate;
    }
    return ret;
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
        is_enabled = (((HW_REG_READ(p_clk->reg_base + p_clk->reg_addr)) & \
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
    pll_mux = clk_pll_get_mux(clk_id);    /**< 0 - use pll, 1- bypass pll */

    /* if bypass pll -> get parent rate */
    if (pll_mux == BYPASS_PLL) {
        status = clk_soc_get_rate(p_clk->parent_id, &parent_rate);
        if (status != CLK_OK) {
            ret = CLK_INVALID_VALUE;
        }
        ret = parent_rate;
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
    HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, \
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
    uint8_t aon_options = 0;

    p_clk = clk_get_info(clk_id);

    if (clk_id == AON_SLEEP_CLK || clk_id == AON_BASE_CLK) {
        aon_options = 1;
    }

    if (aon_options == 0) {
        /* clear the old bit to disable the clock, write the new register */
        HW_REG_WRITE_FIELD(p_clk->reg_base + p_clk->reg_addr, \
		           p_clk->position, FIELD_WIDTH_SINGLE_BIT, 0);
    }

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
    uint32_t ctrla_bypass_address;

    /* set both muxes - pll internal mux and outside switch */
    /* internal PLL mux */
    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    temp_reg = HW_REG_READ(PLL_CLK_BASE_ADDRESS + p_clk->reg_addr);
    /**< clear the BYPASS[0] bit */
    temp_reg &= (~(0x1 << PLL_BYPASS_POS));				
    /**< set clk_in to select pll bypass mode */
    temp_reg |= ((((uint32_t)clk_in) & 0x1) << PLL_BYPASS_POS);     
    /**< write the new register */
    HW_REG_WRITE(PLL_CLK_BASE_ADDRESS + p_clk->reg_addr, temp_reg); 

    /* external mux syspll0/1_clkout */
    if (clk_id == SYSPLL0_CLKOUT) {
      ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS;
    }
    else {
      ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS_PLL1;
    }
    temp_reg = HW_REG_READ(ctrla_bypass_address);
    /**< clear System PLL Bypass switch bit */
    temp_reg &= (~(0x1 << p_clk->position));		     
    /**< set clk_in to select pll bypass mode */
    temp_reg |= ((((uint32_t)clk_in) & 0x1) << p_clk->position); 
    /**< write the new register */
    HW_REG_WRITE(ctrla_bypass_address, temp_reg);  		     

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
*         - CLK_PLL_CFG_BYPASS (24 MHz)
*         - CLK_PLL_CFG_LOW (100 MHz)
*         - CLK_PLL_CFG_MID (200 MHz)
*         - CLK_PLL_CFG_MID_PLUS (300 MHz)
*         - CLK_PLL_CFG_HIGH (400 MHz)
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
        /* Disable bypass for the specified PLL only */
        HW_REG_WRITE_MASK(CTRL_A_BYPASS_ADDRESS, 0x7F, 0x7F);
        HW_REG_WRITE_MASK(CTRL_A_BYPASS_ADDRESS_PLL1, 0x7F, 0x7F);
    }
 
    if (pll_config == CLK_PLL_CFG_BYPASS) {

        clk_pll_set_mux(SYSPLL0_CLKOUT, BYPASS_PLL);
        clk_pll_set_mux(SYSPLL1_CLKOUT, BYPASS_PLL);
 
        p_clk = clk_get_info(SYSPLL0_CLKOUT);

        if (p_clk == NULL) {
            return CLK_ERROR_PARAMETER;
        }

        p_clk->rate = BYPASS_BOOT_RATE;

        p_clk = clk_get_info(SYSPLL1_CLKOUT);

        if (p_clk == NULL) {
            return CLK_ERROR_PARAMETER;
        }

        p_clk->rate = BYPASS_BOOT_RATE;
 
    }
 
    test_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, TEST);
    strap0_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP0);
 
    if (strap0_val && test_val) {
        HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA, RESET, 0);
 
        if (pll_config == CLK_PLL_CFG_HIGH) {
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL1, 1);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G2_DIV1_CTRL, SEL, 2);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G1_DIV1, VAL, 3);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_G1L_DIV1, VAL, 0);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_UPDATE, ALL_CLK_CFG, 1);
        }
    }
 
    set_pll_rate(SYSPLL0_CLKOUT, pll_config);
    set_pll_rate(SYSPLL1_CLKOUT, pll_config);

    if (pll_config != CLK_PLL_CFG_BYPASS && pll_config != CLK_PLL_CFG_OFF) {
        if (clk_soc_is_enabled(AXI_CLK, &enable_status) != CLK_OK || 
                                                enable_status != CLK_STATUS_DISABLED) {
            clk_soc_enable(AXI_CLK);
        }
    }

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
    clk_default_init();     /* Configure the clocks to default state */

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

    /* cpu clock and ref clock are always on */
    if (clk_id == CPU_CLK || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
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

    /* CPU and reference clocks are always on */
    if (clk_id == CPU_CLK || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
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

    /* cpu clock and ref clock are always on - cannot be force-disabled */
    if (clk_id == CPU_CLK || clk_id <= SOC_BASE_CLK || IS_CLK_REF_CLK(clk_id)) {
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
    if (p_clk->p_clk_ops->set_rate) {
        if (clk_id == CPU_CLK) {
            if (rate == CPU_CLK_RATE_HIGH) {
                /* Close divider before gear3_base_clk */
                HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0);
                /* close CPU clock divider */
                HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 0);
            }
            else if (rate == CPU_CLK_RATE_MID) {
                /* Close divider before gear3_base_clk */
                HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0);
                /* enable CPU clock divider */
                HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1);
            }
            else if (rate == CPU_CLK_RATE_LOW) {
                /* enable divider before gear3_base_clk */
                HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);
                /* enable CPU clock divider */
                HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1);
            }
            else {
                return CLK_ERROR_PARAMETER;
            }
        }

        ret = p_clk->p_clk_ops->set_rate(clk_id, rate);

        if (ret == CLK_INVALID_VALUE) {
            return CLK_ERROR;
        }

        *out_rate = ret;
    }
    else if (clk_id == SYSPLL0_CLKOUT || clk_id == SYSPLL1_CLKOUT) {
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

        if (clk_id == SYSPLL0_CLKOUT) {
            status = clk_soc_set_pll_config(CLK_PLL0, pll_config);
        }
        else {
            status = clk_soc_set_pll_config(CLK_PLL1, pll_config);
        }

        if (status != CLK_OK) {
            return CLK_ERROR;
        }

        *out_rate = p_clk->rate;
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
    *out_rate /= get_divider_pre_clock(clk_id);

    if (IS_CONST_DIV_2(clk_id)) {
        *out_rate /= 2;
    }

    /* update SW value every HW read */
    p_clk->rate = *out_rate;

    return CLK_OK;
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
clk_status_en clk_soc_set_pll_config(clk_pll_en pll, clk_pll_config_en pll_config)
{
    if (pll != CLK_PLL0 && pll != CLK_PLL1) {
        return CLK_ERROR_PARAMETER;
    }

    if (pll_config < CLK_PLL_CFG_OFF || pll_config >= CLK_PLL_RATES_MAX) {
        return CLK_ERROR_PARAMETER;
    }

    uint32_t ref_div_fb_div_control;
    uint32_t ctrla_bypass_address;

    int32_t timeout_us;
    clk_ids_en clk_id;
    clk_info_t *p_clk;

    if (pll == CLK_PLL0) {
        clk_id = SYSPLL0_CLKOUT;
    }
    else if (pll == CLK_PLL1) {
        clk_id = SYSPLL1_CLKOUT;
    }
    else {
        /* Unsupported parameter */
        return CLK_ERROR_PARAMETER;
    }

    p_clk = clk_get_info(clk_id);

    if (p_clk == NULL) {
        return CLK_ERROR_PARAMETER;
    }

    if (pll_config == CLK_PLL_CFG_OFF) {
        /* Hold PLLs in reset state */
        if (clk_id == SYSPLL0_CLKOUT) {
            ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS;
        }
        else {
            ctrla_bypass_address = CTRL_A_BYPASS_ADDRESS_PLL1;
        }
        HW_REG_WRITE_MASK(ctrla_bypass_address, 0x7F, 0x7F);
        p_clk->rate = 0;
    }
    else if (pll_config == CLK_PLL_CFG_BYPASS) {
        /* Set PLL to bypass mode */
        clk_pll_set_mux(clk_id, BYPASS_PLL);
        p_clk->rate = BYPASS_BOOT_RATE;
    }
    else {
        /* Configure PLL */
        if (clk_id == SYSPLL0_CLKOUT) {
            ref_div_fb_div_control = (pll0_rates[pll_config].ref_div << CTRL_A_REFDIV_OFFSET) | \
				     (pll0_rates[pll_config].fbdiv << CTRL_A_FBDIV_OFFSET);

            /* Enable bypass */
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL0, 0);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL1, 0);

            /* Set the dividers */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS, (CTRL_A_BYPASS | CTRL_A_DACPD | \
		 	 CTRL_A_DSMPD | CTRL_A_FOUTVCOPD | ref_div_fb_div_control));

            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLD, \
			       FRAC, pll0_rates[pll_config].frac);
            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, \
			       POSTDIV0, pll0_rates[pll_config].postdiv0);
            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, \
			       POSTDIV1, pll0_rates[pll_config].postdiv1);

            /* Disable VCO PD */
            if (pll0_rates[pll_config].frac == 0) {
                HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS, (CTRL_A_BYPASS | CTRL_A_DACPD | \
			     CTRL_A_DSMPD | ref_div_fb_div_control));
            }
            else {
                HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS, CTRL_A_BYPASS | ref_div_fb_div_control);
            }

            /* Wait for PLL lock */
            timeout_us = 1000;
            while (timeout_us > 0) {
                if (HW_REG_FIELD_READ(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_PLL_STATUS, PLL0_LOCK)) {
                    break;
                }
                timeout_us--;
            }

            if (timeout_us <= 0) {
                return CLK_ERROR;
            }

            /* Enable post div */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS, (0xF << PLL_BYPASS_POS) |         \
			(0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

            /* Disable bypass */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS, (0xE << PLL_BYPASS_POS) |         \
			(0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

            /* Disable global bypass */
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL0, 1);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL0_CLK_SEL1, 1);
            p_clk->rate = pll0_rates[pll_config].output_rate;
        }
        else {
            /* Configure PLL1 */
            ref_div_fb_div_control = (pll1_rates[pll_config].ref_div << CTRL_A_REFDIV_OFFSET) | \
				     (pll1_rates[pll_config].fbdiv << CTRL_A_FBDIV_OFFSET);

            /* Enable bypass */
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL0, 0);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL1, 0);

            /* Set the dividers */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS_PLL1,           \
             		(CTRL_A_BYPASS | CTRL_A_DACPD |        \
              		CTRL_A_DSMPD | CTRL_A_FOUTVCOPD |      \
			ref_div_fb_div_control));

            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS,                \
             		      AON_MAIN_AON_MAIN_SYSPLL1_CTRLD, FRAC, \
			      pll1_rates[pll_config].frac);

            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS,                    \
			      AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV0, \
			      pll1_rates[pll_config].postdiv0);

            HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS,                    \
			      AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV1, \
			      pll1_rates[pll_config].postdiv1);

            /* Disable VCO PD */
            if (pll1_rates[pll_config].frac == 0) {
                HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS_PLL1,            \
                   	    (CTRL_A_BYPASS | CTRL_A_DACPD |         \
                            CTRL_A_DSMPD | ref_div_fb_div_control));
            }
            else {
                HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS_PLL1, (CTRL_A_BYPASS | ref_div_fb_div_control));
            }

            /* Wait for PLL lock */
            timeout_us = 1000;
            while (timeout_us > 0) {
                if (HW_REG_FIELD_READ(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_PLL_STATUS, PLL1_LOCK)) {
                    break;
                }
                timeout_us--;
            }

            if (timeout_us <= 0) {
                return CLK_ERROR;
            }

            /* Enable post div */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS_PLL1, (0xF << PLL_BYPASS_POS) |    \
			(0xE << PLL_FOUTPOSTDIVPD_POS | ref_div_fb_div_control));

            /* Disable bypass */
            HW_REG_WRITE(CTRL_A_BYPASS_ADDRESS_PLL1, (0xE << PLL_BYPASS_POS) |    \
			(0xE << PLL_FOUTPOSTDIVPD_POS) | ref_div_fb_div_control);

            /* Disable global bypass */
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL0, 1);
            HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, REF_PLL1_CLK_SEL1, 1);

            p_clk->rate = pll1_rates[pll_config].output_rate;
        }
    }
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
    clk_ids_en clk_id;
    int32_t pll_mux;
    uint32_t ref_div, fbdiv, frac, postdiv0, postdiv1, reg_value;
    int i;

    if (pll != CLK_PLL0 && pll != CLK_PLL1) {
        return CLK_ERROR_PARAMETER;
    }

    /* Null check for out_config */
    if (out_config == NULL) {
        return CLK_ERROR_PARAMETER;
    }

        /* Determine PLL ID and read corresponding bypass register */
    if (pll == CLK_PLL0) {
        clk_id = SYSPLL0_CLKOUT;
        reg_value = HW_REG_READ(CTRL_A_BYPASS_ADDRESS);
    }
    /* CLK_PLL1 */
    else if (pll == CLK_PLL1) {
        clk_id = SYSPLL1_CLKOUT;
        reg_value = HW_REG_READ(CTRL_A_BYPASS_ADDRESS_PLL1);
    }
    else {
        return CLK_ERROR_PARAMETER;
    }

    /* Get PLL MUX setting */
    pll_mux = clk_pll_get_mux(clk_id);

    /* Check if PLL is powered down */
    if ((reg_value & 0x7F) == 0x7F) {
        *out_config = CLK_PLL_CFG_OFF;
    }
    else if (pll_mux == BYPASS_PLL) {
        /* Check if PLL is in bypass mode */
        *out_config = CLK_PLL_CFG_BYPASS;
    }
    else {
        /* Need to read PLL configuration parameters */
        /* PLL0 */ 
        if (clk_id == SYSPLL0_CLKOUT) {
            /* Read the dividers for PLL0 */
            ref_div = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA, REFDIV);
            fbdiv = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLA, FBDIV);
            frac = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_SYSPLL0_CTRLD, FRAC);
            postdiv0 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, \
					AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV0);
            postdiv1 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, \
					AON_MAIN_AON_MAIN_SYSPLL0_CTRLE, POSTDIV1);
        }
        /* PLL1 */
        else {
            /* Read the dividers for PLL1 */
            ref_div = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, \
					AON_MAIN_AON_MAIN_SYSPLL1_CTRLA, REFDIV);
            fbdiv = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS,   \
				     AON_MAIN_AON_MAIN_SYSPLL1_CTRLA, FBDIV);
            frac = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS,    \
				    AON_MAIN_AON_MAIN_SYSPLL1_CTRLD, FRAC);
            postdiv0 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS,\
					AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV0);
            postdiv1 = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS,\
					AON_MAIN_AON_MAIN_SYSPLL1_CTRLE, POSTDIV1);
        }

        /* Match configuration against known values */
        if (clk_id == SYSPLL0_CLKOUT) {
            for (i = 1; i < CLK_PLL_RATES_MAX; i++) {
                if (ref_div == pll0_rates[i].ref_div &&
                        fbdiv == pll0_rates[i].fbdiv &&
                        frac == pll0_rates[i].frac &&
                        postdiv0 == pll0_rates[i].postdiv0 &&
                        postdiv1 == pll0_rates[i].postdiv1)
                {
                    *out_config = (clk_pll_config_en)i;
                    break;
                }
            }
        }
        else {
            for (i = 1; i < CLK_PLL_RATES_MAX; i++) {
                if (ref_div == pll1_rates[i].ref_div &&
                        fbdiv == pll1_rates[i].fbdiv &&
                        frac == pll1_rates[i].frac &&
                        postdiv0 == pll1_rates[i].postdiv0 &&
                        postdiv1 == pll1_rates[i].postdiv1) {
                    *out_config = (clk_pll_config_en)i;
                    break;
                }
            }
        }

        /* If no match was found */
        if (i == CLK_PLL_RATES_MAX) {
            return CLK_ERROR;
        }
    }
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
