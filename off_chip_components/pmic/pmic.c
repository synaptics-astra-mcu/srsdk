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

#include "i2c.h"
#include "voltage.h"
#include "logger.h"

/*****************************************************************************
* Extern Global Variable
*****************************************************************************/
/**
 * External PMIC device instance provided by the SY8827 driver.
 *
 * Declared in the device-specific implementation; this file refers to
 * the instance to populate the local PMIC lookup table.
 */
extern pmic_t sy8827N;

/**
 * Array of pointers to supported PMIC instances.
 */
pmic_t * pmics[]= {
    &sy8827N,
};

/**
 * Default I2C controller configuration used for PMIC access.
 *
 */
static i2c_controller_config_t i2c_con_config = {
    .ten_bit_addr               = false,
    .speed                      = I2C_SPEED_STANDARD,
    .enable_bus_clear           = false,
    .clear_stuck_sda            = false,
    .scl_stuck_timeout_ms       = 1,
    .sda_stuck_timeout_ms       = 1
};

/******************************************************************************
*                             Function definitions
******************************************************************************/
/**
 * \brief Find a registered PMIC by name.
 *
 * \param name NUL-terminated PMIC name to search for.
 * \returns Pointer to `pmic_t` on success; NULL if not found.
 */
pmic_t * find_pmic(const char *name)
{
    unsigned int i;
    pmic_t * p_pmic = NULL;

    for(i = 0; i < ARRAY_NUM(pmics); i++){
        p_pmic = pmics[i];
        if (strcmp(p_pmic->name, name) == 0) {
            return p_pmic;
        }
    }

    LOG_INFO(LOG_MOD_GENERIC, "Don't find the pmic %s\n", name);
    return NULL;
}

/**
 * \brief List all registered PMIC names.
 *
 * Useful for debugging and verifying which
 * PMIC drivers are present in the build.
 */
void list_pmic(void)
{
    pmic_t *p_pmic;
    unsigned int i;

    for (i = 0; i < ARRAY_NUM(pmics); i++) {
        LOG_INFO(LOG_MOD_GENERIC, "%s\n", pmics[i]->name);
    }
}

/**
 * \brief Find a bulk regulator entry by index.
 *
 * \param bulk Pointer to the first element of a `bulk_info_t` array.
 * \param i_bulk Index of the bulk regulator to find.
 * \returns Pointer to matching `bulk_info_t` or NULL if not found.
 */
bulk_info_t * find_bulk(bulk_info_t *bulk, unsigned int i_bulk)
{
    bulk_info_t *p = bulk;
    unsigned int i;

    do {
        if (p->i_bulk == i_bulk)
            break;
        p++;
    } while(p->i_bulk != DUMMY_DATA);

    if (p->i_bulk == DUMMY_DATA){
        LOG_ERROR(LOG_MOD_GENERIC, "Don't find the bulk-%d\n", i_bulk);
        return NULL;
    }
    else
        return p;
}

/**
 * \brief Validate a requested bulk regulator voltage.
 *
 * \param p_bulk Pointer to the bulk regulator descriptor.
 * \param voltage Requested voltage in microvolts.
 * \returns 0 if valid; non-zero bitmask describing validation failures.
 */
int valid_voltage(bulk_info_t *p_bulk, unsigned int voltage)
{
    int ret = 0;

    if ((voltage > p_bulk->max_uv)||(voltage < p_bulk->min_uv)){
        LOG_INFO(LOG_MOD_GENERIC, "Only support voltage %d~%d uV\n", p_bulk->min_uv, p_bulk->max_uv);
        ret |= 1;
    }

    if (voltage % p_bulk->step_uv) {
        LOG_INFO(LOG_MOD_GENERIC,"Invalid Volatge:%d uV, Voltage must be multiple of %d uV\n", voltage, p_bulk->step_uv);
        ret |= 2;
    }

    return ret;
}

/**
 * \brief Initialize and configure an I2C controller for PMIC access.
 *
 * \param i2c_bus I2C controller index to initialize.
 * \param i2c_addr 7-bit target device address.
 * \returns `I2C_OK` on success, or an `i2c_status_en` error code on failure.
 */
static int init_i2c(unsigned int i2c_bus,
            unsigned int i2c_addr)
{
    i2c_status_en ret = I2C_OK;
    uint32_t address = 0;

    ret = i2c_init(i2c_bus);
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to init I2C\n");
        return ret;
    }

    i2c_disable(i2c_bus);

    /* Controller Configuration */
    i2c_controller_set_config(i2c_bus, &i2c_con_config);
    i2c_controller_get_config(i2c_bus, &i2c_con_config);
    /* Set target addresses */
    i2c_controller_set_target_address(i2c_bus, i2c_addr);
    if (i2c_controller_get_target_address(i2c_bus, &address) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");
    }

    if( address != i2c_addr ) {
        LOG_ERROR(LOG_MOD_GENERIC, "I2C address(0x%x) not match (0x%x)\n", address, i2c_addr);
        return I2C_ERROR;
    }

    /* Enable interfaces */
    i2c_enable(i2c_bus);
}

/**
 * \brief Write a single PMIC register over I2C.
 *
 * \return `I2C_OK` on success or an error code from the I2C layer.
 */
int pmic_reg_wt(hw_info_t *p_hw, unsigned int reg, unsigned int val)
{
    int ret = 0;
    i2c_blocking_config_t config = {};
    unsigned char w_buf[2] = {};

    w_buf[0] = (unsigned char)reg;
    w_buf[1] = (unsigned char)val;

    config.buf         = w_buf;
    config.size        = sizeof(w_buf);
    config.timeout     = 10;
    config.send_stop   = false;

    ret = init_i2c(p_hw->u.i2c.bus, p_hw->u.i2c.addr);
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to init I2C\n");
        return ret;
    }

    ret = i2c_controller_write_blocking(p_hw->u.i2c.bus, &config);
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Master write failed with status code:%d\n", ret);
    }

    return ret;
}

/**
 * \brief Read a single PMIC register over I2C.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \param reg Register index to read.
 * \param p_val Pointer to store the read value.
 * \returns `I2C_OK` on success or an error code from the I2C layer.
 */
int pmic_reg_rd(hw_info_t *p_hw, unsigned int reg, unsigned int * p_val)
{
    int ret = 0;
    i2c_blocking_config_t config = {};

    config.size        = 0;
    config.timeout     = 10;
    config.send_stop   = true;
    *p_val = 0;
    /** Read current register value */
    config.buf = (uint8_t *)&reg;
    config.size = 1;

    ret = init_i2c(p_hw->u.i2c.bus, p_hw->u.i2c.addr);
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to init I2C\n");
        return ret;
    }

    if ((ret = i2c_controller_write_blocking(p_hw->u.i2c.bus, &config)) != I2C_OK) {
        return -1;
    }

    config.buf = (uint8_t *)p_val;
    config.size = 1;
    if ((ret = i2c_controller_read_blocking(p_hw->u.i2c.bus, &config)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "register read failed: %d\n", ret);
        return -1;
    }
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Blocking read failed with status code: %d\n", ret);
    }

    return ret;
}


/**
 * \brief Write a PMIC register
 *
 * \param p_pmic Pointer to the PMIC device (also contains bus/address)
 * \param reg    Register index to write
 * \param val    Value to write
 * \returns 0 on success, non-zero on I2C transport error or mismatch
 */
int pmic_write(hw_info_t *p_hw, unsigned int reg, unsigned int val)
{
    int ret = 0;
    ret = pmic_reg_wt(p_hw, reg, val);
    return ret;
}
