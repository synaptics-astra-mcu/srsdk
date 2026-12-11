/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2019 Ha Thach (tinyusb.org)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 * This file is part of the TinyUSB stack.
 */

#ifndef _TUSB_HID_DEVICE_H_
#define _TUSB_HID_DEVICE_H_

#include "hid.h"

/*
 * Local compatibility header for the USB HID mouse sample apps.
 * It provides TinyUSB HID helper macros and public HID APIs that are
 * not exposed by the SDK HID header in this branch.
 */

#ifndef HID_USAGE_PAGE
#define _HID_RI_ENCODE(bSize, bType, bTag) \
  ( ( bTag << 4 ) | ( bType << 2 ) | bSize )

#define HID_RI_TYPE_MAIN            0
#define HID_RI_TYPE_GLOBAL          1
#define HID_RI_TYPE_LOCAL           2

#define HID_MAIN_INPUT              _HID_RI_ENCODE(1, HID_RI_TYPE_MAIN  , 8)
#define HID_MAIN_OUTPUT             _HID_RI_ENCODE(1, HID_RI_TYPE_MAIN  , 9)
#define HID_MAIN_COLLECTION         _HID_RI_ENCODE(1, HID_RI_TYPE_MAIN  , 10)
#define HID_MAIN_FEATURE            _HID_RI_ENCODE(1, HID_RI_TYPE_MAIN  , 11)
#define HID_MAIN_COLLECTION_END     _HID_RI_ENCODE(0, HID_RI_TYPE_MAIN  , 12)

#define HID_GLOBAL_USAGE_PAGE       _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 0)
#define HID_GLOBAL_LOGICAL_MIN      _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 1)
#define HID_GLOBAL_LOGICAL_MAX      _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 2)
#define HID_GLOBAL_REPORT_SIZE      _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 7)
#define HID_GLOBAL_REPORT_ID        _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 8)
#define HID_GLOBAL_REPORT_COUNT     _HID_RI_ENCODE(1, HID_RI_TYPE_GLOBAL, 9)

#define HID_LOCAL_USAGE             _HID_RI_ENCODE(1, HID_RI_TYPE_LOCAL , 0)
#define HID_LOCAL_USAGE_MIN         _HID_RI_ENCODE(1, HID_RI_TYPE_LOCAL , 1)
#define HID_LOCAL_USAGE_MAX         _HID_RI_ENCODE(1, HID_RI_TYPE_LOCAL , 2)

#define HID_USAGE_PAGE(x)           HID_GLOBAL_USAGE_PAGE, x
#define HID_LOGICAL_MIN(x)          HID_GLOBAL_LOGICAL_MIN, x
#define HID_LOGICAL_MAX(x)          HID_GLOBAL_LOGICAL_MAX, x
#define HID_REPORT_SIZE(x)          HID_GLOBAL_REPORT_SIZE, x
#define HID_REPORT_ID(x)            HID_GLOBAL_REPORT_ID, x
#define HID_REPORT_COUNT(x)         HID_GLOBAL_REPORT_COUNT, x
#define HID_USAGE(x)                HID_LOCAL_USAGE, x
#define HID_USAGE_MIN(x)            HID_LOCAL_USAGE_MIN, x
#define HID_USAGE_MAX(x)            HID_LOCAL_USAGE_MAX, x
#define HID_COLLECTION(x)           HID_MAIN_COLLECTION, x
#define HID_COLLECTION_END          HID_MAIN_COLLECTION_END
#define HID_INPUT(x)                HID_MAIN_INPUT, x
#define HID_OUTPUT(x)               HID_MAIN_OUTPUT, x
#define HID_FEATURE(x)              HID_MAIN_FEATURE, x

#define HID_USAGE16(x)              _HID_RI_ENCODE(2, HID_RI_TYPE_LOCAL, 0), (x) & 0xFF, ((x) >> 8) & 0xFF

#define HID_DATA             (0<<0)
#define HID_CONSTANT         (1<<0)
#define HID_ARRAY            (0<<1)
#define HID_VARIABLE         (1<<1)
#define HID_ABSOLUTE         (0<<2)
#define HID_RELATIVE         (1<<2)
#endif

