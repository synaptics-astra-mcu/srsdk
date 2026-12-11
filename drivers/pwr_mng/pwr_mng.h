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
 * @file	pwr_mng.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Power Manager driver
 *
 * @details
 */

#ifndef _PWR_MNG_H_
#define _PWR_MNG_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "aon.h"
#include "clk.h"
#include "pwr_mng_common.h"

//**************************** Macro definitions *******************************

/**
 * Additional error codes
 */
#define PWR_MNG_INVALID_VALUE							-1		// Invalid value

#if CONFIG_SENSOR_TYPE_PARALLEL
#define ENABLE_G1_G0_SWITCH                              0
#define ENABLE_G3_G1_SWITCH                              1
#else
#define ENABLE_G1_G0_SWITCH                              1
#define ENABLE_G3_G1_SWITCH                              0
#endif
//***************************** Type definitions *******************************

/**
 * @brief	Memory IDs
 */
typedef enum pwr_mng_mem_type
{
	PWR_MNG_MEM_TYPE_G1,						///< Gear1 memory
	PWR_MNG_MEM_TYPE_G2,						///< Gear2 memory
	PWR_MNG_MEM_TYPE_G3,						///< Gear3 memory
	PWR_MNG_MEM_TYPE_LAST						///< End of list
} en_pwr_mng_mem_type;


/**
 * Power manager parameter types
 */
typedef enum pwr_mng_param_type
{
	PWR_MNG_PARAM_XTAL_DRIVE_STRENGTH,
	PWR_MNG_PARAM_XTAL_MODE,
	PWR_MNG_WFI_MODE,
	PWR_MNG_WFI_CPU_CLK_DIV
} en_pwr_mng_param_type;

/**
 * Power manager wfi state
 */
typedef enum pwr_mng_wfi_state
{
	PWR_MNG_WFI_DIS = 0,							///< WFI disable
	PWR_MNG_WFI_EN = 1,								///< WFI enable
} en_pwr_mng_wfi_state;

// callback on G3 active low power exit
typedef int32_t (*low_pwr_exit_cb_f)(uint32_t status);

//*************************** Variable Declarations ****************************


//*************************** Function Declarations ****************************

/**
 * @brief	Initialize the Power Manager driver
 *
 * @return	Success/failure code
 */
int32_t pwr_mng_init(void);

/**
 * @brief	Enter hibernation using AON trigger (initiated by Main SoC), the function doesn't return a value
 *
 * @param	None
 * @return	error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_trigger_enter_hibernat(void);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation) and wake up Gear3 by timer
 *
 * @param	timer instance
 * 			timer_duration		- timer duration (timeout) in units of msec
 * @return	error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_g0_wake_by_timer(uint8_t timer_instance, uint32_t timer_duration);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation) and wake up Gear3 by GPIO
 *
 * @param	gpi_number		- AON GPI number (0-3) to trigger wakeup
 * 			gpi_polarity	- AON GPI polarity, 1="high", 0="low"
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_g3_g0_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation) and wake up Gear3 by AON I2C trigger
 *
 * @param	none
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_g3_g0_wake_by_i2c(void);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation), and then to Gear1 - wait for CDM trigger to switch to Gear3, function doesn't return a value
 *
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_g3_g0_g1_wake_by_cdm(void);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation), and then to Gear1 - wait for gpio event to switch to Gear3, function doesn't return a value
 *
 * @param	gpio_number		- GPIO number to trigger wakeup
 * @return	error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_g0_g1_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity, uint32_t g1_timeout, uint32_t g0_timeout);

/**
 * @brief	Prepare and trigger the switch from Gear3 to Gear0 (hibernation) and wake to
 *          to Gear1 by gpio event - wait for timer event to switch to Gear3
 *
 * @param	g1_time_sec G3 wakeup time
 * @param	gpi_number AON_GPI number for G1 wakeup
 * @param	gpi_polarity GPI polarity for G1 wakeup
 * @return	error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_wake_by_timer_g0_g1_wake_by_gpio(uint32_t g1_time_sec, uint32_t gpi_number, uint32_t gpi_polarity);

/**
 * @brief   Prepare and trigger the switch from Gear3 to Gear0 (hibernation) and wake to
 *          to Gear1 by gpio event - wait for timer event to switch to Gear3
 *
 * @param	g1_gpi_number AON_GPI number for G1 wakeup
 * @param	g1_gpi_polarity GPI polarity for G1 wakeup
 * @param	g3_gpi_number AON_GPI number for G3 wakeup
 * @param	g3_gpi_polarity GPI polarity for G3 wakeup
 * @return	error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_wake_by_gpio_g0_g1_wake_by_gpio(uint32_t g3_gpi_number,
        uint32_t g3_gpi_polarity, uint32_t g1_gpi_number, uint32_t g1_gpi_polarity);

/**
 * @brief   Prepare and trigger the switch from Gear3 to Gear0 (hibernation), and then to Gear3 - wait for timer trigger to switch to Gear3, function doesn't return a value
 *
 * @return  error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_g3_g0_g1_wake_by_timer(uint32_t g1_time_sec);

/**
 * @brief   Prepare and trigger the switch from Gear3 to Gear1, wait for
 *          timer trigger to switch to Gear1, function doesn't return a value
 *
 * @return  error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_g3_g1_wake_by_timer(uint32_t g1_time_sec);

/**
 * @brief   Prepare and trigger the switch from Gear3 to Gear0 (hibernation), and then to Gear1 based on timer event    - wait for gpio event to switch to Gear3, function doesn't return a value
 *
 * @param   gpio_number     - GPIO number to trigger wakeup
 * @return  error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_g0_g1_wake_by_timer_gpio(uint8_t gpi_number, uint8_t gpi_polarity);

/**
 * @brief   Prepare and trigger the switch from Gear3 to Gear1 wait fot gpio
 *          event to switch to Gear3, function doesn't return a value
 *
 * @param   gpio_number     - GPIO number to trigger wakeup
 * @return  error code in case of failure, otherwise, the function does not return
 */
