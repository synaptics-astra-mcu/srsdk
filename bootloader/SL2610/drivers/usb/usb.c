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

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "sl2610_device.h"

#include "Driver_Common.h"
#include "dev_common.h"
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "logger.h"

#include "usb_phy.h"
#include "tusb.h"
#include "usb.h"
#include "usbd.h"
#include "device/usbd_pvt.h"
#include "class/cdc/cdc_device.h"
#include "usb_descriptors.h"

#define USB_RX_BUF_SIZE   1024
#define USB_TX_BUF_SIZE   64

static uint8_t usb_rx_buf[USB_RX_BUF_SIZE];
static uint8_t usb_tx_buf[USB_TX_BUF_SIZE];
static uint32_t usb_rx_len = 0;

extern int dwc2_check_if_alive(uint8_t rhport);

void tud_mount_cb(void)
{
    LOG_ERROR(LOG_MOD_USB, "USB MOUNTED\n");
}

void tud_umount_cb(void)
{
    LOG_ERROR(LOG_MOD_USB, "USB UNMOUNTED\n");
}

void get_usb_version(void)
{
    LOG_INFO(LOG_MOD_USB, "USB Version: %s\n", CONFIG_TINYUSB_VERSION);
}

uint32_t usb_init() {
    uint32_t rc;

    usb_desc_set_manufacturer("Synaptics");
    usb_desc_set_product("SL2610 Bootloader");
    usb_desc_set_serial("6&333FCB27&0&0001");

    usb_runtime_init_hw();
    usb2_setup_soc();
    usb2_klamath_clock_enable(0, 1);

    usb2_klamath_hw_reset(0);
    usb2_klamath_phy_init(0, 1);
    usb2_phy_status(0);
    usbd_int_set(1);
    bool res = dwc2_check_if_alive(BOARD_TUD_RHPORT);
    if (!res)
    {
        LOG_WARNING(LOG_MOD_USB, "!!!! USB Device (DWC) is not connected, exiting !!!!\n");
        return 1;
    }
    tud_init(BOARD_TUD_RHPORT);
    return 0;
}

uint32_t usb_deinit() {
    tud_disconnect();
    tud_task();
    usbd_int_set(0);
    usb2_klamath_hw_reset(0);
    usb2_klamath_clock_enable(0, 0);   // disable clock
    for (volatile int i = 0; i < 50000; i++){
        __NOP();
    }
    return 0;
}