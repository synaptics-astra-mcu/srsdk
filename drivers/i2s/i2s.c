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
 * @file    i2s.c
 *
 * @brief   This file contains the implementation of the I2S driver
 *
 * @details 
 */


//****************************** Include files *********************************

#include "i2s.h"
#include "i2s_internal.h"
#include "Driver_Common.h"									// from CMSIS-Drivers pack

#include "i2s_registers.h"
#include "global_registers.h"
#include "dev_common.h"
#if CONFIG_MODULE_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_MODULE_LOGGER_ENABLED
#include "pinmux.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED
#include "gear1_cfg.h"
#include "global.h"
#include "../fw_include/sr100_memmap.h"
#include"lps_g1_regs_registers.h"
#include "aon_main_registers.h"
#if CONFIG_MODULE_USB_ENABLED
	#include "usb.h"
	#include "usb_cdc.h"
#endif //CONFIG_MODULE_USB_ENABLED


//*************************** Variable Definitions *****************************


/**
 * Local variables
 */

static st_i2s_config i2s_config = {0};
static st_i2s_status i2s_status = {I2S_STATUS_UNINITIALIZED, I2S_STATUS_UNINITIALIZED};
static uint32_t i2s_tx_buff[I2S_MAX_CHANNELS * I2S_FIFO_32_SIZE];
static uint32_t i2s_rx_buff[I2S_MAX_CHANNELS * I2S_FIFO_32_SIZE];

__attribute__((section(".bss.NoInit.i2s_recording"))) uint32_t i2s_recording_buff[I2S_RECORDING_SIZE];
static uint32_t i2s_recording_count = 0;

#if CONFIG_MODULE_USB_ENABLED
	static uint32_t i2s_stream_count = 0;
	static uint32_t i2s_stream_samples = 0;
#endif

static uint32_t* i2s_transmit_buff;
static uint32_t i2s_transmit_size = 0;
static uint32_t i2s_transmit_count = 0;

#if I2S_INJECTION_TEST
static uint32_t i2s_injection_channel_0_index = 0;
static uint32_t i2s_injection_channel_1_index = 0;

static unsigned int i2s_injection_data_channel_0[] =
{
    #include "app_audio/Lib/BitExactDebug/TxIn1_Injection_flipped_2nd.txt" // Specify data file to inject & update I2S_INJECTION_SIZE define
};

static unsigned int i2s_injection_data_channel_1[] =
{
    #include "app_audio/Lib/BitExactDebug/TxIn2_Injection_flipped_2nd.txt" // Specify data file to inject & update I2S_INJECTION_SIZE define
};
#endif

static uint32_t i2s_sine_index = 0;
static unsigned int i2s_sinewav[][I2S_SINE_SIZE] = 
{
    //8 bit
    {
        0x00000000,  0x00000000,  0x11000000,  0x11000000,
        0x21000000,  0x21000000,  0x31000000,  0x31000000,
        0x40000000,  0x40000000,  0x4E000000,  0x4E000000,
        0x5B000000,  0x5B000000,  0x66000000,  0x66000000,
        0x6F000000,  0x6F000000,  0x76000000,  0x76000000,
        0x7C000000,  0x7C000000,  0x7F000000,  0x7F000000,
        0x80000000,  0x80000000,  0x7F000000,  0x7F000000,
        0x7C000000,  0x7C000000,  0x76000000,  0x76000000,
        0x6F000000,  0x6F000000,  0x66000000,  0x66000000,
        0x5B000000,  0x5B000000,  0x4E000000,  0x4E000000,
        0x40000000,  0x40000000,  0x31000000,  0x31000000,
        0x21000000,  0x21000000,  0x11000000,  0x11000000,
        0x00000000,  0x00000000,  0xEF000000,  0xEF000000,
        0xDF000000,  0xDF000000,  0xCF000000,  0xCF000000,
        0xC0000000,  0xC0000000,  0xB2000000,  0xB2000000,
        0xA5000000,  0xA5000000,  0x9A000000,  0x9A000000,
        0x91000000,  0x91000000,  0x8A000000,  0x8A000000,
        0x84000000,  0x84000000,  0x81000000,  0x81000000,
        0x80000000,  0x80000000,  0x81000000,  0x81000000,
        0x84000000,  0x84000000,  0x8A000000,  0x8A000000,
        0x91000000,  0x91000000,  0x9A000000,  0x9A000000,
        0xA5000000,  0xA5000000,  0xB2000000,  0xB2000000,
        0xC0000000,  0xC0000000,  0xCF000000,  0xCF000000,
        0xDF000000,  0xDF000000,  0xEF000000,  0xEF000000,
    },
    //16 bit
    {
        0x00000000,  0x00000000,  0x0D5D0000,  0x0D5D0000,
        0x1A800000,  0x1A800000,  0x272F0000,  0x272F0000,
        0x33330000,  0x33330000,  0x3E560000,  0x3E560000,
        0x48680000,  0x48680000,  0x513D0000,  0x513D0000,
        0x58AE0000,  0x58AE0000,  0x5E9A0000,  0x5E9A0000,
        0x62E90000,  0x62E90000,  0x65860000,  0x65860000,
        0x66660000,  0x66660000,  0x65860000,  0x65860000,
        0x62E90000,  0x62E90000,  0x5E9A0000,  0x5E9A0000,
        0x58AE0000,  0x58AE0000,  0x513D0000,  0x513D0000,
        0x48680000,  0x48680000,  0x3E560000,  0x3E560000,
        0x33330000,  0x33330000,  0x272F0000,  0x272F0000,
        0x1A800000,  0x1A800000,  0x0D5D0000,  0x0D5D0000,
        0x00000000,  0x00000000,  0xF2A20000,  0xF2A20000,
        0xE57F0000,  0xE57F0000,  0xD8D00000,  0xD8D00000,
        0xCCCC0000,  0xCCCC0000,  0xC1A90000,  0xC1A90000,
        0xB7970000,  0xB7970000,  0xAEC20000,  0xAEC20000,
        0xA7510000,  0xA7510000,  0xA1650000,  0xA1650000,
        0x9D160000,  0x9D160000,  0x9A790000,  0x9A790000,
        0x99990000,  0x99990000,  0x9A790000,  0x9A790000,
        0x9D160000,  0x9D160000,  0xA1650000,  0xA1650000,
        0xA7510000,  0xA7510000,  0xAEC20000,  0xAEC20000,
        0xB7970000,  0xB7970000,  0xC1A90000,  0xC1A90000,
        0xCCCC0000,  0xCCCC0000,  0xD8D00000,  0xD8D00000,
        0xE57F0000,  0xE57F0000,  0xF2A20000,  0xF2A20000,
    },
    //24 bit
    {
        0x00000000,  0x00000000,  0x0D5DAA00,  0x0D5DAA00,
        0x1A80C900,  0x1A80C900,  0x272FD100,  0x272FD100,
        0x33333300,  0x33333300,  0x3E565100,  0x3E565100,
        0x48686200,  0x48686200,  0x513D4800,  0x513D4800,
        0x58AE5600,  0x58AE5600,  0x5E9AF200,  0x5E9AF200,
        0x62E92A00,  0x62E92A00,  0x65862200,  0x65862200,
        0x66666600,  0x66666600,  0x65862200,  0x65862200,
        0x62E92A00,  0x62E92A00,  0x5E9AF200,  0x5E9AF200,
        0x58AE5600,  0x58AE5600,  0x513D4800,  0x513D4800,
        0x48686200,  0x48686200,  0x3E565100,  0x3E565100,
        0x33333300,  0x33333300,  0x272FD100,  0x272FD100,
        0x1A80C900,  0x1A80C900,  0x0D5DAA00,  0x0D5DAA00,
        0x00000000,  0x00000000,  0xF2A25600,  0xF2A25600,
        0xE57F3700,  0xE57F3700,  0xD8D02F00,  0xD8D02F00,
        0xCCCCCD00,  0xCCCCCD00,  0xC1A9AF00,  0xC1A9AF00,
        0xB7979E00,  0xB7979E00,  0xAEC2B800,  0xAEC2B800,
        0xA751AA00,  0xA751AA00,  0xA1650E00,  0xA1650E00,
        0x9D16D600,  0x9D16D600,  0x9A79DE00,  0x9A79DE00,
        0x99999A00,  0x99999A00,  0x9A79DE00,  0x9A79DE00,
        0x9D16D600,  0x9D16D600,  0xA1650E00,  0xA1650E00,
        0xA751AA00,  0xA751AA00,  0xAEC2B800,  0xAEC2B800,
        0xB7979E00,  0xB7979E00,  0xC1A9AF00,  0xC1A9AF00,
        0xCCCCCD00,  0xCCCCCD00,  0xD8D02F00,  0xD8D02F00,
        0xE57F3700,  0xE57F3700,  0xF2A25600,  0xF2A25600
    }
};

