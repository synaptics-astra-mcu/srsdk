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
 * \file gpio_test.c
 *
 * \brief	This file contains functions to unit test the GPIO driver
 * \details The tests are divided into 2 types:
 *          positive tests - check functionality, expected to pass
 *          negative tests - check error conditions, expected to fail
 *          extended tests - check extended fumtionality expected to pass
 */


//****************************** Include files *********************************

#include "Driver_Common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hal_common.h"
#include "hal_common_internal.h"
#include "logger.h"
#include "gpio.h"
#include "gpio_test.h"
#include "board.h"
#include "syna_device.h"
#include "pinmux.h"
#include "clk.h"


/*******************************************************************************
*                           Variable Declarations
*******************************************************************************/
StackType_t  gpio_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t gpio_sample_app_taskdef;
StackType_t  gpio_toggle_stack[DEFAULT_STACK_DEPTH];
StaticTask_t gpio_toggle_taskdef;
StackType_t  extended_test_stack[DEFAULT_STACK_DEPTH];
StaticTask_t extended_test_taskdef;
TaskHandle_t test_task_handle;
TaskHandle_t toggle_task_handle;
TaskHandle_t five_pin_test_task_handle;
TaskHandle_t dap_toggle_test_handle;
const TickType_t timeout_ticks = pdMS_TO_TICKS(2000);

const bool toggle_pattern[TOGGLE_COUNT] = {1, 0, 1, 0};
volatile uint8_t test_index = 0;
static const uint32_t test_pins_0[GPIO_PIN_TEST_COUNT] = {      /* Array of test pins */
    GPIO_0,
    GPIO_1,
    GPIO_2,
    GPIO_3
};

static const uint32_t test_pins_1[GPIO_PIN_TEST_COUNT] = {      /* Array of test pins */
    GPIO_34,
    GPIO_35,
    GPIO_38,
    GPIO_39
};

/* extended toggle test write pins */
static const uint32_t test_port0_pins_5_write[FIVE_PIN_TOGGLE] = {
    GPIO_15,
    GPIO_16,
    GPIO_17,
    GPIO_18,
    GPIO_19,
    };
static const pinmux_pin_name_en test_port0_pins_5_write_name[FIVE_PIN_TOGGLE] = {
    I2C0_MS_SCL,
    I2C0_MS_SDA,
    I2S_BCLK,
    I2S_FSYNC,
    I2S_DO,
};
static const pinmux_functions_en test_port0_pins_5_write_function[FIVE_PIN_TOGGLE] = {
    I2C0_MS_SCL__GPIO15,
    I2C0_MS_SDA__GPIO16,
    I2S_BCLK__GPIO17,
    I2S_FSYNC__GPIO18,
    I2S_DO__GPIO19,
};

/* extended toggle test read pins */
static const uint32_t test_port0_pins_5_read[FIVE_PIN_TOGGLE] = {
    GPIO_20,
    GPIO_21,
    GPIO_22,
    GPIO_13,
    GPIO_14,
};
static const pinmux_pin_name_en test_port0_pins_5_read_name[FIVE_PIN_TOGGLE] = {
    I2S_DI,
    SPI_MSTR_CS,
    SPI_MSTR_CLK,
    CIU_D6,
    CIU_D7,
};
static const pinmux_functions_en test_port0_pins_5_read_function[FIVE_PIN_TOGGLE] = {
    I2S_DI__GPIO20,
    SPI_MSTR_CS__GPIO21,
    SPI_MSTR_CLK__GPIO22,
    CIU_D6__GPIO13,
    CIU_D7__GPIO14,
};

/* extended dap pattern read/write pins */
const uint32_t dap_write_pins[DAP_TEST_PIN_COUNT] = {
    GPIO_19,
    GPIO_20
};
const pinmux_pin_name_en dap_write_pin_names[DAP_TEST_PIN_COUNT] = {
    I2S_DO,
    I2S_DI
};
const pinmux_functions_en dap_write_functions[DAP_TEST_PIN_COUNT] = {
    I2S_DO__GPIO19,
    I2S_DI__GPIO20
};

