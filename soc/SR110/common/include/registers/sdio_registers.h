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

#ifndef _SDIO_REGISTER_H_
#define _SDIO_REGISTER_H_

#include <stdint.h>
#include "syna_device.h"

/* =============================================================================
 * File: sdio registers.h
 * Description: Register definition header file for the sdio hardware Ip
 *
 * This file defines the device register structure and associated bit field
 * definitions. It follows the format similar to CMSIS
 *
 * =============================================================================
 */

/*----------------------------------------------------------------------------
  SDIO Register Structure Definition
  ----------------------------------------------------------------------------
  The following structure defines the complete register map of the sdio
  block. The offsets listed in the comments correspond to the memory map.
----------------------------------------------------------------------------*/
typedef struct
{
  /* 0x000 : SDMA System Address Register (32-bit) */
  __IOM uint32_t SDMASA_R;           /* (R/W) SDMA system address or 32-bit block count*/

  /* 0x004 : BLOCKSIZE_R and BLOCKCOUNT_R (each 16-bit) */
  __IOM uint16_t BLOCKSIZE_R;        /* (R/W) Block Size Register */
  __IOM uint16_t BLOCKCOUNT_R;       /* (R/W) 16-bit Block Count Register */

  /* 0x008 : Argument Register (32-bit) */
  __IOM uint32_t ARGUMENT_R;         /* (R/W) Command Argument Register */

  /* 0x00C : Transfer Mode and Command Registers (each 16-bit) */
  __IOM uint16_t XFER_MODE_R;        /* (R/W) Transfer Mode Register */
  __IOM uint16_t CMD_R;              /* (R/W) Command Register */

  /* 0x010 - 0x01C : Response Registers (each 32-bit) */
  __IM  uint32_t RESP01_R;           /* (R) Response Register 0/1 */
  __IM  uint32_t RESP23_R;           /* (R) Response Register 2/3 */
  __IM  uint32_t RESP45_R;           /* (R) Response Register 4/5 */
  __IM  uint32_t RESP67_R;           /* (R) Response Register 6/7 */

  /* 0x020 : Buffer Data Port Register (32-bit) */
  __IOM uint32_t BUF_DATA_R;         /* (R/W) Data Port Register */

  /* 0x024 : Present State Register (32-bit) */
  __IM  uint32_t PSTATE_REG;         /* (R) Present State Register */

  /* 0x028 : Host Control 1 Register (8-bit) */
  __IOM uint8_t  HOST_CTRL1_R;       /* (R/W) Host Control 1 Register */

  /* 0x029 : Power Control Register (8-bit) */
  __IOM uint8_t  PWR_CTRL_R;         /* (R/W) Power Control Register */

  /* 0x02A : Block Gap Control Register (8-bit) */
  __IOM uint8_t  BGAP_CTRL_R;        /* (R/W) Block Gap Control Register */

  /* 0x02B : Wakeup Control Register (8-bit) */
  __IOM uint8_t  WUP_CTRL_R;         /* (R/W) Wakeup Control Register */

  /* 0x02C : Clock Control Register (16-bit) */
  __IOM uint16_t CLK_CTRL_R;         /* (R/W) Clock Control Register */

  /* 0x02E : Timeout Control Register (8-bit) */
  __IOM uint8_t  TOUT_CTRL_R;        /* (R/W) Timeout Control Register */

  /* 0x02F : Software Reset Register (8-bit) */
  __IOM uint8_t  SW_RST_R;           /* (R/W) Software Reset Register */

  /* 0x030 : Normal Interrupt Status Register (16-bit) */
  __IOM uint16_t NORMAL_INT_STAT_R;  /* (R/W1C) Normal Interrupt Status Register */

  /* 0x032 : Error Interrupt Status Register (16-bit) */
  __IOM uint16_t ERROR_INT_STAT_R;   /* (R/W1C) Error Interrupt Status Register */

  /* 0x034 : Normal Interrupt Status Enable Register (16-bit) */
  __IOM uint16_t NORMAL_INT_STAT_EN_R;/* (R/W) Normal Interrupt Status Enable Register */

  /* 0x036 : Error Interrupt Status Enable Register (16-bit) */
  __IOM uint16_t ERROR_INT_STAT_EN_R; /* (R/W) Error Interrupt Status Enable Register */

  /* 0x038 : Normal Interrupt Signal Enable Register (16-bit) */
  __IOM uint16_t NORMAL_INT_SIGNAL_EN_R; /* (R/W) Normal Interrupt Signal Enable Register */

  /* 0x03A : Error Interrupt Signal Enable Register (16-bit) */
  __IOM uint16_t ERROR_INT_SIGNAL_EN_R;  /* (R/W) Error Interrupt Signal Enable Register */

  /* 0x03C : Auto CMD Status Register (16-bit) */
  __IOM uint16_t AUTO_CMD_STAT_R;    /* (R/W) Auto CMD Status Register */

  /* 0x03E : Host Control 2 Register (16-bit) */
  __IOM uint16_t HOST_CTRL2_R;       /* (R/W) Host Control 2 Register */

  /* 0x040 : Capabilities 1 Register (32-bit) */
  __IM  uint32_t CAPABILITIES1_R;     /* (R) Capabilities 1 */

  /* 0x044 : Capabilities 2 Register (32-bit) */
  __IM  uint32_t CAPABILITIES2_R;     /* (R) Capabilities 2 */

  /* 0x048 : Current Capabilities 1 Register (32-bit) */
  __IM  uint32_t CURR_CAPABILITIES1_R;/* (R) Current Capabilities 1 */

  /* 0x04C : Current Capabilities 2 Register (32-bit) */
  __IM  uint32_t CURR_CAPABILITIES2_R;/* (R) Current Capabilities 2 */

  /* 0x050 : Force Auto CMD Status Register (16-bit) */
  __IOM uint16_t FORCE_AUTO_CMD_STAT_R; /* (R/W) Force Auto CMD Status Register */

  /* 0x052 : Force Error Interrupt Status Register (16-bit) */
  __IOM uint16_t FORCE_ERROR_INT_STAT_R; /* (R/W) Force Error Interrupt Status Register */

  /* 0x054 : ADMA Error Status Register (8-bit) */
  __IM  uint8_t  ADMA_ERR_STAT_R;     /* (R) ADMA Error Status Register */

  /* 0x55: Reserved Registers*/
  __IM uint8_t  RESERVED[3];        /*Reserved*/

  /* 0x058 : ADMA System Address Register (Low, 32-bit) */
  __IOM uint32_t ADMA_SA_LOW_R;       /* (R/W) ADMA System Address Register (Low) */

  /* 0x060 : Preset Value for Initialization Register (16-bit) */
  __IOM uint16_t PRESET_INIT_R;       /* (R/W) Preset Value for Initialization */

  /* 0x062 : Preset Value for Default Speed Register (16-bit) */
  __IOM uint16_t PRESET_DS_R;         /* (R/W) Preset Value for Default Speed */

  /* 0x064 : Preset Value for High Speed Register (16-bit) */
  __IOM uint16_t PRESET_HS_R;         /* (R/W) Preset Value for High Speed */

  /* 0x066 : Preset Value for SDR12 Register (16-bit) */
  __IOM uint16_t PRESET_SDR12_R;      /* (R/W) Preset Value for SDR12 */

  /* 0x068 : Preset Value for SDR25 Register (16-bit) */
  __IOM uint16_t PRESET_SDR25_R;      /* (R/W) Preset Value for SDR25 */

  /* 0x06A : Preset Value for SDR50 Register (16-bit) */
  __IOM uint16_t PRESET_SDR50_R;      /* (R/W) Preset Value for SDR50 */

  /* 0x06C : Preset Value for SDR104 Register (16-bit) */
  __IOM uint16_t PRESET_SDR104_R;     /* (R/W) Preset Value for SDR104 */

} SDIO_REG_Type;


/******************************************************************************* 
                            SDIO Register Access
*******************************************************************************/

