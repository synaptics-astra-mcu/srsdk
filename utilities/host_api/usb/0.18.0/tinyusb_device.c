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
 * @file	tinyusb_device.c
 *
 * @brief	This file contains implementation of USB HAL implemented above tinyusb
 *
 * @details
 */

/* Copyright 2015-2020 Espressif Systems (Shanghai) PTE LTD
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
 * limitations under the License
*/
//****************************** Include files *********************************

#include <stdlib.h>
#include <stdbool.h>
#include "fw_error.h"
#include "dev_common.h"
#include "logger.h"

#include "FreeRTOS.h"
#include "task.h"

#include "usb.h"
#include "usb_dev.h"
#include "usb_dev_priv.h"
#include "tusb.h"
#include "tinyusb_device.h"
#include "tusb_config.h"

//**************************** Macro definitions *******************************


/* A combination of interfaces must have a unique product id, since PC will save device driver after the first plug.
 * Same VID/PID with different interface e.g MSC (first), then CDC (later) will possibly cause system error on PC.
 *
 * Auto ProductID layout's Bitmap:
 *   [MSB]       MIDI | HID | MSC | CDC          [LSB]
 */
#define _PID_MAP(itf, n)  ( (CFG_TUD_##itf) << (n) )
#define USB_PID           (0x4000 | _PID_MAP(CDC, 0) | _PID_MAP(MSC, 1) | _PID_MAP(HID, 2) | \
                           _PID_MAP(MIDI, 3) | _PID_MAP(VENDOR, 4) )

#define USB_SYNA_VID   0xCAFE
#define USB_BCD   0x0200

#define TINYUSB_STOP_TIMEOUT_MS   500U
#define TINYUSB_STOP_POLL_DELAY_MS 1U


#define TINYUSB_CONFIG_DEFAULT() {                                      \
        .vid = USB_SYNA_VID,                                       \
        .pid = USB_PID,                                                  \
        .product_name = CONFIG_TINYUSB_DESC_PRODUCT_STRING,                 \
        .manufacturer_name = CONFIG_TINYUSB_DESC_MANUFACTURER_STRING,       \
        .serial_number = CONFIG_TINYUSB_DESC_SERIAL_STRING,                 \
        .fw_version = CONFIG_TINYUSB_DESC_BCDDEVICE,                        \
        .usb_version = 0x0200,                                          \
        .usb_class = TUSB_CLASS_MISC,                                   \
        .usb_subclass = MISC_SUBCLASS_COMMON,                           \
        .usb_protocol = MISC_PROTOCOL_IAD,                              \
        .usb_attributes = TUSB_DESC_CONFIG_ATT_SELF_POWERED,            \
        .usb_power_ma = 500,                                            \
}


//*************************** Variable Definitions *****************************
typedef enum {
    TINYUSB_LIFECYCLE_UNINITIALIZED = 0,
    TINYUSB_LIFECYCLE_INITIALIZING,
    TINYUSB_LIFECYCLE_RUNNING,
    TINYUSB_LIFECYCLE_STOP_REQUESTED,
    TINYUSB_LIFECYCLE_STOPPING,
} tinyusb_lifecycle_state_t;

static volatile tinyusb_lifecycle_state_t tinyusb_lifecycle_state = TINYUSB_LIFECYCLE_UNINITIALIZED;
static volatile TaskHandle_t tinyusb_device_task_handle = NULL;
//--------------------------------------------------------------------+
// String Descriptors
//--------------------------------------------------------------------+

// array of pointer to string descriptors

//--------------------------------------------------------------------+
// Device Descriptors
//--------------------------------------------------------------------+
#define USB_STRING_DESCRIPTOR_ARRAY_SIZE 10
typedef char *tusb_desc_strarray_device_t[USB_STRING_DESCRIPTOR_ARRAY_SIZE];

#define TUSB_STRING_LENGTH	127

typedef char tusb_str_t[TUSB_STRING_LENGTH];

static tusb_str_t USB_DEVICE_PRODUCT      = "";
static tusb_str_t USB_DEVICE_MANUFACTURER = "";
static tusb_str_t USB_DEVICE_SERIAL       = "";
static tusb_str_t USB_DEVICE_LANGUAGE     = "\x09\x04";//English (0x0409)

static uint8_t USB_DEVICE_ATTRIBUTES     = 0;
static uint16_t USB_DEVICE_POWER         = 0;

/*
 * Device Descriptor
 * */
