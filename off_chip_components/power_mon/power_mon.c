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

#include <stdint.h>
#include <stdbool.h>
#include "logger.h"
#include "i2c.h"
#include "power_mon.h"
#include "power_mon_ina3221.h"
#include "power_mon_ina220.h"


#define POWER_MON_ASSERT_ID(id,errno)  if (id>=I2C_POWER_MON_DEV_NUM) {return (errno);}
#define TOTAL_POWER_CHANNEL_NUM    6
#define BOARD_TYPE_RDK             2

/**
 * @brief This structure contains I2C Power monitor driver config.
 */
typedef struct {
    power_mon_driver_func_t *func;
    uint8_t ch_max;
    uint8_t i2c_id;
    uint8_t i2c_addr;
    const char *name;
} power_mon_driver_t;

/**
 * @brief This structure contains I2C Power measure channel config.
 */
typedef struct pc_mon_ch_config_t
{
    const char *ch_name;        /**< Name of the channel */
    int   r_sample_mohm;        /**< Sample resistor in mOhm */
    uint8_t i2c_power_mon_id;   /**< I2C power monitor ID */
    uint8_t i2c_power_mon_ch;   /**< I2C power monitor channel */
} pc_mon_ch_config_t;

/*****************************************************************************
* Local Variable
*****************************************************************************/
static const power_mon_driver_t power_mon_driver[I2C_POWER_MON_DEV_NUM] = {
    // [0]:
    {
        .func = &ina220_driver_func,
        .ch_max = INA220_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x40,
        .name = "NA"
    },


    // [1]:
    {
        .func = &ina220_driver_func,
        .ch_max = INA220_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x41,
        .name = "NA"
    },

    // [2]:
    // INA3221 device at address 0x42; maps to internal channel 0 (VCORE)
    // Note: mon_ids 2, 3, 4 all reference the SAME physical INA3221 at 0x42
    // with different internal channels. Only one I2C device; deduped on init/reset.
    {
        .func = &ina3221_driver_func,
        .ch_max = INA3221_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x42,
        .name = "NA"
    },


    // [3]:
    // INA3221 device at address 0x42; maps to internal channel 1 (VDDM_1V2)
    // Shares physical device with mon_id 2 and 4 (same I2C address 0x42).
    {
        .func = &ina3221_driver_func,
        .ch_max = INA3221_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x42,
        .name = "NA"
    },


    // [4]:
    // INA3221 device at address 0x42; maps to internal channel 2 (VDDM_2V5)
    // Shares physical device with mon_id 2 and 3 (same I2C address 0x42).
    {
        .func = &ina3221_driver_func,
        .ch_max = INA3221_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x42,
        .name = "NA"
    },


    // [5]:
    {
        .func = &ina220_driver_func,
        .ch_max = INA220_CH_MAX,
        .i2c_id = 0,
        .i2c_addr = 0x45,
        .name = "NA"
    },
};

static bool power_mon_initialized[I2C_POWER_MON_DEV_NUM] = {false};
static int power_mon_cal_mohm[I2C_POWER_MON_DEV_NUM] = {0};
static float power_sample_mw[TOTAL_POWER_CHANNEL_NUM]    = {0};
static float power_sample_bus_mv[TOTAL_POWER_CHANNEL_NUM]   = {0};
static float power_sample_shunt_mv[TOTAL_POWER_CHANNEL_NUM] = {0};
static float power_sample_cur_ma[TOTAL_POWER_CHANNEL_NUM]   = {0};

static char name_row[512]  = {0};
static char value_row[512] = {0};

static int power_mon_ensure_initialized(int mon_id)
{
    int ret;
    const power_mon_driver_t *driver;

    if ((mon_id < 0) || (mon_id >= I2C_POWER_MON_DEV_NUM)) {
        return POWER_MON_ERR_INVALID_ID;
    }

    POWER_MON_ASSERT_ID(mon_id, POWER_MON_ERR_INVALID_ID);
    if (power_mon_initialized[mon_id]) {
        return 0;
    }

    driver = &power_mon_driver[mon_id];
    ret = driver->func->init(driver->i2c_id, driver->i2c_addr);
    if (ret != 0) {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to initialize monitor (I2C%d, addr=0x%02X) ret %d\n",
                 __func__, driver->i2c_id, driver->i2c_addr, ret);
        return ret;
    }

    power_mon_initialized[mon_id] = true;
    return 0;
}

