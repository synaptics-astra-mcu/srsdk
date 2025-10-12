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
 * @file    h63_def_cfg.c
 *
 * @brief    t.b.d
 *
 *
 * @details t.b.d elaboration
 */

//****************************** Include files *********************************

#include "img_sensor_common.h"
#include "h63_def_cfg.h"


SensorSetting_t  sensor_default_setting_app_h63[] = {
		// IMGP SETINFO
		//  config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
		//	config_rx.image_prop.width = 640;		// hres
		//	config_rx.image_prop.height = 360;		// vres
		//	config_rx.image_prop.lanes = 1;
		//	config_rx.image_prop.dphy_freq = 432000;
#if (CONFIG_H63_640x360_MIPI432MBPS_LINEAR10_10FPS_1LANE_MCLK24MHZ == 1)
		{Sensor_I2C_Master_W, 0x12, 0x42},
		{Sensor_I2C_Master_W, 0x48, 0x85},
		{Sensor_I2C_Master_W, 0x48, 0x05},
		{Sensor_I2C_Master_W, 0x0E, 0x11},
		{Sensor_I2C_Master_W, 0x0F, 0x84},
		{Sensor_I2C_Master_W, 0x10, 0x24},
		{Sensor_I2C_Master_W, 0x11, 0x80},
		{Sensor_I2C_Master_W, 0x57, 0x60},
		{Sensor_I2C_Master_W, 0x58, 0x18},
		{Sensor_I2C_Master_W, 0x61, 0x10},
		{Sensor_I2C_Master_W, 0x46, 0x0A},
		{Sensor_I2C_Master_W, 0x0D, 0xA0},
		{Sensor_I2C_Master_W, 0x20, 0xC0},
		{Sensor_I2C_Master_W, 0x21, 0x03},
		{Sensor_I2C_Master_W, 0x22, 0xCA},
		{Sensor_I2C_Master_W, 0x23, 0x08},
		{Sensor_I2C_Master_W, 0x24, 0x40},
		{Sensor_I2C_Master_W, 0x25, 0x68},
		{Sensor_I2C_Master_W, 0x26, 0x11},
		{Sensor_I2C_Master_W, 0x27, 0xD5},
		{Sensor_I2C_Master_W, 0x28, 0x0B},
		{Sensor_I2C_Master_W, 0x29, 0x02},
		{Sensor_I2C_Master_W, 0x2A, 0xCB},
		{Sensor_I2C_Master_W, 0x2B, 0x12},
		{Sensor_I2C_Master_W, 0x2C, 0x00},
		{Sensor_I2C_Master_W, 0x2D, 0x00},
		{Sensor_I2C_Master_W, 0x2E, 0xBA},
		{Sensor_I2C_Master_W, 0x2F, 0x60},
		{Sensor_I2C_Master_W, 0x41, 0x84},
		{Sensor_I2C_Master_W, 0x42, 0x02},
		{Sensor_I2C_Master_W, 0x47, 0x46},
		{Sensor_I2C_Master_W, 0x76, 0x20},
		{Sensor_I2C_Master_W, 0x77, 0x03},
		{Sensor_I2C_Master_W, 0x80, 0x00},
		{Sensor_I2C_Master_W, 0xAF, 0x12},
		{Sensor_I2C_Master_W, 0x8A, 0x00},
		{Sensor_I2C_Master_W, 0xA6, 0x00},
		{Sensor_I2C_Master_W, 0x8D, 0x49},
		{Sensor_I2C_Master_W, 0xAB, 0x01},
		{Sensor_I2C_Master_W, 0x1D, 0x00},
		{Sensor_I2C_Master_W, 0x1E, 0x04},
		{Sensor_I2C_Master_W, 0x6C, 0x50},
		{Sensor_I2C_Master_W, 0x9E, 0xF8},
		{Sensor_I2C_Master_W, 0x6E, 0x2C},
		{Sensor_I2C_Master_W, 0x70, 0x8C},
		{Sensor_I2C_Master_W, 0x71, 0x6D},
		{Sensor_I2C_Master_W, 0x72, 0x6A},
		{Sensor_I2C_Master_W, 0x73, 0x46},
		{Sensor_I2C_Master_W, 0x74, 0x02},
		{Sensor_I2C_Master_W, 0x78, 0x8E},
		{Sensor_I2C_Master_W, 0x89, 0x01},
		{Sensor_I2C_Master_W, 0x6B, 0x20},
		{Sensor_I2C_Master_W, 0x86, 0x40},
		{Sensor_I2C_Master_W, 0x9C, 0xE1},
		{Sensor_I2C_Master_W, 0x3A, 0xAC},
		{Sensor_I2C_Master_W, 0x3B, 0x18},
		{Sensor_I2C_Master_W, 0x3C, 0x5D},
		{Sensor_I2C_Master_W, 0x3D, 0x80},
		{Sensor_I2C_Master_W, 0x3E, 0x6E},
		{Sensor_I2C_Master_W, 0x31, 0x07},
		{Sensor_I2C_Master_W, 0x32, 0x14},
		{Sensor_I2C_Master_W, 0x33, 0x12},
		{Sensor_I2C_Master_W, 0x34, 0x1C},
		{Sensor_I2C_Master_W, 0x35, 0x1C},
		{Sensor_I2C_Master_W, 0x56, 0x12},
		{Sensor_I2C_Master_W, 0x59, 0x20},
		{Sensor_I2C_Master_W, 0x85, 0x14},
		{Sensor_I2C_Master_W, 0x64, 0xD2},
		{Sensor_I2C_Master_W, 0x8F, 0x90},
		{Sensor_I2C_Master_W, 0xA4, 0x87},
		{Sensor_I2C_Master_W, 0xA7, 0x80},
		{Sensor_I2C_Master_W, 0xA9, 0x48},
		{Sensor_I2C_Master_W, 0x45, 0x01},
		{Sensor_I2C_Master_W, 0x5B, 0xA0},
		{Sensor_I2C_Master_W, 0x5C, 0x6C},
		{Sensor_I2C_Master_W, 0x5D, 0x44},
		{Sensor_I2C_Master_W, 0x5E, 0x81},
		{Sensor_I2C_Master_W, 0x63, 0x0F},
		{Sensor_I2C_Master_W, 0x65, 0x12},
		{Sensor_I2C_Master_W, 0x66, 0x43},
		{Sensor_I2C_Master_W, 0x67, 0x79},
		{Sensor_I2C_Master_W, 0x68, 0x00},
		{Sensor_I2C_Master_W, 0x69, 0x78},
		{Sensor_I2C_Master_W, 0x6A, 0x28},
		{Sensor_I2C_Master_W, 0x7A, 0x66},
		{Sensor_I2C_Master_W, 0xA5, 0x03},
		{Sensor_I2C_Master_W, 0x94, 0xC0},
		{Sensor_I2C_Master_W, 0x13, 0x81},
		{Sensor_I2C_Master_W, 0x96, 0x84},
		{Sensor_I2C_Master_W, 0xB7, 0x25},
		{Sensor_I2C_Master_W, 0x4A, 0x01},
		{Sensor_I2C_Master_W, 0xB5, 0x0C},
		{Sensor_I2C_Master_W, 0xA1, 0x0F},
		{Sensor_I2C_Master_W, 0xA3, 0x40},
		{Sensor_I2C_Master_W, 0xB1, 0x00},
		{Sensor_I2C_Master_W, 0x93, 0x00},
		{Sensor_I2C_Master_W, 0x7E, 0x4C},
		{Sensor_I2C_Master_W, 0x50, 0x02},
		{Sensor_I2C_Master_W, 0x49, 0x10},
		{Sensor_I2C_Master_W, 0x8E, 0x40},
		{Sensor_I2C_Master_W, 0x7F, 0x56},
		{Sensor_I2C_Master_W, 0x0C, 0x00},
		{Sensor_I2C_Master_W, 0xBC, 0x11},
		{Sensor_I2C_Master_W, 0x82, 0x00},
		{Sensor_I2C_Master_W, 0x19, 0x20},
		{Sensor_I2C_Master_W, 0x1F, 0x10},
		{Sensor_I2C_Master_W, 0x1B, 0x4F},
//		{Sensor_I2C_Master_W, 0x12, 0x02},
#endif
};

