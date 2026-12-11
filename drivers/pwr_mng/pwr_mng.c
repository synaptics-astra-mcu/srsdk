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
 * @file    pwr_mng.c
 *
 * @brief   This file contains the implementation of the Power Manager driver
 *
 * @details
 */


//****************************** Include files *********************************

#include <stdint.h>

#include "dev_common.h"
#include "hal_common.h"
#include "hardware_reg.h"
#include "logger.h"
#include "crypto.h"
#include "pinmux.h"
#include "gpio.h"
#include "aon.h"
#include "pwr_mng.h"
#include "clk.h"
#include "timer.h"
#include "i2c.h"
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif
#include "board.h"

//***************************** Macro definitions ******************************

#define AON_LPSENSE_SLEEP_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_LPSENSE_SLEEP_OFFSET)
#define AON_LPSENSE_ACTIVE_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_LPSENSE_ACTIVE_OFFSET)
#define AON_LPPROC_SLEEP_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_LPPROC_SLEEP_OFFSET)
#define AON_LPPROC_ACTIVE_ADDRESS						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_LPPROC_ACTIVE_OFFSET)
#define G1_MEMORIES_RETENTION							0x155
#define G2_MEMORIES_RETENTION							0x555
#define G1_MEMORIES_ACTIVE								0x2aa
#define G2_MEMORIES_ACTIVE								0xaaa
#define G1_MEMORIES_POWER_DOWN							0x0
#define G2_MEMORIES_POWER_DOWN							0x0
#define G1_MEMORIES_LPSM0_CDM_STAT_RETENTION			0x141
#define SPI_SLV_MISO_PIN_NUM							SPI_SLV_MISO
#define SPI_SLV_CLK_PIN_NUM								SPI_SLV_CLK
#define GPIO8_PIN_NUM									GPIO8
#define CIU_VSYNC_PIN_NUM								CIU_VSYNC
#define GPIO5_PIN_NUM									GPIO5
#define SPI_SLV_CLK_PIN_NUM								SPI_SLV_CLK
#define SPI_SLV_MOSI_PIN_NUM							SPI_SLV_MOSI
#define CLKOUT0_PIN_NUM									CLKOUT0
#define IDLE_TO_CAPTURE_TIMEOUT							224 		// Less than 330 msec - 1 frame execution time
#define IMG_FRAME_CAP_TIMEOUT							(2 * 1000)	// 2 seconds
#define RWTC_0p90										900			// 0.9V
#define RWTC_0p80										800			// 0.8V
#define GPO_PULSE_WIDTH									0xf			// Pulse width in units of 32 KHz
#define PWR_MNG_DEBUG									0
#define RWTC_UPDATE_STS_ADDR							(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET)
#define RWTC_UPDATE_DONE_FIELD_POS						(LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_POS)
#define RWTC_UPDATE_DONE_FIELD_WIDTH					(LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_WIDTH)
#define RWTC_UPDATE_CTRL_ADDR							(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_CTRL_OFFSET)
#if CONFIG_IIF_SENSING
#define PWR_MNG_DEFAULT_XTAL_MODE						AON_SW_CTL_ACTIV_MODE_SW_EN
#else
#if ENABLE_G3_G1_SWITCH
#define PWR_MNG_DEFAULT_XTAL_MODE						AON_SW_CTL_ACTIV_MODE_SW_EN
#else
#define PWR_MNG_DEFAULT_XTAL_MODE						AON_SW_CTL_ACTIV_MODE_HW_SM
#endif
#endif
#define DEFAULT_XTAL_DRIVE_STRENGTH						0x4
#define PWR_MNG_WFI_EN									0x1
#define PWR_MNG_WFI_DIS									0x0
#define PWR_MNG_WFI_DEFAULT_CPU_CLK_DIV					12

/// AON I2C2 definitions
#define AON_I2CS_DEFAULT_ADDR							0x41
#define AON_I2CS_WAKE_EVENTS							(AON_I2CS_SM_WAKE_EVENT_ADDR_MATCH_MASK)
#define AON_I2CS_IDLE_EVENTS							(AON_I2CS_SM_IDLE_EVENT_NO_ADDR_MATCH_MASK | AON_I2CS_SM_IDLE_EVENT_I2C_ERR_MASK)


//*************************** RWTC Variable Definitions *****************************

//0.8 EMA
///                                    * [2:0]: EMA=011
///                                    * [4:3]: EMAW = 01
///                                    * [5]: EMAS=0
///                                    * [6]: RAWL=0
///                                    * [8:7]: RAWLM=00
///                                    * [9]: WABL=1
///                                    * [11:10]: WABLM=00
#define UCTRL0_RF1P_HDE_0p8				(4 << 0) | (0 << 3) | (0 << 5) | (0 << 6) | (0 << 7) | (1 << 9) | (1 << 10)
///                                    * [1:0]:  RTSEL = 10 (EMA[1:0])
///                                    * [3:2]: PTSEL = 10 (KEN,EMA[2])
///                                    * [5:4]: TRB = 00

#define UCTRL0_ROM_0p8					(3 << 0) | (2 << 2) | (0 << 4)
///                                    * [2:0]: EMAA=011
///                                    * [5:3]: EMAB = 011
///                                    * [6]: EMAS=0
///                                    * [7]: WABL=1
///                                    * [9:8]: WABLM=00
///                                    * [11:10]: EMAWA=10
///                                    * [13:12]: EMAWB=10

#define UCTRL0_SRDP_HDE_0p8				(4 << 0) | (4 << 3) | (0 << 6) | (1 << 7) | (3 << 8) | (2 << 10) | (2 << 12)
///                                    * [2:0]: EMA=010
///                                    * [4:3]: EMAW = 00
///                                    * [5]: EMAS=0
///                                    * [6]: RAWL=1
///                                    * [8:7]: RAWLM=01
///                                    * [9]: WABL=1
///                                    * [12:10]: WABLM=000
///                                    * [13]: STOV=0

#define UCTRL1_SR1P_UHDE_0p8			(3 << 0) | (0 << 3) | (0 << 5) | (1 << 6) | (2 << 7) | (1 << 9) | (1 << 10) | (0 << 13)
///                                    * [2:0]: EMAA=011
///                                    * [5:3]: EMAB = 011
///                                    * [6]: EMASA=0
///                                    * [7]: WABL=0
///                                    * [9:8]: WABLM=00
///                                    * [10]: STOV=0
#define UCTRL1_RF2P_HD2C_0p8			(7 << 0) | (5 << 3) | (0 << 6) | (1 << 7) | (0 << 8) | (0 << 10)

// 0.9 EMA
///                                    * [2:0]: EMA=011
///                                    * [4:3]: EMAW = 01
///                                    * [5]: EMAS=0
///                                    * [6]: RAWL=0
///                                    * [8:7]: RAWLM=00
///                                    * [9]: WABL=1
///                                    * [11:10]: WABLM=00
#define UCTRL0_RF1P_HDE_0p9				((3 << 0) | (1 << 3) | (0 << 5) | (0 << 6) | (0 << 7) | (1 << 9) | (0 << 10))
///                                    * [1:0]:  RTSEL = 10 (EMA[1:0])
///                                    * [3:2]: PTSEL = 10 (KEN,EMA[2])
///                                    * [5:4]: TRB = 00

#define UCTRL0_ROM_0p9					((2 << 0) | (2 << 2) | (0 << 4))
///                                    * [2:0]: EMAA=011
///                                    * [5:3]: EMAB = 011
///                                    * [6]: EMAS=0
///                                    * [7]: WABL=1
///                                    * [9:8]: WABLM=00
///                                    * [11:10]: EMAWA=10
///                                    * [13:12]: EMAWB=10

#define UCTRL0_SRDP_HDE_0p9				((3 << 0) | (3 << 3) | (0 << 6) | (1 << 7) | (0 << 8) | (2 << 10) | (2 << 12))
///                                    * [2:0]: EMA=010
///                                    * [4:3]: EMAW = 00
///                                    * [5]: EMAS=0
///                                    * [6]: RAWL=1
///                                    * [8:7]: RAWLM=01
///                                    * [9]: WABL=1
///                                    * [12:10]: WABLM=000
///                                    * [13]: STOV=0

#define UCTRL1_SR1P_UHDE_0p9			((2 << 0) | (0 << 3) | (0 << 5) | (1 << 6) | (1 << 7) | (1 << 9) | (0 << 10) | (0 << 13))
///                                    * [2:0]: EMAA=011
///                                    * [5:3]: EMAB = 011
///                                    * [6]: EMASA=0
///                                    * [7]: WABL=0
///                                    * [9:8]: WABLM=00
///                                    * [10]: STOV=0
#define UCTRL1_RF2P_HD2C_0p9			((3 << 0) | (3 << 3) | (0 << 6) | (0 << 7) | (0 << 8) | (0 << 10))

// WFI and timer tick defines
#define SysTick             				((SysTick_Type   *)     SysTick_BASE     ) /*!< SysTick configuration struct */
#define SYSTICK_ENABLE_BIT           		( 1UL << 0UL )
#define SYSTICK_INT_BIT              		( 1UL << 1UL )
#define SYSTICK_CLK_BIT              		( 1UL << 2UL )
#define SYSTICK_COUNT_FLAG_BIT       		( 1UL << 16UL )
#define SYSTICK_RESET_COUNT_RELOAD_VALUE	7UL				// This small reload time will reach 0 after 7 clocks upon a transition 1->0
															// will cause an immidiate TimerTick reload, Set COUNT flag, and a Tick Interrupt,

/** \brief SCL high count value required by the hardware. */
#define I2C_HIGH_COUNT                              6

/** \brief SCL low count value required by the hardware. */
#define I2C_LOW_COUNT                               8

/** \brief SDA Hold Time */
#define HOLD_COUNT                                  2
//*************************** Type definitions *****************************

/**
 * @brief 	Power manager configuration structure
 */

typedef struct lpproc_memories
{
	// LP proc memories
	uint8_t	llpm0_1_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm0_2_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm0_3_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm0_4_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm1_1_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm1_2_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpm0_1_active_state;			// Memory state in active (G1,2,3)
	uint8_t	llpm0_2_active_state;			// Memory state in active (G1,2,3)
	uint8_t	llpm0_3_active_state;			// Memory state in active (G1,2,3)
	uint8_t	llpm0_4_active_state;			// Memory state in active (G1,2,3)
	uint8_t	llpm1_1_active_state;			// Memory state in active (G1,2,3)
	uint8_t	llpm1_2_active_state;			// Memory state in active (G1,2,3)
} st_lpproc_memories;

typedef struct lpsense_memories
{
	// LP sense memories
	uint8_t	lpsm0_1_sleep_state;			// Memory state in sleep (G0)
	uint8_t	lpsm0_2_sleep_state;			// Memory state in sleep (G0)
	uint8_t	llpsm0_3_sleep_state;			// Memory state in sleep (G0)
	uint8_t	lpsm_cdm_sleep_state;			// Memory state in sleep (G0)
	uint8_t	lpsm_statistics_sleep_state;	// Memory state in sleep (G0)
	uint8_t	lpsm0_1_active_state;			// Memory state in active (G1,2,3)
	uint8_t	lpsm0_2_active_state;			// Memory state in active (G1,2,3)
	uint8_t	lpsm0_3_active_state;			// Memory state in active (G1,2,3)
	uint8_t	lpsm_cdm_active_state;			// Memory state in active (G1,2,3)
	uint8_t	lpsm_statistics_active_state;	// Memory state in active (G1,2,3)
} st_lpsense_memories;

