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
 * @file xspic_lld.c
 *
 * @brief This file contains functions that handle xSPI controller operations
 *
 */

#include <stdint.h>
#include <stdbool.h>
#include "xspic.h"
#include "xspi_registers.h"
#include "syna_device.h"

#define NOP_DELAY(iterations) \
    do { \
        for (volatile uint32_t i = 0; i < (iterations); i++) { \
            __NOP(); \
        } \
    } while (0)

/**
 * @brief Set the XSPI clock mode.
 *
 * @param base      Base address of the XSPI register block.
 * @param clk_mode  Clock mode value to set.
 */
void xspi_clock_mode(uint32_t base, uint32_t clk_mode)
{
    uint32_t rdata = XSPI_CLOCK_MODE_SETTINGS(base);

    rdata &= ~XSPI_CLOCK_MODE_3;
    rdata |= clk_mode;

    XSPI_CLOCK_MODE_SETTINGS(base) = rdata;
}

static void Write_Data32(uint32_t reg, uint32_t val){
  *(uint32_t*)reg = val;

}
static uint8_t Read_DataByte(uint32_t add){
  return *(uint8_t*)add;
}

static void Write_DataByte(uint32_t reg, uint8_t val){
  *(uint8_t*)reg = val;
}

static uint32_t Read_Data32(volatile uint32_t add){
    uint32_t val = *(volatile uint32_t*)add;

  return val;
}

static uint16_t Read_Data16(uint32_t add){
  return *(uint16_t*)add;
}

static void Write_Data16(uint32_t reg, uint16_t val){
  *(uint16_t*)reg = val;
}

/**
 * @brief Enable or disable XSPI controller interrupts.
 *
 * @param[in] base     XSPI controller base address.
 * @param[in] enable   true to enable interrupts, false to disable.
 * @param[in] en_mask  Bitmask of interrupts to modify.
 */
void xspi_set_interrupts(uint32_t base, bool enable, uint32_t en_mask)
{
    uint32_t intr = XSPI_INTR_ENABLE(base);

    if (enable) {
        intr |= en_mask;
    } else {
        intr &= ~en_mask;
    }

    XSPI_INTR_ENABLE(base) = intr;
}

/**
 * @brief Check and clear active interrupts.
 *
 * @param[in]  base      XSPI controller base address.
 * @param[in]  irq_mask  Mask of interrupts the user is interested in.
 *
 * @return Bitmask of matched and cleared active interrupts.
 */
uint32_t xspi_check_interrupts(uint32_t base, uint32_t irq_mask)
{
    uint32_t intr = XSPI_INTR_STATUS(base);

    if (intr)
        XSPI_INTR_STATUS(base) = intr & irq_mask;

    return intr & irq_mask;
}

/**
 * @brief Wait for XSPI controller initialization completion status.
 *
 * Polls the XSPI controller status register until the initialization complete
 * bit is set or a timeout occurs.
 *
 * @param base Base address of the XSPI register block.
 * @return 0 if init complete, 1 if timeout occurred.
 */
int xspi_ctrl_wait_init_comp(uint32_t base)
{
    uint32_t status;
    uint32_t timeout = 1000;

    do {
        status = XSPI_CTRL_STATUS(base);  // Read ctrl_status
        status &= (1U << XSPI_CTRL_STATUS_INIT_COMP_POS);

        if (status == 0)
            NOP_DELAY(10);
        else
            return 0; // init complete

        timeout--;
    } while (timeout > 0);

    // Timeout occurred
    return 1;
}

/**
 * @brief Wait until the XSPI controller is idle.
 *
 * This function polls the controller status register until the controller
 * indicates it is in an idle state. It blocks execution until idle is detected.
 *
 * @param base Base address of the XSPI controller registers.
 */
void xspi_ctrl_wait_for_idle(uint32_t base)
{
    uint32_t status;
    uint32_t timeout = 1000;

    do {
        status = XSPI_CTRL_STATUS(base);
        status &= (XSPI_CTRL_STATUS_CTRL_BUSY_MSK); /* Assuming IDLE bit position macro */
        if (!status)
            break;
        NOP_DELAY(10);
        timeout--;
    } while (timeout > 0);
}



/**
 * @brief Waits for completion of a STIG instruction on the XSPI controller.
 *
 * Polls the Command Status register until a result is returned or a timeout
 * occurs. This function directly accesses the register using the base address.
 *
 * @param base  Base address of the XSPI controller.
 *
 * @return uint32_t Final value of the Command Status register.
 */
