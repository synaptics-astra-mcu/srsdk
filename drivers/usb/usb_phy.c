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
 * @file usb_phy.c
 *
 * @brief This file contains functions that handle USB Phy Layer
 *
 * @details The SR100 chip contains USB PHY module. TODO add data
 */

//****************************** Include files *********************************

#include <string.h>											// for memset
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// #include "RTE_Components.h"
#include "syna_device.h"


#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "logger.h"
#include "timer.h"
#include "usb_internal.h"
#include "tusb.h"

#include "FreeRTOS.h"
#include "semphr.h"
#include "queue.h"
#include "task.h"
#include "timers.h"

//**************************** Macro definitions *******************************


#define MEMMAP_USB_PHY_REG_BASE                 0x5010B000 /* USB PHY Secure base address */


#define   BA_global_perif_rst_usb_sync_rst                   0x0680
#define   B16global_perif_rst_usb_sync_rst                   0x0680
#define   LSb32global_perif_rst_usb_sync_rst                 4
#define   LSb16global_perif_rst_usb_sync_rst                 4
#define   bglobal_perif_rst_usb_sync_rst                     1
#define   MSK32global_perif_rst_usb_sync_rst                 0x00000010
#define   global_perif_rst_usb_sync_rst_assert               0x1
#define   global_perif_rst_usb_sync_rst_deassert             0x0
#define   BA_global_perif_sticky_rst_usb_phy_rstn            0x0688

#define   B16global_perif_sticky_rst_usb_phy_rstn            0x0688
#define   LSb32global_perif_sticky_rst_usb_phy_rstn          0
#define   LSb16global_perif_sticky_rst_usb_phy_rstn          0
#define   bglobal_perif_sticky_rst_usb_phy_rstn              1
#define   MSK32global_perif_sticky_rst_usb_phy_rstn          0x00000001
#define   global_perif_sticky_rst_usb_phy_rstn_asserted      0x0
#define   global_perif_sticky_rst_usb_phy_rstn_deasserted    0x1
#define   BA_global_perif_sticky_rst_usb_mahb_rstn           0x0688

#define   BA_global_perif_sticky_rst_usb_core_rstn           0x0688
#define   B16global_perif_sticky_rst_usb_core_rstn           0x0688
#define   LSb32global_perif_sticky_rst_usb_core_rstn         1
#define   LSb16global_perif_sticky_rst_usb_core_rstn         1
#define   bglobal_perif_sticky_rst_usb_core_rstn             1
#define   MSK32global_perif_sticky_rst_usb_core_rstn         0x00000002
#define   global_perif_sticky_rst_usb_core_rstn_asserted     0x0
#define   global_perif_sticky_rst_usb_core_rstn_deasserted   0x1


#define   B16global_perif_sticky_rst_usb_mahb_rstn           0x0688
#define   LSb32global_perif_sticky_rst_usb_mahb_rstn         2
#define   LSb16global_perif_sticky_rst_usb_mahb_rstn         2
#define   bglobal_perif_sticky_rst_usb_mahb_rstn             1
#define   MSK32global_perif_sticky_rst_usb_mahb_rstn         0x00000004
#define   global_perif_sticky_rst_usb_mahb_rstn_asserted     0x0
#define   global_perif_sticky_rst_usb_mahb_rstn_deasserted   0x1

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


//**************************** Function definitions ****************************

//--------------------------------------------------------------------+
// USB PHY
//--------------------------------------------------------------------+

int usb_phy_init(void)
{
	uint32_t data;

	// 1.	Trigger usb0SyncReset (set usb0SyncReset to 1). No read back because no read modify write that could trigger other agent reset
    hw_reg_write(GLOBAL_BASE_ADDRESS + B16global_perif_rst_usb_sync_rst, MSK32global_perif_rst_usb_sync_rst);

	//2.	Assert sticky resets to USBOTG PHY and MAC. (set usb0PhyRstn, usb0CoreRstn and usb0MahbRstn to 0)
    data = hw_reg_read( GLOBAL_BASE_ADDRESS + B16global_perif_sticky_rst_usb_phy_rstn);
	data &= ~(MSK32global_perif_sticky_rst_usb_phy_rstn | MSK32global_perif_sticky_rst_usb_core_rstn | MSK32global_perif_sticky_rst_usb_mahb_rstn);
	hw_reg_write( GLOBAL_BASE_ADDRESS + B16global_perif_sticky_rst_usb_phy_rstn, data);

	// TODO .check usb phy reg0 and reg1 offset
    // 3.1. Program USB_CTRL0
	hw_reg_write(MEMMAP_USB_PHY_REG_BASE  + /*RA_usbPHY_USB_CTRL0 */ 0, g_usb_phy_ctrl0);
    // 3.2 Program USB_CTRL1
	hw_reg_write(MEMMAP_USB_PHY_REG_BASE  + /*RA_usbPHY_USB_CTRL1*/ 4 , g_usb_phy_ctrl1);

	//4.	De-assert sticky resets PHY only. (set usb0PhyRstn to 1)
	data |= MSK32global_perif_sticky_rst_usb_phy_rstn;
	hw_reg_write( GLOBAL_BASE_ADDRESS + B16global_perif_sticky_rst_usb_phy_rstn,data);
	//5.	Wait more than 45us
	{   //busy wait here
		volatile int x;
		for(x=0; x<1000; x++)
			__asm("nop");
	}
	//6.	De-assert core(set usb0CoreRstn and usb0MahbRstn to 1).
	data |= (MSK32global_perif_sticky_rst_usb_core_rstn|MSK32global_perif_sticky_rst_usb_mahb_rstn);
	hw_reg_write( GLOBAL_BASE_ADDRESS + B16global_perif_sticky_rst_usb_phy_rstn,data);


	return 0;
}


int usb2_phy_set_post_reset_conf()
{
	// TODO .check usb phy reg0 and reg1 offset
    // 3.1. Program USB_CTRL0
	//hw_reg_write(MEMMAP_USB_PHY_REG_BASE  + /*RA_usbPHY_USB_CTRL0 */ 0, g_usb_phy_ctrl0);
    // 3.2 Program USB_CTRL1
	hw_reg_write(MEMMAP_USB_PHY_REG_BASE  + /*RA_usbPHY_USB_CTRL1*/ 4 , g_usb_phy_ctrl1);
	TU_LOG1("USB_PHY: Updated USB CTR1 settings [0x%08x] : 0x%08x\n", MEMMAP_USB_PHY_REG_BASE+4, g_usb_phy_ctrl1);
  return 0;
}


int usb2_phy_status(int long_dump)
{
#if	CFG_TUSB_DEBUG
	int i;
	uint32_t addr, data;

	for (i=0 ; i<6; i++){
		addr = MEMMAP_USB_PHY_REG_BASE + i*4;
		data = hw_reg_read(addr);
		//TU_LOG1("USB_PHY: [0x%08lx] %12s : 0x%08lx\n",addr, phy_reg_name[i], data);
		TU_LOG1("USB_PHY: [0x%08x] : 0x%08x\n", addr, data);
	}
#endif
	return 0;
}
