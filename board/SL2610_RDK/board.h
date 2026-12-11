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
 * \file	board.h
 *
 * \brief	Contains board related initalizations
 */

#ifndef __BOARD_H__
#define __BOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <stdint.h>
#include "sl2610_device.h"
#include "pinmux.h"
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED */
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#if CONFIG_SERVICE_HOST_API_ENABLED
#include "host_api.h"
#endif /* CONFIG_SERVICE_HOST_API_ENABLED */


#if CONFIG_MODULE_UART_ENABLED
typedef struct {
    uart_instance_en uart_id;
} logger_uart_info_t;
#endif /* CONFIG_MODULE_UART_ENABLED */


/**
* \addtogroup group_board
* \{
* For Initialisation of necessary external modules for board pinmux configuration
*
*/

/* 1: Rev.A(reworked) */
#define RDK_REV_A_BOARD (1)
/* SW_STRAP[0] = 0: Rev.B */
#define RDK_REV_B_BOARD (0)

/* Extract DDR4 configuration from SW strap bits [3:1]. */
#define DDR_STRAP_TO_DDR4_CFG(strap)   (((strap) >> 1) & 0x7)

/* DDR4 configuration codes encoded in strap bits [3:1]. */
typedef enum
{
    DDR4_CFG_8X2_2GBx2 = 0x0,  /* bits[3:1] = 000 : RDK revA / revB */
    DDR4_CFG_8X2_1GBx2 = 0x1,  /* bits[3:1] = 001 */
    DDR4_CFG_8X1_2GBx1 = 0x2,  /* bits[3:1] = 010 */
    DDR4_CFG_8X1_1GBx1 = 0x3,  /* bits[3:1] = 011 */
    DDR4_CFG_16X1_C82  = 0x5,  /* bits[3:1] = 101 */
    DDR4_CFG_16X1_PEK  = 0x6,  /* bits[3:1] = 110 */
    DDR4_CFG_16X1_C81  = 0x7,  /* bits[3:1] = 111 */
    DDR4_CFG_INVALID   = 0xFF
} ddr4_cfg_t;

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
 * \brief Board specific initialization
 * \return void
 */
void board_init(void);

/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/
/**
* \addtogroup group_board_init_function
* \{
* \brief Pins init for the board
*/
/*******************************************************************************
* Function Name: board_pinmux_init
****************************************************************************//**
*
* \brief Initialization of board pins
*
* \return void
*
*******************************************************************************/
void board_pinmux_init(void);

/******************************************************************************
 *                                UART Section
*******************************************************************************/
#if CONFIG_MODULE_UART_ENABLED

/**
 * \brief Check if UART is available for host API
 * \return uart_instance_en UART Instance , UART_COUNT otherwise
 */
uart_instance_en board_get_uart_instance(void);

/**
 * \brief Initialize the UART instances and sets config parameters
 * \param id UART instance identifier.
 * \return UART driver initialization configuration.
 */
uint32_t board_uart_init(uart_instance_en id);

/**
 * \brief Get the UART instance associated with the specified logger interface
 * \param interface Logger interface identifier.
 * \return UART instance mapped to the given interface, or UART_COUNT if invalid.
 */
uart_instance_en board_get_uart_logger_instance(int interface);

#endif /* CONFIG_MODULE_UART_ENABLED */
/******************************************************************************
 *                                I2C Section
*******************************************************************************/

#if CONFIG_MODULE_I2C_ENABLED
/*******************************************************************************
* Function Name: board_get_i2c_instance
********************************************************************************
*
* Returns the appropriate I2C instance based on the active board revision
* configuration.
*
* This function abstracts the board-specific I2C instance selection logic.
* - returns I2C0
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2C0).
*
*******************************************************************************/
i2c_instance_en board_get_i2c_instance(void);

#endif /* CONFIG_MODULE_I2C_ENABLED */

