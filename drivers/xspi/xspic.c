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
 * @file xspic.c
 *
 * @brief This file contains functions that handle xSPI controller operations
 *
 * @details The SR100 chip contains xSPI controller and xSPI PHY which are used to communicate with the external flash device.
 */

//****************************** Include files *********************************

#include <stdlib.h>
#include <string.h>
#include "xspic.h"
#include "timer.h"
#include "xspi_init_params.h"
#include "xspi_ctrl_registers.h"
#include "xspi_phy_registers.h"
#include "logger.h"
#include "xspi_lld.h"
// Hardware Macros
#include "hw_reg_macro.h"
//**************************** Macro definitions *******************************

#define ROUND_UP_A_DIV_B(a, b)        (((a - 1) / b) + 1)

#define RMP_ADDR_EN                   1                 //1-enable, 0-disable

#define XSPIC_CMD_STATUS_FAILED       (1 << 14)
#define XSPIC_CMD_STATUS_COMPLETED    (1 << 15)

#define XSPIC_INTR_MASK ( \
        XSPI_CTRL_intr_enable__intr_en_MASK      | \
        XSPI_CTRL_intr_enable__cmd_ignored_en_MASK | \
        XSPI_CTRL_intr_enable__dir_crc_err_en_MASK | \
        XSPI_CTRL_intr_enable__dir_dqs_err_en_MASK | \
        XSPI_CTRL_intr_enable__dir_cmd_err_en_MASK | \
        XSPI_CTRL_intr_enable__dir_dev_err_en_MASK | \
        XSPI_CTRL_intr_enable__sdma_err_en_MASK  | \
        XSPI_CTRL_intr_enable__sdma_trigg_en_MASK)

#define FLASH_STATUS_REG_WIP_BIT    0
#define FLASH_STATUS_REG_WEL_BIT    1

#define RDSR_REG0 0
#define RDSR_REG1 1


#define XSPI_CTX(id, BASE, PHY_BASE,GLOBAL_BASE, MEM_BASE, IRQn, TX_FIFO, RX_FIFO, mode)            \
    xspi_ctx_t ctx_##id = {                             \
        .base_address  = BASE,                          \
        .phy_address   = PHY_BASE,                      \
        .global_base   = GLOBAL_BASE,                   \
        .mem_base      = MEM_BASE,                      \
        .irqn          = PERIF_XSPI_IRQn,               \
        .event_cb_func = NULL,                          \
        .user_data     = NULL,                          \
        .rdsr_cmd      = XSPI_OP_RDSR,                  \
        .wrsr_cmd      = XSPI_OP_WRSR,                  \
        .wren_cmd      = XSPI_OP_WREN,                  \
        .current_io   = IO1,                            \
        .current_edge  = SDR,                           \
    };

SOC_XSPI_LIST
#undef XSPI_CTX

xspi_ctx_t * const xspi_ctx_map[] = {
#define XSPI_CTX(id, BASE, PHY_BASE, GLOBAL_BASE, MEM_BASE, IRQn, TX_FIFO, RX_FIFO, mode) &ctx_##id,
    SOC_XSPI_LIST
#undef XSPI_CTX
};

static xspi_ctx_t *get_xspi_ctx(xspi_instance_en id)
{
    if (id >= XSPI_INSTANCE_COUNT)
        return NULL;
    return xspi_ctx_map[id];
}

static uint32_t xspic_check_interrupts(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    uint32_t intr;
    uint32_t mask = ctx->irq_mask;

    return xspi_check_interrupts(ctx->base_address, mask);
}

static void xspic_trigger_command(uint32_t base, void *cmd, void *glue) {
    xspi_trigger_command(base, cmd);
    if (glue) {
        xspi_trigger_command(base, glue);
    }
}

enum io_lines xspi_get_io_mode(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    return ctx->current_io;
}

enum data_rate xspi_get_data_rate(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    return ctx->current_edge;
}

void xspi_set_chip_select(uint32_t instance_id, uint8_t bank_sel)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    ctx->bank_num = bank_sel;
}

static void print_direct_cfg_regs(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_prog_seq_cfg_0:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_prog_seq_cfg_0_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_read_seq_cfg_0:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_read_seq_cfg_0_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_we_seq_cfg_0:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_we_seq_cfg_0_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_0:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_0_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_1:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_1_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_2:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_2_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_3:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_3_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_4:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_4_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_5:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_5_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_7:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_7_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_8:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_8_OFFSET));
    LOG_INFO(LOG_MOD_XSPI,"XSPI_CTRL_stat_seq_cfg_10:%x \n", hw_reg_read(ctx->base_address + XSPI_CTRL_stat_seq_cfg_10_OFFSET));

}

