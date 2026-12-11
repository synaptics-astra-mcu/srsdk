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

#include "voltage.h"
#include "logger.h"

/**
 * Function pointer type for converting voltage to SY8827N register data.
 *
 * \param p_vol Pointer to voltage value in microvolts.
 * \param p_data Pointer to store the calculated register data.
 * \returns 0 on success, -1 if voltage is out of range.
 */
typedef int (*pfn_vol2data)(unsigned int *p_vol, unsigned int *p_data);

/**
 * Function pointer type for converting SY8827N register data to voltage.
 *
 * \param p_data Pointer to register data value.
 * \param p_vol Pointer to store the calculated voltage in microvolts.
 * \returns 0 on success, -1 if data is invalid.
 */
typedef int (*pfn_data2vol)(unsigned int *p_data, unsigned int *p_vol);

/**
 * Register addresses for SY8827N PMIC.
 */
enum {
    REG_VSEL0 = 0x0,  /**< Voltage select register for BUCK0 */
    REG_VSEL1 = 0x1,  /**< Voltage select register for BUCK1 */
    REG_CTRL = 0x2,   /**< Control register */
    REG_ID1 = 0x3,    /**< ID register 1 */
    REG_ID2 = 0x4,    /**< ID register 2 */
    REG_PGOOD = 0x5,  /**< Power good register */
};

/*****************************************************************************
* Define
*****************************************************************************/
#define VOL_MIN 600000
#define VOL_MAX 1375000
#define VOL_STEP 12500
#define RSVD 0xFFFFFFFF


/******************************************************************************
*                             Function definitions
******************************************************************************/
/**
 * Convert SY8827N register data to voltage.
 *
 * \param p_data Pointer to register data value.
 * \param p_vol Pointer to store the calculated voltage in microvolts.
 * \returns 0 on success, -1 if data is invalid.
 */
static int sy8827N_data2vol(unsigned int *p_data, unsigned int *p_vol)
{
    unsigned int vol;
    unsigned int data = *p_data;

    data = data & 0x3F;
    if (data <= 0x3f)
        vol = data*VOL_STEP + VOL_MIN;
    else
        vol = RSVD;

    if (vol == RSVD)
        return -1;
    else {
        *p_vol = vol;
        return 0;
    }
}

/**
 * Convert voltage to SY8827N register data.
 *
 * \param p_vol Pointer to voltage value in microvolts.
 * \param p_data Pointer to store the calculated register data.
 * \returns 0 on success, -1 if voltage is out of range.
 */
static int sy8827N_vol2data(unsigned int *p_vol, unsigned int *p_data)
{
    unsigned int vol = *p_vol;
    unsigned int data;

    if ((vol >= VOL_MIN) && (vol <= VOL_MAX))
            data = (vol - VOL_MIN)/VOL_STEP;
        else
            data = RSVD;

    if (data == RSVD)
        return -1;
    else {
        *p_data = data;
        return 0;
    }
}

/**
 * Get the current voltage for a SY8827N bulk regulator.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \param p_bulk Pointer to the bulk regulator descriptor.
 * \param p_vol Pointer to store the current voltage in microvolts.
 * \returns 0 on success, non-zero on error.
 */
static int sy8827N_get_vol(hw_info_t *p_hw, bulk_info_t *p_bulk, unsigned int * p_vol)
{
    unsigned int data;
    unsigned int bulk_reg;
    pfn_data2vol data2vol;
    int ret;

    data2vol = sy8827N_data2vol;
    if (p_bulk->i_bulk == 0){
        bulk_reg = REG_VSEL0;
    } else if(p_bulk->i_bulk == 1) {
        bulk_reg = REG_VSEL1;
    } else if(p_bulk->i_bulk == 2) {
        LOG_INFO(LOG_MOD_GENERIC, "Don't support BUCK2\n");
        return 0;
    }

    ret = pmic_reg_rd(p_hw, bulk_reg, &data);
    ret |= data2vol(&data, p_vol);

    return ret;
}

/**
 * Set the voltage for a SY8827N bulk regulator.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \param p_bulk Pointer to the bulk regulator descriptor.
 * \param vol Target voltage in microvolts.
 * \param mode Voltage tuning mode (direct or stepped).
 * \returns 0 on success, non-zero on error.
 */