/**
 * Global variables
 */
un_i2s_reg_audio_data_source i2sAudioSel = {0};
uint16_t g_audio_src = 0;

//**************************** Function definitions ****************************

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

#if I2S_DRIVER_DEBUG
#define i_gpio_0_DW_apb_gpio_addr_block_BaseAddress 0x58110000
#define i_gpio_0_GPIO_SWPORTA_DR                                          (i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x0)
#define i_gpio_0_GPIO_SWPORTA_DDR                                         (i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x4)
void enable_GPIO(uint32_t gpio_num)
{
       uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR;
 
       *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR = reg_value | (1<<gpio_num);      //0x1 (OUT): Output Direction
}
 
void toggle_GPIO(uint32_t gpio_num)
{
       volatile uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR;
 
       reg_value ^= 1 << gpio_num;
       *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR = reg_value;
}
#endif

/**
 * @brief	Configure all of the relevant global registers for the I2S driver
 * @param	i2s_init_cfg - i2s initialization configuration set by the user
 * @return	None
 */
static void i2s_config_global_regs(st_i2s_init* p_i2s_init_cfg)
{
    un_i2s_perif_ctrl i2s_perif_ctrl = {0};
    un_i2s_ctrl i2s_ctrl = {0};
    un_i2s_reg_3 reg3 = {0};
    un_i2s_reg_3 reg3_check = {0};
    un_i2s_master_bclk_ctrl i2s_master_bclk_ctrl = {0};
    un_i2s_master_bclk_ctrl i2s_master_bclk_ctrl_current;
    un_clk_switch clk_switch = {0};
    un_pll0_ctrl pll0_ctrl = {0};
    un_pll1_ctrl pll1_ctrl = {0};
    un_clk_enable2 clk_enable2 = {0};
    un_apb_perif_rst apb_perif_rst = {0};
    un_i2s_reg_irq_state reg_irq = {0};

    // Reset I2S to prevent IRQs to be stuck from previous runs
    apb_perif_rst.i2s_sync_rst = 1;
    apb_perif_rst.i2s_tx0_sync_rst = 1;
    apb_perif_rst.i2s_tx1_sync_rst = 1;
    apb_perif_rst.i2s_tx2_sync_rst = 1;
    apb_perif_rst.i2s_tx3_sync_rst = 1;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET, apb_perif_rst.value);

    pll0_ctrl.value = hw_reg_read(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_OFFSET);
    pll1_ctrl.value = hw_reg_read(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_OFFSET);


    if ( (pll0_ctrl.value != 2) || (pll1_ctrl.value != 2) )
    {
        clk_switch.syspll0_sw_bypass = 1;
        clk_switch.syspll1_sw_bypass = 1;

        pll0_ctrl.value = hw_reg_read(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_OFFSET);
        pll1_ctrl.value = hw_reg_read(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_OFFSET);


        if (pll0_ctrl.value != 2)
        {
         	hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_OFFSET, 2); //postdiv0 2
        }
        if (pll1_ctrl.value != 2)
        {
        	hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_OFFSET, 2); //postdiv0 2
        }

        clk_switch.syspll0_sw_bypass = 0;
        clk_switch.syspll1_sw_bypass = 0;
    }


    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, AUDIO_CLK_SRC, 0);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, AUDIO_CLK_ENABLE, 1);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, I2S_CLK_EN, 1);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_AUDIO_CLK, I2S_CLK_DIV_EN, 1);

    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_I2S_DIV, I2S_CLK_DIV_INT, I2S_48_BCLK);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_I2S_DIV, I2S_CLK_DIV_FRAC, I2S_DIV_FRAC_1);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_SOF_CTL, CLEAR_SOF_PHASE_COUNT, 0);
    HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_SOF_CTL, I2S_DIV_CFG_UPD, 1);

    /*
       global_cfg_I2S_MSTR_BCLK_CTRL (0x581307A8)
       I2S Master mode BCLK generation control
   */
    i2s_master_bclk_ctrl.bclk_div_en = 1;
    i2s_master_bclk_ctrl.clkin_sel = 0; // 0: syspll0_fout, 1: syspll1_fout, 2/3: XTAL24M
    switch (i2s_config.clk)
    {
    case I2S_48k:
        i2s_master_bclk_ctrl.div_val = I2S_48_BCLK;
        break;
    case I2S_44_1k:
        i2s_master_bclk_ctrl.div_val = I2S_44_1_BCLK;
        break;
    case I2S_16k:
        i2s_master_bclk_ctrl.div_val = I2S_16_BCLK;
        break;
    case I2S_8k:
        i2s_master_bclk_ctrl.div_val = I2S_8_BCLK;
        break;
    default:
        i2s_master_bclk_ctrl.div_val = I2S_48_BCLK;
    }


    i2s_master_bclk_ctrl_current.value = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_I2S_MSTR_BCLK_CTRL_OFFSET);

    if (i2s_master_bclk_ctrl_current.value != i2s_master_bclk_ctrl.value)
    {
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2S_MSTR_BCLK_CTRL_OFFSET, i2s_master_bclk_ctrl.value);
    }

    /*
        global_cfg_PERIF_I2S_CTRL (0x58130A74)
        Selects LRCK RX to LRCK (FSYNC) Pad
        0: LRCK TX
        1: LRCK RX
    */
    i2s_perif_ctrl.lrck_sel_rx_out = 0;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_I2S_CTRL_OFFSET, i2s_perif_ctrl.value); // Bclk in I2S PAD, getting Rx bclk out when RX is stand alone master

    // Assign I2S pins
    pinmux_set_pin_function(I2S_DI, I2S_DI__I2S_DI);
    pinmux_set_pin_function(I2S_DO, I2S_DO__I2S_DO);
    pinmux_set_pin_function(I2S_FSYNC, I2S_FSYNC__I2S_FSYNC);
    pinmux_set_pin_function(I2S_BCLK, I2S_BCLK__I2S_BCLK);

    clk_enable2.value = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_CLK_ENABLE2_OFFSET);
    clk_enable2.gpio_cfg_clk_en = 1;
    clk_enable2.i2s_cfg_clk_en = 1;
    clk_enable2.i2s_tx0_pclk_en = 1;
    clk_enable2.i2s_tx1_pclk_en = 1;
    clk_enable2.i2s_tx2_pclk_en = 1;
    clk_enable2.i2s_tx3_pclk_en = 1;
    clk_enable2.i2s_rx0_pclk_en = 1;
    clk_enable2.i2s_rx1_pclk_en = 1;
    clk_enable2.i2s_rx2_pclk_en = 1;
    clk_enable2.i2s_rx3_pclk_en = 1;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_CLK_ENABLE2_OFFSET, clk_enable2.value);

    // TODO: Check if compiler optimizes this into 1 line or not

    /*
        global_cfg_I2S_CTRL (0x581307AC)
        I2S Master mode BCLK generation control
    */
    i2s_ctrl.tx_enable = 1; // Enable I2S TX BCLK
    i2s_ctrl.rx_enable = 1; // Enable I2S RX BCLK
    i2s_ctrl.tx_pol = 0;
    i2s_ctrl.rx_pol = 0;
    i2s_ctrl.tx_lrck_pol = 0;
    i2s_ctrl.rx_bclk_rst = 0;
    i2s_ctrl.tx_bclk_rst = 0;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2S_CTRL_OFFSET, i2s_ctrl.value);
  

    // LRCK will be shared by tx, not BCLK due to one BCLK pad
    reg3.clk_share_en  = 0;
    reg3.clk_share_with_rx  = 0;
    reg3.lrck_share_en  = 1;
    reg3.lrck_share_with_rx  = 0;

    reg3_check.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG3_OFFSET);

    if (reg3_check.value != reg3.value)
    {
        hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG3_OFFSET, reg3.value);
    }

    // Clear any leftover interrupts from previous runs
    reg_irq.irq_rx_chan_full = 0xf;
    reg_irq.irq_rx_chan_almost_full = 0xf;
    reg_irq.irq_rx_chan_empty = 0xf;
    reg_irq.irq_tx_chan_empty = 0xf;
    reg_irq.irq_tx_chan_almost_empty = 0xf;
    reg_irq.irq_tx_chan_full = 0xf;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_OFFSET, reg_irq.value); 
    
    //audio source
    if (g_audio_src == 1)
    {
        i2sAudioSel.value = hw_reg_read(MEMMAP_I2S_REG_BASE+I2S_I2S_REG_AUDIO_DATA_SOURCE_OFFSET);
        i2sAudioSel.data_source_audio_source_sel = 1;
        hw_reg_write(MEMMAP_I2S_REG_BASE+I2S_I2S_REG_AUDIO_DATA_SOURCE_OFFSET,i2sAudioSel.value);
    }
}