#define SDIO_SDMASA_R(base)                (((SDIO_REG_Type *)(base))->SDMASA_R)
#define SDIO_BLOCKSIZE_R(base)             (((SDIO_REG_Type *)(base))->BLOCKSIZE_R)
#define SDIO_BLOCKCOUNT_R(base)            (((SDIO_REG_Type *)(base))->BLOCKCOUNT_R)
#define SDIO_ARGUMENT_R(base)              (((SDIO_REG_Type *)(base))->ARGUMENT_R)
#define SDIO_XFER_MODE_R(base)             (((SDIO_REG_Type *)(base))->XFER_MODE_R)
#define SDIO_CMD_R(base)                   (((SDIO_REG_Type *)(base))->CMD_R)
#define SDIO_RESP01_R(base)                (((SDIO_REG_Type *)(base))->RESP01_R)
#define SDIO_RESP23_R(base)                (((SDIO_REG_Type *)(base))->RESP23_R)
#define SDIO_RESP45_R(base)                (((SDIO_REG_Type *)(base))->RESP45_R)
#define SDIO_RESP67_R(base)                (((SDIO_REG_Type *)(base))->RESP67_R)
#define SDIO_BUF_DATA_R(base)              (((SDIO_REG_Type *)(base))->BUF_DATA_R)
#define SDIO_PSTATE_REG(base)              (((SDIO_REG_Type *)(base))->PSTATE_REG)
#define SDIO_HOST_CTRL1_R(base)            (((SDIO_REG_Type *)(base))->HOST_CTRL1_R)
#define SDIO_PWR_CTRL_R(base)              (((SDIO_REG_Type *)(base))->PWR_CTRL_R)
#define SDIO_BGAP_CTRL_R(base)             (((SDIO_REG_Type *)(base))->BGAP_CTRL_R)
#define SDIO_WUP_CTRL_R(base)              (((SDIO_REG_Type *)(base))->WUP_CTRL_R)
#define SDIO_CLK_CTRL_R(base)              (((SDIO_REG_Type *)(base))->CLK_CTRL_R)
#define SDIO_TOUT_CTRL_R(base)             (((SDIO_REG_Type *)(base))->TOUT_CTRL_R)
#define SDIO_SW_RST_R(base)                (((SDIO_REG_Type *)(base))->SW_RST_R)
#define SDIO_NORMAL_INT_STAT_R(base)       (((SDIO_REG_Type *)(base))->NORMAL_INT_STAT_R)
#define SDIO_ERROR_INT_STAT_R(base)        (((SDIO_REG_Type *)(base))->ERROR_INT_STAT_R)
#define SDIO_NORMAL_INT_STAT_EN_R(base)    (((SDIO_REG_Type *)(base))->NORMAL_INT_STAT_EN_R)
#define SDIO_ERROR_INT_STAT_EN_R(base)     (((SDIO_REG_Type *)(base))->ERROR_INT_STAT_EN_R)
#define SDIO_NORMAL_INT_SIGNAL_EN_R(base)  (((SDIO_REG_Type *)(base))->NORMAL_INT_SIGNAL_EN_R)
#define SDIO_ERROR_INT_SIGNAL_EN_R(base)   (((SDIO_REG_Type *)(base))->ERROR_INT_SIGNAL_EN_R)
#define SDIO_AUTO_CMD_STAT_R(base)         (((SDIO_REG_Type *)(base))->AUTO_CMD_STAT_R)
#define SDIO_HOST_CTRL2_R(base)            (((SDIO_REG_Type *)(base))->HOST_CTRL2_R)
#define SDIO_CAPABILITIES1_R(base)         (((SDIO_REG_Type *)(base))->CAPABILITIES1_R)
#define SDIO_CAPABILITIES2_R(base)         (((SDIO_REG_Type *)(base))->CAPABILITIES2_R)
#define SDIO_CURR_CAPABILITIES1_R(base)    (((SDIO_REG_Type *)(base))->CURR_CAPABILITIES1_R)
#define SDIO_CURR_CAPABILITIES2_R(base)    (((SDIO_REG_Type *)(base))->CURR_CAPABILITIES2_R)
#define SDIO_ADMA_ERR_STAT_R(base)         (((SDIO_REG_Type *)(base))->ADMA_ERR_STAT_R)
#define SDIO_ADMA_SA_LOW_R(base)           (((SDIO_REG_Type *)(base))->ADMA_SA_LOW_R)

/* =============================================================================
  Register Bit Definitions
  =============================================================================
  The following macros define the bit positions (Pos) and bit masks (Msk) for
  each register. 
----------------------------------------------------------------------------*/

/* --- SDMASA_R Register --- */
#define SDIO_SDMASA_R_BLOCKCNT_Pos       0
#define SDIO_SDMASA_R_BLOCKCNT_Msk       (0xFFFFFFFFUL << SDIO_SDMASA_R_BLOCKCNT_Pos)

/* --- BLOCKSIZE_R Register --- */
#define SDIO_BLOCKSIZE_R_XFER_BLOCK_SIZE_Pos    0
#define SDIO_BLOCKSIZE_R_XFER_BLOCK_SIZE_Msk    (0x0FFFUL << SDIO_BLOCKSIZE_R_XFER_BLOCK_SIZE_Pos)
#define SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY_Pos     12
#define SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY_Msk     (0x7UL << SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY_Pos)
#define SDIO_BLOCKSIZE_R_RSVD_Pos               15
#define SDIO_BLOCKSIZE_R_RSVD_Msk               (1UL << SDIO_BLOCKSIZE_R_RSVD_Pos)

/* --- BLOCKCOUNT_R Register --- */
#define SDIO_BLOCKCOUNT_R_BLOCK_CNT_Pos  0
#define SDIO_BLOCKCOUNT_R_BLOCK_CNT_Msk  (0xFFFFUL << SDIO_BLOCKCOUNT_R_BLOCK_CNT_Pos)

/* --- ARGUMENT_R Register --- */
#define SDIO_ARGUMENT_R_ARGUMENT_Pos     0
#define SDIO_ARGUMENT_R_ARGUMENT_Msk     (0xFFFFFFFFUL << SDIO_ARGUMENT_R_ARGUMENT_Pos)

/* --- XFER_MODE_R Register --- */
#define SDIO_XFER_MODE_R_DMA_ENABLE_Pos           0
#define SDIO_XFER_MODE_R_DMA_ENABLE_Msk           (1UL << SDIO_XFER_MODE_R_DMA_ENABLE_Pos)
#define SDIO_XFER_MODE_R_BLOCK_COUNT_ENABLE_Pos   1
#define SDIO_XFER_MODE_R_BLOCK_COUNT_ENABLE_Msk   (1UL << SDIO_XFER_MODE_R_BLOCK_COUNT_ENABLE_Pos)
#define SDIO_XFER_MODE_R_AUTO_CMD_ENABLE_Pos      2
#define SDIO_XFER_MODE_R_AUTO_CMD_ENABLE_Msk      (3UL << SDIO_XFER_MODE_R_AUTO_CMD_ENABLE_Pos)
#define SDIO_XFER_MODE_R_DATA_XFER_DIR_Pos        4
#define SDIO_XFER_MODE_R_DATA_XFER_DIR_Msk        (1UL << SDIO_XFER_MODE_R_DATA_XFER_DIR_Pos)
#define SDIO_XFER_MODE_R_MULTI_BLK_SEL_Pos        5
#define SDIO_XFER_MODE_R_MULTI_BLK_SEL_Msk        (1UL << SDIO_XFER_MODE_R_MULTI_BLK_SEL_Pos)
#define SDIO_XFER_MODE_R_RESP_TYPE_Pos            6
#define SDIO_XFER_MODE_R_RESP_TYPE_Msk            (1UL << SDIO_XFER_MODE_R_RESP_TYPE_Pos)
#define SDIO_XFER_MODE_R_RESP_ERR_CHK_ENABLE_Pos  7
#define SDIO_XFER_MODE_R_RESP_ERR_CHK_ENABLE_Msk  (1UL << SDIO_XFER_MODE_R_RESP_ERR_CHK_ENABLE_Pos)
#define SDIO_XFER_MODE_R_RESP_INT_DISABLE_Pos     8
#define SDIO_XFER_MODE_R_RESP_INT_DISABLE_Msk     (1UL << SDIO_XFER_MODE_R_RESP_INT_DISABLE_Pos)

/* --- CMD_R Register --- */
#define SDIO_CMD_R_RESP_TYPE_SELECT_Pos         0
#define SDIO_CMD_R_RESP_TYPE_SELECT_Msk         (3UL << SDIO_CMD_R_RESP_TYPE_SELECT_Pos)
#define SDIO_CMD_R_SUB_CMD_FLAG_Pos             2
#define SDIO_CMD_R_SUB_CMD_FLAG_Msk             (1UL << SDIO_CMD_R_SUB_CMD_FLAG_Pos)
#define SDIO_CMD_R_CMD_CRC_CHK_ENABLE_Pos       3
#define SDIO_CMD_R_CMD_CRC_CHK_ENABLE_Msk       (1UL << SDIO_CMD_R_CMD_CRC_CHK_ENABLE_Pos)
#define SDIO_CMD_R_CMD_IDX_CHK_ENABLE_Pos       4
#define SDIO_CMD_R_CMD_IDX_CHK_ENABLE_Msk       (1UL << SDIO_CMD_R_CMD_IDX_CHK_ENABLE_Pos)
#define SDIO_CMD_R_DATA_PRESENT_SEL_Pos         5
#define SDIO_CMD_R_DATA_PRESENT_SEL_Msk         (1UL << SDIO_CMD_R_DATA_PRESENT_SEL_Pos)
#define SDIO_CMD_R_CMD_TYPE_Pos                 6
#define SDIO_CMD_R_CMD_TYPE_Msk                 (3UL << SDIO_CMD_R_CMD_TYPE_Pos)
#define SDIO_CMD_R_CMD_INDEX_Pos                8
#define SDIO_CMD_R_CMD_INDEX_Msk                (0x3FUL << SDIO_CMD_R_CMD_INDEX_Pos)
#define SDIO_CMD_R_RSVD_Pos                     14
#define SDIO_CMD_R_RSVD_Msk                     (3UL << SDIO_CMD_R_RSVD_Pos)

