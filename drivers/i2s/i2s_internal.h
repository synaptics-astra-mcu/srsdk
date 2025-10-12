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
 * @file	i2s_internal.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the I2S driver
 *
 * @details
 */

#ifndef _I2S_INTERNAL_H_
#define _I2S_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"
#include "hw_reg_macro.h"
#include "logger.h"
#include "ctypes.h"
#include"i2s.h"


//**************************** Macro definitions *******************************


#define I2S_48k 						48000
#define I2S_44_1k 						44100
#define I2S_16k 						1600
#define I2S_8k							8000


#define I2S_DRIVER_DEBUG                0

#define I2S_FIFO_32_SIZE                0x40 

#define I2S_MAX_CHANNELS                0x04
#define I2S_MAX_BIT_DEPTH               0x18 // Up to 24 bits
#define TDM_TX_DEFAULT_SYNC_LEN         0x20 //0x20 // i2s_config.i2s_tx.bit_depth
#define TDM_RX_DEFAULT_SYNC_LEN         0x20 //0x20 // i2s_config.i2s_rx.bit_depth
#define I2S_DEFAULT_SYNC_LEN            0x20
#define I2S_DEFAULT_TX_ALMOST_EMPTY     0x4
#define I2S_TX_SIZE                     I2S_FIFO_32_SIZE - 0x4
#define I2S_DEFAULT_RX_ALMOST_FULL      I2S_FIFO_32_SIZE
#define I2S_8_BCLK                      0x30D //400Mhz/0x30D = 512Khz
#define I2S_16_BCLK                     0x186 //400Mhz/0x186 = 1024Khz
#define I2S_44_1_BCLK                   0x8E //400Mhz/0x8E = 2304Khz
#define I2S_48_BCLK                     0x20//400Mhz/0x82 = 3072Khz
#define I2S_DIV_FRAC_1 0x827F2A // 13631488

#define GLOBAL_I2S_MSTR_BCLK_CTRL_OFFSET                                            0x7A8

#define I2S_USB_CDC_PORT    1

#define I2S_RECORDING_SIZE          100 // Dependant on the SRAM free memory


// TODO: Add macro to calculate recording time using sample rate and num of bits

#define I2S_SD_SEL(__CH__)      ((uint32_t)0x0000000F << ((8 * sizeof(uint32_t)) - __CH__)) >> \
                                ((8 *sizeof(uint32_t)) - __CH__);

#define I2S_SINE_SIZE                   96
#define I2S_SINE_REPETITIONS            10000

#define I2S_INJECTION_TEST				0		// Allows injection of data from an external file for debugging (instead of samples from mics)
#if I2S_INJECTION_TEST
#define I2S_INJECTION_SIZE				1920	// Amount of samples in the injection file, will repeat cyclically
#endif

//***************************** Type definitions *******************************

/**
 * @brief   i2s_direction_config_st - I2S directional configuration structure
 */
typedef struct
{
    en_i2s_mode mode;   // I2S / PCM / TDM
    en_i2s_control control;   // Master / Slave 
    uint16_t num_of_channels;
    uint16_t bit_depth;
    uint16_t dma_based;
    pf_i2s_cb callback;
    bool is_initialized;
} st_i2s_direction_config;

/**
 * @brief   i2s_config_st - I2S configuration structure
 */
typedef struct
{
    st_i2s_direction_config i2s_rx;
    st_i2s_direction_config i2s_tx;
    uint32_t clk;
} st_i2s_config;

/*
    Global Registers Definitions
    ** NOTE - In this section, if there are any register changes in the future, they need to be updated here as well
*/