#ifndef HID_USAGE_PAGE_DESKTOP
#define HID_USAGE_PAGE_DESKTOP      0x01
#define HID_USAGE_PAGE_BUTTON       0x09
#define HID_USAGE_PAGE_KEYBOARD     0x07
#define HID_USAGE_PAGE_CONSUMER     0x0C

#define HID_USAGE_DESKTOP_POINTER   0x01
#define HID_USAGE_DESKTOP_MOUSE     0x02
#define HID_USAGE_DESKTOP_WHEEL     0x38
#define HID_USAGE_DESKTOP_JOYSTICK  0x04
#define HID_USAGE_DESKTOP_GAMEPAD   0x05
#define HID_USAGE_DESKTOP_KEYBOARD  0x06
#define HID_USAGE_DESKTOP_X         0x30
#define HID_USAGE_DESKTOP_Y         0x31

#define HID_USAGE_CONSUMER_AC_PAN   0x0238

#define HID_COLLECTION_PHYSICAL     0x00
#define HID_COLLECTION_APPLICATION  0x01
#endif

// Mouse Report Descriptor Template
#ifndef TUD_HID_REPORT_DESC_MOUSE
// Simple Mouse: Buttons + X + Y (No Wheel, No AC Pan to avoid complications)
#define TUD_HID_REPORT_DESC_MOUSE(...) \
  HID_USAGE_PAGE ( HID_USAGE_PAGE_DESKTOP      )                   ,\
  HID_USAGE      ( HID_USAGE_DESKTOP_MOUSE     )                   ,\
  HID_COLLECTION ( HID_COLLECTION_APPLICATION  )                   ,\
    /* Report ID if any */\
    __VA_ARGS__ \
    HID_USAGE      ( HID_USAGE_DESKTOP_POINTER )                   ,\
    HID_COLLECTION ( HID_COLLECTION_PHYSICAL   )                   ,\
      HID_USAGE_PAGE  ( HID_USAGE_PAGE_BUTTON  )                   ,\
        HID_USAGE_MIN   ( 1                                      ) ,\
        HID_USAGE_MAX   ( 8                                      ) ,\
        HID_LOGICAL_MIN ( 0                                      ) ,\
        HID_LOGICAL_MAX ( 1                                      ) ,\
        /* Left, Right, Middle buttons */ \
        HID_REPORT_COUNT( 8                                      ) ,\
        HID_REPORT_SIZE ( 1                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ) ,\
      HID_USAGE_PAGE  ( HID_USAGE_PAGE_DESKTOP )                   ,\
        /* X, Y position [-127, 127] */ \
        HID_USAGE       ( HID_USAGE_DESKTOP_X                    ) ,\
        HID_USAGE       ( HID_USAGE_DESKTOP_Y                    ) ,\
        HID_LOGICAL_MIN ( 0x81                                   ) ,\
        HID_LOGICAL_MAX ( 0x7f                                   ) ,\
        HID_REPORT_COUNT( 2                                      ) ,\
        HID_REPORT_SIZE ( 8                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_RELATIVE ) ,\
    HID_COLLECTION_END                                             ,\
  HID_COLLECTION_END
#endif



