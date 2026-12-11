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
