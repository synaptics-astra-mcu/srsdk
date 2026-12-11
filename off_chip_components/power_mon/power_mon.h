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

#ifndef __I2C_POWER_MON__
#define __I2C_POWER_MON__

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define I2C_POWER_MON_DEV_NUM    6          // Number of Power Monitor

#define POWER_MON_ERR_INVALID_ID          (-1)
#define POWER_MON_ERR_INVALID_INPUT       (-1)
#define POWER_MON_ERR_INVALID_CHANNEL     (-2)
#define POWER_MON_ERR_UNSUPPORTED_OP      (-5)

/**
 * @brief Each I2C power monitor must implement these functions.
 */
typedef struct {
    /**
     * @brief Reset I2C power monitor.
     */
    int (*init)(uint8_t i2c_id, uint8_t i2c_addr);

    /**
     * @brief Get bus voltage
     */
    int (*get_bus_volt)(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);

    /**
     * @brief Get shunt voltage
     */
    int (*get_shunt_volt)(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *voltage_mv);

    /**
     * @brief Get power in mW
     */
    int (*get_power_mw)(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *power_mw);

    /**
     * @brief Configure shunt resistor calibration in mOhm.
     */
    int (*set_shunt_mohm)(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, int r_sample_mohm);

    /**
     * @brief Get current in mA
     */
    int (*get_current_ma)(uint8_t i2c_id, uint8_t i2c_addr, uint8_t ch, float *current_ma);

} power_mon_driver_func_t;

int i2c_master_init(uint8_t i2c_id, uint32_t speed_khz, int unused);

int i2c_master_xfer(uint8_t i2c_id,
                           uint8_t i2c_addr,
                           uintptr_t wbuf, uint32_t wlen,
                           uintptr_t rbuf, uint32_t rlen,
                           uint32_t timeout_us);

/*******************************************************************************
* Function Name: init_power_mon
****************************************************************************//**
*
* Initializes the power monitor.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int init_power_mon(void);

/*******************************************************************************
* Function Name: power_mon_reset
****************************************************************************//**
*
* Resets an I2C power monitor.
*
* \param mon_id
* ID of the power monitor to reset.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int power_mon_reset(int mon_id);

/*******************************************************************************
* Function Name: power_mon_get_bus_volt
****************************************************************************//**
*
* Gets the bus voltage from an I2C power monitor.
*
* \param board_type
* Type of the board.
*
* \param mon_id
* ID of the power monitor.
*
* \param ch
* Channel number.
*
* \param voltage_mv
* Pointer to store the voltage in millivolts.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int power_mon_get_bus_volt(int board_type, int mon_id, uint8_t ch, float *voltage_mv);

/*******************************************************************************
* Function Name: power_mon_get_shunt_volt
****************************************************************************//**
*
* Gets the shunt voltage from an I2C power monitor.
*
* \param board_type
* Type of the board.
*
* \param mon_id
* ID of the power monitor.
*
* \param ch
* Channel number.
*
* \param voltage_mv
* Pointer to store the voltage in millivolts.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int power_mon_get_shunt_volt(int board_type, int mon_id, uint8_t ch, float *voltage_mv);

/*******************************************************************************
* Function Name: power_mon_get_power_mw
****************************************************************************//**
*
* Gets the power in milliwatts from an I2C power monitor.
*
* \param board_type
* Type of the board.
*
* \param mon_id
* ID of the power monitor.
*
* \param ch
* Channel number.
*
* \param power_mw
* Pointer to store the power in milliwatts.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int power_mon_get_power_mw(int board_type, int mon_id, uint8_t ch, float *power_mw);

/*******************************************************************************
* Function Name: power_mon_print
****************************************************************************//**
*
* Prints information about I2C power monitors.
*
* \param mon_id
* ID of the monitor to print, or -1 for all.
*
* \return
* 0 on success, negative error code on failure.
*******************************************************************************/
int power_mon_print(int mon_id);


/**
 * \brief Samples power from all channels.
 *
 * \param sample_cnt The number of samples to take.
 * \return 0 on success.
 */
int power_sample_all(int32_t sample_cnt);

/**
 * \brief Prints the power samples.
 */
void print_power_sample();

#endif /* __I2C_POWER_MON__ */