/**
 * \brief Print information of a single I2C Power Monitor.
 *
 * \param mon_id Input, ID of the Monitor to print.
 * \return int Output, status of the operation, 0 on success, negative error code on failure.
 */
static int power_mon_print_single(int mon_id)
{
    int ret = 0;

    const power_mon_driver_t *driver = &power_mon_driver[mon_id];

    LOG_INFO(LOG_MOD_GENERIC, "---- I2C Power Monitor %d (%s) ----\n", mon_id, driver->name);
    LOG_INFO(LOG_MOD_GENERIC, "  I2C ID: %d\n", driver->i2c_id);
    LOG_INFO(LOG_MOD_GENERIC, "  I2C Address: 0x%02X\n", driver->i2c_addr);
    LOG_INFO(LOG_MOD_GENERIC, "  Channel Num: %d\n", driver->ch_max);
    LOG_INFO(LOG_MOD_GENERIC, "  Status: ");

    ret = i2c_master_init(driver->i2c_id, 100, 1);
    if (ret == 0)
    {
        /* Probe the device by attempting a driver init (actual I2C register access) */
        ret = driver->func->init(driver->i2c_id, driver->i2c_addr);
        if (ret == 0)
        {
            LOG_INFO(LOG_MOD_GENERIC, "Online\n");
        }
        else
        {
            LOG_INFO(LOG_MOD_GENERIC, "Offline (probe failed, ret=%d)\n", ret);
            ret = -1;
        }
    }
    else
    {
        LOG_INFO(LOG_MOD_GENERIC, "Offline (I2C init failed, ret=%d)\n", ret);
        ret = -1;
    }

    LOG_INFO(LOG_MOD_GENERIC, "------------------------------\n");

    return ret;
}

/*****************************************************************************
* Global Function
*****************************************************************************/

/**
 * \brief Initializes the I2C master for legacy style.
 *
 * \param i2c_id The I2C instance ID.
 * \param speed_khz The speed in kHz (unused).
 * \param unused Unused parameter.
 * \return 0 on success, negative error code on failure.
 */
int i2c_master_init(uint8_t i2c_id, uint32_t speed_khz, int unused)
{
    i2c_status_en st;

    (void)speed_khz; /* Legacy wrapper keeps fixed FAST speed */
    (void)unused;    /* Reserved for legacy API compatibility */

    st = i2c_init((i2c_instance_en)i2c_id);
    if (st != I2C_OK) return -st;

    i2c_controller_config_t cfg = {
        .ten_bit_addr = false,
        .speed = I2C_SPEED_FAST,
        .enable_bus_clear = true,
        .clear_stuck_sda = true,
        .scl_stuck_timeout_ms = 0,
        .sda_stuck_timeout_ms = 0,
    };

    st = i2c_controller_set_config((i2c_instance_en)i2c_id, &cfg);
    if (st != I2C_OK) return -st;
    return 0;
}

