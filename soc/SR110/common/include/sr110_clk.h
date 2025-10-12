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

#ifndef _SR110_CLK_H_
#define _SR110_CLK_H_

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
*                             Include files 
******************************************************************************/

#include <stdint.h>
#include <stddef.h>
#include "hardware_reg.h"
#include "hw_reg_macro.h"

/*****************************************************************************
*                            Generic macros
******************************************************************************/

#define FIELD_WIDTH_SINGLE_BIT     1
#define FIELD_WIDTH_TWO_BITS       2
#define FIELD_WIDTH_THREE_BITS     3
#define VCORE_0P9_REG_FIELD_VAL    0x5
#define CLK_VCORE_DELAY            100000

/*******************************************************************************
*                             Macro definitions
*******************************************************************************/

/**
 * \brief Macros defining various control and address settings 
 * 	  related to PLL configurations. These macros provide 
 * 	  control and address masks.
 */

#define CTRL_A_BYPASS_ADDRESS       (AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET)
#define CTRL_A_BYPASS_ADDRESS_PLL1  (AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET)

#define CTRL_A_REFDIV_OFFSET        AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_POS
#define CTRL_A_FBDIV_OFFSET         AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_POS

#define CTRL_A_BYPASS               AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_MASK
#define CTRL_A_DACPD                AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_MASK
#define CTRL_A_DSMPD                AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_MASK
#define CTRL_A_FOUTVCOPD            AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_MASK

#define CGL_SEL_DIV_BY_4            2

#define CLK_INVALID_VALUE           0
#define PROPAGATE_STATUS_FLAG      (1 << 0)
#define PLL_CGL_MUX_MAX_VAL         1

#define PLL_CLK_BASE_ADDRESS AON_MAIN_BASE_ADDRESS

/*******************************************************************************
*                             RWTC Variable Definitions
*******************************************************************************/

/**
 * \brief Macros defining various configurations for Read Write Timing
 * 	  Control (RWTC) and vcore adjustment
 * 	  These macros handle specific bit fields related to memory
 * 	  timing and voltage adjustments
 *        Registers: LP_PROC_CLK_RST_LPP_RWTC_CTRL0,
 * 	  LPS_GEAR1_G1_RWTC_CTRL0, GLOBAL_SOC_RWTC_CTRL0
 */

/**
 * [2:0]: EMA=011
 * [4:3]: EMAW = 01
 * [5]: EMAS=0
 * [6]: RAWL=0
 * [8:7]: RAWLM=00
 * [9]: WABL=1
 * [11:10]: WABLM=00
 */
#define UCTRL0_RF1P_HDE ((3 << 0) | (1 << 3) | (0 << 5) | (0 << 6) | \
(0 << 7) | (1 << 9) | (0 << 10))

/**
 * [1:0]:  RTSEL = 10 (EMA[1:0])
 * [3:2]: PTSEL = 10 (KEN,EMA[2])
 * [5:4]: TRB = 00
 */
#define UCTRL0_ROM ((2 << 0) | (2 << 2) | (0 << 4))

/**
 * [2:0]: EMAA=011
 * [5:3]: EMAB = 011
 * [6]: EMAS=0
 * [7]: WABL=1
 * [9:8]: WABLM=00
 * [11:10]: EMAWA=10
 * [13:12]: EMAWB=10
 */
#define UCTRL0_SRDP_HDE ((3 << 0) | (3 << 3) | (0 << 6) | (1 << 7) | \
 (0 << 8) | (2 << 10) | (2 << 12))

/**
 * [2:0]: EMA=010
 * [4:3]: EMAW = 00
 * [5]: EMAS=0
 * [6]: RAWL=1
 * [8:7]: RAWLM=01
 * [9]: WABL=1
 * [12:10]: WABLM=000
 * [13]: STOV=0
 */
#define UCTRL1_SR1P_UHDE \
((2 << 0) | (0 << 3) | (0 << 5) | (1 << 6) | (1 << 7) | (1 << 9) | (0 << 10) | (0 << 13))