/**
 * @brief	Configure all of the relevant I2S IP registers for the TX
 * @param	None
 * @return	None
 */
static void i2s_config_tx(void)
{
    un_i2s_reg_2 reg2 = {0};
    un_i2s_reg_9 reg9 = {0};
    un_i2s_reg_10 reg10 = {0};
    un_i2s_reg_12 reg12 = {0};
    un_i2s_reg_14 reg14 = {0};
    
    // Set the frame length of WS signal for tx (in terms of bit clock cycles)
    if (i2s_config.i2s_tx.mode == I2S_MODE_TDM)
    {
        reg2.tx_clk_frames = (TDM_TX_DEFAULT_SYNC_LEN * i2s_config.i2s_tx.num_of_channels) - 1;
    }
    else
    {
        reg2.tx_clk_frames = (I2S_DEFAULT_SYNC_LEN * i2s_config.i2s_tx.num_of_channels) - 1;
    }

    // Set the high phase width of WS signal for tx (in terms of bit clock cycles)
    if (i2s_config.i2s_tx.mode != I2S_MODE_PCM)
    {
        if (i2s_config.i2s_tx.mode == I2S_MODE_TDM)
        {
            reg2.tx_sync_lng = (TDM_TX_DEFAULT_SYNC_LEN * (i2s_config.i2s_tx.num_of_channels / 2)) - 1;
        }
        else
        {
            reg2.tx_sync_lng = (I2S_DEFAULT_SYNC_LEN * (i2s_config.i2s_tx.num_of_channels / 2)) - 1;
        }
    }

    reg2.tx_lrck_low_first = 0; // A high level pulse comes out first for LRCK
    reg2.tx_lrck_en = 1;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG2_OFFSET, reg2.value);

    reg9.tx_mode        = (i2s_config.i2s_tx.mode != I2S_MODE_I2S) ? 1 : 0;
    reg9.tx_master      = i2s_config.i2s_tx.control;
    reg9.tx_dstart_dly  = (i2s_config.i2s_tx.mode == I2S_MODE_I2S) ? 1 : 0;
    reg9.tx_dshift_sel  = 0;
    reg9.tx_order       = 0;
    reg9.reserved0      = 0;
    reg9.tx_lrck_pol    = 0;
    reg9.tx_out_en      = 1;
    reg9.tdm_bi         = 0;
    reg9.tx_sa_wdt      = i2s_config.i2s_tx.bit_depth - 1;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG9_OFFSET, reg9.value);

    reg10.tx_slot = 0;
    if (i2s_config.i2s_tx.mode != I2S_MODE_I2S)
    {
        reg10.tx_slot |= ((i2s_config.i2s_tx.num_of_channels > 1) ? (((TDM_TX_DEFAULT_SYNC_LEN))<< 0x08) : 0);
        reg10.tx_slot |= ((i2s_config.i2s_tx.num_of_channels > 2) ? (((TDM_TX_DEFAULT_SYNC_LEN * 2))<< 0x10) : 0);
        reg10.tx_slot |= ((i2s_config.i2s_tx.num_of_channels > 3) ? (((TDM_TX_DEFAULT_SYNC_LEN * 3)) << 0x18) : 0);
    }
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG10_OFFSET, reg10.value);

    reg12.tx_sd_sel = I2S_SD_SEL(i2s_config.i2s_tx.num_of_channels);
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG12_OFFSET, reg12.value);

    reg14.Chan0_Txfifo_almost_empty_thld  = I2S_DEFAULT_TX_ALMOST_EMPTY;
    reg14.Chan1_Txfifo_almost_empty_thld  = (i2s_config.i2s_tx.num_of_channels > 1) ? I2S_DEFAULT_TX_ALMOST_EMPTY : 0;
    reg14.Chan2_Txfifo_almost_empty_thld  = (i2s_config.i2s_tx.num_of_channels > 2) ? I2S_DEFAULT_TX_ALMOST_EMPTY : 0;
    reg14.Chan3_Txfifo_almost_empty_thld  = (i2s_config.i2s_tx.num_of_channels > 3) ? I2S_DEFAULT_TX_ALMOST_EMPTY : 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG14_OFFSET, reg14.value);
}