void xspic_direct_read_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_read_seq_params_t seq_cfg;

    seq_cfg.dummy_cnt     = cfg->dummy_count;
    seq_cfg.data_edge     = cfg->data_mode >> 3 & 0x7;
    seq_cfg.data_ios      = cfg->data_mode & 0x7;
    seq_cfg.addr_edge     = cfg->addr_mode >> 3 & 0x7;
    seq_cfg.addr_ios      = cfg->addr_mode & 0x7;
    seq_cfg.addr_cnt      = cfg->addr_bytes;
    seq_cfg.cmd_edge      = cfg->cmd_mode >> 3 & 0x7;
    seq_cfg.cmd_ios       = cfg->cmd_mode & 0x7;
    seq_cfg.cmd_val       = cfg->stig_cmd;

    seq_cfg.cmd_ext_val   = cfg->ext_cmd;         /* No extended command */
    seq_cfg.cmd_ext_en    = cfg->ext_cmd_en;
    seq_cfg.mb_en         = 0;
    seq_cfg.mb_dummy_cnt  = 0;
    seq_cfg.latency_cnt   = 0;
    seq_cfg.hf_bound_en   = 0;
    seq_cfg.mask_cmd_mod  = 0;

    xspi_direct_cfg_read(ctx->base_address, &seq_cfg);
}

void xspic_direct_prog_PP_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_prog_seq_params_t prog_cfg;

    /* prog_seq_cfg_0 settings */
    prog_cfg.dummy_cnt     = cfg->dummy_count;           /* No dummy cycles */
    prog_cfg.data_edge     = cfg->data_mode >> 3 & 0x7;
    prog_cfg.data_ios      = cfg->data_mode & 0x7;
    prog_cfg.addr_edge     = cfg->addr_mode >> 3 & 0x7;
    prog_cfg.addr_ios      = cfg->addr_mode & 0x7;
    prog_cfg.addr_cnt      = cfg->addr_bytes;
    prog_cfg.cmd_edge      = cfg->cmd_mode >> 3 & 0x7;
    prog_cfg.cmd_ios       = cfg->cmd_mode & 0x7;
    prog_cfg.cmd_val       = cfg->stig_cmd;

    /* prog_seq_cfg_1 settings */
    prog_cfg.cmd_ext_val   = cfg->ext_cmd;           /* No extended command value */
    prog_cfg.cmd_ext_en    = cfg->ext_cmd_en;           /* Command extension disabled */
    prog_cfg.latency_cnt   = 0;           /* No latency */
    prog_cfg.mask_cmd_mod  = 0;           /* PROFILE2 variant bit disabled */
    xspi_direct_cfg_program(ctx->base_address, &prog_cfg);
}

void xspic_direct_wel_cfg(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    xspi_direct_wel_cfg(ctx->base_address, IO1, SDR, 0xf9);
}

void xspic_direct_wel_disable(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    xspi_direct_wel_disable(ctx->base_address);
}

void xspic_direct_get_default_stat_cfg(uint32_t instance_id, xspi_status_seq_params_t* seq_cfg)
{
    seq_cfg->cfg_0.value = 0;
    seq_cfg->cfg_1.value = 0;
    seq_cfg->cfg_2.value = 0x5000005;
    seq_cfg->cfg_3.value = 0xFA0000FA;
    seq_cfg->cfg_4.value = 0xF00;
    seq_cfg->cfg_5.value = 0x40;
    seq_cfg->cfg_7.value = 0;
    seq_cfg->cfg_8.value = 0;
    seq_cfg->cfg_10.value = 0;
}

void xspic_direct_set_stat_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg, xspi_status_seq_params_t *seq_cfg)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    seq_cfg->cfg_0.data_edge     = cfg->data_mode >> 3 & 0x7;
    seq_cfg->cfg_0.data_ios      = cfg->data_mode & 0x7;
    seq_cfg->cfg_0.addr_edge     = cfg->addr_mode >> 3 & 0x7;
    seq_cfg->cfg_0.addr_ios      = cfg->addr_mode & 0x7;
    seq_cfg->cfg_0.addr_cnt      = cfg->addr_bytes;
    seq_cfg->cfg_0.cmd_ext_en    = cfg->ext_cmd_en;
    seq_cfg->cfg_0.cmd_edge      = cfg->cmd_mode >> 3 & 0x7;
    seq_cfg->cfg_0.cmd_ios       = cfg->cmd_mode & 0x7;
    xspi_direct_cfg_status(ctx->base_address, seq_cfg);
}

xspi_status_en xspic_stig_cmd_rdsr(uint32_t instance_id, uint32_t reg, uint32_t len, uint32_t *stat)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_cmd_cfg_t cmd_rdsr = {ctx->rdsr_cmd, ctx->rdsr_cmd, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}};

    return xspic_stig_cmd_read(instance_id, &cmd_rdsr, reg, len, stat);
}

xspi_status_en xspic_stig_cmd_wrsr(uint32_t instance_id, uint32_t reg, uint32_t len, const uint32_t *stat)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_cmd_cfg_t cmd_wrsr = {ctx->wrsr_cmd, ctx->wrsr_cmd, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}};

    return xspic_stig_cmd_write(instance_id, &cmd_wrsr, reg, len, stat);
}