/**
 * [2:0]: EMAA=011
 * [5:3]: EMAB = 011
 * [6]: EMASA=0
 * [7]: WABL=0
 * [9:8]: WABLM=00
 * [10]: STOV=0
 */
#define UCTRL1_RF2P_HD2C ((3 << 0) | (3 << 3) | (0 << 6) | (0 << 7) | (0 << 8) | (0 << 10))

/*******************************************************************************
*                        Clock Frequency Definitions
*******************************************************************************/

/** 
 * \brief Clock frequencies used to scale CPU performance levels.
 */
#define CPU_CLK_RATE_HIGH 400000000  /**< High performance CPU clock rate (400 MHz) */
#define CPU_CLK_RATE_MID  200000000  /**< Medium performance CPU clock rate (200 MHz) */
#define CPU_CLK_RATE_LOW  100000000  /**< Low performance CPU clock rate (100 MHz) */

/** 
 * \brief Clock frequencies used during boot-time configuration.
 */
#define BYPASS_BOOT_RATE  24000000 /**< Bypass mode boot clock rate (24 MHz) */

/** 
 * \brief Frequencies used to configure different PLL output levels.
 */
#define CLK_PLL_HIGH_RATE       400000000	/**< High PLL frequency (400 MHz) */
#define CLK_PLL_MID_PLUS_RATE   300000000	/**< Mid+ PLL frequency (300 MHz) */
#define CLK_PLL_MID_RATE        200000000	/**< Mid PLL frequency (200 MHz) */
#define CLK_PLL_LOW_RATE        100000000	/**< Low PLL frequency (100 MHz) */

/*******************************************************************************
*                       	   Clock IDs
*******************************************************************************/

/**
 * \brief Enumeration of available clock identifiers.
 */
