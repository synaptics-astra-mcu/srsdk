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
 * @file	aon.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the AON driver
 *
 * @details
 */

#ifndef _AON_H_
#define _AON_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "hal_common.h"


//**************************** Macro definitions *******************************

#define AON_CLK_FREQ_Hz							32000		// AON clock is always 32 KHz
#define AON_I2CS_NAX_OWN_ADDR					0x7F		// 7-bit address


/**
 * Additional error codes
 */
#define AON_ERROR_XXX							(ARM_DRIVER_ERROR_SPECIFIC - 20)		///<

/**
 * @brief	Timer IDs
 */
typedef enum aon_timer_id
{
	AON_TIMER_ID_G1_TO,							///< Gear 1 / image capture timeout (active watchdog)
	AON_TIMER_ID_1_CD_WD,						///< Countdown / sleep watchdog
	AON_TIMER_ID_2_CD,							///< Countdown
	AON_TIMER_ID_3_CD,							///< Countdown
	AON_TIMER_ID_RTC,							///< Real Time Clock - enable, disable, read LSB value, must be read after MSB
	AON_TIMER_ID_RTC_MSB,						///< Real Time Clock - only for reading RTC MSB value, must be read before LSB
	AON_TIMER_ID_FRM_COUNTER,					///< Image capture SM successful frame capture counter
	AON_TIMER_ID_LAST							///< End of list
} en_aon_timer_id;

/**
 * @brief	Timer modes
 * @note	This definition is relevant to timer 1 only
 */
typedef enum aon_timer_mode
{
	AON_TIMER_MODE_COUNTDOWN = 0,				///< Countdown
	AON_TIMER_MODE_WATCHDOG  = 1,				///< Watchdog - restart when Image Capture SM is active,
												///<			count when Image Capture SM is Idle
												///<			Generate Event if timer exceeds Timer1_duration
	AON_TIMER_MODE_LAST							///< End of list
} en_aon_timer_mode;

/**
 * @brief	SM states
 * @note	This definition is relevant to all AON SMs
 */
typedef enum aon_sm_state
{
	AON_SM_STATE_SLEEP = 0,						///< SM is sleeping
	AON_SM_STATE_ACTIVE = 1,					///< SM is active
	AON_SM_STATE_LAST							///< End of list
} en_aon_sm_state;

/**
 * @brief	I2C slave address range IDs
 */
typedef enum aon_i2cs_range_id
{
	AON_I2CS_ADDR_RANGE_0,						///< Address 0 range
	AON_I2CS_ADDR_RANGE_1,						///< Address 1 range
	AON_I2CS_ADDR_RANGE_LAST					///< End of list
} en_aon_i2cs_range_id;

/**
 * @brief	I2C slave accessible address ranges
 * @details	The definitions below list all the LP Sense information areas (address and size)
 * 			which can be accessed from an external I2C master controller using the AON I2C slave during system low power mode.
 */
#define AON_I2CS_LP_SENSE_MISC_BASE_ADDR		0x0
#define AON_I2CS_LP_SENSE_MISC_SIZE				0x10000			// 64 KB
#define AON_I2CS_DPHY_CSI_WRAPPER_BASE_ADDR		0x10000
#define AON_I2CS_DPHY_CSI_WRAPPER_SIZE			0x10000			// 64 KB
#define AON_I2CS_JPG_ENC_RBC_BASE_ADDR			0x20000
#define AON_I2CS_JPG_ENC_RBC_SIZE				0x20000			// 128 KB
#define AON_I2CS_DDF0_BASE_ADDR					0x40000
#define AON_I2CS_DDF0_SIZE						0x10000			// 64 KB
#define AON_I2CS_DDF1_BASE_ADDR					0x50000
#define AON_I2CS_DDF1_SIZE						0x10000			// 64 KB
#define AON_I2CS_DDF2_BASE_ADDR					0x60000
#define AON_I2CS_DDF2_SIZE						0x10000			// 64 KB
#define AON_I2CS_DDF3_BASE_ADDR					0x70000
#define AON_I2CS_DDF3_SIZE						0x10000			// 64 KB
#define AON_I2CS_HW_VAD_BASE_ADDR				0x80000
#define AON_I2CS_HW_VAD_SIZE					0x10000			// 64 KB
#define AON_I2CS_STATS_MEM_BASE_ADDR			0x90000			///< FRC_I2C_CLK_REQ and Lock_Statistics bits: set before reading, clear after reading
#define AON_I2CS_STATS_MEM_SIZE					0x10000			// 64 KB
#define AON_I2CS_G1_TOP_REGS_BASE_ADDR			0xA0000
#define AON_I2CS_G1_TOP_REGS_SIZE				0x10000			// 64 KB
#define AON_I2CS_AON_MEM_BASE_ADDR				0xFA000			///< reserved for AON, LP Sense not mapped to this range
#define AON_I2CS_AON_MEM_SIZE					0x6000			// 24 KB
#define AON_I2CS_LP_SENSE_MEM_BASE_ADDR			0x100000		///< including CDM memory
#define AON_I2CS_LP_SENSE_MEM_SIZE				0x100000		// 1024 KB

// AON internal addresses
#define AON_I2CS_TRIGGERS_ADDR					0xFA000			///< [0]: trigger1, [1]: trigger2, [2]: trigger3, [3]: trigger4
#define AON_I2CS_SABRE_STATE_ADDR				0xFA004			///< Sabre SMs state: 0 - idle, 1 - active
																///< [0]: Image_Capture_SM, [1]: LP_Proc_SM, [2]: Main_SM, [3]: Gear1_SM, [4]: Gear2_SM
#define AON_I2CS_STATS_AVG1_ADDR				0xFA008			///< Statistics counters:
																///<	[0]:	Stat_toggle - Bit toggles each statistics update- enable Host to detect statistics change between reads
																///<	[1-8]:	STAT_AVG_00 - color statistics
																///<	[9-16]:	STAT_AVG_01 - color statistics
#define AON_I2CS_STATS_AVG2_ADDR				0xFA00A			///< Statistics counters:
																///<	[0]:	Stat_toggle - Bit toggles each statistics update- enable Host to detect statistics change between reads
																///<	[1-8]:	STAT_AVG_10 - color statistics
																///<	[9-16]:	STAT_AVG_11 - color statistics
																///<	[17-24]:	STAT_AVG_C  - color statistics
#define AON_I2CS_IMG_CAP_EVENT_CNT_ADDR			0xFA010			///< Number of Image capture wakeups (images received)
#define AON_I2CS_G1_POWERUP_ADDR				0xFA014			///< [0]: FRC_I2C_CLK_REQ, [1]: Lock_Statistics

#define AON_XTAL_MAX_DRIVE_STRENTH				0x7				///< XTAL max. drive strength, (1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_WIDTH) - 1
#define AON_GPO_MAX_PULSE_WIDTH					0xF				///< GPO max. pulse width in units of 1/32 KHz, (1 << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_WIDTH) - 1

/**
 * @brief	I2C slave SM wake events
 * @note	Aligned with AON register AON_Main_I2C_Mask_events
 */
typedef enum aon_i2cs_sm_wake_event
{
	AON_I2CS_SM_WAKE_EVENT_ADDR_MATCH_MASK		= 1 << 0,	///< address match
	AON_I2CS_SM_WAKE_EVENT_LAST					= 1 << 1	///< End of list
} en_aon_i2cs_sm_wake_event;

/**
 * @brief	I2C slave SM idle events
 * @note	Aligned with AON register AON_Main_I2C_Mask_events
 */