#ifdef __cplusplus
 extern "C" {
#endif

// SDK compatibility: Define standard HID interfaces if missing
#ifndef hid_keyboard_report_t
typedef struct TU_ATTR_PACKED {
  uint8_t modifier;   /**< Keyboard modifier (KEYBOARD_MODIFIER_*). */
  uint8_t reserved;   /**< Reserved for OEM use, always set to 0. */
  uint8_t keycode[6]; /**< Key codes of the currently pressed keys. */
} hid_keyboard_report_t;
#endif

#ifndef hid_mouse_report_t
typedef struct TU_ATTR_PACKED {
  uint8_t buttons; /**< buttons mask for currently pressed buttons in the mouse. */
  int8_t  x;       /**< Current delta x movement of the mouse. */
  int8_t  y;       /**< Current delta y movement of the mouse. */
  int8_t  wheel;   /**< Current delta wheel movement on the mouse. */
  int8_t  pan;     /**< Current delta pan movement on the mouse. */
} hid_mouse_report_t;
#endif

#ifndef hid_gamepad_report_t
typedef struct TU_ATTR_PACKED {
  int8_t  x;       /**< Delta x  movement of left analog-stick. */
  int8_t  y;       /**< Delta y  movement of left analog-stick. */
  int8_t  z;       /**< Delta z  movement of right analog-stick. */
  int8_t  rz;      /**< Delta Rz movement of right analog-stick. */
  int8_t  rx;      /**< Delta Rx movement of analog left trigger. */
  int8_t  ry;      /**< Delta Ry movement of analog right trigger. */
  uint8_t hat;     /**< Buttons mask for currently pressed buttons in the DPad/Hat. */
  uint32_t buttons;/**< Buttons mask for currently pressed buttons. */
} hid_gamepad_report_t;
#endif

//--------------------------------------------------------------------+
// Class Driver Default Configure & Validation
//--------------------------------------------------------------------+

#if !defined(CFG_TUD_HID_EP_BUFSIZE) & defined(CFG_TUD_HID_BUFSIZE)
  #define CFG_TUD_HID_EP_BUFSIZE  CFG_TUD_HID_BUFSIZE
#endif

#ifndef CFG_TUD_HID_EP_BUFSIZE
  #define CFG_TUD_HID_EP_BUFSIZE     64
#endif

//--------------------------------------------------------------------+
// Application API (Multiple Instances)
// CFG_TUD_HID > 1
//--------------------------------------------------------------------+

// Check if the interface is ready to use
bool tud_hid_n_ready(uint8_t instance);

// Get interface supported protocol (bInterfaceProtocol) check out hid_interface_protocol_enum_t for possible values
uint8_t tud_hid_n_interface_protocol(uint8_t instance);

// Get current active protocol: HID_PROTOCOL_BOOT (0) or HID_PROTOCOL_REPORT (1)
uint8_t tud_hid_n_get_protocol(uint8_t instance);

// Send report to host
bool tud_hid_n_report(uint8_t instance, uint8_t report_id, void const* report, uint16_t len);

// KEYBOARD: convenient helper to send keyboard report if application
// use template layout report as defined by hid_keyboard_report_t
bool tud_hid_n_keyboard_report(uint8_t instance, uint8_t report_id, uint8_t modifier, uint8_t keycode[6]);

// MOUSE: convenient helper to send mouse report if application
// use template layout report as defined by hid_mouse_report_t
bool tud_hid_n_mouse_report(uint8_t instance, uint8_t report_id, uint8_t buttons, int8_t x, int8_t y);

// Gamepad: convenient helper to send gamepad report if application
// use template layout report TUD_HID_REPORT_DESC_GAMEPAD
bool tud_hid_n_gamepad_report(uint8_t instance, uint8_t report_id, int8_t x, int8_t y, int8_t z, int8_t rz, int8_t rx, int8_t ry, uint8_t hat, uint32_t buttons);

//--------------------------------------------------------------------+
// Application API (Single Port)
//--------------------------------------------------------------------+
static inline bool    tud_hid_ready(void);
static inline uint8_t tud_hid_interface_protocol(void);
static inline uint8_t tud_hid_get_protocol(void);
static inline bool    tud_hid_report(uint8_t report_id, void const* report, uint16_t len);
static inline bool    tud_hid_keyboard_report(uint8_t report_id, uint8_t modifier, uint8_t keycode[6]);
static inline bool    tud_hid_mouse_report(uint8_t report_id, uint8_t buttons, int8_t x, int8_t y);
static inline bool    tud_hid_gamepad_report(uint8_t report_id, int8_t x, int8_t y, int8_t z, int8_t rz, int8_t rx, int8_t ry, uint8_t hat, uint32_t buttons);

//--------------------------------------------------------------------+
// Callbacks
//--------------------------------------------------------------------+

// Invoked when received GET HID REPORT DESCRIPTOR request
// Application return pointer to descriptor, whose contents must exist long enough for transfer to complete
uint8_t const * tud_hid_descriptor_report_cb(uint8_t instance);

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen);

// Invoked when received SET_REPORT control request or
// received data on OUT endpoint ( Report ID = 0, Type = 0 )
void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize);

// Invoked when received SET_PROTOCOL request
// protocol is either HID_PROTOCOL_BOOT (0) or HID_PROTOCOL_REPORT (1)
void tud_hid_set_protocol_cb(uint8_t instance, uint8_t protocol);