/**
 * @brief	Start the I2S TX path
 * @param	None
 * @return	None
 */
static void i2s_start_tx(void)
{
    un_i2s_reg_13 reg13 = {0};
    un_i2s_reg_irq_en reg_irq_en = {0};

    reg_irq_en.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET);
    reg_irq_en.irq_tx_chan_full_en = 0;
    reg_irq_en.irq_tx_chan_almost_empty_en = 3;
    reg_irq_en.irq_tx_chan_empty_en = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET, reg_irq_en.value);

    reg13.tx_en = 3;
    reg13.tx_mute = 0;
    reg13.tx_disorder = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG13_OFFSET, reg13.value);
}

/**
 * @brief	See full documentation in i2s.h
 */
static void i2s_stop_tx(void)
{
    un_i2s_ctrl i2s_ctrl = {0};
    un_i2s_reg_2 reg2 = {0};
    un_i2s_reg_13 reg13 = {0};
    un_i2s_reg_irq_en reg_irq_en = {0};

    reg13.tx_en = 0;
    reg13.tx_mute = 0;
    reg13.tx_disorder = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG13_OFFSET, reg13.value);

    reg_irq_en.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET);
    reg_irq_en.irq_tx_chan_full_en = 0;
    reg_irq_en.irq_tx_chan_almost_empty_en = 0;
    reg_irq_en.irq_tx_chan_empty_en = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET, reg_irq_en.value);

    reg2.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG1_OFFSET);
    reg2.tx_lrck_en  = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG1_OFFSET, reg2.value);

    i2s_ctrl.value = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_I2S_CTRL_OFFSET);
    i2s_ctrl.tx_enable = 0;
    hw_reg_write(I2S_BASE_ADDRESS + GLOBAL_I2S_CTRL_OFFSET, i2s_ctrl.value);
}

/**
 * @brief	Configure all of the relevant I2S IP registers for the RX
 * @param	None
 * @return	None
 */
