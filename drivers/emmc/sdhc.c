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
 * @file sdHC.c
 * @brief SD/MMC Host Controller (SDHC) low-level driver implementation
 * @details This file contains MMC and SD specific low-level controller routines
 *          for the MM4 controller, including clock management, DMA configuration,
 *          command sending, interrupt handling, and PHY settings.
 *
 */

#include "sdhc.h"
#include "sdmmc.h"

#define EMMC_DEBUG 0
#define NO_OF_SDIO_CARDS 2

#if EMMC_DEBUG
#include "logger.h"
#endif

#include "emmc.h"

#define PHY_COMMDL_CNFG_REG_OFFSET 0x031C
#define PHY_SMPLDL_CNFG_REG_OFFSET 0x0320
#define PHY_AT_CTRL_R_REG_OFFSET 0x540

#if EMMC_DEBUG
#ifdef CONFIG_BL_LOGGER_ENABLED
extern void p_utils_dbg_msg(const char *msg, ...);
#undef LOG_INFO
#undef LOG_ERROR
#define LOG_INFO(x, ...) p_utils_dbg_msg(__VA_ARGS__)
#define LOG_ERROR(x, ...) p_utils_dbg_msg(__VA_ARGS__)
#endif
#else
#undef LOG_INFO
#undef LOG_ERROR
#define LOG_INFO(x, ...) ((void)0)
#define LOG_ERROR(x, ...) ((void)0)
#endif

/**
 * @brief Configure high-speed mode for SD/MMC controller
 * @param p_context Pointer to MMC context structure
 * @param hs_mode High-speed mode setting (0=Normal, 1=High-speed)
 */
void sdhc_high_speed_select(p_mm4_sdmmc_context_t p_context, uint_t hs_mode)
{
    p_mm4_cntl1 p_mm4_cntl;
    mm4_cntl1_union MM4_cntl1;

    p_mm4_cntl = (p_mm4_cntl1)(&p_context->mmc4_reg->mm4_cntl1);
    MM4_cntl1.mm4_cntl1_value = *(vuint_t *)p_mm4_cntl;
    MM4_cntl1.mm4_cntl1_bits.hispeed = hs_mode & 0x1;

    *(vuint_t *)p_mm4_cntl = MM4_cntl1.mm4_cntl1_value;
    return;
}

/**
 * @brief Enable SD Host Version 4 features
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable Host Version 4 features (1=Enable, 0=Disable)
 */
void sd_host_v_4_enable(p_mm4_sdmmc_context_t p_context, unsigned int enable)
{
    p_mm4_sdmmc_t p_sd_reg;

    p_sd_reg = (p_mm4_sdmmc_t)(p_context->mmc4_reg);

    p_sd_reg->mm4_acmd12_er &= ~(1 << 28); /* host_ver4_enable:0x3E.bit12 */
    p_sd_reg->mm4_acmd12_er &= ~(1 << 30); /* ASYNC_INT_ENABLE:0x3E.bit14 */

    p_sd_reg->mm4_acmd12_er |= (enable << 28); /* host_ver4_enable:0x3E.bit12 */
    p_sd_reg->mm4_acmd12_er |= (enable << 30); /* ASYNC_INT_ENABLE:0x3E.bit14 */
}

/**
 * @brief Select DMA mode for SD/MMC controller
 * @param p_context Pointer to MMC context structure
 * @param select DMA mode selection (0=SDMA, 2=ADMA2, 3=ADMA3)
 */
void sdhc_dma_select(p_mm4_sdmmc_context_t p_context, uint_t select)
{
    p_mm4_cntl1 p_mm4_cntl;
    mm4_cntl1_union MM4_cntl1;

    p_mm4_cntl = (p_mm4_cntl1)(&p_context->mmc4_reg->mm4_cntl1);
    MM4_cntl1.mm4_cntl1_value = *(vuint_t *)p_mm4_cntl;
    MM4_cntl1.mm4_cntl1_bits.dma_sel = select & 0x3;

    *(vuint_t *)p_mm4_cntl = MM4_cntl1.mm4_cntl1_value;
    return;
}