typedef enum{
	E_LOWPOWER_STATE_IDLE,
	E_LOWPOWER_STATE_PENDING,
	E_LOWPOWER_STATE_RUNNING,
}e_pwr_mng_g3_pwr_state;

typedef struct pwr_mng_config
{
	// XTAL
	uint8_t xtal_mode;						///< XTAL mode
	uint8_t xtal_drive_strength;			///< XTAL drive strength
	// General timers
	uint32_t idle_to_capture_timeout;		///< G0 to G1 capture timeout
	//WFI
#if	CONFIG_MODULE_PWR_MNG_WFI_ENABLED
	en_pwr_mng_wfi_state 		wfi_enable;						/// WFI enabled
	uint8_t						wfi_cpu_clock_divider;			///WFI clock cpu divider
	uint32_t					global_cfg_cpu_clk_ctrl;		/// Place holder of origin system clock setting (to restore after WFI)
	uint32_t					systick_reload_value;			/// Place holder for system tick reload value
	uint8_t						wfi_clk_div_active;				/// WFI clock divider flag
	e_pwr_mng_g3_pwr_state 		g3_low_power_state;			    /// Mark we are in G3 low power, relevant only when WFI enabled
#endif

#if	0
	// AON LDO and memories
	uint8_t	aon_mem_in_sleep;				// Memory state in Sleep (G0)
	uint8_t	ana_ldo_mode;					// Analog LDO mode in power state
	uint8_t	aon_ldo_mode;					// AON LDO mode in power state
	uint8_t	ldo_aon_trim_buck_on;			// see "aon_pmu_ldo_level"
	uint8_t	vdd_aon_ldo_trim_buck_off;		// see "aon_pmu_ldo_level"
	uint8_t	vdd_ana_ldo_trim;				// Analog LDO trim value

	// LP proc memories
	st_lpproc_memories lpproc_mem;

	// LP sense memories
	st_lpsense_memories lpsense_mem;
#endif
} st_pwr_mng_config;

/* Global variables to store the original I²C timing configuration.
   These values are preserved so they can be restored after exiting WFI. */
uint32_t ss_high_count;       /* Standard-mode SCL high count */
uint32_t ss_low_count;        /* Standard-mode SCL low count */
uint32_t fs_high_count;       /* Fast-mode SCL high count */
uint32_t fs_low_count;        /* Fast-mode SCL low count */
uint32_t sda_hold_time_rx;    /* SDA RX hold time */
uint32_t sda_hold_time_tx;    /* SDA TX hold time */
//*************************** Variable definitions *****************************

/**
 * @brief 	Power manager initial configuration values
 */
st_pwr_mng_config pwr_mng_config =
{
	.xtal_mode = PWR_MNG_DEFAULT_XTAL_MODE,
	.xtal_drive_strength = DEFAULT_XTAL_DRIVE_STRENGTH,
	.idle_to_capture_timeout = IDLE_TO_CAPTURE_TIMEOUT,
#if CONFIG_MODULE_PWR_MNG_WFI_ENABLED
	.wfi_enable = PWR_MNG_WFI_EN,
	.wfi_cpu_clock_divider = PWR_MNG_WFI_DEFAULT_CPU_CLK_DIV,
	.global_cfg_cpu_clk_ctrl = 0,
	.systick_reload_value = 0,
	.wfi_clk_div_active = 0,
	.g3_low_power_state = E_LOWPOWER_STATE_IDLE,
#endif

};

//**************************** Function definitions ****************************

static void internal_exit_g3_active_low_power(void);
static void  pwr_mng_write_aon_straps();

/**
 * @brief	power manager boot up state setting
 *
 * @param	none
 *
 * @return	none
 */
static void pwr_mng_bootup_setup(void)
{
	// Check warn/cold boot
	uint32_t 			aon_por_cause;
	clk_pll_config_en	pll1_config=CLK_PLL_CFG_OFF;

	clk_get_pll_config(CLK_PLL1, &pll1_config);

	// Close PLL1
	if	(pll1_config == CLK_PLL_CFG_OFF)
		hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET), 0x7F, 0x7F);

	// Turn off DMA0
	clk_disable(DMA0_CLK);

	// Turn off DMA1
	clk_disable(DMA1_CLK);

	// Close BCM clock
	clk_disable(BCM_CLK);

	// TODO: implement I2S function to disable I2S clocks
	// Close I2S APB clocks for all RxTx channels
#if !CONFIG_MODULE_I2S_ENABLED
	clk_disable(I2S_CFG_CLK);
	clk_disable(I2S_TX0_PCLK);
	clk_disable(I2S_TX1_PCLK);
	clk_disable(I2S_TX2_PCLK);
	clk_disable(I2S_TX3_PCLK);
	clk_disable(I2S_RX0_PCLK);
	clk_disable(I2S_RX1_PCLK);
	clk_disable(I2S_RX2_PCLK);
	clk_disable(I2S_RX3_PCLK);
#endif
	clk_disable(SWIRE_CFG_CLK);

	// Disable I3C 0
	clk_disable(I3C0_CFG_CLK);
	clk_disable(I3C0_CORE_CLK);
	if	(pll1_config == CLK_PLL_CFG_OFF)
		clk_set_mux(I3C0_CORE_CLK, CLK_PLL1);

	// Disable I3C 1
	clk_disable(I3C1_CFG_CLK);
	clk_disable(I3C1_CORE_CLK);
	if	(pll1_config == CLK_PLL_CFG_OFF)
		clk_set_mux(I3C1_CORE_CLK, CLK_PLL1);

	// Shut down I3C Slave Block level Memory Control and I3C Master Block level Memory Control
	hw_reg_write_mask((GLOBAL_BASE_ADDRESS + GLOBAL_I3CS_MEM_PWR_CTRL_OFFSET), 1, 1);
	hw_reg_write_mask((GLOBAL_BASE_ADDRESS + GLOBAL_I3CM_MEM_PWR_CTRL_OFFSET), 1, 1);

#if !CONFIG_MODULE_SPI_ENABLED
    clk_disable(SPI_MSTR_CFG_CLK);
    clk_disable(SPI_MSTR_SSI_CLK);
    clk_disable(SPI_SLV_CFG_CLK);
    clk_disable(SPI_SLV_SSI_CLK);
    if (pll1_config == CLK_PLL_CFG_OFF)
    {
        clk_set_mux(SPI_MSTR_SSI_CLK, CLK_PLL1);
        clk_set_mux(SPI_SLV_SSI_CLK, CLK_PLL1);
    }
#endif

#if CONFIG_MODULE_I2C_ENABLED
    if (board_get_i2c_instance() != I2C0) {
        // I2C 0 Master
        clk_disable(I2C0_MSTR_CFG_CLK);
        clk_disable(I2C0_MSTR_CORE_CLK);
        if	(pll1_config == CLK_PLL_CFG_OFF)
            clk_set_mux(I2C0_MSTR_CORE_CLK, CLK_PLL1);
    } else if (board_get_i2c_instance() != I2C1) {
        // I2C 1 Master
        clk_disable(I2C1_MSTR_CFG_CLK);
        clk_disable(I2C1_MSTR_CORE_CLK);
        if	(pll1_config == CLK_PLL_CFG_OFF)
            clk_set_mux(I2C1_MSTR_CORE_CLK, CLK_PLL1);
    }
#endif

#if	!CONFIG_MODULE_I2C_S_ENABLED
	// I2C slave
	clk_disable(I2C_SLV_CFG_CLK);
	clk_disable(I2C_SLV_CORE_CLK);
	if	(pll1_config == CLK_PLL_CFG_OFF)
		clk_set_mux(I2C_SLV_CORE_CLK, CLK_PLL1);
#endif

	// Disable all test clocks
	clk_disable(PERIF_TEST_CLK480M_GRP0);
	clk_disable(PERIF_TEST_CLK480M_GRP1);
	clk_disable(PERIF_TEST_CLK480M_GRP2);
	clk_disable(PERIF_TEST_CLK100M_GRP0);
	clk_disable(PERIF_TEST_CLK100M_GRP1);
	clk_disable(PERIF_TEST_CLK100M_GRP2);
	clk_disable(PERIF_TEST_CLK100M_GRP3);
	clk_disable(PERIF_TEST_CLK100M_GRP4);
	clk_disable(IMG_TEST_CLK150M_GRP0);
	clk_disable(IMG_TEST_CLK312P5M_GRP0);
	clk_disable(IMG_TEST_CLK312P5M_GRP1);

	// Disable PVT clocks
	clk_disable(PVT_APB_CLK);
	clk_disable(PVT_HS_CLK);

	// Set all closed module clocks to PLL1
	if	(pll1_config == CLK_PLL_CFG_OFF)
	{
		clk_set_mux(PVT_HS_CLK,				 CLK_PLL1);
		clk_set_mux(IMG_TEST_CLK312P5M_GRP1, CLK_PLL1);
		clk_set_mux(IMG_TEST_CLK312P5M_GRP0, CLK_PLL1);
		clk_set_mux(IMG_TEST_CLK150M_GRP0,	 CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK100M_GRP4, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK100M_GRP3, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK100M_GRP2, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK100M_GRP1, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK100M_GRP0, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK480M_GRP2, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK480M_GRP1, CLK_PLL1);
		clk_set_mux(PERIF_TEST_CLK480M_GRP0, CLK_PLL1);
	}

#if !CONFIG_MODULE_UART_LP_ENABLED
	clk_disable(LPP_UART_PCLK);
	clk_disable(LPP_UART_SCLK);
	clk_set_mux(LPP_UART_SCLK, CLK_PLL1);
#endif

#if !CONFIG_MODULE_IMAGE_PROC_ENABLED
	clk_disable(IMG_RES_CLK);
	clk_set_mux(IMG_RES_CLK, CLK_PLL1);

	clk_disable(IPI_CLK);
	clk_set_mux(IPI_CLK, CLK_PLL1);
#endif


	hw_reg_write_mask((MEMMAP_LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL_OFFSET), 1, 1);
	hw_reg_write_mask((MEMMAP_LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL_OFFSET), 1, 1);
	hw_reg_write_mask((MEMMAP_LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL_OFFSET), 1, 1);
	hw_reg_write_mask((MEMMAP_LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL_OFFSET), 1, 1);

	// Set AON LDO's, this should done once after cold bootup (POR)
	// values are valid as long as AON is alive
	//************************************************************
	aon_por_get_reset_cause(&aon_por_cause);

	// Set AON LDO to 0.806v when Buck is off
	//aon_set_ldo_level(AON_LDO_TYPE_VDD_AON_BUCK_OFF, AON_LDO_LEVEL_0p806);

	// Set AON LDO to 0.722v when Buck is On
	aon_set_ldo_level(AON_LDO_TYPE_VDD_AON_BUCK_ON, AON_LDO_LEVEL_0p722);

	// Set ANA LDO trim to 0x4
	// Should be a function in AON
	// *** Note to Yaron: comment doesn't match code (register and offset), please check
	//hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_PMU_CNTL1_OFFSET), 0xF0, 0x40);

	// Set AON_LDO to 0.7LP (system recommendation)
	// aon_set_force_mode(AON_SW_CTL_BLK_ID_AON_LDO, AON_SW_CTL_ACTIV_MODE_SW_EN_LP_0p7);

	// Set AON_LDO to managed by SM (system recommendation)
	aon_set_force_mode(AON_SW_CTL_BLK_ID_AON_LDO, AON_SW_CTL_ACTIV_MODE_HW_SM);

	// the AON memory uses (or will be used) LP sense statistics parameters during G1, hence will put to retention in G0
	//aon_aonmem_set_state(AON_MEMBLK_STATE_RETENTION); - keep it active in current implementation

	// Set memories - todo: move to AON driver
	// LP Proc memory power state during Gear1 Sleep: All power down
	hw_reg_write(AON_LPPROC_SLEEP_ADDRESS,	G2_MEMORIES_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_1,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_2,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_3,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_4,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_1,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_2,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);

	// LP Proc memory power state during Gear1 Active: All active
	hw_reg_write(AON_LPPROC_ACTIVE_ADDRESS, G2_MEMORIES_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_1,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_2,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_3,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_4,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_1,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_2,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);

	// LP Sense memory power state during G1 Sleep: LPSM_0_1, LPSM_CDM and LPSM_STATISTIC in retention
	hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_LPSM0_CDM_STAT_RETENTION);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_1,		AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_RETENTION);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_2,		AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_3,		AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_CDM,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_RETENTION);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_STATS,	AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_RETENTION);

	// LP Sense memory power state during Gear1 Active: All active
	hw_reg_write(AON_LPSENSE_ACTIVE_ADDRESS, G1_MEMORIES_ACTIVE);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_1,		AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_2,		AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_3,		AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_CDM,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);