uint32_t test_int_pin = GPIO_20;
uint32_t test_int_pin_1 = GPIO_44;
uint32_t isr_event_0 = 0, isr_event_1 = 0;                      /* Flag for handling interrupts */
const uint32_t toggle_data_1[FIVE_PIN_TOGGLE] = {1 , 1 , 0 , 0 , 0};
const uint32_t toggle_data_2[FIVE_PIN_TOGGLE] = {0 , 0 , 1 , 1 , 1};
uint32_t gpio_port;
uint32_t gpio_toggle_passed = false;

//**************************** Function definitions ****************************

/**
 * \brief	Interrupt service routine (ISR) for GPIO module 0
 *d
 * \return	none
 */
ISR_CODE void PERIF_GPIO0_Handler(void)
{
    uint32_t rc;

    gpio_pin_clear_int(GPIO_PORT0, test_int_pin);

    if ((rc = gpio_pin_enable_int(GPIO_PORT0, test_int_pin, false)) != GPIO_OK) {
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
    uint32_t rc;

    gpio_pin_clear_int(GPIO_PORT1, test_int_pin_1);

    if ((rc = gpio_pin_enable_int(GPIO_PORT1, test_int_pin_1, false)) != GPIO_OK) {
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

uint32_t gpio_set_test_port(gpio_instance_en port_id)
{
    gpio_port = port_id;

    return GPIO_TEST_RC_OK;
}

uint32_t gpio_test_setup()
{
    /* Pinmux configurations */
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

    return GPIO_TEST_RC_OK;

}

/**
 * \brief	Test initialize and prepare environment for toggle/other activities
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_init_deinit()
{
    uint32_t rc;

    if ((rc = gpio_init(gpio_port)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_init(%d) failed with %d\n", gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
    }

    if ((rc = gpio_deinit(gpio_port)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_deinit(%d) failed with %d\n", gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
    }

    return GPIO_TEST_RC_OK;
}

/**
 * \brief	Test initialize and prepare environment for toggle/other activities
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_init_setup()
{
    uint32_t rc;

    if ((rc = gpio_init(gpio_port)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_init(%d) failed with %d\n", gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
    }

    return GPIO_TEST_RC_OK;
}

/**
 * \brief	Test de-initialize setup
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_deinit_setup()
{
    uint32_t rc;

    if ((rc = gpio_deinit(gpio_port)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_deinit(%d) failed with %d\n", gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
    }

    return GPIO_TEST_RC_OK;
}

/**
 * \brief	Test a single pin config
 * \return	GPIO_TEST_RC_OK/FAIL
 */
uint32_t gpio_test_pin_config()
{
    uint32_t rc;
    gpio_pin_config_t pin_cfg, read_cfg;
    const uint32_t* test_pins = (gpio_port == GPIO_PORT0) ? test_pins_0 : test_pins_1;

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin configuration: start\n");

    /* Configure a pin as output */
    pin_cfg.out_en        = GPIO_TEST_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_TEST_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(gpio_port, test_pins[0], &pin_cfg)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() failed for Port %d with %d\n",\
            gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
    }

    /* Read back the configuration and verify */
    if ((rc = gpio_pin_get_config(gpio_port, test_pins[0], &read_cfg)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_get_config() failed for Port %d with %d\n",\
            gpio_port, rc);

        return GPIO_TEST_RC_FAIL;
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
        LOG_ERROR(LOG_MOD_GPIO, "Configuration mismatch detected for port %d!\n", gpio_port);

        return GPIO_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin configuration: success\n");

    return GPIO_TEST_RC_OK;
}

/**
 * \brief   Test GPIO pin read/write operations
 *
 * \details The API demonstrates the GPIO pin read
 * and write functionalities
 * \return  Success/error status
 */
uint32_t gpio_test_pin_io(void)
{
    uint32_t rc, pin_value;
    const uint32_t* test_pins = (gpio_port == GPIO_PORT0) ? test_pins_0 : test_pins_1;

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin I/O: start\n");

    /* Configure test pins as outputs */
    gpio_pin_config_t pin_cfg;

    pin_cfg.out_en        = GPIO_TEST_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_TEST_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) {
        if ((rc = gpio_pin_set_config(gpio_port, test_pins[i], &pin_cfg)) != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for pin %d failed"
                                    " for Port %d with %d\n", i, gpio_port, rc);

            return GPIO_TEST_RC_FAIL;
        }
    }

    /* Write high and read back for each pin */
    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) {
        /* Write high */
        if ((rc = gpio_pin_write(gpio_port, test_pins[i], 1)) != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_write() for pin %d failed"
                                        "for Port %d with %d\n", i, gpio_port, rc);

            return GPIO_TEST_RC_FAIL;
        }

        /* Read back */
        if ((rc = gpio_pin_read(gpio_port, test_pins[i], &pin_value)) != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_read() for pin %d failed"
                                        "for Port %d with %d\n", i, gpio_port, rc);

            return GPIO_TEST_RC_FAIL;
        }
        LOG_INFO(LOG_MOD_GPIO, "Pin %d read back value for port %d: %d\n", i,\
            gpio_port, pin_value);

    }

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO pin I/O: success\n");

    return GPIO_TEST_RC_OK;
}