xspi_status_en xspic_wait_for_wip(uint32_t instance_id, uint32_t timeout_ms)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time, sr1_value = 0;

    // wait till program completed: read the status addr and poll on WIP bit (write in progress)
    if (xspic_stig_cmd_rdsr(instance_id, RDSR_REG0, 1, &sr1_value) != XSPI_DRIVER_OK)
            return XSPI_DRIVER_ERROR_FAIL;

    timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    start_time = syscount_low_cur;

    while ((sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT)) && ((syscount_low_cur - start_time) < timeout_ms))
    {
        if (xspic_stig_cmd_rdsr(instance_id, RDSR_REG0, 1, &sr1_value) != XSPI_DRIVER_OK)
            return XSPI_DRIVER_ERROR_FAIL;

        timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    }

    if (sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT)) {
        return XSPI_DRIVER_ERROR_TIMEOUT;
    }

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_wait_for_wel(uint32_t instance_id, uint8_t wel_opcode, uint32_t timeout_ms)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t mode = 0, sr1_value = 0, start_time;
    xspi_cmd_cfg_t cmd_wel = {wel_opcode, wel_opcode, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}} ;

    mode = xspic_set_ctrl_work_mode(instance_id, false, 0);

    if(xspic_wait_for_idle(instance_id) != XSPI_DRIVER_OK)
        return XSPI_DRIVER_ERROR_FAIL;

    /* switch to STIG mode */
    if (XSPI_DRIVER_OK != xspic_set_ctrl_work_mode(instance_id, true, STIG)) {
        LOG_ERROR(LOG_MOD_XSPI, "%s %d Failed to switch to STIG mode\n", __func__, __LINE__);
        ret_code = XSPI_DRIVER_ERROR_FAIL;
        goto error_exit;
    }

    if (xspic_stig_cmd_rdsr(instance_id, RDSR_REG0, 1, &sr1_value) != XSPI_DRIVER_OK) {
            ret_code = XSPI_DRIVER_ERROR_FAIL;
            goto error_exit;
    }

    timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    start_time = syscount_low_cur;

    // pending for WEL
    while (!(sr1_value & (1 << FLASH_STATUS_REG_WEL_BIT)) && ((syscount_low_cur - start_time) < timeout_ms)) {
        //WEL command to the bus
        xspic_stig_cmd_write(instance_id, &cmd_wel, 0, 0, NULL);

        if (xspic_stig_cmd_rdsr(instance_id, RDSR_REG0, 1, &sr1_value) != XSPI_DRIVER_OK) {
            ret_code = XSPI_DRIVER_ERROR_FAIL;
            goto error_exit;
        }
    }

    if (!(sr1_value & (1 << FLASH_STATUS_REG_WEL_BIT))) {
        LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %d, WEL bit is not set\n", __func__, instance_id);
        ret_code = XSPI_DRIVER_ERROR_TIMEOUT;
        goto error_exit;
    }

error_exit:
    /* switch to original mode */
    if (XSPI_DRIVER_OK != xspic_set_ctrl_work_mode(instance_id, true, mode)) {
        LOG_ERROR(LOG_MOD_XSPI, "%s %d Failed to switch to STIG mode\n", __func__, __LINE__);
        ret_code = XSPI_DRIVER_ERROR_FAIL;
        goto error_exit;
    }
    return ret_code;
}

xspi_status_en xspic_cmd_cfg_write(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t cmd_reg[], uint32_t glue_reg[], uint32_t addr, uint32_t size)
{
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_stig_cmd_prog_config_t cfg = {0};
    xspi_stig_glue_cfg_t glue_cfg = {0};

    xspi_cmd_cfg_to_prog_cfg(cmd, &cfg, addr, size, cmd->mode[0], cmd->mode[1], 0);
    cfg.bank_num = ctx->bank_num;
    cfg.instr_link = size >2 ? 1 : 0;
    cfg.mode_bytes = size >2 ? 0 : size;
    xspi_cmd_cfg_pack(&cfg, cmd_reg);

    if (glue_reg) {
        xspi_cmd_cfg_to_glue_cfg(&glue_cfg, size, cmd->dummy_count, cmd->data_mode, cmd->swap, 1);
        glue_cfg.bank_num = ctx->bank_num;
        xspi_glue_cfg_pack(&glue_cfg, glue_reg);
    }

    return ret_code;
}

xspi_status_en xspic_cmd_cfg_read(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t cmd_reg[], uint32_t glue_reg[], uint32_t addr, uint32_t size)
{
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    xspi_stig_cmd_prog_config_t cfg = {0};
    xspi_stig_glue_cfg_t glue_cfg = {0};

    //xspi_cmd_cfg_read(cmd, cmd_reg, glue_reg, addr, size);

    xspi_cmd_cfg_to_prog_cfg(cmd, &cfg, addr, size, cmd->mode[0], cmd->mode[1], 1);
    cfg.bank_num = ctx->bank_num;
    xspi_cmd_cfg_pack(&cfg, cmd_reg);

    if(glue_reg) {
        xspi_cmd_cfg_to_glue_cfg(&glue_cfg, size, cmd->dummy_count, cmd->data_mode, cmd->swap, 0);
        glue_cfg.bank_num = ctx->bank_num;
        xspi_glue_cfg_pack(&glue_cfg, glue_reg);
    }

    return ret_code;
}

void xspic_direct_write(uint32_t instance_id, uint32_t addr, uint32_t transfer_size, const char* buff) {
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    if(!ctx) {
        LOG_ERROR(LOG_MOD_XSPI, "Invalid XSPI instance ID: %d\n", instance_id);
        return;
    }
    xspi_direct_write(ctx->base_address, ctx->mem_base + addr, transfer_size, buff);
}