static tusb_desc_device_t tinyusb_device_descriptor = {
        .bLength = sizeof(tusb_desc_device_t),
        .bDescriptorType = TUSB_DESC_DEVICE,
        .bcdUSB = 0,
        .bDeviceClass = 0,
        .bDeviceSubClass = 0,
        .bDeviceProtocol = 0,
        .bMaxPacketSize0 = CFG_TUD_ENDPOINT0_SIZE,

        .idVendor = 0,
        .idProduct = 0,
        .bcdDevice = 0,

        .iManufacturer = 0x01,
        .iProduct = 0x02,
        .iSerialNumber = 0x03,

        .bNumConfigurations = 0x01
};

/*
 * String Descriptors
 * */
#define MAX_STRING_DESCRIPTORS 20
#define TINYUSB_BASE_STRING_DESCRIPTOR_COUNT 4U
static uint32_t tinyusb_string_descriptor_len = TINYUSB_BASE_STRING_DESCRIPTOR_COUNT;
static char * tinyusb_string_descriptor[MAX_STRING_DESCRIPTORS] = {
        // array of pointer to string descriptors
        USB_DEVICE_LANGUAGE,    // 0: is supported language
        USB_DEVICE_MANUFACTURER,// 1: Manufacturer
        USB_DEVICE_PRODUCT,     // 2: Product
        USB_DEVICE_SERIAL,      // 3: Serials, should use chip ID
};


/*
 * Configuration Descriptor
 * */

static tinyusb_descriptor_cb_t tinyusb_loaded_interfaces_callbacks[USB_INTERFACE_MAX];
static uint16_t tinyusb_loaded_interfaces_descriptor_len[USB_INTERFACE_MAX];
static uint32_t tinyusb_loaded_interfaces_mask = 0;
static uint8_t tinyusb_loaded_interfaces_num = 0;
static uint16_t tinyusb_config_descriptor_len = 0;
static uint8_t * tinyusb_config_descriptor = NULL;

static xSemaphoreHandle usb_access_lock;


#if CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS
#if CFG_TUSB_DEBUG
	#define USBD_STACK_SIZE    USB_DEFAULT_DEVICE_STACK_SIZE_DBG
#else
	#define USBD_STACK_SIZE    USB_DEFAULT_DEVICE_STACK_SIZE
#endif

size_t g_usb_device_stack_size = USBD_STACK_SIZE;
uint8_t g_usb_device_task_priority = USB_DEFAULT_DEVICE_TASK_PRIORITY;
#else
	extern size_t g_usb_device_stack_size;
	extern uint8_t g_usb_device_task_priority;
#endif // CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS


#if configSUPPORT_STATIC_ALLOCATION
// Increase stack size when debug log is enabled
#if CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS
	StackType_t  g_usb_device_stack[USBD_STACK_SIZE];
	StaticTask_t g_usb_device_taskdef;
#else
	extern StackType_t g_usb_device_stack[];
	extern StaticTask_t g_usb_device_taskdef;
#endif // CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS
#endif // configSUPPORT_STATIC_ALLOCATION


//**************************** Function definitions ****************************

static tinyusb_lifecycle_state_t tinyusb_get_lifecycle_state(void)
{
    tinyusb_lifecycle_state_t state;

    taskENTER_CRITICAL();
    state = tinyusb_lifecycle_state;
    taskEXIT_CRITICAL();

    return state;
}

static void tinyusb_set_lifecycle_state(tinyusb_lifecycle_state_t state)
{
    taskENTER_CRITICAL();
    tinyusb_lifecycle_state = state;
    taskEXIT_CRITICAL();
}

static const char *tinyusb_lifecycle_state_name(tinyusb_lifecycle_state_t state)
{
    switch (state) {
    case TINYUSB_LIFECYCLE_UNINITIALIZED:
        return "UNINITIALIZED";
    case TINYUSB_LIFECYCLE_INITIALIZING:
        return "INITIALIZING";
    case TINYUSB_LIFECYCLE_RUNNING:
        return "RUNNING";
    case TINYUSB_LIFECYCLE_STOP_REQUESTED:
        return "STOP_REQUESTED";
    case TINYUSB_LIFECYCLE_STOPPING:
        return "STOPPING";
    default:
        return "UNKNOWN";
    }
}

static int tinyusb_take_access_lock(TickType_t wait_ticks)
{
    if (!usb_access_lock) {
        return -1;
    }

    if (xSemaphoreTake(usb_access_lock, wait_ticks) != pdPASS) {
        return -1;
    }

    return 0;
}

//--------------------------------------------------------------------+
// TinyUSB Callbacks
//--------------------------------------------------------------------+