/**
 * @brief   un_pinmux_bus3_ctrl - Pinmux bus3 ctrl register, global_cfg_pinmux_cntl_bus3 (0x5813800C)
 * @details Field Descriptions -
 *              1) SPI_MSTR_MOSI -  pinmux_cntl_bus[30*3+2:30*3] pinMux Control for SPI_MSTR_MOSI
 *              2) SPI_MSTR_MISO -  pinmux_cntl_bus[31*3+2:31*3] pinMux Control for SPI_MSTR_MISO
 *              3) I2C0_MS_SCL -    pinmux_cntl_bus[32*3+2:32*3] pinMux Control for I2C0_MS_SCL
 *              4) I2C0_MS_SDA -    pinmux_cntl_bus[33*3+2:33*3] pinMux Control for I2C0_MS_SDA
 *              5) JTAG_TCK -       pinmux_cntl_bus[34*3+2:34*3] pinMux Control for JTAG_TCK
 *              6) JTAG_TMS -       pinmux_cntl_bus[35*3+2:35*3] pinMux Control for JTAG_TMS
 *              7) CAMERA_MUTE -    pinmux_cntl_bus[36*3+2:36*3] pinMux Control for CAMERA_MUTE
 *              8) AUDIO_MUTE -     pinmux_cntl_bus[37*3+2:37*3] pinMux Control for AUDIO_MUTE
 *              9) SD1_CMD -        pinmux_cntl_bus[38*3+2:38*3] pinMux Control for SD1_CMD
 *              10) SD1_CLK -       pinmux_cntl_bus[39*3+2:39*3] pinMux Control for SD1_CLK
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	SPI_MSTR_MOSI   : 3;		// 0-2
        uint32_t 	SPI_MSTR_MISO   : 3;		// 3-5
        uint32_t 	I2C0_MS_SCL     : 3;		// 6-8
        uint32_t 	I2C0_MS_SDA     : 3;		// 9-11
        uint32_t 	JTAG_TCK        : 3;		// 12-14
        uint32_t 	JTAG_TMS        : 3;		// 15-17
        uint32_t 	CAMERA_MUTE     : 3;		// 18-20
        uint32_t 	AUDIO_MUTE      : 3;		// 21-23
        uint32_t 	SD1_CMD         : 3;		// 24-26
        uint32_t 	SD1_CLK         : 3;		// 27-29
	};
} un_pinmux_bus3_ctrl;

/**
 * @brief   un_pinmux_bus4_ctrl - Pinmux bus4 ctrl register, global_cfg_pinmux_cntl_bus4 (0x58138010)
 * @details Field Descriptions -
 *              1) SD1_D0 -     pinmux_cntl_bus[40*3+2:40*3] pinMux Control for SD1_D0
 *              2) SD1_D1 -     pinmux_cntl_bus[41*3+2:41*3] pinMux Control for SD1_D1
 *              3) SD1_D2 -     pinmux_cntl_bus[42*3+2:42*3] pinMux Control for SD1_D2
 *              4) SD1_D3 -     pinmux_cntl_bus[43*3+2:43*3] pinMux Control for SD1_D3
 *              5) I2S_DI -     pinmux_cntl_bus[44*3+2:44*3] pinMux Control for I2S_DI
 *              6) I2S_DO -     pinmux_cntl_bus[45*3+2:45*3] pinMux Control for I2S_DO
 *              7) I2S_FSYNC -  pinmux_cntl_bus[46*3+2:46*3] pinMux Control for I2S_FSYNC
 *              8) I2S_BCLK -   pinmux_cntl_bus[47*3+2:47*3] pinMux Control for I2S_BCLK
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	SD1_D0	    : 3;		// 0-2
        uint32_t 	SD1_D1	    : 3;		// 3-5
        uint32_t 	SD1_D2	    : 3;		// 6-8
        uint32_t 	SD1_D3	    : 3;		// 9-11
        uint32_t 	I2S_DI	    : 3;		// 12-14
        uint32_t 	I2S_DO	    : 3;		// 15-17
        uint32_t 	I2S_FSYNC   : 3;		// 18-20
        uint32_t 	I2S_BCLK	: 3;		// 21-23
	};
} un_pinmux_bus4_ctrl;

/**
 * @brief   un_i2s_perif_ctrl - I2S periferal ctrl register, global_cfg_PERIF_I2S_CTRL (0x58130A74)
 * @details Field Descriptions -
 *              1) lrck_sel_rx_out -    Selects LRCK RX to LRCK (FSYNC) Pad
 *                                      0: LRCK TX
 *                                      1: LRCK RX
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	lrck_sel_rx_out	: 1;		// 0
	};
} un_i2s_perif_ctrl;

/**
 * @brief   un_i2s_ctrl - I2S ctrl register, global_cfg_I2S_CTRL (0x581307AC)
 * @details Field Descriptions -
 *              1) tx_enable -      Enable I2S TX BCLK
 *              2) rx_enable -      Enable I2S RX BCLK
 *              3) tx_pol -         I2S TX BCLK -ve Edge use internally
 *              4) rx_pol -         I2S RX BCLK -ve edge use internally
 *              5) tx_lrck_pol -    I2S TX LRCK -ve Edge use internally
 *              6) rx_bclk_rst -    Assert RST to RX BLK domain. This is sticky Reset.
 *              7) tx_bclk_rst -    Assert RST to RX BLK domain. This is sticky Reset.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_enable	: 1;		// 0
		uint32_t    rx_enable	: 1;		// 1
        uint32_t 	tx_pol      : 1;		// 2
        uint32_t 	rx_pol      : 1;		// 3
        uint32_t 	tx_lrck_pol	: 1;		// 4
        uint32_t 	rx_bclk_rst	: 1;		// 5
        uint32_t 	tx_bclk_rst	: 1;		// 6
	};
} un_i2s_ctrl;

/**
 * @brief   un_i2s_master_bclk_ctrl - I2S master bclk register, global_cfg_I2S_MSTR_BCLK_CTRL (0x581307A8)
 * @details Field Descriptions -
 *              1) bclk_div_en -    Enable BCLK Divider
 *              2) clkin_sel -      Input Clock Selection
 *                                  0: syspll0_fout
 *                                  1: syspll1_fout
 *                                  2/3: XTAL24M
 *              3) div_val -        Divider value
 *                                  0-1: Not supported
 *                                  2-8191 for Division
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	bclk_div_en	: 1;		// 0
		uint32_t    clkin_sel	: 2;		// 1-2
        uint32_t 	div_val     : 13;		// 3-15
	};
} un_i2s_master_bclk_ctrl;

/**
 * @brief   un_clk_switch - Clock switch register, global_cfg_clk_switch (0x58130710)
 * @details Field Descriptions -
 *              1) syspll0_sw_bypass -  System PLL Bypass switch
 *                                      0: Use PLL
 *                                      1: Bypass PLL
 *              2) syspll1_sw_bypass -  System PLL Bypass switch
 *                                      0: Use PLL
 *                                      1: Bypass PLL
 *                                      Following are control registers for clock generation logics in global.
 *                                      They can select different pll source, set different diver and turn on/off the clocks,
 *                                      fast reference clock for cpu and ddr, provide fast backup clock from syspll to cpu and ddr when cpupll
 *                                      or mempll is down for re-configuration
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	syspll0_sw_bypass	: 1;		// 0
		uint32_t    syspll1_sw_bypass	: 1;		// 1
	};
} un_clk_switch;

/**
 * @brief   un_clk_enable2 - Clock Enable2 register, global_cfg_clk_enable2 (0x58130704)
 * @details Field Descriptions -
 *              1) xspi_cfg_clk_en -        XSPI APB clock enable, 0 : disable, 1 : enable
 *              2) sd0_cfg_clk_en -         SDIO0 AHB clock enable
 *              3) sd1_cfg_clk_en -         SDIO1 AHB clock enable
 *              4) usb_cfg_clk_en -         USB AHB clock enable
 *              5) spi_mstr_cfg_clk_en -    SPI Master APB clock enable
 *              6) spi_slv_cfg_clk_en -     SPI Slave APB clock enable
 *              7) i3c0_cfg_clk_en -        I3C0 APB clock enable
 *              8) i3c1_cfg_clk_en -        I3C1 APB clock enable
 *              9) uart0_cfg_clk_en -       UART0 APB clock enable
 *              10) uart1_cfg_clk_en -      UART1 APB clock enable
 *              11) i2c0_mstr_cfg_clk_en -  I2C Master0 APB clock enable
 *              12) i2c1_mstr_cfg_clk_en -  I2C Master1 APB clock enable
 *              13) i2c_slv_cfg_clk_en -    I2C Slave APB clock enable
 *              14) gpio_cfg_clk_en -       I2C Slave APB clock enable
 *              15) i2s_cfg_clk_en -        I2S APB clock enable
 *              16) i2s_tx0_pclk_en -       APB clock that needs to be used internal to I2S Channel 0 TX
 *              17) i2s_tx1_pclk_en -       APB clock that needs to be used internal to I2S Channel 1 TX
 *              18) i2s_tx2_pclk_en -       APB clock that needs to be used internal to I2S Channel 2 TX
 *              19) i2s_tx3_pclk_en -       APB clock that needs to be used internal to I2S Channel 3 TX
 *              20) i2s_rx0_pclk_en -       APB clock that needs to be used internal to I2S Channel 0 RX
 *              21) i2s_rx1_pclk_en -       APB clock that needs to be used internal to I2S Channel 1 RX
 *              22) i2s_rx2_pclk_en -       APB clock that needs to be used internal to I2S Channel 2 RX
 *              23) i2s_rx3_pclk_en -       APB clock that needs to be used internal to I2S Channel 3 RX
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	xspi_cfg_clk_en	        : 1;		// 0
        uint32_t 	sd0_cfg_clk_en	        : 1;		// 1
        uint32_t 	sd1_cfg_clk_en	        : 1;		// 2
        uint32_t 	usb_cfg_clk_en	        : 1;		// 3
        uint32_t 	spi_mstr_cfg_clk_en	    : 1;		// 4
        uint32_t 	spi_slv_cfg_clk_en	    : 1;		// 5
        uint32_t 	i3c0_cfg_clk_en	        : 1;		// 6
        uint32_t 	i3c1_cfg_clk_en	        : 1;		// 7
        uint32_t 	uart0_cfg_clk_en	    : 1;		// 8
        uint32_t 	uart1_cfg_clk_en	    : 1;		// 9
        uint32_t 	i2c0_mstr_cfg_clk_en    : 1;		// 10
        uint32_t 	i2c1_mstr_cfg_clk_en	: 1;		// 11
        uint32_t 	i2c_slv_cfg_clk_en	    : 1;		// 12
        uint32_t 	gpio_cfg_clk_en	        : 1;		// 13
        uint32_t 	i2s_cfg_clk_en	        : 1;		// 14
        uint32_t 	i2s_tx0_pclk_en	        : 1;		// 15
        uint32_t 	i2s_tx1_pclk_en	        : 1;		// 16
        uint32_t 	i2s_tx2_pclk_en	        : 1;		// 17
        uint32_t 	i2s_tx3_pclk_en	        : 1;		// 18
        uint32_t 	i2s_rx0_pclk_en	        : 1;		// 19
        uint32_t 	i2s_rx1_pclk_en	        : 1;		// 20
        uint32_t 	i2s_rx2_pclk_en	        : 1;		// 21
        uint32_t 	i2s_rx3_pclk_en	        : 1;		// 22
	};
} un_clk_enable2;

/**
 * @brief   un_apb_perif_rst - Software reset trigger register, global_cfg_apb_perif_rst (0x5813068C)
 * @details Field Descriptions -
 *              1) uart0_sync_rst -        
 *              2) uart1_sync_rst -         
 *              3) i2c0_mstr_sync_rst -         
 *              4) i2c1_mstr_sync_rst -         
 *              5) i2c_slv_sync_rst -    
 *              6) i3c0_sync_rst -     
 *              7) i3c1_sync_rst -        
 *              8) spi_mstr_sync_rst -        
 *              9) spi_slv_sync_rst -       
 *              10) gpio_sync_rst -      
 *              11) i2s_sync_rst -  
 *              12) i2s_tx0_sync_rst -  
 *              13) i2s_tx1_sync_rst -    
 *              14) i2s_tx2_sync_rst -       
 *              15) i2s_tx3_sync_rst -        
 *              16) i2s_rx0_sync_rst -       
 *              17) i2s_rx1_sync_rst -       
 *              18) i2s_rx2_sync_rst -       
 *              19) i2s_rx3_sync_rst -       
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	uart0_sync_rst	        : 1;		// 0
        uint32_t 	uart1_sync_rst	        : 1;		// 1
        uint32_t 	i2c0_mstr_sync_rst      : 1;		// 2
        uint32_t 	i2c1_mstr_sync_rst      : 1;		// 3
        uint32_t 	i2c_slv_sync_rst	    : 1;		// 4
        uint32_t 	i3c0_sync_rst           : 1;		// 5
        uint32_t 	i3c1_sync_rst	        : 1;		// 6
        uint32_t 	spi_mstr_sync_rst       : 1;		// 7
        uint32_t 	spi_slv_sync_rst	    : 1;		// 8
        uint32_t 	gpio_sync_rst           : 1;		// 9
        uint32_t 	i2s_sync_rst            : 1;		// 10
        uint32_t 	i2s_tx0_sync_rst        : 1;		// 11
        uint32_t 	i2s_tx1_sync_rst        : 1;		// 12
        uint32_t 	i2s_tx2_sync_rst        : 1;		// 13
        uint32_t 	i2s_tx3_sync_rst        : 1;		// 14
        uint32_t 	i2s_rx0_sync_rst        : 1;		// 15
        uint32_t 	i2s_rx1_sync_rst        : 1;		// 16
        uint32_t 	i2s_rx2_sync_rst        : 1;		// 17
        uint32_t 	i2s_rx3_sync_rst        : 1;		// 18
	};
} un_apb_perif_rst;

/**
 * @brief   un_pll1_ctrl - PLL1 ctrl register, global_cfg_SYSPLL1_ctrlE (0x58130234)
 * @details Field Descriptions -
 *              1) postdiv0 -   Output Divider Control for PLL_FOUT0
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	postdiv0	: 4;		// 0-3
	};
} un_pll1_ctrl;

/**
 * @brief   un_pll0_ctrl - PLL0 ctrl register, global_cfg_SYSPLL0_ctrlE (0x58130210)
 * @details Field Descriptions -
 *              1) postdiv0 -   Output Divider Control for PLL_FOUT0
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	postdiv0	: 4;		// 0-3
	};
} un_pll0_ctrl;

/*
    I2S Registers Definitions
*/