// Invoked when received SET_IDLE request. return false to stall the request
// - Idle Rate = 0 : only send report if there is changes, i.e skip duplication
// - Idle Rate > 0 : skip duplication, but send at least 1 report every idle rate (in unit of 4 ms).
bool tud_hid_set_idle_cb(uint8_t instance, uint8_t idle_rate);

// Invoked when sent REPORT successfully to host
// application can use this to send the next report
// Note: For composite reports, report[0] is report ID
void tud_hid_report_complete_cb(uint8_t instance, uint8_t const* report, uint16_t len);

// Invoked when sent REPORT failed to host
// typically caused by tx FIFO overflow
void tud_hid_report_failed_cb(uint8_t instance, hid_report_type_t report_type, uint8_t const* report, uint16_t xferred_bytes);

/* --------------------------------------------------------------------+
 * Inline Functions
 * --------------------------------------------------------------------+ */
static inline bool tud_hid_ready(void)
{
  return tud_hid_n_ready(0);
}

static inline uint8_t tud_hid_interface_protocol(void)
{
  return tud_hid_n_interface_protocol(0);
}

static inline uint8_t tud_hid_get_protocol(void)
{
  return tud_hid_n_get_protocol(0);
}

static inline bool tud_hid_report(uint8_t report_id, void const* report, uint16_t len)
{
  return tud_hid_n_report(0, report_id, report, len);
}

static inline bool tud_hid_keyboard_report(uint8_t report_id, uint8_t modifier, uint8_t keycode[6])
{
  return tud_hid_n_keyboard_report(0, report_id, modifier, keycode);
}

static inline bool tud_hid_mouse_report(uint8_t report_id, uint8_t buttons, int8_t x, int8_t y)
{
  return tud_hid_n_mouse_report(0, report_id, buttons, x, y);
}

static inline bool tud_hid_gamepad_report(uint8_t report_id, int8_t x, int8_t y, int8_t z, int8_t rz, int8_t rx, int8_t ry, uint8_t hat, uint32_t buttons)
{
  return tud_hid_n_gamepad_report(0, report_id, x, y, z, rz, rx, ry, hat, buttons);
}

//--------------------------------------------------------------------+
// Internal Class Driver API
//--------------------------------------------------------------------+
void     hidd_init            (void);
void     hidd_reset           (uint8_t rhport);
uint16_t hidd_open            (uint8_t rhport, tusb_desc_interface_t const * itf_desc, uint16_t max_len);
bool     hidd_control_xfer_cb (uint8_t rhport, uint8_t stage, tusb_control_request_t const * request);
bool     hidd_xfer_cb         (uint8_t rhport, uint8_t ep_addr, xfer_result_t event, uint32_t xferred_bytes);

#ifdef __cplusplus
 }
#endif

#endif /* _TUSB_HID_DEVICE_H_ */

/* --------------------------------------------------------------------+
 * Template Report Descriptors
 * --------------------------------------------------------------------+ */

/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2019 Ha Thach (tinyusb.org)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 * This file is part of the TinyUSB stack.
 */

#ifndef _TUSB_HID_H_
#define _TUSB_HID_H_

#ifdef __cplusplus
 extern "C" {
#endif

//--------------------------------------------------------------------+
// Common Definitions
//--------------------------------------------------------------------+

// Keyboard Report Descriptor Template
#define TUD_HID_REPORT_DESC_KEYBOARD(...) \
  HID_USAGE_PAGE ( HID_USAGE_PAGE_DESKTOP     )                    ,\
  HID_USAGE      ( HID_USAGE_DESKTOP_KEYBOARD )                    ,\
  HID_COLLECTION ( HID_COLLECTION_APPLICATION )                    ,\
    /* Report ID if any */\
    __VA_ARGS__ \
    HID_USAGE_PAGE ( HID_USAGE_PAGE_KEYBOARD )                     ,\
    /* 8 bits Modifier Keys (Shift, Control, Alt) */ \
    HID_USAGE_MIN    ( 224                                     )   ,\
    HID_USAGE_MAX    ( 231                                     )   ,\
    HID_LOGICAL_MIN  ( 0                                       )   ,\
    HID_LOGICAL_MAX  ( 1                                       )   ,\
    HID_REPORT_COUNT ( 8                                       )   ,\
    HID_REPORT_SIZE  ( 1                                       )   ,\
    HID_INPUT        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE  )   ,\
    /* 8 bit reserved */ \
    HID_REPORT_COUNT ( 1                                       )   ,\
    HID_REPORT_SIZE  ( 8                                       )   ,\
    HID_INPUT        ( HID_CONSTANT                            )   ,\
    /* 6-byte Keycodes */ \
    HID_USAGE_PAGE ( HID_USAGE_PAGE_KEYBOARD )                     ,\
      HID_USAGE_MIN    ( 0                                   )     ,\
      HID_USAGE_MAX_N  ( 255, 2                              )     ,\
      HID_LOGICAL_MIN  ( 0                                   )     ,\
      HID_LOGICAL_MAX_N( 255, 2                              )     ,\
      HID_REPORT_COUNT ( 6                                   )     ,\
      HID_REPORT_SIZE  ( 8                                   )     ,\
      HID_INPUT        ( HID_DATA | HID_ARRAY | HID_ABSOLUTE )     ,\
  HID_COLLECTION_END \