/**
 * @brief Invoked when received GET CONFIGURATION DESCRIPTOR.
 */
__attribute__ ((used)) uint8_t const *tud_descriptor_configuration_cb(uint8_t index)
{
    //TU_LOG1("%u", index);
    return tinyusb_config_descriptor;
}

/**
 * @brief Invoked when received GET DEVICE DESCRIPTOR.
 */
__attribute__ ((used)) uint8_t const *tud_descriptor_device_cb(void)
{
    //TU_LOG1("");
    return (uint8_t const *)&tinyusb_device_descriptor;
}

/**
 * @brief Invoked when received GET STRING DESCRIPTOR request.
 */
__attribute__ ((used)) uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid)
{
    //TU_LOG1("%u (0x%x)", index, langid);
    static uint16_t _desc_str[TUSB_STRING_LENGTH];
    uint8_t chr_count;

    if (index == 0) {
        memcpy(&_desc_str[1], tinyusb_string_descriptor[0], 2);
        chr_count = 1;
    } else {
        // Convert ASCII string into UTF-16
        if (index >= tinyusb_string_descriptor_len) {
          TU_LOG1("%s: Index is out of range (%u >= %u)\n", __func__, index, tinyusb_string_descriptor_len);
          return NULL;
        }
        const char *str = tinyusb_string_descriptor[index];
        // Cap at max char
        chr_count = strlen(str);
        if (chr_count > (TUSB_STRING_LENGTH -1) ) {
            chr_count = (TUSB_STRING_LENGTH -1);
        }
        for (uint8_t i = 0; i < chr_count; i++) {
            _desc_str[1 + i] = str[i];
        }
    }
    TU_LOG3("%s: Prepared string: index=%u, len = %u, string: %s \n", __func__, index, chr_count, tinyusb_string_descriptor[index]);
    // first byte is len, second byte is string type
    _desc_str[0] = (TUSB_DESC_STRING << 8 ) | (2*chr_count + 2);

    return _desc_str;
}

__attribute__ ((used)) bool tinyusb_vendor_control_request_cb(uint8_t rhport, uint8_t stage, tusb_control_request_t const * request)
{
	return false;
}

/**
 * @brief Handle WebUSB and Vendor requests.
 */
__attribute__ ((used)) bool tud_vendor_control_xfer_cb(uint8_t rhport, uint8_t stage, tusb_control_request_t const * request)
{
    TU_LOG1("rhport: %u, stage: %u, type: 0x%x, request: 0x%x\n", rhport, stage, request->bmRequestType_bit.type, request->bRequest);
    return tinyusb_vendor_control_request_cb(rhport, stage, request);
}

/*
 * Required Callbacks
 * */

fw_err_t tinyusb_driver_install()
{
    const tusb_rhport_init_t dev_init = {
      .role = TUSB_ROLE_DEVICE,
      .speed = TUD_OPT_HIGH_SPEED ? TUSB_SPEED_HIGH : TUSB_SPEED_FULL
    };
    if (!tusb_init(TUD_OPT_RHPORT, &dev_init)) {
    	TU_LOG1("Can't initialize the TinyUSB stack.\n");
        return FW_FAIL;
    }

    if (!usb_access_lock) {
   		usb_access_lock =  xSemaphoreCreateMutex();
    }

    return FW_OK;
}


/*
 * Private API
 * */
/*
 * Endpoint Usage Tracking
 * */
typedef union {
        struct {
                uint32_t in:16;
                uint32_t out:16;
        };
        uint32_t val;
} tinyusb_endpoints_usage_t;

static tinyusb_endpoints_usage_t tinyusb_endpoints;

static bool tinyusb_reserve_in_endpoint(uint8_t endpoint)
{
    if(endpoint > 6 || (tinyusb_endpoints.in & BIT(endpoint)) != 0) {
        return false;
    }

    tinyusb_endpoints.in |= BIT(endpoint);

    return true;
}

__attribute__((unused)) static bool tinyusb_reserve_out_endpoint(uint8_t endpoint)
{
    if(endpoint > 6 || (tinyusb_endpoints.out & BIT(endpoint)) != 0) {
        return false;
    }

    tinyusb_endpoints.out |= BIT(endpoint);

    return true;
}

static bool tinyusb_reserve_duplex_endpoint(uint8_t endpoint)
{
    if(endpoint > 6 || (tinyusb_endpoints.out & BIT(endpoint) || (tinyusb_endpoints.in & BIT(endpoint))) != 0) {
        return false;
    }

    tinyusb_endpoints.in |= BIT(endpoint);
    tinyusb_endpoints.out |= BIT(endpoint);

    return true;
}