/**
 * \brief Performs an I2C transfer for legacy style.
 *
 * \param i2c_id The I2C instance ID.
 * \param i2c_addr The I2C address.
 * \param wbuf Write buffer.
 * \param wlen Write length.
 * \param rbuf Read buffer.
 * \param rlen Read length.
 * \param timeout_us Timeout in microseconds.
 * \return 0 on success, negative error code on failure.
 */
 int i2c_master_xfer(uint8_t i2c_id,
                           uint8_t i2c_addr,
                           uintptr_t wbuf, uint32_t wlen,
                           uintptr_t rbuf, uint32_t rlen,
                           uint32_t timeout_us)
{
    i2c_instance_en id = (i2c_instance_en)i2c_id;
    i2c_status_en st;

    /* Set target address while disabled */
    (void)i2c_disable(id);
    st = i2c_controller_set_target_address(id, i2c_addr);
    if (st != I2C_OK) return -st;
    st = i2c_enable(id);
    if (st != I2C_OK) return -st;

    /*
     * i2c_blocking_config_t.timeout uses coarse driver ticks (~10 us each).
     * Map caller timeout_us to ticks using ceil(timeout_us / 10).
     * A timeout_us of 0 keeps legacy behavior via a conservative default.
     */
    uint32_t tmo = (timeout_us == 0u) ? 1000u : ((timeout_us + 9u) / 10u);

    if (wlen > 0) {
        i2c_blocking_config_t wcfg = {
            .buf = (uint8_t *)wbuf,
            .size = wlen,
            .timeout = tmo,
            .send_stop = true,
        };
        st = i2c_controller_write_blocking(id, &wcfg);
        if (st != I2C_OK) return -st;
    }

    if (rlen > 0) {
        i2c_blocking_config_t rcfg = {
            .buf = (uint8_t *)rbuf,
            .size = rlen,
            .timeout = tmo,
            .send_stop = true,
        };
        st = i2c_controller_read_blocking(id, &rcfg);
        if (st != I2C_OK) return -st;
    }

    return 0;
}

/**
 * \brief Resets an I2C power monitor.
 *
 * \param mon_id The monitor ID.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_reset(int mon_id)
{
    int ret = 0;
    const power_mon_driver_t *driver;

    /* Assertion - ID validity */
    POWER_MON_ASSERT_ID(mon_id, POWER_MON_ERR_INVALID_ID);
    driver = &power_mon_driver[mon_id];
    power_mon_initialized[mon_id] = false;
    power_mon_cal_mohm[mon_id] = 0;

    /* (Optional) Reset and re-initialize I2C master every time to avoid stale state */
    // i2c_reset(driver->i2c_id);

    if (!i2c_master_init(driver->i2c_id, 100, 1))
    {
        ret = driver->func->init(driver->i2c_id, driver->i2c_addr);
        if (ret == 0) {
            power_mon_initialized[mon_id] = true;
        } else {
            LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to reinitialize monitor %d (I2C%d, addr=0x%02X) after I2C reset, ret=%d\n",
                     __func__, mon_id, driver->i2c_id, driver->i2c_addr, ret);
        }
    }
    else
    {
       LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to initialize I2C%d master during reset of monitor %d\n", __func__, driver->i2c_id, mon_id);
        return POWER_MON_ERR_INVALID_CHANNEL;
    }

    return ret;
}

/**
 * \brief Gets the bus voltage from an I2C power monitor.
 *
 * \param board_type The board type.
 * \param mon_id The monitor ID.
 * \param ch The channel.
 * \param voltage_mv Pointer to store the voltage in mV.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_get_bus_volt(int board_type, int mon_id, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
    const power_mon_driver_t *driver=NULL;

    (void)board_type; /* Reserved for future board-specific handling */

    POWER_MON_ASSERT_ID(mon_id, POWER_MON_ERR_INVALID_ID);
    driver = &power_mon_driver[mon_id];
    /* Assertion - channel validity */
    if (ch >= driver->ch_max)
    {
       LOG_INFO(LOG_MOD_GENERIC, "[%s] Invalid channel %d for monitor%d\n", __func__, ch, mon_id);
        return POWER_MON_ERR_INVALID_CHANNEL;
    }

    ret = driver->func->init(driver->i2c_id, driver->i2c_addr);
    ret = driver->func->get_bus_volt(driver->i2c_id, driver->i2c_addr, ch, voltage_mv);
    if(ret != 0)
    {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to get bus voltage ret %d\n", __func__, ret);
        return ret;
    }
    return 0;
}