/**
 * \brief   Test GPIO port-level operations
 *
 * \details The API demonstrates the GPIO port read
 * and write functionalities
 * \return  Success/error status
 */
uint32_t gpio_test_port_io(void)
{
    uint32_t itr, out, rc, dir_mask, port_value = 0, test_mask = 0;
    const uint32_t* test_pins = (gpio_port == GPIO_PORT0) ? test_pins_0 : test_pins_1;

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port operations: start\n");

    /* Configure test pins as outputs */
    gpio_pin_config_t pin_cfg;

    pin_cfg.out_en        = GPIO_TEST_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_TEST_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) {
        if ((rc = gpio_pin_set_config(gpio_port, test_pins[i], &pin_cfg)) != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for pin %d failed"
                                    " for Port %d with %d\n", i, gpio_port, rc);

            return GPIO_TEST_RC_FAIL;
        }
    }

    /* Create a mask for testing pins */
    for (int i = 0; i < GPIO_PIN_TEST_COUNT; i++) {
        test_mask |= test_pins[i];
    }

    /* Set direction as output for test pins */
    gpio_port_set_direction(gpio_port, test_mask);

    /* Read back direction and verify */
    dir_mask = gpio_port_get_direction(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Direction mask for Port %d : 0x%X\n", gpio_port ,dir_mask);

    /* Write test pattern to port */
    gpio_port_write(gpio_port, test_mask);

    /* Read back port value and verify */
    for(itr = 0; itr < GPIO_PIN_TEST_COUNT; itr++) {
        rc = gpio_pin_read(0,test_pins[itr],&out);
        port_value = ((port_value << 1) | out);
    }
    LOG_INFO(LOG_MOD_GPIO, "Port read value for Port %d : 0x%X\n", gpio_port ,port_value);

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port operations: success\n");

    return GPIO_TEST_RC_OK;
}

/**
 * \brief   Test GPIO interrupt operations
 *
 * \details The API Tests the GPIO interrupt
 * operations along with a sample service routine.
 * \return  Success/error status
 */
uint32_t gpio_test_pin_interrupt(void)
{
    uint32_t rc;
    gpio_pin_config_t pin_cfg;
    uint32_t test_pin = (gpio_port == GPIO_PORT0) ? test_int_pin : test_int_pin_1;

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO interrupts: start\n");

    /* Configure pin */
    pin_cfg.out_en        = GPIO_TEST_OUT_EN_FALSE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_TRUE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_FALSE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_TRUE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_TEST_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(gpio_port, test_pin, &pin_cfg)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for interrupt pin"
                                    " failed for Port %d with %d\n", gpio_port ,rc);

        return GPIO_TEST_RC_FAIL;
    }

    /* Test interrupt enable/disable */
    if ((rc = gpio_pin_enable_int(gpio_port, test_pin, true)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int(true) failed"
                                " for Port %d with %d\n", gpio_port ,rc);

        return GPIO_TEST_RC_FAIL;
    }

    /* Enable and Trigger Interrupt */
    NVIC_EnableIRQ((gpio_port == GPIO_PORT0) ? PERIF_GPIO0_IRQn : PERIF_GPIO1_IRQn);

    vTaskDelayUs(100);

    while(((gpio_port == GPIO_PORT0) ? isr_event_0 : isr_event_1) == 0);
    /* Wait till the interrupt is handled by the ISR
                                        * and the flag is set */

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO interrupts: success\n");

    return GPIO_TEST_RC_OK;
}

/**
 * \brief   Test port-level interrupt configuration
 *
 * \details The API test the GPIO port interrupt
 * operations
 * \return  Success/error status
 */
