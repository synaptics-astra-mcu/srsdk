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
 * @file    img_sensor_common.h
 *
 * @brief    t.b.d
 *
 *
 * @details t.b.d elaboration
 */

/*-----------------------------------------------------------------------------------------------*/
/* INCLUDE FILES                                                                                 */
/*-----------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "i2c.h"
#include "timer.h"
#include "pinmux.h"
#include "logger.h"
#include "board.h"
#include "FreeRTOS.h"
#include "task.h"
#include "hw_reg_macro.h"
#if CONFIG_MODULE_LP_SENSE_ENABLED
#include "cdm_sense.h"
#endif //CONFIG_MODULE_LP_SENSE_ENABLED
#include "img_sensor_common.h"

#include "ov02c10_def_cfg.h"
#include "ov5647_def_cfg.h"
#include "k251_def_cfg.h"
#include "h63_def_cfg.h"
#include "k351_def_cfg.h"
#include "ps5416_def_cfg.h"

/*-----------------------------------------------------------------------------------------------*/
/* EXTERNAL FUNCTIONS DECLARATIONS                                                               */
/*-----------------------------------------------------------------------------------------------*/
extern SensorSetting_t  sensor_default_setting_app_ov02c10[0];
extern SensorSetting_t  sensor_default_setting_app_ov05647[0];
extern SensorSetting_t  sensor_default_setting_app_ov02c10_4[0];
extern SensorSetting_t  sensor_default_setting_app_ov05647_4[0];
extern SensorSetting_t  sensor_default_setting_app_k251_4[0];
extern SensorSetting_t  sensor_default_setting_app_k251_parallel[0];
extern SensorSetting_t  sensor_default_setting_app_h63[0];
extern SensorSetting_t  sensor_default_setting_app_h63_4[0];
extern SensorSetting_t	sensor_default_setting_app_k351_500p[0];
extern SensorSetting_t  sensor_default_setting_app_ps5416_parallel[0];
/*-----------------------------------------------------------------------------------------------*/
/* TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                          */
/*-----------------------------------------------------------------------------------------------*/

#define MAX_SENSORS		10

const char* sensorName[] = {"ov02c10", "ov2c10_4", "ov05647", "ov05647_4", "k251_4", "k251_parallel",
							"h63", "h63_4", "k351_serial", "ps5416_parallel"};

typedef struct sensor_handler_entry
{
	sensors_types_e sensor_id;
	SensorSetting_t *table;
	int16_t (*fun_ptr_size)(void);
} h_sensor_entry_t;

h_sensor_entry_t entry_table_setting[MAX_SENSORS] =
{
	{ov02c10_sensor_e,	  		sensor_default_setting_app_ov02c10,   		GetSizeOfSettingTable_ov02c10},
	{ov02c10_4_sensor_e,  		sensor_default_setting_app_ov02c10_4, 		GetSizeofSettingTable_ov02c10_4},
	{ov05647_sensor_e,	  		sensor_default_setting_app_ov05647,   		GetSizeOfSettingTable_ov05647},
	{ov05647_4_sensor_e,  		sensor_default_setting_app_ov05647_4,		GetSizeOfSettingTable_ov05647_4},
	{k251_4_sensor_e,     		sensor_default_setting_app_k251_4,			GetSizeOfSettingTable_k251_4},
	{k251_parallel_sensor_e,	sensor_default_setting_app_k251_parallel,	GetSizeOfSettingTable_k251_parallel},
	{h63_sensor_e,           	sensor_default_setting_app_h63,				GetSizeOfSettingTable_h63},
	{h63_4_sensor_e,         	sensor_default_setting_app_h63_4,			GetSizeOfSettingTable_h63_4},
	{k351_s_sensor_e,		    sensor_default_setting_app_k351_500p,	    GetSizeofSettingTable_k351_serial},
	{ps5416_p_sensor_e,			sensor_default_setting_app_ps5416_parallel,	GetSizeofSettingTable_ps5416_parallel},
};


#if CONFIG_MODULE_I2C_ENABLED
i2c_controller_config_t i2c0_c_config =
{
    .ten_bit_addr               = false,
    .speed                      = I2C_SPEED_FAST,
    .enable_bus_clear           = false,
    .clear_stuck_sda            = false,
    .scl_stuck_timeout_ms       = 1,
    .sda_stuck_timeout_ms       = 1
};
#endif