/**
 * @brief Switch MMC/SD internal bus clock with specified rate
 * @details Configures the internal bus clock for the host controller core logic.
 *          Must be done to start MM4CLK. Only after starting bus clock,
 *          communication between controller and card is possible.
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable internal clock (1=Enable, 0=Disable)
 * @param rate Clock rate setting
 * @return Clock stabilization status
 */
uint_t sdhc_switch_internal_bus_clock(p_mm4_sdmmc_context_t p_context,
                                      int enable,
                                      uint_t rate)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    /* Update the rate. */
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.sd_freq_sel_lo = (rate & 0xFF);
    MM4_cntl2.mm4_cntl2_bits.sd_freq_sel_hi = ((rate >> 8) & 3);
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    /* set enable bit */
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.inter_clk_en = enable;
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;

    /* Wait for clock to become stable. * TBD * Add timeout */
    /* need to lock on PLL_ENABLE, 0x2C bit[3] when Host is V4 or higher. */
    if (enable) {
        int i = 0;
        do {
            MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
            /* delay_1ms(1); */
            sd_delay(1);
            i++;
        } while (!MM4_cntl2.mm4_cntl2_bits.inter_clk_stable && i < 150);

        if (i >= 150)
            return TIMEOUT_ERROR;
    }
    return NO_ERROR;
}

/**
 * @brief Enable/disable PLL clock for SD/MMC controller
 * @details When Host Version4 Enable=1, this bit activates the PLL.
 *          When Host Version4 Enable=0, INTERNAL_CLK_EN bit may be used to activate PLL.
 *          The value is reflected on the card_clk_en signal.
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable PLL (1=Enable, 0=Disable)
 * @return NO_ERROR on success, TIMEOUT_ERROR if clock stabilization times out
 */
uint_t sdhc_clock_pll_enable(p_mm4_sdmmc_context_t p_context, int enable)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);

    /* set enable bit */
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.pll_enable = enable;
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;

    /* Wait for clock to become stable. * TBD * Add timeout */
    /* need to lock on PLL_ENABLE, 0x2C bit[3] when Host is V4 or higher. */
    if (enable) {
        int i = 0;
        do {
            MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
            /* delay_1ms(1); */
            sd_delay(1);
            i++;
        } while (!MM4_cntl2.mm4_cntl2_bits.inter_clk_stable && i < 150);

        if (i >= 150)
            return TIMEOUT_ERROR;
    }
    return NO_ERROR;
}

/**
 * @brief Enable/disable MMC bus clock output to card
 * @details Start/stop MMC bus clock. Only after starting interface clock,
 *          communication between controller and card is possible. The interface
 *          clock is SD0 source clock divided by clock divider.
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable bus clock (1=Enable, 0=Disable)
 */
void sdhc_switch_bus_clock(p_mm4_sdmmc_context_t p_context, int enable)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    LOG_ERROR(LOG_MOD_EMMC, "read back clk reg value is: 0x%08x\n", MM4_cntl2.mm4_cntl2_value);

    MM4_cntl2.mm4_cntl2_bits.mm4clken = enable;

    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    LOG_INFO(LOG_MOD_EMMC,
             "write back clk reg value is: 0x%08x\n",
             MM4_cntl2.mm4_cntl2_value);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    LOG_INFO(LOG_MOD_EMMC,
             "read check clk reg value is: 0x%08x\n",
             MM4_cntl2.mm4_cntl2_value);
    return;
}

/**
 * @brief Set bus clock rate safely
 * @details Set a new MMC bus clock rate. This function stops and resumes bus clock
 *          with proper sequencing to ensure clock stability.
 * @param p_context Pointer to MMC context structure
 * @param rate Bus clock speed setting
 * @return NO_ERROR on success, error code on failure
 */
