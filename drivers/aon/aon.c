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
 * @file    aon.c
 *
 * @brief   This file contains the implementation of the AON driver
 *
 * @details 
 *
 * @note	Event related definitions in the API are active high, while the matching AON
 * 			registers are defined as active low (event bit 0 --> event source is enabled).
 * 			The API functions take care of inverting the event masks.
 */

//****************************** Include files *********************************

#include <stdint.h>

#include "dev_common.h"
#include "hw_reg_macro.h"
#include "aon_main_registers.h"
#include "aon_por_registers.h"
#include "aon_i2c_registers.h"
#include "hardware_defs.h"
#include "aon.h"
#include "timer.h"

//***************************** Macro definitions ******************************

#define MAIN_REG_NAME(reg)						AON_MAIN_AON_MAIN_ ## reg
#define POR_REG_NAME(reg)						AON_POR_POR_REGISTERS_ ## reg
#define I2C_REG_NAME(reg)						AON_I2C_I2C_SLAVE_AON_ ## reg

#define MAIN_REG_ADDR(reg)						(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_ ## reg ## _OFFSET)
#define POR_REG_ADDR(reg)						(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_ ## reg ## _OFFSET)
#define I2C_REG_ADDR(reg)						(AON_I2C_BASE_ADDRESS + AON_I2C_I2C_SLAVE_AON_ ## reg ## _OFFSET)

#define MAIN_REG_FLD_POS(reg, fld)				AON_MAIN_AON_MAIN_ ## reg ## __ ## fld ## _POS
#define MAIN_REG_FLD_WIDTH(reg, fld)			AON_MAIN_AON_MAIN_ ## reg ## __ ## fld ## _WIDTH
#define MAIN_REG_FLD_MASK(reg, fld)				AON_MAIN_AON_MAIN_ ## reg ## __ ## fld ## _MASK

#define CLK_VCORE_DELAY							50			// in units of usec
#define CLK_VCORE_DELAY_400M_TICKS				20000
/**
 * GPO2 HW field definitions (missing from the registers file)
 */

/* Field GPO2_EVENT definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_POS                     18
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_WIDTH                   4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_MASK                    (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_SET(x)                  (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_CLEAR                   (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_RESET                   0x0

/* Field GPO2_PULSE_WIDTH definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_POS               22
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_WIDTH             4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_MASK              (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_SET(x)            (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_CLEAR             (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_RESET             0x0

/* Field GPO2_POLARITY definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_POS                  26
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_WIDTH                1
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_MASK                 (0x1 << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_CLEAR                (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_RESET                0x0

/**
 * @brief	I2C Slave offset address size
 * @note	aligned with AON register i2c_slave_aon_slave_offset_size
 */
typedef enum aon_i2cs_addr_offset_size
{
	AON_I2CS_ADDR_OFFSET_SIZE_1B	= 0,		// 1 byte  (8 bits)
	AON_I2CS_ADDR_OFFSET_SIZE_2B	= 1,		// 2 bytes (16 bits)
	AON_I2CS_ADDR_OFFSET_SIZE_3B	= 2,		// 3 bytes (24 bits)
	AON_I2CS_ADDR_OFFSET_SIZE_4B	= 3,		// 4 bytes (32 bits)
	AON_I2CS_OFFSET_SIZE_LAST
} en_aon_i2cs_addr_offset_size;

/**
 * @brief	XTAL SM HW configuration
 * @note	Aligned with AON register AON_Main_Force_Resource
 */
typedef union
{
	uint32_t val;
	struct
	{
		unsigned mode:			2;				/// Mode:	0 - enable according to Gear1/2/3 SM, 1 - force Enable XTAL & Power Switch,
												///			2 - disable XTAL, 3 - disable XTAL & Power Switch (for testing)
		unsigned drive:			3;				/// Drive strength
		unsigned wait:			2;				/// Delay time till XTAL is stable. Valid values: en_aon_aon_xtal_wait
	} part;
} un_aon_xtal_sm_hw_config;


//*************************** Variable definitions *****************************