uint32_t xspi_ctrl_wait_stig_instr_end(uint32_t base)
{
    uint32_t cmd_sts = 0;
    uint32_t timeout = 1000;

    /* Poll until a non-zero status or timeout */
    do {
        cmd_sts = XSPI_CMD_STATUS(base);
        if (cmd_sts)
            break;
        NOP_DELAY(10);  /* Small delay between polls */
        timeout--;
    } while (timeout > 0);

    /* Optional: caller can inspect cmd_sts for success/failure bits */
    return cmd_sts;
}


/**
 * @brief Set the XSPI controller work mode.
 *
 * The controller must be in the idle state before changing its work mode.
 * This function waits for idle, then writes the new work mode directly
 * to the control configuration register.
 *
 * @param base Base address of the XSPI controller registers.
 * @param ctrl_work_mode New work mode value to set.
 */
void xspi_set_ctrl_work_mode(uint32_t base, enum xspi_work_mode ctrl_work_mode)
{
    /* Wait for controller idle before changing work mode */
    /*TODO: xspi_ctrl_wait_for_idle(base); */

    /* Write the work mode directly to the control config register */
    XSPI_CTRL_CONFIG(base) = (ctrl_work_mode << XSPI_CTRL_CONFIG_WORK_MODE_POS);
}

/**
 * @brief Configure the XSPI global sequence type based on the flash device type.
 *
 * This function updates the XSPI global sequence configuration registers
 * to set the device type and specific configuration if the device is SPI NAND.
 *
 * @param base Base address of XSPI peripheral registers.
 * @param device_type Enum value specifying the flash device type.
 */
void xspi_global_cfg_seq_type(uint32_t base, xspi_device_type device_type)
{
    uint32_t reg_val;

    reg_val = XSPI_GLOBAL_SEQ_CFG(base);
    reg_val &= ~(3 << 23);
    reg_val |= (device_type << 23);
    XSPI_GLOBAL_SEQ_CFG(base) = reg_val;

    if (device_type == PROFILE_NAND)
    {
        XSPI_GLOBAL_SEQ_CFG(base) = (device_type << 23) | 0xB;
        XSPI_GLOBAL_SEQ_CFG_1(base) = (6 << 24);
    }
}

/**
 * @brief Configure direct remap address settings for XSPI peripheral.
 *
 * This function enables/disables the remap address feature and sets the remap address.
 * It also initializes related global sequence configuration registers.
 *
 * @param base Base address of XSPI peripheral registers.
 * @param remap_enable 1 to enable address remapping, 0 to disable.
 * @param remap_addr Remap address value to be set.
 */
void xspi_direct_remap_addr(uint32_t base, uint32_t remap_enable, uint32_t remap_addr)
{
    uint32_t reg_val;
    /* TODO Hardcoding*/
    XSPI_GLOBAL_SEQ_CFG(base) = 0x8F;
    XSPI_GLOBAL_SEQ_CFG_1(base) = 0x0;

    reg_val = XSPI_DIRECT_ACCESS_CFG(base);
    reg_val &= ~(RMP_ADDR_EN << DIRECT_ACCESS_CFG_RMP_ADDR_EN_POS);
    reg_val |= (remap_enable << DIRECT_ACCESS_CFG_RMP_ADDR_EN_POS);
    XSPI_DIRECT_ACCESS_CFG(base) = reg_val;

    XSPI_DIRECT_ACCESS_RMP(base) = remap_addr;
    XSPI_DIRECT_ACCESS_RMP_1(base) = 0;
}

