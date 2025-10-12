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
 * limitations under the License.
 */

#include "sr100-hal-tinyusb.h"
#include "common/tusb_common.h"
#include "dev_common.h"
#include "sys_event.h"
#include "usb_dev_priv.h"
#include "logger.h"

//**************************** Macro definitions *******************************

#define _PID_MAP(itf, n)						((CFG_TUD_ ## itf) << (n))

#ifndef USB_VID
	#define USB_VID								0xCAFE
#endif
#ifndef USB_PID
	#define USB_PID								(0x4000 | _PID_MAP(CDC, 0) | _PID_MAP(MSC, 1) | _PID_MAP(HID, 2) | \
												 _PID_MAP(MIDI, 3) | _PID_MAP(VENDOR, 4) )
#endif
#ifndef USB_MANUFACTURER
	#define USB_MANUFACTURER					"Synaptics, Inc"
#endif
#ifndef USB_PRODUCT
#if CONFIG_DAP_ENABLED
	#define USB_PRODUCT							"SR100 CMSIS-DAP"
#else
    #define USB_PRODUCT							"SR100"
#endif
#endif
#ifndef USB_SERIAL
	#define USB_SERIAL							"01.00.00.00"
#endif


//***************************** Variable definitions ***************************

static usb_device_data_t usb_dev;
static usb_device_data_t *p_usb_dev = &usb_dev;

static bool tinyusb_device_mounted = false;
static bool tinyusb_device_suspended = false;
static sys_event_loop_handle_t usbdev_event_loop_handle = NULL;

SYS_EVENT_DEFINE_BASE(USB_EVENTS);


//***************************** Function definitions ***************************

fw_err_t usbdev_event_post(sys_event_base_t event_base, int32_t event_id, void *event_data, size_t event_data_size, TickType_t ticks_to_wait)
{
    if (usbdev_event_loop_handle == NULL)
    {
        return FW_FAIL;
    }
    return sys_event_post_to(usbdev_event_loop_handle, event_base, event_id, event_data, event_data_size, ticks_to_wait);
}

fw_err_t usbdev_event_handler_register_with(sys_event_base_t event_base, int32_t event_id, sys_event_handler_t event_handler, void *event_handler_arg)
{
    if (usbdev_event_loop_handle == NULL)
    {
        return FW_FAIL;
    }
    return sys_event_handler_register_with(usbdev_event_loop_handle, event_base, event_id, event_handler, event_handler_arg);
}


usb_device_data_t * usbdev_get_device()
{
	return p_usb_dev;
}

// Invoked when device is mounted (configured)
__attribute__ ((used)) void tud_mount_cb(void)
{
    usb_event_data_t p;

    LOG_INFO(LOG_MOD_USB, "USB device mounted\n");
    tinyusb_device_mounted = true;
    usbdev_event_post(USB_EVENTS, USB_STARTED_EVENT, &p, sizeof(usb_event_data_t), portMAX_DELAY);
}

// Invoked when device is unmounted
__attribute__ ((used)) void tud_umount_cb(void)
{
    usb_event_data_t p;

    LOG_INFO(LOG_MOD_USB, "USB device unmounted\n");
    tinyusb_device_mounted = false;
    usbdev_event_post(USB_EVENTS, USB_STOPPED_EVENT, &p, sizeof(usb_event_data_t), portMAX_DELAY);
}

// Invoked when usb bus is suspended
// Within 7ms, device must draw an average of current less than 2.5 mA from bus
__attribute__ ((used)) void tud_suspend_cb(bool remote_wakeup_en)
{
    usb_event_data_t p;

    LOG_INFO(LOG_MOD_USB, "USB device suspended\n");
    tinyusb_device_suspended = true;
    p.suspend.remote_wakeup_en = remote_wakeup_en;
    usbdev_event_post(USB_EVENTS, USB_SUSPEND_EVENT, &p, sizeof(usb_event_data_t), portMAX_DELAY);
}