typedef enum clk_ids
{
	NULL_CLK,		/* 0 */
	XTAL_PAD_CLK,		/* 1 */
	HP_RC,			/* 2 */
	LP_RC,			/* 3 */
	CLK32K_IN,		/* 4 */
	SYSPLL0_CLKOUT, 	/* 5 */
	SYSPLL1_CLKOUT, 	/* 6 */
	/* System Clocks */
	SOC_BASE_CLK, 		/* 7 */
	BCM_CLK,		/* 8 */
	AHB_CLK,		/* 9 */
	APB_CLK,		/* 10 */
	/* CPU Sub System Clocks */
	CPU_CLK,		/* 11 */
	NPU_CLK,		/* 12 */
	AXI_CLK,		/* 13 */
	CPU_CNT_CLK, /* 14 */
	DMA0_CLK,		/* 15 */
	DMA1_CLK,		/* 16 */
	/* Calib */
	CALIB_CLK, 		/* 17 */
	/* PVT */
	PVT_HS_CLK,	 	/* 18 */
	PVT_APB_CLK, 		/* 19 */
	/* image_proc Clocks */
	IPI_CLK,		/* 20 */
	IMG_CFG_CLK,		/* 21 */
	IMG_APB_CLK,		/* 22 */
	IMG_SYS_CLK,		/* 23 */
	IMG_RES_CLK,		/* 24 */
	IMG_CAM_CLK,		/* 25 */
	IMG_DPHY_CFG_CLK,	/* 26 */
	IMG_DPHYRX1_TXCLKESC,	/* 27 */
	IMG_DPHYRX2_TXCLKESC,	/* 28 */
	IMG_SCAN_BYTE_CLK,	/* 29 */
	IMG_TEST_CLK150M_GRP0,	/* 30 */
	IMG_TEST_CLK312P5M_GRP0,/* 31 */
	IMG_TEST_CLK312P5M_GRP1,/* 32 */
	IMG_TEST_CLK400M_GRP0,	/* 33 */
	/* Perif Clock */
	SPI_MSTR_CFG_CLK,	/* 34 */
	SPI_MSTR_SSI_CLK,	/* 35 */
	SPI_SLV_CFG_CLK,	/* 36 */
	SPI_SLV_SSI_CLK,	/* 37 */
	I3C0_CFG_CLK,		/* 38 */
	I3C0_CORE_CLK,		/* 39 */
	I3C1_CFG_CLK,		/* 40 */
	I3C1_CORE_CLK,		/* 41 */
	UART0_CFG_CLK,		/* 42 */
	UART0_CORE_CLK,		/* 43 */
	UART1_CFG_CLK,		/* 44 */
	UART1_CORE_CLK,		/* 45 */
	I2C0_MSTR_CFG_CLK,	/* 46 */
	I2C0_MSTR_CORE_CLK, 	/* 47 */
	I2C1_MSTR_CFG_CLK,	/* 48 */
	I2C1_MSTR_CORE_CLK, 	/* 49 */
	I2C_SLV_CFG_CLK,	/* 50 */
	I2C_SLV_CORE_CLK,	/* 51 */
	SWIRE_CFG_CLK,		/* 52 */
	GPIO_CFG_CLK,		/* 53 */
	GPIO_DB_CLK,		/* 54 */
	/* I2S */
	I2S_CFG_CLK,	 	/* 55 */
	I2S_TX0_PCLK,	 	/* 56 */
	I2S_TX1_PCLK,	 	/* 57 */
	I2S_TX2_PCLK,	 	/* 58 */
	I2S_TX3_PCLK,	 	/* 59 */
	I2S_RX0_PCLK,	 	/* 60 */
	I2S_RX1_PCLK,	 	/* 61 */
	I2S_RX2_PCLK,	 	/* 62 */
	I2S_RX3_PCLK,	 	/* 63 */
	I2S_MSTR_BCLK, 		/* 64 */
	/* XSPI */
	XSPI_CFG_CLK,	 	/* 65 */
	XSPI_CORE_CLK, 		/* 66 */
	XSPI_AXI_CLK,	 	/* 67 */
	/* SDIO 0 */
	SD0_CORE_CLK, 		/* 68 */
	SD0_AXI_CLK,		/* 69 */
	SD0_CFG_CLK,		/* 70 */
	/* SDIO 1 */
	SD1_CORE_CLK, 		/* 71 */
	SD1_AXI_CLK,		/* 72 */
	SD1_CFG_CLK,		/* 73 */
	/* USB2.0 OTG */
	USB2_CORE_CLK,		/* 74 */
	USB2_AXI_CLK,		/* 75 */
	USB2_REF_CLK,		/* 76 */
	USB2_CFG_CLK,		/* 77 */
	USB2_TEST_CLK,		/* 78 */
	PERIF_TEST_CLK480M_GRP0,/* 79 */
	PERIF_TEST_CLK480M_GRP1,/* 80 */
	PERIF_TEST_CLK480M_GRP2,/* 81 */
	PERIF_TEST_CLK100M_GRP0,/* 82 */
	PERIF_TEST_CLK100M_GRP1,/* 83 */
	PERIF_TEST_CLK100M_GRP2,/* 84 */
	PERIF_TEST_CLK100M_GRP3,/* 85 */
	PERIF_TEST_CLK100M_GRP4,/* 86 */
	/* LP PROC Clocks */
	LPP_HCLK,		/* 87 */
	LPP_MEMA_CLK,	        /* 88 */
	LPP_MEMB_CLK,		/* 89 */
	LPP_M4CACHE_CLK,	/* 90 */
	LPP_M4_HCLK,		/* 91 */
	LPP_M4_FCLK,		/* 92 */
	LPP_M4_DAP_CLK,		/* 93 */
	LPP_M4_CTI_CLK,		/* 94 */
	LPP_LX7_CLK,		/* 95 */
	LPP_LX7_PCLK,		/* 96 */
	LPP_NNMSS_CLK,		/* 97 */
	LPP_NNENG_CLK,		/* 98 */
	LPP_APB_CLK,		/* 99 */
	LPP_CFG_PCLK,		/* 100 */
	LPP_WDOG_PCLK,		/* 101 */
	LPP_TIMER1_PCLK,	/* 102 */
	LPP_TIMER2_PCLK,	/* 103 */
	LPP_TIMER1_CLK,		/* 104 */
	LPP_TIMER2_CLK,		/* 105 */
	LPP_WDOG_CLK,		/* 106 */
	LPP_GPIO_DB_CLK,	/* 107 */
	LPP_UART_PCLK,		/* 108 */
	LPP_GPIO_PCLK,		/* 109 */
	LPP_GPIO_PCLK_INT, 	/* 110 */
	LPP_UART_SCLK,		/* 111 */
	/* LP Sense Clocks */
	LP_BASE_CLK,		/* 112 */
	LP_BASE_CLK_GATE,	/* 113 */
	GEAR2_BASE_CLK,		/* 114 */
	LPS_MEM_CLK,		/* 115 */
	LPS_IMG_CLK,		/* 116 */
	LPS_CORE_CLK,		/* 117 */
	LPS_JPEG_CLK,		/* 118 */
	LPS_CSI_AHB_CLK,	/* 119 */
	LPS_REG_CLK,		/* 120 */
	LPS_IMGSENSE_CLK,	/* 121 */
	LPS_AUDSENSE_CLK,	/* 122 */
	LPS_IMGIFC_CLK,		/* 123 */
	LPS_JPEG_WRAP_CLK, 	/* 124 */
	LPS_STS_MEM_CLK,	/* 125 */
	LPS_DDF0_CLK,		/* 126 */
	LPS_DDF1_CLK,		/* 127 */
	LPS_DDF2_CLK,		/* 128 */
	LPS_DDF3_CLK,		/* 129 */
	LPS_HW_VAD_CLK,		/* 130 */
	LPS_IPI_CLK,		/* 131 */
	AUDIO_CLK,		/* 132 */
	LPS_DM_CLK,		/* 133 */
	I2S_CORE_CLK,		/* 134 */
	GEAR3_BASE_CLK,		/* 135 */
	GEAR3_AUX_CLK,		/* 136 */
	LPS_RES_CLK,		/* 137 */
	CFG_CLK,		/* 138 */
	AON_BASE_CLK,		/* 139 */
	AON_SLEEP_CLK,		/* 140 */
	MAX_CLOCKS_CLK
} clk_ids_en;

