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
 * \file    emmchc.c
 * \brief   eMMC driver implementation
 * \details Provides low-level routines for eMMC host controller
 *
 */

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "emmc.h"
#include "logger.h"
#include "sdhc.h"
#include "emmchc.h"

/** @brief Debug flag to enable/disable eMMC debug logging */
#define DEBUG_ASIC 0
#define EMMC_DEBUG 0

#if !EMMC_DEBUG
#undef LOG_INFO
#undef LOG_ERROR
#define LOG_INFO(x, ...) ((void)0)
#define LOG_ERROR(x, ...) ((void)0)
#endif


/** @brief ADMA descriptor pointer for transmit operations */
volatile sdio_adma_desc_ptr p_adma_emmc_tx;
/** @brief ADMA descriptor pointer for receive operations */
volatile sdio_adma_desc_ptr p_adma_emmc_rx;

/** @brief ADMA3 integrated descriptor pointer for eMMC operations */
volatile sdio_adma3_integrated_desc_ptr p_adma_3_emmc_integrated_descp;
/** @brief ADMA3 descriptor pair pointer for data command operations */
volatile sdio_adma3_desc_pair_ptr p_adma_3_emmc_datacmd_descp_pair;
/** @brief ADMA3 descriptor pair pointer for setup command operations */
volatile sdio_adma3_desc_pair_ptr p_adma_3_emmc_setupcmd_descp_pair;

/** @brief eMMC context structure for MMC4 operations */
static mm4_sdmmc_context_t emmccontext;
/** @brief eMMC properties structure */
static sdmmc_properties_t emmc_prop; /* for emmc */
/** @brief Pointer to eMMC controller structure */
static p_mm4_sdmmc_t p_emmcctrl;
/** @brief Cached HS400 TX delay value for 200 MHz operation */
static unsigned int g_emmc_hs400_dc_200m;

/** @brief DMA boundary sizes array for host controller configuration */
unsigned int EMMC_HOST_DMA_BOUNDARY[] = {
        /* BYTES_4K     */ 0x1000,
        /* BYTES_8K     */ 0x2000,
        /* BYTES_16K    */ 0x4000,
        /* BYTES_32K    */ 0x8000,
        /* BYTES_64K    */ 0x10000,
        /* BYTES_128K   */ 0x20000,
        /* BYTES_256K   */ 0x40000,
        /* BYTES_512K   */ 0x80000};

/* command descriptor definition */
/** @brief Command descriptor for eMMC data transfer operations */
mm4_cmd_xfrmd _emmcdata_cmd = {
        /* dma_en       */ FALSE,
        /* blkcbten     */ TRUE,
        /* autocmd12        */ MM4_AUTO_CMD_12,
        /* dxfrdir      */ MM4_HOST_TO_CARD_DATA,
        /* ms_blksel        */ MM4_SINGLE_BLOCK_TRAN,
        /* chk_resp_type    */ MM4_RESP_CHK_R1,
        /* chk_resp_en      */ MM4_RESP_CHK_DIS,
        /* chk_resp_int_en  */ MM4_RESP_CHK_INT_DIS,
        /* reserved2        */ 0x0,
        /* res_type     */ MM4_48_RES,
        /* reserved3        */ 0x0,
        /* crcchken     */ TRUE,
        /* idxchken     */ TRUE,
        /* dpsel        */ MM4_CMD_DATA,
        /* cmd_type     */ MM4_CMD_TYPE_NORMAL,
        /* cmd_idx      */ EMMC_CMD18,
        /* reserved4        */ 0x0};

/** @brief Command descriptor for eMMC setup operations */
mm4_cmd_xfrmd _emmcsetup_cmd = {
        /* dma_en       */ FALSE,
        /* blkcbten     */ FALSE,
        /* autocmd12        */ MM4_AUTO_CMD_DIS,
        /* dxfrdir      */ MM4_HOST_TO_CARD_DATA,
        /* ms_blksel        */ MM4_SINGLE_BLOCK_TRAN,
        /* chk_resp_type    */ MM4_RESP_CHK_R1,
        /* chk_resp_en      */ MM4_RESP_CHK_DIS,
        /* chk_resp_int_en  */ MM4_RESP_CHK_INT_DIS,
        /* reserved2        */ 0x0,
        /* res_type     */ MM4_48_RES,
        /* reserved3        */ 0x0,
        /* crcchken     */ TRUE,
        /* idxchken     */ TRUE,
        /* dpsel        */ MM4_CMD_NODATA,
        /* cmd_type     */ MM4_CMD_TYPE_NORMAL,
        /* cmd_idx      */ EMMC_CMD13,
        /* reserved4        */ 0x0};

/** @brief Command descriptor structure for data operations */
cmd_descriptor emmcdata_cmd = {
        /*argument      */ 0x1,
        /*sdma_addr     */ 0x0,
        /*sdma_buf_bdry */ MM4_512_HOST_DMA_BDRY,
        /*block_size    */ HARD512BLOCKLENGTH,
        /*block_cnt     */ 0x1,
        /*access_mode   */ 0,
        /*xfrcmd_struct;*/ NULL};

/** @brief Command descriptor structure for setup operations */
cmd_descriptor emmcsetup_cmd = {
        /*argument      */ 0x1,
        /*sdma_addr     */ 0x0,
        /*sdma_buf_bdry */ 0x0,
        /*block_size    */ 0x0,
        /*block_cnt     */ 0x0,
        /*access_mode   */ 0,
        /*xfrcmd_struct;*/ NULL};

/** @brief Command descriptor for eMMC global config */
sd_emmc_config g_emmc_config = {
    0, 0, SD_DMA_MODE_SDMA, 1,
    1, 0, 0, EMMC_DEVICEBW_SDR8B,
    0, 0, 0, 0,   /*device_sector_count, manufactureid, serialnum, wp_info*/
    0, 0, 0, 0, /*tx_delay_sweep_flag, adma_rd_flag, adma_wr_flag, randomtest_mode*/
    0, 0, 1, 1, /*errinfo , skip_init_flag, mi_mode, mi_skip_cmp*/
    0, 0, 0, 0x80000, 1,/*mi_rd_buff, mi_wr_buff, mi_test_size, mi_test_loop*/
    0, 0, 0, 0
};

/** @brief Array of speed mode names for logging */
char *emmc_speed_mode[5] = {"legacy", "HSSDR", "HSDDR", "HS200", "HS400"};

/* 1v8 PHY config, default */
/** @brief 1.8V PHY pad general configuration */
const p_hy_pad_general pad_general_1v8 = {
        0x300, 16, 20, 0xF, PAD_SP_8, PAD_SN_8};

/** @brief 1.8V PHY RXSEL configuration for CMD, DAT, CLK, STB, RST signals */
const p_hy_rxsel pad_rxsel_1v8[5] = {
        /*CMD*/ {0x304, 0, 0x7, SCHMITT1P8},
        /*DAT*/ {0x304, 16, 0x7, SCHMITT1P8},
        /*CLK*/ {0x308, 0, 0x7, RXSELOFF},
        /*STB*/ {0x308, 16, 0x7, SCHMITT1P8},
        /*RST*/ {0x30C, 0, 0x7, SCHMITT1P8}};

/** @brief 1.8V PHY weak pull enable configuration */
const p_hy_weakpull_en pad_weakpull_en_1v8[5] = {
        /*CMD*/ {0x304, 0 + 3, 0x3, WPE_PULLUP},
        /*DAT*/ {0x304, 16 + 3, 0x3, WPE_PULLUP},
        /*CLK*/ {0x308, 0 + 3, 0x3, WPE_DISABLE},
        /*STB*/ {0x308, 16 + 3, 0x3, WPE_PULLDOWN},
        /*RST*/ {0x30C, 0 + 3, 0x3, WPE_PULLUP}};

/** @brief 1.8V PHY TX slew control P configuration */
const p_hy_txslew_ctrl_p pad_txslew_ctrl_p_1v8[5] = {
        /*CMD*/ {0x304, 0 + 5, 0xF, TX_SLEW_P_0},
        /*DAT*/ {0x304, 16 + 5, 0xF, TX_SLEW_P_0},
        /*CLK*/ {0x308, 0 + 5, 0xF, TX_SLEW_P_0},
        /*STB*/ {0x308, 16 + 5, 0xF, TX_SLEW_P_0},
        /*RST*/ {0x30C, 0 + 5, 0xF, TX_SLEW_P_0}};

/** @brief 1.8V PHY TX slew control N configuration */
const p_hy_txslew_ctrl_n pad_txslew_ctrl_n_1v8[5] = {
        /*CMD*/ {0x304, 0 + 9, 0xF, TX_SLEW_N_3},
        /*DAT*/ {0x304, 16 + 9, 0xF, TX_SLEW_N_3},
        /*CLK*/ {0x308, 0 + 9, 0xF, TX_SLEW_N_3},
        /*STB*/ {0x308, 16 + 9, 0xF, TX_SLEW_N_3},
        /*RST*/ {0x30C, 0 + 9, 0xF, TX_SLEW_N_3}};

/* 1v8 PHY config, MAX */
/** @brief 1.8V PHY pad general configuration (MAX settings) */
const p_hy_pad_general pad_general_1v8_max = {
        0x300, 16, 20, 0xF, PAD_SP_9, PAD_SN_8};

/** @brief 1.8V PHY RXSEL configuration (MAX settings) */
const p_hy_rxsel pad_rxsel_1v8_max[5] = {
        /*CMD*/ {0x304, 0, 0x7, SCHMITT1P8},
        /*DAT*/ {0x304, 16, 0x7, SCHMITT1P8},
        /*CLK*/ {0x308, 0, 0x7, RXSELOFF},
        /*STB*/ {0x308, 16, 0x7, SCHMITT1P8},
        /*RST*/ {0x30C, 0, 0x7, SCHMITT1P8}};

/** @brief 1.8V PHY weak pull enable configuration (MAX settings) */
const p_hy_weakpull_en pad_weakpull_en_1v8_max[5] = {
        /*CMD*/ {0x304, 0 + 3, 0x3, WPE_PULLUP},
        /*DAT*/ {0x304, 16 + 3, 0x3, WPE_PULLUP},
        /*CLK*/ {0x308, 0 + 3, 0x3, WPE_DISABLE},
        /*STB*/ {0x308, 16 + 3, 0x3, WPE_PULLDOWN},
        /*RST*/ {0x30C, 0 + 3, 0x3, WPE_PULLUP}};

/** @brief 1.8V PHY TX slew control P configuration (MAX settings) */
const p_hy_txslew_ctrl_p pad_txslew_ctrl_p_1v8_max[5] = {
        /*CMD*/ {0x304, 0 + 5, 0xF, TX_SLEW_P_3},
        /*DAT*/ {0x304, 16 + 5, 0xF, TX_SLEW_P_3},
        /*CLK*/ {0x308, 0 + 5, 0xF, TX_SLEW_P_3},
        /*STB*/ {0x308, 16 + 5, 0xF, TX_SLEW_P_3},
        /*RST*/ {0x30C, 0 + 5, 0xF, TX_SLEW_P_3}};

/** @brief 1.8V PHY TX slew control N configuration (MAX settings) */
const p_hy_txslew_ctrl_n pad_txslew_ctrl_n_1v8_max[5] = {
        /*CMD*/ {0x304, 0 + 9, 0xF, TX_SLEW_N_3},
        /*DAT*/ {0x304, 16 + 9, 0xF, TX_SLEW_N_3},
        /*CLK*/ {0x308, 0 + 9, 0xF, TX_SLEW_N_3},
        /*STB*/ {0x308, 16 + 9, 0xF, TX_SLEW_N_3},
        /*RST*/ {0x30C, 0 + 9, 0xF, TX_SLEW_N_3}};

/* 3v3 PHY config */
/** @brief 3.3V PHY pad general configuration */
const p_hy_pad_general pad_general_3v3 = {
        0x300, 16, 20, 0xF, PAD_SP_9, PAD_SN_8};

/** @brief 3.3V PHY RXSEL configuration for CMD, DAT, CLK, STB, RST signals */
const p_hy_rxsel pad_rxsel_3v3[5] = {
        /*CMD*/ {0x304, 0, 0x7, SCHMITT3P3},
        /*DAT*/ {0x304, 16, 0x7, SCHMITT3P3},
        /*CLK*/ {0x308, 0, 0x7, RXSELOFF},
        /*STB*/ {0x308, 16, 0x7, SCHMITT3P3},
        /*RST*/ {0x30C, 0, 0x7, SCHMITT3P3}};

/** @brief 3.3V PHY weak pull enable configuration */
const p_hy_weakpull_en pad_weakpull_en_3v3[5] = {
        /*CMD*/ {0x304, 0 + 3, 0x3, WPE_PULLUP},
        /*DAT*/ {0x304, 16 + 3, 0x3, WPE_PULLUP},
        /*CLK*/ {0x308, 0 + 3, 0x3, WPE_DISABLE},
        /*STB*/ {0x308, 16 + 3, 0x3, WPE_PULLDOWN},
        /*RST*/ {0x30C, 0 + 3, 0x3, WPE_PULLUP}};

/** @brief 3.3V PHY TX slew control P configuration */
const p_hy_txslew_ctrl_p pad_txslew_ctrl_p_3v3[5] = {
        /*CMD*/ {0x304, 0 + 5, 0xF, TX_SLEW_P_3},
        /*DAT*/ {0x304, 16 + 5, 0xF, TX_SLEW_P_3},
        /*CLK*/ {0x308, 0 + 5, 0xF, TX_SLEW_P_3},
        /*STB*/ {0x308, 16 + 5, 0xF, TX_SLEW_P_3},
        /*RST*/ {0x30C, 0 + 5, 0xF, TX_SLEW_P_3}};

/** @brief 3.3V PHY TX slew control N configuration */
const p_hy_txslew_ctrl_n pad_txslew_ctrl_n_3v3[5] = {
        /*CMD*/ {0x304, 0 + 9, 0xF, TX_SLEW_N_2},
        /*DAT*/ {0x304, 16 + 9, 0xF, TX_SLEW_N_2},
        /*CLK*/ {0x308, 0 + 9, 0xF, TX_SLEW_N_2},
        /*STB*/ {0x308, 16 + 9, 0xF, TX_SLEW_N_2},
        /*RST*/ {0x30C, 0 + 9, 0xF, TX_SLEW_N_2}};

/* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
/* step 2~8 */
/**
 * @brief Configure PHY delay line settings
 * @param p_context Pointer to MMC context structure
 */
static void emmc_phydelay_line_setup(p_mm4_sdmmc_context_t p_context)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);

    dl_regs_0_union dl_reg_0;
    dl_regs_1_union dl_reg_1;

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    sd_reg_get(mm4_regaddr + PHY_SMPLDL_CNFG_REG_OFFSET,
               dl_reg_1.dl_regs_1_value);

    /* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 2~3 */
    dl_reg_0.dl_regs_0_bits.dlstep_sel = 0;
    dl_reg_0.dl_regs_0_bits.dlout_en = 0;
    dl_reg_0.dl_regs_0_bits.update_dc = 0;
    dl_reg_0.dl_regs_0_bits.inpsel_cnfg = 0;
    dl_reg_0.dl_regs_0_bits.bypass_en = 0;
    dl_reg_0.dl_regs_0_bits.extdly_en = 0;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    /* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 4~5 */
    dl_reg_1.dl_regs_1_bits.s_inpsel_override = 0;
    dl_reg_1.dl_regs_1_bits.s_inpsel_cnfg = 0x3;
    dl_reg_1.dl_regs_1_bits.s_bypass_en = 0;
    dl_reg_1.dl_regs_1_bits.s_extdly_en = 0;
    dl_reg_1.dl_regs_1_bits.a_inpsel_cnfg = 0x3;
    dl_reg_1.dl_regs_1_bits.a_bypass_en = 0;
    dl_reg_1.dl_regs_1_bits.a_extdly_en = 0;
    sd_reg_set(mm4_regaddr + PHY_SMPLDL_CNFG_REG_OFFSET,
               dl_reg_1.dl_regs_1_value);

    /* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 6~8 */
    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    dl_reg_0.dl_regs_0_bits.update_dc = 1;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

#if DEBUG_ASIC
    dl_reg_0.dl_regs_0_bits.cckdl_dc = 26;
#else
    dl_reg_0.dl_regs_0_bits.cckdl_dc = 80;
#endif

    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    dl_reg_0.dl_regs_0_bits.update_dc = 0;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    return;
}

#ifndef PHY_1V8
#define PHY_1V8 0
#endif

#ifndef PHY_1V8_MAX
#define PHY_1V8_MAX 3
#endif

#ifndef PHY_3V3
#define PHY_3V3 1
#endif
/* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
/* step 10~16 */
/**
 * \brief Configure PHY settings and wait for PHY power OK
 *        This function configures the PHY settings based on the specified option
 *        (1.8V or 3.3V) and waits for the PHY power to stabilize.
 * \param p_context
 *        Pointer to MMC context structure
 * \param option
 *       PHY configuration option (PHY_1V8 or PHY_3V3)
 * \return int
 *       PHY power OK status (0 for success, -1 for timeout)
 */
static int emmc_phyconfig(p_mm4_sdmmc_context_t p_context, int option)
{
    int tmout = 100, ret = 0;
    int i;
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    volatile unsigned int val;

    if (option == PHY_1V8) {
        /* config PHY_CNFG, general configuration */
        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 10 */
        sd_reg_get(mm4_regaddr + pad_general_1v8.addr, val);
        val &= ~(pad_general_1v8.mask << pad_general_1v8.sp_bit);
        val |= (pad_general_1v8.sp_value << pad_general_1v8.sp_bit);
        val &= ~(pad_general_1v8.mask << pad_general_1v8.sn_bit);
        val |= (pad_general_1v8.sn_value << pad_general_1v8.sn_bit);
        sd_reg_set(mm4_regaddr + pad_general_1v8.addr, val);

        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 11~15 */
        for (i = 0; i < 5; i++) {
            /* config PHY RXSEL */
            sd_reg_get(mm4_regaddr + pad_rxsel_1v8[i].addr, val);
            val &= ~(pad_rxsel_1v8[i].mask << pad_rxsel_1v8[i].bit);
            val |= (pad_rxsel_1v8[i].value << pad_rxsel_1v8[i].bit);
            sd_reg_set(mm4_regaddr + pad_rxsel_1v8[i].addr, val);

/* TODO: ZL: will cause cannot recongnize card problem, disable for now */
            /* #if 0 */
            /* config PHY WEAKPULL_EN */
            sd_reg_get(mm4_regaddr + pad_weakpull_en_1v8[i].addr, val);
            val &= ~(pad_weakpull_en_1v8[i].mask << pad_weakpull_en_1v8[i].bit);
            val |= (pad_weakpull_en_1v8[i].value << pad_weakpull_en_1v8[i].bit);
            sd_reg_set(mm4_regaddr + pad_weakpull_en_1v8[i].addr, val);

            /* config PHY TXSLEW_CTRL_P */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_p_1v8[i].addr, val);
            val &= ~(pad_txslew_ctrl_p_1v8[i].mask
                        << pad_txslew_ctrl_p_1v8[i].bit);
            val |= (pad_txslew_ctrl_p_1v8[i].value
                    << pad_txslew_ctrl_p_1v8[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_p_1v8[i].addr, val);

            /* config PHY TXSLEW_CTRL_N */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_n_1v8[i].addr, val);
            val &= ~(pad_txslew_ctrl_n_1v8[i].mask
                        << pad_txslew_ctrl_n_1v8[i].bit);
            val |= (pad_txslew_ctrl_n_1v8[i].value
                    << pad_txslew_ctrl_n_1v8[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_n_1v8[i].addr, val);
        }
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(LOG_MOD_EMMC,
                    "\n   value at %x is 0x%x\n",
                    mm4_regaddr + 0x3C,
                    val);
        /* HOST controller side. */
        val |= (0x1 << 19); /* Set 0x3E[3] SIGNALING_EN to 1.8V signal */
        sd_reg_set(mm4_regaddr + 0x3c, val);
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(LOG_MOD_EMMC,
                    "\n   value at %x is 0x%x\n",
                    mm4_regaddr + 0x3C,
                    val);
    }

    if (option == PHY_1V8_MAX) {
        /* config PHY_CNFG, general configuration */
        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 10 */
        sd_reg_get(mm4_regaddr + pad_general_1v8_max.addr, val);
        val &= ~(pad_general_1v8_max.mask << pad_general_1v8_max.sp_bit);
        val |= (pad_general_1v8_max.sp_value << pad_general_1v8_max.sp_bit);
        val &= ~(pad_general_1v8_max.mask << pad_general_1v8_max.sn_bit);
        val |= (pad_general_1v8_max.sn_value << pad_general_1v8_max.sn_bit);
        sd_reg_set(mm4_regaddr + pad_general_1v8_max.addr, val);

        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 11~15 */
        for (i = 0; i < 5; i++) {
            /* config PHY RXSEL */
            sd_reg_get(mm4_regaddr + pad_rxsel_1v8_max[i].addr, val);
            val &= ~(pad_rxsel_1v8_max[i].mask << pad_rxsel_1v8_max[i].bit);
            val |= (pad_rxsel_1v8_max[i].value << pad_rxsel_1v8_max[i].bit);
            sd_reg_set(mm4_regaddr + pad_rxsel_1v8_max[i].addr, val);

/* TODO: ZL: will cause cannot recongnize card problem, disable for now */
            /* #if 0 */
            /* config PHY WEAKPULL_EN */
            sd_reg_get(mm4_regaddr + pad_weakpull_en_1v8_max[i].addr, val);
            val &= ~(pad_weakpull_en_1v8_max[i].mask
                        << pad_weakpull_en_1v8_max[i].bit);
            val |= (pad_weakpull_en_1v8_max[i].value
                    << pad_weakpull_en_1v8_max[i].bit);
            sd_reg_set(mm4_regaddr + pad_weakpull_en_1v8_max[i].addr, val);

            /* config PHY TXSLEW_CTRL_P */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_p_1v8_max[i].addr, val);
            val &= ~(pad_txslew_ctrl_p_1v8_max[i].mask
                        << pad_txslew_ctrl_p_1v8_max[i].bit);
            val |= (pad_txslew_ctrl_p_1v8_max[i].value
                    << pad_txslew_ctrl_p_1v8_max[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_p_1v8_max[i].addr, val);

            /* config PHY TXSLEW_CTRL_N */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_n_1v8_max[i].addr, val);
            val &= ~(pad_txslew_ctrl_n_1v8_max[i].mask
                        << pad_txslew_ctrl_n_1v8_max[i].bit);
            val |= (pad_txslew_ctrl_n_1v8_max[i].value
                    << pad_txslew_ctrl_n_1v8_max[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_n_1v8_max[i].addr, val);
        }
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(
                LOG_MOD_EMMC, "value at %x is 0x%x\n", mm4_regaddr + 0x3C, val);
        /* HOST controller side. */
        val |= (0x1 << 19); /* Set 0x3E[2] SIGNALING_EN to 1.8V signal */
        sd_reg_set(mm4_regaddr + 0x3c, val);
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(
                LOG_MOD_EMMC, "value at %x is 0x%x\n", mm4_regaddr + 0x3C, val);
    }

    else if (option == PHY_3V3) {
        /* config PHY_CNFG, general configuration */
        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 10 */
        sd_reg_get(mm4_regaddr + pad_general_3v3.addr, val);
        val &= ~(pad_general_3v3.mask << pad_general_3v3.sp_bit);
        val |= (pad_general_3v3.sp_value << pad_general_3v3.sp_bit);
        val &= ~(pad_general_3v3.mask << pad_general_3v3.sn_bit);
        val |= (pad_general_3v3.sn_value << pad_general_3v3.sn_bit);
        sd_reg_set(mm4_regaddr + pad_general_3v3.addr, val);

        /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
        /* step 11~15 */
        for (i = 0; i < 5; i++) {
            /* config PHY RXSEL */
            sd_reg_get(mm4_regaddr + pad_rxsel_3v3[i].addr, val);
            val &= ~(pad_rxsel_3v3[i].mask << pad_rxsel_3v3[i].bit);
            val |= (pad_rxsel_3v3[i].value << pad_rxsel_3v3[i].bit);
            sd_reg_set(mm4_regaddr + pad_rxsel_3v3[i].addr, val);

/* TODO: ZL: will cause cannot recongnize card problem, disable for now */
            /* #if 0 */
            /* config PHY WEAKPULL_EN */
            sd_reg_get(mm4_regaddr + pad_weakpull_en_3v3[i].addr, val);
            val &= ~(pad_weakpull_en_3v3[i].mask << pad_weakpull_en_3v3[i].bit);
            val |= (pad_weakpull_en_3v3[i].value << pad_weakpull_en_3v3[i].bit);
            sd_reg_set(mm4_regaddr + pad_weakpull_en_3v3[i].addr, val);

            /* config PHY TXSLEW_CTRL_P */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_p_3v3[i].addr, val);
            val &= ~(pad_txslew_ctrl_p_3v3[i].mask
                        << pad_txslew_ctrl_p_3v3[i].bit);
            val |= (pad_txslew_ctrl_p_3v3[i].value
                    << pad_txslew_ctrl_p_3v3[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_p_3v3[i].addr, val);

            /* config PHY TXSLEW_CTRL_N */
            sd_reg_get(mm4_regaddr + pad_txslew_ctrl_n_3v3[i].addr, val);
            val &= ~(pad_txslew_ctrl_n_3v3[i].mask
                        << pad_txslew_ctrl_n_3v3[i].bit);
            val |= (pad_txslew_ctrl_n_3v3[i].value
                    << pad_txslew_ctrl_n_3v3[i].bit);
            sd_reg_set(mm4_regaddr + pad_txslew_ctrl_n_3v3[i].addr, val);
        }
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(
                LOG_MOD_EMMC, "value at %x is 0x%x\n", mm4_regaddr + 0x3C, val);
        /* HOST controller side. */
        val &= ~(0x1 << 19); /* Set 0x3E[2] SIGNALING_EN to 3.3V signal */
        sd_reg_set(mm4_regaddr + 0x3c, val);
        sd_reg_get(mm4_regaddr + 0x3c, val);
        LOG_INFO(
                LOG_MOD_EMMC, "value at %x is 0x%x\n", mm4_regaddr + 0x3C, val);
    }

    /* wait for PHY powergood */
    /* Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 16 */
    sd_reg_get(mm4_regaddr + 0x300, val);
    while ((((val >> 1) & 0x1) == 0x0) && tmout--) {
        sd_reg_get(mm4_regaddr + 0x300, val);
        sd_delay(1);
        if (!tmout)
            ret = 1;
    }

    LOG_INFO(LOG_MOD_EMMC, "PHY Config %s!\n", ret == 0 ? "PASS" : "FAIL");

    return ret;
}