uint_t sdhc_set_bus_rate(p_mm4_sdmmc_context_t p_context, uint_t rate)
{
    uint_t ret = NO_ERROR;

    /* Request bus clock stop, set rate */
    /* wait for internal clock stable. */
    sdhc_switch_bus_clock(p_context, DISABLE);
    /* per Will, Dolphin SD need a 2 clock period delay between */
    /* SDCLK disable and internal clock disable */
    /* 100us should be enough since 400KHz SDCLK */
    /* clock period is 5000ns/5us */
    sd_delay(1);
    /* BG6CD/NIUE design, internal clock must be off to change clock divider */
    /* and on again to sync to target clock. */
    ret = sdhc_switch_internal_bus_clock(p_context, DISABLE, rate);
    /* better to enable SDCLK after internal clock is stable */
    /* make sure internal clock is stable */
    sd_delay(1);
    ret = sdhc_switch_internal_bus_clock(p_context, ENABLE, rate);
    /* upper level to decide enable SDCLK or not */
    /* SPEC sequence of clock change doesn't include such definition. */
    /* SDHC_SwitchBusClock(p_context, ENABLE); */
    return ret;
}

/**
 * @brief Configure interrupt sources for SD/MMC controller
 * @details This routine unmasks and enables or masks and disables required
 *          interrupts needed by the driver.
 * @param p_context Pointer to MMC context structure
 * @param desire Enable or disable the interrupts (1=Enable, 0=Disable)
 * @param sdma_intr_enable SDMA interrupt enable setting
 * @param platform_type Platform type identifier
 */
void sdhc_enable_disable_int_sources(p_mm4_sdmmc_context_t p_context,
                                     uint8_t desire,
                                     uint32_t sdma_intr_enable,
                                     uint32_t platform_type)
{
    P_MM4_I_STAT pMM4_I_STAT;
    MM4_I_STAT_UNION MM4_i_stat;

    /* Capture existing Value */
    pMM4_I_STAT = (P_MM4_I_STAT)(&p_context->mmc4_reg->mm4_i_sig_en);

    MM4_i_stat.mm4_i_stat_value = *(vuint_t *)pMM4_I_STAT;
    /* Route the interrupt signal enable register */
    MM4_i_stat.mm4_i_stat_bits.cmdcomp = desire;
    MM4_i_stat.mm4_i_stat_bits.xfrcomp = desire;
    MM4_i_stat.mm4_i_stat_bits.bufwrrdy = desire;
    MM4_i_stat.mm4_i_stat_bits.bufrdrdy = desire;
    /* KT added for card detection */
    MM4_i_stat.mm4_i_stat_bits.cdins = desire;
    MM4_i_stat.mm4_i_stat_bits.cdrem = desire;
    /*  */
    MM4_i_stat.mm4_i_stat_bits.cdint = desire;
    MM4_i_stat.mm4_i_stat_bits.errint = desire;
    MM4_i_stat.mm4_i_stat_bits.cmdtout = desire;   /* KT added */
    MM4_i_stat.mm4_i_stat_bits.cmdcrcerr = desire; /* KT added */
    MM4_i_stat.mm4_i_stat_bits.cmdenderr = desire;
    MM4_i_stat.mm4_i_stat_bits.cmdidxerr = desire; /*  */
    MM4_i_stat.mm4_i_stat_bits.datatout = desire;
    MM4_i_stat.mm4_i_stat_bits.datacrcerr = desire;
    MM4_i_stat.mm4_i_stat_bits.dataenderr = desire;

    if (sdma_intr_enable == 1) {
        MM4_i_stat.mm4_i_stat_bits.dmaint = desire; /* KT added */
        MM4_i_stat.mm4_i_stat_bits.ac12err =
                desire; /* KT added auto CMD12 error */
        MM4_i_stat.mm4_i_stat_bits.admaerr = desire; /* TB added adma error */
                                                     /* interrupt */
    }

    MM4_i_stat.mm4_i_stat_bits.boot_ack_err = desire; /* Lig added */

    /* Write it out */
    *(vuint_t *)pMM4_I_STAT = MM4_i_stat.mm4_i_stat_value;

    /* Now remove the masks */
    pMM4_I_STAT = (P_MM4_I_STAT)(&p_context->mmc4_reg->mm4_i_stat_en);
    MM4_i_stat.mm4_i_stat_value = *(vuint_t *)pMM4_I_STAT;
    MM4_i_stat.mm4_i_stat_bits.cmdcomp = desire;
    /* we handle xfrcomp interrupt in separate function */
    /* MARVELL LEAGACY IP has the problem of reporting xfrcomp interrupt */
    /* twice. */
    /* MM4_i_stat.mm4_i_stat_bits.xfrcomp = Desire; */
    MM4_i_stat.mm4_i_stat_bits.bufwrrdy = desire;
    MM4_i_stat.mm4_i_stat_bits.bufrdrdy = desire;
    /* KT added for card detection */
    MM4_i_stat.mm4_i_stat_bits.cdins = desire;
    MM4_i_stat.mm4_i_stat_bits.cdrem = desire;
    /*  */

    /* if platform is ASIC */
    if (platform_type == 1) {
        MM4_i_stat.mm4_i_stat_bits.cdint =
                desire; /*  --> Satya  ; KT removed the workaround */
    }

    MM4_i_stat.mm4_i_stat_bits.errint = desire;
    MM4_i_stat.mm4_i_stat_bits.cmdtout = desire;
    MM4_i_stat.mm4_i_stat_bits.cmdcrcerr = desire; /* KT added */
    MM4_i_stat.mm4_i_stat_bits.cmdenderr = desire; /*  */
    MM4_i_stat.mm4_i_stat_bits.cmdidxerr = desire; /*  */
    MM4_i_stat.mm4_i_stat_bits.datatout = desire;
    MM4_i_stat.mm4_i_stat_bits.datacrcerr = desire;
    MM4_i_stat.mm4_i_stat_bits.dataenderr = desire;

    if (sdma_intr_enable == 1) {
        MM4_i_stat.mm4_i_stat_bits.dmaint = desire; /* KT added */
        MM4_i_stat.mm4_i_stat_bits.ac12err =
                desire; /* KT added auto CMD12 error */
        MM4_i_stat.mm4_i_stat_bits.admaerr = desire; /* TB added adma error */
                                                     /* interrupt */
    }

    MM4_i_stat.mm4_i_stat_bits.boot_ack_err = desire; /* Lig added */

    /* Write it out */
    *(vuint_t *)pMM4_I_STAT = MM4_i_stat.mm4_i_stat_value;

    LOG_INFO(LOG_MOD_EMMC,
             "MM4_i_stat.mm4_i_stat_value is 0x%x\n",
             MM4_i_stat.mm4_i_stat_value);

    return;
}

