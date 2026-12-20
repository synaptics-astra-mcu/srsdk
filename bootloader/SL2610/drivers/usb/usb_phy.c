/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2023 Synaptics Incorporated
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
 * @file usb_phy.c
 *
 * @brief This file contains functions that handle USB Phy Layer
 *
 * @details The SYNA chip contains USB PHY module. TODO add data
 */

#if CONFIG_MODULE_BL_USB_ENABLED
//****************************** Include files *********************************

#include <string.h>											// for memset
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>


#include "sl2610_device.h"



#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "nexus_memmap.h"
#include "logger.h"
#include "timer.h"
#include "tusb.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "queue.h"
#include "task.h"
#include "timers.h"
#include "dcd_dwc2_syna.h"
//**************************** Macro definitions *******************************
#ifndef SOCREG_REGION
#define SOCREG_REGION(addr)            ((addr-0xF0000000 + 0xD0000000))
#endif
#define SOC_MCU(s,m)                   (m)

/* N_BIT cannot be bigger than type width, i.e. 32 for u32, otherwise this has issue on AArch64 */
#define GET_BIT_MASK(N_BIT)                         ( (1<<(N_BIT)) - 1 )
#define GET_BIT(VALUE, BIT_POS, N_BIT)              ( ((VALUE) & (GET_BIT_MASK(N_BIT) << (BIT_POS) ) ) >> (BIT_POS) )
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT)    ( VARIABLE = (VARIABLE & (~(GET_BIT_MASK(N_BIT) << (BIT_POS)) ) ) | ( ((VALUE) & GET_BIT_MASK(N_BIT)) << (BIT_POS) ) )

#define GET_VALUE(a)                (*(volatile unsigned int*)((a)))
#define SET_VALUE(a, v)             ((*(volatile unsigned int*)((a))) = (v))
#define SET_VALUE_MASK(a, v, m)     SET_VALUE(a, (GET_VALUE(a)&(~(m))) | ((v)&(m)))


#define  IRQ_usb0                                          3
#define  IRQ_usb1                                          6

#define  RA_Gbl_perifReset                                 0x0350
#define  LSb32Gbl_perifReset_usb0SyncReset                 4
#define  RA_Gbl_perifStickyResetN                          0x0360
#define  LSb32Gbl_perifStickyResetN_usb0PhyRstn            0
#define  LSb32Gbl_perifStickyResetN_usb0CoreRstn           1
#define  LSb32Gbl_perifStickyResetN_usb0MahbRstn           2

#define  RA_Gbl_clkEnable                                  0x0420
#define  LSb32Gbl_clkEnable_usb0CoreClkEn                  0
#define  LSb32Gbl_clkEnable_usb0PhyRefClkEn                8
#define  RA_Gbl_SRAM_PWR_USB2                              0x0118

#define  LSb32Gbl_perifReset_usb1SyncReset                 8
#define  LSb32Gbl_perifStickyResetN_usb1PhyRstn            3
#define  LSb32Gbl_perifStickyResetN_usb1CoreRstn           4
#define  LSb32Gbl_perifStickyResetN_usb1MahbRstn           5

#define  LSb32Gbl_clkEnable_usb1CoreClkEn                  6
#define  LSb32Gbl_clkEnable_usb1PhyRefClkEn                9
#define  RA_Gbl_SRAM_PWR_USB2_1                            0x011C