/**
 * @brief De-assert/assert PHY reset
 * @param p_context Pointer to MMC context structure
 * @param rst Reset state (1=deassert, 0=assert)
 */
void emmc_phyreset(p_mm4_sdmmc_context_t p_context, int rst)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    volatile unsigned int val;

    sd_reg_get(mm4_regaddr + 0x300, val);
    val &= ~(1u << 0);
    val |= rst;
    sd_reg_set(mm4_regaddr + 0x300, val);
}

/* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
/* step 9 */
/**
 * @brief Setup PHY tuning configuration
 * @param p_context Pointer to MMC context structure
 */
void emmc_phytuning_setup(p_mm4_sdmmc_context_t p_context)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);

    at_ctrl_r_union at_ctrl_r;

    sd_reg_get(mm4_regaddr + PHY_AT_CTRL_R_REG_OFFSET,
               at_ctrl_r.at_ctrl_r_value);

    /* Before any tuning sequence,do these to avoid the possible cclk_rx clock
     */
    /* glitch introduced by delayline 1.) AT_CTRL_R.TUNE_CLK_STOP_EN = 1. 2.) */
    /* AT_CTRL_R.POST_CHANGE_DLY = 3. 3.) AT_CTRL_R.PRE_CHANGE_DLY = 3. */
    at_ctrl_r.at_ctrl_r_bits.tune_clk_stop_en = 1;
    at_ctrl_r.at_ctrl_r_bits.post_change_dly = 3;
    at_ctrl_r.at_ctrl_r_bits.pre_change_dly = 3;
    sd_reg_set(mm4_regaddr + PHY_AT_CTRL_R_REG_OFFSET,
               at_ctrl_r.at_ctrl_r_value);
}



/**
 * @brief Get eMMC properties structure
 * @return Pointer to eMMC properties structure
 */
p_sdmmc_properties_t emmc_get_properties(void)
{
    return &emmc_prop;
}

/**
 * @brief Set the voltage level of the eMMC controller
 * @param pContext Pointer to MMC context structure
 * @param vcc Desired voltage level (1=1.8V, 3=3.3V, 4=3.0V)
 */
uint_t emmc_set_controller_voltage (p_mm4_sdmmc_context_t pContext,  uint_t vcc)
{
    uint_t controllervoltage = 0;
    p_mm4_cap1_2 pmm4_cap0  = (p_mm4_cap1_2) &pContext->mmc4_reg->mm4_cap1_2;
    p_mm4_cntl1 pmm4_cntl1 = (p_mm4_cntl1) &pContext->mmc4_reg->mm4_cntl1;
    mm4_cntl1_union mm4_cntl1;

    /* Capture the Value */
    mm4_cntl1.mm4_cntl1_value = *(vuint_t*) pmm4_cntl1;
    LOG_INFO(LOG_MOD_EMMC,"*pmm4_cntl1 %x,\n",*pmm4_cntl1);
    LOG_INFO(LOG_MOD_EMMC,"*pmm4_cap0 is %x, voltage supported bits: %d%d%d\n",
        *pmm4_cap0, pmm4_cap0->vlg_33_support,
        pmm4_cap0->vlg_30_support, pmm4_cap0->vlg_18_support);

    /* Read the CAP0 register */
    if (pmm4_cap0->vlg_33_support && (vcc == 3))
        controllervoltage = MM4_VLTGSEL_3_3;
    else if (pmm4_cap0->vlg_30_support && (vcc == 4))
        controllervoltage = MM4_VLTGSEL_3_0;
    else if (pmm4_cap0->vlg_18_support && (vcc == 1))
        controllervoltage = MM4_VLTGSEL_1_8;
    else  /* default to 3.3V */
        controllervoltage = MM4_VLTGSEL_3_3;

    if(MM4_VLTGSEL_1_8 == controllervoltage) {
        volatile P_MM4_ACMD12_ER pMM4_crtl2 = \
            (volatile P_MM4_ACMD12_ER) &pContext->mmc4_reg->mm4_acmd12_er;
        uint_t data = *(vuint_t*) pMM4_crtl2;

        data |= (0x1 << 19);  /* sgh_v18_en */
        *(vuint_t*) pMM4_crtl2 = data;
        LOG_INFO(LOG_MOD_EMMC, "SDHCI: switch host to 1.8V ! \n");

        controllervoltage = 0x6;	/* DWCMSH_MMC: 1-1.8V:6 !!!!! */
    }

    /* EMMC_PRN(PRN_INFO,"controllervoltage: %d\n",controllervoltage); */

    /* Set the voltage to controller */
    mm4_cntl1.mm4_cntl1_bits.vltgsel = controllervoltage;

    /* Enable Bus Power */
    mm4_cntl1.mm4_cntl1_bits.buspwr = 1;

    /* Write back out */
    *(vuint_t*) pmm4_cntl1 = mm4_cntl1.mm4_cntl1_value;
    LOG_INFO(LOG_MOD_EMMC,"*pMM4_CNTL1 %x,\n",*pmm4_cntl1);

    return controllervoltage;
}

/**
 * @brief Setup eMMC properties and context
 * @param base_address Base address of eMMC controller
 */
void emmc_setup_prop(uint32_t base_address)
{
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_sdmmcp->pContext = &(emmccontext);
    p_mm4_sdmmc_context_t p_sdcxt = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    p_emmcctrl = (p_mm4_sdmmc_t)base_address;
    LOG_INFO(LOG_MOD_EMMC, "pEMMCCTRL[0] is %x\n ", p_emmcctrl);

    p_sdcxt->mmc4_reg =
            (p_mm4_sdmmc_t)p_emmcctrl; /* Pointer to MMC control registers */
    p_sdmmcp->State = UNINITIALIZED;    /* Indicate State of the card */
}

/**
 * @brief De-assert PHY sticky reset
 */
void emmc_phy_sticky_reset_deassert()
{
    /*    unsigned int val = 0; */
    /*    BFM_HOST_Bus_Read32(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) +
     */
    /* RA_Gbl_perifStickyResetN, &val); */
    /* //  val |= MSK32Gbl_perifStickyResetN_emmcPhyRstn; */
    /*    BFM_HOST_Bus_Write32(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS)
     * + */
    /* RA_Gbl_perifStickyResetN  , val); */
}

/**
 * @brief Reset eMMC device
 * @param base_address Base address of eMMC controller
 */
void emmc_reset_device(uint32_t base_address)
{
    unsigned int addr, ofset, val;

    addr = base_address;
    BFM_HOST_Bus_Read32(addr + 0xE8, &ofset);
    ofset = ofset & 0xFFF;
    ofset += 0x2C;
    LOG_INFO(LOG_MOD_EMMC, "slot addr=0x%x\n", ofset);
    BFM_HOST_Bus_Read32(addr + ofset, &val);
    LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr+ofset, val);
    val |= 0x1;
    BFM_HOST_Bus_Write32(addr + ofset, val);
    delay_1us(1);
    BFM_HOST_Bus_Read32(addr + ofset, &val);
    val |= 0x1 << 3;
    val &= ~(0x1 << 2);
    BFM_HOST_Bus_Write32(addr + ofset, val);
    delay_1ms(1);
    LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr+ofset, val);
    BFM_HOST_Bus_Read32(addr + ofset, &val);
    val |= (0x1 << 2);
    BFM_HOST_Bus_Write32(addr + ofset, val);
    BFM_HOST_Bus_Read32(addr + ofset, &val);
    LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr + ofset, val);
    LOG_INFO(LOG_MOD_EMMC, "triger RST\n");
}

/**
 * @brief Change eMMC clock frequency
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable clock
 * @param rate Clock rate to set
 * @param base_address Base address of eMMC controller
 * @return Error code (NO_ERROR on success)
 */
uint_t
emmc_change_clock(p_mm4_sdmmc_context_t p_context, uint_t enable, uint_t rate, uint32_t base_address)
{
    uint_t ret = NO_ERROR;
    uint_t addr, reg_val;

    sdhc_switch_bus_clock(p_context, DISABLE);

    sdhc_clock_pll_enable(p_context, DISABLE); /* fix me for sl2610 */
    ret = sdhc_switch_internal_bus_clock(p_context, DISABLE, rate);

    ret = sdhc_switch_internal_bus_clock(p_context, ENABLE, rate);

    if (ret != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "clock is not stable\n");
        addr = base_address;
        BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);
        LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr + 0x2c, reg_val);
        return ret;
    } else
    ret = sdhc_clock_pll_enable(p_context, ENABLE); /* fix me for sl2610 */
    /*        ret = 0; */

    if (ret != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "clock is not stable\n");
        addr = base_address;
        BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);
        LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr + 0x2c, reg_val);
        return ret;
    }
    /* use enable parameter to decide enable SDCLK or not */
    sdhc_switch_bus_clock(p_context, enable);

    /* issues SW_RST_R.SW_DAT_RST and SW_RST_R.SW_CMD_RST after SD clock
     * frequency */
    /* change sequence to avoid the effect of any glitch on sampling clock. */
    sdhc_data_swreset(p_context);
    sdhc_cmdswreset(p_context);
    addr = base_address;
    BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);
    /* Wait for SW_RST_R.SW_RST_DAT and SW_RST_R.SW_RST_CMD to go to 0 */
    while (reg_val & 0x6000000)
        BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);

    LOG_INFO(LOG_MOD_EMMC, "soft reset data logic\n");

    return ret;
}

/**
 * @brief Setup eMMC host controller configuration
 * @param base_address Base address of eMMC controller
 * @param bus_vol Bus voltage setting (0=3.3V, 1=1.8V)
 */
void emmc_controller_setup(uint32_t base_address, uint_t bus_vol)
{
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_mm4_sdmmc_context_t p_context;
    uint_t addr, ofset, val;
    p_mm4_cap1_2 pMM4_CAP0;

    LOG_INFO(LOG_MOD_EMMC, "setup host\n");
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    pMM4_CAP0 = (p_mm4_cap1_2)&p_context->mmc4_reg->mm4_cap1_2;
    LOG_INFO(LOG_MOD_EMMC,
             "*pMM4_CAP0 is %x, voltage supported bits: %d%d%d\n",
             *pMM4_CAP0,
             pMM4_CAP0->vlg_33_support,
             pMM4_CAP0->vlg_30_support,
             pMM4_CAP0->vlg_18_support);
    addr = base_address;

    /* need to do swreset to host controller per SPEC */
    sdhc_full_swreset(p_context);
    emmc_delay(5);
    /* disable sd clock */
    sdhc_switch_bus_clock(p_context, DISABLE);

    BFM_HOST_Bus_Read32(addr + 0xE8, &ofset);
    ofset = ofset & 0xFFF;
    ofset += 0x2C;


    BFM_HOST_Bus_Read32(addr + 0x3C, &val);
    val = val & (~(0x1 << 24));
#if DEBUG_ASIC
    val = val & (~(0x7<<16));  /*HOST_CTRL2_R.UHS_MODE_SEL =0*/
#endif
    BFM_HOST_Bus_Write32(addr + 0x3C, val); /* HOST_CTRL2_R.UHS2_IF_ENABLE =0 */


    BFM_HOST_Bus_Read32(addr + ofset, &val);
    val |= 0x1;
    BFM_HOST_Bus_Write32(addr + ofset, val); /* EMMC_CTRL_R.CARD_IS_EMMC=1 */

    BFM_HOST_Bus_Read32(addr + 0x28, &val);
    val = val & (~(0x7 << 9));
    if (!bus_vol && pMM4_CAP0->vlg_33_support)
        val = val | (0x7 << 9); /* 0-3.3V:7 */
    else if (pMM4_CAP0->vlg_18_support)
        val = val | (0x6 << 9); /* 1-1.8V:6 */
    BFM_HOST_Bus_Write32(addr + 0x28,
                         val); /* PWR_CTRL_R.SD_BUS_VOL_VDD1 = 7-3.3V */
    LOG_INFO(LOG_MOD_EMMC, "bus voltage setting 0x28 = 0x%x \n", val);

    sdhc_switch_1_p_8_signal(p_context, ENABLE);
    /* Set Read Response Timeout */
    sdhc_set_data_timeout(p_context, CLOCK_27_MULT);
}

/**
 * @brief Setup eMMC device configuration
 */
void emmc_device_setup(uint32_t base_address)
{
    uint_t addr, val;

    LOG_INFO(LOG_MOD_EMMC, "setup device\n");

    addr = base_address;
    /* Enable power */
    BFM_HOST_Bus_Read32(addr + 0x28, &val);
    val = val | (0x1 << 8);
    BFM_HOST_Bus_Write32(addr + 0x28,
                         val); /* PWR_CTRL_R.SD_BUS_PWR_VDD1 = 1, power on */

    BFM_HOST_Bus_Read32(addr + 0x3C, &val);
    val = val & (~(0x7 << 16));

    BFM_HOST_Bus_Write32(addr + 0x3C, val); /* HOST_CTRL2_R.UHS_MODE_SEL =0 */
}

/**
 * @brief Setup eMMC host controller clock configuration
 * @param base_address Base address of eMMC controller
 * @return Error code (NO_ERROR on success)
 */
uint_t emmc_hc_clk_setup(uint32_t base_address)
{
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_mm4_sdmmc_context_t p_context;
    uint_t addr, reg_val;
    uint_t ret = NO_ERROR;
    LOG_INFO(LOG_MOD_EMMC, "setup host clock\n");
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    /* Enable clocks to slow speed <=400KHz for identification */
    ret = sdhc_set_bus_rate(p_context, SDCLK_SEL_DIV_1024);

    if (ret != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "clock is not stable\n");
        addr = base_address;
        BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);
        LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr + 0x2c, reg_val);
        return ret;
    } else
        ret = sdhc_clock_pll_enable(p_context, ENABLE); /* fix me for SL2610 */
    /*        ret = 0; */

    if (ret != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "clock is not stable\n");
        addr = base_address;
        BFM_HOST_Bus_Read32(addr + 0x2C, &reg_val);
        LOG_INFO(LOG_MOD_EMMC, "0x%x = 0x%x\n", addr + 0x2c, reg_val);
    }
    return ret;
}

/**
 * @brief Enable/disable card detect interrupts
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable interrupts
 */
void emmc_hc_card_detect_int_enable(p_mm4_sdmmc_context_t p_context,
                                    unsigned int enable)
{
    /* set CMD INT */
    sdhc_enable_interrupt(p_context, CD_INSERT, enable);
    sdhc_enable_interrupt(p_context, CD_REMOVE, enable);
    return;
}

/**
 * @brief Initialize eMMC host controller
 * @param base_address Base address of eMMC controller
 * @param bus_vol Bus voltage setting (0=3.3V, 1=1.8V)
 * @return Error code (NO_ERROR on success)
 */
#ifndef PHY_1V8
#define PHY_1V8 0
#endif

uint_t emmc_hc_init(uint32_t base_address, uint_t bus_vol)
{
    p_mm4_sdmmc_context_t p_context;
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    uint_t ret = NO_ERROR;

    /* Assign pContext */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    /* EMMC Slot Initialization */
    emmc_controller_setup(base_address, bus_vol);

    /* BG7 update, PHY initialization involved. */
    /*TODO: Align PHY_1V8 / SCHMIIT_8*/
    ret = emmc_phyconfig(p_context, PHY_1V8); /* fix me for SL2610 */
    LOG_INFO(LOG_MOD_EMMC, "PHY Config %s!\n", ret == 0 ? "PASS" : "FAIL");
    /* deassert PHY sticky reset */
    emmc_phy_sticky_reset_deassert();
    /* de-assert PHY reset */
    emmc_phyreset(p_context, 1); /* 1-DASSERT, 0-ASSERT */

    /* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 2~8 */
    emmc_phydelay_line_setup(p_context);
    /* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
    /* step 9 */
    emmc_phytuning_setup(p_context);

    if (!emmc_set_controller_voltage (p_context, 1)) /*1.8v, TODO: use macro */
        return ret;

    ret = emmc_hc_clk_setup(base_address);
    if (NO_ERROR != ret)
        return ret;

    /*Revisit*/
    sd_host_v_4_enable(p_context, ENABLE); /* Lig add for ADMA3 */

    sdhc_switch_bus_clock(p_context, ENABLE);

/* Unmask and Enable interrupts */
#if SDIO_DMA
    sdhc_enable_disable_int_sources(p_context, ENABLE_INTS, 1, 1);
#else
    sdhc_enable_disable_int_sources(p_context, ENABLE_INTS, 0, 1);
#endif

    emmc_hc_card_detect_int_enable(p_context, DISABLE_INTS);
    /* initialize data and setup command descriptor */
    emmcsetup_cmd.pxfrcmd_struct = &_emmcsetup_cmd;
    emmcdata_cmd.pxfrcmd_struct = &_emmcdata_cmd;

    return ret;
}

/**
 * @brief Display eMMC host controller capabilities
 * @return Error code (always returns 0)
 */
uint_t emmc_hc_cap(void)
{
    p_mm4_sdmmc_context_t p_context;
    /* Initialize Flash Properties */
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg), reg_val;

    BFM_HOST_Bus_Read32(mm4_regaddr + 0x40, &reg_val);
    LOG_INFO(LOG_MOD_EMMC, "cap1=0x%x\n", reg_val);

    BFM_HOST_Bus_Read32(mm4_regaddr + 0x44, &reg_val);
    LOG_INFO(LOG_MOD_EMMC, "cap2=0x%x\n", reg_val);

    return 0;
}

/**
 * @brief Check voltage compatibility between controller and device
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param controller_voltage Controller voltage setting
 * @return Error code			if (NO_ERROR == Retval)tible)
 */
uint_t emmc_check_voltage_compatibility(p_sdmmc_properties_t p_sdmmcp,
                                        uint_t controller_voltage)
{
    UNUSED(controller_voltage);
    if ((p_sdmmcp->CardReg.OCR & (MMC_OCR_VOLTAGE_ALL | SD_OCR_VOLTAGE_1_8)))
        return NO_ERROR;
    LOG_INFO(LOG_MOD_EMMC,
                "device voltage not supported, p_sdmmcp->CardReg.OCR=0x%x\n",
                p_sdmmcp->CardReg.OCR);

    return SDMMC_DEVICE_VOLTAGE_NOT_SUPPORTED;
}

/**
 * @brief Wait for eMMC card detection
 * @return 1 if card detected, 0 if not detected
 */
int emmc_wait_for_card_detect(void)
{
    LOG_INFO(LOG_MOD_EMMC, "emmc_wait_for_card_detect >>> \n");
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_mm4_sdmmc_context_t p_sdcxt = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    int i = 0;

    while (++i < 8000000) {
        if (p_sdcxt->mmc4_reg->mm4_state & SDIO_CARD_PRESENT_BIT)
            break;
    }
    if (i == 8000000) {
        LOG_INFO(LOG_MOD_EMMC, " No card preset!\n");
        return 0;
    } else {
        LOG_INFO(LOG_MOD_EMMC, " card preset. \n");
        return 1;
    }
    LOG_INFO(LOG_MOD_EMMC, "emmc_wait_for_card_detect <<< \n");
}

/**
 * @brief Write data to eMMC FIFO
 * @param p_sdmmcp Pointer to SDMMC properties structure
 */
void emmc_write_fifo(p_sdmmc_properties_t p_sdmmcp)
{
    uint_t i, t = 0;
    uint_t buffer = 0x0;
    p_mm4_sdmmc_context_t p_context;
    volatile uint_t *pMMC_TX_Fifo;

    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    pMMC_TX_Fifo = (volatile uint_t *)&(p_context->mmc4_reg->mm4_dp);
    t = p_sdmmcp->Trans.WordIndex;

    /* Ignore Pre Bytes */
    for (i = 0;
         (i < MM4FIFOWORDSIZE) && (t < p_sdmmcp->Trans.StartDiscardWords);
         i++, t++)
        *pMMC_TX_Fifo = buffer;

    /* Write Requested Data */
    for (; ((i < MM4FIFOWORDSIZE) && (t < (p_sdmmcp->Trans.TransWordSize -
                                           p_sdmmcp->Trans.EndDiscardWords)));
         i++, t++)
        *pMMC_TX_Fifo =
                ((uint_t *)(unsigned long)(p_sdmmcp->Trans.LocalAddr))[t];

    /* Ignore Trailing Bytes */
    for (; (i < MM4FIFOWORDSIZE) && (t < p_sdmmcp->Trans.TransWordSize);
         i++, t++)
        *pMMC_TX_Fifo = buffer;

    p_sdmmcp->Trans.WordIndex = t;
}

/**
 * @brief Read data from eMMC FIFO
 * @param p_sdmmcp Pointer to SDMMC properties structure
 */