typedef enum aon_i2cs_sm_idle_event
{
	AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG1_MASK		= 1 << 0,	///< AON trigger
	AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG2_MASK		= 1 << 1,	///< AON trigger
	AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG3_MASK		= 1 << 2,	///< AON trigger
	AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG4_MASK		= 1 << 3,	///< AON trigger
	AON_I2CS_SM_IDLE_EVENT_NO_ADDR_MATCH_MASK	= 1 << 4,	///< no address match
	AON_I2CS_SM_IDLE_EVENT_I2C_ERR_MASK			= 1 << 5,	///< I2C error
	AON_I2CS_SM_IDLE_EVENT_LAST					= 1 << 6	///< End of list
} en_aon_i2cs_sm_idle_event;

/**
 * @brief	Image capture SM wake events
 * @note	Aligned with AON register AON_Main_Image_Capture_Mask_wake
 */
typedef enum aon_imgcap_sm_wake_event
{
	AON_IMGCAP_SM_WAKE_EVENT_MSOC_TRIG1_MASK	= 1 << 0,	///< AON trigger
	AON_IMGCAP_SM_WAKE_EVENT_MSOC_TRIG2_MASK	= 1 << 1,	///< AON trigger
	AON_IMGCAP_SM_WAKE_EVENT_MSOC_TRIG3_MASK	= 1 << 2,	///< AON trigger
	AON_IMGCAP_SM_WAKE_EVENT_MSOC_TRIG4_MASK	= 1 << 3,	///< AON trigger
	AON_IMGCAP_SM_WAKE_EVENT_LPP_TRIG0_MASK		= 1 << 4,	///< M4 trigger
	AON_IMGCAP_SM_WAKE_EVENT_LPP_TRIG1_MASK		= 1 << 5,	///< M4 trigger
	AON_IMGCAP_SM_WAKE_EVENT_LPP_TRIG2_MASK		= 1 << 6,	///< M4 trigger
	AON_IMGCAP_SM_WAKE_EVENT_LPP_TRIG3_MASK		= 1 << 7,	///< M4 trigger
	AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK	= 1 << 8,
	AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG2_MASK	= 1 << 9,
	AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG3_MASK	= 1 << 10,
	AON_IMGCAP_SM_WAKE_EVENT_AON_I2C_TRIG4_MASK	= 1 << 11,
	AON_IMGCAP_SM_WAKE_EVENT_TIMER1_MASK		= 1 << 12,
	AON_IMGCAP_SM_WAKE_EVENT_TIMER2_MASK		= 1 << 13,
	AON_IMGCAP_SM_WAKE_EVENT_TIMER3_MASK		= 1 << 14,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK	= 1 << 15,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO1_HIGH_MASK	= 1 << 16,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO2_HIGH_MASK	= 1 << 17,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO3_HIGH_MASK	= 1 << 18,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK	= 1 << 19,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO1_LOW_MASK	= 1 << 20,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO2_LOW_MASK	= 1 << 21,
	AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO3_LOW_MASK	= 1 << 22,
	AON_IMGCAP_SM_WAKE_EVENT_AUDIO_MASK			= 1 << 23,
	AON_IMGCAP_SM_WAKE_EVENT_LAST				= 1 << 24	///< End of list
} en_aon_imgcap_sm_wake_event;

/**
 * @brief	Image capture SM idle events
 * @note	Aligned with AON register AON_Main_Image_Capture_Mask_Idle
 */
typedef enum aon_imgcap_sm_idle_event
{
	AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK		= 1 << 0,	///< AON trigger
	AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG2_MASK		= 1 << 1,	///< AON trigger
	AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG3_MASK		= 1 << 2,	///< AON trigger
	AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG4_MASK		= 1 << 3,	///< AON trigger
	AON_IMGCAP_SM_IDLE_EVENT_LPP_TRIG0_MASK			= 1 << 4,	///< M4 trigger
	AON_IMGCAP_SM_IDLE_EVENT_LPP_TRIG1_MASK			= 1 << 5,	///< M4 trigger
	AON_IMGCAP_SM_IDLE_EVENT_LPP_TRIG2_MASK			= 1 << 6,	///< M4 trigger
	AON_IMGCAP_SM_IDLE_EVENT_LPP_TRIG3_MASK			= 1 << 7,	///< M4 trigger
	AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK			= 1 << 8,
	AON_IMGCAP_SM_IDLE_EVENT_FRAME_ERR_MASK			= 1 << 9,
	AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK	= 1 << 10,
	AON_IMGCAP_SM_IDLE_EVENT_LAST					= 1 << 11	///< End of list
} en_aon_imgcap_sm_idle_event;

/**
 * @brief	Camera SM parameter types
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_param_type
{
	AON_CAMERA_SM_PARAM_TYPE_ACTIV_CTL,			///< Camera SM Activation configuration. Valid values: en_aon_camera_sm_activ_ctl
	AON_CAMERA_SM_PARAM_TYPE_CLK_CTL,			///< Camera SM clock control. Valid values: en_aon_camera_sm_clk_ctl
	AON_CAMERA_SM_PARAM_TYPE_CLK_POL,			///< Camera SM clock polarity. Valid values: en_hal_polarity
	AON_CAMERA_SM_PARAM_TYPE_CLK_DIV,			///< Camera SM clock divider. Valid values: en_aon_camera_sm_clk_div
	AON_CAMERA_SM_PARAM_TYPE_CLK_DELAY,			///< Camera SM clock delay. Valid values: en_aon_camera_sm_delay
	AON_CAMERA_SM_PARAM_TYPE_ENB_CTL,			///< Camera SM Enable signal control. Valid values: en_aon_camera_sm_enb_ctl
	AON_CAMERA_SM_PARAM_TYPE_ENB_POL,			///< Camera SM Enable signal polarity. Valid values: en_hal_polarity
	AON_CAMERA_SM_PARAM_TYPE_ENB_DELAY,			///< Camera SM Enable signal delay. Valid values: en_aon_camera_sm_delay after camera clock
	AON_CAMERA_SM_PARAM_TYPE_ENB_DUR,			///< Camera SM Enable signal duration. Valid values: en_aon_camera_sm_en_duration
	AON_CAMERA_SM_PARAM_TYPE_LAST				///< End of list
} en_aon_camera_sm_param_type;

/**
 * @brief	Camera SM activation control
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_activ_ctl
{
	AON_CAMERA_SM_ACTIV_CTL_IMGCAP_SM	= 0,	///< Image Capture SM triggers Camera SM
	AON_CAMERA_SM_ACTIV_CTL_DISABLE		= 1,	///< Disable Camera SM
	AON_CAMERA_SM_ACTIV_CTL_SW_START	= 2,	///< Emulate cam_cnt_start (Camera SM start - Software trigger)
	AON_CAMERA_SM_ACTIV_CTL_SW_END		= 3,	///< Emulate cam_cnt_end (Camera SM End - Software trigger)
	AON_CAMERA_SM_ACTIV_CTL_LAST				///< End of list
} en_aon_camera_sm_activ_ctl;

/**
 * @brief	Camera SM clock control
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_clk_ctl
{
	AON_CAMERA_SM_CLK_CTL_FORCE_24MHz	= 0,	///< Force 24 MHz
	AON_CAMERA_SM_CLK_CTL_CAM_SM		= 1,	///< Camera SM controls clock out
	AON_CAMERA_SM_CLK_CTL_LAST					///< End of list
} en_aon_camera_sm_clk_ctl;

/**
 * @brief	Camera SM clock frequency divider
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_clk_div
{
	AON_CAMERA_SM_CLK_DIV_1			= 0,		///< Divide by 1 (24Mhz)
	AON_CAMERA_SM_CLK_DIV_2			= 1,		///< Divide by 2
	AON_CAMERA_SM_CLK_DIV_4			= 2,		///< Divide by 4
	AON_CAMERA_SM_CLK_DIV_8			= 3,		///< Divide by 8
	AON_CAMERA_SM_CLK_DIV_LAST					///< End of list
} en_aon_camera_sm_clk_div;

/**
 * @brief	Camera SM clock and Enable signal delay
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_delay
{
	AON_CAMERA_SM_DELAY_0			= 0,		///< No delay
	AON_CAMERA_SM_DELAY_120_uS		= 1,		///< 120 usec (2^2 in units of 32 KHz)
	AON_CAMERA_SM_DELAY_480_uS		= 2,		///< 480 usec (2^4 in units of 32 KHz)
	AON_CAMERA_SM_DELAY_960_uS		= 3,		///< 960 usec (2^5 in units of 32 KHz)
	AON_CAMERA_SM_DELAY_LAST					///< End of list
} en_aon_camera_sm_delay;

/**
 * @brief	Camera SM Enable signal control
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_enb_ctl
{
	AON_CAMERA_SM_ENB_CTL_FORCE_0	= 0,		///< Force Enable signal to 0
	AON_CAMERA_SM_ENB_CTL_CAM_SM	= 1,		///< Camera SM controls Enable signal
	AON_CAMERA_SM_ENB_CTL_LAST					///< End of list
} en_aon_camera_sm_enb_ctl;

/**
 * @brief	Camera SM Enable signal duration (pulse width)
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef enum aon_camera_sm_enb_duration
{
	AON_CAMERA_SM_ENB_DUR_0			= 0,		///< Till cam_cnt_end
	AON_CAMERA_SM_ENB_DUR_120_uS	= 1,		///< 120 usec (2^2 in units of 32 KHz)
	AON_CAMERA_SM_ENB_DUR_480_uS	= 2,		///< 480 usec (2^4 in units of 32 KHz)
	AON_CAMERA_SM_ENB_DUR_960_uS	= 3,		///< 960 usec (2^5 in units of 32 KHz)
	AON_CAMERA_SM_ENB_DUR_LAST						///< End of list
} en_aon_camera_sm_enb_duration;

/**
 * @brief	Delay time till XTAL is stable
 * @note	Aligned with AON register AON_Main_Force_Resource
 */