/* Instance 0 */
#define GET_USB2_CONFIG_CORE_ADDRESS(usb_dev, _port)    usb_dev->_dwc2_controller[_port].reg_base
#define GET_USB2_CONFIG_PHY_ADDRESS(usb_dev, _port)     GET_USB2_CONFIG_CORE_ADDRESS(usb_dev, _port) + 0x11000
#define GET_USB2_CONFIG_IRQ_ID(usb_dev, _port)          SOC_MCU(IRQ_usb0, usb_dev->_dwc2_controller[_port].irqnum)
#define USB2_CONFIG_SYNC_RESET0_ADDRESS                 SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifReset)
#define USB2_CONFIG_SYNC_RESET0_LSB                     (LSb32Gbl_perifReset_usb0SyncReset)
#define USB2_CONFIG_STICKY_RESET0_ADDRESS               SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifStickyResetN)
#define USB2_CONFIG_STICKY_RESET_PHY0_LSB               (LSb32Gbl_perifStickyResetN_usb0PhyRstn)
#define USB2_CONFIG_STICKY_RESET_CORE0_LSB              (LSb32Gbl_perifStickyResetN_usb0CoreRstn)
#define USB2_CONFIG_STICKY_RESET_MAHB0_LSB              (LSb32Gbl_perifStickyResetN_usb0MahbRstn)
#define USB2_CONFIG_CORE_CLOCK0_ADDRESS                 SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable)
#define USB2_CONFIG_CORE_CLOCK0_LSB                     (LSb32Gbl_clkEnable_usb0CoreClkEn)
#define USB2_CONFIG_PHY_REF_CLOCK0_LSB                  (LSb32Gbl_clkEnable_usb0PhyRefClkEn)
#define USB2_CONFIG_SRAM_POWER0_ADDRESS                 SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_SRAM_PWR_USB2)


/* Instance 1 */
#define USB2_CONFIG_SYNC_RESET1_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifReset)
#define USB2_CONFIG_SYNC_RESET1_LSB          (LSb32Gbl_perifReset_usb1SyncReset)
#define USB2_CONFIG_STICKY_RESET1_ADDRESS    SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifStickyResetN)
#define USB2_CONFIG_STICKY_RESET_PHY1_LSB    (LSb32Gbl_perifStickyResetN_usb1PhyRstn)
#define USB2_CONFIG_STICKY_RESET_CORE1_LSB   (LSb32Gbl_perifStickyResetN_usb1CoreRstn)
#define USB2_CONFIG_STICKY_RESET_MAHB1_LSB   (LSb32Gbl_perifStickyResetN_usb1MahbRstn)

#define USB2_CONFIG_CORE_CLOCK1_ADDRESS     SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable)
#define USB2_CONFIG_CORE_CLOCK1_LSB         (LSb32Gbl_clkEnable_usb1CoreClkEn)
#define USB2_CONFIG_PHY_REF_CLOCK1_LSB      (LSb32Gbl_clkEnable_usb1PhyRefClkEn)
#define USB2_CONFIG_SRAM_POWER1_ADDRESS     SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_SRAM_PWR_USB2_1)


//TODO Remove this logic
#ifdef MEMMAP_USB_PHY_REG_BASE
#undef MEMMAP_USB_PHY_REG_BASE
#endif
#define MEMMAP_USB_PHY_REG_BASE(usb_dev,_port) GET_USB2_CONFIG_PHY_ADDRESS(usb_dev,_port)
/*
static const char * phy_reg_name[]=
{
    "USB_CTRL0",
    "USB_CTRL1",
};
*/

//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

/**
 * Global variables
 */
unsigned int g_usb_phy_ctrl0 = 	0x533DADF0;
//unsigned int g_usb_phy_ctrl1 = 	0x01B10000;
//Set VBUSVLDEXTSEL0
//unsigned int g_usb_phy_ctrl1 = 	0x01B10008;
//Configuration from DIAG 27.09.2023
unsigned int g_usb_phy_ctrl1 = 	0x20B20018;

#define  START_MCU_SECCTRL_S                        0x58020000
#define  RA_MCS_SEC_REG_SOC_INTF_REGION0            0x004C
#define  RA_MCS_SOC_INTF_REGION_START               0x0004
#define  START_MCU_SOC0_S                           0xB0000000
#define  RA_MCS_SOC_INTF_REGION_END                 0x0008
#define  SIZE_MCU_SOC0_S                            0x10000000

#define  RA_MCS_SOC_INTF_REGION_OFFSET              0x000C
#define  RA_MCS_SOC_INTF_REGION_VALID               0x0000

#define  RA_MCS_SEC_REG_SOC_INTF_REGION1            0x005C
#define  START_MCU_SOC1_S                           0xD0000000
#define  SIZE_MCU_SOC1_S                            0x10000000

