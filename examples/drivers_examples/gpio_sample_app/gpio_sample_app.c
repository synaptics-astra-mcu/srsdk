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
 * \file    gpio_sample_app.c
 * \brief	This file contains a sample application for GPIO driver
 */

#include "gpio_sample_app.h"
#include "logger.h"
#include "gpio.h"
#include "dev_common.h"
#include "pinmux.h"

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/

#define GPIO_PIN_TEST_COUNT               4                      /* Number of GPIO pins to test */

#define DEFAULT_STACK_DEPTH               (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY          (tskIDLE_PRIORITY + 1)

/*******************************************************************************
*                           Variable Declarations
*******************************************************************************/
StackType_t  gpio_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t gpio_sample_app_taskdef;

static uint32_t rc;                                             /* Variable for return check */
static const uint32_t test_pins_0[GPIO_PIN_TEST_COUNT] = {      /* Array of test pins */
    GPIO_0,
    GPIO_1,
    GPIO_2,
    GPIO_3
};
uint32_t test_int_pin = GPIO_20;
uint32_t test_int_pin_1 = GPIO_44;
uint32_t isr_event_0 = 0, isr_event_1 = 0;                      /* Flag for handling interrupts */ 

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/

/**
 * \brief	Interrupt service routine (ISR) for GPIO module 0
 *
 * \return	none
 */
ISR_CODE void PERIF_GPIO0_Handler(void)
{
    gpio_pin_clear_int(GPIO_PORT0, test_int_pin);
    
    if ((rc = gpio_pin_enable_int(GPIO_PORT0, test_int_pin, false)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int(false) failed in PERIF_GPIO0_Handler"
                                 " for Port 0 with %d\n", rc);
        return;
    }
    NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn);
    NVIC_DisableIRQ(PERIF_GPIO0_IRQn);  /* Handled and cleared Interrupts */

    isr_event_0 = 1;     /* Flag is set */
    LOG_INFO(LOG_MOD_GPIO, "Interrupt handled and flag set to: %d\n", isr_event_0);
    return;
}

/**
 * \brief	Interrupt service routine (ISR) for GPIO module 1
 *
 * \return	none
 */
ISR_CODE void PERIF_GPIO1_Handler(void)
{
    gpio_pin_clear_int(GPIO_PORT1, test_int_pin_1);
    
    if ((rc = gpio_pin_enable_int(GPIO_PORT1, test_int_pin_1, false)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int(false) in PERIF_GPIO1_Handler failed"
                                 " for Port 1 with %d\n", rc);
        return;
    }
    NVIC_ClearPendingIRQ(PERIF_GPIO1_IRQn);
    NVIC_DisableIRQ(PERIF_GPIO1_IRQn);  /* Handled and cleared Interrupts */

    isr_event_1 = 1;     /* Flag is set */
    LOG_INFO(LOG_MOD_GPIO, "Interrupt handled and flag set to: %d\n", isr_event_1);
    return;
}

/**
 * \brief   Test pin configuration functions
 * 
 * \details The API demonstarts basic set and get functionalities 
 * of the GPIO pin configurations.
 * \return  Success/error status
 */
uint32_t gpio_sample_pin_config(void)
{
    gpio_pin_config_t pin_cfg, read_cfg;
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin configuration: start\n");
    
    /* Configure a pin as output */
    pin_cfg.out_en        = GPIO_SAMPLE_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_SAMPLE_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_SAMPLE_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_SAMPLE_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_SAMPLE_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_SAMPLE_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_SAMPLE_DEBOUNCE_FALSE;
    
    if ((rc = gpio_pin_set_config(GPIO_PORT0, test_pins_0[0], &pin_cfg)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() failed for Port 0 with %d\n", rc);
        return GPIO_ERROR;
    }
    
    /* Read back the configuration and verify */
    if ((rc = gpio_pin_get_config(GPIO_PORT0, test_pins_0[0], &read_cfg)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_get_config() failed for Port 0 with %d\n", rc);
        return GPIO_ERROR;
    }
    
    /* Verify configuration settings match */
    if (read_cfg.out_en != pin_cfg.out_en ||
        read_cfg.int_en != pin_cfg.int_en ||
        read_cfg.int_mask != pin_cfg.int_mask ||
        read_cfg.edge_int != pin_cfg.edge_int ||
        read_cfg.both_edge_int != pin_cfg.both_edge_int ||
        read_cfg.level != pin_cfg.level ||
        read_cfg.debounce != pin_cfg.debounce) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "Configuration mismatch detected for port 0!\n");
        return GPIO_ERROR;
    }

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin configuration: success\n");
    return GPIO_OK;
}

