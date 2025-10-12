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
 * @file    em_sensor_common.h
 *
 * @brief    t.b.d
 *
 *
 * @details t.b.d elaboration
 */
#ifndef _SENSOR_COMMON_H_
#define _SENSOR_COMMON_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#include "board.h"

/*-----------------------------------------------------------------------------------------------*/
/* INCLUDE FILES                                                                                 */
/*-----------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------*/
/* INTERNAL CONSTANTS AND MACROES                                                                */
/*-----------------------------------------------------------------------------------------------*/

// OV5647
#define OV5647_RESTORE_DEFAULT_VALUE						0
#define OV5647_REGISTER_CAMERA_GAIN_MSB						0x350A
#define OV5647_REGISTER_CAMERA_GAIN_LSB						0x350B
#define OV5647_REGISTER_CAMERA_EXPOSURE						0x3501
#define OV5647_REGISTER_CAMERA_AUTO_GAIN_EXPOSURE			0x3503
#define OV5647_REGISTER_CAMERA_MSB_EXPOSURE					0x3501
#define OV5647_REGISTER_CAMERA_MSB_GAIN						0x350A
#define OV5647_REGISTER_CAMERA_FLIP							0x3820
#define OV5647_DEFAULT_VALUE_CAMERA_GAIN					0x50
#define OV5647_DEFAULT_VALUE_CAMERA_EXPOSURE				0x50
#define OV5647_CAMERA_BASE_VALUE_EXPOSURE					0x04
#define OV5647_CAMERA_BASE_VALUE_GAIN						0x02
#define OV5647_ENABLE_AUTO_GAIN_EXPOSURE					0x00
#define OV5647_DISABLE_AUTO_GAIN_EXPOSURE					0x03
#define OV5647_ENABLE_FLIP									0x42
#define OV5647_DISABLE_FLIP									0x40
#define OV5647_CAMERA_GAIN_MSB_MASK							0xC0
#define OV5647_CAMERA_GAIN_LSB_MASK							0x3F
#define OV5647_CAMERA_GAIN_MSB_SHIFT						6
#define OV5647_CAMERA_GAIN_LSB_SHIFT						2

/*-----------------------------------------------------------------------------------------------*/
/* TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                          */
/*-----------------------------------------------------------------------------------------------*/
#define SENSOR_I2C_MAX_RETRY                (3)  // If I2C Master set fail, maximum retry for sensor setting
#define SENSOR_I2C_ADDR_BYTE                (2)  // I2C Master Register address length
#define SENSOR_I2C_DATA_BYTE                (1)  // I2C Master Register value length
/**
 * SENSOR Errors Type
 */

/**
 * Sensor I2C Master Action Write, Read, Delay
 */
typedef enum {
    Sensor_I2C_Master_W                 = 0,    // action I2C Master Write
    Sensor_I2C_Master_R                 = 1,    // action I2C Master Read
    Sensor_I2C_Master_S                 = 2,    // action CPU Delay ms, wait
}SENSOR_I2C_ActionType_e;

/**
 * CIS Sensor I2C Master Setting by Common Sensor Driver. You can use this structure to create table for all Sensor configuration
 */
typedef struct _SensorSetting_t {
    SENSOR_I2C_ActionType_e  I2C_ActionType; /*  CIS Sensor I2C Master Action Write, Read, Delay */
    uint16_t                 RegAddress;     /*  register address for I2C Master if I2C_ActionType == HX_I2C_Action_S, RegAddree = delay msec */
    uint8_t                  Value;          /*  register value for I2C Master if I2C_ActionType == HX_I2C_Action_S, don't (care fill 0) */
} SensorSetting_t;

#define STRUCT_SIZE_N(p,type) sizeof(p) / sizeof(type)