#define  START_MCU_GBL_SEC_S                                   0x58024000
#define  RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl                      0x0058
#define  RA_mcu_gbl_cfg_sec_asoc_pwr_strs                      0x005C
#define  MSK32mcu_gbl_cfg_sec_asoc_pwr_strs_asoc_clkrst_rdy    0x00000002

#define  RA_Gbl_bootStrap                           0x000C
#define  RA_Gbl_atbClk                              0x045C
#define  START_SOC_REG                              0xF7E20000
#define  RA_SOC_PERIF_PPC0_CTRL0                    0x1700
#define  RA_SOC_PERIF_PPC0_CTRL2                    0x1708

#define RA_mcu_gbl_cfg_sec_rst_sync                 0x0418
#define RA_RST_SYNC_SEC_sticky_rst0                 0x0000
#define START_MCU_GBL_S                             0x58025000
#define RA_mcu_gbl_cfg_rst_sync                     0x0400
#define RA_RST_SYNC_sticky_rst1                     0x0004
#define RA_RST_SYNC_sticky_rst0                     0x0000

static void release_all_resets()
{
    SET_VALUE(START_MCU_GBL_SEC_S + RA_mcu_gbl_cfg_sec_rst_sync + RA_RST_SYNC_SEC_sticky_rst0,0xFFFFFFFF); //sticky_rst0
    SET_VALUE(START_MCU_GBL_S + RA_mcu_gbl_cfg_rst_sync + RA_RST_SYNC_sticky_rst0,0xFFFFFFFF); //sticky_rst0
    SET_VALUE(START_MCU_GBL_S + RA_mcu_gbl_cfg_rst_sync + RA_RST_SYNC_sticky_rst1,0xFFFFFFFF); //sticky_rst1


}

void usb2_setup_soc()
{
    release_all_resets();

#if 0
    // from MCU's 0xB000_0000 (at MCU) to SoC's DDR at 0x0000_0000 (at SOC)
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION0 + RA_MCS_SOC_INTF_REGION_START, START_MCU_SOC0_S>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION0 + RA_MCS_SOC_INTF_REGION_END, (START_MCU_SOC0_S + SIZE_MCU_SOC0_S)>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION0 + RA_MCS_SOC_INTF_REGION_OFFSET, 0x50000000>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION0 + RA_MCS_SOC_INTF_REGION_VALID, 1);
#endif
    // from MCU's 0xD000_0000 (at MCU) to SoC's REG at 0xF000_0000 (at SOC)
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION1 + RA_MCS_SOC_INTF_REGION_START, START_MCU_SOC1_S>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION1 + RA_MCS_SOC_INTF_REGION_END, (START_MCU_SOC1_S + SIZE_MCU_SOC1_S)>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION1 + RA_MCS_SOC_INTF_REGION_OFFSET, 0x20000000>>20);
    SET_VALUE(START_MCU_SECCTRL_S + RA_MCS_SEC_REG_SOC_INTF_REGION1 + RA_MCS_SOC_INTF_REGION_VALID, 1);

        // release iso and release soc reset
    SET_VALUE(START_MCU_GBL_SEC_S + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl, 0); //sticky_rst1

    // Wait for mcu_gbl_cfg_asoc_pwr_strs[asoc_clkrst_rdy]

    while((GET_VALUE(START_MCU_GBL_SEC_S + RA_mcu_gbl_cfg_sec_asoc_pwr_strs) & MSK32mcu_gbl_cfg_sec_asoc_pwr_strs_asoc_clkrst_rdy) == 0);

    int i = 0;
    while (i++<1000) {
        __asm("nop");
    }

    // ATB clk 600/3 = 200Mhz
    SET_VALUE(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS  + RA_Gbl_atbClk),0x69);

    //// set PPC for SoC APB as secure access
    SET_VALUE(SOCREG_REGION(START_SOC_REG + RA_SOC_PERIF_PPC0_CTRL0), 0x1); // bus fault
    SET_VALUE(SOCREG_REGION(START_SOC_REG + RA_SOC_PERIF_PPC0_CTRL2), 0); // secure only

    while (i++<1000) {

        __asm("nop");
    }

}