/**
 * @brief Set data timeout counter value
 * @details Set the data response timeout value that will be written into DTOCNTR.
 * @param p_context Pointer to MMC context structure
 * @param counter_value The timeout counter value to be set
 */
void sdhc_set_data_timeout(p_mm4_sdmmc_context_t p_context,
                           uint_t counter_value)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    /* Set the register */
    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    LOG_INFO(LOG_MOD_EMMC,
             "read back clk reg value is: 0x%08x\n",
             MM4_cntl2.mm4_cntl2_value);
    MM4_cntl2.mm4_cntl2_bits.dtocntr = counter_value;
    LOG_INFO(LOG_MOD_EMMC, "write value 0x%x\n", MM4_cntl2.mm4_cntl2_value);
    /* Write Back */
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    LOG_INFO(LOG_MOD_EMMC,
             "read check clk reg value is: 0x%08x\n",
             MM4_cntl2.mm4_cntl2_value);
    return;
}

/**
 * @brief Software reset of data circuit
 * @details This function will induce a software reset of all MMC4 data lines.
 * @param p_context Pointer to MMC context structure
 */
void sdhc_data_swreset(p_mm4_sdmmc_context_t p_context)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    /* Set the register */
    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.datswrst = 1;

    /* Write Back */
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    return;
}

/**
 * @brief Full software reset of controller
 * @details This function will induce a full software reset of all MMC4 components
 *          except MM4_CAPX register.
 * @param p_context Pointer to MMC context structure
 */
void sdhc_full_swreset(p_mm4_sdmmc_context_t p_context)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    /* Set the register */
    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.mswrst = 1;

    /* Write Back */
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    return;
}

/**
 * @brief Software reset of command circuit
 * @details This function will induce a software reset of all MMC4 command lines.
 * @param p_context Pointer to MMC context structure
 */