void emmc_read_fifo(p_sdmmc_properties_t p_sdmmcp)
{
    uint_t i, t = 0;
    uint_t buffer = 0x0;
    p_mm4_sdmmc_context_t p_context;
    volatile uint_t *pMMC_RX_Fifo;

    UNUSED(buffer);
    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    pMMC_RX_Fifo = (volatile uint_t *)&(p_context->mmc4_reg->mm4_dp);
    t = p_sdmmcp->Trans.WordIndex;

    /* Ignore Pre Bytes */
    for (i = 0;
         (i < MM4FIFOWORDSIZE) && (t < p_sdmmcp->Trans.StartDiscardWords);
         i++, t++) {
        buffer = *pMMC_RX_Fifo;
    }

    /* Read Requested Data */
    for (; ((i < MM4FIFOWORDSIZE) && (t < (p_sdmmcp->Trans.TransWordSize -
                                           p_sdmmcp->Trans.EndDiscardWords)));
         i++, t++) {
        ((uint_t *)(unsigned long)(p_sdmmcp->Trans.LocalAddr))[t] =
                *pMMC_RX_Fifo;
    }

    /* Ignore Trailing Bytes */
    for (; (i < MM4FIFOWORDSIZE) && (t < p_sdmmcp->Trans.TransWordSize);
         i++, t++) {
        buffer = *pMMC_RX_Fifo;
    }

    p_sdmmcp->Trans.WordIndex = t;
}

/* update next DMA address; */
/**
 * @brief Update next SDMA address for boundary alignment
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @return Always returns 0
 */
uint_t emmc_update_next_sdma_addr(p_sdmmc_properties_t p_sdmmcp)
{
    /*    LOG_INFO(LOG_MOD_EMMC, "first=0x%08x--0x%08x\n", */
    /* p_sdmmcp->Trans.DMAIntAddr, p_sdmmcp->Trans.WordIndex); */
    if (p_sdmmcp->Trans.DMAIntAddr % p_sdmmcp->Trans.SDMABLKBDRY +
                p_sdmmcp->Trans.TransWordSize * 4 - p_sdmmcp->Trans.WordIndex >
        p_sdmmcp->Trans.SDMABLKBDRY) {
        p_sdmmcp->Trans.WordIndex +=
                p_sdmmcp->Trans.SDMABLKBDRY -
                p_sdmmcp->Trans.DMAIntAddr % p_sdmmcp->Trans.SDMABLKBDRY;
        p_sdmmcp->Trans.DMAIntAddr +=
                p_sdmmcp->Trans.SDMABLKBDRY -
                p_sdmmcp->Trans.DMAIntAddr % p_sdmmcp->Trans.SDMABLKBDRY;
    }
    /*    LOG_INFO(LOG_MOD_EMMC, "addr=0x%08x--0x%08x\n", */
    /* p_sdmmcp->Trans.DMAIntAddr, p_sdmmcp->Trans.WordIndex); */
    return 0;
}

/**
 * @brief Background interrupt service routine for eMMC controller
 * @param param Unused parameter
 * @return Interrupt handling status
 */
int emmc_isr_bg(void *param)
{
    uint_t i;
    vuint_t *pControllerBuffer;
    uint_t i_stat_copy;
    uint_t i_err_stat; /* Keep a copy of i stat register */
    uint_t i_acmd12_err_stat;
    P_MM4_I_STAT p_i_stat_copy; /* Pointer to the copy. */
    P_MM4_I_STAT_UNION pMM4_I_STAT_U;

    int complete;
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)
                    p_sdmmcp->pContext; /* Assign our context value */
    /*    P_MM4_CMD_XFRMD_UNION pCmdXfer= ( */
    /*    P_MM4_CMD_XFRMD_UNION)&pContext->mmc4_reg->mm4_cmd_xfrmd; */
    /*    P_MM4_STATE_UNION pState = */
    /*    (P_MM4_STATE_UNION)&pContext->mmc4_reg->mm4_state; */

    p_i_stat_copy = (P_MM4_I_STAT)&i_stat_copy;
    complete = p_sdmmcp->CardReponse.CommandComplete;
    g_emmc_config.intr_err = 0;

    /* Save off the interrupt source to the copy */
    pMM4_I_STAT_U = (P_MM4_I_STAT_UNION)&p_context->mmc4_reg->mm4_i_stat;
    i_stat_copy = pMM4_I_STAT_U->mm4_i_stat_value;

    LOG_INFO(LOG_MOD_EMMC_ISR, "EMMC_ISR i_stat= 0x%x \n", i_stat_copy);

    unsigned int pre_cmdidx =
            ((p_context->mmc4_reg->mm4_cmd_xfrmd) >> 24) & 0x3f;
    LOG_INFO(LOG_MOD_EMMC_ISR, "pre_CMD%d \n", pre_cmdidx);

    if (pMM4_I_STAT_U->mm4_i_stat_bits.cdint) {
        LOG_INFO(LOG_MOD_EMMC_ISR, "Got card interrupt from DAT1 !\n ");
        sdhc_cd_int_enable(p_context, DISABLE_INTS);
    }
#if 1
    if (i_stat_copy & 0x08) /* DMA interrupt */
    {
        LOG_INFO(LOG_MOD_EMMC_ISR, "DMA intr 0x%08x\n", i_stat_copy);
        /*
                        BFM_HOST_Bus_Read32((unsigned long)(pEMMCCTRL)+0x0,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
                        BFM_HOST_Bus_Read32((unsigned long)(pEMMCCTRL)+0x4,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
                        BFM_HOST_Bus_Read32((unsigned long)(pEMMCCTRL)+0x58,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
        */
        LOG_INFO(LOG_MOD_EMMC_ISR,
                 "update to 0x%08x -0x%08x\n",
                 p_sdmmcp->Trans.DMAIntAddr,
                 p_sdmmcp->Trans.WordIndex);

        if (SD_DMA_MODE_SDMA == p_sdmmcp->SDMA_Mode) {
            /*            if((p_sdmmcp->Trans.DMAIntAddr > */
            /* EMMC_DMA_BOUNDARY) && (p_sdmmcp->Trans.DMAIntAddr%
             * EMMC_DMA_BOUNDARY == */
            /* 0)) */
            p_context->mmc4_reg->mm4_sysaddr = p_sdmmcp->Trans.DMAIntAddr;
            emmc_update_next_sdma_addr(p_sdmmcp);
        }
        if (SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode) {
            /*            if((p_sdmmcp->Trans.DMAIntAddr > */
            /* EMMC_DMA_BOUNDARY) && (p_sdmmcp->Trans.DMAIntAddr%
             * EMMC_DMA_BOUNDARY == */
            /* 0)) */
            p_context->mmc4_reg->mm4_adma_system_address[0] =
                    p_sdmmcp->Trans.DMAIntAddr;
            emmc_update_next_sdma_addr(p_sdmmcp);
        }
        /*
                        BFM_HOST_Bus_Read32((unsigned int)(pEMMCCTRL)+0x0,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
                        BFM_HOST_Bus_Read32((unsigned int)(pEMMCCTRL)+0x4,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
                        BFM_HOST_Bus_Read32((unsigned int)(pEMMCCTRL)+0x58,&i);
                        LOG_INFO(LOG_MOD_EMMC, "0x%08x\n", i);
        */
    }
#endif

#ifdef __SDIO_INT_MODE__
    if (i_stat_copy & 0xc0) /* card detect interrupt */
    {
        LOG_INFO(LOG_MOD_EMMC_ISR,
                 " card remove/insert int--> i_stat=0x%08x\n",
                 i_stat_copy);
        pMM4_I_STAT_U->mm4_i_stat_value = CLEAR_INTS_MASK;
        i = pMM4_I_STAT_U
                    ->mm4_i_stat_value; /* Must make a dummy read to allow */
                                        /* interrupts to clear. */

        return 0;
    }
#endif

    /* Check for any error */
    if (p_i_stat_copy->errint) {
        g_emmc_config.intr_err++;
        i_err_stat = i_stat_copy >> 16;
        if (i_err_stat & SD_ERROR_INT_STATUS_BOOT_ACK_ERR) {
  #if 0
                                    unsigned int cpu_freq;
                                    unsigned long long count=0; /*
               ,cnt1,cnt2,cnt3,cnt4 */
            unsigned long long temp = 0;
            double perfor;
            /* add stop meter here to calculate time elapsed */
            disableCPUCycleCount();
            temp = readCPUCycleCount();
            cpu_freq = diag_clock_get_cpu_freq();
            count = temp;
          LOG_INFO(LOG_MOD_EMMC, "cpu count is: %d, cpu freq:%dMhz\n",  count, cpu_freq);
 #endif
      LOG_INFO(LOG_MOD_EMMC_ISR, "boot ack err\n");
        }

        if (i_err_stat & SD_ERROR_INT_STATUS_ADMA_ERR) {
            BFM_HOST_Bus_Read32((unsigned long)(p_emmcctrl) + 0x54, &i);
            LOG_INFO(LOG_MOD_EMMC_ISR, "adma err status: 0x%08x\n", i);

            /* get response if cmd complete interrupt is masked */
            pControllerBuffer = (vuint_t *)&p_context->mmc4_reg->mm4_resp0;
            for (i = 0; i < 4; i++) {
                p_sdmmcp->CardReponse.pBuffer[i] = pControllerBuffer[i];
                LOG_INFO(LOG_MOD_EMMC_ISR,
                         "xfr0x%x   ",
                         p_sdmmcp->CardReponse.pBuffer[i]);
            }
            p_sdmmcp->State = FAULT;
        }

        if (i_err_stat & SD_ERROR_INT_STATUS_AUTO_CMD12_ERR) {
            i_acmd12_err_stat = p_context->mmc4_reg->mm4_acmd12_er;
            LOG_INFO(LOG_MOD_EMMC_ISR,
                     "acmd12 errin stat= 0x%08x \n",
                     p_context->mmc4_reg->mm4_acmd12_er);
            /* clear the acmd12 error bits. */
            p_context->mmc4_reg->mm4_acmd12_er = i_acmd12_err_stat;
        }
        /* TBD p_sdmmcp->CardReponse.CommandError = 1; */
        /* Reset MM4CMD pin in case it's hung waiting on a response */
        /* pContext->mmc4_reg->mm4_cntl2 |= 0x02000000; */
        sdhc_cmdswreset(p_context);   /* this cleas the command inhibit flag in
                                         sd_present_state_1. */
        sdhc_data_swreset(p_context); /* this clears the data inhibit flag and
                                         stops mclk */

        if ((p_sdmmcp->State == WRITE) || (p_sdmmcp->State == READ) ||
            (p_sdmmcp->State == DATATRAN)) {
            LOG_INFO(LOG_MOD_EMMC_ISR, "errint:i_stat=0x%08x\n", i_stat_copy);
            p_sdmmcp->State = FAULT;
            p_context->mmc4_reg->mm4_i_stat &= 0x0000FFFF; /* Satya */
        }
    }

    /* is this an sdma interrupt event? */
    if (p_context->mmc4_reg->mm4_i_stat & (1u << 3)) /* bit 3 is dmaint */
    {
        /* the transfer halted because the boundary specified in ... was
         * reached. */
        /* rewriting the sysaddr with the next address allows the transfer to */
        /* resume. fortunately the sysaddr register itself contains the next */
        /* address. so, just re-write the sysaddr register with its own current
         */
        /* contents. */
        p_context->mmc4_reg->mm4_sysaddr =
                p_context->mmc4_reg->mm4_sysaddr; /* sysaddr points to next addr
                                                     to write. */
    }

    for (i = 0; i < 4; i++)
        p_sdmmcp->CardReponse.pBuffer[i] = 0;

    /* Has the Command completed? If so read the response register */
    i = 0;
    while (p_i_stat_copy->cmdcomp != 1) {
        i_stat_copy = p_context->mmc4_reg->mm4_i_stat;
        LOG_INFO(LOG_MOD_EMMC_ISR, "i_stat_copy = 0x%x\n", i_stat_copy);
        i++;
        if (i > 6)
            break;
    }

    if (p_i_stat_copy->cmdcomp) {
        /* Indicate that the response has been read */
        /* TBD p_sdmmcp->CardReponse.CommandError = 0; */
        complete = 1;
        pControllerBuffer = (vuint_t *)&p_context->mmc4_reg->mm4_resp0;
        for (i = 0; i < 4; i++) {
            p_sdmmcp->CardReponse.pBuffer[i] = pControllerBuffer[i];
            /*            LOG_INFO(LOG_MOD_EMMC, "0x%x   ", */
            /* p_sdmmcp->CardReponse.pBuffer[i]); */
        }

        if (p_sdmmcp->State == CMDSENT)
            p_sdmmcp->State = READY;
    }
/*  LOG_INFO(LOG_MOD_EMMC," ISR: i_stat = 0x%08x \n",i_stat_copy); */
#if 0 /* only for debug */
        pControllerBuffer = (vuint_t *) &p_context->mmc4_reg->mm4_resp0;
        for (i = 0; i < 4; i++)
        {
            p_sdmmcp->CardReponse.pBuffer[i] = pControllerBuffer[i];
            LOG_INFO(LOG_MOD_EMMC, "0x%x   ", p_sdmmcp->CardReponse.pBuffer[i]);
        }
#endif
    /* Are we SDMA mode enabled? */
    if (p_sdmmcp->SDMA_Mode) {
        if (p_i_stat_copy->xfrcomp) {
            p_sdmmcp->State = READY;
            complete = 1;
            /* get response if cmd complete interrupt is masked */
            pControllerBuffer = (vuint_t *)&p_context->mmc4_reg->mm4_resp0;
            for (i = 0; i < 4; i++) {
                p_sdmmcp->CardReponse.pBuffer[i] = pControllerBuffer[i];
                /*              LOG_INFO(LOG_MOD_EMMC, "xfr0x%x   ", */
                /* p_sdmmcp->CardReponse.pBuffer[i]); */
            }
        }
    }

    /* Clear the interrupts */
    pMM4_I_STAT_U->mm4_i_stat_value =
            i_stat_copy;                 /* Clear the interrupt source. */
    i = pMM4_I_STAT_U->mm4_i_stat_value; /* Must make a dummy read to allow */
                                         /* interrupts to clear. */

    /* Handle State based interrupts XFRCOMP, BUFRDRDY, BUFWRRDY */

    if (p_sdmmcp->SDMA_Mode == SD_DMA_MODE_DISABLE) {
        /* Handle State based interrupts XFRCOMP, BUFRDRDY, BUFWRRDY */
        switch (p_sdmmcp->State) {
            case WRITE: {
                if (p_i_stat_copy->bufwrrdy) {
                    LOG_INFO(LOG_MOD_EMMC_ISR,
                             "MM4 ISR: write fifo, blk_cntl = 0x%x\n",
                             p_context->mmc4_reg->mm4_blk_cntl);
                    emmc_write_fifo(p_sdmmcp);
                }

                /* Are we done sending all of data? */
                if (p_sdmmcp->Trans.TransWordSize == p_sdmmcp->Trans.WordIndex)
                    p_sdmmcp->State = DATATRAN;
                break;
            }
            case READ: {
                if (p_i_stat_copy->bufrdrdy) {
                    LOG_INFO(LOG_MOD_EMMC_ISR,
                             "MM4 ISR: read fifo, blk_cntl = 0x%x\n",
                             p_context->mmc4_reg->mm4_blk_cntl);
                    emmc_read_fifo(p_sdmmcp);
                }

                /* Are we done sending all of data? */
                if (p_sdmmcp->Trans.TransWordSize == p_sdmmcp->Trans.WordIndex)
                    p_sdmmcp->State = DATATRAN;
                break;
            }
            case DATATRAN: {
                /* Wait for Transfer Complete Signal */
                LOG_INFO(LOG_MOD_EMMC_ISR,
                         "MM4 ISR: transfer complete, blk_cntl = 0x%x\n",
                         p_context->mmc4_reg->mm4_blk_cntl);
                if (p_i_stat_copy->xfrcomp) {
                    p_sdmmcp->State = READY;
                    complete = 1;
                    /* get response if cmd complete interrupt is masked */
                    pControllerBuffer =
                            (vuint_t *)&p_context->mmc4_reg->mm4_resp0;
                    for (i = 0; i < 4; i++)
                        p_sdmmcp->CardReponse.pBuffer[i] = pControllerBuffer[i];
                }
                break;
            }
            default:
                break;
        }
    }

    __asm volatile("dsb 0xF" ::: "memory");
    __asm volatile("isb 0xF" ::: "memory");

    p_sdmmcp->CardReponse.CommandComplete = complete;

    return 0;
}

/**
 * @brief Interpret eMMC command response based on response type
 *        Reads the response from the Controller buffer Registers to the
 *        Local buffer. According to the last command and response type it
 *        does the correct interpretation. There is also a timeout as the
 *        routine waits for the ISR to signal last command completion.
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param response_type Type of response expected (R1, R1B, R2, etc.)
 * @param response_time_out Timeout value in milliseconds
 * @return Error code (NO_ERROR on success, TIME_OUT_ERROR on timeout)
 */
uint_t emmc_interpret_response(p_sdmmc_properties_t p_sdmmcp,
                               uint_t response_type,
                               uint_t response_time_out)
{
    uint_t temp, temp2, temp3, tout; /* ElapsedMSecs; */
    uint_t retval = NO_ERROR;
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)
                    p_sdmmcp->pContext; /* Assign our context value */
    p_mm4_cmd_xfrmd_union pMM4_XFRMD;
    volatile unsigned int i;

    UNUSED(response_time_out);
    LOG_INFO(LOG_MOD_EMMC, "interpret response! \n");

    pMM4_XFRMD = (p_mm4_cmd_xfrmd_union)&p_context->mmc4_reg->mm4_cmd_xfrmd;
    p_sdmmcp->CardReponse.R1_RESP = 0;

    tout = 100000;
    tout = tout;
    while (!p_sdmmcp->CardReponse.CommandComplete && tout) {
        emmc_delay(1);
        tout--;
    }

    if (!p_sdmmcp->CardReponse.CommandComplete) {
        LOG_INFO(LOG_MOD_EMMC, " Time out! \n");
        retval = TIME_OUT_ERROR;
        return retval;
    }

    /* Read in the Buffers */
    switch (response_type) {
        case MMC_RESPONSE_NONE:
            break;
        case MMC_RESPONSE_R1:
            p_sdmmcp->CardReponse.R1_RESP = p_sdmmcp->CardReponse.pBuffer[0];

            LOG_INFO(LOG_MOD_EMMC,
                     "The received R1 response is %x\n",
                     p_sdmmcp->CardReponse.R1_RESP);

            break;
        case MMC_RESPONSE_R1B:
            p_sdmmcp->CardReponse.R1_RESP = p_sdmmcp->CardReponse.pBuffer[0];

            LOG_INFO(LOG_MOD_EMMC,
                     "The received R1B response is %x\n",
                     p_sdmmcp->CardReponse.R1_RESP);

            break;
        case MMC_RESPONSE_R2: /* This is for CID or CSD register */
        {
            if (pMM4_XFRMD->mm4_cmd_xfrmd_bits.cmd_idx == EMMC_CMD9) /* CSD */
            {
                /* Copy the CSD values from the buffer */
                for (i = 0; i < 4; i++)
                    p_sdmmcp->CardReg.CSD.CSD_VALUE[i] =
                            p_sdmmcp->CardReponse.pBuffer[i];

                /* Optionally we could record maximum block lengths from the
                 * CSD. */
                /* But some devices cheat and put incorrect values in this
                 * field. */
                /* Save off read Block Size, play it safe, for now hard code to
                 * 512 Bytes */
                p_sdmmcp->ReadBlockSize = HARD512BLOCKLENGTH;
                /* Save off Write Block Size */
                p_sdmmcp->WriteBlockSize = HARD512BLOCKLENGTH;

                /* Capture Erase Granularity. */
                if (p_sdmmcp->SD == XLLP_MMC) {
                    p_sdmmcp->EraseSize =
                            ((p_sdmmcp->CardReg.CSD.CSD_VALUE[1] >> 5) & 0x1F) +
                            1; /* Get ERASE_GRP_MULT */
                    p_sdmmcp->EraseSize *=
                            (((p_sdmmcp->CardReg.CSD.CSD_VALUE[1] >> 10) &
                              0x1F) +
                             1); /* Get ERASE_GRP_SIZE */
                    p_sdmmcp->EraseSize *= p_sdmmcp->WriteBlockSize;
                }

                /* Now calculate the capacity of this card */
                temp = ((p_sdmmcp->CardReg.CSD.CSD_VALUE[2] >> 16) &
                        0xF);     /* Get READ_BL_LEN */
                temp = 1 << temp; /* Now we have Max Block Length */
                temp2 = ((p_sdmmcp->CardReg.CSD.CSD_VALUE[1] >> 15) & 0x7) +
                        2; /* Get C_SIZE_MULT */
                temp2 = 1 << temp2;
                temp3 = ((p_sdmmcp->CardReg.CSD.CSD_VALUE[1] >> 30) &
                         0x3); /* Get C_SIZE */
                temp3 |= ((p_sdmmcp->CardReg.CSD.CSD_VALUE[2] & 0x3FF)
                          << 2); /* Get C_SIZE */
                temp3++;
                p_sdmmcp->CardCapacity =
                        temp3 * temp2 *
                        temp; /* Total Size of the card in Bytes */
            } else            /* Assume CID */
            {
                /* Copy the CID values from the buffer */
                for (i = 0; i < 4; i++)
                    p_sdmmcp->CardReg.CID.CID_VALUE[i] =
                            p_sdmmcp->CardReponse.pBuffer[i];

                /* Now capture the serial number from the CID - 32 bit number */
                if (p_sdmmcp->SD == XLLP_MMC) {
                    emmc_get_cid(p_sdmmcp);
                    p_sdmmcp->CardReg.CID.SerialNum =
                            (p_sdmmcp->CardReg.CID.CID_VALUE[0] >> 8) &
                            (0xFFFFFF);
                    p_sdmmcp->CardReg.CID.SerialNum |=
                            ((p_sdmmcp->CardReg.CID.CID_VALUE[1] & 0xFF) << 24);
                }
            }
            break;
        }
        case MMC_RESPONSE_R3: {
            p_sdmmcp->CardReg.OCR = p_sdmmcp->CardReponse.pBuffer[0];
            break;
        }
        case MMC_RESPONSE_R4: /* These modes are not supported by the driver */
        {
            break;
        }
        case MMC_RESPONSE_R5: {
            break;
        }
        case MMC_RESPONSE_R5B:
            break;
        case MMC_RESPONSE_R6: /* Publishes RCA for SD cards */
        {
            break;
        }
        case MMC_RESPONSE_R7: {
            break;
        }
    }

    return retval;
}

/**
 * @brief Send setup command to eMMC device
 *        Set up the registers of the controller to start the transaction to
 *        communicate to the card for setup related commands.
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param cmd Command index (see MMC specification)
 * @param cmd_type Command type
 * @param argument Command argument
 * @param res_type Expected response type
 * @return Error code (NO_ERROR on success, TIME_OUT_ERROR on timeout)
 */