/******************************************************************************
                    Clock Register Bitfield Definitions
*******************************************************************************/

/**
 * \brief PLL control fields — platform-specific
 */
#define PLL_BYPASS_POS         AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS
#define PLL_FOUTPOSTDIVPD_POS  AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_POS

/**
 * \brief I2S divider fields
 */
#define I2S_DIV_ENABLE_POS     LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_POS
#define I2S_CLK_FRAC_DIVIDER   LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_POS
#define I2S_CLK_INT_DIVIDER    LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_POS
#define I2S_CLK_FRAC_WIDTH     LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_WIDTH
#define I2S_CLK_INT_WIDTH      LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_WIDTH

/**
 * \brief DM divider fields
 */
#define DM_DIV_ENABLE_POS     LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_POS
#define DM_CLK_FRAC_DIVIDER   LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_POS
#define DM_CLK_INT_DIVIDER    LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_POS
#define DM_CLK_FRAC_WIDTH     LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_WIDTH
#define DM_CLK_INT_WIDTH      LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_WIDTH

/**
 * \brief Audio clock source select field
 */
#define AUDIO_CLK_SRC_POS     LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_POS

/**
 * \brief CGL Control Fields — generic control bit positions
 */
#define CGL_ENABLE_POS       0	/**< 1 bit */
#define CGL_PLL_SWITCH_POS   1	/**< 1 bit */
#define CGL_DIV_SWITCH_POS   2	/**< 1 bit */
#define CGL_DIV3_SWITCH_POS  3 	/**< 1 bit */
#define CGL_DIV_SEL_POS      4	/**< 3 bits */

#define IS_CONST_DIV_2(clk_id) (clk_id == IMG_SYS_CLK)

