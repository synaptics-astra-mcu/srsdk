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


#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include <stdbool.h>
#include "gpio_registers.h"
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_gpio_driver GPIO Driver
* \addtogroup group_gpio_driver
* \{
* Driver for GPIO peripheral
*
* The GPIO driver provides functions to configure and control GPIO
* pins and ports. Features include:
* * Single-pin configuration and I/O
* * Port-level fast read/write operations
* * Interrupt configuration and status handling
* * Debounce support
*
********************************************************************************
* \section group_gpio_configuration Configuration Considerations
********************************************************************************
* To initialize and use the GPIO driver:
* - Call ::gpio_init with the appropriate port information.
* - Use ::gpio_pin_set_config to configure individual pins.
* - Use ::gpio_pin_read/::gpio_pin_write for read/write operations on specific pins.
* - Optionally, configure interrupts using ::gpio_pin_enable_int.
*
* Example usage:
* \subsubsection gpio_init
* Initialize the specified GPIO port. Enables clocks and resets registers. This
* function must be called first before any other GPIO functions are called.
* \snippet snippets/gpio_snippet.c GPIO_INIT
*
* \subsubsection gpio_pin_set_config
* Configure a single GPIO pin using provided settings.
* \snippet snippets/gpio_snippet.c GPIO_OUTPUT_CONFIG
*
* \subsubsection gpio_pin_write
* Write output value to a GPIO pin.
* \snippet snippets/gpio_snippet.c GPIO_OUTPUT_WRITE
*
* \subsubsection gpio_pin_read
* Read input value from a GPIO pin.
* \snippet snippets/gpio_snippet.c GPIO_INPUT_READ
*
* \subsubsection Example of port-level operations
* \snippet snippets/gpio_snippet.c GPIO_PORT_OPS
* 
*
********************************************************************************
* \section group_gpio_interrupts GPIO Interrupts
********************************************************************************
* The GPIO driver supports interrupt configuration on individual pins.
* Interrupts can be configured for level or edge sensitivity, and with
* optional debounce.
*
* \subsubsection Example of configuring a GPIO pin for interrupt:
* \snippet snippets/gpio_snippet.c GPIO_INPUT_CONFIG
*
* \subsubsection Example of interrupt routine on the GPIO0 pins.
* \snippet snippets/gpio_snippet.c GPIO_ISR
*
********************************************************************************
* \defgroup group_gpio_enums Enumerated Types
* \defgroup group_gpio_type_definitions Data Structures
* \defgroup group_gpio_functions Functions
* \{
* \defgroup group_gpio_general_functions General
* \defgroup group_gpio_port_functions Port Level
* \}
*/

/*******************************************************************************
*                                Enumerated Types
*******************************************************************************/
/**
 * \addtogroup group_gpio_enums
 * \{
 * \brief Enumerated Type for GPIO Driver
 */

/**
 * \brief Interrupt level or edge selection.
 */
typedef enum
{
    GPIO_INT_LEVEL_LOW  = 0,   /**< Low level or falling edge */
    GPIO_INT_LEVEL_HIGH = 1    /**< High level or rising edge */
} gpio_int_level_en;

/**
 * \brief Return status for GPIO driver.
 * 
 * This enumeration defines various return and error codes used by
 * the GPIO driver to indicate success, failure, and specific error conditions.
 */
typedef enum
{
    GPIO_OK                              = 0,      /**< Operation succeeded */
    GPIO_ERROR                           = 1,      /**< Unspecified error */
    GPIO_ERROR_BUSY                      = 2,      /**< Driver is busy */
    GPIO_ERROR_TIMEOUT                   = 3,      /**< Timeout occurred */
    GPIO_ERROR_UNSUPPORTED               = 4,      /**< Operation not supported */
    GPIO_ERROR_PARAMETER                 = 5,      /**< Parameter error */
    GPIO_ERROR_INVALID_CONFIG            = 7,      /**< Invalid Configuration */
    GPIO_ERROR_INITIALIZED               = 8,      /**< GPIO device was previously initialized */
    GPIO_ERROR_ALL_PINS_UNAVAILABLE      = 9,      /**< All pins are unavailable */
    GPIO_ERROR_PIN_NOT_IN_USE            = 10,     /**< Write/read to pin that isn't in use */
    GPIO_ERROR_PINS_MUX_NOT_GPIO         = 11,     /**< Pin/pins current mux-function isn't GPIO */
    GPIO_ERROR_ILLEGAL_DIRECTION         = 12,     /**< Pin/pins current mux-function allows pin to 
                                                        be in one direction - GPI/GPO */
    GPIO_ERROR_PIN_NOT_IN_PORT           = 13,     /**< Pin not in particular port */
    GPIO_ERROR_NOT_OUTPUT                = 14,     /**< Pin is not an output pin */
} gpio_status_en;

/** \} group_gpio_enums */

/*******************************************************************************
*                              Type definitions
*******************************************************************************/
/**
 * \addtogroup group_gpio_type_definitions
 * \{
 * \brief Data Structures for GPIO Driver
 */

/**
 * \brief Configuration for a single GPIO pin.
 *
 * This structure holds details regarding the configuration
 * of a single GPIO pin like direction and interrupts.
 */
typedef struct
{
    bool                out_en;        /**< Enable output */
    bool                int_en;        /**< Enable interrupt */
    bool                int_mask;      /**< Mask interrupt */
    bool                edge_int;      /**< Edge-sensitive if true */
    bool                both_edge_int; /**< Trigger on both edges */
    gpio_int_level_en   level;         /**< Interrupt level/edge */
    bool                debounce;      /**< Debounce enable */
} gpio_pin_config_t;

/** \} group_gpio_type_definitions */

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_gpio_general_functions
 * \{
 * \brief General Functions for GPIO Driver
 */

/*******************************************************************************
* Function Name: gpio_init
****************************************************************************//**
*
* Initialize the specified GPIO port. Enables clocks and resets registers. This
* function must be called first before any other GPIO functions are called.
*
* \param id
* GPIO Instance ID
*
* \return gpio_status_en 
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_init(gpio_instance_en id);

/*******************************************************************************
* Function Name: gpio_deinit
****************************************************************************//**
*
* Deinitialize the specified GPIO port. Disables clocks and resets registers.
*
* \param id
* GPIO Instance ID
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_deinit(gpio_instance_en id);

/*******************************************************************************
* Function Name: gpio_pin_set_config
****************************************************************************//**
*
* Configure a single GPIO pin using provided settings.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param pin_config
* Pointer to pin configuration structure (\ref gpio_pin_config_t).
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_set_config(gpio_instance_en id,
                             uint32_t pin,
                             gpio_pin_config_t *pin_config);

/*******************************************************************************
* Function Name: gpio_pin_get_config
****************************************************************************//**
*
* Retrieve current configuration of a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param pin_config
* Pointer to receive configuration (\ref gpio_pin_config_t).
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_get_config(gpio_instance_en id,
                                 uint32_t pin,
                                 gpio_pin_config_t *pin_config);

/*******************************************************************************
* Function Name: gpio_pin_write
****************************************************************************//**
*
* Write output value to a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param out
* Value to write (0 or 1).
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_write(gpio_instance_en id,
                            uint32_t pin,
                            uint32_t out);

/*******************************************************************************
* Function Name: gpio_pin_read
****************************************************************************//**
*
* Read input value from a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param out
* Pin input value (0 or 1).
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/
gpio_status_en gpio_pin_read(gpio_instance_en id,
                       uint32_t pin, uint32_t *out);

/*******************************************************************************
* Function Name: gpio_pin_enable_int
****************************************************************************//**
*
* Enable or disable interrupt on a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param enable
* True to enable, false to disable.
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_enable_int(gpio_instance_en id,
                                 uint32_t pin,
                                 bool enable);

/*******************************************************************************
* Function Name: gpio_pin_mask_int
****************************************************************************//**
*
* Mask or unmask interrupt on a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param enable
* True to mask, false to unmask.
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_mask_int(gpio_instance_en id,
                               uint32_t pin,
                               bool enable);

/*******************************************************************************
* Function Name: gpio_pin_clear_int
****************************************************************************//**
*
* Clear pending interrupt on a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
gpio_status_en gpio_pin_clear_int(gpio_instance_en id,
                                uint32_t pin);

/*******************************************************************************
* Function Name: gpio_get_pin_int_stat
****************************************************************************//**
*
* Get interrupt status for a GPIO pin.
*
* \param id
* GPIO Instance ID
*
* \param pin
* GPIO pin mask.
*
* \param raw
* True for raw status, false for masked.
*
* \param stat
* True if interrupt active.
*
* \return gpio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/
gpio_status_en gpio_get_pin_int_stat(gpio_instance_en id,
                           uint32_t pin,
                           bool raw, bool *stat);
/** \} group_gpio_general_functions */

/**
 * \addtogroup group_gpio_port_functions
 * \{
 * \brief Port level functions for GPIO driver
 */

/*******************************************************************************
* Function Name: gpio_port_write
****************************************************************************//**
*
* Write values to all GPIO pins in a port (outputs only).
*
* \param id
* GPIO Instance ID
*
* \param mask
* Output values mask.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_write(gpio_instance_en id, 
                                        uint32_t mask)
{
    GPIO_SWPORTA_DR(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_read
****************************************************************************//**
*
* Read input values of all GPIO pins in a port.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Input values mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_read(gpio_instance_en id)
{
    return GPIO_EXT_PORTA(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_direction
****************************************************************************//**
*
* Set direction for GPIO port pins (1=output, 0=input).
*
* \param id
* GPIO Instance ID
*
* \param mask
* Direction mask.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_direction(gpio_instance_en id, 
                                            uint32_t mask)
{
    GPIO_SWPORTA_DDR(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_direction
****************************************************************************//**
*
* Get direction mask of GPIO port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Direction mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_direction(gpio_instance_en id)
{
    return GPIO_SWPORTA_DDR(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_int_enable
****************************************************************************//**
*
* Enable interrupt generation on selected port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to enable interrupts on.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_int_enable(gpio_instance_en id, 
                                            uint32_t mask)
{
    GPIO_INTEN(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_int_enable
****************************************************************************//**
*
* Get interrupt enable mask for a port.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Interrupt enable mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_enable(gpio_instance_en id)
{
    return GPIO_INTEN(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_int_mask
****************************************************************************//**
*
* Mask interrupts on selected port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to mask interrupts on.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_int_mask(gpio_instance_en id, 
                                            uint32_t mask)
{
    GPIO_INTMASK(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_int_mask
****************************************************************************//**
*
* Get interrupt mask for a port.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Interrupt mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_mask(gpio_instance_en id)
{
    return GPIO_INTMASK(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_int_type
****************************************************************************//**
*
* Set interrupt type (edge or level) for port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to configure.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_int_type(gpio_instance_en id, 
                                            uint32_t mask)
{
    GPIO_INTTYPE_LEVEL(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_int_type
****************************************************************************//**
*
* Get interrupt type for port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Interrupt type mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_type(gpio_instance_en id)
{
    return GPIO_INTTYPE_LEVEL(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_int_bothedge
****************************************************************************//**
*
* Enable both-edge triggering for port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to configure.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_int_bothedge(gpio_instance_en id, 
                                                uint32_t mask)
{
    GPIO_INT_BOTHEDGE(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_int_bothedge
****************************************************************************//**
*
* Get both-edge interrupt configuration for port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Both-edge configuration mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_bothedge(gpio_instance_en id)
{
    return GPIO_INT_BOTHEDGE(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_int_polarity
****************************************************************************//**
*
* Set polarity (active high or low) for port pin interrupts.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to configure.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_int_polarity(gpio_instance_en id, 
                                        uint32_t mask)
{
    GPIO_INT_POLARITY(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_int_polarity
****************************************************************************//**
*
* Get polarity configuration for port pin interrupts.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Polarity mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_polarity(gpio_instance_en id)
{
    return GPIO_INT_POLARITY(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_get_int_status
****************************************************************************//**
*
* Get masked interrupt status for port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Masked interrupt status.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_int_status(gpio_instance_en id)
{
    return GPIO_INTSTATUS(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_get_rawint_status
****************************************************************************//**
*
* Get raw interrupt status for port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Raw interrupt status.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_rawint_status(gpio_instance_en id)
{
    return GPIO_RAW_INTSTATUS(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_port_set_debounce
****************************************************************************//**
*
* Enable debounce on selected port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to debounce.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_port_set_debounce(gpio_instance_en id, uint32_t mask)
{
    GPIO_DEBOUNCE(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}

/*******************************************************************************
* Function Name: gpio_port_get_debounce
****************************************************************************//**
*
* Get debounce configuration for port pins.
*
* \param id
* GPIO Instance ID
*
* \return uint32_t
* Debounce mask.
*******************************************************************************/
__STATIC_INLINE uint32_t gpio_port_get_debounce(gpio_instance_en id)
{
    return GPIO_DEBOUNCE(GPIO_BASE_ADDR_FROM_ID(id));
}

/*******************************************************************************
* Function Name: gpio_clear_edge_int
****************************************************************************//**
*
* Clear edge-sensitive interrupts on selected port pins.
*
* \param id
* GPIO Instance ID
*
* \param mask
* Pins to clear edge interrupts on.
*
* \return void
*
*******************************************************************************/
__STATIC_INLINE void gpio_clear_edge_int(gpio_instance_en id, 
                                        uint32_t mask)
{
    GPIO_PORTA_EOI(GPIO_BASE_ADDR_FROM_ID(id)) = mask;
}
/** \} group_gpio_port_functions */

/** \} group_gpio_driver */

#endif /* GPIO_DRIVER_H */