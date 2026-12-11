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
 * \file		sr110_device.h
 *
 *
 * \brief		Enumeration of pin names and mux functionalities for each pin
 *
 * \details		This enum defines the ball numbers to be used when handling pins
 *
 * \details		This enum defines the ball numbers to be used when handling pins
 * functions and configurations
 */

#ifndef SR110_DEVICE_H
#define SR110_DEVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(CONFIG_SYNA_CORE_CM55)
    /* SR110→M55: pull in M55-specific IRQn & memmap: */
    #include "cm55_device.h"
    #include "sr110_cm55_memmap.h"
#elif defined(CONFIG_SYNA_CORE_CM4)
  /* SR110→M4: pull in M4-specific IRQn & memmap: */
    #include "cm4_device.h"
    #include "sr110_cm4_memmap.h"
#else
    #error "For SR110, define exactly one of CONFIG_SYNA_CORE_CM55 or CONFIG_SYNA_CORE_CM4"
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "sr110_clk.h"
#include "hardware_reg.h"
#include "hw_reg_macro.h"

/*******************************************************************************
*                               Type Definitons
*******************************************************************************/

/* Driver Event Enumerations */
typedef enum {
    DRIVER_EVENT_HW_RESET = 1,
    DRIVER_EVENT_GBL_INIT = 2,
    DRIVER_EVENT_GBL_DEINIT = 3,
    DRIVER_EVENT_MSG = 4,
} e_driver_event;

typedef int32_t (*driver_event_t)(e_driver_event event_id, void *msg);

/**
 * @brief	Structure to store information about Device: Device base address, IRQ and num of instances
 */
typedef struct {
    uint32_t base_addr;
    uint32_t device_size;
    uint32_t clk_id;
    uint32_t irq_num;
    uint32_t reset_irq_num;
    uint32_t max_instance;
    uint32_t wdg_type;
    driver_event_t hw_event;
} device_base_t;


/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#ifndef MIN
#define MIN(a, b)							((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)							((a) > (b) ? (a) : (b))
#endif
#define ABS(a)              				((a) > (0) ? (a) : (-(a)))

#define INIT_CODE							__attribute__( ( section( "init_code" ) ) )
#define ISR_CODE							__attribute__( ( section( "isr_code" ) ) )

/** \brief Indicates an invalid reset bit value. */
#define INVALID_RST_BIT             -1

/** \brief Maximum loop guard counter value to avoid infinite loops. */
#define LOOP_GUARD_MAX_COUNT        10000

/** \brief Indicates an invalid reset bit value. */
#define INVALID_RST_BIT             -1

/** \brief Maximum loop guard counter value to avoid infinite loops. */
#define LOOP_GUARD_MAX_COUNT        10000

#define HW_DEVICE_BASE(DEV)           (MEMMAP_##DEV##_BASE_ADDRESS)
#define HW_DEVICE_SIZE(DEV)           ((MEMMAP_##DEV##_END_ADDRESS + 1) - MEMMAP_##DEV##_BASE_ADDRESS)
#define CALL_FUNC(NAME,...)           NAME##__VA_ARGS__
#define CALL_FUNC_NO_RETURN(NAME,...) NAME##__VA_ARGS__
#define GET_DRIVER_CONTEXT(driver_name) (&driver_name##_ctx)
#define CALL_DEVICE_EVENT(__dev, ...) (__dev.hw_event) ? __dev.hw_event(__VA_ARGS__) : -1
#define ROM_FUNC

#define SET_SYS_COUNTER_HW()          {.base_addr=HW_DEVICE_BASE(SYSCOUNT_CTRL_S), .device_size=HW_DEVICE_SIZE(SYSCOUNT_CTRL_S)}

/*******************************************************************************
*                               Pinmux Section
*******************************************************************************/

/**
* \addtogroup group_soc_specific 
* \{
* Pinmux Driver
* 
* Contains the pad names in type enum and the functions for different pads
*
*/

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/
/**
* \addtogroup group_register_macros
* \{
* \brief Register offset, register mask
*/

/**
 * \brief  Macros to access the 2D registers_field_table 
 * 
 */

#define REGISTER_FIELDS     6
#define BALL_NUM            0
#define MOD_BASE_ADDR       1
#define REG_OFFSET          2
#define FIELD_OFFSET        3
#define CONTROL_REG_OFFSET  4
#define PINMUX_RESET_VAL    5

/**
 * \brief	Macros for field widths
 */
#define FIELD_WIDTH_SINGLE_BIT 			1
#define FIELD_WIDTH_TWO_BITS 			2
#define FIELD_WIDTH_THREE_BITS	        3

/**
 * \brief Pin configurations field's offset in registers 
 *
 */

#define DRIVE_STRENGTH_OFFSET 			0
#define HOLD_ENABLE_OFFSET 			    2
#define INPUT_ENABLE_OFFSET 			3
#define PULL_TYPE_OFFSET 			    4
#define SLEW_RATE_OFFSET 			    6
#define SCHMITT_TRIGGER_OFFSET			7

#define PINMUX_DRIVE_STR_MASK          (0x3 << DRIVE_STRENGTH_OFFSET)
#define PINMUX_ENABLE_INPUT_MASK       (0x1 << INPUT_ENABLE_OFFSET)
#define PINMUX_ENABLE_HOLD_MASK        (0x1 << HOLD_ENABLE_OFFSET)
#define PINMUX_PULL_TYPE_MASK          (0x3 << PULL_TYPE_OFFSET)
#define PINMUX_SLEW_RATE_MASK          (0x1 << SLEW_RATE_OFFSET)
#define PINMUX_SCHMITT_TRIG_MASK       (0x1 << SCHMITT_TRIGGER_OFFSET)

/** \} group_register_macros */

/**
* \addtogroup group_soc_macros
* \{
* \brief platform specific macros
*/
/**
 * \brief	Mask of available pins (JTAG pins are unavailable)
 * 
 * \details	Link to pin availability table: https://synaptics.atlassian.net/l/cp/GmGDAiMk
 */
#define PINMUX_MASK_JTAG_PINS	        0x0000FFFE7FFFFFF /* JTAG_TMS, JTAG_TCK - 
                                                           * unavailable pins (excluded) 
                                                           */
#define PINMUX_FUNCTION_SHIFT           16
#define PINMUX_DECODE_FUNCTION_NUM      0xFFFF

#define PINMUX_HAS_ENABLE_HOLD            1
#define PINMUX_DRIVE_STRENGTH_WIDTH       FIELD_WIDTH_TWO_BITS
#define PINMUX_NUM_DRIVE_STRENGTH_VALUES  4
#define PINMUX_MAX_DRIVE_STRENGTH         3

#define PINMUX_DRIVE_STRENGTH_VALUES(X) \
        X(PINMUX_DRIVE_STRENGTH_0, 0, "Drive strength mode 0") \
        X(PINMUX_DRIVE_STRENGTH_1, 1, "Drive strength mode 1") \
        X(PINMUX_DRIVE_STRENGTH_2, 2, "Drive strength mode 2") \
        X(PINMUX_DRIVE_STRENGTH_3, 3, "Drive strength mode 3") \

/** \} group_soc_macros */

/*******************************************************************************
*                               Type Definitons
*******************************************************************************/

/**
* \addtogroup group_pin_specific_macros
* \{
* \brief Enumeration of pin names starting from 0
*/

/**
 * @brief Enumeration of ball numbers (pin names)
 *
 * This enum defines the ball numbers to be used when handling pins' mux functions
 *  and configurations
 */
typedef enum 
{
    I2C_SLV_SDA		      =  0,
    I2C_SLV_SCL		      =  1,
    I3C_SLV_SDA		      =  2,
    I3C_SLV_SCL		      =  3,
    SPI_SLV_MISO	      =  4,
    SPI_SLV_CS		      =  5,
    SPI_SLV_MOSI	      =  6,
    SPI_SLV_CLK		      =  7,
    CIU_VSYNC		      =  8,
    GPIO9	 	          =  9,
    GPIO8		          =  10,
    GPIO5		          =  11,
    CIU_D3		          =  12,
    CIU_D6		          =  13,
    CIU_D7		          =  14,
    GPIO6		          =  15,
    GPIO7		          =  16,
    I2C0_MS_SDA		      =  17,
    I2C0_MS_SCL		      =  18,
    I2S_DI		          =  19,
    I2S_DO		          =  20,
    I2S_FSYNC		      =  21,
    I2S_BCLK		      =  22,
    SPI_MSTR_MOSI	      =  23,
    SPI_MSTR_CLK	      =  24,
    SPI_MSTR_CS		      =  25,
    SPI_MSTR_MISO	      =  26,
    SD0_CMD		          =  27,
    SD0_D0		          =  28,
    SD0_CLK		          =  29,
    SD0_D1		          =  30,
    SD0_D2		          =  31,
    SD0_D3		          =  32,
    JTAG_TMS		      =  33,
    JTAG_TCK		      =  34,
    SD1_CMD		          =  35,
    SD1_CLK		          =  36,
    SD1_D0		          =  37,
    SD1_D1		          =  38,
    SD1_D2		          =  39,
    SD1_D3		          =  40,
    RESET_N		          =  41,
    CLK32K_IN_PIN	      =  42,
    CLKOUT0		          =  43,
    CAMERA_MUTE		      =  44,
    AUDIO_MUTE		      =  45,
    I2C_PMU_SCL		      =  46,
    I2C_PMU_SDA		      =  47,
    SWIRE_CLK		      =  48,
    SWIRE_DATA		      =  49,
    PINMUX_BALL_NAME_LAST =  50,
} pinmux_pin_name_en;