uint_t emmc_send_setup_command(p_sdmmc_properties_t p_sdmmcp,
                               uint_t cmd,
                               uint_t cmd_type,
                               uint_t argument,
                               uint_t res_type,
                               uint8_t intr_flag)
{
    /* Assign our context value */
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)(p_sdmmcp->pContext);
    /*     unsigned int mm4_regaddr = (unsigned int)(pContext->mmc4_reg); */
    uint_t tout = 100;
    /* if current command is not CMD0, which is the first command in command */
    /* sequence, then we need to check command complete. */
    if (cmd != 0) {
        /* check if current command could be sent or not, check previous command
         */
        /* status */
        while (tout && !p_sdmmcp->CardReponse.CommandComplete) {
            emmc_delay(1);
            tout--;
        }
        /* ready to sent commands */
        /* No Response to the command yet */
        if (p_sdmmcp->CardReponse.CommandComplete)
            p_sdmmcp->CardReponse.CommandComplete = 0;
        else {
            unsigned int pre_cmdidx =
                    ((p_context->mmc4_reg->mm4_cmd_xfrmd) >> 24) & 0x3f;
            LOG_INFO(LOG_MOD_EMMC,
                     "pre_CMD%d timeout, stop sending CMD%d!\n",
                     pre_cmdidx,
                     cmd);
            return TIME_OUT_ERROR;
        }
    } else {
        p_sdmmcp->CardReponse.CommandComplete = 0;
    }
    p_sdmmcp->State = CMDSENT;

    p_cmd_descriptor p_cmd = &emmcsetup_cmd;

    p_cmd->pxfrcmd_struct->cmd_idx = cmd;

    p_cmd->pxfrcmd_struct->res_type = (res_type)&0x000000ff;
    p_cmd->pxfrcmd_struct->cmd_type = cmd_type;
    p_cmd->argument = argument;

    p_sdmmcp->Trans.RespType = res_type & 0x0000ff00;

    if (p_sdmmcp->Trans.RespType == MM4_RT_R3) {
        p_cmd->pxfrcmd_struct->crcchken = FALSE;
        p_cmd->pxfrcmd_struct->idxchken = FALSE;
    } else if (p_sdmmcp->Trans.RespType == MM4_RT_R2) {
        p_cmd->pxfrcmd_struct->crcchken = TRUE;
        p_cmd->pxfrcmd_struct->idxchken = FALSE;
    } else {
        p_cmd->pxfrcmd_struct->crcchken = TRUE;
        p_cmd->pxfrcmd_struct->idxchken = TRUE;
    }

    LOG_INFO(LOG_MOD_EMMC,
             "resp_type in g_context=0x%08X\n",
             p_sdmmcp->Trans.RespType);
    LOG_INFO(LOG_MOD_EMMC,
             "ready to send cmd %02d arg=0x%08x (resp_type=0x%02X)\n",
             cmd,
             argument,
             res_type);

    sdhc_send_command(p_sdmmcp, p_cmd);

    if (!intr_flag) {
        LOG_INFO(LOG_MOD_EMMC, "polling\n");
        tout = 10;
        while (p_sdmmcp->State != READY && p_sdmmcp->State != FAULT) {
            emmc_isr_bg(0);
            emmc_delay(1);
            tout--;
            if (tout == 0) {
                LOG_INFO(LOG_MOD_EMMC, "setup CMD%d timeout!\n", cmd);
                break;
            }
        }
    }
    return NO_ERROR;
}

/**
 * @brief Check eMMC card status using CMD13
 *        Gets the status of the card by issuing CMD 13. The return from
 *        the routine is based on a check against the expected value which is passed in.
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param r_1_resp_match Desired R1 response value to match
 * @param mask Mask for filtering status bits
 * @return Error code (NO_ERROR on success)
 */
uint_t emmc_check_card_status(p_sdmmc_properties_t p_sdmmcp,
                              uint_t r_1_resp_match,
                              uint_t mask,
                              uint8_t intr_flag)
{
    uint_t argument, cardStatus, retval = NO_ERROR;
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    /* send CMD13 to check the status of the card */
    sdhc_enable_cmd_interrupt(p_context, ENABLE);

    argument = p_sdmmcp->CardReg.RCA;
    retval = emmc_send_setup_command(p_sdmmcp,
                                     EMMC_CMD13,
                                     MM4_CMD_TYPE_NORMAL,
                                     argument,
                                     MM4_RT_R1 | MM4_48_RES, intr_flag);
    if (retval != NO_ERROR) {
        return retval;
    }
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

    /* Mask out undesired check bits */
    cardStatus = (p_sdmmcp->CardReponse.R1_RESP) & mask;

    if (cardStatus &
        URGENT_BKOPS) { /* Hynix engineer told to ingore this bit */
                        /* because write command will clear it. */
        cardStatus &= ~URGENT_BKOPS;
        LOG_INFO(LOG_MOD_EMMC, "Background operations needed.\n");
    }

    if ((cardStatus == r_1_resp_match) && (retval == NO_ERROR))
        return NO_ERROR;
    else if (cardStatus & 0x80) {
        LOG_INFO(LOG_MOD_EMMC, "switch error\n");
        return SDMMC_SWITCH_ERROR;
    } else {
        LOG_INFO(LOG_MOD_EMMC,
                 "check state error, state is suppose to be 0x%x, ",
                 r_1_resp_match);
        LOG_INFO(LOG_MOD_EMMC, " Current state is 0x%x.\n", cardStatus);
        return TIME_OUT_ERROR;
    }
}

/**
 * @brief Send CMD6 (SWITCH) command to eMMC device
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param cmd6_arg CMD6 argument for switching operation
 * @return Error code (NO_ERROR on success, SDMMC_SWITCH_ERROR on failure)
 */
uint_t emmc_send_cmd_6(p_sdmmc_properties_t p_sdmmcp, uint_t cmd6_arg, uint8_t intr_flag)
{
    unsigned int retval = 0, tout = 0, val = 0;
    p_mm4_sdmmc_context_t p_context;
    unsigned int addr;

    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    addr = (unsigned int)(unsigned long)(p_context->mmc4_reg);

    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD6,
                            MM4_CMD_TYPE_NORMAL,
                            cmd6_arg,
                            MM4_RT_R1 | MM4_RT_BUSY | MM4_48_RES_WITH_BUSY,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1B, 0x10);

    do {
        BFM_HOST_Bus_Read32((addr + 0x24), &val);
        LOG_INFO(LOG_MOD_EMMC, "check busy state:0x%08x\n", val);
    } while ((val & 0x00100000) == 0);

    tout = 10;
    while (tout) {
        retval = emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK,
                intr_flag); /* Make sure card is transfer mode */
        if ((retval == NO_ERROR) || (retval == SDMMC_SWITCH_ERROR))
            break;

        emmc_delay(10);
        tout--;
    }

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "set EXTCSD fail\n");
        retval = SDMMC_SWITCH_ERROR;
    }

    return retval;
}

/**
 * @brief Set host controller bus width
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param width Bus width setting (1-bit, 4-bit, or 8-bit)
 * @return Error code (NO_ERROR on success)
 */
uint_t emmc_set_host_bus_width(p_sdmmc_properties_t p_sdmmcp, int width)
{
    p_mm4_sdmmc_context_t p_context;
    p_mm4_cntl1 p_mm4_cntl;

    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    p_mm4_cntl = (p_mm4_cntl1)&p_context->mmc4_reg->mm4_cntl1;

    if (width == EMMC_DEVICEBW_SDR8B ||
        width == EMMC_DEVICEBW_DDR8B)      /* 8bit SDR or DDR */
        p_mm4_cntl->ex_data_width = 1;     /* Move to 8-bit mode. */
    else if (width == EMMC_DEVICEBW_SDR1B) /* 1bit dat[0] */
    {
        p_mm4_cntl->ex_data_width =
                0; /* buswidth is defined by data transfer width. */
        p_mm4_cntl->datawidth = 0; /* 1bit  DAT[0]. */
    } else if (width == EMMC_DEVICEBW_SDR4B ||
               width == EMMC_DEVICEBW_DDR4B) /* 4bit SDR or DDR */
    {
        p_mm4_cntl->ex_data_width =
                0; /* buswidth is defined by data transfer width. */
        p_mm4_cntl->datawidth = 1; /* 4bit. */
    }
    return NO_ERROR;
}

/**
 * @brief Set eMMC bus width for both device and host controller
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param width Bus width setting (2=8bit, 6=8bit DDR, etc.)
 * @return Error code (NO_ERROR on success, -1 on failure)
 */
uint_t emmc_set_bus_width(p_sdmmc_properties_t p_sdmmcp, int width, uint8_t intr_flag)
{
    mmc_cmd6_overlay cmd_6;

    uint_t retval = NO_ERROR;

    g_emmc_config.bus_width = (g_emmc_config.bus_width & 0xF0) | (uint8_t)width;

    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_WRITE_BYTE; /* Write Byte */
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;                         /* Don't Care */
    cmd_6.MMC_CMD6_Layout.Index =
            BUS_WIDTH_MMC_EXT_CSD_OFFSET; /* Choose Bus Width */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value =
            g_emmc_config.bus_width; /* Choose 8 bit mode. */

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits, intr_flag);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "CMD6 fail\n");
        return -1;
    }

    retval = emmc_set_host_bus_width(p_sdmmcp, width);
    return retval;
}

/**
 * @brief Extract and decode Card Identification (CID) information
 * @param p_sdmmcp Pointer to SDMMC properties structure
 */
void emmc_get_cid(p_sdmmc_properties_t p_sdmmcp)
{
#if 1
    unsigned int m_cmd_response[4];
    emmc_cid m_cid;
    m_cmd_response[0] = p_sdmmcp->CardReg.CID.CID_VALUE[0];
    m_cmd_response[1] = p_sdmmcp->CardReg.CID.CID_VALUE[1];
    m_cmd_response[2] = p_sdmmcp->CardReg.CID.CID_VALUE[2];
    m_cmd_response[3] = p_sdmmcp->CardReg.CID.CID_VALUE[3];

    /* ////////////////////////////////////////////////////// */
    /* decode m_cid fields: high 8 bits ignored */
    /* Note: card information is not used by this driver. If */
    /*       OEM asks for this, add an API. */
    /* ////////////////////////////////////////////////////// */

    m_cid.manufactureID =
            (unsigned char)(m_cmd_response[3] >> 16 & 0x00ff); /* MID */
    m_cid.rsvd1 = (m_cmd_response[3] >> 8 & 0xff);             /* CBX */
    m_cid.OEM = (m_cmd_response[3] & 0xff);                    /* OID */
    m_cid.pname[0] = (m_cmd_response[2] >> 24 & 0xff);         /* PNM */
    m_cid.pname[1] = (m_cmd_response[2] >> 16 & 0xff);
    m_cid.pname[2] = (m_cmd_response[2] >> 8 & 0xff);
    m_cid.pname[3] = (m_cmd_response[2] & 0xff);
    m_cid.pname[4] = (m_cmd_response[1] >> 24 & 0xff);
    m_cid.pname[5] = (m_cmd_response[1] >> 16 & 0xff);
    m_cid.revision = (m_cmd_response[1] >> 8 & 0xff); /* PRV */
    m_cid.serialNumber = (m_cmd_response[1] & 0xFF);  /* PSN */
    m_cid.serialNumber <<= 24;
    m_cid.serialNumber |= (m_cmd_response[0] >> 8 & 0xFFFFFF);
    m_cid.manufactureDate = (m_cmd_response[0] & 0xFF); /* MDT */

    LOG_INFO(LOG_MOD_EMMC, "\n CID:");
    LOG_INFO(LOG_MOD_EMMC,
             "\n %08x - %08x - %08x - %08x:",
             m_cmd_response[3],
             m_cmd_response[2],
             m_cmd_response[1],
             m_cmd_response[0]);
    LOG_INFO(LOG_MOD_EMMC, "\n Manufacture ID:0x%x", m_cid.manufactureID);
    LOG_INFO(LOG_MOD_EMMC, "\n Product name:%s", m_cid.pname);
    LOG_INFO(LOG_MOD_EMMC, "\n Serial Number:0x%x", m_cid.serialNumber);
#if 0
    /*      {
            unsigned short month,year;
            month = m_cid.manufactureDate>>4&0xF;
            year = (m_cid.manufactureDate&0x0F)+2013;    /* EXT_CSD_REV[192]> */
            LOG_INFO(LOG_MOD_EMMC,"\n month=%d, year=%d \n",month,year);
}
* /
#endif
   g_emmc_config.manufactureid = m_cid.manufactureID;
   g_emmc_config.serialnum = (m_cid.serialNumber & 0xFFFFFFFF);
#endif
}

/* ////////////////////////////////////////////////////////////////////// */
/*  */
/*  Get card CSD */
/* ////////////////////////////////////////////////////////////////////// */
/**
 * @brief Extract and decode Card Specific Data (CSD) information
 * @param p_sdmmcp Pointer to SDMMC properties structure containing card response
 */
void emmc_get_csd(p_sdmmc_properties_t p_sdmmcp)
{
#if 1
    /* unsigned short SDIO_Response[8]; */
    unsigned int m_cmd_response[4];
    sdio_csd m_csd;
    m_cmd_response[0] = p_sdmmcp->CardReponse.pBuffer[0];
    m_cmd_response[1] = p_sdmmcp->CardReponse.pBuffer[1];
    m_cmd_response[2] = p_sdmmcp->CardReponse.pBuffer[2];
    m_cmd_response[3] = p_sdmmcp->CardReponse.pBuffer[3];

    /* ////////////////////////////////////////////////////// */
    /* decode m_csd data */
    /* ////////////////////////////////////////////////////// */
    m_csd.structure = (m_cmd_response[3] >> 22) & 0x03;

    m_csd.dataReadAccessTime1 = (m_cmd_response[3] >> 8) & 0xFF;
    m_csd.dataReadAccessTime2 = (m_cmd_response[3]) & 0xFF;

    /* /////////////////////////////////////////////////////// */

    m_csd.maxDataTransferRate = (m_cmd_response[2] >> 24) & 0xFF;
    m_csd.cardCommandClass = (m_cmd_response[2] >> 12) & 0xFFF;
    /* m_csd.cardCommandClass <<= 4; */
    /* m_csd.cardCommandClass |= ((SDIO_Response[3] >> 12) & 0x000f); */

    m_csd.readBlockLength = (m_cmd_response[2] >> 8) & 0x0F;
    m_csd.partialReadFlag = (m_cmd_response[2] >> 7) & 0x01;
    ;
    m_csd.writeBlockMisalign = (m_cmd_response[2] >> 6) & 0x01;
    m_csd.readBlockMisalign = ((m_cmd_response[2] >> 5) & 0x0001);
    m_csd.DSR_implemented = ((m_cmd_response[2] >> 4) & 0x0001);
    /* 2 bit reserved */
    m_csd.deviceSize = (m_cmd_response[2]) & 0x03;
    m_csd.deviceSize <<= 10;
    m_csd.deviceSize |= (m_cmd_response[1] >> 22) & 0x3FF;

    /* ///////////////////////////////////////////////////////// */
    m_csd.maxreadCurrent_VddMin = (m_cmd_response[1] >> 19) & 0x07;
    m_csd.maxReadCurrent_VddMax = (m_cmd_response[1] >> 16) & 0x07;
    m_csd.maxWriteCurrent_VddMin = (m_cmd_response[1] >> 13) & 0x07;
    m_csd.maxWriteCurrent_VddMax = (m_cmd_response[1] >> 10) & 0x07;
    m_csd.deviceSizeMultiplier = (m_cmd_response[1] >> 7) & 0x07;
    m_csd.eraseBlockEnable = (m_cmd_response[1] >> 6) & 0x01; /* 1 bit */
    m_csd.eraseSectorSize = (m_cmd_response[1]) & 0x3F;
    ; /* 7 bits:6+1 */
    m_csd.eraseSectorSize <<= 6;
    m_csd.eraseSectorSize |= (m_cmd_response[0] >> 31) & 0x01;

    /* /////////////////////////////////////////////////////////// */
    m_csd.WP_GroupSize = (m_cmd_response[0] >> 24) & 0x7F; /* 7 bits */
    m_csd.WP_GroupEnable = (m_cmd_response[0] >> 23) & 0x01;
    /* 2 bit reserved */
    m_csd.writeSpeedFactor = (m_cmd_response[0] >> 18) & 0x07; /* 3 bits */
    m_csd.writeBlockLength = (m_cmd_response[0] >> 14) & 0x0F; /* 4 bits: */

    m_csd.partialWriteFlag = (m_cmd_response[0] >> 13) & 0x01; /* 1 bit */
    /* 5 bits reserved */
    m_csd.fileFormatGroup = (m_cmd_response[0] >> 7) & 0x01;
    m_csd.copyFlag = (m_cmd_response[0] >> 6) & 0x01;
    m_csd.WP_perm = (m_cmd_response[0] >> 5) & 0x01;
    m_csd.WP_temp = (m_cmd_response[0] >> 4) & 0x01;
    m_csd.fileFormat = (m_cmd_response[0] >> 2) & 0x03;
    ;
    /* CRC is ignored */
    g_emmc_config.wp_info &= 0x0000FFFF;
    g_emmc_config.wp_info |= (m_csd.WP_perm << 24) | (m_csd.WP_temp << 16);

#if 1 /* debug */
    {
        LOG_INFO(LOG_MOD_EMMC, "\n\n CSD: %d", p_sdmmcp->CardCapacity);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n %08x %08x %08x %08x:",
                 m_cmd_response[0],
                 m_cmd_response[1],
                 m_cmd_response[2],
                 m_cmd_response[3]);
        if (m_csd.structure == 0) {
            unsigned int mult = 1 << (m_csd.deviceSizeMultiplier + 2);
            unsigned int capacity = (m_csd.deviceSize + 1) * mult *
                                    (1 << m_csd.readBlockLength);
            /* LOG_INFO(LOG_MOD_EMMC,"SD Standard Capacity\n"); */
            LOG_INFO(LOG_MOD_EMMC,
                     "\n Device Size: %d = c_size(%d) x mult(%d) x blk_len(%d)",
                     capacity,
                     (m_csd.deviceSize + 1),
                     mult,
                     (1 << m_csd.readBlockLength));
            /* LOG_INFO(LOG_MOD_EMMC,"Device Size: %d B",capacity); */
            g_emmc_config.device_sector_count = capacity / 512;
        } else {
            /* v2.0 */
            m_csd.deviceSize = (m_cmd_response[1]) >> 8 & 0x03FFFFF;
            unsigned int capacity = (m_csd.deviceSize + 1) * 512;
            LOG_INFO(LOG_MOD_EMMC,
                     "\n detected CSD v2.0 SDHC csd_structure=%x",
                     m_csd.structure);
            LOG_INFO(LOG_MOD_EMMC, "\n Device Size: %d KB", capacity);
            /* LOG_INFO(LOG_MOD_EMMC,"SD High Capacity and Extended
             * Capacity\n");; */
            /* LOG_INFO(LOG_MOD_EMMC,"Device Size: %d KB\n",capacity); */
            g_emmc_config.device_sector_count = capacity * 2;
        }

        LOG_INFO(LOG_MOD_EMMC, "\n command class:%x", m_csd.cardCommandClass);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Access time(TAAC):unit=%d,value=%d",
                 m_csd.dataReadAccessTime1 & 0x07,
                 (m_csd.dataReadAccessTime1 & 0x78) >> 3);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Access time(NSAC):%d",
                 m_csd.dataReadAccessTime2);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Max transfer rate:%x",
                 m_csd.maxDataTransferRate);
        /*  LOG_INFO(LOG_MOD_EMMC,"\n Max transfer */
        /* rate:unit=%d,value=%d",m_csd.maxDataTransferRate&0x07,(m_csd.maxDataTransferRate&0x78)>>3);
         */
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Read block len:%d",
                 1 << m_csd.readBlockLength);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Write block len:%d",
                 1 << m_csd.writeBlockLength);
        LOG_INFO(LOG_MOD_EMMC,
                 "\n Erase sector size:%d",
                 m_csd.eraseSectorSize + 1);
        LOG_INFO(LOG_MOD_EMMC, "\n File format:%d", m_csd.fileFormat);
        LOG_INFO(LOG_MOD_EMMC, "\n DSR implemented:%d", m_csd.DSR_implemented);
    }
#endif
#endif
}

/**
 * @brief Identify and initialize eMMC card type
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @return Error code (NO_ERROR on success, error code on failure)
 */
unsigned int emmc_iden(p_sdmmc_properties_t p_sdmmcp, uint8_t tx_delay_sweep_flag, uint8_t intr_flag)
{
    /* Local Variables */
    uint_t any_error = 0;
    uint_t argument = 0;
    uint_t cnt = 0;
    /* Assign our context value */
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    /* Enable power,  pControllerVoltage will be returned to up-level function
     */
    /* for volatage checking. */
    /*     if(emmc_set_controller_voltage(pContext, vcc))
                EMMCHC_Vcc(vcc);
            else
                return SDMMC_DEVICE_VOLTAGE_NOT_SUPPORTED;
        */
    p_context->mmc4_reg->mm4_blk_cntl = 0;

    /* Check for High Capacity Cards First */
    /* Send CMD0 (GO_IDLE_STATE) to get card into idle state */

    LOG_INFO(LOG_MOD_EMMC,
             "send CMD0 (GO_IDLE_STATE) to get card into idle state\n");
    argument = MMC_CMD0_IDLE_ARGUMENT;
    any_error = emmc_send_setup_command(p_sdmmcp,
                                        EMMC_CMD0,
                                        MM4_CMD_TYPE_NORMAL,
                                        argument,
                                        MM4_RT_NONE | MM4_NO_RES,
                                        intr_flag);

    any_error += emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_NONE, 0x10);
    LOG_INFO(LOG_MOD_EMMC,
             "CMD0 (GO_IDLE_STATE) done. Error number is %d\n",
             any_error);

    p_sdmmcp->SD = XLLP_MMC;

    /* First time, pass NULL argument to get back values card is compatible with
     */
    /* Send appropriate CMD Sequence to Identify the type of card inserted */
    argument = 0;
    p_sdmmcp->CardReg.OCR = 0; /* Make sure to clear out OCR. */
    cnt = 0;
    do {
        LOG_INFO(LOG_MOD_EMMC, "Send EMMC_CMD1 to MMC card\n");
        any_error = emmc_send_setup_command(p_sdmmcp,
                                            EMMC_CMD1,
                                            MM4_CMD_TYPE_NORMAL,
                                            argument,
                                            MM4_RT_R3 | MM4_48_RES,
                                            intr_flag);
        if (any_error != NO_ERROR) {
#if 0
            char keych = 0;
            keych = get_char_timeout(10);
            if(keych == 'Q' || keych == 'q')
                return any_error;
#endif
            LOG_ERROR(LOG_MOD_EMMC, "EMMC_CMD1 send failed \n");
            return any_error;
        }
        any_error += emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R3, 0x10);

        /*      if (cnt<20) */
        argument = p_sdmmcp->CardReg.OCR | 0x40000000;
        /*      else */
        /*          argument = p_sdmmcp->CardReg.OCR; */

        LOG_INFO(LOG_MOD_EMMC, "CMD1 arg =0x%08X\n", argument);

        if (cnt > 10000)
            break;

        if (1 == tx_delay_sweep_flag) {
            cnt += 100;
            emmc_delay(1);
        } else
            cnt += 10;

    } while (((p_sdmmcp->CardReg.OCR & 0x80000000) != 0x80000000));

    if ((p_sdmmcp->CardReg.OCR & 0x80000000) != 0x80000000) {
        LOG_INFO(LOG_MOD_EMMC,
                 "ID Card: NOT_FOUND_ERROR,p_sdmmcp->CardReg.OCR =0x%X\n",
                 p_sdmmcp->CardReg.OCR);
        return NOT_FOUND_ERROR;
    }

    if (!(p_sdmmcp->CardReg.OCR & (MMC_OCR_VOLTAGE_ALL | SD_OCR_VOLTAGE_1_8))) {
        LOG_INFO(LOG_MOD_EMMC,
                 "device voltage not supported, p_sdmmcp->CardReg.OCR=0x%x\n",
                 p_sdmmcp->CardReg.OCR);
        return SDMMC_DEVICE_VOLTAGE_NOT_SUPPORTED;
    }

    /* Assign Access Mode. */
    if (p_sdmmcp->CardReg.OCR & OCR_ACCESS_MODE_MASK)
        p_sdmmcp->AccessMode = SECTOR_ACCESS;
    else
        p_sdmmcp->AccessMode = BYTE_ACCESS;

    LOG_INFO(LOG_MOD_EMMC, "CMD1 Card OCR=0x%08x \n", p_sdmmcp->CardReg.OCR);
    return NO_ERROR;
}