typedef enum aon_xtal_wait
{
	AON_XTAL_WAIT_256_uS			= 0,		///< 256 usec (8 * 32 KHz clocks)
	AON_XTAL_WAIT_512_uS			= 1,		///< 512 usec (16 * 32 KHz clocks)
	AON_XTAL_WAIT_1_mS				= 2,		///< 1 msec (32 * 32 KHz clocks)
	AON_XTAL_WAIT_2_mS				= 3,		///< 2 msec (64 * 32 KHz clocks)
	AON_XTAL_WAIT_LAST							///< End of list
} en_aon_aon_xtal_wait;

/**
 * @brief	ANA LDO Gear1 modes when LDO is controlled by ANA LDO SM
 * @note	Aligned with register AON_Main_AON_Config
 */
typedef enum aon_ana_ldo_g1_mode
{
	AON_ANA_LDO_G1_MODE_DIS			= 0,		///< No ANA LDO in Gear1
	AON_ANA_LDO_G1_MODE_EN_LP		= 1,		///< Enable ANA LDO in Gear1 (LP mode)
	AON_ANA_LDO_G1_MODE_EN_LP_		= 2,		///< Enable ANA LDO in Gear1 (LP mode), duplicate of previous option
	AON_ANA_LDO_G1_MODE_EN_HP		= 3,		///< Enable ANA LDO in Gear1 (HP mode)
	AON_ANA_LDO_G1_MODE_LAST					///< End of list
} en_aon_ana_ldo_g1_mode;

/**
 * @brief	ANA LDO SM behavior relative to Power Done
 * @note	Aligned with register AON_Main_AON_Config
 */
typedef enum aon_ana_ldo_pwr_done
{
	AON_ANA_LDO_PWR_DONE_WAIT		= 0,		///< ANA LDO SM waits for Power Done
	AON_ANA_LDO_PWR_DONE_IGNORE		= 1,		///< ANA LDO SM ignores Power Done
	AON_ANA_LDO_PWR_DONE_LAST					///< End of list
} en_aon_ana_ldo_pwr_done;

/**
 * @brief	Memory block states
 * @note	1. Relevant to LP Sense and LP Proc memory blocks
 * 			2. Aligned with registers AON_Main_LPProc_Sleep/Active and AON_Main_LPSense_Sleep/Active
 */
typedef enum aon_memblk_state
{
	AON_MEMBLK_STATE_POWER_DOWN		= 0,		///< Power down state
	AON_MEMBLK_STATE_RETENTION		= 1,		///< Retention state
	AON_MEMBLK_STATE_ACTIVE			= 2,		///< Active state
	AON_MEMBLK_STATE_LAST						///< End of list
} en_aon_memblk_state;

/**
 * @brief	LP Sense memory SM block IDs
 * @note	Aligned with AON registers AON_Main_LPSense_Sleep and AON_Main_LPSense_Active
 */
typedef enum aon_lpsense_mem_sm_memblk_id
{
	AON_LPSENSE_MEM_SM_MEMBLK_ID_1,				///< Memory block1 (128 KB)
	AON_LPSENSE_MEM_SM_MEMBLK_ID_2,				///< Memory block2 (256 KB)
	AON_LPSENSE_MEM_SM_MEMBLK_ID_3,				///< Memory block3 (96 KB)
	AON_LPSENSE_MEM_SM_MEMBLK_ID_CDM,			///< Memory block CDM (150 KB)
	AON_LPSENSE_MEM_SM_MEMBLK_ID_STATS,			///< Memory block statistics (64 KB)
	AON_LPSENSE_MEM_SM_MEMBLK_ID_LAST			///< End of list
} en_aon_lpsense_mem_sm_memblk_id;

/**
 * @brief	LP Proc SM wake events
 * @note	Aligned with AON registers AON_Main_LPProc_Mask_wake and AON_Main_LPProc_Wake_cause
 */
typedef enum aon_lpproc_sm_wake_event
{
	AON_LPPROC_SM_WAKE_EVENT_MSOC_TRIG1_MASK		= 1 << 0,	///< AON trigger
	AON_LPPROC_SM_WAKE_EVENT_MSOC_TRIG2_MASK		= 1 << 1,	///< AON trigger
	AON_LPPROC_SM_WAKE_EVENT_MSOC_TRIG3_MASK		= 1 << 2,	///< AON trigger
	AON_LPPROC_SM_WAKE_EVENT_MSOC_TRIG4_MASK		= 1 << 3,	///< AON trigger
	AON_LPPROC_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK		= 1 << 8,
	AON_LPPROC_SM_WAKE_EVENT_AON_I2C_TRIG2_MASK		= 1 << 9,
	AON_LPPROC_SM_WAKE_EVENT_AON_I2C_TRIG3_MASK		= 1 << 10,
	AON_LPPROC_SM_WAKE_EVENT_AON_I2C_TRIG4_MASK		= 1 << 11,
	AON_LPPROC_SM_WAKE_EVENT_TIMER1_MASK			= 1 << 12,
	AON_LPPROC_SM_WAKE_EVENT_TIMER2_MASK			= 1 << 13,
	AON_LPPROC_SM_WAKE_EVENT_TIMER3_MASK			= 1 << 14,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK		= 1 << 15,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO1_HIGH_MASK		= 1 << 16,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO2_HIGH_MASK		= 1 << 17,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO3_HIGH_MASK		= 1 << 18,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK		= 1 << 19,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO1_LOW_MASK		= 1 << 20,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO2_LOW_MASK		= 1 << 21,
	AON_LPPROC_SM_WAKE_EVENT_LP_GPIO3_LOW_MASK		= 1 << 22,
	AON_LPPROC_SM_WAKE_EVENT_IMG_FRM_END_MASK		= 1 << 23,
	AON_LPPROC_SM_WAKE_EVENT_CDM_EVENT_MASK			= 1 << 24,
	AON_LPPROC_SM_WAKE_EVENT_STAT_EVENT_MASK		= 1 << 25,
	AON_LPPROC_SM_WAKE_EVENT_AUDIO_EVENT_MASK		= 1 << 26,
	AON_LPPROC_SM_WAKE_EVENT_LPS_ERR_MASK			= 1 << 27,
	AON_LPPROC_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK	= 1 << 28,
	AON_LPPROC_SM_WAKE_EVENT_I2C_ERR_MASK			= 1 << 29,
	AON_LPPROC_SM_WAKE_EVENT_LAST					= 1 << 30
} en_aon_lpproc_sm_wake_event;

