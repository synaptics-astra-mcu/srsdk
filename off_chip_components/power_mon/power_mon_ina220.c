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
#include "power_mon_ina220.h"

/*****************************************************************************
* Define
*****************************************************************************/
/* Timeouts */
#define INA220_OPERATION_TIMEOUT_US       100000 /* 100ms timeout for operations */

/* Conversion Constants */
#define INA220_BUS_VOLTAGE_FACTOR         4.0f     /* Conversion factor for bus voltage (mV per LSB) */
#define INA220_SHUNT_VOLTAGE_FACTOR       0.01f    /* Conversion factor for shunt voltage (mV per LSB) */
#define SGM832A_BUS_VOLTAGE_FACTOR        1.25f     /* Conversion factor for bus voltage (mV per LSB) */
#define SGM832A_SHUNT_VOLTAGE_FACTOR      0.0025f    /* Conversion factor for shunt voltage (mV per LSB) */

#define INA220_BUS_VOLT_MAX_MV            26000.0f /* Maximum bus voltage in millivolts */
#define INA220_SHUNT_VOLT_MAX_MV          320.0f   /* Maximum shunt voltage in millivolts */

/* Register address */
#define INA220_REG_CONFIG               0x00
#define INA220_REG_CONFIG_RESET_LSB     15
#define INA220_REG_SHUNT_VOLT           0x01
#define INA220_REG_BUS_VOLT             0x02
#define INA220_REG_POWER                0x03
#define INA220_REG_CURRENT              0x04
#define INA220_REG_CALIBRATION          0x05
#define INA220_REG_MANUFACTURERID       0xFE

/* assume current < 3A. 15 bits (32767), so define Current_LSB is 0.1mA */
#define CURRENT_LSB_1mA_MULTI_1     10        /* means Current_LSB = 1/10 mA */
#define SAMPLE_DELAY_TIME_US      35000     /* 35ms */
#define SW_CALC_PC_1                1         /* use sw to calcuate power-current */

/* Helper macros for register operations */
#define INA220_REG_READ16(reg,buf) \
    do { \
        uint8_t temp_9581 = reg; \
        uint8_t temp_9582[2]; \
        ret |= i2c_master_xfer(i2c_id, i2c_addr, (uintptr_t)&temp_9581, 1, (uintptr_t)temp_9582, 2, INA220_OPERATION_TIMEOUT_US); \
        *buf = (int16_t)((uint16_t)temp_9582[0] << 8) | temp_9582[1]; \
    } while(0)

#define INA220_REG_WRITE16(reg, value) \
    do { \
        uint8_t temp_9583[3]; \
        temp_9583[0] = reg; \
        temp_9583[1] = (uint8_t)(value >> 8); \
        temp_9583[2] = (uint8_t)(value & 0xFF); \
        ret |= i2c_master_xfer(i2c_id, i2c_addr, (uintptr_t)temp_9583, 3, (uintptr_t)NULL, 0, INA220_OPERATION_TIMEOUT_US); \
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
static int ina220_init(uint8_t i2c_id, uint8_t i2c_addr);
static int ina220_get_bus_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);
static int ina220_get_shunt_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);
static int ina220_set_shunt_mohm(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, int r_sample_mohm);
static int ina220_print(uint8_t i2c_id, uint8_t i2c_addr);

/*****************************************************************************
* Extern Global Function Protype declear
*****************************************************************************/

/*****************************************************************************
* Local Function
*****************************************************************************/

/**
 * @brief Reset the INA220 device
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA220 device.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina220_init(uint8_t i2c_id, uint8_t i2c_addr)
{
	int ret = 0;
    uint16_t config_val, u16_value;

    if (i2c_addr == 0) return -1;

    INA220_REG_READ16(INA220_REG_MANUFACTURERID, &config_val);

    if (config_val == 0x2000) {  /* ian220 */
	    INA220_REG_WRITE16(INA220_REG_CALIBRATION, 4096*CURRENT_LSB_1mA_MULTI_1);
    } else if (config_val==0x5449) {
	    INA220_REG_WRITE16(INA220_REG_CALIBRATION, 512*CURRENT_LSB_1mA_MULTI_1);
    }

    if (config_val == 0x2000) {  /* ian220 */
        u16_value = (0<<13)  |  /* Bus Vol Range,   1'b0 -> 16V */
                    (0<<11)  |  /* Gain/Range,      2'b00 -> /1, +/-40mV */
                    (0xd<<7) |  /* Shunt ADC Resolu/Avg, 4'b1101 -> 32 samples, 17.02 ms */
                    (0xd<<3) |  /* BUS ADC Resolu/Avg,   4'b1101 -> 32 samples, 17.02 ms */
                    (3<<0);     /* MODE,   3'b011 -> Shunt and bus, triggered */
        INA220_REG_WRITE16(INA220_REG_CONFIG, u16_value);
    } else if (config_val==0x5449) {
        u16_value = (3<<9)  |  /* Averaging Mode,   3'b011 -> 64 */
                    (4<<6)  |  /* BUS ADC Resolu/Avg,   3'b100 -> 16 samples, 1.036ms */
                    (4<<3) |   /* Shunt ADC Resolu/Avg, 3'b100 -> 16 samples, 1.036ms */
                    (3<<0);     /* MODE,   3'b011 -> Shunt and bus, triggered */
        INA220_REG_WRITE16(INA220_REG_CONFIG, u16_value);
    }

    return 0;
}