#define EM_HM_SENSOR_REG_MODEL_ID_L_ADDR  			(0x0001)
#define EM_HM_SENSOR_REG_MODEL_ID_H_ADDR  			(0x0000)
#define EM_OV_SENSOR_REG_MODEL_ID_L_ADDR  			(0x300A)
#define EM_OV_SENSOR_REG_MODEL_ID_H_ADDR  			(0x300B)

#define DEFAULT_IMG_HEIGHT							270
#define DEFAULT_IMG_WIDTH							480

static i2c_instance_en g_sensor_i2c_inst = I2C0;

/*-----------------------------------------------------------------------------------------------*/
/* INTERNAL CONSTANTS AND MACROES                                                                */
/*-----------------------------------------------------------------------------------------------*/
#define SENSOR_REG_ADDR_SIZE_2_BYTE  2
#define SENSOR_REG_ADDR_SIZE_1_BYTE  1
#define SENSOR_DATA_LEN              1

static uint8_t g_slave_id;
static int sensor_addr_len;

/*-----------------------------------------------------------------------------------------------*/
/* INTERNAL FUNCTIONS DECLARATIONS                                                               */
/*-----------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------*/
/* EXTERNAL FUNCTIONS IMPLEMENTATION                                                             */
/*-----------------------------------------------------------------------------------------------*/

/**
 * @brief	set the slave ID to global variable
 *
 * @param	sensorType
 *
 * @return	Status code
 */
sensor_status_e SensorSet_i2cSlaveID(sensors_types_e sensorType)
{
	switch (sensorType)
	{
		case ov02c10_sensor_e:
		case ov02c10_4_sensor_e:
			g_slave_id = IMG_SENSOR_OV2C10_I2C_ADDRESS;
			break;
		case ov05647_sensor_e:
		case ov05647_4_sensor_e:
			g_slave_id = IMG_SENSOR_OV5647_I2C_ADDRESS;
			break;
		case k251_4_sensor_e:
		case k251_parallel_sensor_e:
			g_slave_id = IMG_SENSOR_K251_I2C_ADDRESS;
			break;
		case h63_sensor_e:
		case h63_4_sensor_e:
			g_slave_id = IMG_SENSOR_H63_I2C_ADDRESS;
			break;
		case k351_s_sensor_e:
			g_slave_id = IMG_SENSOR_K351_I2C_ADDRESS;
			break;
		case ps5416_p_sensor_e:
			g_slave_id = IMG_SENSOR_PS5416_I2C_ADDRESS;
			break;
		default:
			return SENSOR_INIT_FAIL;
	};

    return SENSOR_SUCCESS;
} /* SensorSet_i2cSlaveID */

/**
 * @brief	get SLAVE ID address which will be used during the read write to sensor
 *
 * @param	uint8_t *slave_id
 *
 * @return	Status code
 */
sensor_status_e GetSensorSlaveID(uint8_t *slave_id)
{
	*slave_id = g_slave_id;
    return SENSOR_SUCCESS;
} /* GetSensorSlaveID */


/**
 * @brief	configure the sensor according the table which will come from customer -
 * table that contain set of confiuraton
 *
 * @param	sensors_types_e sensorType, int size, SensorSetting_t *Psensor_default_setting_app
 *
 * @return	Status code
 */

sensor_status_e sensor_Config_control( sensors_types_e sensorType, int size, SensorSetting_t *Psensor_default_setting_app)
{
	 if (sensorType == k251_4_sensor_e || sensorType == k251_parallel_sensor_e
			 || (sensorType == h63_sensor_e) || (sensorType == h63_4_sensor_e)
			 || (sensorType == k351_s_sensor_e) ) {
		 sensor_addr_len = SENSOR_REG_ADDR_SIZE_1_BYTE;
	 } else {
		 sensor_addr_len = SENSOR_REG_ADDR_SIZE_2_BYTE;
	 }
     if ( set_sensor_values_from_table ( Psensor_default_setting_app, size) !=  SENSOR_SUCCESS)
     {
         LOG_ERROR (LOG_MOD_SENSOR,"Default sensor (%s) configuration failed\n", sensorName[sensorType]);
         return SENSOR_UNKNOWN_ERROR;
     }

    return SENSOR_SUCCESS;
}
/**
 * @brief	set all existing values from table to the sensor register
 *
 * @param	SensorSetting_t *pSensorSetting, uint16_t Length
 *
 * @return	Status code
 */