int32_t pwr_mng_g3_g1_wake_by_gpio(uint8_t gpi_number, uint8_t gpi_polarity);

/**
 * @brief	Gear3 to Gear0 to Gear1 transition preparation and execution - wait for Statistics trigger to switch to Gear3
 * @see		See documentation in pwr_mng.h for more details
 */
int32_t pwr_mng_g3_g0_g1_wake_by_statistics(void);

/**
 * @brief	Gear3 active to Gear3 low power mode transition preparation
 *
 *			this call only mark the request, will be done before WFI
 *
 * @param   low_pwr_exit_cb_f p_cb - set callback function
 * 			for low power exit // callback is called from FreeRTOS IDLE Task
 * 			So canse inserting into queue message use regular API
 *
 * @param	dis_clks	list of clocks to disable
 * 						can be NULL / else must be terminated by MAX_CLOCKS_CLK
 *
 * @return	ARM_DRIVER_OK / ARM_DRIVER_ERROR
 */
int32_t pwr_mng_enter_g3_active_low_power(clk_ids_en *dis_clocks);

/**
 * @brief	Gear3 active to Gear3 low power
 *
 * 			Try to move to low power if requested before
 * 			called from RTOS before WFI
 *
 *	@return true on success going to low power G3
 */
bool pwr_mng_try_g3_low_power(void);

/**
 * @brief	Exit low power mode on Gear3
 *
 * @param	dis_clks	list of clocks to enable
 * 			can be NULL / else must be terminated by MAX_CLOCKS_CLK
 *
 * @return	none
 */
void pwr_mng_exit_g3_active_low_power(clk_ids_en *dis_clocks);

/**
 * @brief	Configure HP/LP RC calibration parameters
 *
 * @param
 * @return	Success/error code
 */
int32_t pwr_mng_config_rc_calib(void);

/**
 * @brief	Set the buck voltage (buck must be on)
 *
 * @param	level	- buck voltage level (0.8/0.9)
 * @return	Success/error code
 */
int32_t pwr_mng_set_buck_volt(en_aon_buck_level level);

/**
 * @brief	Set a value for a specified parameter
 *
 * @details	Function sets a value to a specific parameter
 *
 * @param	param_type		- The type of parameter to set according to the en_pwr_mng_param_type enum
 * @param	param_val		- Value to set for the specified parameter
 *
 * @return	Success/error code
 */
int32_t pwr_mng_set_param(en_pwr_mng_param_type param_type, uint32_t param_val);

//todo: remove function lp_sense_start_sensor()
/**
 * @brief	Start sensor
 *
 * @param	sensor		- sensor type
 * @param	sensor_addr	- sensor address
 * @return	Success/error code
 */