void xspi_cmd_cfg_to_prog_cfg(const xspi_cmd_cfg_t *cmd,
                              xspi_stig_cmd_prog_config_t *cfg,
                              uint32_t addr,
                              uint32_t data_b,
                              uint8_t data0,
                              uint8_t data1,
                              uint8_t instr_type)
{
    /* CMD_REG0: Inline data/mode */
    cfg->instr_type = instr_type;
    cfg->data[0] = data0;
    cfg->data[1] = data1;

    /* CMD_REG0–2: Address bytes (up to 6) */
    cfg->addr[0] = (addr >>  0) & 0xFF;
    cfg->addr[1] = (addr >>  8) & 0xFF;
    cfg->addr[2] = (addr >> 16) & 0xFF;
    cfg->addr[3] = (addr >> 24) & 0xFF;
    cfg->addr[4] = 0;
    cfg->addr[5] = 0;

    /* CMD_REG2: Opcode & formatting */
    cfg->cmd_ext_val   = cmd->ext_cmd;
    cfg->cmd_val       = cmd->stig_cmd;
    cfg->mode_bytes    = cmd->mode_bytes;
    cfg->addr_bytes    = cmd->addr_bytes;

    /* CMD_REG3: I/O and control */
    cfg->addr_ios        = cmd->addr_mode & 0x3;
    cfg->addr_edge       = (cmd->addr_mode >> 3) & 0x1;
    cfg->cmd_ext_en      = cmd->ext_cmd_en;
    cfg->cmd_ios         = cmd->cmd_mode & 0x3;
    cfg->cmd_edge        = (cmd->cmd_mode >> 3) & 0x1;
    cfg->bank_num        = 0;
    cfg->opcode_ext_en   = 0;
    cfg->addr_io_mode    = cfg->addr_ios;
    cfg->addr_edge_mode  = cfg->addr_edge;
    cfg->addr_shift      = 0;
    cfg->xip_en          = 0;
    cfg->crc_en          = 0;
    cfg->crc_variant_en  = 0;
    cfg->dummy_cycles    = cmd->dummy_count;
    cfg->instr_link      = 0;
    cfg->tcms_en         = 0;
}

void xspi_cmd_cfg_to_glue_cfg(xspi_stig_glue_cfg_t *cfg,
                              uint32_t data_bytes,
                              uint8_t dummy_count,
                              uint8_t data_mode,
                              uint8_t swap,
                              uint8_t direction)
{
    cfg->instr_type         = 0x7F;
    cfg->status_source      = (data_bytes <= 2) ? 1 : 0;
    cfg->data_no_of_bytes   = data_bytes;

    cfg->hf_read_bound_en   = 0;
    cfg->no_of_dummy        = dummy_count;
    cfg->data_per_addr      = 0;
    cfg->dir                = direction;

    cfg->data_no_of_ios     = data_mode & 0x3;         /* matches <<8 */
    cfg->data_edge_mode     = (data_mode >> 3) & 0x1;   /* ignored in glue_reg[3] but defined in format */

    cfg->bank_num           = 0;
    cfg->data_swap          = swap;                    /* matches <<16 */

    cfg->crc_ual_chunk_chk  = 0;
    cfg->crc_ual_chunk_en   = 0;
    cfg->crc_en             = 0;
    cfg->crc_oe             = 0;
    cfg->crc_inv            = 0;
    cfg->crc_chunk_size     = 0;
}

void xspi_cmd_cfg_pack(const xspi_stig_cmd_prog_config_t *cfg, uint32_t *cmd_reg)
{
    cmd_reg[1] = (cfg->instr_type) |
                 (cfg->data[0] << 8) |
                 (cfg->data[1] << 16) |
                 (cfg->addr[0] << 24);

    cmd_reg[2] = (cfg->addr[1]) |
                 (cfg->addr[2] << 8) |
                 (cfg->addr[3] << 16) |
                 (cfg->addr[4] << 24);

    cmd_reg[3] = (cfg->addr[5]) |
                 (cfg->cmd_ext_val << 8) |
                 (cfg->cmd_val << 16) |
                 (cfg->mode_bytes << 24) |
                 (cfg->addr_bytes << 28);

    cmd_reg[4] = (cfg->addr_ios << 0) |
                 (cfg->addr_edge << 3) |
                 (cfg->cmd_ext_en << 4) |
                 (cfg->cmd_ios << 8) |
                 (cfg->cmd_edge << 11) |
                 (cfg->bank_num << 12) |
                 (cfg->opcode_ext_en << 15) |
                 (cfg->addr_io_mode << 16) |
                 (cfg->addr_edge_mode << 18) |
                 (cfg->addr_shift << 19) |
                 (cfg->xip_en << 20) |
                 (cfg->crc_en << 21) |
                 (cfg->crc_variant_en << 22) |
                 (cfg->dummy_cycles << 24) |
                 (cfg->instr_link << 28) |
                 (cfg->tcms_en << 29);

    cmd_reg[0] = 0;
}