/**
 * @brief	LP Proc SM idle events
 * @note	Aligned with AON register AON_Main_LPProc_Mask_Idle
 */
typedef enum aon_lpproc_sm_idle_event
{
	AON_LPPROC_SM_IDLE_EVENT_MSOC_TRIG1_MASK	= 1 << 0,	///< AON trigger
	AON_LPPROC_SM_IDLE_EVENT_MSOC_TRIG2_MASK	= 1 << 1,	///< AON trigger
	AON_LPPROC_SM_IDLE_EVENT_MSOC_TRIG3_MASK	= 1 << 2,	///< AON trigger
	AON_LPPROC_SM_IDLE_EVENT_MSOC_TRIG4_MASK	= 1 << 3,	///< AON trigger
	AON_LPPROC_SM_IDLE_EVENT_LPP_TRIG0_MASK		= 1 << 4,	///< M4 trigger
	AON_LPPROC_SM_IDLE_EVENT_LPP_TRIG1_MASK		= 1 << 5,	///< M4 trigger
	AON_LPPROC_SM_IDLE_EVENT_LPP_TRIG2_MASK		= 1 << 6,	///< M4 trigger
	AON_LPPROC_SM_IDLE_EVENT_LPP_TRIG3_MASK		= 1 << 7,	///< M4 trigger
	AON_LPPROC_SM_IDLE_EVENT_LAST				= 1 << 8	///< End of list
} en_aon_lpproc_sm_idle_event;

/**
 * @brief	LP Proc memory SM block IDs
 * @note	Aligned with AON registers AON_Main_LPProc_Sleep and AON_Main_LPProc_Active
 */
typedef enum aon_lpproc_mem_sm_memblk_id
{
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_1,						///< VM0 block 1 (256 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_2,						///< VM0 block 2 (256 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_3,						///< VM0 block 3 (256 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_4,						///< VM0 block 4 (256 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_1,						///< VM1 block 1 (256 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_2,						///< VM1 block 2 (192 KB)
	AON_LPPROC_MEM_SM_MEMBLK_ID_LAST						///< End of list
} en_aon_lpproc_mem_sm_memblk_id;

/**
 * @brief	Main SM wake events
 * @note	Aligned with AON register AON_Main_Main_Mask_wake
 */
typedef enum aon_main_sm_wake_event
{
	AON_MAIN_SM_WAKE_EVENT_LPP_TRIG0_MASK		= 1 << 4,	///< M4 trigger
	AON_MAIN_SM_WAKE_EVENT_LPP_TRIG1_MASK		= 1 << 5,	///< M4 trigger
	AON_MAIN_SM_WAKE_EVENT_LPP_TRIG2_MASK		= 1 << 6,	///< M4 trigger
	AON_MAIN_SM_WAKE_EVENT_LPP_TRIG3_MASK		= 1 << 7,	///< M4 trigger
	AON_MAIN_SM_WAKE_EVENT_AON_I2C_TRIG1_MASK	= 1 << 8,
	AON_MAIN_SM_WAKE_EVENT_AON_I2C_TRIG2_MASK	= 1 << 9,
	AON_MAIN_SM_WAKE_EVENT_AON_I2C_TRIG3_MASK	= 1 << 10,
	AON_MAIN_SM_WAKE_EVENT_AON_I2C_TRIG4_MASK	= 1 << 11,
	AON_MAIN_SM_WAKE_EVENT_TIMER1_MASK			= 1 << 12,
	AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK			= 1 << 13,
	AON_MAIN_SM_WAKE_EVENT_TIMER3_MASK			= 1 << 14,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK	= 1 << 15,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO1_HIGH_MASK	= 1 << 16,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO2_HIGH_MASK	= 1 << 17,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO3_HIGH_MASK	= 1 << 18,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK	= 1 << 19,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO1_LOW_MASK	= 1 << 20,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO2_LOW_MASK	= 1 << 21,
	AON_MAIN_SM_WAKE_EVENT_LP_GPIO3_LOW_MASK	= 1 << 22,
	AON_MAIN_SM_WAKE_EVENT_IMG_FRM_END_MASK		= 1 << 23,
	AON_MAIN_SM_WAKE_EVENT_CDM_EVENT_MASK		= 1 << 24,
	AON_MAIN_SM_WAKE_EVENT_STAT_EVENT_MASK		= 1 << 25,
	AON_MAIN_SM_WAKE_EVENT_AUDIO_EVENT_MASK		= 1 << 26,
	AON_MAIN_SM_WAKE_EVENT_LPS_ERR_MASK			= 1 << 27,
	AON_MAIN_SM_WAKE_EVENT_G1_TIMEOUT_ERR_MASK	= 1 << 28,
	AON_MAIN_SM_WAKE_EVENT_I2C_ERR_MASK			= 1 << 29,
	AON_MAIN_SM_WAKE_EVENT_M4_WATCHDOG_MASK		= 1 << 30,
	AON_MAIN_SM_WAKE_EVENT_LAST					= 1 << 31
} en_aon_main_sm_wake_event;

/**
 * @brief	Main SM idle events
 * @note	Aligned with AON register AON_Main_Main_Mask_Idle
 */
typedef enum aon_main_sm_idle_event
{
	AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG1_MASK		= 1 << 0,	///< AON trigger
	AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG2_MASK		= 1 << 1,	///< AON trigger
	AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG3_MASK		= 1 << 2,	///< AON trigger
	AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG4_MASK		= 1 << 3,	///< AON trigger
	AON_MAIN_SM_IDLE_EVENT_LPP_TRIG0_MASK		= 1 << 4,	///< M4 trigger
	AON_MAIN_SM_IDLE_EVENT_LPP_TRIG1_MASK		= 1 << 5,	///< M4 trigger
	AON_MAIN_SM_IDLE_EVENT_LPP_TRIG2_MASK		= 1 << 6,	///< M4 trigger
	AON_MAIN_SM_IDLE_EVENT_LPP_TRIG3_MASK		= 1 << 7,	///< M4 trigger
	AON_MAIN_SM_IDLE_EVENT_LAST					= 1 << 8	///< End of list
} en_aon_main_sm_idle_event;

/**
 * @brief	GPO IDs
 * @note	Aligned with AON register AON_Main_LP_GPIO_Event_Control
 */
typedef enum aon_gpo_id
{
	AON_GPO_ID_0,								///< GPO0
	AON_GPO_ID_1,								///< GPO1
	AON_GPO_ID_2,								///< GPO2
	AON_GPO_ID_LAST								///< End of list
} en_aon_gpo_id;

/**
 * @brief	GPO events
 * @note	Aligned with AON register AON_Main_LP_GPIO_Event_Control
 */