int32_t lp_sense_start_sensor(void);

/**
 * @brief	Set wake up event for gear 3
 *
 * @param
 * @return	Success/error code
 */
int32_t pwr_mng_config_g3_wake_events(uint32_t event_mask);

/**
 * @brief	get wake-up cause for gear 3
 *
 * @param	none
 * @return	Return gear 3 wake-up causes (bit mask)
 */
uint32_t pwr_mng_get_g3_wake_causes(void);

/**
* @brief	get wake-up cause for gear 2
*
* @param	none
* @return	Gear 2 wake-up causes (bit mask)
*/
uint32_t pwr_mng_get_g2_wake_causes_mask(void);

/**
* @brief	get wake-up cause for gear0 (aon)
*
* @param	none
* @return	AON power on reset casues (bit mask)
*/
uint32_t pwr_mng_get_aon_reset_causes_mask(void);

/**
 * @brief	Convert bitmask "1" position (most right) to integer
 *
 * @param	int32 , up to 32-bit memory cell (containing 1 in position x [0:31])
 * @return	int8 bit position
 */
int8_t bitmask_to_bit_position(int32_t bit_mask);

/**
 * @brief	Set GPI event to wake up Gear1
 *
 * @param	gpi_number		- AON GPI number (0-3) wake event
 * 			gpi_polarity	- AON GPI polarity, 1="high", 0="low"
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_set_g1_gpi_wake_events(uint8_t gpi_number, uint8_t gpi_polarity);

/**
 * @brief	Set GPI event to wake up Gear3
 *
 * @param	gpi_number		- AON GPI number (0-3) wake event
 * 			gpi_polarity	- AON GPI polarity, 1="high", 0="low"
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_set_g3_gpi_wake_events(uint8_t gpi_number, uint8_t gpi_polarity);

/**
 * @brief	Set timer event to wake up Gear3
 * note: in "AON_Main_Main_wake_cause" timers are 0,1,2)
 *
 * @param	timer_instance	- AON timer instance (1-3) for G3 wake event
 * 			timer_duration	- AON timer duration 0-xxxx
 * @return	error code in case of failure, otherwise the function does not return
 */
int32_t pwr_mng_set_g3_timer_wake_events(uint8_t timer_instance, uint32_t timer_duration);

/**
 * @brief	Is G3 wake from POR
 *
 * @param	none
 *
 * @return	Return false if wake from hibernation
 */
bool pwr_mng_g3_wake_from_reset(void);

#if	CONFIG_MODULE_PWR_MNG_WFI_ENABLED
/**
 * @brief	Called by RTOS in Idle before initiating WFI check, allowing Power manager
 * 			to instruct RTOS to skip WFI procedure in case application would like to do so
 *
 * @param	p_expected_idle_time - Expected WFI time send from RTOS, Clear to "0" will instruct RTOS to skip WFI  check
 * @return	None
 */
void pwr_mng_allow_rtos_enter_wfi(uint32_t *p_expected_idle_time);

/**
 * @brief	Called by RTOS just before WFI state, allowing the power manager to manipulate CPU clock divider
 * 			and reduce power consumption during WFI by lowering CPU clocks with correct Time Tick HW manipulation
 *
 *			Called as configPRE_SLEEP_PROCESSING from FreeRTOS
 *
 * @param	p_expected_idle_time - Expected WFI time send from RTOS, Clear to "0" will instruct RTOS to skip WFI  check
 * @return	None
 */
void pwr_mng_wfi_divide_cpu_clk(uint32_t *p_idle_time);

/**
 * @brief	Called by RTOS just after WFI state, allowing the power manager to restore system clock
 * 			and restore Time Tick to values fit to the system clocks
 *
 * @param	None
 * @return	None
 */
void pwr_mng_wfi_restore_cpu_clk(uint32_t *p_idle_time);

/**
 * @brief	API function call to enable or disable WFI
 *
 * @param	en_pwr_mng_wfi_state (En/Dis)
 * @return	None
 */
void pwr_cfg_wfi(en_pwr_mng_wfi_state state);

/**
 * @brief	API function call to set clock divider during WFI
 *
 * @param	Clock divider (valid values are 2,4,6,8,12,24)
 * @return	None
 */
void pwr_mng_set_cpu_clock_div(uint8_t clk_div);

#endif

#ifdef __cplusplus
}
#endif

#endif	// _PWR_MNG_H_