static void i2s_config_rx(void)
{
    un_i2s_reg_1 reg1 = {0};
    un_i2s_reg_4 reg4 = {0};
    un_i2s_reg_6 reg6 = {0};
    un_i2s_reg_16 reg16 = {0};

    if (i2s_config.i2s_rx.mode == I2S_MODE_TDM)
    {
        reg1.rx_clk_frames = (TDM_RX_DEFAULT_SYNC_LEN * i2s_config.i2s_rx.num_of_channels) -1;
    }
    else
    {
        reg1.rx_clk_frames = (I2S_DEFAULT_SYNC_LEN * i2s_config.i2s_rx.num_of_channels) -1;
    }
    if (i2s_config.i2s_rx.mode != I2S_MODE_PCM)
    {
        if (i2s_config.i2s_tx.mode == I2S_MODE_TDM)
        {
            reg1.rx_sync_lng = (TDM_RX_DEFAULT_SYNC_LEN * (i2s_config.i2s_rx.num_of_channels / 2)) - 1;
        }
        else
        {
            reg1.rx_sync_lng = (I2S_DEFAULT_SYNC_LEN * (i2s_config.i2s_rx.num_of_channels / 2)) - 1;
        }
    }
    reg1.rx_lrck_low_first  = 0;
    reg1.rx_lrck_en  = 1;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG1_OFFSET, reg1.value);

    reg4.rx_mode  = (i2s_config.i2s_rx.mode != I2S_MODE_I2S) ? 1 : 0;
    reg4.rx_master  = i2s_config.i2s_rx.control;
    reg4.rx_dstart_dly  = (i2s_config.i2s_rx.mode == I2S_MODE_I2S) ? 1 : 0;
    reg4.rx_dshift_sel  = 0;
    reg4.rx_order  = 0;
    reg4.reserved0  = 0;
    reg4.rx_lrck_pol  = 0;
    reg4.rx_sa_wdt  = i2s_config.i2s_rx.bit_depth - 1;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG4_OFFSET, reg4.value);

    reg6.rx_slot = 0;
    if (i2s_config.i2s_rx.mode != I2S_MODE_I2S)
    {
        reg6.rx_slot |= ((i2s_config.i2s_rx.num_of_channels > 1) ? (((TDM_RX_DEFAULT_SYNC_LEN))<< 0x08) : 0);
        reg6.rx_slot |= ((i2s_config.i2s_rx.num_of_channels > 2) ? (((TDM_RX_DEFAULT_SYNC_LEN * 2))<< 0x10) : 0);
        reg6.rx_slot |= ((i2s_config.i2s_rx.num_of_channels > 3) ? (((TDM_RX_DEFAULT_SYNC_LEN * 3)) << 0x18) : 0);
    }
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG6_OFFSET, reg6.value);

    reg16.Chan0_Rxfifo_almostfull_thld  = I2S_DEFAULT_RX_ALMOST_FULL;
    reg16.Chan1_Rxfifo_almostfull_thld  = (i2s_config.i2s_rx.num_of_channels > 1) ? I2S_DEFAULT_RX_ALMOST_FULL : 0;
    reg16.Chan2_Rxfifo_almostfull_thld  = (i2s_config.i2s_rx.num_of_channels > 2) ? I2S_DEFAULT_RX_ALMOST_FULL : 0;
    reg16.Chan3_Rxfifo_almostfull_thld  = (i2s_config.i2s_rx.num_of_channels > 3) ? I2S_DEFAULT_RX_ALMOST_FULL : 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG16_OFFSET, reg16.value);
}

/**
 * @brief	Start the I2S RX path
 * @param	None
 * @return	None
 */
static void i2s_start_rx(void)
{
    un_i2s_reg_8 reg8 = {0};
    un_i2s_reg_irq_en reg_irq_en = {0};

    // Define which interrupts will be active and for which channels
    reg_irq_en.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET);
    reg_irq_en.irq_rx_chan_full_en = 0;
    reg_irq_en.irq_rx_chan_almost_full_en = 3;
    reg_irq_en.irq_rx_chan_empty_en = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET, reg_irq_en.value);

    reg8.rx_en  = 3;
    reg8.rx_mute  = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG8_OFFSET, reg8.value);
}

/**
 * @brief	See full documentation in i2s.h
 */
static void i2s_stop_rx(void)
{
    un_i2s_ctrl i2s_ctrl = {0};
    un_i2s_reg_1 reg1 = {0};
    un_i2s_reg_8 reg8 = {0};
    un_i2s_reg_irq_en reg_irq_en = {0};

    reg8.rx_en  = 0;
    reg8.rx_mute  = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG8_OFFSET, reg8.value);

    // Define which interrupts will be active and for which channels
    reg_irq_en.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET);
    reg_irq_en.irq_rx_chan_full_en = 0;
    reg_irq_en.irq_rx_chan_almost_full_en = 0;
    reg_irq_en.irq_rx_chan_empty_en = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_EN_OFFSET, reg_irq_en.value);

    reg1.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG1_OFFSET);
    reg1.rx_lrck_en  = 0;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG1_OFFSET, reg1.value);

    i2s_ctrl.value = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_I2S_CTRL_OFFSET);
    i2s_ctrl.rx_enable = 0;
    hw_reg_write(I2S_BASE_ADDRESS + GLOBAL_I2S_CTRL_OFFSET, i2s_ctrl.value);
}

/**
 * @brief	I2S driver RX handler function which handles RX interrupts
 * @param	None
 * @return	None
 */
ISR_CODE static void i2s_rx_handler(void)
{
    un_i2s_reg_irq_state reg_irq = {0};
    uint32_t index = 0;
    uint32_t num_of_samples = 0;
    uint16_t channel;

    while (num_of_samples < I2S_DEFAULT_RX_ALMOST_FULL)
    {
        for(channel = 0; channel < i2s_config.i2s_rx.num_of_channels; channel++)
        {
#if I2S_INJECTION_TEST
            // Need to read from data register to empty the FIFO, but this data won't be used
            i2s_rx_buff[index] = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG28_OFFSET); 

            if (i2s_injection_channel_1_index >= i2s_injection_channel_0_index)
            {
                // Inject data into channel 0
                if (i2s_injection_channel_0_index >= I2S_INJECTION_SIZE)
                {
                    i2s_injection_channel_0_index = 0;
                }
                i2s_rx_buff[index++] = i2s_injection_data_channel_0[i2s_injection_channel_0_index++];
            }
            else
            {
                // Inject data into channel 1
                if (i2s_injection_channel_1_index >= I2S_INJECTION_SIZE)
                {
                    i2s_injection_channel_1_index = 0;
                }
                i2s_rx_buff[index++] = i2s_injection_data_channel_1[i2s_injection_channel_1_index++];
            }
#else
            i2s_rx_buff[index++] = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG28_OFFSET); // Interleaved data register
#endif
        }
        num_of_samples++;
    }
    if (i2s_config.i2s_rx.callback)
    {
        i2s_config.i2s_rx.callback(&i2s_rx_buff[0], i2s_config.i2s_rx.num_of_channels * I2S_DEFAULT_RX_ALMOST_FULL); // Call RX callback
    }
    
    // Clear interrupt indication
    reg_irq.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_OFFSET);
    reg_irq.irq_rx_chan_full = 0xf;
    reg_irq.irq_rx_chan_almost_full = 0xf;
    reg_irq.irq_rx_chan_empty = 0xf;
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_OFFSET, reg_irq.value);
}

/**
 * @brief	I2S driver TX handler function which handles TX interrupts
 * @param	None
 * @return	None
 */