typedef enum aon_gpo_event
{
	/// GPO0/1 common events
	AON_GPO_EVENT_CDM_EVENT					= 0,
	AON_GPO_EVENT_STATS_EVENT				= 1,
	AON_GPO_EVENT_IMG_FRM_END				= 2,
	AON_GPO_EVENT_AUDIO_EVENT				= 3,
	AON_GPO_EVENT_TIMER1					= 4,
	AON_GPO_EVENT_TIMER2					= 5,
	AON_GPO_EVENT_TIMER3					= 6,
	AON_GPO_EVENT_RESERVED					= 7,	///< Reserved for 32K event

	/// Additional GPO0 events
	AON_GPO0_EVENT_SDA_SDI_AFTER_DELAY		= 8,	///< Bypass
	AON_GPO0_EVENT_ANA_BUCK_PWORK_0P8		= 9,	///< Bypass
	AON_GPO0_EVENT_CLK_32K_MUXED			= 10,	///< Bypass
	AON_GPO0_EVENT_ANA_BUCK_SW_CLK			= 11,	///< Bypass
	AON_GPO0_EVENT_AON_G1_RSTN				= 12,
	AON_GPO0_EVENT_AON_G2_RSTN				= 13,
	AON_GPO0_EVENT_AON_G3_RSTN				= 14,
	AON_GPO0_EVENT_AON_G1_SM_IDLE			= 15,

	/// Additional GPO1 events
	AON_GPO1_EVENT_SCL_SCLK_AFTER_DELAY		= 8,	///< Bypass
	AON_GPO1_EVENT_ANA_BUCK_PWORK			= 9,	///< Bypass
	AON_GPO1_EVENT_ANA_BUCK_SW_CLK			= 10,	///< Bypass
	AON_GPO1_EVENT_PMU_EN					= 11,
	AON_GPO1_EVENT_ANA_ANALOG_OK			= 12,
	AON_GPO1_EVENT_G1_ACTIVE				= 13,
	AON_GPO1_EVENT_G2_ACTIVE				= 14,
	AON_GPO1_EVENT_G3_ACTIVE				= 15,

	/// GPO2 events
	AON_GPO2_EVENT_I2C_SM_WAKE				= 0,
	AON_GPO2_EVENT_IMGCAP_SM_WAKE			= 1,
	AON_GPO2_EVENT_LPPROC_SM_WAKE			= 2,
	AON_GPO2_EVENT_MAIN_SM_WAKE				= 3,
	AON_GPO2_EVENT_I2C_SM_IDLE_N			= 4,	///< GPO is asserted when the SM becomes idle
	AON_GPO2_EVENT_IMGCAP_SM_IDLE_N			= 5,	///< GPO is asserted when the SM becomes idle
	AON_GPO2_EVENT_LPPROC_SM_IDLE_N			= 6,	///< GPO is asserted when the SM becomes idle
	AON_GPO2_EVENT_MAIN_SM_IDLE_N			= 7,	///< GPO is asserted when the SM becomes idle
	AON_GPO2_EVENT_BASECLK_SM_IDLE_N		= 8,	///< GPO is asserted when the SM becomes idle
	AON_GPO2_EVENT_AON_LPPROGRAM_SM_START	= 9,
	AON_GPO2_EVENT_AON_G1_PS_C				= 10,	///< Gear1 power switch (C)
	AON_GPO2_EVENT_AON_G2_G1_PS_B			= 11,	///< Gear2/Gear1 power switch (B)
	AON_GPO2_EVENT_AON_G2_XTAL_PS_D			= 12,	///< Gear2/XTAL power switch (D)
	AON_GPO2_EVENT_G2_BUCK_VDD_PD			= 13,	///< Buck VDD power down
	AON_GPO2_EVENT_XTAL_VALID				= 14,
	AON_GPO2_EVENT_G1_TIMEOUT_ERROR			= 15,

	AON_GPO_EVENT_LAST							///< End of list
} en_aon_gpo_event;

/**
 * @brief	RC types
 */
typedef enum aon_rc_type
{
	AON_RC_TYPE_LP,								///< Low Power RC
	AON_RC_TYPE_HP,								///< High Power RC
	AON_RC_TYPE_LAST							///< End of list
} en_aon_rc_type;

/**
 * @brief	Buck levels
 * @note	Aligned with AON register AON_Main_PMU_CNTL3
 */
typedef enum aon_buck_level
{
	AON_BUCK_LEVEL_0p8,							///< Buck level 0.8V
	AON_BUCK_LEVEL_0p85,						///< Buck level 0.85V
	AON_BUCK_LEVEL_0p9,							///< Buck level 0.9V
	AON_BUCK_LEVEL_LAST							///< End of list
} en_aon_buck_level;

/**
 * @brief	LDO types
 * @note	Aligned with AON registers AON_Main_LDO_Configuration and AON_Main_PMU_CNTL1
 */
typedef enum aon_ldo_type
{
	AON_LDO_TYPE_VDD_AON_BUCK_ON,				///< VDD AON LDO, buck is on
	AON_LDO_TYPE_VDD_AON_BUCK_OFF,				///< VDD AON LDO, buck is off
	AON_LDO_TYPE_VDD_ANA,						///< VDD analog LDO
	AON_LDO_TYPE_VCC_1V8,						///< VCC 1.8V LDO
	AON_LDO_TYPE_LAST							///< End of list
} en_aon_ldo_type;

/**
 * @brief	LDO levels
 * @note	Aligned with AON registers AON_Main_LDO_Configuration and AON_Main_PMU_CNTL1
 */
typedef enum aon_pmu_ldo_level
{
	AON_LDO_LEVEL_0p722 = 0x0,					///< LDO level 0.722V
	AON_LDO_LEVEL_0p743 = 0x1,					///< LDO level 0.743V
	AON_LDO_LEVEL_0p764 = 0x2,					///< LDO level 0.764V
	AON_LDO_LEVEL_0p785 = 0x3,					///< LDO level 0.785V
	AON_LDO_LEVEL_0p806 = 0x4,					///< LDO level 0.806V
	AON_LDO_LEVEL_0p827 = 0x5,					///< LDO level 0.827V
	AON_LDO_LEVEL_0p848 = 0x6,					///< LDO level 0.848V
	AON_LDO_LEVEL_0p869 = 0x7,					///< LDO level 0.869V
	AON_LDO_LEVEL_0p890 = 0x8,					///< LDO level 0.890V
	AON_LDO_LEVEL_0p911 = 0x9,					///< LDO level 0.911V
	AON_LDO_LEVEL_0p932 = 0xA,					///< LDO level 0.932V
	AON_LDO_LEVEL_0p953 = 0xB,					///< LDO level 0.953V
	AON_LDO_LEVEL_0p974 = 0xC,					///< LDO level 0.974V
	AON_LDO_LEVEL_0p995 = 0xD,					///< LDO level 0.995V
	AON_LDO_LEVEL_1p016 = 0xE,					///< LDO level 1.016V
	AON_LDO_LEVEL_1p037 = 0xF,					///< LDO level 1.037V
	AON_LDO_LEVEL_LAST							///< End of list
} en_aon_ldo_level;

/**
 * @brief	OTP charge pump states
 * @note	Aligned with AON register AON_Main_POR_CNTL bit Force_otp_shut
 */
typedef enum aon_otp_state
{
	AON_OTP_STATE_ACTIVE	= 0,				///< OTP charge pump is active
	AON_OTP_STATE_SHUT		= 1,				///< OTP charge pump is shut
	AON_OTP_STATE_LAST							///< End of list
} en_aon_otp_state;

/**
 * @brief	AON memory parameter types
 * @note	Aligned with AON register AON_Main_AON_mem_ctrl
 */
typedef enum aon_mem_param_type
{
	AON_MEM_PARAM_TYPE_ACTIV_STAT,				///< Turn memory on/off
	AON_MEM_PARAM_TYPE_LAST						///< End of list
} en_aon_mem_param_type;

/**
 * @brief	POR reset events
 * @note	Aligned with AON register AON_Main_POR_Mask_events
 */