/**
 * @brief   un_i2s_reg_1 - I2S register #1, I2S_REG_I2S_PCM_REG1 (0x5811E000)
 * @details Field Descriptions -
 *              1) rx_clk_frames -      Sets the frame length of WS signal for receiver in terms of bit clock cycles.
 *                                      ‘d0: 1 clock, ‘d1: 2 clocks, etc.
 *                                      This field is effective only in master mode.
 *                                      This field is effective only after ‘rx_lrck_en’ is activated.
 *              2) rx_sync_lng  -       Sets the high phase width of WS signal for receiver in terms of bit clock cycles.
 *                                      ‘d0: 1 clock, ‘d1: 2 clocks, etc.
 *                                      This field is effective only in master mode.
 *                                      This field is effective only after ‘rx_lrck_en’ is activated.
 *              3) rx_lrck_low_first -  This field can determine if a high level pulse or low level pulse is generated firstly for receiver.
 *                                      This field provided a flexibility for the first frame.
 *                                      1’b0: a high level pulse come out firstly
 *                                      1’b1: a low level pulse come out firstly
 *                                      This field is effective only after ‘rx_lrck_en’ is activated.
 *              4) rx_lrck_en -         Enables to generate WS signal for receiver in master mode. Active high.   
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	rx_clk_frames	    : 8;		// 0-7
		uint32_t    rx_sync_lng         : 8;		// 8-15
        uint32_t 	rx_lrck_low_first   : 1;		// 16
        uint32_t 	rx_lrck_en          : 1;		// 17
	};
} un_i2s_reg_1;

/**
 * @brief   un_i2s_reg_2 - I2S register #2, I2S_REG_I2S_PCM_REG2 (0x5811E004)
 * @details Field Descriptions -
 *              1) tx_clk_frames -      Sets the frame length of WS signal for transmitter in terms of bit clock cycles.
 *                                      ‘d0: 1 clock, ‘d1: 2 clocks, etc.
 *                                      This field is effective only in master mode.
 *                                      This field is effective only after ‘tx_lrck_en’ is activated.
 *              2) tx_sync_lng  -       Sets the high phase width of WS signal for transmitter in terms of bit clock cycles.
 *                                      ‘d0: 1 clock, ‘d1: 2 clocks, etc.
 *                                      This field is effective only in master mode.
 *                                      This field is effective only after ‘tx_lrck_en’ is activated.
 *              3) tx_lrck_low_first -  This field can determine if a high level pulse or low level pulse is generated firstly for transmitter.
 *                                      This field provided a flexibility for the first frame.
 *                                      1’b0: a high level pulse come out firstly
 *                                      1’b1: a low level pulse come out firstly
 *                                      This field is effective only after ‘tx_lrck_en’ is activated.
 *              4) tx_lrck_en -         Enables to generate WS signal for transmitter in master mode. Active high.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_clk_frames	    : 8;		// 0-7
		uint32_t    tx_sync_lng         : 8;		// 8-15
        uint32_t 	tx_lrck_low_first   : 1;		// 16
        uint32_t 	tx_lrck_en          : 1;		// 17
	};
} un_i2s_reg_2;

/**
 * @brief   un_i2s_reg_3 - I2S register #3, I2S_REG_I2S_PCM_REG3 (0x5811E008)
 * @details Field Descriptions -
 *              1) clk_share_en -       If set, I2S/PCM will share clock
 *                                      Due to only one BCLK pad, this feature is not supported on Tahiti.
 *                                      1’b0: share clock disable
 *                                      1’b1: share clock enable
 *              2) clk_share_with_rx -  1’b0: use tx_clk to tx/rx data
 *                                      1’b1: use rx_clk to tx/rx data
 *                                      This bit is valid only when clk_share_en=1’b1.
 *              3) lrck_share_en -      If set, I2S/PCM will share lrck
 *                                      1’b0: share lrck disable
 *                                      1’b1: share lrck enable
 *              4) lrck_share_with_rx - 1’b0: use tx_lrck to tx/rx data
 *                                      1’b1: use rx_lrck to tx/rx data
 *                                      This bit is valid only when lrck_share_en=1’b1.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	clk_share_en	    : 1;		// 0
        uint32_t 	clk_share_with_rx   : 1;		// 1
        uint32_t 	lrck_share_en	    : 1;		// 2
        uint32_t 	lrck_share_with_rx  : 1;		// 3
	};
} un_i2s_reg_3;

/**
 * @brief   un_i2s_reg_4 - I2S register #4, I2S_REG_I2S_PCM_REG4 (0x5811E00C)
 * @details Field Descriptions -
 *              1) rx_mode -        I2S mode and PCM mode have different mechanism with WS signal.
 *                                  The I2S mode is based on the edge detect of WS signal, while the PCM mode is based on a slot number.
 *                                  1’b0: I2S mode
 *                                  1’b1: PCM mode
 *                                  This field is effective only after ‘rxN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              2) rx_master -      Sets if running in master or slave mode for all the RX channels.
 *                                  1’b0: running as slave
 *                                  1’b1: running as master
 *                                  This field is applied to selection of BCLK and WS signal in clock generation block.
 *              3) rx_dstart_dly -  Sets 1-bit delay for RX channels.
 *                                  1’b0: no delay
 *                                  1’b1: delays one clock cycle
 *                                  This field is only for standard I2S (Philips) mode.
 *                                  This field is effective only after ‘rxN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              4) rx_dshift_sel -  1’b0: use tx_lrck to tx/rx data
 *                                  1’b1: use rx_lrck to tx/rx data
 *                                  This bit is valid only when lrck_share_en=1’b1.
 *              5) rx_order -       Sets which channel is received firstly for the first frame.
 *                                  1’b0: ‘left then right’ order
 *                                  1’b1: ‘right then left’ order
 *                                  This field is effective only after ‘rxN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              6) reserved0 -      reserved
 *              7) rx_lrck_pol -    The polarity of WS signal for receiver can be reversed or not based on different mode.
 *                                  1’b0: keep WS polarity
 *                                  1’b1: reverse WS polarity
 *              10) rx_sa_wdt -     Sets the sample data width of transmitter for all the RX channels.
 *                                  ‘d0: 1 bit data, ‘d1: 2 bit data, etc…
 *                                  This field is effective only after ‘rxN_en’ is activated. (N=1, 2, …, depending on which channel it is.)
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	rx_mode	        : 1;		// 0
        uint32_t 	rx_master	    : 1;		// 1
        uint32_t 	rx_dstart_dly   : 1;		// 2
        uint32_t 	rx_dshift_sel	: 1;		// 3
        uint32_t 	rx_order	    : 1;		// 4
        uint32_t 	reserved0	    : 1;		// 5
        uint32_t 	rx_lrck_pol	    : 1;		// 6
        uint32_t 	rx_sa_wdt       : 5;		// 7-11
	};
} un_i2s_reg_4;

/**
 * @brief   un_i2s_reg_6 - I2S register #6, I2S_REG_I2S_PCM_REG6 (0x5811E014)
 * @details Field Descriptions -
 *              1) rx_slot -        When running in I2S mode, sets the delay cycles relative to the edge (positive or negative) of WS signal for RX channel.
 *                                  When running in PCM mode, sets the delay cycles relative to the positive edge of WS signal for RX channel.
 *                                  ‘d0: start from the 1st cycle of rx_bclk, ‘d1: start from the 2nd cycle of rx_bclk, etc.
 *                                  Every RX channel has its own rx_slot signal. Synchronous with reg_clk domain.
 *                                  rx_slot[7:0] is for channel #0
 *                                  rx_slot[15:8] is for channel #1
 *                                  rx_slot[23:16] is for channel #2
 *                                  rx_slot[31:24] is for channel #3
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	rx_slot	        : 32;		// 0-31
	};
} un_i2s_reg_6;

/**
 * @brief   un_i2s_reg_8 - I2S register #8, I2S_REG_I2S_PCM_REG8 (0x5811E01C)
 * @details Field Descriptions -
 *              1) rx_en -          Enables to receive data for RX channel. Active high. 
 *                                  All the programmable signals must be stable before this signal is active and rx_en must be inactive before reprogramming.
 *                                  Every RX channel has its own rx_en signal. Synchronous with reg_clk domain.
 *              2) rx_mute -        Mute the I2S or PCM Receiver (all zeros will be send). Synchronous with reg_clk domain.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	rx_en	        : 4;		// 0-3
        uint32_t 	rx_mute	        : 1;		// 4
	};
} un_i2s_reg_8;

/**
 * @brief   un_i2s_reg_9 - I2S register #9, I2S_REG_I2S_PCM_REG9 (0x5811E020)
 * @details Field Descriptions -
 *              1) tx_mode -        I2S mode and PCM mode have different mechanism with WS signal.
 *                                  The I2S mode is based on the edge detect of WS signal, while the PCM mode is based on a slot number.
 *                                  1’b0: I2S mode
 *                                  1’b1: PCM mode
 *                                  This field is effective only after ‘txN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              2) tx_master -      Sets if running in master or slave mode for all the TX channels.
 *                                  1’b0: running as slave
 *                                  1’b1: running as master
 *                                  This field is applied to selection of BCLK and WS signal in clock generation block.
 *              3) tx_dstart_dly -  Sets 1-bit delay for TX channels.
 *                                  1’b0: no delay
 *                                  1’b1: delays one clock cycle
 *                                  This field is only for standard I2S (Philips) mode.
 *                                  This field is effective only after ‘txN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              4) tx_dshift_sel -  Sets if little-endian or big-endian is active.
 *                                  1’b0: MSB first on TX
 *                                  1’b1: LSB first on TX
 *                                  This field is effective only after ‘txN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              5) tx_order -       Sets which channel is transmitted firstly for the first frame.
 *                                  1’b0: ‘left then right’ order
 *                                  1’b1: ‘right then left’ order
 *                                  This field is effective only after ‘txN_en’ is activated. (N=1, 2, ..., depending on which channel it is.)
 *              6) reserved0 -      reserved
 *              7) tx_lrck_pol -    The polarity of WS signal for transmitter can be reversed or not based on different mode.
 *                                  1’b0: keep WS polarity
 *                                  1’b1: reverse WS polarity
 *              8) tx_out_en -      The data output signal will be tri-stated only under TDM mode.
 *                                  1’b0: the out data is not tristaed when not driven
 *                                  1’b1: the out data is tristated when not driven
 *              9) tdm_bi -         Enables to transmit and receive data on the same line under TDM mode.
 *                                  1’b0: the RX data and TX data is on the different line
 *                                  1’b1: the RX data and TX data is on the same line
 *              10) tx_sa_wdt -     Sets the sample data width of transmitter for TX channel1.
 *                                  ‘d0: 1 bit data, ‘d1: 2 bit data, etc…
 *                                  This field is effective only after ‘tx1_en’ is activated.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_mode	        : 1;		// 0
        uint32_t 	tx_master	    : 1;		// 1
        uint32_t 	tx_dstart_dly   : 1;		// 2
        uint32_t 	tx_dshift_sel	: 1;		// 3
        uint32_t 	tx_order	    : 1;		// 4
        uint32_t 	reserved0	    : 1;		// 5
        uint32_t 	tx_lrck_pol	    : 1;		// 6
        uint32_t 	tx_out_en	    : 1;		// 7
        uint32_t 	tdm_bi	        : 1;		// 8
        uint32_t 	tx_sa_wdt       : 5;		// 9-13
	};
} un_i2s_reg_9;

/**
 * @brief   un_i2s_reg_10 - I2S register #10, I2S_REG_I2S_PCM_REG10 (0x5811E024)
 * @details Field Descriptions -
 *              1) tx_slot -    When running in I2S mode, sets the delay cycles relative to the edge (positive or negative) of WS signal for TX channel.
 *                              When running in PCM mode, sets the delay cycles relative to the positive edge of WS signal for TX channel.
 *                              ‘d0: start from the 1st cycle of rx_bclk, ‘d1: start from the 2nd cycle of rx_bclk, etc.
 *                              Every RX channel has its own rx_slot signal. Synchronous with reg_clk domain.
 *                              tx_slot[7:0] is for channel #0
 *                              tx_slot[15:8] is for channel #1
 *                              tx_slot[23:16] is for channel #2
 *                              tx_slot[31:24] is for channel #3
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_slot	: 32;		// 0-31
	};
} un_i2s_reg_10;

/**
 * @brief   un_i2s_reg_12 - I2S register #12, I2S_REG_I2S_PCM_REG12 (0x5811E02C)
 * @details Field Descriptions -
 *              1) tx_sd_sel -  Sets which channels can transmit on this serial line.
 *                              Bit[0]: channel1 is transmitting data on this line, bit[1]: channel2 is transmitting data on this line,
 *                              bit[2]: channel3 is transmitting data on this line, etc.
 *                              Every TX SD signal has its own tx_sd_sel signal. Synchronous with reg_clk domain.
 *                              For example: M wires transporting N channels, copy N channel’s data M times through tx_sd_sel to select.
 *                              If M=3, N=6, register tx_sd_sel will be treated as [17:12], [11:6] and [5:0], each 6 bit indicates that whitch channels
 *                              will be transports by current wire. Tx_sd_sel={[6’b000000],[ 6’b000000],[ 6’b111111]}, line #1 will
 *                              transport all of these 6 channels. Tx_sd_sel={[6’b110000],[ 6’b001100],[ 6’b000011]}, line #1 will
 *                              transport #2 and #1 channel, line #2 will transport #3 and #4 channel, line #3 will transport #6 and #5 channel.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_sd_sel	: 4;		// 0-3
	};
} un_i2s_reg_12;

/**
 * @brief   un_i2s_reg_13 - I2S register #13, I2S_REG_I2S_PCM_REG13 (0x5811E030)
 * @details Field Descriptions -
 *              1) tx_en -          Enables to transmit data for TX channel*. Active high.
 *                                  [Notice] All of TX configuration fields related with TX channel* must be steady before tx_en* is active. 
 *                                  And tx_en* must be inactive before reconfiguration
 *              2) tx_mute -        Sets to mute all the TX channels (all zeros will be send).
 *              3) tx_disorder -    When INCLUDE_I2S_TX_FIFO, sets the multi channel’s TX(TX FIFO’s pop signal) independent.
 *                                  0: all of the TX channel’s FIFO should be pop when all channel’s data ready.
 *                                  1: all of the TX channel’s independent, may cause phase shift.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	tx_en	    : 4;		// 0-3
        uint32_t 	tx_mute	    : 1;		// 4
        uint32_t 	tx_disorder	: 1;		// 5
	};
} un_i2s_reg_13;

/**
 * @brief   un_i2s_reg_14 - I2S register #14, I2S_REG_I2S_PCM_REG14 (0x5811E034)
 * @details Field Descriptions -
 *              1) Chan0_Txfifo_almost_empty_thld -     If valid data entry < = threshhold , then chan0 tx fifo almost empty trigered
 *              1) reserved0 -                          reserved
 *              1) Chan1_Txfifo_almost_empty_thld -     If valid data entry < = threshhold , then chan1 tx fifo almost empty trigered
 *              1) reserved1 -                          reserved
 *              1) Chan2_Txfifo_almost_empty_thld -     If valid data entry < = threshhold , then chan2 tx fifo almost empty trigered
 *              1) reserved2 -                          reserved
 *              1) Chan3_Txfifo_almost_empty_thld -     If valid data entry < = threshhold , then chan3 tx fifo almost empty trigered
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	Chan0_Txfifo_almost_empty_thld	: 7;    // 0-6
        uint32_t 	reserved0                       : 1;    // 7
        uint32_t 	Chan1_Txfifo_almost_empty_thld	: 7;    // 8-14
        uint32_t 	reserved1                       : 1;    // 15
        uint32_t 	Chan2_Txfifo_almost_empty_thld	: 7;    // 16-22
        uint32_t 	reserved2                       : 1;    // 23
        uint32_t 	Chan3_Txfifo_almost_empty_thld	: 7;    // 24-30
	};
} un_i2s_reg_14;

/**
 * @brief   un_i2s_reg_15 - I2S register #15, I2S_REG_I2S_PCM_REG15 (0x5811E038)
 * @details Field Descriptions -
 *              1) Chan0_Txfifo_pop_thld -  If valid data entry >= threshhold , then tx datapath can pop data from chan0 tx fifo.
 *              1) reserved0 -              reserved
 *              1) Chan1_Txfifo_pop_thld -  If valid data entry >= threshhold , then tx datapath can pop data from chan1 tx fifo.
 *              1) reserved1 -              reserved
 *              1) Chan2_Txfifo_pop_thld -  If valid data entry >= threshhold , then tx datapath can pop data from chan2 tx fifo.
 *              1) reserved2 -              reserved
 *              1) Chan3_Txfifo_pop_thld -  If valid data entry >= threshhold , then tx datapath can pop data from chan3 tx fifo.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	Chan0_Txfifo_pop_thld	: 7;    // 0-6
        uint32_t 	reserved0	            : 1;    // 7
        uint32_t 	Chan1_Txfifo_pop_thld	: 7;    // 8-14
        uint32_t 	reserved1	            : 1;    // 15
        uint32_t 	Chan2_Txfifo_pop_thld	: 7;    // 16-22
        uint32_t 	reserved2               : 1;    // 23
        uint32_t 	Chan3_Txfifo_pop_thld	: 7;    // 24-30
	};
} un_i2s_reg_15;

/**
 * @brief   un_i2s_reg_16 - I2S register #16, I2S_REG_I2S_PCM_REG16 (0x5811E03C)
 * @details Field Descriptions -
 *              1) Chan0_Rxfifo_almostfull_thld -       If valid data entry >= threshhold , then ‘almost full’ state reported
 *              1) reserved0 -                          reserved
 *              1) Chan1_Rxfifo_almostfull_thld -       If valid data entry >= threshhold , then ‘almost full’ state reported
 *              1) reserved1 -                          reserved
 *              1) Chan2_Rxfifo_almostfull_thld -       If valid data entry >= threshhold , then ‘almost full’ state reported
 *              1) reserved2 -                          reserved
 *              1) Chan3_Rxfifo_almostfull_thld -       If valid data entry >= threshhold , then ‘almost full’ state reported
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	Chan0_Rxfifo_almostfull_thld	: 7;    // 0-6
        uint32_t 	reserved0                       : 1;    // 7
        uint32_t 	Chan1_Rxfifo_almostfull_thld	: 7;    // 8-14
        uint32_t 	reserved1	                    : 1;    // 15
        uint32_t 	Chan2_Rxfifo_almostfull_thld	: 7;    // 16-22
        uint32_t 	reserved2	                    : 1;    // 23
        uint32_t 	Chan3_Rxfifo_almostfull_thld	: 7;    // 24-30
	};
} un_i2s_reg_16;

/**
 * @brief   un_i2s_reg_17 - I2S register #17, I2S_REG_I2S_PCM_REG17 (0x5811E040)
 * @details Field Descriptions -
 *              1) Chan0_Rxfifo_rdValid_thld -  If valid data entry >= threshhold , then ‘ rd channel valid ’ state reported
 *              1) reserved0 -                  reserved
 *              1) Chan1_Rxfifo_rdValid_thld -  If valid data entry >= threshhold , then ‘ rd channel valid ’ state reported
 *              1) reserved1 -                  reserved
 *              1) Chan2_Rxfifo_rdValid_thld -  If valid data entry >= threshhold , then ‘ rd channel valid ’ state reported
 *              1) reserved2 -                  reserved
 *              1) Chan3_Rxfifo_rdValid_thld -  If valid data entry >= threshhold , then ‘ rd channel valid ’ state reported
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	Chan0_Rxfifo_rdValid_thld	: 7;    // 0-6
        uint32_t 	reserved0                   : 1;    // 7
        uint32_t 	Chan1_Rxfifo_rdValid_thld	: 7;    // 8-14
        uint32_t 	reserved1	                : 1;    // 15
        uint32_t 	Chan2_Rxfifo_rdValid_thld	: 7;    // 16-22
        uint32_t 	reserved2	                : 1;    // 23
        uint32_t 	Chan3_Rxfifo_rdValid_thld	: 7;    // 24-30
	};
} un_i2s_reg_17;

/**
 * @brief   un_i2s_reg_irq_en - I2S register IRQ Enable, I2S_REG_I2S_IRQ_EN (0x5811E044)
 * @details Field Descriptions -
 *              1) irq_rx_chan_full_en -            Interrupt enable of rx channels fifo is full, active high.
 *                                                  bit0 : enable the interrupt of rx channel0 full
 *                                                  bit1 : enable the interrupt of rx channel1 full
 *                                                  bit2 : enable the interrupt of rx channel2 full
 *                                                  bit3 : enable the interrupt of rx channel3 full
 *              2) irq_rx_chan_almost_full_en -     Interrupt enable of rx channels fifo is almost full, active high.
 *                                                  bit0 : enable the interrupt of rx channel0 almost full
 *                                                  bit1 : enable the interrupt of rx channel1 almost full
 *                                                  bit2 : enable the interrupt of rx channel2 almost full
 *                                                  bit3 : enable the interrupt of rx channel3 almost full
 *              3) irq_rx_chan_empty_en -           Interrupt enable of rx channels fifo is empty, active high.
 *                                                  bit0 : enable the interrupt of rx channel0 empty
 *                                                  bit1 : enable the interrupt of rx channel1 empty
 *                                                  bit2 : enable the interrupt of rx channel2 empty
 *                                                  bit3 : enable the interrupt of rx channel3 empty
 *              4) irq_tx_chan_empty_en -           Interrupt enable of tx channels fifo is empty, active high.
 *                                                  bit0 : enable the interrupt of tx channel0 empty
 *                                                  bit1 : enable the interrupt of tx channel1 empty
 *                                                  bit2 : enable the interrupt of tx channel2 empty
 *                                                  bit3 : enable the interrupt of tx channel3 empty
 *              5) irq_tx_chan_almost_empty_en -    Interrupt enable of tx channels fifo is almost empty, active high.
 *                                                  bit0 : enable the interrupt of tx channel0 almost empty
 *                                                  bit1 : enable the interrupt of tx channel1 almost empty
 *                                                  bit2 : enable the interrupt of tx channel2 almost empty
 *                                                  bit3 : enable the interrupt of tx channel3 almost empty
 *              6) irq_tx_chan_full_en -            Interrupt enable of tx channels fifo is full ,active high.
 *                                                  bit0 : enable the interrupt of tx channel0 is full
 *                                                  bit1 : enable the interrupt of tx channel1 is full
 *                                                  bit2 : enable the interrupt of tx channel2 is full
 *                                                  bit3 : enable the interrupt of tx channel3 is full
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	irq_rx_chan_full_en         : 4;		// 0-3
        uint32_t 	irq_rx_chan_almost_full_en  : 4;		// 4-7
        uint32_t 	irq_rx_chan_empty_en        : 4;		// 8-11
        uint32_t 	irq_tx_chan_empty_en        : 4;		// 12-15
        uint32_t 	irq_tx_chan_almost_empty_en : 4;		// 16-19
        uint32_t 	irq_tx_chan_full_en         : 4;		// 20-23
	};
} un_i2s_reg_irq_en;

/**
 * @brief   un_i2s_reg_irq_state - I2S register IRQ State, I2S_REG_I2S_IRQ_STATE (0x5811E048)
 * @details Field Descriptions -
 *              1) irq_rx_chan_full -           Interrupt of rx channels fifo is full, after masked. Active high. 
 *                                              bit0 : the interrupt of rx channel0 full
 *                                              bit1 : the interrupt of rx channel1 full 
 *                                              bit2 : the interrupt of rx channel2 full
 *                                              bit3 : the interrupt of rx channel3 full
 *              2) irq_rx_chan_almost_full -    Interrupt of rx channels fifo is almost full, after masked. Active high.
 *                                              bit0 : the interrupt of rx channel0 almost full
 *                                              bit1 : the interrupt of rx channel1 almost full
 *                                              bit2 : the interrupt of rx channel2 almost full
 *                                              bit3 : the interrupt of rx channel3 almost full
 *              3) irq_rx_chan_empty -          Interrupt of rx channels fifo is empty, after masked. Active high.
 *                                              bit0 : the interrupt of rx channel0 empty
 *                                              bit1 : the interrupt of rx channel1 empty
 *                                              bit2 : the interrupt of rx channel2 empty
 *                                              bit3 : the interrupt of rx channel3 empty
 *              4) irq_tx_chan_empty -          Interrupt of tx channels fifo is empty, after masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 empty
 *                                              bit1 : the interrupt of tx channel1 empty
 *                                              bit2 : the interrupt of tx channel2 empty
 *                                              bit3 : the interrupt of tx channel3 empty
 *              5) irq_tx_chan_almost_empty -   Interrupt of tx channels fifo is almost empty, after masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 almost empty
 *                                              bit1 : the interrupt of tx channel1 almost empty
 *                                              bit2 : the interrupt of tx channel2 almost empty
 *                                              bit3 : the interrupt of tx channel3 almost empty
 *              6) irq_tx_chan_full -           Interrupt of tx channels fifo is full , after masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 is full
 *                                              bit1 : the interrupt of tx channel1 is full
 *                                              bit2 : the interrupt of tx channel2 is full
 *                                              bit3 : the interrupt of tx channel3 is full
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	irq_rx_chan_full	        : 4;		// 0-3
        uint32_t 	irq_rx_chan_almost_full	    : 4;		// 4-7
        uint32_t 	irq_rx_chan_empty	        : 4;		// 8-11
        uint32_t 	irq_tx_chan_empty	        : 4;		// 12-15
        uint32_t 	irq_tx_chan_almost_empty    : 4;		// 16-19
        uint32_t 	irq_tx_chan_full	        : 4;		// 20-23
	};
} un_i2s_reg_irq_state;

/**
 * @brief   un_i2s_reg_irq_state_raw - I2S register IRQ State Raw, I2S_REG_I2S_IRQ_STATE_RAW (0x5811E04C)
 * @details Field Descriptions -
 *              1) irq_rx_chan_full -           Interrupt of rx channels fifo is full, before masked. Active high. 
 *                                              bit0 : the interrupt of rx channel0 full
 *                                              bit1 : the interrupt of rx channel1 full 
 *                                              bit2 : the interrupt of rx channel2 full
 *                                              bit3 : the interrupt of rx channel3 full
 *              2) irq_rx_chan_almost_full -    Interrupt of rx channels fifo is almost full, before masked. Active high.
 *                                              bit0 : the interrupt of rx channel0 almost full
 *                                              bit1 : the interrupt of rx channel1 almost full
 *                                              bit2 : the interrupt of rx channel2 almost full
 *                                              bit3 : the interrupt of rx channel3 almost full
 *              3) irq_rx_chan_empty -          Interrupt of rx channels fifo is empty, before masked. Active high.
 *                                              bit0 : the interrupt of rx channel0 empty
 *                                              bit1 : the interrupt of rx channel1 empty
 *                                              bit2 : the interrupt of rx channel2 empty
 *                                              bit3 : the interrupt of rx channel3 empty
 *              4) irq_tx_chan_empty -          Interrupt of tx channels fifo is empty, before masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 empty
 *                                              bit1 : the interrupt of tx channel1 empty
 *                                              bit2 : the interrupt of tx channel2 empty
 *                                              bit3 : the interrupt of tx channel3 empty
 *              5) irq_tx_chan_almost_empty -   Interrupt of tx channels fifo is almost empty, before masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 almost empty
 *                                              bit1 : the interrupt of tx channel1 almost empty
 *                                              bit2 : the interrupt of tx channel2 almost empty
 *                                              bit3 : the interrupt of tx channel3 almost empty
 *              6) irq_tx_chan_full -           Interrupt of tx channels fifo is full , before masked. Active high.
 *                                              bit0 : the interrupt of tx channel0 is full
 *                                              bit1 : the interrupt of tx channel1 is full
 *                                              bit2 : the interrupt of tx channel2 is full
 *                                              bit3 : the interrupt of tx channel3 is full
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	irq_rx_chan_full	        : 4;		// 0-3
        uint32_t 	irq_rx_chan_almost_full	    : 4;		// 4-7
        uint32_t 	irq_rx_chan_empty	        : 4;		// 8-11
        uint32_t 	irq_tx_chan_empty	        : 4;		// 12-15
        uint32_t 	irq_tx_chan_almost_empty    : 4;		// 16-19
        uint32_t 	irq_tx_chan_full	        : 4;		// 20-23
	};
} un_i2s_reg_irq_state_raw;

/**
 * @brief   un_i2s_reg_audio_data_source -
 * @details Field Descriptions -
 *              1) data_source_audio_source_sel -  from i2s FIFO or DDF output.
 */
typedef union
{
	uint32_t value;
	struct
	{
		uint32_t 	data_source_audio_source_sel	        : 1;		//0-1
	};
} un_i2s_reg_audio_data_source;

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

void i2s_record_cb(uint32_t* p_buffer, uint32_t buf_len);
void i2s_transmit_cb(uint32_t* p_buffer, uint32_t buf_len);
void i2s_sine_test_cb(uint32_t* p_buffer, uint32_t buf_len);
void i2s_stream_rx_usb_cb(uint32_t* p_buffer, uint32_t buf_len);

#ifdef __cplusplus
}
#endif

#endif	// _I2S_INTERNAL_H_