//	aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_STATS,	AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE);

#if	0
	// Set PADS I/O for AON
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_RESET_NCNTL_OFFSET), 0x1FF, 0x3A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_CIU_VSYNCCNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_GPIO9CNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_GPIO8CNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_GPIO5CNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_CIU_D3CNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_CLK32K_INCNTL_OFFSET), 0x1FF, 0x0A);
   	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_CLKOUT0CNTL_OFFSET), 0x1FF, 0x0A);
#endif
}

#if	CONFIG_MODULE_DEBUG_SLOWCLK_TIMER

int32_t	counter;
static void pwr_mng_slow_clk_timer_callback(uint32_t timer_id, timer_event timer_event)
{
	//LOG_DEBUG(LOG_MOD_TIMER, "cb timer_id=%d timer_event=%d\n", timer_id, timer_event);

	// set GPIO 2
	gpio_pin_write(GPIO_PORT0, GPIO_2, 1);
	counter ++;
	if (counter == 1000)
	{
		counter = 0;
		LOG_INFO(LOG_MOD_TIMER, "Task %s\n", __FUNCTION__);
	}
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();

	gpio_pin_write(GPIO_PORT0, GPIO_2, 0);

}

static void pwr_mng_set_slow_clk_timer(void)
{
	uint32_t timer_id = TIMER_SLOWCLK;

	// Init Slow clk timer
	timer_start_ticks(24000, pwr_mng_slow_clk_timer_callback, &timer_id, TIMER_MODE_PERIODIC);

	counter = 0;

#if 1 //DEBUG_Tick
	pinmux_set_pin_function(SPI_SLV_CLK, 0);
	// gpio_setup(2, 1, 1);    TODO: doorbell check
	//enable_GPIO(2);
#endif
}
#endif

/**
 * @brief	See full documentation in pwr_mng.h
 */
int32_t pwr_mng_trigger_enter_hibernat(void)
{
	int32_t rc = ARM_DRIVER_OK;

	// Configure M55 (gear 3) cause to go to IDLE state
	if ((rc = aon_main_sm_set_idle_events(AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
		return rc;

	// Trigger SoC event bit 0 to put M55 gear 3 in IDLE => gear 2 in IDLE => gear 1 in IDLE => Hibernation (gear 0)
	if ((rc = aon_trigger_event(AON_TRIG_NUM_1)) != ARM_DRIVER_OK)
			return rc;

	return rc;
}

#if PWR_MNG_DEBUG
/**
 * @brief	Prepare GPO for event - set the event, polarity, and pulse width of the GPO
 *
 * @param	gpo_id	- GPO ID
 * 			event	- event type to signal by GPO
 * 			pol		- GPO polarity (active high / low)
 * 			width	- pulse width in units of 32 KHz
 *
 * @return	Success/error code
 */
static int32_t pwr_mng_prepare_aon_gpo(en_aon_gpo_id gpo_id, en_aon_gpo_event event, en_hal_polarity pol, uint16_t width)
{
    int32_t rc = ARM_DRIVER_OK;
    gpio_pin_config_t pin_cfg, read_cfg;
 
    /* Configure a pin as output */
    pin_cfg.out_en        = true;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = false;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 0;
    pin_cfg.debounce      = false;
 
    if (gpo_id >= AON_GPO_ID_LAST)
        return ARM_DRIVER_ERROR_PARAMETER;
 
    // Set the pin's mux function to be AON GPO, and the pin's direction to be output
    switch (gpo_id)
    {
        case AON_GPO_ID_0:
            pinmux_set_pin_function(SPI_SLV_MISO_PIN_NUM, SPI_SLV_MISO__AON_GPO0);
            gpio_pin_set_config(GPIO_PORT0, GPIO_0, &pin_cfg);
            break;
        case AON_GPO_ID_1:
            pinmux_set_pin_function(SPI_SLV_CLK_PIN_NUM, SPI_SLV_CLK__AON_GPO1);
            gpio_pin_set_config(GPIO_PORT0, GPIO_1, &pin_cfg);
            break;
        case AON_GPO_ID_2:
            pinmux_set_pin_function(GPIO8_PIN_NUM, GPIO8__AON_GPO2);
            gpio_pin_set_config(GPIO_PORT0, GPIO_8, &pin_cfg);
            break;
        default:
            return ARM_DRIVER_ERROR;
    }
 
    if ((rc = aon_gpo_set_event(gpo_id, event)) != ARM_DRIVER_OK)
        return rc;
 
    if ((rc = aon_gpo_set_polarity(gpo_id, pol)) != ARM_DRIVER_OK)
        return rc;
 
    if ((rc = aon_gpo_set_pulse_width(gpo_id, width)) != ARM_DRIVER_OK)
        return rc;
 
    return rc;
}
#endif // PWR_MNG_DEBUG

/**
 * @brief	Prepare AON I2C slave for hibenation
 * @details	- Allow external I2C master to read LP Sense info
 * 			- Enable wake to G3 by I2C trigger0
 *
 * @param	None
 * @return	Success/error code
 */
static int32_t pwr_mng_prepare_aon_i2cs(void)
{
	int32_t rc = ARM_DRIVER_OK;
	uint16_t pin_num_i2c_pmu_scl = I2C_PMU_SCL, pin_num_i2c_pmu_sda = I2C_PMU_SDA;

	/// configure AON I2C pins
	if ((rc = pinmux_set_pin_function(pin_num_i2c_pmu_scl, I2C_PMU_SCL__I2C_PMU_SCL)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = pinmux_set_pin_function(pin_num_i2c_pmu_sda, I2C_PMU_SDA__I2C_PMU_SDA)) != ARM_DRIVER_OK)
		return rc;

	/// Init AON I2C slave module
	if ((rc = aon_i2cs_init()) != ARM_DRIVER_OK)
		return rc;

	/// set AON I2C slave's address
	if ((rc = aon_i2cs_set_own_addr(AON_I2CS_DEFAULT_ADDR)) != ARM_DRIVER_OK)
		return rc;

	/// set the allowed address ranges: 0 - AON mem, 1 - LP Sense mem or statistics memory
	if ((rc = aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_AON_MEM_BASE_ADDR, AON_I2CS_AON_MEM_BASE_ADDR + AON_I2CS_AON_MEM_SIZE - 1)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_1, AON_I2CS_LP_SENSE_MEM_BASE_ADDR, AON_I2CS_LP_SENSE_MEM_BASE_ADDR + AON_I2CS_LP_SENSE_MEM_SIZE - 1)) != ARM_DRIVER_OK)
//	if ((rc = aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_1, AON_I2CS_STATS_MEM_BASE_ADDR, AON_I2CS_STATS_MEM_BASE_ADDR + AON_I2CS_STATS_MEM_SIZE - 1)) != ARM_DRIVER_OK)
		return rc;

	/// set I2C state machine wake and idle events
	if ((rc = aon_i2cs_sm_set_wake_events(AON_I2CS_WAKE_EVENTS)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_i2cs_sm_set_idle_events(AON_I2CS_IDLE_EVENTS)) != ARM_DRIVER_OK)
		return rc;

	return ARM_DRIVER_OK;
}

/**
 * @brief	Enter hibernation using AON trigger
 *
 * @param	None
 * @return	Success/error code
 */
static int32_t pwr_mng_enter_hibernation(void)
{
	int32_t rc = ARM_DRIVER_OK;

	// Set XTAL mode according to "xtal_mode"
	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_XTAL, pwr_mng_config.xtal_mode)) != ARM_DRIVER_OK)
		return rc;

	// Set XTAL drive strength according to "xtal_drive_strength"
	if ((rc = aon_xtal_set_drive_strength(pwr_mng_config.xtal_drive_strength)) != ARM_DRIVER_OK)
		return rc;

	// Prepare to enter hibernation
	if ((rc = aon_prep_hibernat()) != ARM_DRIVER_OK)
		return rc;

	// For 3 gear system change clock to Bypass (=MCLK)
	//input to G3 = 400,  G3 BAse = 200, PLL ON, CPUdivider = 1 then CPU freq 200, (Lowest CPU freq = 200/12 = 16.67)
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1); // enable divider before gear3_base_clk


	// Step 2: Set buck and EMA to 0.8V
	pwr_mng_set_buck_volt(AON_BUCK_LEVEL_0p8);


	// Step 3: Clock switch from PLL to XTAL (24MHz)
	// input to G3 = 24,  G3 BAse = 12 , PLL ON, CPUdivider = 1 then CPU freq 12,  Lowest CPU freq = 12/12 = 1Mhz
	// hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, GROUP0);
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

	// limit in-rush current to not more than 300mA
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, OCD_CLIMIT, 0x4);

	// If Hibernation success we stop here......
	rc = pwr_mng_trigger_enter_hibernat();

	// If program reaches here means switch to hibernation failed. Restore system clock and buck volatage back to G3 value
	if (rc != ARM_DRIVER_OK) {
		// Step 1: Clock switch from XTAL back to PLL (low) (200MHz)
		pwr_mng_cmn_set_div_group(DIVIDER_GROUP1);

		// Set Buck and EMA voltage to 0.9
		pwr_mng_set_buck_volt(AON_BUCK_LEVEL_0p9);

		// Change Gear3 base clock divider back to Gear 3 (400Mhz)
		HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0); // disable divider before gear3_base_clk

		return rc;
	}
	return rc;
}


