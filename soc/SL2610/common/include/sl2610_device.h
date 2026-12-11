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
 * \file		sl2610_device.h
 *
 *
 * \brief		Enumeration of pin names and mux functionalities for each pin
 *
 * \details		This enum defines the ball numbers to be used when handling pins functions and configurations
 */

#ifndef SL2610_DEVICE_H
#define SL2610_DEVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(CONFIG_SYNA_CORE_CM52) || defined(CONFIG_BOOTLOADER_CORE_CM52)
    /* SL2610→M52: pull in M52-specific IRQn & memmap: */
    #include "cm52_device.h"
#else
    #error "For SL2610, define exactly one of CONFIG_SYNA_CORE_CM52 or CONFIG_BOOTLOADER_CORE_CM52"
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdbool.h>
#include <stdint.h>
#include "sl2610_clk.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "nexus_memmap.h"
#include "klamath_memmap.h"
#if CONFIG_MODULE_DHUB_ENABLED
#include "avio_Dhub.h"
#include "avio.h"
#endif

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/
#define I2S_MEM_SAMPLE_PAD_32BIT 0

#ifndef GET_BIT_MASK
#define GET_BIT_MASK(N_BIT)     ( (1<<(N_BIT)) - 1 )
#endif

#ifndef GET_BIT
#define GET_BIT(VALUE, BIT_POS, N_BIT)  ( ((VALUE) & (GET_BIT_MASK(N_BIT) << (BIT_POS) ) ) >> (BIT_POS) )
#endif

#ifndef SET_BIT
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT)    ( VARIABLE = (VARIABLE & (~(GET_BIT_MASK(N_BIT) << (BIT_POS)) ) ) | ( ((VALUE) & GET_BIT_MASK(N_BIT)) << (BIT_POS) ) )
#endif

#ifndef GET_VALUE
#define GET_VALUE(a)                (*(volatile unsigned int*)((a)))
#endif

#ifndef SET_VALUE
#define SET_VALUE(a, v)             ((*(volatile unsigned int*)((a))) = (v))
#endif

#ifndef SET_VALUE_MASK
#define SET_VALUE_MASK(a, v, m)     SET_VALUE(a, (GET_VALUE(a)&(~(m))) | ((v)&(m)))
#endif

#ifndef MIN
#define MIN(a, b)							((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)							((a) > (b) ? (a) : (b))
#endif
#define ABS(a)              				((a) > (0) ? (a) : (-(a)))

#define INIT_CODE							__attribute__( ( section( "init_code" ) ) )
#define ISR_CODE							__attribute__( ( section( "isr_code" ) ) )

/* SL2610 audio PLL bring-up presets used by the SYNA I2S backend. */
#define I2S_APLL0_CLK1_CTRL_INIT          0x00000020U
#define I2S_APLL0_CTRL0_INIT              0x00000000U
#define I2S_APLL0_CTRL_A_INIT             0x00000000U
#define I2S_APLL0_CTRL_B_INIT             0x00000000U
#define I2S_APLL0_CTRL_C_INIT             0x00000004U
#define I2S_APLL0_CTRL_D_INIT             0x00000125U
#define I2S_APLL0_CTRL_E_INIT             0x00E978D4U
#define I2S_APLL0_CTRL_F_INIT             0x00000009U
#define I2S_APLL0_CTRL_G_INIT             0x00000003U

#define I2S_APLL1_CLK1_CTRL_INIT          0x00000020U
#define I2S_APLL1_CTRL0_INIT              0x00000000U
#define I2S_APLL1_CTRL_A_INIT             0x00000000U
#define I2S_APLL1_CTRL_B_INIT             0x00000000U
#define I2S_APLL1_CTRL_C_INIT             0x00000004U
#define I2S_APLL1_CTRL_D_INIT             0x00000129U
#define I2S_APLL1_CTRL_E_INIT             0x000B851EU
#define I2S_APLL1_CTRL_F_INIT             0x0000000AU
#define I2S_APLL1_CTRL_G_INIT             0x00000003U

#define MEMMAP_I2S_BCM_REG_BASE           SOCREG_REGION(MEMMAP_AVIO_BCM_BASE_ADDRESS)

/** \brief Indicates an invalid reset bit value. */
#define INVALID_RST_BIT             -1

/** \brief Maximum loop guard counter value to avoid infinite loops. */
#define LOOP_GUARD_MAX_COUNT        10000

/** \brief Indicates an invalid reset bit value. */
#define INVALID_RST_BIT             -1

/** \brief Maximum loop guard counter value to avoid infinite loops. */
#define LOOP_GUARD_MAX_COUNT        10000

#define HW_DEVICE_BASE(DEV) (MEMMAP_MCU_##DEV##_S_BASE_ADDRESS)
#define HW_DEVICE_SIZE(DEV) ((MEMMAP_MCU_##DEV##_S_END_ADDRESS+1)-MEMMAP_MCU_##DEV##_S_BASE_ADDRESS)

#define HW_DEVICE_NS_BASE(DEV) (MEMMAP_MCU_##DEV##_NS_BASE_ADDRESS)
#define HW_DEVICE_NS_SIZE(DEV) ((MEMMAP_MCU_##DEV##_NS_END_ADDRESS+1)-MEMMAP_MCU_##DEV##_NS_BASE_ADDRESS)

#define CALL_FUNC(NAME,...)              NAME##__VA_ARGS__
#define CALL_FUNC_NO_RETURN(NAME,...)    NAME##__VA_ARGS__
#define GET_DRIVER_CONTEXT(driver_name)  (&driver_name##_ctx)
#define CALL_DEVICE_EVENT(__dev, ...)  (__dev.hw_event) ? __dev.hw_event(__VA_ARGS__) : -1
#define ROM_FUNC

/* Use Secure address */
#define CPU0_SECCTRL_BASE_ADDRESS       CPU0_SECCTRL_S_BASE_ADDRESS

#define GLOBAL_SEC_BASE_ADDRESS         GLOBAL_SEC_S_BASE_ADDRESS
#define GLOBAL_SEC_END_ADDRESS          GLOBAL_SEC_S_END_ADDRESS

#define GLOBAL_BASE_ADDRESS             GLOBAL_NS_BASE_ADDRESS
#define GLOBAL_END_ADDRESS              GLOBAL_NS_END_ADDRESS

#define XSPI_CTRL_BASE_ADDRESS          XSPI_CTRL_NS_BASE_ADDRESS
#define XSPI_CTRL_END_ADDRESS           XSPI_CTRL_NS_END_ADDRESS

#define XSPI_PHY_BASE_ADDRESS           XSPI_PHY_NS_BASE_ADDRESS
#define XSPI_PHY_END_ADDRESS            XSPI_PHY_NS_END_ADDRESS

#define XSPI_XIP_BASE_ADDRESS           MEMMAP_MCU_XSPIMEM_NS_BASE_ADDRESS
#define XSPI_XIP_END_ADDRESS            MEMMAP_MCU_XSPIMEM_NS_END_ADDRESS

#define UART0_BASE_ADDRESS               UART0_NS_BASE_ADDRESS
#define UART0_END_ADDRESS                UART0_NS_END_ADDRESS

#define UART1_BASE_ADDRESS               UART1_NS_BASE_ADDRESS
#define UART1_END_ADDRESS                UART1_NS_END_ADDRESS

#define UART2_BASE_ADDRESS               UART2_NS_BASE_ADDRESS
#define UART2_END_ADDRESS                UART2_NS_END_ADDRESS

#define UART3_BASE_ADDRESS               UART3_NS_BASE_ADDRESS
#define UART3_END_ADDRESS                UART3_NS_END_ADDRESS

#define SYSCOUNT_CTRL_BASE_ADDRESS       SYSCOUNT_CTRL_NS_BASE_ADDRESS
#define SYSCOUNT_CTRL_END_ADDRESS        SYSCOUNT_CTRL_NS_END_ADDRESS

#define WATCHDOG_CTRL_BASE_ADDRESS        WATCHDOG_CTRL_NS_BASE_ADDRESS
#define WATCHDOG_CTRL_END_ADDRESS         WATCHDOG_CTRL_NS_END_ADDRESS

typedef enum {
    DRIVER_EVENT_HW_RESET = 1,
    DRIVER_EVENT_GBL_INIT = 2,
    DRIVER_EVENT_GBL_DEINIT = 3,
    DRIVER_EVENT_MSG = 4,
} e_driver_event;

typedef int32_t (*driver_event_t)(e_driver_event event_id, void *msg);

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

/* Configure peripheral and clock registers using a table-driven approach */
typedef struct {
    uint32_t addr;
    uint32_t val;
    uint32_t restore_val;
} reg_write_t;

#define SOCREG_REGION(addr)      ((addr-0xF0000000 + HW_DEVICE_BASE(SOC1)))
#define DDR_REGION_MCU2SOC(addr) (addr - HW_DEVICE_BASE(SOC0))
#define DTCM_REGION_MCU2SOC(addr) (addr - 0x30000000 + 0xE0000000 + 0x1000000)
#define CHIP_CTRL_REG              MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS
#define ACPU_REG                   MEMMAP_ACPU_REG_BASE_ADDRESS
#define MCTRLSS_REG                MEMMAP_MCTRLSS_REG_BASE_ADDRESS

typedef enum {
    BOOT_SRC_USB_CDC = 0x0,
    BOOT_SRC_SPI_NOR = 0x1,
    BOOT_SRC_EMMC    = 0x2,
    BOOT_SRC_SPI_NAND = 0x3,
} boot_src_t;

/**
 * \brief Chip Global Register
 */

/**
 * \brief Check the boot source configuration
 *
 * @details Reads the boot strap register to determine the configured boot source.
 *          The boot source determines whether the system should boot from flash,
 *          eMMC, or other configured sources.
 *
 * @return Boot source value from the boot strap register
 * @retval 0x0 Boot from USB-CDC
 * @retval 0x1 Boot from SPI_NOR
 * @retval 0x2 Boot from eMMC
 * @retval 0x3 Boot from SPI_NAND
 * @retval Other values for different boot sources
 */
boot_src_t read_boot_src(void);

/**
 * @brief Read the software strap (boot strap) register.
 *
 * @details Performs a volatile 32-bit read of the chip control "bootStrap"
 * register located in the SOC register region. The raw register value is
 * masked with `MSK32Gbl_bootStrap_softwareStrap` to extract only the
 * software-configurable strap bits which indicate board/platform revision
 * or other boot-time configuration set by software or strapping logic.
 *
 * @return The masked 32-bit software strap value.
 */
uint32_t read_sw_strap(void);

/**
 * @brief Busy-wait delay in microseconds using DWT cycle counter.
 *
 * @param us Delay duration in microseconds.
 */
void delay_us(uint32_t us);

/**
 * \brief Check the PLL bypass configuration
 *
 * @details Reads the boot strap register to determine the configured PLL bypass state.
 *          The PLL bypass state determines whether the PLL is bypassed or not.
 *
 * @return PLL bypass value from the boot strap register
 * @retval 0x1 PLL bypass enabled
 * @retval 0x0 PLL bypass disabled
 */
uint32_t check_pll_bypass();

#if defined(CONFIG_MODULE_LP_DISP_ENABLED) && CONFIG_MODULE_LP_DISP_ENABLED
#define LP_DISP_DDR_MCU_BASE              0xB0000000U
#define LP_DISP_XSPI_MCU_BASE             0x38000000U
#define LP_DISP_DTCM_MCU_BASE             0x30000000U
#define LP_DISP_ITCM_MCU_BASE             0x10000000U
#define LP_DISP_XSPI_SOC_BASE             0xE2000000U
#define LP_DISP_DTCM_SOC_BASE             0xE1000000U
#define LP_DISP_ITCM_SOC_BASE             0xE0000000U
/**
 * @brief Translate an MCU-view memory address to the SOC-view alias.
 *
 * @param mcu_addr Input address in MCU address space.
 * @param soc_addr Output translated address in SOC address space.
 * @return 0 on success, -1 if the address class is unsupported.
 */
int32_t disp_addr_xlat(uint32_t mcu_addr, uint32_t *soc_addr);
#endif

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
#define FIELD_WIDTH_SINGLE_BIT 			        1
#define FIELD_WIDTH_TWO_BITS 			        2
#define FIELD_WIDTH_THREE_BITS	                3
#define FIELD_WIDTH_FOUR_BITS	                4

/**
 * \brief Pin configurations field's offset in registers
 *
 */

#define DRIVE_STRENGTH_OFFSET 			0
#define INPUT_ENABLE_OFFSET 			4
#define PULL_TYPE_OFFSET 			    5
#define SLEW_RATE_OFFSET 			    7
#define SCHMITT_TRIGGER_OFFSET			9
#define HOLD_ENABLE_OFFSET				1

#define PINMUX_DRIVE_STR_MASK          (0xF << DRIVE_STRENGTH_OFFSET)
#define PINMUX_ENABLE_INPUT_MASK       (0x1 << INPUT_ENABLE_OFFSET)
#define PINMUX_PULL_TYPE_MASK          (0x3 << PULL_TYPE_OFFSET)
#define PINMUX_SLEW_RATE_MASK          (0x1 << SLEW_RATE_OFFSET)
#define PINMUX_SCHMITT_TRIG_MASK       (0x1 << SCHMITT_TRIGGER_OFFSET)
#define PINMUX_ENABLE_HOLD_MASK        (0x1 << HOLD_ENABLE_OFFSET)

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