/**********************************************************
 *   EMMC_Init
 *      Initializes the inserted card
 *   Input:
 *     none
 *   Output:
 *      none
 *   Returns:
 *      WTP recoginized Success/Fail return code
 ***********************************************************/
/**
 * @brief Initialize eMMC card wrapper function
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_wrp_init(uint_t dma_mode, uint8_t bus_width, uint8_t tx_delay_sweep_flag,
                     uint8_t intr_flag, uint32_t base_address, uint8_t mi_mode,
                     uint8_t adma_rd_flag, uint8_t adma_wr_flag)
{
    LOG_INFO(LOG_MOD_GENERIC, "emmc_wrp_init >>> [dma_mode:%d][bus_width:%d][tx_delay_sweep_flag:%d]"
                "[intr_flag:%d][base:%x][mi_mode:%d][adma_rd_flag:%d][adma_wr_flag:%d]\n",
                dma_mode, bus_width, tx_delay_sweep_flag, intr_flag, base_address,
                mi_mode, adma_rd_flag, adma_wr_flag);
    uint_t argument, retval;
    /*    UINT_T controllervoltage; */
    volatile unsigned int i = 0;
    unsigned int *pExtCsd = (unsigned int *)malloc(512);

    p_mm4_sdmmc_context_t p_context;
    p_mm4_blk_cntl p_mm_4_blk_cntl;
    /* Initialize Flash Properties */

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    /* Must set MMC NUMBLK */
    p_mm_4_blk_cntl = (p_mm4_blk_cntl)&p_context->mmc4_reg->mm4_blk_cntl;
    p_mm_4_blk_cntl->blk_cnt = 1;
    p_mm_4_blk_cntl->xfr_blksz = 512; /* 512 byte */

    p_sdmmcp->SDMA_Mode = dma_mode;

    retval = emmc_iden(p_sdmmcp, tx_delay_sweep_flag, intr_flag);

    if (retval != NO_ERROR)
        return retval;
    LOG_INFO(LOG_MOD_EMMC, "identification done!\n");
    /* Set up State */
    p_sdmmcp->State = INITIALIZE;

    /* send CMD2 to get the CID numbers */
    argument = NO_ARGUMENT;
    for (i = 0; i < 4; i++) {
        p_sdmmcp->CardReponse.pBuffer[i] = 0x0;
    }
    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD2,
                            MM4_CMD_TYPE_NORMAL,
                            argument,
                            MM4_RT_R2 | MM4_136_RES,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R2, 0x100);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "CMD2: SDMMCInit Error Retval=0x%x \n", retval);
        return SDMMC_INITIALIZATION_ERROR;
    }

    emmc_get_cid(p_sdmmcp);

    p_sdmmcp->CardReg.RCA = p_sdmmcp->CardReg.CID.SerialNum & 0xFFFF0000;
    argument = p_sdmmcp->CardReg.RCA;
    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD3,
                            MM4_CMD_TYPE_NORMAL,
                            argument,
                            MM4_RT_R1 | MM4_48_RES,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "CMD3: SDMMCInit Error Retval=0x%x \n", retval);
        return SDMMC_INITIALIZATION_ERROR;
    }

    LOG_INFO(LOG_MOD_EMMC,
             "CID_SerialNum=%08x  RCA=0x%x \n",
             p_sdmmcp->CardReg.CID.SerialNum,
             p_sdmmcp->CardReg.RCA);

    /* send CMD13 to check the status of the card */
    retval = emmc_check_card_status(
             p_sdmmcp,
             0x700,
             R1_LOCKEDCARDMASK,
             intr_flag); /* Make sure card is stdby mode */
    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC,
                "CMD13: check status Error Retval=0x%x \n",
                retval);
        return SDMMC_INITIALIZATION_ERROR;
    }

    /* Send CMD 9 to retrieve the CSD */
    argument = p_sdmmcp->CardReg.RCA;
    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD9,
                            MM4_CMD_TYPE_NORMAL,
                            argument,
                            MM4_RT_R2 | MM4_136_RES,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R2, 0x100);

    emmc_get_csd(p_sdmmcp); /* KT added; print out CSD */

    /* send CMD7 to get card into transfer state */
    argument = p_sdmmcp->CardReg.RCA;
    LOG_INFO(LOG_MOD_EMMC,
             "Cmd%d Argument=%x  RCA=%x \n",
             EMMC_CMD7,
             argument,
             p_sdmmcp->CardReg.RCA);
    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD7,
                            MM4_CMD_TYPE_NORMAL,
                            argument,
                            MM4_48_RES_WITH_BUSY,
                            intr_flag);
    retval |= emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1B, 0x100);

    /* send CMD13 to check the status of the card */
    i = 0;
    while (i < 1000) {
        retval = emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK,
                intr_flag); /* Make sure card is transfer mode */
        if (retval == NO_ERROR)
            break;
        i++;
        delay_1ms(1);
    }

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC,
                 "CMD13: check status(after CMD7) Error Retval=0x%x \n",
                 retval);
        return SDMMC_INITIALIZATION_ERROR;
    }

    /* CMD 16 Set Block Length */
    argument = p_sdmmcp->ReadBlockSize;
    emmc_send_setup_command(
            p_sdmmcp, EMMC_CMD16, MM4_CMD_TYPE_NORMAL, argument, MM4_48_RES, intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

    /* Set the block length for the controller */
    p_context->mmc4_reg->mm4_blk_cntl = argument;

    /* Adjust Clock Speed to <=26MHz after identification. */
    /* For EMMC, the controll's PLL is NANDECCCLOCK clock/4. the output clock is
     */
    /* SDIO3PLL/(2*rate) if rate = 0, output clock is same with SDIO3PLL.. */
#if DEBUG_ASIC
    retval = emmc_change_clock(p_context, ENABLE, SDCLK_SEL_DIV_1024, base_address);
#endif
    retval = emmc_change_clock(p_context, ENABLE, 2, base_address);
    if (retval != NO_ERROR) {
        return SDMMC_INITIALIZATION_ERROR;
    }
    /* send CMD13 to check the status of the card */
    retval |= emmc_check_card_status(
            p_sdmmcp,
            0x900,
            R1_LOCKEDCARDMASK,
            intr_flag); /* Make sure card is stdby mode */
    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC,
                 "CMD13: check status(after changing clk) Error Retval=0x%x \n",
                 retval);
        return SDMMC_INITIALIZATION_ERROR;
    }

    /* Attempt to Increase Bus width */
    /* 3/16:  the following code is from APSE */

    retval = emmc_set_bus_width(p_sdmmcp, bus_width & 0x0F, intr_flag);

    if (retval != NO_ERROR) {
        return SDMMC_INITIALIZATION_ERROR;
    }

    /* Set up State, Ready for Data transfers */
    p_sdmmcp->State = READY;
    LOG_INFO(LOG_MOD_EMMC, "buff=0x%x\n", pExtCsd);

    emmc_read_ext_csd(pExtCsd, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);

    LOG_INFO(LOG_MOD_GENERIC, "emmc_wrp_init <<< [dma_mode:%d][bus_width:%d][tx_delay_sweep_flag:%d]"
                "[intr_flag:%d][base:%x][mi_mode:%d][adma_rd_flag:%d][adma_wr_flag:%d]\n",
                dma_mode, bus_width, tx_delay_sweep_flag, intr_flag, base_address,
                mi_mode, adma_rd_flag, adma_wr_flag);
    if (pExtCsd)
        free(pExtCsd);
    return NO_ERROR;
}

/**
 * @brief Send CMD12 to stop data transmission
 * @param p_sdmmcp Pointer to SDMMC properties structure
 */
void emmc_send_stop_command(p_sdmmc_properties_t p_sdmmcp, uint8_t intr_flag)
{
    /*    P_MM4_SDMMC_CONTEXT_T pContext; */
    /* Assign our context value */
    /*    pContext = (P_MM4_SDMMC_CONTEXT_T) p_sdmmcp->pContext; */

    /* Send a CMD 12 to stop transmissions. */
    emmc_send_setup_command(
            p_sdmmcp, EMMC_CMD12, MM4_CMD_TYPE_NORMAL, 0, MM4_48_RES_WITH_BUSY, intr_flag);
    emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
}

/**
 * @brief Get and decode card error state from R1 response
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @return Specific error code based on R1 response bits
 */
uint_t emmc_get_card_error_state(p_sdmmc_properties_t p_sdmmcp)
{
    LOG_INFO(LOG_MOD_EMMC,
             "EMMCGetCardErrorState:  p_sdmmcp->CardReponse.R1_RESP = 0x%x",
             p_sdmmcp->CardReponse.R1_RESP);

    if ((p_sdmmcp->CardReponse.R1_RESP & R1_SWITCH_ERROR) == R1_SWITCH_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_SWITCH_ERROR");
        return SDMMC_SWITCH_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ERASE_RESET_ERROR) ==
        R1_ERASE_RESET_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ERASE_RESET_ERROR");
        return SDMMC_ERASE_RESET_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_CIDCSD_OVERWRITE_ERROR) ==
        R1_CIDCSD_OVERWRITE_ERROR) {
        LOG_INFO(LOG_MOD_EMMC,
                 "EMMCGetCardErrorState:  "
                 "R1_CIDCSD_OVERWRITE_ERROR");
        return SDMMC_CIDCSD_OVERWRITE_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_OVERRUN_ERROR) ==
        R1_OVERRUN_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_OVERRUN_ERROR");
        return SDMMC_OVERRUN_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_UNDERUN_ERROR) ==
        R1_UNDERUN_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_UNDERUN_ERROR");
        return SDMMC_UNDERUN_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_CC_ERROR) == R1_CC_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_CC_ERROR");
        return SDMMC_CC_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ECC_ERROR) == R1_ECC_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ECC_ERROR");
        return SDMMC_ECC_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ILL_CMD_ERROR) ==
        R1_ILL_CMD_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ILL_CMD_ERROR");
        return SDMMC_ILL_CMD_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_COM_CRC_ERROR) ==
        R1_COM_CRC_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_COM_CRC_ERROR");
        return SDMMC_COM_CRC_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_LOCK_ULOCK_ERRROR) ==
        R1_LOCK_ULOCK_ERRROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_LOCK_ULOCK_ERRROR");
        return SDMMC_LOCK_ULOCK_ERRROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_LOCK_ERROR) == R1_LOCK_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_LOCK_ERROR");
        return SDMMC_LOCK_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_WP_ERROR) == R1_WP_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_WP_ERROR");
        return SDMMC_WP_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ERASE_PARAM_ERROR) ==
        R1_ERASE_PARAM_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ERASE_PARAM_ERROR");
        return SDMMC_ERASE_PARAM_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ERASE_SEQ_ERROR) ==
        R1_ERASE_SEQ_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ERASE_SEQ_ERROR");
        return SDMMC_ERASE_SEQ_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_BLK_LEN_ERROR) ==
        R1_BLK_LEN_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_BLK_LEN_ERROR");
        return SDMMC_BLK_LEN_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ADDR_MISALIGN_ERROR) ==
        R1_ADDR_MISALIGN_ERROR) {
        LOG_INFO(LOG_MOD_EMMC,
                 "EMMCGetCardErrorState:  "
                 "R1_ADDR_MISALIGN_ERROR");
        return SDMMC_ADDR_MISALIGN_ERROR;
    }
    if ((p_sdmmcp->CardReponse.R1_RESP & R1_ADDR_RANGE_ERROR) ==
        R1_ADDR_RANGE_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "EMMCGetCardErrorState:  R1_ADDR_RANGE_ERROR");
        return SDMMC_ADDR_RANGE_ERROR;
    }
    return SDMMC_GENERAL_ERROR;
}

/**
 * @brief Setup ADMA3 descriptor addresses
 * @param adma3_intgr_descp ADMA3 integrated descriptor address
 * @param adma3_desc_pair ADMA3 descriptor pair address
 */
void emmc_setup_adma_3_addr(uint_t adma3_intgr_descp, uint_t adma3_desc_pair)
{
    /* ADMA need to set its descriptor */
    p_adma_3_emmc_integrated_descp =
            (sdio_adma_desc_ptr)(unsigned long)(adma3_intgr_descp);
    p_adma_3_emmc_datacmd_descp_pair =
            (sdio_adma3_desc_pair_ptr)(unsigned long)(adma3_desc_pair);
    return;
}

#define EMMC_DMA_BOUNDARY 0x8000000
/********
if buf_addr+buf_size cross 128MB, return 1,
else return 0;
********/
/**
 * @brief Check if buffer crosses DMA boundary (128MB)
 * @param buf_addr Buffer address
 * @param buf_size Buffer size in bytes
 * @return 1 if crosses boundary, 0 otherwise
 */
uint_t emmc_check_cross_dma_boundary(char *buf_addr, uint_t buf_size)
{
    if ((unsigned long)buf_addr % EMMC_DMA_BOUNDARY + buf_size >
        EMMC_DMA_BOUNDARY)
        return 1;
    else
        return 0;
}

#define ADMA2_LENGTH_PER_DESC 0x8000
/**
 * @brief Handle ADMA2 descriptors crossing DMA boundary
 * @param p_dma Pointer to ADMA descriptor array
 * @param buff_base Buffer base address
 * @param buff_total_len Total buffer length
 * @return Number of descriptors created
 */
uint_t emmc_adma_2_cross_dma_boundary(sdio_adma_desc_ptr p_dma,
                                      uint_t buff_base,
                                      uint_t buff_total_len)
{
    uint_t buff_size, temp_buff_len;
    uint_t buf, desc_count = 0;

    buf = buff_base;
    buff_size = buff_total_len;

    while (emmc_check_cross_dma_boundary((char *)(unsigned long)buf,
                                         buff_size)) /* cross DMA boundary */
    {
        while (EMMC_DMA_BOUNDARY - buf % EMMC_DMA_BOUNDARY >
               ADMA2_LENGTH_PER_DESC) {
            memset(p_dma, 0, 8);
            p_dma->valid = 1;
            p_dma->end = 0;
            p_dma->interrupt = 0;

            p_dma->act1 = 0; /* Tran */
            p_dma->act2 = 1;

            p_dma->length = ADMA2_LENGTH_PER_DESC; /* 0x40 block or 0x8000Bytes
                                                      per descriptor */
            p_dma->addr = buf;

            buf += ADMA2_LENGTH_PER_DESC;
            buff_size -= ADMA2_LENGTH_PER_DESC;
            p_dma++;
            desc_count++;
        }

        temp_buff_len = EMMC_DMA_BOUNDARY - buf % EMMC_DMA_BOUNDARY;
        if (temp_buff_len > 0) {
            memset(p_dma, 0, 8);
            p_dma->valid = 1;
            p_dma->end = 0;
            p_dma->interrupt = 0;

            p_dma->act1 = 0; /* Tran */
            p_dma->act2 = 1;

            p_dma->length = temp_buff_len;
            p_dma->addr = buf;

            buf += temp_buff_len;
            buff_size -= temp_buff_len;
            p_dma++;
            desc_count++;
        }
    }

    /* don't cross DMA boundary */
    {
        while (buff_size >= ADMA2_LENGTH_PER_DESC) {
            memset(p_dma, 0, 8);

            p_dma->valid = 1;
            p_dma->end = 0;
            p_dma->interrupt = 0;

            p_dma->act1 = 0; /* Tran */
            p_dma->act2 = 1;

            p_dma->length =
                    ADMA2_LENGTH_PER_DESC; /* 0x40 block per descriptor */
            p_dma->addr = buf;

            if (buff_size == ADMA2_LENGTH_PER_DESC)
                p_dma->end = 1;

            buf += ADMA2_LENGTH_PER_DESC;
            buff_size -= ADMA2_LENGTH_PER_DESC;

            p_dma++;
            desc_count++;
        }

        if (buff_size > 0) {
            memset(p_dma, 0, 8);

            p_dma->valid = 1;
            p_dma->end = 1;
            p_dma->interrupt = 0;

            p_dma->act1 = 0; /* Tran */
            p_dma->act2 = 1;

            p_dma->length = buff_size; /* 0x40 block per descriptor */
            p_dma->addr = buf;

            p_dma++;
            desc_count++;
        }
    }
    LOG_INFO(LOG_MOD_EMMC, "\n ADMA2 setup for %d descriptor. ", desc_count);
    return desc_count;
}

/**
 * @brief Fill ADMA3 descriptor pairs for command and data transfer
 * @param p_adma_3_desc_pair Pointer to ADMA3 descriptor pair array
 * @param p_cmd Pointer to command descriptor structure
 * @return Number of descriptor pairs created
 */
uint_t emmc_fill_adma_3_desc_pair(sdio_adma3_desc_pair_ptr p_adma_3_desc_pair,
                                  p_cmd_descriptor p_cmd)
{
    mm4_cmd_xfrmd_union xfrmd;
    uint_t desc_count = 0, buf, buff_total_len;

    /* command descriptor:block count */
    p_adma_3_desc_pair->valid = 1;
    p_adma_3_desc_pair->end = 0;
    p_adma_3_desc_pair->interrupt = 0;
    p_adma_3_desc_pair->act0 = 1;
    p_adma_3_desc_pair->act1 = 0;
    p_adma_3_desc_pair->act2 = 0;
    p_adma_3_desc_pair->resvered = 0;
    p_adma_3_desc_pair->length = 0;
    p_adma_3_desc_pair->addr = p_cmd->block_cnt;
    /* command descriptor:block size */
    p_adma_3_desc_pair++;
    desc_count++;
    p_adma_3_desc_pair->valid = 1;
    p_adma_3_desc_pair->end = 0;
    p_adma_3_desc_pair->interrupt = 0;
    p_adma_3_desc_pair->act0 = 1;
    p_adma_3_desc_pair->act1 = 0;
    p_adma_3_desc_pair->act2 = 0;
    p_adma_3_desc_pair->resvered = 0;
    p_adma_3_desc_pair->length = 0;
    p_adma_3_desc_pair->addr = p_cmd->block_size;
    /* command descriptor:argument */
    p_adma_3_desc_pair++;
    desc_count++;
    p_adma_3_desc_pair->valid = 1;
    p_adma_3_desc_pair->end = 0;
    p_adma_3_desc_pair->interrupt = 0;
    p_adma_3_desc_pair->act0 = 1;
    p_adma_3_desc_pair->act1 = 0;
    p_adma_3_desc_pair->act2 = 0;
    p_adma_3_desc_pair->resvered = 0;
    p_adma_3_desc_pair->length = 0;
    p_adma_3_desc_pair->addr = p_cmd->argument;
    /* command descriptor:command+transfer mode */
    p_adma_3_desc_pair++;
    desc_count++;
    /*************************/
    /*    LOG_INFO(LOG_MOD_EMMC, "cmd:addr= 0x%x, 0x%x\n",  &EMMCdataCMD, */
    /* *(pCMD->pxfrcmd_struct)); */

    xfrmd.mm4_cmd_xfrmd_bits.dma_en = p_cmd->pxfrcmd_struct->dma_en;
    xfrmd.mm4_cmd_xfrmd_bits.blkcbten = p_cmd->pxfrcmd_struct->blkcbten;
    xfrmd.mm4_cmd_xfrmd_bits.autocmden = p_cmd->pxfrcmd_struct->autocmden;
    xfrmd.mm4_cmd_xfrmd_bits.dxfrdir = p_cmd->pxfrcmd_struct->dxfrdir;
    xfrmd.mm4_cmd_xfrmd_bits.ms_blksel = p_cmd->pxfrcmd_struct->ms_blksel;
    xfrmd.mm4_cmd_xfrmd_bits.chk_resp_type =
            p_cmd->pxfrcmd_struct->chk_resp_type;
    xfrmd.mm4_cmd_xfrmd_bits.chk_resp_en = p_cmd->pxfrcmd_struct->chk_resp_en;
    xfrmd.mm4_cmd_xfrmd_bits.chk_resp_int_en =
            p_cmd->pxfrcmd_struct->chk_resp_int_en;
    xfrmd.mm4_cmd_xfrmd_bits.reserved2 = p_cmd->pxfrcmd_struct->reserved2;
    xfrmd.mm4_cmd_xfrmd_bits.res_type = p_cmd->pxfrcmd_struct->res_type;
    xfrmd.mm4_cmd_xfrmd_bits.reserved3 = p_cmd->pxfrcmd_struct->reserved3;
    xfrmd.mm4_cmd_xfrmd_bits.crcchken = p_cmd->pxfrcmd_struct->crcchken = 0;
    xfrmd.mm4_cmd_xfrmd_bits.idxchken = p_cmd->pxfrcmd_struct->idxchken = 0;
    xfrmd.mm4_cmd_xfrmd_bits.dpsel = p_cmd->pxfrcmd_struct->dpsel;
    xfrmd.mm4_cmd_xfrmd_bits.cmd_type = p_cmd->pxfrcmd_struct->cmd_type;
    xfrmd.mm4_cmd_xfrmd_bits.cmd_idx = p_cmd->pxfrcmd_struct->cmd_idx;
    xfrmd.mm4_cmd_xfrmd_bits.reserved4 = p_cmd->pxfrcmd_struct->reserved4;
    LOG_INFO(LOG_MOD_EMMC,
             "\n Sending command: xfrmd = 0x%x-0x%x",
             xfrmd.mm4_cmd_xfrmd_value,
             *(p_cmd->pxfrcmd_struct));
    /********************/
    p_adma_3_desc_pair->valid = 1;
    p_adma_3_desc_pair->end = 0; /* CDEnd==1 for no data transfer command */
    p_adma_3_desc_pair->interrupt = 0;
    p_adma_3_desc_pair->act0 = 1;
    p_adma_3_desc_pair->act1 = 0;
    p_adma_3_desc_pair->act2 = 0;
    p_adma_3_desc_pair->resvered = 0;
    p_adma_3_desc_pair->length = 0;
    p_adma_3_desc_pair->addr = xfrmd.mm4_cmd_xfrmd_value;
    /* ADMA2 descriptor */
    p_adma_3_desc_pair++;
    desc_count++;

    buf = p_cmd->sdma_addr;
    buff_total_len = p_cmd->block_cnt * p_cmd->block_size;
    desc_count += emmc_adma_2_cross_dma_boundary(
            (sdio_adma_desc_ptr)p_adma_3_desc_pair, buf, buff_total_len);

    return desc_count;
}

/**
 * @brief Fill ADMA3 integrated descriptor
 * @param p_adma_3_intgr_desc Pointer to ADMA3 integrated descriptor
 * @param pAdma3_desc_pair Pointer to ADMA3 descriptor pair
 * @param end_flag End flag for descriptor chain
 * @return Always returns 0
 */
int emmc_fill_adma_3_integrated_desc(
        sdio_adma3_integrated_desc_ptr p_adma_3_intgr_desc,
        sdio_adma3_desc_pair_ptr pAdma3_desc_pair,
        int end_flag)
{
    /* ADMA3 integrated descriptor */
    p_adma_3_intgr_desc->valid = 1;
    p_adma_3_intgr_desc->end = end_flag ? 1 : 0;
    p_adma_3_intgr_desc->interrupt = 0;
    p_adma_3_intgr_desc->act0 = 1;
    p_adma_3_intgr_desc->act1 = 1;
    p_adma_3_intgr_desc->act2 = 1;
    p_adma_3_intgr_desc->resvered = 0;
    p_adma_3_intgr_desc->length = 0;
    p_adma_3_intgr_desc->addr = (unsigned int)(unsigned long)pAdma3_desc_pair;
    return 0;
}