/**
 * \brief   Test GPIO pin read/write operations
 * 
 * \details The API demonstrates the GPIO pin read 
 * and write functionalities
 * \return  Success/error status
 */
uint32_t gpio_sample_pin_io(void)
{
    uint32_t pin_value;
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin I/O: start\n");
    
    /* Configure test pins as outputs */
    gpio_pin_config_t pin_cfg;

    pin_cfg.out_en        = GPIO_SAMPLE_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_SAMPLE_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_SAMPLE_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_SAMPLE_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_SAMPLE_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_SAMPLE_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_SAMPLE_DEBOUNCE_FALSE;
    
    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) 
    {
        if ((rc = gpio_pin_set_config(GPIO_PORT0, test_pins_0[i], &pin_cfg)) != GPIO_OK) 
	{
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for pin %d failed"
                                    " for Port 0 with %d\n", i, rc);
            return GPIO_ERROR;
        }
    }
    
    /* Write high and read back for each pin */
    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) 
    {
        /* Write high */
        if ((rc = gpio_pin_write(GPIO_PORT0, test_pins_0[i], 1)) != GPIO_OK) 
	    {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_write() for pin %d failed"
                                     "for Port 0 with %d\n", i, rc);
            return GPIO_ERROR;
        }
        
        /* Read back */
        if ((rc = gpio_pin_read(GPIO_PORT0, test_pins_0[i], &pin_value)) != GPIO_OK)
        {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_read() for pin %d failed"
                                     "for Port 0 with %d\n", i, rc);
            return GPIO_ERROR;
        }
        LOG_INFO(LOG_MOD_GPIO, "Pin %d read back value for port 0: %d\n", i, pin_value);
        
    }
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin I/O: success\n");
    return GPIO_OK;
}

/**
 * \brief   Test GPIO port-level operations
 * 
 * \details The API demonstrates the GPIO port read
 * and write functionalities
 * \return  Success/error status
 */
uint32_t gpio_sample_port_io(void)
{
    uint32_t itr, out, rc, dir_mask, port_value = 0, test_mask = 0;
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port operations: start\n");
    
    /* Create a mask for testing pins */
    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) 
    {
        test_mask |= test_pins_0[i];
    }
    
    /* Set direction as output for test pins */
    gpio_port_set_direction(GPIO_PORT0, test_mask);
    
    /* Read back direction and verify */
    dir_mask = gpio_port_get_direction(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Direction mask for Port 0 : 0x%X\n", dir_mask);
    
    /* Write test pattern to port */
    gpio_port_write(GPIO_PORT0, test_mask);
    
    /* Read back port value and verify */
    for(itr = 0; itr < GPIO_PIN_TEST_COUNT; itr++)
    {
        rc = gpio_pin_read(0,test_pins_0[itr],&out);
        port_value = ((port_value << 1) | out);
    }
    LOG_INFO(LOG_MOD_GPIO, "Port read value for Port 0 : 0x%X\n", port_value);

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port operations: success\n");
    return GPIO_OK;
}

/**
 * \brief   Test GPIO interrupt operations
 * 
 * \details The API demonstrates the GPIO interrupt
 * operations along with a sample service routine.
 * \return  Success/error status
 */