/**
 * \brief Gets the shunt voltage from an I2C power monitor.
 *
 * \param board_type The board type.
 * \param mon_id The monitor ID.
 * \param ch The channel.
 * \param voltage_mv Pointer to store the voltage in mV.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_get_shunt_volt(int board_type, int mon_id, uint8_t ch, float *voltage_mv)
{
    int ret = 0;
    const power_mon_driver_t *driver=NULL;

    (void)board_type; /* Reserved for future board-specific handling */

    POWER_MON_ASSERT_ID(mon_id, POWER_MON_ERR_INVALID_ID);
    driver = &power_mon_driver[mon_id];

    /* Assertion - channel validity */
    if (ch >= driver->ch_max)
    {
       LOG_INFO(LOG_MOD_GENERIC, "[%s] Invalid channel %d for monitor%d\n", __func__, ch, mon_id);
        return POWER_MON_ERR_INVALID_CHANNEL;
    }

    ret = driver->func->init(driver->i2c_id, driver->i2c_addr);
    ret = driver->func->get_shunt_volt(driver->i2c_id, driver->i2c_addr, ch, voltage_mv);
    if(ret != 0)
    {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to get shunt voltage ret %d\n", __func__, ret);
        return ret;
    }
    return 0;
}

/**
 * \brief Gets the power in mW from an I2C power monitor.
 *
 * \param board_type The board type.
 * \param mon_id The monitor ID.
 * \param ch The channel.
 * \param power_mw Pointer to store the power in mW.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_get_power_mw(int board_type, int mon_id, uint8_t ch, float *power_mw)
{
    int ret = 0;
    const power_mon_driver_t *driver=NULL;

    (void)board_type; /* Reserved for future board-specific handling */

    POWER_MON_ASSERT_ID(mon_id, POWER_MON_ERR_INVALID_ID);
    driver = &power_mon_driver[mon_id];

    if (ch >= driver->ch_max)
    {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Invalid channel %d for monitor%d\n", __func__, ch, mon_id);
        return POWER_MON_ERR_INVALID_CHANNEL;
    }

    ret = power_mon_ensure_initialized(mon_id);
    if (ret != 0) {
        return ret;
    }

    if (driver->func->get_power_mw) {
        ret = driver->func->get_power_mw(driver->i2c_id, driver->i2c_addr, ch, power_mw);
        if(ret != 0) {
            LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to get power mW ret %d\n", __func__, ret);
            return ret;
        }
    } else {
        return POWER_MON_ERR_UNSUPPORTED_OP;
    }

    return ret;
}

/**
 * \brief Initializes an I2C power monitor.
 *
 * \param board_type The board type.
 * \param mon_id The monitor ID.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_init(int board_type, int mon_id)
{
    (void)board_type;
    return power_mon_ensure_initialized(mon_id);
}

/**
 * \brief Prints information about I2C power monitors.
 *
 * \param mon_id The monitor ID to print, or -1 for all.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_print(int mon_id)
{
    int ret = 0;
    int single_ret;

    if (mon_id >= 0 && mon_id < I2C_POWER_MON_DEV_NUM) {
        ret = power_mon_print_single(mon_id);
    }
    else if (mon_id == -1) {
        // Print all monitors
        int i;
        for (i = 0; i < I2C_POWER_MON_DEV_NUM; i++) {
            single_ret = power_mon_print_single(i);
            if (ret == 0 && single_ret != 0) {
                ret = single_ret;
            }
        }
    } else {
       LOG_INFO(LOG_MOD_GENERIC, "[%s] Invalid monitor ID %d\n", __func__, mon_id);
        ret = -1;
    }

    return ret;
}

static const pc_mon_ch_config_t ch_config[TOTAL_POWER_CHANNEL_NUM] =
{
    /*
     * Channel-to-monitor mapping for SL2610 RDK DDR4 board.
     * Hardware topology:
     *  - mon_id 0,1,5: SGM832A (INA220) at 0x40, 0x41, 0x45 (1 channel each)
     *  - mon_id 2,3,4: INA3221 at 0x42 (1 physical device, 3 channels)
     *    INA3221 channels: [0]=VCORE, [1]=VDDM_1V2, [2]=VDDM_2V5
     * Note: Logical mon_ids 2-4 map to same physical I2C device; init/reset deduped.
     */

    // [0]: PWR_3V3
    {
        .ch_name = "PWR_3V3",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 0,
        .i2c_power_mon_ch = 0,
    },

    // [1]: PWR_1V8
    {
        .ch_name = "PWR_1V8",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 1,
        .i2c_power_mon_ch = 0,
    },

    // [2]: SOC_VCORE (INA3221 ch0)
    {
        .ch_name = "VCORE_SOC",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 2,
        .i2c_power_mon_ch = 0,
    },

    // [3]: PWR_VDDM_1V2 (INA3221 ch1)
    {
        .ch_name = "VDDM_1V2",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 3,
        .i2c_power_mon_ch = 1,
    },

    // [4]: PWR_VDDM_2V5 (INA3221 ch2)
    {
        .ch_name = "VDDM_2V5",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 4,
        .i2c_power_mon_ch = 2,
    },

    // [5]: VCORE_SM
    {
        .ch_name = "VCORE_SM",
        .r_sample_mohm = 10,
        .i2c_power_mon_id = 5,
        .i2c_power_mon_ch = 0,
    },

};