static int sy8827N_set_vol(hw_info_t *p_hw, bulk_info_t *p_bulk, unsigned int vol, unsigned int mode)
{
    unsigned int target = vol;
    unsigned int cur;
    unsigned int data_temp0, data_set0, data_cur, data;
    unsigned int bulk_reg;

    pfn_vol2data vol2data;
    pfn_data2vol data2vol;
    int direct;
    int ret = 0;

    vol2data = sy8827N_vol2data;
    data2vol = sy8827N_data2vol;

    if (p_bulk->i_bulk == 0) {
        bulk_reg = REG_VSEL0;
    } else if(p_bulk->i_bulk == 1) {
        bulk_reg = REG_VSEL1;
    } else if(p_bulk->i_bulk == 2) {
        LOG_INFO(LOG_MOD_GENERIC, "Don't support BUCK2\n");
        return 0;
    }

    pmic_reg_rd(p_hw, bulk_reg, &data_temp0);
    data_cur = data_temp0 & 0x3F; /* current voltage data */
    data_temp0 = data_temp0 & 0xc0;

    if (mode == TUNE_VOLTAGE_DIRECT) {
        ret = vol2data(&target, &data);
        data_set0 = data_temp0 | data;
        if (ret != 0) {
            LOG_INFO(LOG_MOD_GENERIC, "Don't support %d uv\n", vol);
            return ret;
        }
        ret = pmic_write(p_hw, bulk_reg, data_set0);

        delay_1ms(1);
    } else {
        ret |= data2vol(&data_cur, &cur);

        if (cur == target) {
            return 0;
        } else if (cur >target) {
            if((cur-target) > 5000)
                direct = -1;
            else direct = 0;
        } else {
            if((target - cur) > 5000)
                direct = 1;
            else direct = 0;
        }

        while (cur != target) {
            if ((direct == -1) ) {
                cur = cur - p_bulk->step_uv;
            } else if ((direct == 1) ) {
                cur = cur + p_bulk->step_uv;
            } else {
                return 0;
            }

            ret = vol2data(&cur, &data);
            data_set0 = data | data_temp0;

            //LOG_INFO(LOG_MOD_GENERIC, "Reg0 data = 0x%x \n", data);
            if (ret == 0) {
                ret = pmic_write(p_hw, bulk_reg, data_set0);
                //LOG_INFO(LOG_MOD_GENERIC, "set to %d uv\n", cur);
                delay_1ms(1);
            }
        }
    }

    do {
        pmic_reg_rd(p_hw, REG_PGOOD, &data_temp0);
    } while (0 == data_temp0 & 0x80);

    return ret;
}

/**
 * Enable or disable a SY8827N regulator.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \param p_bulk Pointer to the bulk regulator descriptor.
 * \param on True to enable, false to disable.
 * \returns 0 on success, non-zero on error.
 */
static int sy8827N_regulator_on(hw_info_t *p_hw, bulk_info_t *p_bulk, bool on)
{
    unsigned int data_temp0, data_set0, data_cur;
    unsigned int bulk_reg;

    int ret = 0;

    if (p_bulk->i_bulk == 0) {
        bulk_reg = REG_VSEL0;
    } else if(p_bulk->i_bulk == 1) {
        bulk_reg = REG_VSEL1;
    } else if(p_bulk->i_bulk == 2) {
        LOG_INFO(LOG_MOD_GENERIC, "Don't support BUCK2\n");
        return 0;
    }

    pmic_reg_rd(p_hw, bulk_reg, &data_temp0);
    data_cur = data_temp0 & 0x3F; /* current voltage data */
    if(on != (data_temp0 >> 7)) {
        data_set0 = (on << 7) | data_cur;
        ret = pmic_write(p_hw, bulk_reg, data_set0);
        delay_1ms(1);
    }

    do {
        pmic_reg_rd(p_hw, REG_PGOOD, &data_temp0);
    } while (on && 0 == data_temp0 & 0x80);

    return ret;
}

/**
 * Initialize the SY8827N PMIC by reading key registers.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \returns 0 on success, non-zero on I2C error.
 */
int sy8827N_init(hw_info_t *p_hw)
{
    int ret;
    unsigned int val = 0;

    ret = pmic_reg_rd(p_hw, REG_VSEL0, &val);
    ret = pmic_reg_rd(p_hw, REG_VSEL1, &val);
    ret = pmic_reg_rd(p_hw, REG_CTRL, &val);
    ret = pmic_reg_rd(p_hw, REG_ID1, &val);
    ret = pmic_reg_rd(p_hw, REG_ID2, &val);
    ret = pmic_reg_rd(p_hw, REG_PGOOD, &val);

    return ret;
}

/*****************************************************************************
*                             Variable definitions
******************************************************************************/
/**
 * Operations structure for SY8827N PMIC.
 *
 * Defines function pointers for initializing, getting/setting voltage,
 * and controlling regulators for the SY8827N device.
 */
pmic_ops_t sy8827N_ops = {
    .init  = sy8827N_init,
    .get_vol = sy8827N_get_vol,
    .set_vol = sy8827N_set_vol,
    .pause_pwm_output = NULL,
    .reg_on = sy8827N_regulator_on,
};

/**
 * Bulk regulator information array for SY8827N PMIC.
 *
 * Contains descriptors for each bulk regulator (BUCK0 and BUCK1),
 * including voltage ranges, step sizes, and configuration.
 */
bulk_info_t sy8827N_bulk[] = {
    /* bulk, minuV,  maxuV,  stepuV, cfg, stepmV */
    {0,    VOL_MIN,  VOL_MAX, VOL_STEP,    0,},
    {1,    VOL_MIN,  VOL_MAX, VOL_STEP,    0,},
    DUMMY_BULK,
};

/**
 * SY8827N PMIC instance structure.
 *
 * Combines the device name, operations, and bulk regulator array
 * into a complete PMIC descriptor for the SY8827N chip.
 */
pmic_t sy8827N = {
    "SY8827N",
    &sy8827N_ops,
    sy8827N_bulk,
};