typedef enum aon_por_rst_event
{
	AON_POR_RST_EVENT_MSOC_TRIG1_MASK		= 1 << 0,		///< AON trigger
	AON_POR_RST_EVENT_MSOC_TRIG2_MASK		= 1 << 1,		///< AON trigger
	AON_POR_RST_EVENT_MSOC_TRIG3_MASK		= 1 << 2,		///< AON trigger
	AON_POR_RST_EVENT_MSOC_TRIG4_MASK		= 1 << 3,		///< AON trigger
	AON_POR_RST_EVENT_LPP_TRIG0_MASK		= 1 << 4,		///< M4 trigger
	AON_POR_RST_EVENT_LPP_TRIG1_MASK		= 1 << 5,		///< M4 trigger
	AON_POR_RST_EVENT_LPP_TRIG2_MASK		= 1 << 6,		///< M4 trigger
	AON_POR_RST_EVENT_LPP_TRIG3_MASK		= 1 << 7,		///< M4 trigger
	AON_POR_RST_EVENT_M4_WATCHDOG_MASK		= 1 << 8,
	AON_POR_RST_EVENT_M55_WATCHDOG_MASK		= 1 << 9,
	AON_POR_RST_EVENT_SW_RESET_MASK			= 1 << 11,
	AON_POR_RST_EVENT_LAST					= 1 << 12		///< End of list
} en_aon_por_rst_event;

/**
 * @brief	POR reset causes
 * @note	Aligned with AON register POR_REGISTERS_POR_cause_events
 */
typedef enum aon_por_rst_cause
{
	AON_POR_RST_CAUSE_MSOC_TRIG1_MASK		= 1 << 0,		///< AON trigger
	AON_POR_RST_CAUSE_MSOC_TRIG2_MASK		= 1 << 1,		///< AON trigger
	AON_POR_RST_CAUSE_MSOC_TRIG3_MASK		= 1 << 2,		///< AON trigger
	AON_POR_RST_CAUSE_MSOC_TRIG4_MASK		= 1 << 3,		///< AON trigger
	AON_POR_RST_CAUSE_LPP_TRIG0_MASK		= 1 << 4,		///< M4 trigger
	AON_POR_RST_CAUSE_LPP_TRIG1_MASK		= 1 << 5,		///< M4 trigger
	AON_POR_RST_CAUSE_LPP_TRIG2_MASK		= 1 << 6,		///< M4 trigger
	AON_POR_RST_CAUSE_LPP_TRIG3_MASK		= 1 << 7,		///< M4 trigger
	AON_POR_RST_CAUSE_M4_WATCHDOG_MASK		= 1 << 8,
	AON_POR_RST_CAUSE_M55_WATCHDOG_MASK		= 1 << 9,
	AON_POR_RST_CAUSE_BCM_RESET_MASK		= 1 << 10,
	AON_POR_RST_CAUSE_SW_RESET_MASK			= 1 << 11,
	AON_POR_RST_CAUSE_HW_PAD_RESET_MASK		= 1 << 12,		///< Reset from PAD active low, NOT MASKABLE � just FOR reading
	AON_POR_RST_CAUSE_PO_RESET_MASK			= 1 << 13,		///< Reset from ANALOG PMU active low
	AON_POR_RST_CAUSE_LAST					= 1 << 14		///< End of list
} en_aon_por_rst_cause;

/**
 * @brief	Sleep clock sources
 * @note	Aligned with AON register AON_Main_AON_Config, field AONSleepClkSource
 */
typedef enum aon_sleep_clk_src
{
	AON_SLEEP_CLK_SRC_LPRC = 0,					///< 32 KHz clock source is LP RC
	AON_SLEEP_CLK_SRC_32K_PAD = 1,				///< 32 KHz clock source is external pad (crystal)
	AON_SLEEP_CLK_SRC_LAST						///< End of list
} en_aon_sleep_clk_src;

/**
 * @brief	Main trigger numbers
 * @note	Aligned with AON register AON_Main_MAIN_SOC_Triggers
 */
typedef enum aon_trig_num
{
	AON_TRIG_NUM_1 = 0,							///< Trigger 1
	AON_TRIG_NUM_2 = 1,							///< Trigger 2
	AON_TRIG_NUM_3 = 2,							///< Trigger 3
	AON_TRIG_NUM_4 = 3,							///< Trigger 4
	AON_TRIG_NUM_LAST							///< End of list
} en_aon_trig_num;

/**
 * @brief	SW controlled block IDs
 * @details	list of HW blocks whose SM state can be controlled by SW
 * @note	Aligned with AON register AON_Main_Force_Resource
 */
typedef enum aon_sw_ctl_blk_id
{
	AON_SW_CTL_BLK_ID_GEAR1_SM,					///< Gear1 SM
	AON_SW_CTL_BLK_ID_GEAR2_SM,					///< Gear2 SM
	AON_SW_CTL_BLK_ID_GEAR3_SM,					///< Gear3 (main SoC) SM
	AON_SW_CTL_BLK_ID_LP_PROGRAM_SM,			///< LP Programmer SM
	AON_SW_CTL_BLK_ID_ANA_LDO,					///< ANA LDO
	AON_SW_CTL_BLK_ID_AON_LDO,					///< AON LDO
	AON_SW_CTL_BLK_ID_1V8_LDO,					///< 1.8V LDO
	AON_SW_CTL_BLK_ID_HPRC,						///< HPRC
	AON_SW_CTL_BLK_ID_XTAL,						///< XTAL
	AON_SW_CTL_BLK_ID_LAST						///< End of list
} en_aon_sw_ctl_blk_id;

/**
 * @brief	SW controlled block activation modes
 * @details	possible states of the HW blocks which can be controlled by SW
 * @note	1. Some states are not applicable to all blocks (see comments)
 * 			2. Aligned with AON register AON_Main_Force_Resource
 */
typedef enum aon_sw_ctl_activ_mode
{
	AON_SW_CTL_ACTIV_MODE_HW_SM = 0,			///< Applicable to all blocks
	AON_SW_CTL_ACTIV_MODE_SW_EN = 1,			///< Applicable to Gear 1/2/3 SM, LP Prog SM, HPRC, XTAL
	AON_SW_CTL_ACTIV_MODE_SW_EN_HP,				///< Applicable to LDOs
	AON_SW_CTL_ACTIV_MODE_SW_EN_LP,				///< Applicable to LDOs
	AON_SW_CTL_ACTIV_MODE_SW_EN_LP_0p7,			///< Applicable to AON LDO
	AON_SW_CTL_ACTIV_MODE_SW_DIS,				///< Applicable to ANA/18V LDOs, HPRC, XTAL
	AON_SW_CTL_ACTIV_MODE_SW_DIS_TEST,			///< Applicable to XTAL
	AON_SW_CTL_ACTIV_MODE_LAST					///< End of list
} en_aon_sw_ctl_activ_mode;

/**
 * @brief	M4 post-reset modes
 * @note	Aligned with AON register AON_Main_AON_Config, field LPP_Debug_mode
 */
typedef enum aon_m4_post_rst_mode
{
	AON_M4_POST_RST_MODE_RUNNING = 0,			///< Starts running (no halt)
	AON_M4_POST_RST_MODE_HALTED = 1,			///< Halted (enable JTAG connection before M4 starts)
	AON_M4_POST_RST_MODE_IN_RESET = 2,			///< Stays in reset until M55 releases it (default)
	AON_M4_POST_RST_MODE_LAST					///< End of list
} en_aon_m4_post_rst_mode;


//***************************** Type definitions *******************************

/**
 * @brief	Camera SM configuration structure
 * @note	Aligned with AON register AON_Main_CAM_SM_CFG
 */