static bool tinyusb_has_available_fifos(void)
{
    uint8_t max_endpoints = 4, active_endpoints = 0;
    if( (tinyusb_loaded_interfaces_mask & BIT(USB_INTERFACE_CDC_0)) ||
        (tinyusb_loaded_interfaces_mask & BIT(USB_INTERFACE_CDC_1)) ) {
        max_endpoints = 5; //CDC endpoint 0x81 and 0x83 is actually not linked to FIFO and not used
    }

    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.in & BIT(i)) != 0) {
            active_endpoints++;
        }
    }

    return active_endpoints < max_endpoints;
}

static uint16_t tinyusb_load_descriptor(tinyusb_interface_t interface, uint8_t * dst, uint8_t * itf)
{
    if(tinyusb_loaded_interfaces_callbacks[interface]) {
        return tinyusb_loaded_interfaces_callbacks[interface](dst, itf);
    }

    return 0;
}

static uint16_t tinyusb_get_enabled_descriptor_len(void)
{
    uint16_t descriptor_len = 0;

    for (int i = 0; i < USB_INTERFACE_MAX; i++) {
        if (tinyusb_loaded_interfaces_mask & (1U << i)) {
            descriptor_len += tinyusb_loaded_interfaces_descriptor_len[i];
        }
    }

    return descriptor_len;
}

void tinyusb_reset_config_descriptor(void)
{
    if (tinyusb_config_descriptor != NULL) {
        free(tinyusb_config_descriptor);
        tinyusb_config_descriptor = NULL;
    }

    tinyusb_config_descriptor_len = 0;
}

void tinyusb_reset_loaded_interfaces_mask(void)
{
    tinyusb_loaded_interfaces_mask = 0;
}

void tinyusb_reset_loaded_interfaces_num(void)
{
    tinyusb_loaded_interfaces_num = 0;
}

void tinyusb_reset_loaded_interfaces_callbacks(void)
{
    memset(tinyusb_loaded_interfaces_callbacks, 0, sizeof(tinyusb_loaded_interfaces_callbacks));
}

void tinyusb_reset_reserved_endpoints(void)
{
    tinyusb_endpoints.val = 0;
}

void tinyusb_reset_string_descriptors(void)
{
    memset(&tinyusb_string_descriptor[TINYUSB_BASE_STRING_DESCRIPTOR_COUNT], 0,
            sizeof(tinyusb_string_descriptor) -
            (sizeof(tinyusb_string_descriptor[0]) * TINYUSB_BASE_STRING_DESCRIPTOR_COUNT));
    tinyusb_string_descriptor_len = TINYUSB_BASE_STRING_DESCRIPTOR_COUNT;
}

void tinyusb_reset_device_strings(void)
{
    memset(USB_DEVICE_PRODUCT, 0, sizeof(USB_DEVICE_PRODUCT));
    memset(USB_DEVICE_MANUFACTURER, 0, sizeof(USB_DEVICE_MANUFACTURER));
    memset(USB_DEVICE_SERIAL, 0, sizeof(USB_DEVICE_SERIAL));
}

void tinyusb_reset_access_lock(void)
{
    if (usb_access_lock != NULL) {
        vSemaphoreDelete(usb_access_lock);
        usb_access_lock = NULL;
    }
}

static fw_err_t tinyusb_fail_init(fw_err_t err, bool driver_installed)
{
    if (driver_installed && tud_inited()) {
        tud_disconnect();
        tud_deinit(TUD_OPT_RHPORT);
    }

    tinyusb_device_task_handle = NULL;
    tinyusb_reset_access_lock();
    tinyusb_reset_config_descriptor();
    tinyusb_reset_reserved_endpoints();
    tinyusb_reset_string_descriptors();
    tinyusb_reset_device_strings();
    tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_UNINITIALIZED);
    return err;
}