//****************************** API functions *******************************
#if CONFIG_BOARD_SR110_RDK
int32_t pwr_mng_set_aon_gpo(en_aon_gpo_id gpo_id, en_hal_polarity pol)
{
    int32_t rc = ARM_DRIVER_OK;
    gpio_pin_config_t pin_cfg, read_cfg;
 
    /* Configure a pin as output */
    pin_cfg.out_en        = true;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = false;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 0;
    pin_cfg.debounce      = false;
 
    if (gpo_id >= AON_GPO_ID_LAST)
        return ARM_DRIVER_ERROR_PARAMETER;
 
    // Set the pin's mux function to be AON GPO, and the pin's direction to be output
    switch (gpo_id)
    {
        case AON_GPO_ID_0:
            pinmux_set_pin_function(SPI_SLV_MISO_PIN_NUM, SPI_SLV_MISO__AON_GPO0);
            gpio_pin_set_config(GPIO_PORT0, GPIO_0, &pin_cfg);
            break;
        case AON_GPO_ID_1:
            pinmux_set_pin_function(SPI_SLV_CLK_PIN_NUM, SPI_SLV_CLK__AON_GPO1);
            gpio_pin_set_config(GPIO_PORT0, GPIO_2, &pin_cfg);
            break;
        case AON_GPO_ID_2:
            pinmux_set_pin_function(GPIO8_PIN_NUM, GPIO8__AON_GPO2);
            gpio_pin_set_config(GPIO_PORT0, GPIO_8, &pin_cfg);
            break;
        default:
            return ARM_DRIVER_ERROR;
    }
    if ((rc = aon_gpo_set_polarity(gpo_id, pol)) != ARM_DRIVER_OK)
        return rc;
 
    return rc;
}
#endif

/**
 * @brief	Initialize the Power Manager driver
 * @see		See documentation in pwr_mng.h for more details
 */
INIT_CODE int32_t pwr_mng_init(void)
{
	int32_t rc = ARM_DRIVER_OK;
	int32_t wake_causes_mask;

	// Power management boot startup
	pwr_mng_bootup_setup();

	// Disable timer 1
	if ((rc = aon_timer_disable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK)
		return rc;

	// Check interrupt source and close appropriate timer
	wake_causes_mask = pwr_mng_get_g3_wake_causes();

	// if wake caused by timer 2, disable timer 2
	if (wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)
		if ((rc = aon_timer_disable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK)
				return rc;

	// if wake caused by timer 3, disable timer 3
	if (wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_TIMER3_MASK)
		if ((rc = aon_timer_disable(AON_TIMER_ID_3_CD)) != ARM_DRIVER_OK)
				return rc;

#if	CONFIG_MODULE_DEBUG_SLOWCLK_TIMER
	// Set SLOW clock timer
	pwr_mng_set_slow_clk_timer();
#endif

	i2c_s_get_standard_speed_high_low_count(I2C2, &ss_low_count, &ss_high_count);
	i2c_s_get_fast_speed_high_low_count(I2C2, &fs_low_count, &fs_high_count);
	i2c_s_get_sda_hold_config(I2C2, &sda_hold_time_rx, &sda_hold_time_tx);
#if CONFIG_BOARD_SR110_RDK
	if ((rc = pwr_mng_set_aon_gpo(AON_GPO_ID_1, HAL_POLARITY_ACTIVE_HIGH)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC,"pwr_mng_set_aon_gpo failed \n");
        return rc;
    } else {
        LOG_DEBUG(LOG_MOD_GENERIC,"pwr_mng_set_aon_gpo success \n");
    }
#endif
	pwr_mng_write_aon_straps();

	if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK)
		return rc;

	// Set both bit 24 and 25 to 1
	hw_reg_write_field(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_POR_CNTL_OFFSET, 24, 2, 3);

	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_HPRC, AON_SW_CTL_ACTIV_MODE_HW_SM)) != ARM_DRIVER_OK)
		return rc;

	// Main_Mask_wake triggers gear3 to active
	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR3_SM, AON_SW_CTL_ACTIV_MODE_HW_SM)) != ARM_DRIVER_OK)
		return rc;

	// Set XTAL mode according to "xtal_mode"
	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_XTAL, pwr_mng_config.xtal_mode)) != ARM_DRIVER_OK)
		return rc;

	// Set XTAL drive strength according to "xtal_drive_strength"
	if ((rc = aon_xtal_set_drive_strength(pwr_mng_config.xtal_drive_strength)) != ARM_DRIVER_OK)
		return rc;

	// limit in-rush current to not more than 300mA
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, OCD_CLIMIT, 0x4);

	return ARM_DRIVER_OK;
}

/**
 * 1: Engineering Part
 * 0: Production Part
 * We always force straps for next boot as we didnt see reason why not to
 *
 * Temporary we also ACTIVATE the OTP here until SPK will do it
 *
*/
static void  pwr_mng_write_aon_straps()
{
	uint8_t strap0 = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP0);
	uint8_t strap1 = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP1);
	uint8_t test = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, TEST);

	// Take straps from AON register when booting from hibernation
	aon_set_straps(strap0, strap1, test);
}

/**
 * @brief	Gear3 to Gear0 transition preparation and execution - wake up by timer to gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_wake_by_timer(uint8_t timer_instance, uint32_t timer_duration)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPOs
	// Prepare GPO's with Timer and G3 active triggers
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_0, AON_GPO_EVENT_TIMER2, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO1_EVENT_G3_ACTIVE, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// this use case we can shut down memories because we do not wake up to LPsense
	hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_POWER_DOWN);

	pwr_mng_write_aon_straps();

	// Configure AON I2C slave
	if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK)
		return rc;

	// Setup timer event
	pwr_mng_set_g3_timer_wake_events(timer_instance, timer_duration);

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	return rc;
}

/**
 * @brief	Gear3 to Gear0 transition preparation and execution - wakeup by gpio
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPOs
	// Prepare GPO with G3 active trigger
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO1_EVENT_G3_ACTIVE, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// set GPI event according to GPI number and polarity (total 8 options)
	if ((rc = pwr_mng_set_g3_gpi_wake_events(gpi_number, gpi_polarity)) != ARM_DRIVER_OK)
		return rc;

	// this use case we can shut down memories because we do not wake up to LPsense
	hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_POWER_DOWN);

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	return rc;
}

/**
 * @brief	Gear3 to Gear0 transition preparation and execution - wake up by AON I2C to gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_wake_by_i2c(void)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPOs
	// Prepare GPO's with Timer and G3 active triggers
//	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_0, AON_GPO_EVENT_TIMER2, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
//		return rc;
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO1_EVENT_G3_ACTIVE, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_2, AON_GPO2_EVENT_I2C_SM_WAKE, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// this use case we can shut down memories because we do not wake up to LPsense
	hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_POWER_DOWN);

	pwr_mng_write_aon_straps();

	// Configure AON I2C slave
	if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK)
		return rc;

	// Configure Main SM to wake up by AON I2C trigger1
	// From external I2C master write to register address 0xFA000 the value 0x1
	if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK)) != ARM_DRIVER_OK)
		return rc;

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	return rc;
}

/**
 * @brief	Gear3 to Gear0 to Gear1 transition preparation and execution - wait for CDM trigger to switch to Gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_g1_wake_by_cdm(void)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPO
	// Prepare GPOs
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO_EVENT_IMG_FRM_END, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_2, AON_GPO2_EVENT_IMGCAP_SM_IDLE_N, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// First Timer - duration of IDLE TO CAPTURE, start only on idle
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, pwr_mng_config.idle_to_capture_timeout)) != ARM_DRIVER_OK)
		return rc;

	// wake up image capture SM by AON trigger1 using I2C master - write 0x1 to address 0xFA000 - not working!!
//	if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK)) != ARM_DRIVER_OK)
//		return rc;

	// wake up image capture SM by timer1
	if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK)
		return rc;

	//  Configure IDLE Image Capture event with Image Frame End event sent by LP Sense (8 - Image Frame End) + (10 - Gear1 timeout error)
	if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK)) != ARM_DRIVER_OK)
		return rc;

	// Set event to trigger state machine to active (G3)
	if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_CDM_EVENT_MASK | AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK)) != ARM_DRIVER_OK)
		return rc;

	// todo: move to lp_sense driver
	// 0: divider settings group0
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

	un_aon_analdo_sm_config cfg =
	{
		.part.gear1_mode = 3,
		.part.ignore_done = 1
	};
	if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK)
		return rc;

	// Timeout for image frame capture - go back to gear 1
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK)
		return rc;

	// Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
	if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK)
		return rc;

	// Must enable timer just before hibernation as G1 / FSM start running
	// Gear1 Sleep Watchdog - restart when Image Capture SM is active, count when Image Capture SM is Idle
	if ((rc = aon_timer_set_mode(AON_TIMER_ID_1_CD_WD, AON_TIMER_ID_1_MODE_WATCHDOG)) != ARM_DRIVER_OK)
		return rc;

	pwr_mng_write_aon_straps();

	// Configure AON I2C slave
	if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK)
		return rc;

	// Keep camera clock - for cameras that do not have internal PLL to generate the clock after lock
	// also sovle a problem when hiberanting and camera is not ready yet / locked
	pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

	// Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
	// LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
	// Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
	// This bit be should not be modified by Programmer since when switching from G1 to G3, registers are not set to default values
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

	// After timer enable, it starts running - important to do it as close to hibernation trigger as possible
	if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK)
		return rc;

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	// reach here only in case of error
	return rc;
}

/**
 * @brief	Gear3 to Gear0 to Gear1 transition preparation and execution - wait for gpio event to switch to Gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_g1_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity, uint32_t g1_timeout, uint32_t g0_timeout)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPO
	// Prepare GPOs
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO_EVENT_IMG_FRM_END, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_2, AON_GPO2_EVENT_IMGCAP_SM_IDLE_N, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// this use case we can shut down memories because LPsense is not really working
	hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_POWER_DOWN);


	// set GPI event according to GPI number and polarity (total 8 options)
	if ((rc = pwr_mng_set_g3_gpi_wake_events(gpi_number, gpi_polarity)) != ARM_DRIVER_OK)
		return rc;

	// ***  Set Idle event to G1 ****
	// Timeout for image frame capture - go back to gear 1
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, g1_timeout)) != ARM_DRIVER_OK)
		return rc;

	//  Configure IDLE Image Capture event with 10 Gear1 timeout error (10)
	if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK)) != ARM_DRIVER_OK)
		return rc;

	// Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
	if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
		return rc;


	// *** Set wake up event to Gear 1 ***
	// First Timer - duration of IDLE TO CAPTURE, start only on idle
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, g0_timeout)) != ARM_DRIVER_OK)
		return rc;

	// Must enable timer just before hibernation as G1 / FSM start running
	// Gear1 Sleep Watchdog - restart when Image Capture SM is active, count when Image Capture SM is Idle
	if ((rc = aon_timer_set_mode(AON_TIMER_ID_1_CD_WD, AON_TIMER_ID_1_MODE_WATCHDOG)) != ARM_DRIVER_OK)
		return rc;

	// wake up image capture SM by timer1
	if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK)
		return rc;

	// After timer enable, it starts running - important to do it as close to hibernation trigger as possible
	if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK)
		return rc;

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	return rc;
}

/**
 * @brief   Gear3 to Gear0 to Gear1 transition preparation and execution - wait for timer trigger to switch to Gear3
 * @see     See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_g1_wake_by_timer(uint32_t g1_time_sec)
{
    int32_t rc = ARM_DRIVER_OK;
#if ENABLE_G1_G0_SWITCH
	//Reset the Frame Id counter
    if ((rc = aon_timer_disable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_disable failed for AON_TIMER_ID_FRM_COUNTER \n");
        return rc;
    }

    //Retain memory during G1-G0 switch
    hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_RETENTION);
#endif
    // First Timer - duration of IDLE TO CAPTURE, start only on idle
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, pwr_mng_config.idle_to_capture_timeout)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_set_timeout failed for AON_TIMER_ID_1_CD_WD\n");
        return rc;
    }

    // Second Timer - duration of CAPTURE TO MAIN, start only on idle
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_2_CD, g1_time_sec * 1000)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_set_timeout failed for AON_TIMER_ID_2_CD\n");
        return rc;
    }

    // wake up image capture SM by timer1
    if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_imgcap_sm_set_wake_events failed \n");
        return rc;
    }

    //idle image capture SM by soc trigger
#if ENABLE_G1_G0_SWITCH
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK | AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
        return rc;
#else
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
        return rc;
#endif

    // Set event to trigger state machine to active (G3)
#if ENABLE_G1_G0_SWITCH
    if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK | AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_main_sm_set_wake_events failed\n");
        return rc;
    }
#else
    if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK/*| AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK*/)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_main_sm_set_wake_events failed\n");
        return rc;
    }