int usb2_klamath_clock_enable(int id, int enable)
{

    uint32_t reg_val;
    uintptr_t clk_en_reg_addr, sram_pwr_reg_addr;
    uint32_t core_clk_lsb, phy_ref_clk_lsb;

    switch (id)
    {
        case 0:
            clk_en_reg_addr   = USB2_CONFIG_CORE_CLOCK0_ADDRESS;
            sram_pwr_reg_addr = USB2_CONFIG_SRAM_POWER0_ADDRESS;
            core_clk_lsb      = USB2_CONFIG_CORE_CLOCK0_LSB;
            phy_ref_clk_lsb   = USB2_CONFIG_PHY_REF_CLOCK0_LSB;
            break;

        case 1:
            clk_en_reg_addr   = USB2_CONFIG_CORE_CLOCK1_ADDRESS;
            sram_pwr_reg_addr = USB2_CONFIG_SRAM_POWER1_ADDRESS;
            core_clk_lsb      = USB2_CONFIG_CORE_CLOCK1_LSB;
            phy_ref_clk_lsb   = USB2_CONFIG_PHY_REF_CLOCK1_LSB;
            break;

        default:
            return -1;
    }

    if (enable)
    {
        // USB2 Core Clock Enable
        reg_val = GET_VALUE(clk_en_reg_addr);
        SET_BIT(reg_val, 1, core_clk_lsb, 1);        // Enable Core Clock
        SET_BIT(reg_val, 1, phy_ref_clk_lsb, 1);     // Enable PHY Ref Clock
        SET_VALUE(clk_en_reg_addr, reg_val);

        // USB2 SRAM Power ON (0 = powered)
        SET_VALUE(sram_pwr_reg_addr, 0);
    }
    else
    {

        // Read current clock enable state
        reg_val = GET_VALUE(clk_en_reg_addr);

        // Disable core clock
        SET_BIT(reg_val, 1, core_clk_lsb, 0);

        // Disable PHY reference clock
        SET_BIT(reg_val, 1, phy_ref_clk_lsb, 0);

        SET_VALUE(clk_en_reg_addr, reg_val);

        // Put SRAM into power-down mode (1 = power off)
        SET_VALUE(sram_pwr_reg_addr, 1);

    }

    return 0;
}

int usb2_klamath_phy_hw_reset(int id)
{
    uint32_t reg_val;
    uintptr_t sticky_reg_addr;
    uint32_t sticky_rst_phy_lsb;

    switch (id)
    {
        case 0:
            sticky_reg_addr = USB2_CONFIG_STICKY_RESET0_ADDRESS;
            sticky_rst_phy_lsb = USB2_CONFIG_STICKY_RESET_PHY0_LSB;
            break;
        case 1:
            sticky_reg_addr = USB2_CONFIG_STICKY_RESET1_ADDRESS;
            sticky_rst_phy_lsb = USB2_CONFIG_STICKY_RESET_PHY1_LSB;
            break;
        default:
            return -1;
            break;
    }
        // Sticky reset
    reg_val = GET_VALUE(sticky_reg_addr);
    SET_BIT(reg_val, 0, sticky_rst_phy_lsb, 1);
    SET_VALUE(sticky_reg_addr, reg_val);

    // Release Sticky reset
    reg_val = GET_VALUE(sticky_reg_addr);
    SET_BIT(reg_val, 1, sticky_rst_phy_lsb, 1);
    SET_VALUE(sticky_reg_addr, reg_val);

    return 0;
}