#define PINMUX_HAS_ENABLE_HOLD            0
#define PINMUX_DRIVE_STRENGTH_WIDTH       FIELD_WIDTH_FOUR_BITS
#define PINMUX_NUM_DRIVE_STRENGTH_VALUES  16
#define PINMUX_MAX_DRIVE_STRENGTH         15

#define PINMUX_DRIVE_STRENGTH_VALUES(X) \
        X(PINMUX_DRIVE_STRENGTH_0, 0, "Drive strength mode 0") \
        X(PINMUX_DRIVE_STRENGTH_1, 1, "Drive strength mode 1") \
        X(PINMUX_DRIVE_STRENGTH_2, 2, "Drive strength mode 2") \
        X(PINMUX_DRIVE_STRENGTH_3, 3, "Drive strength mode 3") \
        X(PINMUX_DRIVE_STRENGTH_4, 4, "Drive strength mode 4") \
        X(PINMUX_DRIVE_STRENGTH_5, 5, "Drive strength mode 5") \
        X(PINMUX_DRIVE_STRENGTH_6, 6, "Drive strength mode 6") \
        X(PINMUX_DRIVE_STRENGTH_7, 7, "Drive strength mode 7") \
        X(PINMUX_DRIVE_STRENGTH_8, 8, "Drive strength mode 8") \
        X(PINMUX_DRIVE_STRENGTH_9, 9, "Drive strength mode 9") \
        X(PINMUX_DRIVE_STRENGTH_10, 10, "Drive strength mode 10") \
        X(PINMUX_DRIVE_STRENGTH_11, 11, "Drive strength mode 11") \
        X(PINMUX_DRIVE_STRENGTH_12, 12, "Drive strength mode 12") \
        X(PINMUX_DRIVE_STRENGTH_13, 13, "Drive strength mode 13") \
        X(PINMUX_DRIVE_STRENGTH_14, 14, "Drive strength mode 14") \
        X(PINMUX_DRIVE_STRENGTH_15, 15, "Drive strength mode 15")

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
    GPIO0  = 0,
    GPIO1  = 1,
    GPIO2  = 2,
    GPIO3  = 3,
    GPIO4  = 4,
    GPIO5  = 5,
    GPIO6  = 6,
    GPIO7  = 7,
    GPIO8  = 8,
    GPIO9  = 9,
    GPIO10 = 10,
    GPIO11 = 11,
    GPIO12 = 12,
    GPIO13 = 13,
    GPIO14 = 14,
    GPIO15 = 15,
    GPIO16 = 16,
    GPIO17 = 17,
    GPIO18 = 18,
    GPIO19 = 19,
    GPIO20 = 20,
    GPIO21 = 21,
    GPIO22 = 22,
    GPIO23 = 23,
    GPIO24 = 24,
    GPIO25 = 25,
    GPIO26 = 26,
    GPIO27 = 27,
    GPIO28 = 28,
    GPIO29 = 29,
    GPIO30 = 30,
    GPIO31 = 31,
    GPIO32 = 32,
    GPIO33 = 33,
    GPIO34 = 34,
    GPIO35 = 35,
    GPIO36 = 36,
    GPIO37 = 37,
    GPIO38 = 38,
    GPIO39 = 39,
    PINMUX_BALL_NAME_LAST = 40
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

    /* GPIO0 */
    GPIO0__TMS           = ((GPIO0 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO0__GPIO0         = ((GPIO0 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO0__URT0_TXD      = ((GPIO0 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO0__PDM_DI0       = ((GPIO0 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO0__PWM10         = ((GPIO0 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO1 */
    GPIO1__TDI           = ((GPIO1 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO1__GPIO1         = ((GPIO1 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO1__URT0_RXD      = ((GPIO1 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO1__TRIG0         = ((GPIO1 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO1__PWM9          = ((GPIO1 << PINMUX_FUNCTION_SHIFT) | 0x05),

    /* GPIO2 */
    GPIO2__TDQ           = ((GPIO2 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO2__GPIO2         = ((GPIO2 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO2__PDM_CLKIO     = ((GPIO2 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO2__I2S2_MCLK     = ((GPIO2 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO2__PWM11         = ((GPIO2 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO3 */
    GPIO3__GPIO3         = ((GPIO3 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO3__SPI1_SS0n     = ((GPIO3 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO3__TW1_SCL       = ((GPIO3 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO3__PWM8          = ((GPIO3 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO3__I3C_MS_SCL    = ((GPIO3 << PINMUX_FUNCTION_SHIFT) | 0x04),

    /* GPIO4 */
    GPIO4__GPIO4          = ((GPIO4 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO4__SPI1_SS1n      = ((GPIO4 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO4__TW1_SDA        = ((GPIO4 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO4__PWM0           = ((GPIO4 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO4__I3C_MS_SDA     = ((GPIO4 << PINMUX_FUNCTION_SHIFT) | 0x04),

    /* GPIO5 */
    GPIO5__GPIO5          = ((GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO5__SPI1_SS2n      = ((GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO5__PWM1           = ((GPIO5 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO6 */
    GPIO6__GPIO6          = ((GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO6__SPI1_SS3n      = ((GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO6__SPI1S_SSn      = ((GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO6__PWM2           = ((GPIO6 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO7 */
    GPIO7__GPIO7          = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO7__URT0_RXD       = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO7__CAN0_RX        = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO7__TRIG2          = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO7__PWM9           = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO7__URT1_RXD       = ((GPIO7 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO8 */
    GPIO8__GPIO8          = ((GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO8__URT0_TXD       = ((GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO8__CAN0_TX        = ((GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO8__CLKOUT         = ((GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO8__URT1_TXD       = ((GPIO8 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO9 */
    GPIO9__GPIO9          = ((GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO9__SPI1_SDO       = ((GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO9__SPI1S_SDO      = ((GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO9__PWM3           = ((GPIO9 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO10 */
    GPIO10__GPIO10        = ((GPIO10 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO10__SPI1_SCLK     = ((GPIO10 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO10__SPI1S_SCLK    = ((GPIO10 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO10__PWM4          = ((GPIO10 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO11 */
    GPIO11__GPIO11        = ((GPIO11 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO11__SPI1_SDI      = ((GPIO11 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO11__SPI1S_SDI     = ((GPIO11 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO11__PWM5          = ((GPIO11 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO12 */
    GPIO12__GPIO12        = ((GPIO12 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO12__TW0_SCL       = ((GPIO12 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO12__I3C_MS_SCL    = ((GPIO12 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO12__PWM6          = ((GPIO12 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO13 */
    GPIO13__GPIO13        = ((GPIO13 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO13__TW0_SDA       = ((GPIO13 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO13__I3C_MS_SDA    = ((GPIO13 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO13__CLKOUT        = ((GPIO13 << PINMUX_FUNCTION_SHIFT) | 0x03),

    /* GPIO14 */
    GPIO14__GPIO14        = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO14__TW1_SCL       = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO14__URT0_CTSn     = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO14__PWM10         = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO14__CAN0_RX       = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO14__URT1_CTSn     = ((GPIO14 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO15 */
    GPIO15__GPIO15        = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO15__TW1_SDA       = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO15__URT0_RTSn     = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO15__PWM11         = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO15__CAN0_TX       = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO15__URT1_RTSn     = ((GPIO15 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO16 */
    GPIO16__GPIO16        = ((GPIO16 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO16__URT1_RXD      = ((GPIO16 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO16__CAN0_RX       = ((GPIO16 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO16__PWM7          = ((GPIO16 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO16__URT0_RXD      = ((GPIO16 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO17 */
    GPIO17__GPIO17        = ((GPIO17 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO17__URT1_TXD      = ((GPIO17 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO17__CAN0_TX       = ((GPIO17 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO17__PWM8          = ((GPIO17 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO17__URT0_TXD      = ((GPIO17 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO18 */
    GPIO18__GPIO18       = ((GPIO18 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO18__XSPI_CS0n     = ((GPIO18 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO19 */
    GPIO19__GPIO19        = ((GPIO19 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO19__XSPI_DATA0    = ((GPIO19 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO20 */
    GPIO20__GPIO20        = ((GPIO20 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO20__XSPI_DATA1    = ((GPIO20 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO21 */
    GPIO21__GPIO21        = ((GPIO21 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO21__XSPI_DATA2    = ((GPIO21 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO22 */
    GPIO22__GPIO22        = ((GPIO22 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO22__XSPI_DATA3    = ((GPIO22 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO23 */
    GPIO23__GPIO23        = ((GPIO23 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO23__XSPI_CLK      = ((GPIO23 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO24 */
    GPIO24__GPIO24        = ((GPIO24 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO24__XSPI_CLKn     = ((GPIO24 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO25 */
    GPIO25__GPIO25        = ((GPIO25 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO25__XSPI_DQS      = ((GPIO25 << PINMUX_FUNCTION_SHIFT) | 0x01),

    /* GPIO26 */
    GPIO26__GPIO26        = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO26__XSPI_CS1n     = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO26__URT2_TXD      = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO26__URT3_RTSn     = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO26__URT3_DE       = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO26__CLKOUT        = ((GPIO26 << PINMUX_FUNCTION_SHIFT) | 0x07),

    /* GPIO27 */
    GPIO27__GPIO27        = ((GPIO27 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO27__XSPI_DATA4    = ((GPIO27 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO27__URT2_RXD      = ((GPIO27 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO27__URT3_CTSn     = ((GPIO27 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO27__URT3_REn      = ((GPIO27 << PINMUX_FUNCTION_SHIFT) | 0x05),

    /* GPIO28 */
    GPIO28__GPIO28        = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO28__XSPI_DATA5    = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO28__URT3_TXD      = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO28__URT2_RTSn     = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO28__URT0_RTSn     = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO28__URT1_RTSn     = ((GPIO28 << PINMUX_FUNCTION_SHIFT) | 0x07),

    /* GPIO29 */
    GPIO29__GPIO29        = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO29__XSPI_DATA6    = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO29__URT3_RXD      = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO29__URT2_CTSn     = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO29__URT0_CTSn     = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO29__URT1_CTSn     = ((GPIO29 << PINMUX_FUNCTION_SHIFT) | 0x07),

    /* GPIO30 */
    GPIO30__GPIO30        = ((GPIO30 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO30__XSPI_DATA7    = ((GPIO30 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO30__CLKOUT        = ((GPIO30 << PINMUX_FUNCTION_SHIFT) | 0x07),

    /* GPIO31 */
    GPIO31__GPIO31        = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO31__PWM0          = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO31__URT1_RXD      = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO31__PDM_DI0       = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO31__URT0_RXD      = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO31__CAN1_RX       = ((GPIO31 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO32 */
    GPIO32__GPIO32        = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO32__PWM1          = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO32__URT1_TXD      = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO32__PDM_CLKIO     = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO32__URT0_TXD      = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x05),
    GPIO32__CAN1_TX       = ((GPIO32 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO33 */
    GPIO33__GPIO33        = ((GPIO33 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO33__PWM2          = ((GPIO33 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO33__URT2_TXD      = ((GPIO33 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO33__URT3_RTSn     = ((GPIO33 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO33__URT3_DE       = ((GPIO33 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO34 */
    GPIO34__GPIO34        = ((GPIO34 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO34__PWM3          = ((GPIO34 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO34__URT2_RXD      = ((GPIO34 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO34__URT3_CTSn     = ((GPIO34 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO34__URT3_REn      = ((GPIO34 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO35 */
    GPIO35__GPIO35        = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO35__PWM4          = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO35__URT1_RTSn     = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO35__URT3_TXD      = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO35__URT2_RTSn     = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO35__URT0_RTSn     = ((GPIO35 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO36 */
    GPIO36__GPIO36        = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO36__PWM5          = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO36__URT1_CTSn     = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x02),
    GPIO36__URT3_RXD      = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO36__URT2_CTSn     = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x04),
    GPIO36__URT0_CTSn     = ((GPIO36 << PINMUX_FUNCTION_SHIFT) | 0x06),

    /* GPIO37 */
    GPIO37__GPIO37        = ((GPIO37 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO37__PWM6          = ((GPIO37 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO37__TW0_SCL       = ((GPIO37 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO37__PDM_CLKIO     = ((GPIO37 << PINMUX_FUNCTION_SHIFT) | 0x05),

    /* GPIO38 */
    GPIO38__GPIO38        = ((GPIO38 << PINMUX_FUNCTION_SHIFT) | 0x00),
    GPIO38__PWM7          = ((GPIO38 << PINMUX_FUNCTION_SHIFT) | 0x01),
    GPIO38__TW0_SDA       = ((GPIO38 << PINMUX_FUNCTION_SHIFT) | 0x03),
    GPIO38__PDM_DI0       = ((GPIO38 << PINMUX_FUNCTION_SHIFT) | 0x05),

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
*                  Function Name: asoc_chip_ctrl_store
******************************************************************************
*
* Store current SoC register values used for power control.
*
*******************************************************************************/
void asoc_chip_ctrl_store(void);

/*******************************************************************************
*                  Function Name: asoc_chip_ctrl_poweron
******************************************************************************
*
* Restore SoC power-control registers from saved values.
*
*******************************************************************************/
void asoc_chip_ctrl_poweron(void);

/*******************************************************************************
*                  Function Name: asoc_chip_ctrl_poweroff
******************************************************************************
*
* Apply SoC power-off register configuration.
*
*******************************************************************************/
void asoc_chip_ctrl_poweroff(void);

/*******************************************************************************
*                  Function Name: pinmux_soc_get_pin_index
******************************************************************************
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
******************************************************************************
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
******************************************************************************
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
******************************************************************************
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
*                  Function Name: pinmux_set_swire_pin
****************************************************************************//**
*
* Stub API for SWIRE pin configuration on platforms without SWIRE support.
*
* This function is provided for interface compatibility. On SL2610, SWIRE
* pads are not supported; therefore, this API does not perform any pin
* configuration and returns an error when invoked.
*
* \param pin
* SWIRE pad identifier (unused on SL2610).
*
* \param function
* Requested pin function (unused on SL2610).
*
* \return uint32_t
* Always returns a non-zero error code indicating SWIRE is not supported.
*
*******************************************************************************/
uint32_t pinmux_set_swire_pin(pinmux_pin_name_en pin, pinmux_functions_en function);

/** \} group_pinmux_platform_function */

/** \} group_soc_specific */

/*******************************************************************************/

#if CONFIG_MODULE_EMMC_ENABLED

/**********************************************************************************
 *                                   EMMC Section
**********************************************************************************/

/** \brief eMMC controller instance enumeration. */
typedef enum
{
    EMMC_INSTANCE_0 = 0,   /**< Controller instance 0 */
    /* Add more instances as needed: EMMC_INSTANCE_1, ... */
    EMMC_COUNT
} emmc_instance_en;

#define SOC_EMMC_LIST                                                   \
     EMMC_CTX(0, SOCREG_REGION(MEMMAP_EMMC_REG_BASE_ADDRESS), SOC2MCU_EMMC_IRQn)

/**
 * \brief  Macro for EMMC block length
 *
 */
#define EMMC_BLOCK_SIZE                512

/*******************************************************************************
*                               Function Prototypes
*******************************************************************************/

/*******************************************************************************
*                   Function Name: emmc_soc_init
******************************************************************************
* Initialise and reset eMMC peripherals at the SOC level.
* This function performs a software reset of the eMMC host controller, and
* enables the necessary clocks for eMMC operation.
* \return void
*******************************************************************************/

void emmc_soc_init();

#endif

#if CONFIG_MODULE_UART_ENABLED

/**********************************************************************************
 *                                    UART Section
**********************************************************************************/
/*******************************************************************************
*                               Macro Definitions
*******************************************************************************/

#define REGISTERS_VERSION_NUM                       3P4

/**
 * @brief   UART FIFO sizes
 */
#define UART0_FIFO_SIZE                          64          /* FIFO size in bytes */
#define UART1_FIFO_SIZE                          64          /* FIFO size in bytes */
#define UART2_FIFO_SIZE                          64         /* FIFO size in bytes */
#define UART3_FIFO_SIZE                          64         /* FIFO size in bytes */

#define UART_MAX_BAUD_RATE                       6250000     /* max baud rate - 6.25M */

#define SOC_UART_LIST                                                   \
    UART_CTX(UART0,  UART0_BASE_ADDRESS, CLK_SER_UART0, PERIF_UART0_IRQn,  UART0_FIFO_SIZE) \
    UART_CTX(UART1,  UART1_BASE_ADDRESS, CLK_SER_UART1, PERIF_UART1_IRQn,  UART1_FIFO_SIZE) \
    UART_CTX(UART2,  UART2_BASE_ADDRESS, CLK_SER_UART2, PERIF_UART2_IRQn,  UART2_FIFO_SIZE) \
    UART_CTX(UART3,  UART3_BASE_ADDRESS, CLK_SER_UART3, PERIF_UART3_IRQn,  UART3_FIFO_SIZE) \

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
    UART2     = 2,                    /* UART2 instance */
    UART3     = 3,                    /* UART3 instance */
    UART_COUNT
} uart_instance_en;

/*******************************************************************************
*                               Function prototypes
*******************************************************************************/

/*******************************************************************************
* Function Name: uart_soc_init
******************************************************************************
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
******************************************************************************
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

#endif /* CONFIG_MODULE_UART_ENABLED */

/******************************************************************************/
#if CONFIG_MODULE_SPI_ENABLED
/**********************************************************************************
 *                                    SPI Section
**********************************************************************************/
/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * @brief   SPI instances
 */
typedef enum
{
    SPI_C = 0,
    SPI_P,
    SPI_INSTANCE_COUNT
} spi_instance_en;

typedef enum
{
    CONTROLLER = 1,
    PERIPHERAL = 0
} spi_mode_en;

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/

#define SPI_C_S_BASE_ADDRESS                     MEMMAP_MCU_SPI_S_BASE_ADDRESS
#define SPI_C_S_END_ADDRESS                      MEMMAP_MCU_SPI_S_END_ADDRESS

#define SPI_C_NS_BASE_ADDRESS                    MEMMAP_MCU_SPI_NS_BASE_ADDRESS
#define SPI_C_NS_END_ADDRESS                     MEMMAP_MCU_SPI_NS_END_ADDRESS

#define SPI_C_BASE_ADDRESS                       SPI_C_NS_BASE_ADDRESS
#define SPI_C_END_ADDRESS                        SPI_C_NS_END_ADDRESS

#define SPI_P_S_BASE_ADDRESS                     MEMMAP_MCU_SPI_S_S_BASE_ADDRESS
#define SPI_P_S_END_ADDRESS                      MEMMAP_MCU_SPI_S_S_END_ADDRESS

#define SPI_P_NS_BASE_ADDRESS                    MEMMAP_MCU_SPI_S_NS_BASE_ADDRESS
#define SPI_P_NS_END_ADDRESS                     MEMMAP_MCU_SPI_S_NS_END_ADDRESS

#define SPI_P_BASE_ADDRESS                       SPI_P_NS_BASE_ADDRESS
#define SPI_P_END_ADDRESS                        SPI_P_NS_END_ADDRESS

#define SPI_FIFO_SIZE                            8

#define SOC_SPI_LIST                                                                   \
    SPI_CTX(SPI_C, SPI_C_BASE_ADDRESS, CONTROLLER, PERIF_SPI_M_IRQn, SPI_FIFO_SIZE,   \
            CLK_CFG_SPIM)                                                             \
    SPI_CTX(SPI_P, SPI_P_BASE_ADDRESS, PERIPHERAL, PERIF_SPI_S_IRQn, SPI_FIFO_SIZE,   \
            CLK_CFG_SPIS)                                                             \

/*******************************************************************************
*                              Function prototypes
*******************************************************************************/

void spi_soc_init(spi_instance_en id);
void spi_soc_deinit(spi_instance_en id);

#endif /* CONFIG_MODULE_SPI_ENABLED */

/******************************************************************************/
#if CONFIG_MODULE_TIMER_ENABLED
/**********************************************************************************
 *                                    Timer Section
**********************************************************************************/
/* TIMER HW DEVICE INFO */
#define TIMER_HW_MAX_SYS_TIMERS       (5)
#define TIMER_HW_MAX_CMSDK_TIMERS     (1)
#define TIMER_HW_MAX_TIMERS           (TIMER_HW_MAX_SYS_TIMERS+TIMER_HW_MAX_CMSDK_TIMERS)

#define SET_SYS_COUNTER_HW()          {.base_addr=HW_DEVICE_BASE(SYSCOUNT_CTRL), .device_size=HW_DEVICE_SIZE(SYSCOUNT_CTRL)}
#define SET_SYS_TIMER_0_HW()          {.base_addr=HW_DEVICE_BASE(TIMER0), .clk_id = CPU_CNT_CLK, .irq_num=TIMER0_IRQn }
#define SET_SYS_TIMER_1_HW()          {.base_addr=HW_DEVICE_BASE(TIMER1), .clk_id = CPU_CNT_CLK, .irq_num=TIMER1_IRQn }
#define SET_SYS_TIMER_2_HW()          {.base_addr=HW_DEVICE_BASE(TIMER2), .clk_id = CPU_CNT_CLK, .irq_num=TIMER2_IRQn }
#define SET_SYS_TIMER_3_HW()          {.base_addr=HW_DEVICE_BASE(TIMER3), .clk_id = CPU_CNT_CLK, .irq_num=TIMER3_IRQn }
#define SET_SYS_TIMER_4_HW()          {.base_addr=HW_DEVICE_BASE(TIMER4), .clk_id = CPU_CNT_CLK, .irq_num=TIMER4_IRQn }
#define SET_SYS_TIMER_HW()            { SET_SYS_TIMER_0_HW(), SET_SYS_TIMER_1_HW(), SET_SYS_TIMER_2_HW(),SET_SYS_TIMER_3_HW(), SET_SYS_TIMER_4_HW()}

#define SET_AON_TIMER_0_HW()       {.base_addr=HW_DEVICE_BASE(TIMER_SLOWCLK), .clk_id = CLK_CFG_LFRCOSC, .irq_num=SLOWCLK_TIMER_IRQn }

#define SET_SLOWCLK_TIMER_HW()      {SET_AON_TIMER_0_HW()}

#define TIMER_SLOWCLK_BASE_ADDRESS     HW_DEVICE_BASE(TIMER_SLOWCLK)

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/*******************************************************************************
* Function Name: wic_interrupt_init
********************************************************************************
*
* Initializes the slow clock timer as a wakeup source in the Power Control and
* Sleep Manager (PCSM) by configuring the wake mask register.
* \return void
*******************************************************************************/
void wic_interrupt_init(void);

/**
 * @brief       Timer ISR handler
 * @param[in]   timer_id - timer identification value
 */
void timer_isr_handler(uint32_t timer_id);

/**
 * @brief       Initializes the slow clock timer as a wakeup source in the Power
 *              Control and Sleep Manager (PCSM) by configuring the wake mask
 *              register.
 * @param[in]   None
 */
void wic_interrupt_init(void);

#endif  /*  CONFIG_MODULE_TIMER_ENABLED */

#if CONFIG_MODULE_WATCHDOG_ENABLED
/**********************************************************************************
 *                                    Watchdog Section
**********************************************************************************/
#define WDG_MAX_INSTANCES             (4)
#define SET_WATCHDOG_0_HW()                                      \
    {                                                            \
        .base_addr   = HW_DEVICE_BASE(WD0_CTRL),                 \
        .device_size = HW_DEVICE_SIZE(WD0_CTRL),                 \
        .clk_id      = CPU_CNT_CLK,                              \
        .irq_num     = WATCHDOG0_IRQn,                           \
        .reset_irq_num = WATCHDOG0_RST_IRQn,                     \
        .wdg_type    = SYS_WDT,                                  \
        .hw_event    = wdg_driver_event                          \
    }

#define SET_WATCHDOG_1_HW()                                      \
    {                                                            \
        .base_addr   = HW_DEVICE_BASE(WD1_CTRL),                 \
        .device_size = HW_DEVICE_SIZE(WD1_CTRL),                 \
        .clk_id      = CPU_CNT_CLK,                              \
        .irq_num     = WATCHDOG1_IRQn,                           \
        .reset_irq_num = WATCHDOG1_RST_IRQn,                     \
        .wdg_type    = SYS_WDT,                                  \
        .hw_event    = wdg_driver_event                          \
    }

#define SET_WATCHDOG_2_HW()                                      \
    {                                                            \
        .base_addr   = HW_DEVICE_BASE(WD2_CTRL),                 \
        .device_size = HW_DEVICE_SIZE(WD2_CTRL),                 \
        .clk_id      = CPU_CNT_CLK,                              \
        .irq_num     = WATCHDOG2_IRQn,                           \
        .reset_irq_num = WATCHDOG2_RST_IRQn,                     \
        .wdg_type    = SYS_WDT,                                  \
        .hw_event    = wdg_driver_event                          \
    }

#define SET_WATCHDOG_3_HW()                                      \
    {                                                            \
        .base_addr   = HW_DEVICE_BASE(WD_SLOWCLK),              \
        .device_size = HW_DEVICE_SIZE(WD_SLOWCLK),              \
        .clk_id      = CLK_CFG_LFRCOSC,                         \
        .irq_num     = WATCHDOG_SLWCLK_IRQn,                    \
        .reset_irq_num = WATCHDOG_SLWCLK_RST_IRQn,              \
        .wdg_type    = CMSDK_WDT,                               \
        .hw_event    = wdg_driver_event                         \
    }

#define SET_WATCHDOG_HW()             { SET_WATCHDOG_0_HW(), SET_WATCHDOG_1_HW(), SET_WATCHDOG_2_HW(), SET_WATCHDOG_3_HW() }
#define WDG_SLOWCLK_INSTANCE          (3)

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

void watchdog_isr_handler(int32_t watchdog_id, uint32_t sp);

#endif  /*  CONFIG_MODULE_WATCHDOG_ENABLED */

/*******************************************************************************
* Function Name: soc_trigger_reset
****************************************************************************//**
*
* \brief Trigger a SoC reset via the secure global reset trigger register.
*
* \details Writes the reset-trigger bit in secure global configuration to request
* a software-initiated SoC reset.
*
* \return void
*
*******************************************************************************/
void soc_trigger_reset(void);

/*******************************************************************************
* Function Name: soc_get_reset_cause
****************************************************************************//**
*
* \brief Read SoC reset-cause status register.
*
* \details Returns the raw secure chip reset-cause status value so callers can
* inspect reset-flow decisions based on SoC reset reason bits.
*
* \return uint32_t
* Raw reset-cause status register value.
*
*******************************************************************************/
uint32_t soc_get_reset_cause(void);

/*******************************************************************************
* Function Name: soc_is_sw_reset_cause
****************************************************************************//**
*
* \brief Check whether reset-cause indicates software reset.
*
* \param[in] rst_cause
* Raw reset-cause value from soc_get_reset_cause().
*
* \return bool
* true if software-reset status is indicated, false otherwise.
*
*******************************************************************************/
bool soc_is_sw_reset_cause(uint32_t rst_cause);

/******************************************************************************/
#if CONFIG_MODULE_I2C_ENABLED
/******************************************************************************
 *                                    I2C Section
*******************************************************************************/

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
    I2C_INSTANCE_COUNT
} i2c_instance_en;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/

/* Controller 0 */
#define I2C0_S_BASE_ADDRESS                      MEMMAP_MCU_I2C0_S_BASE_ADDRESS
#define I2C0_S_END_ADDRESS                       MEMMAP_MCU_I2C0_S_END_ADDRESS

#define I2C0_NS_BASE_ADDRESS                     MEMMAP_MCU_I2C0_NS_BASE_ADDRESS
#define I2C0_NS_END_ADDRESS                      MEMMAP_MCU_I2C0_NS_END_ADDRESS

#define I2C0_BASE_ADDRESS                        I2C0_NS_BASE_ADDRESS
#define I2C0_END_ADDRESS                         I2C0_NS_END_ADDRESS

/* Controller 1 */
#define I2C1_S_BASE_ADDRESS                      MEMMAP_MCU_I2C1_S_BASE_ADDRESS
#define I2C1_S_END_ADDRESS                       MEMMAP_MCU_I2C1_S_END_ADDRESS

#define I2C1_NS_BASE_ADDRESS                     MEMMAP_MCU_I2C1_NS_BASE_ADDRESS
#define I2C1_NS_END_ADDRESS                      MEMMAP_MCU_I2C1_NS_END_ADDRESS

#define I2C1_BASE_ADDRESS                        I2C1_NS_BASE_ADDRESS
#define I2C1_END_ADDRESS                         I2C1_NS_END_ADDRESS

/**
 *  I2C FIFO sizes
 */
#define I2CM_TX_FIFO_LEN			32			/* I2C0/1 Tx FIFO size in bytes */
#define I2CM_RX_FIFO_LEN			32			/* I2C0/1 Rx FIFO size in bytes */

#define SOC_I2C_LIST                                                   \
    I2C_CTX(I2C0,  I2C0_BASE_ADDRESS, PERIF_I2C0_IRQn, I2CM_TX_FIFO_LEN,  I2CM_RX_FIFO_LEN, CLK_SER_I2C0, I2C_SUPPORTED_MODE_CONTROLLER | I2C_SUPPORTED_MODE_TARGET)     \
    I2C_CTX(I2C1,  I2C1_BASE_ADDRESS, PERIF_I2C1_IRQn, I2CM_TX_FIFO_LEN,  I2CM_RX_FIFO_LEN, CLK_SER_I2C1, I2C_SUPPORTED_MODE_CONTROLLER | I2C_SUPPORTED_MODE_TARGET)     \

/*******************************************************************************
 *                              Function definitions
 *******************************************************************************/


/*******************************************************************************
* Function Name: i2c_soc_init
******************************************************************************
*
* Initializes the I2C hardware clocks and performs a software reset for the
* specified I2C instance. This function enables the configuration and core
* clocks necessary for I2C operation.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1).
*
* \return void
*
*******************************************************************************/

void i2c_soc_init(i2c_instance_en id);

/*******************************************************************************
* Function Name: i2c_soc_deinit
******************************************************************************
*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1).
*
* \return void
*
*******************************************************************************/

void i2c_soc_deinit(i2c_instance_en id);

#endif /* CONFIG_MODULE_I2C_ENABLED */

/******************************************************************************/
#if CONFIG_MODULE_ADC_ENABLED
/******************************************************************************
 *                                  ADC Section
 ******************************************************************************/

/*******************************************************************************
 *                             Enumerated Types
 ******************************************************************************/

/**
 * \brief SAR ADC instance identifiers.
 */
typedef enum {
    ADC_INSTANCE_0   = 0,
    ADC_INSTANCE_COUNT
} adc_instance_en;

/*******************************************************************************
 *                              Macro Definitions
 ******************************************************************************/

/** \brief SAR ADC non-secure base address. */
#define ADC0_NS_BASE_ADDRESS             MEMMAP_MCU_ADC_NS_BASE_ADDRESS

/** \brief SAR ADC secure base address. */
#define ADC0_S_BASE_ADDRESS              MEMMAP_MCU_ADC_S_BASE_ADDRESS

/** \brief Default SAR ADC base address (non-secure). */
#define ADC0_BASE_ADDRESS                ADC0_NS_BASE_ADDRESS

/**
 * \brief SOC-level ADC instance list.
 *
 * Expands via ADC_CTX(ID, BASE, IRQn, CLK) to define driver context and
 * instance map entries in drivers/adc/adc.c.
 *
 * \note PERIF_ADC_IRQn is defined in cm52_device.h. Verify the IRQ number
 *       from the SL2610 TRM before production use.
 */
#define SOC_ADC_LIST \
    ADC_CTX(ADC_INSTANCE_0, ADC0_BASE_ADDRESS, PERIF_ADC_IRQn, CLK_CORE_ADC)

/*******************************************************************************
 *                             Function Declarations
 ******************************************************************************/

/*******************************************************************************
* Function Name: adc_soc_init
*******************************************************************************
*
* Enables the SAR ADC configuration clock and performs any SoC-level
* initialization required before the ADC driver can access registers.
*
* \param id  ADC instance identifier.
*
* \return void
*
*******************************************************************************/
void adc_soc_init(adc_instance_en id);

/*******************************************************************************
* Function Name: adc_soc_deinit
*******************************************************************************
*
* Disables the SAR ADC configuration clock and releases SoC-level resources.
*
* \param id  ADC instance identifier.
*
* \return void
*
*******************************************************************************/
void adc_soc_deinit(adc_instance_en id);

#endif /* CONFIG_MODULE_ADC_ENABLED */

#if CONFIG_MODULE_NAND_RANDOMIZER_ENABLED

#define NAND_RAND_CTX {.enabled = 1, .randomizer_init = nand_randomizer_init, .randomize_page = nand_randomizer_randomize_page}

#endif
/******************************************************************************/
#if CONFIG_MODULE_XSPI_FLASH_ENABLED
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
    XSPI_INSTANCE_1,
    XSPI_INSTANCE_COUNT
} xspi_instance_en;

#define XSPIC_INPUT_CLK_PLL_OFF         12500000
#define XSPIC_INIT_PLL_OFF_CLK_FREQ     25000000        //25MHz
#define XSPIC_INIT_PLL_ON_CLK_FREQ      50000000        //50MHz
#define XSPI_NAND_PLL_FREQ_DEFAULT      100000000      //100MHz
#define XSPI_RUNTIME_CLK_ID             CLK_SER_XSPI
#define MAGIC_OPCODE_ID                 0x30414C54
#define XSPI_RESET_BITS             (GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1__XSPI_STICKY_ARSTN_MASK | \
                                     GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1__XSPI_STICKY_PRSTN_MASK | \
                                     GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1__XSPI_STICKY_SRSTN_MASK)


/*******************************************************************************
* Function Name: xspi_soc_init
****************************************************************************//**
* Initializes the XSPI hardware clocks and performs a software reset for the
* specified XSPI instance. This function enables the configuration and core
* clocks necessary for XSPI operation.
* \param id
* XSPI instance identifier (e.g., XSPI0).
* \return void
*   *****************************************************************************/
int32_t xspi_soc_init();

/*******************************************************************************
* Function Name: soc_memcpy
****************************************************************************//**
*
* Copy `size` bytes from `data` to the mapped memory region at `mem_base`
* using the SoC-specific access method required by the platform.
*
* \param mem_base  Base address of the mapped memory region.
* \param data      Source buffer to copy from.
* \param size      Number of bytes to copy.
*
*******************************************************************************/
void soc_memcpy(uint32_t mem_base, const void *data, uint32_t size);

#ifndef NAND_RAND_CTX
#define NAND_RAND_CTX {.enabled = 0, .randomizer_init = NULL, .randomize_page = NULL}
#endif

#define SOC_XSPI_LIST                                             \
    XSPI_CTX(0, XSPI_CTRL_BASE_ADDRESS, XSPI_PHY_BASE_ADDRESS, GLOBAL_BASE_ADDRESS, XSPI_XIP_BASE_ADDRESS, PERIF_XSPI_IRQn, 16, 16, 0)

#define SOC_FLASH_LIST                                             \
    FLASH_CTX(0, IO1, SDR, BYTE_3, SPI_NOR, DIRECT, NAND_RAND_CTX)     /* FLASH_GENERIC_SDR_SPI */

#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

#if CONFIG_MODULE_GPIO_ENABLED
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
    GPIO_PORT2   = 2,
    GPIO_PORT3   = 3,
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

#define GPIO_MAX_HW_PINS                           40   /* Maximum number of available GPIO pins */

#define REGISTERS_VERSION_NUM                      3P4
/* GPIO Port 0 Information */
#define GPIO_PORT0_BASE_S                          MEMMAP_MCU_GPIO0_S_BASE_ADDRESS
#define GPIO_PORT0_BASE_NS                         MEMMAP_MCU_GPIO0_NS_BASE_ADDRESS
#define GPIO_PORT0_PIN_MASK                        0xFFFF  /* GPIO0 - GPIO15 */

/* GPIO Port 1 Information */
#define GPIO_PORT1_BASE_S                          MEMMAP_MCU_GPIO1_S_BASE_ADDRESS
#define GPIO_PORT1_BASE_NS                         MEMMAP_MCU_GPIO1_NS_BASE_ADDRESS
#define GPIO_PORT1_PIN_MASK                        0xFF  /* GPIO16 - GPIO23 */

/* GPIO LP Port Information */
#define GPIO_PORT2_BASE_S                          MEMMAP_MCU_GPIO2_S_BASE_ADDRESS
#define GPIO_PORT2_BASE_NS                         MEMMAP_MCU_GPIO2_NS_BASE_ADDRESS
#define GPIO_PORT2_PIN_MASK                        0xFF /* GPIO24 - GPIO31 */

/* GPIO LP Port Information */
#define GPIO_PORT3_BASE_S                          MEMMAP_MCU_GPIO3_S_BASE_ADDRESS
#define GPIO_PORT3_BASE_NS                         MEMMAP_MCU_GPIO3_NS_BASE_ADDRESS
#define GPIO_PORT3_PIN_MASK                        0xFF /* GPIO32 - GPIO39 */


#define SOC_GPIO_LIST                                                       \
    GPIO_CTX(GPIO_PORT0,  GPIO_PORT0_BASE_NS, GPIO_PORT0_PIN_MASK)           \
    GPIO_CTX(GPIO_PORT1,  GPIO_PORT1_BASE_NS, GPIO_PORT1_PIN_MASK)           \
    GPIO_CTX(GPIO_PORT2,  GPIO_PORT2_BASE_NS, GPIO_PORT2_PIN_MASK)           \
    GPIO_CTX(GPIO_PORT3,  GPIO_PORT3_BASE_NS, GPIO_PORT3_PIN_MASK)           \

/* Mapping base address with instance id */
#define GPIO_BASE_ADDR_FROM_ID(id)                \
    ((id) == GPIO_PORT0 ? GPIO_PORT0_BASE_NS :     \
    (id) == GPIO_PORT1 ? GPIO_PORT1_BASE_NS :      \
    (id) == GPIO_PORT2 ? GPIO_PORT2_BASE_NS :      \
    (id) == GPIO_PORT3 ? GPIO_PORT3_BASE_NS :      \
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

/* GPIO_PORT1 */
#define GPIO_16  0x1
#define GPIO_17  0x2
#define GPIO_18  0x4
#define GPIO_19  0x8
#define GPIO_20  0x10
#define GPIO_21  0x20
#define GPIO_22  0x40
#define GPIO_23  0x80

/* GPIO_PORT2 */
#define GPIO_24  0x1
#define GPIO_25  0x2
#define GPIO_26  0x4
#define GPIO_27  0x8
#define GPIO_28  0x10
#define GPIO_29  0x20
#define GPIO_30  0x40
#define GPIO_31  0x80

/* GPIO_PORT3 */
#define GPIO_32  0x1
#define GPIO_33  0x2
#define GPIO_34  0x4
#define GPIO_35  0x8
#define GPIO_36  0x10
#define GPIO_37  0x20
#define GPIO_38  0x40
#define GPIO_39  0x80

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

#endif /* CONFIG_MODULE_GPIO_ENABLED */

/******************************************************************************/
#if CONFIG_MODULE_DMA_ENABLED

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
    DMA_TRIG_I2CS_RX            =  4,
    DMA_TRIG_I2CS_TX            =  5,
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

#define DMA0_S_BASE_ADDRESS                         MEMMAP_MCU_SDMA_S_BASE_ADDRESS
#define DMA0_S_END_ADDRESS                          MEMMAP_MCU_SDMA_S_END_ADDRESS

#define DMA0_NS_BASE_ADDRESS                        MEMMAP_MCU_SDMA_NS_BASE_ADDRESS
#define DMA0_NS_END_ADDRESS                         MEMMAP_MCU_SDMA_NS_END_ADDRESS

#define DMA0_BASE_ADDRESS                           DMA0_S_BASE_ADDRESS
#define DMA0_END_ADDRESS                            DMA0_S_END_ADDRESS
#define DMA1_S_BASE_ADDRESS                         MEMMAP_MCU_PDMA_S_BASE_ADDRESS
#define DMA1_S_END_ADDRESS                          MEMMAP_MCU_PDMA_S_END_ADDRESS
#define DMA1_NS_BASE_ADDRESS                        MEMMAP_MCU_PDMA_NS_BASE_ADDRESS
#define DMA1_NS_END_ADDRESS                         MEMMAP_MCU_PDMA_NS_END_ADDRESS
#define DMA1_BASE_ADDRESS                           DMA1_S_BASE_ADDRESS
#define DMA1_END_ADDRESS                            DMA1_S_END_ADDRESS

#define DMA0_NUM_CHANNELS                           8
#define DMA1_NUM_CHANNELS                           32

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
    DMA0_CHANNEL0_IRQn, DMA0_CHANNEL1_IRQn
};

static const uint32_t DMA1_IRQ_LIST[] = {
    DMA1_CHANNEL0_IRQn,  DMA1_CHANNEL1_IRQn,  DMA1_CHANNEL2_IRQn,
    DMA1_CHANNEL3_IRQn,  DMA1_CHANNEL4_IRQn,  DMA1_CHANNEL5_IRQn,
    DMA1_CHANNEL6_IRQn,  DMA1_CHANNEL7_IRQn,  DMA1_CHANNEL8_IRQn,
    DMA1_CHANNEL9_IRQn,  DMA1_CHANNEL10_IRQn, DMA1_CHANNEL11_IRQn,
    DMA1_CHANNEL12_IRQn, DMA1_CHANNEL13_IRQn, DMA1_CHANNEL14_IRQn,
    DMA1_CHANNEL15_IRQn, DMA1_CHANNEL16_IRQn, DMA1_CHANNEL17_IRQn,
    DMA1_CHANNEL18_IRQn, DMA1_CHANNEL19_IRQn, DMA1_CHANNEL20_IRQn,
    DMA1_CHANNEL21_IRQn, DMA1_CHANNEL22_IRQn, DMA1_CHANNEL23_IRQn,
    DMA1_CHANNEL24_IRQn, DMA1_CHANNEL25_IRQn, DMA1_CHANNEL26_IRQn,
    DMA1_CHANNEL27_IRQn, DMA1_CHANNEL28_IRQn, DMA1_CHANNEL29_IRQn,
    DMA1_CHANNEL30_IRQn, DMA1_CHANNEL31_IRQn,
};

#define SOC_DMA_LIST                                            \
    DMA_CTX(DMA_0, DMA0_S_BASE_ADDRESS, DMA0_NS_BASE_ADDRESS,   \
            DMA0_NUM_CHANNELS, DMA0_IRQ_LIST, DMA_250)          \
    DMA_CTX(DMA_1, DMA1_S_BASE_ADDRESS, DMA1_NS_BASE_ADDRESS,   \
            DMA1_NUM_CHANNELS, DMA1_IRQ_LIST, DMA_250)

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

#endif /* CONFIG_MODULE_DMA_ENABLED */

/******************************************************************************/

#if CONFIG_MODULE_IPC_V2_ENABLED

/****************************************************************************************
 *                                    IPC Section
****************************************************************************************/

/**
 * \brief   IPC mailbox identifiers
 */
 typedef enum {
    SOC_IPC_MBX0 = 0,
    SOC_IPC_MBX1 = 1,
    SOC_IPC_MBX2 = 2,
    SOC_IPC_MBX3 = 3,
    SOC_IPC_MBX_MAX
} ipc_mailbox_en;

#define IPC_MAX_LOCK_BITS                           32 /* 32 bits width */
#define IPC0_BASE_ADDRESS                          SOCREG_REGION(MEMMAP_IPC_REG_BASE_ADDRESS)
/**
 * \brief   IPC instances
 */
typedef enum {
    IPC0 = 0,
    IPC_INSTANCE_COUNT
} ipc_instance_en;

#define SOC_IPC_LIST \
    IPC_CTX(0, IPC0_BASE_ADDRESS, PERIF_IPC_IRQ_LOCK, SOC_IPC_MBX_MAX, PERIF_IPC_IRQ_MB0, PERIF_IPC_IRQ_MB1, PERIF_IPC_IRQ_MB2, PERIF_IPC_IRQ_MB3)

/* SoC-specific indexed accessors for IPC mailboxes.
* These map a mailbox index to the appropriate P0 (remote) or P1 (local)
* mailbox register for this SoC. This isolates any MBX0..MBXn specifics
* from the generic IPC driver.
*/
void     soc_ipc_write_remote_mailbox(IPC_REG_Type *base, uint32_t mbox_idx, uint32_t value);
uint32_t soc_ipc_read_remote_mailbox(IPC_REG_Type *base, uint32_t mbox_idx);
void     soc_ipc_write_local_mailbox (IPC_REG_Type *base, uint32_t mbox_idx, uint32_t value);
uint32_t soc_ipc_read_local_mailbox  (IPC_REG_Type *base, uint32_t mbox_idx);

#endif /* CONFIG_MODULE_IPC_V2_ENABLED */

#if CONFIG_MODULE_SPWM_ENABLED
/**********************************************************************************
 *                              SPWM Section
**********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
/**
 * \addtogroup group_spwm_enumerations
 * \{
 * \brief Enumerations for SPWM driver.
 */

typedef enum{
    SPWM0   = 0,
    SPWM_INSTANCE_COUNT
} spwm_instance_en;

typedef enum {
    SPWM0_PWM0_IRQn = PERIF_PWM0_IRQn,
    SPWM0_PWM1_IRQn = PERIF_PWM1_IRQn,
    SPWM0_PWM2_IRQn = PERIF_PWM2_IRQn,
    SPWM0_PWM3_IRQn = PERIF_PWM3_IRQn,
    SPWM0_PWM4_IRQn = PERIF_PWM4_IRQn,
    SPWM0_PWM5_IRQn = PERIF_PWM5_IRQn,
    SPWM0_PWM6_IRQn = PERIF_PWM6_IRQn,
    SPWM0_PWM7_IRQn = PERIF_PWM7_IRQn,
    SPWM0_PWM8_IRQn = PERIF_PWM8_IRQn,
    SPWM0_PWM9_IRQn = PERIF_PWM9_IRQn,
    SPWM0_PWM10_IRQn = PERIF_PWM10_IRQn,
    SPWM0_PWM11_IRQn = PERIF_PWM11_IRQn,
    SPWM0_PWM12_IRQn = PERIF_PWM12_IRQn,
    SPWM0_PWM13_IRQn = PERIF_PWM13_IRQn,
    SPWM0_PWM14_IRQn = PERIF_PWM14_IRQn
} SPWM0_IRQn_en;


static const uint32_t SPWM0_IRQ_LIST[] = {
    SPWM0_PWM0_IRQn, SPWM0_PWM1_IRQn, SPWM0_PWM2_IRQn, SPWM0_PWM3_IRQn,
    SPWM0_PWM4_IRQn, SPWM0_PWM5_IRQn, SPWM0_PWM6_IRQn, SPWM0_PWM7_IRQn,
    SPWM0_PWM8_IRQn, SPWM0_PWM9_IRQn, SPWM0_PWM10_IRQn, SPWM0_PWM11_IRQn
};

static const uint32_t SPWM0_DESC_IRQ_LIST[] = {
    SPWM0_PWM12_IRQn, SPWM0_PWM13_IRQn, SPWM0_PWM14_IRQn
};

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

/**
 * \addtogroup group_spwm_macro_definitions
 * \{
 * \brief Macro Definitions for SPWM driver
 */

#define REGISTERS_VERSION_NUM            3P4

#define SPWM0_BASE_ADDRESS               MEMMAP_MCU_SPWM_NS_BASE_ADDRESS
#define SPWM0_END_ADDRESS                MEMMAP_MCU_SPWM_NS_END_ADDRESS

#define SOC_SPWM_LIST                     \
        SPWM_CTX(SPWM0, SPWM0_BASE_ADDRESS, SPWM0_IRQ_LIST, SPWM0_DESC_IRQ_LIST, CLK_PER_PWM)

/*******************************************************************************
*                               Function prototypes
*******************************************************************************/

/*******************************************************************************
* Function Name: spwm_soc_init
******************************************************************************
*
* Initializes the SPWM hardware clocks and performs a software reset for the
* specified SPWM instance. This function enables the configuration and core
* clocks necessary for SPWM operation.
*
* \param id
* SPWM instance identifier (e.g., SPWM0).
*
* \return void
*
*******************************************************************************/
void spwm_soc_init(spwm_instance_en id);

/*******************************************************************************
* Function Name: spwm_soc_deinit
******************************************************************************
*
* Deinitializes the specified SPWM instance by disabling the SPWM clocks and
* performing a software reset. This releases the SPWM hardware and reduces
* power consumption.
*
* \param id
* SPWM instance identifier (e.g., SPWM0).
*
* \return void
*
*******************************************************************************/
void spwm_soc_deinit(spwm_instance_en id);

/******************************************************************************/
#endif /* CONFIG_MODULE_SPWM_ENABLED */

#ifdef CONFIG_MODULE_USB_ENABLED

/****************************************************************************************
 *                                    USB Section
 ****************************************************************************************/

/*******************************************************************************
 *                            Macro Definitions
 *******************************************************************************/

#define MEMMAP_USB_PHY_REG_BASE                 0x5010B000 /* USB PHY Secure base address */

/* EP_MAX       : Max number of bi-directional endpoints including EP0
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


#define IRQ_SOC2MCU_usb0            0
#define IRQ_SOC2MCU_usb1            3
#define START_USB0_REG              0xF7B00000
#define START_USB1_REG              0xF7B20000
#define DWC2_REG_BASE0              SOCREG_REGION(START_USB0_REG)
#define DWC2_REG_BASE1              SOCREG_REGION(START_USB1_REG)
#define USB2_FIFO_SIZE              (0x1098*4)
#define USB0_IRQn                   SOC2MCU_USB0_IRQn + IRQ_SOC2MCU_usb0
#define USB1_IRQn                   SOC2MCU_USB0_IRQn + IRQ_SOC2MCU_usb1

#define SOC_USB_REG_BASE    DWC2_REG_BASE0
#define SOC_USB_IRQ_NUM     USB0_IRQn
#define SOC_USB_EP_COUNT    DWC2_EP_MAX
#define SOC_USB_FIFO_SIZE   USB2_FIFO_SIZE
#define USB2_CONFIG_SRAM_POWER0_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_SRAM_PWR_USB2)
#define USB2_CONFIG_SYNC_RESET0_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifReset)
#define USB2_CONFIG_SYNC_RESET0_LSB          (LSb32Gbl_perifReset_usb0SyncReset)
#define USB2_CONFIG_STICKY_RESET0_ADDRESS    SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifStickyResetN)
#define USB2_CONFIG_STICKY_RESET_PHY0_LSB    (LSb32Gbl_perifStickyResetN_usb0PhyRstn)
#define USB2_CONFIG_STICKY_RESET_CORE0_LSB   (LSb32Gbl_perifStickyResetN_usb0CoreRstn)
#define USB2_CONFIG_STICKY_RESET_MAHB0_LSB   (LSb32Gbl_perifStickyResetN_usb0MahbRstn)
#define USB2_CONFIG_CORE_CLOCK0_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable)
#define USB2_CONFIG_CORE_CLOCK0_LSB          (LSb32Gbl_clkEnable_usb0CoreClkEn)
#define USB2_CONFIG_PHY_REF_CLOCK0_LSB       (LSb32Gbl_clkEnable_usb0PhyRefClkEn)
#define USB2_CONFIG_SRAM_POWER0_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_SRAM_PWR_USB2)


/* Instance 1 */
#define USB2_CONFIG_SYNC_RESET1_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifReset)
#define USB2_CONFIG_SYNC_RESET1_LSB          (LSb32Gbl_perifReset_usb1SyncReset)
#define USB2_CONFIG_STICKY_RESET1_ADDRESS    SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_perifStickyResetN)
#define USB2_CONFIG_STICKY_RESET_PHY1_LSB    (LSb32Gbl_perifStickyResetN_usb1PhyRstn)
#define USB2_CONFIG_STICKY_RESET_CORE1_LSB   (LSb32Gbl_perifStickyResetN_usb1CoreRstn)
#define USB2_CONFIG_STICKY_RESET_MAHB1_LSB   (LSb32Gbl_perifStickyResetN_usb1MahbRstn)

#define USB2_CONFIG_CORE_CLOCK1_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable)
#define USB2_CONFIG_CORE_CLOCK1_LSB          (LSb32Gbl_clkEnable_usb1CoreClkEn)
#define USB2_CONFIG_PHY_REF_CLOCK1_LSB       (LSb32Gbl_clkEnable_usb1PhyRefClkEn)
#define USB2_CONFIG_SRAM_POWER1_ADDRESS      SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_SRAM_PWR_USB2_1)

/* -------------------------------------------------------------------------- /
/ Instance / role definitions                                                /
/ -------------------------------------------------------------------------- */
#define USB_MAX_INSTANCES   2

#define SOC2MCU(addr)       ((addr-0xF0000000 + HW_DEVICE_BASE(SOC1)))

typedef enum {
    USB_ROLE_HOST   = 0,
    USB_ROLE_DEVICE = 1,
} usb_role_t;
/* -------------------------------------------------------------------------- /
/ DWC2 core base addresses (SoC -> MCU translated)                            /
/ -------------------------------------------------------------------------- */
#ifdef DWC2_REG_BASE0
#undef DWC2_REG_BASE0
#endif
#ifdef DWC2_REG_BASE1
#undef DWC2_REG_BASE1
#endif
#define DWC2_REG_BASE0   SOC2MCU(MEMMAP_USB0_REG_BASE_ADDRESS)
#define DWC2_REG_BASE1   SOC2MCU(MEMMAP_USB1_REG_BASE_ADDRESS)
#define USB_CORE_BASE(inst) ((inst) == 0 ? DWC2_REG_BASE0 : DWC2_REG_BASE1)
/* -------------------------------------------------------------------------- /
/ PHY base addressing                                                        /
/ -------------------------------------------------------------------------- */
#define USB_PHY_OFFSET      0x11000
#define USB_PHY_BASE(inst)  (USB_CORE_BASE(inst) + USB_PHY_OFFSET)
/* -------------------------------------------------------------------------- /
/ PHY register definitions                                                   /
/ -------------------------------------------------------------------------- */
#define USB_PHY_CTRL_REG        0x04
#define USB_PHY_DPDM_PD_LSB     27
#define USB_PHY_DPDM_PD_WIDTH   2
#define USB_PHY_IDDIG_LSB       29

/**
 * \brief   Reset the USB PHY for SL2610
 *
 * \param   void
 * \return  none
 */
void usb_soc_phy_reset();

/**
 * \brief	Initialize the USB PHY driver for SL2610 CM52
 *
 * \param 	void
 * \return	none
 */
void usb_soc_init(int inst, usb_role_t role);

/**
 * \brief	Deinitialize the USB PHY driver for SL2610 CM52
 *
 * \param 	void
 * \return	none
 */
void usb_soc_deinit(int inst);

/**
 * \brief   Initialize the USB PHY for a given role.
 * \param   inst USB instance index (0 .. USB_MAX_INSTANCES-1).
 * \param   role USB role (USB_ROLE_HOST or USB_ROLE_DEVICE).
 * \return  0 on success, -1 if the instance index is invalid.
 */
int usb_soc_phy_init(int inst, usb_role_t role);

#endif

/******************************************************************************/

#if CONFIG_MODULE_I3C_ENABLED

/****************************************************************************************
 *                                    I3C Section
****************************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief   I3C instances
 */
typedef enum
{
    I3C0 = 0,
    I3C_INSTANCE_COUNT
} i3c_instance_en;

/**
 * \brief   Mode of operation of I3C peripheral
 */
typedef enum
{
    I3C_PERIF_I3C = 0,      /* I3C Global peripheral operates in I3C Mode */
    I3C_PERIF_I2C           /* I3C Global peripheral operates in I2C Mode */
} i3c_peripheral_mode_t;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/

/* Controller */
#define I3C_S_BASE_ADDRESS                      MEMMAP_MCU_I3C_S_BASE_ADDRESS
#define I3C_S_END_ADDRESS                       MEMMAP_MCU_I3C_S_END_ADDRESS

#define I3C_NS_BASE_ADDRESS                     MEMMAP_MCU_I3C_NS_BASE_ADDRESS
#define I3C_NS_END_ADDRESS                      MEMMAP_MCU_I3C_NS_END_ADDRESS

#define I3C_BASE_ADDRESS                        I3C_NS_BASE_ADDRESS
#define I3C_END_ADDRESS                         I3C_END_ADDRESS

/**
 *  I3C FIFO sizes
 */
#define I3C_TX_FIFO_LEN			32			/* I3C Tx FIFO size in bytes */
#define I3C_RX_FIFO_LEN			32			/* I3C Rx FIFO size in bytes */

#define SOC_I3C_LIST                                                        \
        I3C_CTX(I3C0, I3C_BASE_ADDRESS, PERIF_I3C_IRQn, I3C_TX_FIFO_LEN,    \
        I3C_RX_FIFO_LEN, CLK_SER_I3C, I3C_MODE_CONTROLLER)

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/

/*******************************************************************************
* Function Name: i3c_soc_init
****************************************************************************//**
*
* Initializes the I3C hardware clocks and performs a software reset for the
* specified I3C instance. This function enables the configuration and core
* clocks necessary for I3C operation.
*
* \param id
* I3C instance identifier (e.g., I3C0, I3C1).
*
* \return void
*
*******************************************************************************/
void i3c_soc_init(i3c_instance_en id, i3c_peripheral_mode_t mode);

/*******************************************************************************
* Function Name: i3c_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified I3C instance by disabling the I3C clocks and
* performing a software reset. This releases the I3C hardware and reduces
* power consumption.
*
* \param id
* I3C instance identifier (e.g., I3C0, I3C1).
*
* \return void
*
*******************************************************************************/
void i3c_soc_deinit(i3c_instance_en id);

#endif /* CONFIG_MODULE_I3C_ENABLED */

#if CONFIG_MODULE_I2S_ENABLED

/****************************************************************************************
 *                                    I2S Section
****************************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief   I2S instances
 */
typedef enum
{
    I2S1_TX = 0,
    I2S2_TX,
    I2S3_TX,
    I2S1_RX,
    I2S2_RX,
    I2S3_RX,
    I2S_INSTANCE_COUNT
} i2s_instance_en;

typedef enum {
    I2S_HW_TYPE_SEC = 0,   /* TX path */
    I2S_HW_TYPE_MIC = 1    /* RX path */
} i2s_hw_type_en;

typedef struct {
    i2s_hw_type_en type;
    uint8_t hw_index;      /* 0,1,2 */
} i2s_hw_map_t;

/**
 * \brief   Memory Interface
 */
typedef enum
{
    I2S_MEM_IF_DHUB = 0,
    I2S_MEM_IF_COUNT
} i2s_mem_if_en;

#ifndef AIO_MAX_FS_ENTRIES
#define AIO_MAX_FS_ENTRIES 20
#endif

/**
 * \brief ACLK divider value (AIO_XXX_ACLK_CTRL.div_val)
 */
typedef enum
{
    I2S_ACLK_DIV_D1  = 1,
    I2S_ACLK_DIV_D2  = 2,
    I2S_ACLK_DIV_D3  = 3,
    I2S_ACLK_DIV_D4  = 4,
    I2S_ACLK_DIV_D6  = 6,
    I2S_ACLK_DIV_D8  = 8,
    I2S_ACLK_DIV_D12 = 12,
    I2S_ACLK_DIV_D16 = 16,
    I2S_ACLK_DIV_D18 = 18,
    I2S_ACLK_DIV_D32 = 32
} i2s_aclk_div_en;

/**
 * \brief I2S audio clock divider selection.
 */
typedef enum
{
    I2S_CLKDIV_DIV1    = 0x0,
    I2S_CLKDIV_DIV2    = 0x1,
    I2S_CLKDIV_DIV4    = 0x2,
    I2S_CLKDIV_DIV8    = 0x3,
    I2S_CLKDIV_DIV16   = 0x4,
    I2S_CLKDIV_DIV32   = 0x5,
    I2S_CLKDIV_DIV64   = 0x6,
    I2S_CLKDIV_DIV128  = 0x7,
    I2S_CLKDIV_DIV256  = 0x8,
    I2S_CLKDIV_DIV512  = 0x9,
    I2S_CLKDIV_DIV1024 = 0xA
} i2s_clkdiv_en;

/**
 * \brief ACLK fixed divider select (AIO_XXX_ACLK_CTRL.clkSel)
 */
typedef enum
{
    I2S_ACLK_SEL_BYPASS = 0x0,
    I2S_ACLK_SEL_D2     = 0x1,
    I2S_ACLK_SEL_D4     = 0x2,
    I2S_ACLK_SEL_D6     = 0x3,
    I2S_ACLK_SEL_D8     = 0x4,
    I2S_ACLK_SEL_D12    = 0x5
} i2s_aclk_sel_en;

/**
 * \brief ACLK divide-by-3 switch (AIO_XXX_ACLK_CTRL.clkD3Switch)
 */
typedef enum
{
    I2S_ACLK_D3_DIV_NOR = 0x0,
    I2S_ACLK_D3_DIV_3   = 0x1
} i2s_aclk_d3_switch_en;

/**
 * \brief APLL0 clock selection (ACLK_CTRL.apll0_clk_sel)
 */
typedef enum
{
    I2S_APLL0_CLK_SEL_PLLOUT0  = 0x0,
    I2S_APLL0_CLK_SEL_PLLOUT0F = 0x1
} i2s_apll0_clk_sel_en;

/**
 * \brief APLL1 clock selection (ACLK_CTRL.apll1_clk_sel)
 */
typedef enum
{
    I2S_APLL1_CLK_SEL_PLLOUT1  = 0x0,
    I2S_APLL1_CLK_SEL_PLLOUT1F = 0x1
} i2s_apll1_clk_sel_en;

typedef enum
{
    I2S_APLL_ID_0 = 0U,
    I2S_APLL_ID_1 = 1U
} i2s_apll_id_en;

typedef struct {
    i2s_apll_id_en apll_id;
    i2s_aclk_div_en plldiv;
    i2s_aclk_d3_switch_en d3_switch;
    uint32_t mclkrate;
    uint8_t sample_rate_count;
    uint32_t sample_rates[AIO_MAX_FS_ENTRIES];
} i2s_fs_map_t;

/*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/

/* Controller 0 */
#define I2S_S_BASE_ADDRESS                      MEMMAP_AVIO_I2S_BASE_ADDRESS
#define I2S_S_END_ADDRESS                       MEMMAP_AVIO_I2S_BASE_ADDRESS

#define AVIO_AIO_GBL_REG_BASE                   MEMMAP_AVIO_AIO_GBL_BASE_ADDRESS
#define AVIO_AIO_GBL_REG_END                    MEMMAP_AVIO_AIO_GBL_END_ADDRESS

#define I2S_BASE_ADDRESS                        I2S_S_BASE_ADDRESS
#define I2S_END_ADDRESS                         I2S_S_END_ADDRESS

/**
 *  I2S FIFO sizes
 */
#define I2S_TX_FIFO_LEN				64			/* I2S Tx FIFO size in bytes (64 words) */
#define I2S_RX_FIFO_LEN				64			/* I2S Rx FIFO size in bytes (64 words) */

#define SOC_I2S_LIST                                                   \
    I2S_CTX(I2S1_TX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 0, &syna_ops, i2s_syna_priv_t, \
            I2S_TX_FIFO_LEN, 0U)                                                 \
    I2S_CTX(I2S2_TX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 1, &syna_ops, i2s_syna_priv_t, \
            I2S_TX_FIFO_LEN, 0U)                                                 \
    I2S_CTX(I2S3_TX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 2, &syna_ops, i2s_syna_priv_t, \
            I2S_TX_FIFO_LEN, 0U)                                                 \
    I2S_CTX(I2S1_RX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 0, &syna_ops, i2s_syna_priv_t, \
            0, I2S_RX_FIFO_LEN)                                                  \
    I2S_CTX(I2S2_RX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 1, &syna_ops, i2s_syna_priv_t, \
            0, I2S_RX_FIFO_LEN)                                                  \
    I2S_CTX(I2S3_RX, SOCREG_REGION(I2S_BASE_ADDRESS), SOCREG_REGION(AVIO_AIO_GBL_REG_BASE), \
            PERIF_DHUB_AVIO1_0, 1, I2S_MEM_IF_DHUB, 2, &syna_ops, i2s_syna_priv_t, \
            0, I2S_RX_FIFO_LEN)                                                  \



/*******************************************************************************
 *                              Function definitions
 *******************************************************************************/


/*******************************************************************************
* Function Name: i2s_soc_init
****************************************************************************//**
*
* Initializes the I2S hardware clocks and performs a software reset for the
* specified I2S instance. This function enables the configuration and core
* clocks necessary for I2S operation.
*
* \param id
* I2S instance identifier (e.g., I2S, I2S1, I2S2).
*
* \return void
*
*******************************************************************************/

void i2s_soc_init(i2s_instance_en id);

/*******************************************************************************
* Function Name: i2s_soc_instance_valid
****************************************************************************//**
*
* Checks whether the provided I2S instance identifier is valid for this SoC.
*
* \param id
* I2S instance identifier.
*
* \return true if the instance is valid, false otherwise.
*
*******************************************************************************/
bool i2s_soc_instance_valid(i2s_instance_en id);

/*******************************************************************************
* Function Name: i2s_soc_is_tx_instance
****************************************************************************//**
*
* Checks whether the given I2S instance corresponds to a TX path.
*
* \param id
* I2S instance identifier.
*
* \return true if the instance is a TX path, false otherwise.
*
*******************************************************************************/
bool i2s_soc_is_tx_instance(i2s_instance_en id);

/*******************************************************************************
* Function Name: i2s_soc_is_rx_instance
****************************************************************************//**
*
* Checks whether the given I2S instance corresponds to an RX path.
*
* \param id
* I2S instance identifier.
*
* \return true if the instance is an RX path, false otherwise.
*
*******************************************************************************/
bool i2s_soc_is_rx_instance(i2s_instance_en id);

/*******************************************************************************
* Function Name: i2s_soc_get_module_idx
****************************************************************************//**
*
* Returns the zero-based hardware module index for a valid I2S instance.
*
* \param id
* I2S instance identifier.
*
* \return Module index for valid instances, or I2S_INSTANCE_COUNT for invalid ids.
*
*******************************************************************************/
uint32_t i2s_soc_get_module_idx(i2s_instance_en id);

/*******************************************************************************
* Function Name: i2s_soc_get_dhub_channel
****************************************************************************//**
*
* Maps an I2S instance to its DHUB channel id for the requested direction.
*
* \param id
* I2S instance identifier.
*
* \param is_tx
* true for TX channel mapping, false for RX channel mapping.
*
* \return DHUB channel id on success, or -1 on invalid mapping.
*
*******************************************************************************/
int i2s_soc_get_dhub_channel(i2s_instance_en id, bool is_tx);

/*******************************************************************************
* Function Name: i2s_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified I2S instance by disabling the I2S clocks and
* performing a software reset. This releases the I2S hardware and reduces
* power consumption.
*
* \param id
* I2S instance identifier (e.g., I2S, I2S1, I2S2).
*
* \return void
*
*******************************************************************************/

void i2s_soc_deinit(i2s_instance_en id);

/******************************************************************************/

#endif /* CONFIG_MODULE_I2S_ENABLED */

#if CONFIG_MODULE_DHUB_ENABLED

/* -------------------------------------------------------------------------- */
/*                 I2S DHUB SoC Mapping Definitions                           */
/* -------------------------------------------------------------------------- */
#define SECURE_REG_BASE 1

#ifdef SECURE_REG_BASE
#define I2S_DHUB_BASE              (MEMMAP_IMG_DHUB_REG_BASE + RA_imageProc64bDhub_dHub0)
#define I2S_HBO_SRAM_BASE          (MEMMAP_IMG_DHUB_REG_BASE + RA_imageProc64bDhub_tcm0)
#else
#define I2S_DHUB_BASE              (MEMMAP_IMG_DHUB_REG_BASE - 0x10000000 + \
                                                        RA_imageProc64bDhub_dHub0)
#define I2S_HBO_SRAM_BASE          (MEMMAP_IMG_DHUB_REG_BASE - 0x10000000 + \
                                                        RA_imageProc64bDhub_tcm0)
#endif
#define I2S_NUM_OF_CHANNELS        (avioDhubChMap_aio64b_I2S3_W + 1)

#define I2S_DHUB_BANK0_START_ADDR  imageProcDhubTcmMap_imageProc64bDhub_BANK0_START_ADDR
#define I2S_DHUB_BANK1_START_ADDR  imageProcDhubTcmMap_imageProc64bDhub_BANK1_START_ADDR

#define Aio64b_DHUB_BASE           (SOCREG_REGION(MEMMAP_AVIO_AIO64B_DHUB_BASE_ADDRESS) + RA_aio64bDhub_dHub0)
#define Aio64b_HBO_SRAM_BASE       (SOCREG_REGION(MEMMAP_AVIO_AIO64B_DHUB_BASE_ADDRESS) + RA_aio64bDhub_tcm0)

#define aio64b_I2S1_R_Size          1024
#define aio64b_I2S1_W_Size          1024
#define aio64b_I2S2_R_Size          1024
#define aio64b_I2S2_W_Size          1024
#define aio64b_I2S3_R_Size          1024
#define aio64b_I2S3_W_Size          1024
#define aio64b_BCM_R_Size            512
#define aio64b_PDM_W_Size           1024
#define aio64b_PDM_R_Size           1024
#define aio64b_SPDIF_TX_Size        1024
#define aio64b_SPDIF_RX_Size        1024

#define BCM_CHANNEL_ID       avioDhubChMap_aio64b_BCM_R

/* I2S TX (Playback): DHUB reads from DDR -> pushes to I2S TX FIFO = _R channel */
#define I2S1_TX_CHANNEL_ID   avioDhubChMap_aio64b_I2S1_R
#define I2S2_TX_CHANNEL_ID   avioDhubChMap_aio64b_I2S2_R
#define I2S3_TX_CHANNEL_ID   avioDhubChMap_aio64b_I2S3_R

/* I2S RX (Capture): DHUB writes to DDR <- pulls from I2S RX FIFO = _W channel */
#define I2S1_RX_CHANNEL_ID   avioDhubChMap_aio64b_I2S1_W
#define I2S2_RX_CHANNEL_ID   avioDhubChMap_aio64b_I2S2_W
#define I2S3_RX_CHANNEL_ID   avioDhubChMap_aio64b_I2S3_W

#define CMD_SIZE                    32

#define I2S1_R_CHAN_CMD_BASE        0
#define I2S1_R_CHAN_CMD_SIZE        CMD_SIZE
#define I2S1_R_CHAN_DATA_BASE       (I2S1_R_CHAN_CMD_BASE + I2S1_R_CHAN_CMD_SIZE)
#define I2S1_R_CHAN_DATA_SIZE       (aio64b_I2S1_R_Size - I2S1_R_CHAN_CMD_SIZE)

#define I2S1_W_CHAN_CMD_BASE        (I2S1_R_CHAN_DATA_BASE + I2S1_R_CHAN_DATA_SIZE)
#define I2S1_W_CHAN_CMD_SIZE        CMD_SIZE
#define I2S1_W_CHAN_DATA_BASE       (I2S1_W_CHAN_CMD_BASE + I2S1_W_CHAN_CMD_SIZE)
#define I2S1_W_CHAN_DATA_SIZE       (aio64b_I2S1_W_Size - I2S1_W_CHAN_CMD_SIZE)

#define I2S2_R_CHAN_CMD_BASE        (I2S1_W_CHAN_DATA_BASE + I2S1_W_CHAN_DATA_SIZE)
#define I2S2_R_CHAN_CMD_SIZE        CMD_SIZE
#define I2S2_R_CHAN_DATA_BASE       (I2S2_R_CHAN_CMD_BASE + I2S2_R_CHAN_CMD_SIZE)
#define I2S2_R_CHAN_DATA_SIZE       (aio64b_I2S2_R_Size - I2S2_R_CHAN_CMD_SIZE)

#define I2S2_W_CHAN_CMD_BASE        (I2S2_R_CHAN_DATA_BASE + I2S2_R_CHAN_DATA_SIZE)
#define I2S2_W_CHAN_CMD_SIZE        CMD_SIZE
#define I2S2_W_CHAN_DATA_BASE       (I2S2_W_CHAN_CMD_BASE + I2S2_W_CHAN_CMD_SIZE)
#define I2S2_W_CHAN_DATA_SIZE       (aio64b_I2S2_W_Size - I2S2_W_CHAN_CMD_SIZE)

#define I2S3_R_CHAN_CMD_BASE        (I2S2_W_CHAN_DATA_BASE + I2S2_W_CHAN_DATA_SIZE)
#define I2S3_R_CHAN_CMD_SIZE        CMD_SIZE
#define I2S3_R_CHAN_DATA_BASE       (I2S3_R_CHAN_CMD_BASE + I2S3_R_CHAN_CMD_SIZE)
#define I2S3_R_CHAN_DATA_SIZE       (aio64b_I2S3_R_Size - I2S3_R_CHAN_CMD_SIZE)

#define I2S3_W_CHAN_CMD_BASE        (I2S3_R_CHAN_DATA_BASE + I2S3_R_CHAN_DATA_SIZE)
#define I2S3_W_CHAN_CMD_SIZE        CMD_SIZE
#define I2S3_W_CHAN_DATA_BASE       (I2S3_W_CHAN_CMD_BASE + I2S3_W_CHAN_CMD_SIZE)
#define I2S3_W_CHAN_DATA_SIZE       (aio64b_I2S3_W_Size - I2S3_W_CHAN_CMD_SIZE)

#define BCM_CHAN_CMD_BASE            (I2S3_W_CHAN_DATA_BASE + I2S3_W_CHAN_DATA_SIZE)
#define BCM_CHAN_CMD_SIZE            128
#define BCM_CHAN_DATA_BASE           (BCM_CHAN_CMD_BASE + BCM_CHAN_CMD_SIZE)
#define BCM_CHAN_DATA_SIZE           (aio64b_BCM_R_Size - BCM_CHAN_CMD_SIZE)

/**
 * \brief Enable or disable the SoC-specific DHUB interrupt line.
 *
 * \param cpu_id CPU domain identifier.
 * \param enable Non-zero to enable, zero to disable.
 */
void i2s_dhub_soc_irq_control(int cpu_id, int enable);

#endif /* CONFIG_MODULE_DHUB_ENABLED */

#if CONFIG_MODULE_SDIO_ENABLED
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

#define SDIO_FREQ_MAX                 (100000000UL)  /* The maximum clk frequency. */

/*SDIO 0 Address*/
#define SDIO0_BASE_ADDRESS                          MEMMAP_SDIO0_REG_BASE_ADDRESS
#define SDIO0_END_ADDRESS                           MEMMAP_SDIO0_REG_END_ADDRESS


/*SDIO 1 Addresses*/
#define SDIO1_BASE_ADDRESS                          MEMMAP_SDIO1_REG_BASE_ADDRESS
#define SDIO1_END_ADDRESS                           MEMMAP_SDIO1_REG_END_ADDRESS

#define SOC_SDIO_LIST                                  \
    SDIO_CTX(SDIO0,SOCREG_REGION(SDIO0_BASE_ADDRESS), true, true)     \
    SDIO_CTX(SDIO1,SOCREG_REGION(SDIO1_BASE_ADDRESS), false, true)

/* Mapping base address with instance id */
#define SDIO_BASE_ADDR_FROM_ID(id)        \
    ((id) == SDIO0 ? SOCREG_REGION(SDIO0_BASE_ADDRESS) : \
    (id) == SDIO1 ? SOCREG_REGION(SDIO1_BASE_ADDRESS) :  \
    -1)  /* Return -1 for invalid base */

#define SDIO_SOC_PLL_MASK                           (1UL << 3)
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
#endif /* CONFIG_MODULE_SDIO_ENABLED */

#define PM_SELF_DOMAIN_ID    PD_INSTANCE_0

/** \brief Instance identifiers of power manager framework */
typedef enum {
	PD_INSTANCE_0 = 0,
	PD_INSTANCE_COUNT,
} pd_instance_en;

/**
 * \brief Power state selection enumeration
 */
typedef enum {
    PM_STATE_ON = 0x8,
    PM_STATE_FULL_RET = 0x5,
    PM_STATE_MEM_RET = 0x2,
    PM_STATE_STANDBY = 0x0,
    PM_STATE_COUNT = 0x9,
} power_state_e;

/**
 * \brief Physical power supply rail a peripheral device is connected to.
 *
 * SL2610 topology:
 *   DEV_PM_DOMAIN_SM   – Low power domain  (PPU0 / PD_INSTANCE_0)
 */
typedef enum {
    DEV_PM_DOMAIN_SM    = 0,  /**< Low-power rail (PD_INSTANCE_0) */
    DEV_PM_DOMAIN_ASOC  = 1,  /**< High-power rail  */
    DEV_PM_DOMAIN_AON,      /**< Always-on rail – never power-gated    */
    DEV_PM_DOMAIN_COUNT
} dev_pm_domain_t;

/**
 * \brief Map a pd_instance_en to the corresponding dev_pm_domain_t.
 * Evaluates to DEV_PM_DOMAIN_COUNT for out-of-range values.
 */
#define PD_INSTANCE_TO_PWR_DOMAIN(inst) \
    (((inst) == PD_INSTANCE_0) ? DEV_PM_DOMAIN_SM  : \
     DEV_PM_DOMAIN_COUNT)

/**
 * \brief Map a dev_pm_domain_t back to a pd_instance_en.
 * AON has no dedicated pd_instance_en – maps to PD_INSTANCE_COUNT (invalid).
 */
#define PM_PWR_DOMAIN_TO_INSTANCE(dom) \
    (((dom) == DEV_PM_DOMAIN_SM)  ? PD_INSTANCE_0 : \
     PD_INSTANCE_COUNT)

/**
 * \brief Decoded PCSM hardware power-state snapshot for a domain.
 *
 * Returned by pm_get_power_state().  Both fields are decoded from the
 * pcsm_reg_state_sts::pcsm_curr_st / pcsm_prev_st bit-fields and expressed
 * as power_state_e values.
 */
typedef struct {
    power_state_e curr;  /**< Current hardware power state of the domain  */
    power_state_e prev;  /**< Previous hardware power state of the domain */
} pm_domain_power_state_t;

/**
 * \brief Return a human-readable string for a dev_pm_domain_t value.
 */
static inline const char *pm_pwr_domain_str(dev_pm_domain_t domain)
{
    switch (domain) {
    case DEV_PM_DOMAIN_SM:  return "SM";
    case DEV_PM_DOMAIN_AON: return "AON";
    default:                 return "?";
    }
}

/**
 * \brief Return a human-readable string for a power_state_e hardware value.
 */
static inline const char *pm_hw_state_str(power_state_e state)
{
    switch (state) {
    case PM_STATE_ON:       return "ON";
    case PM_STATE_FULL_RET: return "FULL_RET";
    case PM_STATE_MEM_RET:  return "MEM_RET";
    case PM_STATE_STANDBY:  return "STANDBY";
    default:                return "?";
    }
}

/**
 * \brief Return a human-readable name for a pd_instance_en domain index.
 *
 * Used by pm_dump_domain_status() in pm.c to label the domain header line.
 * Returns "INVALID" for out-of-range values.
 */
static inline const char *pm_domain_name(pd_instance_en pd_id)
{
    switch (pd_id) {
    case PD_INSTANCE_0: return "SM";
    default:            return "INVALID";
    }
}

struct pcsm_wakeup_trig_reg {
    uint32_t sw_rst     :1;
    uint32_t ulp_gen    :1;
    uint32_t lp_gen     :1;
    uint32_t hp_gen     :1;
};

/**
 * \brief   Bitfield overlay for CHIP_RST_CAUSE_STS register.
 */
typedef struct {
    uint32_t pad_rst_sts     : 1; /**< [0] PAD reset caused chip reset            */
    uint32_t por_rst_sts     : 1; /**< [1] POR reset caused reset                 */
    uint32_t srst_sts        : 1; /**< [2] Chip Software Reset                    */
    uint32_t fault_rst_sts   : 1; /**< [3] MCU reset from Fault Manager           */
    uint32_t memret_rst_sts  : 1; /**< [4] Reset due to memory retention transition */
    uint32_t fullret_rst_sts : 1; /**< [5] Reset due to full retention transition */
    uint32_t standby_rst_sts : 1; /**< [6] Reset due to standby transition        */
    uint32_t reserved        :25;
} chip_rst_cause_sts_t;

/*
 * PCSM wakeup event enumeration.
 * Lists all possible wakeup sources for PCSM.
 */
typedef enum {
    PM_WAKEUP_GPIO0 = 0,        /**< GPIO0 wake source bit */
    PM_WAKEUP_GPIO1,            /**< GPIO1 wake source bit */
    PM_WAKEUP_GPIO2,            /**< GPIO2 wake source bit */
    PM_WAKEUP_GPIO3,            /**< GPIO3 wake source bit */
    PM_WAKEUP_GPIO4,            /**< GPIO4 wake source bit */
    PM_WAKEUP_SLOWCLK_WDOG,     /**< Slow clock watchdog wake source bit */
    PM_WAKEUP_SLOWCLK_WDOG_RST, /**< Slow clock watchdog reset wake source bit */
    PM_WAKEUP_SLOWCLK_TIMER,    /**< Slow clock timer wake source bit */
    PM_WAKEUP_CSYS_PWRUP,       /**< CSYS power-up wake source bit */
    PM_WAKEUP_COUNT             /**< Number of wakeup sources */
} pm_wakeup_event_e;

/**
 * @brief One entry in the PCSM GPIO wakeup map.
 *
 * Ties a pm_wakeup_event_e index to the physical GPIO port, absolute pin
 * number, and the port-relative pin mask used by the GPIO driver.
 */
#if defined(CONFIG_SERVICE_PM_ENABLED) && defined(CONFIG_MODULE_GPIO_ENABLED)
typedef struct {
    uint8_t  port;      /**< GPIO port identifier (gpio_instance_en)     */
    uint8_t  pin;       /**< Absolute GPIO pin number (e.g. GPIO7)        */
    uint32_t pin_mask;  /**< Port-relative pin mask (e.g. GPIO_7 = 0x80) */
} pm_wakeup_gpio_entry_t;

/**
 * @brief Map from pm_wakeup_event_e (GPIO subset) to physical GPIO details.
 *
 * Indexed by PM_WAKEUP_GPIO0 .. PM_WAKEUP_GPIO4. Only GPIO wakeup entries
 * are present; timer/watchdog entries are not included.
 */
static const pm_wakeup_gpio_entry_t pm_wakeup_gpio_map[] = {
    [PM_WAKEUP_GPIO0] = { GPIO_PORT0, GPIO7,  GPIO_7  },
    [PM_WAKEUP_GPIO1] = { GPIO_PORT0, GPIO8,  GPIO_8  },
    [PM_WAKEUP_GPIO2] = { GPIO_PORT0, GPIO11, GPIO_11 },
    [PM_WAKEUP_GPIO3] = { GPIO_PORT0, GPIO12, GPIO_12 },
    [PM_WAKEUP_GPIO4] = { GPIO_PORT1, GPIO16, GPIO_16 },
};
#endif

#define AON_TIMER_WAKEUP_INST PM_WAKEUP_SLOWCLK_TIMER

/** \brief Instance identifiers */
typedef enum {
    PPU_INSTANCE_0 = 0,   /**< PPU0 - CM52 */
    PPU_INSTANCE_COUNT
} ppu_instance_en;

#define SOC_PPU_LIST                                                                      \
    PPU_CTX(PPU_INSTANCE_0, "PPU", MEMMAP_MCU_PPU_S_BASE_ADDRESS) \

/*
 * PCSM domain ID enumeration.
 * Identifies the available power domains managed by PCSM.
 */
typedef enum {
	PCSM_INSTANCE_0 = 0,
	PCSM_INSTANCE_COUNT,
} pcsm_instance_en;

#define SOC_PCSM_LIST \
    PCSM_CTX(PCSM_INSTANCE_0, "PCSM", (GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_PWR_CTRL_CTRL_OFFSET)) \

int32_t pm_soc_drv_hook(pd_instance_en pd_id, power_state_e pwr_policy);
int32_t mcu_domain_soc_domain_self(void);
int32_t clear_rst_cause_flags(pd_instance_en id);
uint32_t read_rst_cause_flags(pd_instance_en id);
const char* rst_cause_str(uint32_t rst_val);


/******************************************************************************/
#if CONFIG_MODULE_DMIC_ENABLED

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief DMIC instances.
 */
typedef enum
{
    DMIC_INSTANCE_0 = 0, /* DMIC instance 0 */
    DMIC_INSTANCE_COUNT
} dmic_instance_en;

/**
 * \brief DMIC channels for SL2610.
 */
typedef enum
{
    DMIC_CH_0 = 0,      /* DMIC channel 0 */
    DMIC_CH_1 = 1,      /* DMIC channel 1 */
    DMIC_CH_COUNT       /* Total DMIC channels in SL2610 */
} dmic_channel_en;

/**
 * \brief Structure representing a DMIC high-pass filter (HPF) cutoff
 * configuration.
 *
 * This structure defines a mapping between a given sample rate and the
 * corresponding filter coefficients (K1 and K2) that produce a specific
 * high-pass filter cutoff frequency. It is used to configure the digital
 * microphone interface's HPF behavior based on application-specific audio
 * requirements.
 */
typedef struct {
    uint32_t sample_rate_hz; 	/**< Sample rate in Hz */
    uint8_t coef_a; 			/**< Filter coefficient A */
    uint8_t coef_b; 			/**< Filter coefficient B */
    float cutoff_freq_hz; 		/**< Resulting cutoff frequency in Hz */
} dmic_cutoff_map_t;

/**
 * \brief Structure representing a DMIC sample rate configuration entry.
 *
 * This structure defines the relationship between the input DMIC clock,
 * internal clock divider, decimation ratio, and the resulting audio sample
 * rate. All frequency values are represented in Hz.
 */
typedef struct {
    uint32_t input_dmic_freq_hz;	/**< Input DMIC clock frequency in Hz (e.g.
                                    6144000 or 3070000). */
    uint32_t clk_divider; 			/**< Clock divider applied to the input
									frequency (typically 1 or 2). */
    uint32_t derived_dmic_freq_hz;  /**< Resulting DMIC frequency after
                                    applying the clock divider. */
    uint32_t decimator; 			/**< Decimation ratio applied to the
									derived DMIC frequency (16, 32, or 64). */
    uint32_t sample_freq_hz; 		/**< Final audio sample frequency in Hz
                                	after decimation. */
} dmicSampleRateMap_t;

#define DMIC_CUTOFF_MAP_SIZE        60
#define SAMPLE_RATE_TABLE_LEN		16

extern const dmic_cutoff_map_t dmic_cutoff_map[DMIC_CUTOFF_MAP_SIZE];
extern const dmicSampleRateMap_t dmic_sample_rate_map[SAMPLE_RATE_TABLE_LEN];

#define START_MCU_GBL_S                         GLOBAL_BASE_ADDRESS
#define DMIC_ADC_RX_FIFO_LEN                    256
#define DMIC_BASE_ADDR                          MEMMAP_MCU_PDM_NS_BASE_ADDRESS
#define DMIC0_BASE_ADDRESS                      DMIC_BASE_ADDR
#define PERIF_DMIC0_IRQn                        PDM_DMIC0_IRQn
#define TOTAL_DATA_READ_LEN                     1024

#define SOC_DMIC_LIST \
    DMIC_CTX(DMIC_INSTANCE_0, DMIC0_BASE_ADDRESS, PERIF_DMIC0_IRQn, DMIC_ADC_RX_FIFO_LEN, \
             CLK_SER_PDM, dmic_cutoff_map, DMIC_CUTOFF_MAP_SIZE, dmic_sample_rate_map, \
             SAMPLE_RATE_TABLE_LEN)


/*******************************************************************************
 *                              Function definitions
 *******************************************************************************/

/*******************************************************************************
* Function Name: dmic_soc_init
****************************************************************************//**
*
* Initializes the DMIC hardware clocks and performs SoC-level setup for the
* specified DMIC instance.
*
* \param id
* DMIC instance identifier.
*
* \return void
*
*******************************************************************************/
void dmic_soc_init(dmic_instance_en id);

/*******************************************************************************
* Function Name: dmic_global_reset
****************************************************************************//**
*
* Performs SoC-level global reset of the DMIC hardware block.
*
* \return
* 0 on success, non-zero on failure
*
*******************************************************************************/
int32_t dmic_global_reset(void);

#if CONFIG_MODULE_DMA_ENABLED
/*******************************************************************************
* Function Name: dmic_soc_get_dma_route
****************************************************************************//**
*
* Retrieves the DMA instance routed for the specified DMIC instance.
*
* This function returns the SoC-defined DMA controller instance associated
* with the given DMIC instance.
*
* \param[in] id
* DMIC instance identifier.
*
* \param[out] dma_instance
* Pointer to store the mapped DMA instance (must not be NULL).
*
* \return
* void
*
*******************************************************************************/
void dmic_soc_get_dma_route(dmic_instance_en id, dma_instance_en *dma_instance);
#endif /* CONFIG_MODULE_DMA_ENABLED */

#endif /* CONFIG_MODULE_DMIC_ENABLED */

/******************************************************************************/

#if CONFIG_MODULE_CAN_ENABLED
/**********************************************************************************
 *                              CAN Section
**********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
/**
 * \addtogroup group_can_enumerations
 * \{
 * \brief Enumerations for CAN driver.
 */

typedef enum{
    CAN0   = 0,
    CAN1   = 1,
    CAN_COUNT
} can_instance_en;

/*******************************************************************************
*                            Macro Definitions
*******************************************************************************/

/**
 * \addtogroup group_can_macro_definitions
 * \{
 * \brief Macro Definitions for CAN driver
 */

#define REGISTERS_VERSION_NUM            3P4

#define CAN0_BASE_ADDRESS               MEMMAP_MCU_CAN0_NS_BASE_ADDRESS
#define CAN0_END_ADDRESS                MEMMAP_MCU_CAN0_NS_END_ADDRESS

#define CAN1_BASE_ADDRESS               MEMMAP_MCU_CAN1_NS_BASE_ADDRESS
#define CAN1_END_ADDRESS                MEMMAP_MCU_CAN1_NS_END_ADDRESS

/**
 *  CAN FIFO and filter sizes
 */
#define CAN_TX_FIFO_LEN                 8U      /* CAN Tx FIFO size in descriptors */
#define CAN_RX_FIFO_LEN                 8U      /* CAN Rx FIFO size in descriptors */
#define CAN_RX_FILTER_LEN               255U    /* CAN Rx filter pair count */

#define SOC_CAN_LIST                                                                    \
    CAN_CTX(CAN0, CAN0_BASE_ADDRESS, PERIF_CAN0_IRQn, CLK_SER_CAN0, CAN_TX_FIFO_LEN,    \
            CAN_RX_FIFO_LEN, CAN_RX_FILTER_LEN)                                         \
    CAN_CTX(CAN1, CAN1_BASE_ADDRESS, PERIF_CAN1_IRQn, CLK_SER_CAN1, CAN_TX_FIFO_LEN,    \
            CAN_RX_FIFO_LEN, CAN_RX_FILTER_LEN)                                         \

/*******************************************************************************
*                               Function prototypes
*******************************************************************************/

/*******************************************************************************
* Function Name: can_soc_init
****************************************************************************//**
*
* Initializes the CAN hardware clocks and performs a software reset for the
* specified CAN instance. This function enables the configuration and core
* clocks necessary for CAN operation.
*
* \param id
* CAN instance identifier (e.g., CAN0).
*
* \return 0 on success, otherwise non-zero.
*
*******************************************************************************/
int can_soc_init(can_instance_en id);

/*******************************************************************************
* Function Name: can_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified CAN instance by disabling the CAN clocks and
* performing a software reset. This releases the CAN hardware and reduces
* power consumption.
*
* \param id
* CAN instance identifier (e.g., CAN0).
*
* \return void
*
*******************************************************************************/
void can_soc_deinit(can_instance_en id);

/******************************************************************************/
#endif /* CONFIG_MODULE_CAN_ENABLED */

#if CONFIG_MODULE_FC_ENABLED

/*******************************************************************************
*                               FC Section
*******************************************************************************/
typedef enum {
    FC0 = 0,
    FC_INSTANCE_COUNT
} fc_instance_en;

#define FC0_BASE_ADDRESS              MEMMAP_MCU_FC_S_BASE_ADDRESS
#define FC0_END_ADDRESS               MEMMAP_MCU_FC_S_END_ADDRESS

extern const uint32_t FC0_IRQ_LIST[];

#define SOC_FC_LIST                       \
        FC_CTX(FC0, FC0_BASE_ADDRESS, FC0_IRQ_LIST)

/*******************************************************************************
* Initializes the specified FC instance.
*
* \param id
* FC instance identifier (e.g., FC0).
*
* \return 0 on success, otherwise non-zero.
*
*******************************************************************************/
int fc_soc_init(fc_instance_en id);

/*******************************************************************************
* Deinitializes the specified FC instance.
*
* \param id
* FC instance identifier (e.g., FC0).
*
* \return void
*
*******************************************************************************/
void fc_soc_deinit(fc_instance_en id);

/******************************************************************************/
#endif /* CONFIG_MODULE_FC_ENABLED */

#ifdef __cplusplus
}
#endif

#define DWC2_MAX_INSTANCES            (2)
#ifdef DWC2_EP_MAX
#undef DWC2_EP_MAX
#endif
#define DWC2_EP_MAX                    5

#endif     /* SL2610_DEVICE_H */
