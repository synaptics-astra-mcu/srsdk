/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2024 Synaptics Incorporated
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
 * @file	watchdog_platform.c
 *
 * @brief	This file acts as platform interface for the Watchdog driver
 *
 */
#if CONFIG_MODULE_BL_USB_ENABLED

/****************************** Include files *********************************/
#include <stdio.h>
#include <string.h>
#include "dev_common.h"
#include "usb_platform.h"
#include "logger.h"
#include "dwc2_type.h"

extern void dcd_int_handler(uint8_t rhport);

typedef struct {
  uint16_t ep_size;
  uint8_t ep_count;
} grxfsiz_params_t;

typedef struct {
  e_usb_event event_id;
  void *p_msg;
} dwc2_usb_event_t;

usb_dev_t USB_DRIVER_ctx;    // <-- real storage

ISR_CODE void PERIF_USB_Handler(void)
{
    dcd_int_handler(0);
}

void usb_runtime_init_hw(void)
{
    USB_DRIVER_ctx.max_instances = DWC2_MAX_INSTANCES;

    USB_DRIVER_ctx._dwc2_controller[0].reg_base     = DWC2_REG_BASE0;
    USB_DRIVER_ctx._dwc2_controller[0].irqnum       = USB0_IRQn;
    USB_DRIVER_ctx._dwc2_controller[0].ep_count     = DWC2_EP_MAX;
    USB_DRIVER_ctx._dwc2_controller[0].ep_fifo_size = USB2_FIFO_SIZE;

#if DWC2_MAX_INSTANCES > 1
    USB_DRIVER_ctx._dwc2_controller[1].reg_base     = DWC2_REG_BASE1;
    USB_DRIVER_ctx._dwc2_controller[1].irqnum       = USB1_IRQn;
    USB_DRIVER_ctx._dwc2_controller[1].ep_count     = DWC2_EP_MAX;
    USB_DRIVER_ctx._dwc2_controller[1].ep_fifo_size = USB2_FIFO_SIZE;
#endif

    USB_DRIVER_ctx.hw_event = usb_driver_event;
}

static uint16_t handle_usb_events(void* p_usb)
{
    dwc2_usb_event_t* u_event = (dwc2_usb_event_t *)p_usb;
    grxfsiz_params_t* params;

    switch (u_event->event_id)
    {
        case E_USB_EDPT_OPEN_EVENT:
            params = (grxfsiz_params_t *)u_event->p_msg;
            return calc_grxfsiz(params->ep_size, params->ep_count);
            break;
        case E_USB_UPDATE_GRXFSIZ_EVENT:
            return 0;
            break;
        default:
            return 0;
    }
}

int32_t usb_driver_event(e_driver_event event_id, void *msg)
{
    switch(event_id) {
        case DRIVER_EVENT_MSG:
            return handle_usb_events(msg);
            break;
        case DRIVER_EVENT_HW_RESET:
            break;
        case DRIVER_EVENT_GBL_INIT:
            break;
        case DRIVER_EVENT_GBL_DEINIT:
            break;
        default:
            return -1;
        }
    return 0;
}

/* Calculate the RX FIFO size according to recommendations from reference manual */
uint16_t calc_grxfsiz(uint16_t max_ep_size, uint8_t ep_count)
{
#ifdef TRY_EXT_FIXES_3
    return 128;
#else
  return 15 + 2 * (max_ep_size / 4) + 2 * ep_count;
#endif
}

#endif