#endif

    // todo: move to lp_sense driver
    // 0: divider settings group0
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);
    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };
    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }

    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }
    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }
    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }

    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }
#if ENABLE_G1_G0_SWITCH
    // Timeout for image frame capture - go back to gear 1
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK)
        return rc;

    // Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
    if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
        return rc;

    //Enable frame id counter to track the imgcap sm wake events
    if ((rc = aon_timer_enable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK)
        return rc;
#endif
    // Must enable timer just before hibernation as G1 / FSM start running
    // Gear1 Sleep Watchdog - restart when Image Capture SM is active, count when Image Capture SM is Idle
    if ((rc = aon_timer_set_mode(AON_TIMER_ID_1_CD_WD, AON_TIMER_ID_1_MODE_WATCHDOG)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_set_mode for AON_TIMER_ID_1_CD_WD failed \n");
        return rc;
    }

    pwr_mng_write_aon_straps();

    // Configure AON I2C slave
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    // Keep camera clock - for cameras that do not have internal PLL to generate the clock after lock
    // also sovle a problem when hiberanting and camera is not ready yet / locked
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    // Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
    // LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
    // Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
    // This bit be should not be modified by Programmer since when switching from G1 to G3, registers are not set to default values
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    // After timer enable, it starts running - important to do it as close to hibernation trigger as possible
    if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_1_CD_WD failed \n");
        return rc;
    }

    // After timer enable, it starts running - important to do it as close to hibernation trigger as possible
    if ((rc = aon_timer_enable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_2_CD failed \n");
        return rc;
    }

    // Enter hibernation, no return from here !,
    // function returns only in case of error
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }

    // reach here only in case of error
    return rc;
}

/**
 * @brief	Gear3 to Gear1 transition preparation and execution - wake up by timer to gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g1_wake_by_timer(uint32_t g1_time_sec)
{
    int32_t rc = ARM_DRIVER_OK;

    aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR1_SM, AON_SW_CTL_ACTIV_MODE_SW_EN);

    /* Timer - Main wakeup time */
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_2_CD, g1_time_sec * 1000)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_set_timeout failed for AON_TIMER_ID_2_CD\n");
        return rc;
    }
    /* Set event to trigger state machine to active (G3) */
    if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_main_sm_set_wake_events failed\n");
        return rc;
    }

    /* todo: move to lp_sense driver
       0: divider settings group0 */
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };

    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }
    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }
    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }
    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }
#if !CONFIG_SENSOR_TYPE_PARALLEL
    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }
#endif

    pwr_mng_write_aon_straps();

    /* Configure AON I2C slave */
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    /* Keep camera clock - for cameras that do not have internal PLL to generate the clock
       after lock also sovle a problem when hiberanting and camera is not ready yet / locked */
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    /* Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
       LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
       Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.
       GEAR3_CLK_SEL=1 This bit be should not be modified by Programmer since when
       switching from G1 to G3, registers are not set to default values */
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    /* After timer enable, it starts running - important to do it as close to hibernation
       trigger as possible */
    if ((rc = aon_timer_enable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_2_CD failed \n");
        return rc;
    }

    /* Enter hibernation, no return from here !,
       function returns only in case of error */
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }

    /* Reach here only in case of error */
    return rc;
}

/**
 * @brief   Gear3 to Gear1 transition preparation and execution
 *          wait for gpio event to switch from Gear1 to Gear3
 * @see     See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g1_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity)
{
    int32_t rc = ARM_DRIVER_OK;

    aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR1_SM, AON_SW_CTL_ACTIV_MODE_SW_EN);

    /* Set event to trigger state machine to active (G3)
       Set GPI event according to GPI number and polarity (total 8 options) */
    if ((rc = pwr_mng_set_g3_gpi_wake_events(gpi_number, gpi_polarity)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_set_g3_gpi_wake_events failed \n");
        return rc;
    }

    /* todo: move to lp_sense driver
       0: divider settings group0 */
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };

    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }
    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }
    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }
    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }

    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }

    pwr_mng_write_aon_straps();

    /* Configure AON I2C slave */
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    /* Keep camera clock - for cameras that do not have internal PLL to generate the
       clock after lock also sovle a problem when hiberanting and camera
       is not ready yet / locked */
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    /* Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
       LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
       Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.
       GEAR3_CLK_SEL=1 This bit be should not be modified by Programmer
       since when switching from G1 to G3, registers are not set to default values */
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    /* After timer enable, it starts running - important to do it as close to hibernation
       trigger as possible */
    if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_2_CD failed \n");
        return rc;
    }

    /* Enter hibernation, no return from here !,
       function returns only in case of error */
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }

    /* Reach here only in case of error */
    return rc;
}

int32_t pwr_mng_g3_wake_by_timer_g0_g1_wake_by_gpio(uint32_t g1_time_sec, uint32_t gpi_number, uint32_t gpi_polarity)
{
 int32_t rc = ARM_DRIVER_OK;

#if ENABLE_G1_G0_SWITCH
	//Reset the Frame Id counter
    if ((rc = aon_timer_disable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_disable failed for AON_TIMER_ID_FRM_COUNTER \n");
        return rc;
    }

    //Retain memory during G1-G0 switch
    hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_RETENTION);
#endif

    // Timer - Main wakeup time
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_2_CD, g1_time_sec * 1000)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_set_timeout failed for AON_TIMER_ID_2_CD\n");
        return rc;
    }

#if ENABLE_G1_G0_SWITCH
	//idle image capture SM by soc trigger/g1 timeout/frame end event
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK | AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
        return rc;
#else
	//idle image capture SM by soc trigger
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
        return rc;
#endif

    // Set event to trigger state machine to active (G3)
#if ENABLE_G1_G0_SWITCH
    if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_main_sm_set_wake_events failed\n");
        return rc;
    }
#else
    if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_main_sm_set_wake_events failed\n");
        return rc;
    }
#endif

	 // set GPI event according to GPI number and polarity (total 8 options)
	 // Set G1 wake reason as gpio event
    if ((rc = pwr_mng_set_g1_gpi_wake_events(gpi_number, gpi_polarity)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_set_g1_gpi_wake_events failed \n");
        return rc;
    }

    // todo: move to lp_sense driver
    // 0: divider settings group0
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };
    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }

    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }
    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }
    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }

    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }

#if ENABLE_G1_G0_SWITCH
    // Timeout for image frame capture - go back to gear 1
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK)
        return rc;

    // Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
    if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
        return rc;

    //Enable frame id counter to track the imgcap sm wake events
    if ((rc = aon_timer_enable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK)
        return rc;
#endif

    pwr_mng_write_aon_straps();

    // Configure AON I2C slave
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    // Keep camera clock - for cameras that do not have internal PLL to generate the clock after lock
    // also sovle a problem when hiberanting and camera is not ready yet / locked
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    // Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
    // LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
    // Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
    // This bit be should not be modified by Programmer since when switching from G1 to G3, registers are not set to default values
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    // After timer enable, it starts running - important to do it as close to hibernation trigger as possible
    if ((rc = aon_timer_enable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_2_CD failed \n");
        return rc;
    }

    // Enter hibernation, no return from here !,
    // function returns only in case of error
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }

    // reach here only in case of error
    return rc;
}

/**
 * @brief   Gear3 to Gear0 to Gear1 transition preparation and execution
 *          wait for gpio event to switch from Gear1 to Gear3
 * @see     See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_wake_by_gpio_g0_g1_wake_by_gpio(uint32_t g3_gpi_number,
        uint32_t g3_gpi_polarity, uint32_t g1_gpi_number, uint32_t g1_gpi_polarity)
{
    int32_t rc = ARM_DRIVER_OK;

#if ENABLE_G1_G0_SWITCH
    /* Reset the Frame Id counter */
    if ((rc = aon_timer_disable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_disable failed for AON_TIMER_ID_FRM_COUNTER \n");
        return rc;
    }

    /* Retain memory during G1-G0 switch */
    hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_RETENTION);
#endif

#if ENABLE_G1_G0_SWITCH
    /* idle image capture SM by soc trigger/g1 timeout/frame end event */
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK |
        AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK |
        AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK) {
        return rc;
    }
#else
    /* idle image capture SM by soc trigger */
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK))
        != ARM_DRIVER_OK) {
        return rc;
    }
#endif

    /* Set event to trigger state machine to active (G3) */
    /* set GPI event according to GPI number and polarity (total 8 options) */
    if ((rc = pwr_mng_set_g3_gpi_wake_events(g3_gpi_number, g3_gpi_polarity)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_set_g3_gpi_wake_events failed \n");
        return rc;
    }

    /* set GPI event according to GPI number and polarity (total 8 options) */
    /* Set G1 wake reason as gpio event */
    if ((rc = pwr_mng_set_g1_gpi_wake_events(g1_gpi_number, g1_gpi_polarity)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_set_g1_gpi_wake_events failed \n");
        return rc;
    }

    /* todo: move to lp_sense driver */
    /* 0: divider settings group0 */
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };

    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }

    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }

    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }

    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }

    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }

#if ENABLE_G1_G0_SWITCH
    /* Timeout for image frame capture - go back to gear 1 */
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK) {
        return rc;
    }

    /* Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle */
    if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK) {
       return rc;
    }

    /* Enable frame id counter to track the imgcap sm wake events */
    if ((rc = aon_timer_enable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK) {
       return rc;
    }
#endif

    pwr_mng_write_aon_straps();

    /* Configure AON I2C slave */
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    /* Keep camera clock - for cameras that do not have internal PLL to
       generate the clock after lock also sovle a problem when hiberanting and
       camera is not ready yet / locked */
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    /* Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
       LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
       Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
       This bit be should not be modified by Programmer since when switching from G1 to G3,
       registers are not set to default values */
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    /* After timer enable, it starts running - important to do it as close to
       hibernation trigger as possible */
    if ((rc = aon_timer_enable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_2_CD failed \n");
        return rc;
    }

    /* Enter hibernation, no return from here !,
       function returns only in case of error */
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }

    /* Reach here only in case of error */
    return rc;
}

/**
 * @brief   Gear3 to Gear0 to Gear1 transition preparation and execution
 *          wait for timer  event to switch from Gear0 to Gear1
 *          wait for gpio event to switch from Gear1 to Gear3
 * @see     See documentation in pwr_mng.h for more details
 */

int32_t pwr_mng_g3_g0_g1_wake_by_timer_gpio(uint8_t gpi_number, uint8_t gpi_polarity)
{
    int32_t rc = ARM_DRIVER_OK;
#if ENABLE_G1_G0_SWITCH
    //Reset the Frame Id counter
    if ((rc = aon_timer_disable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "aon_timer_disable failed for AON_TIMER_ID_FRM_COUNTER \n");
        return rc;
    }

    //Retain memory during G1-G0 switch
    hw_reg_write(AON_LPSENSE_SLEEP_ADDRESS, G1_MEMORIES_RETENTION);
#endif

    // First Timer - duration of IDLE TO CAPTURE, start only on idle
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, pwr_mng_config.idle_to_capture_timeout)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_set_timeout failed for AON_TIMER_ID_1_CD_WD\n");
        return rc;
    }

    // wake up image capture SM by timer1
    if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_imgcap_sm_set_wake_events failed \n");
        return rc;
    }

    //idle image capture SM by soc trigger
