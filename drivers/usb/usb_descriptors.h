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

#define DAP_HID_EP_SIZE     256

#define NUM_OF_ENDPOINTS    2

#define BCDHID              0x0111

#define HAL_CONFIG_ENABLE_VCP       1

#define USB_CDC_BCD_VERSION    0x0110

#define USB_VCP_DATA_EP_SIZE   512

#define USB_VCP_COMM_EP_SIZE   64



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
    USB_CDC1_EP_COMM = 8,
    USB_CDC1_EP_SEND = 9,
    USB_CDC1_EP_RECV = 10,
};

enum
{
    USB_INTF_HID,
#if HAL_CONFIG_ENABLE_VCP
    USB_INTF_CDC_COMM,
    USB_INTF_CDC_DATA,
    USB_INTF_CDC1_COMM,
    USB_INTF_CDC1_DATA,
#endif
    USB_INTF_COUNT,
};

enum
{
    USB_STR_ZERO,
    USB_STR_MANUFACTURER,
    USB_STR_PRODUCT,
    USB_STR_SERIAL_NUMBER,
    USB_STR_CMSIS_DAP_V1,
    USB_STR_CMSIS_DAP_V2,
#if HAL_CONFIG_ENABLE_VCP
    USB_STR_COM_PORT,
    USB_STR_COM_PORT_1,
#endif
    USB_STR_COUNT,
};

enum
{
  USB_CDC_DEVICE_CLASS  = 2,  // USB Communication Device Class
  USB_CDC_COMM_CLASS    = 2,  // CDC Communication Class Interface
  USB_CDC_DATA_CLASS    = 10, // CDC Data Class Interface
};

enum
{
    USB_CDC_NO_SUBCLASS   = 0,
    USB_CDC_DLCM_SUBCLASS = 1, // Direct Line Control Model
    USB_CDC_ACM_SUBCLASS  = 2, // Abstract Control Model
    USB_CDC_TCM_SUBCLASS  = 3, // Telephone Control Model
    USB_CDC_MCCM_SUBCLASS = 4, // Multi-Channel Control Model
    USB_CDC_CCM_SUBCLASS  = 5, // CAPI Control Model
    USB_CDC_ETH_SUBCLASS  = 6, // Ethernet Networking Control Model
    USB_CDC_ATM_SUBCLASS  = 7, // ATM Networking Control Model  
};

enum
{
  USB_CDC_HEADER_SUBTYPE    = 0, // Header Functional Descriptor
  USB_CDC_CALL_MGMT_SUBTYPE = 1, // Call Management
  USB_CDC_ACM_SUBTYPE       = 2, // Abstract Control Management
  USB_CDC_UNION_SUBTYPE     = 6, // Union Functional Descriptor
};

enum
{
    // Device supports the request combination of Set_Comm_Feature,
    // Clear_Comm_Feature, and Get_Comm_Feature.
    USB_CDC_ACM_SUPPORT_FEATURE_REQUESTS   = (1 << 0),

    // Device supports the request combination of Set_Line_Coding, Set_Control_Line_State,
    // Get_Line_Coding, and the notification Serial_State.
        USB_CDC_ACM_SUPPORT_LINE_REQUESTS      = (1 << 1),

    // Device supports the request Send_Break.
    USB_CDC_ACM_SUPPORT_SENDBREAK_REQUESTS = (1 << 2),

    // Device supports the notification Network_Connection.
    USB_CDC_ACM_SUPPORT_NOTIFY_REQUESTS    = (1 << 3),
};

enum
{
    USB_CDC_CALL_MGMT_SUPPORTED = (1 << 0),
    USB_CDC_CALL_MGMT_OVER_DCI  = (1 << 1),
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
    uint8_t   bFunctionalLength;
    uint8_t   bDescriptorType;
    uint8_t   bDescriptorSubtype;
    uint16_t  bcdCDC;
} usb_cdc_header_functional_descriptor_t;

typedef struct USB_PACK
{
    uint8_t   bFunctionalLength;
    uint8_t   bDescriptorType;
    uint8_t   bDescriptorSubtype;
    uint8_t   bmCapabilities;
} usb_cdc_abstract_control_managment_descriptor_t;

typedef struct USB_PACK
{
    uint8_t   bFunctionalLength;
    uint8_t   bDescriptorType;
    uint8_t   bDescriptorSubtype;
    uint8_t   bmCapabilities;
    uint8_t   bDataInterface;
} usb_cdc_call_managment_functional_descriptor_t;

typedef struct USB_PACK
{
    uint8_t   bFunctionalLength;
    uint8_t   bDescriptorType;
    uint8_t   bDescriptorSubtype;
    uint8_t   bMasterInterface;
    uint8_t   bSlaveInterface0;
} usb_cdc_union_functional_descriptor_t;


typedef struct USB_PACK
{
    usb_configuration_descriptor_t                   configuration;
    usb_interface_descriptor_t                       hid_interface;
    usb_hid_descriptor_t                             hid;
    usb_endpoint_descriptor_t                        hid_ep_in;
    usb_endpoint_descriptor_t                        hid_ep_out;
#ifdef HAL_CONFIG_ENABLE_VCP
    usb_interface_association_descriptor_t           iad;
    usb_interface_descriptor_t                       interface_comm;
    usb_cdc_header_functional_descriptor_t           cdc_header;
    usb_cdc_abstract_control_managment_descriptor_t  cdc_acm;
    usb_cdc_call_managment_functional_descriptor_t   cdc_call_mgmt;
    usb_cdc_union_functional_descriptor_t            cdc_union;
    usb_endpoint_descriptor_t                        ep_comm;
    usb_interface_descriptor_t                       interface_data;
    usb_endpoint_descriptor_t                        ep_in;
    usb_endpoint_descriptor_t                        ep_out;
    usb_interface_association_descriptor_t           iad_1;
    usb_interface_descriptor_t                       interface_comm_1;
    usb_cdc_header_functional_descriptor_t           cdc_header_1;
    usb_cdc_abstract_control_managment_descriptor_t  cdc_acm_1;
    usb_cdc_call_managment_functional_descriptor_t   cdc_call_mgmt_1;
    usb_cdc_union_functional_descriptor_t            cdc_union_1;
    usb_endpoint_descriptor_t                        ep_comm_1;
    usb_interface_descriptor_t                       interface_data_1;
    usb_endpoint_descriptor_t                        ep_in_1;
    usb_endpoint_descriptor_t                        ep_out_1;
#endif
} usb_configuration_hierarchy_t;


uint8_t const * tud_hid_descriptor_report_cb(uint8_t instance);

#endif