void xspi_glue_cfg_pack(const xspi_stig_glue_cfg_t *cfg, uint32_t *glue_reg)
{
    uint32_t w0 = 0, w1 = 0, w2 = 0, w3 = 0;

    w0 |= (cfg->instr_type & 0x7F) << 0;         /* bits 6:0 */
    w0 |= (cfg->status_source & 0x1) << 24;      /* bit 24 */

    w1 |= (cfg->data_no_of_bytes & 0xFFFF) << 16; /* bits 63:48 */

    w2 |= ((cfg->data_no_of_bytes >> 16) & 0xFFFF) << 0;  /* bits 79:64 */
    w2 |= (cfg->hf_read_bound_en & 0x1) << 19;            /* bit 83 */
    w2 |= (cfg->no_of_dummy & 0x3F) << 20;                /* bits 89:84 */
    w2 |= (cfg->data_per_addr & 0x1) << 28;               /* bit 92 */

    w3 |= (cfg->dir & 0x1) << 4;                   /* bit 100 */
    w3 |= (cfg->data_no_of_ios & 0x3) << 8;        /* bits 105:104 */
    w3 |= (cfg->data_edge_mode & 0x1) << 11;       /* bit 107 */
    w3 |= (cfg->bank_num & 0x7) << 12;             /* bits 110:108 */
    w3 |= (cfg->data_swap & 0x1) << 15;            /* bit 112 */
    w3 |= (cfg->crc_ual_chunk_chk & 0x1) << 18;    /* bit 115 */
    w3 |= (cfg->crc_ual_chunk_en & 0x1) << 19;     /* bit 116 */
    w3 |= (cfg->crc_en & 0x1) << 20;               /* bit 117 */
    w3 |= (cfg->crc_oe & 0x1) << 21;               /* bit 118 */
    w3 |= (cfg->crc_inv & 0x1) << 22;              /* bit 119 */
    w3 |= (cfg->crc_chunk_size & 0x7) << 23;       /* bits 122:120 */

    *(glue_reg + 1) = w0;  /* bits  31:0 */
    *(glue_reg + 2) = w1;  /* bits  63:32 */
    *(glue_reg + 3) = w2;  /* bits  95:64 */
    *(glue_reg + 4) = w3;  /* bits 127:96 */
    *glue_reg       = 0;   /* reserved */
}

/**
 * @brief Configures STIG read command using command and glue registers.
 *
 * This function sets up command and glue logic registers for a STIG-based
 * flash register or memory read operation.
 *
 * @param cmd       Pointer to xspi_cmd_cfg_t structure.
 * @param cmd_reg   Pointer to XSPI command register array.
 * @param glue_reg  Pointer to XSPI glue register array.
 * @param addr      Flash address to read from.
 * @param data_b    Number of bytes to read.
 */
void xspi_cmd_cfg_read(const xspi_cmd_cfg_t *cmd,
                       uint32_t *cmd_reg,  /* cmd_reg[5] */
                       uint32_t *glue_reg,
                       uint32_t addr,
                       uint32_t data_b)
{
    xspi_stig_cmd_prog_config_t cfg = {0};
    xspi_stig_glue_cfg_t glue_cfg = {0};

    xspi_cmd_cfg_to_prog_cfg(cmd, &cfg, addr, data_b, cmd->mode[0], cmd->mode[1], 1);
    xspi_cmd_cfg_pack(&cfg, cmd_reg);

    if(glue_reg) {
        xspi_cmd_cfg_to_glue_cfg(&glue_cfg, data_b, cmd->dummy_count, cmd->data_mode, cmd->swap, 0);
        xspi_glue_cfg_pack(&glue_cfg, glue_reg);
    }
}

/**
 * @brief Configures STIG write command using command and glue registers.
 *
 * This function sets up command and glue logic registers for a STIG-based
 * flash write operation. The glue registers are used only when data_b > 2.
 *
 * @param cmd       Pointer to xspi_cmd_cfg_t structure.
 * @param cmd_reg   Pointer to XSPI command register array.
 * @param glue_reg  Pointer to XSPI glue register array.
 * @param addr      Flash address to write to.
 * @param data_b    Number of bytes to write.
 * @param data0     Optional byte for mode or data (low).
 * @param data1     Optional byte for mode or data (high).
 */
void xspi_cmd_cfg_write(const xspi_cmd_cfg_t *cmd,
                        uint32_t *cmd_reg,
                        uint32_t *glue_reg,
                        uint32_t addr,
                        uint32_t data_b,
                        uint8_t data0,
                        uint8_t data1)
{
    xspi_stig_cmd_prog_config_t cfg = {0};
    xspi_stig_glue_cfg_t glue_cfg = {0};

    xspi_cmd_cfg_to_prog_cfg(cmd, &cfg, addr, data_b, data0, data1, 0);
    xspi_cmd_cfg_pack(&cfg, cmd_reg);

    if (glue_reg) {
        xspi_cmd_cfg_to_glue_cfg(&glue_cfg, data_b, cmd->dummy_count, cmd->data_mode, cmd->swap, 1);
        xspi_glue_cfg_pack(&glue_cfg, glue_reg);
    }
}

