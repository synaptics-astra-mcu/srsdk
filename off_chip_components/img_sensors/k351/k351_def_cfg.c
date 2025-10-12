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
 * @file    k351_def_cfg.c
 *
 * @brief    t.b.d
 *
 *
 * @details t.b.d elaboration
 */

//****************************** Include files *********************************

#include "img_sensor_common.h"
#include "k351_def_cfg.h"

//**************************** Macro definitions *******************************

/*-----------------------------------------------------------------------------------------------*/

SensorSetting_t  sensor_default_setting_app_k351_500p[] = {
#if CONFIG_K351_500x500_SERIAL_LINEAR8_4FPS_MCLK24MHZ
		{Sensor_I2C_Master_W, 0x12, 0x40},
		{Sensor_I2C_Master_W, 0xAD, 0x01},
		{Sensor_I2C_Master_W, 0xAD, 0x00},
		{Sensor_I2C_Master_W, 0x0E, 0x13},
		{Sensor_I2C_Master_W, 0x0F, 0x0C},
		{Sensor_I2C_Master_W, 0x10, 0x3F},
		{Sensor_I2C_Master_W, 0x0C, 0x00},
		{Sensor_I2C_Master_W, 0x67, 0x91},
		{Sensor_I2C_Master_W, 0x0D, 0x10},
		{Sensor_I2C_Master_W, 0x64, 0x31},
		{Sensor_I2C_Master_W, 0x65, 0x9D},
		{Sensor_I2C_Master_W, 0xBE, 0x18},
		{Sensor_I2C_Master_W, 0xBF, 0x60},
		{Sensor_I2C_Master_W, 0xBC, 0xC0},
		{Sensor_I2C_Master_W, 0x20, 0x2C},
		{Sensor_I2C_Master_W, 0x21, 0x01},
		{Sensor_I2C_Master_W, 0x22, 0x34},
		{Sensor_I2C_Master_W, 0x23, 0x08},
		{Sensor_I2C_Master_W, 0x24, 0xF4},
		{Sensor_I2C_Master_W, 0x25, 0xD0},
		{Sensor_I2C_Master_W, 0x26, 0x71},
		{Sensor_I2C_Master_W, 0x27, 0x10},
		{Sensor_I2C_Master_W, 0x28, 0x0D},
		{Sensor_I2C_Master_W, 0x29, 0x00},
		{Sensor_I2C_Master_W, 0x2B, 0x10},
		{Sensor_I2C_Master_W, 0x2C, 0x00},
		{Sensor_I2C_Master_W, 0x2D, 0x05},
		{Sensor_I2C_Master_W, 0x2E, 0xFA},
		{Sensor_I2C_Master_W, 0x2F, 0x14},
		{Sensor_I2C_Master_W, 0x30, 0xF8},
		{Sensor_I2C_Master_W, 0x87, 0xC5},
		{Sensor_I2C_Master_W, 0x9D, 0xB9},
		{Sensor_I2C_Master_W, 0xAC, 0x00},
		{Sensor_I2C_Master_W, 0x1D, 0x00},
		{Sensor_I2C_Master_W, 0x1E, 0x10},
		{Sensor_I2C_Master_W, 0x3A, 0x49},
		{Sensor_I2C_Master_W, 0x3B, 0x2D},
		{Sensor_I2C_Master_W, 0x3C, 0x29},
		{Sensor_I2C_Master_W, 0x3D, 0x25},
		{Sensor_I2C_Master_W, 0x3E, 0x12},
		{Sensor_I2C_Master_W, 0x3F, 0x24},
		{Sensor_I2C_Master_W, 0x42, 0x12},
		{Sensor_I2C_Master_W, 0x43, 0x00},
		{Sensor_I2C_Master_W, 0x70, 0xA0},
		{Sensor_I2C_Master_W, 0x71, 0x24},
		{Sensor_I2C_Master_W, 0x76, 0x08},
		{Sensor_I2C_Master_W, 0x06, 0x00},
		{Sensor_I2C_Master_W, 0x08, 0x04},
		{Sensor_I2C_Master_W, 0x9F, 0x4C},
		{Sensor_I2C_Master_W, 0x7E, 0x0B},
		{Sensor_I2C_Master_W, 0x31, 0x08},
		{Sensor_I2C_Master_W, 0x32, 0x04},
		{Sensor_I2C_Master_W, 0x33, 0xCC},
		{Sensor_I2C_Master_W, 0x38, 0xCA},
		{Sensor_I2C_Master_W, 0x6F, 0x00},
		{Sensor_I2C_Master_W, 0x78, 0x5F},
		{Sensor_I2C_Master_W, 0xB0, 0x14},
		{Sensor_I2C_Master_W, 0xB1, 0xA0},
		{Sensor_I2C_Master_W, 0xB2, 0x24},
		{Sensor_I2C_Master_W, 0xB3, 0x2A},
		{Sensor_I2C_Master_W, 0xB5, 0x50},
		{Sensor_I2C_Master_W, 0xB6, 0x57},
		{Sensor_I2C_Master_W, 0xB8, 0x06},
		{Sensor_I2C_Master_W, 0xB9, 0x08},
		{Sensor_I2C_Master_W, 0xBA, 0x8B},
		{Sensor_I2C_Master_W, 0xBB, 0x8E},
		{Sensor_I2C_Master_W, 0xC3, 0x90},
		{Sensor_I2C_Master_W, 0xF9, 0x00},
		{Sensor_I2C_Master_W, 0x56, 0xF1},
		{Sensor_I2C_Master_W, 0x57, 0x40},
		{Sensor_I2C_Master_W, 0x58, 0x42},
		{Sensor_I2C_Master_W, 0x59, 0x66},
		{Sensor_I2C_Master_W, 0x5A, 0x80},
		{Sensor_I2C_Master_W, 0x5B, 0x10},
		{Sensor_I2C_Master_W, 0x5C, 0x10},
		{Sensor_I2C_Master_W, 0x5D, 0x49},
		{Sensor_I2C_Master_W, 0x60, 0x40},
		{Sensor_I2C_Master_W, 0x61, 0x00},
		{Sensor_I2C_Master_W, 0x62, 0x60},
		{Sensor_I2C_Master_W, 0x68, 0x00},
		{Sensor_I2C_Master_W, 0x69, 0x90},
		{Sensor_I2C_Master_W, 0xA5, 0x08},
		{Sensor_I2C_Master_W, 0xAA, 0x00},
		{Sensor_I2C_Master_W, 0xC1, 0xC0},
		{Sensor_I2C_Master_W, 0xC4, 0x00},
		{Sensor_I2C_Master_W, 0xD4, 0xFF},
		{Sensor_I2C_Master_W, 0xEB, 0x15},
		{Sensor_I2C_Master_W, 0xEC, 0x03},
		{Sensor_I2C_Master_W, 0xE1, 0xF2},
		{Sensor_I2C_Master_W, 0x80, 0x81},
		{Sensor_I2C_Master_W, 0x81, 0x44},
		{Sensor_I2C_Master_W, 0xFB, 0x20},
		{Sensor_I2C_Master_W, 0xFC, 0x32},
		{Sensor_I2C_Master_W, 0xFA, 0x01},
		{Sensor_I2C_Master_W, 0x16, 0xFF},
		{Sensor_I2C_Master_W, 0x17, 0x08},
		{Sensor_I2C_Master_W, 0x49, 0x40},
		{Sensor_I2C_Master_W, 0x85, 0x00},
		{Sensor_I2C_Master_W, 0xB4, 0x01},
		{Sensor_I2C_Master_W, 0xD2, 0x80},
		{Sensor_I2C_Master_W, 0xD0, 0x00},
		{Sensor_I2C_Master_W, 0xD3, 0x27},
		{Sensor_I2C_Master_W, 0x39, 0x8A},
		{Sensor_I2C_Master_W, 0xFF, 0x01},
		{Sensor_I2C_Master_W, 0x74, 0x04},
		{Sensor_I2C_Master_W, 0xFF, 0x00},
		{Sensor_I2C_Master_W, 0x89, 0x00},
		{Sensor_I2C_Master_W, 0x08, 0x27},
		{Sensor_I2C_Master_W, 0x66, 0x52},
		{Sensor_I2C_Master_W, 0x6F, 0xFF},
		{Sensor_I2C_Master_W, 0xA5, 0x51},
		{Sensor_I2C_Master_W, 0xEF, 0x00},
		{Sensor_I2C_Master_W, 0xF0, 0x1E},
		{Sensor_I2C_Master_W, 0x06, 0x67},
		{Sensor_I2C_Master_W, 0x0D, 0x01},
		{Sensor_I2C_Master_W, 0x0E, 0x94},
		{Sensor_I2C_Master_W, 0x1D, 0xFF},
		{Sensor_I2C_Master_W, 0x1E, 0x7B},
		{Sensor_I2C_Master_W, 0x27, 0x08},
		{Sensor_I2C_Master_W, 0x28, 0x0A},
		{Sensor_I2C_Master_W, 0x31, 0x1A},
		{Sensor_I2C_Master_W, 0x33, 0xC2},
		{Sensor_I2C_Master_W, 0x34, 0x05},
		{Sensor_I2C_Master_W, 0x44, 0x40},
		{Sensor_I2C_Master_W, 0x56, 0xA2},
		{Sensor_I2C_Master_W, 0x5B, 0x00},
		{Sensor_I2C_Master_W, 0x5C, 0x1E},
		{Sensor_I2C_Master_W, 0x60, 0x6D},
		{Sensor_I2C_Master_W, 0x61, 0xD7},
		{Sensor_I2C_Master_W, 0x62, 0x21},
		{Sensor_I2C_Master_W, 0x63, 0x10},
		{Sensor_I2C_Master_W, 0x71, 0xA4},
		{Sensor_I2C_Master_W, 0x78, 0x4F},
		{Sensor_I2C_Master_W, 0xA3, 0x10},
		{Sensor_I2C_Master_W, 0xAA, 0x14},
		{Sensor_I2C_Master_W, 0xAB, 0xC0},
		{Sensor_I2C_Master_W, 0xB3, 0x4A},
		{Sensor_I2C_Master_W, 0xB9, 0x58},
		{Sensor_I2C_Master_W, 0xBA, 0x8F},
		{Sensor_I2C_Master_W, 0xBB, 0x8C},
		{Sensor_I2C_Master_W, 0xBE, 0x15},
		{Sensor_I2C_Master_W, 0xBF, 0x2D},
		{Sensor_I2C_Master_W, 0xCB, 0x07},
		{Sensor_I2C_Master_W, 0xD3, 0x4D},
		{Sensor_I2C_Master_W, 0xEB, 0xA5},
		{Sensor_I2C_Master_W, 0xEC, 0xDB},
		{Sensor_I2C_Master_W, 0xF1, 0x0E},
		{Sensor_I2C_Master_W, 0xF2, 0x03},
		{Sensor_I2C_Master_W, 0x01, 0x50}, // Gain control LSB
		{Sensor_I2C_Master_W, 0x13, 0x31},
		{Sensor_I2C_Master_W, 0x14, 0x40},
#endif
};


//**************************** Function definitions ****************************
/**
 * @brief	GetSizeofSettingTable_s_k351_serial (void)
 *
 * @param	none
 *
 * @return	size in bytes
 */

int16_t GetSizeofSettingTable_k351_serial(void)
{
	return (STRUCT_SIZE_N(sensor_default_setting_app_k351_500p, SensorSetting_t));
}