/**
 * @brief Setup ADMA3 configuration for data transfer
 * @param p_sdcxt Pointer to SDMMC context structure
 * @param p_cmd Pointer to command descriptor
 */
void emmc_setup_adma_3(p_mm4_sdmmc_context_t p_sdcxt, p_cmd_descriptor p_cmd)
{
    /*    unsigned int buf, buff_total_len; */
    sdio_adma3_desc_pair_ptr p_adma_3_pair;
    sdio_adma3_integrated_desc_ptr p_adma_3_intgr_desc;
    p_mm4_sdmmc_t p_sdreg;
    /* MM4_CMD_XFRMD_UNION xfrmd; */

    p_sdreg = (p_mm4_sdmmc_t)(p_sdcxt->mmc4_reg);

    sd_host_v_4_enable(p_sdcxt, ENABLE);
    p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_AUTO;
    p_cmd->pxfrcmd_struct->dma_en = 1;
    p_cmd->pxfrcmd_struct->blkcbten = (p_cmd->block_cnt > 0) ? TRUE : FALSE;

    p_cmd->pxfrcmd_struct->ms_blksel = (p_cmd->block_cnt > 1)
                                               ? MM4_MULTI_BLOCK_TRAN
                                               : MM4_SINGLE_BLOCK_TRAN;
    p_cmd->pxfrcmd_struct->chk_resp_int_en = 0;
    p_cmd->pxfrcmd_struct->chk_resp_en = 0;
    p_cmd->pxfrcmd_struct->chk_resp_type = 0;

    /*    if( pCMD->pxfrcmd_struct->autocmden == MM4_AUTO_CMD_23) */
    p_sdreg->mm4_acmd12_er |= (1 << 27); /* enable auto cmd23, 0x3E.bit11 */

    sdhc_dma_select(p_sdcxt,
                    SD_DMA_MODE_ADMA3); /* dma select=11b 32bit ADMA3 */

    p_adma_3_pair = p_adma_3_emmc_datacmd_descp_pair;

    emmc_fill_adma_3_desc_pair(p_adma_3_pair, p_cmd);

    /* ADMA3 integrated descriptor */
    p_adma_3_intgr_desc = p_adma_3_emmc_integrated_descp;

    emmc_fill_adma_3_integrated_desc(
            p_adma_3_intgr_desc, p_adma_3_emmc_datacmd_descp_pair, 1);
}

/**
 * @brief Setup ADMA descriptor addresses for TX and RX
 * @param adma_tx ADMA transmit descriptor address
 * @param adma_rx ADMA receive descriptor address
 */
void emmc_setup_admaaddr(uint_t adma_tx, uint_t adma_rx)
{
    /* ADMA need to set its descriptor */
    p_adma_emmc_tx = (sdio_adma_desc_ptr)(ulong)(adma_tx);
    p_adma_emmc_rx = (sdio_adma_desc_ptr)(ulong)(adma_rx);
    return;
}

/**
 * @brief Setup ADMA2 descriptors for data transfer
 * @param adma_dir Direction (0=TX, 1=RX)
 * @param blocks Number of blocks to transfer
 * @param buffer Buffer address for data transfer
 */
void emmc_setup_adma(int adma_dir, int blocks, unsigned int buffer)
{
    unsigned int buf, buff_size;
    sdio_adma_desc_ptr p_dma;
    p_mm4_sdmmc_t p_sdreg;

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    p_mm4_sdmmc_context_t p_sdcxt = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    p_sdreg = (p_mm4_sdmmc_t)(p_sdcxt->mmc4_reg);

    if (adma_dir == 0) {
        p_dma = p_adma_emmc_tx;
        buf = buffer;
        p_sdreg->mm4_adma_system_address[0] =
                (vuint32_t)(ulong)(p_adma_emmc_tx);
    } else {
        p_dma = p_adma_emmc_rx;
        buf = buffer;
        p_sdreg->mm4_adma_system_address[0] =
                (vuint32_t)(ulong)(p_adma_emmc_rx);
    }
    LOG_INFO(LOG_MOD_EMMC,
             "\n ADMA2 setup descriptor at 0x%08x and buffer at 0x%08x. ",
             (unsigned long)p_dma,
             buf);

    buff_size = blocks * 0x200;
    emmc_adma_2_cross_dma_boundary(p_dma, buf, buff_size);

    /* pSDREG->mm4_adma_system_address[0]=pADma_Tx; */
    /*  DMA select */
    sdhc_dma_select(p_sdcxt,
                    SD_DMA_MODE_ADMA2); /* dma select=10b 32bit ADMA2 */
}

/**
 * @brief Send data command to eMMC card with DMA setup
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param p_cmd Pointer to command descriptor
 * @param blk_cnt Number of blocks to transfer
 * @param argument Command argument (device address)
 * @param cmd_idx Command index
 * @param data_direction Data transfer direction (read/write)
 * @param res_type Expected response type
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_send_data_command(p_sdmmc_properties_t p_sdmmcp,
                              p_cmd_descriptor p_cmd,
                              uint_t blk_cnt,
                              uint_t argument,
                              uint_t cmd_idx,
                              uint_t data_direction,
                              uint_t res_type,
                              uint8_t intr_flag)
{
    /* Assign our context value */
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    uint_t tout = 100;
    unsigned int mm4_regaddr = (unsigned int)(ulong)(p_context->mmc4_reg);
    LOG_INFO(LOG_MOD_EMMC,
             "mm4_reg address got in senddatacommand is: 0x%08x\n",
             mm4_regaddr);
    /* if current command is not CMD0, which is the first command in command */
    /* sequence, then we need to check command complete. */
    if (cmd_idx != 0) {
        /* check if current command could be sent or not, check previous command
         */
        /* status */
        while (tout && !p_sdmmcp->CardReponse.CommandComplete) {
            emmc_delay(1);
            tout--;
        }

        /* ready to sent commands */
        /* No Response to the command yet */
        if (p_sdmmcp->CardReponse.CommandComplete)
            p_sdmmcp->CardReponse.CommandComplete = 0;
        else {
            unsigned int pre_cmdidx =
                    ((p_context->mmc4_reg->mm4_cmd_xfrmd) >> 24) & 0x3f;
            LOG_INFO(LOG_MOD_EMMC,
                     "SD CMD%d timeout, stop sending CMD%d!\n",
                     pre_cmdidx,
                     cmd_idx);
            return TIME_OUT_ERROR;
        }
    } else {
        p_sdmmcp->CardReponse.CommandComplete = 0;
    }

    /* set internal STATE machine state */
    p_sdmmcp->State = (data_direction == MM4_HOST_TO_CARD_DATA) ? WRITE : READ;

    /* block size, count information 0x4 */
    p_cmd->block_cnt = blk_cnt;

    /* command argument 0x8 */
    p_cmd->argument = argument;

    /* xfrcmd information 0xc */
    if (!p_sdmmcp->SDMA_Mode) {
        p_cmd->pxfrcmd_struct->dma_en = FALSE;
        p_cmd->sdma_buf_bdry = 0x0;
    } else {
        p_cmd->pxfrcmd_struct->dma_en = TRUE;
        p_cmd->sdma_buf_bdry = MM4_512_HOST_DMA_BDRY; /* 0x7--512KB */
    }

    p_cmd->pxfrcmd_struct->blkcbten = (blk_cnt > 0) ? TRUE : FALSE;
    p_cmd->pxfrcmd_struct->dxfrdir = data_direction;
    p_cmd->pxfrcmd_struct->ms_blksel =
            (blk_cnt > 1) ? MM4_MULTI_BLOCK_TRAN : MM4_SINGLE_BLOCK_TRAN;
    p_cmd->pxfrcmd_struct->res_type = (res_type)&0x000000ff;
    p_cmd->pxfrcmd_struct->cmd_idx = cmd_idx;

    /* used for response parse in interpret response function */
    /* in SD_ISR */
    p_sdmmcp->Trans.RespType = (res_type & 0xff00);
    LOG_INFO(LOG_MOD_EMMC,
             "resp_type in g_context=0x%08X\n",
             p_sdmmcp->Trans.RespType);

    LOG_INFO(LOG_MOD_EMMC,
             "ready to send cmd %02d arg=0x%08x (resp_type=0x%02X)\n",
             cmd_idx,
             argument,
             res_type);

    /*    DisableIRQ(); */

    VELOCE_TRIG(TRIG_DMA | 0x0001);

    sdhc_enable_xfr_interrupt(p_context, ENABLE);
    if (p_sdmmcp->SDMA_Mode == SD_DMA_MODE_ADMA3) {
        BFM_HOST_Bus_Write32(mm4_regaddr + 0x78,
                             (uint_t)(ulong)p_adma_3_emmc_integrated_descp);
    } else
        sdhc_send_command(p_sdmmcp, p_cmd);

    /*    EnableIRQ(); */
    /* polling status if PIO modes */
    if (!intr_flag) {
        LOG_INFO(LOG_MOD_EMMC, "polling\n");
        tout = blk_cnt * 0x200;
        while (p_sdmmcp->State != READY && p_sdmmcp->State != FAULT) {
            emmc_isr_bg(0);
            emmc_delay(1);
            tout--;
            if (tout == 0) {
                LOG_INFO(LOG_MOD_EMMC, "data CMD%d timeout!\n", cmd_idx);
                break;
            }
        }
    }
    return NO_ERROR;
}

uint_t emmc_data_block(p_sdmmc_properties_t p_sdmmcp, p_cmd_descriptor p_cmd, uint8_t intr_flag,
                       uint8_t mi_mode, uint8_t adma_rd_flag, uint8_t adma_wr_flag)
{
    uint_t retval = NO_ERROR;
    uint_t resp = MM4_RT_R1 | p_cmd->pxfrcmd_struct->res_type;
    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    if (p_sdmmcp->SDMA_Mode != SD_DMA_MODE_DISABLE) {
        if (p_sdmmcp->SDMA_Mode == SD_DMA_MODE_ADMA3) {
            emmc_setup_adma_3(p_context, p_cmd);
        } else if (p_sdmmcp->SDMA_Mode == SD_DMA_MODE_ADMA2) /* for ADMA2 */
        {
            if (((adma_rd_flag == 1) &&
                 (p_cmd->pxfrcmd_struct->dxfrdir == MM4_CARD_TO_HOST_DATA)) ||
                ((adma_wr_flag == 1) &&
                 (p_cmd->pxfrcmd_struct->dxfrdir == MM4_HOST_TO_CARD_DATA))) {
                emmc_setup_adma(p_cmd->pxfrcmd_struct->dxfrdir,
                                p_cmd->block_cnt,
                                p_cmd->sdma_addr);
                p_cmd->pxfrcmd_struct->blkcbten = FALSE;
                p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_23;
            }
        } else                                /* regular SDMA operation */
            sdhc_dma_select(p_context, 0x00); /* set DMA to SDMA */
    }

    if (SD_DMA_MODE_SDMA == p_sdmmcp->SDMA_Mode)
        sd_host_v_4_enable(p_context, DISABLE); /* VER4=0 */
    else if (SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode)
        sd_host_v_4_enable(p_context, ENABLE); /* VER4=1 */

    if ((p_cmd->pxfrcmd_struct->cmd_idx == EMMC_CMD25) ||
        (p_cmd->pxfrcmd_struct->cmd_idx == EMMC_CMD18)) {
        if (MM4_AUTO_CMD_DIS == p_cmd->pxfrcmd_struct->autocmden) {
            emmc_send_setup_command(p_sdmmcp,
                                    EMMC_CMD23,
                                    MM4_CMD_TYPE_NORMAL,
                                    p_sdmmcp->Trans.NumBlocks,
                                    MM4_RT_R1 | MM4_48_RES,
                                    intr_flag);
            if (9 != mi_mode)
                retval = emmc_interpret_response(
                        p_sdmmcp, MMC_RESPONSE_R1, 0x100);
        }
    }

    /* only need xfer interrupt */
    /* disable command complete command */
    if (SD_DMA_MODE_ADMA3 != p_sdmmcp->SDMA_Mode)
        sdhc_enable_cmd_interrupt(p_context, DISABLE);

    LOG_INFO(LOG_MOD_EMMC,
             "MULTI_BLOCK %s Transfer, block cnt is 0x%x\n ",
             (p_cmd->pxfrcmd_struct->dxfrdir == MM4_CARD_TO_HOST_DATA)
                     ? "READ"
                     : "WRITE",
             p_cmd->block_cnt);
    LOG_INFO(LOG_MOD_EMMC,
             "MULTI_BLOCK Transfer, mem location is 0x%x\n ",
             p_cmd->sdma_addr);
    LOG_INFO(LOG_MOD_EMMC,
             "MULTI_BLOCK Transfer, device lcation is 0x%x\n ",
             p_cmd->argument);
    retval = emmc_send_data_command(p_sdmmcp,
                                    p_cmd,
                                    p_cmd->block_cnt,
                                    p_cmd->argument,
                                    p_cmd->pxfrcmd_struct->cmd_idx,
                                    p_cmd->pxfrcmd_struct->dxfrdir,
                                    resp,
                                    intr_flag);

    return retval;
}

/**
 * @brief Check if eMMC device is ready for data transfer
 * @return Error code (NO_ERROR if ready, error code if not ready)
 */
uint_t emmc_check_device_ready(uint8_t intr_flag)
{
    uint_t result = 0xFFFF;
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    int tout = 1000;

    while (result != NO_ERROR && (tout > 0)) {
        emmc_delay(1);
        tout--;
        BFM_HOST_Bus_Read32((unsigned int)(ulong)(p_emmcctrl) + 0x24,
                            &result);
        if ((result & 0x307) == 0) {
            result = emmc_check_card_status(
                    p_sdmmcp,
                    0x900,
                    R1_LOCKEDCARDMASK,
                    intr_flag); /* Make sure card is transfer mode */
            if (result == TIME_OUT_ERROR)
                tout -= 10;
        }
    }
    return result;
}

/**
 * @brief Read blocks from eMMC device
 * @param flash_offset Flash offset address to read from
 * @param local_buffer Local buffer to store read data
 * @param size Size of data to read in bytes
 * @param ACMD12 Auto CMD12 enable flag
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_read_blk(long long flash_offset,
                     unsigned char *local_buffer,
                     long long size,
                     int ACMD12,
                     uint8_t intr_flag,
                     uint8_t mi_mode,
                     uint8_t adma_rd_flag,
                     uint8_t adma_wr_flag)
{
    LOG_INFO(LOG_MOD_EMMC, "emmc_read_blk >>>[size:%lld][intr_flag:%d][mi_mode:%d][adma_rd_flag:%d][adma_wr_flag:%d] \n",
                    size, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);
    uint_t retval = NO_ERROR;
    uint_t tout = 1000;

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_cmd_descriptor p_cmd = &emmcdata_cmd;

    /* Make sure State is correct */
    if (p_sdmmcp->State != READY)
        return SDMMC_DEVICE_NOT_READY_ERROR;

    /* Set up State */
    p_sdmmcp->State = READ;

    /* Does the start/end addresses align on Block Boundries? Probably not,
     * record */
    /* discard bytes */
    p_sdmmcp->Trans.card_address = flash_offset;
    p_sdmmcp->Trans.StartDiscardWords = flash_offset % p_sdmmcp->ReadBlockSize;

    if (((flash_offset + size) % p_sdmmcp->ReadBlockSize) == 0)
        p_sdmmcp->Trans.EndDiscardWords = 0;
    else
        p_sdmmcp->Trans.EndDiscardWords =
                p_sdmmcp->ReadBlockSize -
                ((flash_offset + size) % p_sdmmcp->ReadBlockSize);

    p_sdmmcp->Trans.NumBlocks =
            ((long long)p_sdmmcp->Trans.EndDiscardWords +
             (long long)p_sdmmcp->Trans.StartDiscardWords + size) /
            p_sdmmcp->ReadBlockSize;
    p_sdmmcp->Trans.TransWordSize =
            p_sdmmcp->Trans.NumBlocks * p_sdmmcp->ReadBlockSize /
            4; /* Total Transfer Size including pre and post bytes */

    /* Convert to # of words */
    p_sdmmcp->Trans.StartDiscardWords /= 4;
    p_sdmmcp->Trans.EndDiscardWords /= 4;

    p_sdmmcp->Trans.LocalAddr = (uint_t)(ulong)(local_buffer);
    p_sdmmcp->Trans.WordIndex = 0; /* Stores Index of Current read position */
    p_sdmmcp->Trans.SDMABLKBDRY = EMMC_HOST_DMA_BOUNDARY[MM4_512_HOST_DMA_BDRY];
    //p_sdmmcp->Trans.DMAIntAddr = DDR_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);
    p_sdmmcp->Trans.DMAIntAddr =  p_sdmmcp->Trans.LocalAddr;

    if (SD_DMA_MODE_SDMA == p_sdmmcp->SDMA_Mode ||
        SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode)
        emmc_update_next_sdma_addr(p_sdmmcp);

    /* fill in CMD descriptor */
    if (p_sdmmcp->AccessMode == SECTOR_ACCESS)
        flash_offset /= HARD512BLOCKLENGTH; /* In sector mode addressing; all
                                               addresses need to */
                                            /* be specified as block offsets. */

    p_cmd->argument = flash_offset;
    /*p_cmd->sdma_addr = DDR_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);*/
    p_cmd->sdma_addr = p_sdmmcp->Trans.LocalAddr;
    p_cmd->block_cnt = p_sdmmcp->Trans.NumBlocks;
    p_cmd->block_size = HARD512BLOCKLENGTH;
    LOG_INFO(LOG_MOD_EMMC,
             "sdma_addr = 0x%x, block =%d\n",
             p_cmd->sdma_addr,
             p_cmd->block_cnt);
    /* fill in Response type */
    /* all data transfter use R1 response, which is 48bit */
    p_cmd->pxfrcmd_struct->res_type = MM4_48_RES;
    p_cmd->pxfrcmd_struct->blkcbten = TRUE;

    if (p_sdmmcp->Trans.NumBlocks == 1) {
        /*            Retval = EMMC_ReadOneBlock(); */
        /* single block transfer */
        /* single block read, will normalize sd data transfer later */
        p_cmd->pxfrcmd_struct->cmd_idx = EMMC_CMD17;
        p_cmd->pxfrcmd_struct->dxfrdir = MM4_CARD_TO_HOST_DATA;
        p_cmd->pxfrcmd_struct->ms_blksel = MM4_SINGLE_BLOCK_TRAN;
    } else /* multiple blocks */
    {
        /*            Retval = EMMC_ReadBlocks(); */
        p_cmd->pxfrcmd_struct->cmd_idx = EMMC_CMD18;
        p_cmd->pxfrcmd_struct->dxfrdir = MM4_CARD_TO_HOST_DATA;
        p_cmd->pxfrcmd_struct->ms_blksel = MM4_MULTI_BLOCK_TRAN;
    }

    if (ACMD12) {
        p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_12;
    } else
        p_cmd->pxfrcmd_struct->autocmden =
                MM4_AUTO_CMD_DIS; /* auto CMD23 cannot be used with SDMA */

    if (9 == mi_mode)
        p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_12;

    retval = emmc_data_block(p_sdmmcp, p_cmd, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);

    if (9 != mi_mode) {
        /* Wait for the Read to Complete */
        while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY) &&
               tout) {
            if (retval != NO_ERROR)
                return retval;

            emmc_delay(1);
            tout--;
        }
        /* Get the Card Response */
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
        LOG_INFO(LOG_MOD_EMMC,
                 "\nRetval = 0x%X !, state = %d\n RSP1 = 0x%x\n",
                 retval,
                 p_sdmmcp->State,
                 p_sdmmcp->CardReponse.R1_RESP); /* Get the Card Response */

        /* send CMD13 to check the status of the card */
        retval |= emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK,
                intr_flag); /* Make sure card is transfer mode */
    }
    if (retval != NO_ERROR)
        return READ_ERROR;
    LOG_INFO(LOG_MOD_EMMC, "emmc_read_blk <<<[size:%lld][intr_flag:%d][mi_mode:%d][adma_rd_flag:%d][adma_wr_flag:%d] \n",
                    size, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);
    return retval;
}

/**
 * @brief Read data from eMMC device by block number
 * @param start_blk Starting block number
 * @param blk Number of blocks to read
 * @param puchReadBuff Buffer to store read data
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_read(unsigned int start_blk, unsigned int blk, unsigned char *puchReadBuff,
                 uint8_t intr_flag, uint8_t mi_mode, uint8_t adma_rd_flag, uint8_t adma_wr_flag)
{
    unsigned int result = 0xFFFF;

    result = emmc_check_device_ready(intr_flag);
    if (result != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "\n read failed. \n");
        return result;
    }

    /* CleanDCacheRegion((unsigned int *)puchReadBuff, blk * 0x200); */
    /* InvalidateDCacheRegion((unsigned int *)puchReadBuff, blk * 0x200); */

    result = emmc_read_blk((long long)0x200 * start_blk,
                             puchReadBuff,
                             (long long)0x200 * blk,
                             ACMD12_DIS,
                             intr_flag,
                             mi_mode,
                             adma_rd_flag,
                             adma_wr_flag);

    if (result != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "\n Read failed. \n");
        return result;
    }
    return result;
}