/**
 * @brief Trigger a command sequence by writing command registers.
 *
 * This function writes a 5-word command sequence into the XSPI command registers.
 *
 * @param base Base address of XSPI peripheral registers.
 * @param cmd Pointer to array of 5 uint32_t command words.
 */
void xspi_trigger_command(uint32_t base, uint32_t *cmd)
{
    XSPI_CMD_REG4(base) = cmd[4];
    XSPI_CMD_REG3(base) = cmd[3];
    XSPI_CMD_REG2(base) = cmd[2];
    XSPI_CMD_REG1(base) = cmd[1];
    XSPI_CMD_REG0(base) = cmd[0];
}


/**
 * @brief Clear all error status flags related to direct transactions.
 *
 * This function clears error-related bits in the interrupt status register.
 *
 * @param base Base address of the XSPI peripheral.
 */
void xspi_direct_reset_status(uint32_t base)
{
    uint32_t errs_mask = XSPI_INTR_STATUS_DIR_CMD_ERR_MASK
                       | XSPI_INTR_STATUS_DIR_DQS_ERR_MASK
                       | XSPI_INTR_STATUS_DIR_CRC_ERR_MASK
                       | XSPI_INTR_STATUS_DIR_ECC_CORR_ERR_MASK
                       | XSPI_INTR_STATUS_DIR_DEV_ERR_MASK;

    XSPI_INTR_STATUS(base) = errs_mask;
}

/**
 * @brief Writes data directly to a memory-mapped XSPI flash region.
 *
 * This optimized function performs 32-bit aligned writes where possible,
 * followed by remaining 1–2 byte writes if needed. It writes data from
 * the given buffer (`buff`) into the specified XSPI memory-mapped
 * address (`transfer_addr`) using direct access mode.
 *
 * After the write operation, the function waits for the XSPI controller
 * to become idle using the supplied `base` address.
 *
 * @param base           Base address of the XSPI controller.
 * @param transfer_addr  The memory-mapped destination address to write to.
 * @param transfer_size  The number of bytes to write from the buffer.
 * @param buff           Pointer to the source data buffer.
 */
void xspi_direct_write(uint32_t base, uint32_t transfer_addr, uint32_t transfer_size, const char *buff) {
    uint32_t *buff32 = (uint32_t *)buff;

    /* Write 32-bit aligned words */
    while (transfer_size >= 4) {
        Write_Data32(transfer_addr, *buff32++);
        transfer_addr += 4;
        transfer_size -= 4;
    }

    /* Cast to byte pointer for remaining writes */
    uint8_t *buff8 = (uint8_t *)buff32;

    /* Write 16-bit word if 2 or more bytes remain */
    if (transfer_size >= 2) {
        Write_Data16(transfer_addr, *((uint16_t *)buff8));
        transfer_addr += 2;
        buff8 += 2;
        transfer_size -= 2;
    }

    /* Write final byte if 1 byte remains */
    if (transfer_size == 1) {
        Write_DataByte(transfer_addr, *buff8);
    }

    /* Wait for controller to become idle */
    xspi_ctrl_wait_for_idle(base);
}

/**
 * @brief Reads data directly from a memory-mapped XSPI flash region.
 *
 * This optimized version performs 32-bit aligned reads where possible,
 * followed by remaining 1–2 byte reads if needed. It reads from a
 * specified memory-mapped XSPI address (`transfer_addr`) into the
 * provided buffer (`buff`) using direct access mode.
 *
 * After the read operation, the function waits for the XSPI controller
 * to become idle using the supplied `base` address.
 *
 * @param base           Base address of the XSPI controller.
 * @param transfer_addr  The memory-mapped source address to read from.
 * @param transfer_size  The number of bytes to read into the buffer.
 * @param buff           Pointer to the destination buffer.
 */
void xspi_direct_read(uint32_t base, uint32_t transfer_addr, uint32_t transfer_size, char *buff) {
    uint32_t *buff32 = (uint32_t *)buff;

    /* Read 32-bit aligned words */
    while (transfer_size >= 4) {
        *buff32++ = Read_Data32(transfer_addr);
        transfer_addr += 4;
        transfer_size -= 4;
    }

    /* Cast to byte pointer for remaining reads */
    uint8_t *buff8 = (uint8_t *)buff32;

    /* Read 16-bit word if 2 bytes remain */
    if (transfer_size >= 2) {
        *((uint16_t *)buff8) = Read_Data16(transfer_addr);
        transfer_addr += 2;
        buff8 += 2;
        transfer_size -= 2;
    }

    /* Read final byte if 1 byte remains */
    if (transfer_size == 1) {
        *buff8 = Read_DataByte(transfer_addr);
    }

    /* Wait for controller to become idle */
//TODO:    xspi_ctrl_wait_for_idle(base);
}

