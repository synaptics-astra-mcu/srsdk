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
 * @file	xspi_flash_commands.h
 *
 * @brief	xspi_flash_commands.h implements the commands to communicate with an (Q/X)SPI flash
 *
 * @details
 */

#ifndef _XSPI_INIT_PARAMS_H_
#define _XSPI_INIT_PARAMS_H_

#ifdef __cplusplus
extern "C" {
#endif

///     @ 0x00048 XSPI_CTRL0           (P)
///               ###
///               * XSPI Control Register 0
///               ###
///               %unsigned 1  INHIBIT                   0x0
///                                    ###
///                                    * Inhibit (prevent) controller from any initialization
///                                    ###
///               %unsigned 1  WP_EN                     0x0
///                                    ###
///                                    * Enables passing Write protect signal to the device
///                                    ###
///               %unsigned 1  SW_CTRL_HW_RST            0x0
///                                    ###
///                                    * Which pin (1'b0 : #RESET / 1'b1 : DQ3) will be used for toggling
///                                    * Device Hardware Reset functionality
///                                    ###
///               %unsigned 1  RST_DQ3_ENABLE            0x0
///                                    ###
///                                    * Enables passing RESET to the DQ3 port of the device (by
///                                    * switching direction of DQ3 pad
///                                    ###
///               %unsigned 1  SEQ_TYPE                  0x0
///                                    ###
///                                    * 1'b0 : Profile 1,
///                                    * 1'b1 : Profile HF (Hyper Flash)
///                                    ###
///               %unsigned 1  SEQ_DATA_SWAP             0x0
///                                    ###
///                                    * Enables reversed byte order, relevant for octal DDR
///                                    ###
///               %unsigned 1  SEQ_CRC_EN                0x0
///                                    ###
///                                    * Enables dynamic CRC on all bytes in the sequence (data
///                                    * integrity)
///                                    ###
///               %unsigned 1  SEQ_CRC_OE                0x0
///                                    ###
///                                    * Toggle CRC as DDR or SDR
///                                    ###
///               %unsigned 3  SEQ_CRC_CHUNK_SIZE        0x0
///                                    ###
///                                    * Number of bytes after which CRC occurs
///                                    ###
///               %unsigned 1  SEQ_CRC_UAL_CHUNK_EN      0x0
///                                    ###
///                                    * Enables taking into consideration the command address
///                                    ###
///               %unsigned 1  SEQ_CRC_UAL_CHUNK_CHK     0x0
///                                    ###
///                                    * Enables checking correctness of CRC unnaligned chunk from Flash
///                                    ###
///               %%        19         # Stuffing bits...
#define INIT_INHIBIT                    0
#define INIT_WP_ENABLE                  1
#define INIT_SW_CTRLED_HW_RST_OPTION    0
#define INIT_RST_DQ3_ENABLE             0
#define INIT_SEQ_TYPE                   0
#define INIT_SEQ_DATA_SWAP              0
#define INIT_SEQ_CRC_EN                 0
#define INIT_SEQ_CRC_OE                 0
#define INIT_SEQ_CRC_CHUNK_SIZE         0
#define INIT_SEQ_CRC_UAL_CHUNK_EN       0
#define INIT_SEQ_CRC_UAL_CHUNK_CHK      0

///     @ 0x0004C XSPI_CTRL1           (P)
///               ###
///               * XSPI Control Register 1
///               ###
///               %unsigned 1  IDDQ_EN                   0x0
///                                    ###
///                                    * IDDQ Test mode enable control
///                                    ###
///               %unsigned 1  DQS_REMOD_EN              0x0
///                                    ###
///                                    * set to 1, mux rebar on CLK# output
///                                    ###
///               %unsigned 1  SDR_EDGE_ACTIVE           0x0
///                                    ###
///                                    * When set PHY samples data in SDR
///                                    ###
///               %unsigned 1  LAST_DATA_DROP_EN         0x0
///                                    ###
///                                    * Set when data is received at neg edge of flash clock, adds
///                                    * another DQS pulse
///                                    ###
///               %%        28         # Stuffing bits...



///     @ 0x00050 XSPI_CTRL2           (P)
///               ###
///               * XSPI Control Register 2
///               ###
///               %unsigned 1  READ_SEQ_PL_MB_EN         0x0
///                                    ###
///                                    * Enables sending mode byte after address phase in normal read
///                                    * mode
///                                    ###
///               %unsigned 6  READ_SEQ_P1_MB_DUMMY_CNT  0x0
///                                    ###
///                                    * Number of dummy cycles used when mode byte is sent
///                                    ###
///               %unsigned 6  READ_SEQ_P1_DUMMY_CNT     0x0
///                                    ###
///                                    * Number of dummy cycles - cycles before data phase for added
///                                    * latency (makes up for one clock cycle overlap with address
///                                    * phase)
///                                    ###
///               %unsigned 1  READ_SEQ_P1_CMD_EXT_EN    0x0
///                                    ###
///                                    * Command extension enable (N/A when working in XIP mode)
///                                    ###
///               %unsigned 8  READ_SEQ_P1_CMD_EXT_VAL   0x0
///                                    ###
///                                    * Command extension value (N/A when working in XIP mode)
///                                    ###
///               %%        10         # Stuffing bits...


#define INIT_READ_SEQ_P1_MB_DUMMY_CNT   7
#define INIT_READ_SEQ_P1_MB_EN          0
#define INIT_READ_SEQ_P1_DUMMY_CNT      6
#define INIT_READ_SEQ_P1_CMD_EXT_EN     0
#define INIT_READ_SEQ_P1_CMD_EXT_VAL    0

///     @ 0x00054 XSPI_CTRL3           (P)
///               ###
///               * XSPI Control Register 3
///               ###
///               %unsigned 8  READ_SEQ_P1_CMD_VAL       0x0
///                                    ###
///                                    * Command encoding
///                                    ###
///               %unsigned 2  READ_SEQ_P1_CMD_IOS       0x0
///                                    ###
///                                    * Number of lines used to send command
///                                    ###
///               %unsigned 1  READ_SEQ_P1_CMD_EDGE      0x0
///                                    ###
///                                    * Selecting SDR/DDR mode for command phase
///                                    ###
///               %unsigned 3  READ_SEQ_P1_ADDR_CNT      0x0
///                                    ###
///                                    * Number of address bytes
///                                    ###
///               %unsigned 2  READ_SEQ_P1_ADDR_IOS      0x0
///                                    ###
///                                    * Number of lines used to send address
///                                    ###
///               %unsigned 1  READ_SEQ_P1_ADDR_EDGE     0x0
///                                    ###
///                                    * Selecting SDR/DDR mode for address phase
///                                    ###
///               %unsigned 2  READ_SEQ_P1_DATA_IOS      0x0
///                                    ###
///                                    * Number of data bytes
///                                    ###
///               %unsigned 1  READ_SEQ_P1_DATA_EDGE     0x0
///                                    ###
///                                    * Selecting SDR/DDR mode for data phase
///                                    ###
///               %%        12         # Stuffing bits...
#define INIT_READ_SEQ_P1_CMD_VAL        0xEB
#define INIT_READ_SEQ_P1_CMD_IOS        0   //0-1bit, 1-2bit, 2-4bit, 3-8bit
#define INIT_READ_SEQ_P1_CMD_EDGE       0   //0-SDR, 1-DDR
#define INIT_READ_SEQ_P1_ADDR_CNT       3   //3-3B address, 4-4B address, 0-no address
#define INIT_READ_SEQ_P1_ADDR_IOS       2//0-1bit, 1-2bit, 2-4bit, 3-8bit
#define INIT_READ_SEQ_P1_ADDR_EDGE      0//0-SDR, 1-DDR
#define INIT_READ_SEQ_P1_DATA_IOS       2//0-1bit, 1-2bit, 2-4bit, 3-8bit
#define INIT_READ_SEQ_P1_DATA_EDGE      0//0-SDR, 1-DDR

///     @ 0x00058 XSPI_RB_VALID_TIME   (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Sys clk cycles from POR to device fully accesssible
#define INIT_RB_VALID_TIME              0x0000000a

///     @ 0x0005C XSPI_PHY_DQ_TIMING   (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Controls DQ (data pins) timing
///                                    ###
///     @ 0x00060 XSPI_PHY_DQS_TIMING  (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Controls DQS (strobe pins) timing
///                                    ###
///     @ 0x00064 XSPI_PHY_GATE_LPBK_CTRL (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Gate and loopback related timing
///                                    ###
///     @ 0x00068 XSPI_PHY_DLL_MASTER_CTRL (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Master DLL logic
///                                    ###
///     @ 0x0006C XSPI_PHY_DLL_SLAVE_CTRL (P)
///               %unsigned 32 value                     0x0
///                                    ###
///                                    * Slave DLL logic
///                                    ###

#define INIT_PHY_DQ_TIMING_REG        0x80000101
#define INIT_PHY_DQS_TIMING_REG       0x00300404
#define INIT_PHY_GATE_LPBK_CTRL_REG   0x00180030
#define INIT_PHY_DLL_MASTER_CTRL_REG    0x00000013
#define INIT_PHY_DLL_SLAVE_CTRL_REG   0x00000f3f

///     @ 0x00070 XSPI_STATUS          (R-)
///               %unsigned 1  INIT_COMP                 0x0
///                                    ###
///                                    * Initialization complete indicator
///                                    ###
///               %%        31         # Stuffing bits...
#define XSPI_STATUS_INIT_COMP     bPERIF_XSPI_STATUS_INIT_COMP

#ifdef __cplusplus
}
#endif

#endif ///_XSPI_INIT_PARAMS_H_