uint32_t gpio_test_port_interrupt(void)
{
    uint32_t mask, rc;
    gpio_pin_config_t pin_cfg;
    uint32_t test_pin = (gpio_port == GPIO_PORT0) ? test_int_pin : test_int_pin_1;

    /* Configure pin */
    pin_cfg.out_en        = GPIO_TEST_OUT_EN_FALSE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_TRUE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_FALSE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_TRUE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = GPIO_TEST_LEVEL_HIGH;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(gpio_port, test_pin, &pin_cfg)) != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for interrupt pin"
                                    " failed for Port %d with %d\n", gpio_port ,rc);

        return GPIO_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port interrupt config: start\n");

    /* Configure port interrupt settings */
    gpio_port_set_int_mask(gpio_port, test_pin);
    mask = gpio_port_get_int_mask(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt mask for Port %d : 0x%X\n", gpio_port ,mask);

    gpio_port_set_int_type(gpio_port, test_pin);
    mask = gpio_port_get_int_type(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt type mask for Port %d : 0x%X\n", gpio_port ,mask);

    gpio_port_set_int_bothedge(gpio_port, test_pin);
    mask = gpio_port_get_int_bothedge(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Both edge mask for Port %d : 0x%X\n", gpio_port ,mask);

    gpio_port_set_int_polarity(gpio_port, test_pin);
    mask = gpio_port_get_int_polarity(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Polarity mask for Port %d : 0x%X\n", gpio_port ,mask);

    gpio_port_set_int_enable(gpio_port, test_pin);
    mask = gpio_port_get_int_enable(gpio_port);
    LOG_INFO(LOG_MOD_GPIO, "Interrupt enable mask for Port %d : 0x%X\n", gpio_port ,mask);

    /* Enable and Trigger Interrupt */
    NVIC_EnableIRQ((gpio_port == GPIO_PORT0) ? PERIF_GPIO0_IRQn : PERIF_GPIO1_IRQn);

    vTaskDelayUs(100);

    while(((gpio_port == GPIO_PORT0) ? isr_event_0 : isr_event_1) == 0);
    /* Wait till the interrupt is handled by the ISR
                                        * and the flag is set */

    LOG_INFO(LOG_MOD_GPIO, "Testing GPIO port interrupt config: success\n");

    return GPIO_TEST_RC_OK;
}


/**
 * \brief   Test port-level interrupt configuration
 *
 * \details The API test the GPIO port interrupt
 * operations
 *
 */
void gpio_reset_setup() {

    uint32_t test_pin = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN : WRITE_PORT1_PIN;
    const pinmux_pin_name_en test_pin_name = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN_NAME : WRITE_PORT1_PIN_NAME;
    const pinmux_functions_en test_pin_func = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN_FUNCTION : WRITE_PORT1_PIN_FUNCTION;
    uint8_t rc, out, val_temp, port_read, get_dir;
    static pinmux_config_all_t cfg_gpio_input;
    static pinmux_elec_config_t pin_cfg_gpio_input = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
    };

    cfg_gpio_input.pin_name    = test_pin_name,
    cfg_gpio_input.elec_config = &pin_cfg_gpio_input,
    cfg_gpio_input.function    = test_pin_func,

    pinmux_config_all(&cfg_gpio_input);
    gpio_pin_config_t pin_cfg;
    pin_cfg.out_en        = false;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = true;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = false;
    gpio_pin_set_config(gpio_port,test_pin,&pin_cfg);
}

/**
 * \brief   Test toggle of pins
 *
 * \details The API test read in toggle test
 *
 */
void gpio_test() {

    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    uint32_t test_pin = (gpio_port == GPIO_PORT0) ? \
                                                READ_PORT0_PIN : READ_PORT1_PIN;
    const pinmux_pin_name_en test_pin_name = (gpio_port == GPIO_PORT0) ? \
                                                READ_PORT0_PIN_NAME : READ_PORT1_PIN_NAME;
    const pinmux_functions_en test_pin_func = (gpio_port == GPIO_PORT0) ? \
                                                READ_PORT0_PIN_FUNCTION : READ_PORT1_PIN_FUNCTION;
    uint8_t rc, out, val_temp, port_read, get_dir;
    static pinmux_config_all_t cfg_gpio_input;
    static pinmux_elec_config_t pin_cfg_gpio_input = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
    };

    cfg_gpio_input.pin_name    = test_pin_name,
    cfg_gpio_input.elec_config = &pin_cfg_gpio_input,
    cfg_gpio_input.function    = test_pin_func,

    pinmux_config_all(&cfg_gpio_input);
    gpio_pin_config_t pin_cfg;
    pin_cfg.out_en        = false;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = true;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = false;
    gpio_pin_set_config(gpio_port,test_pin,&pin_cfg);

    uint32_t read_val;
    for (int test_index = 0; test_index < TOGGLE_COUNT; test_index++) {
        uint8_t expected = toggle_pattern[test_index];
        TickType_t start_tick = xTaskGetTickCount();

        // Notify toggle task to send next signal
        xTaskNotifyGive(toggle_task_handle);
        while (1) {
            gpio_pin_read(gpio_port, test_pin, &read_val);
            if (read_val == expected)
                break;
            if ((xTaskGetTickCount() - start_tick) > timeout_ticks) {
                gpio_toggle_passed = false;
                LOG_INFO(LOG_MOD_GPIO, "Timeout waiting for expected pattern");
                vTaskDelete(NULL);
            }
            vTaskDelayUs(1);
        }
        LOG_INFO(LOG_MOD_GPIO, "[GPIO Test] Expected=%d, Read=%d\n", expected, read_val);
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        if (read_val != expected) {
            gpio_toggle_passed = false;
            LOG_INFO(LOG_MOD_GPIO, "Pattern mismatch");
            vTaskDelete(NULL);
        }
    }
    gpio_toggle_passed = true;
    vTaskDelete(NULL);

}

/**
 * \brief   Test toggle of pins
 *
 * \details The API test write in toggle test
 *
 */
void gpio_toggle(){

    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    uint32_t test_pin = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN : WRITE_PORT1_PIN;
    const pinmux_pin_name_en test_pin_name = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN_NAME : WRITE_PORT1_PIN_NAME;
    const pinmux_functions_en test_pin_func = (gpio_port == GPIO_PORT0) ? \
                                            WRITE_PORT0_PIN_FUNCTION : WRITE_PORT1_PIN_FUNCTION;

    uint8_t rc, out, val_temp, port_read, get_dir;
    static pinmux_config_all_t cfg_gpio_output;
    static pinmux_elec_config_t pin_cfg_gpio_output = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
    };

    cfg_gpio_output.pin_name    = test_pin_name,
    cfg_gpio_output.elec_config = &pin_cfg_gpio_output,
    cfg_gpio_output.function    = test_pin_func,

    pinmux_config_all(&cfg_gpio_output);
    gpio_pin_config_t pin_cfg;
    pin_cfg.out_en        = true;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = true;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = false;
    gpio_pin_set_config(gpio_port,test_pin,&pin_cfg);

    for (uint8_t i = 0; i < TOGGLE_COUNT; i++) {
        // Wait until test task asks for next toggle
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        gpio_pin_write(gpio_port, test_pin, toggle_pattern[i]);

        xTaskNotifyGive(test_task_handle);  // Allow test task to proceed
    }
    gpio_toggle_passed = true;
    vTaskDelete(NULL);
}