void xspic_direct_read(uint32_t instance_id, uint32_t addr, uint32_t transfer_size, char* buff) {
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    if(!ctx) {
        LOG_ERROR(LOG_MOD_XSPI, "Invalid XSPI instance ID: %d\n", instance_id);
        return;
    }
    memcpy(buff, (const void *)(ctx->mem_base + addr), transfer_size);
}

xspi_status_en xspic_stig_cmd_read_data(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t addr, uint32_t size, uint32_t * buff_rd)
{
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    ret_code = xspic_stig_cmd_read(instance_id, cmd, addr, size, buff_rd);

    return ret_code;
}

xspi_status_en xspic_stig_cmd_write_data(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t addr, const void *data, uint32_t size)
{
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    ret_code = xspic_stig_cmd_write(instance_id, cmd, addr, size, data);
    return ret_code;
}

xspi_status_en xspic_wait_for_idle(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    xspi_ctrl_wait_for_idle(ctx->base_address);
    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_set_ctrl_work_mode(uint32_t instance_id, bool set, enum xspi_work_mode ctrl_work_mode)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    if (!set) {
        return hw_reg_read(ctx->base_address + XSPI_CTRL_ctrl_config_OFFSET);
    } else {
        uint32_t mode = hw_reg_read(ctx->base_address + XSPI_CTRL_ctrl_config_OFFSET);

        if (xspic_wait_for_idle(instance_id) != XSPI_DRIVER_OK)
            return XSPI_DRIVER_ERROR_FAIL;

        if (ctrl_work_mode != mode)
        {
            hw_reg_write(ctx->base_address + XSPI_CTRL_ctrl_config_OFFSET, (ctrl_work_mode << XSPI_CTRL_ctrl_config__work_mode_POS));
        }
    }
    return XSPI_DRIVER_OK;
}