/**
 * \brief Gets a power sample from a specific channel.
 *
 * \param board_type The board type.
 * \param ch_num The channel number.
 * \param p_v_shunt_mv Pointer to store shunt voltage in mV.
 * \param p_v_bus_mv Pointer to store bus voltage in mV.
 * \param p_current_ma Pointer to store current in mA.
 * \param p_power_mw Pointer to store power in mW.
 * \return 0 on success, negative error code on failure.
 */
int power_mon_get_sample(int board_type, int ch_num, float* p_v_shunt_mv, float* p_v_bus_mv, float* p_current_ma, float* p_power_mw)
{
    int ret = 0;
    int mon_id;
    uint8_t mon_ch;
    const power_mon_driver_t *driver = NULL;
    float v_shunt_mv =0;
    float v_bus_mv =0;
    float load_v_mv =0;
    float current_ma =0;
    float power_reg_mw = 0;
    float out_power_mw = 0;

    (void)board_type; /* Reserved for future board-specific handling */

    if (ch_num < 0 || ch_num >= TOTAL_POWER_CHANNEL_NUM) {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Invalid channel number %d\n", __func__, ch_num);
        return POWER_MON_ERR_INVALID_INPUT;
    }

    mon_id = ch_config[ch_num].i2c_power_mon_id;
    mon_ch = ch_config[ch_num].i2c_power_mon_ch;
    driver = &power_mon_driver[mon_id];

    ret = power_mon_ensure_initialized(mon_id);
    if (ret != 0) {
        return ret;
    }

    if (driver->func->set_shunt_mohm &&
        power_mon_cal_mohm[mon_id] != ch_config[ch_num].r_sample_mohm) {
        ret = driver->func->set_shunt_mohm(driver->i2c_id,
                                           driver->i2c_addr,
                                           mon_ch,
                                           ch_config[ch_num].r_sample_mohm);
        if (ret != 0) {
            LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to set shunt calibration mon=%d ch=%d r=%d ret=%d\n",
                     __func__, mon_id, mon_ch, ch_config[ch_num].r_sample_mohm, ret);
            return ret;
        }
        power_mon_cal_mohm[mon_id] = ch_config[ch_num].r_sample_mohm;
    }

    /* Read sensor */
    ret = power_mon_get_bus_volt(board_type, mon_id, mon_ch, &v_bus_mv);
    if (ret != 0) {
        return ret;
    }
    ret = power_mon_get_shunt_volt(board_type, mon_id, mon_ch, &v_shunt_mv);
    if (ret != 0) {
        return ret;
    }

    /**
     * @brief Bus current calculation
     * I = V_SENSE / R_SAMPLE
     */
    current_ma = 1000.0f * v_shunt_mv / ch_config[ch_num].r_sample_mohm;

    if (p_power_mw) {
        /**
         * @brief Bus power calculation
         * P = V_BUS * I
         */
        /*
         * Use sensor-reported bus voltage directly. Do not subtract shunt voltage
         * unless the board/sensor convention is explicitly verified to require it.
         */
        load_v_mv = v_bus_mv;
        if (load_v_mv < 0.0f) {
            load_v_mv = 0.0f;
        }

        out_power_mw = load_v_mv * current_ma / 1000.0f;

        power_reg_mw = out_power_mw;
        if ((power_mon_get_power_mw(board_type, mon_id, mon_ch, &power_reg_mw) == 0) &&
            (power_reg_mw > 0.0f)) {
            out_power_mw = power_reg_mw;
        }
    }

    /* Commit outputs only after all mandatory reads succeed. */
    if (p_v_shunt_mv) {
        *p_v_shunt_mv = v_shunt_mv;
    }

    if (p_v_bus_mv) {
        *p_v_bus_mv = v_bus_mv;
    }

    if (p_current_ma) {
        *p_current_ma = current_ma;
    }

    if (p_power_mw) {
        *p_power_mw = out_power_mw;
    }

    return ret;
}