ISR_CODE static void i2s_tx_handler(void)
{
    un_i2s_reg_irq_state reg_irq = {0};
    uint32_t index = 0;
    uint32_t num_of_samples;

    num_of_samples = i2s_config.i2s_tx.num_of_channels * I2S_TX_SIZE;
    if (i2s_config.i2s_tx.callback)
    {
        i2s_config.i2s_tx.callback(&i2s_tx_buff[0], num_of_samples); // Call TX callback to get data ready before sending it
    }

    for(index = 0; index < num_of_samples; index++)
    {
        __ISB(); // Needed
        hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG23_OFFSET, i2s_tx_buff[index]); // Interleaved data register
        __DSB(); // Needed
    }

    // Clear interrupt indication
    reg_irq.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_OFFSET);
    reg_irq.irq_tx_chan_empty = 0xf;
    reg_irq.irq_tx_chan_almost_empty = 0xf;
    reg_irq.irq_tx_chan_full = 0xf;
    __ISB(); // Needed
    hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_OFFSET, reg_irq.value);
    __DSB(); // Needed
}

/**
 * @brief	PERIF_I2S_Handler - I2S interrupt handler
 * @details	Triggered by PERIF_I2S_IRQn and specified in __VECTOR_TABLE
 */
ISR_CODE void PERIF_I2S_Handler(void)
{
#if I2S_DRIVER_DEBUG
    toggle_GPIO(2);
    toggle_GPIO(2);
#endif

    un_i2s_reg_irq_state_raw reg_irq_raw = {0};
    reg_irq_raw.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_IRQ_STATE_RAW_OFFSET);

    if (reg_irq_raw.irq_rx_chan_almost_full)
    {
        i2s_rx_handler();
    }
    else if (reg_irq_raw.irq_tx_chan_almost_empty)
    {
        i2s_tx_handler();
    }

    NVIC_ClearPendingIRQ(PERIF_I2S_IRQn);
}

ISR_CODE void i2s_record_cb(uint32_t* p_buffer, uint32_t buf_len)
{
    uint32_t data;
    uint32_t input_buff_index = 0;

    if (i2s_recording_count < I2S_RECORDING_SIZE) // Still recording
    {
        while (input_buff_index < buf_len) // Copy from rx buffer to recording buffer
        {
            if (i2s_recording_count < I2S_RECORDING_SIZE)
            {
                data = p_buffer[input_buff_index++]; // Take data from rx buffer
                i2s_recording_buff[i2s_recording_count++] = data; // Place data in recording buffer
            }
            else
            {
                i2s_stop(I2S_DIR_RX); // Stop copying when recording buffer is full
                break; 
            }
        }
    }
    else
    {
        i2s_stop(I2S_DIR_RX); // Stop copying when recording buffer is full
    }
}

ISR_CODE void i2s_transmit_cb(uint32_t* p_buffer, uint32_t buf_len)
{
    uint32_t data;
    uint32_t output_buff_index = 0;

    if (i2s_transmit_count < i2s_transmit_size)
    {
        while (output_buff_index < buf_len) // Copy from transmit buffer to tx buffer
        {
            if (i2s_transmit_count < i2s_transmit_size)
            {
                data = i2s_transmit_buff[i2s_transmit_count++]; // Get data from transmit buffer
                p_buffer[output_buff_index++] = data; // Put data in tx buffer
            }
            else
            {
                i2s_stop(I2S_DIR_TX); // Stop copying when the entire transmit buffer has been copied
                break;
            }
        }
    }
    else
    {
        i2s_stop(I2S_DIR_TX); // Stop copying when the entire transmit buffer has been copied
    }
}

ISR_CODE void i2s_sine_test_cb(uint32_t* p_buffer, uint32_t buf_len)
{
    uint32_t data;
    uint32_t output_buff_index = 0;

    if (i2s_transmit_count < i2s_transmit_size)
    {
        while (output_buff_index < buf_len) // Copy from transmit buffer to tx buffer
        {
            if (i2s_transmit_count < i2s_transmit_size)
            {
                if (i2s_sine_index >= I2S_SINE_SIZE)
                {
                    i2s_sine_index = 0;
                }
                data = i2s_transmit_buff[i2s_sine_index++]; // Get data from transmit buffer
                i2s_transmit_count++;
                p_buffer[output_buff_index++] = data; // Put data in tx buffer
            }
            else
            {
                i2s_stop(I2S_DIR_TX); // Stop copying when the entire transmit buffer has been copied
                break;
            }
        }
    }
    else
    {
        i2s_stop(I2S_DIR_TX); // Stop copying when the entire transmit buffer has been copied
    }
}

ISR_CODE void i2s_stream_rx_usb_cb(uint32_t* p_buffer, uint32_t buf_len)
{
#if CONFIG_MODULE_USB_ENABLED
    uint32_t index;
    usb_cdc* p_cdc_dev;
    const uint8_t* p_buff;
    uint32_t buff_len;

    p_cdc_dev = usb_cdc_get_device(I2S_USB_CDC_PORT);
    if (usb_cdc_is_online(p_cdc_dev) != true)
    {
        i2s_stop(I2S_DIR_RX); // signal to stop streaming
        return;
    }
    
    p_buff = (const uint8_t*)p_buffer;
    buff_len = buf_len * (sizeof(uint32_t) / sizeof(uint8_t)); // number of bytes

    index = 3; // Due to endianness, we need to start at the end of each sample and send 4 bytes
    while (index < buff_len)
    {
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index--], 1) == 0) // send 1 byte
        {
            i2s_stop(I2S_DIR_RX); // signal to stop streaming
            return;
        }
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index--], 1) == 0) // send 1 byte
        {
            i2s_stop(I2S_DIR_RX); // signal to stop streaming
            return;
        }
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index--], 1) == 0) // send 1 byte
        {
            i2s_stop(I2S_DIR_RX); // signal to stop streaming
            return;
        }
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index], 1) == 0) // send 1 byte
        {
            i2s_stop(I2S_DIR_RX); // signal to stop streaming
            return;
        }
        index += 7; // Advance to the end of the next sample
        i2s_stream_count++;
    }

    if (i2s_stream_count >= i2s_stream_samples)
    {
        i2s_stop(I2S_DIR_RX); // signal to stop streaming
    }
#endif // CONFIG_MODULE_USB_ENABLED
}

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

/**
 * @brief	See full documentation in i2s.h
 */