static bool tinyusb_load_enabled_interfaces()
{
    tinyusb_config_descriptor_len = tinyusb_get_enabled_descriptor_len() + TUD_CONFIG_DESC_LEN;
    tinyusb_config_descriptor = (uint8_t *)malloc(tinyusb_config_descriptor_len);

    if (tinyusb_config_descriptor == NULL) {
        TU_LOG1("Descriptor Malloc Failed\n");
        return false;
    }

    tinyusb_loaded_interfaces_num = 0;
    uint8_t * dst = tinyusb_config_descriptor + TUD_CONFIG_DESC_LEN;

    for(int i=0; i<USB_INTERFACE_MAX; i++) {
        if (tinyusb_loaded_interfaces_mask & (1U << i)) {
            uint16_t len = tinyusb_load_descriptor((tinyusb_interface_t)i, dst, &tinyusb_loaded_interfaces_num);
            if (!len) {
            	TU_LOG1("Descriptor Load Failed\n");
                tinyusb_reset_config_descriptor();
                tinyusb_reset_string_descriptors();
                return false;
            } else {
                dst += len;
            }
        }
    }

    uint8_t str_index = tinyusb_add_string_descriptor("TinyUSB Device");

    uint8_t descriptor[TUD_CONFIG_DESC_LEN] = {
            //num configs, interface count, string index, total length, attribute, power in mA
            TUD_CONFIG_DESCRIPTOR(1, tinyusb_loaded_interfaces_num, str_index, tinyusb_config_descriptor_len, USB_DEVICE_ATTRIBUTES, USB_DEVICE_POWER)
    };

    memcpy(tinyusb_config_descriptor, descriptor, TUD_CONFIG_DESC_LEN);

    TU_LOG1("Load Done: if_num: %u, descr_len: %u, if_mask: 0x%x\n", tinyusb_loaded_interfaces_num, tinyusb_config_descriptor_len, tinyusb_loaded_interfaces_mask);

    return true;
}

static inline char nibble_to_hex_char(uint8_t b)
{
    if (b < 0xa) {
        return '0' + b;
    } else {
        return 'a' + b - 0xa;
    }
}

static void set_usb_serial_num(void)
{
    /* Get the MAC address */
    const uint32_t mac0 = 0 /* REG_GET_FIELD(EFUSE_RD_MAC_SPI_SYS_0_REG, EFUSE_MAC_0) */;
    const uint32_t mac1 = 1 /* REG_GET_FIELD(EFUSE_RD_MAC_SPI_SYS_1_REG, EFUSE_MAC_1) */;
    uint8_t mac_bytes[6];
    memcpy(mac_bytes, &mac0, 4);
    memcpy(mac_bytes + 4, &mac1, 2);

    /* Convert to UTF16 string */
    uint8_t* srl = (uint8_t*)USB_DEVICE_SERIAL;
    for (int i = 0; i < 6; ++i) {
        uint8_t b = mac_bytes[5 - i]; /* printing from the MSB */
        if (i) {
            *srl++ = ':';
        }
        *srl++ = nibble_to_hex_char(b >> 4);
        *srl++ = nibble_to_hex_char(b & 0xf);
    }
    *srl++ = '\0';
}

static void tinyusb_apply_device_config(tinyusb_device_config_t *config)
{
    if(config->product_name) {
        snprintf(USB_DEVICE_PRODUCT, (TUSB_STRING_LENGTH -1), "%s", config->product_name);
    }
    
    if(config->manufacturer_name) {
        snprintf(USB_DEVICE_MANUFACTURER, (TUSB_STRING_LENGTH -1), "%s", config->manufacturer_name);
    }
    
    if(config->serial_number && config->serial_number[0]) {
        snprintf(USB_DEVICE_SERIAL, (TUSB_STRING_LENGTH -1), "%s", config->serial_number);
    } else {
        set_usb_serial_num();
    }
    

    USB_DEVICE_ATTRIBUTES     = config->usb_attributes;
    USB_DEVICE_POWER          = config->usb_power_ma;
    
    tinyusb_device_descriptor.bcdUSB = config->usb_version;
    tinyusb_device_descriptor.idVendor = config->vid;
    tinyusb_device_descriptor.idProduct = config->pid;
    tinyusb_device_descriptor.bcdDevice = config->fw_version;
    tinyusb_device_descriptor.bDeviceClass = config->usb_class;
    tinyusb_device_descriptor.bDeviceSubClass = config->usb_subclass;
    tinyusb_device_descriptor.bDeviceProtocol = config->usb_protocol;
}