static volatile SensorSetting_t *dbg = 0;
sensor_status_e set_sensor_values_from_table (SensorSetting_t *pSensorSetting, uint16_t Length)
{
    uint32_t  i       = 0;
    uint8_t   val     = 0;
    uint16_t  regAddr = 0;

    dbg = pSensorSetting;

    for (i=0; i < Length; i++)
    {

        if ( Sensor_I2C_Master_W == pSensorSetting[i].I2C_ActionType )
        {  // i2c master write to sensor
           val     = pSensorSetting[i].Value;
           regAddr = pSensorSetting[i].RegAddress;
           for(uint8_t idx = 0; idx < SENSOR_I2C_MAX_RETRY; idx++)
           {
                if(sensor_set_reg_value(regAddr, val) != SENSOR_SUCCESS)
                {
                	LOG_DEBUG(LOG_MOD_SENSOR, "retry=%d, (regAddr=0x%04x, val=0x%02x) Fail\n", idx, regAddr, val);
                    if(idx >= (SENSOR_I2C_MAX_RETRY - 1))
                        return SENSOR_ERROR_I2C;
                }
                else
                {
					// printf("%x reg, %x val\n",regAddr,val);
                    if(idx > 0)
                    {
                    	LOG_DEBUG(LOG_MOD_SENSOR,"retry=%d, (regAddr=0x%04x, val=0x%02x) Success\n",idx,regAddr, val);
                    }
                    break;
                }
           }
        }
        else if (Sensor_I2C_Master_R == pSensorSetting[i].I2C_ActionType)
        {
           val = 0xFF; //default
           regAddr = pSensorSetting[i].RegAddress;
           if (sensor_get_reg_value(regAddr, &val) != SENSOR_SUCCESS)
           {
                return SENSOR_ERROR_I2C;
           }
           pSensorSetting[i].Value = val;
        }
        else if (Sensor_I2C_Master_S == pSensorSetting[i].I2C_ActionType)
        {
        	//sleep command
        	timer_wait_us(pSensorSetting[i].RegAddress * 1000);
        }
        else
        {
        	LOG_DEBUG(LOG_MOD_SENSOR,"\nSetting index = %d, unknown action=%d ", i ,pSensorSetting[i].I2C_ActionType);
        	return SENSOR_ERROR_INVALID_PARAMETERS;
        }
   }

    return SENSOR_SUCCESS;
} /* set_sensor_values_from_table */

// Good for having verification for sensor setting

/**
 * @brief	sensor_get_reg_value(uint16_t addr, uint8_t *val)
 *
 * @param	uint16_t addr, uint8_t *val
 *
 * @return	Status code
 */