uint32_t gpio_sample_interrupt(void)
{
    gpio_pin_config_t pin_cfg;
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO interrupts: start\n");
    
    /* Configure pin */
    pin_cfg.out_en        = GPIO_SAMPLE_OUT_EN_FALSE;
    pin_cfg.int_en        = GPIO_SAMPLE_INT_EN_TRUE;
    pin_cfg.int_mask      = GPIO_SAMPLE_INT_MASK_FALSE;
    pin_cfg.edge_int      = GPIO_SAMPLE_EDGE_INT_TRUE;
    pin_cfg.both_edge_int = GPIO_SAMPLE_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_SAMPLE_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_SAMPLE_DEBOUNCE_FALSE;
    
    if ((rc = gpio_pin_set_config(GPIO_PORT1, test_int_pin_1, &pin_cfg)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for interrupt pin"
                                 " failed for Port 1 with %d\n", rc);
        return GPIO_ERROR;
    }
    
    /* Test interrupt enable/disable */
    if ((rc = gpio_pin_enable_int(GPIO_PORT1, test_int_pin_1, true)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int(true) failed"
                                " for Port 1 with %d\n", rc);
        return GPIO_ERROR;
    }
    NVIC_EnableIRQ(PERIF_GPIO1_IRQn);  /* Enable and Trigger Interrupt */

    vTaskDelay(1);

    while(isr_event_1 == 0);             /* Wait till the interrupt is handled by the ISR
                                        * and the flag is set */
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO interrupts: success\n");
    return GPIO_OK;
}

/**
 * \brief   Test port-level interrupt configuration
 * 
 * \details The API demonstrates the GPIO port interrupt
 * operations
 * \return  Success/error status
 */
