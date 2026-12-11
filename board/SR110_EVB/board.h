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
#include "sr110_device.h"
#include "pinmux.h"
#include "uart.h"
#include "hardware_defs.h"
#if CONFIG_MODULE_GPIO_ENABLED
#include "gpio.h"
#endif /* CONFIG_MODULE_GPIO_ENABLED */
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED*/


/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

// DAP pins for EVB board
#define TCK_PIN_NUM                    29
#define TMS_PIN_NUM                    30
#define TCK_PIN                        GPIO_6
#define TMS_PIN                        GPIO_7

/* --- Helper macros for board_config_uart_port --- */
#define _SYNA_UART_0_CONFIG_PORT() \
    /* select port UART0_RX_C */ \
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_UART_PORT_CTRL, UART0_RX_SEL, 2); \

/**
* \brief     Configure the UART pin muxing
*/
#define board_config_uart_port() \
do { \
    _SYNA_UART_0_CONFIG_PORT(); \
} while (0)

typedef struct {
    uart_instance_en uart_id;
} logger_uart_info_t;

/**
* \addtogroup group_board
* \{
* For Initialisation of necessary external modules for board pinmux configuration
*
*/

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
 * \brief Board specific initialization
 * \return void
 */
void board_init(void);

/**
 * \brief Get the default active interface for this board
 * \return Default interface type based on board and runtime configuration
 */
uint32_t board_get_default_interface();

/******************************************************************************
 *                                UART Section
*******************************************************************************/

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
* - For CONFIG_SR110_EVB, returns I2C0
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2C0).
*
*******************************************************************************/
i2c_instance_en board_get_i2c_instance(void);

/*******************************************************************************
* Function Name: board_configure_iif_pinmux
********************************************************************************
*
* Configure pinmux for the Image Interface (IIF/CIU) based on the selected
* sensor interface type.
*
*******************************************************************************/
void board_configure_iif_pinmux(void);


/* --- Helper macros for syna_i2c_init --- */
#define _SYNA_I2C_INIT_M0() \
    /* config I2C0 pins attributes */ \
    hw_reg_write(I2C_SDACNTL_ADDRESS, 0xB8); \
    hw_reg_write(I2C_SCLCNTL_ADDRESS, 0xB8);

#if CONFIG_MODULE_I2C_S_ENABLED
    #define _SYNA_I2C_INIT_S() \
        /* config I2CS pins */ \
        pinmux_set_pin_function(I2C_SLV_SCL, I2C_SLV_SCL__I2C_SLV_SCL); \
        pinmux_set_pin_function(I2C_SLV_SDA, I2C_SLV_SDA__I2C_SLV_SDA); \
        /* config I2CS pins attributes */ \
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SDACNTL_OFFSET, 0xB8); \
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SCLCNTL_OFFSET, 0xB8);
#else
    #define _SYNA_I2C_INIT_S()
#endif

#define board_config_i2c_mux() \
do { \
    i2c_instance_en i2c_inst = board_get_i2c_instance(); \
    if (i2c_inst == I2C0) { \
        _SYNA_I2C_INIT_M0(); \
    } \
    _SYNA_I2C_INIT_S(); \
} while(0)

#define board_config_i2c0_mux() \
do { \
    _SYNA_I2C_INIT_M0(); \
} while(0)

#endif /* CONFIG_MODULE_I2C_ENABLED */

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
    SDIO_GPIO_3V3_EN_SDIO0,    /**< Enable 3.3V supply for SDIO0 */
    SDIO_GPIO_3V3_EN_SDIO1,    /**< Enable 3.3V supply for SDIO1 */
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

#if CONFIG_MODULE_TCA9534_ENABLED

/* Expander type and I2C slave address for this vendor */
#define SDIO_VENDOR_EXPANDER_TYPE TCA9534
#define SDIO_VENDOR_SLAVE_ADDR    0x20

/* ---------------- SDIO IO-expander table ---------------- */
static const sdio_vendor_expander_cfg_t sdio_ioexp_table[] = {
    /* 1.8V supply control */
    { SDIO_GPIO_1V8_EN,       2, 1, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR },

    /* 3.3V supply for SDIO0 */
    { SDIO_GPIO_3V3_EN_SDIO0, 3, 1, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR },

    /* 3.3V supply for SDIO1 */
    { SDIO_GPIO_3V3_EN_SDIO1, 7, 0, SDIO_VENDOR_EXPANDER_TYPE, SDIO_VENDOR_SLAVE_ADDR }
};

/* Table size macro */
#define SDIO_IOEXP_TABLE_SIZE (sizeof(sdio_ioexp_table)/sizeof(sdio_ioexp_table[0]))

#endif /* CONFIG_MODULE_TCA9534_ENABLED */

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

/** \} group_board_init_function */
/** \} group_board */
#ifdef __cplusplus
}
#endif

#endif // __BOARD_H__