/**
 * \brief   reset the five pin toggle test setup
 *
 * \details The API resets the configuration of the test setup
 *
 */
void gpio_reset_5_pin_write() {

    const uint32_t* test_pins = test_port0_pins_5_write;
    const pinmux_pin_name_en* test_pins_name = test_port0_pins_5_write_name;
    const pinmux_functions_en* test_pins_function = test_port0_pins_5_write_function;

    static pinmux_config_all_t cfg_gpio_input;
    static pinmux_elec_config_t pin_cfg_gpio_input = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = false,
        .enable_schmitt_trig = false,
    };

    gpio_pin_config_t pin_cfg = {
        .out_en        = false,
        .int_en        = false,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = 1,
        .debounce      = false,
    };

    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        cfg_gpio_input.pin_name    = test_pins_name[i];
        cfg_gpio_input.elec_config = &pin_cfg_gpio_input;
        cfg_gpio_input.function    = test_pins_function[i];

        pinmux_config_all(&cfg_gpio_input);
        gpio_pin_set_config(GPIO_PORT0, test_pins[i], &pin_cfg);
    }

}

/**
 * \brief   testst the five pin toggle
 *
 * \details The API test the pin write and write for five pins.
 *
 */
void gpio_test_five_pin_toggle_task() {
    gpio_port = GPIO_PORT0;
    uint32_t read_val;
    bool match_failed = false;
    const uint32_t* write_pins = test_port0_pins_5_write;
    const pinmux_pin_name_en* write_pin_names = test_port0_pins_5_write_name;
    const pinmux_functions_en* write_functions = test_port0_pins_5_write_function;
    // Always use port 0 for reading
    const uint32_t* read_pins = test_port0_pins_5_read;
    const pinmux_pin_name_en* read_pin_names = test_port0_pins_5_read_name;
    const pinmux_functions_en* read_functions = test_port0_pins_5_read_function;
    static pinmux_config_all_t cfg_gpio;
    static pinmux_elec_config_t pin_cfg_output = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = false,
        .enable_schmitt_trig = false,
    };
    static pinmux_elec_config_t pin_cfg_input = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = false,
        .enable_schmitt_trig = false,
    };
    gpio_pin_config_t gpio_cfg_output = {
        .out_en        = true,
        .int_en        = false,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = 1,
        .debounce      = false,
    };
    gpio_pin_config_t gpio_cfg_input = {
        .out_en        = false,
        .int_en        = false,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = 1,
        .debounce      = false,
    };

    // --- Configure write pins ---
    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        cfg_gpio.pin_name    = write_pin_names[i];
        cfg_gpio.elec_config = &pin_cfg_output;
        cfg_gpio.function    = write_functions[i];

        pinmux_config_all(&cfg_gpio);
        gpio_pin_set_config(gpio_port, write_pins[i], &gpio_cfg_output);
    }

    // --- Configure read pins (on PORT0 only) ---
    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        cfg_gpio.pin_name    = read_pin_names[i];
        cfg_gpio.elec_config = &pin_cfg_input;
        cfg_gpio.function    = read_functions[i];

        pinmux_config_all(&cfg_gpio);
        gpio_pin_set_config(GPIO_PORT0, read_pins[i], &gpio_cfg_input);
    }

    // --- First Pattern ---
    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        LOG_DEBUG(LOG_MOD_GPIO, "[Port %d] Writing Pattern1: pin[%d] = %d\n",\
            gpio_port, i, toggle_data_1[i]);
        gpio_pin_write(gpio_port, write_pins[i], toggle_data_1[i]);
    }

    vTaskDelayUs(10);

    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        uint8_t expected = toggle_data_1[i];
        TickType_t start_tick = xTaskGetTickCount();

        while (1) {
            gpio_pin_read(GPIO_PORT0, read_pins[i], &read_val);
            if (read_val == expected) break;

            if ((xTaskGetTickCount() - start_tick) > timeout_ticks) {
                LOG_INFO(LOG_MOD_GPIO, "[Port %d] Timeout on Pattern1: Pin %d expected %d, \
                    got %d\n", gpio_port, i, expected, read_val);
                match_failed = true;
                break;
            }
            vTaskDelayUs(1);
        }
    }

    // --- Second Pattern ---
    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        LOG_DEBUG(LOG_MOD_GPIO, "[Port %d] Writing Pattern2: pin[%d] = %d\n",\
            gpio_port, i, toggle_data_2[i]);
        gpio_pin_write(gpio_port, write_pins[i], toggle_data_2[i]);
    }

    vTaskDelayUs(10);

    for (int i = 0; i < FIVE_PIN_TOGGLE; i++) {
        uint8_t expected = toggle_data_2[i];
        TickType_t start_tick = xTaskGetTickCount();

        while (1) {
            gpio_pin_read(GPIO_PORT0, read_pins[i], &read_val);
            if (read_val == expected) break;

            if ((xTaskGetTickCount() - start_tick) > timeout_ticks) {
                LOG_INFO(LOG_MOD_GPIO, "[Port %d] Timeout on Pattern2: Pin %d expected %d, \
                    got %d\n",gpio_port, i, expected, read_val);
                match_failed = true;
                break;
            }
            vTaskDelayUs(1);
        }
    }

    gpio_toggle_passed = !match_failed;

    if (gpio_toggle_passed) {
        LOG_INFO(LOG_MOD_GPIO , "[GPIO Test]  Port %d: All pin values matched\n", gpio_port);
    } else {
        LOG_INFO(LOG_MOD_GPIO, "[GPIO Test]  Port %d: Pin mismatch occurred\n", gpio_port);
    }

    vTaskDelete(NULL);
}

