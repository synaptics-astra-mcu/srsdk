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
 * @file	aon_test.c
 *
 * @brief	This file contains functions to unit test the AON driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */


//****************************** Include files *********************************

#include <stdint.h>
//#include "aon_i2c_registers.h"					// DEBUG
#include "hw_reg_macro.h"
#include "syna_system_init.h"
#include "logger.h"
#include "pinmux.h"
#include "aon.h"
#include "aon_test.h"

#if CONFIG_MODULE_I2C_ENABLED
#include "i2c.h"
#endif /* CONFIG_MODULE_I2C_ENABLED */

//**************************** Macro definitions *******************************

#define AON_I2CS_DEFAULT_ADDR					0x41
#define AON_I2CS_DEFAULT_RANGE0_START_ADDR		AON_I2CS_STATS_MEM_BASE_ADDR
#define AON_I2CS_DEFAULT_RANGE0_END_ADDR		(AON_I2CS_STATS_MEM_BASE_ADDR + AON_I2CS_STATS_MEM_SIZE - 1)
#define AON_I2CS_DEFAULT_RANGE1_START_ADDR		AON_I2CS_LP_SENSE_MEM_BASE_ADDR
#define AON_I2CS_DEFAULT_RANGE1_END_ADDR		(AON_I2CS_LP_SENSE_MEM_BASE_ADDR + AON_I2CS_LP_SENSE_MEM_SIZE - 1)
#define AON_I2CS_DEFAULT_WAKE_EVENTS			(AON_I2CS_SM_WAKE_EVENT_ADDR_MATCH_MASK)
#define AON_I2CS_DEFAULT_IDLE_EVENTS			(AON_I2CS_SM_IDLE_EVENT_NO_ADDR_MATCH_MASK | AON_I2CS_SM_IDLE_EVENT_I2C_ERR_MASK)

#define I2CM0_TX_TIMEOUT						100000	// 1000	// 1 sec
#define I2CM0_RX_TIMEOUT						100000	// 1000	// 1 sec
#define I2CM0_ILLEGAL_ACCESS_VAL				0xBAD1BAD0

#define RUN_I2CM0_RELATED_HW_TESTS				(0 && CONFIG_MODULE_I2C_M0_ENABLED)


//************************ Local Variable Definitions **************************


//************************* Local Function Definitions *************************

#if RUN_I2CM0_RELATED_HW_TESTS

/**
 * @brief	Reverse bytes in a 32bit word: {x,y,z,w} --> {w,z,y,x}
 *
 * @param	word	- word to reverse
 * @return	word with bytes in reversed order
 */
static uint32_t reverse_bytes_in_32b_word(uint32_t val)
{
    return ((val >> 24) & 0x000000FF)	|
           ((val >> 8)  & 0x0000FF00)	|
           ((val << 8)  & 0x00FF0000)	|
           ((val << 24) & 0xFF000000);
}

/**
 * @brief	Execute read transaction between I2C0 master and AON I2C slave
 *
 * @param	mem_addr	- AON address to read from
 * 			p_val		- pointer to return read value
 * @return	success/error code
 */
