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
/*****************************************************************************
* Include Header file
*****************************************************************************/
#include <stdint.h>
#include "logger.h"
#include "i2c.h"
#include "power_mon_ina3221.h"

/*****************************************************************************
* Define
*****************************************************************************/
/* Timeouts */
#define INA3221_OPERATION_TIMEOUT_US       100000 /* 100ms timeout for operations */

/* Conversion Constants */
#define INA3221_BUS_VOLTAGE_FACTOR         8.0f     /* Conversion factor for bus voltage (mV per LSB) */
#define INA3221_SHUNT_VOLTAGE_FACTOR       0.04f    /* Conversion factor for shunt voltage (mV per LSB) */

#define INA220_BUS_VOLT_MAX_MV            26000.0f /* Maximum bus voltage in millivolts */
#define INA220_SHUNT_VOLT_MAX_MV          163.8f   /* Maximum shunt voltage in millivolts */

#define SW_CALC_PC_2                1         /* use sw to calcuate power-current */

/* Register address */
#define INA3221_REG_CONFIG              0x00
#define INA3221_REG_CONFIG_RESET_LSB    15
#define INA3221_REG_SHUNT_VOLT_BASE     0x01
#define INA3221_REG_SHUNT_VOLT_INCR     0x02
#define INA3221_REG_BUS_VOLT_BASE       0x02
#define INA3221_REG_BUS_VOLT_INCR       0x02
#define INA3221_REG_MAN_ID              0xFE
#define INA3221_REG_DIE_ID              0xFF

/* Helper macros for register operations */
#define INA3221_REG_READ(reg,buf) \
    do { \
        uint8_t temp_9581 = reg; \
        uint8_t temp_9582[2]; \
        ret |= i2c_master_xfer(i2c_id, i2c_addr, (uintptr_t)&temp_9581, 1, (uintptr_t)temp_9582, 2, INA3221_OPERATION_TIMEOUT_US); \
        *buf = (int16_t)((uint16_t)temp_9582[0] << 8) | temp_9582[1]; \
    } while(0)

#define INA3221_REG_WRITE(reg, value) \
    do { \
        uint8_t temp_9583[3]; \
        temp_9583[0] = reg; \
        temp_9583[1] = (uint8_t)(value >> 8); \
        temp_9583[2] = (uint8_t)(value & 0xFF); \
        ret |= i2c_master_xfer(i2c_id, i2c_addr, (uintptr_t)temp_9583, 3, (uintptr_t)NULL, 0, INA3221_OPERATION_TIMEOUT_US); \
    } while(0)

/*****************************************************************************
* Typedef
*****************************************************************************/

/*****************************************************************************
* Local Variable
*****************************************************************************/

/*****************************************************************************
* Extern Global Variable
*****************************************************************************/

/*****************************************************************************
* Local Function Protype declear
*****************************************************************************/
static int ina3221_init(uint8_t i2c_id, uint8_t i2c_addr);
static int ina3221_get_bus_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);
static int ina3221_get_shunt_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);
static int ina3221_set_shunt_mohm(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, int r_sample_mohm);
static int ina3221_print(uint8_t i2c_id, uint8_t i2c_addr);

/*****************************************************************************
* Extern Global Function Protype declear
*****************************************************************************/

/*****************************************************************************
* Local Function
*****************************************************************************/

/**
 * @brief Reset the INA3221 device
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA3221 device.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina3221_init(uint8_t i2c_id, uint8_t i2c_addr)
{
	int ret = 0;
    uint16_t u16_value;

    if (i2c_addr == 0) return -1;

    u16_value = (7<<12)  |  /* CH 1/2/3 en */
                (4<<9)   |  /* 128 samples that are collected and averaged together. */
                (4<<6)   |  /* Bus-voltage conversion time. 1.1mS */
                (4<<3)   |  /* Shunt-voltage conversion time. 1.1mS */
                (3<<0);     /* MODE,   3'b011 -> Shunt and bus, single-shot (triggered) */
	INA3221_REG_WRITE(INA3221_REG_CONFIG, u16_value);

    return 0;
}

/**
 * @brief Get the bus voltage from INA3221
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA3221 device.
 * @param ch Input, Channel number (0-2) to read the bus voltage from.
 * @param voltage_mv Output, Pointer to store the bus voltage in millivolts.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina3221_get_bus_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
    uint8_t reg_addr = INA3221_REG_BUS_VOLT_BASE + (ch * INA3221_REG_BUS_VOLT_INCR);
    int16_t bus_volt_val;

    /* Read the bus voltage register */
    INA3221_REG_READ(reg_addr, &bus_volt_val);
    bus_volt_val>>=3;
    /* Convert the raw value to millivolts */
    *voltage_mv = bus_volt_val * INA3221_BUS_VOLTAGE_FACTOR; /* Conversion factor based on INA3221 datasheet */

    return ret;
}

/**
 * @brief Get the shunt voltage from INA3221
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA3221 device.
 * @param ch Input, Channel number (0-2) to read the shunt voltage from.
 * @param voltage_mv Output, Pointer to store the shunt voltage in millivolts.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina3221_get_shunt_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
    uint8_t reg_addr = INA3221_REG_SHUNT_VOLT_BASE + (ch * INA3221_REG_SHUNT_VOLT_INCR);
    int16_t shunt_volt_val;

    /* Read the shunt voltage register */
    INA3221_REG_READ(reg_addr, &shunt_volt_val);
    shunt_volt_val>>=3;
    /* Convert the raw value to millivolts */
    *voltage_mv = shunt_volt_val * INA3221_SHUNT_VOLTAGE_FACTOR; /* Conversion factor based on INA3221 datasheet */

    return ret;
}

static int ina3221_set_shunt_mohm(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, int r_sample_mohm)
{
    (void)i2c_id;
    (void)i2c_addr;
    (void)ch;

    if (r_sample_mohm <= 0) {
        return -1;
    }

    /*
     * INA3221 does not use a calibration register like INA220.
     * Shunt value is consumed in software-side current/power calculation.
     */
    return 0;
}

/*****************************************************************************
* Global Function
*****************************************************************************/

power_mon_driver_func_t ina3221_driver_func = {
    .init = ina3221_init,
    .get_bus_volt = ina3221_get_bus_volt,
    .get_shunt_volt = ina3221_get_shunt_volt,
    .set_shunt_mohm = ina3221_set_shunt_mohm,
};