/**
 * \brief   test the dap write pattern
 *
 * \details The API test the dap read/write pattern
 *
 */
void gpio_test_dap_task(void)
{
    gpio_toggle_passed = true;
    gpio_port = GPIO_PORT0;
    static pinmux_config_all_t cfg_gpio;
    static pinmux_elec_config_t pin_cfg_output = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = false,
        .enable_schmitt_trig = false,
    };
    gpio_pin_config_t gpio_cfg_output = {
        .out_en        = true,
        .int_en        = false,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = 1,
        .debounce      = false,
    };
    // --- Configure write pins ---
    for (size_t i = 0; i < DAP_TEST_PIN_COUNT; i++) {
        cfg_gpio.pin_name    = dap_write_pin_names[i];
        cfg_gpio.elec_config = &pin_cfg_output;
        cfg_gpio.function    = dap_write_functions[i];

        pinmux_config_all(&cfg_gpio);
        gpio_pin_set_config(gpio_port, dap_write_pins[i], &gpio_cfg_output);
    }
    // --- Test GPIO Write/Read ---
    uint32_t i, value = 0x10111101, read_val;

    for (i = 0; i < 8; i++) {
        uint32_t expected = value & 1;

        gpio_pin_write(gpio_port, dap_write_pins[1], expected);
        gpio_pin_read(gpio_port, dap_write_pins[1], &read_val);
        if (read_val != expected) {
            gpio_toggle_passed = false;
            break;
        }
        gpio_pin_write(gpio_port, dap_write_pins[0], 0);
        gpio_pin_read(gpio_port, dap_write_pins[0], &read_val);
        if (read_val != 0) {
            gpio_toggle_passed = false;
            break;
        }
        gpio_pin_write(gpio_port, dap_write_pins[0], 1);
        gpio_pin_read(gpio_port, dap_write_pins[0], &read_val);
        if (read_val != 1) {
            gpio_toggle_passed = false;
            break;
        }
        value >>= 1;
    }

    if (gpio_toggle_passed) {
        LOG_INFO(LOG_MOD_GPIO, "[GPIO Test]  Port %d: GPIO DAP test passed\n", gpio_port);
    } else {
        LOG_INFO(LOG_MOD_GPIO, "[GPIO Test]  Port %d: GPIO DAP test failed\n", gpio_port);
    }
    vTaskDelete(NULL);
}