typedef union
{
	uint32_t val;
	struct
	{
		unsigned activ_ctl:		2;				/// Camera SM activation control. Valid values: en_aon_camera_sm_activ_ctl
		unsigned clk_ctl:		1;				/// Clock control. 0 - force 24 MHz, 1 - Camera SM initiates and ends clock out
		unsigned clk_pol:		1;				/// Clock polarity: 0 - Clock starts from 0 -> 1, 1 - Clock starts from 1 -> 0
		unsigned clk_div:		2;				/// Clock divider: Valid values: en_aon_camera_sm_clk_div
		unsigned clk_delay:		2;				/// Clock delay from Camera SM, in usec: Valid values: en_aon_camera_sm_delay
		unsigned enb_ctl:		1;				/// Enable signal control. 0 - force enable signal to zero, 1 - Camera SM controls enable signal
		unsigned enb_pol:		1;				/// Enable signal polarity: 0 - not inverted, 1 - inverted
		unsigned enb_delay:		2;				/// Enable delay relative to clock start, in usec. Valid values: en_aon_camera_sm_delay
		unsigned enb_dur:		2;				/// Enable signal duration, in usec. Valid values: en_aon_camera_sm_enb_duration
	} part;
} un_aon_camera_sm_config;

/**
 * @brief	XTAL SM configuration
 * @note	XTAL parameters are controlled in register AON register AON_Main_Force_Resource
 */
typedef struct
{
	en_aon_sw_ctl_activ_mode	mode;			/// XTAL SM activation mode
	uint8_t						drive;			/// Drive strength, max: AON_XTAL_MAX_DRIVE_STRENTH
	en_aon_aon_xtal_wait		wait;			/// Delay time till XTAL is stable
} st_aon_xtal_sm_config;

/**
 * @brief	ANA LDO SM configuration
 * @note	Aligned with AON register AON_Main_AON_Config
 */
typedef union
{
	uint32_t val;
	struct
	{
		unsigned gear1_mode:	2;				/// Valid values: en_aon_ana_ldo_g1_mode
		unsigned ignore_done:	1;				/// Valid values: en_aon_ana_ldo_pwr_done
	} part;
} un_aon_analdo_sm_config;


//*************************** Variable Declarations ****************************


//*************************** Function Declarations ****************************

/**
 * @brief	Initialize some AON configurations
 *
 * @param	None
 * @return	Success/error code
 * @note	Called once during system powerup
 */
int32_t aon_init(void);

/**
 * @brief	Set the timeout of the specified timer
 *
 * @param	timer_id	- timer ID
 * 			timeout		- timeout in units of msec
 * @return	Success/error code
 */
int32_t aon_timer_set_timeout(en_aon_timer_id timer_id, uint32_t timeout);

/**
 * @brief	Set the mode of the specified timer
 *
 * @param	timer_id	- timer ID
 * 			mode		- selected mode
 * @return	Success/error code
 */
int32_t aon_timer_set_mode(en_aon_timer_id timer_id, en_aon_timer_mode mode);

/**
 * @brief	Get the specified timer�s current value
 *
 * @param	timer_id	- timer ID
 * 			p_val		- pointer to counter value
 * @return	Success/error code
 */
int32_t aon_timer_get_counter(en_aon_timer_id timer_id, uint32_t *p_val);

/**
 * @brief	Enable the specified timer
 *
 * @param	timer_id	- timer ID
 * @return	Success/error code
 */
int32_t aon_timer_enable(en_aon_timer_id timer_id);

/**
 * @brief	Disable the specified timer
 *
 * @param	timer_id	- timer ID
 * @return	Success/error code
 */
int32_t aon_timer_disable(en_aon_timer_id timer_id);

/**
 * @brief	Initialize the I2C slave module.
 * 			Must be called before configuring its parameters and using it
 *
 * @param	None
 * @return	Success/error code
 */
int32_t aon_i2cs_init(void);

/**
 * @brief	Un-nitialize the I2C slave module.
 * 			Should be called when I2C communication is not required
 *
 * @param	None
 * @return	Success/error code
 */
int32_t aon_i2cs_uninit(void);

/**
 * @brief	Set the I2C slave modules own address
 *
 * @param	addr		- AON I2C slave own address
 * @return	Success/error code
 */
int32_t aon_i2cs_set_own_addr(uint8_t addr);

/**
 * @brief	Set the address range of the specified range
 *
 * @param	range_id	- ID of range to configure
 * 			start_addr	- start address
 * 			end_addr	- end address
 * @return	Success/error code
 */
int32_t aon_i2cs_set_range(en_aon_i2cs_range_id range_id, uint32_t start_addr, uint32_t end_addr);

/**
 * @brief	Enable/disable AON I2C to keep G1 powered up for read operations
 *
 * @param	state		- enable / disable
 * @return	Success/error code
 */
int32_t aon_i2cs_set_g1_powerup_state(en_hal_activation_status state);

/**
 * @brief	Enable/disable AON I2C host to lock statistics during read operations
 *
 * @param	state		- enable / disable
 * @return	Success/error code
 */
int32_t aon_i2cs_set_lock_stats_state(en_hal_activation_status state);

/**
 * @brief	Set the events that can wake up the I2C slave SM
 *
 * @param	event_mask	- events that trigger the I2C slave SM to active,
 * 						  combination of en_aon_i2cs_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_i2cs_sm_set_wake_events(uint32_t event_mask);

/**
 * @brief	Set the events that can put the I2C slave SM to sleep
 *
 * @param	event_mask	- events that trigger the I2C slave SM to idle,
 * 						  combination of en_aon_i2cs_sm_idle_event values
 * @return	Success/error code
 */
int32_t aon_i2cs_sm_set_idle_events(uint32_t event_mask);

/**
 * @brief	Set the events that can wake up the Image capture SM
 *
 * @param	event_mask	- events that trigger the image capture SM to active,
 * 						  a combination of en_aon_imgcap_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_imgcap_sm_set_wake_events(uint32_t event_mask);

/**
 * @brief	Set the events that can put the Image capture SM to sleep
 *
 * @param	event_mask	- events that trigger the image capture SM to idle,
 * 						  a combination of en_aon_imgcap_sm_idle_event values
 * @return	Success/error code
 */
int32_t aon_imgcap_sm_set_idle_events(uint32_t event_mask);

/**
 * @brief	Configure the camera SM
 *
 * @param	cfg		- structure union containing the SM's configurable parameters
 * @return	Success/error code
 */
int32_t aon_camera_sm_config(un_aon_camera_sm_config cfg);

/**
 * @brief	Set camera SM parameter to the specified value
 *
 * @param	type	- camera SM parameter type
 * 			value	- camera SM parameter value. See un_aon_camera_sm_config for valid values for each parameter type
 * @return	Success/error code
 */
int32_t aon_camera_sm_set_param(en_aon_camera_sm_param_type type, uint8_t value);

/**
 * @brief	Configure the XTAL SM
 *
 * @param	p_cfg		- pointer to structure containing the SM's configurable parameters
 * @return	Success/error code
 */
int32_t aon_xtal_sm_config(st_aon_xtal_sm_config *p_cfg);

/**
 * @brief	Set the crystal drive strength
 *
 * @param	level- crystal drive strength
 * 			Aligned with HW register AON_Main_Force_Resource, field XTAL_Drive
 * @return	Success/error code
 */
int32_t aon_xtal_set_drive_strength(uint8_t level);

/**
 * @brief	Configure the ANA LDO SM
 *
 * @param	cfg		- structure union containing the SM's configurable parameters
 * @return	Success/error code
 */
int32_t aon_analdo_sm_config(un_aon_analdo_sm_config cfg);

/**
 * @brief	Configure the LP Programmer SM to be driven by the Image capture SM
 *
 * @param	None
 * @return	Success/error code
 */
int32_t aon_lpprogram_sm_config(void);

