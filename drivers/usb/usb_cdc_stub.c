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
 * @file usb_cdc_stub.c
 *
 * @brief USB CDC no-op stubs used when CDC support is disabled.
 */

//****************************** Include files *********************************

#include "usb_cdc.h"

//**************************** Function definitions ****************************

usb_cdc *usb_cdc_get_device(uint8_t itf)
{
    (void) itf;
    return NULL;
}

int usb_cdc_get_device_itf(usb_cdc *cdc)
{
    (void) cdc;
    return -1;
}

void usb_cdc_on_event(usb_cdc *cdc, sys_event_handler_t callback)
{
    (void) cdc;
    (void) callback;
}

void usb_cdc_on_event_ex(usb_cdc *cdc, usb_cdc_event_t event, sys_event_handler_t callback)
{
    (void) cdc;
    (void) event;
    (void) callback;
}

bool usb_cdc_is_connected(usb_cdc *cdc)
{
    (void) cdc;
    return false;
}

bool usb_cdc_is_online(usb_cdc *cdc)
{
    (void) cdc;
    return false;
}

bool usb_cdc_any_device_online(void)
{
    return false;
}

uint32_t usb_cdc_baudrate(usb_cdc *cdc)
{
    (void) cdc;
    return 0;
}

void usb_cdc_lock_exclusive(usb_cdc *cdc)
{
    (void) cdc;
}

void usb_cdc_unlock_exclusive(usb_cdc *cdc)
{
    (void) cdc;
}

void usb_cdc_is_exclusive_locked(usb_cdc *cdc)
{
    (void) cdc;
}

size_t usb_cdc_set_rx_buffer_size(usb_cdc *cdc, size_t rx_queue_len)
{
    (void) cdc;
    (void) rx_queue_len;
    return 0;
}

int usb_cdc_available(usb_cdc *cdc)
{
    (void) cdc;
    return 0;
}

int usb_cdc_read_byte(usb_cdc *cdc, uint8_t *byte)
{
    (void) cdc;
    (void) byte;
    return 0;
}

size_t usb_cdc_read_bytes(usb_cdc *cdc, uint8_t *buffer, size_t size)
{
    (void) cdc;
    (void) buffer;
    (void) size;
    return 0;
}

size_t usb_cdc_read_bytes_blocking(usb_cdc *cdc, uint8_t *buffer, size_t size, int timeout_ms)
{
    (void) cdc;
    (void) buffer;
    (void) size;
    (void) timeout_ms;
    return 0;
}

void usb_cdc_set_tx_timeout_ms(usb_cdc *cdc, uint32_t timeout)
{
    (void) cdc;
    (void) timeout;
}

size_t usb_cdc_available_for_write(usb_cdc *cdc)
{
    (void) cdc;
    return 0;
}

size_t usb_cdc_write_bytes(usb_cdc *cdc, const uint8_t *buffer, size_t size)
{
    (void) cdc;
    (void) buffer;
    (void) size;
    return 0;
}

size_t usb_cdc_write_string(usb_cdc *cdc, const char *str)
{
    (void) cdc;
    (void) str;
    return 0;
}

size_t usb_cdc_write_string_len(usb_cdc *cdc, const char *str, const uint32_t size)
{
    (void) cdc;
    (void) str;
    (void) size;
    return 0;
}

size_t usb_cdc_write_uint32_le(usb_cdc *cdc, uint32_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_uint32_be(usb_cdc *cdc, uint32_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_int32_le(usb_cdc *cdc, int32_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_int32_be(usb_cdc *cdc, int32_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_uint16_le(usb_cdc *cdc, uint16_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_uint16_be(usb_cdc *cdc, uint16_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_int16_le(usb_cdc *cdc, int16_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_int16_be(usb_cdc *cdc, int16_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

size_t usb_cdc_write_byte(usb_cdc *cdc, uint8_t n)
{
    (void) cdc;
    (void) n;
    return 0;
}

void usb_cdc_enable_reboot(usb_cdc *cdc, bool enable)
{
    (void) cdc;
    (void) enable;
}

bool usb_cdc_is_reboot_enabled(usb_cdc *cdc)
{
    (void) cdc;
    return false;
}

void usb_cdc_set_performance_mode(usb_cdc_performance_mode_t mode)
{
    (void) mode;
}

usb_cdc_performance_mode_t usb_cdc_get_performance_mode(void)
{
    return USB_CDC_PERFORMANCE_MODE_NORMAL;
}