/**
 * @brief Write blocks to eMMC device
 *        This function will write as many bytes as specified from LocalBuffer
 *        to Flash Offset. The flash driver must have been previously initialized
 *        using InitializeSDMMCDriver. The relevant addresses must have been
 *        previously erased. If the function encounters an error it will not
 *        re-attempt the operation.
 * @param flash_offset Flash offset address to write to
 * @param local_buffer Local buffer containing data to write
 * @param size Size of data to write in bytes
 * @param ACMD12 Auto CMD12 enable flag
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_write_blk(long long flash_offset,
                      const unsigned char *local_buffer,
                      long long size,
                      int ACMD12,
                      uint8_t intr_flag,
                      uint8_t mi_mode,
                      uint8_t adma_rd_flag,
                      uint8_t adma_wr_flag)
{
    LOG_INFO(LOG_MOD_EMMC, "emmc_write_blk >>>[size:%x][intr_flag:%d][mi_mode:%d][adma_rd_flag:%d]"
                    "[adma_wr_flag:%d]\n",size, mi_mode, adma_rd_flag, adma_wr_flag);
    uint_t retval = NO_ERROR;
    uint_t tout = 10000;

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_cmd_descriptor p_cmd = &emmcdata_cmd;

    /* Make sure State is correct */
    if (p_sdmmcp->State != READY)
        return SDMMC_DEVICE_NOT_READY_ERROR;

    /* Set up State */
    p_sdmmcp->State = WRITE;

    /* Does the start/end addresses align on Block Boundries? Probably not,
     * record */
    /* discard bytes */
    p_sdmmcp->Trans.card_address = flash_offset;
    p_sdmmcp->Trans.StartDiscardWords = flash_offset % p_sdmmcp->WriteBlockSize;

    if (((flash_offset + size) % p_sdmmcp->WriteBlockSize) == 0)
        p_sdmmcp->Trans.EndDiscardWords = 0;
    else
        p_sdmmcp->Trans.EndDiscardWords =
                p_sdmmcp->WriteBlockSize -
                ((flash_offset + size) % p_sdmmcp->WriteBlockSize);

    p_sdmmcp->Trans.NumBlocks =
            ((long long)p_sdmmcp->Trans.EndDiscardWords +
             (long long)p_sdmmcp->Trans.StartDiscardWords + size) /
            p_sdmmcp->ReadBlockSize;
    p_sdmmcp->Trans.TransWordSize =
            p_sdmmcp->Trans.NumBlocks * p_sdmmcp->WriteBlockSize /
            4; /* Total Transfer Size including pre and post, in words */

    /* Convert to # of words */
    p_sdmmcp->Trans.StartDiscardWords /= 4;
    p_sdmmcp->Trans.EndDiscardWords /= 4;
    p_sdmmcp->Trans.LocalAddr = (uint_t)(ulong)(local_buffer);
    p_sdmmcp->Trans.WordIndex = 0; /* Stores Index of Current write position */
    p_sdmmcp->Trans.SDMABLKBDRY = EMMC_HOST_DMA_BOUNDARY[MM4_512_HOST_DMA_BDRY];
    /*p_sdmmcp->Trans.DMAIntAddr = DDR_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);*/
    p_sdmmcp->Trans.DMAIntAddr = p_sdmmcp->Trans.LocalAddr;
    if (SD_DMA_MODE_SDMA == p_sdmmcp->SDMA_Mode ||
        SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode)
        emmc_update_next_sdma_addr(p_sdmmcp);

    /* fill in CMD descriptor */
    if (p_sdmmcp->AccessMode == SECTOR_ACCESS)
        flash_offset /= HARD512BLOCKLENGTH; /* In sector mode addressing; all
                                               addresses need to */
                                            /* be specified as block offsets. */

    p_cmd->argument = flash_offset;
    /*p_cmd->sdma_addr = DDR_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);*/
    p_cmd->sdma_addr = p_sdmmcp->Trans.LocalAddr;
    p_cmd->block_cnt = p_sdmmcp->Trans.NumBlocks;
    p_cmd->block_size = HARD512BLOCKLENGTH;
    LOG_INFO(LOG_MOD_EMMC,
             "sdma_addr = 0x%x, block =%d\n",
             p_cmd->sdma_addr,
             p_cmd->block_cnt);
    /* fill in Response type */
    /* all data transfter use R1 response, which is 48bit */
    p_cmd->pxfrcmd_struct->res_type = MM4_48_RES;
    p_cmd->pxfrcmd_struct->blkcbten = TRUE;

    if (p_sdmmcp->Trans.NumBlocks == 1) {
        /*      Retval = EMMC_WriteOneBlock(); */
        /* single block transfer */
        /* single block write, will normalize sd data transfer later */
        p_cmd->pxfrcmd_struct->cmd_idx = EMMC_CMD24;
        p_cmd->pxfrcmd_struct->dxfrdir = MM4_HOST_TO_CARD_DATA;
        p_cmd->pxfrcmd_struct->ms_blksel = MM4_SINGLE_BLOCK_TRAN;
    } else {
        /*      Retval = EMMC_WriteBlocks(); */
        /* multiple block transfer */
        /* single block write, will normalize sd data transfer later */
        p_cmd->pxfrcmd_struct->cmd_idx = EMMC_CMD25;
        p_cmd->pxfrcmd_struct->dxfrdir = MM4_HOST_TO_CARD_DATA;
        p_cmd->pxfrcmd_struct->ms_blksel = MM4_MULTI_BLOCK_TRAN;
    }

    if (ACMD12) {
        p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_12;
    } else {
        p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_DIS;
    }

    if (9 == mi_mode)
        p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_12;

    retval = emmc_data_block(p_sdmmcp, p_cmd, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);
    if (9 != mi_mode) {
        /* Wait for the write to Complete */
        tout = tout;
        while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY) &&
               tout) {
            if (retval != NO_ERROR)
                return retval;

            emmc_delay(1);
            tout--;
        }
        /* Get the Card Response */
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
        LOG_INFO(LOG_MOD_EMMC,
                 "\nRetval = 0x%X !, state = %d\n RSP1 = 0x%x\n",
                 retval,
                 p_sdmmcp->State,
                 p_sdmmcp->CardReponse.R1_RESP); /* Get the Card Response */

        /* send CMD13 to check the status of the card */
        retval |= emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK,
                intr_flag); /* Make sure card is transfer mode */
    }
    if (retval != NO_ERROR)
        return WRITE_ERROR;

    LOG_INFO(LOG_MOD_EMMC, "emmc_write_blk <<<[size:%x][intr_flag:%d][mi_mode:%d][adma_rd_flag:%d]"
                    "[adma_wr_flag:%d]\n",size, mi_mode, adma_rd_flag, adma_wr_flag);

    return retval;
}

/**
 * @brief Write data to eMMC device by block number
 * @param start_blk Starting block number
 * @param blk Number of blocks to write
 * @param puchWriteBuff Buffer containing data to write
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_write(unsigned int start_blk,
                  unsigned int blk,
                  const unsigned char *puchWriteBuff,
                  uint8_t intr_flag,
                  uint8_t mi_mode,
                  uint8_t adma_rd_flag,
                  uint8_t adma_wr_flag)
{
    LOG_INFO(LOG_MOD_EMMC, "emmc_write >>> [start_blk:%x][blk:%x][buf:%x] \n", start_blk, blk, puchWriteBuff);
    unsigned int result = 0xFFFF;

    result = emmc_check_device_ready(intr_flag);
    if (result != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "\n write failed1. \n");
        return result;
    } else {
        LOG_INFO(LOG_MOD_EMMC, "Check device success \n");
    }

    /* CleanDCacheRegion((unsigned int *)puchWriteBuff, blk * 0x200); */

    result = emmc_write_blk((long long)0x200 * start_blk,
                              puchWriteBuff,
                              (long long)0x200 * blk,
                              ACMD12_DIS,
                              intr_flag,
                              mi_mode,
                              adma_rd_flag,
                              adma_wr_flag);

    if (result != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "\n write failed2. \n");
        return result;
    }
    LOG_INFO(LOG_MOD_EMMC, "emmc_write <<< [start_blk:%x][blk:%x][buf:%x] \n", start_blk, blk, puchWriteBuff);
    return result;
}

/**
 * @brief Get total sector count of eMMC device
 * @return Total number of sectors available on device
 */
uint32_t emmc_get_sector_count()
{
    return g_emmc_config.device_sector_count;
}

/**
 * @brief Read Extended CSD register (512 bytes)
 * @param p_buffer Pointer to 512-byte buffer to store Extended CSD data
 * @return Error code (NO_ERROR on success, READ_ERROR/NotSupportedError on failure)
 */
uint_t emmc_read_ext_csd(uint_t *p_buffer, uint8_t intr_flag, uint8_t mi_mode,
                         uint8_t adma_rd_flag, uint8_t adma_wr_flag)
{
    uint_t retval = NO_ERROR, tout;

    /* Initialize Flash Properties */
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    p_cmd_descriptor p_cmd = &emmcdata_cmd;

    /* Make sure State is correct */
    if (p_sdmmcp->State != READY)
        return SDMMC_DEVICE_NOT_READY_ERROR;
    /* Set up State */
    p_sdmmcp->State = READ;

    p_sdmmcp->Trans.StartDiscardWords = 0;
    p_sdmmcp->Trans.EndDiscardWords = 0; /* We'll take all 512 bytes */
    p_sdmmcp->Trans.TransWordSize =
            p_sdmmcp->ReadBlockSize /
            4; /* Total Transfer Size including pre and post bytes */
    p_sdmmcp->Trans.LocalAddr = (uint_t)(ulong)((uint_t)p_buffer);
    p_sdmmcp->Trans.WordIndex = 0; /* Stores Index of Current write position */
    p_sdmmcp->Trans.NumBlocks = 1;
    p_sdmmcp->Trans.SDMABLKBDRY = EMMC_HOST_DMA_BOUNDARY[MM4_512_HOST_DMA_BDRY];
    p_sdmmcp->Trans.DMAIntAddr = DTCM_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);

    if (SD_DMA_MODE_SDMA == p_sdmmcp->SDMA_Mode ||
        SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode)
        emmc_update_next_sdma_addr(p_sdmmcp);

    /* fill in CMD descriptor */
    p_cmd->argument = NO_ARGUMENT;
    p_cmd->sdma_addr = DTCM_REGION_MCU2SOC(p_sdmmcp->Trans.LocalAddr);
    p_cmd->block_cnt = p_sdmmcp->Trans.NumBlocks;
    p_cmd->block_size = HARD512BLOCKLENGTH;
    /* fill in Response type */
    /* all data transfter use R1 response, which is 48bit */
    p_cmd->pxfrcmd_struct->res_type = MM4_48_RES;
    p_cmd->pxfrcmd_struct->blkcbten = TRUE;

    /* single block transfer */
    /* single block read, will normalize sd data transfer later */
    p_cmd->pxfrcmd_struct->cmd_idx = EMMC_CMD8;
    p_cmd->pxfrcmd_struct->dxfrdir = MM4_CARD_TO_HOST_DATA;
    p_cmd->pxfrcmd_struct->ms_blksel = MM4_SINGLE_BLOCK_TRAN;

    p_cmd->pxfrcmd_struct->autocmden = MM4_AUTO_CMD_DIS;
    emmc_data_block(p_sdmmcp, p_cmd, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);
    /*    EMMC_SendDataCommandNoAuto12(p_sdmmcp, pCMD); */

    tout = 1000;
    while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY) && tout) {
        if (retval != NO_ERROR)
            return retval;

        emmc_delay(1);
        tout--;
    }

    /* Get the Card Response */
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
    LOG_INFO(LOG_MOD_EMMC,
             "Retval = 0x%X !, state = %d\n RSP1 = 0x%x tout:%d\n",
             retval,
             p_sdmmcp->State,
             p_sdmmcp->CardReponse.R1_RESP,
             tout); /* Get the Card Response */

    /* send CMD13 to check the status of the card */
    retval |= emmc_check_card_status(
            p_sdmmcp,
            0x900,
            R1_LOCKEDCARDMASK,
            intr_flag); /* Make sure card is transfer mode */

    if (retval != NO_ERROR)
        return READ_ERROR;

    p_sdmmcp->State = READY;

    g_emmc_config.device_sector_count = p_buffer[53];
    LOG_INFO(LOG_MOD_EMMC,
             "Device sector count(capacity) is 0x%x\n",
             g_emmc_config.device_sector_count);
    g_emmc_config.wp_info &= 0xFFFF0000;
    g_emmc_config.wp_info |= ((unsigned char *)p_buffer)[171];
    g_emmc_config.wp_info |= (((unsigned char *)p_buffer)[173]) << 8;
    g_emmc_config.hs_timing = (p_buffer[46] >> 8) & 0xFF;
    g_emmc_config.bus_width = (p_buffer[45] >> 24) & 0xFF;
    LOG_INFO(LOG_MOD_EMMC,
             "timing:0x%x, width:0x%x\n",
             g_emmc_config.hs_timing,
             g_emmc_config.bus_width);

    uint8_t *extcsd = (uint8_t *)p_buffer;
    /* SEC_COUNT: Bytes [215:212], Little Endian */
    uint32_t sec_count = (extcsd[215] << 24) | (extcsd[214] << 16) |
                         (extcsd[213] << 8) | extcsd[212];
    uint8_t boot_size_mult = extcsd[226];
    uint32_t boot_partition_size = boot_size_mult * 128 * 1024;

    LOG_INFO(LOG_MOD_EMMC,
             "SectorSize:%s sec_count:%x device_sector_count:%x \n",
             (extcsd[221] == 0) ? "512 bytes" : "4096 bytes",
             sec_count,
             g_emmc_config.device_sector_count);
    LOG_INFO(LOG_MOD_EMMC,
             "SEC_COUNT       : %u sectors (512B each = %.2f GB)\n",
             sec_count,
             sec_count * 512.0 / (1024 * 1024 * 1024));

    LOG_INFO(
            LOG_MOD_EMMC,
            "BOOT_SIZE_MULTI : %u → Boot Partition Size = %u bytes (%.2f MB)\n",
            boot_size_mult,
            boot_partition_size,
            boot_partition_size / (1024.0 * 1024));

    return NO_ERROR;
}

#if 0
/**
 * @brief Get and display Extended CSD register contents
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_get_extcsd(void)
{
    uint_t i = 0, retval = 0;
    unsigned int *buffer;
    unsigned char extcsd[512];
#if CONFIG_EMMC_USE_DDR_MEMORY_REGION
    buffer = (unsigned int *)0xBA000000;
#else
    buffer = (unsigned int *)extcsd;
#endif
    memset((char *)buffer, 0, 512);
    LOG_INFO(LOG_MOD_EMMC, "buff=0x%x\n", buffer);
    /* CleanDCacheRegion(buffer, 512); */
    /* InvalidateDCacheRegion(buffer, 512); */
    retval = emmc_read_ext_csd(buffer, intr_flag, mi_mode, adma_rd_flag, adma_wr_flag);
    /* CleanDCacheRegion(buffer, 512); */

    if (retval != NO_ERROR)
        LOG_INFO(LOG_MOD_EMMC, "\nCMD8 error\n");

    LOG_INFO(LOG_MOD_EMMC, "eMMC EXT CSD registers:\n");

    for (i = 0; i < 128; i++) {
        if (i % 4 == 0)
            LOG_INFO(LOG_MOD_EMMC, "\nBytes %d ~ %d:\t", i * 4, i * 4 + 15);
        LOG_INFO(LOG_MOD_EMMC,
                 "0x%x  0x%x  0x%x  0x%x  ",
                 buffer[i] & 0xFF,
                 (buffer[i] & 0xFF00) >> 8,
                 (buffer[i] & 0xFF0000) >> 16,
                 (buffer[i] & 0xFF000000) >> 24);
    }

    if (g_emmc_config.intr_err)
        LOG_INFO(LOG_MOD_EMMC, "ISR ERR\n");

    retval += g_emmc_config.intr_err;
    g_emmc_config.intr_err = 0;
    return retval;
}
#endif

/**
 * @brief Set eMMC device timing mode (HS_TIMING register)
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param hs_timing High speed timing mode to set
 */
void emmc_device_mode(p_sdmmc_properties_t p_sdmmcp, uint8_t hs_timing, uint32_t base_address,
                      uint8_t intr_flag)
{
    unsigned int retval = 0;
    mmc_cmd6_overlay cmd_6;
    p_mm4_sdmmc_context_t p_context;
    unsigned int addr = 0, val = 0, tout = 0;

    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    /* Issue CMD 6 to set HS TIMING bits in EXT_CSD register byte 185 */
    g_emmc_config.hs_timing = (g_emmc_config.hs_timing & 0xF0) | hs_timing;

    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_WRITE_BYTE; /* Write Byte */
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;                         /* Don't Care */
    cmd_6.MMC_CMD6_Layout.Index =
            HS_TIMING_MMC_EXT_CSD_OFFSET; /* Choose HS_TIMING */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value = g_emmc_config.hs_timing; /* SET HS_TIMING. */

    emmc_send_setup_command(p_sdmmcp,
                            EMMC_CMD6,
                            MM4_CMD_TYPE_NORMAL,
                            cmd_6.mmc_cmd_6_bits,
                            MM4_RT_R1 | MM4_RT_BUSY | MM4_48_RES_WITH_BUSY, intr_flag);
    while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY))
        delay_1ms(1);
    retval += emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1B, 0x10);

    addr = (uint_t)(ulong)(p_context->mmc4_reg);
    do {
        BFM_HOST_Bus_Read32((addr + 0x24), &val);
        LOG_INFO(LOG_MOD_EMMC, "check busy state:0x%08x\n", val);
    } while ((val & 0x00100000) == 0);

    if (EMMC_DEVICEMODE_HS == hs_timing)
        emmc_change_clock(p_context, ENABLE, SDCLK_SEL_DIV_8, base_address);

    tout = 10;
    while (tout) {
        retval = emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK,
                intr_flag); /* Make sure card is transfer mode */
        if ((retval == NO_ERROR) || (retval == SDMMC_SWITCH_ERROR))
            break;

        emmc_delay(1);
        tout--;
    }

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "SWITCH MODE fail\n");
        return;
    }

    /* hs mode in HC */
    if (hs_timing)
        sdhc_high_speed_select(p_context, 1); /* high speed */
    else
        sdhc_high_speed_select(p_context, 0); /* legacy speed */
}

/**
 * @brief Set eMMC host controller mode (UHS mode selection)
 * @param p_context Pointer to SDMMC context structure
 * @param Mode Host mode to set (Legacy, HS-SDR, HS-DDR, HS200, HS400)
 */
void emmc_host_mode(p_mm4_sdmmc_context_t p_context, uint8_t Mode)
{
    P_MM4_ACMD12_ER p_mm_4_crtl_2;

    uint32_t mm_4_crtl_2;

    mm_4_crtl_2 = p_context->mmc4_reg->mm4_acmd12_er;

    p_mm_4_crtl_2 = (P_MM4_ACMD12_ER)&mm_4_crtl_2;

    p_mm_4_crtl_2->uhs_mode_sel = Mode; /* HS400 */

    p_context->mmc4_reg->mm4_acmd12_er = mm_4_crtl_2;
}

emmc_mode_t emmc_modes[6] = {
        /* EMMC_MODE_LEGACY */
        {/*device_timing*/ EMMC_DEVICEMODE_LEGACY,
         /*device_buswidth*/ EMMC_DEVICEBW_SDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_LEGACY},
        /* EMMC_MODE_HSSDR */
        {/*device_timing*/ EMMC_DEVICEMODE_HS,
         /*device_buswidth*/ EMMC_DEVICEBW_SDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_HSSDR},
        /* EMMC_MODE_HSDDR */
        {/*device_timing*/ EMMC_DEVICEMODE_HS,
         /*device_buswidth*/ EMMC_DEVICEBW_DDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_HSDDR},
        /* EMMC_MODE_HS200 */
        {/*device_timing*/ EMMC_DEVICEMODE_HS200,
         /*device_buswidth*/ EMMC_DEVICEBW_SDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_HS200},
        /* EMMC_MODE_HS400 */
        {/*device_timing*/ EMMC_DEVICEMODE_HS400,
         /*device_buswidth*/ EMMC_DEVICEBW_DDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_HS400},
        /* EMMC_MODE_HS400_ENHANCED */
        {/*device_timing*/ EMMC_DEVICEMODE_HS400,
         /*device_buswidth*/ EMMC_DEVICEBW_DDR8B,
         /*uhs_mode*/ EMMC_HOSTMODE_HS400}};
p_emmc_mode_t g_mode_info = &emmc_modes[0];

/**
 * @brief Set eMMC PHY register
 * @param phy_reg PHY register offset to set
 * @param phy_setting Value to write to PHY register
 * @return 0 on success
 */
static uint_t emmc_set_phy(unsigned int phy_reg, unsigned phy_setting)
{
    p_mm4_sdmmc_context_t pContext;
    /* Initialize Flash Properties */
    p_sdmmc_properties_t pSDMMCP = emmc_get_properties();

    pContext = (p_mm4_sdmmc_context_t) pSDMMCP->pContext;
    unsigned int mm4_regaddr = (unsigned long )(pContext->mmc4_reg), phy_offset = EMMC_PHY_BASE, reg_val;


    sdhc_switch_bus_clock(pContext, DISABLE);


    BFM_HOST_Bus_Read32(mm4_regaddr + phy_offset + phy_reg, &reg_val);
    LOG_INFO(LOG_MOD_EMMC, "0x%x=0x%x\n", phy_reg, reg_val);

    BFM_HOST_Bus_Write32(mm4_regaddr + phy_offset + phy_reg, phy_setting);

    sdhc_switch_bus_clock(pContext, ENABLE);

    return 0;
}

/**
 * @brief Configure HS400 PHY DLL settings.
 * @param p_context Pointer to MM4 SDMMC context structure
 */
static void emmc_phy_hs400_configure(p_mm4_sdmmc_context_t p_context)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    unsigned int phy_base = mm4_regaddr + EMMC_PHY_BASE;
    uint8_t val = 0;

    BFM_HOST_Bus_Write32(phy_base + EMMC_PHY_DLLLBT_CNFG, 0x8000);

    val = 0;
    val |= (0x3 << 4); /* SLVDLY_SFT */
    val |= (0x3 << 0); /* WAITCYCLE_SFT */
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLL_CNFG1, val);

    val = 0x0A;
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLL_CNFG2, val);

    val = 0;
    val |= (0x3 << 5); /* SLV_INPSEL_SFT */
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLLDL_CNFG, val);

    BFM_HOST_Bus_Read8(phy_base + EMMC_PHY_DLL_CTRL, &val);
    val |= (1U << 0); /* DLL_EN */
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLL_CTRL, val);
}

static int emmc_phy_dll_cal(p_mm4_sdmmc_context_t p_context)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    unsigned int phy_base = mm4_regaddr + EMMC_PHY_BASE;
    uint8_t val, valm, vals;
    unsigned int ratio;
    unsigned int lock = 0;
    unsigned int dll_delay_offset = 1000;
    int ret;
    int tout;

    BFM_HOST_Bus_Read8(phy_base + EMMC_PHY_DLL_CTRL, &val);
    val &= ~(1U << 0); /* DLL_EN */
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLL_CTRL, val);
    val |= (1U << 0); /* DLL_EN */
    BFM_HOST_Bus_Write8(phy_base + EMMC_PHY_DLL_CTRL, val);

    for (tout = 20; tout > 0; tout--) {
        BFM_HOST_Bus_Read8(phy_base + EMMC_PHY_DLL_STATUS, &val);
        if (val & 0x1U) { /* LOCK_STS */
            lock = 1;
            break;
        }
        emmc_delay(1);
    }

    if (!lock)
        return -1;

    BFM_HOST_Bus_Read8(phy_base + EMMC_PHY_DLLDBG_MLKDC, &valm);
    BFM_HOST_Bus_Read8(phy_base + EMMC_PHY_DLLDBG_SLKDC, &vals);

    if (!valm || !vals)
        return -1;

    ratio = valm / vals;
    if (ratio == 4U)
        ret = 5000 / (int)valm;
    else if (ratio == 2U)
        ret = 5000 / 2 / (int)valm;
    else
        ret = 5000 / 4 / (int)vals;

    if (ret <= 0)
        return -1;
    ret = dll_delay_offset / ret;
    return ret++;
}

static unsigned int emmc_phy_choose_hs400_txdelay(p_mm4_sdmmc_context_t p_context)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    unsigned int delay = 20;
    dl_regs_0_union dl_reg_0;
    int ret;

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    if (dl_reg_0.dl_regs_0_bits.cckdl_dc != 0)
        delay = dl_reg_0.dl_regs_0_bits.cckdl_dc;

    if (g_emmc_hs400_dc_200m)
        return g_emmc_hs400_dc_200m;

    ret = emmc_phy_dll_cal(p_context);
    if ((ret > 0)) {
        g_emmc_hs400_dc_200m = (unsigned int)ret;
        return g_emmc_hs400_dc_200m;
    }

    return delay;
}

static void emmc_phy_set_tx_delay(p_mm4_sdmmc_context_t p_context, unsigned int delay)
{
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);
    dl_regs_0_union dl_reg_0;

    if (delay > 127)
        return;

    sdhc_switch_bus_clock(p_context, DISABLE);
    emmc_delay(1);

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    dl_reg_0.dl_regs_0_bits.update_dc = 1;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    dl_reg_0.dl_regs_0_bits.cckdl_dc = delay;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);
    dl_reg_0.dl_regs_0_bits.update_dc = 0;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               dl_reg_0.dl_regs_0_value);

    sdhc_switch_bus_clock(p_context, ENABLE);
}

/*************************
set emmc mode, mode0: legacy, mode1: high speed SDR, mode2:high speed DDR,
mode3:HS200, mode4:HS400, mode5: enhanced data strobe
*************************/
/**
 * @brief Switch eMMC operating mode
 * @param mode Mode to switch to (0=Legacy, 1=HS-SDR, 2=HS-DDR, 3=HS200, 4=HS400, 5=Enhanced)
 * @return Error code (NO_ERROR on success, error code on failure)
 */