/* --- RESP01_R Register --- */
#define SDIO_RESP01_R_RESP01_Pos                0
#define SDIO_RESP01_R_RESP01_Msk                (0xFFFFFFFFUL << SDIO_RESP01_R_RESP01_Pos)

/* --- RESP23_R Register --- */
#define SDIO_RESP23_R_RESP23_Pos                0
#define SDIO_RESP23_R_RESP23_Msk                (0xFFFFFFFFUL << SDIO_RESP23_R_RESP23_Pos)

/* --- RESP45_R Register --- */
#define SDIO_RESP45_R_RESP45_Pos                0
#define SDIO_RESP45_R_RESP45_Msk                (0xFFFFFFFFUL << SDIO_RESP45_R_RESP45_Pos)

/* --- RESP67_R Register --- */
#define SDIO_RESP67_R_RESP67_Pos                0
#define SDIO_RESP67_R_RESP67_Msk                (0xFFFFFFFFUL << SDIO_RESP67_R_RESP67_Pos)

/* --- BUF_DATA_R Register --- */
#define SDIO_BUF_DATA_R_BUF_DATA_Pos            0
#define SDIO_BUF_DATA_R_BUF_DATA_Msk            (0xFFFFFFFFUL << SDIO_BUF_DATA_R_BUF_DATA_Pos)

/* --- PSTATE_REG Register --- */
#define SDIO_PSTATE_REG_UHS2_IF_DETECT_Pos        31
#define SDIO_PSTATE_REG_UHS2_IF_DETECT_Msk        (1UL << 31)
#define SDIO_PSTATE_REG_LANE_SYNC_Pos             30
#define SDIO_PSTATE_REG_LANE_SYNC_Msk             (1UL << 30)
#define SDIO_PSTATE_REG_IN_DORMANT_ST_Pos         29
#define SDIO_PSTATE_REG_IN_DORMANT_ST_Msk         (1UL << 29)
#define SDIO_PSTATE_REG_SUB_CMD_STAT_Pos          28
#define SDIO_PSTATE_REG_SUB_CMD_STAT_Msk          (1UL << 28)
#define SDIO_PSTATE_REG_CMD_ISSUE_ERR_Pos         27
#define SDIO_PSTATE_REG_CMD_ISSUE_ERR_Msk         (1UL << 27)
#define SDIO_PSTATE_REG_RSVD_26_Pos               26
#define SDIO_PSTATE_REG_RSVD_26_Msk               (1UL << 26)
#define SDIO_PSTATE_REG_HOST_REG_VOL_Pos          25
#define SDIO_PSTATE_REG_HOST_REG_VOL_Msk          (1UL << 25)
#define SDIO_PSTATE_REG_CMD_LINE_LVL_Pos          24
#define SDIO_PSTATE_REG_CMD_LINE_LVL_Msk          (1UL << 24)
#define SDIO_PSTATE_REG_DAT_3_0_Pos               20
#define SDIO_PSTATE_REG_DAT_3_0_Msk               (0xFUL << 20)
#define SDIO_PSTATE_REG_WR_PROTECT_SW_LVL_Pos     19
#define SDIO_PSTATE_REG_WR_PROTECT_SW_LVL_Msk     (1UL << 19)
#define SDIO_PSTATE_REG_CARD_DETECT_PIN_LEVEL_Pos 18
#define SDIO_PSTATE_REG_CARD_DETECT_PIN_LEVEL_Msk (1UL << 18)
#define SDIO_PSTATE_REG_CARD_STABLE_Pos           17
#define SDIO_PSTATE_REG_CARD_STABLE_Msk           (1UL << 17)
#define SDIO_PSTATE_REG_CARD_INSERTED_Pos         16
#define SDIO_PSTATE_REG_CARD_INSERTED_Msk         (1UL << 16)
#define SDIO_PSTATE_REG_RSVD_15_12_Pos            12
#define SDIO_PSTATE_REG_RSVD_15_12_Msk            (0xFUL << 12)
#define SDIO_PSTATE_REG_BUF_RD_ENABLE_Pos         11
#define SDIO_PSTATE_REG_BUF_RD_ENABLE_Msk         (1UL << 11)
#define SDIO_PSTATE_REG_BUF_WR_ENABLE_Pos         10
#define SDIO_PSTATE_REG_BUF_WR_ENABLE_Msk         (1UL << 10)
#define SDIO_PSTATE_REG_RD_XFER_ACTIVE_Pos        9
#define SDIO_PSTATE_REG_RD_XFER_ACTIVE_Msk        (1UL << 9)
#define SDIO_PSTATE_REG_WR_XFER_ACTIVE_Pos        8
#define SDIO_PSTATE_REG_WR_XFER_ACTIVE_Msk        (1UL << 8)
#define SDIO_PSTATE_REG_DAT_7_4_Pos               4
#define SDIO_PSTATE_REG_DAT_7_4_Msk               (0xFUL << 4)
#define SDIO_PSTATE_REG_RE_TUNE_REQ_Pos           3
#define SDIO_PSTATE_REG_RE_TUNE_REQ_Msk           (1UL << 3)
#define SDIO_PSTATE_REG_DAT_LINE_ACTIVE_Pos       2
#define SDIO_PSTATE_REG_DAT_LINE_ACTIVE_Msk       (1UL << 2)
#define SDIO_PSTATE_REG_CMD_INHIBIT_DAT_Pos       1
#define SDIO_PSTATE_REG_CMD_INHIBIT_DAT_Msk       (1UL << 1)
#define SDIO_PSTATE_REG_CMD_INHIBIT_Pos           0
#define SDIO_PSTATE_REG_CMD_INHIBIT_Msk           (1UL << 0)

/* --- HOST_CTRL1_R Register (8-bit) --- */
#define SDIO_HOST_CTRL1_R_CARD_DETECT_SIG_SEL_Pos    7
#define SDIO_HOST_CTRL1_R_CARD_DETECT_SIG_SEL_Msk    (1UL << 7)
#define SDIO_HOST_CTRL1_R_CARD_DETECT_TEST_LVL_Pos   6
#define SDIO_HOST_CTRL1_R_CARD_DETECT_TEST_LVL_Msk   (1UL << 6)
#define SDIO_HOST_CTRL1_R_EXT_DAT_XFER_Pos           5
#define SDIO_HOST_CTRL1_R_EXT_DAT_XFER_Msk           (1UL << 5)
#define SDIO_HOST_CTRL1_R_DMA_SEL_Pos                3
#define SDIO_HOST_CTRL1_R_DMA_SEL_Msk                (3UL << 3)
#define SDIO_HOST_CTRL1_R_HIGH_SPEED_EN_Pos          2
#define SDIO_HOST_CTRL1_R_HIGH_SPEED_EN_Msk          (1UL << 2)
#define SDIO_HOST_CTRL1_R_DAT_XFER_WIDTH_Pos         1
#define SDIO_HOST_CTRL1_R_DAT_XFER_WIDTH_Msk         (1UL << 1)
#define SDIO_HOST_CTRL1_R_LED_CTRL_Pos               0
#define SDIO_HOST_CTRL1_R_LED_CTRL_Msk               (1UL << 0)

/* --- PWR_CTRL_R Register (8-bit) --- */
#define SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD2_Pos         5
#define SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD2_Msk         (0x7UL << 5)
#define SDIO_PWR_CTRL_R_SD_BUS_PWR_VDD2_Pos         4
#define SDIO_PWR_CTRL_R_SD_BUS_PWR_VDD2_Msk         (1UL << 4)
#define SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD1_Pos         1
#define SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD1_Msk         (0x7UL << 1)
#define SDIO_PWR_CTRL_R_SD_BUS_PWR_VDD1_Pos         0
#define SDIO_PWR_CTRL_R_SD_BUS_PWR_VDD1_Msk         (1UL << 0)

/* --- BGAP_CTRL_R Register (8-bit) --- */
#define SDIO_BGAP_CTRL_R_RSVD_7_4_Pos               4
#define SDIO_BGAP_CTRL_R_RSVD_7_4_Msk               (0xFUL << 4)
#define SDIO_BGAP_CTRL_R_INT_AT_BGAP_Pos            3
#define SDIO_BGAP_CTRL_R_INT_AT_BGAP_Msk            (1UL << 3)
#define SDIO_BGAP_CTRL_R_RD_WAIT_CTRL_Pos           2
#define SDIO_BGAP_CTRL_R_RD_WAIT_CTRL_Msk           (1UL << 2)
#define SDIO_BGAP_CTRL_R_CONTINUE_REQ_Pos           1
#define SDIO_BGAP_CTRL_R_CONTINUE_REQ_Msk           (1UL << 1)
#define SDIO_BGAP_CTRL_R_STOP_BG_REQ_Pos            0
#define SDIO_BGAP_CTRL_R_STOP_BG_REQ_Msk            (1UL << 0)

