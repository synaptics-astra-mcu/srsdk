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


/*
 * \file    gpio.c
 *
 * \brief   This file contains API and local functions of the generic GPIO driver
 *
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stddef.h>
#include "gpio.h"

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

/**
 * \brief Configuration for a single GPIO port.
 *
 * This structure holds information of a GPIO module
 * including its base address and mask of all pins.
 */
typedef struct {
    GPIO_REG_Type *base_address;        /**< GPIO base address */
    uint32_t pins_mask;                 /**< Mask of all pins in GPIO port */
} gpio_ctx_t;

/*******************************************************************************
*                            Variable declarations
*******************************************************************************/

#define GPIO_CTX(id, BASE, PINS_MASK)                \
static gpio_ctx_t ctx_##id = {                       \
    .base_address = (GPIO_REG_Type *)(BASE),         \
    .pins_mask = (PINS_MASK)                         \
};
SOC_GPIO_LIST
#undef GPIO_CTX

static gpio_ctx_t * const gpio_ctx_map[GPIO_COUNT] = {
    #define GPIO_CTX(id, BASE, PINS_MASK) (&ctx_##id),
    SOC_GPIO_LIST
    #undef GPIO_CTX
};

/*******************************************************************************
*                             Function Definitions
*******************************************************************************/

/**
 * \brief Retrieves the GPIO context structure for the specified GPIO instance.
 * \param id GPIO Instance ID.
 * \return Pointer to the corresponding GPIO context, or NULL if the index is invalid.
 */
__STATIC_INLINE gpio_ctx_t *get_gpio_ctx(gpio_instance_en id)
{
    return gpio_ctx_map[id];
}

/**
 * \brief Checks if pin is in GPIO port.
 * \param mask pin mask for the GPIO port.
 * \param pin  pin number.
 * \return uint32_t
 */
__STATIC_INLINE bool is_pin_in_port(uint32_t mask, uint32_t pin)
{
    return !!(mask & pin);
}

/**
 * \brief Resets all the registers.
 * \param base_address base address of GPIO module.
 */
__STATIC_INLINE void register_reset(GPIO_REG_Type *base_address)
{
    GPIO_SWPORTA_DR(base_address)    = 0;
    GPIO_SWPORTA_DDR(base_address)   = 0;
    GPIO_INTEN(base_address)         = 0;
    GPIO_INTMASK(base_address)       = 0;
    GPIO_INTTYPE_LEVEL(base_address) = 0;
    GPIO_INT_BOTHEDGE(base_address)  = 0;
    GPIO_DEBOUNCE(base_address)      = 0;
    GPIO_PORTA_EOI(base_address)     = 0xFFFFFFFF;
    GPIO_INT_POLARITY(base_address)  = 0;
}

/**
 * \brief Reads the DDR register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_ddr_reg_read(GPIO_REG_Type* base_address, uint32_t mask)
{
    return !!(GPIO_SWPORTA_DDR(base_address) & mask);
}

/**
 * \brief Writes to the SWPORT_DR register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_dr_reg_write(GPIO_REG_Type *base_address, uint32_t mask, uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_SWPORTA_DR(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_SWPORTA_DR(base_address) = temp_val;
}

/**
 * \brief Writes to the SWPORT_DDR register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_ddr_reg_write(GPIO_REG_Type *base_address, uint32_t mask, uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_SWPORTA_DDR(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_SWPORTA_DDR(base_address) = temp_val;
}

/**
 * \brief Writes to the INTEN register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_int_en_reg_write(GPIO_REG_Type *base_address, uint32_t mask,
					   uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_INTEN(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_INTEN(base_address) = temp_val;
}

/**
 * \brief Writes to the INTMASK register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_int_msk_reg_write(GPIO_REG_Type *base_address,
					    uint32_t mask,
					    uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_INTMASK(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_INTMASK(base_address) = temp_val;
}

/**
 * \brief Writes to the INTTYPE_LEVEL register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_int_type_reg_write(GPIO_REG_Type *base_address,
					     uint32_t mask,
					     uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_INTTYPE_LEVEL(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_INTTYPE_LEVEL(base_address) = temp_val;
}

/**
 * \brief Writes to the INT_BOTHEDGE register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_both_edge_reg_write(GPIO_REG_Type *base_address,
					      uint32_t mask,
					      uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_INT_BOTHEDGE(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_INT_BOTHEDGE(base_address) = temp_val;
}

/**
 * \brief Writes to the DEBOUNCE register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_debounce_reg_write(GPIO_REG_Type *base_address,
					     uint32_t mask,
					     uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_DEBOUNCE(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_DEBOUNCE(base_address) = temp_val;
}

/**
 * \brief Writes to the INT_POLARITY register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \param value to be written
 * \return void
 */