static uint32_t aon_test_i2cs_read_mem(uint32_t mem_addr, uint32_t *p_val)
{
    uint32_t rev_addr = reverse_bytes_in_32b_word(mem_addr);

    // send address
    if (p_i2c_m0_funcs->aux.master_transmit_blocking(AON_I2CS_DEFAULT_ADDR, (const uint8_t *)&rev_addr, sizeof(rev_addr), false, I2CM0_TX_TIMEOUT) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    // receive value
    if (p_i2c_m0_funcs->aux.master_receive_blocking(AON_I2CS_DEFAULT_ADDR, (uint8_t *)p_val, sizeof(uint32_t), false, I2CM0_RX_TIMEOUT) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

//	LOG_DEBUG(LOG_MOD_AON, "%s: @ 0x%x = 0x%x\n", __FUNCTION__, mem_addr, *p_val);
    return AON_TEST_RC_OK;
}

/**
 * @brief	Execute write transaction between I2C0 master and AON I2C slave
 *
 * @param	mem_addr	- AON address to write to
 * 			mem_val		- value to write
 * @return	success/error code
 */
static uint32_t aon_test_i2cs_write_mem(uint32_t mem_addr, uint32_t mem_val)
{
    uint32_t rev_addr = reverse_bytes_in_32b_word(mem_addr);
    uint32_t payload[2] = {rev_addr, mem_val};

    // send address and value
    if (p_i2c_m0_funcs->aux.master_transmit_blocking(AON_I2CS_DEFAULT_ADDR, (const uint8_t *)payload, sizeof(payload), false, I2CM0_TX_TIMEOUT) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test AON internal memory read/write functionality
 *
 * @param	none
 * @return	success/error code
 * @note	This test requires connecting the SCL/SDA pins of I2CM0 to the corresponding pins of AON I2CS
 * 			See details in https://synaptics.atlassian.net/wiki/spaces/SabreLPAIS/pages/37813059700/FPGA+Setup+and+Diagnostics#I2C
 */
static uint32_t aon_test_i2cs_rw_aon_mem(void)
{
    uint32_t read_val, read_val2, write_val;

    /// set address range 0 - AON mem
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_AON_MEM_BASE_ADDR, AON_I2CS_AON_MEM_BASE_ADDR + AON_I2CS_AON_MEM_SIZE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_AON, "%s:\n", __FUNCTION__);

    // read all AON internal addresses
    if (aon_test_i2cs_read_mem(AON_I2CS_TRIGGERS_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_DEBUG(LOG_MOD_AON, "    Triggers (@0x%x) = 0x%x\n", AON_I2CS_TRIGGERS_ADDR, read_val);

    if (aon_test_i2cs_read_mem(AON_I2CS_SABRE_STATE_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_DEBUG(LOG_MOD_AON, "    Sabre state (@0x%x) = 0x%x\n", AON_I2CS_SABRE_STATE_ADDR, read_val);

    if (aon_test_i2cs_read_mem(AON_I2CS_STATS_AVG1_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_test_i2cs_read_mem(AON_I2CS_STATS_AVG2_ADDR, &read_val2) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_DEBUG(LOG_MOD_AON, "    Stats average1/2 (@0x%x, 0x%x) = 0x%x 0x%x\n", AON_I2CS_STATS_AVG1_ADDR, AON_I2CS_STATS_AVG2_ADDR, read_val, read_val2);

    if (aon_test_i2cs_read_mem(AON_I2CS_IMG_CAP_EVENT_CNT_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_DEBUG(LOG_MOD_AON, "    Img cap event count (@0x%x) = 0x%x\n", AON_I2CS_IMG_CAP_EVENT_CNT_ADDR, read_val);

    if (aon_test_i2cs_read_mem(AON_I2CS_G1_POWERUP_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_DEBUG(LOG_MOD_AON, "    G1 powerup (@0x%x) = 0x%x\n", AON_I2CS_G1_POWERUP_ADDR, read_val);

    /// Test Gear1 powereup write
    write_val = 3;
    if (aon_test_i2cs_write_mem(AON_I2CS_G1_POWERUP_ADDR, write_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_test_i2cs_read_mem(AON_I2CS_G1_POWERUP_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (read_val != write_val)
    {
        LOG_ERROR(LOG_MOD_AON, "%s: wrong read value: expected = 0x%x, actual = 0x%x\n", __FUNCTION__, write_val, read_val);
        return AON_TEST_RC_FAIL;
    }

    write_val = 1;
    if (aon_test_i2cs_write_mem(AON_I2CS_G1_POWERUP_ADDR, write_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_test_i2cs_read_mem(AON_I2CS_G1_POWERUP_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (read_val != write_val)
    {
        LOG_ERROR(LOG_MOD_AON, "%s: wrong read value: expected = 0x%x, actual = 0x%x\n", __FUNCTION__, write_val, read_val);
        return AON_TEST_RC_FAIL;
    }

    // test reading from a non-accessible address
    if (aon_test_i2cs_read_mem(AON_I2CS_AON_MEM_BASE_ADDR + AON_I2CS_AON_MEM_SIZE + 1, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (read_val != I2CM0_ILLEGAL_ACCESS_VAL)
    {
        LOG_ERROR(LOG_MOD_AON, "%s: wrong value for illegal access: expected = 0x%x, actual = 0x%x\n", __FUNCTION__, I2CM0_ILLEGAL_ACCESS_VAL, read_val);
        return AON_TEST_RC_FAIL;
    }

    return AON_TEST_RC_OK;
}

/**
 * @brief	Read LP Sense memory using AON I2C slave
 *
 * @param	none
 * @return	success/error code
 * @note	This test requires connecting the SCL/SDA pins of I2CM0 to the corresponding pins of AON I2CS
 * 			See details in https://synaptics.atlassian.net/wiki/spaces/SabreLPAIS/pages/37813059700/FPGA+Setup+and+Diagnostics#I2C
 */
static uint32_t aon_test_i2cs_read_lps_mem(void)
{
    uint32_t read_val;

    /// set address range0 - LP Sense memory
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_LP_SENSE_MEM_BASE_ADDR, AON_I2CS_LP_SENSE_MEM_BASE_ADDR + AON_I2CS_LP_SENSE_MEM_SIZE - 1) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// read same address from LP Sense memory
    if (aon_test_i2cs_read_mem(AON_I2CS_LP_SENSE_MEM_BASE_ADDR, &read_val) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_AON, "%s: 0x%x = 0x%x\n", __FUNCTION__, AON_I2CS_LP_SENSE_MEM_BASE_ADDR, read_val);
    return AON_TEST_RC_OK;
}

/**
 * @brief	Read LP Sense statistics using AON I2C slave
 *
 * @param	none
 * @return	success/error code
 * @note	This test requires connecting the SCL/SDA pins of I2CM0 to the corresponding pins of AON I2CS
 * 			See details in https://synaptics.atlassian.net/wiki/spaces/SabreLPAIS/pages/37813059700/FPGA+Setup+and+Diagnostics#I2C
 */
static uint32_t aon_test_i2cs_read_lps_statisics(void)
{
    uint32_t read_val;

    /// set address ranges: 0 - AON mem, 1 - statistics mem
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_AON_MEM_BASE_ADDR, AON_I2CS_AON_MEM_BASE_ADDR + AON_I2CS_AON_MEM_SIZE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_1, AON_I2CS_STATS_MEM_BASE_ADDR, AON_I2CS_STATS_MEM_BASE_ADDR + AON_I2CS_STATS_MEM_SIZE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    if (aon_test_i2cs_write_mem(AON_I2CS_G1_POWERUP_ADDR, 3) != ARM_DRIVER_OK)				///< keep Gear1 powered up, lock statistics
        return AON_TEST_RC_FAIL;
    if (aon_test_i2cs_read_mem(AON_I2CS_STATS_MEM_BASE_ADDR, &read_val) != ARM_DRIVER_OK)	/// read LPS statistics pixel #0 histogram register
        return AON_TEST_RC_FAIL;
    if (aon_test_i2cs_write_mem(AON_I2CS_G1_POWERUP_ADDR, 1) != ARM_DRIVER_OK)				///< keep Gear1 powered up, unlock statistics
        return AON_TEST_RC_FAIL;

    LOG_DEBUG(LOG_MOD_AON, "%s: LPS statistics pixel #0 histogram reg (@0x%x) = 0x%x\n", __FUNCTION__, AON_I2CS_STATS_MEM_BASE_ADDR, read_val);
    return AON_TEST_RC_OK;
}

/**
 * @brief	Test read and write transactions between I2C0 master and AON I2C slave
 *
 * @param	none
 * @return	success/error code
 * @note	This test requires connecting the SCL/SDA pins of I2CM0 to the corresponding pins of AON I2CS
 * 			See details in https://synaptics.atlassian.net/wiki/spaces/SabreLPAIS/pages/37813059700/FPGA+Setup+and+Diagnostics#I2C
 */
static uint32_t aon_test_i2cs_read_write(void)
{
    /// init I2C0 master
    if (sys_i2c_init() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// init and config AON I2C slave
    if (aon_test_config_i2cs() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    if (aon_test_i2cs_rw_aon_mem() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    if (aon_test_i2cs_read_lps_mem() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    if (aon_test_i2cs_read_lps_statisics() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// release I2CM0 and AON I2C slave
    if (aon_test_release_i2cs() != ARM_DRIVER_OK)				// release AON I2CS
        return AON_TEST_RC_FAIL;
    // TODO - release I2CM0

    return AON_TEST_RC_OK;
}

#endif // RUN_I2CM0_RELATED_HW_TESTS

/**
 * @brief	Test image capture SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_imgcap_sm(void)
{
    /// test wake events configuration
    if (aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_MSOC_TRIG1_MASK | AON_IMGCAP_SM_WAKE_EVENT_LP_GPIO2_HIGH_MASK | AON_IMGCAP_SM_WAKE_EVENT_AUDIO_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_imgcap_sm_set_wake_events(AON_IMGCAP_SM_WAKE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test idle events configuration
    if (aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_MSOC_TRIG1_MASK | AON_IMGCAP_SM_IDLE_EVENT_FRAME_END_MASK | AON_IMGCAP_SM_IDLE_EVENT_G1_TIMEOUT_ERR_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_imgcap_sm_set_idle_events(AON_IMGCAP_SM_IDLE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test camera SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_camera_sm(void)
{
    un_aon_camera_sm_config cfg =
    {
        .part.activ_ctl = AON_CAMERA_SM_ACTIV_CTL_IMGCAP_SM,
        .part.clk_ctl = AON_CAMERA_SM_CLK_CTL_FORCE_24MHz,
        .part.clk_pol = HAL_POLARITY_ACTIVE_LOW,
        .part.clk_div = AON_CAMERA_SM_CLK_DIV_2,
        .part.clk_delay = AON_CAMERA_SM_DELAY_0,
        .part.enb_ctl = AON_CAMERA_SM_ENB_CTL_CAM_SM,
        .part.enb_pol = HAL_POLARITY_ACTIVE_HIGH,
        .part.enb_delay = AON_CAMERA_SM_DELAY_960_uS,
        .part.enb_dur = AON_CAMERA_SM_ENB_DUR_120_uS
    };

    /// test SM config
    if (aon_camera_sm_config(cfg) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// test SM parameter setting
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ACTIV_CTL, AON_CAMERA_SM_ACTIV_CTL_DISABLE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ACTIV_CTL, AON_CAMERA_SM_ACTIV_CTL_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_CTL, AON_CAMERA_SM_CLK_CTL_CAM_SM) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_CTL, AON_CAMERA_SM_CLK_CTL_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_POL, HAL_POLARITY_ACTIVE_LOW) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_POL, HAL_POLARITY_ACTIVE_HIGH + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_DIV, AON_CAMERA_SM_CLK_DIV_1) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_DIV, AON_CAMERA_SM_CLK_DIV_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_DELAY, AON_CAMERA_SM_DELAY_480_uS) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_CLK_DELAY, AON_CAMERA_SM_DELAY_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_CTL, AON_CAMERA_SM_ENB_CTL_FORCE_0) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_CTL, AON_CAMERA_SM_ENB_CTL_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_POL, HAL_POLARITY_ACTIVE_HIGH) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_POL, HAL_POLARITY_ACTIVE_HIGH + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_DELAY, AON_CAMERA_SM_DELAY_960_uS) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_DELAY, AON_CAMERA_SM_DELAY_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_DUR, AON_CAMERA_SM_ENB_DUR_120_uS) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_ENB_DUR, AON_CAMERA_SM_ENB_DUR_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    if (aon_camera_sm_set_param(AON_CAMERA_SM_PARAM_TYPE_LAST, HAL_POLARITY_ACTIVE_LOW) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test XTAL SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_xtal_sm(void)
{
    st_aon_xtal_sm_config cfg =
    {
        .mode = AON_SW_CTL_ACTIV_MODE_SW_EN,		// force Enable XTAL & Power Switch
        .drive = AON_XTAL_MAX_DRIVE_STRENTH,
        .wait = AON_XTAL_WAIT_256_uS
    };

    /// test SM config
    if (aon_xtal_sm_config(&cfg) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    cfg.mode = AON_SW_CTL_ACTIV_MODE_SW_EN_LP;		// set invalid value
    if (aon_xtal_sm_config(&cfg) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    cfg.mode = AON_SW_CTL_ACTIV_MODE_HW_SM;			// restore valid value

    cfg.wait = AON_XTAL_WAIT_LAST;					// set invalid value
    if (aon_xtal_sm_config(&cfg) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;					// restore valid value
    cfg.wait = AON_XTAL_WAIT_256_uS;

    cfg.drive = AON_XTAL_MAX_DRIVE_STRENTH + 2;		// set invalid value
    if (aon_xtal_sm_config(&cfg) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    ///	test XTAL drive strength
    if (aon_xtal_set_drive_strength(1) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_xtal_set_drive_strength(AON_XTAL_MAX_DRIVE_STRENTH) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_xtal_set_drive_strength(AON_XTAL_MAX_DRIVE_STRENTH + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test ANA LDO SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_analdo_sm(void)
{
    un_aon_analdo_sm_config cfg =
    {
        .part.gear1_mode = AON_ANA_LDO_G1_MODE_EN_LP,
        .part.ignore_done = AON_ANA_LDO_PWR_DONE_IGNORE
    };

    if (aon_analdo_sm_config(cfg) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test LP Programmer SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_lpprogram_sm(void)
{
    ///	test LP programmer configuration
    if (aon_lpprogram_sm_config() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test LP-Sense memory SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_lpsense_mem_sm(void)
{
    ///	test LPS memory configuration to different states per SM state
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_1, AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_STATS, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_RETENTION) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_CDM, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// test invalid parameters
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_LAST, AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_ACTIVE) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_3, AON_SM_STATE_LAST, AON_MEMBLK_STATE_POWER_DOWN) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_lpsense_mem_sm_set_memblk_state(AON_LPSENSE_MEM_SM_MEMBLK_ID_1, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test LP-Proc SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_lpproc_sm(void)
{

    /// test wake events configuration
    if (aon_lpproc_sm_set_wake_events(AON_LPPROC_SM_WAKE_EVENT_MSOC_TRIG1_MASK | AON_LPPROC_SM_WAKE_EVENT_I2C_ERR_MASK | AON_LPPROC_SM_WAKE_EVENT_TIMER3_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_sm_set_wake_events(AON_LPPROC_SM_WAKE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test idle events configuration
    if (aon_lpproc_sm_set_idle_events(AON_LPPROC_SM_IDLE_EVENT_MSOC_TRIG2_MASK | AON_LPPROC_SM_IDLE_EVENT_LPP_TRIG3_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_sm_set_idle_events(AON_LPPROC_SM_IDLE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;


    return AON_TEST_RC_OK;
}

/**
 * @brief	Test LP-Proc memorySM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_lpproc_mem_sm(void)
{
    ///	test LPS memory configuration to different states per SM state
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_1, AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_POWER_DOWN) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_4, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_RETENTION) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_2, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_ACTIVE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// test invalid parameters
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_LAST, AON_SM_STATE_SLEEP, AON_MEMBLK_STATE_ACTIVE) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM0_2, AON_SM_STATE_LAST, AON_MEMBLK_STATE_POWER_DOWN) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_lpproc_mem_sm_set_memblk_state(AON_LPPROC_MEM_SM_MEMBLK_ID_VM1_1, AON_SM_STATE_ACTIVE, AON_MEMBLK_STATE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test Main SM configuration
 *
 * @param	none
 * @return	success/error code
 */
static uint32_t aon_test_main_sm(void)
{

    /// test wake events configuration
    if (aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_LPP_TRIG0_MASK | AON_MAIN_SM_WAKE_EVENT_M4_WATCHDOG_MASK | AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_main_sm_set_wake_events(AON_MAIN_SM_WAKE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test idle events configuration
    if (aon_main_sm_set_idle_events(AON_MAIN_SM_IDLE_EVENT_MSOC_TRIG1_MASK | AON_MAIN_SM_IDLE_EVENT_LPP_TRIG3_MASK | AON_MAIN_SM_IDLE_EVENT_LPP_TRIG1_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_main_sm_set_idle_events(AON_MAIN_SM_IDLE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;


    return AON_TEST_RC_OK;
}


//************************ Global Function definitions *************************

/**
 * @brief	Test AON timers driver
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_timers(void)
{

    // TODO
    return AON_TEST_RC_OK;
}

/**
 * @brief	See full documentation in aon_test.h
 */
uint32_t aon_test_config_i2cs(void)
{
    /// configure AON I2C pins
    if (pinmux_set_pin_function(I2C_PMU_SCL, I2C_PMU_SCL__I2C_PMU_SCL) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (pinmux_set_pin_function(I2C_PMU_SDA, I2C_PMU_SDA__I2C_PMU_SDA) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// Init I2C slave module
    if (aon_i2cs_init() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// set I2C slave's address
    if (aon_i2cs_set_own_addr(AON_I2CS_DEFAULT_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// set the allowed address ranges
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_DEFAULT_RANGE0_START_ADDR, AON_I2CS_DEFAULT_RANGE0_END_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_1, AON_I2CS_DEFAULT_RANGE1_START_ADDR, AON_I2CS_DEFAULT_RANGE1_END_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// set I2C state machine wake and idle events
    if (aon_i2cs_sm_set_wake_events(AON_I2CS_DEFAULT_WAKE_EVENTS) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_sm_set_idle_events(AON_I2CS_DEFAULT_IDLE_EVENTS) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	See full documentation in aon_test.h
 */
uint32_t aon_test_release_i2cs(void)
{
    // Init I2C slave module
    if (aon_i2cs_uninit() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test AON I2C slave driver
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_i2cs(void)
{
    /// test setting slave address
    if (aon_i2cs_set_own_addr(AON_I2CS_DEFAULT_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    LOG_INFO(LOG_MOD_AON, "%s: slave own addr = 0x%x\n", __FUNCTION__, AON_I2CS_DEFAULT_ADDR);
    // DEBUG - read addr reg
//	LOG_DEBUG(LOG_MOD_AON, "%s: I2C_SLAVE_AON_SLAVE_ADDRESS = 0x%x\n", __FUNCTION__, hw_reg_read(AON_I2C_BASE_ADDRESS + AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS_OFFSET));

    if (aon_i2cs_set_own_addr(AON_I2CS_NAX_OWN_ADDR + 10) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test setting address ranges
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_0, AON_I2CS_DEFAULT_RANGE0_START_ADDR, AON_I2CS_DEFAULT_RANGE0_END_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_1, AON_I2CS_DEFAULT_RANGE1_START_ADDR, AON_I2CS_DEFAULT_RANGE1_END_ADDR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_range(AON_I2CS_ADDR_RANGE_LAST, AON_I2CS_DEFAULT_RANGE1_START_ADDR, AON_I2CS_DEFAULT_RANGE1_END_ADDR) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test enable/disable of G1 powerup
    if (aon_i2cs_set_g1_powerup_state(HAL_DISABLE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_g1_powerup_state(10) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test enable/disable of statistics locking
    if (aon_i2cs_set_lock_stats_state(HAL_ENABLE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_set_lock_stats_state(10) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test SM wake events configuration
    if (aon_i2cs_sm_set_wake_events(AON_I2CS_SM_WAKE_EVENT_ADDR_MATCH_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_sm_set_wake_events(AON_I2CS_SM_WAKE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test SM idle events configuration
    if (aon_i2cs_sm_set_idle_events(AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG1_MASK |
                                    AON_I2CS_SM_IDLE_EVENT_MSOC_TRIG3_MASK |
                                    AON_I2CS_SM_IDLE_EVENT_I2C_ERR_MASK) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_i2cs_sm_set_idle_events(AON_I2CS_SM_IDLE_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

#if RUN_I2CM0_RELATED_HW_TESTS
    /// Test I2C transaction between I2C0 master and AON I2C slave
    if (aon_test_i2cs_read_write() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
#endif

    /// release AON I2C slave
    if (aon_test_release_i2cs() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test state machine configurations
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_sm(void)
{
     /// test image capture SM configuration
    if (aon_test_imgcap_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test camera SM configuration
    if (aon_test_camera_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test XTAL SM configuration
    if (aon_test_xtal_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test ANA LDO SM configuration
    if (aon_test_analdo_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test LP Programmer SM configuration
    if (aon_test_lpprogram_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test LP-Sense memory SM configuration
    if (aon_test_lpsense_mem_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test LP-Proc SM configuration
    if (aon_test_lpproc_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test LP-Proc memory SM configuration
    if (aon_test_lpproc_mem_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    /// test Main SM configuration
    if (aon_test_main_sm() != AON_TEST_RC_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	test GPO configurations
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_gpo(void)
{
    /// test GPO events configuration
    if (aon_gpo_set_event(AON_GPO_ID_0, AON_GPO_EVENT_CDM_EVENT) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_event(AON_GPO_ID_2, AON_GPO2_EVENT_MAIN_SM_WAKE | AON_GPO2_EVENT_AON_G1_PS_C | AON_GPO2_EVENT_G1_TIMEOUT_ERROR) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_event(AON_GPO_ID_LAST, AON_GPO_EVENT_TIMER1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_event(AON_GPO_ID_1, AON_GPO_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test GPO polarity configuration
    if (aon_gpo_set_polarity(AON_GPO_ID_0, HAL_POLARITY_ACTIVE_LOW) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_polarity(AON_GPO_ID_1, HAL_POLARITY_ACTIVE_HIGH) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_polarity(AON_GPO_ID_LAST, HAL_POLARITY_ACTIVE_HIGH) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_polarity(AON_GPO_ID_2, HAL_POLARITY_ACTIVE_HIGH + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test GPO pulse width configuration
    if (aon_gpo_set_pulse_width(AON_GPO_ID_2, 1) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_pulse_width(AON_GPO_ID_1, AON_GPO_MAX_PULSE_WIDTH) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_pulse_width(AON_GPO_ID_LAST, 2) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_gpo_set_pulse_width(AON_GPO_ID_0, AON_GPO_MAX_PULSE_WIDTH + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test AON power related functionality
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_power_config(void)
{
    /// test RC calibration setting
    if (aon_set_rc_calib(AON_RC_TYPE_LP, 0) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_rc_calib(AON_RC_TYPE_HP, 0xff) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_rc_calib(AON_RC_TYPE_LAST, 0) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test vcore level configuration
    if (aon_set_vcore(AON_BUCK_LEVEL_0p8) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_vcore(AON_BUCK_LEVEL_0p9) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_vcore(AON_BUCK_LEVEL_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test LDO level configuration
    if (aon_set_ldo_level(AON_LDO_TYPE_VDD_AON_BUCK_ON, AON_LDO_LEVEL_0p722) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_ldo_level(AON_LDO_TYPE_VDD_AON_BUCK_OFF, AON_LDO_LEVEL_1p037) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_ldo_level(AON_LDO_TYPE_VDD_ANA, AON_LDO_LEVEL_1p016) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_ldo_level(AON_LDO_TYPE_LAST, AON_LDO_LEVEL_0p848) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_set_ldo_level(AON_LDO_TYPE_VDD_ANA, AON_LDO_LEVEL_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test OTP state setting
    if (aon_set_otp_state(AON_OTP_STATE_ACTIVE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_otp_state(AON_OTP_STATE_SHUT) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_otp_state(AON_OTP_STATE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test AON memory configuration
    if (aon_aonmem_set_state(AON_MEMBLK_STATE_RETENTION) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_aonmem_set_state(AON_MEMBLK_STATE_ACTIVE) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_aonmem_set_state(AON_MEMBLK_STATE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test prepare hibernation
    if (aon_prep_hibernat() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test power on reset configurations
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_por(void)
{
    if (aon_por_set_reset_events(AON_POR_RST_EVENT_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;


    return AON_TEST_RC_OK;
}

/**
 * @brief	Test force mode configurations
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_force_mode(void)
{
    ///	test Gear1/2/3 and LP-Program force modes
    if (aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR1_SM, AON_SW_CTL_ACTIV_MODE_HW_SM) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_force_mode(AON_SW_CTL_BLK_ID_LP_PROGRAM_SM, AON_SW_CTL_ACTIV_MODE_SW_EN) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR2_SM, AON_SW_CTL_ACTIV_MODE_SW_DIS) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;


    /// test invalid parameters: block ID, activation mode
    if (aon_set_force_mode(AON_SW_CTL_BLK_ID_LAST, AON_SW_CTL_ACTIV_MODE_HW_SM) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_set_force_mode(AON_SW_CTL_BLK_ID_GEAR3_SM, AON_SW_CTL_ACTIV_MODE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

/**
 * @brief	Test AON miscellaneous functions
 *
 * @return	AON_TEST_RC_OK/FAIL
 */
uint32_t aon_test_misc(void)
{
    /// test AON init
    if (aon_init() != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;

    /// test sleep clock configuration
    if (aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LPRC) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_32K_PAD) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_sleep_clk_src(AON_SLEEP_CLK_SRC_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test AON straps setting
    if (aon_set_straps(2, HAL_STAT_ON, HAL_STAT_ON) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;
    if (aon_set_straps(HAL_STAT_OFF, HAL_STAT_OFF, 10) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test trigger event
    if (aon_trigger_event(AON_TRIG_NUM_2) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_trigger_event(AON_TRIG_NUM_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    ///	test M4 post reset mode configuration
    if (aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_RUNNING) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_IN_RESET) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_m4_post_reset_mode(AON_M4_POST_RST_MODE_LAST) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    /// test LPP security configuration
    if (aon_set_lpproc_secur_state(HAL_STAT_OFF) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_lpproc_secur_state(HAL_STAT_ON) != ARM_DRIVER_OK)
        return AON_TEST_RC_FAIL;
    if (aon_set_lpproc_secur_state(HAL_STAT_ON + 1) != ARM_DRIVER_ERROR_PARAMETER)
        return AON_TEST_RC_FAIL;

    return AON_TEST_RC_OK;
}