#define IS_CLK_REF_CLK(clk_id) (                \
		(clk_id == SOC_BASE_CLK) ||     \
		(clk_id == CPU_CNT_CLK) ||      \
		(clk_id == IMG_DPHY_CFG_CLK) || \
		(clk_id == USB2_REF_CLK) ||     \
		(clk_id == AON_SLEEP_CLK) ||    \
		(clk_id == AON_BASE_CLK) ||     \
		(clk_id == LPP_HCLK) ||         \
		(clk_id == LPP_M4_FCLK))

/*******************************************************************************
*                           Enumerated Types
*******************************************************************************/

/**
 * \brief For PLL configuration levels
 */
typedef enum
{
    CLK_PLL_CFG_OFF,		/**< PLL off */
    CLK_PLL_CFG_BYPASS,		/**< PLL in bypass mode */
    CLK_PLL_CFG_LOW,		/**< PLL low frequency */
    CLK_PLL_CFG_MID,		/**< PLL mid frequency */
    CLK_PLL_CFG_MID_PLUS, 	/**< PLL mid+ frequency */
    CLK_PLL_CFG_HIGH,		/**< PLL high frequency */
    CLK_PLL_RATES_MAX		/**< Maximum PLL configuration */
} clk_pll_config_en;

/** 
 * \brief For clock status
 */
typedef enum
{
    CLK_STATUS_DISABLED,       /**< Clock is disabled */
    CLK_STATUS_ENABLED	       /**< Clock is enabled */
} clk_enable_status_en;

/**
 * \brief Clock source select
 */
typedef enum
{
    USE_PLL = 0,
    BYPASS_PLL = 1,
    XTAL = 2
} clock_source_en;

/**
 * \brief For PLL identifiers
 */
typedef enum
{
    CLK_PLL0, 	/**< PLL0 */
    CLK_PLL1	/**< PLL1 */
} clk_pll_en;

/**
 * \brief Enumeration for driver return statuses.
 */
typedef enum
{
    CLK_OK,          		  /**< Operation succeeded */
    CLK_ERROR,                    /**< Unspecified error */
    CLK_ERROR_BUSY,               /**< Driver is busy */
    CLK_ERROR_TIMEOUT,            /**< Timeout occurred */
    CLK_ERROR_UNSUPPORTED,        /**< Operation not supported */
    CLK_ERROR_PARAMETER,          /**< Parameter error */
    CLK_ERROR_INVALID_MUX,        /**< Invalid MUX*/
    CLK_ERROR_INVALID_VALUE,      /**< Invalid value */
    CLK_ERROR_CHILDREN_ENABLED    /**<Error Children enabled */
} clk_status_en;

/**
 * \brief Enum for types of clocks
 */
typedef enum clk_type
{
    OSC,
    PLL,
    GATE,
    CGL,	  
    I2S_CTRL, 
} clk_type_en;

/*******************************************************************************
*                     Platfrom specific Structures and Arrays
*******************************************************************************/
 
/**
 * \brief Structure representing a clock divider configuration.
 */
typedef struct
{
    clk_ids_en clk_id;		         /**< Clock identifier */
    uint32_t base_addr;		         /**< Base address of register */
    uint32_t reg_offset;		 /**< Offset of the register */
    uint32_t field_offset;	 	 /**< Offset of the field */
    const uint32_t *divider_vals;        /**< Pointer to array of divider values */
} clock_divider_pair_t;

/** 
 * \brief Predefined divider value arrays for different clock domains
 */
extern const uint32_t gear3_divider_vals[];
extern const uint32_t img_divider_vals[];
extern const uint32_t core_divider_vals[];

/** 
 * \brief Array and length of clock divider configurations
 */
extern const clock_divider_pair_t clock_divider_array[];
extern const size_t clock_divider_array_len;

/**
 * \brief Structure containing clock operation function pointers.
 */