static int32_t xspic_config_QE_bit(uint32_t instance_id, st_adjustment_attr* attr, bool flag)
{
    uint32_t status_reg_length=0, sr1_value, sr2_value;
    xspi_cmd_cfg_t cmd_rdsr = {attr->RD_SR1_CMD, attr->RD_SR1_CMD, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}};
    xspi_cmd_cfg_t wrsr_cfg = {attr->WR_SR_CMD, attr->WR_SR_CMD, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}};
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    sr1_value=0;
    sr2_value=0;
    if (attr->RD_SR1_CMD) {
        status_reg_length = 1;
        if(xspic_stig_cmd_read(instance_id, &cmd_rdsr, (uint32_t)RDSR_REG0, 1, &sr1_value) != XSPI_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_XSPI, "%s: status register 1 read failed\n", __func__);
        	return XSPI_DRIVER_ERROR_FAIL;
        }
        if (attr->SR_QE_BIT <= 7) {
            uint32_t qe_mask = 1U << attr->SR_QE_BIT;
            bool qe_is_set = (sr1_value & qe_mask) != 0U;
            if (qe_is_set == flag) {
                return XSPI_DRIVER_OK;
            }
        	if(flag)
                sr1_value |= qe_mask;
        	else
                sr1_value &= ~qe_mask;
        }
    }
    if (attr->RD_SR2_CMD) {
        status_reg_length++;
        cmd_rdsr.stig_cmd = attr->RD_SR2_CMD;
        cmd_rdsr.ext_cmd = attr->RD_SR2_CMD;

        if(xspic_stig_cmd_read(instance_id, &cmd_rdsr, (uint32_t)RDSR_REG0, 1, &sr2_value) != XSPI_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_XSPI, "%s: status register 2 read failed\n", __func__);
            return XSPI_DRIVER_ERROR_FAIL;
        }
        if ((attr->SR_QE_BIT < 16) && (attr->SR_QE_BIT > 7)) {
            uint32_t qe_mask = 1U << (attr->SR_QE_BIT - 8U);
            bool qe_is_set = (sr2_value & qe_mask) != 0U;
            if (qe_is_set == flag) {
                return XSPI_DRIVER_OK;
            }
        	if (flag)
                sr2_value |= qe_mask;
        	else
                sr2_value &= ~qe_mask;
        }
    }

    if (attr->WR_SR_CMD == 0) {
        LOG_ERROR(LOG_MOD_XSPI, "%s: write-status command is not configured\n", __func__);
        return XSPI_DRIVER_ERROR_FAIL;
	}

    if (xspic_wait_for_wel(instance_id, ctx->wren_cmd, ctx->timeout_100ms_in_ticks) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_XSPI, "QE: WEL wait failed\n");
        return XSPI_DRIVER_ERROR_FAIL;
    }

	if (status_reg_length == 2) {
        wrsr_cfg.mode[0] = sr2_value;
        wrsr_cfg.mode[1] = sr1_value;
        if (xspic_stig_cmd_write(instance_id, &wrsr_cfg, 0, status_reg_length, NULL) != XSPI_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_XSPI, "%s: status-register write failed\n", __func__);
            return XSPI_DRIVER_ERROR_FAIL;
        }
    }
    else if (status_reg_length == 1) {
        wrsr_cfg.mode[1]=0;
        if (attr->RD_SR2_CMD)
        	wrsr_cfg.mode[0]=sr2_value;
        else
        	wrsr_cfg.mode[0]=sr1_value;
        if (xspic_stig_cmd_write(instance_id, &wrsr_cfg, 0, status_reg_length, NULL) != XSPI_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_XSPI, "%s: status-register write failed\n", __func__);
            return XSPI_DRIVER_ERROR_FAIL;
        }
    } else {
        LOG_INFO(LOG_MOD_XSPI, "%s: no status-register read command configured\n", __func__);
        return XSPI_DRIVER_ERROR_FAIL;
	}

    if  (xspic_wait_for_wip(instance_id, ctx->timeout_100ms_in_ticks) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %u, WIP command failed\n", __func__, (unsigned int)instance_id);
        return XSPI_DRIVER_ERROR_FAIL;
    }

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_config_quad_enable(uint32_t instance_id, st_adjustment_attr* attr) {

    if (attr->Support_4_bit) {
        if (attr->Enable_QE_CMD) {
            xspi_cmd_cfg_t cmd = {attr->Enable_QE_CMD, attr->Enable_QE_CMD, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}} ;
            if (xspic_stig_cmd_write(instance_id, &cmd, 0, 0, NULL) != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: enable-quad command failed\n", __func__);
                return XSPI_DRIVER_ERROR_FAIL;
            }
        }
        else {
        	if (xspic_config_QE_bit(instance_id, attr, true) != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: failed to set QE status bit\n", __func__);
                return XSPI_DRIVER_ERROR_FAIL;
        	}
        }
    }
    else {
        if (attr->Disable_QE_CMD) {
            xspi_cmd_cfg_t cmd = {attr->Disable_QE_CMD, attr->Disable_QE_CMD, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}} ;
            if (xspic_stig_cmd_write(instance_id, &cmd, 0, 0, NULL) != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: disable-quad command failed\n", __func__);
                return XSPI_DRIVER_ERROR_FAIL;
            }
        }
        else {
            if (xspic_config_QE_bit(instance_id, attr, false) != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: failed to clear QE status bit\n", __func__);
                return XSPI_DRIVER_ERROR_FAIL;
        	}
        }
    }
    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_stig_cmd_read(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t xfer_addr, uint32_t size, uint32_t* buff_rd)
{
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time;
    uint32_t status_val = 0, mode = 0;
    uint32_t rdata;
    int32_t ret_code = XSPI_DRIVER_OK;
    uint32_t cmd_reg[5] = {0};
    uint32_t glue_reg[5] = {0};
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    //LOG_INFO(LOG_MOD_XSPI, "%s: instance_id %d, stig_cmd %02X addr 0x%X, size %d\n", __func__, instance_id, cmd->stig_cmd, xfer_addr, size);
    if( xspic_wait_for_idle(instance_id) != XSPI_DRIVER_OK)
        return XSPI_DRIVER_ERROR_FAIL;
    mode = xspic_set_ctrl_work_mode(instance_id, false, 0);

    /* switch to STIG mode */
    if (XSPI_DRIVER_OK != xspic_set_ctrl_work_mode(instance_id, true, STIG)) {
        LOG_ERROR(LOG_MOD_XSPI, "%s %d Failed to switch to STIG mode\n", __func__, __LINE__);
        return XSPI_DRIVER_ERROR_FAIL;
    }

    if(size > 2) {
        ctx->irq_mask = XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK;
        xspi_set_interrupts(ctx->base_address, true, ctx->irq_mask);
        xspic_cmd_cfg_read(instance_id, cmd, (uint32_t *)&cmd_reg, (uint32_t *)&glue_reg, xfer_addr, size);
        xspic_trigger_command(ctx->base_address, &cmd_reg, &glue_reg);
        /* wait for transfer to finish */
        timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
        start_time = syscount_low_cur;

        do {
            status_val = xspic_check_interrupts(instance_id);
            timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
        } while( (!status_val) && ((syscount_low_cur - start_time) < ctx->timeout_100ms_in_ticks));

        if (status_val == 0 || status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK) {
            ctx->irq_mask = 0;
            xspi_set_interrupts(ctx->base_address, false, 0);
            /* switch to original mode */
            xspic_set_ctrl_work_mode(instance_id, true, mode);
            LOG_ERROR(LOG_MOD_XSPI, "Failed to read data from flash\n");
            return XSPI_DRIVER_ERROR_FAIL;
        }

        //read_xspi_mem(pdev->_mem, xfer_addr, size, buff_rd);
        xspi_sdma_handle(ctx->base_address, ctx->mem_base, xfer_addr, buff_rd, &size);

        xspi_ctrl_wait_stig_instr_end(ctx->base_address);
        ctx->irq_mask = 0;
        xspi_set_interrupts(ctx->base_address, false, 0);

    } else {
        xspic_cmd_cfg_read(instance_id, cmd, (uint32_t *)&cmd_reg, (uint32_t *)&glue_reg, xfer_addr, size);
        xspic_trigger_command(ctx->base_address, &cmd_reg, &glue_reg);

        rdata = xspi_ctrl_wait_stig_instr_end(ctx->base_address);
        rdata >>= 16;
        //returns upto 16Byte
        if(size == 1) {
            rdata &= 0xFF;
        } else if(size == 2) {
            rdata &= 0xFFFF;
        }

        //avoid debug prints for RDSR command
        if(ctx->xspi_debug && cmd->stig_cmd != ctx->rdsr_cmd)
            LOG_INFO(LOG_MOD_XSPI, "READ: opcode 0x%02X addr 0x%06X, size %d data 0x%04X\n", cmd->stig_cmd, xfer_addr, size, rdata);

        *buff_rd = rdata;
    }
    xspic_set_ctrl_work_mode(instance_id, true, mode);

    return ret_code;
}