__STATIC_INLINE void gpio_int_polarity_reg_write(GPIO_REG_Type *base_address,
						 uint32_t mask,
						 uint32_t value)
{
    uint32_t temp_val;
    
    temp_val = GPIO_INT_POLARITY(base_address);
    if (value) {
        temp_val |= mask;
    } else {
        temp_val &= ~mask;
    }

    GPIO_INT_POLARITY(base_address) = temp_val;
}

/**
 * \brief Writes to the PORT_EOI register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return void
 */
__STATIC_INLINE void gpio_clr_int_reg_write(GPIO_REG_Type *base_address,
					    uint32_t mask)
{
    GPIO_PORTA_EOI(base_address) = mask;
}

/**
 * \brief Reads the INTEN register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_int_en_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INTEN(base_address) & mask);
}

/**
 * \brief Reads the INTMASK register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_int_msk_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INTMASK(base_address) & mask);
}

/**
 * \brief Reads the INTTYPE_LEVEL register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_int_type_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INTTYPE_LEVEL(base_address) & mask);
}

/**
 * \brief Reads the INT_BOTHEDGE register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_both_edge_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INT_BOTHEDGE(base_address) & mask);
}

/**
 * \brief Reads the DEBOUNCE register
 *
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_debounce_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_DEBOUNCE(base_address) & mask);
}

/**
 * \brief Reads the INT_POLARITY register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_int_polarity_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INT_POLARITY(base_address) & mask);
}

/**
 * \brief Reads the INTSTATUS register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_int_stat_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_INTSTATUS(base_address) & mask);
}

/**
 * \brief Reads the RAW_INTSTATUS register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return bool
 */
__STATIC_INLINE bool gpio_raw_int_stat_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_RAW_INTSTATUS(base_address) & mask);
}

/**
 * \brief Reads the SWPORT_DR register
 * \param base_address base address of GPIO module.
 * \param mask bitmask of pin
 * \return uint32_t
 */
__STATIC_INLINE uint32_t gpio_dr_reg_read(GPIO_REG_Type *base_address, uint32_t mask)
{
    return !!(GPIO_SWPORTA_DR(base_address) & mask);
}

/**
 * \brief Checks if GPIO pin is output pin
 * \param base_address base address of GPIO module
 * \param pin GPIO pin
 * \return uint32_t
 */
__STATIC_INLINE uint32_t gpio_pin_is_output(GPIO_REG_Type *base_address, uint32_t pin)
{
    uint32_t out_check;
    
    out_check = gpio_ddr_reg_read(base_address, pin);
    return out_check;
}

/*******************************************************************************
*                               API Functions
*******************************************************************************/

/**
* \brief Configure a single GPIO pin using provided settings.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param pin_config Pointer to pin configuration structure (\ref gpio_pin_config_t)
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_set_config(gpio_instance_en id, uint32_t pin, gpio_pin_config_t *pin_config)
{
    if (pin_config == NULL) {
        return GPIO_ERROR_INVALID_CONFIG;
    }

    gpio_ctx_t *ctx = get_gpio_ctx(id);

    if (!ctx) {
        return GPIO_ERROR_PARAMETER;
    }

    uint32_t rc;
    
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }
    
    gpio_ddr_reg_write(ctx->base_address, pin, pin_config->out_en);
    gpio_int_en_reg_write(ctx->base_address, pin, pin_config->int_en);
    gpio_int_msk_reg_write(ctx->base_address, pin, pin_config->int_mask);
    gpio_int_type_reg_write(ctx->base_address, pin, pin_config->edge_int);
    gpio_both_edge_reg_write(ctx->base_address, pin, pin_config->both_edge_int);
    gpio_debounce_reg_write(ctx->base_address, pin, pin_config->debounce);

    if (pin_config->level == 0 || pin_config->level == 1) {
        gpio_int_polarity_reg_write(ctx->base_address, pin, pin_config->level);
    } else {
        return GPIO_ERROR_INVALID_CONFIG;
    }

    return GPIO_OK;
}

/** 
* \brief Retrieve current configuration of a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param pin_config Pointer to receive configuration (\ref gpio_pin_config_t)
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_get_config(gpio_instance_en id, uint32_t pin, gpio_pin_config_t * pin_config)
{
    if (pin_config == NULL) {
        return GPIO_ERROR_INVALID_CONFIG;
    }

    gpio_ctx_t *ctx = get_gpio_ctx(id);

    if (!ctx) {
        return GPIO_ERROR_PARAMETER;
    }

    uint32_t rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    pin_config->out_en        = gpio_ddr_reg_read(ctx->base_address, pin);
    pin_config->int_en        = gpio_int_en_reg_read(ctx->base_address, pin);
    pin_config->int_mask      = gpio_int_msk_reg_read(ctx->base_address, pin);
    pin_config->edge_int      = gpio_int_type_reg_read(ctx->base_address, pin);
    pin_config->both_edge_int = gpio_both_edge_reg_read(ctx->base_address, pin);
    pin_config->debounce      = gpio_debounce_reg_read(ctx->base_address, pin);
    pin_config->level         = gpio_int_polarity_reg_read(ctx->base_address, pin);
    
    return GPIO_OK;
}

/** 
* \brief Write output value to a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param out Value to write (0 or 1)
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_write(gpio_instance_en id, uint32_t pin, uint32_t out)
{
    uint32_t rc;
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    gpio_dr_reg_write(ctx->base_address, pin, out);
    
    return GPIO_OK;
}

/** 
* \brief Read input value from a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param out Pin input value (0 or 1)
* \return gpio_status_en
*/
gpio_status_en gpio_pin_read(gpio_instance_en id, uint32_t pin, uint32_t *out)
{
    uint32_t rc;
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    uint8_t ddr = gpio_ddr_reg_read(ctx->base_address, pin);
    *out = ddr ? gpio_dr_reg_read(ctx->base_address, pin) : !!(GPIO_EXT_PORTA(ctx->base_address) & pin);
    
    return GPIO_OK;
}