#if ENABLE_G1_G0_SWITCH
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK | AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK)) != ARM_DRIVER_OK)
        return rc;
#else
    if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK)) != ARM_DRIVER_OK)
    	return rc;
#endif

    // Set event to trigger state machine to active (G3)

    // set GPI event according to GPI number and polarity (total 8 options)
    if ((rc = pwr_mng_set_g3_gpi_wake_events(gpi_number, gpi_polarity)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_set_g3_gpi_wake_events failed \n");
        return rc;
    }

    // todo: move to lp_sense driver
    // 0: divider settings group0
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = 3,
        .part.ignore_done = 1
    };
    if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_analdo_sm_config failed \n");
        return rc;
    }

    if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_sleep_clk_src failed \n");
        return rc;
    }
    if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_lpproc_secur_state failed \n");
        return rc;
    }
    if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_set_m4_post_reset_mode failed \n");
        return rc;
    }


    if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pinmux_set_pin_function failed \n");
        return rc;
    }
#if ENABLE_G1_G0_SWITCH
    // Timeout for image frame capture - go back to gear 1
    if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK)
        return rc;

    // Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
    if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
        return rc;

    //Enable frame id counter to track the imgcap sm wake events
    if ((rc = aon_timer_enable(AON_TIMER_ID_FRM_COUNTER)) != ARM_DRIVER_OK)
        return rc;
#endif
    // Must enable timer just before hibernation as G1 / FSM start running
    // Gear1 Sleep Watchdog - restart when Image Capture SM is active, count when Image Capture SM is Idle
    if ((rc = aon_timer_set_mode(AON_TIMER_ID_1_CD_WD, AON_TIMER_ID_1_MODE_WATCHDOG)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_set_mode for AON_TIMER_ID_1_CD_WD failed \n");
        return rc;
    }

    pwr_mng_write_aon_straps();

    // Configure AON I2C slave
    if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_prepare_aon_i2cs failed \n");
        return rc;
    }

    // Keep camera clock - for cameras that do not have internal PLL to generate the clock after lock
    // also sovle a problem when hiberanting and camera is not ready yet / locked
    pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

    // Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
    // LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
    // Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
    // This bit be should not be modified by Programmer since when switching from G1 to G3, registers are not set to default values
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

    // After timer enable, it starts running - important to do it as close to hibernation trigger as possible
    if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "aon_timer_enable for AON_TIMER_ID_1_CD_WD failed \n");
        return rc;
    }

    // Enter hibernation, no return from here !,
    // function returns only in case of error
    if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK) {
        LOG_DEBUG(LOG_MOD_GENERIC, "pwr_mng_enter_hibernation failed \n");
        return  rc;
    }
    // reach here only in case of error
    return rc;
}

/**
 * @brief	Gear3 to Gear0 to Gear1 transition preparation and execution - wait for Statistics trigger to switch to Gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_g1_wake_by_statistics(void)
{
	int32_t rc = ARM_DRIVER_OK;

#if PWR_MNG_DEBUG // Debug GPO
	// Prepare GPOs
	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_1, AON_GPO_EVENT_IMG_FRM_END, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = pwr_mng_prepare_aon_gpo(AON_GPO_ID_2, AON_GPO2_EVENT_IMGCAP_SM_IDLE_N, HAL_POLARITY_ACTIVE_HIGH, GPO_PULSE_WIDTH)) != ARM_DRIVER_OK)
		return rc;
#endif

	// First Timer - duration of IDLE TO CAPTURE, start only on idle
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, pwr_mng_config.idle_to_capture_timeout)) != ARM_DRIVER_OK)
		return rc;

	// wake up image capture SM by AON trigger1 using I2C master - write 0x1 to address 0xFA000 - not working!!
//	if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK)) != ARM_DRIVER_OK)
//		return rc;

	// wake up image capture SM by timer1
	if ((rc = aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK)
		return rc;

	//  Configure IDLE Image Capture event with Image Frame End event sent by LP Sense (8 - Image Frame End) + (10 - Gear1 timeout error)
	if ((rc = aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK)) != ARM_DRIVER_OK)
		return rc;

	// Set event to trigger state machine to active (G3)
	if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK | AON_MAIN_SM_WAKE_EVENT_STAT_EVENT_MASK)) != ARM_DRIVER_OK)
		return rc;

	// todo: move to lp_sense driver
	// 0: divider settings group0
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

	un_aon_analdo_sm_config cfg =
	{
		.part.gear1_mode = 3,
		.part.ignore_done = 1
	};
	if ((rc = aon_analdo_sm_config(cfg)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_set_lpproc_secur_state(HAL_STAT_ON)) != ARM_DRIVER_OK)
		return rc;
	if ((rc = aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET)) != ARM_DRIVER_OK)
		return rc;

	// Timeout for image frame capture - go back to gear 1
	if ((rc = aon_timer_set_timeout(AON_TIMER_ID_G1_TO, IMG_FRAME_CAP_TIMEOUT)) != ARM_DRIVER_OK)
		return rc;

	// Enable Image Capture Watchdog - count when Image Capture SM is active, restart when Idle
	if ((rc = aon_timer_enable(AON_TIMER_ID_G1_TO)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK)
		return rc;

	// Must enable timer just before hibernation as G1 / FSM start running
	// Gear1 Sleep Watchdog - restart when Image Capture SM is active, count when Image Capture SM is Idle
	if ((rc = aon_timer_set_mode(AON_TIMER_ID_1_CD_WD, AON_TIMER_ID_1_MODE_WATCHDOG)) != ARM_DRIVER_OK)
		return rc;

	pwr_mng_write_aon_straps();

	// Configure AON I2C slave
	if ((rc = pwr_mng_prepare_aon_i2cs()) != ARM_DRIVER_OK)
		return rc;

	// Keep camera clock - for cameras that do not have internal PLL to generate the clock after lock
	// also sovle a problem when hiberanting and camera is not ready yet / locked
	pinmux_set_pin_function(CLKOUT0_PIN_NUM, CLKOUT0__AON_CAMERA_CLK);

	// Important: set back default value of GEAR3_CLK_SEL for Boot ROM/SPK/APBL:
	// LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL is set to 0 by FW init
	// Boot ROM/SPK/APBL expect to see default value in this bit LPS_GEAR1_REF_PLL.GEAR3_CLK_SEL=1
	// This bit be should not be modified by Programmer since when switching from G1 to G3, registers are not set to default values
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1);

	// After timer enable, it starts running - important to do it as close to hibernation trigger as possible
	if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK)
		return rc;

	// Enter hibernation, no return from here !,
	// function returns only in case of error
	if ((rc = pwr_mng_enter_hibernation()) != ARM_DRIVER_OK)
		return	rc;

	// reach here only in case of error
	return rc;
}

#if CONFIG_MODULE_PWR_MNG_WFI_ENABLED
/**
 * @brief
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_enter_g3_active_low_power(clk_ids_en *dis_clocks)
{
	int32_t rc = ARM_DRIVER_OK;
	if(pwr_mng_config.g3_low_power_state == E_LOWPOWER_STATE_RUNNING)
	{
		// Warning
		LOG_WARNING(LOG_MOD_GENERIC, "pwr_mng_enter_g3_active_low_power mode is E_LOWPOWER_STATE_RUNNING\n");
		rc = ARM_DRIVER_ERROR;
	}
	else
	{
		pwr_mng_config.g3_low_power_state = E_LOWPOWER_STATE_PENDING;
		if(dis_clocks != NULL)
		{
			for(int i=0; dis_clocks[i] != MAX_CLOCKS_CLK; i++ )
				clk_disable(dis_clocks[i]);
		}
	}
	return rc;
}

bool pwr_mng_try_g3_low_power(void)
{
	if(pwr_mng_config.g3_low_power_state != E_LOWPOWER_STATE_PENDING)
		return false;

	// Mark we are going to G3 Low Active mode
	pwr_mng_config.g3_low_power_state = E_LOWPOWER_STATE_RUNNING;

	// For 3 gear system change clock to Bypass (=MCLK)
	//input to G3 = 400,  G3 BAse = 200, PLL ON, CPUdivider = 1 then CPU freq 200, (Lowest CPU freq = 200/12 = 16.67)
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 1); // enable divider before gear3_base_clk

	// disable APB clock divider (we run on a very slow clk)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_CLK_CTRL, SWITCH, 0);

	// Step 3: Clock switch from PLL to XTAL (24MHz)
	// input to G3 = 24,  G3 BAse = 12 , PLL ON, CPUdivider = 1 then CPU freq 12,  Lowest CPU freq = 12/12 = 1Mhz
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP0);

	// PLL mux select  -- 	Close PLL0
	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET), 0x7F, 0x7F);

	// Set buck and EMA to 0.8V
	pwr_mng_set_buck_volt(AON_BUCK_LEVEL_0p8);

	i2c_disable(I2C2);
	i2c_s_set_fast_speed_high_low_count(I2C2, I2C_LOW_COUNT, I2C_HIGH_COUNT);
	i2c_s_set_sda_hold_config(I2C2, HOLD_COUNT, HOLD_COUNT);
	i2c_enable(I2C2);

	return true;
}

void pwr_mng_exit_g3_active_low_power( clk_ids_en *dis_clocks)
{
	if(dis_clocks != NULL)
	{
		for(int i=0; dis_clocks[i] != MAX_CLOCKS_CLK; i++ )
			clk_enable(dis_clocks[i]);
	}
}

static void internal_exit_g3_active_low_power(void)
{

	pwr_mng_config.g3_low_power_state = E_LOWPOWER_STATE_IDLE;

	// Set Buck and EMA voltage to 0.9
	pwr_mng_set_buck_volt(AON_BUCK_LEVEL_0p9);

	hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET), 0x7F, 0x00);
	// Verify PLL Lock ,
	// spec: lock time (freq) max 2000 cycles. (cycle = REFDIV/FREF)
	uint32_t timeout_us = 1000;
	while(timeout_us > 0)
	{
		if (HW_REG_FIELD_READ(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_PLL_STATUS, PLL0_LOCK))
		{
			break;
		}
		timeout_us--;
	}

	// Step 1: Clock switch from XTAL back to PLL (low) (200MHz)
	//hw_reg_write_mask((AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET), 0x1E, 0x0);
	//clk_set_mux(SYSPLL0_CLKOUT, 0);
	pwr_mng_cmn_set_div_group(DIVIDER_GROUP1);

	// Enable back APB clock divider
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_CLK_CTRL, SWITCH, 1);

	// Change Gear3 base clock divider back to Gear 3 (400Mhz)
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_REF_PLL, GEAR3_CLK_SEL, 0); // disable divider before gear3_base_clk

	i2c_disable(I2C2);
	i2c_s_set_standard_speed_high_low_count(I2C2, ss_low_count, ss_high_count);
	i2c_s_set_fast_speed_high_low_count(I2C2, fs_low_count, fs_high_count);
	i2c_s_set_sda_hold_config(I2C2, sda_hold_time_rx, sda_hold_time_tx);
	i2c_enable(I2C2);
}
#endif

//TODO: use lpsense functions when available
#include "img_sensor_common.h"
#include "io_expander.h"

#define SENSOR 			  ov02c10_sensor_e

/**
 * @brief	Configure the camera sensor
 *
 * @param	mem_type	- memory type
 * 			ema_val		- EMA value of the specified memory
 * @return	Success/error code
 */