SensorSetting_t  sensor_default_setting_app_h63_4[] = {
		// IMGP SETINFO
		//  config_rx.image_prop.fmt = COLOR_FMT_BAYER10;
		//	config_rx.image_prop.width = 1280;		// hres
		//	config_rx.image_prop.height = 720;		// vres
		//	config_rx.image_prop.lanes = 1;
		//	config_rx.image_prop.dphy_freq = 864000;
#if (CONFIG_H63_1280x720_MIPI864MBPS_LINEAR10_30FPS_1LANE_MCLK24MHZ == 1)
		{Sensor_I2C_Master_W, 0x12, 0x40},
		{Sensor_I2C_Master_W, 0x48, 0x85},
		{Sensor_I2C_Master_W, 0x48, 0x05},
		{Sensor_I2C_Master_W, 0x0E, 0x11},
		{Sensor_I2C_Master_W, 0x0F, 0xA4},
		{Sensor_I2C_Master_W, 0x10, 0x48},
		{Sensor_I2C_Master_W, 0x11, 0x80},
		{Sensor_I2C_Master_W, 0x57, 0x60},
		{Sensor_I2C_Master_W, 0x58, 0x18},
		{Sensor_I2C_Master_W, 0x61, 0x10},
		{Sensor_I2C_Master_W, 0x46, 0x08},
		{Sensor_I2C_Master_W, 0x0D, 0x50},
		{Sensor_I2C_Master_W, 0x20, 0xC0},
		{Sensor_I2C_Master_W, 0x21, 0x03},
		{Sensor_I2C_Master_W, 0x22, 0xEE},
		{Sensor_I2C_Master_W, 0x23, 0x02},
		{Sensor_I2C_Master_W, 0x24, 0x80},
		{Sensor_I2C_Master_W, 0x25, 0xD0},
		{Sensor_I2C_Master_W, 0x26, 0x22},
		{Sensor_I2C_Master_W, 0x27, 0x9B},
		{Sensor_I2C_Master_W, 0x28, 0x15},
		{Sensor_I2C_Master_W, 0x29, 0x03},
		{Sensor_I2C_Master_W, 0x2A, 0x90},
		{Sensor_I2C_Master_W, 0x2B, 0x13},
		{Sensor_I2C_Master_W, 0x2C, 0x00},
		{Sensor_I2C_Master_W, 0x2D, 0x00},
		{Sensor_I2C_Master_W, 0x2E, 0xBA},
		{Sensor_I2C_Master_W, 0x2F, 0x60},
		{Sensor_I2C_Master_W, 0x41, 0x84},
		{Sensor_I2C_Master_W, 0x42, 0x02},
		{Sensor_I2C_Master_W, 0x47, 0x46},
		{Sensor_I2C_Master_W, 0x76, 0x40},
		{Sensor_I2C_Master_W, 0x77, 0x06},
		{Sensor_I2C_Master_W, 0x80, 0x01},
		{Sensor_I2C_Master_W, 0xAF, 0x22},
		{Sensor_I2C_Master_W, 0x8A, 0x00},
		{Sensor_I2C_Master_W, 0xA6, 0x00},
		{Sensor_I2C_Master_W, 0xAB, 0x00},
		{Sensor_I2C_Master_W, 0x8D, 0x49},
		{Sensor_I2C_Master_W, 0x1D, 0x00},
		{Sensor_I2C_Master_W, 0x1E, 0x04},
		{Sensor_I2C_Master_W, 0x6C, 0x50},
		{Sensor_I2C_Master_W, 0x9E, 0xF8},
		{Sensor_I2C_Master_W, 0x6E, 0x2C},
		{Sensor_I2C_Master_W, 0x70, 0xD8},
		{Sensor_I2C_Master_W, 0x71, 0xDB},
		{Sensor_I2C_Master_W, 0x72, 0xD4},
		{Sensor_I2C_Master_W, 0x73, 0x59},
		{Sensor_I2C_Master_W, 0x74, 0x02},
		{Sensor_I2C_Master_W, 0x78, 0x99},
		{Sensor_I2C_Master_W, 0x89, 0x01},
		{Sensor_I2C_Master_W, 0x6B, 0x20},
		{Sensor_I2C_Master_W, 0x86, 0x40},
		{Sensor_I2C_Master_W, 0x9C, 0xE1},
		{Sensor_I2C_Master_W, 0x3A, 0xAC},
		{Sensor_I2C_Master_W, 0x3B, 0x24},
		{Sensor_I2C_Master_W, 0x3C, 0xA6},
		{Sensor_I2C_Master_W, 0x3D, 0xE0},
		{Sensor_I2C_Master_W, 0x3E, 0xD0},
		{Sensor_I2C_Master_W, 0x31, 0x0E},
		{Sensor_I2C_Master_W, 0x32, 0x28},
		{Sensor_I2C_Master_W, 0x33, 0x20},
		{Sensor_I2C_Master_W, 0x34, 0x38},
		{Sensor_I2C_Master_W, 0x35, 0x38},
		{Sensor_I2C_Master_W, 0x56, 0x12},
		{Sensor_I2C_Master_W, 0x59, 0x40},
		{Sensor_I2C_Master_W, 0x85, 0x30},
		{Sensor_I2C_Master_W, 0x64, 0xD2},
		{Sensor_I2C_Master_W, 0x8F, 0x90},
		{Sensor_I2C_Master_W, 0xA4, 0x87},
		{Sensor_I2C_Master_W, 0xA7, 0x80},
		{Sensor_I2C_Master_W, 0xA9, 0x48},
		{Sensor_I2C_Master_W, 0x45, 0x01},
		{Sensor_I2C_Master_W, 0x5B, 0xA0},
		{Sensor_I2C_Master_W, 0x5C, 0x6C},
		{Sensor_I2C_Master_W, 0x5D, 0x44},
		{Sensor_I2C_Master_W, 0x5E, 0x81},
		{Sensor_I2C_Master_W, 0x63, 0x0F},
		{Sensor_I2C_Master_W, 0x65, 0x12},
		{Sensor_I2C_Master_W, 0x66, 0x43},
		{Sensor_I2C_Master_W, 0x67, 0x79},
		{Sensor_I2C_Master_W, 0x68, 0x00},
		{Sensor_I2C_Master_W, 0x69, 0x78},
		{Sensor_I2C_Master_W, 0x6A, 0x28},
		{Sensor_I2C_Master_W, 0x7A, 0x66},
		{Sensor_I2C_Master_W, 0xA5, 0x03},
		{Sensor_I2C_Master_W, 0x94, 0xC0},
		{Sensor_I2C_Master_W, 0x13, 0x81},
		{Sensor_I2C_Master_W, 0x96, 0x84},
		{Sensor_I2C_Master_W, 0xB7, 0x4A},
		{Sensor_I2C_Master_W, 0x4A, 0x01},
		{Sensor_I2C_Master_W, 0xB5, 0x0C},
		{Sensor_I2C_Master_W, 0xA1, 0x0F},
		{Sensor_I2C_Master_W, 0xA3, 0x40},
		{Sensor_I2C_Master_W, 0xB1, 0x00},
		{Sensor_I2C_Master_W, 0x93, 0x00},
		{Sensor_I2C_Master_W, 0x7E, 0x4C},
		{Sensor_I2C_Master_W, 0x50, 0x02},
		{Sensor_I2C_Master_W, 0x49, 0x10},
		{Sensor_I2C_Master_W, 0x8E, 0x40},
		{Sensor_I2C_Master_W, 0x7F, 0x56},
		{Sensor_I2C_Master_W, 0x0C, 0x00},
		{Sensor_I2C_Master_W, 0xBC, 0x11},
		{Sensor_I2C_Master_W, 0x82, 0x00},
		{Sensor_I2C_Master_W, 0x19, 0x20},
		{Sensor_I2C_Master_W, 0x1F, 0x10},
		{Sensor_I2C_Master_W, 0x1B, 0x4F},
//		{Sensor_I2C_Master_W, 0x12, 0x00},
#endif
};

//**************************** Function definitions ****************************
/**
 * @brief	GetSizeOfSettingTable_h63 (void)
 *
 * @param	none
 *
 * @return	size in bytes
 */

int16_t GetSizeOfSettingTable_h63 (void)
{
	return ( STRUCT_SIZE_N(sensor_default_setting_app_h63, SensorSetting_t));
}

/**
 * @brief	GetSizeOfSettingTable_h63_4 (void)
 *
 * @param	none
 *
 * @return	size in bytes
 */

int16_t GetSizeOfSettingTable_h63_4 (void)
{
	return ( STRUCT_SIZE_N(sensor_default_setting_app_h63_4, SensorSetting_t));
}
