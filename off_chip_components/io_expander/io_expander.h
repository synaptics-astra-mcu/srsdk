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
 * @file	io_expander.h
 *
 * @brief
 *
 *
 * @details
 */

#ifndef _IO_EXPANDER_H_
#define _IO_EXPANDER_H_

#ifdef __cplusplus
extern "C" {
#endif


/****************************** Include files ********************************/

#include "i2c.h"
#include "logger.h"
#include <stdint.h>


/***************************************************************************//**
* \defgroup group_io_expander IO Expander
* \addtogroup group_io_expander
* \{
* Driver API for Synaptics IO Expander devices over I2C.
*
* The IO Expander abstraction provides a consistent set of APIs to configure and
* control GPIOs exposed by supported expander chips connected over I2C.
*
* Features:
* * Per-call I2C target address selection (no global address state)
* * One-time bus initialization per I2C instance
* * Unified config structure that contains bus, device type, address and GPIO
* * Optional interrupt enable/disable helpers (if supported by the device)
*
* \note
* IO Expander APIs are designed to be light-weight. Each call selects the target
* device address on the specified I2C instance before dispatching to the
* device-specific backend.
*
* \warning
* Make sure the I2C bus is initialized using io_expander_bus_init() before
* invoking any GPIO APIs for a given I2C instance.
*/

/* ========================= Types and Status Codes ========================= */
/**
 * @brief IO Expander status codes (non-negative)
 */
typedef enum {
    IO_EXP_OK = 0,              /** Operation successful */
    IO_EXP_ERROR = -1,          /** General error */
    IO_EXP_ERROR_INVALID_PARAM = -2,  /** Invalid parameter */
    IO_EXP_ERROR_I2C_FAIL = -3,      /** I2C communication failure */
    IO_EXP_ERROR_NOT_INITIALIZED = -4, /** Device not initialized */
    IO_EXP_ERROR_TIMEOUT = -5,        /** Operation timeout */
    IO_EXP_ERROR_UNSUPPORTED = -6     /** Unsupported operation */
} io_exp_status_en;

/**
 * @brief IO Expander Types
 */
typedef enum{
    FXL6408,
    PI4IOE5V6416,
    TCA9534,
    TCA6416A,
} io_exp_type;

/**
 * @brief IO Expander Configuration
 */
typedef struct {
    i2c_instance_en i2c_instance;
    io_exp_type expander_type;
    uint32_t exp_slv_addr;
    uint32_t gpio_id;
    uint32_t value;
    uint32_t port;
} io_exp_configs;

/**
******************************************************************************
 *                            Function Declarations
******************************************************************************
 */

/* ========================= Top-level API (preferred) ======================== */
/**
 * \brief   Initialize an I2C bus instance once. Call this during startup.
 *
 * Sets up the I2C peripheral for the specified instance with the controller
 * configuration used by the IO Expander layer.
 *
 * \param   inst  I2C controller instance (bus).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
 io_exp_status_en io_expander_bus_init(i2c_instance_en inst);

 /* Register-level helpers are internal; use GPIO APIs below. */

 /**
  * \brief   Set a GPIO output on a specific expander address.
  *
  * Selects the expander and sets the output value for the specified GPIO.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, value, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_out_set(io_exp_configs *cfg);

 /**
  * \brief   Get a GPIO OUTPUT state from a specific expander address.
  *
  * Selects the expander and reads back the configured output state.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_out_get(io_exp_configs *cfg);

 /**
  * \brief   Configure a GPIO as INPUT at a specific expander address.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_input_set(io_exp_configs *cfg);


 /**
  * \brief   Enable GPIO interrupt at a specific expander address.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_interrupt_enable(io_exp_configs *cfg);

 /**
  * \brief   Disable GPIO interrupt at a specific expander address.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_interrupt_disable(io_exp_configs *cfg);

 /**
  * \brief   Set GPIO interrupt at a specific expander address.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_interrupt_set(io_exp_configs *cfg);

 /**
  * \brief   Get GPIO interrupt at a specific expander address.
  *
  * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
  *
  * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
  */
 io_exp_status_en io_exp_gpio_interrupt_get(io_exp_configs *cfg);

 /** \} */ /* end of group_io_expander */

#ifdef __cplusplus
}
#endif

#endif	/* _IO_EXPANDER_H_ */