typedef struct clk_ops
{
    clk_status_en (*enable)(clk_ids_en clk_id); 
    clk_status_en (*disable)(clk_ids_en clk_id);
    uint32_t (*set_rate)(clk_ids_en clk_id, uint32_t rate);
    uint32_t (*get_rate)(clk_ids_en clk_id);
    uint32_t (*get_parent_rate)(clk_ids_en clk_id);
    clk_status_en (*set_mux)(clk_ids_en clk_id, uint8_t mux_out);
    int32_t (*get_mux)(clk_ids_en clk_id);
    int32_t (*get_divider)(clk_ids_en clk_id);
    int32_t (*is_enabled)(clk_ids_en clk_id);
} clk_ops_t;

/**
 * \brief PLL config structure for pre-calculation
 */
typedef struct clk_pll_pre_calc_config
{
    uint32_t input_rate;
    uint32_t output_rate;
    uint32_t ref_div;
    uint32_t fbdiv;
    uint32_t frac;
    uint32_t postdiv0;
    uint32_t postdiv1;
} clk_pll_pre_calc_config_t;

/**
 * \brief External declarations of clk_ops per clock type 
 */
extern const clk_ops_t clk_pll_ops;
extern const clk_ops_t clk_osc_ops;
extern const clk_ops_t clk_gate_ops;
extern const clk_ops_t clk_cgl_ops;
extern const clk_ops_t clk_i2s_ctrl_ops;

/**
 * \brief Bitfield flags used with clocks
 */
typedef union
{
    uint8_t value;
    struct
    {
        uint8_t propagate_status : 1;     /**< bit 0 */
        uint8_t reserved1 : 7; 		  /**< bits 1-7 */
    };
} clk_flags_un;

/**
 * \brief Clock node metadata
 */
typedef struct
{
    clk_ids_en clk_id;
    clk_type_en clk_type;
    uint8_t parent_id;
    uint8_t parent_id2;
    uint8_t num_children;
    uint8_t ref_count;
    uint8_t child_ref_count;
    uint32_t reg_base;
    uint32_t reg_addr;
    uint8_t position;
    uint32_t rate;
    const clk_ops_t *p_clk_ops;
    clk_flags_un flags;
} clk_info_t;

/**
 * \brief Global array containing clock information structures for all supported clocks.
 */
extern clk_info_t clocks[MAX_CLOCKS_CLK];

/*******************************************************************************
*                          Register Access Macro Definitions
*******************************************************************************/

/**
 * \brief Read a 32-bit value from the specified memory-mapped register address.
 *
 * \param addr Address of the register.
 * \return The 32-bit value read from the register.
 */
#define HW_REG_READ(addr) \
	(*(volatile uint32_t *)(addr))

/**
 * \brief Write a 32-bit value to the specified memory-mapped register address.
 *
 * \param addr Address of the register.
 * \param value The 32-bit value to write.
 */
#define HW_REG_WRITE(addr, value) \
	(*(volatile uint32_t *)(addr) = (value))

/**
 * \brief  Read a field from a register given field offset and width.
 *
 * \param  reg_addr Address of the register.
 * \param  field_offset Bit offset of the field within the register.
 * \param  field_width Width of the field in bits.
 *
 * \return The extracted field value.
 */
#define HW_REG_READ_FIELD(reg_addr, field_offset, field_width) 			   \
	((HW_REG_READ(reg_addr) >> (field_offset)) & ((1U << (field_width)) - 1U))

/**
 * \brief   Write a value to a field within a register.
 *
 * \details This macro performs the following:
 * 	    - Reads the register content.
 *   	    - Clears the bits at the specified field offset.
 *    	    - Writes the new field value.
 *
 * \param   reg_addr Address of the register.
 * \param   field_offset Bit offset of the field.
 * \param   field_width Width of the field in bits.
 * \param   value The value to write into the field.
 */
#define HW_REG_WRITE_FIELD(reg_addr, field_offset, field_width, value)                        \
do {      										      \
    uint32_t __tmp_reg = HW_REG_READ(reg_addr);  					      \
    uint32_t __mask = ((field_width) >= 32) ? 0xFFFFFFFFU : ((1U << (field_width)) - 1U);     \
    __tmp_reg &= ~(__mask << (field_offset)); 					              \
    __tmp_reg |= (((value) & __mask) << (field_offset));  				      \
    HW_REG_WRITE((reg_addr), __tmp_reg); 						      \
} while (0)