// Mouse Report Descriptor Template
#ifndef TUD_HID_REPORT_DESC_MOUSE
#define TUD_HID_REPORT_DESC_MOUSE(...) \
  HID_USAGE_PAGE ( HID_USAGE_PAGE_DESKTOP      )                   ,\
  HID_USAGE      ( HID_USAGE_DESKTOP_MOUSE     )                   ,\
  HID_COLLECTION ( HID_COLLECTION_APPLICATION  )                   ,\
    /* Report ID if any */\
    __VA_ARGS__ \
    HID_USAGE      ( HID_USAGE_DESKTOP_POINTER )                   ,\
    HID_COLLECTION ( HID_COLLECTION_PHYSICAL   )                   ,\
      HID_USAGE_PAGE  ( HID_USAGE_PAGE_BUTTON  )                   ,\
        HID_USAGE_MIN   ( 1                                      ) ,\
        HID_USAGE_MAX   ( 5                                      ) ,\
        HID_LOGICAL_MIN ( 0                                      ) ,\
        HID_LOGICAL_MAX ( 1                                      ) ,\
        /* Left, Right, Middle, Backward, Forward buttons */ \
        HID_REPORT_COUNT( 5                                      ) ,\
        HID_REPORT_SIZE ( 1                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ) ,\
        /* 3 bit padding */ \
        HID_REPORT_COUNT( 1                                      ) ,\
        HID_REPORT_SIZE ( 3                                      ) ,\
        HID_INPUT       ( HID_CONSTANT                           ) ,\
      HID_USAGE_PAGE  ( HID_USAGE_PAGE_DESKTOP )                   ,\
        /* X, Y position [-127, 127] */ \
        HID_USAGE       ( HID_USAGE_DESKTOP_X                    ) ,\
        HID_USAGE       ( HID_USAGE_DESKTOP_Y                    ) ,\
        HID_LOGICAL_MIN ( 0x81                                   ) ,\
        HID_LOGICAL_MAX ( 0x7f                                   ) ,\
        HID_REPORT_COUNT( 2                                      ) ,\
        HID_REPORT_SIZE ( 8                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_RELATIVE ) ,\
        /* Verical wheel scroll [-127, 127] */ \
        HID_USAGE       ( HID_USAGE_DESKTOP_WHEEL                ) ,\
        HID_LOGICAL_MIN ( 0x81                                   ) ,\
        HID_LOGICAL_MAX ( 0x7f                                   ) ,\
        HID_REPORT_COUNT( 1                                      ) ,\
        HID_REPORT_SIZE ( 8                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_RELATIVE ) ,\
        /* Horizontal wheel scroll [-127, 127] */ \
        HID_USAGE_PAGE  ( HID_USAGE_PAGE_CONSUMER                ) ,\
        HID_USAGE       ( HID_USAGE_CONSUMER_AC_PAN              ) ,\
        HID_LOGICAL_MIN ( 0x81                                   ) ,\
        HID_LOGICAL_MAX ( 0x7f                                   ) ,\
        HID_REPORT_COUNT( 1                                      ) ,\
        HID_REPORT_SIZE ( 8                                      ) ,\
        HID_INPUT       ( HID_DATA | HID_VARIABLE | HID_RELATIVE ) ,\
    HID_COLLECTION_END                                             ,\
  HID_COLLECTION_END
