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

#include "usb_descriptors.h"
#include <string.h>
#include "logger.h"

// ---------------------------------------------------------------------------
// String Descriptor Storage
// ---------------------------------------------------------------------------

#define TUSB_STRING_MAX       127
typedef char tusb_str_t[TUSB_STRING_MAX];

static tusb_str_t USB_DEVICE_MANUFACTURER = "";
static tusb_str_t USB_DEVICE_PRODUCT      = "";
static tusb_str_t USB_DEVICE_SERIAL       = "";

// Language ID (0x0409 = English)
static const uint8_t USB_DEVICE_LANGUAGE[2] = { 0x09, 0x04 };

// String table
static char const * tinyusb_string_desc_table[] =
{
    (char const*)USB_DEVICE_LANGUAGE,   // 0: Language
    USB_DEVICE_MANUFACTURER,            // 1: Manufacturer
    USB_DEVICE_PRODUCT,                 // 2: Product
    USB_DEVICE_SERIAL                    // 3: Serial
};

static const uint8_t STRING_DESC_COUNT =
        sizeof(tinyusb_string_desc_table) / sizeof(tinyusb_string_desc_table[0]);

// ---------------------------------------------------------------------------
// Device Descriptor
// ---------------------------------------------------------------------------

static tusb_desc_device_t device_desc =
{
    .bLength            = sizeof(tusb_desc_device_t),
    .bDescriptorType    = TUSB_DESC_DEVICE,
    .bcdUSB             = 0x0200,
    .bDeviceClass       = 0x02,
    .bDeviceSubClass    = 0x00,
    .bDeviceProtocol    = 0x00,
    .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,

    .idVendor           = 0x06CB,
    .idProduct          = 0x019E,
    .bcdDevice          = 0x0100,

    .iManufacturer      = 0x01,
    .iProduct           = 0x02,
    .iSerialNumber      = 0x03,

    .bNumConfigurations = 0x01
};

// Allow bootloader to set VID/PID dynamically
void usb_desc_init_cdc(uint16_t vid, uint16_t pid, uint16_t bcd)
{
    device_desc.idVendor  = vid;
    device_desc.idProduct = pid;
    device_desc.bcdDevice = bcd;
}

// ---------------------------------------------------------------------------
// CDC Configuration Descriptor
// ---------------------------------------------------------------------------
// Single CDC-ACM interface: communication + data interface
// Based on TinyUSB example, but minimal for bootloader

enum
{
    ITF_NUM_CDC = 0,
    ITF_NUM_CDC_DATA,
    ITF_NUM_TOTAL
};

#define CONFIG_TOTAL_LEN    (TUD_CONFIG_DESC_LEN + TUD_CDC_DESC_LEN)

static uint8_t const config_desc[] =
{
    // Config number, interface count, string index, total length, attributes, power in mA
    TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN, 0x00, 100),

    // CDC Interface
    TUD_CDC_DESCRIPTOR(ITF_NUM_CDC, 4, 0x81, 8, 0x02, 0x82, 512)
};

uint8_t const * tud_descriptor_configuration_cb(uint8_t index)
{
    return config_desc;
}

// ---------------------------------------------------------------------------
// Device descriptor callback
// ---------------------------------------------------------------------------

uint8_t const * tud_descriptor_device_cb(void)
{
    return (uint8_t const *)&device_desc;
}

// ---------------------------------------------------------------------------
// String descriptor callback
// ---------------------------------------------------------------------------

uint16_t const * tud_descriptor_string_cb(uint8_t index, uint16_t langid)
{
    static uint16_t desc[1 + TUSB_STRING_MAX];  // UTF-16 output buffer

    if (index >= STRING_DESC_COUNT)
        return NULL;

    uint8_t chr_count;
    const char *str;

    if (index == 0)
    {
        desc[1] = USB_DEVICE_LANGUAGE[0] | (USB_DEVICE_LANGUAGE[1] << 8);
        chr_count = 1;
    }
    else
    {
        str = tinyusb_string_desc_table[index];

        // char count
        chr_count = strlen(str);
        if (chr_count > TUSB_STRING_MAX)
            chr_count = TUSB_STRING_MAX;

        for (uint8_t i=0; i < chr_count; i++)
            desc[1 + i] = (uint8_t)str[i];
    }

    // Setup header: length + type
    desc[0] = (TUSB_DESC_STRING << 8) | (2*chr_count + 2);

    return desc;
}

// ---------------------------------------------------------------------------
// Public setters
// ---------------------------------------------------------------------------

void usb_desc_set_manufacturer(const char *s)
{
    strncpy(USB_DEVICE_MANUFACTURER, s, TUSB_STRING_MAX-1);
}

void usb_desc_set_product(const char *s)
{
    strncpy(USB_DEVICE_PRODUCT, s, TUSB_STRING_MAX-1);
}

void usb_desc_set_serial(const char *s)
{
    strncpy(USB_DEVICE_SERIAL, s, TUSB_STRING_MAX-1);
}