//#define DEBUG_STACK_USAGE
// USB Device Driver task
// This top level thread process all usb events and invoke callbacks
static void usb_device_task(void* param)
{
  (void) param;
#ifdef DEBUG_STACK_USAGE
  UBaseType_t uxHighWaterMark1;
  UBaseType_t uxHighWaterMark2;
#endif
  usb_device_data_t *p_usb_dev =  usbdev_get_device();
  // RTOS forever loop
  while (1)
  {
#ifdef DEBUG_STACK_USAGE
    uxHighWaterMark1 = uxTaskGetStackHighWaterMark( NULL );
#endif
    if (tinyusb_get_lifecycle_state() == TINYUSB_LIFECYCLE_STOP_REQUESTED) {
        tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_STOPPING);

        int lock_rc = tinyusb_take_access_lock(0);
        if (lock_rc < 0) {
            tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_STOP_REQUESTED);
            vTaskDelay(1);
            continue;
        }

        tud_disconnect();
        tud_task();
        bool deinit_ok = tud_deinit(BOARD_TUD_RHPORT);
        tinyusb_unlock_access();

        if (!deinit_ok) {
            tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_STOP_REQUESTED);
            vTaskDelay(1);
            continue;
        }

        tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_UNINITIALIZED);
        break;
    }
    if (p_usb_dev->_write_pending) {
    	if (p_usb_dev->_tud_task_sleep_time)
    		vTaskDelay( p_usb_dev->_tud_task_sleep_time);
    	continue;
    }

    int res = tinyusb_take_access_lock(portMAX_DELAY);
    // put this thread to waiting state until there is new events
    if (res >= 0) {
    	if (usbdev_is_online(p_usb_dev) && usb_cdc_any_device_online()) {
    		tud_task_ext(p_usb_dev->_tud_task_wait_time, false);
    	} else {
    		tud_task();
    	}
    	tinyusb_unlock_access();
    }

#ifdef DEBUG_STACK_USAGE
    uxHighWaterMark2 = uxTaskGetStackHighWaterMark( NULL );

    if (uxHighWaterMark1 < 100)
    	TU_LOG1("\n\r[1] Min available stack size %lu * %d bytes\n\r", uxHighWaterMark1, sizeof(portBASE_TYPE));

    if (uxHighWaterMark2 < 100)
    	TU_LOG1("\n\r[2] Min available stack size %lu * %d bytes\n\r", uxHighWaterMark2, sizeof(portBASE_TYPE));
#endif
  }
  tinyusb_device_task_handle = NULL;
  vTaskDelete(NULL);
}


#if configSUPPORT_STATIC_ALLOCATION
// Create a task for tinyusb device stack
static int start_usb_task( size_t usb_task_stack_size,
        StackType_t  *xUsbTaskStackBuffer, StaticTask_t  *xUsbTask, uint8_t usb_task_priority)
{
	if (xUsbTaskStackBuffer == NULL || xUsbTask == NULL || usb_task_stack_size < configMINIMAL_STACK_SIZE) {
		LOG_ERROR(LOG_MOD_USB, "Stack pointer NULL Buffer or task size is too small\n");
        return FW_FAIL;
	}

	TaskHandle_t xTaskHandle = xTaskCreateStatic(usb_device_task, "usbd", usb_task_stack_size, NULL, usb_task_priority, xUsbTaskStackBuffer, xUsbTask);

	if (!xTaskHandle)
		return -1;

    tinyusb_device_task_handle = xTaskHandle;
	return 0;
}
#else
static int start_usb_task( size_t usb_task_stack_size, uint8_t usb_task_priority)
{
	TaskHandle_t xTaskHandle = xTaskCreate( usb_device_task, "usbd", usb_task_stack_size, NULL, usb_task_priority, NULL);

	if (!xTaskHandle)
		return -1;

      tinyusb_device_task_handle = xTaskHandle;
	  return 0;

}
#endif


/*
 * PUBLIC API
 * */
const char *tinyusb_interface_names[USB_INTERFACE_MAX] = {"MSC", "DFU", "HID", "VENDOR", "CDC0", "CDC1" , "MIDI", "CUSTOM"};