/**
 * @brief Configures the XSPI program sequence in direct mode.
 *
 * This function sets up the program (page write) sequence used for flash devices
 * that require command-address-data phases in direct (non-STIG) mode.
 *
 * The configuration includes command opcode, IO line modes, address length,
 * data direction, and optional dummy cycles, provided through the input parameter.
 *
 * @param base  Base address of the XSPI controller.
 * @param p     Pointer to a structure containing program sequence parameters.
 *              Must not be NULL.
 */
void xspi_direct_cfg_program(uint32_t base, const xspi_prog_seq_params_t *p)
{
    XSPI_PROG_SEQ_CFG_0(base) = ((p->dummy_cnt & 0x3F) << 24) |
                    ((p->data_edge & 0x1) << 23) |
                    ((p->data_ios & 0x3) << 20) |
                    ((p->addr_edge & 0x1) << 19) |
                    ((p->addr_ios & 0x3) << 16) |
                    ((p->addr_cnt & 0x7) << 12) |
                    ((p->cmd_edge & 0x1) << 11) |
                    ((p->cmd_ios & 0x3) << 8) |
                    (p->cmd_val & 0xFF);
    XSPI_PROG_SEQ_CFG_1(base) = ((p->cmd_ext_val & 0xFF) << 8) |
                    (p->cmd_ext_en & 0x1);

    XSPI_PROG_SEQ_CFG_2(base) = ((p->latency_cnt & 0x3F) << 8) |
                    ((p->mask_cmd_mod & 0x1) << 2);

}

/**
 * @brief Configures the XSPI status polling sequence in direct mode.
 *
 * This function programs the status sequence registers used for polling
 * flash device readiness or other status conditions (e.g., WIP, ECC error)
 * during operations like page program or erase.
 *
 * The configuration includes command opcode, address, IO lines, and other
 * status-related protocol options, supplied through the parameter structure.
 *
 * @param base  Base address of the XSPI controller.
 * @param p     Pointer to a structure containing status sequence parameters.
 *              Must not be NULL.
 */
void xspi_direct_cfg_status(uint32_t base, const xspi_status_seq_params_t *p)
{
    XSPI_STAT_SEQ_CFG_0(base) = p->cfg_0.value;
    XSPI_STAT_SEQ_CFG_1(base) = p->cfg_1.value;
    XSPI_STAT_SEQ_CFG_2(base) = p->cfg_2.value;
    XSPI_STAT_SEQ_CFG_3(base) = p->cfg_3.value;
    XSPI_STAT_SEQ_CFG_4(base) = p->cfg_4.value;
    XSPI_STAT_SEQ_CFG_5(base) = p->cfg_5.value;
    XSPI_STAT_SEQ_CFG_7(base) = p->cfg_7.value;
    XSPI_STAT_SEQ_CFG_8(base) = p->cfg_8.value;
    XSPI_STAT_SEQ_CFG_10(base) = p->cfg_10.value;

}
/**
 * @brief Configures the XSPI read sequence in direct mode.
 *
 * This function sets up the read access sequence for XSPI controller
 * in direct mode, based on the parameters provided. It programs
 * command, address, dummy cycles, IO lines, and other protocol-level
 * options specific to the flash read sequence.
 *
 * @param base  Base address of the XSPI controller.
 * @param p     Pointer to a structure containing read sequence parameters.
 *              Must not be NULL.
 */
void xspi_direct_cfg_read(uint32_t base, const xspi_read_seq_params_t *p)
{
    XSPI_READ_SEQ_CFG_0(base) = ((p->dummy_cnt & 0x3F) << 24) |
                    ((p->data_edge & 0x1) << 23) |
                    ((p->data_ios & 0x3) << 20) |
                    ((p->addr_edge & 0x1) << 19) |
                    ((p->addr_ios & 0x3) << 16) |
                    ((p->addr_cnt & 0x7) << 12) |
                    ((p->cmd_edge & 0x1) << 11) |
                    ((p->cmd_ios & 0x3) << 8) |
                    (p->cmd_val & 0xFF);
    XSPI_READ_SEQ_CFG_1(base) = ((p->mb_en & 0x1) << 31) |
                    ((p->mb_dummy_cnt & 0x3F) << 24) |
                    ((p->cmd_ext_val & 0xFF) << 8) |
                    (p->cmd_ext_en & 0x1);
    XSPI_READ_SEQ_CFG_2(base) = ((p->latency_cnt & 0x3F) << 8) |
                    ((p->hf_bound_en & 0x1) << 3) |
                    ((p->mask_cmd_mod & 0x1) << 2);
}