/**
 * \brief   Write to a register using a bit mask.
 *
 * \details This macro:
 *          - Reads the register.
 *          - Clears the bits specified by the mask.
 *          - Sets new bits using the masked input value.
 *          - Writes back the modified register value.
 *
 * \param   reg_addr Address of the register.
 * \param   bit_mask Bit mask specifying the bits to update.
 * \param   value Value to write to the masked bits.
 */
#define HW_REG_WRITE_MASK(reg_addr, bit_mask, value)        \
do                                                          \
{                                                           \
    uint32_t temp_reg;                                  \
    /* Read the current value of the register */        \
    temp_reg = HW_REG_READ((reg_addr));                 \
    /* Clear the bits specified by the mask */          \
    temp_reg &= ~(bit_mask);                            \
    /* Set the new bits using the value masked */       \
    temp_reg |= ((value) & (bit_mask));                 \
    /* Write the modified value back to the register */ \
    HW_REG_WRITE((reg_addr), temp_reg);                 \
} while (0)

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/

/*******************************************************************************
*           Function Name: clk_soc_init_tree
****************************************************************************//**
*
* Initializes the clock tree with the specified PLL configuration.
*
* \param pll_config PLL configuration to apply. Valid values:
*                   - CLK_PLL_CFG_OFF
*                   - CLK_PLL_CFG_BYPASS
*                   - CLK_PLL_CFG_LOW
*                   - CLK_PLL_CFG_MID
*                   - CLK_PLL_CFG_MID_PLUS
*                   - CLK_PLL_CFG_HIGH
*
* \return CLK_OK if successful, otherwise CLK_ERROR_PARAMETER.
*
*******************************************************************************/
clk_status_en clk_soc_init_tree(clk_pll_config_en pll_config);

