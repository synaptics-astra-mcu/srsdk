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
 * @file    xspi_lld.h
 *
 * @brief    This file contains low level definitions, variable and function declarations
 *
 * @details
 */
#ifndef XSPI_LLD_H
#define XSPI_LLD_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "xspic.h"
#include "xspi_registers.h"

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_xspi_general_functions
 * \{
 * \brief General Functions for XSPI
 */

/*******************************************************************************
* Function Name: xspi_clock_mode
****************************************************************************//**
*
* Sets the XSPI controller clock mode.
*
* The function reads the current clock mode register, clears the existing clock
* mode bits, and applies the new clock mode configuration.
*
* \param base
* Base address of the XSPI register block.
*
* \param clk_mode
* Clock mode value to program.
*
* \return None
*
*******************************************************************************/
void xspi_clock_mode(uint32_t base, uint32_t clk_mode);

/*******************************************************************************
* Function Name: xspi_set_interrupts
****************************************************************************//**
*
* Enables or disables specific interrupt sources in the XSPI controller.
*
* The function updates only the interrupt bits specified in the mask.
*
* \param base
* XSPI controller base address.
*
* \param enable
* True to enable interrupts, false to disable.
*
* \param en_mask
* Bitmask of interrupts to modify.
*
* \return None
*
*******************************************************************************/
void xspi_set_interrupts(uint32_t base, bool enable, uint32_t en_mask);

/*******************************************************************************
* Function Name: xspi_check_interrupts
****************************************************************************//**
*
* Checks active interrupts and clears those that match the provided mask.
*
* \param base
* XSPI controller base address.
*
* \param irq_mask
* Interrupt bits of interest.
*
* \return
* Bitmask of matched active interrupts (cleared after read).
*
*******************************************************************************/
uint32_t xspi_check_interrupts(uint32_t base, uint32_t irq_mask);

/*******************************************************************************
* Function Name: xspi_ctrl_wait_init_comp
****************************************************************************//**
*
* Waits for the XSPI controller initialization to complete by polling the status
* register. Times out if completion is not detected.
*
* \param base
* XSPI base register address.
*
* \return
* 0 if initialization completes, 1 on timeout.
*
*******************************************************************************/
int xspi_ctrl_wait_init_comp(uint32_t base);

/*******************************************************************************
* Function Name: xspi_ctrl_wait_for_idle
****************************************************************************//**
*
* Waits until the XSPI controller reports an idle state.
* The function polls the controller busy bit with timeout control.
*
* \param base
* XSPI base register address.
*
*******************************************************************************/
void xspi_ctrl_wait_for_idle(uint32_t base);

/*******************************************************************************
* Function Name: xspi_ctrl_wait_stig_instr_end
****************************************************************************//**
*
* Waits for completion of a STIG command by polling the command status register.
*
* \param base
* XSPI controller base address.
*
* \return
* Final command status register value.
*
*******************************************************************************/
uint32_t xspi_ctrl_wait_stig_instr_end(uint32_t base);

/*******************************************************************************
* Function Name: xspi_set_ctrl_work_mode
****************************************************************************//**
*
* Sets the operating mode of the XSPI controller.
* The controller must be idle before changing modes.
*
* \param base
* XSPI base register address.
*
* \param ctrl_work_mode
* Desired XSPI work mode.
*
*******************************************************************************/
void xspi_set_ctrl_work_mode(uint32_t base, enum xspi_work_mode ctrl_work_mode);

/*******************************************************************************
* Function Name: xspi_global_cfg_seq_type
****************************************************************************//**
*
* Configures the global sequence type based on the connected flash device type.
*
* \param base
* XSPI controller base address.
*
* \param device_type
* Flash device type (NOR / NAND).
*
*******************************************************************************/
void xspi_global_cfg_seq_type(uint32_t base, xspi_device_type device_type);

/*******************************************************************************
* Function Name: xspi_direct_remap_addr
****************************************************************************//**
*
* Enables or disables remap addressing and programs the remap base address for
* direct access mode.
*
* \param base
* XSPI controller base address.
*
* \param remap_enable
* 1 to enable remap, 0 to disable.
*
* \param remap_addr
* Remap base address.
*
*******************************************************************************/
void xspi_direct_remap_addr(uint32_t base, uint32_t remap_enable, uint32_t remap_addr);

/*******************************************************************************
* Function Name: xspi_cmd_cfg_read
****************************************************************************//**
*
* Configures STIG read operation by populating command and optional glue
* registers based on the read command configuration.
*
* \param cmd
* Pointer to command configuration.
*
* \param cmd_reg
* Array of command register values to populate.
*
* \param glue_reg
* Optional glue register buffer (NULL if unused).
*
* \param addr
* Flash address to read.
*
* \param data_b
* Number of bytes to read.
*
*******************************************************************************/
void xspi_cmd_cfg_read(const xspi_cmd_cfg_t *cmd, uint32_t *cmd_reg, uint32_t *glue_reg, uint32_t addr, uint32_t data_b);

/*******************************************************************************
* Function Name: xspi_cmd_cfg_write
****************************************************************************//**
*
* Configures a STIG write operation and prepares command/glue register values.
*
* \param cmd
* Pointer to command configuration.
*
* \param cmd_reg
* Output command register array.
*
* \param glue_reg
* Optional glue register buffer.
*
* \param addr
* Flash write address.
*
* \param data_b
* Number of bytes to write.
*
* \param data0
* Low-order data or mode byte.
*
* \param data1
* High-order data or mode byte.
*
*******************************************************************************/
void xspi_cmd_cfg_write(const xspi_cmd_cfg_t *cmd, uint32_t *cmd_reg, uint32_t *glue_reg, uint32_t addr, uint32_t data_b, uint8_t data0, uint8_t data1);

/*******************************************************************************
* Function Name: xspi_trigger_command
****************************************************************************//**
*
* Writes a 5-word STIG command sequence into the XSPI command registers.
*
* \param base
* XSPI base register address.
*
* \param cmd
* Pointer to array of 5 command words.
*
*******************************************************************************/
void xspi_trigger_command(uint32_t base, uint32_t *cmd);

/*******************************************************************************
* Function Name: xspi_direct_reset_status
****************************************************************************//**
*
* Clears all direct access error status fields in the interrupt status
* register.
*
* \param base
* XSPI controller base address.
*
*******************************************************************************/
void xspi_direct_reset_status(uint32_t base);

/*******************************************************************************
* Function Name: xspi_direct_is_trans_failed
****************************************************************************//**
*
* Checks whether the previous direct-access transaction failed.
*
* The function reads the XSPI direct access status bits and returns true if any
* error flags (transaction fail, protection fail, or mode error) are asserted.
*
* \param base
* Base address of the XSPI controller.
*
* \return bool
* true if a direct-access transaction failed, false otherwise.
*
*******************************************************************************/
bool xspi_direct_is_trans_failed(uint32_t base);

/*******************************************************************************
* Function Name: xspi_intr_wait_sdma_trig
****************************************************************************//**
*
* Waits for the SDMA trigger interrupt to assert.
*
* The function polls the interrupt status register until the SDMA trigger bit is
* set, then clears the interrupt.
*
* \param base
* XSPI base register address.
*
*******************************************************************************/
void xspi_intr_wait_sdma_trig(uint32_t base);

/*******************************************************************************
* Function Name: xspi_stig_write
****************************************************************************//**
*
* Performs a blocking STIG-mode write transaction.
*
* This function writes the requested number of bytes to the flash device using a
* STIG write command. The write operation is performed sequentially.
*
* \param devoffset
* Flash address offset to write.
*
* \param transfer_size
* Number of bytes to write.
*
* \param buff
* Pointer to data buffer containing the bytes to write.
*
*******************************************************************************/
void xspi_stig_write(uint32_t devoffset, uint32_t transfer_size, char *buff);

/*******************************************************************************
* Function Name: xspi_stig_read
****************************************************************************//**
*
* Performs a blocking STIG-mode read transaction.
*
* This function reads the requested number of bytes from the flash device using
* a STIG read command and copies them into the output buffer.
*
* \param devoffset
* Flash address offset to read.
*
* \param transfer_size
* Number of bytes to read.
*
* \param buff
* Output buffer to store read data.
*
*******************************************************************************/
void xspi_stig_read(uint32_t devoffset, uint32_t transfer_size, char *buff);

/*******************************************************************************
* Function Name: xspi_stig_read_trig
****************************************************************************//**
*
* Triggers a STIG read sequence using prepared command and glue registers.
*
* \param base
* XSPI controller base address.
*
* \param cmd_reg
* Pointer to prepared command register array.
*
* \param glue_reg
* Pointer to prepared glue register array.
*
* \param addr
* Flash address to read.
*
* \param size
* Number of bytes to read.
*
* \param buff_rd
* Pointer to buffer for read data.
*
* \return
* Number of bytes actually read.
*
*******************************************************************************/
uint32_t xspi_stig_read_trig(uint32_t base, uint32_t *cmd_reg, uint32_t *glue_reg, uint32_t addr, uint32_t size, uint32_t *buff_rd);

/*******************************************************************************
* Function Name: xspi_stig_write_trig
****************************************************************************//**
*
* Triggers a STIG write operation using prepared command and glue registers.
*
* The function writes the command sequence, loads write data, triggers the
* operation, and waits for completion.
*
* \param base
* XSPI controller base address.
*
* \param cmd_reg
* Pointer to prepared command register sequence.
*
* \param glue_reg
* Pointer to glue register sequence.
*
* \param addr
* Flash write address.
*
* \param size
* Number of bytes to write.
*
* \param buff_wr
* Pointer to input buffer containing data to write.
*
* \return
* Number of bytes successfully written.
*
*******************************************************************************/
uint32_t xspi_stig_write_trig(uint32_t base, uint32_t *cmd_reg, uint32_t *glue_reg, uint32_t addr, uint32_t size, uint32_t *buff_wr);

/*******************************************************************************
* Function Name: xspi_direct_write
****************************************************************************//**
*
* Performs a direct-access write to the flash memory.
*
* The function writes the specified number of bytes to the direct-mapped region
* of the XSPI controller. The caller must ensure that write-enable has been
* issued prior to using this function.
*
* \param base
* XSPI controller base address.
*
* \param transfer_addr
* Flash address to write.
*
* \param transfer_size
* Number of bytes to write.
*
* \param buff
* Pointer to data buffer.
*
*******************************************************************************/
void xspi_direct_write(uint32_t base, uint32_t transfer_addr, uint32_t transfer_size, const char *buff);

/*******************************************************************************
* Function Name: xspi_direct_read
****************************************************************************//**
*
* Performs a direct-access read from the flash memory.
*
* This function reads data from the direct-mapped flash region into the
* provided buffer.
*
* \param base
* XSPI base register address.
*
* \param transfer_addr
* Flash address to read.
*
* \param transfer_size
* Number of bytes to read.
*
* \param buff
* Pointer to output buffer.
*
*******************************************************************************/
void xspi_direct_read(uint32_t base, uint32_t transfer_addr, uint32_t transfer_size, char *buff);

/*******************************************************************************
* Function Name: xspi_direct_cfg_program
****************************************************************************//**
*
* Configures the XSPI controller for direct programming (write) operations.
*
* The configuration includes opcode, address mode, dummy cycles, and data width.
*
* \param base
* XSPI base register address.
*
* \param p
* Pointer to programming sequence configuration parameters.
*
*******************************************************************************/
void xspi_direct_cfg_program(uint32_t base, const xspi_prog_seq_params_t *p);

/*******************************************************************************
* Function Name: xspi_direct_cfg_status
****************************************************************************//**
*
* Configures the XSPI controller for direct status read operations.
*
* This includes opcode, data width, and dummy-cycle configuration.
*
* \param base
* XSPI controller base address.
*
* \param p
* Pointer to status sequence configuration.
*
*******************************************************************************/
void xspi_direct_cfg_status(uint32_t base, const xspi_status_seq_params_t *p);

/*******************************************************************************
* Function Name: xspi_direct_cfg_read
****************************************************************************//**
*
* Configures the XSPI controller for direct-read mode accesses.
*
* This includes setting the read opcode, addressing mode, dummy cycles, and
* data lane selection.
*
* \param base
* XSPI controller base address.
*
* \param p
* Pointer to read sequence configuration.
*
*******************************************************************************/
void xspi_direct_cfg_read(uint32_t base, const xspi_read_seq_params_t *p);

/*******************************************************************************
* Function Name: xspi_direct_wel_cfg
****************************************************************************//**
*
* Issues a Write-Enable (WEL) command using direct mode.
*
* The function allows specifying the IO bus width, data rate, and extended value.
*
* \param base
* XSPI base register address.
*
* \param bits
* Number of IO lines used for command (1/2/4/8).
*
* \param dtr
* Data rate (SDR/DTR).
*
* \param ext_val
* Optional extended command field.
*
*******************************************************************************/
void xspi_direct_wel_cfg(uint32_t base, enum io_lines bits, enum data_rate dtr, uint32_t ext_val);

/*******************************************************************************
* Function Name: xspi_direct_wel_disable
****************************************************************************//**
*
* Issues a Write-Disable command using direct mode.
*
* \param base
* XSPI controller base address.
*
*******************************************************************************/
void xspi_direct_wel_disable(uint32_t base);

/*******************************************************************************
* Function Name: xspi_direct_enter_xip
****************************************************************************//**
*
* Puts the flash device into XIP (Execute-In-Place) mode.
*
* The function programs the required XIP enabling sequence and dummy cycles.
*
* \param base
* XSPI controller base address.
*
* \param xspi_flash
* Pointer to XIP memory region.
*
* \param dummy_cycles
* Number of dummy cycles for XIP read operations.
*
* \return
* 0 on success, negative value on failure.
*
*******************************************************************************/
int32_t xspi_direct_enter_xip(uint32_t base, void *xspi_flash, uint32_t dummy_cycles);

/*******************************************************************************
* Function Name: xspi_direct_exit_xip
****************************************************************************//**
*
* Exits XIP mode and restores the flash to normal operation.
*
* \param base
* XSPI base register address.
*
* \param xspi_flash
* Pointer to XIP-mapped region.
*
* \return
* 0 on success, negative value on failure.
*
*******************************************************************************/
int xspi_direct_exit_xip(uint32_t base, volatile void *xspi_flash);

/*******************************************************************************
* Function Name: xspi_stig_enter_xip
****************************************************************************//**
*
* Enters XIP mode using a STIG command sequence.
*
* \param base
* XSPI controller base address.
*
* \param xspi_flash
* Address of XIP entry register or memory region.
*
* \return
* 0 on success, non-zero if failed.
*
*******************************************************************************/
int xspi_stig_enter_xip(uint32_t base, uint32_t xspi_flash);

/*******************************************************************************
* Function Name: xspi_sdma_handle
****************************************************************************//**
*
* Handles SDMA mode data transfers.
*
* The function configures SDMA addressing, prepares transfer size, and copies
* data between memory and flash using SDMA mode.
*
* \param base
* XSPI controller base address.
*
* \param mem_base
* Base address of SDMA memory buffer.
*
* \param offset
* Offset into flash memory.
*
* \param buff
* Pointer to data buffer (read or write).
*
* \param size
* Pointer to transfer size (updated on completion).
*
*******************************************************************************/
void xspi_sdma_handle(uint32_t base, uint32_t mem_base, uint32_t offset, void *buff, uint32_t *size);

/*******************************************************************************
* Function Name: xspi_cmd_cfg_to_prog_cfg
****************************************************************************//**
*
* Converts a generic command configuration into a STIG programming configuration.
*
* This function fills a STIG programming configuration structure by mapping the
* opcode, address, data bytes, and instruction type.
*
* \param cmd
* Pointer to generic command configuration.
*
* \param cfg
* Output STIG program configuration structure.
*
* \param addr
* Target flash address.
*
* \param data_b
* Number of data bytes.
*
* \param data0
* First data byte.
*
* \param data1
* Second data byte.
*
* \param instr_type
* Instruction type code.
*
*******************************************************************************/
void xspi_cmd_cfg_to_prog_cfg(const xspi_cmd_cfg_t *cmd,
                              xspi_stig_cmd_prog_config_t *cfg,
                              uint32_t addr,
                              uint32_t data_b,
                              uint8_t data0,
                              uint8_t data1,
                              uint8_t instr_type);

/*******************************************************************************
* Function Name: xspi_cmd_cfg_to_glue_cfg
****************************************************************************//**
*
* Converts command parameters into a STIG glue configuration.
*
* \param cfg
* Output glue configuration structure.
*
* \param data_bytes
* Number of data bytes.
*
* \param dummy_count
* Number of dummy cycles.
*
* \param data_mode
* Data bus width (1/2/4/8 lines).
*
* \param swap
* Whether byte-swapping is enabled.
*
* \param direction
* 0 for read, 1 for write.
*
*******************************************************************************/
void xspi_cmd_cfg_to_glue_cfg(xspi_stig_glue_cfg_t *cfg,
                              uint32_t data_bytes,
                              uint8_t dummy_count,
                              uint8_t data_mode,
                              uint8_t swap,
                              uint8_t direction);

/*******************************************************************************
* Function Name: xspi_cmd_cfg_pack
****************************************************************************//**
*
* Packs a STIG command-program configuration into a command register sequence.
*
* \param cfg
* Pointer to STIG program command configuration.
*
* \param cmd_reg
* Output buffer for command register words.
*
*******************************************************************************/
void xspi_cmd_cfg_pack(const xspi_stig_cmd_prog_config_t *cfg, uint32_t *cmd_reg);

/*******************************************************************************
* Function Name: xspi_glue_cfg_pack
****************************************************************************//**
*
* Packs the glue configuration into its register format.
*
* \param cfg
* Pointer to glue config structure.
*
* \param glue_reg
* Output buffer for glue register values.
*
*******************************************************************************/
void xspi_glue_cfg_pack(const xspi_stig_glue_cfg_t *cfg, uint32_t *glue_reg);

#ifdef __cplusplus
}
#endif

#endif // XSPI_LLD_H