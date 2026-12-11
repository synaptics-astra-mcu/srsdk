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
 * @file io_expander.c
 * @brief IO Expander abstraction over I2C with pluggable device operations.
 *
 * This module provides a thin, consistent API to control different IO expander
 * chips over I2C. Devices are selected per-call by their 7-bit address; bus
 * initialization is performed once per I2C instance. Device-specific behavior
 * is implemented via an internal ops table and dispatched from the generic
 * entry points.
 *
 * Design highlights:
 * - Per-call address selection to avoid global state/races
 * - One-time bus initialization per I2C instance
 * - Reentrant: all I2C buffers/configs are stack-local
 * - Kconfig-gated device backends (e.g., FXL6408, TCA9534, PI4IOE5V6416, TCA6416A)
 *
 * @defgroup io_expander IO Expander API
 * @{
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "io_expander.h"
#include "i2c.h"
#include "logger.h"

/* Conditional includes based on Kconfig options */
#if CONFIG_MODULE_FXL6408_ENABLED
#include "fxl6408.h"
#ifdef DEVICE_NAME
#undef DEVICE_NAME
#endif
#endif
#if CONFIG_MODULE_TCA9534_ENABLED
#include "tca9534.h"
#ifdef DEVICE_NAME
#undef DEVICE_NAME
#endif
#endif
#if CONFIG_MODULE_PI4IOE5V6416_ENABLED
#include "pi4ioe5v6416.h"
#ifdef DEVICE_NAME
#undef DEVICE_NAME
#endif
#endif
#if CONFIG_MODULE_TCA6416A_ENABLED
#include "tca6416a.h"
#ifdef DEVICE_NAME
#undef DEVICE_NAME
#endif
#endif

/*******************************************************************************
*                              Global Variables
*******************************************************************************/

/* Internal function pointer typedefs for device ops */
typedef io_exp_status_en (*io_expander_gpio_set_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_get_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_output_get_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_interrupt_enable_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_interrupt_disable_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_interrupt_set_func_t)(io_exp_configs *config);
typedef io_exp_status_en (*io_expander_gpio_interrupt_get_func_t)(io_exp_configs *config);


/* Internal device operations table type */
typedef struct {
    io_exp_type device_type;
    const char *device_name;
    io_expander_gpio_set_func_t output_set_func;
    io_expander_gpio_set_func_t input_set_func;
    io_expander_gpio_get_func_t input_get_func;
    io_expander_gpio_output_get_func_t output_get_func;
    io_expander_gpio_interrupt_enable_func_t interrupt_enable_func;
    io_expander_gpio_interrupt_disable_func_t interrupt_disable_func;
    io_expander_gpio_interrupt_set_func_t interrupt_set_func;
    io_expander_gpio_interrupt_get_func_t interrupt_get_func;
} io_expander_device_ops_t;

/* Controller Configuration */
static i2c_controller_config_t i2c_c_config =
{
    .ten_bit_addr               = false,
    .speed                      = I2C_SPEED_FAST,
    .enable_bus_clear           = false,
    .clear_stuck_sda            = false,
    .scl_stuck_timeout_ms       = 1,
    .sda_stuck_timeout_ms       = 1
};

/* One-time initialization bitmask per I2C instance (assumes instance enum fits 0..31) */
static uint32_t s_i2c_initialized_mask;

/**
 * @brief IO expander device operations lookup table
 *
 * This table contains function pointers for each supported IO expander device.
 * It provides a clean, extensible way to handle different device types without
 * using switch statements.
 */
static const io_expander_device_ops_t io_expander_ops_table[] = {
#if CONFIG_MODULE_FXL6408_ENABLED
        {
            .device_type = FXL6408,
            .device_name = "FXL6408",
            .output_set_func = i2c_exp_gpio_output_set_fxl6408,
            .input_set_func = NULL,
            .input_get_func = i2c_exp_gpio_input_get_fxl6408,
            .output_get_func = i2c_exp_gpio_output_get_fxl6408,
            .interrupt_enable_func = i2c_exp_gpio_interrupt_enable_fxl6408,
            .interrupt_disable_func = i2c_exp_gpio_interrupt_disable_fxl6408,
            .interrupt_set_func = NULL,
            .interrupt_get_func = NULL,
        },
#endif
#if CONFIG_MODULE_TCA9534_ENABLED
        {
            .device_type = TCA9534,
            .device_name = "TCA9534",
            .output_set_func = i2c_exp_gpio_output_set_tca9534,
            .input_set_func = NULL,
            .input_get_func = i2c_exp_gpio_input_get_tca9534,
            .output_get_func = i2c_exp_gpio_output_get_tca9534,
            .interrupt_enable_func = NULL,
            .interrupt_disable_func = NULL,
            .interrupt_set_func = NULL,
            .interrupt_get_func = NULL,
        },
#endif
#if CONFIG_MODULE_PI4IOE5V6416_ENABLED
        {
            .device_type = PI4IOE5V6416,
            .device_name = "PI4IOE5V6416",
            .output_set_func = i2c_exp_gpio_output_set_pi4ioe5v6416,
            .input_set_func = i2c_exp_gpio_input_set_pi4ioe5v6416,
            .input_get_func = i2c_exp_gpio_input_get_pi4ioe5v6416,
            .output_get_func = i2c_exp_gpio_output_get_pi4ioe5v6416,
            .interrupt_enable_func = NULL,
            .interrupt_disable_func = NULL,
            .interrupt_set_func = i2c_exp_gpio_interrupt_set_pi4ioe5v6416,
            .interrupt_get_func = i2c_exp_gpio_interrupt_get_pi4ioe5v6416,
        },
#endif
#if CONFIG_MODULE_TCA6416A_ENABLED
        {
            .device_type = TCA6416A,
            .device_name = "TCA6416A",
            .output_set_func = i2c_exp_gpio_output_set_tca6416a,
            .input_set_func = NULL,
            .input_get_func = i2c_exp_gpio_input_get_tca6416a,
            .output_get_func = i2c_exp_gpio_output_get_tca6416a,
            .interrupt_enable_func = NULL,
            .interrupt_disable_func = NULL,
            .interrupt_set_func = NULL,
            .interrupt_get_func = NULL,
        },
#endif
};

/**
 * @brief Get the number of supported IO expander devices
 */
#define IO_EXPANDER_DEVICE_COUNT (sizeof(io_expander_ops_table) / sizeof(io_expander_ops_table[0]))

/**
 * @brief Find device operations for a given expander type
 *
 * @param expander_type The IO expander device type
 * @return Pointer to device operations structure, or NULL if not found
 */
static const io_expander_device_ops_t* io_expander_get_device_ops(io_exp_type expander_type)
{
    for (uint32_t i = 0; i < IO_EXPANDER_DEVICE_COUNT; i++) {
        if (io_expander_ops_table[i].device_type == expander_type) {
            return &io_expander_ops_table[i];
        }
    }
    return NULL;
}

/**
 * \brief   Select target address for subsequent transactions on an I2C instance.
 *
 * Internal utility. Public APIs already set the target per-call.
 *
 * \param   i2c_instance  I2C controller instance (bus).
 * \param   i2c_addr      Target address to select.
 *
 * \return  IO_EXP_OK on success, or IO_EXP_ERROR_I2C_FAIL on error.
 */
static int32_t io_exp_select_address(i2c_instance_en i2c_instance, uint32_t i2c_addr)
{
    uint32_t verified_addr;

    if (io_expander_bus_init(i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_I2C_FAIL;
    }

    i2c_disable(i2c_instance);

    if (i2c_controller_set_target_address(i2c_instance, i2c_addr) != I2C_OK) {
        return IO_EXP_ERROR_I2C_FAIL;
    }

    /* Optional verification */
    if (i2c_controller_get_target_address(i2c_instance, &verified_addr) != I2C_OK) {
        return IO_EXP_ERROR_I2C_FAIL;
    }
    if (verified_addr != i2c_addr) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set target address\n");
        return IO_EXP_ERROR_I2C_FAIL;
    }
    i2c_enable(i2c_instance);

    return IO_EXP_OK;
}

/**
 * @brief Set GPIO Input via device-specific operation.
 * @details Uses the internal ops table to dispatch to the active device backend.
 * @param i2c_exp_cfg Pointer to internal expander config
 * @return io_exp_status_en IO_EXP_OK on success, error code on failure
 */
static io_exp_status_en i2c_exp_gpio_input_set(io_exp_configs *i2c_exp_cfg)
{
    /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /* Find device operations for the specified expander type */
    const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Check if set function is available */
    if (device_ops->input_set_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander set function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Call the device-specific set function */
    int32_t result = device_ops->input_set_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander set failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * @brief Set GPIO output via device-specific operation.
 * @details Uses the internal ops table to dispatch to the active device backend.
 * @param i2c_exp_cfg Pointer to internal expander config
 * @return io_exp_status_en IO_EXP_OK on success, error code on failure
 */
static io_exp_status_en i2c_exp_gpio_output_set(io_exp_configs *i2c_exp_cfg)
{
    /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /* Find device operations for the specified expander type */
    const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Check if set function is available */
    if (device_ops->output_set_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander set function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Call the device-specific set function */
    int32_t result = device_ops->output_set_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander set failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * @brief Get GPIO input via device-specific operation.
 * @details Uses the internal ops table to dispatch to the active device backend.
 * @param i2c_exp_cfg Pointer to internal expander config
 * @return io_exp_status_en IO_EXP_OK on success, error code on failure
 */
static io_exp_status_en i2c_exp_gpio_input_get(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /* Find device operations for the specified expander type */
    const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Check if get function is available */
    if (device_ops->input_get_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander get function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

    /* Call the device-specific get function */
    int32_t result = device_ops->input_get_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander get failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
  * @brief Get GPIO output state via device-specific operation.
  * @details Uses the internal ops table to dispatch to the active device backend.
  * @param i2c_exp_cfg Pointer to internal expander config
  * @return io_exp_status_en IO_EXP_OK on success, error code on failure
  */
static io_exp_status_en i2c_exp_gpio_output_get(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

     /* Find device operations for the specified expander type */
     const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Check if output get function is available */
    if (device_ops->output_get_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander output get function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Call the device-specific output get function */
    int32_t result = device_ops->output_get_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander output get failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
  * @brief Enable GPIO interrupt via device-specific operation.
  * @details Uses the internal ops table to dispatch to the active device backend.
  *
  * @param[in] i2c_exp_cfg Pointer to internal expander config
  * @return io_exp_status_en IO_EXP_OK on success, error code on failure
  * @ingroup io_expander
  */
 static io_exp_status_en i2c_exp_gpio_interrupt_enable(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /* Find device operations for the specified expander type */

    const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Check if interrupt enable function is available */
    if (device_ops->interrupt_enable_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt enable function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Call the device-specific interrupt enable function */
    int32_t result = device_ops->interrupt_enable_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt enable failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
  * @brief Disable GPIO interrupt via device-specific operation.
  * @details Uses the internal ops table to dispatch to the active device backend.
  *
  * @param[in] i2c_exp_cfg Pointer to internal expander config
  * @return io_exp_status_en IO_EXP_OK on success, error code on failure
  * @ingroup io_expander
  */
 static io_exp_status_en i2c_exp_gpio_interrupt_disable(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

     /* Find device operations for the specified expander type */
     const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Check if interrupt disable function is available */
    if (device_ops->interrupt_disable_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Call the device-specific interrupt disable function */
    int32_t result = device_ops->interrupt_disable_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
  * @brief Set GPIO interrupt via device-specific operation.
  * @details Uses the internal ops table to dispatch to the active device backend.
  *
  * @param[in] i2c_exp_cfg Pointer to internal expander config
  * @return io_exp_status_en IO_EXP_OK on success, error code on failure
  * @ingroup io_expander
  */
 static io_exp_status_en i2c_exp_gpio_interrupt_set(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

     /* Find device operations for the specified expander type */
     const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Check if interrupt disable function is available */
    if (device_ops->interrupt_set_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Call the device-specific interrupt disable function */
    int32_t result = device_ops->interrupt_set_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
  * @brief Get GPIO interrupt via device-specific operation.
  * @details Uses the internal ops table to dispatch to the active device backend.
  *
  * @param[in] i2c_exp_cfg Pointer to internal expander config
  * @return io_exp_status_en IO_EXP_OK on success, error code on failure
  * @ingroup io_expander
  */
 static io_exp_status_en i2c_exp_gpio_interrupt_get(io_exp_configs *i2c_exp_cfg)
{
     /* Validate input parameters */
    if (i2c_exp_cfg == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

     /* Find device operations for the specified expander type */
     const io_expander_device_ops_t *device_ops = io_expander_get_device_ops(i2c_exp_cfg->expander_type);
    if (device_ops == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Unsupported IO expander type: %d\n", i2c_exp_cfg->expander_type);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Check if interrupt disable function is available */
    if (device_ops->interrupt_get_func == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable function not implemented\n", device_ops->device_name);
        return IO_EXP_ERROR_UNSUPPORTED;
    }

     /* Call the device-specific interrupt disable function */
    int32_t result = device_ops->interrupt_get_func(i2c_exp_cfg);
    if (result != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s IO expander interrupt disable failed: %d\n", device_ops->device_name, result);
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief   Initialize the I2C controller once per instance (bus).
 *
 * Sets up the I2C peripheral for the specified instance with the controller
 * configuration used by the IO expander layer.
 *
 * \param   i2c_instance  I2C controller instance (bus).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_expander_bus_init(i2c_instance_en i2c_instance)
{
    i2c_status_en ret;

    if ((s_i2c_initialized_mask & (1u << (uint32_t)i2c_instance)) == 0u) {
        if ((ret = i2c_init(i2c_instance)) != I2C_OK) {
            LOG_ERROR(LOG_MOD_GENERIC, "IO_EXPANDER: Failed to init I2C Master\n");
            return IO_EXP_ERROR_I2C_FAIL;
        }
        i2c_disable(i2c_instance);
        i2c_controller_set_config(i2c_instance, &i2c_c_config);
        i2c_enable(i2c_instance);
        s_i2c_initialized_mask |= (1u << (uint32_t)i2c_instance);
    }
    return IO_EXP_OK;
}

/* ---------------------- Address-taking wrappers inlined ---------------------- */

/* ====================== Public top-level GPIO API ====================== */
/**
 * \brief   Set a GPIO output on a specific expander address.
 *
 * Selects the expander by address and sets the output value for the specified
 * GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, value, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_out_set(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_output_set(cfg);
}

/**
 * \brief   Get a GPIO OUTPUT state from a specific expander address.
 *
 * Selects the expander by address and reads back the configured output state for
 * the specified GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_out_get(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_output_get(cfg);
}

/**
 * \brief   Read a GPIO INPUT value from a specific expander address.
 *
 * Selects the expander by address and reads the input value for the specified
 * GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_get(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_input_get(cfg);
}

/**
 * \brief   Configure a GPIO as INPUT at a specific expander address.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_input_set(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_input_set(cfg);
}

/**
 * \brief   Enable GPIO interrupt for a specific expander GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_interrupt_enable(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_interrupt_enable(cfg);
}

/**
 * \brief   Disable GPIO interrupt for a specific expander GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_interrupt_disable(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_interrupt_disable(cfg);
}

/**
 * \brief   Disable GPIO interrupt for a specific expander GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_interrupt_set(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_interrupt_set(cfg);
}

/**
 * \brief   Disable GPIO interrupt for a specific expander GPIO.
 *
 * \param   cfg   Pointer to config (bus instance, type, address, gpio_id, port).
 *
 * \return  IO_EXP_OK on success, or an io_exp_status_en error code.
 */
io_exp_status_en io_exp_gpio_interrupt_get(io_exp_configs *cfg)
{
    if (cfg == NULL) {
        return IO_EXP_ERROR_INVALID_PARAM;
    }
    /* Select target device address */
    io_exp_select_address(cfg->i2c_instance, cfg->exp_slv_addr);
    return i2c_exp_gpio_interrupt_get(cfg);
}