/**
 * \brief Initializes all power monitors.
 *
 * \return 0 on success, negative error code on failure.
 */
int init_power_mon(void)
{
    int ret = 0;
    int single_ret;
    int i, j;
    float v_shunt_mv=0, v_bus_mv=0, current_ma=0, power_mw=0;

    int initialized[I2C_POWER_MON_DEV_NUM] = {0};
    for (i = 0; i < TOTAL_POWER_CHANNEL_NUM; i++) {
        uint8_t mon_id = ch_config[i].i2c_power_mon_id;
        if (!initialized[mon_id]) {
            single_ret = power_mon_init(BOARD_TYPE_RDK, mon_id);
            if (ret == 0 && single_ret != 0) {
                ret = single_ret;
            }
            initialized[mon_id] = 1;
        }
    }

    /* Discard a few early samples to avoid first-conversion bias after init/reset. */
    for (j = 0; j < TOTAL_POWER_CHANNEL_NUM; j++) {
        int k;
        bool first_physical = true;
        uint8_t mon_id_j = ch_config[j].i2c_power_mon_id;

        for (k = 0; k < j; k++) {
            uint8_t mon_id_k = ch_config[k].i2c_power_mon_id;
            if ((power_mon_driver[mon_id_k].i2c_id == power_mon_driver[mon_id_j].i2c_id) &&
                (power_mon_driver[mon_id_k].i2c_addr == power_mon_driver[mon_id_j].i2c_addr)) {
                first_physical = false;
                break;
            }
        }

        if (!first_physical) {
            continue;
        }

        (void)power_mon_get_sample(BOARD_TYPE_RDK, j, &v_shunt_mv, &v_bus_mv, &current_ma, &power_mw);
    }

    return ret;
}

/**
 * \brief Resets all power monitors.
 *
 * \return 0 on success.
 */
int power_reset_all(void)
{
    int ret = 0;
    int first_err = 0;
    int fail_cnt = 0;
    int j;

    int reset[I2C_POWER_MON_DEV_NUM] = {0};
    for (j = 0; j < TOTAL_POWER_CHANNEL_NUM; j++) {
        uint8_t mon_id = ch_config[j].i2c_power_mon_id;
        if (!reset[mon_id]) {
            ret = power_mon_reset(mon_id);
            if (ret != 0) {
                if (first_err == 0) {
                    first_err = ret;
                }
                fail_cnt++;
                LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to reset monitor %d, ret=%d\n", __func__, mon_id, ret);
            }
            reset[mon_id] = 1;
        }
    }

	if (fail_cnt > 0) {
	    LOG_INFO(LOG_MOD_GENERIC, "[%s] %d monitor reset(s) failed\n", __func__, fail_cnt);
	}
	return first_err;
}

/**
 * \brief Samples power from all channels.
 *
 * \param sample_cnt The number of samples to take.
 * \return 0 on success.
 */