uint32_t gpio_sample_port_interrupt(void)
{
    uint32_t mask;
    gpio_pin_config_t pin_cfg;

    /* Configure pin */
    pin_cfg.out_en        = GPIO_SAMPLE_OUT_EN_FALSE;
    pin_cfg.int_en        = GPIO_SAMPLE_INT_EN_TRUE;
    pin_cfg.int_mask      = GPIO_SAMPLE_INT_MASK_FALSE;
    pin_cfg.edge_int      = GPIO_SAMPLE_EDGE_INT_TRUE;
    pin_cfg.both_edge_int = GPIO_SAMPLE_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_SAMPLE_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_SAMPLE_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(GPIO_PORT0, test_int_pin, &pin_cfg)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for interrupt pin"
                                 " failed for Port 0 with %d\n", rc);
        return GPIO_ERROR;
    }
    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port interrupt config: start\n");
    
    /* Configure port interrupt settings */
    gpio_port_set_int_mask(GPIO_PORT0, test_int_pin);
    mask = gpio_port_get_int_mask(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt mask for Port 0 : 0x%X\n", mask);
    
    gpio_port_set_int_type(GPIO_PORT0, test_int_pin);
    mask = gpio_port_get_int_type(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt type mask for Port 0 : 0x%X\n", mask);
    
    gpio_port_set_int_bothedge(GPIO_PORT0, test_int_pin);
    mask = gpio_port_get_int_bothedge(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Both edge mask for Port 0 : 0x%X\n", mask);
    
    gpio_port_set_int_polarity(GPIO_PORT0, test_int_pin);
    mask = gpio_port_get_int_polarity(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Polarity mask for Port 0 : 0x%X\n", mask);
    
    gpio_port_set_int_enable(GPIO_PORT0, test_int_pin);
    mask = gpio_port_get_int_enable(GPIO_PORT0);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt enable mask for Port 0 : 0x%X\n", mask);
    NVIC_EnableIRQ(PERIF_GPIO0_IRQn);  /* Enable and Trigger Interrupt */

    vTaskDelay(1);

    while(isr_event_0 == 0);             /* Wait till the interrupt is handled by the ISR
                                        * and the flag is set */    
    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port interrupt config: success\n");
    return GPIO_OK;
}

/**
 * \brief   Main function for the GPIO sample application
 * \return  None
 */
void gpio_sample_app_main(void)
{
    /* Pinmux configurations */
    // Electrical config 
    static pinmux_elec_config_t elec_cfg_gpio = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = true,
        .enable_schmitt_trig = false,
    };
    static pinmux_config_all_t cfg_gpio_pins=
    {
        .pin_name    = SPI_SLV_MISO,
        .elec_config = &elec_cfg_gpio,
        .function    = SPI_SLV_MISO__GPIO0,
    };
 
    /* GPIO0 */
    pinmux_config_all(&cfg_gpio_pins);
 
    /* GPIO1 */
    cfg_gpio_pins.pin_name = SPI_SLV_MOSI;
    cfg_gpio_pins.function = SPI_SLV_MOSI__AON_GPI0;
    pinmux_config_all(&cfg_gpio_pins);
 
    /* GPIO2 */
    cfg_gpio_pins.pin_name = SPI_SLV_CLK;
    cfg_gpio_pins.function = SPI_SLV_CLK__AON_GPO1;
    pinmux_config_all(&cfg_gpio_pins);
 
    /* GPIO3 */
    cfg_gpio_pins.pin_name = SPI_SLV_CS;
    cfg_gpio_pins.function = SPI_SLV_CS__GPIO3;
    pinmux_config_all(&cfg_gpio_pins);
 
    /* GPIO20 */
    cfg_gpio_pins.pin_name = I2S_DI;
    cfg_gpio_pins.function = I2S_DI__GPIO20;
    pinmux_config_all(&cfg_gpio_pins);
 
    /* GPIO44 */
    cfg_gpio_pins.pin_name = I2C_SLV_SDA;
    cfg_gpio_pins.function = I2C_SLV_SDA__GPIO44;
    pinmux_config_all(&cfg_gpio_pins);

    LOG_INFO(LOG_MOD_GPIO, "Starting GPIO Sample App!\n");

    if ((rc = gpio_init(GPIO_PORT0)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_init(GPIO_PORT0) failed with %d\n", rc);
    }

    if ((rc = gpio_init(GPIO_PORT1)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_init(GPIO_PORT1) failed with %d\n", rc);
    }

    if ((rc = gpio_sample_pin_config()) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_sample_pin_config() failed! rc = %d\n", rc);
    }

    if ((rc = gpio_sample_pin_io()) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_sample_pin_io() failed! rc = %d\n", rc);
    }

    if ((rc = gpio_sample_port_io()) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_sample_port_io() failed! rc = %d\n", rc);
    }

    if ((rc = gpio_sample_interrupt()) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_sample_interrupt() failed! rc = %d\n", rc);
    }

    if ((rc = gpio_sample_port_interrupt()) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_sample_port_interrupt() failed! rc = %d\n", rc);
    }

    if ((rc = gpio_deinit(GPIO_PORT0)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_deinit(GPIO_PORT0) failed with %d\n", rc);
    }

    if ((rc = gpio_deinit(GPIO_PORT1)) != GPIO_OK) 
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_deinit(GPIO_PORT1) failed with %d\n", rc);
    }

    LOG_INFO(LOG_MOD_GPIO, "GPIO Sample App Completed!\n");

    vTaskDelete(NULL);
}

/**
 * \brief   Function to create task and call main function of the GPIO sample app
 * \return  None
 */
void gpio_sample_app_start(void){
    xTaskCreateStatic((void*)gpio_sample_app_main,      /* Task function */
                        "GPIO Sample APP",              /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,   		/* Stack depth (in words) */
                        NULL,                 		/* Task parameter */
                        UC_MANAGER_TASK_PRIORITY,	/* Task priority */
                        gpio_sample_app_stack,          /* Stack buffer */
                        &gpio_sample_app_taskdef	/* Task control block (TCB) */
                    );
}