INIT_CODE int32_t i2s_init(st_i2s_init* p_i2s_init_cfg)
{
#if I2S_DRIVER_DEBUG
	enable_GPIO(2);
#endif

    if (p_i2s_init_cfg->mode != I2S_MODE_I2S)
    {
        return I2S_ERROR_MODE_UNSUPPORTED; // TDM / PCM currently not supported
    }

    if (p_i2s_init_cfg->bit_depth > I2S_MAX_BIT_DEPTH)
    {
        return I2S_ERROR_INVALID_BIT_DEPTH;
    }
    g_audio_src = p_i2s_init_cfg->audio_src;
    
    if(g_audio_src != 1)
    {
        // Interrupt
        NVIC_DisableIRQ(PERIF_I2S_IRQn);
        NVIC_ClearPendingIRQ(PERIF_I2S_IRQn);
    }
    // Global
    i2s_config.clk = p_i2s_init_cfg->sample_rate;
    i2s_config_global_regs(p_i2s_init_cfg);
    
    // Rx
    i2s_config.i2s_rx.control = p_i2s_init_cfg->control;                   // Control             - Master/Slave
    i2s_config.i2s_rx.mode = p_i2s_init_cfg->mode;                         // Mode                 - I2S/PCM/TDM
    i2s_config.i2s_rx.num_of_channels = p_i2s_init_cfg->num_of_channels;   // Number of Channels   - Up to 4
    i2s_config.i2s_rx.bit_depth = p_i2s_init_cfg->bit_depth;               // 
    i2s_config.i2s_rx.dma_based = p_i2s_init_cfg->dma_based;               // 
    i2s_config.i2s_rx.callback = NULL;
    i2s_config.i2s_rx.is_initialized = true;
    i2s_config_rx();
    i2s_status.rx_status = I2S_STATUS_STOPPED;

    // Tx
    i2s_config.i2s_tx.mode = p_i2s_init_cfg->mode;                         // Mode                 - I2S/PCM/TDM
    i2s_config.i2s_tx.control = p_i2s_init_cfg->control;                   // Control             - Master/Slave
    i2s_config.i2s_tx.num_of_channels = p_i2s_init_cfg->num_of_channels;   // Number of Channels   - Up to 4
    i2s_config.i2s_tx.bit_depth = p_i2s_init_cfg->bit_depth;               // 
    i2s_config.i2s_tx.dma_based = p_i2s_init_cfg->dma_based;               // 
    i2s_config.i2s_tx.callback = NULL;
    i2s_config.i2s_tx.is_initialized = true;
    i2s_config_tx();
    i2s_status.tx_status = I2S_STATUS_STOPPED;

    return ARM_DRIVER_OK;
}