#endif

// Gamepad Report Descriptor Template
// 32 Buttons, 2 Joysticks, 1 Hat/DPad with following layout
// | X | Y | Z | Rz | Rx | Ry (1 byte each) | Hat/DPad (1 byte) | Button Map (4 bytes) |
#define TUD_HID_REPORT_DESC_GAMEPAD(...) \
  HID_USAGE_PAGE ( HID_USAGE_PAGE_DESKTOP     )                    ,\
  HID_USAGE      ( HID_USAGE_DESKTOP_GAMEPAD  )                    ,\
  HID_COLLECTION ( HID_COLLECTION_APPLICATION )                    ,\
    /* Report ID if any */\
    __VA_ARGS__ \
    HID_USAGE_PAGE ( HID_USAGE_PAGE_DESKTOP )                      ,\
    HID_USAGE      ( HID_USAGE_DESKTOP_POINTER )                   ,\
    HID_COLLECTION ( HID_COLLECTION_PHYSICAL )                     ,\
      /* 2 Joysticks: X, Y, Z, Rz, Rx, Ry (1 byte each) */ \
      HID_USAGE_PAGE   ( HID_USAGE_PAGE_DESKTOP )                  ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_X  )                    ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_Y  )                    ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_Z  )                    ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_RZ )                    ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_RX )                    ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_RY )                    ,\
      HID_LOGICAL_MIN  ( 0x81                                  )   ,\
      HID_LOGICAL_MAX  ( 0x7f                                  )   ,\
      HID_REPORT_COUNT ( 6                                     )   ,\
      HID_REPORT_SIZE  ( 8                                     )   ,\
      HID_INPUT        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE )  ,\
      /* 1 Hat/DPad (8-way) */ \
      HID_USAGE_PAGE   ( HID_USAGE_PAGE_DESKTOP )                  ,\
      HID_USAGE        ( HID_USAGE_DESKTOP_HAT_SWITCH )            ,\
      HID_LOGICAL_MIN  ( 1                                     )   ,\
      HID_LOGICAL_MAX  ( 8                                     )   ,\
      HID_PHYSICAL_MIN ( 0                                     )   ,\
      HID_PHYSICAL_MAX_N ( 315, 2                              )   ,\
      HID_REPORT_COUNT ( 1                                     )   ,\
      HID_REPORT_SIZE  ( 8                                     )   ,\
      HID_INPUT        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE )  ,\
      /* 32 Buttons */ \
      HID_USAGE_PAGE   ( HID_USAGE_PAGE_BUTTON )                   ,\
      HID_USAGE_MIN    ( 1                                     )   ,\
      HID_USAGE_MAX    ( 32                                    )   ,\
      HID_LOGICAL_MIN  ( 0                                     )   ,\
      HID_LOGICAL_MAX  ( 1                                     )   ,\
      HID_REPORT_COUNT ( 32                                    )   ,\
      HID_REPORT_SIZE  ( 1                                     )   ,\
      HID_INPUT        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE )  ,\
    HID_COLLECTION_END                                             ,\
  HID_COLLECTION_END \

// Consumer Control Report Descriptor Template
#define TUD_HID_REPORT_DESC_CONSUMER(...) \
  HID_USAGE_PAGE ( HID_USAGE_PAGE_CONSUMER    )                    ,\
  HID_USAGE      ( HID_USAGE_CONSUMER_CONTROL )                    ,\
  HID_COLLECTION ( HID_COLLECTION_APPLICATION )                    ,\
    /* Report ID if any */\
    __VA_ARGS__ \
    HID_USAGE       ( 0x00                                       ) ,\
    /* Buttons */ \
    HID_USAGE_MIN   ( 0x00                                       ) ,\
    HID_USAGE_MAX_N ( 0x03FF, 2                                  ) ,\
    HID_LOGICAL_MIN ( 0x00                                       ) ,\
    HID_LOGICAL_MAX_N ( 0x03FF, 2                                ) ,\
    HID_REPORT_COUNT( 1                                          ) ,\
    HID_REPORT_SIZE ( 16                                         ) ,\
    HID_INPUT       ( HID_DATA | HID_ARRAY | HID_ABSOLUTE        ) ,\
  HID_COLLECTION_END \

#ifdef __cplusplus
 }
#endif

#endif