/* --- WUP_CTRL_R Register (8-bit) --- */
#define SDIO_WUP_CTRL_R_RSVD_7_3_Pos                3
#define SDIO_WUP_CTRL_R_RSVD_7_3_Msk                (0x1FUL << 3)
#define SDIO_WUP_CTRL_R_CARD_REMOVAL_Pos            2
#define SDIO_WUP_CTRL_R_CARD_REMOVAL_Msk            (1UL << 2)
#define SDIO_WUP_CTRL_R_CARD_INSERT_Pos             1
#define SDIO_WUP_CTRL_R_CARD_INSERT_Msk             (1UL << 1)
#define SDIO_WUP_CTRL_R_CARD_INT_Pos                0
#define SDIO_WUP_CTRL_R_CARD_INT_Msk                (1UL << 0)

/* --- CLK_CTRL_R Register (16-bit) --- */
#define SDIO_CLK_CTRL_R_FREQ_SEL_Pos                8
#define SDIO_CLK_CTRL_R_FREQ_SEL_Msk                (0xFFUL << 8)
#define SDIO_CLK_CTRL_R_UPPER_FREQ_SEL_Pos          6
#define SDIO_CLK_CTRL_R_UPPER_FREQ_SEL_Msk          (0x3UL << 6)
#define SDIO_CLK_CTRL_R_CLK_GEN_SELECT_Pos          5
#define SDIO_CLK_CTRL_R_CLK_GEN_SELECT_Msk          (1UL << 5)
#define SDIO_CLK_CTRL_R_RSVD_4_Pos                  4
#define SDIO_CLK_CTRL_R_RSVD_4_Msk                  (1UL << 4)
#define SDIO_CLK_CTRL_R_PLL_ENABLE_Pos              3
#define SDIO_CLK_CTRL_R_PLL_ENABLE_Msk              (1UL << 3)
#define SDIO_CLK_CTRL_R_SD_CLK_EN_Pos               2
#define SDIO_CLK_CTRL_R_SD_CLK_EN_Msk               (1UL << 2)
#define SDIO_CLK_CTRL_R_INTERNAL_CLK_STABLE_Pos     1
#define SDIO_CLK_CTRL_R_INTERNAL_CLK_STABLE_Msk     (1UL << 1)
#define SDIO_CLK_CTRL_R_INTERNAL_CLK_EN_Pos         0
#define SDIO_CLK_CTRL_R_INTERNAL_CLK_EN_Msk         (1UL << 0)

/* --- TOUT_CTRL_R Register (8-bit) --- */
#define SDIO_TOUT_CTRL_R_RSVD_7_4_Pos               4
#define SDIO_TOUT_CTRL_R_RSVD_7_4_Msk               (0xFUL << 4)
#define SDIO_TOUT_CTRL_R_TOUT_CNT_Pos               0
#define SDIO_TOUT_CTRL_R_TOUT_CNT_Msk               (0xFUL << 0)

/* --- SW_RST_R Register (8-bit) --- */
#define SDIO_SW_RST_R_RSVD_7_3_Pos                  3
#define SDIO_SW_RST_R_RSVD_7_3_Msk                  (0x1FUL << 3)
#define SDIO_SW_RST_R_SW_RST_DAT_Pos                2
#define SDIO_SW_RST_R_SW_RST_DAT_Msk                (1UL << 2)
#define SDIO_SW_RST_R_SW_RST_CMD_Pos                1
#define SDIO_SW_RST_R_SW_RST_CMD_Msk                (1UL << 1)
#define SDIO_SW_RST_R_SW_RST_ALL_Pos                0
#define SDIO_SW_RST_R_SW_RST_ALL_Msk                (1UL << 0)

/* --- NORMAL_INT_STAT_R Register (16-bit) --- */
#define SDIO_NORMAL_INT_STAT_R_ERR_INTERRUPT_Pos       15
#define SDIO_NORMAL_INT_STAT_R_ERR_INTERRUPT_Msk       (1UL << 15)
#define SDIO_NORMAL_INT_STAT_R_CQE_EVENT_Pos           14
#define SDIO_NORMAL_INT_STAT_R_CQE_EVENT_Msk           (1UL << 14)
#define SDIO_NORMAL_INT_STAT_R_FX_EVENT_Pos            13
#define SDIO_NORMAL_INT_STAT_R_FX_EVENT_Msk            (1UL << 13)
#define SDIO_NORMAL_INT_STAT_R_RE_TUNE_EVENT_Pos       12
#define SDIO_NORMAL_INT_STAT_R_RE_TUNE_EVENT_Msk       (1UL << 12)
#define SDIO_NORMAL_INT_STAT_R_INT_C_Pos               11
#define SDIO_NORMAL_INT_STAT_R_INT_C_Msk               (1UL << 11)
#define SDIO_NORMAL_INT_STAT_R_INT_B_Pos               10
#define SDIO_NORMAL_INT_STAT_R_INT_B_Msk               (1UL << 10)
#define SDIO_NORMAL_INT_STAT_R_INT_A_Pos               9
#define SDIO_NORMAL_INT_STAT_R_INT_A_Msk               (1UL << 9)
#define SDIO_NORMAL_INT_STAT_R_CARD_INTERRUPT_Pos      8
#define SDIO_NORMAL_INT_STAT_R_CARD_INTERRUPT_Msk      (1UL << 8)
#define SDIO_NORMAL_INT_STAT_R_CARD_REMOVAL_Pos        7
#define SDIO_NORMAL_INT_STAT_R_CARD_REMOVAL_Msk        (1UL << 7)
#define SDIO_NORMAL_INT_STAT_R_CARD_INSERTION_Pos      6
#define SDIO_NORMAL_INT_STAT_R_CARD_INSERTION_Msk      (1UL << 6)
#define SDIO_NORMAL_INT_STAT_R_BUF_RD_READY_Pos        5
#define SDIO_NORMAL_INT_STAT_R_BUF_RD_READY_Msk        (1UL << 5)
#define SDIO_NORMAL_INT_STAT_R_BUF_WR_READY_Pos        4
#define SDIO_NORMAL_INT_STAT_R_BUF_WR_READY_Msk        (1UL << 4)
#define SDIO_NORMAL_INT_STAT_R_DMA_INTERRUPT_Pos       3
#define SDIO_NORMAL_INT_STAT_R_DMA_INTERRUPT_Msk       (1UL << 3)
#define SDIO_NORMAL_INT_STAT_R_BGAP_EVENT_Pos          2
#define SDIO_NORMAL_INT_STAT_R_BGAP_EVENT_Msk          (1UL << 2)
#define SDIO_NORMAL_INT_STAT_R_XFER_COMPLETE_Pos       1
#define SDIO_NORMAL_INT_STAT_R_XFER_COMPLETE_Msk       (1UL << 1)
#define SDIO_NORMAL_INT_STAT_R_CMD_COMPLETE_Pos        0
#define SDIO_NORMAL_INT_STAT_R_CMD_COMPLETE_Msk        (1UL << 0)

/* --- ERROR_INT_STAT_R Register (16-bit) --- */
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR3_Pos        15
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR3_Msk        (1UL << 15)
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR2_Pos        14
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR2_Msk        (1UL << 14)
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR1_Pos        13
#define SDIO_ERROR_INT_STAT_R_VENDOR_ERR1_Msk        (1UL << 13)
#define SDIO_ERROR_INT_STAT_R_BOOT_ACK_ERR_Pos       12
#define SDIO_ERROR_INT_STAT_R_BOOT_ACK_ERR_Msk       (1UL << 12)
#define SDIO_ERROR_INT_STAT_R_RESP_ERR_Pos           11
#define SDIO_ERROR_INT_STAT_R_RESP_ERR_Msk           (1UL << 11)
#define SDIO_ERROR_INT_STAT_R_TUNING_ERR_Pos         10
#define SDIO_ERROR_INT_STAT_R_TUNING_ERR_Msk         (1UL << 10)
#define SDIO_ERROR_INT_STAT_R_ADMA_ERR_Pos           9
#define SDIO_ERROR_INT_STAT_R_ADMA_ERR_Msk           (1UL << 9)
#define SDIO_ERROR_INT_STAT_R_AUTO_CMD_ERR_Pos       8
#define SDIO_ERROR_INT_STAT_R_AUTO_CMD_ERR_Msk       (1UL << 8)
#define SDIO_ERROR_INT_STAT_R_CUR_LMT_ERR_Pos        7
#define SDIO_ERROR_INT_STAT_R_CUR_LMT_ERR_Msk        (1UL << 7)
#define SDIO_ERROR_INT_STAT_R_DATA_END_BIT_ERR_Pos   6
#define SDIO_ERROR_INT_STAT_R_DATA_END_BIT_ERR_Msk   (1UL << 6)
#define SDIO_ERROR_INT_STAT_R_DATA_CRC_ERR_Pos       5
#define SDIO_ERROR_INT_STAT_R_DATA_CRC_ERR_Msk       (1UL << 5)
#define SDIO_ERROR_INT_STAT_R_DATA_TOUT_ERR_Pos      4
#define SDIO_ERROR_INT_STAT_R_DATA_TOUT_ERR_Msk      (1UL << 4)
#define SDIO_ERROR_INT_STAT_R_CMD_IDX_ERR_Pos        3
#define SDIO_ERROR_INT_STAT_R_CMD_IDX_ERR_Msk        (1UL << 3)
#define SDIO_ERROR_INT_STAT_R_CMD_END_BIT_ERR_Pos    2
#define SDIO_ERROR_INT_STAT_R_CMD_END_BIT_ERR_Msk    (1UL << 2)
#define SDIO_ERROR_INT_STAT_R_CMD_CRC_ERR_Pos        1
#define SDIO_ERROR_INT_STAT_R_CMD_CRC_ERR_Msk        (1UL << 1)
#define SDIO_ERROR_INT_STAT_R_CMD_TOUT_ERR_Pos       0
#define SDIO_ERROR_INT_STAT_R_CMD_TOUT_ERR_Msk       (1UL << 0)