/**
 * \brief Power on SDRAM (DDR) at board level.
 *
 * \details Controls external GPIOs on the I/O expander (via
 * `board_perip_ctrl`) to enable DDR power rails (VDDM/VTT). The
 * function toggles port 0 GPIOs 2 and 3 low to assert power and logs the
 * result. Any non-zero return from the expander API is treated as an
 * error and reported via the logger.
 */
void board_sdram_poweron(void);

/**
 * \brief Power off SDRAM (DDR) at board level.
 *
 * \details Uses the I/O expander (`board_perip_ctrl`) to disable DDR
 * power rails by driving port 0 GPIOs 2 and 3 high. The function logs
 * whether the operation succeeded or failed.
 */
void board_sdram_poweroff(void);

/**
 * \brief Refresh SDRAM power/sequence.
 *
 * \details Performs a targeted toggle of the VTT control GPIO (port 0,
 * GPIO 3) via `board_perip_ctrl` to trigger a refresh/sequence
 * required by board-level DDR management. Logs success or failure.
 */
void board_sdram_refresh(void);

/**
 * \brief Deassert board peripherals as part of boot/initialization flow.
 *
 * \details Placeholder for any peripheral deassertion required during
 * boot. Currently this function logs completion; platform-specific
 * deassert operations may be added here if needed by the board.
 */
void board_peripheral_deassert(void);

/**
 * \brief Assert board peripherals (prepare for power-off).
 *
 * \details Invokes `asoc_chip_ctrl_poweroff()` to apply SoC-level power
 * down register settings and assert peripherals as required during a
 * shutdown/power-off sequence.
 */
void board_peripheral_assert(void);

/**
 * \brief Power on SoC core voltage domain.
 *
 * \details Calls `vcore_on("VCORE", true)` to enable the SoC core power
 * domain and logs the action. This is part of bringing the SoC out of a
 * low-power state and must be coordinated with other power sequencing
 * steps elsewhere in the boot flow.
 */
void board_soc_poweron(void);

/**
 * \brief Power off SoC core voltage domain.
 *
 * \details Calls `vcore_on("VCORE", false)` to disable the SoC core power
 * domain and logs the action. Use this when entering low-power or shutdown
 * sequences; other dependent subsystems should be quiesced prior to
 * calling this function.
 */
void board_soc_poweroff(void);

/******************************************************************************
 *                            IO_Expander Section
*******************************************************************************/

#if CONFIG_MODULE_IO_EXPANDER_ENABLED

/**
* \defgroup group_sdio_ioexp SDIO IO Expander Configuration
* \ingroup group_sdio_driver
* \{
* \brief SDIO GPIO signal definitions and IO expander configuration helpers.
*/

/* ---------------- SDIO GPIO Signals ---------------- */

/**
 * \brief SDIO voltage control GPIO signals.
 *
 * This enumeration defines the SDIO-related GPIO signals used for
 * voltage control and enable sequencing. These signals may be
 * implemented using an IO expander or direct GPIO depending on
 * the board configuration.
 */
typedef enum {
    SDIO_GPIO_1V8_EN,          /**< Enable 1.8V SDIO voltage */
    SDIO_GPIO_3V3_EN_SDIO1,    /**< Enable 3.3V supply for SDIO1 */
    SDIO_GPIO_3V3_EN_SDIO0,    /**< Stub implementation - Enable 3.3V supply for SDIO0 */
    SDIO_GPIO_MAX              /**< Number of SDIO GPIO signals */
} sdio_gpio_signal_en;

/* ---------------- Expander Configuration Structure ---------------- */

/**
 * \brief SDIO IO expander GPIO configuration.
 *
 * This structure describes the mapping between an SDIO GPIO signal
 * and the corresponding IO expander pin configuration.
 * It is used by the board layer to abstract SDIO voltage control
 * from the underlying hardware implementation.
 */
typedef struct {
    sdio_gpio_signal_en signal;   /**< SDIO GPIO signal identifier */
    uint8_t gpio_id;              /**< IO expander GPIO pin number */
    uint8_t port;                 /**< IO expander port number */
    io_exp_type expander_type;    /**< IO expander type (e.g., PI4IOE5V6416) */
    uint8_t slave_addr;           /**< IO expander I2C slave address */
} sdio_vendor_expander_cfg_t;