xspi_status_en xspic_stig_cmd_write(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t addr, uint32_t size, const void* data)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    uint32_t sr1_value, xspic_work_mode, status_val = 0;
    int32_t ret_code = XSPI_DRIVER_OK;
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time;
    uint32_t cmd_reg[5] = {0};
    uint32_t glue_reg[5] = {0};

    if( xspic_wait_for_idle(instance_id) != XSPI_DRIVER_OK)
        return XSPI_DRIVER_ERROR_FAIL;

    //get current work mode
    xspic_work_mode = xspic_set_ctrl_work_mode(instance_id, false, 0);
    /* switch to STIG mode */
    if (XSPI_DRIVER_OK != xspic_set_ctrl_work_mode(instance_id, true, STIG)) {
        LOG_ERROR(LOG_MOD_XSPI, "%s %d Failed to switch to STIG mode\n", __func__, __LINE__);
        return XSPI_DRIVER_ERROR_FAIL;
    }

    if (size > 2) {

        ctx->irq_mask = XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK;
        xspi_set_interrupts(ctx->base_address, true, ctx->irq_mask);

        bool is_nand_program_load = (ctx->device_type == PROFILE_NAND) &&
                                    (cmd->stig_cmd == 0x02U);   /* PROGRAM LOAD */
        /*
         * NAND PROGRAM LOAD writes only into the device cache. The actual
         * array programming happens later via PROGRAM EXECUTE, so generic
         * WEL/WIP polling should stay disabled for this phase only.
         */
        if (!is_nand_program_load) {
            ret_code = xspic_wait_for_wel(instance_id, ctx->wren_cmd, ctx->timeout_100ms_in_ticks);
            if (ret_code != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %d, WEL command failed\n", __func__, instance_id);
                xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
                return ret_code;
            }
        }

        // issue page program command to the bus
        xspic_cmd_cfg_write(instance_id, cmd, (uint32_t *)&cmd_reg, (uint32_t *)&glue_reg, addr, size);
        xspic_trigger_command(ctx->base_address, &cmd_reg, &glue_reg);

        /* wait for transfer to finish */
        timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
        start_time = syscount_low_cur;
        do {
            status_val = xspic_check_interrupts(instance_id);
            timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
        } while( (!status_val) && ((syscount_low_cur - start_time) < ctx->timeout_100ms_in_ticks));

        // in case transfer is failed switch back to original mode
        if (status_val == 0 || status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK) {
            ctx->irq_mask = 0;
            xspi_set_interrupts(ctx->base_address, false, 0);
            xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
            return XSPI_DRIVER_ERROR_FAIL;
        }
        soc_memcpy(ctx->mem_base, data, size);

        xspi_ctrl_wait_stig_instr_end(ctx->base_address);
        ctx->irq_mask = 0;
        xspi_set_interrupts(ctx->base_address, false, 0);

        if (!is_nand_program_load) {
            // wait till program completed: read the status addr and poll on WIP bit (write in progress)
            if ((ret_code = xspic_wait_for_wip(instance_id, ctx->timeout_100ms_in_ticks)) != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %d, WIP command failed\n", __func__, instance_id);
                xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
                return ret_code;
            }
        }

    } else {
        if(ctx->xspi_debug)
            LOG_INFO(LOG_MOD_XSPI, "WRITE opcode 0x%02X addr 0x%06X, size %d data 0x%04X\n", cmd->stig_cmd, addr, size, cmd->mode[0]);
        xspic_cmd_cfg_write(instance_id, cmd, (uint32_t *)&cmd_reg, NULL, addr, size);
        xspic_trigger_command(ctx->base_address, (uint32_t *)&cmd_reg, NULL);
        xspi_ctrl_wait_stig_instr_end(ctx->base_address);
    }
    // switch back to original mode
    xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_stig_cmd_erase(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t offset)
{
    xspi_status_en ret_code = XSPI_DRIVER_OK;
    uint32_t sr1_value, xspic_work_mode;
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time;

    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    // switch to STIG mode if not in STIG
    xspic_work_mode = xspic_set_ctrl_work_mode(instance_id, false, 0);
    if ((ret_code = xspic_set_ctrl_work_mode(instance_id, true, STIG)) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_XSPI, "%s %d Failed to switch to STIG mode\n", __func__, __LINE__);
        return ret_code;
    }

    if ((ret_code = xspic_wait_for_wel(instance_id, ctx->wren_cmd, ctx->timeout_100ms_in_ticks)) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %d, WEL command failed\n", __func__, instance_id);
        xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
        return ret_code;
    }

    xspic_stig_cmd_write(instance_id, cmd, offset, 0, NULL);
    // wait till erase completed: read the status reg and poll on WIP bit (write in progress)
    if  (xspic_wait_for_wip(instance_id, ctx->timeout_100ms_in_ticks) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_XSPI, "%s: instance_id %d, WIP command failed\n", __func__, instance_id);
        xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
        return XSPI_DRIVER_ERROR_FAIL;
    }

    // switch back to original mode
    xspic_set_ctrl_work_mode(instance_id, true, xspic_work_mode);
    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_init_direct(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    xspi_direct_remap_addr(ctx->base_address, RMP_ADDR_EN, ctx->mem_base);     /// re-map to 60M
    xspi_global_cfg_seq_type(ctx->base_address, ctx->device_type);

    return xspic_wait_for_idle(instance_id);
}