void sdhc_cmdswreset(p_mm4_sdmmc_context_t p_context)
{
    P_MM4_CNTL2 pMM4_CNTL2;
    MM4_CNTL2_UNION MM4_cntl2;

    /* Set the register */
    pMM4_CNTL2 = (P_MM4_CNTL2)(&p_context->mmc4_reg->mm4_cntl2);
    MM4_cntl2.mm4_cntl2_value = *(vuint_t *)pMM4_CNTL2;
    MM4_cntl2.mm4_cntl2_bits.cmdswrst = 1;

    /* Write Back */
    *(vuint_t *)pMM4_CNTL2 = MM4_cntl2.mm4_cntl2_value;
    return;
}

/**
 * @brief Send command to SD/MMC card
 * @details Set up the controller registers to start the transaction to communicate
 *          with the card for command. The commands are clearly defined in the
 *          MMC specification.
 * @param p_sdmmcp Pointer to SDMMC properties structure
 * @param p_cmd Pointer to command descriptor containing command index, argument,
 *              and command type information
 */
void sdhc_send_command(p_sdmmc_properties_t p_sdmmcp, p_cmd_descriptor p_cmd)
{
    mm4_cmd_xfrmd_union xfrmd;
    P_MM4_STATE pMM4_STATE;
    p_mm4_blk_cntl pMM4_BLK_CNTL;

    p_mm4_sdmmc_context_t p_context =
            (p_mm4_sdmmc_context_t)p_sdmmcp->pContext;
    /* Make sure the controller is ready to accept the next command */
    unsigned int mm4_regaddr =
            (unsigned int)(unsigned long)(p_context->mmc4_reg);
    /*    unsigned char keych=0; */
    LOG_INFO(LOG_MOD_EMMC, "mm4_reg address got is: 0x%08x\n", mm4_regaddr);

    pMM4_STATE = (P_MM4_STATE)&p_context->mmc4_reg->mm4_state;
    while ((pMM4_STATE->dcmdinhbt && p_cmd->pxfrcmd_struct->dpsel) ||
           (pMM4_STATE->ccmdinhbt)) {
        LOG_INFO(LOG_MOD_EMMC,
                 "MM4 state address is: 0x%08x, value is: 0x%08x\n",
                 pMM4_STATE,
                 p_context->mmc4_reg->mm4_state);
    } /* Wait. */

    /* Set DDR address (host buffer for read/write) */
    /* fill in data transfer related block count, block size, sdma */
    /* address */
    pMM4_BLK_CNTL = (p_mm4_blk_cntl)&p_context->mmc4_reg->mm4_blk_cntl;
    /* dbg check */
    LOG_INFO(LOG_MOD_EMMC, "pCMD sdma_addr is: 0x%08x\n", p_cmd->sdma_addr);
    LOG_INFO(LOG_MOD_EMMC,
             "block count in sendCommand is: %d\n",
             p_cmd->block_cnt);

    p_context->mmc4_reg->mm4_sysaddr = p_cmd->sdma_addr;
    pMM4_BLK_CNTL->blk_cnt = p_cmd->block_cnt;
    if (SD_DMA_MODE_SDMA_VER4 == p_sdmmcp->SDMA_Mode) {
        p_context->mmc4_reg->mm4_adma_system_address[0] = p_cmd->sdma_addr;
        pMM4_BLK_CNTL->blk_cnt = 0;
        ;
        p_context->mmc4_reg->mm4_sysaddr = p_cmd->block_cnt;
    }

    /* sd_reg_check(mm4_regaddr + 0x00); */

    /* get block field register */
    /* Set block fields */

    pMM4_BLK_CNTL->dma_bufsz = p_cmd->sdma_buf_bdry;
    pMM4_BLK_CNTL->xfr_blksz = p_cmd->block_size;

    sd_reg_check(mm4_regaddr + 0x04);

    /* Set the Argument Field */
    p_context->mmc4_reg->mm4_arg = p_cmd->argument;

    /* used for SD ISR */
    /* assign at diag_sdio command wrapper */
    /* p_sdmmcp->Trans.RespType = pCMD->pxfrcmd_struct->res_type; */

    /* Set the Transfer Command fields, 0x0c */
    /* set the bit field accordingly */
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
    xfrmd.mm4_cmd_xfrmd_bits.crcchken = p_cmd->pxfrcmd_struct->crcchken;
    xfrmd.mm4_cmd_xfrmd_bits.idxchken = p_cmd->pxfrcmd_struct->idxchken;
    xfrmd.mm4_cmd_xfrmd_bits.dpsel = p_cmd->pxfrcmd_struct->dpsel;
    xfrmd.mm4_cmd_xfrmd_bits.cmd_type = p_cmd->pxfrcmd_struct->cmd_type;
    xfrmd.mm4_cmd_xfrmd_bits.cmd_idx = p_cmd->pxfrcmd_struct->cmd_idx;
    xfrmd.mm4_cmd_xfrmd_bits.reserved4 = p_cmd->pxfrcmd_struct->reserved4;
    LOG_INFO(LOG_MOD_EMMC,
             "pCMD XFR register value is: 0x%08x\n",
             *(p_cmd->pxfrcmd_struct));

    LOG_INFO(LOG_MOD_EMMC,
             "Sending command: xfrmd = 0x%x \n",
             xfrmd.mm4_cmd_xfrmd_value);
    /*    do{ */
    /*        keych = get_char_timeout(1); */
    /*    }while(keych != 'Q'); */

    /*    VELOCE_TRIG(TRIG_DMA | 0x0001); */
    /* Kick off the command */
    p_context->mmc4_reg->mm4_cmd_xfrmd = xfrmd.mm4_cmd_xfrmd_value;
    __asm volatile("dsb 0xF" ::: "memory");
    __asm volatile("isb 0xF" ::: "memory");
    int i = 0;
    for (i = 0; i < 4; i++) {
        LOG_INFO(
                LOG_MOD_EMMC,
                "0x%08x: 0x%08x\n",
                mm4_regaddr + i * 4,
                *(volatile unsigned int *)(unsigned long)(mm4_regaddr + i * 4));
    }
    return;
}