/* --- NORMAL_INT_STAT_EN_R Register (16-bit) --- */
#define SDIO_NORMAL_INT_STAT_EN_R_RSVD_15_Pos                   15
#define SDIO_NORMAL_INT_STAT_EN_R_RSVD_15_Msk                   (1UL << 15)
#define SDIO_NORMAL_INT_STAT_EN_R_CQE_EVENT_STAT_EN_Pos         14
#define SDIO_NORMAL_INT_STAT_EN_R_CQE_EVENT_STAT_EN_Msk         (1UL << 14)
#define SDIO_NORMAL_INT_STAT_EN_R_FX_EVENT_STAT_EN_Pos          13
#define SDIO_NORMAL_INT_STAT_EN_R_FX_EVENT_STAT_EN_Msk          (1UL << 13)
#define SDIO_NORMAL_INT_STAT_EN_R_RE_TUNE_EVENT_STAT_EN_Pos     12
#define SDIO_NORMAL_INT_STAT_EN_R_RE_TUNE_EVENT_STAT_EN_Msk     (1UL << 12)
#define SDIO_NORMAL_INT_STAT_EN_R_INT_C_STAT_EN_Pos             11
#define SDIO_NORMAL_INT_STAT_EN_R_INT_C_STAT_EN_Msk             (1UL << 11)
#define SDIO_NORMAL_INT_STAT_EN_R_INT_B_STAT_EN_Pos             10
#define SDIO_NORMAL_INT_STAT_EN_R_INT_B_STAT_EN_Msk             (1UL << 10)
#define SDIO_NORMAL_INT_STAT_EN_R_INT_A_STAT_EN_Pos             9
#define SDIO_NORMAL_INT_STAT_EN_R_INT_A_STAT_EN_Msk             (1UL << 9)
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_INTERRUPT_STAT_EN_Pos    8
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_INTERRUPT_STAT_EN_Msk    (1UL << 8)
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_REMOVAL_STAT_EN_Pos      7
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_REMOVAL_STAT_EN_Msk      (1UL << 7)
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_INSERTION_STAT_EN_Pos    6
#define SDIO_NORMAL_INT_STAT_EN_R_CARD_INSERTION_STAT_EN_Msk    (1UL << 6)
#define SDIO_NORMAL_INT_STAT_EN_R_BUF_RD_READY_STAT_EN_Pos      5
#define SDIO_NORMAL_INT_STAT_EN_R_BUF_RD_READY_STAT_EN_Msk      (1UL << 5)
#define SDIO_NORMAL_INT_STAT_EN_R_BUF_WR_READY_STAT_EN_Pos      4
#define SDIO_NORMAL_INT_STAT_EN_R_BUF_WR_READY_STAT_EN_Msk      (1UL << 4)
#define SDIO_NORMAL_INT_STAT_EN_R_DMA_INTERRUPT_STAT_EN_Pos     3
#define SDIO_NORMAL_INT_STAT_EN_R_DMA_INTERRUPT_STAT_EN_Msk     (1UL << 3)
#define SDIO_NORMAL_INT_STAT_EN_R_BGAP_EVENT_STAT_EN_Pos        2
#define SDIO_NORMAL_INT_STAT_EN_R_BGAP_EVENT_STAT_EN_Msk        (1UL << 2)
#define SDIO_NORMAL_INT_STAT_EN_R_XFER_COMPLETE_STAT_EN_Pos     1
#define SDIO_NORMAL_INT_STAT_EN_R_XFER_COMPLETE_STAT_EN_Msk     (1UL << 1)
#define SDIO_NORMAL_INT_STAT_EN_R_CMD_COMPLETE_STAT_EN_Pos      0
#define SDIO_NORMAL_INT_STAT_EN_R_CMD_COMPLETE_STAT_EN_Msk      (1UL << 0)

/* --- ERROR_INT_STAT_EN_R Register (16-bit) --- */
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN3_Pos      15
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN3_Msk      (1UL << 15)
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN2_Pos      14
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN2_Msk      (1UL << 14)
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN1_Pos      13
#define SDIO_ERROR_INT_STAT_EN_R_VENDOR_ERR_STAT_EN1_Msk      (1UL << 13)
#define SDIO_ERROR_INT_STAT_EN_R_BOOT_ACK_ERR_STAT_EN_Pos     12
#define SDIO_ERROR_INT_STAT_EN_R_BOOT_ACK_ERR_STAT_EN_Msk     (1UL << 12)
#define SDIO_ERROR_INT_STAT_EN_R_RESP_ERR_STAT_EN_Pos         11
#define SDIO_ERROR_INT_STAT_EN_R_RESP_ERR_STAT_EN_Msk         (1UL << 11)
#define SDIO_ERROR_INT_STAT_EN_R_TUNING_ERR_STAT_EN_Pos       10
#define SDIO_ERROR_INT_STAT_EN_R_TUNING_ERR_STAT_EN_Msk       (1UL << 10)
#define SDIO_ERROR_INT_STAT_EN_R_ADMA_ERR_STAT_EN_Pos         9
#define SDIO_ERROR_INT_STAT_EN_R_ADMA_ERR_STAT_EN_Msk         (1UL << 9)
#define SDIO_ERROR_INT_STAT_EN_R_AUTO_CMD_ERR_STAT_EN_Pos     8
#define SDIO_ERROR_INT_STAT_EN_R_AUTO_CMD_ERR_STAT_EN_Msk     (1UL << 8)
#define SDIO_ERROR_INT_STAT_EN_R_CUR_LMT_ERR_STAT_EN_Pos      7
#define SDIO_ERROR_INT_STAT_EN_R_CUR_LMT_ERR_STAT_EN_Msk      (1UL << 7)
#define SDIO_ERROR_INT_STAT_EN_R_DATA_END_BIT_ERR_STAT_EN_Pos 6
#define SDIO_ERROR_INT_STAT_EN_R_DATA_END_BIT_ERR_STAT_EN_Msk (1UL << 6)
#define SDIO_ERROR_INT_STAT_EN_R_DATA_CRC_ERR_STAT_EN_Pos     5
#define SDIO_ERROR_INT_STAT_EN_R_DATA_CRC_ERR_STAT_EN_Msk     (1UL << 5)
#define SDIO_ERROR_INT_STAT_EN_R_DATA_TOUT_ERR_STAT_EN_Pos    4
#define SDIO_ERROR_INT_STAT_EN_R_DATA_TOUT_ERR_STAT_EN_Msk    (1UL << 4)
#define SDIO_ERROR_INT_STAT_EN_R_CMD_IDX_ERR_STAT_EN_Pos      3
#define SDIO_ERROR_INT_STAT_EN_R_CMD_IDX_ERR_STAT_EN_Msk      (1UL << 3)
#define SDIO_ERROR_INT_STAT_EN_R_CMD_END_BIT_ERR_STAT_EN_Pos  2
#define SDIO_ERROR_INT_STAT_EN_R_CMD_END_BIT_ERR_STAT_EN_Msk  (1UL << 2)
#define SDIO_ERROR_INT_STAT_EN_R_CMD_CRC_ERR_STAT_EN_Pos      1
#define SDIO_ERROR_INT_STAT_EN_R_CMD_CRC_ERR_STAT_EN_Msk      (1UL << 1)
#define SDIO_ERROR_INT_STAT_EN_R_CMD_TOUT_ERR_STAT_EN_Pos     0
#define SDIO_ERROR_INT_STAT_EN_R_CMD_TOUT_ERR_STAT_EN_Msk     (1UL << 0)

