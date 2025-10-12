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
#include <stdio.h>
#include <stdint.h>
#include "usb_descriptors.h"
#include "usb_std.h"
#include "usbd.h"
#include "logger.h"

uint8_t const desc_hid_report[30] =
{
    0x05, 0x01,        // Usage Page (Generic Desktop Ctrls)
    0x09, 0x00,        // Usage (Undefined)
    0xa1, 0x01,        // Collection (Application)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xff, 0x00,  //   Logical Maximum (255)
    0x75, 0x08,        //   Report Size (8)
    0x96, 0x00, 0x02,  //   Report Count (512)
    0x09, 0x00,        //   Usage (Undefined)
    0x81, 0x82,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)
    0x75, 0x08,        //   Report Size (8)
    0x96, 0x00, 0x02,  //   Report Count (512)
    0x09, 0x00,        //   Usage (Undefined)
    0x91, 0x82,        //   Output (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Volatile)
    0xc0,              // End Collection
};

static usb_device_descriptor_t hid_device_descriptor = {
    .bLength            = sizeof(usb_device_descriptor_t),
    .bDescriptorType    = USB_DEVICE_DESCRIPTOR,
    .bcdUSB             = USB_BCD_VERSION,
#if HAL_CONFIG_ENABLE_VCP
    .bDeviceClass       = USB_DEVICE_CLASS_MISCELLANEOUS,
    .bDeviceSubClass    = USB_DEVICE_SUBCLASS_COMMON,
    .bDeviceProtocol    = USB_DEVICE_PROTOCOL_INTERFACE_ASSOCIATION,
#else
    .bDeviceClass       = 0x00,
    .bDeviceSubClass    = 0x00,
    .bDeviceProtocol    = 0x00,
#endif
    .bMaxPacketSize0    = USB_CTRL_EP_SIZE,
    .idVendor           = VENDOR_ID,
#if HAL_CONFIG_ENABLE_VCP
    .idProduct          = PRODUCT_ID,
#else
    .idProduct          = PRODUCT_ID,
#endif
    .bcdDevice          = 0x0100,
    .iManufacturer      = 0x01,
    .iProduct           = 0x02,
    .iSerialNumber      = 0x03,
    .bNumConfigurations = 1,
}; 

static usb_device_qualifier_descriptor_t device_qualifier_descriptor = {
    .bLength = sizeof(usb_device_qualifier_descriptor_t),
    .bDescriptorType = USB_DEVICE_QUALIFIER_DESCRIPTOR,
    .bcdUSB = USB_BCD_VERSION,
#if HAL_CONFIG_ENABLE_VCP
    .bDeviceClass       = USB_DEVICE_CLASS_MISCELLANEOUS,
    .bDeviceSubClass    = USB_DEVICE_SUBCLASS_COMMON,
    .bDeviceProtocol    = USB_DEVICE_PROTOCOL_INTERFACE_ASSOCIATION,
#else
    .bDeviceClass       = 0x00,
    .bDeviceSubClass    = 0x00,
    .bDeviceProtocol    = 0x00,
#endif
    .bMaxPacketSize0 = USB_CTRL_EP_SIZE,
    .bNumConfigurations = 1,
    .bReserved = 0
}; 