static int32_t lps_start_sensor(uint8_t sensor)
{
	//  shutdown of sensor via expander gpio, i2c address 0x27
    io_exp_configs i2c_exp_cfg = {0};

    i2c_exp_cfg.i2c_instance = board_get_i2c_instance();
    i2c_exp_cfg.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;

#if CONFIG_BOARD_SR110_RDK
    i2c_exp_cfg.expander_type = PI4IOE5V6416;
	i2c_exp_cfg.gpio_id = 0;
	i2c_exp_cfg.port = 1;
	io_exp_gpio_out_set(&i2c_exp_cfg); // 3.3v en pin from expander
	i2c_exp_cfg.gpio_id = 1;
	io_exp_gpio_out_set(&i2c_exp_cfg); // shutdown pin from expander
#else
	// Sensor shutdown via expander GPIO
    i2c_exp_cfg.expander_type = TCA9534;
	i2c_exp_cfg.gpio_id = 0;
	io_exp_gpio_out_set(&i2c_exp_cfg);
	i2c_exp_cfg.gpio_id = 1;
	io_exp_gpio_out_set(&i2c_exp_cfg);
#endif

	// configure sensor
	if (SENSOR_SUCCESS != sensor_init_control(0, sensor))
	{
		LOG_DEBUG(LOG_MOD_SENSOR, ">>> Sensor Default Cfg Fail!!!!!! <<<\n");
		return ARM_DRIVER_ERROR;
    }

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pwr_mng.h
 */
int32_t lp_sense_start_sensor(void)
{
	if (lps_start_sensor(SENSOR) != ARM_DRIVER_OK)
		return ARM_DRIVER_ERROR_PARAMETER; // LP_SENSE_TEST_RC_FAIL;

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pwr_mng.h
 */
INIT_CODE int32_t pwr_mng_config_rc_calib(void)
{
	// TODO - implement function
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the EMA of various Gear 1/2/3 memories.
 *			Need to be called before changing the voltage
 *
 * @param	mem_type	- memory type
 * 			ema_val		- EMA value of the specified memory
 * @return	Success/error code
 */
INIT_CODE int32_t pwr_mng_set_ema(en_pwr_mng_mem_type mem_type, uint32_t ema_val)
{
	uint32_t uctrl0_rf1p_hde, uctrl0_rom, uctrl0_srdp_hde, uctrl1_sr1p_uhde, uctrl1_rf2p_hd2c;

	if (mem_type >= PWR_MNG_MEM_TYPE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	if (ema_val == RWTC_0p80)
	{
		uctrl0_rf1p_hde = UCTRL0_RF1P_HDE_0p8;
		uctrl0_rom = UCTRL0_ROM_0p8;
		uctrl0_srdp_hde = UCTRL0_SRDP_HDE_0p8;
		uctrl1_sr1p_uhde = UCTRL1_SR1P_UHDE_0p8;
		uctrl1_rf2p_hd2c = UCTRL1_RF2P_HD2C_0p8;
	}
	else if (ema_val == RWTC_0p90)
	{
		uctrl0_rf1p_hde = UCTRL0_RF1P_HDE_0p9;
		uctrl0_rom = UCTRL0_ROM_0p9;
		uctrl0_srdp_hde = UCTRL0_SRDP_HDE_0p9;
		uctrl1_sr1p_uhde = UCTRL1_SR1P_UHDE_0p9;
		uctrl1_rf2p_hd2c = UCTRL1_RF2P_HD2C_0p9;
	}
	else
	{
		return ARM_DRIVER_ERROR_PARAMETER;
	}

	switch (mem_type)
	{
		case PWR_MNG_MEM_TYPE_G1:
			hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL0_OFFSET, 		(LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_SET(uctrl0_rf1p_hde) 	|		// set GEAR1 ctrl0
																							LPS_GEAR1_G1_RWTC_CTRL0__ROM_SET(uctrl0_rom) 				|
																							LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_SET(uctrl0_srdp_hde)));
			hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL1_OFFSET, 		(LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_SET(uctrl1_sr1p_uhde) 	|		// set GEAR1 ctrl1
																							LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_SET(uctrl1_rf2p_hd2c)));
			break;

		case PWR_MNG_MEM_TYPE_G2:
			hw_reg_write(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL0_OFFSET, 	(LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_SET(uctrl0_rf1p_hde) 	| 	// set LP_PROC ctrl0
																							LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_SET(uctrl0_rom) 			|
																							LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_SET(uctrl0_srdp_hde)));
			hw_reg_write(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL1_OFFSET, 	(LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_SET(uctrl1_sr1p_uhde) |	// set LP_PROC ctrl1
																							LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_SET(uctrl1_rf2p_hd2c)));
			break;

		case PWR_MNG_MEM_TYPE_G3:
			hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL0_OFFSET, 				(GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_SET(uctrl0_rf1p_hde) 		|		// set GLOBAL ctrl0
																							GLOBAL_SOC_RWTC_CTRL0__ROM_SET(uctrl0_rom) 					|
																							GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_SET(uctrl0_srdp_hde)));
			hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL1_OFFSET, 				(GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_SET(uctrl1_sr1p_uhde) 	|		// set GLOBAL ctrl1
																							GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_SET(uctrl1_rf2p_hd2c)));
			break;
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pwr_mng.h
 */
int32_t pwr_mng_set_buck_volt(en_aon_buck_level level)
{
	uint32_t update_sts = 0;
	int32_t rc = ARM_DRIVER_OK;

	if (level >= AON_BUCK_LEVEL_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	// Clear rwtc_update_done flag
	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_RWTC_UPDATE_STS, RWTC_UPDATE_DONE, 1)						// Write 1 to clear the rwtc_update_done flag/bit
	hw_reg_write_mask(RWTC_UPDATE_CTRL_ADDR, (LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_MASK |					// 0: Software to go through update procedure to take the new RWTC into effect
											 LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_MASK),  							// Verify RWTC update process is not trigger
											 0x0);
	switch (level)
	{
		case AON_BUCK_LEVEL_0p8:

            // We are running at 0.9 now going down to 0.8 via 0.85
			aon_set_vcore(AON_BUCK_LEVEL_0p85); // Set Vcore to 0.85

			// Change EMA values to 0.9 via RWTC (Read Write Timing control) configuration to 0.8V prior to clock decreasing
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G1, RWTC_0p80);
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G2, RWTC_0p80);
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G3, RWTC_0p80);
			break;

		case AON_BUCK_LEVEL_0p9:

			// We are running at 0.8 now going up to 0.9 via 0.85
			aon_set_vcore(AON_BUCK_LEVEL_0p85); // Set Vcore to 0.85

			// Change EMA values to 0.9 via RWTC (Read Write Timing control) configuration to 0.9V prior to clock increasing
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G1, RWTC_0p90);
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G2, RWTC_0p90);
			pwr_mng_set_ema(PWR_MNG_MEM_TYPE_G3, RWTC_0p90);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_RWTC_UPDATE_CTRL, UPDATE_RWTC, 1)							// 0 to 1 transition in this bit triggers the RWTC update process
	update_sts = hw_reg_read(RWTC_UPDATE_STS_ADDR); 																	// polling on 'done' flag to ensure RWTC update ended
	while (!update_sts)
	{
		update_sts = hw_reg_read(RWTC_UPDATE_STS_ADDR);
	}

	if ((rc = aon_set_vcore(level)) != ARM_DRIVER_OK) {
		LOG_ERROR(LOG_MOD_SYSTEM, "ERROR pwr_mng_set_buck_volt aon_set_vcore\n" );
		return rc;
	}

	return rc;
}

/**
 * @brief	Set a value for a parameter in the pwr_mng configuration structure
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_set_param(en_pwr_mng_param_type param_type, uint32_t param_val)
{
	switch (param_type)
	{
		case PWR_MNG_PARAM_XTAL_DRIVE_STRENGTH:
			if (param_val > AON_XTAL_MAX_DRIVE_STRENTH)
				return ARM_DRIVER_ERROR_PARAMETER;

			pwr_mng_config.xtal_drive_strength = param_val;
			break;

		case PWR_MNG_PARAM_XTAL_MODE:
			if (param_val >= AON_SW_CTL_ACTIV_MODE_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;

			pwr_mng_config.xtal_mode = param_val;
			break;

#if	CONFIG_MODULE_PWR_MNG_WFI_ENABLED
		case PWR_MNG_WFI_MODE:
			pwr_cfg_wfi((en_pwr_mng_wfi_state)(param_val & 0x1));
			break;

		case PWR_MNG_WFI_CPU_CLK_DIV:
			pwr_mng_set_cpu_clock_div(param_val);
			break;
#endif
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief   get Gear 3 wake up cause
 * @see See documentation in pwr_mng.h for more details
 */
uint32_t pwr_mng_get_g3_wake_causes(void)
{
	uint32_t cause_mask = 0;

	aon_main_sm_get_wake_cause(&cause_mask);
	return cause_mask;
}

/**
 * @brief	Is G3 wake from POR
 *
 * @param	none
 *
 * @return	Return false if wake from hibernation
 */
bool pwr_mng_g3_wake_from_reset(void)
{
	if( (pwr_mng_get_g3_wake_causes() & AON_MAIN_VALID_WAKE_EVENTS) == 0)
		return true;

	return false;
}

/**
 * @brief   get Gear 2 wake up cause
 * @see See documentation in pwr_mng.h for more details
 */
uint32_t pwr_mng_get_g2_wake_causes_mask(void)
{
	uint32_t cause_mask = 0;

	aon_lpproc_sm_get_wake_cause(&cause_mask);
	return cause_mask;
}

/**
 * @brief   get Gear 0 (aon) reset cause
 * @see See documentation in pwr_mng.h for more details
 */
uint32_t pwr_mng_get_aon_reset_causes_mask(void)
{
	uint32_t cause_mask;

	aon_por_get_reset_cause(&cause_mask);
	return cause_mask;
}

/**
 * @brief	Convert bitmask "1" position to integer with
 *
 * @param	int32 , up to 32bit memory cell (containing 1 in position x [0:31])
 *
 * @return	int8 bit position
 */
int8_t bitmask_to_bit_position(int32_t bit_mask)
{
	int8_t	bit_position = 0;

	while (bit_mask && !(bit_mask & 1)) // check avoids infinite loop if data is 0
	{
		bit_position++;
		bit_mask >>= 1;
	}
	return bit_position;
}

/**
 * @brief	Set GPI event to wake up Gear1
 * @see See documentation in pwr_mng.h for more details */