xspi_status_en xspic_stig_cmd_set_ios(uint32_t instance_id, enum io_lines io_bits, enum data_rate edge)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    ctx->current_io = io_bits;
    ctx->current_edge = edge;

    return XSPI_DRIVER_OK;
}


xspi_status_en xspic_ctrl_version(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    uint32_t hw_magic_num, reg_val;
    uint32_t ctrl_ver = hw_reg_read(ctx->base_address + XSPI_CTRL_xspi_ctrl_version_OFFSET);

    hw_magic_num = FIELD_GET(CDNS_XSPI_MAGIC_NUM, ctrl_ver);
    if (hw_magic_num != CDNS_XSPI_MAGIC_NUM_VALUE) {
        LOG_ERROR(LOG_MOD_XSPI,
            "Incorrect XSPI magic number: %x, expected: %x\n",
            hw_magic_num, CDNS_XSPI_MAGIC_NUM_VALUE);
        return XSPI_DRIVER_ERROR_UNSUPPORTED;
    }
    LOG_INFO(LOG_MOD_XSPI, "XSPI cdns ctrl ver number: %x\n", FIELD_GET(CDNS_XSPI_CTRL_REV, ctrl_ver));
    reg_val = hw_reg_read(ctx->base_address + XSPI_CTRL_ctrl_features_reg_OFFSET);

    LOG_INFO(LOG_MOD_XSPI, "XSPI cdns ctrl features: num_banks: %d, dma_data_width: %d\n",
        1 << FIELD_GET(CDNS_XSPI_NUM_BANKS, reg_val),
        FIELD_GET(CDNS_XSPI_DMA_DATA_WIDTH, reg_val) ? 64 : 32);

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_clk(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_init(uint32_t instance_id, uint8_t bank_sel, xspi_device_type type)
{
    int32_t ret_sts = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    /* use default commands */
    ctx->bank_num = bank_sel;
    ctx->device_type = type;
    /* ctx->xspi_debug = 1; */

    /* Initialize XSPI SOC  */
    if ((ret_sts = xspi_soc_init()) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "xspi_soc_init failed, sts=%d\n", ret_sts);
        return ret_sts;
    }

    /* Configure XSPI PHY */
    if ((ret_sts = xspic_configure_phy_settings(instance_id, NULL)) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "xspic_configure_phy_settings failed, sts=%d\n", ret_sts);
        return ret_sts;
    }

    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_set_dummy_count(uint32_t instance_id, uint8_t dummy_count)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    if (ctx == NULL) {
        return XSPI_DRIVER_ERROR_INVALID_PARAM;
    }

    ctx->dummy_count = dummy_count;
    return XSPI_DRIVER_OK;
}

xspi_status_en xspic_engine_busy(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    uint32_t xspi_ctrl_reg = hw_reg_read(ctx->base_address + XSPI_CTRL_ctrl_status_OFFSET);

    return ( (xspi_ctrl_reg & XSPI_CTRL_ctrl_status__gcmd_eng_busy_MASK) != 0 ? XSPI_DRIVER_ERROR_BUSY : XSPI_DRIVER_OK );
}

xspi_status_en xspic_wait_for_engine_idle(uint32_t instance_id)
{
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    start_time = syscount_low_cur;

    while (xspic_engine_busy(instance_id) && ((syscount_low_cur - start_time) < ctx->timeout_100ms_in_ticks))
    {
        timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    }

    if (xspic_engine_busy(instance_id))
        return XSPI_DRIVER_ERROR_BUSY;
    else
        return XSPI_DRIVER_OK;
}

xspi_status_en xspic_direct_enter_xip(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    volatile uint32_t rdata;

    //Enable sending mode bits (0x84000000)
    // and set num dummy cycles to 4= 6 - 2 mode bits
    hw_reg_write(ctx->base_address + XSPI_CTRL_read_seq_cfg_1_OFFSET,
            (1<<XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS) |
            ((ctx->dummy_count- 2)<<XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS) );

    hw_reg_write(ctx->base_address + XSPI_CTRL_xip_mode_cfg_OFFSET,
            XIP_en_mb_val<<XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS | XIP_dis_mb_val<<XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS);

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_direct_access_cfg_OFFSET);
    rdata &= ~(0x3<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS);
    rdata |= 1<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS;
    hw_reg_write(ctx->base_address + XSPI_CTRL_direct_access_cfg_OFFSET, rdata);

    rdata = hw_reg_read(ctx->mem_base);   //read on AXI to trigger XIP enter.

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_xip_mode_cfg_OFFSET);   //check XIP_EN bit
    LOG_INFO(LOG_MOD_XSPI, "xip_mode_cfg=0x%x\n", rdata);
    if(rdata & 0xFF)
    {
        LOG_INFO(LOG_MOD_XSPI, "enter XIP\n");
        return XSPI_DRIVER_OK;
    }
    else
    {
        LOG_INFO(LOG_MOD_XSPI, "failed to enter XIP\n");
        return XSPI_DRIVER_ERROR_FAIL;
    }
}