/** 
* \brief Enable or disable interrupt on a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param enable True to enable, false to disable
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_enable_int(gpio_instance_en id, uint32_t pin, bool enable)
{
    uint32_t rc;
    
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }
    gpio_int_en_reg_write(ctx->base_address, pin, enable);
    return GPIO_OK;
}

/** 
* \brief Mask or unmask interrupt on a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param enable True to mask, false to unmask
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_mask_int(gpio_instance_en id, uint32_t pin, bool enable)
{
    uint32_t rc;
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    gpio_int_msk_reg_write(ctx->base_address, pin, enable);
    return GPIO_OK;
}

/** 
* \brief Clear pending interrupt on a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \return gpio_status_en 
*/
gpio_status_en gpio_pin_clear_int(gpio_instance_en id, uint32_t pin)
{
    uint32_t rc;
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    
    rc = is_pin_in_port(ctx->pins_mask, pin);

    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    gpio_clr_int_reg_write(ctx->base_address, pin);
    return GPIO_OK;
}

/** 
* \brief Get interrupt status for a GPIO pin.
* \param id GPIO Instance ID
* \param pin GPIO pin mask
* \param raw True for raw status, false for masked
* \param stat True if interrupt active
* \return gpio_status_en 
*/
gpio_status_en gpio_get_pin_int_stat(gpio_instance_en id, uint32_t pin, bool raw, bool *stat)
{
    uint32_t rc;
    gpio_ctx_t *ctx = get_gpio_ctx(id);
    rc = is_pin_in_port(ctx->pins_mask, pin);
    if (rc == 0) {
        return GPIO_ERROR_PIN_NOT_IN_PORT;
    }

    if (raw) {
        *stat = gpio_raw_int_stat_reg_read(ctx->base_address, pin);
        return GPIO_OK;
    } else {
        *stat = gpio_int_msk_reg_read(ctx->base_address, pin);
        return GPIO_OK;
    }
}

/*
 * \brief Initialize the specified GPIO port. Enables clocks and resets registers.
 * \param id GPIO Instance ID
 * \return gpio_status_en
 */
gpio_status_en gpio_init(gpio_instance_en id)
{
    gpio_ctx_t *ctx = get_gpio_ctx(id);

    if (!ctx) {
        return GPIO_ERROR_PARAMETER;
    }

    gpio_soc_init(id);
    
    register_reset(ctx->base_address);
    return GPIO_OK;
}

/** 
* \brief Deinitialize the specified GPIO port. Disables clocks and resets registers.
* \param id GPIO Instance ID
* \return gpio_status_en 
*/
gpio_status_en gpio_deinit(gpio_instance_en id)
{
    uint32_t mask_all = 0xFFFFFFFF;
    
    gpio_ctx_t *ctx = get_gpio_ctx(id);

    if (!ctx) {
        return GPIO_ERROR_PARAMETER;
    }
    
    gpio_clr_int_reg_write(ctx->base_address, mask_all);
    gpio_soc_deinit(id);
    
    return GPIO_OK;
}