int32_t i2s_uninit(void)
{
    un_apb_perif_rst apb_perif_rst = {0};

    if(g_audio_src != 1)
    {
        NVIC_DisableIRQ(PERIF_I2S_IRQn);
        NVIC_ClearPendingIRQ(PERIF_I2S_IRQn);
    }
    else
    {   //audio source
        i2sAudioSel.value = hw_reg_read(MEMMAP_I2S_REG_BASE+I2S_I2S_REG_AUDIO_DATA_SOURCE_OFFSET);
        i2sAudioSel.data_source_audio_source_sel = 0;
        hw_reg_write(MEMMAP_I2S_REG_BASE+I2S_I2S_REG_AUDIO_DATA_SOURCE_OFFSET,i2sAudioSel.value);
    }
    // Reset I2S
    apb_perif_rst.i2s_sync_rst = 1;
    apb_perif_rst.i2s_tx0_sync_rst = 1;
    apb_perif_rst.i2s_tx1_sync_rst = 1;
    apb_perif_rst.i2s_tx2_sync_rst = 1;
    apb_perif_rst.i2s_tx3_sync_rst = 1;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET, apb_perif_rst.value);

    // change status to uninit
    i2s_status.rx_status = I2S_STATUS_UNINITIALIZED;
    i2s_status.tx_status = I2S_STATUS_UNINITIALIZED;

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_start(en_i2s_direction direction, pf_i2s_cb cb_func)
{
    if (direction == I2S_DIR_RX)  // Receiving from Mics
    {
        if (i2s_status.rx_status != I2S_STATUS_STOPPED)
        {
            return I2S_ERROR_RX_NOT_READY;
        }
        i2s_config.i2s_rx.callback = cb_func;
        i2s_start_rx();
        i2s_status.rx_status = I2S_STATUS_ACTIVE;
    }
    else if (direction == I2S_DIR_TX)  // Transmitting to Speakers
    {
        if (i2s_status.tx_status != I2S_STATUS_STOPPED)
        {
            return I2S_ERROR_TX_NOT_READY;
        }
        i2s_config.i2s_tx.callback = cb_func;
        i2s_start_tx();
        i2s_status.tx_status = I2S_STATUS_ACTIVE;
    }
    else
    {
        return I2S_ERROR_INVALID_DIRECTION;
    }
    if(g_audio_src != 1){
        NVIC_EnableIRQ(PERIF_I2S_IRQn);
    }
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_stop(en_i2s_direction direction)
{
    if (direction == I2S_DIR_RX)  // Receiving from Mics
    {
        if (i2s_status.rx_status != I2S_STATUS_ACTIVE)
        {
            return I2S_ERROR_RX_NOT_ACTIVE;
        }
        i2s_stop_rx();
        i2s_status.rx_status = I2S_STATUS_STOPPED;
    }
    else if (direction == I2S_DIR_TX)  // Transmitting to Speakers
    {
        if (i2s_status.tx_status != I2S_STATUS_ACTIVE)
        {
            return I2S_ERROR_TX_NOT_ACTIVE;
        }
        i2s_stop_tx();
        i2s_status.tx_status = I2S_STATUS_STOPPED;
    }
    else
    {
        return I2S_ERROR_INVALID_DIRECTION;
    }

    if (i2s_status.rx_status == I2S_STATUS_STOPPED && i2s_status.tx_status == I2S_STATUS_STOPPED && g_audio_src != 1)
    {
        NVIC_DisableIRQ(PERIF_I2S_IRQn);
    }

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_mute_unmute(en_i2s_direction direction)
{
    un_i2s_reg_8 reg8 = {0};
    un_i2s_reg_13 reg13 = {0};

    if (direction == I2S_DIR_RX)  // Receiving from Mics
    {
        if (i2s_status.rx_status == I2S_STATUS_UNINITIALIZED)
        {
            return I2S_ERROR_RX_NOT_INITIALIZED;
        }
        else if (i2s_status.rx_status == I2S_STATUS_STOPPED)
        {
            return I2S_ERROR_RX_NOT_ACTIVE;
        }
        reg8.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG8_OFFSET);
        if (reg8.rx_mute)
        {
            reg8.rx_mute = 0; // Unmute
            i2s_status.rx_status = I2S_STATUS_ACTIVE;
        }
        else
        {
            reg8.rx_mute = 1; // Mute
            i2s_status.rx_status = I2S_STATUS_MUTED;
        }
        hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG8_OFFSET, reg8.value);
    }
    else if (direction == I2S_DIR_TX)  // Transmitting to Speakers
    {
        if (i2s_status.tx_status == I2S_STATUS_UNINITIALIZED)
        {
            return I2S_ERROR_TX_NOT_INITIALIZED;
        }
        else if (i2s_status.tx_status == I2S_STATUS_STOPPED)
        {
            return I2S_ERROR_TX_NOT_ACTIVE;
        }
        reg13.value = hw_reg_read(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG13_OFFSET);
        if (reg13.tx_mute)
        {
            reg13.tx_mute = 0; // Unmute
            i2s_status.tx_status = I2S_STATUS_ACTIVE;
        }
        else
        {
            reg13.tx_mute = 1; // Mute
            i2s_status.tx_status = I2S_STATUS_MUTED;
        }
        hw_reg_write(I2S_BASE_ADDRESS + I2S_I2S_REG_I2S_PCM_REG13_OFFSET, reg13.value);
    }
    else
    {
        return I2S_ERROR_INVALID_DIRECTION;
    }

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_get_status(st_i2s_status* p_status)
{
    p_status->rx_status = i2s_status.rx_status;
    p_status->tx_status = i2s_status.tx_status;
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_record(uint32_t** p_recording_buff, uint32_t* p_buff_len)
{
    if (i2s_status.rx_status == I2S_STATUS_ACTIVE) 
    {
        i2s_stop(I2S_DIR_RX); // Stop any current RX operations
    }

    i2s_recording_count = 0;

    i2s_start(I2S_DIR_RX, i2s_record_cb); // Stopped within cb

    *p_recording_buff = i2s_recording_buff;
    *p_buff_len = I2S_RECORDING_SIZE;

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_transmit(uint32_t* p_transmit_buff, uint32_t buff_len)
{
    if (i2s_status.tx_status == I2S_STATUS_ACTIVE) 
    {
        i2s_stop(I2S_DIR_TX); // Stop any current TX operations
    }

    i2s_transmit_count = 0;

    i2s_transmit_buff = p_transmit_buff;
    i2s_transmit_size = buff_len;

    i2s_start(I2S_DIR_TX, i2s_transmit_cb); // Stopped within cb

    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in i2s.h
 */
int32_t i2s_sine_test(void)
{
    uint16_t sinewav_index;

    if (i2s_status.tx_status == I2S_STATUS_ACTIVE) 
    {
        i2s_stop(I2S_DIR_TX); // Stop any current TX operations
    }

    i2s_transmit_count = 0;

    switch(i2s_config.i2s_tx.bit_depth)
    {
        case 8:
			sinewav_index = 0;
			break;
        case 16:
			sinewav_index = 1;
			break;
        case 24:
			sinewav_index = 2;
			break;
		default:
			return I2S_ERROR_SINE_UNSUPPORTED;
    }
    i2s_transmit_buff = i2s_sinewav[sinewav_index];
    i2s_transmit_size = I2S_SINE_SIZE * I2S_SINE_REPETITIONS;

    i2s_start(I2S_DIR_TX, i2s_sine_test_cb); // Stopped within cb

    return ARM_DRIVER_OK;
}

int32_t i2s_send_recording_usb(void)
{
#if CONFIG_MODULE_USB_ENABLED
    uint32_t index;
    usb_cdc* p_cdc_dev;
    const uint8_t* p_buff;
    uint32_t buff_len;

    p_cdc_dev = usb_cdc_get_device(I2S_USB_CDC_PORT);

    if ((p_cdc_dev == NULL) || (usb_cdc_is_online(p_cdc_dev) != true))
    {
        return I2S_ERROR_USB_NOT_AVAILABLE;
    }
#if 1
    p_buff = (const uint8_t*)i2s_recording_buff;
    buff_len = I2S_RECORDING_SIZE * (sizeof(uint32_t) / sizeof(uint8_t)); // number of bytes
#else
    p_buff = i2s_sinewav[1];
    buff_len = I2S_SINE_SIZE * (sizeof(uint32_t) / sizeof(uint8_t)); // number of bytes
#endif
    index = 3; // Due to endianness, we need to start at the end of each sample and send 4 bytes
    while (index < buff_len)
    {
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index--], 1) == 0) // send 1 byte
            return I2S_ERROR_USB_WRITE_ERR;
        if (usb_cdc_write_bytes(p_cdc_dev, &p_buff[index--], 1) == 0) // send 1 byte
            return I2S_ERROR_USB_WRITE_ERR;
        index--;
        index += 7; // Advance to the end of the next sample
    }

    return ARM_DRIVER_OK;
#else
    return I2S_ERROR_USB_NOT_AVAILABLE;
#endif
}

int32_t i2s_stream_rx_usb(uint8_t seconds)
{
#if CONFIG_MODULE_USB_ENABLED
	usb_cdc* p_cdc_dev;

    if (i2s_status.rx_status == I2S_STATUS_ACTIVE) 
    {
        i2s_stop(I2S_DIR_RX); // Stop any current RX operations
    }

    i2s_stream_count = 0;
    i2s_stream_samples = seconds * i2s_config.clk; // Number of samples in specified seconds

    p_cdc_dev = usb_cdc_get_device(I2S_USB_CDC_PORT);

    if ((p_cdc_dev == NULL) || (usb_cdc_is_online(p_cdc_dev) != true))
    {
        return I2S_ERROR_USB_NOT_AVAILABLE;
    }

    i2s_start(I2S_DIR_RX, i2s_stream_rx_usb_cb);

    return ARM_DRIVER_OK;
#else
    return I2S_ERROR_USB_NOT_AVAILABLE;
#endif
}