/** \} group_pin_specific_macros */

/**
 * \brief Enumeration of pin's function
 *
 * This enum defines the ball numbers to be used when handling pins' mux functions
 *  and configurations
 */

typedef enum pinmux_functions
{
    /* ********** External host pads ********** */

    /* pin-mux options for pad 17: I2C_SLV_SDA */
    I2C_SLV_SDA__GPIO44 = (I2C_SLV_SDA << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2C_SLV_SDA__I2C_SLV_SDA = (I2C_SLV_SDA << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2C_SLV_SDA__UART0_TX = (I2C_SLV_SDA << PINMUX_FUNCTION_SHIFT) | 0x02,

    /* pin-mux options for pad 18: I2C_SLV_SCL */
    I2C_SLV_SCL__GPIO45 =(I2C_SLV_SCL << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2C_SLV_SCL__I2C_SLV_SCL = (I2C_SLV_SCL << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2C_SLV_SCL__UART0_RX = (I2C_SLV_SCL << PINMUX_FUNCTION_SHIFT) | 0x02,

     /* pin-mux options for pad 19: I3C_SLV_SDA */
    I3C_SLV_SDA__GPIO46 = (I3C_SLV_SDA << PINMUX_FUNCTION_SHIFT) | 0x00,
    I3C_SLV_SDA__I3C_SLV_SDA = (I3C_SLV_SDA << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 20: I3C_SLV_SCL */
    I3C_SLV_SCL__GPIO47 = (I3C_SLV_SCL << PINMUX_FUNCTION_SHIFT) | 0x00,
    I3C_SLV_SCL__I3C_SLV_SCL = (I3C_SLV_SCL << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 29: SPI_SLV_MISO */
    SPI_SLV_MISO__GPIO0 = (SPI_SLV_MISO << PINMUX_FUNCTION_SHIFT ) | 0x00,
    SPI_SLV_MISO__UART0_TX = (SPI_SLV_MISO << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_SLV_MISO__SPI_SLV_MISO = (SPI_SLV_MISO << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_SLV_MISO__LP_GPIO0 = (SPI_SLV_MISO << PINMUX_FUNCTION_SHIFT) | 0x03,
    SPI_SLV_MISO__AON_GPO0 = (SPI_SLV_MISO << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 30: SPI_SLV_CS */
    SPI_SLV_CS__GPIO3 = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_SLV_CS__SPI_SLV_CS = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_SLV_CS__UART_LP_RX = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_SLV_CS__SD0_WP = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x03,
    SPI_SLV_CS__LP_GPIO3 = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x04,
    SPI_SLV_CS__AON_GPI1 = (SPI_SLV_CS << PINMUX_FUNCTION_SHIFT) | 0x05,

     /* pin-mux options for pad 31: SPI_SLV_MOSI */
    SPI_SLV_MOSI__GPIO1 = (SPI_SLV_MOSI << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_SLV_MOSI__UART0_RX = (SPI_SLV_MOSI << PINMUX_FUNCTION_SHIFT) |0x01,
    SPI_SLV_MOSI__SPI_SLV_MOSI = (SPI_SLV_MOSI << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_SLV_MOSI__LP_GPIO1 = (SPI_SLV_MOSI << PINMUX_FUNCTION_SHIFT) | 0x03,
    SPI_SLV_MOSI__AON_GPI0 = (SPI_SLV_MOSI << PINMUX_FUNCTION_SHIFT) |0x05,

     /* pin-mux options for pad 32: SPI_SLV_CLK */
    SPI_SLV_CLK__GPIO2 = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_SLV_CLK__SPI_SLV_CLK = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_SLV_CLK__UART_LP_TX = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_SLV_CLK__SD0_CDn = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x03,
    SPI_SLV_CLK__LP_GPIO2 = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x04,
    SPI_SLV_CLK__AON_GPO1 = (SPI_SLV_CLK << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* ********** LP I/O Camera pads ********** */

    /* pin-mux options for pad 38: CIU_VSYNC */
    CIU_VSYNC__GPIO4 = (CIU_VSYNC << PINMUX_FUNCTION_SHIFT) | 0x00,
    CIU_VSYNC__CIU_VSYNC = (CIU_VSYNC << PINMUX_FUNCTION_SHIFT) | 0x01,
    CIU_VSYNC__UART0_CTS = (CIU_VSYNC << PINMUX_FUNCTION_SHIFT) | 0x03,
    CIU_VSYNC__AON_GPI3 = (CIU_VSYNC << PINMUX_FUNCTION_SHIFT) |0x05,

    /* pin-mux options for pad 39: GPIO9 */
    GPIO9__JTAG_TDO = (GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x00,
    GPIO9__CIU_D2 = (GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x01,
    GPIO9__GPIO9 = (GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x02,
    GPIO9__SPI_SLV_MISO = (GPIO9 << PINMUX_FUNCTION_SHIFT)| 0x03,
    GPIO9__AON_CAMERA_TRIGGER = (GPIO9 << PINMUX_FUNCTION_SHIFT)| 5,

    /* pin-mux options for pad 40: GPIO8 */
    GPIO8__JTAG_TDI = (GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x00,
    GPIO8__CIU_D1 =  (GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x01,
    GPIO8__GPIO8 = (GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x02,
    GPIO8__SPI_SLV_CS = (GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x03,
    GPIO8__AON_GPO2 = (GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 41: GPIO5 */
    GPIO5__JTAG_TRSTN = (GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x00,
    GPIO5__CIU_HSYNC = (GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x01,
    GPIO5__GPIO5 = (GPIO5 <<PINMUX_FUNCTION_SHIFT) | 0x02,
    GPIO5__UART0_RTS = (GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x3,
    GPIO5__AON_GPI2 = (GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 42: CIU_D3 */
    CIU_D3__GPIO10 = (CIU_D3 << PINMUX_FUNCTION_SHIFT) | 0x00,
    CIU_D3__CIU_D3 = (CIU_D3 << PINMUX_FUNCTION_SHIFT) | 0x01,
    CIU_D3__CLKOUT1 = (CIU_D3 << PINMUX_FUNCTION_SHIFT) | 0x02,
    CIU_D3__DM0_CLK = (CIU_D3 << PINMUX_FUNCTION_SHIFT) | 0x03,
    CIU_D3__AON_CLKOUT1 = (CIU_D3 << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 90: CIU_D6 */
    CIU_D6__GPIO13 = (CIU_D6 << PINMUX_FUNCTION_SHIFT) | 0x00,
    CIU_D6__CIU_D6 = (CIU_D6 << PINMUX_FUNCTION_SHIFT) | 0x01,
    CIU_D6__DM0_CLK = (CIU_D6 << PINMUX_FUNCTION_SHIFT) | 0x02,
    CIU_D6__UART1_TX = (CIU_D6 << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 91: CIU_D7 */
    CIU_D7__GPIO14 = (CIU_D7 << PINMUX_FUNCTION_SHIFT) | 0x00,
    CIU_D7__CIU_D7 = (CIU_D7 << PINMUX_FUNCTION_SHIFT) | 0x01,
    CIU_D7__DM0_DATA = (CIU_D7 << PINMUX_FUNCTION_SHIFT) | 0x02,
    CIU_D7__UART1_RX = (CIU_D7 << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 102: GPIO6 */
    GPIO6__GPIO6 = (GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x00,
    GPIO6__CIU_BCLK = (GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x01,
    GPIO6__SPI_DVI_CLK = (GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x02,
    GPIO6__SPI_SLV_CLK = (GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 103: GPIO7 */
    GPIO7__GPIO7 = (GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x00,
    GPIO7__CIU_D0 = (GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x01,
    GPIO7__SPI_DVI_SI = (GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x02,
    GPIO7__SPI_SLV_MOSI = (GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* ********** Sensor control ********** */
 
    /* pin-mux options for pad 88: I2C0_MS_SDA */
    I2C0_MS_SDA__GPIO16 = (I2C0_MS_SDA << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2C0_MS_SDA__I2C0_MS_SDA = (I2C0_MS_SDA << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2C0_MS_SDA__I3C_MS_SDA = (I2C0_MS_SDA << PINMUX_FUNCTION_SHIFT) | 0x02,
    I2C0_MS_SDA__DM0_DATA = (I2C0_MS_SDA << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 89: I2C0_MS_SCL */
    I2C0_MS_SCL__GPIO15 = (I2C0_MS_SCL << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2C0_MS_SCL__I2C0_MS_SCL = (I2C0_MS_SCL << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2C0_MS_SCL__I3C_MS_SCL = (I2C0_MS_SCL<< PINMUX_FUNCTION_SHIFT) | 0x02,
    I2C0_MS_SCL__DM0_CLK = (I2C0_MS_SCL << PINMUX_FUNCTION_SHIFT ) | 0x03,

    /* ********** I2S/SoundWire ********** */

    /* pin-mux options for pad 186: I2S_DI */
    I2S_DI__GPIO20 = (I2S_DI << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2S_DI__I2S_DI = (I2S_DI << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2S_DI__TRACE_DATA0 = (I2S_DI << PINMUX_FUNCTION_SHIFT) | 0x02,
    I2S_DI__DM1_DATA = (I2S_DI << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 187: I2S_DO */
    I2S_DO__GPIO19 = (I2S_DO << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2S_DO__I2S_DO = (I2S_DO << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2S_DO__TRACE_DATA1 = (I2S_DO << PINMUX_FUNCTION_SHIFT) | 0x02,
    I2S_DO__DM1_CLK = (I2S_DO << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 188: I2S_FSYNC */
    I2S_FSYNC__GPIO18 = (I2S_FSYNC << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2S_FSYNC__I2S_FSYNC = (I2S_FSYNC << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2S_FSYNC__TRACE_DATA2 = (I2S_FSYNC << PINMUX_FUNCTION_SHIFT) | 0x02,
    I2S_FSYNC__DM_HOST_DATA = (I2S_FSYNC << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 189: I2S_BCLK */
    I2S_BCLK__GPIO17 = (I2S_BCLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    I2S_BCLK__I2S_BCLK = (I2S_BCLK << PINMUX_FUNCTION_SHIFT) | 0x01,
    I2S_BCLK__TRACE_DATA3 = (I2S_BCLK << PINMUX_FUNCTION_SHIFT) | 0x02,
    I2S_BCLK__DM_HOST_CLK = (I2S_BCLK << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* ********** SPI Master ********** */

    /* pin-mux options for pad 92: SPI_MSTR_MOSI */
    SPI_MSTR_MOSI__GPIO23 = (SPI_MSTR_MOSI << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_MSTR_MOSI__SPI_MSTR_MOSI = (SPI_MSTR_MOSI << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_MSTR_MOSI__UART1_TX = (SPI_MSTR_MOSI << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_MSTR_MOSI__I2C1_MS_SCL = (SPI_MSTR_MOSI << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 93: SPI_MSTR_CLK */
    SPI_MSTR_CLK__GPIO22 = (SPI_MSTR_CLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_MSTR_CLK__SPI_MSTR_CLK = (SPI_MSTR_CLK << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_MSTR_CLK__UART0_RX = (SPI_MSTR_CLK << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_MSTR_CLK__CIU_D5 = (SPI_MSTR_CLK << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 98: SPI_MSTR_CS */
    SPI_MSTR_CS__GPIO21 = (SPI_MSTR_CS << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_MSTR_CS__SPI_MSTR_CS = (SPI_MSTR_CS << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_MSTR_CS__UART0_TX = (SPI_MSTR_CS <<PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_MSTR_CS__CIU_D4 = (SPI_MSTR_CS << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* pin-mux options for pad 99: SPI_MSTR_MISO */
    SPI_MSTR_MISO__GPIO24 = (SPI_MSTR_MISO << PINMUX_FUNCTION_SHIFT) | 0x00,
    SPI_MSTR_MISO__SPI_MSTR_MISO = (SPI_MSTR_MISO << PINMUX_FUNCTION_SHIFT) | 0x01,
    SPI_MSTR_MISO__UART1_RX = (SPI_MSTR_MISO << PINMUX_FUNCTION_SHIFT) | 0x02,
    SPI_MSTR_MISO__I2C1_MS_SDA = (SPI_MSTR_MISO << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* ********** SD Card ********** */

    /* pin-mux options for pad 78: SD0_CMD */
    SD0_CMD__GPIO25 = (SD0_CMD << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_CMD__SD0_CMD = (SD0_CMD << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 79: SD0_D0 */
    SD0_D0__GPIO27 = (SD0_D0 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_D0__SD0_D0 = (SD0_D0 << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD0_D0__DM0_DATA = (SD0_D0 << PINMUX_FUNCTION_SHIFT) | 0x02,
    SD0_D0__CALIB_DLY_PWM = (SD0_D0 << PINMUX_FUNCTION_SHIFT) | 0x04,
    SD0_D0__UART_LP_RX = (SD0_D0 << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 80: SD0_CLK */
    SD0_CLK__GPIO26 = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_CLK__SD0_CLK = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD0_CLK__DM0_CLK = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x02,
    SD0_CLK__TRACE_CLK = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x03,
    SD0_CLK__CALIB_DLY_OUT = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x04,
    SD0_CLK__UART_LP_TX = (SD0_CLK << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 81: SD0_D1 */
    SD0_D1__GPIO28 = (SD0_D1 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_D1__SD0_D1 = (SD0_D1 << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 82: SD0_D2 */
    SD0_D2__GPIO29 = (SD0_D2 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_D2__SD0_D2 = (SD0_D2 << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD0_D2__DM1_CLK = (SD0_D2 << PINMUX_FUNCTION_SHIFT)| 0x02,

    /* pin-mux options for pad 83: SD0_D3 */
    SD0_D3__GPIO30 = (SD0_D3 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD0_D3__SD0_D3 = (SD0_D3 << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD0_D3__DM1_DATA = (SD0_D3 << PINMUX_FUNCTION_SHIFT) | 0x02,

    /* ********** JTAG SWD ********** */

    /* pin-mux options for pad 100: JTAG_TMS */
    JTAG_TMS__JTAG_TMS = (JTAG_TMS << PINMUX_FUNCTION_SHIFT) | 0x00,
    JTAG_TMS__GPIO32 = (JTAG_TMS << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 101: JTAG_TCK */
    JTAG_TCK__JTAG_TCK = (JTAG_TCK << PINMUX_FUNCTION_SHIFT) | 0x00,
    JTAG_TCK__GPIO31 = (JTAG_TCK << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* ********** SD WIFI ********** */

    /* pin-mux options for pad 172: SD1_CMD */
    SD1_CMD__GPIO34 = (SD1_CMD << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_CMD__SD1_CMD = (SD1_CMD << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD1_CMD__JTAG_TRSTN = (SD1_CMD << PINMUX_FUNCTION_SHIFT) | 0x02,

    /* pin-mux options for pad 173: SD1_CLK */
    SD1_CLK__GPIO35 = (SD1_CLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_CLK__SD1_CLK = (SD1_CLK << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 174: SD1_D0 */
    SD1_D0__GPIO36 = (SD1_D0 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_D0__SD1_D0 = (SD1_D0 << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD1_D0__JTAG_TDI = (SD1_D0 << PINMUX_FUNCTION_SHIFT) | 0x02,

    /* pin-mux options for pad 175: SD1_D1 */
    SD1_D1__GPIO37 = (SD1_D1 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_D1__SD1_D1 = (SD1_D1 << PINMUX_FUNCTION_SHIFT) | 0x01,
    SD1_D1__JTAG_TDO = (SD1_D1 << PINMUX_FUNCTION_SHIFT) | 0x02,

    /* pin-mux options for pad 184: SD1_D2 */
    SD1_D2__GPIO38 = (SD1_D2 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_D2__SD1_D2 = (SD1_D2 << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 185: SD1_D3 */
    SD1_D3__GPIO39 = (SD1_D3 << PINMUX_FUNCTION_SHIFT) | 0x00,
    SD1_D3__SD1_D3 = (SD1_D3 << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* ********** SPECIAL PINS ********** */

    /* pin-mux options for pad 33: RESET_N */
    RESET_N__RESET_N = (RESET_N << PINMUX_FUNCTION_SHIFT) |0x00,

    /* pin-mux options for pad 43: CLK32K_IN */
    CLK32K_IN_PIN__GPIO40 = (CLK32K_IN_PIN << PINMUX_FUNCTION_SHIFT) | 0x00,
    CLK32K_IN_PIN__CLK32K_IN = (CLK32K_IN_PIN << PINMUX_FUNCTION_SHIFT) | 0x01,

    /* pin-mux options for pad 44: CLKOUT0 */
    CLKOUT0__GPIO41 = (CLKOUT0 << PINMUX_FUNCTION_SHIFT) | 0x00,
    CLKOUT0__CLKOUT0 = (CLKOUT0 << PINMUX_FUNCTION_SHIFT) | 0x01,
    CLKOUT0__AON_CAMERA_CLK = (CLKOUT0 << PINMUX_FUNCTION_SHIFT) | 0x05,

    /* pin-mux options for pad 170: CAMERA_MUTE */
    CAMERA_MUTE__CAMERA_MUTE = (CAMERA_MUTE << PINMUX_FUNCTION_SHIFT) | 0x00,

    /* pin-mux options for pad 171: AUDIO_MUTE */
    AUDIO_MUTE__AUDIO_MUTE = (AUDIO_MUTE << PINMUX_FUNCTION_SHIFT) | 0x00,

    /* ********** SWIRE ********** */

    /* pin-mux options for pad 197: SWIRE_CLK */
    SWIRE_CLK__GPIO42 = (SWIRE_CLK << PINMUX_FUNCTION_SHIFT) | 0x00,
    SWIRE_CLK__SWIRE = (SWIRE_CLK << PINMUX_FUNCTION_SHIFT) | 0x01,
    SWIRE_CLK__I2C1_MS_SCL = (SWIRE_CLK << PINMUX_FUNCTION_SHIFT) | 0x03,


    /* pin-mux options for pad 198: SWIRE_DATA */
    SWIRE_DATA__GPIO43 = (SWIRE_DATA << PINMUX_FUNCTION_SHIFT) | 0x00,
    SWIRE_DATA__SWIRE = (SWIRE_DATA << PINMUX_FUNCTION_SHIFT) | 0x01,
    SWIRE_DATA__I2C1_MS_SDA = (SWIRE_DATA << PINMUX_FUNCTION_SHIFT) | 0x03,

    /* ********** AON I2C ********** */

    /* pin-mux options for pad 25: I2C_PMU_SCL */
    I2C_PMU_SCL__I2C_PMU_SCL = (I2C_PMU_SCL << PINMUX_FUNCTION_SHIFT) | 0x00,

    /* pin-mux options for pad 26: I2C_PMU_SDA */
    I2C_PMU_SDA__I2C_PMU_SDA = (I2C_PMU_SDA << PINMUX_FUNCTION_SHIFT) | 0x00,

    /* Max num of pin functions */
    MAX_NUM_OF_PIN_FUNCTIONS = 7
} pinmux_functions_en;

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_pinmux_platform_function
* \{
* \brief Platform Specific functions
*/

/*******************************************************************************
*                  Function Name: pinmux_soc_get_pin_index
****************************************************************************//**
*
* Get pin's index in table: default_pins_table[]
*
* \param pin_name
* pin_name to get the index
*
* \return pin index in table, or error value in case of failure
*
*******************************************************************************/

int16_t pinmux_soc_get_pin_index(pinmux_pin_name_en pin_name);

/*******************************************************************************
*            Function Name: pinmux_soc_get_elec_config_reg_addr
****************************************************************************//**
*
* Get the hardware register address for the electrical configuration of a given pin.
*
* \param pin_index
* pin_index for which to get the register address.
*
* \return uint32_t register address of the pin
*
*******************************************************************************/

uint32_t pinmux_soc_get_elec_config_reg_addr(int16_t pin_index);

/*******************************************************************************
*                Function Name: pinmux_soc_get_register_addr
****************************************************************************//**
*
* Get the hardware register address of a given pin.
*
* \param pin_index
* pin_index for which to get the register address.
*
* \return uint32_t register address of the pin
*
*******************************************************************************/

uint32_t pinmux_soc_get_register_addr(int16_t pin_index);

/*******************************************************************************
*                 Function Name: pinmux_soc_get_field_offset
****************************************************************************//**
*
* Get the hardware register field offset of a given pin.
*
* \param pin_index
* pin_index for which to get the register dield offset.
*
* \return uint32_t field offset of the pin
*
*******************************************************************************/

uint32_t pinmux_soc_get_field_offset(int16_t pin_index);

/*******************************************************************************
*                 Function Name: pinmux_set_swire_pin
****************************************************************************//**
*
* Configures a SWIRE pad (SWIRE_CLK or SWIRE_DATA) to the specified function.
*
* This function performs SWIRE-specific pinmux configuration using the
* dedicated SWIRE control registers, instead of the standard pinmux registers.
* Based on the selected function, the SWIRE pad is configured either for GPIO, SWIRE
* operation or routed to the I2C1 master controller interface.
*
* \param pin
* SWIRE pad to be configured (SWIRE_CLK or SWIRE_DATA).
*
* \param function
* Pin function to be applied to the selected SWIRE pad.
*
* \return uint32_t
* Returns 0 on success; otherwise, returns a non-zero error code on failure.
*
*******************************************************************************/
uint32_t pinmux_set_swire_pin(pinmux_pin_name_en pin, pinmux_functions_en function);

/** \} group_pinmux_platform_function */

/** \} group_soc_specific */

/*************************************************************************************************/

/**********************************************************************************
 *                              GPIO Section
**********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
/**
 * \addtogroup group_gpio_enumerations
 * \{
 * \brief Enumerations for GPIO driver.
 */

typedef enum{
    GPIO_PORT0   = 0,
    GPIO_PORT1   = 1,
    GPIO_LP_PORT = 2,
    GPIO_COUNT
} gpio_instance_en;

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

/**
 * \addtogroup group_gpio_macro_definitions
 * \{
 * \brief Macro Definitions for GPIO driver
 */

#define GPIO_MAX_HW_PINS                           48   /* Maximum number of available GPIO pins */

#define REGISTERS_VERSION_NUM                      6P4
/* GPIO Port 0 Information */
#define GPIO_PORT0_BASE_S                          MEMMAP_GPIO0_BASE_ADDRESS
#define GPIO_PORT0_BASE_NS                         MEMMAP_GPIO0_NS_BASE_ADDRESS
#define GPIO_PORT0_PIN_MASK                        0xFFFFE7FF  // GPIO0 - GPIO31

/* GPIO Port 1 Information */
#define GPIO_PORT1_BASE_S                          MEMMAP_GPIO1_BASE_ADDRESS
#define GPIO_PORT1_BASE_NS                         MEMMAP_GPIO1_NS_BASE_ADDRESS
#define GPIO_PORT1_PIN_MASK                        0x000FFFD  // GPIO32 - GPIO47

/* GPIO LP Port Information */
#define GPIO_LP_PORT_BASE_S                        MEMMAP_LP_GPIO_BASE_ADDRESS
#define GPIO_LP_PORT_BASE_NS                       MEMMAP_LP_GPIO_NS_BASE_ADDRESS
#define GPIO_LP_PORT_PIN_MASK                      0xFFFFE7FF

#define SOC_GPIO_LIST                                                       \
    GPIO_CTX(GPIO_PORT0,  GPIO_PORT0_BASE_S, GPIO_PORT0_PIN_MASK)           \
    GPIO_CTX(GPIO_PORT1,  GPIO_PORT1_BASE_S, GPIO_PORT1_PIN_MASK)           \
    GPIO_CTX(GPIO_LP_PORT,  GPIO_LP_PORT_BASE_S, GPIO_LP_PORT_PIN_MASK)     \

/* Mapping base address with instance id */
#define GPIO_BASE_ADDR_FROM_ID(id)                \
    ((id) == GPIO_PORT0 ? GPIO_PORT0_BASE_S :     \
    (id) == GPIO_PORT1 ? GPIO_PORT1_BASE_S :      \
    (id) == GPIO_LP_PORT ? GPIO_LP_PORT_BASE_S :  \
    -1)  /* Return -1 for invalid id */

/** \} group_gpio_macro_definitions */

/******************************************************************************* 
                            GPIO Pin Details
*******************************************************************************/

/**
 * \addtogroup group_gpio_pin_details
 * \{
 * \brief Pin masks of GPIO driver.
 */

/* GPIO_PORT0 */
#define GPIO_0   0x1
#define GPIO_1   0x2
#define GPIO_2   0x4
#define GPIO_3   0x8
#define GPIO_4   0x10
#define GPIO_5   0x20
#define GPIO_6   0x40
#define GPIO_7   0x80
#define GPIO_8   0x100
#define GPIO_9   0x200
#define GPIO_10  0x400
#define GPIO_11  0x800
#define GPIO_12  0x1000
#define GPIO_13  0x2000
#define GPIO_14  0x4000
#define GPIO_15  0x8000
#define GPIO_16  0x10000
#define GPIO_17  0x20000
#define GPIO_18  0x40000
#define GPIO_19  0x80000
#define GPIO_20  0x100000
#define GPIO_21  0x200000
#define GPIO_22  0x400000
#define GPIO_23  0x800000
#define GPIO_24  0x1000000
#define GPIO_25  0x2000000
#define GPIO_26  0x4000000
#define GPIO_27  0x8000000
#define GPIO_28  0x10000000
#define GPIO_29  0x20000000
#define GPIO_30  0x40000000
#define GPIO_31  0x80000000

/* GPIO_PORT1 */
#define GPIO_32  0x1
#define GPIO_33  0x2
#define GPIO_34  0x4
#define GPIO_35  0x8
#define GPIO_36  0x10
#define GPIO_37  0x20
#define GPIO_38  0x40
#define GPIO_39  0x80
#define GPIO_40  0x100
#define GPIO_41  0x200
#define GPIO_42  0x400
#define GPIO_43  0x800
#define GPIO_44  0x1000
#define GPIO_45  0x2000
#define GPIO_46  0x4000
#define GPIO_47  0x8000

/** \} group_gpio_pin_details */

/*******************************************************************************
*                            Prototype Declarations
*******************************************************************************/

/**
 * \addtogroup group_gpio_prototype_declarations
 * \{
 * \brief Prototype Declarations for GPIO driver
 */

/**
 * \brief	Initialise and reset peripherals corresponding to GPIO driver
 * 
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_init(gpio_instance_en id);

/**
 * \brief	Deinitialise and reset peripherals corresponding to GPIO driver
 *
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_deinit(gpio_instance_en id);

/** \} group_gpio_prototype_declarations */

/** \} group_driver_information */

/**********************************************************************************
 *                                    UART Section
**********************************************************************************/
/*******************************************************************************
*                               Macro Definitions
*******************************************************************************/

#define REGISTERS_VERSION_NUM                       6P4

/*UART0 Addresses*/
#define UART0_S_BASE_ADDRESS                        MEMMAP_UART0_BASE_ADDRESS
#define UART0_S_END_ADDRESS                         MEMMAP_UART0_END_ADDRESS

#define UART0_NS_BASE_ADDRESS                       MEMMAP_UART0_NS_BASE_ADDRESS
#define UART0_NS_END_ADDRESS                        MEMMAP_UART0_NS_END_ADDRESS

#define UART0_BASE_ADDRESS                          UART0_S_BASE_ADDRESS
#define UART0_END_ADDRESS                           UART0_S_END_ADDRESS

/*UART1 Addresses*/
#define UART1_S_BASE_ADDRESS                        MEMMAP_UART1_BASE_ADDRESS
#define UART1_S_END_ADDRESS                         MEMMAP_UART1_END_ADDRESS

#define UART1_NS_BASE_ADDRESS                       MEMMAP_UART1_NS_BASE_ADDRESS
#define UART1_NS_END_ADDRESS                        MEMMAP_UART1_NS_END_ADDRESS

#define UART1_BASE_ADDRESS                          UART1_S_BASE_ADDRESS
#define UART1_END_ADDRESS                           UART1_S_END_ADDRESS

/*LP_UART Addresses*/
#define LP_UART_S_BASE_ADDRESS                      MEMMAP_LP_UART_BASE_ADDRESS
#define LP_UART_S_END_ADDRESS                       MEMMAP_LP_UART_END_ADDRESS

#define LP_UART_NS_BASE_ADDRESS                     MEMMAP_LP_UART_NS_BASE_ADDRESS
#define LP_UART_NS_END_ADDRESS                      MEMMAP_LP_UART_NS_END_ADDRESS

#define LP_UART_BASE_ADDRESS                        LP_UART_S_BASE_ADDRESS
#define LP_UART_END_ADDRESS                         LP_UART_S_END_ADDRESS

/**
 * @brief   UART FIFO sizes
 */
#define UART0_FIFO_SIZE                          64          /* FIFO size in bytes */
#define UART1_FIFO_SIZE                          64          /* FIFO size in bytes */
#define UARTLP_FIFO_SIZE                         256         /* FIFO size in bytes */
 
#define UART_MAX_BAUD_RATE                       6250000     /* max baud rate - 6.25M */

#define SOC_UART_LIST                                                   \
    UART_CTX(UART0,  UART0_BASE_ADDRESS, UART0_CORE_CLK, PERIF_UART0_IRQn,  UART0_FIFO_SIZE) \
    UART_CTX(UART1,  UART1_BASE_ADDRESS, UART1_CORE_CLK, PERIF_UART1_IRQn,  UART1_FIFO_SIZE) \
    UART_CTX(UARTLP, LP_UART_BASE_ADDRESS, LPP_UART_SCLK, LPP_UART2_IRQn,  UARTLP_FIFO_SIZE)

#define UART_FRAC_DIV_N_BITS	    UART_REG_FIELD_WIDTH(DLF, DLF)
#define UART_FRAC_DIV_N_VALS	    (1 << UART_FRAC_DIV_N_BITS)
#define UART_FRAC_DIV_MASK	    ((1 << UART_FRAC_DIV_N_BITS) - 1)

#define UART_LCR_DPS_MASK          (UART_REG_FIELD_MASK(LCR, DLS) | UART_REG_FIELD_MASK(LCR, STOP)\
                                   |UART_REG_FIELD_MASK(LCR, PEN) | UART_REG_FIELD_MASK(LCR, EPS) \
                                   |UART_REG_FIELD_MASK(LCR, SP))

/**
 * @brief    LCR.DLS: word length values
 */
#define LCR_WORD_LEN5_MASK			(0x00 << UART_REG_FIELD_POS(LCR, DLS))
#define LCR_WORD_LEN6_MASK			(0x01 << UART_REG_FIELD_POS(LCR, DLS))
#define LCR_WORD_LEN7_MASK			(0x02 << UART_REG_FIELD_POS(LCR, DLS))
#define LCR_WORD_LEN8_MASK			(0x03 << UART_REG_FIELD_POS(LCR, DLS))

/**
 * @brief    LCR.STOP: stop bit values
 */
#define LCR_1_STOP_BIT_VAL			(0x00)
#define LCR_1P5_STOP_BIT_VAL			(0x01)
#define LCR_2_STOP_BIT_VAL			(0x01)
#define LCR_1_STOP_BIT_MASK			(LCR_1_STOP_BIT_VAL   << UART_REG_FIELD_POS(LCR, STOP))
#define LCR_1P5_STOP_BIT_MASK			(LCR_1P5_STOP_BIT_VAL << UART_REG_FIELD_POS(LCR, STOP))
#define LCR_2_STOP_BIT_MASK			(LCR_2_STOP_BIT_VAL   << UART_REG_FIELD_POS(LCR, STOP))

/**
 * @brief	LCR.PEN, LCR.EPS: parity bit values
 */
#define LCR_PARITY_NONE_MASK			(0x00 << UART_REG_FIELD_POS(LCR, PEN))
#define LCR_PARITY_ODD_MASK			(0x01 << UART_REG_FIELD_POS(LCR, PEN))
#define LCR_PARITY_EVEN_MASK			(0x03 << UART_REG_FIELD_POS(LCR, PEN))

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * @brief   UART instances
 */ 
typedef enum
{
    UART0     = 0,                    /* UART0 instance */
    UART1     = 1,                    /* UART1 instance */
    UARTLP    = 2,                    /* UART_LP instance */
    UART_COUNT
} uart_instance_en;  

/*******************************************************************************
*                               Function prototypes
*******************************************************************************/

/*******************************************************************************
* Function Name: uart_soc_init
****************************************************************************//**
*
* Initializes the UART hardware clocks and performs a software reset for the 
* specified UART instance. This function enables the configuration and core 
* clocks necessary for UART operation.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_init(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified UART instance by disabling the UART clocks and 
* performing a software reset. This releases the UART hardware and reduces 
* power consumption.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_deinit(uart_instance_en id);

/******************************************************************************/

/****************************************************************************************
 *                                    I2C Section
****************************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief   I2C instances
 */
typedef enum
{
    I2C0 = 0,
    I2C1,
    I2C2,
    I2C_INSTANCE_COUNT
} i2c_instance_en;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/

/* Controller 0 */
#define I2C0_S_BASE_ADDRESS                      MEMMAP_I2C0_BASE_ADDRESS
#define I2C0_S_END_ADDRESS                       MEMMAP_I2C0_END_ADDRESS

#define I2C0_NS_BASE_ADDRESS                     MEMMAP_I2C0_NS_BASE_ADDRESS
#define I2C0_NS_END_ADDRESS                      MEMMAP_I2C0_NS_END_ADDRESS

#define I2C0_BASE_ADDRESS                        I2C0_S_BASE_ADDRESS
#define I2C0_END_ADDRESS                         I2C0_S_END_ADDRESS

/* Controller 1 */
#define I2C1_S_BASE_ADDRESS                      MEMMAP_I2C1_BASE_ADDRESS
#define I2C1_S_END_ADDRESS                       MEMMAP_I2C1_END_ADDRESS

#define I2C1_NS_BASE_ADDRESS                     MEMMAP_I2C1_NS_BASE_ADDRESS
#define I2C1_NS_END_ADDRESS                      MEMMAP_I2C1_NS_END_ADDRESS

#define I2C1_BASE_ADDRESS                        I2C1_S_BASE_ADDRESS
#define I2C1_END_ADDRESS                         I2C1_S_END_ADDRESS

/* Target */
#define I2C2_S_BASE_ADDRESS                       MEMMAP_I2C2_BASE_ADDRESS
#define I2C2_S_END_ADDRESS                        MEMMAP_I2C2_END_ADDRESS

#define I2C2_NS_BASE_ADDRESS                      MEMMAP_I2C2_NS_BASE_ADDRESS
#define I2C2_NS_END_ADDRESS                       MEMMAP_I2C2_NS_END_ADDRESS

#define I2C2_BASE_ADDRESS                         I2C2_S_BASE_ADDRESS
#define I2C2_END_ADDRESS                          I2C2_S_END_ADDRESS


/**
 *  I2C FIFO sizes
 */
#define I2CM_TX_FIFO_LEN			32			/* I2C0/1 Tx FIFO size in bytes */
#define I2CM_RX_FIFO_LEN			32			/* I2C0/1 Rx FIFO size in bytes */
#define I2C2_TX_FIFO_LEN			64			/* I2C2 Tx FIFO size in bytes */
#define I2C2_RX_FIFO_LEN			64			/* I2C2 Rx FIFO size in bytes */

#define SOC_I2C_LIST                                                   \
    I2C_CTX(I2C0,  I2C0_BASE_ADDRESS, PERIF_I2C0_IRQn, I2CM_TX_FIFO_LEN,  I2CM_RX_FIFO_LEN, I2C0_MSTR_CORE_CLK, I2C_SUPPORTED_MODE_CONTROLLER) \
    I2C_CTX(I2C1,  I2C1_BASE_ADDRESS, PERIF_I2C1_IRQn, I2CM_TX_FIFO_LEN,  I2CM_RX_FIFO_LEN, I2C1_MSTR_CORE_CLK, I2C_SUPPORTED_MODE_CONTROLLER) \
    I2C_CTX(I2C2,   I2C2_BASE_ADDRESS, PERIF_I2C2_IRQn, I2C2_TX_FIFO_LEN,  I2C2_RX_FIFO_LEN,  I2C_SLV_CORE_CLK, I2C_SUPPORTED_MODE_TARGET)


/*******************************************************************************
 *                              Function definitions
 *******************************************************************************/


/*******************************************************************************
* Function Name: i2c_soc_init
****************************************************************************//**
*
* Initializes the I2C hardware clocks and performs a software reset for the
* specified I2C instance. This function enables the configuration and core
* clocks necessary for I2C operation.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1, I2C2).
*
* \return void
*
*******************************************************************************/

void i2c_soc_init(i2c_instance_en id);

/*******************************************************************************
* Function Name: i2c_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1, I2C2).
*
* \return void
*
*******************************************************************************/

void i2c_soc_deinit(i2c_instance_en id);

/******************************************************************************/

/****************************************************************************************
 *                                    SPI Section
****************************************************************************************/
/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief   SPI instances
 */
typedef enum {
    SPI_C = 0,
    SPI_P,
    SPI_INSTANCE_COUNT
} spi_instance_en;

typedef enum {
    CONTROLLER = 1,
    PERIPHERAL = 0
} spi_mode_en;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/
#define REGISTERS_VERSION_NUM                   6P4

#define SPI_C_NS_BASE_ADDRESS                   MEMMAP_SPIM_NS_BASE_ADDRESS
#define SPI_C_NS_END_ADDRESS                    MEMMAP_SPIM_NS_END_ADDRESS

#define SPI_C_BASE_ADDRESS                      MEMMAP_SPIM_BASE_ADDRESS
#define SPI_C_END_ADDRESS                       MEMMAP_SPIM_END_ADDRESS

#define SPIS_P_NS_BASE_ADDRESS                  MEMMAP_SPIS_NS_BASE_ADDRESS
#define SPIS_P_NS_END_ADDRESS                   MEMMAP_SPIS_NS_END_ADDRESS

#define SPI_P_BASE_ADDRESS                      MEMMAP_SPIS_BASE_ADDRESS
#define SPI_P_END_ADDRESS                       MEMMAP_SPIS_END_ADDRESS

#define SPI_FIFO_SIZE						    8

#define SOC_SPI_LIST                                                                   \
    SPI_CTX(SPI_C, SPI_C_BASE_ADDRESS, CONTROLLER, PERIF_SSI_SPIM_IRQn, SPI_FIFO_SIZE, \
            SPI_MSTR_SSI_CLK)                                                          \
    SPI_CTX(SPI_P, SPI_P_BASE_ADDRESS, PERIPHERAL, PERIF_SSI_SPIS_IRQn, SPI_FIFO_SIZE, \
            SPI_SLV_SSI_CLK)

/*******************************************************************************
 *                             Function declarations
 *******************************************************************************/

/*******************************************************************************
* Function Name: spi_soc_init
****************************************************************************//**
*
* Initializes the SPI hardware clocks and performs a software reset for the
* specified SPI instance. This function enables the configuration and core
* clocks necessary for SPI operation.
*
* \param id
* SPI instance identifier (e.g., SPI_C, SPI_P).
*
* \return void
*
*******************************************************************************/
void spi_soc_init(spi_instance_en inst_id);

/*******************************************************************************
* Function Name: spi_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified SPI instance by disabling the SPI clocks and
* performing a software reset. This releases the SPI hardware and reduces
* power consumption.
*
* \param id
* SPI instance identifier (e.g., SPI_C, SPI_P).
*
* \return void
*
*******************************************************************************/
void spi_soc_deinit(spi_instance_en inst_id);

/******************************************************************************/

/********************************************************************************
 *                              SDIO Section
********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
typedef enum
{
    SDIO0     = 0,                    /* SDIO0 instance */
    SDIO1     = 1,                    /* SDIO1 instance */
    SDIO_COUNT
} sdio_instance_en;

/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/

#define SOC_SDIO_LIST                                  \
    SDIO_CTX(SDIO0,SDIO0_BASE_ADDRESS, true, true)     \
    SDIO_CTX(SDIO1,SDIO1_BASE_ADDRESS, false, true)

#define SDIO_FREQ_MAX                 (100000000UL)  /* The maximum clk frequency. */

/*SDIO 0 Address*/
#define SDIO0_BASE_ADDRESS                          MEMMAP_SDIO0_BASE_ADDRESS
#define SDIO0_END_ADDRESS                           MEMMAP_SDIO0_END_ADDRESS


/*SDIO 1 Addresses*/
#define SDIO1_BASE_ADDRESS                          MEMMAP_SDIO1_BASE_ADDRESS
#define SDIO1_END_ADDRESS                           MEMMAP_SDIO1_END_ADDRESS

/* Mapping base address with instance id */
#define SDIO_BASE_ADDR_FROM_ID(id)        \
    ((id) == SDIO0 ? SDIO0_BASE_ADDRESS : \
    (id) == SDIO1 ? SDIO1_BASE_ADDRESS :  \
    -1)  /* Return -1 for invalid base */

/* DMA Config */
#define SDIO_DMA_TXR_BLOCK_SIZE         128
#define SDIO_128MB_BOUNDARY             0x8000000

#define SDIO_SOC_PLL_MASK               0
/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/
/*******************************************************************************
* Function Name: sdio_soc_init
****************************************************************************//**
*
* Initialise and reset peripherals corresponding to SDIO driver
*
* \param id
* SDIO instance ID.
*
* \return
* void
*******************************************************************************/
void sdio_soc_init(sdio_instance_en id);


/*******************************************************************************
* Function Name: sdio_soc_deinit
****************************************************************************//**
*
* Deinitialise and reset peripherals corresponding to SDIO driver
*
* \param id
* SDIO instance ID.
*
* \return
* void
*******************************************************************************/
void sdio_soc_deinit(sdio_instance_en id);

/******************************************************************************/

/********************************************************************************
 *                              I2S Section
********************************************************************************/
/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
typedef enum
{
    I2S = 0,
    I2S_INSTANCE_COUNT
} i2s_instance_en;

typedef enum
{
    I2S_MEM_IF_DHUB = 0,
    I2S_MEM_IF_DMA,
    I2S_MEM_IF_COUNT
} i2s_mem_if_en;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/


#define SOC_I2S_LIST                                                   \
    I2S_CTX(I2S, I2S_BASE_ADDRESS, 0U, PERIF_I2S_IRQn, 0,              \
            I2S_MEM_IF_DMA, 0, &cnxt_ops, i2s_cnxt_priv_t, 0U, 0U)

/******************************************************************************/

/********************************************************************************
 *                              DMA Section
********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
typedef enum dma_instance
{
    DMA_0 = 0,						/* instance 0 of dma */
    DMA_1 = 1,						/* instance 1 of dma */
    DMA_INSTANCE_COUNT
} dma_instance_en;

/**
 * @brief DMA instance type identifiers.
 *
 * This enumeration defines the supported DMA hardware variants.
 */
typedef enum {
    DMA_250 = 0,  /**< DMA 250 hardware variant */
    DMA_350 = 1   /**< DMA 350 hardware variant */
} dma_type_en;

/**
 * \brief DMA peripheral class identifier used by DMA helper APIs.
 */
typedef enum {
    DMA_PERIPH_UART = 0,
    DMA_PERIPH_SPI  = 1,
    DMA_PERIPH_I2C  = 2,
    DMA_PERIPH_I3C  = 3,
    DMA_PERIPH_PDM  = 4,
    DMA_PERIPH_I2S  = 5,
    DMA_PERIPH_OTHER = 15
} dma_peripheral_type_en;

typedef enum {
    DMA0_CH0_IRQn = 33,
    DMA0_CH1_IRQn,
    DMA0_CH2_IRQn,
    DMA0_CH3_IRQn,
    DMA0_CH4_IRQn,
    DMA0_CH5_IRQn,
    DMA0_CH6_IRQn,
    DMA0_CH7_IRQn,
} DMA0_IRQn_en;

typedef enum {
    DMA1_CH0_IRQn = 66,
    DMA1_CH1_IRQn,
    DMA1_CH2_IRQn,
    DMA1_CH3_IRQn,
    DMA1_CH4_IRQn,
    DMA1_CH5_IRQn,
    DMA1_CH6_IRQn,
    DMA1_CH7_IRQn,
} DMA1_IRQn_en;

/**
 * \brief DMA trigger-in selector enum
 * \details Type-safe and user-friendly identifiers for selecting DMA hardware
 *          trigger sources.
 */
typedef enum {
    DMA_TRIG_I2C0_RX            =  0,
    DMA_TRIG_I2C0_TX            =  1,
    DMA_TRIG_I2C1_RX            =  2,
    DMA_TRIG_I2C1_TX            =  3,
    DMA_TRIG_I2C2_RX            =  4,
    DMA_TRIG_I2C2_TX            =  5,
    DMA_TRIG_SPIM_RX            =  6,
    DMA_TRIG_SPIM_TX            =  7,
    DMA_TRIG_SPI_RX             =  8,
    DMA_TRIG_SPI_TX             =  9,
    DMA_TRIG_UART0_RX           = 10,
    DMA_TRIG_UART0_TX           = 11,
    DMA_TRIG_UART1_RX           = 12,
    DMA_TRIG_UART1_TX           = 13,
    DMA_TRIG_I3C0_RX            = 14,
    DMA_TRIG_I3C0_TX            = 15,
    DMA_TRIG_I3C1_RX            = 16,
    DMA_TRIG_I3C1_TX            = 17,
    DMA_TRIG_SDW_AHB32_BURST    = 18,
    DMA_TRIG_SDW_AHB32          = 19,
    DMA_TRIG_I2S0               = 20,
    DMA_TRIG_I2S1               = 21,
    DMA_TRIG_UART2_RX           = 22,
    DMA_TRIG_UART2_TX           = 23,
    DMA_TRIG_LPSENSE_RDY0       = 24,
    DMA_TRIG_LPSENSE_RDY1       = 25,
    DMA_TRIG_LPSENSE_RDY2       = 26,
    DMA_TRIG_LPSENSE_RDY3       = 27,
    DMA_TRIG_AUDIO_THRS         = 28
} dma_trigger_in_sel_en;
/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/

#define REGISTERS_VERSION_NUM                       6P4

#define DMA0_S_BASE_ADDRESS                         MEMMAP_DMA0_BASE_ADDRESS
#define DMA0_S_END_ADDRESS                          MEMMAP_DMA0_END_ADDRESS

#define DMA0_NS_BASE_ADDRESS                        MEMMAP_DMA0_NS_BASE_ADDRESS
#define DMA0_NS_END_ADDRESS                         MEMMAP_DMA0_NS_END_ADDRESS

#define DMA0_BASE_ADDRESS                           DMA0_S_BASE_ADDRESS
#define DMA0_END_ADDRESS                            DMA0_S_END_ADDRESS
#define DMA1_S_BASE_ADDRESS                         MEMMAP_DMA1_BASE_ADDRESS
#define DMA1_S_END_ADDRESS                          MEMMAP_DMA1_END_ADDRESS
#define DMA1_NS_BASE_ADDRESS                        MEMMAP_DMA1_NS_BASE_ADDRESS
#define DMA1_NS_END_ADDRESS                         MEMMAP_DMA1_NS_END_ADDRESS
#define DMA1_BASE_ADDRESS                           DMA1_S_BASE_ADDRESS
#define DMA1_END_ADDRESS                            DMA1_S_END_ADDRESS

#define DMA0_NUM_CHANNELS                           8
#define DMA1_NUM_CHANNELS                           8

#if DMA0_NUM_CHANNELS > DMA1_NUM_CHANNELS
#define DMA_MAX_CHANNELS                            DMA0_NUM_CHANNELS
#else
#define DMA_MAX_CHANNELS                            DMA1_NUM_CHANNELS
#endif

#define DMA0_COMBINED_IRQn                          41
#define DMA0_SEC_COMBINED_IRQn                      42
#define DMA0_SEC_VIOLATION_IRQn                     43
#define DMA1_COMBINED_IRQn                          74
#define DMA1_SEC_COMBINED_IRQn                      75
#define DMA1_SEC_VIOLATION_IRQn                     76

static const uint32_t DMA0_IRQ_LIST[] = {
    DMA0_CH0_IRQn, DMA0_CH1_IRQn, DMA0_CH2_IRQn, DMA0_CH3_IRQn,
    DMA0_CH4_IRQn, DMA0_CH5_IRQn, DMA0_CH6_IRQn, DMA0_CH7_IRQn
};

static const uint32_t DMA1_IRQ_LIST[] = {
    DMA1_CH0_IRQn, DMA1_CH1_IRQn, DMA1_CH2_IRQn, DMA1_CH3_IRQn,
    DMA1_CH4_IRQn, DMA1_CH5_IRQn, DMA1_CH6_IRQn, DMA1_CH7_IRQn
};

#define SOC_DMA_LIST                                            \
    DMA_CTX(DMA_0, DMA0_S_BASE_ADDRESS, DMA0_NS_BASE_ADDRESS,   \
            DMA0_NUM_CHANNELS, DMA0_IRQ_LIST, DMA_350)          \
    DMA_CTX(DMA_1, DMA1_S_BASE_ADDRESS, DMA1_NS_BASE_ADDRESS,   \
            DMA1_NUM_CHANNELS, DMA1_IRQ_LIST, DMA_350)

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/
/*******************************************************************************
* Function Name: dma_soc_init
****************************************************************************//**
*
* Initialises and resets the hardware peripherals associated with the
* specified DMA instance.
*
* \param id
* DMA instance ID.
*
* \return
* void
*******************************************************************************/
void dma_soc_init(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_soc_deinit
****************************************************************************//**
*
* Deinitialises and resets the hardware peripherals associated with the
* specified DMA instance.
*
* \param id
* DMA instance ID.
*
* \return
* void
*******************************************************************************/
void dma_soc_deinit(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_soc_get_peripheral_mapped_channel
****************************************************************************//**
*
* Returns the SoC-mapped DMA channel for a peripheral instance.
*
* Looks up the static SoC mapping using the DMA instance, peripheral type,
* peripheral instance index, and transfer direction, and writes the mapped
* channel index to the output parameter.
*
* \param[in] id
* DMA instance identifier.
*
* \param[in] periph
* Peripheral type.
*
* \param[in] periph_instance
* Peripheral instance index.
*
* \param[in] is_tx
* Transfer direction (true = TX, false = RX).
*
* \param[out] channel
* Pointer to store the mapped DMA channel index (must not be NULL).
*
* \return
* true  : Mapping exists and channel is returned
* false : Invalid parameters or no mapping found
*
*******************************************************************************/
bool dma_soc_get_peripheral_mapped_channel(dma_instance_en id, dma_peripheral_type_en periph,
                                           uint32_t periph_instance, bool is_tx,
                                           uint32_t *channel);
                                           
/*******************************************************************************
* Function Name: dma_soc_get_peripheral_trigger_sel
****************************************************************************//**
*
* Returns the SoC-mapped DMA trigger selection for a peripheral instance.
*
* Looks up the static SoC mapping using the DMA instance, peripheral type,
* peripheral instance index, and transfer direction, and writes the trigger
* selection to the output parameter.
*
* \param[in] id
* DMA instance identifier.
*
* \param[in] periph
* Peripheral type.
*
* \param[in] periph_instance
* Peripheral instance index.
*
* \param[in] is_tx
* Transfer direction (true = TX, false = RX).
*
* \param[out] trig_sel
* Pointer to store the mapped trigger selection (must not be NULL).
*
* \return
* true  : Mapping exists and trigger selection is returned
* false : Invalid parameters or no mapping found
*
*******************************************************************************/
bool dma_soc_get_peripheral_trigger_sel(dma_instance_en id, dma_peripheral_type_en periph,
                                        uint32_t periph_instance, bool is_tx,
                                        dma_trigger_in_sel_en *trig_sel);

/*******************************************************************************
* Function Name: dma_soc_unmask_peripheral_request
****************************************************************************//**
*
* Performs SoC-specific DMA peripheral request unmask for the given channel.
*
* \param id
* DMA instance ID.
* \param channel
* DMA channel.
* \param is_tx
* true for TX path, false for RX path.
*
* \return
* none
*******************************************************************************/
void dma_soc_unmask_peripheral_request(dma_instance_en id, uint32_t channel, bool is_tx);

/******************************************************************************/

/**********************************************************************************
 *                              XSPI Section
**********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
/**
 * \addtogroup group_xspi_enumerations
 * \{
 * \brief Enumerations for XSPI driver.
 */

typedef enum {
    XSPI_INSTANCE_0 = 0,
    XSPI_INSTANCE_COUNT
} xspi_instance_en;

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

/**
 * \addtogroup group_xspi_macro_definitions
 * \{
 * \brief Macro Definitions for XSPI driver
 */
#define XSPI_CTRL_BASE_ADDRESS          XSPI_CTRL_S_BASE_ADDRESS
#define XSPI_CTRL_END_ADDRESS           XSPI_CTRL_S_END_ADDRESS

#define XSPI_PHY_BASE_ADDRESS           XSPI_PHY_S_BASE_ADDRESS
#define XSPI_PHY_END_ADDRESS            XSPI_PHY_S_END_ADDRESS

#define XSPI_XIP_BASE_ADDRESS           MEMMAP_XSPI_XIP_BASE_ADDRESS
#define XSPI_XIP_END_ADDRESS            MEMMAP_XSPI_XIP_END_ADDRESS

#define XSPIC_INPUT_CLK_PLL_OFF         12000000
#define XSPIC_INIT_PLL_OFF_CLK_FREQ     3000000
#define XSPIC_INIT_PLL_ON_CLK_FREQ      25000000
#define XSPI_RUNTIME_CLK_ID             XSPI_CORE_CLK
#define MAGIC_OPCODE_ID                 0x5500B05B

#ifndef NAND_RAND_CTX
#define NAND_RAND_CTX {.enabled = 0, .randomizer_init = NULL, .randomize_page = NULL}
#endif

#define SOC_XSPI_LIST                                             \
    XSPI_CTX(XSPI_INSTANCE_0, XSPI_CTRL_BASE_ADDRESS, XSPI_PHY_BASE_ADDRESS, GLOBAL_BASE_ADDRESS, XSPI_XIP_BASE_ADDRESS, PERIF_XSPI_IRQn, 16, 16, 0)

#define SOC_FLASH_LIST                                             \
    FLASH_CTX(0, IO1, SDR, BYTE_3, SPI_NOR, STIG, NAND_RAND_CTX)     /* FLASH_GENERIC_SDR_SPI */

/*******************************************************************************
*                            Prototype Declarations
*******************************************************************************/

/**
 * \addtogroup group_xspi_prototype_declarations
 * \{
 * \brief Prototype Declarations for XSPI driver
 */

/**
 * @brief Initializes the XSPI hardware clocks and performs a software reset.
 *
 * @param id  XSPI instance identifier (e.g., XSPI0)
 *
 * @return int32_t  Status code (0 for success, negative for error)
 */
int32_t xspi_soc_init();

/**
 * @brief Copies data to the mapped memory region at `mem_base` using the
 *        SoC-specific access method required by the platform.
 *
 * @param mem_base  Base address of the mapped memory region.
 * @param data      Source buffer to copy from.
 * @param size      Number of bytes to copy.
 *
 * @return void
 */
void soc_memcpy(uint32_t mem_base, const void *data, uint32_t size);

/** \} group_xspi_prototype_declarations */

/******************************************************************************/

/**********************************************************************************
 *                                    Watchdog Section
**********************************************************************************/

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

#define WATCHDOG0_IRQn                NonMaskableInt_IRQn   // First timeout
#define WATCHDOG0_RST_IRQn            0                     // Not used on SR110
#define WDG_MAX_INSTANCES             (1)

#define SET_WATCHDOG_0_HW()                                      \
    {                                                            \
        .base_addr   = HW_DEVICE_BASE(SWDCTRL),                  \
        .device_size = HW_DEVICE_SIZE(SWDCTRL),                  \
        .clk_id      = CPU_CNT_CLK,                              \
        .irq_num     = WATCHDOG0_IRQn,                           \
        .reset_irq_num = WATCHDOG0_RST_IRQn,                     \
        .wdg_type    = SYS_WDT,                                  \
        .hw_event    = wdg_driver_event                          \
    }

#define SET_WATCHDOG_HW()             { SET_WATCHDOG_0_HW() }
#define WDG_SLOWCLK_INSTANCE          (-1)

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

void watchdog_isr_handler(int32_t watchdog_id, uint32_t sp);

int32_t wdg_driver_event(e_driver_event event_id, void *msg);

ISR_CODE __attribute__((weak)) void watchdog_hook(void* event);

/******************************************************************************/

/********************************************************************************
 *                              TIMER Section
********************************************************************************/

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

/* TIMER HW DEVICE INFO */
#define TIMER_HW_MAX_SYS_TIMERS       (4)
#define TIMER_HW_MAX_CMSDK_TIMERS     (1)
#define TIMER_HW_MAX_TIMERS           (TIMER_HW_MAX_SYS_TIMERS+TIMER_HW_MAX_CMSDK_TIMERS)

#define SET_SYS_TIMER_0_HW()          {.base_addr=HW_DEVICE_BASE(TIMER0), .clk_id = CPU_CNT_CLK, .irq_num=TIMER0_IRQn }
#define SET_SYS_TIMER_1_HW()          {.base_addr=HW_DEVICE_BASE(TIMER1), .clk_id = CPU_CNT_CLK, .irq_num=TIMER1_IRQn }
#define SET_SYS_TIMER_2_HW()          {.base_addr=HW_DEVICE_BASE(TIMER2), .clk_id = CPU_CNT_CLK, .irq_num=TIMER2_IRQn }
#define SET_SYS_TIMER_3_HW()          {.base_addr=HW_DEVICE_BASE(TIMER3), .clk_id = CPU_CNT_CLK, .irq_num=TIMER3_AON_IRQn }
#define SET_SYS_TIMER_HW()            { SET_SYS_TIMER_0_HW(), SET_SYS_TIMER_1_HW(), SET_SYS_TIMER_2_HW(), SET_SYS_TIMER_3_HW()}

#define SET_AON_TIMER_0_HW()          {.base_addr=HW_DEVICE_BASE(TIMER_SLOWCLK), .clk_id = AON_SLEEP_CLK, .irq_num=SLOWCLK_TIMER_IRQn }

#define SET_SLOWCLK_TIMER_HW()        { SET_AON_TIMER_0_HW() }

#define TIMERS_LIST {.sys_timer_dev = SET_SYS_TIMER_HW(), \
                    .counter_dev = SET_SYS_COUNTER_HW(),  \
                    .slowclk_timer_dev = SET_SLOWCLK_TIMER_HW(), \
                    .max_system_timer_instances = TIMER_HW_MAX_SYS_TIMERS, \
                    .max_slowclk_timer_instances = TIMER_HW_MAX_CMSDK_TIMERS}

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/**
 * @brief       Timer ISR handler
 * @param[in]   timer_id - timer identification value
 */
void timer_isr_handler(uint32_t timer_id);

/********************************************************************************
 *                              USB Section
 ********************************************************************************/

/*******************************************************************************
 *                               Enumerations
 *******************************************************************************/

/**
 * \brief USB role enumeration (host or device)
 */

typedef enum {
    USB_ROLE_HOST   = 0,
    USB_ROLE_DEVICE = 1,
} usb_role_t;

/*******************************************************************************
 *                            Macro Definitions
 *******************************************************************************/

/*EP_MAX       : Max number of bi-directional endpoints including EP0
 * EP_FIFO_SIZE : Size of dedicated USB SRAM
 */
#define EP_MAX_FS       8
#define EP_FIFO_SIZE_FS 1280

#define EP_MAX_HS       9
#define EP_FIFO_SIZE_HS 2944

#define USB_OTG_FS_PERIPH_BASE       USB_OTG_FS_BASE //???

/* OTG HS always has higher number of endpoints than FS */
#ifdef USB_OTG_HS_PERIPH_BASE
  #define DWC2_EP_MAX   EP_MAX_HS
#else
  #define DWC2_EP_MAX   EP_MAX_FS
#endif

#define MEMMAP_USB_CTRL_REG_BASE                0x50100000 /* USB CTRL Secure base address */
#define MEMMAP_USB_PHY_REG_BASE                 0x5010B000 /* USB PHY Secure base address */

#define USB_OTG_GLOBAL_BASE MEMMAP_USB_CTRL_REG_BASE
#define USB_IRQn 48

#define SOC_USB_REG_BASE    MEMMAP_USB_CTRL_REG_BASE
#define SOC_USB_IRQ_NUM     USB_IRQn
#define SOC_USB_EP_COUNT    DWC2_EP_MAX
#define SOC_USB_FIFO_SIZE   EP_FIFO_SIZE_HS

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/**
 * \brief   Reset the USB PHY for SR110
 *
 * \param   void
 * \return  none
 */
void usb_soc_phy_reset();

/**
 * \brief	Initialize the USB PHY driver for SR110
 *
 * \param 	void
 * \return	none
 */
void usb_soc_init(int inst, usb_role_t role);

/**
 * \brief   Perform SoC-level USB PHY initialization and reset sequencing.
 * \return  0 on successful initialization.
 */
int usb_soc_phy_init(int inst, usb_role_t role);

/**
 * \brief	Deinitialize the USB PHY driver for SR110
 *
 * \param 	void
 * \return	none
 */
void usb_soc_deinit(int inst);

#ifdef __cplusplus
}
#endif

#endif     /* SR110_DEVICE_H */