xspi_status_en xspic_direct_exit_xip(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    volatile uint32_t rdata;

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_direct_access_cfg_OFFSET);
    rdata &= ~(0x3<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS);
    rdata |= 1<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_POS;
    hw_reg_write(ctx->base_address + XSPI_CTRL_direct_access_cfg_OFFSET, rdata);

    rdata = hw_reg_read(ctx->mem_base);  //read on AXI to trigger XIP exit.

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_xip_mode_cfg_OFFSET);   //check XIP_EN bit
    LOG_INFO(LOG_MOD_XSPI, "xip_mode_cfg=0x%x\n", rdata);
    if(!(rdata & 0xFF))
    {
        LOG_INFO(LOG_MOD_XSPI, "exit XIP\n");
        return XSPI_DRIVER_OK;
    }
    else
    {
        LOG_INFO(LOG_MOD_XSPI, "failed to exit XIP\n");
        return XSPI_DRIVER_ERROR_FAIL;
    }

}

/**
 * @brief xspi_controller_phy_enter_dll_reset
 *
 * @return
 */
static void xspic_phy_enter_dll_reset(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    uint32_t rdata;

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_dll_phy_ctrl_OFFSET);
    hw_reg_write(ctx->base_address + XSPI_CTRL_dll_phy_ctrl_OFFSET, rdata & XSPI_CTRL_dll_phy_ctrl__dll_rst_n_CLEAR ); //dll_rst_n,rest dll
}

/**
 * @brief xspi_controller_phy_exit_dll_reset
 *
 * @return
 */
static int32_t xspic_phy_exit_dll_reset(uint32_t instance_id)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    uint32_t rdata;
    uint32_t syscount_low_cur, syscount_high_cur;
    uint32_t start_time;

    rdata = hw_reg_read(ctx->base_address + XSPI_CTRL_dll_phy_ctrl_OFFSET);
    hw_reg_write(ctx->base_address + XSPI_CTRL_dll_phy_ctrl_OFFSET, rdata | XSPI_CTRL_dll_phy_ctrl__dll_rst_n_MASK);

    timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    start_time = syscount_low_cur;

    rdata = hw_reg_read(ctx->base_address + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
    while( (!(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK)) && ((syscount_low_cur - start_time) < ctx->timeout_100ms_in_ticks)) // Wait until dll_lock
    {                                                                // 0 - DLL has not locked. 1 - DLL is locked. [/list]
        rdata = hw_reg_read(ctx->base_address + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
        NOP_DELAY(1);
        timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    }
    if(!(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK))
    {
        return XSPI_DRIVER_ERROR_TIMEOUT;
    }
    else
        return XSPI_DRIVER_OK;

    return XSPI_DRIVER_OK;
}

/**
 * @brief xspi controller PHY init
 *
 * @param p_PhyParameters
 * @return
 */
xspi_status_en xspic_phy_init(uint32_t instance_id)
{
    int32_t ret_code = XSPI_DRIVER_OK;
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);
    uint32_t cpu_cnt_clk_freq;

    //convert and store 100ms to ticks
    if ((ret_code = clk_get_rate(CPU_CNT_CLK, &cpu_cnt_clk_freq)) != XSPI_DRIVER_OK)
        return ret_code;

    ctx->timeout_100ms_in_ticks = TIMER_MS_TO_TICK(XSPIC_TIMEOUT_MS, cpu_cnt_clk_freq);

    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_XSPI_CTRL1, DQS_REMOD_EN, 1);

    return ret_code;
}

/**
 * @brief xspi controller PHY init overwrite
 *
 * @param instnace_id
 * @return
 */
xspi_status_en xspic_phy_init_overwrite(uint32_t instance_id, const st_phy_parameters *params)
{
    xspi_ctx_t *ctx = get_xspi_ctx((xspi_instance_en)instance_id);

    xspic_phy_enter_dll_reset(instance_id);

    if (params != NULL) {
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_dq_timing_reg_OFFSET, params->dq_timing_reg_val);
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_dqs_timing_reg_OFFSET, params->dqs_timing_reg_val);
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, params->gate_lpbk_ctrl_reg_val);
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET, params->dll_master_ctrl_reg_val);
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET, params->dll_slave_ctrl_reg_val);
        hw_reg_write(ctx->base_address + XSPI_PHY_phy_ctrl_reg_OFFSET, params->phy_ctrl_reg_val);
        hw_reg_write(ctx->base_address + XSPI_CTRL_dll_phy_ctrl_OFFSET, params->dll_phy_ctrl_reg_val);
    }

    return xspic_phy_exit_dll_reset(instance_id);
}

/**
 * @brief xspi controller configure phy settings
 *
 * @param instnace_id
 * @return
 */
xspi_status_en xspic_configure_phy_settings(uint32_t instance_id, const st_phy_parameters *params)
{
    xspi_status_en ret_sts;
    if((ret_sts = xspic_phy_init(instance_id))!=XSPI_DRIVER_OK)
        return ret_sts;

    return xspic_phy_init_overwrite(instance_id, params);
}