/* ---------------- Helper: get GPIO config ---------------- */

/**
 * \brief Retrieve SDIO GPIO configuration for a given signal.
 *
 * Searches the provided IO expander configuration table and returns
 * the entry matching the specified SDIO signal and IO expander type.
 *
 * \param table
 * Pointer to the SDIO IO expander configuration table.
 *
 * \param table_size
 * Number of entries in the configuration table.
 *
 * \param expander_type
 * IO expander type to match.
 *
 * \param signal
 * SDIO GPIO signal identifier to locate.
 *
 * \return
 * Pointer to the matching configuration entry, or NULL if not found.
 */
static inline const sdio_vendor_expander_cfg_t* sdio_get_gpio_cfg(
        const sdio_vendor_expander_cfg_t *table,
        size_t table_size,
        io_exp_type expander_type,
        sdio_gpio_signal_en signal)
{
    for (size_t i = 0; i < table_size; i++) {
        if (table[i].expander_type == expander_type &&
            table[i].signal == signal) {
            return &table[i];
        }
    }
    return NULL; /**< Configuration not found */
}

#if CONFIG_MODULE_FXL6408_ENABLED

/* Expander type and I2C slave address for this vendor */
#define SDIO_VENDOR_EXPANDER_TYPE FXL6408
#define SDIO_VENDOR_SLAVE_ADDR      0x43
#define SDIO_VENDOR_SLAVE_ADDR_1    0x44

/* ---------------- SDIO IO-expander table ---------------- */
static const sdio_vendor_expander_cfg_t sdio_ioexp_table[] = {
    /* 1.8V supply control */
    { SDIO_GPIO_1V8_EN,       0, 0, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR   },

    /* 3.3V supply for SDIO1 */
    { SDIO_GPIO_3V3_EN_SDIO1, 7, 0, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR_1 },

    /* Stub implementation - 3.3V supply for SDIO0 */
    { SDIO_GPIO_3V3_EN_SDIO0, 0, 0, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR   }
};

/* Table size macro */
#define SDIO_IOEXP_TABLE_SIZE (sizeof(sdio_ioexp_table)/sizeof(sdio_ioexp_table[0]))

#endif /* CONFIG_MODULE_FXL6408_ENABLED */

/** \} */ /* end of group_sdio_ioexp */

/*******************************************************************************
* Function Name: board_sdio_set_voltage_signal
********************************************************************************
*
* Controls the SDIO voltage-related GPIO signal using a board-level abstraction.
*
* This function allows the SDIO driver to request voltage signal changes
* without needing to know whether the signal is controlled via an IO expander
* or direct GPIO. The board layer resolves the correct control mechanism based
* on the active board configuration and SDIO signal mapping.
*
* The function:
* - Looks up the GPIO configuration associated with the specified SDIO signal
* - Initializes the appropriate IO expander configuration
* - Sets the GPIO output value to enable or disable the voltage signal
*
* \param signal
* sdio_gpio_signal_en - SDIO voltage-related signal identifier to control.
*
* \param value
* uint8_t - GPIO output value to set (typically 0 = disable, 1 = enable).
*
*******************************************************************************/
void board_sdio_set_voltage_signal(sdio_gpio_signal_en signal, uint8_t value);

#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED */

#if CONFIG_MODULE_SDIO_ENABLED

/*******************************************************************************
* Function Name: sd_boot_select_instance
********************************************************************************
*
* Selects the SDIO instance to be used for boot operations based on
* board configuration.
*
* \return
* sdio_instance_en - Selected SDIO instance identifier.
*******************************************************************************/
sdio_instance_en sd_boot_select_instance(void);

#endif /* CONFIG_MODULE_SDIO_ENABLED */

/** \} group_board_init_function */
/** \} group_board */
#ifdef __cplusplus
}
#endif

#endif // __BOARD_H__