const __attribute__((aligned(4))) usb_configuration_hierarchy_t usb_configuration_hierarchy = {
    .configuration =
    {
    .bLength             = sizeof(usb_configuration_descriptor_t),
    .bDescriptorType     = USB_CONFIGURATION_DESCRIPTOR,
    .wTotalLength        = sizeof(usb_configuration_hierarchy_t),
    .bNumInterfaces      = 5,
    .bConfigurationValue = 1,
    .iConfiguration      = 0,
    .bmAttributes        = USB_ATTRIBUTE_BUS_POWERED_REMOTE_WAKEUP, 
    .bMaxPower           = USB_MAX_POWER(500),
    },

  // CMSIS-DAP v1
    .hid_interface =
    {
    .bLength             = sizeof(usb_interface_descriptor_t),
    .bDescriptorType     = USB_INTERFACE_DESCRIPTOR,
    .bInterfaceNumber    = USB_INTF_HID,
    .bAlternateSetting   = 0,
    .bNumEndpoints       = NUM_OF_ENDPOINTS,
    .bInterfaceClass     = USB_HID_DEVICE_CLASS,
    .bInterfaceSubClass  = 0,
    .bInterfaceProtocol  = 0,
    .iInterface          = USB_STR_CMSIS_DAP_V1,
    },

    .hid =
    {
    .bLength             = sizeof(usb_hid_descriptor_t),
    .bDescriptorType     = USB_HID_DESCRIPTOR,
    .bcdHID              = BCDHID,
    .bCountryCode        = 0,
    .bNumDescriptors     = 1,
    .bDescriptorType1    = USB_HID_REPORT_DESCRIPTOR,
    .wDescriptorLength   = sizeof(desc_hid_report),
    },

    .hid_ep_in =
    {
    .bLength             = sizeof(usb_endpoint_descriptor_t),
    .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
    .bEndpointAddress    = USB_IN_ENDPOINT | USB_HID_EP_SEND,
    .bmAttributes        = USB_INTERRUPT_ENDPOINT,
    .wMaxPacketSize      = DAP_HID_EP_SIZE,
    .bInterval           = 1,
    },

    .hid_ep_out =
    {
    .bLength             = sizeof(usb_endpoint_descriptor_t),
    .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
    .bEndpointAddress    = USB_OUT_ENDPOINT | USB_HID_EP_RECV,
    .bmAttributes        = USB_INTERRUPT_ENDPOINT,
    .wMaxPacketSize      = DAP_HID_EP_SIZE,
    .bInterval           = 1,
    },

#if HAL_CONFIG_ENABLE_VCP
    // VCP
    .iad =
    {
        .bLength             = sizeof(usb_interface_association_descriptor_t),
        .bDescriptorType     = USB_INTERFACE_ASSOCIATION_DESCRIPTOR,
        .bFirstInterface     = USB_INTF_CDC_COMM,
        .bInterfaceCount     = 2,
        .bFunctionClass      = USB_CDC_COMM_CLASS,
        .bFunctionSubClass   = USB_CDC_ACM_SUBCLASS,
        .bFunctionProtocol   = 0,
        .iFunction           = USB_STR_COM_PORT,
    },

    .interface_comm =
    {
        .bLength             = sizeof(usb_interface_descriptor_t),
        .bDescriptorType     = USB_INTERFACE_DESCRIPTOR,
        .bInterfaceNumber    = USB_INTF_CDC_COMM,
        .bAlternateSetting   = 0,
        .bNumEndpoints       = 1,
        .bInterfaceClass     = USB_CDC_COMM_CLASS,
        .bInterfaceSubClass  = USB_CDC_ACM_SUBCLASS,
        .bInterfaceProtocol  = 0,
        .iInterface          = 0,
    },

    .cdc_header =
    {
        .bFunctionalLength   = sizeof(usb_cdc_header_functional_descriptor_t),
        .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
        .bDescriptorSubtype  = USB_CDC_HEADER_SUBTYPE,
        .bcdCDC              = USB_CDC_BCD_VERSION,
    },

    .cdc_acm =
    {
        .bFunctionalLength   = sizeof(usb_cdc_abstract_control_managment_descriptor_t),
        .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
        .bDescriptorSubtype  = USB_CDC_ACM_SUBTYPE,
        .bmCapabilities      = USB_CDC_ACM_SUPPORT_LINE_REQUESTS | USB_CDC_ACM_SUPPORT_SENDBREAK_REQUESTS,
    },

    .cdc_call_mgmt =
    {
        .bFunctionalLength   = sizeof(usb_cdc_call_managment_functional_descriptor_t),
        .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
        .bDescriptorSubtype  = USB_CDC_CALL_MGMT_SUBTYPE,
        .bmCapabilities      = 0,
        .bDataInterface      = USB_INTF_CDC_DATA,
    },

    .cdc_union =
    {
        .bFunctionalLength   = sizeof(usb_cdc_union_functional_descriptor_t),
        .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
        .bDescriptorSubtype  = USB_CDC_UNION_SUBTYPE,
        .bMasterInterface    = USB_INTF_CDC_COMM,
        .bSlaveInterface0    = USB_INTF_CDC_DATA,
    },

    .ep_comm =
    {
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = USB_IN_ENDPOINT | USB_CDC_EP_COMM,
        .bmAttributes        = USB_INTERRUPT_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_COMM_EP_SIZE,
        .bInterval           = 1,
    },

    .interface_data =
    {
        .bLength             = sizeof(usb_interface_descriptor_t),
        .bDescriptorType     = USB_INTERFACE_DESCRIPTOR,
        .bInterfaceNumber    = USB_INTF_CDC_DATA,
        .bAlternateSetting   = 0,
        .bNumEndpoints       = 2,
        .bInterfaceClass     = USB_CDC_DATA_CLASS,
        .bInterfaceSubClass  = USB_CDC_NO_SUBCLASS,
        .bInterfaceProtocol  = 0,
        .iInterface          = 0,
    },

    .ep_in =
    {
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = USB_IN_ENDPOINT | USB_CDC_EP_SEND,
        .bmAttributes        = USB_BULK_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_DATA_EP_SIZE,
        .bInterval           = 0,
    },

    .ep_out =
    {
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = USB_OUT_ENDPOINT | USB_CDC_EP_RECV,
        .bmAttributes        = USB_BULK_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_DATA_EP_SIZE,
        .bInterval           = 0,
    },
    // CDC 1
// CDC 1
.iad_1 =
{
    .bLength             = sizeof(usb_interface_association_descriptor_t),
    .bDescriptorType     = USB_INTERFACE_ASSOCIATION_DESCRIPTOR,
    .bFirstInterface     = USB_INTF_CDC1_COMM,
    .bInterfaceCount     = 2,
    .bFunctionClass      = USB_CDC_COMM_CLASS,
    .bFunctionSubClass   = USB_CDC_ACM_SUBCLASS,
    .bFunctionProtocol   = 0,
    .iFunction           = USB_STR_COM_PORT_1,
},

.interface_comm_1 =
{
    .bLength             = sizeof(usb_interface_descriptor_t),
    .bDescriptorType     = USB_INTERFACE_DESCRIPTOR,
    .bInterfaceNumber    = USB_INTF_CDC1_COMM,
    .bAlternateSetting   = 0,
    .bNumEndpoints       = 1,
    .bInterfaceClass     = USB_CDC_COMM_CLASS,
    .bInterfaceSubClass  = USB_CDC_ACM_SUBCLASS,
    .bInterfaceProtocol  = 0,
    .iInterface          = 0,
},

.cdc_header_1 =
{
    .bFunctionalLength   = sizeof(usb_cdc_header_functional_descriptor_t),
    .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
    .bDescriptorSubtype  = USB_CDC_HEADER_SUBTYPE,
    .bcdCDC              = USB_CDC_BCD_VERSION,
},

.cdc_acm_1 =
{
    .bFunctionalLength   = sizeof(usb_cdc_abstract_control_managment_descriptor_t),
    .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
    .bDescriptorSubtype  = USB_CDC_ACM_SUBTYPE,
    .bmCapabilities      = USB_CDC_ACM_SUPPORT_LINE_REQUESTS | USB_CDC_ACM_SUPPORT_SENDBREAK_REQUESTS,
},

.cdc_call_mgmt_1 =
{
    .bFunctionalLength   = sizeof(usb_cdc_call_managment_functional_descriptor_t),
    .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
    .bDescriptorSubtype  = USB_CDC_CALL_MGMT_SUBTYPE,
    .bmCapabilities      = 0,
    .bDataInterface      = USB_INTF_CDC1_DATA,
},

.cdc_union_1 =
{
    .bFunctionalLength   = sizeof(usb_cdc_union_functional_descriptor_t),
    .bDescriptorType     = USB_CS_INTERFACE_DESCRIPTOR,
    .bDescriptorSubtype  = USB_CDC_UNION_SUBTYPE,
    .bMasterInterface    = USB_INTF_CDC1_COMM,
    .bSlaveInterface0    = USB_INTF_CDC1_DATA,
},

.ep_comm_1 =
{
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = 0x82,
        .bmAttributes        = USB_INTERRUPT_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_COMM_EP_SIZE,
        .bInterval           = 1,
},

.interface_data_1 =
{
    .bLength             = sizeof(usb_interface_descriptor_t),
    .bDescriptorType     = USB_INTERFACE_DESCRIPTOR,
    .bInterfaceNumber    = USB_INTF_CDC1_DATA,
    .bAlternateSetting   = 0,
    .bNumEndpoints       = 2,
    .bInterfaceClass     = USB_CDC_DATA_CLASS,
    .bInterfaceSubClass  = USB_CDC_NO_SUBCLASS,
    .bInterfaceProtocol  = 0,
    .iInterface          = 0,
},

.ep_in_1 =
{
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = 0x83,
        .bmAttributes        = USB_BULK_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_DATA_EP_SIZE,
        .bInterval           = 0,
},

.ep_out_1 =
{
        .bLength             = sizeof(usb_endpoint_descriptor_t),
        .bDescriptorType     = USB_ENDPOINT_DESCRIPTOR,
        .bEndpointAddress    = 0x03,
        .bmAttributes        = USB_BULK_ENDPOINT,
        .wMaxPacketSize      = USB_VCP_DATA_EP_SIZE,
        .bInterval           = 0,
},
#endif
};

__attribute__ ((used)) uint8_t const *tud_descriptor_hid_device_cb(void)
{
    return (uint8_t const *)&hid_device_descriptor;
}

__attribute__ ((used)) uint8_t const *tud_descriptor_hierarchy_cb(uint8_t index)
{
    return &usb_configuration_hierarchy;
}

__attribute__ ((used)) uint8_t const* tud_descriptor_hid_device_qualifier_cb(void)
{
    return (uint8_t const *)&device_qualifier_descriptor;
}

uint8_t const * tud_hid_descriptor_report_cb(uint8_t itf)
{
    return desc_hid_report;
}
#endif