/* --- NORMAL_INT_SIGNAL_EN_R Register (16-bit) --- */
#define SDIO_NORMAL_INT_SIGNAL_EN_R_RSVD_15_Pos                  15
#define SDIO_NORMAL_INT_SIGNAL_EN_R_RSVD_15_Msk                  (1UL << 15)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CQE_EVENT_SIGNAL_EN_Pos      14
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CQE_EVENT_SIGNAL_EN_Msk      (1UL << 14)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_FX_EVENT_SIGNAL_EN_Pos       13
#define SDIO_NORMAL_INT_SIGNAL_EN_R_FX_EVENT_SIGNAL_EN_Msk       (1UL << 13)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_RE_TUNE_EVENT_SIGNAL_EN_Pos  12
#define SDIO_NORMAL_INT_SIGNAL_EN_R_RE_TUNE_EVENT_SIGNAL_EN_Msk  (1UL << 12)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_C_SIGNAL_EN_Pos          11
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_C_SIGNAL_EN_Msk          (1UL << 11)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_B_SIGNAL_EN_Pos          10
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_B_SIGNAL_EN_Msk          (1UL << 10)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_A_SIGNAL_EN_Pos          9
#define SDIO_NORMAL_INT_SIGNAL_EN_R_INT_A_SIGNAL_EN_Msk          (1UL << 9)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_INTERRUPT_SIGNAL_EN_Pos 8
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_INTERRUPT_SIGNAL_EN_Msk (1UL << 8)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_REMOVAL_SIGNAL_EN_Pos   7
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_REMOVAL_SIGNAL_EN_Msk   (1UL << 7)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_INSERTION_SIGNAL_EN_Pos 6
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CARD_INSERTION_SIGNAL_EN_Msk (1UL << 6)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BUF_RD_READY_SIGNAL_EN_Pos   5
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BUF_RD_READY_SIGNAL_EN_Msk   (1UL << 5)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BUF_WR_READY_SIGNAL_EN_Pos   4
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BUF_WR_READY_SIGNAL_EN_Msk   (1UL << 4)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_DMA_INTERRUPT_SIGNAL_EN_Pos  3
#define SDIO_NORMAL_INT_SIGNAL_EN_R_DMA_INTERRUPT_SIGNAL_EN_Msk  (1UL << 3)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BGAP_EVENT_SIGNAL_EN_Pos     2
#define SDIO_NORMAL_INT_SIGNAL_EN_R_BGAP_EVENT_SIGNAL_EN_Msk     (1UL << 2)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_XFER_COMPLETE_SIGNAL_EN_Pos  1
#define SDIO_NORMAL_INT_SIGNAL_EN_R_XFER_COMPLETE_SIGNAL_EN_Msk  (1UL << 1)
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CMD_COMPLETE_SIGNAL_EN_Pos   0
#define SDIO_NORMAL_INT_SIGNAL_EN_R_CMD_COMPLETE_SIGNAL_EN_Msk   (1UL << 0)

/* --- ERROR_INT_SIGNAL_EN_R Register (16-bit) --- */
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN3_Pos      15
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN3_Msk      (1UL << 15)
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN2_Pos      14
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN2_Msk      (1UL << 14)
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN1_Pos      13
#define SDIO_ERROR_INT_SIGNAL_EN_R_VENDOR_ERR_SIGNAL_EN1_Msk      (1UL << 13)
#define SDIO_ERROR_INT_SIGNAL_EN_R_BOOT_ACK_ERR_SIGNAL_EN_Pos     12
#define SDIO_ERROR_INT_SIGNAL_EN_R_BOOT_ACK_ERR_SIGNAL_EN_Msk     (1UL << 12)
#define SDIO_ERROR_INT_SIGNAL_EN_R_RESP_ERR_SIGNAL_EN_Pos         11
#define SDIO_ERROR_INT_SIGNAL_EN_R_RESP_ERR_SIGNAL_EN_Msk         (1UL << 11)
#define SDIO_ERROR_INT_SIGNAL_EN_R_TUNING_ERR_SIGNAL_EN_Pos       10
#define SDIO_ERROR_INT_SIGNAL_EN_R_TUNING_ERR_SIGNAL_EN_Msk       (1UL << 10)
#define SDIO_ERROR_INT_SIGNAL_EN_R_ADMA_ERR_SIGNAL_EN_Pos         9
#define SDIO_ERROR_INT_SIGNAL_EN_R_ADMA_ERR_SIGNAL_EN_Msk         (1UL << 9)
#define SDIO_ERROR_INT_SIGNAL_EN_R_AUTO_CMD_ERR_SIGNAL_EN_Pos     8
#define SDIO_ERROR_INT_SIGNAL_EN_R_AUTO_CMD_ERR_SIGNAL_EN_Msk     (1UL << 8)
#define SDIO_ERROR_INT_SIGNAL_EN_R_CUR_LMT_ERR_SIGNAL_EN_Pos      7
#define SDIO_ERROR_INT_SIGNAL_EN_R_CUR_LMT_ERR_SIGNAL_EN_Msk      (1UL << 7)
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_END_BIT_ERR_SIGNAL_EN_Pos 6
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_END_BIT_ERR_SIGNAL_EN_Msk (1UL << 6)
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_CRC_ERR_SIGNAL_EN_Pos     5
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_CRC_ERR_SIGNAL_EN_Msk     (1UL << 5)
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_TOUT_ERR_SIGNAL_EN_Pos    4
#define SDIO_ERROR_INT_SIGNAL_EN_R_DATA_TOUT_ERR_SIGNAL_EN_Msk    (1UL << 4)
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_IDX_ERR_SIGNAL_EN_Pos      3
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_IDX_ERR_SIGNAL_EN_Msk      (1UL << 3)
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_END_BIT_ERR_SIGNAL_EN_Pos  2
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_END_BIT_ERR_SIGNAL_EN_Msk  (1UL << 2)
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_CRC_ERR_SIGNAL_EN_Pos      1
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_CRC_ERR_SIGNAL_EN_Msk      (1UL << 1)
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_TOUT_ERR_SIGNAL_EN_Pos     0
#define SDIO_ERROR_INT_SIGNAL_EN_R_CMD_TOUT_ERR_SIGNAL_EN_Msk     (1UL << 0)

/* --- AUTO_CMD_STAT_R Register (16-bit) --- */
#define SDIO_AUTO_CMD_STAT_R_RSVD_15_8_Pos                 8
#define SDIO_AUTO_CMD_STAT_R_RSVD_15_8_Msk                 (0xFFUL << 8)
#define SDIO_AUTO_CMD_STAT_R_CMD_NOT_ISSUED_AUTO_CMD12_Pos 7
#define SDIO_AUTO_CMD_STAT_R_CMD_NOT_ISSUED_AUTO_CMD12_Msk (1UL << 7)
#define SDIO_AUTO_CMD_STAT_R_RSVD_6_Pos                    6
#define SDIO_AUTO_CMD_STAT_R_RSVD_6_Msk                    (1UL << 6)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_RESP_ERR_Pos         5
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_RESP_ERR_Msk         (1UL << 5)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_IDX_ERR_Pos          4
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_IDX_ERR_Msk          (1UL << 4)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_EBIT_ERR_Pos         3
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_EBIT_ERR_Msk         (1UL << 3)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_CRC_ERR_Pos          2
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_CRC_ERR_Msk          (1UL << 2)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_TOUT_ERR_Pos         1
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD_TOUT_ERR_Msk         (1UL << 1)
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD12_NOT_EXEC_Pos       0
#define SDIO_AUTO_CMD_STAT_R_AUTO_CMD12_NOT_EXEC_Msk       (1UL << 0)