// wake-up reasons
typedef enum {
    cold_wake_up_reason_e        = 0,    /* power-on reason                       */
    warm_wake_up_reason_e        = 1,    /* motion detection or hand-over request */
    reset_wake_up_reason_e       = 2,    /* hard reset reason                     */
    last_wake_up_reason_e        = 3,
    max_wake_up_reason_e         = last_wake_up_reason_e
} wake_up_reasons_e;


//Sensor I2C addresses
#define IMG_SENSOR_OV2C10_I2C_ADDRESS 	0x36
#define IMG_SENSOR_OV5647_I2C_ADDRESS 	0x36
#define IMG_SENSOR_K251_I2C_ADDRESS    	0x40
#define IMG_SENSOR_H63_I2C_ADDRESS     	0x40
#define IMG_SENSOR_K351_I2C_ADDRESS     0x40

typedef enum {
    SENSOR_SUCCESS                 		= 0,    // Successful initialization
    SENSOR_ERROR_INVALID_PARAMETERS     = 1,    // ERROR MSG: Invalid parameters
    SENSOR_ERROR_I2C                    = 2,    // ERROR MSG: I2C Fail
    SENSOR_ERROR_NOT_SUPPORT            = 3,    // ERROR MSG: Not Support
    SENSOR_ERROR_BUSY                   = 4,    // ERROR MSG: SEnsor is busy (e.g. hand-over)
    SENSOR_UNKNOWN_ERROR                = 5,    // ERROR MSG: UNKNOWN ERROR
	SENSOR_INIT_FAIL                    = 6,    // ERROR MSG: UNKNOWN ERROR
} sensor_status_e;

typedef enum {
		ov02c10_sensor_e             	= 0, //480x270,   1 lane, 160 Mbps,  Raw8
        ov02c10_4_sensor_e              = 1, //1920x1080, 1 lane, 1500 Mbps, Raw10
        ov05647_sensor_e             	= 2, //480x270,   2 lane, 280 Mbps,  Raw10
        ov05647_4_sensor_e             	= 3, //640x480,   2 lane, 550 Mbps,  Raw10
		k251_4_sensor_e                 = 4, //2000x2000, 2 lane, 864 Mbps,  Raw10
		k251_parallel_sensor_e          = 5, //500x500, Raw8, 5 fps
		h63_sensor_e					= 6, //1280x720,  1 lane, 816 Mbps,  Raw10
		h63_4_sensor_e					= 7, //640x360,  1 lane, 432 Mbps,  Raw10
        k351_s_sensor_e                 = 8, //500x500, Raw8, 4 fps
} sensors_types_e;


/*-----------------------------------------------------------------------------------------------*/
/* EXTERNAL FUNCTIONS DECLARATIONS                                                               */
/*-----------------------------------------------------------------------------------------------*/
sensor_status_e sensor_init( void );
sensor_status_e SensorSet_i2cSlaveID(sensors_types_e sensorType);
sensor_status_e get_sensor_slaveID(uint8_t *slave_id);
sensor_status_e set_sensor_values_from_table (SensorSetting_t *pSensorSetting, uint16_t Length);
sensor_status_e sensor_set_reg_value(uint16_t addr, uint8_t val);
sensor_status_e sensor_get_reg_value(uint16_t addr, uint8_t *val);
sensor_status_e SensorConfigControl( sensors_types_e sensorType, int size, SensorSetting_t *Psensor_default_setting_app);
uint32_t em_get_app_custom_configuration (void);
void em_init_system (wake_up_reasons_e wkup_reason);
sensor_status_e sensor_init_control (wake_up_reasons_e wkup_reason,sensors_types_e sensorType);
sensor_status_e set_sensor_type (sensors_types_e type);
sensor_status_e sensor_reg_write_control(uint16_t regAddr, uint8_t value);
sensor_status_e sensor_reg_read_control(uint16_t regAddr, uint8_t* value);
#endif /* _SENSOR_COMMON_H_ */

/* -------------------------------------------- EOF -------------------------------------------- */