int32_t pwr_mng_set_g1_gpi_wake_events(uint8_t gpi_number, uint8_t gpi_polarity)
{
	int32_t rc = ARM_DRIVER_OK;
	uint32_t event_mask = 0;

	if ((gpi_number > 3) || (gpi_polarity > 1))	// GIO are 0-3, polarity is 0,1
		return ARM_DRIVER_ERROR_PARAMETER;

	// Check Polarity, if "high base line is AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK
	// else if "Low" base line is "AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK"
	switch (gpi_polarity)
	{
		case 1:
			event_mask = ((AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK) << gpi_number ) ;
			break;

		case 0:
			event_mask = ((AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK) << gpi_number);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	// Set I/O to GPI functionality
	switch (gpi_number)
	{
		case 0:
			// configure SPI_SLV_MOSI pin to be AON GPI
			if ((rc = pinmux_set_pin_function(SPI_SLV_MOSI_PIN_NUM, SPI_SLV_MOSI__AON_GPI0)) != ARM_DRIVER_OK)
					return rc;
			break;

		case 1:
			// configure SPI_SLV_CS pin to be AON GPI
			if ((rc = pinmux_set_pin_function(SPI_SLV_CS, SPI_SLV_CS__AON_GPI1)) != ARM_DRIVER_OK)
				return rc;
			break;

		case 2:
			// configure GPIO5 pin to be AON GPI
			if ((rc = pinmux_set_pin_function(GPIO5_PIN_NUM, GPIO5__AON_GPI2)) != ARM_DRIVER_OK)
				return rc;
			break;

		case 3:
			// configure CIU_VSYNC pin to be AON GPI
			if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK)
				return rc;
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	// set appropriate  bit is G1 wake event register
	rc = aon_imgcap_sm_set_wake_events(event_mask);

	return rc;

}

/**
 * @brief	Set GPI event to wake up Gear3
 * @see See documentation in pwr_mng.h for more details */
int32_t pwr_mng_set_g3_gpi_wake_events(uint8_t gpi_number, uint8_t gpi_polarity)
{
	int32_t rc = ARM_DRIVER_OK;
	uint32_t event_mask = 0;

	if ((gpi_number > 3) || (gpi_polarity > 1))	// GIO are 0-3, polarity is 0,1
		return ARM_DRIVER_ERROR_PARAMETER;

	// Check Polarity, if "high base line is AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK
	// else if "Low" base line is "AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK"
	switch (gpi_polarity)
	{
		case 1:
			event_mask = ((AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK) << gpi_number ) ;
			break;

		case 0:
			event_mask = ((AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK) << gpi_number);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

#if ENABLE_G1_G0_SWITCH
    event_mask |= AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK;
#endif

	// Set I/O to GPI functionality
	switch (gpi_number)
	{
		case 0:
			// configure SPI_SLV_MOSI pin to be AON GPI
			if ((rc = pinmux_set_pin_function(SPI_SLV_MOSI_PIN_NUM, SPI_SLV_MOSI__AON_GPI0)) != ARM_DRIVER_OK)
					return rc;
			break;

		case 1:
			// configure SPI_SLV_CS pin to be AON GPI
			if ((rc = pinmux_set_pin_function(SPI_SLV_CS, SPI_SLV_CS__AON_GPI1)) != ARM_DRIVER_OK)
				return rc;
			break;

		case 2:
			// configure GPIO5 pin to be AON GPI
			if ((rc = pinmux_set_pin_function(GPIO5_PIN_NUM, GPIO5__AON_GPI2)) != ARM_DRIVER_OK)
				return rc;
			break;

		case 3:
			// configure CIU_VSYNC pin to be AON GPI
			if ((rc = pinmux_set_pin_function(CIU_VSYNC_PIN_NUM, CIU_VSYNC__AON_GPI3)) != ARM_DRIVER_OK)
				return rc;
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	// set appropriate  bit is G3 wake event register
	rc = aon_main_sm_set_wake_events(event_mask);

	return rc;

}

/**
 * @brief	Set timer event to wake up Gear3
 * @see See documentation in pwr_mng.h for more details */
int32_t pwr_mng_set_g3_timer_wake_events(uint8_t timer_instance, uint32_t timer_duration)
{
	int32_t rc = ARM_DRIVER_OK;

	switch (timer_instance)
	{
		case 1:
			// Prepare timer - set timeout, event, and enable
			if ((rc = aon_timer_set_timeout(AON_TIMER_ID_1_CD_WD, timer_duration)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER1_MASK)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_timer_enable(AON_TIMER_ID_1_CD_WD)) != ARM_DRIVER_OK)
				return rc;

			break;

		case 2:
			// Prepare timer - set timeout, event, and enable
			if ((rc = aon_timer_set_timeout(AON_TIMER_ID_2_CD, timer_duration)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_timer_enable(AON_TIMER_ID_2_CD)) != ARM_DRIVER_OK)
				return rc;

			break;

		case 3:

			// Prepare timer - set timeout, event, and enable
			if ((rc = aon_timer_set_timeout(AON_TIMER_ID_3_CD, timer_duration)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_TIMER3_MASK)) != ARM_DRIVER_OK)
				return rc;
			if ((rc = aon_timer_enable(AON_TIMER_ID_3_CD)) != ARM_DRIVER_OK)
				return rc;

			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return rc;
}

/* Power manager support of WFI */

#if	CONFIG_MODULE_PWR_MNG_WFI_ENABLED
/**
 * @brief	Allow Free RTOS to enter WFI state
 * @see See documentation in pwr_mng.h for more details */
void pwr_mng_allow_rtos_enter_wfi(uint32_t *p_expected_idle_time)
{
	// If power manager does not allow WFI, reset "expected_idle_time" and exit
	if (!pwr_mng_config.wfi_enable)
		*p_expected_idle_time = 0;

	// else, if Power manager allows WFI, do noting , leave p_expected_idle_time as is
}

/**
 * @brief	WFI CPU clock dividing
 * 			called from FreeRTOS
 * 			macro == configPRE_SLEEP_PROCESSING
 * @see See documentation in pwr_mng.h for more details */
void pwr_mng_wfi_divide_cpu_clk(uint32_t *p_idle_time)
{
	uint8_t		clk_div=0;

	pwr_mng_try_g3_low_power();

	// If divider = 1 (or 0) do nothin... No cpu clock divider
	if (pwr_mng_config.wfi_cpu_clock_divider <= 1)
		return;

#if	!CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
	uint32_t	systick_load_value=0;

	// save load value,  we will use it to re-load counter after manipulation
	pwr_mng_config.systick_reload_value = SysTick->LOAD;
#endif

	// Save clock setting to restore after WFI end
	pwr_mng_config.global_cfg_cpu_clk_ctrl = hw_reg_read(GLOBAL_BASE_ADDRESS+GLOBAL_CPU_CLK_CTRL_OFFSET);

	// switch case devider value
	switch (pwr_mng_config.wfi_cpu_clock_divider)
	{
		case 2:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 1) >> 1;
			clk_div = 1;
			break;

		case 4:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 2) >> 2;
			clk_div = 2;
			break;

		case 6:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 3)/6;
			clk_div = 3;
			break;

		case 8:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 4) >> 3;
			clk_div = 4;
			break;

		case 12:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 6)/12;
			clk_div = 5;
			break;

		case 24:
			//systick_load_value = (pwr_mng_config.systick_reload_value + 12)/24;
			clk_div = 5;
			break;

		default:
			return;
	}
#if	!CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
	// Calculate new SysTick value after CPU clock division (add 1/2 before division)
	systick_load_value = (pwr_mng_config.systick_reload_value + (pwr_mng_config.wfi_cpu_clock_divider/2))/pwr_mng_config.wfi_cpu_clock_divider;

	// Stop system clock for manipulation
	SysTick->CTRL = (SYSTICK_CLK_BIT | SYSTICK_INT_BIT);

	// Load new reload value divided by CPU clk divider
	SysTick->LOAD = systick_load_value;

	// Clear the SysTick count flag and set the count value back to Zero
	 SysTick->VAL = 0UL;
 #endif

	// Set CPU clock divider
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SEL, clk_div); //set cpu clock divider

	// Enable CPU clock divider
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CPU_CLK_CTRL, SWITCH, 1); // enable CPU clock divider

#if	!CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
    // This code should be right after CPU clock div (do not eneter line inbetween !!!)
	// Restart SysTick, Counter will reload with LOAD value (manipulates according to divider) and start counting down
	SysTick->CTRL = (SYSTICK_CLK_BIT | SYSTICK_INT_BIT | SYSTICK_ENABLE_BIT);
#endif

	// Set semaphore flag to indicate cpu clock are divided and timertick changes accordingly
	pwr_mng_config.wfi_clk_div_active = 1;

}

/**
 * @brief	Restore CPU clock dividing after exit WFI
 * @see See documentation in pwr_mng.h for more details */
void pwr_mng_wfi_restore_cpu_clk(uint32_t *p_idle_time)
{
	if(pwr_mng_config.g3_low_power_state == E_LOWPOWER_STATE_RUNNING)
	{	// exit low power on G3
		internal_exit_g3_active_low_power();
	}

	// If semaphore indicate no clock divider was done, do nothing
	if (pwr_mng_config.wfi_clk_div_active == 0)
		return;

	// Restore CPU Clock
	hw_reg_write((GLOBAL_BASE_ADDRESS+GLOBAL_CPU_CLK_CTRL_OFFSET), pwr_mng_config.global_cfg_cpu_clk_ctrl );

#if	!CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK

	// This code should be right after CPU clock div (do not eneter line inbetween !!!)
	// Stop system clock for manipulation
	SysTick->CTRL = ( SYSTICK_CLK_BIT | SYSTICK_INT_BIT );


	// Determine whether the SysTick has already counted to zero.
	if (SYSTICK_COUNT_FLAG_BIT & SysTick->CTRL)
	{
		// If we ended the count period, timer tick is pending , now we need to restore values to origin, i.e. no divided,
		// and at the same time keep COUNT_FLAG update (cleared after read) for the RTOS to use after we finish/

		// put small value in releoad, so FLAG will be "set" in upon counting down  X cycles,
		// and update the reload to origin after timer start counting.
		SysTick->LOAD = SYSTICK_RESET_COUNT_RELOAD_VALUE;
		SysTick->VAL = 0;

	}
	else
	{
		// Count down did not finished yet, i.e. something else trigger and wake-up before counter finished

		// Read remain counter value and multiply by divider factor and add small factor, in case value is really small
		SysTick->LOAD = (SysTick->VAL * pwr_mng_config.wfi_cpu_clock_divider) + SYSTICK_RESET_COUNT_RELOAD_VALUE;
		SysTick->VAL = 0;
	}

	// Enable timer tick, timer will load value from LOAD to VAL, clear SYSTICK_COUNT_FLAG_BIT, and start counting down
	SysTick->CTRL = ( SYSTICK_CLK_BIT | SYSTICK_INT_BIT | SYSTICK_ENABLE_BIT );			// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE

	// Update reload value to original (must be done less than SYSTICK_RESET_COUNT_RELOAD_VALUE cpu cycles !!)
	SysTick->LOAD = pwr_mng_config.systick_reload_value;								// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 1
																						// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 2

	__NOP();																			// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 3
	__NOP();																			// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 4
	__NOP();																			// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 5
	__NOP();																			// Val = SYSTICK_RESET_COUNT_RELOAD_VALUE - 6
	__NOP();																			// if we came from if (SYSTICK_COUNT_FLAG_BIT & SysTick->CTRL), relaod will happen here

#endif
	// Clear flag
	pwr_mng_config.wfi_clk_div_active = 0;

}

/**
 * @brief	API function call to enable or disable WFI
 * @see See documentation in pwr_mng.h for more details */
void pwr_cfg_wfi(en_pwr_mng_wfi_state state)
{
	pwr_mng_config.wfi_enable = state;
}

/**
 * @brief	API function call to set clock divider during WFI
 * @see See documentation in pwr_mng.h for more details */
void pwr_mng_set_cpu_clock_div(uint8_t clk_div)
{
	pwr_mng_config.wfi_cpu_clock_divider = clk_div;
}

#endif