fw_err_t tinyusb_enable_interface(tinyusb_interface_t interface, uint16_t descriptor_len, tinyusb_descriptor_cb_t cb)
{
    tinyusb_lifecycle_state_t lifecycle = tinyusb_get_lifecycle_state();

	if(lifecycle != TINYUSB_LIFECYCLE_UNINITIALIZED) {
        TU_LOG1("TinyUSB is %s. Interface %s not enabled\n",
                tinyusb_lifecycle_state_name(lifecycle),
                (interface >= USB_INTERFACE_MAX) ? "" : tinyusb_interface_names[interface]);
        return FW_FAIL;
    }

    if((interface >= USB_INTERFACE_MAX) || (tinyusb_loaded_interfaces_mask & (1U << interface))) {
    	TU_LOG1("Interface %s invalid or already enabled\n", (interface >= USB_INTERFACE_MAX)?"":tinyusb_interface_names[interface]);
        return FW_FAIL;
    }

    if(interface == USB_INTERFACE_CDC_0) {
        //if(!tinyusb_reserve_out_endpoint(3) ||!tinyusb_reserve_in_endpoint(4) || !tinyusb_reserve_in_endpoint(5)) {
    	if(!tinyusb_reserve_duplex_endpoint(2)  || !tinyusb_reserve_in_endpoint(1)) {
        	TU_LOG1("CDC0 Reserve Endpoints Failed\n");
            return FW_FAIL;
        }
    }

    if(interface == USB_INTERFACE_CDC_1) {
        //if(!tinyusb_reserve_out_endpoint(3) ||!tinyusb_reserve_in_endpoint(4) || !tinyusb_reserve_in_endpoint(5)) {
    	if(!tinyusb_reserve_duplex_endpoint(4)  || !tinyusb_reserve_in_endpoint(3)) {
        	TU_LOG1("CDC1 Reserve Endpoints Failed\n");
            return FW_FAIL;
        }
    }

    tinyusb_loaded_interfaces_mask |= (1U << interface);
    tinyusb_loaded_interfaces_descriptor_len[interface] = descriptor_len;
    tinyusb_config_descriptor_len += descriptor_len;
    tinyusb_loaded_interfaces_callbacks[interface] = cb;
    TU_LOG1("Interface %s enabled\n", tinyusb_interface_names[interface]);

    return FW_OK;
}



#if configSUPPORT_STATIC_ALLOCATION
static fw_err_t tinyusb_init_ex(tinyusb_device_config_t *config, size_t usb_task_stack_size,
        StackType_t  *x_usb_task_stack_buffer, StaticTask_t  *x_usb_task, uint8_t usb_task_priority)
#else
static fw_err_t tinyusb_init_ex(tinyusb_device_config_t *config, size_t usb_task_stack_size, uint8_t usb_task_priority)
#endif
{
    int res = 0;
    fw_err_t err = FW_OK;
    bool driver_installed = false;
    tinyusb_lifecycle_state_t lifecycle = tinyusb_get_lifecycle_state();

	if(lifecycle == TINYUSB_LIFECYCLE_RUNNING) {
        return FW_OK;
    }

    if (lifecycle != TINYUSB_LIFECYCLE_UNINITIALIZED) {
        TU_LOG1("TinyUSB init rejected while state is %s\n",
                tinyusb_lifecycle_state_name(lifecycle));
        return FW_ERR_INVALID_STATE;
    }

    tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_INITIALIZING);

    tinyusb_reset_reserved_endpoints();
    tinyusb_reset_device_strings();
    tinyusb_apply_device_config(config);

    if (!tinyusb_load_enabled_interfaces()) {
        err = FW_FAIL;
        goto fail_cleanup;
    }

    err = tinyusb_driver_install();

    if (err != FW_OK) {
        goto fail_cleanup;
    }
    driver_installed = true;

    if (usb_task_priority == 0) {
        usb_task_priority = USB_DEFAULT_DEVICE_TASK_PRIORITY;
    }

#if configSUPPORT_STATIC_ALLOCATION
    res = start_usb_task(usb_task_stack_size, x_usb_task_stack_buffer, x_usb_task, usb_task_priority);
    if (res != 0 ) {
      err = FW_FAIL;
      goto fail_cleanup;
    }
#else
    res = start_usb_task(usb_task_stack_size, usb_task_priority);

    if (res != 0 ) {
        err = FW_FAIL;
        goto fail_cleanup;
    }

#endif
    tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_RUNNING);

    return err;

fail_cleanup:
    return tinyusb_fail_init(err, driver_installed);
}

fw_err_t tinyusb_init(tinyusb_device_config_t *config)
{
#if configSUPPORT_STATIC_ALLOCATION
	return tinyusb_init_ex(config, g_usb_device_stack_size, g_usb_device_stack, &g_usb_device_taskdef, g_usb_device_task_priority);
#else
	return tinyusb_init_ex(config, g_usb_device_stack_size, g_usb_device_task_priority);
#endif
}

uint8_t tinyusb_add_string_descriptor(const char * str)
{
    if(str == NULL || tinyusb_string_descriptor_len >= MAX_STRING_DESCRIPTORS) {
        return 0;
    }

    uint8_t index = tinyusb_string_descriptor_len;
    tinyusb_string_descriptor[tinyusb_string_descriptor_len++] = (char*)str;
    return index;
}