/**
 * @brief Configure Write Enable Latch (WEL) sequence
 *
 * Uses input opcode instead of XSPI_OP_WREN macro and supports interface mode logic.
 *
 * @param base      Base address of the XSPI controller.
 * @param bits      IO width (IO1 or IO8).
 * @param dtr       Data rate (SDR or DDR).
 * @param ext_val   Command opcode value to write (e.g., 0x06 for WREN).
 */
void xspi_direct_wel_cfg(uint32_t base, enum io_lines bits, enum data_rate dtr, uint32_t ext_val)
{
    uint32_t cmd_mode = (dtr << 3) | bits;

    uint32_t val = (1 << WE_SEQ_P1_EN_POS) |
                   (ext_val << WE_SEQ_P1_CMD_EXT_VAL_POS) |
                   ((cmd_mode == DTR8 ? 1 : 0) << WE_SEQ_P1_CMD_EXT_EN_POS) |
                   ((cmd_mode == DTR8 ? DDR : SDR) << WE_SEQ_P1_CMD_EDGE_POS) |
                   ((cmd_mode == DTR8 ? IO8 : IO1) << WE_SEQ_P1_CMD_IOS_POS) |
                   XSPI_OP_WREN;

    XSPI_WE_SEQ_CFG_0(base) = val;
}

/**
 * @brief Disable Write Enable Latch (WEL) sequence in XSPI controller.
 *
 * Clears the WE sequence configuration register to disable automatic WEL flow.
 *
 * @param[in] base  XSPI controller base address.
 */
void xspi_direct_wel_disable(uint32_t base)
{
    XSPI_WE_SEQ_CFG_0(base) = 0;
}

/**
 * @brief Enter Execute-In-Place (XIP) mode on XSPI controller.
 *
 * Configures XIP markers, dummy cycles, and mode bit enable settings,
 * then triggers an AXI read to enter XIP mode.
 *
 * @param[in]  base          XSPI controller base address.
 * @param[in]  xspi_flash    Memory-mapped flash address.
 * @param[in]  dummy_cycles  Total number of dummy cycles to configure.
 *
 * @return XSPI_DRIVER_OK on success, XSPI_DRIVER_ERROR_FAIL on failure.
 */
int32_t xspi_direct_enter_xip(uint32_t base,
                               void *xspi_flash,
                               uint32_t dummy_cycles)
{
    uint32_t rdata;

    /* Configure read sequence: mode bits enabled, dummy cycles = (dummy_cycles - 2) */
    XSPI_READ_SEQ_CFG_1(base) =
        (1 << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS) |
        ((dummy_cycles - 2) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS);
/*
 * 0xB1<<XIP_EN_MB_VAL_POS | 0x1<<XIP_DIS_MB_VAL_POS)
 */

    /* Write XIP marker values */
    XSPI_XIP_MODE_CFG(base) =
        (XIP_en_mb_val << XIP_EN_MB_VAL_POS) |
        (XIP_dis_mb_val << XIP_DIS_MB_VAL_POS);

    /* Set XIP enable bit in direct access config */
    rdata = XSPI_DIRECT_ACCESS_CFG(base);
    rdata &= ~(0x3 << MODE_BIT_XIP_EN_POS);
    rdata |=  (1 << MODE_BIT_XIP_EN_POS);
    XSPI_DIRECT_ACCESS_CFG(base) = rdata;

    /* Trigger XIP entry with dummy AXI read */
    rdata = *(volatile uint32_t *)xspi_flash;

    /* Confirm XIP entry */
    rdata = XSPI_XIP_MODE_CFG(base);
    return (rdata & 0xFF) ? XSPI_DRIVER_OK : XSPI_DRIVER_ERROR_FAIL;
}


/**
 * @brief Exits Execute-In-Place (XIP) mode via the XSPI controller.
 *
 * Configures the controller to exit XIP mode and triggers an AXI read
 * through the flash memory-mapped interface. Confirms success by checking
 * the XIP enable bit in the XIP mode configuration register.
 *
 * @param base        Base address of the XSPI controller.
 * @param xspi_flash  Pointer to XSPI memory-mapped flash base.
 *
 * @return int        0 on success (XIP exited), -1 on failure.
 */
