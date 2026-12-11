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
 * @file    ov5647_def_cfg.c
 *
 * @brief    t.b.d
 *
 *
 * @details t.b.d elaboration
 */

//****************************** Include files *********************************

#include "img_sensor_common.h"
#include "ov5647_def_cfg.h"

//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************

#define OV5647_REG_HTS_HI			0x380c
#define OV5647_REG_HTS_LO			0x380d

#define OV5647_REG_VTS_HI			0x380e
#define OV5647_REG_VTS_LO			0x380f

/* TBD
#define ov5647_2592x1944_10bpp 		(0)
#define ov5647_1080p30_10bpp 		(0)
#define ov5647_2x2binned_10bpp		(0)
#define ov5647_640x480_10bpp		(0)
#define ov5647_480X270_10bpp		(1)
*/

/*
	OV5647 Test Pattern Register: 0x503D
	Bit[7]	-	test_pattern_en
				0 - Disable
				1 - Enable
	Bit[6]	-	rolling_bar
				0 - Disable
				1 - Enable
	Bit[5]	-	transparent_mode
				0 - Disable
				1 - Enable
	Bit[4]	-	squ_bw_mode
				1 B&W square
				0 Color square
	Bit[3:2]-	bar_style
	Bit[1:0]-	test_pattern_type
				00 Color bar
				01 Square
				10 Random data
				11 Input data
*/

/*-----------------------------------------------------------------------------------------------*/