/**
 * @brief Switch to 1.8V signaling
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable 1.8V signaling (1=Enable, 0=Disable)
 */
void sdhc_switch_1_p_8_signal(p_mm4_sdmmc_context_t p_context, int enable)
{
    P_MM4_ACMD12_ER p_ctrl2 =
            (P_MM4_ACMD12_ER)&p_context->mmc4_reg->mm4_acmd12_er;
    LOG_INFO(LOG_MOD_EMMC, "SD 0x3c value is 0x%x\n", *(uint_t *)(p_ctrl2));
    p_ctrl2->sgh_v18_en = enable;
    LOG_INFO(LOG_MOD_EMMC, "SD 0x3c value is 0x%x\n", *(uint_t *)(p_ctrl2));
    return;
}

/**
 * @brief Enable card detection interrupt
 * @param p_context Pointer to MMC context structure
 * @param desire Enable/disable card detection interrupt (1=Enable, 0=Disable)
 */
void sdhc_cd_int_enable(p_mm4_sdmmc_context_t p_context, uint8_t desire)
{
    /* set cdInt INT */
    sdhc_enable_interrupt(p_context, CD_INT, desire);
    LOG_INFO(LOG_MOD_EMMC,
             " Card Interrupt is %s.\n ",
             desire == 1 ? "ENABLED" : "DISABLED");
    return;
}

/**
 * @brief Enable command completion interrupt
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable command completion interrupt (1=Enable, 0=Disable)
 */
void sdhc_enable_cmd_interrupt(p_mm4_sdmmc_context_t p_context,
                               unsigned int enable)
{
    /* set CMD INT */
    sdhc_enable_interrupt(p_context, CMD_COMP, enable);
    return;
}

/**
 * @brief Enable transfer completion interrupt
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable transfer completion interrupt (1=Enable, 0=Disable)
 */
void sdhc_enable_xfr_interrupt(p_mm4_sdmmc_context_t p_context,
                               unsigned int enable)
{
    /* set XFR INT */
    sdhc_enable_interrupt(p_context, XFR_COMP, enable);
    return;
}

/**
 * @brief Enable block gap event interrupt
 * @param p_context Pointer to MMC context structure
 * @param enable Enable/disable block gap event interrupt (1=Enable, 0=Disable)
 */
