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
 * @file	dhl_lib.c
 *
 * @brief	This file implements the DHL DDR Memory initialization
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stddef.h>
#include "syna_device.h"
#include "dhl_lib.h"
#include "dhl.h"
#include "klamath_memmap.h"
#include "logger.h"
#include "ddr_params.h"
#include "board.h"

/**
 * @brief DDR setting size
 */
extern uint32_t __ddr_settings_saved__;

/**
 * @brief DDR parameter structure
 */
struct ddr_param {
    int8_t type;
    const uint8_t *param_table;
    uint32_t param_table_size;
};

/**
 * @brief Array of DDR parameters for different DDR types
 */
static struct ddr_param ddr_params[] = {
#if CONFIG_DDR_TYPE == 0
    {DIAG_DHL_DDR_TYPE_DDR3, init_ddr3_2x8_pek_1866_bin, init_ddr3_2x8_pek_1866_bin_len},
#else
    {DIAG_DHL_DDR_TYPE_DDR3, NULL, 0},
#endif
#if CONFIG_DDR_TYPE == 1
    {DIAG_DHL_DDR_TYPE_DDR4, init_ddr4_2x8_pek_3200_bin, init_ddr4_2x8_pek_3200_bin_len},
#else
    {DIAG_DHL_DDR_TYPE_DDR4, NULL, 0},
#endif
#if CONFIG_DDR_TYPE == 2
    {DIAG_DHL_DDR_TYPE_LPDDR4, init_lpddr4_pek_3200_bin, init_lpddr4_pek_3200_bin_len}
#else
    {DIAG_DHL_DDR_TYPE_LPDDR4, NULL, 0},
#endif
};

/**
 * @brief Put character to console
 *
 * @param c Character to be put
 * @return int Number of characters put
 */
static void ddr_putc(char c)
{
    LOG_INFO(LOG_MOD_SYSTEM, "%c", c);
}

/**
 * @brief Initialize DDR memory
 *
 * @param config Pointer to DDR configuration structure
 * @return int32_t ddr_status_t on success, -1 on failure
 */