SensorSetting_t  sensor_default_setting_app_ov05647[] = {

#if (CONFIG_OV05647_640x480_MIPI280MBPS_LINEAR10_30FPS_2LANE_MCLK24MHZ == 1)

	{Sensor_I2C_Master_W,  0x0100, 0x00},
	{Sensor_I2C_Master_W,  0x0103, 0x01},
	{Sensor_I2C_Master_W,  0x3035, 0x11},
	{Sensor_I2C_Master_W,  0x3036, 0x46},
	{Sensor_I2C_Master_W,  0x303c, 0x11},
	{Sensor_I2C_Master_W,  0x3821, 0x07},// mirror
	{Sensor_I2C_Master_W,  0x3820, 0x42},// flip
	{Sensor_I2C_Master_W,  0x370c, 0x03},
	{Sensor_I2C_Master_W,  0x3612, 0x59},
	{Sensor_I2C_Master_W,  0x3618, 0x00},
	{Sensor_I2C_Master_W,  0x5000, 0x06},
	{Sensor_I2C_Master_W,  0x5003, 0x0a},
	{Sensor_I2C_Master_W,  0x5a00, 0x08},
	{Sensor_I2C_Master_W,  0x3000, 0xff},
	{Sensor_I2C_Master_W,  0x3001, 0xff},
	{Sensor_I2C_Master_W,  0x3002, 0xff},
	{Sensor_I2C_Master_W,  0x301d, 0xf0},
	{Sensor_I2C_Master_W,  0x3a18, 0x00},
	{Sensor_I2C_Master_W,  0x3a19, 0xf8},
	{Sensor_I2C_Master_W,  0x3c01, 0x80},
	{Sensor_I2C_Master_W,  0x3b07, 0x0c},
	{Sensor_I2C_Master_W,  0x380c, 0x07},// timing HTS MSb
	{Sensor_I2C_Master_W,  0x380d, 0x3c},// timing HTS LSb
	{Sensor_I2C_Master_W,  0x380e, 0x01},// timing VTS MSb
	{Sensor_I2C_Master_W,  0x380f, 0xf8},// timing VTS LSb
	{Sensor_I2C_Master_W,  0x3814, 0x71},
	{Sensor_I2C_Master_W,  0x3815, 0x71},
	{Sensor_I2C_Master_W,  0x3708, 0x64},
	{Sensor_I2C_Master_W,  0x3709, 0x52},
	{Sensor_I2C_Master_W,  0x3808, 0x02},// 640 MSb
	{Sensor_I2C_Master_W,  0x3809, 0x80},// 640 LSb
	{Sensor_I2C_Master_W,  0x380a, 0x01},// 480 MSb
	{Sensor_I2C_Master_W,  0x380b, 0xe0},// 480 LSb
//	{Sensor_I2C_Master_W,  0x3808, 0x01},// 320
//	{Sensor_I2C_Master_W,  0x3809, 0x40},// 320
//	{Sensor_I2C_Master_W,  0x380a, 0x05},// 240
//	{Sensor_I2C_Master_W,  0x380b, 0x76},// 240
	{Sensor_I2C_Master_W,  0x3800, 0x00},
	{Sensor_I2C_Master_W,  0x3801, 0x10},
	{Sensor_I2C_Master_W,  0x3802, 0x00},
	{Sensor_I2C_Master_W,  0x3803, 0x00},
	{Sensor_I2C_Master_W,  0x3804, 0x0a},
	{Sensor_I2C_Master_W,  0x3805, 0x2f},
	{Sensor_I2C_Master_W,  0x3806, 0x07},

	{Sensor_I2C_Master_W,  0x3807, 0x9f},

	{Sensor_I2C_Master_W,  0x3630, 0x2e},
	{Sensor_I2C_Master_W,  0x3632, 0xe2},
	{Sensor_I2C_Master_W,  0x3633, 0x23},
	{Sensor_I2C_Master_W,  0x3634, 0x44},
	{Sensor_I2C_Master_W,  0x3620, 0x64},
	{Sensor_I2C_Master_W,  0x3621, 0xe0},
	{Sensor_I2C_Master_W,  0x3600, 0x37},
	{Sensor_I2C_Master_W,  0x3704, 0xa0},
	{Sensor_I2C_Master_W,  0x3703, 0x5a},
	{Sensor_I2C_Master_W,  0x3715, 0x78},
	{Sensor_I2C_Master_W,  0x3717, 0x01},
	{Sensor_I2C_Master_W,  0x3731, 0x02},
	{Sensor_I2C_Master_W,  0x370b, 0x60},
	{Sensor_I2C_Master_W,  0x3705, 0x1a},
	{Sensor_I2C_Master_W,  0x3f05, 0x02},
	{Sensor_I2C_Master_W,  0x3f06, 0x10},
	{Sensor_I2C_Master_W,  0x3f01, 0x0a},
	{Sensor_I2C_Master_W,  0x3a08, 0x01},
	{Sensor_I2C_Master_W,  0x3a09, 0x2e},
	{Sensor_I2C_Master_W,  0x3a0a, 0x00},
	{Sensor_I2C_Master_W,  0x3a0b, 0xfb},
	{Sensor_I2C_Master_W,  0x3a0d, 0x02},
	{Sensor_I2C_Master_W,  0x3a0e, 0x01},
	{Sensor_I2C_Master_W,  0x3a0f, 0x58},
	{Sensor_I2C_Master_W,  0x3a10, 0x50},
	{Sensor_I2C_Master_W,  0x3a1b, 0x58},
	{Sensor_I2C_Master_W,  0x3a1e, 0x50},
	{Sensor_I2C_Master_W,  0x3a11, 0x60},
	{Sensor_I2C_Master_W,  0x3a1f, 0x28},
	{Sensor_I2C_Master_W,  0x4001, 0x02},
	{Sensor_I2C_Master_W,  0x4004, 0x02},
	{Sensor_I2C_Master_W,  0x4000, 0x09},
	{Sensor_I2C_Master_W,  0x3000, 0x00},
	{Sensor_I2C_Master_W,  0x3001, 0x00},
	{Sensor_I2C_Master_W,  0x3002, 0x00},

	{Sensor_I2C_Master_W,  0x301c, 0xfc},
	{Sensor_I2C_Master_W,  0x3636, 0x06},
	{Sensor_I2C_Master_W,  0x3016, 0x08},
	{Sensor_I2C_Master_W,  0x3827, 0xec},
	{Sensor_I2C_Master_W,  0x3018, 0x44},
	{Sensor_I2C_Master_W,  0x3035, 0x21},
	{Sensor_I2C_Master_W,  0x3106, 0xf5},
	{Sensor_I2C_Master_W,  0x3034, 0x1a},
	{Sensor_I2C_Master_W,  0x301c, 0xf8},
	{Sensor_I2C_Master_W,  0x4800, 0x34},// line synchronization ON
	{Sensor_I2C_Master_W,  0x3503, 0x03},// enable manual gain & manual exposure
	{Sensor_I2C_Master_W,  0x350b, 0x64},// gain MSb
	{Sensor_I2C_Master_W,  0x3501, 0x50},// exposure MSb
	{Sensor_I2C_Master_W,  0x0100, 0x01},

#elif (CONFIG_OV05647_480x270_MIPI550MBPS_LINEAR10_30FPS_2LANE_MCLK24MHZ == 1)

	{Sensor_I2C_Master_W,  0x0100, 0x00},
	{Sensor_I2C_Master_W,  0x0103, 0x01},
	{Sensor_I2C_Master_W,  0x3035, 0x11},
	{Sensor_I2C_Master_W,  0x3036, 0x46},
	{Sensor_I2C_Master_W,  0x303c, 0x11},
	{Sensor_I2C_Master_W,  0x3821, 0x00},// mirror
	{Sensor_I2C_Master_W,  0x3820, 0x42},// flip
	{Sensor_I2C_Master_W,  0x370c, 0x03},
	{Sensor_I2C_Master_W,  0x3612, 0x59},
	{Sensor_I2C_Master_W,  0x3618, 0x00},
	{Sensor_I2C_Master_W,  0x5000, 0x06},
	{Sensor_I2C_Master_W,  0x5003, 0x08},
	{Sensor_I2C_Master_W,  0x5a00, 0x08},
	{Sensor_I2C_Master_W,  0x3000, 0xff},
	{Sensor_I2C_Master_W,  0x3001, 0xff},
	{Sensor_I2C_Master_W,  0x3002, 0xff},
	{Sensor_I2C_Master_W,  0x301d, 0xf0},
	{Sensor_I2C_Master_W,  0x3a18, 0x00},
	{Sensor_I2C_Master_W,  0x3a19, 0xf8},
	{Sensor_I2C_Master_W,  0x3c01, 0x80},
	{Sensor_I2C_Master_W,  0x3b07, 0x0c},
	{Sensor_I2C_Master_W,  0x380c, 0x07},// timing HTS MSb
	{Sensor_I2C_Master_W,  0x380d, 0x3c},// timing HTS LSb
	{Sensor_I2C_Master_W,  0x380e, 0x01},// timing VTS MSb
	{Sensor_I2C_Master_W,  0x380f, 0xf8},// timing VTS LSb
	{Sensor_I2C_Master_W,  0x3814, 0x71},
	{Sensor_I2C_Master_W,  0x3815, 0x71},
	{Sensor_I2C_Master_W,  0x3708, 0x64},
	{Sensor_I2C_Master_W,  0x3709, 0x52},
	{Sensor_I2C_Master_W,  0x3808, 0x01},// 480 MSb
	{Sensor_I2C_Master_W,  0x3809, 0xe0},// 480 LSb
	{Sensor_I2C_Master_W,  0x380a, 0x01},// 270 MSb
	{Sensor_I2C_Master_W,  0x380b, 0x0e},// 270 LSb
	{Sensor_I2C_Master_W,  0x3800, 0x00},
	{Sensor_I2C_Master_W,  0x3801, 0x10},
	{Sensor_I2C_Master_W,  0x3802, 0x00},
	{Sensor_I2C_Master_W,  0x3803, 0x00},
	{Sensor_I2C_Master_W,  0x3804, 0x0a},
	{Sensor_I2C_Master_W,  0x3805, 0x2f},
	{Sensor_I2C_Master_W,  0x3806, 0x07},
	{Sensor_I2C_Master_W,  0x3807, 0x9f},
	{Sensor_I2C_Master_W,  0x3630, 0x2e},
	{Sensor_I2C_Master_W,  0x3632, 0xe2},
	{Sensor_I2C_Master_W,  0x3633, 0x23},
	{Sensor_I2C_Master_W,  0x3634, 0x44},
	{Sensor_I2C_Master_W,  0x3620, 0x64},
	{Sensor_I2C_Master_W,  0x3621, 0xe0},
	{Sensor_I2C_Master_W,  0x3600, 0x37},
	{Sensor_I2C_Master_W,  0x3704, 0xa0},
	{Sensor_I2C_Master_W,  0x3703, 0x5a},
	{Sensor_I2C_Master_W,  0x3715, 0x78},
	{Sensor_I2C_Master_W,  0x3717, 0x01},
	{Sensor_I2C_Master_W,  0x3731, 0x02},
	{Sensor_I2C_Master_W,  0x370b, 0x60},
	{Sensor_I2C_Master_W,  0x3705, 0x1a},
	{Sensor_I2C_Master_W,  0x3f05, 0x02},
	{Sensor_I2C_Master_W,  0x3f06, 0x10},
	{Sensor_I2C_Master_W,  0x3f01, 0x0a},
	{Sensor_I2C_Master_W,  0x3a08, 0x01},
	{Sensor_I2C_Master_W,  0x3a09, 0x2e},
	{Sensor_I2C_Master_W,  0x3a0a, 0x00},
	{Sensor_I2C_Master_W,  0x3a0b, 0xfb},
	{Sensor_I2C_Master_W,  0x3a0d, 0x02},
	{Sensor_I2C_Master_W,  0x3a0e, 0x01},
	{Sensor_I2C_Master_W,  0x3a0f, 0x58},
	{Sensor_I2C_Master_W,  0x3a10, 0x50},
	{Sensor_I2C_Master_W,  0x3a1b, 0x58},
	{Sensor_I2C_Master_W,  0x3a1e, 0x50},
	{Sensor_I2C_Master_W,  0x3a11, 0x60},
	{Sensor_I2C_Master_W,  0x3a1f, 0x28},
	{Sensor_I2C_Master_W,  0x4001, 0x02},
	{Sensor_I2C_Master_W,  0x4004, 0x02},
	{Sensor_I2C_Master_W,  0x4000, 0x09},
	{Sensor_I2C_Master_W,  0x3000, 0x00},
	{Sensor_I2C_Master_W,  0x3001, 0x00},
	{Sensor_I2C_Master_W,  0x3002, 0x00},
	{Sensor_I2C_Master_W,  0x3017, 0xe0},
	{Sensor_I2C_Master_W,  0x301c, 0xfc},
	{Sensor_I2C_Master_W,  0x3636, 0x06},
	{Sensor_I2C_Master_W,  0x3016, 0x08},
	{Sensor_I2C_Master_W,  0x3827, 0xec},
	{Sensor_I2C_Master_W,  0x3018, 0x44},
	{Sensor_I2C_Master_W,  0x3035, 0x21},
	{Sensor_I2C_Master_W,  0x3106, 0xf5},
	{Sensor_I2C_Master_W,  0x3034, 0x1a},
	{Sensor_I2C_Master_W,  0x301c, 0xf8},
	{Sensor_I2C_Master_W,  0x4800, 0x34},
	{Sensor_I2C_Master_W,  0x3503, 0x03},// enable manual gain & manual exposure
	{Sensor_I2C_Master_W,  0x350b, 0x64},// gain MSb
	{Sensor_I2C_Master_W,  0x3501, 0x50},// exposure MSb
	{Sensor_I2C_Master_W,  0x0100, 0x01},

	#elif (CONFIG_OV05647_1280x720_MIPI280MBPS_LINEAR10_30FPS_2LANE_MCLK24MHZ == 1)

	{Sensor_I2C_Master_W, 0x0100, 0x00},
	{Sensor_I2C_Master_W, 0x0103, 0x01},
	{Sensor_I2C_Master_W, 0x3035, 0x11},
	{Sensor_I2C_Master_W, 0x3036, 0x64},
	{Sensor_I2C_Master_W, 0x303c, 0x11},
	{Sensor_I2C_Master_W, 0x3821, 0x07},
	{Sensor_I2C_Master_W, 0x3820, 0x42},
	{Sensor_I2C_Master_W, 0x370c, 0x0f},
	{Sensor_I2C_Master_W, 0x3612, 0x59},
	{Sensor_I2C_Master_W, 0x3618, 0x00},
	{Sensor_I2C_Master_W, 0x5000, 0x06},
	{Sensor_I2C_Master_W,  0x5003, 0x0a},
	{Sensor_I2C_Master_W, 0x5a00, 0x08},
	{Sensor_I2C_Master_W, 0x3000, 0xff},
	{Sensor_I2C_Master_W, 0x3001, 0xff},
	{Sensor_I2C_Master_W, 0x3002, 0xff},
	{Sensor_I2C_Master_W, 0x301d, 0xf0},
	{Sensor_I2C_Master_W, 0x3a18, 0x00},
	{Sensor_I2C_Master_W, 0x3a19, 0xf8},
	{Sensor_I2C_Master_W, 0x3c01, 0x80},
	{Sensor_I2C_Master_W, 0x3b07, 0x0c},
	{Sensor_I2C_Master_W, 0x3500, 0x00},
	{Sensor_I2C_Master_W, 0x3501, 0x29},
	{Sensor_I2C_Master_W, 0x3502, 0xe0},
	{Sensor_I2C_Master_W, 0x380c, 0x07},
	{Sensor_I2C_Master_W, 0x380d, 0x00},
	{Sensor_I2C_Master_W, 0x380e, 0x05},
	{Sensor_I2C_Master_W, 0x380f, 0xd0},
	{Sensor_I2C_Master_W, 0x3814, 0x31},
	{Sensor_I2C_Master_W, 0x3815, 0x31},
	{Sensor_I2C_Master_W, 0x3708, 0x64},
	{Sensor_I2C_Master_W, 0x3709, 0x52},
	{Sensor_I2C_Master_W, 0x3808, 0x05},
	{Sensor_I2C_Master_W, 0x3809, 0x00},
	{Sensor_I2C_Master_W, 0x380a, 0x02},
	{Sensor_I2C_Master_W, 0x380b, 0xd0},
	{Sensor_I2C_Master_W, 0x3800, 0x00},
	{Sensor_I2C_Master_W, 0x3801, 0x18},
	{Sensor_I2C_Master_W, 0x3802, 0x00},
	{Sensor_I2C_Master_W, 0x3803, 0xf8},
	{Sensor_I2C_Master_W, 0x3804, 0x0a},
	{Sensor_I2C_Master_W, 0x3805, 0x27},
	{Sensor_I2C_Master_W, 0x3806, 0x06},
	{Sensor_I2C_Master_W, 0x3807, 0xa7},
	{Sensor_I2C_Master_W, 0x3630, 0x2e},
	{Sensor_I2C_Master_W, 0x3632, 0xe2},
	{Sensor_I2C_Master_W, 0x3633, 0x23},
	{Sensor_I2C_Master_W, 0x3634, 0x44},
	{Sensor_I2C_Master_W, 0x3620, 0x64},
	{Sensor_I2C_Master_W, 0x3621, 0xe0},
	{Sensor_I2C_Master_W, 0x3600, 0x37},
	{Sensor_I2C_Master_W, 0x3704, 0xa0},
	{Sensor_I2C_Master_W, 0x3703, 0x5a},
	{Sensor_I2C_Master_W, 0x3715, 0x78},
	{Sensor_I2C_Master_W, 0x3717, 0x01},
	{Sensor_I2C_Master_W, 0x3731, 0x02},
	{Sensor_I2C_Master_W, 0x370b, 0x60},
	{Sensor_I2C_Master_W, 0x3705, 0x1a},
	{Sensor_I2C_Master_W, 0x3f05, 0x02},
	{Sensor_I2C_Master_W, 0x3f06, 0x10},
	{Sensor_I2C_Master_W, 0x3f01, 0x0a},
	{Sensor_I2C_Master_W, 0x3503, 0x03},
	{Sensor_I2C_Master_W, 0x3a08, 0x01},
	{Sensor_I2C_Master_W, 0x3a09, 0xbe},
	{Sensor_I2C_Master_W, 0x3a0a, 0x01},
	{Sensor_I2C_Master_W, 0x3a0b, 0x74},
	{Sensor_I2C_Master_W, 0x3a0d, 0x02},
	{Sensor_I2C_Master_W, 0x3a0e, 0x01},
	{Sensor_I2C_Master_W, 0x3a0f, 0x58},
	{Sensor_I2C_Master_W, 0x3a10, 0x50},
	{Sensor_I2C_Master_W, 0x3a1b, 0x58},
	{Sensor_I2C_Master_W, 0x3a1e, 0x50},
	{Sensor_I2C_Master_W, 0x3a11, 0x60},
	{Sensor_I2C_Master_W, 0x3a1f, 0x28},
	{Sensor_I2C_Master_W, 0x4001, 0x02},
	{Sensor_I2C_Master_W, 0x4004, 0x02},
	{Sensor_I2C_Master_W, 0x4000, 0x09},
	{Sensor_I2C_Master_W, 0x3000, 0x00},
	{Sensor_I2C_Master_W, 0x3001, 0x00},
	{Sensor_I2C_Master_W, 0x3002, 0x00},
	
	{Sensor_I2C_Master_W, 0x301c, 0xfc},
	{Sensor_I2C_Master_W, 0x3636, 0x06},
	{Sensor_I2C_Master_W, 0x3016, 0x08},
	{Sensor_I2C_Master_W, 0x3827, 0xec},
	{Sensor_I2C_Master_W, 0x3018, 0x44},
	{Sensor_I2C_Master_W, 0x3035, 0x21},
	{Sensor_I2C_Master_W, 0x3106, 0xf5},
	{Sensor_I2C_Master_W, 0x3034, 0x1a},
	{Sensor_I2C_Master_W, 0x301c, 0xf8},
	{Sensor_I2C_Master_W,  0x4800, 0x34},/* line synchronization ON */
	{Sensor_I2C_Master_W,  0x3503, 0x03},/* enable manual gain & manual exposure */
	{Sensor_I2C_Master_W,  0x350b, 0x64},/* gain MSb */
	{Sensor_I2C_Master_W,  0x3501, 0x50},/* exposure MSb */
	{Sensor_I2C_Master_W,  0x0100, 0x01},

#elif (CONFIG_OV05647_1280x720_MIPI280MBPS_LINEAR10_60FPS_2LANE_MCLK24MHZ == 1)

	{Sensor_I2C_Master_W, 0x0100, 0x00},
	{Sensor_I2C_Master_W, 0x0103, 0x01},
	{Sensor_I2C_Master_W, 0x3034, 0x1a},
	{Sensor_I2C_Master_W, 0x3035, 0x21},
	{Sensor_I2C_Master_W, 0x3036, 0x62},
	{Sensor_I2C_Master_W, 0x303c, 0x11},
	{Sensor_I2C_Master_W, 0x3106, 0xf5},
	{Sensor_I2C_Master_W, 0x3821, 0x04},
	{Sensor_I2C_Master_W, 0x3820, 0x41},
	{Sensor_I2C_Master_W, 0x3827, 0xec},
	{Sensor_I2C_Master_W, 0x370c, 0x03},
	{Sensor_I2C_Master_W, 0x3612, 0x59},
	{Sensor_I2C_Master_W, 0x3618, 0x00},
	{Sensor_I2C_Master_W, 0x5000, 0x06},
	{Sensor_I2C_Master_W, 0x5002, 0x41},
	{Sensor_I2C_Master_W, 0x5003, 0x08},
	{Sensor_I2C_Master_W, 0x5a00, 0x08},
	{Sensor_I2C_Master_W, 0x3000, 0x00},
	{Sensor_I2C_Master_W, 0x3001, 0x00},
	{Sensor_I2C_Master_W, 0x3002, 0x00},
	{Sensor_I2C_Master_W, 0x3016, 0x08},
	{Sensor_I2C_Master_W, 0x3017, 0xe0},
	{Sensor_I2C_Master_W, 0x3018, 0x44},
	{Sensor_I2C_Master_W, 0x301c, 0xf8},
	{Sensor_I2C_Master_W, 0x301d, 0xf0},
	{Sensor_I2C_Master_W, 0x3a18, 0x00},
	{Sensor_I2C_Master_W, 0x3a19, 0xf8},
	{Sensor_I2C_Master_W, 0x3c01, 0x80},
	{Sensor_I2C_Master_W, 0x3b07, 0x0c},
	{Sensor_I2C_Master_W, 0x380c, 0x07},
	{Sensor_I2C_Master_W, 0x380d, 0x00},
	{Sensor_I2C_Master_W, 0x380e, 0x02},
	{Sensor_I2C_Master_W, 0x380f, 0xe8},
	{Sensor_I2C_Master_W, 0x3814, 0x31},
	{Sensor_I2C_Master_W, 0x3815, 0x31},
	{Sensor_I2C_Master_W, 0x3708, 0x64},
	{Sensor_I2C_Master_W, 0x3709, 0x52},
	{Sensor_I2C_Master_W, 0x3808, 0x05},
	{Sensor_I2C_Master_W, 0x3809, 0x00},
	{Sensor_I2C_Master_W, 0x380a, 0x02},
	{Sensor_I2C_Master_W, 0x380b, 0xd0},
	{Sensor_I2C_Master_W, 0x3800, 0x00},
	{Sensor_I2C_Master_W, 0x3801, 0x18},
	{Sensor_I2C_Master_W, 0x3802, 0x00},
	{Sensor_I2C_Master_W, 0x3803, 0xf8},
	{Sensor_I2C_Master_W, 0x3804, 0x0a},
	{Sensor_I2C_Master_W, 0x3805, 0x27},
	{Sensor_I2C_Master_W, 0x3806, 0x06},
	{Sensor_I2C_Master_W, 0x3807, 0xa7},
	{Sensor_I2C_Master_W, 0x3811, 0x04},
	{Sensor_I2C_Master_W, 0x3813, 0x02},
	{Sensor_I2C_Master_W, 0x3630, 0x2e},
	{Sensor_I2C_Master_W, 0x3632, 0xe2},
	{Sensor_I2C_Master_W, 0x3633, 0x23},
	{Sensor_I2C_Master_W, 0x3634, 0x44},
	{Sensor_I2C_Master_W, 0x3636, 0x06},
	{Sensor_I2C_Master_W, 0x3620, 0x64},
	{Sensor_I2C_Master_W, 0x3621, 0xe0},
	{Sensor_I2C_Master_W, 0x3600, 0x37},
	{Sensor_I2C_Master_W, 0x3704, 0xa0},
	{Sensor_I2C_Master_W, 0x3703, 0x5a},
	{Sensor_I2C_Master_W, 0x3715, 0x78},
	{Sensor_I2C_Master_W, 0x3717, 0x01},
	{Sensor_I2C_Master_W, 0x3731, 0x02},
	{Sensor_I2C_Master_W, 0x370b, 0x60},
	{Sensor_I2C_Master_W, 0x3705, 0x1a},
	{Sensor_I2C_Master_W, 0x3f05, 0x02},
	{Sensor_I2C_Master_W, 0x3f06, 0x10},
	{Sensor_I2C_Master_W, 0x3f01, 0x0a},
	{Sensor_I2C_Master_W, 0x3a08, 0x01},
	{Sensor_I2C_Master_W, 0x3a09, 0xbe},
	{Sensor_I2C_Master_W, 0x3a0a, 0x01},
	{Sensor_I2C_Master_W, 0x3a0b, 0x74},
	{Sensor_I2C_Master_W, 0x3a0d, 0x02},
	{Sensor_I2C_Master_W, 0x3a0e, 0x01},
	{Sensor_I2C_Master_W, 0x3a0f, 0x58},
	{Sensor_I2C_Master_W, 0x3a10, 0x50},
	{Sensor_I2C_Master_W, 0x3a1b, 0x58},
	{Sensor_I2C_Master_W, 0x3a1e, 0x50},
	{Sensor_I2C_Master_W, 0x3a11, 0x60},
	{Sensor_I2C_Master_W, 0x3a1f, 0x28},
	{Sensor_I2C_Master_W, 0x4001, 0x02},
	{Sensor_I2C_Master_W, 0x4004, 0x02},
	{Sensor_I2C_Master_W, 0x4000, 0x09},
	{Sensor_I2C_Master_W, 0x4837, 0x19},
	{Sensor_I2C_Master_W, 0x4800, 0x34},
	{Sensor_I2C_Master_W, 0x3503, 0x03},
	{Sensor_I2C_Master_W, 0x350b, 0x64},
	{Sensor_I2C_Master_W, 0x3501, 0x50},
	{Sensor_I2C_Master_W, 0x0100, 0x01},
#endif
};
SensorSetting_t  sensor_default_setting_app_ov05647_4[] = {
		{Sensor_I2C_Master_W,0x0100,0x00},
		{Sensor_I2C_Master_W,0x0103,0x01},
		{Sensor_I2C_Master_W,0x3035,0x11},
		{Sensor_I2C_Master_W,0x3036,0x46},
		{Sensor_I2C_Master_W,0x303c,0x11},
		{Sensor_I2C_Master_W,0x3821,0x07},
		{Sensor_I2C_Master_W,0x370c,0x0f},
		{Sensor_I2C_Master_W,0x3612,0x59},
		{Sensor_I2C_Master_W,0x3618,0x00},
		{Sensor_I2C_Master_W,0x5000,0x06},
		{Sensor_I2C_Master_W,0x5002,0x40},
		{Sensor_I2C_Master_W,0x5003,0x08},
		{Sensor_I2C_Master_W,0x5a00,0x08},
		{Sensor_I2C_Master_W,0x3000,0xff},
		{Sensor_I2C_Master_W,0x3001,0xff},
		{Sensor_I2C_Master_W,0x3002,0xff},
		{Sensor_I2C_Master_W,0x301d,0xf0},
		{Sensor_I2C_Master_W,0x3a18,0x00},
		{Sensor_I2C_Master_W,0x3a19,0xf8},
		{Sensor_I2C_Master_W,0x3c01,0x80},
		{Sensor_I2C_Master_W,0x3b07,0x0c},
		{Sensor_I2C_Master_W,0x380c,0x07},
		{Sensor_I2C_Master_W,0x380d,0x3c},
		{Sensor_I2C_Master_W,0x380e,0x01},
		{Sensor_I2C_Master_W,0x380f,0xf8},
		{Sensor_I2C_Master_W,0x3814,0x71},
		{Sensor_I2C_Master_W,0x3815,0x71},
		{Sensor_I2C_Master_W,0x3708,0x64},
		{Sensor_I2C_Master_W,0x3709,0x52},
		{Sensor_I2C_Master_W,0x3808,0x02},
		{Sensor_I2C_Master_W,0x3809,0x80},
		{Sensor_I2C_Master_W,0x380a,0x01},
		{Sensor_I2C_Master_W,0x380b,0xe0},
		{Sensor_I2C_Master_W,0x3800,0x00},
		{Sensor_I2C_Master_W,0x3801,0x10},
		{Sensor_I2C_Master_W,0x3802,0x00},
		{Sensor_I2C_Master_W,0x3803,0x00},
		{Sensor_I2C_Master_W,0x3804,0x0a},
		{Sensor_I2C_Master_W,0x3805,0x2f},
		{Sensor_I2C_Master_W,0x3806,0x07},
		{Sensor_I2C_Master_W,0x3807,0x9f},
		{Sensor_I2C_Master_W,0x3630,0x2e},
		{Sensor_I2C_Master_W,0x3632,0xe2},
		{Sensor_I2C_Master_W,0x3633,0x23},
		{Sensor_I2C_Master_W,0x3634,0x44},
		{Sensor_I2C_Master_W,0x3620,0x64},
		{Sensor_I2C_Master_W,0x3621,0xe0},
		{Sensor_I2C_Master_W,0x3600,0x37},
		{Sensor_I2C_Master_W,0x3704,0xa0},
		{Sensor_I2C_Master_W,0x3703,0x5a},
		{Sensor_I2C_Master_W,0x3715,0x78},
		{Sensor_I2C_Master_W,0x3717,0x01},
		{Sensor_I2C_Master_W,0x3731,0x02},
		{Sensor_I2C_Master_W,0x370b,0x60},
		{Sensor_I2C_Master_W,0x3705,0x1a},
		{Sensor_I2C_Master_W,0x3f05,0x02},
		{Sensor_I2C_Master_W,0x3f06,0x10},
		{Sensor_I2C_Master_W,0x3f01,0x0a},
		{Sensor_I2C_Master_W,0x3a08,0x01},
		{Sensor_I2C_Master_W,0x3a09,0x2e},
		{Sensor_I2C_Master_W,0x3a0a,0x00},
		{Sensor_I2C_Master_W,0x3a0b,0xfb},
		{Sensor_I2C_Master_W,0x3a0d,0x02},
		{Sensor_I2C_Master_W,0x3a0e,0x01},
		{Sensor_I2C_Master_W,0x3a0f,0x58},
		{Sensor_I2C_Master_W,0x3a10,0x50},
		{Sensor_I2C_Master_W,0x3a1b,0x58},
		{Sensor_I2C_Master_W,0x3a1e,0x50},
		{Sensor_I2C_Master_W,0x3a11,0x60},
		{Sensor_I2C_Master_W,0x3a1f,0x28},
		{Sensor_I2C_Master_W,0x4001,0x02},
		{Sensor_I2C_Master_W,0x4004,0x02},
		{Sensor_I2C_Master_W,0x4000,0x09},
		{Sensor_I2C_Master_W,0x4050,0x6e},
		{Sensor_I2C_Master_W,0x4051,0x8f},
		{Sensor_I2C_Master_W,0x0100,0x01},
		{Sensor_I2C_Master_W,0x3000,0x00},
		{Sensor_I2C_Master_W,0x3001,0x00},
		{Sensor_I2C_Master_W,0x3002,0x00},
		{Sensor_I2C_Master_W,0x3017,0xe0},
		{Sensor_I2C_Master_W,0x301c,0xfc},
		{Sensor_I2C_Master_W,0x3636,0x06},
		{Sensor_I2C_Master_W,0x3016,0x08},
		{Sensor_I2C_Master_W,0x3827,0xec},
		{Sensor_I2C_Master_W,0x3018,0x44},
		{Sensor_I2C_Master_W,0x3035,0x21},
		{Sensor_I2C_Master_W,0x3106,0xf5},
		{Sensor_I2C_Master_W,0x3034,0x1a},
		{Sensor_I2C_Master_W,0x301c,0xf8},
		{Sensor_I2C_Master_W,0x4800,0x24},//line,0xsynchronization,0xON
		{Sensor_I2C_Master_W,0x3503,0x00},
		{Sensor_I2C_Master_W,0x0100,0x01},
};

//**************************** Function definitions ****************************
/**
 * @brief	GetSizeOfSettingTable_ov05647 (void)
 *
 * @param	none
 *
 * @return	size in bytes
 */

int16_t GetSizeOfSettingTable_ov05647(void)
{
		return (STRUCT_SIZE_N(sensor_default_setting_app_ov05647, SensorSetting_t));
}

int16_t GetSizeOfSettingTable_ov05647_4(void)
{
	return (STRUCT_SIZE_N(sensor_default_setting_app_ov05647_4, SensorSetting_t));
}