int usb2_klamath_hw_reset(int id)
{
    uint32_t sync_reg_val, sticky_reg_val;
    uintptr_t sync_reg_addr, sticky_reg_addr;
    uint32_t sync_rst_lsb, sticky_rst_core_lsb, sticky_rst_mahb_lsb;

    usb2_klamath_phy_hw_reset(id);

    switch (id)
    {
        case 0:
            sync_reg_addr = USB2_CONFIG_SYNC_RESET0_ADDRESS;
            sticky_reg_addr = USB2_CONFIG_STICKY_RESET0_ADDRESS;
            sync_rst_lsb = USB2_CONFIG_SYNC_RESET0_LSB;
            sticky_rst_core_lsb = USB2_CONFIG_STICKY_RESET_CORE0_LSB;
            sticky_rst_mahb_lsb = USB2_CONFIG_STICKY_RESET_MAHB0_LSB;
            break;
        case 1:
            sync_reg_addr = USB2_CONFIG_SYNC_RESET1_ADDRESS;
            sticky_reg_addr = USB2_CONFIG_STICKY_RESET1_ADDRESS;
            sync_rst_lsb = USB2_CONFIG_SYNC_RESET1_LSB;
            sticky_rst_core_lsb = USB2_CONFIG_STICKY_RESET_CORE1_LSB;
            sticky_rst_mahb_lsb = USB2_CONFIG_STICKY_RESET_MAHB1_LSB;
            break;
        default:
            return -1;
            break;
    }

    // Sync reset
    sync_reg_val = GET_VALUE(sync_reg_addr);
    SET_BIT(sync_reg_val, 1, sync_rst_lsb, 1);
    SET_VALUE(sync_reg_addr, sync_reg_val);

    // Sticky reset
    sticky_reg_val = GET_VALUE(sticky_reg_addr);
    SET_BIT(sticky_reg_val, 0, sticky_rst_core_lsb, 1);
    SET_BIT(sticky_reg_val, 0, sticky_rst_mahb_lsb, 1);
    SET_VALUE(sticky_reg_addr, sticky_reg_val);

    int i = 0;
    while (i++<1000) {
        __asm("nop");
    }


    // Release Sync reset
    sync_reg_val = GET_VALUE(sync_reg_addr);
    SET_BIT(sync_reg_val, 0, sync_rst_lsb, 1);
    SET_VALUE(sync_reg_addr, sync_reg_val);

    sticky_reg_val = GET_VALUE(sticky_reg_addr);
    SET_BIT(sticky_reg_val, 1, sticky_rst_core_lsb, 0x1);
    SET_BIT(sticky_reg_val, 1, sticky_rst_mahb_lsb, 0x1);
    SET_VALUE(sticky_reg_addr, sticky_reg_val);

    return 0;
}

int usb2_klamath_phy_init(int id, int role)
{
    uint32_t reg_val;
    uintptr_t phy_base;
    usb_dev_t *usb_dev = GET_DRIVER_CONTEXT(USB_DRIVER);

    switch (id)
    {
        case 0:
            phy_base = GET_USB2_CONFIG_PHY_ADDRESS(usb_dev, 0);
            break;
        case 1:
            phy_base = GET_USB2_CONFIG_PHY_ADDRESS(usb_dev, 1);
            break;
        default:
            return -1;
            break;
    }

        // Update PHY configuration
    if (role == 0)
    {
        // Host
        reg_val = GET_VALUE(phy_base + 0x4);
        SET_BIT(reg_val, 0x3, 27, 2);       // DP/DM PullDown = 2'b11
        SET_BIT(reg_val, 0x0, 29, 1);       // IDDIG = 1'b0
        SET_VALUE(phy_base + 0x4, reg_val);
    }
    else
    {
        // Device
        reg_val = GET_VALUE(phy_base + 0x4);
        SET_BIT(reg_val, 0x0, 27, 0x2);     // DP/DM PullDown = 2'b00
        SET_BIT(reg_val, 0x1, 29, 1);       // IDDIG = 1'b1
        SET_VALUE(phy_base + 0x4, reg_val);
    }
    return 0;
}

//**************************** Function definitions ****************************

int usb2_phy_set_post_reset_conf()
{
  return 0;
}


int usb2_phy_status(int long_dump)
{
#if	CFG_TUSB_DEBUG
	int i;
	uint32_t addr, data;
    usb_dev_t *usb_dev = GET_DRIVER_CONTEXT(USB_DRIVER);
	for (i=0 ; i<6; i++){
		addr = MEMMAP_USB_PHY_REG_BASE(usb_dev, 0) + i*4;
		data = hw_reg_read(addr);
		/* TU_LOG1("USB_PHY: [0x%08lx] %12s : 0x%08lx\n",addr, phy_reg_name[i], data); */
		TU_LOG1("USB_PHY: [0x%08x] : 0x%08x\n", addr, data);
	}
#endif
	return 0;
}


#endif /* CONFIG_MODULE_USB_ENABLED */