int xspi_direct_exit_xip(uint32_t base, volatile void *xspi_flash)
{
    uint32_t rdata = 0;

    /* Write enable/disable values directly to the XIP mode config register */
    XSPI_XIP_MODE_CFG(base) =
        (0xB1 << XIP_EN_MB_VAL_POS) | (0x1 << XIP_DIS_MB_VAL_POS);

    /* Read and modify Direct Access Config to disable XIP */
    rdata = XSPI_DIRECT_ACCESS_CFG(base);
    rdata &= ~(0x3 << MODE_BIT_XIP_EN_POS);
    rdata |= (1 << MODE_BIT_XIP_DIS_POS);
    XSPI_DIRECT_ACCESS_CFG(base) = rdata;

    /* Trigger XIP mode exit via AXI read */
    rdata = *(volatile uint32_t *)xspi_flash;

    /* Verify XIP is disabled */
    rdata = XSPI_XIP_MODE_CFG(base);
    return !(rdata & 0xFF) ? 0 : -1;
}


/**
 * @brief Enters Execute-In-Place (XIP) mode using STIG command sequence.
 *
 * Sends a STIG instruction to the flash to enable XIP, waits for completion,
 * and configures the XSPI controller in direct mode with remapped base.
 *
 * @param base        Base address of the XSPI controller.
 * @param xspi_flash  Flash remap base address for XIP memory-mapped access.
 *
 * @return int        0 on success, -1 on failure.
 */
int xspi_stig_enter_xip(uint32_t base, uint32_t xspi_flash)
{
    uint32_t rdata = 0;

    /* STIG command setup to enable XIP in the flash */
    XSPI_CMD_REG1(base) = 0x500;
    XSPI_CMD_REG2(base) = 0x00;
    XSPI_CMD_REG3(base) = 0x1b10000;
    XSPI_CMD_REG4(base) = 0x00;
    XSPI_CMD_REG0(base) = 0x00;

    /* Wait for command to complete */
    xspi_ctrl_wait_stig_instr_end(base);

    /* Check command status */
    rdata = XSPI_CMD_STATUS(base);
    if (rdata & 0x400F) {
        return -1;  /* STIG command failed */
    }

    /* Set controller to direct access mode */
    xspi_set_ctrl_work_mode(base, DIRECT);

    /* Enable XIP and address remapping */
    rdata = XSPI_DIRECT_ACCESS_CFG(base);
    rdata |= (RMP_ADDR_EN << DIRECT_ACCESS_CFG_RMP_ADDR_EN_POS);
    rdata |= (1 << MODE_BIT_XIP_EN_POS);
    rdata &= ~(1 << MODE_BIT_XIP_DIS_POS);
    XSPI_DIRECT_ACCESS_CFG(base) = rdata;

    /* Apply remap base address */
    XSPI_DIRECT_ACCESS_RMP(base)   = xspi_flash;
    XSPI_DIRECT_ACCESS_RMP_1(base) = 0;

    return 0;
}


/**
 * @brief Handle XSPI SDMA transfer direction and apply direct read/write.
 *
 * @param[in]  base       XSPI controller base address.
 * @param[in]  mem_base   Flash memory base address.
 * @param[in]  offset     Offset from mem_base to apply transfer.
 * @param[in]  buff       Data buffer for read/write.
 * @param[out] size      Pointer to store actual transfer size.
 */
void xspi_sdma_handle(uint32_t base,
                              uint32_t mem_base,
                              uint32_t offset,
                              void *buff,
                              uint32_t *size)
{
    uint32_t sdma_size;
    uint32_t trd_info;
    uint8_t sdma_dir;

    if (!buff || !size)
        return;

    sdma_size = (XSPI_SDMA_SIZE(base));
    trd_info  = (XSPI_SDMA_TRD_INFO(base));
    sdma_dir = (trd_info & XSPI_CTRL_sdma_trd_info__sdma_dir_MASK) >> XSPI_CTRL_sdma_trd_info__sdma_dir_POS;
    if (sdma_dir == XSPI_SDMA_DIR_READ) {
        xspi_direct_read(base, mem_base + offset, sdma_size, buff);
    } else if (sdma_dir == XSPI_SDMA_DIR_WRITE) {
        xspi_direct_write(base, mem_base + offset, sdma_size, buff);
    }

    *size = sdma_size;
}
