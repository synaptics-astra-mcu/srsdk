/*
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
 * @file	usb_platform.h
 *
 * @brief	This file contains definitions, variable and function declarations of the
 * 		 	Watchdog driver platform interface.
 *
 * @details
 */

#ifndef _USB_PLATFORM_H_
#define _USB_PLATFORM_H_

#ifdef __cplusplus
extern "C" {
#endif

/****************************** Include files *********************************/
#include "sl2610_device.h"
// #include "dwc2_type.h"
#include "dcd_dwc2_syna.h"
/*************************** Function Declarations ****************************/

extern usb_dev_t USB_DRIVER_ctx;
void usb_runtime_init_hw(void);

#define IRQ_SOC2MCU_usb0            0
#define IRQ_SOC2MCU_usb1            3
#define START_USB0_REG              0xF7B00000
#define START_USB1_REG              0xF7B20000
#define DWC2_REG_BASE0              SOCREG_REGION(START_USB0_REG)
#define DWC2_REG_BASE1              SOCREG_REGION(START_USB1_REG)
#define USB2_FIFO_SIZE              (0x1098*4)
#define USB0_IRQn                   SOC2MCU_USB0_IRQn + IRQ_SOC2MCU_usb0
#define USB1_IRQn                   SOC2MCU_USB0_IRQn + IRQ_SOC2MCU_usb1
#define SET_USB_DWC2_0_HW           {.reg_base = DWC2_REG_BASE0, .irqnum = USB0_IRQn, .ep_count = DWC2_EP_MAX, .ep_fifo_size = USB2_FIFO_SIZE}
#define SET_USB_DWC2_1_HW           {.reg_base = DWC2_REG_BASE1, .irqnum = USB1_IRQn, .ep_count = DWC2_EP_MAX, .ep_fifo_size = USB2_FIFO_SIZE}
#define SET_USB_DWC2_HW()           {SET_USB_DWC2_0_HW, SET_USB_DWC2_1_HW }

static inline uint16_t calc_grxfsiz(uint16_t max_ep_size, uint8_t ep_count);

typedef enum {
  E_USB_BUS_RESET_EVENT = 0,
  E_USB_EDPT_OPEN_EVENT = 1,
  E_USB_UPDATE_GRXFSIZ_EVENT = 2,
} e_usb_event;

#ifdef __cplusplus
}
#endif

#endif	/* _USB_PLATFORM_H_ */