// Invoked when usb bus is resumed
__attribute__ ((used)) void tud_resume_cb(void)
{
    usb_event_data_t p;

    LOG_INFO(LOG_MOD_USB, "USB device is resumed\n");
    tinyusb_device_suspended = false;
    usbdev_event_post(USB_EVENTS, USB_RESUME_EVENT, &p, sizeof(usb_event_data_t), portMAX_DELAY);
}


#ifdef SYS_EVENT_LOOP_TASK_STATIC
fw_err_t usbdev_init_device_data(usb_device_data_t *p, size_t event_loop_task_stack_size,
		                          StackType_t  *x_event_loop_stack_buffer, StaticTask_t  *x_event_loop_task,
								  uint8_t event_loop_task_priority)
#else
fw_err_t usbdev_init_device_data(usb_device_data_t *p, size_t event_loop_task_stack_size, uint8_t event_loop_task_priority)
#endif
{
	assert(p);

    p->vid = USB_VID;
    p->pid = USB_PID;
    p->product_name = USB_PRODUCT;
    p->manufacturer_name = USB_MANUFACTURER;
    p->serial_number = USB_SERIAL;
    p->fw_version = 0x0100;
	p->usb_version = 0x0200; // at least 2.1 or 3.x for BOS & webUSB
	p->usb_class = TUSB_CLASS_MISC;
	p->usb_subclass = MISC_SUBCLASS_COMMON;
	p->usb_protocol = MISC_PROTOCOL_IAD;
	p->usb_attributes = TUSB_DESC_CONFIG_ATT_SELF_POWERED;
	p->usb_power_ma = 500;
	p->_started = false;

	if (!usbdev_event_loop_handle)
    {
        sys_event_loop_args_t event_task_args =
        {
            .queue_size = 10,
            .task_name = "usbdev_events",
            .task_priority = event_loop_task_priority,
            .task_stack_size = event_loop_task_stack_size,
            .task_core_id = 0,
#ifdef SYS_EVENT_LOOP_TASK_STATIC
			.task_stack_buffer = x_event_loop_stack_buffer,
			.task_buffer = x_event_loop_task,
#endif

        };

        if (sys_event_loop_create(&event_task_args, &usbdev_event_loop_handle) != FW_OK)
        {
            LOG_ERROR(LOG_MOD_USB, "sys_event_loop_create failed\n");
        }
    }

	return FW_OK;
}

void usbdev_end(usb_device_data_t *p)
{
    assert(p);

	if (usbdev_event_loop_handle)
    {
        sys_event_loop_delete(usbdev_event_loop_handle);
        usbdev_event_loop_handle = NULL;
    }

    p->_started = false;

}

bool usbdev_begin(usb_device_data_t *p)
{
	assert(p);

    if (!p->_started)
    {
        tinyusb_device_config_t tinyusb_device_config =
        {
            .vid = p->vid,
            .pid = p->pid,
            .product_name = p->product_name,
            .manufacturer_name = p->manufacturer_name,
            .serial_number = p->serial_number,
            .fw_version = p->fw_version,
            .usb_version = p->usb_version,
            .usb_class = p->usb_class,
            .usb_subclass = p->usb_subclass,
            .usb_protocol = p->usb_protocol,
            .usb_attributes = p->usb_attributes,
            .usb_power_ma = p->usb_power_ma,
        };

        p->_started = tinyusb_init(&tinyusb_device_config) == FW_OK;
    }
    return p->_started;
}


void usbdev_on_event(usb_device_data_t *p, sys_event_handler_t callback)
{
	assert(p);

    usbdev_on_event_ex(p, USB_ANY_EVENT, callback);
}

void usbdev_on_event_ex(usb_device_data_t *p, usb_event_t event, sys_event_handler_t callback)
{
	assert(p);

    usbdev_event_handler_register_with(USB_EVENTS, event, callback, p);
}

bool usbdev_is_online(usb_device_data_t *p)
{
	assert(p);

    return p->_started && tinyusb_device_mounted && !tinyusb_device_suspended;
}

bool usbdev_set_VID(usb_device_data_t *p, uint16_t v)
{
	assert(p);

    if (!p->_started)
    {
        p->vid = v;
    }
    return !p->_started;
}