/**
 * @brief	Set the power state of the specified LP Sense memory block
 *
 * @param	id			- memory block ID
 *			sm_state	- SM state
 *			blk_state	- memory block state
 * @return	Success/error code
 */
int32_t aon_lpsense_mem_sm_set_memblk_state(en_aon_lpsense_mem_sm_memblk_id id, en_aon_sm_state sm_state, en_aon_memblk_state blk_state);

/**
 * @brief	Set the events that can wake up the LP Proc SM
 *
 * @param	event_mask	- events that trigger the LP Proc SM to active,
 * 						  a combination of en_aon_lpproc_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_lpproc_sm_set_wake_events(uint32_t event_mask);

/**
 * @brief	Set the events that can put the LP Proc SM to sleep
 *
 * @param	event_mask	- events that trigger the LP Proc SM to idle,
 * 						  a combination of en_aon_lpproc_sm_idle_event values
 * @return	Success/error code
 */
int32_t aon_lpproc_sm_set_idle_events(uint32_t event_mask);

/**
 * @brief	Get the event(s) that caused the LP Proc SM to wake up
 *
 * @param	p_cause_mask	- pointer to mask of event(s) that woke up the LP Proc SM,
 * 						  	  a combination of en_aon_lpproc_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_lpproc_sm_get_wake_cause(uint32_t *p_cause_mask);

/**
 * @brief	Set the power state of the specified LP Proc memory block
 *
 * @param	id			- memory block ID
 *			sm_state	- SM state
 *			blk_state	- memory block state
 * @return	Success/error code
 */
int32_t aon_lpproc_mem_sm_set_memblk_state(en_aon_lpproc_mem_sm_memblk_id id, en_aon_sm_state sm_state, en_aon_memblk_state blk_state);

/**
 * @brief	Set the events that can wake up the Main SM
 *
 * @param	event_mask	- events that trigger the Main SM to active,
 * 						  a combination of en_aon_main_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_main_sm_set_wake_events(uint32_t event_mask);

/**
 * @brief	Set the events that can put the Main SM to sleep
 *
 * @param	event_mask	- events that trigger the Main SM to idle,
 * 						  a combination of en_aon_main_sm_idle_event values
 * @return	Success/error code
 */
int32_t aon_main_sm_set_idle_events(uint32_t event_mask);

/**
 * @brief	Get the event(s) that caused the Main SM to wake up
 *
 * @param	p_cause_mask	- pointer to mask of event(s) that woke up the Main SM,
 * 							  a combination of en_aon_main_sm_wake_event values
 * @return	Success/error code
 */
int32_t aon_main_sm_get_wake_cause(uint32_t *p_cause_mask);

/**
 * @brief	Set the event of the specified GPO
 *
 * @param	gpo_id	- GPO ID
 * 			event	- event type to signal by GPO
 * @return	Success/error code
 */
int32_t aon_gpo_set_event(en_aon_gpo_id gpo_id, en_aon_gpo_event event);

/**
 * @brief	Set the polarity of the specified GPO
 *
 * @param	gpo_id	- GPO number
 * 			pol		- GPO polarity (active high / low)
 * @return	Success/error code
 */
int32_t aon_gpo_set_polarity(en_aon_gpo_id gpo_id, en_hal_polarity pol);

/**
 * @brief	Set the pulse width of the specified GPO
 *
 * @param	gpo_id	- GPO number
 * 			width	- pulse width in units of 32 KHz
 * @return	Success/error code
 */
int32_t aon_gpo_set_pulse_width(en_aon_gpo_id gpo_id, uint16_t width);

/**
 * @brief	Set HP/LP RC calibration parameters in AON_Main_PMU_CNTL1 and AON_Main_PMU_CNTL2 registers
 *
 * @param	rc_type		- RC type
 * 			calib_val	- calibration value
 * @return	Success/error code
 */
int32_t aon_set_rc_calib(en_aon_rc_type rc_type, uint32_t calib_val);

/**
 * @brief	Set vcore to 0.9V/0.8V - Control the output level, Vout[mV]= 775+trim*25
 *
 * @param	level		- Buck Level
 * @return	Success/error code
 */
int32_t aon_set_vcore(en_aon_buck_level level);

/**
 * @brief	Set the specified LDO�s voltage level
 *
 * @param	type	- LDO type
 *			level	- LDO voltage level
 * @return	Success/error code
 */
int32_t aon_set_ldo_level(en_aon_ldo_type type, en_aon_ldo_level level);

/**
 * @brief	Set the OTP charge pump state
 *
 * @param	state	- OTP charge pump state. 0 - pump is open, 1 - pump is shut
 * @return	Success/error code
 */
int32_t aon_set_otp_state(en_aon_otp_state state);

/**
 * @brief	Set the AON memories' parameters
 *
 * @param	state	- memory state
 * @return	Success/error code
 */
int32_t aon_aonmem_set_state(en_aon_memblk_state state);

/**
 * @brief	Prepare system for hibernation
 *
 * @param	None
 * @return	Success/error code
 */
int32_t aon_prep_hibernat(void);

/**
 * @brief	Set the events that can cause POR
 *
 * @param	event_mask	- events that can trigger chip reset, a combination of en_aon_por_rst_event values
 * @return	Success/error code
 */
int32_t aon_por_set_reset_events(uint32_t event_mask);

/**
 * @brief	Read the events that can cause POR
 *
 * @param	p_event_mask	- pointer to events that can trigger chip reset, a combination of
 * 							  en_aon_por_rst_event values
 * @return	Success/error code
 */
int32_t aon_por_get_reset_events(uint32_t *p_event_mask);

/**
 * @brief	Get the POR cause
 *
 * @param	p_cause	- pointer to reset cause, one of en_aon_por_rst_cause values
 * @return	Success/error code
 */
int32_t aon_por_get_reset_cause(uint32_t *p_cause);

/**
 * @brief	Clear selected POR causes
 *
 * @param	cause_mask	- mask of causes to clear, a combination of en_aon_por_rst_cause values
 * @return	Success/error code
 */
int32_t aon_por_clear_reset_cause(uint32_t cause_mask);

/**
 * @brief	Select the sleep 32 KHz clock source
 *
 * @param	src		- sleep clock source
 * @return	Success/error code
 */
int32_t aon_set_sleep_clk_src(en_aon_sleep_clk_src src);

/**
 * @brief	Set the AON straps to the specified states
 *
 * @param	strap0	= strap0 state (0/1)
 * 			strap1	= strap1 state (0/1)
 * 			test	= test strap state (0/1)
 * @return	Success/error code
 */
int32_t aon_set_straps(en_hal_activation_status strap0, en_hal_activation_status strap1, en_hal_activation_status test);

/**
 * @brief	Raise a trigger event to a pre-configured HW SM
 *
 * @param	trig_num	- trigger number to raise
 * @return	Success/error code
 */
int32_t aon_trigger_event(en_aon_trig_num trig_num);

/**
 * @brief	Set the activation mode of the specified block (may override the HW based SM logic)
 *
 * @param	blk_id	- block ID
 * 			mode	- block activation mode
 * @return	Success/error code
 */
int32_t aon_set_force_mode(en_aon_sw_ctl_blk_id blk_id,
	en_aon_sw_ctl_activ_mode mode);

/**
 * @brief	Set the M4 mode after chip reset release
 *
 * @param	mode	- M4 post-reset mode
 * @return	Success/error code
 */
int32_t aon_set_m4_post_reset_mode(en_aon_m4_post_rst_mode mode);

/**
 * @brief	Set the security level of LP Proc subsystem
 *
 * @param	state	- security state of LP Proc: secure / unsecure
 * @return	Success/error code
 */
int32_t aon_set_lpproc_secur_state(en_hal_activation_status state);


#ifdef __cplusplus
}
#endif

#endif	// _AON_H_