sensor_status_e sensor_set_reg_value(uint16_t addr, uint8_t val)
{
    i2c_status_en ret;
	uint8_t data[3] = {0};
    i2c_blocking_config_t write_config =
    {
        .buf         = data,
        .size        = sizeof(data),
        .timeout  = 5000,
        .send_stop   = true,
    };
	if (sensor_addr_len == SENSOR_REG_ADDR_SIZE_2_BYTE) {
		data[1] = (uint8_t)(addr & 0x00FF);
		data[0] = ((addr & 0xFF00) >> 8);
		data[2] = val;
	} else {
		data[0] = (uint8_t)(addr & 0xFF);
		data[1] = val;
	}

	write_config.size = sensor_addr_len + SENSOR_DATA_LEN;

    /* Blocking Write */
    if ((ret = i2c_controller_write_blocking(g_sensor_i2c_inst, &write_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed\n");
		LOG_DEBUG(LOG_MOD_SENSOR, "<---------------- W: ERROR [%d] ---------------->\n", ret);
		return SENSOR_ERROR_I2C;
    }
	//LOG_DEBUG(LOG_MOD_SENSOR, "\n<---------------- W: addr=0x%04x  val=0x%02x ---------------->\n", (uint16_t)data[0], data[2]);
    return SENSOR_SUCCESS;
} /* sensor_set_reg_value */

/**
 * @brief	sensor_get_reg_value(uint16_t addr, uint8_t *val)
 *
 * @param	uint16_t addr, uint8_t *val
 *
 * @return	Status code
 */
sensor_status_e sensor_get_reg_value(uint16_t addr, uint8_t *val)
{
	#define SENSOR_REG_READ_SIZE_IN_BYTES (2)
	uint8_t data[SENSOR_REG_READ_SIZE_IN_BYTES+2] = {0};

    i2c_status_en ret;
	uint32_t sensor_addr = 0;
	data[0] = (uint8_t)((addr & 0xFF00) >> 8);
	data[1] = (uint8_t)(addr & 0x00FF);
	volatile static int32_t rc = 0;
    i2c_blocking_config_t write_config =
    {
        .buf         = data,
        .size        = sizeof(data),
        .timeout  = 5000,
        .send_stop   = true,
    };
    i2c_blocking_config_t read_config =
    {
        .buf        = &data[2],
        .size       = 1,
        .timeout = 5000,
        .send_stop  = true,
    };
	uint8_t slave_id = 0;
	GetSensorSlaveID(&slave_id);
	i2c_disable(g_sensor_i2c_inst);
    /* Set target addresses */
    i2c_controller_set_target_address(g_sensor_i2c_inst, slave_id);
	if (i2c_controller_get_target_address(g_sensor_i2c_inst, &sensor_addr) == I2C_OK) {
    /* Print it in hexadecimal (most common for I2C addresses) */
    LOG_INFO(LOG_MOD_GENERIC, "Controller target address: 0x%02X\n", sensor_addr);
    }
    else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");
    }
    i2c_enable(g_sensor_i2c_inst);

	write_config.size = SENSOR_REG_READ_SIZE_IN_BYTES;
    /* Blocking Write */
    if ((ret=i2c_controller_write_blocking(g_sensor_i2c_inst, &write_config)) != I2C_OK)
	{
        LOG_ERROR(LOG_MOD_I2C_MST, "415 Master write failed\n");
		LOG_DEBUG(LOG_MOD_SENSOR, "<---------------- W: ERROR [%d] ---------------->\n", ret);
		return SENSOR_ERROR_I2C;
    }
	read_config.size = SENSOR_REG_READ_SIZE_IN_BYTES;
	//LOG_DEBUG(DBG_MORE_INFO, "\n<------- 0 --------- R: addr=0x%04x  val0=0x%02x val1=0x%02x val2=0x%02x val3=0x%02x---------------->\n", addr, data[0], data[1], data[2], data[3]);
	//LOG_DEBUG(DBG_MORE_INFO, "\n<------- 1 --------- R: addr=0x%04x  val0=0x%02x val1=0x%02x val2=0x%02x val3=0x%02x---------------->\n", addr, data[0], data[1], data[2], data[3]);
    if ((ret = i2c_controller_read_blocking(g_sensor_i2c_inst, &read_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "427 Blocking read failed: %d\n", ret);
		LOG_ERROR(LOG_MOD_SENSOR, "<---------------- R: ERROR [%d] ---------------->\n",ret);
		return SENSOR_ERROR_I2C;
    }
	*val = data[2];

    return SENSOR_SUCCESS;
} /* sensor_get_reg_value */

/**
 * @brief	sensor_reg_write_control(uint16_t regAddr, uint8_t value)
 *
 * @param	uint16_t regAddr, uint8_t value
 *
 * @return	Status code
 */
sensor_status_e sensor_reg_write_control(uint16_t regAddr, uint8_t value)
{
    LOG_INFO(LOG_MOD_SENSOR,"---> sensor_reg_write_control reg: 0x%X, val: 0x%X\n", regAddr, value);
    if ( sensor_set_reg_value(regAddr, value) != SENSOR_SUCCESS)
    {
        LOG_DEBUG(LOG_MOD_SENSOR,"---> sensor reg addr write fail! reg: 0x%X\n", regAddr);
        return SENSOR_INIT_FAIL;
    }
    return SENSOR_SUCCESS;
} /* sensor_reg_write_control */

/**
 * @brief	sensor_status_e sensor_reg_read_control(uint16_t regAddr, uint8_t* value)
 *
 * @param	uint16_t regAddr, uint8_t* value
 *
 * @return	Status code
 */
sensor_status_e sensor_reg_read_control(uint16_t regAddr, uint8_t* value)
{

    //app_sensor_xsleep_ctrl(SENSORCTRL_XSLEEP_BY_CPU, 1);
    if(sensor_get_reg_value(regAddr, value) != SENSOR_SUCCESS)
    {
        LOG_DEBUG(LOG_MOD_SENSOR,"---> sensor reg addr read fail!\n");
        return SENSOR_INIT_FAIL;
    }
    return SENSOR_SUCCESS;
} /* sensor_reg_read_control */

/**
 * @brief	sensor_init_control (wake_up_reasons_e wkup_reason,sensors_types_e sensorType)
 *
 * @param	reason for wake up, sensor type , slave id address
 *
 * @return	error code
 */
sensor_status_e sensor_init_control(wake_up_reasons_e wkup_reason, sensors_types_e sensorType)
{
	if (cold_wake_up_reason_e == wkup_reason)
	{
		//Configure Clock
		// 3: XTAL24M3: XTAL24M  divdier  = 1
		hw_reg_write((GLOBAL_BASE_ADDRESS + GLOBAL_CLKOUT0_CNTL_OFFSET), 0xB);

		vTaskDelay(10);
		SensorSet_i2cSlaveID(sensorType);

		uint8_t slave_id = 0;
		uint32_t ret = 0;
		GetSensorSlaveID(&slave_id);
		LOG_INFO(LOG_MOD_SENSOR, "Sensor Slave Id:%x \n", slave_id);

		i2c_instance_en i2c_inst = (sensorType == ps5416_p_sensor_e) ?
						I2C0 :
						board_get_i2c_instance();

#if CONFIG_MODULE_I2C_ENABLED
		/*
		 * Ensure the correct I2C pinmux/attributes are applied for the selected
		 * sensor bus. This prevents "see-saw" behavior where the normal sensor
		 * path (often I2C1-based on some boards) breaks PS5416 (I2C0-based), or
		 * vice versa, depending on what was initialized first.
		 */
#ifdef board_config_i2c0_mux
		if (sensorType == ps5416_p_sensor_e) {
			board_config_i2c0_mux();
		} else {
			board_config_i2c_mux();
		}
#else
		board_config_i2c_mux();
#endif
#endif

		g_sensor_i2c_inst = i2c_inst;
		if ((ret = i2c_init(i2c_inst)) != I2C_OK) {
			LOG_ERROR(LOG_MOD_I2C_MST, "Failed to init I2C Master %d\n", i2c_inst);
		} else {
			LOG_INFO(LOG_MOD_I2C_MST, "I2C Master %d init success\n", i2c_inst);
		}

		i2c_disable(i2c_inst);
		i2c_controller_set_config(i2c_inst, &i2c0_c_config);
		/* Set target addresses */
		i2c_controller_set_target_address(i2c_inst, slave_id);
		i2c_enable(i2c_inst);

		if (entry_table_setting[sensorType].fun_ptr_size()==0)
		{
			LOG_ERROR(LOG_MOD_SENSOR, "%s: Sensor configuration not found.\n",  __func__);
			return SENSOR_INIT_FAIL;
		}
		if (SENSOR_SUCCESS != sensor_Config_control (sensorType ,entry_table_setting[sensorType].fun_ptr_size() , entry_table_setting[sensorType].table))
		{
			LOG_ERROR(LOG_MOD_SENSOR, "%s: Default sensor configuration failed!!!\n",  __func__);
	       	return SENSOR_INIT_FAIL;
		}
		LOG_INFO(LOG_MOD_SENSOR, ">>> The sensor %s has been successfully configured! <<<\n", sensorName[sensorType] );
	}

#if (CONFIG_MODULE_LP_SENSE_ENABLED)
	// Init CDM threshold. must be called once after power up
	img_sense_cdm_thresh_init(DEFAULT_IMG_HEIGHT, DEFAULT_IMG_WIDTH);
#endif

	return SENSOR_SUCCESS;

} /* sensor_init_control */