/* --- HOST_CTRL2_R Register (16-bit) --- */
#define SDIO_HOST_CTRL2_R_PRESET_VAL_ENABLE_Pos      15
#define SDIO_HOST_CTRL2_R_PRESET_VAL_ENABLE_Msk      (1UL << 15)
#define SDIO_HOST_CTRL2_R_ASYNC_INT_ENABLE_Pos       14
#define SDIO_HOST_CTRL2_R_ASYNC_INT_ENABLE_Msk       (1UL << 14)
#define SDIO_HOST_CTRL2_R_ADDRESSING_Pos             13
#define SDIO_HOST_CTRL2_R_ADDRESSING_Msk             (1UL << 13)
#define SDIO_HOST_CTRL2_R_HOST_VER4_ENABLE_Pos       12
#define SDIO_HOST_CTRL2_R_HOST_VER4_ENABLE_Msk       (1UL << 12)
#define SDIO_HOST_CTRL2_R_CMD23_ENABLE_Pos           11
#define SDIO_HOST_CTRL2_R_CMD23_ENABLE_Msk           (1UL << 11)
#define SDIO_HOST_CTRL2_R_ADMA2_LEN_MODE_Pos         10
#define SDIO_HOST_CTRL2_R_ADMA2_LEN_MODE_Msk         (1UL << 10)
#define SDIO_HOST_CTRL2_R_RSVD_9_Pos                 9
#define SDIO_HOST_CTRL2_R_RSVD_9_Msk                 (1UL << 9)
#define SDIO_HOST_CTRL2_R_UHS2_IF_ENABLE_Pos         8
#define SDIO_HOST_CTRL2_R_UHS2_IF_ENABLE_Msk         (1UL << 8)
#define SDIO_HOST_CTRL2_R_SAMPLE_CLK_SEL_Pos         7
#define SDIO_HOST_CTRL2_R_SAMPLE_CLK_SEL_Msk         (1UL << 7)
#define SDIO_HOST_CTRL2_R_EXEC_TUNING_Pos            6
#define SDIO_HOST_CTRL2_R_EXEC_TUNING_Msk            (1UL << 6)
#define SDIO_HOST_CTRL2_R_DRV_STRENGTH_SEL_Pos       4
#define SDIO_HOST_CTRL2_R_DRV_STRENGTH_SEL_Msk       (0x3UL << 4)
#define SDIO_HOST_CTRL2_R_SIGNALING_EN_Pos           3
#define SDIO_HOST_CTRL2_R_SIGNALING_EN_Msk           (1UL << 3)
#define SDIO_HOST_CTRL2_R_UHS_MODE_SEL_Pos           0
#define SDIO_HOST_CTRL2_R_UHS_MODE_SEL_Msk           (0x7UL << 0)

/* --- CAPABILITIES1_R Register (32-bit) --- */
#define SDIO_CAPABILITIES1_R_TOUT_CLK_FREQ_Pos        0
#define SDIO_CAPABILITIES1_R_TOUT_CLK_FREQ_Msk        (0x3FUL << 0)
#define SDIO_CAPABILITIES1_R_RSVD_6_Pos               6
#define SDIO_CAPABILITIES1_R_RSVD_6_Msk               (1UL << 6)
#define SDIO_CAPABILITIES1_R_TOUT_CLK_UNIT_Pos        7
#define SDIO_CAPABILITIES1_R_TOUT_CLK_UNIT_Msk        (1UL << 7)
#define SDIO_CAPABILITIES1_R_BASE_CLK_FREQ_Pos        8
#define SDIO_CAPABILITIES1_R_BASE_CLK_FREQ_Msk        (0xFFUL << 8)
#define SDIO_CAPABILITIES1_R_MAX_BLK_LEN_Pos          16
#define SDIO_CAPABILITIES1_R_MAX_BLK_LEN_Msk          (0x3UL << 16)
#define SDIO_CAPABILITIES1_R_Embedded_8_BIT_Pos       18
#define SDIO_CAPABILITIES1_R_Embedded_8_BIT_Msk       (1UL << 18)
#define SDIO_CAPABILITIES1_R_ADMA2_SUPPORT_Pos        19
#define SDIO_CAPABILITIES1_R_ADMA2_SUPPORT_Msk        (1UL << 19)
#define SDIO_CAPABILITIES1_R_RSVD_20_Pos              20
#define SDIO_CAPABILITIES1_R_RSVD_20_Msk              (1UL << 20)
#define SDIO_CAPABILITIES1_R_HIGH_SPEED_SUPPORT_Pos   21
#define SDIO_CAPABILITIES1_R_HIGH_SPEED_SUPPORT_Msk   (1UL << 21)
#define SDIO_CAPABILITIES1_R_SDMA_SUPPORT_Pos         22
#define SDIO_CAPABILITIES1_R_SDMA_SUPPORT_Msk         (1UL << 22)
#define SDIO_CAPABILITIES1_R_SUS_RES_SUPPORT_Pos      23
#define SDIO_CAPABILITIES1_R_SUS_RES_SUPPORT_Msk      (1UL << 23)
#define SDIO_CAPABILITIES1_R_VOLT_33_Pos              24
#define SDIO_CAPABILITIES1_R_VOLT_33_Msk              (1UL << 24)
#define SDIO_CAPABILITIES1_R_VOLT_30_Pos              25
#define SDIO_CAPABILITIES1_R_VOLT_30_Msk              (1UL << 25)
#define SDIO_CAPABILITIES1_R_VOLT_18_Pos              26
#define SDIO_CAPABILITIES1_R_VOLT_18_Msk              (1UL << 26)
#define SDIO_CAPABILITIES1_R_SYS_ADDR_64_V4_Pos       27
#define SDIO_CAPABILITIES1_R_SYS_ADDR_64_V4_Msk       (1UL << 27)
#define SDIO_CAPABILITIES1_R_SYS_ADDR_64_V3_Pos       28
#define SDIO_CAPABILITIES1_R_SYS_ADDR_64_V3_Msk       (1UL << 28)
#define SDIO_CAPABILITIES1_R_ASYNC_INT_SUPPORT_Pos    29
#define SDIO_CAPABILITIES1_R_ASYNC_INT_SUPPORT_Msk    (1UL << 29)
#define SDIO_CAPABILITIES1_R_SLOT_TYPE_R_Pos          30
#define SDIO_CAPABILITIES1_R_SLOT_TYPE_R_Msk          (0x3UL << 30)

/* --- CAPABILITIES2_R Register (32-bit) --- */
#define SDIO_CAPABILITIES2_R_SDR50_SUPPORT_Pos       0
#define SDIO_CAPABILITIES2_R_SDR50_SUPPORT_Msk       (1UL << 0)
#define SDIO_CAPABILITIES2_R_SDR104_SUPPORT_Pos      1
#define SDIO_CAPABILITIES2_R_SDR104_SUPPORT_Msk      (1UL << 1)
#define SDIO_CAPABILITIES2_R_UHS2_SUPPORT_Pos        3
#define SDIO_CAPABILITIES2_R_UHS2_SUPPORT_Msk        (1UL << 3)
#define SDIO_CAPABILITIES2_R_DRV_TYPEA_Pos           4
#define SDIO_CAPABILITIES2_R_DRV_TYPEA_Msk           (1UL << 4)
#define SDIO_CAPABILITIES2_R_DRV_TYPEC_Pos           5
#define SDIO_CAPABILITIES2_R_DRV_TYPEC_Msk           (1UL << 5)
#define SDIO_CAPABILITIES2_R_DRV_TYPED_Pos           6
#define SDIO_CAPABILITIES2_R_DRV_TYPED_Msk           (1UL << 6)
#define SDIO_CAPABILITIES2_R_RSVD_39_Pos             7
#define SDIO_CAPABILITIES2_R_RSVD_39_Msk             (1UL << 7)
#define SDIO_CAPABILITIES2_R_RETUNE_CNT_Pos          8
#define SDIO_CAPABILITIES2_R_RETUNE_CNT_Msk          (0xFUL << 8)
#define SDIO_CAPABILITIES2_R_RSVD_44_Pos             12
#define SDIO_CAPABILITIES2_R_RSVD_44_Msk             (1UL << 12)
#define SDIO_CAPABILITIES2_R_USE_TUNING_SDR50_Pos    13
#define SDIO_CAPABILITIES2_R_USE_TUNING_SDR50_Msk    (1UL << 13)
#define SDIO_CAPABILITIES2_R_RE_TUNING_MODES_Pos     14
#define SDIO_CAPABILITIES2_R_RE_TUNING_MODES_Msk     (0x3UL << 14)
#define SDIO_CAPABILITIES2_R_CLK_MUL_Pos             16
#define SDIO_CAPABILITIES2_R_CLK_MUL_Msk             (0xFFUL << 16)
#define SDIO_CAPABILITIES2_R_RSVD_56_58_Pos          24
#define SDIO_CAPABILITIES2_R_RSVD_56_58_Msk          (0x7UL << 24)
#define SDIO_CAPABILITIES2_R_ADMA3_SUPPORT_Pos       27
#define SDIO_CAPABILITIES2_R_ADMA3_SUPPORT_Msk       (1UL << 27)
#define SDIO_CAPABILITIES2_R_VDD2_18V_SUPPORT_Pos    28
#define SDIO_CAPABILITIES2_R_VDD2_18V_SUPPORT_Msk    (1UL << 28)
#define SDIO_CAPABILITIES2_R_RSVD_61_Pos             29
#define SDIO_CAPABILITIES2_R_RSVD_61_Msk             (1UL << 29)
#define SDIO_CAPABILITIES2_R_RSVD_62_63_Pos          30
#define SDIO_CAPABILITIES2_R_RSVD_62_63_Msk          (3UL << 30)

/* --- CURR_CAPABILITIES1_R Register (32-bit) --- */
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_33V_Pos   0
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_33V_Msk   (0xFFUL << 0)
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_30V_Pos   8
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_30V_Msk   (0xFFUL << 8)
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_18V_Pos   16
#define SDIO_CURR_CAPABILITIES1_R_MAX_CUR_18V_Msk   (0xFFUL << 16)
#define SDIO_CURR_CAPABILITIES1_R_RSVD_31_24_Pos    24
#define SDIO_CURR_CAPABILITIES1_R_RSVD_31_24_Msk    (0xFFUL << 24)

