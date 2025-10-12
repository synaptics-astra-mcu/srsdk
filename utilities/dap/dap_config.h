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

/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2022, Alex Taradov <alex@taradov.com>. All rights reserved.
 */

#if CONFIG_DAP_ENABLED //Synaptics Implementation

#ifndef _DAP_CONFIG_H_
#define _DAP_CONFIG_H_

/*- Includes ----------------------------------------------------------------*/
#include "hal_common.h"
#include "gpio.h" 
#include "pinmux.h" 
#include "logger.h"
#include "hw_reg_macro.h"
#include "gpio0_registers.h"

/*- Definitions -------------------------------------------------------------*/
#define DAP_CONFIG_ENABLE_JTAG        0  
#define DAP_CONFIG_DEFAULT_PORT        DAP_PORT_SWD
#define DAP_CONFIG_DEFAULT_CLOCK       1000000 // Hz
#define DAP_CONFIG_PACKET_SIZE         512
#define DAP_CONFIG_PACKET_COUNT        1
#define DAP_CONFIG_JTAG_DEV_COUNT      8 
/*- Synaptics Changes -------------------------------------------------------------*/
#define DAP_CONFIG_VENDOR_STR          "Synaptics" 
#define DAP_CONFIG_PRODUCT_STR         "Generic CMSIS-DAP Adapter"
#define DAP_CONFIG_SER_NUM_STR       "01.00.00.00" 
#define DAP_CONFIG_CMSIS_DAP_VER_STR   "1.0.0"
/*- Synaptics Changes -------------------------------------------------------------*/
//#define DAP_CONFIG_RESET_TARGET_FN     target_specific_reset_function
//#define DAP_CONFIG_VENDOR_FN           vendor_command_handler_function

// Attribute to use for performance-critical functions
#define DAP_CONFIG_PERFORMANCE_ATTR

// A value at which dap_clock_test() produces 1 kHz output on the SWCLK pin
#define DAP_CONFIG_DELAY_CONSTANT      19000

// A threshold for switching to fast clock (no added delays)
// This is the frequency produced by dap_clock_test(1) on the SWCLK pin
#define DAP_CONFIG_FAST_CLOCK          8550000

/*- Synaptics Implementation -------------------------------------------------------------*/
// Pins used on the probe side
#if CONFIG_BOARD_SR110_RDK
  #define TCK_PIN_NUM                    6
  #define TMS_PIN_NUM                    7
  #define TCK_PIN                        GPIO_6
  #define TMS_PIN                        GPIO_7
 
#elif CONFIG_BOARD_SR110_EVB
  #define TCK_PIN_NUM                    29
  #define TMS_PIN_NUM                    30
  #define TCK_PIN                        GPIO_6
  #define TMS_PIN                        GPIO_7

#endif
#define TCK_PIN_NUM_MASK                SET_BIT_U(TCK_PIN_NUM)
#define TMS_PIN_NUM_MASK                SET_BIT_U(TMS_PIN_NUM)

/*- Prototypes --------------------------------------------------------------*/
// extern char usb_serial_number[16]; //Synaptics Change

/*- Implementations ---------------------------------------------------------*/

/*- Synaptics Implementation -------------------------------------------------------------*/

static volatile uint32_t * reg = (uint32_t *)(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET);
static volatile uint32_t * reg2 = (uint32_t *)(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DDR_OFFSET);

// Delay function to set the desired probe clock frequency
static inline void delay1(uint64_t count)
{
    for(uint64_t i=0;i<count;i++)
        __NOP();
} 

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWCLK_TCK_write(int value)
{
/*- Synaptics Implementation -------------------------------------------------------------*/    
    if(value)
      *reg |= (TCK_PIN_NUM_MASK); 
    else
      *reg &=~(TCK_PIN_NUM_MASK);
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWDIO_TMS_write(int value)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    if(value)
      *reg |= (TMS_PIN_NUM_MASK); 
    else
      *reg &=~(TMS_PIN_NUM_MASK);  
  }

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_TDI_write(int value)
{
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
  HAL_GPIO_TDI_write(value);
#else
  (void)value;
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_TDO_write(int value)
{
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
  HAL_GPIO_TDO_write(value);
#else
  (void)value;
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_nTRST_write(int value)
{
  (void)value;
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_nRESET_write(int value)
{
/*- Synaptics Change -------------------------------------------------------------*/
#if DAP_CONFIG_ENABLE_JTAG 
    HAL_GPIO_nRESET_write(value);
#endif
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_SWCLK_TCK_read(void)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    uint32_t value = 0;
    gpio_pin_read(GPIO_PORT0 ,TCK_PIN ,&value);
    return value;
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_SWDIO_TMS_read(void)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    uint32_t value=0;
    gpio_pin_read(GPIO_PORT0 ,TMS_PIN ,&value);
    return value;
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_TDO_read(void)
{
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
    return HAL_GPIO_TDO_read();
#else
    return 0;
#endif
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_TDI_read(void)
{
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
    return HAL_GPIO_TDI_read();
#else
    return 0;
#endif
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_nTRST_read(void)
{
    return 0;
}

//-----------------------------------------------------------------------------
static inline int DAP_CONFIG_nRESET_read(void)
{
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change   
  return HAL_GPIO_nRESET_read();
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWCLK_TCK_set(void)
{
    *reg |= (TCK_PIN_NUM_MASK); // Synaptics Implementation
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWCLK_TCK_clr(void)
{
    *reg &= ~(TCK_PIN_NUM_MASK); // Synaptics Implementation
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWDIO_TMS_in(void)
{
    *reg2 &= ~ (TMS_PIN_NUM_MASK); // Synaptics Implementation
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SWDIO_TMS_out(void)
{
    *reg2 |= (TMS_PIN_NUM_MASK); // Synaptics Implementation
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_SETUP(void)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    *reg2 &= ~(TCK_PIN_NUM_MASK);
    *reg2 &= ~(TMS_PIN_NUM_MASK);
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
    HAL_GPIO_TDO_in();
    HAL_GPIO_TDI_in();
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_DISCONNECT(void)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    *reg2 &= ~ (TCK_PIN_NUM_MASK);
    *reg2 &= ~ (TMS_PIN_NUM_MASK);
#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
    HAL_GPIO_TDO_in();
    HAL_GPIO_TDI_in();
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_CONNECT_SWD(void)
{
/*- Synaptics Implementation -------------------------------------------------------------*/
    *reg2 |= (TCK_PIN_NUM_MASK);
    *reg2 |= (TMS_PIN_NUM_MASK);

#if DAP_CONFIG_ENABLE_JTAG //Synaptics Change
  HAL_GPIO_TDO_in();
  HAL_GPIO_TDI_in();
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_CONNECT_JTAG(void)
{
/*- Synaptics Changes -------------------------------------------------------------*/
#if DAP_CONFIG_ENABLE_JTAG
  HAL_GPIO_TDO_in();

  HAL_GPIO_TDI_out();
  HAL_GPIO_TDI_set();
#endif
}

//-----------------------------------------------------------------------------
static inline void DAP_CONFIG_LED(int index, int state)
{
  (void)index;
  (void)state;
}

//-----------------------------------------------------------------------------
__attribute__((always_inline))
static inline void DAP_CONFIG_DELAY(uint32_t cycles)
{
    delay1(cycles); //Synaptics Implementation
}

#endif // _DAP_CONFIG_H_
#endif //CONFIG_DAP_ENABLED 