uint8_t tinyusb_get_free_duplex_endpoint(void)
{
    if(!tinyusb_has_available_fifos()) {
        TU_LOG1("No available IN endpoints\n");
        return 0;
    }

    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.in & BIT(i)) == 0 && (tinyusb_endpoints.out & BIT(i)) == 0) {
            tinyusb_endpoints.in |= BIT(i);
            tinyusb_endpoints.out |= BIT(i);
            return i;
        }
    }

    TU_LOG1("No available duplex endpoints\n");

    return 0;
}

uint8_t tinyusb_get_free_in_endpoint(void)
{
    if(!tinyusb_has_available_fifos()) {
    	TU_LOG1("No available IN endpoints\n");
        return 0;
    }

    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.in & BIT(i)) == 0 && (tinyusb_endpoints.out & BIT(i)) != 0) {
            tinyusb_endpoints.in |= BIT(i);
            return i;
        }
    }

    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.in & BIT(i)) == 0) {
            tinyusb_endpoints.in |= BIT(i);
            return i;
        }
    }

    return 0;
}

uint8_t tinyusb_get_free_out_endpoint(void)
{
    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.out & BIT(i)) == 0 && (tinyusb_endpoints.in & BIT(i)) != 0) {
            tinyusb_endpoints.out |= BIT(i);
            return i;
        }
    }

    for(uint8_t i=1; i<7; i++) {
        if((tinyusb_endpoints.out & BIT(i)) == 0) {
            tinyusb_endpoints.out |= BIT(i);
            return i;
        }
    }

    return 0;
}


int tinyusb_lock_access(int timeout)
{
    TickType_t wait_ticks = 0;

    if (tinyusb_get_lifecycle_state() != TINYUSB_LIFECYCLE_RUNNING) {
        return -1;
    }

    if (timeout < 0) {
        wait_ticks = portMAX_DELAY;
    } else {
        wait_ticks = pdMS_TO_TICKS((uint32_t)timeout);
        if (wait_ticks == 0 && timeout > 0) {
            wait_ticks = 1;
        }
    }

	if (tinyusb_take_access_lock(wait_ticks) < 0) {
		return -1;
	}

    if (tinyusb_get_lifecycle_state() != TINYUSB_LIFECYCLE_RUNNING) {
        tinyusb_unlock_access();
		return -1;
	}

    return 0;
}

void tinyusb_unlock_access()
{
    if (usb_access_lock != NULL) {
	    xSemaphoreGive(usb_access_lock);
    }
}

static fw_err_t tinyusb_wait_for_stop(uint32_t timeout_ms)
{
    TickType_t timeout_ticks = 0;
    TickType_t poll_delay_ticks = pdMS_TO_TICKS(TINYUSB_STOP_POLL_DELAY_MS);
    TickType_t start_tick = xTaskGetTickCount();

    if (poll_delay_ticks == 0) {
        poll_delay_ticks = 1;
    }

    if (timeout_ms == UINT32_MAX) {
        timeout_ticks = portMAX_DELAY;
    } else {
        timeout_ticks = pdMS_TO_TICKS(timeout_ms);
        if (timeout_ticks == 0 && timeout_ms > 0) {
            timeout_ticks = 1;
        }
    }

    while (1) {
        if (tinyusb_get_lifecycle_state() == TINYUSB_LIFECYCLE_UNINITIALIZED &&
            tinyusb_device_task_handle == NULL &&
            !tud_inited()) {
            return FW_OK;
        }

        if (timeout_ticks != portMAX_DELAY &&
            (xTaskGetTickCount() - start_tick) >= timeout_ticks) {
            return FW_ERR_TIMEOUT;
        }

        vTaskDelay(poll_delay_ticks);
    }
}

fw_err_t tinyusb_stop(void)
{
    tinyusb_lifecycle_state_t lifecycle = tinyusb_get_lifecycle_state();

    if (lifecycle == TINYUSB_LIFECYCLE_UNINITIALIZED) {
        return FW_OK;
    }

    if ((TaskHandle_t)tinyusb_device_task_handle == xTaskGetCurrentTaskHandle()) {
        return FW_ERR_INVALID_STATE;
    }

    if (lifecycle == TINYUSB_LIFECYCLE_INITIALIZING) {
        return FW_ERR_INVALID_STATE;
    }

    if (lifecycle == TINYUSB_LIFECYCLE_RUNNING) {
        tinyusb_set_lifecycle_state(TINYUSB_LIFECYCLE_STOP_REQUESTED);
    }

    return tinyusb_wait_for_stop(TINYUSB_STOP_TIMEOUT_MS);
}
