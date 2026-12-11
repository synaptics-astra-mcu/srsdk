#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "usbd.h"
#include "cdc_device.h"

uint32_t usb_init();
uint32_t usb_deinit();
void get_usb_version(void);