void sdhc_enable_gap_interrupt(p_mm4_sdmmc_context_t p_context,
                               unsigned int enable)
{
    /* set GAP INT */
    sdhc_enable_interrupt(p_context, BGEVENT, enable);
    LOG_INFO(LOG_MOD_EMMC, "\n  GAP INT: %d", enable);
    return;
}

/**
 * @brief Generic interrupt control function
 * @details Enable or disable specific interrupt sources by location.
 * @param p_context Pointer to MMC context structure
 * @param loc Interrupt location/type identifier
 * @param enable Enable/disable interrupt (1=Enable, 0=Disable)
 */
void sdhc_enable_interrupt(p_mm4_sdmmc_context_t p_context,
                           int loc,
                           unsigned int enable)
{
    P_MM4_I_STAT_EN pMM4_I_STAT_EN;
    P_MM4_I_SIGN_EN pMM4_I_SIGN_EN;
    MM4_I_STAT_UNION MM4_i_stat;

    /* Capture existing Value */
    pMM4_I_SIGN_EN = (P_MM4_I_SIGN_EN)(&p_context->mmc4_reg->mm4_i_sig_en);
    pMM4_I_STAT_EN = (P_MM4_I_STAT_EN)(&p_context->mmc4_reg->mm4_i_stat_en);

    MM4_i_stat.mm4_i_stat_value = *(vuint_t *)pMM4_I_STAT_EN;
    LOG_INFO(LOG_MOD_EMMC,
             "Interrupt Signal enable value is 0x%x",
             MM4_i_stat.mm4_i_stat_value);

    /* Route the interrupt signal enable register */
    MM4_i_stat.mm4_i_stat_value &= ~(1 << loc);
    MM4_i_stat.mm4_i_stat_value |= ((enable & 0x1) << loc);

    *(vuint_t *)pMM4_I_STAT_EN = MM4_i_stat.mm4_i_stat_value;

    /* Route the interrupt signal enable register */
    *(vuint_t *)pMM4_I_SIGN_EN = MM4_i_stat.mm4_i_stat_value;

    MM4_i_stat.mm4_i_stat_value = *(vuint_t *)pMM4_I_STAT_EN;
    LOG_INFO(LOG_MOD_EMMC,
             "Interrupt Signal enable value is 0x%x\n",
             MM4_i_stat.mm4_i_stat_value);
    return;
}

void delay_loops(unsigned int n)
{
    unsigned int i = 0;
    n <<= 10;
    do {
        i++;
    } while (i < n);
}

/* ZL: Dolphin_BG7_PHY_bring_up_sequence.xlsx */
/* CLK DelayLine Settings Change Sequence */
unsigned int sdhc_clkdelay_line_setting(p_mm4_sdmmc_context_t p_context,
                                        unsigned int delay_value,
                                        unsigned int extdlyen)
{
    unsigned int ret = 0;
    unsigned int mm4_regaddr = (unsigned long)(p_context->mmc4_reg);

    if (delay_value > 127)
        return 1;

    dl_regs_0_union DL_regs_0;

    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);

    /* 1: If enabled, stop SD/eMMC Device clock */
    sdhc_switch_bus_clock(p_context, DISABLE);

    /* 2: Wait for it to reflect on card2clk_on, more than 2500 ns */
    sd_delay(3);

    /* 3: Prepares DealyLine for code update : BYPASSMODE */
    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);
    DL_regs_0.dl_regs_0_bits.update_dc = 1;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);

    /* 4: Set Delayline delay code value */
    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);
    DL_regs_0.dl_regs_0_bits.cckdl_dc = delay_value;
    if (extdlyen)
        DL_regs_0.dl_regs_0_bits.extdly_en = 1;
    else
        DL_regs_0.dl_regs_0_bits.extdly_en = 0;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);

    /* 5: Enable DelayLine output : DLMODE */
    sd_reg_get(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);
    DL_regs_0.dl_regs_0_bits.update_dc = 0;
    sd_reg_set(mm4_regaddr + PHY_COMMDL_CNFG_REG_OFFSET,
               DL_regs_0.dl_regs_0_value);

    /* 6: Restart SD/eMMC Device clock */
    sdhc_switch_bus_clock(p_context, ENABLE);

    return ret;
}
