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

/*
 * \file    sdmmc.h
 *
 * \brief   This file contains API definitions, constants, and function declarations
 *          for SD/MMC card operations including forward declarations and delay functions
 *
 */

 #ifndef __SDMMC_H__
 #define __SDMMC_H__

 #ifdef __cplusplus
 extern "C" {
 #endif

 #include "stdint.h"
 #include "syna_device.h"
 #include "clk.h"
 #if CONFIG_ROM_RAM_IFC_ENABLED
 #include "rom_ram_linkage.h"
 #endif

 /* -------------------------------------------------------------------------- */
 /* Forward declarations needed by macros                                       */
 /* -------------------------------------------------------------------------- */

 /* -------------------------------------------------------------------------- */
 /* Macros                                                                      */
 /* -------------------------------------------------------------------------- */


 #define BFM_HOST_Bus_Write32(offset, val) \
     ((*(volatile unsigned int *)(offset)) = (val))
 #define BFM_HOST_Bus_Read32(offset, holder) \
     ((*(volatile unsigned int *)(holder)) = (*(volatile unsigned int *)(offset)))
 #define BFM_HOST_Bus_Write16(offset, val) \
     ((*(volatile unsigned short *)(offset)) = (val))
 #define BFM_HOST_Bus_Read16(offset, holder) \
     ((*(volatile unsigned short *)(holder)) = (*(volatile unsigned short *)(offset)))
 #define BFM_HOST_Bus_Write8(offset, val) \
     ((*(volatile unsigned char *)(offset)) = (val))
 #define BFM_HOST_Bus_Read8(offset, holder) \
     ((*(volatile unsigned char *)(holder)) = (*(volatile unsigned char *)(offset)))

 #define delay_1us(us) delay_us(us)
 #define delay_1ms(ms) delay_us((ms) * 1000)

 #define sd_delay(n)   delay_1us(40 * (n))
 #define emmc_delay(n) delay_1us(400 * (n))

 #define sd_reg_check(offset)                                                   \
     do {                                                                       \
         volatile unsigned int val;                                             \
         BFM_HOST_Bus_Read32((offset), &val);                                   \
         LOG_INFO(LOG_MOD_GENERIC, "0x%08x: 0x%08x\n", (offset), val);          \
     } while (0)

 #define TRUE     1
 #define FALSE    0
 #define DISABLE  0
 #define ENABLE   1

 /* DMA or PIO mode */
 #define SDIO_DMA 1
 #define __SDIO_INT_MODE__

 #define GET_P_UINT(P) ((unsigned int *)(P))

 /* next-aligned address (not “stay if already aligned”) */
 #define DMA_BDRY_ALIGN(addr, bdry) (((addr) + (bdry)) & ~((bdry) - 1))
 #define ALIGN(n, align) (((n) + ((align) - 1)) & ~((align) - 1))

 #define sd_reg_set(offset, v123) do { BFM_HOST_Bus_Write32((offset), (v123)); } while (0)
 #define sd_reg_get(offset, v123) do { BFM_HOST_Bus_Read32((offset), &(v123)); } while (0)

 /* PHY PAD GENERAL modes */
 #define PAD_SP_8 0x8
 #define PAD_SP_9 0x9
 #define PAD_SN_8 0x8
 #define PAD_SN_9 0x9

 /* PHY RX SEL modes */
 #define RXSELOFF       0x0
 #define SCHMITT1P8     0x1
 #define SCHMITT3P3     0x2
 #define SCHMITT1P2     0x3
 #define COMPARATOR1P8  0x4
 #define COMPARATOR1P2  0x5
 #define COMPARATOR1P82 0x6
 #define INTERNALLPBK   0x7

 /* PHY WEAKPULL_EN modes */
 #define WPE_DISABLE  0x0
 #define WPE_PULLUP   0x1
 #define WPE_PULLDOWN 0x2

 /* PHY TXSLEW_CTRL_P modes */
 #define TX_SLEW_P_0 0x0
 #define TX_SLEW_P_2 0x2
 #define TX_SLEW_P_3 0x3

 /* PHY TXSLEW_CTRL_N modes */
 #define TX_SLEW_N_2 0x2
 #define TX_SLEW_N_3 0x3

 #define SDIO_64K_BOUNDARY      0x10000
 #define SDIO_CARD_PRESENT_BIT  0x40000
 #define SDIO_CARD_WR_PROTECT_BIT 0x80000
 #define SDIO_128MB_BOUNDARY    0x8000000

 /* Globals */
 #define ENABLE_PARTITION_SUPPORT 0

 #define OSCR_OFFSET 0x10
 #define BOOL int
 #define OCR_ARG 0x80FF8000
 #define SD_OCR_ARG 0x40FF8000
 #define OCR_ACCESS_MODE_MASK 0x60000000

 #define RESPONSE_LENGTH 8
 #define R2_BYTE_LENGTH 16
 #define MMC_BUSY_BIT 0x80000000
 #define SD_NO_CMD1 0x300
 #define LOW_ARG 0x0000ffff
 #define NO_FLAGS 0
 #define BLK_CNT 1
 #define BLK_LEN 512
 #define SDVHS_2_7_TO_3_6 0x1
 #define SDVHS_LOW_VOLT 0x2
 #define SDVHSARGSHIFT 8
 #define SDVHSCHECKPATTERN 0x33
 #define HARD512BLOCKLENGTH 512
 #define HARD64BLOCKLENGTH 64
 #define PARTITIONMASK 0xF
 #define MMC_SD_BOOT_PARTITION  1
 #define MMC_SD_BOOT_PARTITION2 2
 #define MMC_SD_USER_PARTITION  0
 #define SCRSD1BITMODE 0x1
 #define SCRSD4BITMODE 0x5
 #define SD_CMD6_4BITMODE 2
 #define R1_LOCKEDCARDMASK 0xFDFFFFFF
 #define R1_NOMASK 0xFFFFFFFF
 #define URGENT_BKOPS 0x00000040

 /* register macros */
 #define ADMA_ID_LOW_R 0x78

 /* Bit Position Macros */
 #define XLLP_BIT_0  (1u << 0)
 #define XLLP_BIT_1  (1u << 1)
 #define XLLP_BIT_2  (1u << 2)
 #define XLLP_BIT_3  (1u << 3)
 #define XLLP_BIT_4  (1u << 4)
 #define XLLP_BIT_5  (1u << 5)
 #define XLLP_BIT_6  (1u << 6)
 #define XLLP_BIT_7  (1u << 7)
 #define XLLP_BIT_8  (1u << 8)
 #define XLLP_BIT_9  (1u << 9)
 #define XLLP_BIT_10 (1u << 10)
 #define XLLP_BIT_11 (1u << 11)
 #define XLLP_BIT_12 (1u << 12)
 #define XLLP_BIT_13 (1u << 13)
 #define XLLP_BIT_14 (1u << 14)
 #define XLLP_BIT_15 (1u << 15)
 #define XLLP_BIT_16 (1u << 16)
 #define XLLP_BIT_17 (1u << 17)
 #define XLLP_BIT_18 (1u << 18)
 #define XLLP_BIT_19 (1u << 19)
 #define XLLP_BIT_20 (1u << 20)
 #define XLLP_BIT_21 (1u << 21)
 #define XLLP_BIT_22 (1u << 22)
 #define XLLP_BIT_23 (1u << 23)
 #define XLLP_BIT_24 (1u << 24)
 #define XLLP_BIT_25 (1u << 25)
 #define XLLP_BIT_26 (1u << 26)
 #define XLLP_BIT_27 (1u << 27)
 #define XLLP_BIT_28 (1u << 28)
 #define XLLP_BIT_29 (1u << 29)
 #define XLLP_BIT_30 (1u << 30)
 #define XLLP_BIT_31 (1u << 31)

 /*  SD_ERROR_INT_STATUS 0x0032 Error Interrupt Status Register */
 #define SD_ERROR_INT_STATUS_BOOT_ACK_ERR       XLLP_BIT_12
 #define SD_ERROR_INT_STATUS_RESP_ERR           XLLP_BIT_11
 #define SD_ERROR_INT_STATUS_TUNING_ERR         XLLP_BIT_10
 #define SD_ERROR_INT_STATUS_ADMA_ERR           XLLP_BIT_9
 #define SD_ERROR_INT_STATUS_AUTO_CMD12_ERR     XLLP_BIT_8
 #define SD_ERROR_INT_STATUS_CUR_LIMIT_ERR      XLLP_BIT_7
 #define SD_ERROR_INT_STATUS_RD_DATA_END_BIT_ERR XLLP_BIT_6
 #define SD_ERROR_INT_STATUS_RD_DATA_CRC_ERR    XLLP_BIT_5
 #define SD_ERROR_INT_STATUS_DATA_TIMEOUT_ERR   XLLP_BIT_4
 #define SD_ERROR_INT_STATUS_CMD_INDEX_ERR      XLLP_BIT_3
 #define SD_ERROR_INT_STATUS_CMD_END_BIT_ERR    XLLP_BIT_2
 #define SD_ERROR_INT_STATUS_CMD_CRC_ERR        XLLP_BIT_1
 #define SD_ERROR_INT_STATUS_CMD_TIMEOUT_ERR    XLLP_BIT_0

 #define NO_ARGUMENT 0xffffffff

 /* CMD TYPE [7:6] */
 #define MM4_CMD_TYPE_NORMAL  0
 #define MM4_CMD_TYPE_SUSPEND 1
 #define MM4_CMD_TYPE_RESUME  2
 #define MM4_CMD_TYPE_ABORT   3
 /* DATA Present [5] */
 #define MM4_CMD_DATA   1
 #define MM4_CMD_NODATA 0
 /* RESPONSE TYPE [1:0] */
 #define MM4_NO_RES            0
 #define MM4_136_RES           1
 #define MM4_48_RES            2
 #define MM4_48_RES_WITH_BUSY  3

 /* Transfer_Mode_R and response-check helpers */
 #define MM4_RESP_CHK_INT_DIS 0
 #define MM4_RESP_CHK_INT_EN  1
 #define MM4_RESP_CHK_DIS     0
 #define MM4_RESP_CHK_EN      1
 #define MM4_RESP_CHK_R1      0
 #define MM4_RESP_CHK_R5      1
 #define MM4_MULTI_BLOCK_TRAN 1
 #define MM4_SINGLE_BLOCK_TRAN 0
 #define MM4_HOST_TO_CARD_DATA 0
 #define MM4_CARD_TO_HOST_DATA 1
 #define MM4_AUTO_CMD_DIS     0
 #define MM4_AUTO_CMD_12      1
 #define MM4_AUTO_CMD_23      2
 #define MM4_AUTO_CMD_AUTO    3

 #define ACMD12_EN  1
 #define ACMD12_DIS 0

 /* response type encoding for APIs (bits 15:8) */
 #define MM4_RT_MASK   0x7f00
 #define MM4_RT_NONE   0x0100
 #define MM4_RT_R1     0x0200
 #define MM4_RT_R2     0x0400
 #define MM4_RT_R3     0x0500
 #define MM4_RT_R4     0x0600
 #define MM4_RT_R5     0x0700
 #define MM4_RT_R6     0x0900
 #define MM4_RT_R7     0x0a00 /* sd card interface condition */
 #define MM4_RT_BUSYMASK 0x8000
 #define MM4_RT_BUSY     0x8000

 #define MM4_512_HOST_DMA_BDRY 0x7
 #define MM4_HOST_DMA_BDRY_SIZE 8

 #define MM4_VLTGSEL_1_8 0x5
 #define MM4_VLTGSEL_3_0 0x6
 #define MM4_VLTGSEL_3_3 0x7

 #define MM4CLKEN_EN_CLOCK 1
 #define MM4CLOCK200KHZRATE 0x1FF
 #define MM4CLOCK50MHZRATE  2
 #define MM4CLOCK25MHZRATE  4
 #define MM4CLOCK13MHZRATE  8
 #define MM4CLOCK6MHZRATE   16
 #define MM4CLOCK187KHZRATE 0x80
 #define MM4CLOCK48MHZRATE  0x0
 #define CLOCK_27_MULT      0xE

 #define SDCLK_SEL_DIV_1024 0x200
 #define SDCLK_SEL_DIV_512  0x100
 #define SDCLK_SEL_DIV_256  0x80
 #define SDCLK_SEL_DIV_128  0x40
 #define SDCLK_SEL_DIV_64   0x20
 #define SDCLK_SEL_DIV_32   0x10
 #define SDCLK_SEL_DIV_16   0x08
 #define SDCLK_SEL_DIV_8    0x04
 #define SDCLK_SEL_DIV_2    0x01
 #define SDCLK_SEL_DIV_1    0x00

 #define SDBUS_4BIT 0x01

 #define CLEAR_INTS_MASK 0xFFFF7EFF
 #define DISABLE_INTS 0
 #define ENABLE_INTS  1

 #define SD_OCR_VOLTAGE_3_3_TO_3_6 0xE00000
 #define SD_OCR_VOLTAGE_1_8_TO_3_3 0x1F8000
 #define SD_OCR_VOLTAGE_1_8        0x80
 #define MMC_OCR_VOLTAGE_ALL       0xFF8000
 #define MM4FIFOWORDSIZE           0x80

 /* SDIO OCR voltages */
 #define SDIO_OCR_VOLTAGE_2_0_TO_2_1 0x000100
 #define SDIO_OCR_VOLTAGE_2_1_TO_2_2 0x000200
 #define SDIO_OCR_VOLTAGE_2_2_TO_2_3 0x000400
 #define SDIO_OCR_VOLTAGE_2_3_TO_2_4 0x000800
 #define SDIO_OCR_VOLTAGE_2_4_TO_2_5 0x001000
 #define SDIO_OCR_VOLTAGE_2_5_TO_2_6 0x002000
 #define SDIO_OCR_VOLTAGE_2_6_TO_2_7 0x004000
 #define SDIO_OCR_VOLTAGE_2_7_TO_2_8 0x008000
 #define SDIO_OCR_VOLTAGE_2_8_TO_2_9 0x010000
 #define SDIO_OCR_VOLTAGE_2_9_TO_3_0 0x020000
 #define SDIO_OCR_VOLTAGE_3_0_TO_3_1 0x040000
 #define SDIO_OCR_VOLTAGE_3_1_TO_3_2 0x080000
 #define SDIO_OCR_VOLTAGE_3_2_TO_3_3 0x100000
 #define SDIO_OCR_VOLTAGE_3_3_TO_3_4 0x200000
 #define SDIO_OCR_VOLTAGE_3_4_TO_3_5 0x400000
 #define SDIO_OCR_VOLTAGE_3_5_TO_3_6 0x800000
 #define SDIO_OCR_ALL_VOLTAGES      0xFFFFFF

 /* DMA mode */
 #define SD_DMA_MODE_DISABLE   0
 #define SD_DMA_MODE_SDMA      1
 #define SD_DMA_MODE_SDMA_VER4 0x11
 #define SD_DMA_MODE_ADMA2     2
 #define SD_DMA_MODE_ADMA3     3
 #define SD_DMA_MODE_ADMA3_MULTI 4

 /* Partition mgmt / cmd6 helpers */
 #define PARTITION_MANAGEMENT_CMD_SET 0xFFFF2F
 #define DEFAULT_CMD_SET              0xFFFFFF
 #define CHECK_FUNCTION_MODE          0
 #define SWITCH_FUNCTION_MODE         1
 #define PARTITION_MANAGEMENT_FUNCTION 2
 #define MMC_ALTERNATE_BOOT_ARGUMENT  0xFFFFFFFA
 #define MMC_CMD0_PRE_IDLE_ARGUMENT   0xF0F0F0F0
 #define MMC_CMD0_IDLE_ARGUMENT       0x00000000

 #define SD_SPEC_MASK   0x0F000000
 #define SD_SPEC_OFFSET 24

 /* -------------------------------------------------------------------------- */
 /* Enums                                                                       */
 /* -------------------------------------------------------------------------- */
 typedef enum {
     MMCNOTENABLED = 0,
     MMCLEGACYCONTROLLER1 = 1,
     MMCLEGACYCONTROLLER2 = 2,
     MM4CONTROLLER0 = 3,
     MM4CONTROLLER1 = 4,
     MM4CONTROLLER2 = 5,
 } controller_type;

 enum { XLLP_MMC = 0, XLLP_SD = 1, XLLP_eSD = 2 };

 /* Command index enums (macro-generated) */
 #define MMC_CMD_LIST() \
     MMC(CMD0) = 0x0, MMC(CMD1) = 0x1, MMC(CMD2) = 0x2, MMC(CMD3) = 0x3, \
     MMC(CMD4) = 0x4, MMC(CMD5) = 0x5, MMC(CMD6) = 0x6, MMC(CMD7) = 0x7, \
     MMC(CMD8) = 0x8, MMC(CMD9) = 0x9, MMC(CMD10) = 0xa, MMC(CMD11) = 0xb, \
     MMC(CMD12) = 0xc, MMC(CMD13) = 0xd, MMC(CMD15) = 0xf, MMC(CMD16) = 0x10, \
     MMC(CMD17) = 0x11, MMC(CMD18) = 0x12, MMC(CMD19) = 0x13, \
     MMC(CMD20) = 0x14, MMC(CMD21) = 0x15, MMC(CMD23) = 0x17, \
     MMC(CMD24) = 0x18, MMC(CMD25) = 0x19, MMC(CMD26) = 0x1a, \
     MMC(CMD27) = 0x1b, MMC(CMD28) = 0x1c, MMC(CMD29) = 0x1d, \
     MMC(CMD30) = 0x1e, MMC(CMD32) = 0x20, MMC(CMD33) = 0x21, \
     MMC(CMD34) = 0x22, MMC(CMD35) = 0x23, MMC(CMD36) = 0x24, \
     MMC(CMD37) = 0x25, MMC(CMD38) = 0x26, MMC(CMD39) = 0x27, \
     MMC(CMD40) = 0x28, MMC(CMD42) = 0x20, MMC(CMD43) = 0x29, \
     MMC(CMD52) = 0x34, MMC(CMD53) = 0x35, MMC(CMD55) = 0x37, \
     MMC(CMD56) = 0x38, MMC(CMD57) = 0x39, MMC(CMD58) = 0x3a, MMC(CMD59) = 0x3b

 #define MMC_ACMD_LIST() \
     MMC(CMD6) = 0x6, MMC(CMD13) = 0xd, MMC(CMD41) = 0x29, MMC(CMD51) = 0x33

 #undef  MMC
 #define MMC(a) SD_##a
 typedef enum { MMC_CMD_LIST(), MMC(CMD_MAX) } sd_cmd_index;

 #undef  MMC
 #define MMC(a) SD_A##a
 typedef enum { MMC_ACMD_LIST(), MMC(ACMD_MAX) } sd_acmd_index;

 #undef  MMC
 #define MMC(a) EMMC_##a
 typedef enum { MMC_CMD_LIST(), MMC(CMD_MAX) } emmc_cmd_index;

 #undef  MMC
 #define MMC(a) EMMC_A##a
 typedef enum { MMC_ACMD_LIST(), MMC(ACMD_MAX) } emmc_acmd_index;

 /* R1 response error-code bits */
 typedef enum {
     R1_SWITCH_ERROR           = XLLP_BIT_0,
     R1_ERASE_RESET_ERROR      = XLLP_BIT_13,
     R1_CIDCSD_OVERWRITE_ERROR = XLLP_BIT_16,
     R1_OVERRUN_ERROR          = XLLP_BIT_17,
     R1_UNDERUN_ERROR          = XLLP_BIT_18,
     R1_GENERAL_ERROR          = XLLP_BIT_19,
     R1_CC_ERROR               = XLLP_BIT_20,
     R1_ECC_ERROR              = XLLP_BIT_21,
     R1_ILL_CMD_ERROR          = XLLP_BIT_22,
     R1_COM_CRC_ERROR          = XLLP_BIT_23,
     R1_LOCK_ULOCK_ERRROR      = XLLP_BIT_24,
     R1_LOCK_ERROR             = XLLP_BIT_25,
     R1_WP_ERROR               = XLLP_BIT_26,
     R1_ERASE_PARAM_ERROR      = XLLP_BIT_27,
     R1_ERASE_SEQ_ERROR        = XLLP_BIT_28,
     R1_BLK_LEN_ERROR          = XLLP_BIT_29,
     R1_ADDR_MISALIGN_ERROR    = XLLP_BIT_30,
     R1_ADDR_RANGE_ERROR       = XLLP_BIT_31
 } r1_sdmmc_response_codes;

 /* response types */
 enum {
     MMC_RESPONSE_NONE  = 1L << 8,
     MMC_RESPONSE_R1    = 2L << 8,
     MMC_RESPONSE_R1B   = 3L << 8,
     MMC_RESPONSE_R2    = 4L << 8,
     MMC_RESPONSE_R3    = 5L << 8,
     MMC_RESPONSE_R4    = 6L << 8,
     MMC_RESPONSE_R5    = 7L << 8,
     MMC_RESPONSE_R5B   = 8L << 8,
     MMC_RESPONSE_R6    = 9L << 8,
     MMC_RESPONSE_R7    = 0xAL << 8,
     MMC_RESPONSE_MASK  = 0x0000FF00
 };

 typedef enum { BYTE_ACCESS = 0, SECTOR_ACCESS = 1 } access_mode;

 typedef enum {
     UNINITIALIZED, /* Controller and Card are uninitialized */
     INITIALIZE,    /* Controller and Card are being initialized */
     READ,          /* Multiple Block Read State */
     ERASE,         /* Erase State */
     WRITE,         /* Multiple Block Write State */
     READY,         /* Ready for data */
     DATATRAN,      /* Controller finished; card may be busy */
     FAULT,         /* Fault */
     CMDSENT,       /* Command sent; not complete yet */
     ADMA3OP        /* Doing ADMA3 operation */
 } sdmmc_io_transfers;

 typedef enum {
     /*cmdcomp */ CMD_COMP = 0,
     /*xfrcomp*/   XFR_COMP,
     /*bgevnt*/    BGEVENT,
     /*dmaint*/    DMA_INT,
     /*bufwrrdy*/  BUFWR_RDY,
     /*bufrdrdy*/  BUFRD_RDY,
     /*cdins*/     CD_INSERT,
     /*cdrem*/     CD_REMOVE,
     /*cdint*/     CD_INT,
     /*int_a*/     INT_A,
     /*int_b*/     INT_B,
     /*int_c*/     INT_C,
     /*retune*/    RETUNE,
     /*FX_EVENT*/  FX_EVENT,
     /*CQE_EVENT*/ CQE_EVENT,
     /*errint*/    ERROR_INT,
     /*ctoerr*/    CMD_TO_ERR,
     /*ccrcerr*/   CMD_CRC_ERR,
     /*cenderr*/   CMD_END_ERR,
     /*cidxerr*/   CMD_IDX_ERR,
     /*dtoerr*/    DATA_TO_ERR,
     /*dcrcerr*/   DATA_CRC_ERR,
     /*denderr*/   DATA_END_ERR,
     /*ilmterr*/   ILL_LIMIT_ERR,
     /*ac12err*/   ACMD12_ERR,
     /*admaerr*/   ADMA_ERR,
     /*tune_err*/  TUNE_ERR,
     /*RESP_ERR*/  RESP_ERR,
     /*BOOTACK*/   BOOTACK_ERR,
     /*vendor1*/   VENDOR_ERR1,
     /*vendor2*/   VENDOR_ERR2,
     /*vendor3*/   VENDOR_ERR3
 } INT_SOURCE_INDEX;

 /* -------------------------------------------------------------------------- */
 /* Types, structs, and unions (unchanged order aside from being after macros)  */
 /* -------------------------------------------------------------------------- */
 typedef volatile unsigned int vuint32_t;
 typedef unsigned long ulong;
 typedef volatile unsigned int vuint_t;
 typedef unsigned int uint_t;
 typedef int int_t;
 typedef unsigned short ushort;
 typedef volatile unsigned short vuint16_t;


 /* --- PHY config helper structs --- */
 typedef struct {
     unsigned int addr;
     unsigned int sp_bit;
     unsigned int sn_bit;
     unsigned int mask;
     unsigned int sp_value;
     unsigned int sn_value;
 } p_hy_pad_general;

 typedef struct {
     unsigned int addr;
     unsigned int bit;
     unsigned int mask;
     unsigned int value;
 } p_hy_rxsel;

 typedef struct {
     unsigned int addr;
     unsigned int bit;
     unsigned int mask;
     unsigned int value;
 } p_hy_weakpull_en;

 typedef struct {
     unsigned int addr;
     unsigned int bit;
     unsigned int mask;
     unsigned int value;
 } p_hy_txslew_ctrl_p;

 typedef struct {
     unsigned int addr;
     unsigned int bit;
     unsigned int mask;
     unsigned int value;
 } p_hy_txslew_ctrl_n;

 /* --- Buffers and ADMA bases (macros moved above) --- */

 /* --- Register block and related types --- */
 typedef struct {
     uint_t CID_VALUE[4];
     uint_t SerialNum;
 } cid_layout;

 typedef struct {
     uint_t CSD_VALUE[4];
 } csd_layout;

 typedef struct {
     uint_t SD_VALUE[16];
 } sd_layout;

 typedef struct {
     uint_t SCR_VALUE[2];
 } scr_layout;

 /* CID layout */
 typedef struct {
     unsigned int rsvd0 : 1;
     unsigned int crc7 : 7;
     unsigned int manufactureDate : 12;
     unsigned int rsvd1 : 4;
     unsigned int serialNumber : 32;
     unsigned int revision : 8;
     unsigned char pname[5];
     unsigned int OEM : 16;
     unsigned int manufactureID : 8;
 } sdio_cid;

 /* CSD layout */
 typedef struct {
     unsigned int rsvd0 : 1;
     unsigned int crc : 7;
     unsigned int rsvd1 : 2;
     unsigned int fileFormat : 2;
     unsigned int WP_temp : 1;
     unsigned int WP_perm : 1;
     unsigned int copyFlag : 1;
     unsigned int fileFormatGroup : 1;
     unsigned int rsvd2 : 5;
     unsigned int partialWriteFlag : 1;
     unsigned int writeBlockLength : 4;
     unsigned int writeSpeedFactor : 3;
     unsigned int rsvd3 : 2;
     unsigned int WP_GroupEnable : 1;
     unsigned int WP_GroupSize : 7;
     unsigned int eraseGroupSize : 7;
     unsigned int eraseSectorSize : 7;
     unsigned int eraseBlockEnable : 1;
     unsigned int deviceSizeMultiplier : 3;
     unsigned int maxWriteCurrent_VddMax : 3;
     unsigned int maxWriteCurrent_VddMin : 3;
     unsigned int maxReadCurrent_VddMax : 3;
     unsigned int maxreadCurrent_VddMin : 3;
     unsigned int deviceSize : 12;
     unsigned int rsvd4 : 2;
     unsigned int DSR_implemented : 1;
     unsigned int readBlockMisalign : 1;
     unsigned int writeBlockMisalign : 1;
     unsigned int partialReadFlag : 1;
     unsigned int readBlockLength : 4;
     unsigned int cardCommandClass : 12;
     unsigned int maxDataTransferRate : 8;
     unsigned int dataReadAccessTime2 : 8;
     unsigned int dataReadAccessTime1 : 8;
     unsigned int rsvd5 : 6;
     unsigned int structure : 2;
 } sdio_csd;

 /* Properties & response */
 typedef struct {
     uint_t pBuffer[4];
     uint_t CommandComplete;
     uint_t SendStopCommand;
     uint_t R1_RESP;
 } sdmmc_response;

 typedef struct {
     long long card_address;
     uint_t TransWordSize;
     uint_t NumBlocks;
     uint_t LocalAddr;
     uint_t DMAIntAddr;
     uint_t SDMABLKBDRY;
     uint_t StartDiscardWords;
     uint_t EndDiscardWords;
     uint_t WordIndex;
     uint8_t Cmd;
     uint8_t ACmdFlag;
     uint8_t AutoCMD12Mode;
     uint_t RespType;
 } sdmmc_transfer;

 typedef struct {
     uint_t RCA;
     uint_t OCR;
     cid_layout CID;
     csd_layout CSD;
     scr_layout SCR;
     sd_layout SD;
 } sdmmc_card_registers;

 typedef struct {
     controller_type controller_type;
     void *pContext;
     uint8_t SD;
     uint8_t Slot;
     sdmmc_card_registers CardReg;
     sdmmc_response CardReponse;
     uint_t SD_VHS;
     volatile sdmmc_io_transfers State;
     access_mode AccessMode;
     sdmmc_transfer Trans;
     uint_t ReadBlockSize;
     uint_t WriteBlockSize;
     uint_t EraseSize;
     uint_t CardCapacity;
     uint_t SDMA_Mode;
     uint_t StrictErrorCheck;
     int mutex;
 } sdmmc_properties_t, *p_sdmmc_properties_t;

 /* SDIO helpers */
 typedef struct SDIO_Properties_s {
     uint8_t uchCardReadyAfterInit : 1;
     uint8_t uchNoOfIoFunc : 3;
     uint8_t uchMemPresent : 1;
     uint8_t uchStuffBits : 2;
     uint8_t uchS18A : 1;
 } __attribute__((packed)) sdio_properties_t;

 typedef struct SDIO_CMD52_Arg_s {
     uint_t uchWriteData : 8;
     uint_t uchStuffBit1 : 1;
     uint_t uiRegAddr : 17;
     uint_t uchStuffBit : 1;
     uint_t uchRawFlag : 1;
     uint_t uchFuncNum : 3;
     uint_t uchRwFlag : 1;
 } __attribute__((packed)) sdio_cmd52_arg_t;

 typedef union SDIO_CMD52_Arg_Union {
     sdio_cmd52_arg_t st_cmd_52_arg;
     uint32_t uiCmd52Arg;
 } sdio_cmd52_arg_union_t;

 typedef struct SDIO_CMD53_Arg_s {
     uint_t uchByte_Blk_cnt : 9;
     uint_t uiRegAddr : 17;
     uint_t uchOPCode : 1;
     uint_t uchBlkMode : 1;
     uint_t uchFuncNum : 3;
     uint_t uchRwFlag : 1;
 } __attribute__((packed)) sdio_cmd53_arg_t;

 typedef union SDIO_CMD53_Arg_Union {
     sdio_cmd53_arg_t st_cmd_53_arg;
     uint32_t uiCmd53Arg;
 } sdio_cmd53_arg_union_t;

 /* MM4 register block */
 typedef struct {
     vuint32_t mm4_sysaddr;
     vuint32_t mm4_blk_cntl;
     vuint32_t mm4_arg;
     vuint32_t mm4_cmd_xfrmd;
     vuint32_t mm4_resp0;
     vuint32_t mm4_resp1;
     vuint32_t mm4_resp2;
     vuint32_t mm4_resp3;
     vuint32_t mm4_dp;
     vuint32_t mm4_state;
     vuint32_t mm4_cntl1;
     vuint32_t mm4_cntl2;
     vuint32_t mm4_i_stat;
     vuint32_t mm4_i_stat_en;
     vuint32_t mm4_i_sig_en;
     vuint32_t mm4_acmd12_er;
     vuint32_t mm4_cap1_2;
     vuint32_t mm4_cap3_4;
     vuint32_t mm4_sd_max_current1_2;
     vuint32_t mm4_sd_max_current3_4;
     vuint32_t mm4_force_event;
     vuint32_t mm4_adma_err_stat;
     vuint32_t mm4_adma_system_address[2];
     vuint32_t mm4_preset_value_for_init_ds;
     vuint32_t mm4_preset_value_for_hs_sdr12;
     vuint32_t mm4_preset_value_for_hs_sdr25_50;
     vuint32_t mm4_preset_value_for_hs_sdr104_50;
     vuint32_t reserved_X1[28];
     vuint32_t mm4_shared_bus_control;
     vuint32_t reserved_X2[6];
     vuint32_t mm4_sd_slot_int_stat_ctrl_ver;
     vuint32_t mm4_sdhc_ipid;
     vuint32_t mm4_sdhc_cfg_info;
     vuint32_t mm4_sdhc_op_ctrl;
     vuint32_t mm4_sdhc_ext_op_ctrl;
     vuint32_t mm4_sdhc_test_out;
     vuint32_t mm4_sdhc_testout_mux;
     vuint32_t reserved_X3[2];
     vuint32_t mm4_sdhc_slot_ext_int;
     vuint32_t mm4_sdhc_slot_ext_int_en;
     vuint32_t mm4_sdhc_slot_op_ctrl;
     vuint32_t mm4_sdhc_slot_fifo;
     vuint32_t mm4_sdhc_slot_emmc_ctrl;
     vuint32_t mm4_sdhc_slot_output_dly_ctrl;
     vuint32_t mm4_sdhc_slot_dll_ctrl;
     vuint32_t mm4_sdhc_slot_dll_phase_sel;
     vuint32_t mm4_sdhc_slot_strobe_dly_ctrl;
     vuint32_t mm4_sdhc_slot_retuning_req_ctrl;
     vuint32_t mm4_sdhc_slot_auto_retuning_ctrl;
     vuint32_t mm4_sdhc_slot_ext_pres_state;
     vuint32_t mm4_sdhc_slot_dll_cur_dly;
     vuint32_t mm4_sdhc_slot_tuning_cur_dly;
     vuint32_t mm4_sdhc_slot_strobe_cur_dly;
     vuint32_t mm4_sdhc_slot_sub_cmd_ctrl;
 } mm4_sdmmc_t, *p_mm4_sdmmc_t;

 /* MM4_BLK_CNTL */
 typedef struct {
     unsigned int xfr_blksz : 12;
     unsigned int dma_bufsz : 3;
     unsigned int reserved : 1;
     unsigned int blk_cnt : 16;
 } mm4_blk_cntl, *p_mm4_blk_cntl;

 extern unsigned int MM4_HOST_DMA_BOUNDARY[MM4_HOST_DMA_BDRY_SIZE];

 /* MM4_CMD_XFRMD */
 typedef struct {
     unsigned int dma_en : 1;
     unsigned int blkcbten : 1;
     unsigned int autocmden : 2;
     unsigned int dxfrdir : 1;
     unsigned int ms_blksel : 1;
     unsigned int chk_resp_type : 1;
     unsigned int chk_resp_en : 1;
     unsigned int chk_resp_int_en : 1;
     unsigned int reserved2 : 7;
     unsigned int res_type : 2;
     unsigned int reserved3 : 1;
     unsigned int crcchken : 1;
     unsigned int idxchken : 1;
     unsigned int dpsel : 1;
     unsigned int cmd_type : 2;
     unsigned int cmd_idx : 6;
     unsigned int reserved4 : 2;
 } mm4_cmd_xfrmd, *p_mm4_cmd_xfrmd;

 typedef union {
     mm4_cmd_xfrmd mm4_cmd_xfrmd_bits;
     unsigned int mm4_cmd_xfrmd_value;
 } mm4_cmd_xfrmd_union, *p_mm4_cmd_xfrmd_union;

 typedef struct {
     unsigned int argument : 32;
     unsigned int sdma_addr : 32;
     unsigned int sdma_buf_bdry : 3;
     unsigned int block_size : 12;
     unsigned int block_cnt : 16;
     unsigned int access_mode : 1;
     p_mm4_cmd_xfrmd pxfrcmd_struct;
 } cmd_descriptor, *p_cmd_descriptor;

 /* MM4_STATE */
 typedef struct {
     unsigned int ccmdinhbt : 1;
     unsigned int dcmdinhbt : 1;
     unsigned int datactv : 1;
     unsigned int retuning_req : 1;
     unsigned int reserved0 : 4;
     unsigned int wractv : 1;
     unsigned int rdactv : 1;
     unsigned int bufwren : 1;
     unsigned int bufrden : 1;
     unsigned int reserved1 : 4;
     unsigned int cdinstd : 1;
     unsigned int cdstbl : 1;
     unsigned int cddetlvl : 1;
     unsigned int wpswlvl : 1;
     unsigned int lwrdatlvl : 4;
     unsigned int cmdlvl : 1;
     unsigned int reserved2 : 7;
 } MM4_STATE, *P_MM4_STATE;

 typedef union {
     MM4_STATE mm4_state_bits;
     unsigned int mm4_state_value;
 } MM4_STATE_UNION, *P_MM4_STATE_UNION;

 /* mm4_cntl1 */
 typedef struct {
     unsigned int ledcntl : 1;
     unsigned int datawidth : 1;
     unsigned int hispeed : 1;
     unsigned int dma_sel : 2;
     unsigned int ex_data_width : 1;
     unsigned int card_det_l : 1;
     unsigned int card_det_s : 1;
     unsigned int buspwr : 1;
     unsigned int vltgsel : 3;
     unsigned int buspwr2 : 1;
     unsigned int vltgsel2 : 3;
     unsigned int stopbgreq : 1;
     unsigned int conti_req : 1;
     unsigned int rd_wait_ctrl : 1;
     unsigned int int_at_bgap : 1;
     unsigned int reserved3 : 4;
     unsigned int card_int_wake : 1;
     unsigned int card_ins_wake : 1;
     unsigned int card_rem_wake : 1;
     unsigned int reserved4 : 5;
 } mm4_cntl1, *p_mm4_cntl1;

 typedef union {
     mm4_cntl1 mm4_cntl1_bits;
     unsigned int mm4_cntl1_value;
 } mm4_cntl1_union, *p_mm4_cntl1_union;

 /* MM4_CNTL2 */
 typedef struct {
     unsigned int inter_clk_en : 1;
     unsigned int inter_clk_stable : 1;
     unsigned int mm4clken : 1;
     unsigned int pll_enable : 1;
     unsigned int reserved4 : 1;
     unsigned int clk_gen_sel : 1;
     unsigned int sd_freq_sel_hi : 2;
     unsigned int sd_freq_sel_lo : 8;
     unsigned int dtocntr : 4;
     unsigned int reserved2 : 4;
     unsigned int mswrst : 1;
     unsigned int cmdswrst : 1;
     unsigned int datswrst : 1;
     unsigned int reserved3 : 5;
 } MM4_CNTL2, *P_MM4_CNTL2;

 typedef union {
     MM4_CNTL2 mm4_cntl2_bits;
     unsigned int mm4_cntl2_value;
 } MM4_CNTL2_UNION, *P_MM4_CNTL2_UNION;

 /* MM4_I_STAT / EN / SIGN_EN */
 typedef struct {
     unsigned int cmdcomp : 1;
     unsigned int xfrcomp : 1;
     unsigned int bgevnt : 1;
     unsigned int dmaint : 1;
     unsigned int bufwrrdy : 1;
     unsigned int bufrdrdy : 1;
     unsigned int cdins : 1;
     unsigned int cdrem : 1;
     unsigned int cdint : 1;
     unsigned int int_a : 1;
     unsigned int int_b : 1;
     unsigned int int_c : 1;
     unsigned int retuninig_int : 1;
     unsigned int fx_event : 1;
     unsigned int cqe_event : 1;
     unsigned int errint : 1;
     unsigned int cmdtout : 1;
     unsigned int cmdcrcerr : 1;
     unsigned int cmdenderr : 1;
     unsigned int cmdidxerr : 1;
     unsigned int datatout : 1;
     unsigned int datacrcerr : 1;
     unsigned int dataenderr : 1;
     unsigned int ilmterr : 1;
     unsigned int ac12err : 1;
     unsigned int admaerr : 1;
     unsigned int tune_err : 1;
     unsigned int resp_err : 1;
     unsigned int boot_ack_err : 1;
     unsigned int vendor_err1 : 1;
     unsigned int vendor_err2 : 1;
     unsigned int vendor_err3 : 1;
 } MM4_I_STAT, *P_MM4_I_STAT, MM4_I_STAT_EN, *P_MM4_I_STAT_EN, MM4_I_SIGN_EN, *P_MM4_I_SIGN_EN;

 typedef union {
     MM4_I_STAT mm4_i_stat_bits;
     unsigned int mm4_i_stat_value;
 } MM4_I_STAT_UNION, *P_MM4_I_STAT_UNION;

 /* MM4_ACMD12_ER */
 typedef struct {
     unsigned int ac12nexe : 1;
     unsigned int ac12toer : 1;
     unsigned int ac12crcer : 1;
     unsigned int ac12ender : 1;
     unsigned int ac12idxer : 1;
     unsigned int reserved0 : 2;
     unsigned int cmdnisud : 1;
     unsigned int reserved1 : 8;
     unsigned int uhs_mode_sel : 3;
     unsigned int sgh_v18_en : 1;
     unsigned int drv_strength_sel : 2;
     unsigned int exe_tuning : 1;
     unsigned int sampling_clk_sel : 1;
     unsigned int reserved2 : 6;
     unsigned int async_int_en : 1;
     unsigned int pre_val_en : 1;
 } MM4_ACMD12_ER, *P_MM4_ACMD12_ER;

 /* MM4_CAP1_2 */
 typedef struct {
     unsigned int toclkfreq : 6;
     unsigned int reserved0 : 1;
     unsigned int toclkunit : 1;
     unsigned int bsclkfreq : 8;
     unsigned int max_blk_len : 2;
     unsigned int ex_data_width_support : 1;
     unsigned int adma2_support : 1;
     unsigned int reserved1 : 1;
     unsigned int hi_speed_support : 1;
     unsigned int sdma_support : 1;
     unsigned int sus_res_support : 1;
     unsigned int vlg_33_support : 1;
     unsigned int vlg_30_support : 1;
     unsigned int vlg_18_support : 1;
     unsigned int sys_addr_64_v4 : 1;
     unsigned int sys_addr_64_v3 : 1;
     unsigned int async_int_support : 1;
     unsigned int cfg_slot_type : 2;
 } mm4_cap1_2, *p_mm4_cap1_2;

 typedef union {
     mm4_cap1_2 mm4_cap1_2_bits;
     uint_t mm4_cap1_2_value;
 } mm4_cap1_2_union, *p_mm4_cap1_2_union;

 /* MM4_SD_MAX_CURRENT1_2 */
 typedef struct {
     unsigned int v3_3vmaxi : 8;
     unsigned int v3_0vmaxi : 8;
     unsigned int v1_8vmaxi : 8;
     unsigned int reserved0 : 8;
 } mm4_sd_max_current1_2, *p_mm4_sd_max_current1_2;

 typedef union {
     mm4_sd_max_current1_2 mm4_sd_max_current1_2_bits;
     uint_t mm4_sd_max_current1_2_value;
 } mm4_sd_max_current1_2_union, *p_mm4_sd_max_current1_2_union;

 /* API context */
 typedef struct {
     p_mm4_sdmmc_t mmc4_reg; /* MMC1 register base */
 } mm4_sdmmc_context_t, *p_mm4_sdmmc_context_t;

 /* ADMA2 / ADMA3 descriptors */
 typedef struct sdio_adma_desc {
     unsigned int valid : 1;
     unsigned int end : 1;
     unsigned int interrupt : 1;
     unsigned int act0 : 1;
     unsigned int act1 : 1;
     unsigned int act2 : 1;
     unsigned int resvered : 10;
     unsigned int length : 16;
     unsigned int addr;
 } sdio_adma_desc, *sdio_adma_desc_ptr,
   sdio_adma3_desc_pair, *sdio_adma3_desc_pair_ptr,
   sdio_adma3_integrated_desc, *sdio_adma3_integrated_desc_ptr;

 /* AT_CTRL_R (0x540) */
 typedef struct {
     unsigned int at_en : 1;
     unsigned int ci_sel : 1;
     unsigned int swin_th_en : 1;
     unsigned int prt_tune_err : 1;
     unsigned int sw_tune_en : 1;
     unsigned int rsvd2 : 3;
     unsigned int win_edge_sel : 4;
     unsigned int rsvd3 : 4;
     unsigned int tune_clk_stop_en : 1;
     unsigned int pre_change_dly : 2;
     unsigned int post_change_dly : 2;
     unsigned int rsvd4 : 3;
     unsigned int swin_th_val : 7;
     unsigned int rsvd5 : 1;
 } at_ctrl_r, *p_at_ctrl_r;

 typedef union {
     at_ctrl_r at_ctrl_r_bits;
     unsigned int at_ctrl_r_value;
 } at_ctrl_r_union, *p_at_ctrl_r_union;

 /* DelayLine regs 0 (0x31C) */
 typedef struct {
     unsigned int dlstep_sel : 1;
     unsigned int dlout_en : 1;
     unsigned int rsvd0 : 6;
     unsigned int extdly_en : 1;
     unsigned int bypass_en : 1;
     unsigned int inpsel_cnfg : 2;
     unsigned int update_dc : 1;
     unsigned int rsvd1 : 3;
     unsigned int cckdl_dc : 7;
     unsigned int rsvd2 : 1;
 } dl_regs_0, *p_dl_regs_0;

 typedef union {
     dl_regs_0 dl_regs_0_bits;
     unsigned int dl_regs_0_value;
 } dl_regs_0_union, *p_dl_regs_0_union;

 /* DelayLine regs 1 (0x320) */
 typedef struct {
     unsigned int s_extdly_en : 1;
     unsigned int s_bypass_en : 1;
     unsigned int s_inpsel_cnfg : 2;
     unsigned int s_inpsel_override : 1;
     unsigned int rsvd3 : 3;
     unsigned int a_extdly_en : 1;
     unsigned int a_bypass_en : 1;
     unsigned int a_inpsel_cnfg : 2;
     unsigned int rsvd4 : 4;
 } dl_regs_1, *p_dl_regs_1;

 typedef union {
     dl_regs_1 dl_regs_1_bits;
     unsigned int dl_regs_1_value;
 } dl_regs_1_union, *p_dl_regs_1_union;

 #ifdef __cplusplus
 }
 #endif

 #endif /* __SDMMC_H__ */

