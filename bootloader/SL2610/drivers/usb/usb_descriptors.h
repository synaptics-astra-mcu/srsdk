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

#ifndef USB_DESC_H
#define USB_DESC_H

#include <stdint.h>
#include "tusb.h"

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

// TinyUSB descriptor callbacks
uint8_t  const * tud_descriptor_device_cb(void);
uint8_t  const * tud_descriptor_configuration_cb(uint8_t index);
uint16_t const * tud_descriptor_string_cb(uint8_t index, uint16_t langid);

// Descriptor initialization
void usb_desc_init_cdc(uint16_t vid, uint16_t pid, uint16_t bcd);

// String setters
void usb_desc_set_manufacturer(const char *s);
void usb_desc_set_product(const char *s);
void usb_desc_set_serial(const char *s);

#endif