int emmc_switch_mode(uint8_t mode, uint32_t base_address, uint8_t intr_flag)
{
    unsigned int addr, val, retval = 0, txdelay = 0;
    /*    MMC_CMD6_OVERLAY Cmd6; */
    p_mm4_sdmmc_context_t p_context;
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    /*    pEMMC_MODE_T pre_mode = g_mode_info; */

    g_mode_info = &emmc_modes[mode];
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    addr = (uint_t)(ulong)(p_context->mmc4_reg);

    if (EMMC_MODE_HS400 <= mode) {
        emmc_device_mode(p_sdmmcp, EMMC_DEVICEMODE_HS, base_address, intr_flag);
    }

    if (EMMC_MODE_HS400 < mode) /* for HS400 enhanced strobe */
        retval = emmc_set_bus_width(p_sdmmcp,
                                    g_mode_info->device_buswidth | 0x80, intr_flag);
    else
        retval = emmc_set_bus_width(p_sdmmcp, g_mode_info->device_buswidth, intr_flag);
    emmc_device_mode(p_sdmmcp, g_mode_info->device_timing, base_address, intr_flag);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "SWITCH MODE fail\n");
        return SDMMC_SWITCH_ERROR;
    }

    if (EMMC_MODE_HS400 <= mode || EMMC_MODE_HS200 == mode) {
        emmc_change_clock(p_context, ENABLE, SDCLK_SEL_DIV_2, base_address);
    }

    emmc_host_mode(p_context, g_mode_info->uhs_mode);

    if (mode == EMMC_MODE_HS400) {
        emmc_phy_hs400_configure(p_context);
    }

    if(mode == EMMC_MODE_HS400) {
        txdelay = emmc_phy_choose_hs400_txdelay(p_context);
    } else if (mode == EMMC_MODE_HSSDR) {
        txdelay = 80;
    } else if (mode == EMMC_MODE_HSDDR) {
        txdelay = 40;
    } else if (mode == EMMC_MODE_HS200) {
        txdelay = 40;
    }

    if (txdelay) {
        emmc_phy_set_tx_delay(p_context, txdelay);
    }

    BFM_HOST_Bus_Read32(addr + 0x3C, &val);
    LOG_INFO(LOG_MOD_EMMC, "\n0x03C is 0x%x\n", val);

    if (EMMC_MODE_HS400 < mode) /* for HS400 enhanced strobe */
    {
        BFM_HOST_Bus_Read32(addr + EMMC_VENDOR1_BASE + EMMC_CTRL_R, &val);
        LOG_INFO(LOG_MOD_EMMC,
                 "\nReg0x%x = 0x%x\n",
                 addr + EMMC_VENDOR1_BASE + EMMC_AT_CTRL_R,
                 val);
        val |= (0x1 << 8);
        BFM_HOST_Bus_Write32(addr + EMMC_VENDOR1_BASE + EMMC_CTRL_R, val);
    }

    return retval;
}

/**
 * @brief Switch to specified eMMC partition
 * @param partition_number Partition to switch to (EXT_CSD[179] PARTITION_ACCESS value 0..7)
 * @return Error code (NO_ERROR on success, SDMMC_SWITCH_ERROR on failure)
 */
uint_t emmc_switch_partition(uint_t partition_number, uint8_t intr_flag)
{
    uint_t retval = NO_ERROR;
    /* P_MM4_SDMMC_CONTEXT_T pContext; */
    mmc_cmd6_overlay cmd_6;
    /* Initialize Flash Properties */
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    static uint_t power_on = 0;

    switch (partition_number) {
        case 0:
            LOG_INFO(LOG_MOD_EMMC, "Default access to user data area\n");
            break;
        case 1:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to boot partition 1\n");
            break;
        case 2:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to boot partition 2\n");
            break;
        case 3:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to RPMB partition\n");
            break;
        case 4:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to GP partition 1\n");
            break;
        case 5:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to GP partition 2\n");
            break;
        case 6:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to GP partition 3\n");
            break;
        case 7:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to GP partition 4\n");
            break;
        default:
            LOG_ERROR(LOG_MOD_EMMC, "Invalid partition access value=%u (use 0..7)\n", partition_number);
            return SDMMC_SWITCH_ERROR;
    }

    /* Assign our context value */
    /* pContext = (P_MM4_SDMMC_CONTEXT_T) p_sdmmcp->pContext; */

    /* send CMD13 to check the status of the card */
    retval = emmc_check_card_status(
            p_sdmmcp,
            0x900,
            R1_LOCKEDCARDMASK,
            intr_flag); /* Make sure card is transfer mode */
    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ start check\n");
        return SDMMC_SWITCH_ERROR;
    }

    /* Must set partition */

    if (power_on == 0) {
        /* Issue CMD 6 to clear PARTITION_ACCESS bits in EXT_CSD register byte
         * 179 */
        cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_SET_BITS; /* Clear bits */
        cmd_6.MMC_CMD6_Layout.CmdSet = 0;                       /* Don't Care */
        cmd_6.MMC_CMD6_Layout.Index = ERASE_GROUP_DEF; /* Choose Boot Config */
        cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
        cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
        cmd_6.MMC_CMD6_Layout.Value = 1; /* Clear out Partition Access bits */

        retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits, intr_flag);

        if (retval != NO_ERROR) {
            p_sdmmcp->State = READY;
            LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
            return SDMMC_SWITCH_ERROR;
        }

        power_on = 1;
    }

    /* Issue CMD 6 to clear PARTITION_ACCESS bits in EXT_CSD register byte 179
     */
    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_CLEAR_BITS; /* Clear bits */
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;                         /* Don't Care */
    cmd_6.MMC_CMD6_Layout.Index =
            PARTITION_CONFIG_MMC_EXT_CSD_OFFSET; /* Choose Boot Config */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value =
            PARTITION_ACCESS_BITS; /* Clear out Partition Access bits */

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits, intr_flag);

    if (retval != NO_ERROR) {
        p_sdmmcp->State = READY;
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
        return SDMMC_SWITCH_ERROR;
    }

    /* Now issue CMD 6 again to set the right bits. */
    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_SET_BITS; /* Clear bits */
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;                       /* Don't Care */
    cmd_6.MMC_CMD6_Layout.Index =
            PARTITION_CONFIG_MMC_EXT_CSD_OFFSET; /* Choose Boot Config */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value = partition_number; /* Set the correct partition */

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits, intr_flag);

    if (retval != NO_ERROR) {
        p_sdmmcp->State = READY;
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
        return SDMMC_SWITCH_ERROR;
    }
    return NO_ERROR;
}

/**
 * @brief Switch to specified eMMC boot partition
 * @param partition_number Boot partition to switch to (0=User data, 1=Boot partition 1, 2=Boot partition 2)
 * @return Error code (NO_ERROR on success, SDMMC_SWITCH_ERROR on failure)
 */
uint_t emmc_switch_boot_partition(uint_t partition_number, uint32_t ack, uint8_t intr_flag)
{
    uint8_t part_conf = 0;
    uint_t retval = NO_ERROR;
    /* P_MM4_SDMMC_CONTEXT_T pContext; */
    mmc_cmd6_overlay cmd_6;
    /* Initialize Flash Properties */
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    static uint_t power_on = 0;

    switch (partition_number) {
        case 0:
            LOG_INFO(LOG_MOD_EMMC, "Default access to user data area\n");
            break;
        case 1:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to boot partition 1\n");
            break;
        case 2:
            LOG_INFO(LOG_MOD_EMMC, "Switch access to boot partition 2\n");
            break;
        default:
            LOG_INFO(LOG_MOD_EMMC,
                        "Other parition access funtion not implement yet.Please "
                        "use 0~2\n");
            return 0;
    }

    /* Assign our context value */
    /* pContext = (P_MM4_SDMMC_CONTEXT_T) p_sdmmcp->pContext; */

    /* send CMD13 to check the status of the card */
    retval = emmc_check_card_status(
            p_sdmmcp,
            0x900,
            R1_LOCKEDCARDMASK,
            intr_flag); /* Make sure card is transfer mode */
    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ start check\n");
        return SDMMC_SWITCH_ERROR;
    }

    /* select boot partition as current switch partition value */
    part_conf = (uint8_t)(((ack & 0x1U) << 6) |
                          ((partition_number & 0x7U) << 3) |
                          (0 & 0x7U));

    /* Now issue CMD 6 again to set the write byte. */
    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_WRITE_BYTE; /* write byte */
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;                       /* Don't Care */
    cmd_6.MMC_CMD6_Layout.Index =
            PARTITION_CONFIG_MMC_EXT_CSD_OFFSET; /* Choose Boot Config */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value = part_conf; /* Set the correct partition */

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits, intr_flag);

    if (retval != NO_ERROR) {
        p_sdmmcp->State = READY;
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
        return SDMMC_SWITCH_ERROR;
    }
    return NO_ERROR;
}

#if 0
/**
 * @brief Access eMMC Replay Protected Memory Block (RPMB)
 * @param flag Operation flag (0=write, 1=read)
 * @return Error code (NO_ERROR on success, error code on failure)
 */
int emmc_rpmb(int flag)
{
    uint_t retval = NO_ERROR;
    p_mm4_sdmmc_context_t p_context;
    p_mm4_blk_cntl p_mm_4_blk_cntl;
    uint_t argument;
    /* Initialize Flash Properties */
    char *buf_wr = 0;
    volatile unsigned int addr, val;
    uint_t *buffer = (uint_t *)SDIO_RD_BUF;
    mmc_cmd6_overlay cmd_6;

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();
    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    addr = (uint_t)(ulong)(p_context->mmc4_reg);

    emmc_read_ext_csd(buffer);
    LOG_INFO(LOG_MOD_EMMC,
             "RPMB_SIZE_MULT [168] = 0x%x",
             (buffer[168 / 4] >> ((168 % 4) * 8)) & 0xFF);
    /*    LOG_INFO(LOG_MOD_EMMC, "set ext_csd[175] = 1\n"); */
    /* ERASE_GROUP_DEF */
    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_SET_BITS;
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;
    cmd_6.MMC_CMD6_Layout.Index = ERASE_GROUP_DEF; /* 175 */
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value = 1;

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
        return SDMMC_SWITCH_ERROR;
    }

    /*    LOG_INFO(LOG_MOD_EMMC, "set ext_csd[179] = 0x07\n"); */
    /* PARTITION_ACCESS_BITS  user area */
    cmd_6.MMC_CMD6_Layout.Access = EXT_CSD_ACCESS_CLEAR_BITS;
    cmd_6.MMC_CMD6_Layout.CmdSet = 0;
    cmd_6.MMC_CMD6_Layout.Index = PARTITION_CONFIG_MMC_EXT_CSD_OFFSET;
    cmd_6.MMC_CMD6_Layout.Reserved0 = 0;
    cmd_6.MMC_CMD6_Layout.Reserved1 = 0;
    cmd_6.MMC_CMD6_Layout.Value =
            PARTITION_ACCESS_BITS; /* Clear out Partition Access bits */

    retval = emmc_send_cmd_6(p_sdmmcp, cmd_6.mmc_cmd_6_bits);

    if (retval != NO_ERROR) {
        LOG_INFO(LOG_MOD_EMMC, "switch fail/ end check\n");
        return SDMMC_SWITCH_ERROR;
    }

    /* Must set MMC NUMBLK */
    p_mm_4_blk_cntl = (p_mm4_blk_cntl)&p_context->mmc4_reg->mm4_blk_cntl;
    p_mm_4_blk_cntl->xfr_blksz = 512;
    p_mm_4_blk_cntl->blk_cnt = p_sdmmcp->Trans.NumBlocks = 1;

    if (flag == 0) /* write */
    {
        /* Do a CMD 25 Write Multiple Blocks */
        if (p_sdmmcp->SDMA_Mode) {
            LOG_INFO(LOG_MOD_EMMC, "\n MM4_DMA mode\n ");
            p_mm_4_blk_cntl->dma_bufsz = MM4_512_HOST_DMA_BDRY;
            p_context->mmc4_reg->mm4_sysaddr = p_sdmmcp->Trans.LocalAddr =
                    SDIO_WD_BUF;
        }

        p_sdmmcp->State = WRITE;
        argument = p_mm_4_blk_cntl->blk_cnt;
        emmc_send_setup_command(p_sdmmcp,
                                EMMC_CMD23,
                                MM4_CMD_TYPE_NORMAL,
                                argument,
                                MM4_RT_R1 | MM4_48_RES);
        emmc_delay(5);
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

        /*        EMMCEnableCmdInterrupt(uchCardId ,0); */
        buf_wr = (char *)SDIO_WD_BUF;
        memset(buf_wr, 0x00, 512);
        buf_wr[510] = 0x00;
        buf_wr[511] = 0x02;
        p_sdmmcp->State = WRITE;
        /* fix me */
        /*         EMMC_SendDataCommandNoAuto12(p_sdmmcp, EMMC_CMD25, (unsigned
         */
        /*         int)argument, MM4_MULTI_BLOCK_TRAN, MM4_HOST_TO_CARD_DATA, */
        /*         MM4_RT_R1 | MM4_48_RES); */

        /* Wait for the Write to Complete */
        while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY))
            ; /* TBD add timeout Let the ISR run, we'll either get a fault or
                 finish */
        LOG_INFO(LOG_MOD_EMMC, "\npSDMMCP->State = 0x%X !\n ", p_sdmmcp->State);
        /* SDIOGetCardErrorState(p_sdmmcp) ; */
        /*  Get the Card Response */
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

        do {
            BFM_HOST_Bus_Read32(addr + 0x24, &val);
            LOG_INFO(LOG_MOD_EMMC,
                     "\n   CMD:DAT[3:0] level: 0x%x\n",
                     (val >> 20) & 0x1F);
        } while (((val >> 20) & 0x1) != 0x1);

    } else {
        /* Do a CMD 18 read Multiple Blocks */
        if (p_sdmmcp->SDMA_Mode) {
            LOG_INFO(LOG_MOD_EMMC, "\n MM4_DMA mode\n ");
            p_mm_4_blk_cntl->dma_bufsz = MM4_512_HOST_DMA_BDRY;
            p_context->mmc4_reg->mm4_sysaddr = p_sdmmcp->Trans.LocalAddr =
                    SDIO_RD_BUF;
        }

        p_sdmmcp->State = READ;
        argument = p_mm_4_blk_cntl->blk_cnt;
        emmc_send_setup_command(p_sdmmcp,
                                EMMC_CMD23,
                                MM4_CMD_TYPE_NORMAL,
                                argument,
                                MM4_RT_R1 | MM4_48_RES);
        delay_1ms(5);
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

        /*        EMMCEnableCmdInterrupt(uchCardId ,0); */
        buf_wr = (char *)SDIO_RD_BUF;
        memset(buf_wr, 0x00, 512);
        p_sdmmcp->State = READ;
        argument = 0x0;
        /* fix me */
        /*         EMMC_SendDataCommand(p_sdmmcp, EMMC_CMD18, (unsigned
         * int)argument, */
        /*         MM4_MULTI_BLOCK_TRAN, MM4_HOST_TO_CARD_DATA, MM4_48_RES); */

        /* Wait for the Write to Complete */
        while ((p_sdmmcp->State != FAULT) && (p_sdmmcp->State != READY))
            ; /* TBD add timeout Let the ISR run, we'll either get a fault or
                 finish */
        LOG_INFO(LOG_MOD_EMMC, "\npSDMMCP->State = 0x%X !\n ", p_sdmmcp->State);
        /* SDIOGetCardErrorState(p_sdmmcp) ; */
        /*  Get the Card Response */
        retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);

        /* enable cmd complete interrupt */
        /*        EMMCEnableCmdInterrupt(uchCardId ,1); */
        delay_1ms(5);
        retval |= emmc_check_card_status(
                p_sdmmcp,
                0x900,
                R1_LOCKEDCARDMASK); /* Make sure card is transfer mode */
        if (retval != NO_ERROR) {
            p_sdmmcp->State = READY;
            return SDMMC_SWITCH_ERROR;
        }
    }
    return 0;
}

/**
 * @brief Verify and display eMMC write protection status
 */
void emmc_verify_protection()
{
    unsigned int *buffer = (uint_t *)SDIO_RD_BUF;
    emmc_read_ext_csd(buffer);

    /* byte[3]=CSD[13],byte[2]=CSD[12],byte[1]=EXT_CSD[173],byte[0]=EXT_CSD[171]
     */
    LOG_INFO(LOG_MOD_EMMC, "g_emmc_WP_info=0x%X\n", g_emmc_config.wp_info);
    if (g_emmc_config.wp_info == 0)
        LOG_INFO(LOG_MOD_EMMC,
                 "Boot area: Not Write Protected\nUser area: Not Write "
                 "Protected\n");
    else {
        if ((g_emmc_config.wp_info & 0x1000004) == 0x1000000)
            LOG_INFO(LOG_MOD_EMMC,
                     "Boot area: Permanently Write Protected\nUser "
                     "area: Permanently Write Protected\n");
        else {
            LOG_INFO(LOG_MOD_EMMC, "Boot area: ");
            if ((g_emmc_config.wp_info & 0x1400) == 0x400)
                LOG_INFO(LOG_MOD_EMMC, "Permanently Write Protected\n");
            else if ((g_emmc_config.wp_info & 0x4100) == 0x100)
                LOG_INFO(LOG_MOD_EMMC, "Power-on Write Protected\n");
            else if ((g_emmc_config.wp_info & 0x00010000) == 0x00010000)
                LOG_INFO(LOG_MOD_EMMC, "Temporarily Write Protected\n");
            else
                LOG_INFO(LOG_MOD_EMMC, "Not Write Protected\n");

            LOG_INFO(LOG_MOD_EMMC, "User area: ");
            if ((g_emmc_config.wp_info & 0x14) == 0x4)
                LOG_INFO(LOG_MOD_EMMC, "Permanently Write Protected\n");
            else if ((g_emmc_config.wp_info & 0x9) == 0x1)
                LOG_INFO(LOG_MOD_EMMC, "Power-on Write Protected\n");
            else if ((g_emmc_config.wp_info & 0x00010000) == 0x00010000)
                LOG_INFO(LOG_MOD_EMMC, "Temporarily Write Protected\n");
            else
                LOG_INFO(LOG_MOD_EMMC, "Not Write Protected\n");
        }
    }
}
#endif

/**
 * @brief Erase blocks at specified card address
 * @return Error code (NO_ERROR on success, ERASE_ERROR on failure)
 */
uint_t emmc_erase_blocks(uint8_t intr_flag)
{
    uint_t Cmd;
    uint_t retval = NO_ERROR;
    long long argument;
    /* UINT_T flags = NO_FLAGS; */

    /* Initialize Flash Properties */
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    Cmd = EMMC_CMD35;

    /* argument = p_sdmmcp->Trans.card_address; */
    if (p_sdmmcp->AccessMode == SECTOR_ACCESS)
        argument = p_sdmmcp->Trans.card_address /
                   p_sdmmcp->ReadBlockSize; /* for block mode */
    else
        argument = p_sdmmcp->Trans.card_address;

    emmc_send_setup_command(p_sdmmcp,
                            Cmd,
                            MM4_CMD_TYPE_NORMAL,
                            (unsigned int)argument,
                            MM4_48_RES,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
    if (retval != NO_ERROR) {
        p_sdmmcp->State = FAULT;
        return ERASE_ERROR;
    }
    Cmd = EMMC_CMD36;
    /* argument = p_sdmmcp->Trans.card_address + p_sdmmcp->Trans.TransWordSize*4;
     */
    if (p_sdmmcp->AccessMode == SECTOR_ACCESS)
        argument = p_sdmmcp->Trans.card_address / p_sdmmcp->ReadBlockSize +
                   p_sdmmcp->Trans.NumBlocks - 1; /* for block mode */
    else
        argument = p_sdmmcp->Trans.card_address +
                   (p_sdmmcp->Trans.TransWordSize - 1) * 4;

    emmc_send_setup_command(p_sdmmcp,
                            Cmd,
                            MM4_CMD_TYPE_NORMAL,
                            (unsigned int)argument,
                            MM4_48_RES,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1, 0x100);
    if (retval != NO_ERROR) {
        p_sdmmcp->State = FAULT;
        return ERASE_ERROR;
    }
    /* CMD 38 */
    Cmd = EMMC_CMD38;
    argument = 0x00000000; /* NO_ARGUMENT; */
    emmc_send_setup_command(p_sdmmcp,
                            Cmd,
                            MM4_CMD_TYPE_NORMAL,
                            (unsigned int)argument,
                            MM4_48_RES_WITH_BUSY,
                            intr_flag);
    retval = emmc_interpret_response(p_sdmmcp, MMC_RESPONSE_R1B, 0x8000);
    if (retval != NO_ERROR) {
        retval = ERASE_ERROR;
        p_sdmmcp->State = FAULT;
    } else {
        p_sdmmcp->State = READY;
    }
    return retval;
}

/**
 * @brief Erase data at specified flash offset and size
 * @param flash_offset Flash offset address to start erasing
 * @param size Size of data to erase in bytes
 * @return Error code (NO_ERROR on success, error code on failure)
 */
uint_t emmc_erase(long long flash_offset, long long size, uint8_t intr_flag)
{
    uint_t retval = NO_ERROR;
    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    /* Make sure State is correct */
    if (p_sdmmcp->State != READY)
        return SDMMC_DEVICE_NOT_READY_ERROR;

    /* Set up State */
    p_sdmmcp->State = READ;

    /* Does the start/end addresses align on Block Boundries? Probably not,
     * record */
    /* discard bytes */
    p_sdmmcp->Trans.card_address = flash_offset;
    p_sdmmcp->Trans.StartDiscardWords = flash_offset % p_sdmmcp->ReadBlockSize;

    if (((flash_offset + size) % p_sdmmcp->ReadBlockSize) == 0)
        p_sdmmcp->Trans.EndDiscardWords = 0;
    else
        p_sdmmcp->Trans.EndDiscardWords =
                p_sdmmcp->ReadBlockSize -
                ((flash_offset + size) % p_sdmmcp->ReadBlockSize);

    p_sdmmcp->Trans.NumBlocks =
            ((long long)p_sdmmcp->Trans.EndDiscardWords +
             (long long)p_sdmmcp->Trans.StartDiscardWords + size) /
            p_sdmmcp->ReadBlockSize;
    p_sdmmcp->Trans.TransWordSize =
            p_sdmmcp->Trans.NumBlocks * p_sdmmcp->ReadBlockSize /
            4; /* Total Transfer Size including pre and post bytes */

    /* Convert to # of words */
    p_sdmmcp->Trans.StartDiscardWords /= 4;
    p_sdmmcp->Trans.EndDiscardWords /= 4;

    p_sdmmcp->Trans.LocalAddr = 0;
    p_sdmmcp->Trans.WordIndex = 0; /* Stores Index of Current write position */

    /* Kick off the Read */
    /* Retval = p_sdmmcp->Funcs.Read_F(); */

    retval = emmc_erase_blocks(intr_flag);

    if (p_sdmmcp->State == FAULT)
        retval = (emmc_get_card_error_state(p_sdmmcp)); /* TBD s/w reset? */

    return retval;
}

/**
 * @brief Configure eMMC clock settings
 * @param enable Clock enable flag (1=enable, 0=disable)
 * @param rate Clock rate divider setting
 * @param base_address Base address of eMMC controller
 * @return Error code from clock change operation
 */
int emmc_clock_config(unsigned int enable, unsigned int rate, uint32_t base_address)
{
    p_mm4_sdmmc_context_t p_context;
    p_mm4_blk_cntl p_mm_4_blk_cntl;
    /* Initialize Flash Properties */

    p_sdmmc_properties_t p_sdmmcp = emmc_get_properties();

    /* Assign our context value */
    p_context = (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;

    return emmc_change_clock(p_context, enable, rate, base_address);
}