ddr_status_t sys_ddr_init(const ddr_config_t *config)
{
    int ret;
    unsigned int done_status, error_status;

#if CONFIG_DDR_TYPE == 1
    if (CONFIG_DDR_TYPE_DDR4 == 1 && config->type == DIAG_DHL_DDR_TYPE_DDR4)
    {
        ddr_hw_param_t ddr_hw_param = { .type = DDR_TYPE_DDR4, .sub_type = DDR_SUB_TYPE_NONE, .hw_cfg = DDR_HW_CFG_2X8, .rate_mhz = CONFIG_DDR_RATE, .cfg_str = "2x8" };

#if CONFIG_DDR4_CHIP_2X8
        ddr_hw_param.hw_cfg = DDR_HW_CFG_2X8;
        ddr_hw_param.cfg_str = "2x8";
#elif CONFIG_DDR4_CHIP_1X8
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X8;
        ddr_hw_param.cfg_str = "1x8";
#elif CONFIG_DDR4_CHIP_1X16
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.cfg_str = "1x16";
#elif CONFIG_DDR4_CHIP_1X16_C81
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.sub_type = DDR_SUB_TYPE_C81;
        ddr_hw_param.cfg_str = "1x16 C81";
#elif CONFIG_DDR4_CHIP_1X16_C82
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.sub_type = DDR_SUB_TYPE_C82;
        ddr_hw_param.cfg_str = "1x16 C82";
#elif CONFIG_DDR4_CHIP_2X8_C83
        ddr_hw_param.hw_cfg = DDR_HW_CFG_2X8;
        ddr_hw_param.sub_type = DDR_SUB_TYPE_C83;
        ddr_hw_param.cfg_str = "2x8 C83";
#else
        /* Dynamically determine DDR4 config from SW straps (bits[3:1])*/
        sys_ddr_read_cfg_sw_strap(read_sw_strap(), &ddr_hw_param);
#endif
        if (!config->warm_boot) {
            LOG_INFO(LOG_MOD_SYSTEM, "SW_STRAP:0x%02X\n", read_sw_strap());
            LOG_INFO(LOG_MOD_SYSTEM, "Init %s %s @ %d\n", config->type ? (config->type == DIAG_DHL_DDR_TYPE_DDR4 ? "DDR4" : "LPDDR4") : "DDR3",
                                                    ddr_hw_param.cfg_str, ddr_hw_param.rate_mhz);
        }

        ddr_params[ddr_hw_param.type].type = ddr_hw_param.type;
        switch (ddr_hw_param.hw_cfg) {
            case DDR_HW_CFG_2X8:
                if(ddr_hw_param.type == DDR_TYPE_DDR4) {
                    if (ddr_hw_param.sub_type == DDR_SUB_TYPE_C83) {
                        ddr_params[ddr_hw_param.type].param_table = init_ddr4_2x8_c83_3200_bin;
                        ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_2x8_c83_3200_bin_len;
                    } else {
                        if (ddr_hw_param.rate_mhz == 3200) {
                            ddr_params[ddr_hw_param.type].param_table = init_ddr4_2x8_pek_3200_bin;
                            ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_2x8_pek_3200_bin_len;
                        } else if (ddr_hw_param.rate_mhz == 1600) {
                            ddr_params[ddr_hw_param.type].param_table = init_ddr4_2x8_pek_1600_bin;
                            ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_2x8_pek_1600_bin_len;
                        } else {
                            LOG_ERROR(LOG_MOD_SYSTEM, "Unsupported DDR rate: %d\n", ddr_hw_param.rate_mhz);
                            return DDR_INIT_ERROR_PARAM;
                        }
                    }
                } else {
                    LOG_ERROR(LOG_MOD_SYSTEM, "Unsupported DDR type: %d\n", ddr_hw_param.type);
                    return DDR_INIT_ERROR_PARAM;
                }
                break;
            case DDR_HW_CFG_1X8:
                ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x8_b0_pek_3200_bin;
                ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x8_b0_pek_3200_bin_len;
                break;
            case DDR_HW_CFG_1X16:
                if (ddr_hw_param.sub_type == DDR_SUB_TYPE_C81) {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_c81_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_c81_3200_bin_len;
                } else if (ddr_hw_param.sub_type == DDR_SUB_TYPE_C82) {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_c82_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_c82_3200_bin_len;
                } else {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_pek_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_pek_3200_bin_len;
                }
                break;
            default:
                LOG_ERROR(LOG_MOD_SYSTEM, "Invalid DDR config from strap: %d\n", ddr_hw_param.hw_cfg);
                return DDR_INIT_ERROR_PARAM;
        }
    }
#else
    LOG_INFO(LOG_MOD_SYSTEM, "Init %s @ %d\n", (config->type == DIAG_DHL_DDR_TYPE_LPDDR4) ? "LPDDR4" : "DDR3", CONFIG_DDR_RATE);
#endif

    if (ddr_params[config->type].param_table == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "No valid params for DDR type %d\n", config->type);
        return DDR_INIT_ERROR_UNSUPPORTED;
    }

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_set_putc_func failed rc %d\n", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

#if CONFIG_BL_LOGGER_ENABLED
    void dbg_msg_loglevel(uint32_t log_level, const char *msg, ...);
    ret = dhl_set_dbg_printf_func(dbg_msg_loglevel);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_set_dbg_printf_func failed rc %d\n", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }
#endif

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_set_reg_bases failed rc %d\n", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_init(config->type,
                    (void *)ddr_params[config->type].param_table, ddr_params[config->type].param_table_size,
                    (config->warm_boot ? 1 : 0), (void *)&__ddr_settings_saved__, 1024, 0);
    if (ret != 0) {
        dhl_ddr_get_status(&done_status, &error_status);
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_init ret:%d, done_status:0x%x, error_status:0x%x\n", ret, done_status, error_status);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}

ddr_status_t sys_ddr_suspend(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_set_putc_func failed rc %d\n", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_set_reg_bases failed rc %d\n", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sr_enter(1);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_sr_enter failed rc %d\n", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}

ddr_status_t sys_ddr_power_down(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_set_putc_func failed rc %d\n", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_set_reg_bases failed rc %d\n", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sdram_power_down_prepare();
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_sdram_power_down_prepare failed rc %d\n", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}


ddr_status_t sys_ddr_power_up(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_set_putc_func failed rc %d\n", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_set_reg_bases failed rc %d\n", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sdram_power_up_reinit();
    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "dhl_ddr_sdram_power_up_reinit failed rc %d\n", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}