/* --- CURR_CAPABILITIES2_R Register (32-bit) --- */
#define SDIO_CURR_CAPABILITIES2_R_MAX_CUR_VDD2_18V_Pos  0
#define SDIO_CURR_CAPABILITIES2_R_MAX_CUR_VDD2_18V_Msk  (0xFFUL << 0)
#define SDIO_CURR_CAPABILITIES2_R_RSVD_63_40_Pos        8
#define SDIO_CURR_CAPABILITIES2_R_RSVD_63_40_Msk        (0xFFFFFFUL << 8)

/* --- FORCE_AUTO_CMD_STAT_R Register (16-bit) --- */
#define SDIO_FORCE_AUTO_CMD_STAT_R_RSVD_15_8_Pos                       8
#define SDIO_FORCE_AUTO_CMD_STAT_R_RSVD_15_8_Msk                       (0xFFUL << 8)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_CMD_NOT_ISSUED_AUTO_CMD12_Pos 7
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_CMD_NOT_ISSUED_AUTO_CMD12_Msk (1UL << 7)
#define SDIO_FORCE_AUTO_CMD_STAT_R_RSVD_6_Pos                          6
#define SDIO_FORCE_AUTO_CMD_STAT_R_RSVD_6_Msk                          (1UL << 6)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_RESP_ERR_Pos         5
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_RESP_ERR_Msk         (1UL << 5)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_IDX_ERR_Pos          4
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_IDX_ERR_Msk          (1UL << 4)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_EBIT_ERR_Pos         3
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_EBIT_ERR_Msk         (1UL << 3)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_CRC_ERR_Pos          2
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_CRC_ERR_Msk          (1UL << 2)
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_TOUT_ERR_Pos         1
#define SDIO_FORCE_AUTO_CMD_STAT_R_FORCE_AUTO_CMD_TOUT_ERR_Msk         (1UL << 1)

/* --- FORCE_ERROR_INT_STAT_R Register (16-bit) --- */
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR1_Pos      15
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR1_Msk      (1UL << 15)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR2_Pos      14
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR2_Msk      (1UL << 14)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR3_Pos      13
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_VENDOR_ERR3_Msk      (1UL << 13)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_BOOT_ACK_ERR_Pos     12
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_BOOT_ACK_ERR_Msk     (1UL << 12)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_RESP_ERR_Pos         11
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_RESP_ERR_Msk         (1UL << 11)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_TUNING_ERR_Pos       10
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_TUNING_ERR_Msk       (1UL << 10)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_ADMA_ERR_Pos         9
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_ADMA_ERR_Msk         (1UL << 9)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_AUTO_CMD_ERR_Pos     8
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_AUTO_CMD_ERR_Msk     (1UL << 8)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CUR_LMT_ERR_Pos      7
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CUR_LMT_ERR_Msk      (1UL << 7)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_END_BIT_ERR_Pos 6
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_END_BIT_ERR_Msk (1UL << 6)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_CRC_ERR_Pos     5
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_CRC_ERR_Msk     (1UL << 5)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_TOUT_ERR_Pos    4
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_DATA_TOUT_ERR_Msk    (1UL << 4)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_IDX_ERR_Pos      3
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_IDX_ERR_Msk      (1UL << 3)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_END_BIT_ERR_Pos  2
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_END_BIT_ERR_Msk  (1UL << 2)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_CRC_ERR_Pos      1
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_CRC_ERR_Msk      (1UL << 1)
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_TOUT_ERR_Pos     0
#define SDIO_FORCE_ERROR_INT_STAT_R_FORCE_CMD_TOUT_ERR_Msk     (1UL << 0)

/* --- ADMA_ERR_STAT_R Register (8-bit) --- */
#define SDIO_ADMA_ERR_STAT_R_ADMA_ERR_STATES_Pos   0
#define SDIO_ADMA_ERR_STAT_R_ADMA_ERR_STATES_Msk   (0x3UL << 0)
#define SDIO_ADMA_ERR_STAT_R_ADMA_LEN_ERR_Pos      2
#define SDIO_ADMA_ERR_STAT_R_ADMA_LEN_ERR_Msk      (1UL << 2)
#define SDIO_ADMA_ERR_STAT_R_RSVD_7_3_Pos          3
#define SDIO_ADMA_ERR_STAT_R_RSVD_7_3_Msk          (0x1FUL << 3)

/* --- ADMA_SA_LOW_R Register (32-bit) --- */
#define SDIO_ADMA_SA_LOW_R_ADMA_SA_LOW_Pos         0
#define SDIO_ADMA_SA_LOW_R_ADMA_SA_LOW_Msk         (0xFFFFFFFFUL << 0)

/* --- PRESET_INIT_R Register (16-bit) --- */
#define SDIO_PRESET_INIT_R_FREQ_SEL_VAL_Pos        0
#define SDIO_PRESET_INIT_R_FREQ_SEL_VAL_Msk        (0x3FFUL << 0)
#define SDIO_PRESET_INIT_R_CLK_GEN_SEL_VAL_Pos     10
#define SDIO_PRESET_INIT_R_CLK_GEN_SEL_VAL_Msk     (0x3FUL << 10)

/* --- PRESET_DS_R Register (16-bit) --- */
#define SDIO_PRESET_DS_R_FREQ_SEL_VAL_Pos          0
#define SDIO_PRESET_DS_R_FREQ_SEL_VAL_Msk          (0x3FFUL << 0)
#define SDIO_PRESET_DS_R_CLK_GEN_SEL_VAL_Pos       10
#define SDIO_PRESET_DS_R_CLK_GEN_SEL_VAL_Msk       (0x3FUL << 10)

/* --- PRESET_HS_R Register (16-bit) --- */
#define SDIO_PRESET_HS_R_FREQ_SEL_VAL_Pos          0
#define SDIO_PRESET_HS_R_FREQ_SEL_VAL_Msk          (0x3FFUL << 0)
#define SDIO_PRESET_HS_R_CLK_GEN_SEL_VAL_Pos       10
#define SDIO_PRESET_HS_R_CLK_GEN_SEL_VAL_Msk       (0x3FUL << 10)

/* --- PRESET_SDR12_R Register (16-bit) --- */
#define SDIO_PRESET_SDR12_R_FREQ_SEL_VAL_Pos       0
#define SDIO_PRESET_SDR12_R_FREQ_SEL_VAL_Msk       (0x3FFUL << 0)
#define SDIO_PRESET_SDR12_R_CLK_GEN_SEL_VAL_Pos    10
#define SDIO_PRESET_SDR12_R_CLK_GEN_SEL_VAL_Msk    (0x3FUL << 10)

/* --- PRESET_SDR25_R Register (16-bit) --- */
#define SDIO_PRESET_SDR25_R_FREQ_SEL_VAL_Pos       0
#define SDIO_PRESET_SDR25_R_FREQ_SEL_VAL_Msk       (0x3FFUL << 0)
#define SDIO_PRESET_SDR25_R_CLK_GEN_SEL_VAL_Pos    10
#define SDIO_PRESET_SDR25_R_CLK_GEN_SEL_VAL_Msk    (0x3FUL << 10)

/* --- PRESET_SDR50_R Register (16-bit) --- */
#define SDIO_PRESET_SDR50_R_FREQ_SEL_VAL_Pos       0
#define SDIO_PRESET_SDR50_R_FREQ_SEL_VAL_Msk       (0x3FFUL << 0)
#define SDIO_PRESET_SDR50_R_CLK_GEN_SEL_VAL_Pos    10
#define SDIO_PRESET_SDR50_R_CLK_GEN_SEL_VAL_Msk    (0x3FUL << 10)

/* --- PRESET_SDR104_R Register (16-bit) --- */
#define SDIO_PRESET_SDR104_R_FREQ_SEL_VAL_Pos      0
#define SDIO_PRESET_SDR104_R_FREQ_SEL_VAL_Msk      (0x3FFUL << 0)
#define SDIO_PRESET_SDR104_R_CLK_GEN_SEL_VAL_Pos   10
#define SDIO_PRESET_SDR104_R_CLK_GEN_SEL_VAL_Msk   (0x3FUL << 10)


/* --- PRESET_UHS2_R Register (16-bit) --- */
#define SDIO_PRESET_UHS2_R_FREQ_SEL_VAL_Pos        0
#define SDIO_PRESET_UHS2_R_FREQ_SEL_VAL_Msk        (0x3FFUL << 0)
#define SDIO_PRESET_UHS2_R_CLK_GEN_SEL_VAL_Pos     10
#define SDIO_PRESET_UHS2_R_CLK_GEN_SEL_VAL_Msk     (0x3FUL << 10)

#endif /* _SDIO_REGISTER_H_ */