uint16_t usbdev_get_VID(usb_device_data_t *p)
{
	assert(p);

    return p->vid;
}

bool usbdev_set_PID(usb_device_data_t *p, uint16_t pid)
{
	assert(p);

    if (!p->_started)
    {
        p->pid = pid;
    }
    return !p->_started;
}

uint16_t usbdev_get_PID(usb_device_data_t *p)
{
	assert(p);

    return p->pid;
}

bool usbdev_set_firmware_version(usb_device_data_t *p, uint16_t version)
{
	assert(p);

    if (!p->_started)
    {
        p->fw_version = version;
    }
    return !p->_started;
}

uint16_t usbdev_get_firmware_version(usb_device_data_t *p)
{
	assert(p);

    return p->fw_version;
}

bool usbdev_set_usb_version(usb_device_data_t *p, uint16_t version)
{
	assert(p);

    if (!p->_started)
    {
        p->usb_version = version;
    }
    return !p->_started;
}

uint16_t usbdev_get_usb_version(usb_device_data_t *p)
{
	assert(p);

    return p->usb_version;
}

bool usbdev_set_usb_power(usb_device_data_t *p, uint16_t mA)
{
	assert(p);

    if (!p->_started)
    {
    	p->usb_power_ma = mA;
    }
    return !p->_started;
}

uint16_t usbdev_get_usb_power(usb_device_data_t *p)
{
	assert(p);

    return p->usb_power_ma;
}

bool usbdev_set_usb_class(usb_device_data_t *p, uint8_t _class)
{
	assert(p);

    if (!p->_started)
    {
    	p->usb_class = _class;
    }
    return !p->_started;
}

uint8_t usbdev_get_usb_class(usb_device_data_t *p)
{
	assert(p);

    return p->usb_class;
}

bool usbdev_set_usb_subclass(usb_device_data_t *p, uint8_t subClass)
{
	assert(p);

    if (!p->_started)
    {
    	p->usb_subclass = subClass;
    }
    return !p->_started;
}

uint8_t usbdev_get_usb_subclass(usb_device_data_t *p)
{
    assert(p);

    return p->usb_subclass;
}

bool usbdev_set_usb_protocol(usb_device_data_t *p, uint8_t protocol)
{
	assert(p);

	if (!p->_started)
    {
    	p->usb_protocol = protocol;
    }
    return !p->_started;
}

uint8_t usbdev_get_usb_protocol(usb_device_data_t *p)
{
	assert(p);

	return p->usb_protocol;
}

bool usbdev_set_usb_attributes(usb_device_data_t *p, uint8_t attr)
{
	assert(p);

    if (!p->_started)
    {
    	p->usb_attributes = attr;
    }
    return !p->_started;
}

uint8_t usbdev_get_usb_attributes(usb_device_data_t *p)
{
	assert(p);

    return p->usb_attributes;
}


bool usbdev_set_product_name(usb_device_data_t *p, const char *name)
{
	assert(p);

    if (!p->_started)
    {
    	p->product_name = name;
    }
    return !p->_started;
}

const char *usbdev_get_product_name(usb_device_data_t *p)
{
	assert(p);

    return p->product_name;
}

bool usbdev_set_manufacturer_name(usb_device_data_t *p, const char *name)
{
	assert(p);

    if (!p->_started)
    {
    	p->manufacturer_name = name;
    }
    return !p->_started;
}

const char *usbdev_get_manufacturer_name(usb_device_data_t *p)
{
	assert(p);

    return p->manufacturer_name;
}

bool usbdev_set_serial_number(usb_device_data_t *p, const char *name)
{
	assert(p);

    if (!p->_started)
    {
    	p->serial_number = name;
    }
    return !p->_started;
}

const char *usbdev_get_serial_number(usb_device_data_t *p)
{
	assert(p);

    return p->serial_number;
}

/**
 * Enable pull-up resistor on D+ D-
 */
void usbdev_connect()
{
	tud_connect();
}

/**
 * Disable pull-up resistor on D+ D-
 */
void usbdev_disconnect()
{
	tud_disconnect();
}
