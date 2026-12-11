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
 * @details The SYNA chip contains USB PHY module. TODO add data
 */

//****************************** Include files *********************************

#include <string.h>											// for memset
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// #include "RTE_Components.h"
#include "syna_device.h"

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/

int usb2_phy_set_post_reset_conf()
{
    usb_soc_phy_reset();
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
		TU_LOG1("USB_PHY: [0x%08lx] %12s : 0x%08lx\n",addr, phy_reg_name[i], data);
		TU_LOG1("USB_PHY: [0x%08x] : 0x%08x\n", addr, data);
	}
#endif
	return 0;
}
