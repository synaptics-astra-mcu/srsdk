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
 * @file	usb_phy.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the USB PHY driver
 *
 * @details
 */

#ifndef _USB_PHY_H_
#define _USB_PHY_H_

#ifdef __cplusplus
extern "C" {
#endif


/****************************** Include files *********************************/

#include <stdint.h>
#include "tusb_common.h"
#if !CONFIG_ROM_RAM_IFC_ENABLED
#include "usb_platform.h"
#endif
#include "dwc2_type.h"

/*************************** Macro definitions *******************************/

// Forward declaration
int32_t usb_driver_event(e_driver_event event_id, void *msg);
extern usb_dev_t USB_DRIVER_ctx;

#define DWC2_REG(usb_dev, _port)   ((dwc2_regs_t*)  usb_dev->_dwc2_controller[_port].reg_base)

int usb_phy_init(void);
int usb2_klamath_clock_enable(int id, int enable);
int usb2_klamath_phy_hw_reset(int id);
int usb2_klamath_hw_reset(int id);
int usb2_klamath_phy_init(int id, int role);
void usb2_setup_soc();
int usb2_phy_status(int long_dump);
int usb2_phy_set_post_reset_conf();

TU_ATTR_ALWAYS_INLINE
static inline void dwc2_dcd_int_enable(uint8_t rhport)
{
    usb_dev_t *usb_dev = GET_DRIVER_CONTEXT(USB_DRIVER);
    IRQn_Type type = (IRQn_Type)usb_dev->_dwc2_controller[rhport].irqnum;
    NVIC_EnableIRQ((IRQn_Type)usb_dev->_dwc2_controller[rhport].irqnum);
}

TU_ATTR_ALWAYS_INLINE
static inline void dwc2_dcd_int_disable (uint8_t rhport)
{
    usb_dev_t *usb_dev = GET_DRIVER_CONTEXT(USB_DRIVER);
    NVIC_DisableIRQ((IRQn_Type)usb_dev->_dwc2_controller[rhport].irqnum);
}

TU_ATTR_ALWAYS_INLINE
static inline void dwc2_remote_wakeup_delay(void)
{
    // try to delay for 1 ms
    uint32_t count = SystemCoreClock / 1000;
    while ( count-- ) __NOP();
}

#ifdef __cplusplus
}
#endif

#endif	/* _USB_PHY_H_ */