void gpio_test_toggle_task()
{
    test_task_handle = xTaskCreateStatic((void*)gpio_test,      /* Task function */
                        "GPIO Sample APP",                      /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,                    /* Stack depth (in words) */
                        NULL,                                   /* Task parameter */
                        UC_MANAGER_TASK_PRIORITY+1,             /* Task priority */
                        gpio_sample_app_stack,                  /* Stack buffer */
                        &gpio_sample_app_taskdef                /* Task control block (TCB) */
                    );
    toggle_task_handle = xTaskCreateStatic((void*)gpio_toggle,  /* Task function */
                        "GPIO toggle",                          /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,                    /* Stack depth (in words) */
                        NULL,                                   /* Task parameter */
                        UC_MANAGER_TASK_PRIORITY+2,             /* Task priority */
                        gpio_toggle_stack,                      /* Stack buffer */
                        &gpio_toggle_taskdef                    /* Task control block (TCB) */
                    );

}

uint32_t gpio_test_toggle(void)
{
    gpio_reset_setup();
    gpio_test_toggle_task();

    /* Wait until both handles are non-NULL */
    while (test_task_handle == NULL || toggle_task_handle == NULL) {
        vTaskDelayUs(5);
    }

    xTaskNotifyGive(toggle_task_handle);
    xTaskNotifyGive(test_task_handle);

    if(gpio_toggle_passed) {
        gpio_toggle_passed = false;
        vTaskDelete(test_task_handle);
        vTaskDelete(toggle_task_handle);
        gpio_reset_setup();

        return GPIO_TEST_RC_OK;
    } else {
        return GPIO_TEST_RC_FAIL;
    }
}

