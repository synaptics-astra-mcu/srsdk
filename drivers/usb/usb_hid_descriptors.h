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

#if CONFIG_DAP_ENABLED
#include <stdint.h>
#include "usb_std.h"

#define USB_BCD_VERSION     0x0200    
#define USB_CTRL_EP_SIZE    64     

#define VENDOR_ID           0xcafe
#define PRODUCT_ID          0x4006

#define HID_ITF_COUNT       1

#define USB_MAX_POWER(ma)   ((ma) / 2)

#define USB_INTF_HID        0

#define DAP_HID_EP_SIZE     256

#define NUM_OF_ENDPOINTS    2

#define BCDHID              0x0111


enum
{
    USB_ATTRIBUTE_BUS_POWERED_REMOTE_WAKEUP = 0xa0,
};

enum{
    USB_HID_DEVICE_CLASS = 3,
};

enum
{
    USB_HID_DESCRIPTOR          = 0x21,
    USB_HID_REPORT_DESCRIPTOR   = 0x22,
    USB_HID_PHYSICAL_DESCRIPTOR = 0x23,
};

enum
{
    USB_HID_EP_SEND  = 1,
    USB_HID_EP_RECV  = 2,
    USB_BULK_EP_RECV = 3,
    USB_BULK_EP_SEND = 4,
    USB_CDC_EP_COMM  = 5,
    USB_CDC_EP_SEND  = 6,
    USB_CDC_EP_RECV  = 7,
};

typedef struct USB_PACK
{
    uint8_t  bLength            ; ///< Size of descriptor
    uint8_t  bDescriptorType    ; ///< Device Qualifier Type
    uint16_t bcdUSB             ; ///< USB specification version number (e.g., 0200H for V2.00)

    uint8_t  bDeviceClass       ; ///< Class Code
    uint8_t  bDeviceSubClass    ; ///< SubClass Code
    uint8_t  bDeviceProtocol    ; ///< Protocol Code

    uint8_t  bMaxPacketSize0    ; ///< Maximum packet size for other speed
    uint8_t  bNumConfigurations ; ///< Number of Other-speed Configurations
    uint8_t  bReserved          ; ///< Reserved for future use, must be zero
} usb_device_qualifier_descriptor_t;

typedef struct USB_PACK
{
    uint8_t   bLength;
    uint8_t   bDescriptorType;
    uint16_t  bcdHID;
    uint8_t   bCountryCode;
    uint8_t   bNumDescriptors;
    uint8_t   bDescriptorType1;
    uint16_t  wDescriptorLength;
} usb_hid_descriptor_t;

typedef struct USB_PACK
{
    usb_configuration_descriptor_t                   configuration;
    usb_interface_descriptor_t                       hid_interface;
    usb_hid_descriptor_t                             hid;
    usb_endpoint_descriptor_t                        hid_ep_in;
    usb_endpoint_descriptor_t                        hid_ep_out;
} usb_configuration_hierarchy_t;

uint8_t const * tud_hid_descriptor_report_cb(uint8_t instance);

#endif