int power_sample_all(int32_t sample_cnt)
{
    int ret = 0;
    int last_err = 0;
    int i, j;
	int valid_cnt;
	float v_shunt_mv=0, v_bus_mv=0, current_ma=0, power_mw=0;

    /* Ensure monitors are initialized and warmup is done before sampling */
    ret = init_power_mon();
    if (ret != 0) {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] Failed to initialize power monitors, ret=%d\n", __func__, ret);
        return ret;
    }

    if (sample_cnt <= 0) {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] invalid sample_cnt=%d\n", __func__, sample_cnt);
        return POWER_MON_ERR_INVALID_INPUT;
    }

    for (j = 0; j < TOTAL_POWER_CHANNEL_NUM; j++) {
        power_sample_mw[j]    = 0;
        power_sample_bus_mv[j]   = 0;
        power_sample_shunt_mv[j] = 0;
        power_sample_cur_ma[j]   = 0;
        valid_cnt = 0;
        int fail_cnt = 0;

        for (i = 0; i < sample_cnt; i++) {
            vTaskDelay(pdMS_TO_TICKS(1));
            ret = power_mon_get_sample(BOARD_TYPE_RDK, j, &v_shunt_mv, &v_bus_mv, &current_ma, &power_mw);
            if (ret != 0) {
                fail_cnt++;
                last_err = ret;
                continue;
            }

            power_sample_mw[j]       += power_mw;
            power_sample_bus_mv[j]   += v_bus_mv;
            power_sample_shunt_mv[j] += v_shunt_mv;
            power_sample_cur_ma[j]   += current_ma;
            valid_cnt++;
        }

        if (valid_cnt > 0) {
            /* average over valid samples only */
            power_sample_mw[j]       /= valid_cnt;
            power_sample_bus_mv[j]   /= valid_cnt;
            power_sample_shunt_mv[j] /= valid_cnt;
            power_sample_cur_ma[j]   /= valid_cnt;
        } else {
            power_sample_mw[j]       = 0;
            power_sample_bus_mv[j]   = 0;
            power_sample_shunt_mv[j] = 0;
            power_sample_cur_ma[j]   = 0;
            if (last_err == 0) {
                last_err = -1;
            }
        }

        if (fail_cnt > 0 || valid_cnt < sample_cnt) {
            LOG_INFO(LOG_MOD_GENERIC, "[%s] Channel %d: %d valid, %d failed (total %d samples)\n",
                     __func__, j, valid_cnt, fail_cnt, sample_cnt);
        }
    }
	return last_err;
}

/**
 * \brief Prints the power samples.
 */
void print_power_sample()
{
    int i;
    int written;
    size_t name_off = 0;
    size_t value_off = 0;
    float SUM_POWER = 0;

    name_row[0] = '\0';
    value_row[0] = '\0';
    for (i = 0; i < TOTAL_POWER_CHANNEL_NUM; i++) {
        SUM_POWER += power_sample_mw[i];

        if (name_off < sizeof(name_row)) {
            written = snprintf(name_row + name_off, sizeof(name_row) - name_off, "%12s\t", ch_config[i].ch_name);
            if (written > 0) {
                name_off += (size_t)written;
                if (name_off >= sizeof(name_row)) {
                    name_off = sizeof(name_row) - 1;
                }
            }
        }

        if (value_off < sizeof(value_row)) {
            written = snprintf(value_row + value_off, sizeof(value_row) - value_off, "     %3.2f\t", power_sample_mw[i]);
            if (written > 0) {
                value_off += (size_t)written;
                if (value_off >= sizeof(value_row)) {
                    value_off = sizeof(value_row) - 1;
                }
            }
        }
    }

    if (name_off < sizeof(name_row)) {
        written = snprintf(name_row + name_off, sizeof(name_row) - name_off, "Total Power\n");
        if (written > 0) {
            name_off += (size_t)written;
            if (name_off >= sizeof(name_row)) {
                name_off = sizeof(name_row) - 1;
            }
        }
    }

    if (value_off < sizeof(value_row)) {
        written = snprintf(value_row + value_off, sizeof(value_row) - value_off, "   %4.2f(mW)\n", SUM_POWER);
        if (written > 0) {
            value_off += (size_t)written;
            if (value_off >= sizeof(value_row)) {
                value_off = sizeof(value_row) - 1;
            }
        }
    }

    LOG_INFO(LOG_MOD_GENERIC, "%s", name_row);
    LOG_INFO(LOG_MOD_GENERIC, "%s", value_row);

}