/*******************************************************************************
*           Function Name: clk_soc_enable
****************************************************************************//**
*
* Enables the specified clock.
*
* \param clk_id Clock ID to enable.
*
* \return CLK_OK if the clock was enabled successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_enable(clk_ids_en clk_id);

/*******************************************************************************
*           Function Name: clk_soc_disable
****************************************************************************//**
*
* Disables the specified clock.
* \note If any downstream clocks are enabled, this function will not disable the
*       clock. Disable downstream clocks first or use clk_force_disable().
*
* \param clk_id Clock ID to disable.
*
* \return CLK_OK if the clock was disabled successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_disable(clk_ids_en clk_id);

/*******************************************************************************
*           Function Name: clk_soc_force_disable
****************************************************************************//**
*
* Forcibly disables the specified clock regardless of downstream dependencies.
*
* \param clk_id Clock ID to forcibly disable.
*
* \return CLK_OK if the clock was forcibly disabled, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_force_disable(clk_ids_en clk_id);

/*******************************************************************************
*           Function Name: clk_soc_is_enabled
****************************************************************************//**
*
* Checks whether the specified clock is currently enabled.
*
* \param clk_id Clock ID to check.
*
* \param out_status Pointer to store the clock enable status. Returns:
*                   - CLK_STATUS_ENABLED
*                   - CLK_STATUS_DISABLED
*
* \return CLK_OK if the status was retrieved successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_is_enabled(clk_ids_en clk_id, clk_enable_status_en *out_status);

/*******************************************************************************
*           Function Name: clk_soc_get_rate
********************************************************************************
*
* Retrieves the current operating frequency of the specified clock.
*
* \param clk_id Clock ID.
*
* \param rate Pointer to store the current rate in Hz.
*
* \return CLK_OK if the rate was retrieved successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_get_rate(clk_ids_en clk_id, uint32_t *out_rate);

/*******************************************************************************
*           Function Name: clk_soc_set_rate
********************************************************************************
*
* Sets the frequency of the specified clock.
* The behavior depends on the clock type:
*
* - If clk_id is CPU_CLK, valid rates are:
*     - CPU_CLK_RATE_HIGH (400 MHz)
*     - CPU_CLK_RATE_MID (200 MHz)
*     - CPU_CLK_RATE_LOW (100 MHz)
*
* - If clk_id is SYSPLL0_CLKOUT or SYSPLL1_CLKOUT, valid configurations are:
*     - CLK_PLL_CFG_OFF (0 MHz)
*     - CLK_PLL_CFG_BYPASS (24 MHz)
*     - CLK_PLL_CFG_LOW (100 MHz)
*     - CLK_PLL_CFG_MID (200 MHz)
*     - CLK_PLL_CFG_MID_PLUS (300 MHz)
*     - CLK_PLL_CFG_HIGH (400 MHz)
*
* - For other clocks, the closest supported frequency not exceeding the requested rate
*   will be set based on divider configuration computed internally.
*
* \param clk_id Clock ID to configure.
*
* \param requested_rate Desired frequency in Hz.
*
* \param actual_rate Pointer to store the actual configured rate in Hz.
*
* \return CLK_OK if the rate was set successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_set_rate(clk_ids_en clk_id, uint32_t rate, uint32_t *out_rate);

/*******************************************************************************
*           Function Name: clk_soc_get_divider
********************************************************************************
*
* Retrieves the current divider value for the specified clock.
*
* \param clk_id Clock ID.
*
* \param divider Pointer to store the current divider value.
*
* \return CLK_OK if the divider was retrieved successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_get_divider(clk_ids_en clk_id, int32_t *out_divider);

/*******************************************************************************
*           Function Name: clk_soc_get_pll_config
********************************************************************************
*
* Retrieves the current configuration of the specified PLL.
* This is done by reading the PLL's hardware divider settings - 
* reference divider, feedback divider, fractional divider, and post-dividers
* and matching them against known PLL configuration presets.
* The function also detects if the PLL is operating in bypass mode or is powered down.
*
* \param pll Clock PLL to query.
*
* \param pll_config Pointer to store the current PLL configuration.
*
* \return CLK_OK if the configuration was retrieved successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_get_pll_config(clk_pll_en pll, clk_pll_config_en *out_config);

/*******************************************************************************
*           Function Name: clk_soc_set_pll_config
********************************************************************************
*
* Configures the specified PLL with a predefined frequency setup.
* This involves writing appropriate values to the PLL's reference divider, feedback
* divider, fractional divider, and post-dividers to achieve the target frequency.
* Special configurations like bypass and power-down modes are also supported.
*
* \param pll Clock PLL to configure. Valid values:
*            - CLK_PLL0
*            - CLK_PLL1
*
* \param pll_config PLL configuration to apply. Valid values:
*            - CLK_PLL_CFG_BYPASS
*            - CLK_PLL_CFG_LOW
*            - CLK_PLL_CFG_MID
*            - CLK_PLL_CFG_MID_PLUS
*            - CLK_PLL_CFG_HIGH
*
* \return CLK_OK if the configuration was applied successfully, otherwise error code.
*
*******************************************************************************/
clk_status_en clk_soc_set_pll_config(clk_pll_en pll, clk_pll_config_en pll_config);

/*******************************************************************************
*           Function Name: clk_soc_set_mux
********************************************************************************
*
* Sets the mux output configuration for the specified clock.
* This function configures the clock source selection (mux) for a given clock ID.
* It applies to clocks that support mux switching, such as PLL muxes or CGL clock muxes.
*
* \param clk_id Clock ID for which the mux configuration is to be set.
*
* \param mux_out Desired mux output configuration. Valid values:
*                - 0
*                - 1
*
* \return CLK_OK if the mux was set successfully,
*         CLK_ERROR_PARAMETER if invalid parameters are passed,
*         CLK_ERROR_INVALID_MUX if the clock does not support mux selection.
*
*******************************************************************************/
clk_status_en clk_soc_set_mux(clk_ids_en clk_id, uint8_t mux_out);


#ifdef __cplusplus
}
#endif

#endif /* _SR110_CLK_H_ */