/**
 * @brief Get the bus voltage from INA220
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA220 device.
 * @param ch Input, Channel number to read the bus voltage from.
 * @param voltage_mv Output, Pointer to store the bus voltage in millivolts.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina220_get_bus_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
	uint16_t config_val=0, u16_value=0, bus_volt_val=0;

	INA220_REG_READ16(INA220_REG_MANUFACTURERID, &config_val);

#if SW_CALC_PC_1 == 1
    if (1)
#else
   // if (p_v_bus_uv)
#endif
    {
		INA220_REG_READ16(INA220_REG_BUS_VOLT, &u16_value);

		if(config_val == 0x2000) /* ian220 */
		{
	        if (u16_value & 0x01)
	        {
	            LOG_INFO(LOG_MOD_GENERIC, "overflow\n");
	        }

	        if (!(u16_value & 0x02))
	        {
	            LOG_INFO(LOG_MOD_GENERIC, "not ready\n");
	        }

	        bus_volt_val = u16_value>>3;
	        // Convert the raw value to millivolts
            *voltage_mv = (float)bus_volt_val * INA220_BUS_VOLTAGE_FACTOR; /* Conversion factor based on INA220 datasheet */
		}
		else if(config_val == 0x5449)
		{
		    bus_volt_val = u16_value;
		    *voltage_mv = bus_volt_val * SGM832A_BUS_VOLTAGE_FACTOR; /* Conversion factor based on SGM832A datasheet */
		}
    }

    return ret;
}


/**
 * @brief Get the shunt voltage from INA220
 *
 * @param i2c_id Input, I2C instance ID.
 * @param i2c_addr Input, I2C address of the INA220 device.
 * @param ch Input, Channel number to read the shunt voltage from.
 * @param voltage_mv Output, Pointer to store the shunt voltage in millivolts.
 * @return int Output, 0 on success, negative error code on failure.
 */
static int ina220_get_shunt_volt(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
	uint16_t config_val=0, u16_value=0, shunt_volt_val=0;

	INA220_REG_READ16(INA220_REG_MANUFACTURERID, &config_val);


#if SW_CALC_PC_1 == 1
    if (1)
#else
    /* if (p_v_shunt_uv) */
#endif
    {
		INA220_REG_READ16(INA220_REG_SHUNT_VOLT, &u16_value);

        shunt_volt_val = u16_value;
		if(config_val == 0x2000)   //ian220
        *voltage_mv = shunt_volt_val * INA220_SHUNT_VOLTAGE_FACTOR;
		else if(config_val == 0x5449)
        *voltage_mv = shunt_volt_val * SGM832A_SHUNT_VOLTAGE_FACTOR;
    }

    return ret;
}

int ina220_get_power_mw(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *power_mw)
{
    int ret = 0, int_value = 0;
	uint16_t config_val=0, u16_value=0, shunt_volt_val=0;

	INA220_REG_READ16(INA220_REG_MANUFACTURERID, &config_val);

    INA220_REG_READ16(INA220_REG_POWER, &u16_value);

    int_value = (short)u16_value;
    if(config_val == 0x2000)   //ian220
        *power_mw = int_value * INA220_SHUNT_VOLTAGE_FACTOR;
    else if(config_val == 0x5449)
        *power_mw = int_value * 2.5f;

    return ret;
}

static int ina220_set_shunt_mohm(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, int r_sample_mohm)
{
    int ret = 0;
    uint16_t config_val = 0;
    uint32_t cal_val = 0;

    (void)ch;
    if (r_sample_mohm <= 0) {
        return -1;
    }

    INA220_REG_READ16(INA220_REG_MANUFACTURERID, &config_val);
    if (ret != 0) {
        return ret;
    }

    if (config_val == 0x2000) {
        cal_val = (4096u * CURRENT_LSB_1mA_MULTI_1 * 10u) / (uint32_t)r_sample_mohm;
    }
    else if (config_val == 0x5449) {
        cal_val = (512u * CURRENT_LSB_1mA_MULTI_1 * 10u) / (uint32_t)r_sample_mohm;
    }
    else {
        return -2;
    }

    if (cal_val == 0u) {
        cal_val = 1u;
    }
    if (cal_val > 0xFFFFu) {
        cal_val = 0xFFFFu;
    }

    INA220_REG_WRITE16(INA220_REG_CALIBRATION, (uint16_t)cal_val);
    return ret;
}

/*****************************************************************************
* Global Function
*****************************************************************************/

power_mon_driver_func_t ina220_driver_func = {
    .init = ina220_init,
    .get_bus_volt = ina220_get_bus_volt,
    .get_shunt_volt = ina220_get_shunt_volt,
    .get_power_mw = ina220_get_power_mw,
    .set_shunt_mohm = ina220_set_shunt_mohm,
};