//**************************** Function definitions ****************************

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_init(void)
{
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_timer_set_timeout(en_aon_timer_id timer_id, uint32_t timeout)
{
	timeout *= (AON_CLK_FREQ_Hz / 1000);				// convert msec to 32K ticks

	switch (timer_id)
	{
		case AON_TIMER_ID_G1_TO:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(IMAGECAPTURE_TIMEOUT_DURATION), GEAR1_TIMEOUT_VALUE, timeout)
			break;

		case AON_TIMER_ID_1_CD_WD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER1_DURATION), VALUE, timeout)
			break;

		case AON_TIMER_ID_2_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER2_DURATION), VALUE, timeout)
			break;

		case AON_TIMER_ID_3_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER3_DURATION), VALUE, timeout)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_timer_set_mode(en_aon_timer_id timer_id, en_aon_timer_mode mode)
{
	if (timer_id != AON_TIMER_ID_1_CD_WD)
		return ARM_DRIVER_ERROR_PARAMETER;

	if (mode >= AON_TIMER_MODE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), MODE_TIMER1, mode)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_timer_get_counter(en_aon_timer_id timer_id, uint32_t *p_val)
{
	switch (timer_id)
	{
		case AON_TIMER_ID_1_CD_WD:
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER1_VALUE), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER1_VALUE), VALUE);
			break;

		case AON_TIMER_ID_2_CD:
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER2_VALUE), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER2_VALUE), VALUE);
			break;

		case AON_TIMER_ID_3_CD:
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER3_VALUE), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(TIMER3_VALUE), VALUE);
			break;

		case AON_TIMER_ID_RTC:
			// must be read second (after MSB)
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(RTC_VALUELSB), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(RTC_VALUELSB), VALUE);
			break;

		case AON_TIMER_ID_RTC_MSB:
			// must be read first (before LSB)
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(RTC_VALUEMSB), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(RTC_VALUEMSB), VALUE);
			break;

		case AON_TIMER_ID_FRM_COUNTER:
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(IMAGECAPTURE_EVENT_VALUE), VALUE);
			*p_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(IMAGECAPTURE_EVENT_VALUE), VALUE);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_timer_enable(en_aon_timer_id timer_id)
{
	switch (timer_id)
	{
		case AON_TIMER_ID_G1_TO:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), GEAR1_TIMEOUT, 1)
			break;

		case AON_TIMER_ID_1_CD_WD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER1, 1)
			break;

		case AON_TIMER_ID_2_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER2, 1)
			break;

		case AON_TIMER_ID_3_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER3, 1)
			break;

		case AON_TIMER_ID_RTC:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_RTC, 1)
			break;

		case AON_TIMER_ID_FRM_COUNTER:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_IMAGECAPTURE_EVENT, 1)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_timer_disable(en_aon_timer_id timer_id)
{
	switch (timer_id)
	{
		case AON_TIMER_ID_G1_TO:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), GEAR1_TIMEOUT, 0)
			break;

		case AON_TIMER_ID_1_CD_WD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER1, 0)
			break;

		case AON_TIMER_ID_2_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER2, 0)
			break;

		case AON_TIMER_ID_3_CD:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_TIMER3, 0)
			break;

		case AON_TIMER_ID_RTC:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_RTC, 0)
			break;

		case AON_TIMER_ID_FRM_COUNTER:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_TIMER_CONTROL), ENABLE_IMAGECAPTURE_EVENT, 0)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_init(void)
{
	// set data base and limit addresses
	hw_reg_write(I2C_REG_ADDR(BASE_ADDRESS), 0x0);
	hw_reg_write(I2C_REG_ADDR(LIMIT_ADDRESS), AON_I2CS_LP_SENSE_MEM_BASE_ADDR + AON_I2CS_LP_SENSE_MEM_SIZE - 1);

	// set data size to 32 bits
	HW_REG_FIELD_WRITE(AON_I2C_BASE_ADDRESS, I2C_REG_NAME(SLAVE_OFFSET_SIZE), ADDRESS_OFF_SIZE, AON_I2CS_ADDR_OFFSET_SIZE_4B)

	aon_i2cs_set_g1_powerup_state(HAL_ENABLE);		// enable AON I2C to keep G1 powered up
	aon_i2cs_set_lock_stats_state(HAL_ENABLE);		// enable master to lock statistics memory

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_uninit(void)
{
	aon_i2cs_set_g1_powerup_state(HAL_DISABLE);		// disable AON I2C to keep G1 powered up
	aon_i2cs_set_lock_stats_state(HAL_DISABLE);		// disable master to lock statistics memory

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_set_own_addr(uint8_t addr)
{
	if (addr > AON_I2CS_NAX_OWN_ADDR)
		return ARM_DRIVER_ERROR_PARAMETER;

	// set new address, don't set 'dev_addr_update' bit for default address
	hw_reg_write(I2C_REG_ADDR(SLAVE_ADDRESS),
				 addr | (addr == AON_I2CS_DEFAULT_OWN_ADDR ? 0 : AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_MASK));
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_set_range(en_aon_i2cs_range_id range_id, uint32_t start_addr, uint32_t end_addr)
{
	switch (range_id)
	{
		case AON_I2CS_ADDR_RANGE_0:
			hw_reg_write(I2C_REG_ADDR(START_ADDRESS_0), start_addr);
			hw_reg_write(I2C_REG_ADDR(END_ADDRESS_0), end_addr);
			break;

		case AON_I2CS_ADDR_RANGE_1:
			hw_reg_write(I2C_REG_ADDR(START_ADDRESS_1), start_addr);
			hw_reg_write(I2C_REG_ADDR(END_ADDRESS_1), end_addr);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_set_g1_powerup_state(en_hal_activation_status state)
{
	if (state > HAL_ENABLE)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), I2C_G1_POWERUP_EN, state)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_set_lock_stats_state(en_hal_activation_status state)
{
	if (state > HAL_ENABLE)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), I2C_STATISTIC_LOCK_EN, state)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_sm_set_wake_events(uint32_t event_mask)
{
	if (event_mask >= AON_I2CS_SM_WAKE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(I2C_MASK_EVENTS), I2C_ADDR_MATCH_WAKE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_i2cs_sm_set_idle_events(uint32_t event_mask)
{
	if (event_mask >= AON_I2CS_SM_IDLE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(I2C_MASK_EVENTS), I2C_ADDR_MATCH_IDLE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_imgcap_sm_set_wake_events(uint32_t event_mask)
{
	if (event_mask >= AON_IMGCAP_SM_WAKE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(IMAGE_CAPTURE_MASK_WAKE), IMAGECAPTURE_WAKE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_imgcap_sm_set_idle_events(uint32_t event_mask)
{
	if (event_mask >= AON_IMGCAP_SM_IDLE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(IMAGE_CAPTURE_MASK_IDLE), IMAGECAPTURE_IDLE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_camera_sm_config(un_aon_camera_sm_config cfg)
{
	// Align the HAL polarity definition (0: active low, 1: active high) to the HW register
	// (0: active high, 1: active low)definition
	cfg.part.clk_pol = !cfg.part.clk_pol;
	cfg.part.enb_pol = !cfg.part.enb_pol;

	hw_reg_write(MAIN_REG_ADDR(CAM_SM_CFG), cfg.val);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_camera_sm_set_param(en_aon_camera_sm_param_type type, uint8_t value)
{
	switch (type)
	{
		case AON_CAMERA_SM_PARAM_TYPE_ACTIV_CTL:
			if (value >= AON_CAMERA_SM_ACTIV_CTL_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAMERA_SM, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_CLK_CTL:
			if (value >= AON_CAMERA_SM_CLK_CTL_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_CLK_CNF, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_CLK_POL:
			if (value > HAL_POLARITY_ACTIVE_HIGH)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_CLK_POL, !value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_CLK_DIV:
			if (value >= AON_CAMERA_SM_CLK_DIV_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_CLK_DIV, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_CLK_DELAY:
			if (value >= AON_CAMERA_SM_DELAY_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_CLK_DELAY, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_ENB_CTL:
			if (value >= AON_CAMERA_SM_ENB_CTL_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_ENABLE_CNF, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_ENB_POL:
			if (value > HAL_POLARITY_ACTIVE_HIGH)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_ENABLE_POL, !value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_ENB_DELAY:
			if (value >= AON_CAMERA_SM_DELAY_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_ENABLE_DELAY, value)
			break;

		case AON_CAMERA_SM_PARAM_TYPE_ENB_DUR:
			if (value >= AON_CAMERA_SM_ENB_DUR_LAST)
				return ARM_DRIVER_ERROR_PARAMETER;
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(CAM_SM_CFG), CAM_ENABLE_DURATION, value)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	convert XTAL mode from the enum value to the corresponding HW value
 *
 * @param	mode		- XTAL activation mode
 * 			p_hw_val	- pointer to the corresponding HW value
 * @return	Success/error code
 */
static int32_t aon_xtal_convert_mode_val(en_aon_sw_ctl_activ_mode sw_mode, uint8_t *p_hw_mode)
{
	switch (sw_mode)
	{
		case AON_SW_CTL_ACTIV_MODE_HW_SM:
			*p_hw_mode = 0;						/// Enable according to Gear1/2/3 SMs
			break;

		case AON_SW_CTL_ACTIV_MODE_SW_EN:
			*p_hw_mode = 1;						/// Force Enable XTAL & Power Switch (Take priority in clock mux over HPRC)
			break;

		case AON_SW_CTL_ACTIV_MODE_SW_DIS:
			*p_hw_mode = 2;						/// Disable XTAL
			break;

		case AON_SW_CTL_ACTIV_MODE_SW_DIS_TEST:
			*p_hw_mode = 3;						/// Disable XTAL & Power Switch (for testing)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_xtal_sm_config(st_aon_xtal_sm_config *p_cfg)
{
	int32_t rc;
	uint8_t hw_mode;
	un_aon_xtal_sm_hw_config hw_cfg;
	uint32_t mask;

	// check validity of parameter values
	if (p_cfg->drive > AON_XTAL_MAX_DRIVE_STRENTH)
		return ARM_DRIVER_ERROR_PARAMETER;
	if (p_cfg->wait >= AON_XTAL_WAIT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	// convert mode parameter from the enum value to the corresponding HW value
	if ((rc = aon_xtal_convert_mode_val(p_cfg->mode, &hw_mode)) != ARM_DRIVER_OK)
		return rc;

	// fill hw_cfg structure
	hw_cfg.part.mode  = hw_mode;
	hw_cfg.part.drive = p_cfg->drive;
	hw_cfg.part.wait  = p_cfg->wait;

	mask =	AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_MASK | AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_MASK |
			AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_MASK;

	hw_reg_write_mask(MAIN_REG_ADDR(FORCE_RESOURCE), mask, hw_cfg.val << MAIN_REG_FLD_POS(FORCE_RESOURCE, XTAL_MODE));
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_xtal_set_drive_strength(uint8_t level)
{
	if (level > AON_XTAL_MAX_DRIVE_STRENTH)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), XTAL_DRIVE, level)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_analdo_sm_config(un_aon_analdo_sm_config cfg)
{
	uint32_t mask;

	mask = AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_MASK | AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_MASK;
	hw_reg_write_mask(MAIN_REG_ADDR(AON_CONFIG), mask, cfg.val << AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_POS);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_lpprogram_sm_config(void)
{
	// LP Programmer SM is driver by the Image Proc SM
	return aon_set_force_mode(AON_SW_CTL_BLK_ID_LP_PROGRAM_SM, AON_SW_CTL_ACTIV_MODE_HW_SM);
}

/**
 * @brief	See full documentation in aon.h
 * @note	The function assumes that HW registers AON_Main_LPSense_Sleep and AON_Main_LPSense_Active have the same field structure
 */
int32_t aon_lpsense_mem_sm_set_memblk_state(en_aon_lpsense_mem_sm_memblk_id id, en_aon_sm_state sm_state, en_aon_memblk_state blk_state)
{
	uint32_t field_pos;
	uint32_t field_width;

	if (blk_state >= AON_MEMBLK_STATE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	// set position and width according to memory block ID
	switch (id)
	{
		case AON_LPSENSE_MEM_SM_MEMBLK_ID_1:
			field_pos	= MAIN_REG_FLD_POS(LPSENSE_SLEEP, LPSM0_1);
			field_width = MAIN_REG_FLD_WIDTH(LPSENSE_SLEEP, LPSM0_1);
			break;

		case AON_LPSENSE_MEM_SM_MEMBLK_ID_2:
			field_pos	= MAIN_REG_FLD_POS(LPSENSE_SLEEP, LPSM0_2);
			field_width = MAIN_REG_FLD_WIDTH(LPSENSE_SLEEP, LPSM0_2);
			break;

		case AON_LPSENSE_MEM_SM_MEMBLK_ID_3:
			field_pos	= MAIN_REG_FLD_POS(LPSENSE_SLEEP, LPSM0_3);
			field_width = MAIN_REG_FLD_WIDTH(LPSENSE_SLEEP, LPSM0_3);
			break;

		case AON_LPSENSE_MEM_SM_MEMBLK_ID_CDM:
			field_pos	= MAIN_REG_FLD_POS(LPSENSE_SLEEP, LPSM_CDM);
			field_width = MAIN_REG_FLD_WIDTH(LPSENSE_SLEEP, LPSM_CDM);
			break;

		case AON_LPSENSE_MEM_SM_MEMBLK_ID_STATS:
			field_pos	= MAIN_REG_FLD_POS(LPSENSE_SLEEP, LPSM_STATISTICS);
			field_width = MAIN_REG_FLD_WIDTH(LPSENSE_SLEEP, LPSM_STATISTICS);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	// write memory state to the relevant HW register according to SM state
	switch (sm_state)
	{
		case AON_SM_STATE_SLEEP:
			hw_reg_write_field(MAIN_REG_ADDR(LPSENSE_SLEEP), field_pos, field_width, blk_state);
			break;

		case AON_SM_STATE_ACTIVE:
			hw_reg_write_field(MAIN_REG_ADDR(LPSENSE_ACTIVE), field_pos, field_width, blk_state);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_lpproc_sm_set_wake_events(uint32_t event_mask)
{
	if (event_mask >= AON_LPPROC_SM_WAKE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(LPPROC_MASK_WAKE), LPP_WAKE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_lpproc_sm_set_idle_events(uint32_t event_mask)
{
	if (event_mask >= AON_LPPROC_SM_IDLE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(LPPROC_MASK_IDLE), LPP_IDLE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_lpproc_sm_get_wake_cause(uint32_t *p_cause_mask)
{
	*p_cause_mask = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(LPPROC_WAKE_CAUSE), LPP_WAKE);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 * @note	The function assumes that HW registers AON_Main_LPProc_Sleep and AON_Main_LPProc_Active have the same field structure
 */
int32_t aon_lpproc_mem_sm_set_memblk_state(en_aon_lpproc_mem_sm_memblk_id id, en_aon_sm_state sm_state, en_aon_memblk_state blk_state)
{
	uint32_t field_pos;
	uint32_t field_width;

	if (blk_state >= AON_MEMBLK_STATE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	// set position and width according to memory block ID
	switch (id)
	{
		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_1:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP0_1);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP0_1);
			break;

		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_2:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP0_2);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP0_2);
			break;

		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_3:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP0_3);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP0_3);
			break;

		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_4:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP0_4);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP0_4);
			break;

		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_1:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP1_1);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP1_1);
			break;

		case AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_2:
			field_pos	= MAIN_REG_FLD_POS(LPPROC_SLEEP, LPP1_2);
			field_width = MAIN_REG_FLD_WIDTH(LPPROC_SLEEP, LPP1_2);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	// write memory state to the relevant HW register according to SM state
	switch (sm_state)
	{
		case AON_SM_STATE_SLEEP:
			hw_reg_write_field(MAIN_REG_ADDR(LPPROC_SLEEP), field_pos, field_width, blk_state);
			break;

		case AON_SM_STATE_ACTIVE:
			hw_reg_write_field(MAIN_REG_ADDR(LPPROC_ACTIVE), field_pos, field_width, blk_state);
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_main_sm_set_wake_events(uint32_t event_mask)
{
	if (event_mask >= AON_MAIN_SM_WAKE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_MASK_WAKE), MAIN_WAKE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_main_sm_set_idle_events(uint32_t event_mask)
{
	if (event_mask >= AON_MAIN_SM_IDLE_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_MASK_IDLE), MAIN_IDLE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_main_sm_get_wake_cause(uint32_t *p_cause_mask)
{
	*p_cause_mask = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(MAIN_WAKE_CAUSE), MAIN_WAKE_CAUSE);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_gpo_set_event(en_aon_gpo_id gpo_id, en_aon_gpo_event event)
{
	int field_offset;
	int field_width;

	if (event >= AON_GPO_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	switch (gpo_id)
	{
		case AON_GPO_ID_0:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_WIDTH;
			break;

		case AON_GPO_ID_1:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_WIDTH;
			break;

		case AON_GPO_ID_2:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_EVENT_WIDTH;
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	hw_reg_write_field(MAIN_REG_ADDR(LP_GPIO_EVENT_CONTROL), field_offset, field_width, event);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_gpo_set_polarity(en_aon_gpo_id gpo_id, en_hal_polarity pol)
{
	int field_offset;
	int field_width;

	if ((pol != HAL_POLARITY_ACTIVE_LOW) && (pol != HAL_POLARITY_ACTIVE_HIGH))
		return ARM_DRIVER_ERROR_PARAMETER;

	switch (gpo_id)
	{
		case AON_GPO_ID_0:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_WIDTH;
			break;

		case AON_GPO_ID_1:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_WIDTH;
			break;

		case AON_GPO_ID_2:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_POLARITY_WIDTH;
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	hw_reg_write_field(MAIN_REG_ADDR(LP_GPIO_EVENT_CONTROL), field_offset, field_width, pol);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_gpo_set_pulse_width(en_aon_gpo_id gpo_id, uint16_t pulse_width)
{
	int field_offset;
	int field_width;

	if (pulse_width > AON_GPO_MAX_PULSE_WIDTH)
		return ARM_DRIVER_ERROR_PARAMETER;

	switch (gpo_id)
	{
		case AON_GPO_ID_0:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_WIDTH;
			break;

		case AON_GPO_ID_1:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_WIDTH;
			break;

		case AON_GPO_ID_2:
			field_offset = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_POS;
			field_width = AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_PULSE_WIDTH_WIDTH;
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	hw_reg_write_field(MAIN_REG_ADDR(LP_GPIO_EVENT_CONTROL), field_offset, field_width, pulse_width);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_set_rc_calib(en_aon_rc_type rc_type, uint32_t calib_val)
{
	if (rc_type >= AON_RC_TYPE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	// TODO - verify crypto driver access (Process is done in APBL)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_set_vcore(en_aon_buck_level level)
{
	uint8_t vout_current_val;

	uint8_t vout_requested_val;
	switch(level)
	{
	case AON_BUCK_LEVEL_0p8:
		vout_requested_val = 0x1;
		break;
	case AON_BUCK_LEVEL_0p85:
		vout_requested_val = 0x3;
		break;
	case AON_BUCK_LEVEL_0p9:
		vout_requested_val = 0x5;
		break;
	default:
		return ARM_DRIVER_ERROR_PARAMETER;
	}

	if (level >= AON_BUCK_LEVEL_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	vout_current_val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(PMU_CNTL3), VOUT);

	if (vout_requested_val != vout_current_val)
	{
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(PMU_CNTL3), VOUT, vout_requested_val)

		// Delay required to update VOUT
		// 500 usec
		uint32_t syscount_low;
		uint32_t syscount_high;
		uint64_t end_count;
		#define TIMEOUT_250US_AT_24MHZ_CLK 		(6046) 	// to achieve 250us delay: 250,000 / 42

		if(timer_get_system_count(&syscount_low, &syscount_high) == ARM_DRIVER_OK)
		{
			end_count = ( ((uint64_t)syscount_high << 32) | (uint64_t)syscount_low) + TIMEOUT_250US_AT_24MHZ_CLK;
			do
			{
				timer_get_system_count(&syscount_low, &syscount_high);
			}while( ( ((uint64_t)syscount_high << 32) | (uint64_t)syscount_low)  <  end_count     ) ;
		}
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_set_ldo_level(en_aon_ldo_type type, en_aon_ldo_level level)
{
	if (level >= AON_LDO_LEVEL_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	switch (type)
	{
		case AON_LDO_TYPE_VDD_AON_BUCK_ON:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(LDO_CONFIGURATION), LDO_AON_TRIM_BUCK_ON, level)
			break;

		case AON_LDO_TYPE_VDD_AON_BUCK_OFF:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(PMU_CNTL1), VDD_AON_LDO_TRIM, level)
			break;

		case AON_LDO_TYPE_VDD_ANA:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(PMU_CNTL1), VDD_ANA_LDO_TRIM, level)
			break;

		case AON_LDO_TYPE_VCC_1V8:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(PMU_CNTL1), VCC18_LDO_TRIM, level)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_set_otp_state(en_aon_otp_state state)
{
	if (state >= AON_OTP_STATE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(POR_CNTL), FORCE_OTP_SHUT, state)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 *
 * @note	Update bits in a single access to avoid undesired intermediate states
 */
int32_t aon_aonmem_set_state(en_aon_memblk_state state)
{
	switch (state)
	{
		case AON_MEMBLK_STATE_ACTIVE:
			/// enable power gating (PGEN = 0), disable retention (RET1N = 1)
			hw_reg_write_mask(MAIN_REG_ADDR(AON_MEM_CTRL),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, PGEN) | MAIN_REG_FLD_MASK(AON_MEM_CTRL, RET1N),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, RET1N));
			break;

		case AON_MEMBLK_STATE_RETENTION:
			/// disable power gating (PGEN = 1), enable retention (RET1N = 0)
			hw_reg_write_mask(MAIN_REG_ADDR(AON_MEM_CTRL),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, PGEN) | MAIN_REG_FLD_MASK(AON_MEM_CTRL, RET1N),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, PGEN));
			break;

		case AON_MEMBLK_STATE_POWER_DOWN:
			/// disable power gating (PGEN = 1), disable retention (RET1N = 1)
			hw_reg_write_mask(MAIN_REG_ADDR(AON_MEM_CTRL),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, PGEN) | MAIN_REG_FLD_MASK(AON_MEM_CTRL, RET1N),
								MAIN_REG_FLD_MASK(AON_MEM_CTRL, PGEN) | MAIN_REG_FLD_MASK(AON_MEM_CTRL, RET1N));
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_prep_hibernat(void)
{
	int32_t rc = ARM_DRIVER_OK;

	hw_reg_write_field(MAIN_REG_ADDR(POR_CNTL), 24, 2, 3);		// Set both bit 24 and 25 to 1

	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_HPRC, AON_SW_CTL_ACTIV_MODE_HW_SM)) != ARM_DRIVER_OK)
		return rc;
	// Main_Mask_wake triggers gear3 to active
	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR3_SM, AON_SW_CTL_ACTIV_MODE_HW_SM)) != ARM_DRIVER_OK)
		return rc;
//	if ((rc = aon_set_force_mode(AON_SW_CTL_BLK_ID_XTAL, AON_SW_CTL_ACTIV_MODE_HW_SM)) != ARM_DRIVER_OK)
//		return rc;

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_por_set_reset_events(uint32_t event_mask)
{
	if (event_mask >= AON_POR_RST_EVENT_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(POR_MASK_EVENTS), VALUE, ~event_mask)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_por_get_reset_events(uint32_t *p_event_mask)
{
	uint32_t mask;

	mask = hw_reg_read(MAIN_REG_ADDR(POR_MASK_EVENTS));
	*p_event_mask = ~mask & AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_MASK;
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_por_get_reset_cause(uint32_t *p_cause)
{
	*p_cause = hw_reg_read(POR_REG_ADDR(POR_CAUSE_EVENTS));
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_por_clear_reset_cause(uint32_t cause_mask)
{
	if (cause_mask >= AON_POR_RST_CAUSE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	hw_reg_write(POR_REG_ADDR(POR_CAUSE_EVENTS), cause_mask);
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_set_sleep_clk_src(en_aon_sleep_clk_src src)
{
	if (src >= AON_SLEEP_CLK_SRC_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(AON_CONFIG), AONSLEEPCLKSOURCE, src)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
/*INIT_CODE*/ int32_t aon_set_straps(en_hal_activation_status strap0, en_hal_activation_status strap1, en_hal_activation_status test)
{
	if ((strap0 > HAL_STAT_ON) || (strap1 > HAL_STAT_ON) || (test > HAL_STAT_ON))
		return ARM_DRIVER_ERROR_PARAMETER;

	// store strap values
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), STRAP0, strap0)
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), STRAP1, strap1)
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), TEST, test)

	// enable straps to be taken from force register
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_FORCE_RESOURCE, STRAP_OVRWRITE, 0x1)

	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_trigger_event(en_aon_trig_num trig_num)
{
	if (trig_num >= AON_TRIG_NUM_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	hw_reg_write_field(MAIN_REG_ADDR(MAIN_SOC_TRIGGERS), trig_num, 1, 1);
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the specified state machine
 * 			Valid modes: HW, SW enable
 *
 * @param	blk_id	- block ID
 * 			mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_sm(en_aon_sw_ctl_blk_id blk_id, en_aon_sw_ctl_activ_mode mode)
{
	if (mode > AON_SW_CTL_ACTIV_MODE_SW_EN)
		return ARM_DRIVER_ERROR_PARAMETER;

	switch (blk_id)
	{
		case AON_SW_CTL_BLK_ID_GEAR1_SM:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), GEAR1_MODE, mode)
			break;

		case AON_SW_CTL_BLK_ID_GEAR2_SM:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), GEAR2_MODE, mode)
			break;

		case AON_SW_CTL_BLK_ID_GEAR3_SM:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), MAIN_SYS, mode)
			break;

		case AON_SW_CTL_BLK_ID_LP_PROGRAM_SM:
			HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), LP_PROGRAMMER_SM, mode)
			break;

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the ANA LDO
 *
 * @param	mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_ana_ldo(en_aon_sw_ctl_activ_mode mode)
{
	uint8_t value;

	switch (mode)
	{
		case AON_SW_CTL_ACTIV_MODE_HW_SM:
			value = 0;							/// ANA LDO managed by Gear1/2/3 SMs (ANA_LDO_Gear1_Mode)
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_DIS:
			value = 1;							/// Force ANA LDO - Off
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_LP:
			value = 2;							/// Force ANA LDO - LP mode
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_HP:
			value = 3;							/// Force ANA LDO - HP mode
			break;
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), LDO_ANA_MODE, value)
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the AON LDO
 *
 * @param	mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_aon_ldo(en_aon_sw_ctl_activ_mode mode)
{
	uint8_t value;

	switch (mode)
	{
		case AON_SW_CTL_ACTIV_MODE_HW_SM:
			value = 0;							/// AON LDO managed by Gear1/2/3 SMs
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_LP:
			value = 1;							/// Enable AON LDO - LP mode
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_HP:
			value = 2;							/// Enable AON LDO - HP mode
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_LP_0p7:
			value = 3;							/// Enable AON LDO - LP 0.7 mode
			break;
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), LDO_AON_MODE, value)
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the 1.8V LDO
 *
 * @param	mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_1v8_ldo(en_aon_sw_ctl_activ_mode mode)
{
	uint8_t value;

	switch (mode)
	{
		case AON_SW_CTL_ACTIV_MODE_HW_SM:
			value = 0;							/// LDO 1V8 HP/LP is managed by Gear1/2/3 SMs
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_DIS:
			value = 1;							/// Force LDO 1V8 � Off & LP
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_HP:
			value = 2;							/// Force LDO 1V8 - HP mode
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN_LP:
			value = 3;							// Force LDO 1V8 - LP mode
			break;
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), LDO_1V8_MODE, value)
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the HPRC
 *
 * @param	mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_hprc(en_aon_sw_ctl_activ_mode mode)
{
	uint8_t value;

	switch (mode)
	{
		case AON_SW_CTL_ACTIV_MODE_HW_SM:
			value = 0;					/// Enable according to I2C AON/Gear1 SM
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_EN:
			value = 1;					/// Force Enable
			break;
		case AON_SW_CTL_ACTIV_MODE_SW_DIS:
			value = 2;					/// Disable HPRC
			break;
		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), HPRC_MODE, value)
	return ARM_DRIVER_OK;
}

/**
 * @brief	Set the activation mode of the XTAL
 *
 * @param	mode	- block activation mode
 * @return	Success/error code
 */
static int32_t set_force_mode_xtal(en_aon_sw_ctl_activ_mode mode)
{
	uint32_t rc;
	uint8_t hw_mode;

	// convert mode to the corresponding HW value
	if ((rc = aon_xtal_convert_mode_val(mode, &hw_mode)) != ARM_DRIVER_OK)
		return rc;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(FORCE_RESOURCE), XTAL_MODE, hw_mode)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_set_force_mode(en_aon_sw_ctl_blk_id blk_id, en_aon_sw_ctl_activ_mode mode)
{
	switch (blk_id)
	{
		case AON_SW_CTL_BLK_ID_GEAR1_SM:
		case AON_SW_CTL_BLK_ID_GEAR2_SM:
		case AON_SW_CTL_BLK_ID_GEAR3_SM:
		case AON_SW_CTL_BLK_ID_LP_PROGRAM_SM:
			return set_force_mode_sm(blk_id, mode);

		case AON_SW_CTL_BLK_ID_ANA_LDO:
			return set_force_mode_ana_ldo(mode);

		case AON_SW_CTL_BLK_ID_AON_LDO:
			return set_force_mode_aon_ldo(mode);

		case AON_SW_CTL_BLK_ID_1V8_LDO:
			return set_force_mode_1v8_ldo(mode);

		case AON_SW_CTL_BLK_ID_HPRC:
			return set_force_mode_hprc(mode);

		case AON_SW_CTL_BLK_ID_XTAL:
			return set_force_mode_xtal(mode);

		default:
			return ARM_DRIVER_ERROR_PARAMETER;
	}
}

/**
 * @brief	See full documentation in aon.h
 */
int32_t aon_set_m4_post_reset_mode(en_aon_m4_post_rst_mode mode)
{
	if (mode >= AON_M4_POST_RST_MODE_LAST)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(AON_CONFIG), LPP_DEBUG_MODE, mode)
	return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in aon.h
 */
INIT_CODE int32_t aon_set_lpproc_secur_state(en_hal_activation_status state)
{
	if (state > HAL_STAT_ON)
		return ARM_DRIVER_ERROR_PARAMETER;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, MAIN_REG_NAME(AON_CONFIG), LPP_SECURITY, state)
	return ARM_DRIVER_OK;
}