uint32_t gpio_test_five_pin_toggle(void) {

    five_pin_test_task_handle = xTaskCreateStatic(\
            (void*)gpio_test_five_pin_toggle_task,             /* Task function */
            "GPIO toggle five pins",                           /* Task name (for debugging) */
            DEFAULT_STACK_DEPTH,                               /* Stack depth (in words) */
            NULL,                                              /* Task parameter */
            UC_MANAGER_TASK_PRIORITY+2,                        /* Task priority */
            extended_test_stack,                               /* Stack buffer */
            &extended_test_taskdef                             /* Task control block (TCB) */
            );

    if(gpio_toggle_passed) {
        gpio_toggle_passed = false;
        gpio_reset_5_pin_write();

        return GPIO_TEST_RC_OK;
    } else {
        return GPIO_TEST_RC_FAIL;
    }
}

uint32_t gpio_test_dap_pattern(void) {

    dap_toggle_test_handle = xTaskCreateStatic(\
        (void*)gpio_test_dap_task,                             /* Task function */
        "GPIO toggle five pins",                               /* Task name (for debugging) */
        DEFAULT_STACK_DEPTH,                                   /* Stack depth (in words) */
        NULL,                                                  /* Task parameter */
        UC_MANAGER_TASK_PRIORITY+2,                            /* Task priority */
        extended_test_stack,                                   /* Stack buffer */
        &extended_test_taskdef                                 /* Task control block (TCB) */
        );

    if(gpio_toggle_passed) {
        gpio_toggle_passed = false;
        gpio_reset_5_pin_write();

        return GPIO_TEST_RC_OK;
    } else {
        return GPIO_TEST_RC_FAIL;
    }
}

/**
 * \brief   Test GPIO API behavior with invalid parameters.
 *
 * \details This test validates that the GPIO driver returns proper error codes
 *          when it receives invalid or NULL arguments such as:
 *          - Invalid instance ID
 *          - NULL pointer configs
 *          - Invalid pin masks
 *
 * \return  GPIO_TEST_RC_OK if all checks pass, else GPIO_TEST_RC_FAIL.
 */
uint32_t gpio_test_invalid_parameter(void)
{
    gpio_status_en rc;
    gpio_pin_config_t pin_cfg;
    uint32_t read_val = 0;
    bool int_stat = false;

    /* NULL config pointer for set_config */
    if ((rc = gpio_pin_set_config(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_VALID_PIN, NULL)) != GPIO_ERROR_INVALID_CONFIG) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_set_config() NULL config - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* NULL config pointer for get_config */
    if ((rc = gpio_pin_get_config(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_VALID_PIN, NULL)) != GPIO_ERROR_INVALID_CONFIG) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_get_config() NULL config - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* Pin not in port (invalid pin mask) */
    if ((rc = gpio_pin_set_config(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_INVALID_PIN, &pin_cfg)) != GPIO_ERROR_PIN_NOT_IN_PORT) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_set_config() invalid pin - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* Invalid level value */
    pin_cfg.level         = GPIO_TEST_INVALID_LEVEL;
    pin_cfg.out_en        = GPIO_TEST_OUT_EN_FALSE;
    pin_cfg.int_en        = GPIO_TEST_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_TEST_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_TEST_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_TEST_BOTH_EDGE_INT_FALSE;
    pin_cfg.debounce      = GPIO_TEST_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_VALID_PIN, &pin_cfg)) != GPIO_ERROR_INVALID_CONFIG) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_set_config() invalid level - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* gpio_pin_read() with pin not in port */
    if ((rc = gpio_pin_read(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_INVALID_PIN, &read_val)) != GPIO_ERROR_PIN_NOT_IN_PORT) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_read() invalid pin - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* gpio_pin_write() with pin not in port */
    if ((rc = gpio_pin_write(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_INVALID_PIN, 1)) != GPIO_ERROR_PIN_NOT_IN_PORT) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_pin_write() invalid pin - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    /* gpio_get_pin_int_stat() with invalid pin */
    if ((rc = gpio_get_pin_int_stat(GPIO_TEST_VALID_INSTANCE_ID,\
        GPIO_TEST_INVALID_PIN, true, &int_stat)) != GPIO_ERROR_PIN_NOT_IN_PORT) {
        LOG_DEBUG(LOG_MOD_GPIO, "gpio_get_pin_int_stat() invalid pin - failed\n");

        return GPIO_TEST_RC_FAIL;
    }

    return GPIO_TEST_RC_OK;
}
