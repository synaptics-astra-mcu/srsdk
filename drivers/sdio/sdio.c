/*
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
 * \file    sdio.c
 *
 * \brief   This file contains API and local functions of the SDIO driver for
 *          an instance of the Synaptics SDIO peripheral
 *
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "sdio.h"
#include "dev_common.h"
#include "board.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/

/* Timeouts. */
#define SDIO_INT_CLK_STABLE_TIMEOUT_MS (150U)  /* The Internal Clock Stable timeout. */
#define SDIO_1_8_REG_STABLE_TIME_MS   (30UL)   /* The 1.8 voltage regulator stable time. */
#define SDIO_SUPPLY_RAMP_UP_TIME_MS   (35UL)   /* The host supply ramp up time. */
#define SDIO_BUS_RAMP_UP_TIME_MS      (100UL)  /* The host bus voltage ramp up time. */

#define SDIO_RETRY_TIME               (100UL)  /* The number loops to make the timeout in msec. */
#define SDIO_VOLTAGE_CHECK_RETRY      (2UL)    /* The number loops for voltage check. */
#define SDIO_SDIO_CMD5_TIMEOUT_MS     (500U)   /* The SDIO CMD5 timeout. */
#define SDIO_ACMD41_TIMEOUT_MS        (500U)   /* The ACMD41 timeout. */
#define SDIO_CMD_TIMEOUT_MS           (3U)     /* The Command complete timeout. */
#define SDIO_BUFFER_RDY_TIMEOUT_MS    (100U)   /* The Buffer read ready timeout. */
#define SDIO_RD_WR_ENABLE_TIMEOUT     (1U)     /* The valid data in the Host buffer timeout. */
#define SDIO_READ_TIMEOUT_MS          (100U)   /* The Read timeout for one block. */
#define SDIO_WRITE_TIMEOUT_MS         (250U)   /* The Write timeout for one block. */
#define SDIO_MAX_TIMEOUT              (0x0EU)  /* The data max timeout for TOUT_CTRL_R. */
#define SDIO_NCC_MIN_CYCLES           (8U)     /* The period (clock cycles) between an end bit
                                                * of the command and a start bit of the 
                                                * next command.
                                                */
#define SDIO_NCC_MIN_US               ((1000U * SDIO_NCC_MIN_CYCLES) / SDIO_INIT_CLK_FREQUENCY_KHZ)

/* Commands codes. */
#define SDIO_SD_CMD0                  (0UL)
#define SDIO_SD_CMD1                  (1UL)
#define SDIO_SD_CMD2                  (2UL)
#define SDIO_SD_CMD3                  (3UL)
#define SDIO_SD_CMD5                  (5UL)
#define SDIO_SD_CMD6                  (6UL)
#define SDIO_SD_CMD7                  (7UL)
#define SDIO_SD_CMD8                  (8UL)
#define SDIO_SD_CMD9                  (9UL)
#define SDIO_SD_CMD10                 (10UL)
#define SDIO_SD_CMD11                 (11UL)
#define SDIO_SD_CMD12                 (12UL)
#define SDIO_SD_CMD13                 (13UL)

#define SDIO_SD_CMD16                 (16UL)
#define SDIO_SD_CMD17                 (17UL)
#define SDIO_SD_CMD18                 (18UL)

#define SDIO_SD_CMD23                 (23UL)
#define SDIO_SD_CMD24                 (24UL)
#define SDIO_SD_CMD25                 (25UL)

#define SDIO_SD_CMD27                 (27UL)
#define SDIO_SD_CMD28                 (28UL)
#define SDIO_SD_CMD29                 (29UL)
#define SDIO_SD_CMD30                 (30UL)

#define SDIO_SD_CMD32                 (32UL)
#define SDIO_SD_CMD33                 (33UL)
#define SDIO_SD_CMD35                 (35UL)
#define SDIO_SD_CMD36                 (36UL)
#define SDIO_SD_CMD38                 (38UL)

#define SDIO_SD_CMD42                 (42UL)
#define SDIO_SD_CMD52                 (52UL)

#define SDIO_SD_CMD55                 (55UL)

#define SDIO_MMC_CMD_TAG              (0x80UL)
#define SDIO_MMC_CMD8                 (0x8UL | SDIO_MMC_CMD_TAG)

#define SDIO_SD_ACMD_OFFSET           (0x40UL)
#define SDIO_SD_ACMD6                 (SDIO_SD_ACMD_OFFSET + 6UL)
#define SDIO_SD_ACMD13                (SDIO_SD_ACMD_OFFSET + 13UL)
#define SDIO_SD_ACMD41                (SDIO_SD_ACMD_OFFSET + 41UL)
#define SDIO_SD_ACMD51                (SDIO_SD_ACMD_OFFSET + 51UL)

/* CMD5/CMD8/ACMD41 constants. */
#define SDIO_CMD5_IO_NUM_MASK         (0x70000000UL) 	/* The Number of IO functions mask. */
#define SDIO_CMD5_MP_MASK             (0x08000000UL) 	/* The Memory Present mask. */
#define SDIO_IO_OCR_MASK              (0x00FFFFFFUL) 	/* The IO OCR register mask. */
#define SDIO_IO_OCR_C                 (0x80000000UL) 	/* The IO power up status (IORDY). */
#define SDIO_MIN_SDXC_SECTORS         (67108864UL) 	/* Minimum sectors for SDXC: 
                                                         * 32 Gbytes / 512. 
                                                         */
#define SDIO_MMC_LEGACY_SIZE_BYTES    (0x200000UL)	
#define SDIO_CMD8_VHS_27_36           (0x100UL)         /* CMD8 voltage supplied 2.7-3.6 V. */
#define SDIO_CMD8_PATTERN_MASK        (0xFFUL)
#define SDIO_CMD8_CHECK_PATTERN       (0xAAUL)
#define SDIO_ACMD41_S18R              (1UL << 24U) 	/* The 1.8 V request. */
#define SDIO_ACMD41_HCS               (1UL << 30U) 	/* SDHC or SDXC supported. */
#define SDIO_OCR_S18A                 (1UL << 24U) 	/* The 1.8 V accepted. */
#define SDIO_OCR_35_36_V              (1UL << 23U) 	/* The 3.5 - 3.6 voltage window. */
#define SDIO_OCR_34_35_V              (1UL << 22U) 	/* The 3.4 - 3.5 voltage window. */
#define SDIO_OCR_33_34_V              (1UL << 21U) 	/* The 3.3 - 3.4 voltage window. */
#define SDIO_OCR_32_33_V              (1UL << 20U) 	/* The 3.2 - 3.3 voltage window. */
#define SDIO_OCR_31_32_V              (1UL << 19U) 	/* The 3.1 - 3.2 voltage window. */
#define SDIO_OCR_30_31_V              (1UL << 18U) 	/* The 3.0 - 3.1 voltage window. */
#define SDIO_OCR_29_30_V              (1UL << 17U) 	/* The 2.9 - 3.0 voltage window. */
#define SDIO_OCR_28_29_V              (1UL << 16U) 	/* The 2.8 - 2.9 voltage window. */
#define SDIO_OCR_27_28_V              (1UL << 15U) 	/* The 2.7 - 2.8 voltage window. */
#define SDIO_ACMD41_VOLTAGE_MASK      (SDIO_OCR_35_36_V |\
                                       SDIO_OCR_34_35_V |\
                                       SDIO_OCR_33_34_V |\
                                       SDIO_OCR_32_33_V |\
                                       SDIO_OCR_31_32_V |\
                                       SDIO_OCR_30_31_V |\
                                       SDIO_OCR_29_30_V |\
                                       SDIO_OCR_28_29_V |\
                                       SDIO_OCR_27_28_V)
#define SDIO_ARG_ACMD41_BUSY          (0x80000000UL)
#define SDIO_OCR_BUSY_BIT             (0x80000000UL) /* The Card power up status bit (busy). */
#define SDIO_OCR_CAPACITY_MASK        (0x40000000UL) /* The OCR sector access mode bit. */
#define SDIO_ACMD_OFFSET_MASK         (0x3FUL)

/* Other constants. */
#define SDIO_SWITCH_FUNCTION_BIT      (31U)
#define SDIO_DEFAULT_SPEED            (0UL)
#define SDIO_HIGH_SPEED               (1UL)
#define SDIO_SDR12_SPEED              (0UL)  /* The SDR12/Legacy speed. */
#define SDIO_SDR25_SPEED              (1UL)  /* The SDR25/High Speed SDR speed. */
#define SDIO_SDR50_SPEED              (2UL)  /* The SDR50 speed. */
#define SDIO_SDR12_OUT_DELAY          (0UL)
#define SDIO_SDR25_OUT_DELAY          (1UL)
#define SDIO_SDR12_IN_DELAY           (0UL)
#define SDIO_SDR25_IN_DELAY           (1UL)
#define SDIO_HIGH_SPEED_IN_DELAY      (2UL)
#define SDIO_CMD23_BLOCKS_NUM_MASK    (0xFFFFUL)
#define SDIO_CMD23_RELIABLE_WRITE_POS (31U)
#define SDIO_RCA_SHIFT                (16U)
#define SDIO_RESPONSE_SIZE            (4U)
#define SDIO_CID_SIZE                 (4U)
#define SDIO_CSD_SIZE                 (4U)
#define SDIO_SCR_BLOCKS               (8UL)
#define SDIO_CSD_BLOCKS               (16UL)
#define SDIO_SD_STATUS_BLOCKS         (64UL)
#define SDIO_SWITCH_STATUS_LEN        (16UL)
#define SDIO_PERI_FREQUENCY           (100000000UL)
#define SDIO_FREQ_SEL_MSK             (0xFFUL)
#define SDIO_UPPER_FREQ_SEL_POS       (8U)

/* CSD register masks/positions. */
#define SDIO_CSD_V1_C_SIZE_MSB_MASK   (0x00000003UL)
#define SDIO_CSD_V1_C_SIZE_ISB_MASK   (0xFF000000UL)
#define SDIO_CSD_V1_C_SIZE_LSB_MASK   (0x00C00000UL)
#define SDIO_CSD_V1_C_SIZE_MSB_POS    (0U)
#define SDIO_CSD_V1_C_SIZE_ISB_POS    (24U)
#define SDIO_CSD_V1_C_SIZE_LSB_POS    (22U)
#define SDIO_CSD_V1_C_SIZE_MSB_MULT   (10U)
#define SDIO_CSD_V1_C_SIZE_ISB_MULT   (2U)
#define SDIO_CSD_V1_C_SIZE_MULT_MASK  (0x00000380UL)
#define SDIO_CSD_V1_C_SIZE_MULT_POS   (7U)
#define SDIO_CSD_V1_READ_BL_LEN_MASK  (0x00000F00UL)
#define SDIO_CSD_V1_READ_BL_LEN_POS   (8U)
#define SDIO_CSD_V1_BL_LEN_512        (9UL)
#define SDIO_CSD_V1_BL_LEN_1024       (10UL)
#define SDIO_CSD_V1_BL_LEN_2048       (11UL)
#define SDIO_CSD_V1_1024_SECT_FACTOR  (2UL)
#define SDIO_CSD_V1_2048_SECT_FACTOR  (4UL)
#define SDIO_CSD_V2_C_SIZE_POS        (8U)
#define SDIO_CSD_V2_SECTOR_MULT       (10U)
#define SDIO_CSD_TEMP_WRITE_PROTECT   (20U)
#define SDIO_CSD_PERM_WRITE_PROTECT   (21U)
#define SDIO_CSD_LSB_MASK             (0x000000FFUL)
#define SDIO_CSD_ISBR_MASK            (0x0000FF00UL)
#define SDIO_CSD_ISBL_MASK            (0x00FF0000UL)
#define SDIO_CSD_MSB_MASK             (0xFF000000UL)
#define SDIO_CSD_ISB_SHIFT            (16U)

/* CCCR register values. */
#define SDIO_CCCR_SPEED_CONTROL       (0x00013UL)
#define SDIO_CCCR_IO_ABORT            (0x00006UL)
#define SDIO_CCCR_SPEED_SHS_MASK      (0x1UL)
#define SDIO_CCCR_SPEED_EHS_MASK      (0x2UL)
#define SDIO_CCCR_SPEED_BSS0_MASK     (0x2UL)
#define SDIO_CCCR_SPEED_BSS1_MASK     (0x4UL)
#define SDIO_CCCR_SPEED_BSS2_MASK     (0x8UL)
#define SDIO_CCCR_BUS_INTERFACE_CTR   (0x00007UL)
#define SDIO_CCCR_BUS_WIDTH_0         (0x1UL)
#define SDIO_CCCR_BUS_WIDTH_1         (0x2UL)
#define SDIO_CCCR_S8B                 (0x4UL)

/* SDMA constants. */
#define SDIO_SDMA_BUF_BYTES_4K        (0x0U) /* 4K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_8K        (0x1U) /*8K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_16K       (0x2U) /*16K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_32K       (0x3U) /*32K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_64K       (0x4U) /*64K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_128K      (0x5U) /*128K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_256K      (0x6U) /*256K bytes SDMA Buffer Boundary. */
#define SDIO_SDMA_BUF_BYTES_512K      (0x7U) /*512K bytes SDMA Buffer Boundary. */

/* CMD38 arguments. */
#define SDIO_ERASE                    (0x00000000UL)  /*The SD Erase. */
#define SDIO_SD_DISCARD               (0x00000001UL)  /*The SD Discard. */
#define SDIO_SD_FULE                  (0x00000002UL)  /*The SD FULE. */

/* CMD52 constants. */
#define SDIO_CMD52_RWFLAG_POS         (31U)          /*The CMD52 RW Flag position. */
#define SDIO_CMD52_FUNCT_NUM_POS      (28U)          /*The CMD52 Function Number position. */
#define SDIO_CMD52_FUNCT_NUM_MSK      (0x07UL)       /*The CMD52 Function Number mask. */
#define SDIO_CMD52_RAWFLAG_POS        (27U)          /*The CMD52 Raw Flag position. */
#define SDIO_CMD52_REG_ADDR_POS       (9U)           /*The CMD52 Register Address position. */
#define SDIO_CMD52_REG_ADDR_MSK       (0x1FFFFUL)    /*The CMD52 Register Address mask. */
#define SDIO_CMD52_DATA_MSK           (0xFFUL)       /*The CMD52 data mask. */

/* Interrupt masks. */
#define SDIO_NORMAL_INT_MSK           (0x1FFFU)      /*The enabled Normal Interrupts. */
#define SDIO_ERROR_INT_MSK            (0x07FFU)      /*The enabled Error Interrupts. */

/* SD output clock. */
#define SDIO_CLK_400K                 (400UL * 1000UL)          /*400 kHz. */
#define SDIO_CLK_10M                  (10UL * 1000UL * 1000UL) 	/*10 MHz. */
#define SDIO_CLK_20M                  (20UL * 1000UL * 1000UL) 	/*20 MHz. */



/* ADMA constants. */
#define SDIO_ADMA_NOP            (0x0UL) /* Does not execute the current line and go to next line*/
#define SDIO_ADMA_RSV            (0x2UL) /* Reserved. */
#define SDIO_ADMA_TRAN           (0x4UL) /* Transfers data of one descriptor line. */
#define SDIO_ADMA_LINK           (0x6UL) /* The link to another descriptor. */
#define SDIO_ADMA2_DESCR_SIZE    (0x2UL) /* The ADMA2 descriptor size. */

/* ADMA descriptor table positions. */
#define SDIO_ADMA_ATTR_VALID_POS      (0U)  /* The ADMA Attr Valid position. */
#define SDIO_ADMA_ATTR_END_POS        (1U)  /* The ADMA Attr End position. */
#define SDIO_ADMA_ATTR_INT_POS        (2U)  /* The ADMA Attr Int position. */
#define SDIO_ADMA_ACT_POS             (3U)  /* The ADMA Act position. */
#define SDIO_ADMA_RESERVED2_POS       (6U)  /* The ADMA Reserved2 position. */
#define SDIO_ADMA_LEN_POS             (16U) /* The ADMA Len position. */

#define SDIO_SCR_SCR_STRUCTURE        (0x000000F0UL)  /* Version number of the related SCR 
                                                       * structure in the SD Memory Card
                                                       * Physical Layer Specification.
                                                       */

#define SDIO_SCR_SD_SPEC              (0x0000000FUL)  /* Describes the SD Memory Card Physical
                                                       * Layer Specification version supported
                                                       * by this card.
                                                       */

#define SDIO_SCR_DATA_STAT_AFTER_ERASE (0x00008000UL)  /* Defines the data status after erase,
                                                        * whether it is '0' or '1' (the status is
                                                        * card vendor dependent).
                                                        */

#define SDIO_SCR_SD_SECURITY          (0x00007000UL)  /* Describes the security algorithm
                                                       * supported by the card.
                                                       */

#define SDIO_SCR_SD_BUS_WIDTHS        (0x00000F00UL)  /* Describes all the DAT bus widths that
                                                       * are supported by this card.
                                                       */

#define SDIO_SCR_CID_MDT              (0x00000FFFUL)  /* The manufacturing date is composed of
                                                       * two hexadecimal digits (contained in 
                                                       * cid[0]),one is 8 bits representing the
                                                       *  year(y) and the other is 4 bits 
                                                       * representing the month (m).The "m" field
                                                       * [11:8] is the month code. 1 = January.The
                                                       * "y" field [19:12] is the year code.
                                                       * 0 = 2000. As an example, the binary value
                                                       * of the Date field
                                                       * for production date "April 2018" will be:
                                                       * 00010010 0100.
                                                       */

#define SDIO_SCR_CID_PSN_LSB          (0xFFFF0000UL)  /* The mask for LSB part of the Serial Number
                                                       * (contained in cid[0]).The Serial Number is
                                                       * 32 bits of binary number.
                                                       */

#define SDIO_SCR_CID_PSN_MSB          (0x0000FFFFUL)  /* The mask for MSB part of the Serial Number
                                                       * (contained in cid[1]).The Serial Number is
                                                       * 32 bits of binary number.
                                                       */

#define SDIO_SCR_CID_PRV              (0x00FF0000UL)  /* The product revision is composed of two
                                                       * Binary Coded Decimal (BCD) digits (
                                                       * contained in cid[1]),four bits each, 
                                                       * representing an "n.m" revision number.The
                                                       * "n" is the most significant nibble and "m"
                                                       * is the least significant nibble. As an 
                                                       * example, the PRV binary value field for
                                                       * product revision"6.2" will be: 0110 0010b.
                                                       */

#define SDIO_SCR_CID_PNM_LSB          (0xFF000000UL)  /* The mask for LSB part (the first 8 bits) 
                                                       * of the product name (contained in cid[1]).
                                                       * The product name is a string, 5-character
                                                       * ASCII string.As an example, the PNM hex 
                                                       * value field for product name "EB1QT" will
                                                       * be: 0x4542315154.
                                                       */

#define SDIO_SCR_CID_PNM_MSB          (0xFFFFFFFFUL)  /* The mask for MSB part (the last 32 bits) 
                                                       * of the product name (contained in cid[2]).
                                                       * The product name is a string, 5-character 
                                                       * ASCII string. As an example, the PNM hex
                                                       * value field for product name "EB1QT" will
                                                       * be: 0x4542315154.
                                                       */

#define SDIO_SCR_CID_OID              (0x0000FFFFUL)  /* The mask for the OID (contained in 
                                                       * cid[3]).The OID is a 2-character ASCII
                                                       * string that identifies the card OEM and/or
                                                       * the card contents (when used as a 
                                                       * distribution media either on ROM or FLASH
                                                       * cards). The OID number is controlled, 
                                                       * defined, and allocated to a SD Memory Card
                                                       * manufacturer by the SD-3C, LLC. This 
                                                       * procedure is established to ensure 
                                                       * uniqueness of the CID register. As an 
                                                       * example, the OID hex value field for the
                                                       *  card OEM "SM" will be: 0x534D.
                                                       */

#define SDIO_SCR_CID_MID              (0x00FF0000UL)  /* The mask for the MID (contained in
                                                       * cid[3]).MID is a 8-bit binary number that
                                                       * identifies the card manufacturer. The MID 
                                                       * number is controlled,defined, and 
                                                       * allocated to a SD Memory Card manufacturer
                                                       * by the SD-3C, LLC. This procedure is 
                                                       * established to ensure uniqueness of the
                                                       * CID register.
                                                       */

#define SDIO_CSD_V2_CSD_STRUCTURE     (0x0000FF00UL)  /* CSD structure (contained in csd[3]) */

#define SDIO_CSD_V2_TAAC              (0x0000FF00UL)  /* The data read access-time (contained in 
                                                       * csd[3]).This field is fixed to 0Eh, which
                                                       * indicates 1 ms.
                                                       */

#define SDIO_CSD_V2_NSAC              (0x000000FFUL)  /* The data read access-time in CLK cycles
                                                       * (NSAC*100) (contained in csd[3]).This 
                                                       * field is fixed to 00h. NSAC should not
                                                       * be used to calculate time-out values
                                                       * for CSD Version 2.0.
                                                       */

#define SDIO_CSD_V2_TRAN_SPEED        (0xFF000000UL)  /* The max. data transfer rate (contained in
                                                       * csd[2]).Equals to 0x32 (25 MHz) or 0x5A
                                                       * (50 MHz).
                                                       */

#define SDIO_CSD_V2_CCC               (0x00FFF000UL)  /* The card command classes (contained in
                                                       * csd[2]).The card command class register 
                                                       * CCC defines which command classes are
                                                       * supported by this card. A value of 1 in a
                                                       * CCC bit means that the
                                                       * corresponding command class is supported.
                                                       */

#define SDIO_CSD_V2_READ_BL_LEN       (0x00000F00UL)  /* The max. read data block length (contained
                                                       * in csd[2]).This field is fixed to 9h,which
                                                       * indicates READ_BL_LEN=512 Byte.
                                                       */

#define SDIO_CSD_V2_READ_BL_PARTIAL   (0x00000080UL)  /* The partial blocks for read allowed 
                                                       * (contained in csd[2]).This field is fixed
                                                       * to 0, which indicates partial block read
                                                       * is inhibited and only unit of block access
                                                       * is allowed.
                                                       */

#define SDIO_CSD_V2_WRITE_BLK_MISALIGN (0x00000040UL)  /* The write block misalignment (contained 
                                                        * in csd[2]).This field is fixed to 0, 
                                                        * which indicates write access crossing 
                                                        * physical block boundaries is always 
                                                        * disabled in High Capacity SD Memory Card.
                                                        */

#define SDIO_CSD_V2_READ_BLK_MISALIGN (0x00000020UL)  /* The read block misalignment (contained in
                                                       * csd[2]).This field is fixed to 0, which 
                                                       * indicates read access crossing physical
                                                       * block boundaries is always disabled in 
                                                       * High Capacity SD Memory Card.
                                                       */

#define SDIO_CSD_V2_DSR_IMP           (0x00000010UL)  /* The DSR implemented (contained in csd[2]).
                                                       * Defines if the configurable driver stage 
                                                       * is integrated on the card.
                                                       */

#define SDIO_CSD_V2_C_SIZE_MASK       (0x3FFFFF00UL)  /* The device size (contained in csd[1]).
                                                       * This parameter is used to calculate the
                                                       * user data area capacity in the SD memory 
                                                       * card (not include the protected area).
                                                       * The user data area capacity is calculated
                                                       * from C_SIZE as follows:
                                                       * memory capacity = (C_SIZE+1) * 512K byte.
                                                       */

#define SDIO_CSD_V2_ERASE_BLK_EN      (0x00000040UL)  /* The erase single block enable (contained 
                                                       * in csd[1]). This field is fixed to 1, 
                                                       * which means the host can erase one or 
                                                       * multiple units of 512 bytes.
                                                       */

#define SDIO_CSD_V2_SECTOR_SIZE_MSB   (0x0000003FUL)  /* The MSB of erase sector size (6 MSB bits
                                                       * contained in csd[1]).SECTOR_SIZE is fixed
                                                       * to 7Fh, which indicates 64 KBytes.This 
                                                       * value does not relate to erase operation.
                                                       * Version 2.00 cards indicates memory 
                                                       * boundary by AU size and this field should
                                                       * not be used.
                                                       */

#define SDIO_CSD_V2_SECTOR_SIZE_LSB   (0x80000000UL)  /* The LSB of erase sector size
                                                       * (1 LSB bit of SECTOR_SIZE contained
                                                       * in csd[0]).
                                                       */

#define SDIO_CSD_V2_WP_GRP_SIZE       (0x7F000000UL)  /* The write protect group size (contained in
                                                       * csd[0]).This field is fixed to 00h. The 
                                                       * High Capacity SD Memory Card does not 
                                                       * support write protected groups.
                                                       */

#define SDIO_CSD_V2_WP_GRP_ENABLE     (0x00800000UL)  /* The write protect group enable (contained 
                                                       * in csd[0]).This field is fixed to 0. The
                                                       * High Capacity SD Memory Card does not 
                                                       * support write protected groups.
                                                       */

#define SDIO_CSD_V2_R2W_FACTOR        (0x001C0000UL)  /* The write speed factor (contained in
                                                       * csd[0]).This field is fixed to 2h, which
                                                       * indicates 4 multiples.
                                                       */

#define SDIO_CSD_V2_WRITE_BL_LEN      (0x0003C000UL)  /* The max. write data block length 
                                                       * (contained in csd[0]).This field is fixed
                                                       * to 9h, which indicates
                                                       * WRITE_BL_LEN=512 Byte.
                                                       */

#define SDIO_CSD_V2_WRITE_BL_PARTIAL  (0x00002000UL)  /* The partial blocks for write allowed
                                                       * (contained in csd[0]).This field is fixed
                                                       * to 0, which indicates partial block read 
                                                       * is inhibited and only unit of block
                                                       * access is allowed.
                                                       */

#define SDIO_CSD_V2_FILE_FORMAT_GRP   (0x00000080UL)  /* The File format group (contained in 
                                                       * csd[0]). This field is set to 0. Host 
                                                       * should not use this field.
                                                       */

#define SDIO_CSD_V2_COPY              (0x00000040UL)  /* The copy flag (OTP) (contained in csd[0]).
                                                       * Defines if the contents is original (=0) 
                                                       * or has been copied (=1). The COPY bit for
                                                       * OTP and MTP devices, sold to end consumers
                                                       * is set to 1, which identifies the card 
                                                       * contents as a copy. The COPY bit is a one
                                                       * time programmable bit.
                                                       */

#define SDIO_CSD_V2_PERM_WRITE_PROTECT (0x00000020UL)  /* The permanent write protection (contained
                                                        * in csd[0]).Permanently protects the 
                                                        * entire card content against overwriting 
                                                        * or erasing (all write and erase commands
                                                        * for this card are permanently disabled).
                                                        * The default value is 0, i.e. not 
                                                        * permanently write protected.
                                                        */

#define SDIO_CSD_V2_TMP_WRITE_PROTECT (0x00000010UL)   /* The temporary write protection (contained
                                                        * in csd[0]).Temporarily protects the 
                                                        * entire card content from being 
                                                        * overwritten or erased (all write and 
                                                        * erase commands for this card are 
                                                        * temporarily disabled). This bit can be
                                                        * set and reset.The default value is 0,
                                                        * i.e. not write protected.
                                                        */

#define SDIO_CSD_V2_FILE_FORMAT       (0x0000000CUL)   /* The File format (contained in csd[0]).
                                                        * This field is set to 0. Host should not
                                                        * use this field.
                                                        */


/** PARAM_CHECK_MACROS */

#define SDIO_IS_FREQ_VALID(frequency) ((0UL < (frequency)) && (SDIO_FREQ_MAX >= (frequency)))

#define SDIO_IS_SD_BUS_WIDTH_VALID(width)         ((SDIO_BUS_WIDTH_1_BIT == (width)) || \
                                                  (SDIO_BUS_WIDTH_4_BIT == (width)))

#define SDIO_IS_BUS_WIDTH_VALID(width, cardType)  (SDIO_IS_SD_BUS_WIDTH_VALID(width))

#define SDIO_IS_AUTO_CMD_VALID(cmd)               ((SDIO_AUTO_CMD_NONE 	== (cmd)) || \
                                                   (SDIO_AUTO_CMD_12 	== (cmd)) || \
                                                   (SDIO_AUTO_CMD_23 	== (cmd)) || \
                                                   (SDIO_AUTO_CMD_AUTO 	== (cmd)))

#define SDIO_IS_TIMEOUT_VALID(timeout)            (SDIO_MAX_TIMEOUT >= (timeout))

#define SDIO_BLK_SIZE_MAX                         (2048UL)  /*The maximum block size. */

/*Macro to check that block size is less than 2048 bytes and block size is even */
#define SDIO_IS_BLK_SIZE_VALID(size, speedMode)   ((SDIO_BLK_SIZE_MAX >= (size)) ? \
                                                (((speedMode) == 0x4UL) ? (((size) % 2UL) == 0UL) \
                                                   : true) : false)

#define SDIO_IS_ERASE_VALID(eraseType)          ((SDIO_ERASE_ERASE             == (eraseType)) || \
                                                (SDIO_ERASE_DISCARD            == (eraseType)) || \
                                                (SDIO_ERASE_FULE               == (eraseType)) || \
                                                (SDIO_ERASE_SECURE             == (eraseType)) || \
                                                (SDIO_ERASE_SECURE_TRIM_STEP_2 == (eraseType)) || \
                                                (SDIO_ERASE_SECURE_TRIM_STEP_1 == (eraseType)) || \
                                                (SDIO_ERASE_TRIM               == (eraseType)))

#define SDIO_IS_CMD_IDX_VALID(cmd)          (0UL == ((cmd) & (uint32_t)~(SDIO_ACMD_OFFSET_MASK | \
                                                                            SDIO_MMC_CMD_TAG | \
                                                                            SDIO_SD_ACMD_OFFSET)))

#define SDIO_IS_DMA_VALID(dmaType)                ((SDIO_DMA_SDMA    == (dmaType)) || \
                                                   (SDIO_DMA_ADMA2   == (dmaType)))

#define SDIO_IS_SPEED_MODE_VALID(speedMode)     ((SDIO_BUS_SPEED_DEFAULT   == (speedMode)) || \
                                                 (SDIO_BUS_SPEED_HIGHSPEED == (speedMode)) || \
                                                (SDIO_BUS_SPEED_SDR12_5    == (speedMode)) || \
                                                (SDIO_BUS_SPEED_SDR25      == (speedMode)) || \
                                                (SDIO_BUS_SPEED_SDR50      == (speedMode)))

#define SDIO_IS_DMA_WR_RD_VALID(dmaType)          ((SDIO_DMA_SDMA  == (dmaType)) || \
                                                   (SDIO_DMA_ADMA2 == (dmaType)))

#define SDIO_IS_CMD_TYPE_VALID(cmdType)            ((SDIO_CMD_NORMAL 	== (cmdType)) || \
                                                    (SDIO_CMD_SUSPEND 	== (cmdType)) || \
                                                    (SDIO_CMD_RESUME 	== (cmdType)) || \
                                                    (SDIO_CMD_ABORT 	== (cmdType)))

#define SDIO_IS_RELIABLE_WRITE(cardType, rw)      ((1) && \ (false == (rw)))

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

/**
 * \brief
 */
typedef struct {
    SDIO_REG_Type*          base_addr;    /* Base address of the SDIO Module. */
    sdio_dma_type_en        dmaType;      /* Defines the DMA type to be used. */
    sdio_card_capacity_en   cardCapacity; /* The standard card or the card with the 
                                           * high capacity.
                                           */
    uint32_t                maxSectorNum; /* The SD card maximum number of the sectors. */
    uint32_t                RCA;          /* The relative card address. */
    sdio_card_type_en       cardType;     /* The card type. */
    uint32_t                csd[4];       /* The Card-Specific Data register. */
    sdio_bus_width_en       busWidth;     /* card bus width. */
    bool                    supports_cd;  /* Card support */
    bool                    supports_wp;   /* Protected Write */
} sdio_ctx_t;        
 
/*******************************************************************************
*                              Variable Declarations
*******************************************************************************/
#define SDIO_CTX(id, BASE, cd,wp)                  \
    static sdio_ctx_t info_##id = {                \
        .base_addr = (SDIO_REG_Type *) BASE,       \
        .dmaType = 0,                              \
        .cardCapacity = 0,                         \
        .maxSectorNum = 0,                         \
        .RCA = 0,                                  \
        .cardType = 0,                             \
        .csd = 0,                                  \
        .busWidth = 0,                             \
        .supports_cd = cd,                         \
        .supports_wp = wp,                         \
    };
SOC_SDIO_LIST
#undef SDIO_CTX


static sdio_ctx_t *const sdio_ctx_map[SDIO_COUNT] = {
    #define SDIO_CTX(id, BASE, cd,wp)(&info_##id),
    SOC_SDIO_LIST
    #undef SDIO_CTX
};

static uint32_t aDmaDescriptTbl[SDIO_ADMA2_DESCR_SIZE] SRAM_DATA_ATTRIBUTE;

#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
/* ADMA2 Descriptor Buffers */
__attribute__((aligned(256))) uint32_t adma_tx[33] __attribute__((section(".nonCached")));
__attribute__((aligned(256))) uint32_t adma_rx[33] __attribute__((section(".nonCached")));
#endif

/*******************************************************************************
*                              Function Declarations
*******************************************************************************/
__STATIC_INLINE sdio_status_en sdio_ops_voltage_switch(sdio_instance_en id);

__STATIC_INLINE sdio_status_en sdio_ops_switch_func(sdio_instance_en id,
                                         uint32_t cmdArgument);
                                         
__STATIC_INLINE sdio_status_en sdio_sd_card_switch_func(sdio_instance_en id,
                                            uint32_t cmdArgument);

__STATIC_INLINE sdio_bus_speed_mode_en sdio_find_bus_speed_mode(sdio_instance_en id, 
                                              bool lowVoltageSignaling);

__STATIC_INLINE sdio_status_en sdio_ops_send_app_cmd(sdio_instance_en id);

__STATIC_INLINE sdio_status_en sdio_ops_sd_send_op_cond(sdio_instance_en id,
                                           uint32_t *ocrReg,
                                           uint32_t cmdArgument);

__STATIC_INLINE sdio_status_en sdio_mmc_ops_send_op_cond(sdio_instance_en id,
                                            uint32_t *ocrReg,
                                            uint32_t cmdArgument);

__STATIC_INLINE void sdio_error_reset(sdio_instance_en id);

__STATIC_INLINE void sdio_normal_reset(sdio_instance_en id);

__STATIC_INLINE sdio_status_en sdio_ops_send_if_cond(sdio_instance_en id,
                                                  uint32_t cmdArgument,
                                                  bool noResponse);

/*******************************************************************************
*                              Static Functions 
*******************************************************************************/

/**
 * \brief Retrieves the SDIO context structure for the specified SDIO instance.
 * \param id SDIO Instance ID.
 * \return Pointer to the corresponding SDIO context, or NULL if the index is invalid.
 */

__STATIC_INLINE sdio_ctx_t *get_sdio_ctx(sdio_instance_en id)
{
    return sdio_ctx_map[id];
}

#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
static void sdio_sd_setupADMA (int id, int adma_dir, int byte_cnt, unsigned int* buffer)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    volatile sdio_adma_desc_ptr pADma_Tx = (sdio_adma_desc_ptr)adma_tx;
    volatile sdio_adma_desc_ptr pADma_Rx = (sdio_adma_desc_ptr)adma_rx;
    sdio_adma_desc_ptr pDma;
    unsigned int curr, next, remain;
    uint32_t boundary_offset, desc_length;
    int desc_count = 0;
    const uint32_t block_size = SDIO_DMA_TXR_BLOCK_SIZE;      /* 128 bytes */
    const uint32_t boundary = SDIO_128MB_BOUNDARY;            /* 0x8000000 */
    const int max_descriptors = 33;

    /* Input validation */
    if (!ctx || !buffer || byte_cnt == 0) {
        return;
    }

    /* Select descriptor table and set ADMA base address */
    if (adma_dir == 0)
    {
        pDma = pADma_Tx;
        SDIO_ADMA_SA_LOW_R(ctx->base_addr) = (volatile unsigned int)pADma_Tx;
        memset(pDma,0,sizeof(adma_tx));
    }
    else
    {
        pDma = pADma_Rx;
        SDIO_ADMA_SA_LOW_R(ctx->base_addr) =  (volatile unsigned int)pADma_Rx;
        memset(pDma,0,sizeof(adma_rx));
    }

    curr = (unsigned int)buffer;
    remain = byte_cnt;

    /* Build descriptor chain */
    while (remain > 0 && desc_count < max_descriptors) {
        /* Initialize descriptor attributes */
        pDma->valid = 1;
        pDma->end = 0;
        pDma->interrupt = 0;
        pDma->act1 = 0;
        pDma->act2 = 1;  /* Transfer data action */

        next = curr + block_size;

        /* Check for 128MB boundary crossing */
        boundary_offset = ALIGN(curr, boundary);
        if ((boundary_offset != curr) && (ALIGN(next, boundary) > boundary_offset)) {
            /* Transfer truncated at boundary */
            desc_length = boundary_offset - curr;
            next = boundary_offset;
        } else {
            /* Normal descriptor: limited by block size or remaining data */
            desc_length = (remain <= block_size) ? remain : block_size;
            next = curr + desc_length;
        }

        /* Set descriptor fields */
        pDma->addr = curr;
        pDma->length = desc_length;
        remain -= desc_length;

        /* Mark last descriptor */
        if (remain == 0) {
            pDma->end = 1;
        }

        /* Advance to next descriptor */
        pDma++;
        desc_count++;
        curr = next;
    }

    SDIO_HOST_CTRL1_R(ctx->base_addr) = (uint8_t)_CLR_SET_FLD8U(
        SDIO_HOST_CTRL1_R(ctx->base_addr),
        SDIO_HOST_CTRL1_R_DMA_SEL,
        0x02);   // dma select=10b 32bit ADMA2
    //LOG_INFO(LOG_MOD_SYSTEM,"ADMA2 setup for %d descriptor\n",i);
}

sdio_status_en sdio_set_dma_type(sdio_instance_en id, sdio_dma_type_en dmaType)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret     = SDIO_OK;

    /* Check for the NULL pointer. */
    if (NULL != ctx->base_addr) {
        ctx->dmaType  = dmaType;

        /* Select ADMA or not. */
        SDIO_HOST_CTRL1_R(ctx->base_addr) = (uint8_t)_CLR_SET_FLD8U(
                                                                SDIO_HOST_CTRL1_R(ctx->base_addr),
                                                                SDIO_HOST_CTRL1_R_DMA_SEL,
                                                                dmaType);
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}
#endif

/**
 * \brief ISR handler for the specified SDIO instance.
 * \param id SDIO Instance ID.
 * \return uint32_t Returns the bit mask of interrupts that were handled.
 */
ISR_CODE uint32_t sdio_isr(sdio_instance_en id)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
    uint32_t handled_interrupts = 0;

    /* Command complete */
    if (_FLD2BOOL(SDIO_NORMAL_INT_STAT_R_CMD_COMPLETE, SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
        handled_interrupts |= SDIO_CMD_COMPLETE;
    }

    /* Transfer complete */
    if (_FLD2BOOL(SDIO_NORMAL_INT_STAT_R_XFER_COMPLETE, SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
        handled_interrupts |= SDIO_XFER_COMPLETE;
    }

    /* Buffer read ready */
    if (_FLD2BOOL(SDIO_NORMAL_INT_STAT_R_BUF_RD_READY, SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
        handled_interrupts |= SDIO_BUF_RD_READY;
    }

    /* Buffer write ready */
    if (_FLD2BOOL(SDIO_NORMAL_INT_STAT_R_BUF_WR_READY, SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
        handled_interrupts |= SDIO_BUF_WR_READY;
    }

    SDIO_NORMAL_INT_STAT_R(ctx->base_addr) = handled_interrupts;  /* Clear the handled normal interrupts */

    return handled_interrupts;
}


/**
 * \brief  Enables the SD clock (SD host drives the SDCLK line).
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_enable_sd_clk(sdio_instance_en id)
{
    SDIO_CLK_CTRL_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)((uint32_t)SDIO_CLK_CTRL_R\
                                                                (SDIO_BASE_ADDR_FROM_ID(id)) |
                                                                SDIO_CLK_CTRL_R_SD_CLK_EN_Msk| 
                                                                SDIO_SOC_PLL_MASK);
}

/**
 * \brief Disables the SD clock (The SD Host doesn't drive the SDCLK line).
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_disable_sd_clk(sdio_instance_en id)
{
        /*Disable SD CLK */
        SDIO_CLK_CTRL_R(SDIO_BASE_ADDR_FROM_ID(id)) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R\
                                                          (SDIO_BASE_ADDR_FROM_ID(id)),
                                                          SDIO_CLK_CTRL_R_SD_CLK_EN, 0UL);

        /*Wait for at least 3 card clock periods */
       vTaskDelayUs(SDIO_3_PERIODS_US);
}

/**
 * \brief Commands SD host to stop transmitting at the next block gap.
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_stop_at_block_gap(sdio_instance_en id)
{
    SDIO_BGAP_CTRL_R(SDIO_BASE_ADDR_FROM_ID(id)) = _CLR_SET_FLD8U(SDIO_BGAP_CTRL_R\
                                                          (SDIO_BASE_ADDR_FROM_ID(id)),
                                                          SDIO_BGAP_CTRL_R_STOP_BG_REQ,
                                                          1UL);
}

__STATIC_INLINE void sdio_set_voltage_signal(sdio_gpio_signal_en signal, uint8_t value)
{
    board_sdio_set_voltage_signal(signal, value);
}

/**
 * \brief SD host to continue transmitting after stopping at the block gap.
 * \param id SDIO Instance ID
 * \return None
*/
__STATIC_INLINE void sdio_continue_from_block_gap(sdio_instance_en id)
{
    SDIO_BGAP_CTRL_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint8_t)(((uint32_t)SDIO_BGAP_CTRL_R\
                                                            (SDIO_BASE_ADDR_FROM_ID(id)) &
                                                            ~SDIO_BGAP_CTRL_R_STOP_BG_REQ_Msk) |
                                                            SDIO_BGAP_CTRL_R_CONTINUE_REQ_Msk);  
}

/**
 * \brief Retrieves the SD host error status of the auto command.
 * \param id SDIO Instance ID
 * \return uint32_t The bit mask of the Auto Command status.
*/
__STATIC_INLINE uint32_t sdio_get_auto_cmd_err_status(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_AUTO_CMD_STAT_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
 * \brief the card supports AutoCmd23 call this function to enable it in the host.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en.
 */
__STATIC_INLINE sdio_status_en  sdio_enable_auto_cmd23(sdio_instance_en id)
{
    sdio_status_en ret;
    SDIO_XFER_MODE_R(SDIO_BASE_ADDR_FROM_ID(id)) = _CLR_SET_FLD16U(SDIO_XFER_MODE_R\
                                                                (SDIO_BASE_ADDR_FROM_ID(id)),
                                                                 SDIO_XFER_MODE_R_AUTO_CMD_ENABLE,
                                                                 2UL);

    ret = SDIO_OK;
    
    return ret;
}
/**
 * \brief support for AutoCmd23 if it was previously set.
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_disable_auto_cmd23(sdio_instance_en id)
{
    SDIO_XFER_MODE_R(SDIO_BASE_ADDR_FROM_ID(id)) = _CLR_SET_FLD16U(SDIO_XFER_MODE_R\
                                                                (SDIO_BASE_ADDR_FROM_ID(id)),
                                                                 SDIO_XFER_MODE_R_AUTO_CMD_ENABLE,
                                                                 0UL);
}

/** 
 * \brief the Asynchronous Interrupt for SDIO cards. Set this only if the card supports 
 * this feature.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en  sdio_enable_async_interrupt(sdio_instance_en id)
{
    sdio_status_en ret = SDIO_ERROR_INVALID_PARAMETER;
    
    if((void*)NULL != (void*)SDIO_BASE_ADDR_FROM_ID(id)) {
        SDIO_HOST_CTRL2_R(SDIO_BASE_ADDR_FROM_ID(id)) = _CLR_SET_FLD16U(SDIO_HOST_CTRL2_R
                                                                (SDIO_BASE_ADDR_FROM_ID(id)),
                                                                SDIO_HOST_CTRL2_R_ASYNC_INT_ENABLE,
                                                                1UL);
        ret = SDIO_OK;
    }
    return ret;
}

/**
 * \brief Removes the support for the Asynchronous Interrupt if it was previously set.
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_disable_async_interrupt(sdio_instance_en id)
{
    uint32_t base = SDIO_BASE_ADDR_FROM_ID(id);
    SDIO_HOST_CTRL2_R(base) = _CLR_SET_FLD16U(SDIO_HOST_CTRL2_R(base),
                                              SDIO_HOST_CTRL2_R_ASYNC_INT_ENABLE,
                                              0UL);
}

/**
 * \brief the ADMA Error Status register.
 * \param id SDIO Instance ID
 * \return uint32_t The bit mask of ADMA Error Status.
 */
__STATIC_INLINE uint32_t sdio_get_adma_error_status(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_ADMA_ERR_STAT_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
 * \brief a bit in this register allows the enabled status to cause an interrupt.
 * \param id SDIO Instance ID
 * \param interruptMask The Bit field of which normal interrupts can cause an interrupt.
 * \return None
 */
void sdio_set_normal_interrupt_mask(sdio_instance_en id, uint32_t interruptMask)
{
    SDIO_NORMAL_INT_SIGNAL_EN_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)interruptMask;
}

/**
 * \brief Waits for the Command Complete event.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_cmd_complete(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret     = SDIO_ERROR_TIMEOUT;
    uint32_t         retry = SDIO_RETRY_TIME;

    while (retry > 0UL) {
        /*Command Complete */
        if (true == _FLD2BOOL(SDIO_NORMAL_INT_STAT_R_CMD_COMPLETE,
                              SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
            /*Clear the interrupt flag */
             SDIO_NORMAL_INT_STAT_R(ctx->base_addr) = SDIO_CMD_COMPLETE;

            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_CMD_TIMEOUT_MS);
        retry--;
    }

    return ret;
}

/**
 * \brief Sends CMD3 to get RCA.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_fetch_rca(sdio_instance_en id)
{
    sdio_cmd_config_t cmd;
    sdio_status_en ret;
    uint32_t retry = SDIO_RETRY_TIME;

    sdio_ctx_t *ctx= get_sdio_ctx(id);    

    while (retry > 0UL) {
        ctx->RCA = sdio_get_rca(id);
        if(ctx->RCA != 0) {
            break;
        }
        retry --;
    }

    if (retry == 0) {
        return SDIO_ERROR_TIMEOUT;
    } else {
        return SDIO_OK;
    }
}

/** 
 * \brief a bit in this register allows the enabled status to cause an interrupt.
 * \param id SDIO Instance ID
 * \param interruptMask The Bit filed of which error interrupts can cause an interrupt.
 * \return None
 */
__STATIC_INLINE void sdio_set_error_interrupt_mask(sdio_instance_en id, uint32_t interruptMask)
{
    uint32_t base = SDIO_BASE_ADDR_FROM_ID(id);
    SDIO_ERROR_INT_SIGNAL_EN_R(base) = (uint16_t)interruptMask;
}

/**
 * \brief Returns which normal interrupts are enabled.
 * \param id SDIO Instance ID
 * \return uint32_t The Bit field of which normal interrupt statuses are enabled.
 */
__STATIC_INLINE uint32_t sdio_get_normal_interrupt_enable(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_NORMAL_INT_STAT_EN_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
 * \brief Returns which normal interrupts are masked to cause an interrupt.
 * \param id SDIO Instance ID
 * \return uint32_t The Bit field of which normal interrupts are masked to cause an interrupt.
 */
uint32_t sdio_get_normal_interrupt_mask(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_NORMAL_INT_SIGNAL_EN_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
 * \brief Returns the error Int Status register.
 * \param id SDIO Instance ID
 * \return uint32_t The bit mask of the error Int status.
 */
__STATIC_INLINE uint32_t sdio_get_error_interrupt_status(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_ERROR_INT_STAT_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
* \brief Returns which error interrupts are enabled.
* \param id SDIO Instance ID
* \return uint32_t The Bit field of which error interrupt statuses are enabled.
*/
__STATIC_INLINE uint32_t sdio_get_error_interrupt_enable(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_ERROR_INT_STAT_EN_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/** 
* \brief Returns which error interrupts are masked to cause an interrupt.
* \param id SDIO Instance ID
* \return uint32_t The Bit field of which error interrupts are masked to cause an interrupt.
*/
__STATIC_INLINE uint32_t sdio_get_error_interrupt_mask(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_ERROR_INT_SIGNAL_EN_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
* \brief Waits for the Buffer Read ready event.
* \param id SDIO Instance ID
* \return \ref sdio_status_en
*/
__STATIC_INLINE sdio_status_en sdio_poll_buffer_read_ready(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret 	   = SDIO_ERROR_TIMEOUT;
    uint32_t     retry     = SDIO_RETRY_TIME;

    while (retry > 0UL) {
        /*Check the Buffer Read ready */
        if (true == _FLD2BOOL(SDIO_NORMAL_INT_STAT_R_BUF_RD_READY,
                              SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
            /*Clear the interrupt flag */
             SDIO_NORMAL_INT_STAT_R(ctx->base_addr) = SDIO_BUF_RD_READY;

            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_BUFFER_RDY_TIMEOUT_MS);
        retry--;
    }

    return ret;
}

/**
 * \brief resets the card (CMD0) and checks the voltage (CMD8).
 * \param id SDIO Instance ID
 * \return The CMD8 valid flag (f8).
 */
__STATIC_INLINE bool sdio_voltage_check(sdio_instance_en id)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
    sdio_status_en ret;
    bool           f8Flag   = false; /*The CMD8 valid flag. */
    uint32_t       response = 0UL;  /*The CMD response. */
    uint32_t       retry    = SDIO_VOLTAGE_CHECK_RETRY;

    while (retry > 0UL) {
        /*Reset Card (CMD0). */
        ret = sdio_ops_go_idle(id);  /*The Idle state. */

        /*Software reset for the CMD line. */
        ret = sdio_software_reset(id, SDIO_RESET_CMD_LINE);

        /*Voltage check (CMD8). */
        ret = sdio_ops_send_if_cond(id,
                                 SDIO_CMD8_VHS_27_36 |
                                 SDIO_CMD8_CHECK_PATTERN,
                                 false);

        /*Check the response. */
        (void)sdio_get_response(id,
                               (uint32_t *)&response,
                               false);

        /*Check the pattern. */
        if (SDIO_CMD8_CHECK_PATTERN == (response &
                                        SDIO_CMD8_PATTERN_MASK)) {
            /*The pattern is valid. */
            f8Flag = true;
        } else if (SDIO_VOLTAGE_CHECK_RETRY == retry) {
           /*CMD8 fails. Retry one more time */
        } else {
            /*The unusable card or the SDIO card. */
            ret = SDIO_ERROR_UNUSABLE_CARD;
        }

        if ((SDIO_ERROR_TIMEOUT == ret) || (f8Flag)) {
            /*The pattern is valid or voltage mismatch (No response). */
            break;
        }

        retry--;
    }
    /*The Idle state. */
    if (SDIO_OK != ret) {
        /*Reset the error and the CMD line for the case of the SDIO card. */
        sdio_error_reset(id);
        sdio_normal_reset(id);
    }

    return f8Flag;
}


/**
 * \brief  Send CMD8 (Send application command).
 * \param id SDIO Instance ID
 * \param cmdArgument The command argument.
 * \param noResponse No response if true, false - a 48 bit response with CRC and IDX check.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_send_if_cond(sdio_instance_en id,
                                                uint32_t cmdArgument,
                                                bool noResponse)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_CMD8;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;
    if (noResponse) {
        cmd.respType                 = SDIO_RESPONSE_NONE;
        cmd.enableCrcCheck           = false;
        cmd.enableIdxCheck           = false;
    } else {
        cmd.respType        = SDIO_RESPONSE_LEN_48;
        cmd.enableCrcCheck  = true;
        cmd.enableIdxCheck  = true;
    }

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /*Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}



/**
 * \brief Sends CMD5 to get IO OCR. Checks if IO is present (sdio),
 *   if the memory is present (mpFlag) and if 1.8 signaling can be supported (s18aFlag).
 * \param id SDIO Instance ID
 * \param lowVoltageSignaling The lowVoltageSignaling flag.
 * \param *s18aFlag The S18A flag (1.8 signaling support).
 * \param *sdioFlag The IO flag (the number of IO functions).
 * \param *mpFlag The MEM flag (memory support).
 * \param *ocrReg The Operation Condition register (OCR).
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_io_ocr(sdio_instance_en id,
                                      bool lowVoltageSignaling,
                                      uint32_t *s18aFlag,
                                      uint32_t *sdioFlag,
                                      bool *mpFlag,
                                      uint32_t *ocrReg)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret;
    uint32_t     retry;

    /*Get IO OCR (CMD5) */
    ret = sdio_ops_sdio_send_op_cond(id, ocrReg, 0UL);

    /*Get the number of IO functions. */
    *sdioFlag = *ocrReg & SDIO_CMD5_IO_NUM_MASK;

    if (0UL < *sdioFlag) {
        if (true == lowVoltageSignaling) {
            /*Set the OCR to change the signal
            * voltage to 1.8 V for the UHS-I mode.
            */
            *ocrReg = (*ocrReg & SDIO_IO_OCR_MASK) |
                           SDIO_ACMD41_S18R;
        }

        retry = SDIO_RETRY_TIME;
        while (retry > 0UL) {
            /*Set S18R and the voltage window in IO OCR (CMD5). */
            ret = sdio_ops_sdio_send_op_cond(id,
                                         ocrReg,
                                         *ocrReg);

            /*Check the IO power up status. */
            if (SDIO_OK == ret) {
                if (SDIO_IO_OCR_C == (*ocrReg & SDIO_IO_OCR_C)) {
                    /*The SDIO card supports 1.8 signaling. */
                    *s18aFlag = 1UL;
                }

                if(SDIO_CMD5_MP_MASK == (*ocrReg & SDIO_CMD5_MP_MASK)) {
                    /*MP = 1. (The memory is supported.) */
                    *mpFlag = true;
                }

                /*IO > 0. */
                break;
            }

            vTaskDelayUs(SDIO_SDIO_CMD5_TIMEOUT_MS); /*1 sec timeout. */
            retry--;
        }

        if (SDIO_OK != ret) {
            /*IO = 0. */
            *sdioFlag = 0UL;
        }
    } else {
        /*Software reset for the DAT line. */
        ret = sdio_software_reset(id, SDIO_RESET_DATALINE);

        /*IO = 0. We have the SD memory card. Reset errors. */
        sdio_error_reset(id);

    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}

/**
 * \brief Sends ACMD41 to get SD OCR.
 * \param id SDIO Instance ID
 * \param lowVoltageSignaling The lowVoltageSignaling flag.
 * \param *s18aFlag The S18A flag (1.8 signaling support).
 * \param *mpFlag The MEM flag (memory support).
 * \param f8Flag The CMD8 flag.
 * \param *ocrReg The Operation Condition register (OCR).
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_sd_ocr(sdio_instance_en id,
                                      bool lowVoltageSignaling,
                                      uint32_t *s18aFlag,
                                      bool *mpFlag,
                                      bool f8Flag,
                                      uint32_t *ocrReg)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en      ret;
    uint32_t      response = 0UL;  /*The CMD response. */
    uint32_t          retry;
    uint32_t    cmdArgument;

    /*Get OCR (ACMD41). The voltage window = 0. */
    ret = sdio_ops_sd_send_op_cond(id,
                               ocrReg,
                               0x00000000UL);

    if (SDIO_OK == ret) {
        /*Set the voltage window from 2.7 to 3.6 V.  */
        cmdArgument = SDIO_ACMD41_VOLTAGE_MASK;

        if (f8Flag) {
            /*Set the SDHC supported bit.*/
            cmdArgument |= SDIO_ACMD41_HCS;

            if (true == lowVoltageSignaling) {
                /*Set the 1.8 V request bit.*/
                cmdArgument |= SDIO_ACMD41_S18R;
            }
        }

        /*Set OCR (ACMD41). */
        retry = SDIO_RETRY_TIME;
        while (retry > 0UL) {
            ret = sdio_ops_sd_send_op_cond(id,
                                       ocrReg,
                                       cmdArgument);
            if (SDIO_OK == ret) {
                break;
            }
            vTaskDelayUs(SDIO_ACMD41_TIMEOUT_MS);
            retry--;
        }

        /*Check the response. */
        (void)sdio_get_response(id,
                               (uint32_t *)&response,
                               false);


        if (0UL == (response & SDIO_OCR_CAPACITY_MASK)) {
            /*The SDSC card. */
            ctx->cardCapacity = SDIO_SDSC;
        }

        /*Check S18A. */
        if (SDIO_OCR_S18A == (response & SDIO_OCR_S18A)) {
            /*The SD card supports the 1.8 signaling. */
            *s18aFlag |= 1UL;
        }

        if (SDIO_OK == ret) {
            /*MP = 1. (The memory is supported.) */
            *mpFlag = true;
        } else {
            /*MP = 0. (The memory is not supported.) */
            *mpFlag = false;
        }
    } else if (false == f8Flag) {
        /*Not a SD card */
        ret = SDIO_ERROR_UNUSABLE_CARD;
        ctx->cardType = SDIO_UNUSABLE;
    } else {
        /*The card is not present or busy */
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}

/**
 * \brief Waits for the Buffer Write ready event.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_buffer_write_ready(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret     = SDIO_ERROR_TIMEOUT;
    uint32_t     retry     = SDIO_RETRY_TIME;

    while (retry > 0UL) {
        /*Check the Buffer Write ready */
        if (true == _FLD2BOOL(SDIO_NORMAL_INT_STAT_R_BUF_WR_READY,
                              SDIO_NORMAL_INT_STAT_R(ctx->base_addr)))
        {
            /*Clear the interrupt flag */
             SDIO_NORMAL_INT_STAT_R(ctx->base_addr) = SDIO_BUF_WR_READY;

            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_BUFFER_RDY_TIMEOUT_MS);
        retry--;
    }

    return ret;
}


/**
 * \brief Waits for the Transfer Complete event.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_transfer_complete(sdio_instance_en id)
{
    sdio_ctx_t *ctx    = get_sdio_ctx(id);
    sdio_status_en ret = SDIO_ERROR_TIMEOUT;
    uint32_t retry     = SDIO_RETRY_TIME;

    while (retry > 0UL) {
        /*Transfer Complete */
        if (true == _FLD2BOOL(SDIO_NORMAL_INT_STAT_R_XFER_COMPLETE,
                             SDIO_NORMAL_INT_STAT_R(ctx->base_addr))) {
            /*Clear the interrupt flag */
            SDIO_NORMAL_INT_STAT_R(ctx->base_addr) = SDIO_XFER_COMPLETE;

            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_WRITE_TIMEOUT_MS);
        retry--;
    }

    return ret;
}

/**
 * \brief Waits for the command line free.
 * \param *baseThe SD host registers structure pointer.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_cmd_line_free(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret      = SDIO_ERROR_CMD_LINE_BUSY;
    uint32_t          retry = SDIO_RETRY_TIME;
    bool     commandInhibit;

    while (retry > 0UL) {
        commandInhibit = _FLD2BOOL(SDIO_PSTATE_REG_CMD_INHIBIT,
                                   SDIO_PSTATE_REG(ctx->base_addr));

        if (false == commandInhibit) {
            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_CMD_TIMEOUT_MS);
        retry--;
    }

    return ret;
}


/**
 * \brief Waits for the data line is not inhibit.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_data_line_no_inhibit(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en ret     = SDIO_ERROR_TIMEOUT;
    uint32_t         retry = SDIO_RETRY_TIME;
    bool       dataInhibit;

    while (retry > 0UL) {
        dataInhibit = _FLD2BOOL(SDIO_PSTATE_REG_CMD_INHIBIT_DAT,
                                SDIO_PSTATE_REG(ctx->base_addr));

        if (false == dataInhibit) {
            ret = SDIO_OK;
            break;
        }

        vTaskDelayUs(SDIO_CMD_TIMEOUT_MS);
        retry--;
    }

    return ret;
}


/**
 * \brief Waits for the data line free.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_poll_data_line_free(sdio_instance_en id)
{
    sdio_ctx_t * ctx = get_sdio_ctx(id);
    sdio_status_en ret      = SDIO_OK;
    uint32_t          retry = SDIO_RETRY_TIME;

    while ((true == _FLD2BOOL(SDIO_PSTATE_REG_DAT_LINE_ACTIVE, SDIO_PSTATE_REG(ctx->base_addr))) &&
           (retry > 0UL)) {
        vTaskDelayUs(SDIO_WRITE_TIMEOUT_MS);
        retry--;
    }

    if (true == _FLD2BOOL(SDIO_PSTATE_REG_DAT_LINE_ACTIVE, SDIO_PSTATE_REG(ctx->base_addr))) {
        ret = SDIO_ERROR_TIMEOUT;
    }

    return ret;
}



/**
 * \brief Writes the command data using a non-DMA data transfer.
 *  This function is blocking (it exits after all data is written).
 * \param id SDIO Instance ID
 * \param *pcmd The pointer to the current command data structure.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_cmd_tx_data(sdio_instance_en id,
                                                   sdio_data_config_t *pcmd)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en     ret;
    uint32_t       blkSize;
    uint32_t        blkCnt;
    uint32_t             i;
    uint32_t         retry;

    blkCnt  = pcmd->numberOfBlock;
    blkSize = pcmd->blockSize;

    while (0UL < blkCnt) {
        /*If interrupts are disabled*/
        if (SDIO_NORMAL_INT_SIGNAL_EN_R(ctx->base_addr) == 0) {
            /*Wait for the Buffer Write ready. */
            ret = sdio_poll_buffer_write_ready(id);

            if (SDIO_OK != ret) {
                break;
            }
        }

        for ( i = blkSize >> 2UL; i != 0UL; i-- ) {
            /*Wait if space is available for writing data. */
            retry = SDIO_RETRY_TIME;
            while ((false == _FLD2BOOL(SDIO_PSTATE_REG_BUF_WR_ENABLE,
                                      SDIO_PSTATE_REG(ctx->base_addr))) &&
                                      (retry > 0UL)) {
                vTaskDelayUs(SDIO_RD_WR_ENABLE_TIMEOUT);
                retry--;
            }

            if (false == _FLD2BOOL(SDIO_PSTATE_REG_BUF_WR_ENABLE,
                                   SDIO_PSTATE_REG(ctx->base_addr))) {
                break;
            }

            /*Write data to the Host buffer. */
            (void)sdio_buffer_write(id, *pcmd->data);
            pcmd->data++;
        }
        blkCnt--;
    }

    /*If interrupts are disabled*/
    if (SDIO_NORMAL_INT_SIGNAL_EN_R(ctx->base_addr) == 0) {
        /* Wait for the Transfer Complete. */
        ret = sdio_poll_transfer_complete(id);
    }

    if (SDIO_OK == ret) {
        /*Check if DAT line is active. */
        ret = sdio_poll_data_line_free(id);
    }

    return ret;
}


/**
 * \brief Sends ACMD6 (Send set bus width command).
 * \param id SDIO Instance ID
 * \param cmdArgument The command argument.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_set_sd_bus_width(sdio_instance_en id,
                                                 uint32_t cmdArgument)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_ACMD6;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_ops_send_app_cmd(id);

    if (SDIO_OK == ret) {
        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /*Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        vTaskDelayUs(SDIO_NCC_MIN_US);
    }

    return ret;
}
/**
 * \brief Sends CMD23 (Sends the Set Block Count command).
 * \param id SDIO Instance ID
 * \param reliableWrite Enables the reliable write.
 * \param blockNum The number of blocks to send.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_set_block_count(sdio_instance_en id,
                                                                   bool reliableWrite,
                                                                   uint32_t blockNum)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;
    uint32_t    cmdArgument;

    cmdArgument = (blockNum & SDIO_CMD23_BLOCKS_NUM_MASK) |
                  (reliableWrite ? (1UL << SDIO_CMD23_RELIABLE_WRITE_POS) : 0UL);

    cmd.commandIndex                 = SDIO_SD_CMD23;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = true;
    cmd.enableIdxCheck               = true;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /*Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}

/**
 * \brief Sends CMD27 (Sends the Program CSD command).
 * \param id SDIO Instance ID
 * \param csd The Card-Specific Data register value.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_program_csd(sdio_instance_en id,uint32_t csd)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en              ret;
    sdio_cmd_config_t           cmd;
    sdio_data_config_t   dataConfig;
    uint32_t                      i;
    uint32_t blkSize = SDIO_CSD_BLOCKS;
    uint32_t csdTepm;

    cmd.commandIndex    	     = SDIO_SD_CMD27;
    cmd.commandArgument 	     = ctx->RCA << SDIO_RCA_SHIFT;
    cmd.dataPresent     	     = true;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType        	     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck  	     = true;
    cmd.enableIdxCheck  	     = true;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    dataConfig.blockSize             = SDIO_CSD_BLOCKS;
    dataConfig.numberOfBlock         = 1UL;
    dataConfig.enableDma             = false;
    dataConfig.autoCommand           = SDIO_AUTO_CMD_NONE;
    dataConfig.read                  = false;
    dataConfig.data                  = ctx->csd;
    dataConfig.dataTimeout           = SDIO_MAX_TIMEOUT;
    dataConfig.enableIntAtBlockGap   = false;
    dataConfig.enReliableWrite       = false;

    /*The CSD register is sent using DAT lines. Initialize a data transfer in Non-DMA mode. */
    (void)sdio_init_data_transfer(id, &dataConfig);

    /*Send the program CSD command (CMD27) */
    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /*Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    if (SDIO_OK == ret) {
        /*Wait when buffer is read ready. */
        ret = sdio_poll_buffer_write_ready(id);

        for (i = (blkSize >> 2UL); i != 0UL; i--) {
            /* The CSD register is sent a using usual data (8-bit width) type of the Data packet
             * format.The usual data (8-bit width) is sent in the LSB (Least Significant Byte)
             * first, MSB (Most Significant Byte) last. The bytes in each sdio_ctx->csd[] element
             * should be reordered and shifted right to one byte.
             */
            csdTepm = ((ctx->csd[i-1UL] & SDIO_CSD_ISBL_MASK) >> SDIO_CSD_ISB_SHIFT) |
                      (ctx->csd[i-1UL] & SDIO_CSD_ISBR_MASK) |
                      ((ctx->csd[i-1UL] & SDIO_CSD_LSB_MASK) << SDIO_CSD_ISB_SHIFT);

            if (i > 1UL) {
                csdTepm |= (ctx->csd[i-2UL] & SDIO_CSD_MSB_MASK);
            } else {
                csdTepm &= ~((1UL << SDIO_CSD_TEMP_WRITE_PROTECT)| /*Clear CSD TMP_WRITE_PROTECT.*/
                             SDIO_CSD_MSB_MASK); 
                csdTepm |= csd; /*Set writable bits of the CSD register. */
            }

            (void)sdio_buffer_write(id, csdTepm);
        }

        /*Wait for the transfer complete */
        ret = sdio_poll_transfer_complete(id);

        if (SDIO_OK == ret) {
            /*Check if the data line is free. */
            ret = sdio_poll_data_line_free(id);
        }
    }

    return ret;
}


/**
 * \brief Reads the command data using a non-DMA data transfer.
 *  This function is blocking (it exits after all data is read).
 * \param id SDIO Instance ID
 * \param *pcmd The pointer to the current command data structure.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_cmd_rx_data(sdio_instance_en id, sdio_data_config_t *pcmd)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_status_en     ret;
    uint32_t       blkSize;
    uint32_t        blkCnt;
    uint32_t             i;
    uint32_t         retry;

    blkCnt  = pcmd->numberOfBlock;
    blkSize = pcmd->blockSize;

    while (blkCnt > 0UL) {

        /*If interrupts are disabled*/
        if (SDIO_NORMAL_INT_SIGNAL_EN_R(ctx->base_addr) == 0) {
            /* Wait for the Buffer Read ready. */
            ret = sdio_poll_buffer_read_ready(id);
            if (SDIO_OK != ret) {
                break;
            }
        }

        for ( i = blkSize >> 2UL; i != 0UL; i-- ) {
            /* Wait if valid data exists in the Host buffer. */
            retry = SDIO_RETRY_TIME;
            while ((false == _FLD2BOOL(SDIO_PSTATE_REG_BUF_RD_ENABLE,
                                      SDIO_PSTATE_REG(ctx->base_addr))) &&
                   (retry > 0UL)) {
                vTaskDelayUs(SDIO_RD_WR_ENABLE_TIMEOUT);
                retry--;
            }

            if (false == _FLD2BOOL(SDIO_PSTATE_REG_BUF_RD_ENABLE,
                                   SDIO_PSTATE_REG(ctx->base_addr))) {
                break;
            }

            /* Read data from the Host buffer. */
            *pcmd->data = sdio_buffer_read(id);
            pcmd->data++;
        }
        blkCnt--;
    }

    /*If interrupts are disabled*/
    if (SDIO_NORMAL_INT_SIGNAL_EN_R(ctx->base_addr) == 0) {
        /* Wait for the Transfer Complete. */
        ret = sdio_poll_transfer_complete(id);
    }

    (void)sdio_poll_cmd_line_free(id);
    (void)sdio_poll_data_line_no_inhibit(id);

    return ret;
}


/**
 * \brief Initializes the specified SDIO host controller. This function typically
 * enables clocks and performs basic register configuration for the SDIO
 * peripheral. This function must be called before any other SDIO function is used.
 * \param id SDIO instance ID.
 * \return sdio_status_en Status code indicating success or the reason for failure.
 */
sdio_status_en sdio_init(sdio_instance_en id){

    sdio_ctx_t *ctx = get_sdio_ctx(id);
    
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }
    
    sdio_status_en ret;
    if((NULL != ctx) && (NULL != ctx->base_addr)) {
        ret = SDIO_OK;
        sdio_soc_init(id);
    }
    return ret;
}


/**
 * \brief Restores the SD Host block registers back to default.
 * \param id SDIO Instance ID
 */
sdio_status_en sdio_deinit(sdio_instance_en id)
{

    sdio_ctx_t *ctx = get_sdio_ctx(id);
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }
    sdio_soc_deinit(id);
    sdio_status_en ret;
    
    /* Check for the NULL pointer. */
    if (NULL != ctx->base_addr) {
        (void)sdio_poll_cmd_line_free(id);
        (void)sdio_poll_data_line_no_inhibit(id);

        ret = sdio_software_reset(id, SDIO_RESET_ALL);
    }

    sdio_disable_card_voltage(id);

    return ret;
}


/**
 * \brief Setting a bit in this register allows for the bit to be active in
 *  the Int status register.
 * \param id SDIO Instance ID
 * \param interrupt The Bit field of which error interrupt status to enable.
 * \return None
 */
void sdio_set_error_interrupt_enable(sdio_instance_en id, uint32_t interrupt)
{
    SDIO_ERROR_INT_STAT_EN_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)interrupt;
}


/**
 * \brief Clears the error interrupt status.
 * \param id SDIO Instance ID
 * \param status The bitmask of statuses to clear.
 * \return None
 */
void sdio_clear_error_interrupt_status(sdio_instance_en id, uint32_t status)
{
    SDIO_ERROR_INT_STAT_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)status;
}


/**
* \brief Sets the bit to be active in the Int status register.
* \param id SDIO Instance ID
* \param interrupt The Bit field of which normal interrupt status to enable.
* \return None
*/
void sdio_set_normal_interrupt_enable(sdio_instance_en id, uint32_t interrupt)
{
    SDIO_NORMAL_INT_STAT_EN_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)interrupt;
}


/**
 * \brief Clears the selected SD host normal status.
 * \param id SDIO Instance ID
 * \param status The bitmask of statuses to clear.
 * \return None
 */
void sdio_clear_normal_interrupt_status(sdio_instance_en id, uint32_t status)
{
    SDIO_NORMAL_INT_STAT_R(SDIO_BASE_ADDR_FROM_ID(id)) = (uint16_t)status;
}

/**
 * \brief Writes 32-bits of data into the write buffer.
 *  Only use this function if not using SD block DMA to transfer data to buffer.
 * \param id SDIO Instance ID
 * \param data Data to be written.
 * \return \ref sdio_status_en
 */
sdio_status_en  sdio_buffer_write(sdio_instance_en id, uint32_t data)
{
    sdio_status_en ret = SDIO_ERROR_INVALID_PARAMETER;

    /*Check for the NULL pointer */
    if ((void*)NULL != (void*)SDIO_BASE_ADDR_FROM_ID(id)) {
        SDIO_BUF_DATA_R(SDIO_BASE_ADDR_FROM_ID(id)) = data;
        ret = SDIO_OK;
    }
    return ret;
}

/**
 * \brief Reads 32-bits of data from the read buffer.
 *  Only use this function if not using SD block DMA to transfer data from buffer.
 * \param id SDIO Instance ID
 * \return uint32_t Data that is being read.
 */
uint32_t  sdio_buffer_read(sdio_instance_en id)
{
    /*Return the Buffer Data Port Register value */
    return SDIO_BUF_DATA_R(SDIO_BASE_ADDR_FROM_ID(id));
}


/**
 * \brief Returns the normal Int Status register.
 * \param id SDIO Instance ID
 * \return uint32_t The Bit mask of the normal Int Status.
 */
uint32_t sdio_get_normal_interrupt_status(sdio_instance_en id)
{
    uint32_t ret;

    ret = (uint32_t)SDIO_NORMAL_INT_STAT_R(SDIO_BASE_ADDR_FROM_ID(id));

    return ret;
}

/**
 * \brief Sets the block size and count.
 * \param id SDIO Instance ID
 * \return None
 */
void sdio_set_block_size_count(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    SDIO_BLOCKSIZE_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                            SDIO_BLOCKSIZE_R(ctx->base_addr),
                                            SDIO_BLOCKSIZE_R_XFER_BLOCK_SIZE,
                                            512UL);

    SDIO_BLOCKCOUNT_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                            SDIO_BLOCKCOUNT_R(ctx->base_addr),
                                            SDIO_BLOCKCOUNT_R_BLOCK_CNT,
                                            1UL);
}

/**
 * \brief Sets the host controller voltage.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */

sdio_status_en sdio_set_host_voltage(sdio_instance_en id)
{
    uint32_t val, voltage = 0xFFFFFFFF;
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_enable_card_voltage(id);

    SDIO_HOST_CTRL2_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                        SDIO_HOST_CTRL2_R_SIGNALING_EN,0UL);
    
    val = _FLD2BOOL(SDIO_CAPABILITIES1_R_VOLT_33, SDIO_CAPABILITIES1_R(ctx->base_addr));

    if(val) {
        SDIO_PWR_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(
            SDIO_PWR_CTRL_R(ctx->base_addr),
            SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD1,
            0x7);
    } else {

        val = _FLD2BOOL(SDIO_CAPABILITIES1_R_VOLT_30, SDIO_CAPABILITIES1_R(ctx->base_addr));

        if(val) {
            SDIO_PWR_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(
                SDIO_PWR_CTRL_R(ctx->base_addr),
                SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD1,
                0x6);
        } else {
            val = _FLD2BOOL(SDIO_CAPABILITIES1_R_VOLT_18, SDIO_CAPABILITIES1_R(ctx->base_addr));

            if(val) {
                SDIO_PWR_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(
                    SDIO_PWR_CTRL_R(ctx->base_addr),
                    SDIO_PWR_CTRL_R_SD_BUS_VOL_VDD1,
                    0x5);
            }
        }
    }

    SDIO_PWR_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(
        SDIO_PWR_CTRL_R(ctx->base_addr),
        SDIO_PWR_CTRL_R_SD_BUS_PWR_VDD1,
        0x1);

    SDIO_TOUT_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(
        SDIO_TOUT_CTRL_R(ctx->base_addr),
        SDIO_TOUT_CTRL_R_TOUT_CNT,
        SDIO_MAX_TIMEOUT);
    
    SDIO_CLK_CTRL_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                            SDIO_CLK_CTRL_R(ctx->base_addr),
                                            SDIO_CLK_CTRL_R_SD_CLK_EN,
                                            1UL);

    return SDIO_OK;
}

/**
 * \brief Initializes a card if it is connected.
 *  After this function is called, the card is in the transfer state.
 * \param id SDIO Instance ID
 * \param *config The pointer to the SD card configuration structure.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */

sdio_status_en sdio_sd_card_init(sdio_instance_en id,
                                           sdio_sd_card_config_t *config)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);    

    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret  		     = SDIO_ERROR_INVALID_PARAMETER;
    sdio_bus_speed_mode_en speedMode = SDIO_BUS_SPEED_DEFAULT;
    uint32_t ocrReg;                                         /*The Operation Condition register*/
    uint32_t cidReg[SDIO_CID_SIZE];                          /*The Device Identification register*/
    uint32_t csdReg[SDIO_CSD_SIZE];                          /*The Card-Specific Data register. */
    uint32_t sdioFlag 			     = 0UL;          /*The IO flag. */
    uint32_t s18aFlag 			     = 0UL;          /*The S18A flag. */
    bool f8Flag 			     = false;        /*The CMD8 flag. */
    bool mpFlag 			     = false;        /*The MEM flag. */

    if ((NULL != ctx->base_addr) && (NULL != config)) {
        /*Wait until the card is stable and check if it is connected. */
            sdio_enable_card_voltage(id);

            SDIO_HOST_CTRL2_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                              SDIO_HOST_CTRL2_R_SIGNALING_EN,0UL);
            
            sdio_set_voltage_signal(SDIO_GPIO_1V8_EN,0);  /*1.8v en pin from expander*/

            /*Set the host bus width to 1 bit. */
            (void)sdio_set_host_bus_width(id, SDIO_BUS_WIDTH_1_BIT);

            /*Change the host SD clock to 400 kHz. */
            (void)sdio_change_clock(id, SDIO_CLK_400K);

            /*Wait until the voltage and clock are stable. */
            vTaskDelay(SDIO_BUS_RAMP_UP_TIME_MS);

            ctx->RCA = 0UL;

            /*Send CMD0 and CMD8 commands. */
            f8Flag = sdio_voltage_check(id);

            /*Set SDHC can be supported. */
            if (f8Flag) {
                ctx->cardCapacity = SDIO_SDHC;
            }

            /*Clear the insert event */
            sdio_normal_reset(id);
            vTaskDelay(1);

            /*Send CMD5 to get IO OCR */
            ret = sdio_io_ocr(id,
                             config->lowVoltageSignaling,
                             &s18aFlag,
                             &sdioFlag,
                             &mpFlag,
                             &ocrReg);

            /*Check if CMD5 has no response or MP = 1.
            *  This means we have a SD memory card or Combo card.
            */
            if (mpFlag || (0UL == sdioFlag)) {
                /*Send ACMD41 */
                ret = sdio_sd_ocr(id,
                                 config->lowVoltageSignaling,
                                 &s18aFlag,
                                 &mpFlag,
                                 f8Flag,
                                 &ocrReg);
            }

            /*Set the card type */
            /*The Ready state. */
            if (SDIO_ERROR_UNUSABLE_CARD != ret) {
                if (true == mpFlag) {
                    if (0UL != sdioFlag) {
                        ctx->cardType = SDIO_COMBO;
                    } else {
                        ctx->cardType = SDIO_SD;
                    }
                } else if (0UL != sdioFlag) {
                    ctx->cardType = SDIO_SDIO;
                } else {
                    /*The unusable card */
                    ret = SDIO_ERROR_UNUSABLE_CARD;

                    ctx->cardType = SDIO_UNUSABLE;
                }

                if (SDIO_ERROR_UNUSABLE_CARD != ret) {
                    if ((1UL == s18aFlag) && (config->lowVoltageSignaling)) {
                        /*Voltage switch (CMD11). */
                        ret =  sdio_ops_voltage_switch(id);

                        /*Initialize again at 3.3 V. */
                        if (SDIO_OK != ret) {
                            SDIO_HOST_CTRL2_R(ctx->base_addr) = _CLR_SET_FLD16U\
                                                                (SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                               SDIO_HOST_CTRL2_R_SIGNALING_EN,0UL);
            
                            sdio_set_voltage_signal(SDIO_GPIO_1V8_EN,0); /*1.8v en pin from expander*/

                            /*Wait until the voltage and clock are stable. */
                            vTaskDelay(SDIO_BUS_RAMP_UP_TIME_MS);

                            /*Send CMD0 and CMD8 commands. */
                            f8Flag = sdio_voltage_check(id);

                            if (0UL < sdioFlag) {
                                /*Send CMD5 to get IO OCR. */
                                ret = sdio_io_ocr(id,
                                                 config->lowVoltageSignaling,
                                                 &s18aFlag,
                                                 &sdioFlag,
                                                 &mpFlag,
                                                 &ocrReg);
                            }

                            if (mpFlag) {
                                /*Send ACMD41 */
                                ret = sdio_sd_ocr(id,
                                                 config->lowVoltageSignaling,
                                                 &s18aFlag,
                                                 &mpFlag,
                                                 f8Flag,
                                                 &ocrReg);
                            }

                            s18aFlag = 0UL;
                        }
                        
                    }

                    if (SDIO_SDIO != ctx->cardType) {
                        /*Get CID (CMD2).  */
                        ret = sdio_get_cid(id, cidReg);

                        vTaskDelayUs(SDIO_NCC_MIN_US);
                    }                                       /*The Identification state. */

                    /*Get RCA (CMD3). */
                    ctx->RCA = sdio_get_rca(id);

                    vTaskDelayUs(SDIO_NCC_MIN_US);
                    /*The stand-by state. */
                    if (SDIO_SDIO != ctx->cardType) {
                        /* Get CSD (CMD9) to save
                         * Max Sector Number in the context.
                         */

                        ret = sdio_get_csd(id, csdReg);

                        if (SDIO_MIN_SDXC_SECTORS <= ctx->maxSectorNum) {
                            ctx->cardCapacity = SDIO_SDXC;
                        }

                        vTaskDelayUs(SDIO_NCC_MIN_US);
                    }
                    /*The Standby state. */
                    if (SDIO_OK == ret) {
                        /*Select the card (CMD7). */
                        ret = sdio_ops_select_card(id);
                    }
                    /*The Transition state. */
                    if ((SDIO_OK == ret) &&
                        (SDIO_SDIO != ctx->cardType)) {
                        /*Set Bus Width (ACMD6). */
                        if (SDIO_BUS_WIDTH_1_BIT != config->busWidth) {
                            ret = sdio_set_bus_width(id, SDIO_BUS_WIDTH_4_BIT);
                            vTaskDelay(SDIO_READ_TIMEOUT_MS);
                        }

                        if (SDIO_OK == ret) {
                            /*Find Highest Supported Bus Speed Mode (CMD6). */
                            speedMode = sdio_find_bus_speed_mode(id, ((bool)s18aFlag &&\
                                                                     config->lowVoltageSignaling));
                            if (config->busSpeed == 1) {
                                LOG_DEBUG(LOG_MOD_SDIO,"Speed getting set to SDR50\n");
                                speedMode = SDIO_BUS_SPEED_SDR50;
                            } else {
                                LOG_DEBUG(LOG_MOD_SDIO,"Default Speed getting set!\n");
                                speedMode = SDIO_BUS_SPEED_DEFAULT;
                            }
                            vTaskDelay(SDIO_READ_TIMEOUT_MS);


                            /*Set Bus Speed Mode (CMD6). */
                            ret = sdio_set_bus_speed_mode(id,speedMode);
                            vTaskDelay(SDIO_READ_TIMEOUT_MS);

                            if (SDIO_OK == ret) {
                                if (config->clockSpeed == 50) {
                                    LOG_DEBUG(LOG_MOD_SDIO,"Clock speed set to 50Mhz!\n");
                                    (void)sdio_change_clock(id, SDIO_CLK_50M);
                                } else if(config->clockSpeed == 25) {
                                    LOG_DEBUG(LOG_MOD_SDIO,"Clock speed set to 25Mhz!\n");
                                    (void)sdio_change_clock(id, SDIO_CLK_25M);
                                } else if(config->clockSpeed == 100) {
                                    LOG_DEBUG(LOG_MOD_SDIO,"Clock speed set to 100Mhz!\n");
                                    (void)sdio_change_clock(id,SDIO_CLK_100M);
                                }
                            }
                            vTaskDelay(SDIO_CLK_RAMP_UP_TIME_MS);
                        }
                    }
                }
            }
        

            *config->rca 	  = ctx->RCA;
            *config->cardType 	  = ctx->cardType;
            *config->cardCapacity = ctx->cardCapacity;
            ctx->busWidth         = config->busWidth;
        
    }
    return ret;
}



/**
 * \brief Reads single- or multiple-block data from the SD card. If DMA is not used
 *  this function blocks until all data is read.
 *  If DMA is used all data is read when the Transfer complete event is set.
 *  It is the user responsibility to check and reset the transfer complete event.
 * \param id SDIO Instance ID
 * \param *config The pointer to the SD card read-write structure.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_sd_card_read(sdio_instance_en id, sdio_write_read_config_t *config)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en     ret  = SDIO_ERROR_INVALID_PARAMETER;
    sdio_cmd_config_t  cmd = {0};
    sdio_data_config_t dataConfig = {0};
    uint32_t           dataAddress;

    uint32_t length; /* The length of data to transfer for a descriptor. */

    if ((NULL != config) && (NULL != config->data)) {
        dataAddress = config->address;
        /* 0 < maxSectorNum check is needed for legacy cards. */
        if (!((0UL < ctx->maxSectorNum) &&
             ((ctx->maxSectorNum - dataAddress) < config->numberOfBlocks))) {
            if (SDIO_SDSC == ctx->cardCapacity) {
                dataAddress = dataAddress << SDIO_SDSC_ADDR_SHIFT;
            }

            if (1UL < config->numberOfBlocks) {
                cmd.commandIndex               = SDIO_SD_CMD18;
                dataConfig.enableIntAtBlockGap = true;
            } else {
                cmd.commandIndex               = SDIO_SD_CMD17;
                dataConfig.enableIntAtBlockGap = false;
            }

            dataConfig.blockSize 	= SDIO_BLOCK_SIZE;
            dataConfig.numberOfBlock    = config->numberOfBlocks;
            if (config->numberOfBlocks > 1UL) {
                dataConfig.blockMode        = true;
            } else {
                dataConfig.blockMode        = false;
            }
            dataConfig.enableDma 	= config->enableDma;
            dataConfig.autoCommand 	= config->autoCommand;
            dataConfig.read             = true;
            dataConfig.dataTimeout 	= config->dataTimeout;
            dataConfig.enReliableWrite  = config->enReliableWrite;

            if ((true == dataConfig.enableDma) && (SDIO_DMA_ADMA2 == ctx->dmaType)) {
                length = SDIO_BLOCK_SIZE * config->numberOfBlocks;

                aDmaDescriptTbl[0] = (1UL << SDIO_ADMA_ATTR_VALID_POS) | /* Attr Valid */
                                     (1UL << SDIO_ADMA_ATTR_END_POS) |   /* Attr End */
                                     (0UL << SDIO_ADMA_ATTR_INT_POS) |   /* Attr Int */
                                     (SDIO_ADMA_TRAN << SDIO_ADMA_ACT_POS) |
                                     (length << SDIO_ADMA_LEN_POS);      /* Len */

#if defined(CORE_NAME_CM55_0)
                aDmaDescriptTbl[1] = (uint32_t)sdio_DTCMRemapAddr(config->data);
                dataConfig.data    = (uint32_t*)sdio_DTCMRemapAddr(&aDmaDescriptTbl[0]);  
                                          /* The address of the ADMA2 descriptor table. */
#else
                aDmaDescriptTbl[1] = (uint32_t)config->data;
                dataConfig.data    = (uint32_t*)&aDmaDescriptTbl[0];
#endif
            } else {
                /* SDMA mode. */
#if defined(CORE_NAME_CM55_0)
                dataConfig.data = (uint32_t*)sdio_DTCMRemapAddr(config->data);
#else
                dataConfig.data = (uint32_t*)config->data;
#endif
            }

            /*Clearing the cache before passing the ADMA Descriptor Table*/            
            cache_clean_addr((uint32_t*)&aDmaDescriptTbl[0], 8);            
            ret = sdio_init_data_transfer(id, &dataConfig);

            if (SDIO_OK == ret) {
                cmd.commandArgument              = dataAddress;
                cmd.dataPresent                  = true;
                cmd.enableAutoResponseErrorCheck = false;
                cmd.respType                     = SDIO_RESPONSE_LEN_48;
                cmd.enableCrcCheck               = true;
                cmd.enableIdxCheck               = true;
                cmd.cmdType                      = SDIO_CMD_NORMAL;

                ret = sdio_send_command(id, &cmd);

                if (SDIO_OK == ret) {
                    /* Wait for the Command Complete event. */
                    ret = sdio_poll_cmd_complete(id);
                }

                if ((SDIO_OK == ret) &&
                    (false == dataConfig.enableDma)) {
                    /* DMA is not used - wait until all data is read. */
                    ret = sdio_cmd_rx_data(id, &dataConfig);
                }
            }
        }
    }

    return ret;
}

/**
 * \brief Writes single- or multiple-block data to the SD card. If DMA is not
 *  used this function blocks until all data is written.
 *  If DMA is used all data is written when the Transfer complete event is set.
 *  It is the user responsibility to check and reset the transfer complete event
 * \param *config
 *     The pointer to the SD card read-write structure.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_sd_card_write(sdio_instance_en id,
                                        sdio_write_read_config_t *config)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id); 
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en   ret   = SDIO_ERROR_INVALID_PARAMETER;
    sdio_cmd_config_t  cmd = {0};
    sdio_data_config_t dataConfig = {0};
    uint32_t          dataAddress;
    uint32_t length;  /* The length of data to transfer for a descriptor. */

    if ((NULL != config) && (NULL != config->data)) {
        dataAddress = config->address;

        /* 0 < maxSectorNum check is needed for legacy cards */
        if (!((0UL < ctx->maxSectorNum) &&
             ((ctx->maxSectorNum - dataAddress) < config->numberOfBlocks))) {
            if (SDIO_SDSC == ctx->cardCapacity) {
                /* The SDSC card uses a byte-unit address, multiply by 512 */
                dataAddress = dataAddress << SDIO_SDSC_ADDR_SHIFT;
            }

            if (1UL < config->numberOfBlocks) {
                cmd.commandIndex = SDIO_SD_CMD25;
                dataConfig.enableIntAtBlockGap = true;
            } else {
                cmd.commandIndex = SDIO_SD_CMD24;
                dataConfig.enableIntAtBlockGap = false;
            }

            dataConfig.blockSize        = SDIO_BLOCK_SIZE;
            dataConfig.numberOfBlock    = config->numberOfBlocks;
            if (config->numberOfBlocks > 1UL) {
                dataConfig.blockMode        = true;
            } else {
                dataConfig.blockMode        = false;
            }
            dataConfig.enableDma        = config->enableDma;
            dataConfig.autoCommand      = config->autoCommand;
            dataConfig.read             = false;
            dataConfig.data             = (uint32_t*)config->data;
            dataConfig.dataTimeout      = config->dataTimeout;
            dataConfig.enReliableWrite  = config->enReliableWrite;

            if ((true == dataConfig.enableDma) &&
                (SDIO_DMA_ADMA2 == ctx->dmaType)) {
                length = SDIO_BLOCK_SIZE * config->numberOfBlocks;

                aDmaDescriptTbl[0] = (1UL << SDIO_ADMA_ATTR_VALID_POS) | /* Attr Valid */
                                     (1UL << SDIO_ADMA_ATTR_END_POS) |   /* Attr End */
                                     (0UL << SDIO_ADMA_ATTR_INT_POS) |   /* Attr Int */
                                     (SDIO_ADMA_TRAN << SDIO_ADMA_ACT_POS) |
                                     (length << SDIO_ADMA_LEN_POS);     /* Len */

#if defined(CORE_NAME_CM55_0)
                aDmaDescriptTbl[1] = (uint32_t)sdio_DTCMRemapAddr(config->data);
                dataConfig.data = (uint32_t*)sdio_DTCMRemapAddr(&aDmaDescriptTbl[0]); 
#else
                aDmaDescriptTbl[1] = (uint32_t)config->data;
                dataConfig.data = (uint32_t*)&aDmaDescriptTbl[0]; 
#endif
            } else {
#if defined(CORE_NAME_CM55_0)
                dataConfig.data = (uint32_t*)sdio_DTCMRemapAddr(config->data);
#else
                dataConfig.data = (uint32_t*)config->data;
#endif
            }
            /*Clearing the cache before passing the ADMA Descriptor Table*/
            cache_clean_addr((uint32_t*)&aDmaDescriptTbl[0], 8);
            ret = sdio_init_data_transfer(id, &dataConfig);

            if (SDIO_OK == ret) {
                cmd.commandArgument              = dataAddress;
                cmd.dataPresent                  = true;
                cmd.enableAutoResponseErrorCheck = false;
                cmd.respType                     = SDIO_RESPONSE_LEN_48;
                cmd.enableCrcCheck               = true;
                cmd.enableIdxCheck               = true;
                cmd.cmdType                      = SDIO_CMD_NORMAL;

                ret = sdio_send_command(id, &cmd);

                if (SDIO_OK == ret) {
                    /* Wait for the Command Complete event. */
                    ret = sdio_poll_cmd_complete(id);
                }

                if ((SDIO_OK == ret) &&
                    (false == dataConfig.enableDma)) {
                    /* DMA is not used - wait until all data is written. */
                    ret = sdio_cmd_tx_data(id, &dataConfig);
                }
            }
        }
    }

    return ret;
}

/**
 * \brief Erases the number block data of the SD card.
 * \param startAddr The address to start erasing from.
 * \param endAddr The address to stop erasing.
 * \param eraseType Specifies the erase type (FULE, DISCARD).
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_sd_card_erase(sdio_instance_en id,
                                        uint32_t startAddr,
                                        uint32_t endAddr,
                                        sdio_erase_type_en eraseType)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en    ret = SDIO_ERROR_INVALID_PARAMETER;
    sdio_cmd_config_t cmd;

    if (NULL != ctx->base_addr) {
        /* Initialize the command parameters */
        cmd.dataPresent                  = false;
        cmd.enableAutoResponseErrorCheck = false;
        cmd.respType                     = SDIO_RESPONSE_LEN_48;
        cmd.enableCrcCheck               = true;
        cmd.enableIdxCheck               = true;
        cmd.cmdType                      = SDIO_CMD_NORMAL;

        /* EraseStartAddr (CMD32) */
        if (SDIO_SDSC == ctx->cardCapacity) {
            /* The SDSC card uses a byte-unit address, multiply by 512 */
            startAddr = startAddr << SDIO_SDSC_ADDR_SHIFT;
        }

        cmd.commandIndex    = SDIO_SD_CMD32;
        cmd.commandArgument = startAddr;

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        if (SDIO_OK != ret) {
            return ret;
        }

        /* EraseEndAddr (CMD33) */
        if (SDIO_SDSC == ctx->cardCapacity) {
            /* The SDSC card uses a byte-unit address, multiply by 512 */
            endAddr = endAddr << SDIO_SDSC_ADDR_SHIFT;
        }

        cmd.commandIndex    = SDIO_SD_CMD33;
        cmd.commandArgument = endAddr;

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        /* Erase (CMD38) */
        cmd.commandIndex = SDIO_SD_CMD38;

        switch (eraseType) {
            case SDIO_ERASE_ERASE:
                cmd.commandArgument = SDIO_ERASE;
                break;
            case SDIO_ERASE_DISCARD:
                cmd.commandArgument = SDIO_SD_DISCARD;
                break;
            case SDIO_ERASE_FULE:
                cmd.commandArgument = SDIO_SD_FULE;
                break;
            default:
                ret = SDIO_ERROR_INVALID_PARAMETER;
                break;
        }

        if (SDIO_OK == ret) {
            ret = sdio_send_command(id, &cmd);
        }
    }

    return ret;
}

/* The commands low level section */


/**
 * \brief Starts sending a command on the SD bus. If the command uses the data lines
 *  sdio_init_data_transfer() must be call first.
 *  This function returns before the command completes.
 *  To determine if the command is done, read the Normal Interrupt Status register
 *  and check the CMD_COMPLETE flag. To determine if the entire transfer is done
 *  check the XFER_COMPLETE flag. Also the interrupt is used and flags are set
 *  on these events in an ISR.
 * \param id SDIO Instance ID
 * \param *config The configuration structure for the command.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_send_command(sdio_instance_en id,
                                              sdio_cmd_config_t const *config)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret      = SDIO_OK;

    if ((NULL != ctx->base_addr) && (NULL != config)) {
        ret = sdio_poll_cmd_line_free(id);
        if (SDIO_OK == ret) {
            if ((true == config->dataPresent) && (SDIO_CMD_ABORT != config->cmdType)) {
                /* Check the DAT line inhibits only commands with the DAT line is used
                * and when the command is not the ABORT type.
                */
                ret = sdio_poll_data_line_no_inhibit(id);
            }

            if (SDIO_OK == ret) {

                uint32_t intStatus;
                intStatus = sdio_get_normal_interrupt_status(id);
                sdio_clear_normal_interrupt_status(id,intStatus);

                uint32_t intError;
                intError = sdio_get_error_interrupt_status(id);
                sdio_clear_error_interrupt_status(id,intError);

                /* Set the commandArgument directly to the hardware register. */
                SDIO_ARGUMENT_R(ctx->base_addr) = config->commandArgument;

                /* Update the command hardware register (the command is sent)
                * according to the spec, this register should be written only once.
                */
                SDIO_CMD_R(ctx->base_addr) = (uint16_t)(_VAL2FLD(SDIO_CMD_R_CMD_TYPE, 0U) |
                                   _VAL2FLD(SDIO_CMD_R_RESP_TYPE_SELECT, 
                                    (uint32_t)config->respType) |
                                   _VAL2FLD(SDIO_CMD_R_CMD_TYPE, (uint32_t)config->cmdType) |
                                   _VAL2FLD(SDIO_CMD_R_DATA_PRESENT_SEL,
                                    ((true == config->dataPresent) ? 1U : 0U)) |
                                   _VAL2FLD(SDIO_CMD_R_CMD_IDX_CHK_ENABLE,
                                    ((true == config->enableIdxCheck) ? 1U : 0U)) |
                                   _VAL2FLD(SDIO_CMD_R_CMD_CRC_CHK_ENABLE,
                                    ((true == config->enableCrcCheck) ? 1U : 0U)) |
                                   _VAL2FLD(SDIO_CMD_R_CMD_INDEX,
                                    config->commandIndex & SDIO_ACMD_OFFSET_MASK));
            }else {
                ret = SDIO_ERROR_DATA_LINE_BUSY;
            }
        } else {
            ret = SDIO_ERROR_CMD_LINE_BUSY;
        }
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}



/**
 * \brief Sends out the SD bus width changing command.
 * \param id SDIO Instance ID
 * \param width The width of the data bus.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_set_bus_width(sdio_instance_en id,
                                              sdio_bus_width_en width)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en    ret = SDIO_OK;
    uint32_t  cmdArgument = 0UL;

    if (NULL != ctx->base_addr) {
        if (SDIO_SD == ctx->cardType) {
            switch (width) {
                case SDIO_BUS_WIDTH_1_BIT:
                    cmdArgument = 0UL;  /* 0 = 1bit */
                    break;
                case SDIO_BUS_WIDTH_4_BIT:
                    cmdArgument = 2UL;  /* 2 = 4bit */
                    break;
                default:
                    ret = SDIO_ERROR_INVALID_PARAMETER;
                    break;
            }

            if (SDIO_OK == ret) {
                ret = sdio_ops_set_sd_bus_width(id, cmdArgument);
            }
        } else if (SDIO_SDIO == ctx->cardType) {
            switch (width) {
                case SDIO_BUS_WIDTH_1_BIT:
                    cmdArgument = 0UL;
                    break;
                case SDIO_BUS_WIDTH_4_BIT:
                    cmdArgument = SDIO_CCCR_BUS_WIDTH_1;
                    break;
                default:
                    ret = SDIO_ERROR_INVALID_PARAMETER;
                    break;
            }

            if (SDIO_OK == ret) {
                ret = sdio_ops_send_io_rw_direct_cmd(id,
                                                1UL,
                                                0UL,
                                                0UL,
                                                SDIO_CCCR_BUS_INTERFACE_CTR,
                                                cmdArgument);
            }
        } else {
           ret = SDIO_ERROR_INVALID_PARAMETER;
        }

        if (SDIO_OK == ret) {
            /* Update the host side setting. */
            ret = sdio_set_host_bus_width(id, width);
        }
    } else {
       ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}



/**
 * \brief Send CMD0 (Go idle).
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_ops_go_idle(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_cmd_config_t cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_CMD0;
    cmd.commandArgument              = 0UL;
    cmd.enableCrcCheck               = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_NONE;
    cmd.enableIdxCheck               = false;
    cmd.dataPresent                  = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}

/**
 * \brief Send CMD11 (Signal Voltage Switch to 1.8 V).
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_voltage_switch(sdio_instance_en id) {
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    (void) ctx;
    sdio_status_en      ret;
    sdio_cmd_config_t   cmd;
    uint32_t         pState;

    /* Voltage switch (CMD11). */
    cmd.commandIndex                 = SDIO_SD_CMD11;
    cmd.commandArgument              = 0UL;
    cmd.enableCrcCheck               = true;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableIdxCheck               = true;
    cmd.dataPresent                  = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    if (SDIO_OK == ret) {
        /* Disable providing the SD Clock. */
        sdio_disable_sd_clk(id);

        pState = sdio_get_present_state(id) & SDIO_PSTATE_REG_DAT_3_0_Msk;

        /* Check DAT[3:0]. */
        if (0UL == pState) {
            SDIO_HOST_CTRL2_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                              SDIO_HOST_CTRL2_R_SIGNALING_EN,1UL);
            
            sdio_set_voltage_signal(SDIO_GPIO_1V8_EN,1); /*1.8v en pin from expander*/

            /* Wait 10 ms to 1.8 voltage regulator to be stable. */
            vTaskDelay(SDIO_1_8_REG_STABLE_TIME_MS);

            /* Check the 1.8V signaling enable. */
            if (true == _FLD2BOOL(SDIO_HOST_CTRL2_R_SIGNALING_EN,
                                  SDIO_HOST_CTRL2_R(ctx->base_addr))) {
                /* Enable providing the SD Clock. */
                sdio_enable_sd_clk(id);

                /* Wait for the stable CLK */
                vTaskDelay(SDIO_CLK_RAMP_UP_TIME_MS);

                pState = sdio_get_present_state(id) & SDIO_PSTATE_REG_DAT_3_0_Msk;

                /* Check DAT[3:0]. */
                if (SDIO_PSTATE_REG_DAT_3_0_Msk != pState) {
                    ret = SDIO_ERROR_UNUSABLE_CARD;
                }
            } else {
                ret = SDIO_ERROR_UNUSABLE_CARD;
            }
        } else {
            ret = SDIO_ERROR_UNUSABLE_CARD;
        }
    }

    return ret;
}

/**
 * \brief Sends CMD52 (Reads/writes 1 byte to the SDIO register).
 * \param id SDIO Instance ID
 * \param rwFlag
 * \param functionNumber
 * \param rawFlag
 * \param registerAddress
 * \param data
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_ops_send_io_rw_direct_cmd(sdio_instance_en id,
                                                uint32_t rwFlag,
                                                uint32_t functionNumber,
                                                uint32_t rawFlag,
                                                uint32_t registerAddress,
                                                uint32_t data)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_cmd_config_t cmd = {0};
    sdio_status_en    ret = SDIO_OK;

    cmd.commandIndex                 = SDIO_SD_CMD52;
    cmd.commandArgument              = ((rwFlag & 0x01UL) << SDIO_CMD52_RWFLAG_POS) |
                                       ((functionNumber & SDIO_CMD52_FUNCT_NUM_MSK) <<\
                                       SDIO_CMD52_FUNCT_NUM_POS) |
                                       ((rawFlag & 0x01UL) << SDIO_CMD52_RAWFLAG_POS) |
                                       ((registerAddress & SDIO_CMD52_REG_ADDR_MSK) <<\
                                        SDIO_CMD52_REG_ADDR_POS) |
                                       (data & SDIO_CMD52_DATA_MSK);
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    SDIO_SDMASA_R(ctx->base_addr) = 0UL; /* No data transfer */
    SDIO_BLOCKSIZE_R(ctx->base_addr) = 0UL;
    SDIO_BLOCKCOUNT_R(ctx->base_addr) = 0UL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /*If interrupts are disabled*/
        if (SDIO_NORMAL_INT_SIGNAL_EN_R(ctx->base_addr) == 0) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
            vTaskDelayUs(SDIO_NCC_MIN_US);
        }
    }

    return ret;
}


/**
 * \brief Sends CMD55 (Sends the application command).
 * If no response of CMD55 received, the card is not the SD card.
 * The CMD55 response may have an error because some SD card does not support the CMD8
 * command.
 *
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_send_app_cmd(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_cmd_config_t cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_CMD55;
    cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = true;
    cmd.enableIdxCheck               = true;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}


/**
* \brief Send CMD7 (Send select card command).
* \param id SDIO Instance ID
* \return \ref sdio_status_en
*/
sdio_status_en sdio_ops_select_card(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_CMD7;
    cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48B;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }
    if (SDIO_OK == ret) {
        vTaskDelayUs(SDIO_NCC_MIN_US);

        /* The R1b response requires sending an optional busy
        * signal to the DAT line. The transfer complete event
        *  should be checked and reset.
        */
        ret = sdio_poll_transfer_complete(id);
    }

    return ret;
}


/**
 * \brief Sends CMD6 (Sends the Switch function command).
 * \param id SDIO Instance ID
 * \param cmdArgument The command argument.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_ops_switch_func(sdio_instance_en id, uint32_t cmdArgument)
{
    sdio_ctx_t * ctx = get_sdio_ctx(id);

    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;

    cmd.commandIndex                 = SDIO_SD_CMD6;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = true;
    cmd.enableIdxCheck               = true;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    return ret;
}


/**
 * \brief Sends CMD6 (Switch Function Command) and parses the 512 bits wide
 *  response on the DAT lines.
 * \param id SDIO Instance ID
 * \param cmdArgument The command argument.
 * \param cardType The type of card.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_sd_card_switch_func(sdio_instance_en id,uint32_t cmdArgument)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_cmd_config_t  cmd;
    sdio_status_en     ret;
    sdio_data_config_t dataConfig;
    uint32_t status[SDIO_SWITCH_STATUS_LEN];
    uint32_t                    response = 0UL;

    cmd.commandIndex                 = SDIO_SD_CMD6;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = true;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = true;
    cmd.enableIdxCheck               = true;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    dataConfig.blockSize             = SDIO_SD_STATUS_BLOCKS;
    dataConfig.numberOfBlock         = 1UL;
    dataConfig.enableDma             = false;
    dataConfig.autoCommand           = SDIO_AUTO_CMD_NONE;
    dataConfig.read                  = true;
    dataConfig.data                  = status;
    dataConfig.dataTimeout           = SDIO_MAX_TIMEOUT;
    dataConfig.enableIntAtBlockGap   = false;
    dataConfig.enReliableWrite       = false;

    if ((ctx->cardType == SDIO_SD) || (ctx->cardType == SDIO_COMBO)) {
        (void)sdio_init_data_transfer(id, &dataConfig);

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
            (void)sdio_get_response(id, (uint32_t *)&response, false);
        }

        if (SDIO_OK == ret) {
            /* Wait for the response on the DAT lines. */
            ret = sdio_cmd_rx_data(id, &dataConfig);
        }

        if (SDIO_OK == ret) {
            /* Parse the response on DAT lines. */
            if ((((status[4] >> 4UL) & 0xFUL) == 0xFUL)   || /* Function group 1 (376-379) */
                ((status[4] & 0xFUL) == 0xFUL)            || /* Function group 2 (380-383) */
                (((status[3] >> 28UL)  & 0xFUL) == 0xFUL) || /* Function group 3 (384-387) */
                (((status[3] >> 24UL) & 0xFUL) == 0xFUL)  || /* Function group 4 (388-391) */
                (((status[3] >> 20UL) & 0xFUL) == 0xFUL)  || /* Function group 5 (392-395) */
                (((status[3] >> 16UL) & 0xFUL) == 0xFUL))    /* Function group 6 (396-399) */
            {
                ret = SDIO_ERROR_INVALID_PARAMETER;
            }
        }

        vTaskDelayUs(SDIO_NCC_MIN_US);
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}


/**
 * \brief Send CMD5 (Send SDIO operation condition command).
 * \param id SDIO Instance ID
 * \param *ocrReg The Operation Condition register (OCR).
 * \param cmdArgument The command argument.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_ops_sdio_send_op_cond(sdio_instance_en id,
                                                           uint32_t *ocrReg,
                                                           uint32_t cmdArgument)
{
    sdio_ctx_t *ctx   = get_sdio_ctx(id);

    sdio_status_en       ret;
    sdio_cmd_config_t    cmd;
    uint32_t  response = 0UL;

    cmd.commandIndex                 = SDIO_SD_CMD5;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    /* Send the SDIO operation condition command (CMD5) */
    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    (void)sdio_get_response(id, (uint32_t *)&response, false);

    *ocrReg = response;

    return ret;
}

/**
* \brief Send ACMD41 (Send SD operation condition command).
* \param id SDIO Instance ID
* \param *ocrReg The Operation Condition register (OCR).
* \param cmdArgument The command argument.
* \return \ref sdio_status_en
*/
__STATIC_INLINE sdio_status_en sdio_ops_sd_send_op_cond(sdio_instance_en id,
                                                  uint32_t *ocrReg,
                                                  uint32_t cmdArgument)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_status_en      ret;
    sdio_cmd_config_t   cmd;
    uint32_t response = 0UL;

    cmd.commandIndex                 = SDIO_SD_ACMD41;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    /* Send the application command (CMD55) */
    ret = sdio_ops_send_app_cmd(id);

    if (SDIO_OK == ret) {
        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        vTaskDelayUs(SDIO_NCC_MIN_US);
        vTaskDelay(1);

        (void)sdio_get_response(id, (uint32_t *)&response, false);

        *ocrReg = response;

        if (0x0UL == cmdArgument) {
            /* Voltage window = 0 */
        } else if (0UL == (response & SDIO_ARG_ACMD41_BUSY)) {
            /* Set an error */
            ret = SDIO_ERROR_OPERATION_IN_PROGRESS;
        } else {
            /* Success */
        }
    }

    return ret;
}

/**
 * \brief Send CMD1 (Send MMC operation condition command).
 * \param id SDIO Instance ID
 * \param *ocrReg The Operation Condition register (OCR).
 * \param cmdArgument The command argument.
 * \return \ref sdio_status_en
 */
__STATIC_INLINE sdio_status_en sdio_mmc_ops_send_op_cond(sdio_instance_en id,
                                                   uint32_t *ocrReg,
                                                   uint32_t cmdArgument)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_cmd_config_t   cmd;
    sdio_status_en      ret;
    uint32_t response = 0UL;

    cmd.commandIndex                 = SDIO_SD_CMD1;
    cmd.commandArgument              = cmdArgument;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48; /* R3 response */
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    ret = sdio_send_command(id, &cmd);

    if (SDIO_OK == ret) {
        /* Wait for the Command Complete event. */
        ret = sdio_poll_cmd_complete(id);
    }

    vTaskDelayUs(SDIO_NCC_MIN_US);

    /* Get the OCR register */
    (void)sdio_get_response(id, (uint32_t *)&response, false);

    *ocrReg = response;

    if (SDIO_OCR_BUSY_BIT != (SDIO_OCR_BUSY_BIT & response)) {
        ret = SDIO_ERROR_OPERATION_IN_PROGRESS;
    }

    return ret;
}

/**
 * \brief Changes the Host controller SD clock.
 * \param id SDIO Instance ID
 * \param frequency The frequency in Hz.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_change_clock(sdio_instance_en id, uint32_t frequency)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    sdio_status_en ret      = SDIO_ERROR_INVALID_PARAMETER;
    uint32_t    clkDiv;
    uint32_t     clockInput = SDIO_PERI_FREQUENCY;

    if (NULL != ctx->base_addr) {
        clkDiv = (clockInput / frequency) >> 1UL;
        sdio_disable_sd_clk(id);
        ret = sdio_set_sd_clk_div(id, (uint16_t)clkDiv);
        sdio_enable_sd_clk(id);
    }

    return ret;
}



/**
 * \brief Initializes the SD host module.
 * \param id SDIO Instance ID
 * \param config The SD host module configuration.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_config(sdio_instance_en id,
                      const sdio_config_t *config)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret     = SDIO_OK;

    /* Check for the NULL pointer. */
    if ((NULL != ctx->base_addr) && (NULL != config)) {
        ret = sdio_software_reset(id,SDIO_RESET_ALL );
        SDIO_XFER_MODE_R(ctx->base_addr) = 0U;

        ctx->dmaType  = config->dmaType;

        /* Select ADMA or not. */
        SDIO_HOST_CTRL1_R(ctx->base_addr) = (uint8_t)_CLR_SET_FLD8U(
                                                                SDIO_HOST_CTRL1_R(ctx->base_addr),
                                                                SDIO_HOST_CTRL1_R_DMA_SEL,
                                                                config->dmaType);

        /* Set the data timeout to the max. */
        SDIO_TOUT_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(SDIO_TOUT_CTRL_R(ctx->base_addr),
                                                                SDIO_TOUT_CTRL_R_TOUT_CNT,  
                                                                SDIO_MAX_TIMEOUT);

        /* Enable all statuses. */
        sdio_set_normal_interrupt_enable(id, SDIO_NORMAL_INT_MSK);
        sdio_set_error_interrupt_enable(id, SDIO_ERROR_INT_MSK);

        /* Enable Host Version 4. */
        SDIO_HOST_CTRL2_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                                                SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                                SDIO_HOST_CTRL2_R_HOST_VER4_ENABLE,
                                                                1U);

#if !(defined SDHC_RETENTION_PRESENT && (SDHC_RETENTION_PRESENT == 0))
        /* Wait for the Host stable voltage. */
        vTaskDelay(SDIO_SUPPLY_RAMP_UP_TIME_MS);
#endif

        /* Reset normal events. */
        sdio_normal_reset(id);
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}



/** 
 * \brief Calling this function causes abortion of the currently executing command with
 *  data. It doesn't issue a reset, that is the users responsibility.
 * \param id SDIO Instance ID
 * \return \ref sdio_status_en
 */
sdio_status_en  sdio_abort_transfer(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t   cmd;
    sdio_status_en     ret = SDIO_ERROR_INVALID_PARAMETER;
    uint32_t      response = 0UL;
    uint32_t          retry;

    /* Check for the NULL pointer. */
    if (NULL != ctx->base_addr) {
        /* Check the card - Memory or SDIO? */
        if (SDIO_SDIO == ctx->cardType) {
            ret = sdio_ops_send_io_rw_direct_cmd(id,
                                            1UL,
                                            0UL,
                                            0UL,
                                            SDIO_CCCR_IO_ABORT,
                                            1UL);
        } else {
            cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
            cmd.dataPresent                  = false;
            cmd.enableAutoResponseErrorCheck = false;
            cmd.enableCrcCheck               = true;
            cmd.enableIdxCheck               = true;

            /* Issue CMD12. */
            cmd.respType     = SDIO_RESPONSE_LEN_48B;
            cmd.commandIndex = SDIO_SD_CMD12;
            cmd.cmdType      = SDIO_CMD_ABORT;
            ret              = sdio_send_command(id, &cmd);

            if (SDIO_OK == ret) {
                /* Wait for the Command Complete event. */
                ret = sdio_poll_cmd_complete(id);
            }

            if (SDIO_OK == ret) {
                vTaskDelayUs(SDIO_NCC_MIN_US);

                ret   = SDIO_ERROR_TIMEOUT;
                retry = SDIO_RETRY_TIME;

                /* Waiting for DAT0 deassertion in scope of R1b response */
                while (retry > 0UL) {
                    /* Command Complete */
                    if ((sdio_get_present_state(id) & SDIO_DAT_0_Msk) == SDIO_DAT_0_Msk) {
                        ret = SDIO_OK;
                        break;
                    }

                    vTaskDelayUs(SDIO_CMD_TIMEOUT_MS);
                    retry--;
                }
            }

            if (SDIO_OK != ret) {
                return ret;
            }

            vTaskDelayUs(SDIO_NCC_MIN_US);

            sdio_error_reset(id);

            /* Issue CMD13. */
            cmd.respType     = SDIO_RESPONSE_LEN_48;
            cmd.commandIndex = SDIO_SD_CMD13;
            cmd.cmdType      = SDIO_CMD_NORMAL;
            ret              = sdio_send_command(id, &cmd);

            if (SDIO_OK == ret) {
                /* Wait for the Command Complete event. */
                ret = sdio_poll_cmd_complete(id);
            }

            if (SDIO_OK != ret) {
                return ret;
            }

            vTaskDelayUs(SDIO_NCC_MIN_US);

            /* Get R1 */
            (void)sdio_get_response(id, (uint32_t *)&response, false);

            /* Check if the card is in the transition state. */
            if ((SDIO_CARD_TRAN << SDIO_CMD13_CURRENT_STATE) !=
                (response & SDIO_CMD13_CURRENT_STATE_MSK)) {
                /* Issue CMD12 */
                cmd.respType     = SDIO_RESPONSE_LEN_48B;
                cmd.commandIndex = SDIO_SD_CMD12;
                cmd.cmdType      = SDIO_CMD_ABORT;
                ret              = sdio_send_command(id, &cmd);

                if (SDIO_OK == ret) {
                    /* Wait for the Command Complete event. */
                    ret = sdio_poll_cmd_complete(id);
                }

                if (SDIO_OK == ret) {
                    vTaskDelayUs(SDIO_NCC_MIN_US);

                    ret   = SDIO_ERROR_TIMEOUT;
                    retry = SDIO_RETRY_TIME;

                    /* Waiting for DAT0 deassertion in scope of R1b response */
                    while (retry > 0UL) {
                        /* Command Complete */
                        if ((sdio_get_present_state(id) & SDIO_DAT_0_Msk) == SDIO_DAT_0_Msk) {
                            ret = SDIO_OK;
                            break;
                        }

                        vTaskDelayUs(SDIO_CMD_TIMEOUT_MS);
                        retry--;
                    }
                }

                if (SDIO_OK != ret) {
                    return ret;
                }

                vTaskDelayUs(SDIO_NCC_MIN_US);

                sdio_error_reset(id);

                /* Issue CMD13. */
                cmd.respType     = SDIO_RESPONSE_LEN_48;
                cmd.commandIndex = SDIO_SD_CMD13;
                cmd.cmdType      = SDIO_CMD_NORMAL;
                ret              = sdio_send_command(id, &cmd);

                if (SDIO_OK == ret) {
                    /* Wait for the Command Complete event. */
                    ret = sdio_poll_cmd_complete(id);
                }
                if (SDIO_OK == ret) {
                    vTaskDelayUs(SDIO_NCC_MIN_US);

                    /* Get R1. */
                    (void)sdio_get_response(id, (uint32_t *)&response, false);

                    /* Check if the card is in the transition state. */
                    if ((SDIO_CARD_TRAN << SDIO_CMD13_CURRENT_STATE) !=
                        (response & SDIO_CMD13_CURRENT_STATE_MSK))
                    {
                       ret = SDIO_ERROR;
                    }
                }
            }
        }
        uint32_t intStatus;
        intStatus = sdio_get_normal_interrupt_status(id);
        sdio_clear_normal_interrupt_status(id,intStatus);

        uint32_t intError;
        intError = sdio_get_error_interrupt_status(id);
        sdio_clear_error_interrupt_status(id,intError);
        sdio_software_reset(id,SDIO_RESET_ALL);
    }

    return ret;
}



/**
 * \brief Write protects the blocks of data from the SD card.
 *  This function should only be called after Sdio_SDCard_Init().
 * \param id SDIO Instance ID
 * \param writeProtect sdio_write_protect_en.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_write_protect(sdio_instance_en id,sdio_write_protect_en writeProtect)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret     = SDIO_OK;
    uint32_t         csdReg;

    /* Check for the NULL pointer. */
    if (NULL != ctx->base_addr) {
        switch (writeProtect) {
            case SDIO_PERMANENT:
                csdReg = 1UL << SDIO_CSD_PERM_WRITE_PROTECT;
                break;
            case SDIO_ENABLE_TEMPORARY:
                csdReg = 1UL << SDIO_CSD_TEMP_WRITE_PROTECT;
                break;
            case SDIO_DISABLE_TEMPORARY:
                csdReg = 0UL;
                break;
            default:
                ret = SDIO_ERROR_INVALID_PARAMETER;
                break;
        }

        if (SDIO_OK == ret) {
            ret = sdio_ops_program_csd(id, csdReg);
        }
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}



/**
 * \brief Returns the card status.
 * \param id SDIO Instance ID
 * \return uint32_t
 * The card status (the result of the CMD13 command). To get the details of
 * card status, "AND" returned value with \ref sdio_en_r1_response_t.
 */
uint32_t sdio_get_card_status(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t cmd;
    sdio_status_en     ret = SDIO_ERROR_INVALID_PARAMETER;
    uint32_t      response = 0UL;
    uint32_t        status = (1UL << SDIO_CMD13_ERROR);

    /* Check for the NULL pointer. */
    if (NULL != ctx->base_addr) {
        cmd.commandIndex                 = SDIO_SD_CMD13;
        cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
        cmd.dataPresent                  = false;
        cmd.enableAutoResponseErrorCheck = false;
        cmd.respType                     = SDIO_RESPONSE_LEN_48;
        cmd.enableCrcCheck               = true;
        cmd.enableIdxCheck               = true;
        cmd.cmdType                      = SDIO_CMD_NORMAL;

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        if (SDIO_OK == ret) {
            (void)sdio_get_response(id, (uint32_t *)&response, false);
            status = response;
        } else {
            status = (1UL << SDIO_CMD13_ERROR);
        }
    }

    return status;
}


/**
 * \brief Reads the Operating Condition Register (OCR) register from the card.
 * \param id SDIO Instance ID
 * \param ocrReg  Pointer to a variable where the OCR register value will be stored.
 * \return uint32_t The OCR register.
 */
uint32_t sdio_get_ocr(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    uint32_t ocrReg = 0UL;

    if (SDIO_SD == ctx->cardType) {
        (void)sdio_ops_sd_send_op_cond(id, &ocrReg, 0UL);
    } else if ((SDIO_SDIO == ctx->cardType) ||
             (SDIO_COMBO == ctx->cardType)) {
        (void)sdio_ops_sdio_send_op_cond(id, &ocrReg, 0UL);
    } else {
        /* Invalid card. */
    }
    return ocrReg;
}



/**
 * \brief Returns the Card Identification Register (CID) contents.
 * \param id SDIO Instance ID
 * \param cid The pointer to where to store the CID register.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_get_cid(sdio_instance_en id,
                                         uint32_t *cid)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t cmd;
    sdio_status_en ret = SDIO_ERROR_INVALID_PARAMETER;
    uint32_t  i;
    uint32_t  response[SDIO_RESPONSE_SIZE] = { 0UL };

    /* Check for the NULL pointer */
    if ((NULL != ctx->base_addr) && (NULL != cid)) {
        cmd.commandIndex                 = SDIO_SD_CMD2;
        cmd.commandArgument              = 0UL;
        cmd.dataPresent                  = false;
        cmd.enableAutoResponseErrorCheck = false;
        cmd.respType                     = SDIO_RESPONSE_LEN_136;
        cmd.enableCrcCheck               = true;
        cmd.enableIdxCheck               = false;
        cmd.cmdType                      = SDIO_CMD_NORMAL;

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        if (SDIO_OK == ret) {
            (void)sdio_get_response(id, (uint32_t *)response, true);

            /* Get CID from the response. */
            for ( i = 0UL; i < SDIO_CID_SIZE; i++ ) {
                cid[i] = *((uint32_t *)(response + i));
            }
        }
    }

    return ret;
}



/**
 * \brief Returns the Card Specific Data (CSD) register contents.
 * \param id SDIO Instance ID
 * \param *csd The pointer to where to store the CSD register.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_get_csd(sdio_instance_en id,
                                         uint32_t *csd)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t cmd;
    sdio_status_en ret = SDIO_ERROR_INVALID_PARAMETER;

    uint32_t    response[SDIO_RESPONSE_SIZE] = { 0UL };
    uint32_t    numSector;
    uint32_t    cSize;
    uint32_t    cSizeMult;
    uint32_t    readBlLen;

    /* Check for the NULL pointer */
    if ((NULL != ctx->base_addr) && (NULL != csd)) {
        cmd.commandIndex                 = SDIO_SD_CMD9;
        cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
        cmd.dataPresent                  = false;
        cmd.enableAutoResponseErrorCheck = false;
        cmd.respType                     = SDIO_RESPONSE_LEN_136;
        cmd.enableCrcCheck               = true;
        cmd.enableIdxCheck               = false;
        cmd.cmdType                      = SDIO_CMD_NORMAL;

        ret = sdio_send_command(id, &cmd);

        if (SDIO_OK == ret) {
            /* Wait for the Command Complete event. */
            ret = sdio_poll_cmd_complete(id);
        }

        if (ret == SDIO_OK) {
            (void)sdio_get_response(id, (uint32_t *)response, true);

            (void)memcpy(csd, response, sizeof(response));
            (void)memcpy(ctx->csd, response, sizeof(response));

            if ((SDIO_SDHC == ctx->cardCapacity) ||
                (SDIO_SDXC == ctx->cardCapacity)) /* High/Ext. Capacity (CSD version 2.0) */
            {
                cSize = (response[1] & SDIO_CSD_V2_C_SIZE_MASK) >>
                         SDIO_CSD_V2_C_SIZE_POS;

                numSector = (cSize + 1UL) << SDIO_CSD_V2_SECTOR_MULT;
            } else {
                cSize =  (response[2] & SDIO_CSD_V1_C_SIZE_MSB_MASK) <<
                         SDIO_CSD_V1_C_SIZE_MSB_MULT;    /* C_SIZE3 */
                cSize +=((response[1] & SDIO_CSD_V1_C_SIZE_ISB_MASK) >>
                         SDIO_CSD_V1_C_SIZE_ISB_POS) <<
                         SDIO_CSD_V1_C_SIZE_ISB_MULT;    /* C_SIZE2 */
                cSize += (response[1] & SDIO_CSD_V1_C_SIZE_LSB_MASK) >>
                          SDIO_CSD_V1_C_SIZE_LSB_POS;    /* C_SIZE1 */

                cSizeMult = ((response[1] & SDIO_CSD_V1_C_SIZE_MULT_MASK) >>
                             SDIO_CSD_V1_C_SIZE_MULT_POS);

                readBlLen = (response[2] & SDIO_CSD_V1_READ_BL_LEN_MASK) >>
                             SDIO_CSD_V1_READ_BL_LEN_POS; /* READ_BL_LEN */

                numSector = (cSize + 1UL) << (cSizeMult + 2UL);

                if (SDIO_CSD_V1_BL_LEN_1024 == readBlLen) {
                    numSector *= SDIO_CSD_V1_1024_SECT_FACTOR;
                } else if (SDIO_CSD_V1_BL_LEN_2048 == readBlLen) {
                    numSector *= SDIO_CSD_V1_2048_SECT_FACTOR;
                } else {
                    /* Block length = 512 bytes (readBlLen = 9u) */
                }
            }

            ctx->maxSectorNum = numSector;
        }
    }

    return ret;
}



/**
 * \brief Reads the Relative Card Address (RCA) register from the card.
 * \param id SDIO Instance ID
 * \return uint32_t The RCA register.
 */
uint32_t sdio_get_rca(sdio_instance_en id)
{
    sdio_ctx_t *ctx= get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t cmd;
    uint32_t response = 0UL;

    cmd.commandIndex                 = SDIO_SD_CMD3;
    cmd.commandArgument              = 0UL;
    cmd.dataPresent                  = false;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType                     = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck               = false;
    cmd.enableIdxCheck               = false;
    cmd.cmdType                      = SDIO_CMD_NORMAL;

    (void)sdio_send_command(id, &cmd);

    /* Wait for the Command Complete event. */
    (void)sdio_poll_cmd_complete(id);

    vTaskDelayUs(SDIO_NCC_MIN_US);

    (void)sdio_get_response(id, (uint32_t *)&response, false);

    return (response >> SDIO_RCA_SHIFT);
}



/**
 * \brief Returns the SD Card Configuration Register (SCR) Register contents.
 * \param id SDIO Instance ID
 * \param *scr The pointer to where to store the SCR register.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_get_scr(sdio_instance_en id,
                                         uint32_t *scr)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_cmd_config_t cmd;
    sdio_status_en  ret = SDIO_ERROR_INVALID_PARAMETER;
    sdio_data_config_t dataConfig;

    /* Check for the NULL pointer */
    if ((NULL != ctx->base_addr) && (NULL != scr)) {
        ret = sdio_ops_send_app_cmd(id);
        if (SDIO_OK == ret) {
            cmd.commandIndex                 = SDIO_SD_ACMD51;
            cmd.commandArgument              = ctx->RCA << SDIO_RCA_SHIFT;
            cmd.dataPresent                  = true;
            cmd.enableAutoResponseErrorCheck = false;
            cmd.respType                     = SDIO_RESPONSE_LEN_48B;
            cmd.enableCrcCheck               = true;
            cmd.enableIdxCheck               = true;
            cmd.cmdType                      = SDIO_CMD_NORMAL;

            dataConfig.blockSize             = SDIO_SCR_BLOCKS;
            dataConfig.numberOfBlock         = 1UL;
            dataConfig.enableDma             = false;
            dataConfig.autoCommand           = SDIO_AUTO_CMD_NONE;
            dataConfig.read                  = true;
            dataConfig.data                  = (uint32_t *)scr;
            dataConfig.dataTimeout           = SDIO_MAX_TIMEOUT;
            dataConfig.enableIntAtBlockGap   = false;
            dataConfig.enReliableWrite       = false;

            (void)sdio_init_data_transfer(id, &dataConfig);

            ret = sdio_send_command(id, &cmd);

            if (SDIO_OK == ret) {
                /* Wait for the Command Complete event. */
                ret = sdio_poll_cmd_complete(id);
            }

            if (SDIO_OK == ret) {
                ret = sdio_cmd_rx_data(id, &dataConfig);
            }
        }
    }

    return ret;
}



/**
 * \brief Checks for error event and resets it. Then resets the CMD line.
 * \param id SDIO Instance ID
 * \return None
 */
__STATIC_INLINE void sdio_error_reset(sdio_instance_en id)
{
    uint32_t intError; /* The error events mask. */
    sdio_status_en ret;

    intError = sdio_get_error_interrupt_status(id);

    /* Check the error event. */
    if (0UL < intError) {
        /* Clear the error event. */
        sdio_clear_error_interrupt_status(id, intError);

        ret = sdio_software_reset(id, SDIO_RESET_CMD_LINE);
    }
}



/**
* \brief Checks for a normal event and resets it.
* \param id SDIO Instance ID
* \return None
*/
__STATIC_INLINE void sdio_normal_reset(sdio_instance_en id)
{

    uint32_t intNormal; /* The normal events mask. */

    intNormal = sdio_get_normal_interrupt_status(id);

    /* Check the normal event. */
    if (0UL < intNormal) {
        /* Clear the normal event. */
        sdio_clear_normal_interrupt_status(id, intNormal);
    }
}

/**
* \brief Enables the SD host block.
* \param id SDIO Instance ID
* \return \ref sdio_status_en
*/
sdio_status_en sdio_enable(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    uint32_t retry = SDIO_RETRY_TIME;

    if (ctx->base_addr != NULL) {
        /* Enable the Internal clock. */
        SDIO_CLK_CTRL_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                                                SDIO_CLK_CTRL_R(ctx->base_addr),
                                                                SDIO_CLK_CTRL_R_INTERNAL_CLK_EN,
                                                                1UL);

        while (!(_FLD2BOOL(SDIO_CLK_CTRL_R_INTERNAL_CLK_STABLE,SDIO_CLK_CTRL_R(ctx->base_addr)))
                    && (retry > 0UL)) {
            vTaskDelayUs(SDIO_INT_CLK_STABLE_TIMEOUT_MS);
            retry--;
        }
        if (retry == 0) {
            return SDIO_ERROR_TIMEOUT;
        }
    }
    return SDIO_OK;
}

/**
* \brief Disables the SD host block.
* \param id SDIO Instance ID
* \return \ref sdio_status_en
*/
sdio_status_en sdio_disable(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    if (ctx->base_addr != NULL) {
        sdio_disable_sd_clk(id);
        SDIO_CLK_CTRL_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                               SDIO_CLK_CTRL_R(ctx->base_addr),
                                               SDIO_CLK_CTRL_R_INTERNAL_CLK_EN,
                                               0UL);
    }
    return SDIO_OK;
}

/**
 * \brief Changes the speed of the SD bus. This function should be called along
 *  with \ref sdio_set_host_speed_mode to configure the bus correctly.
 * \param id SDIO Instance ID
 * \param clkDiv The clock divider for the SD clock.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_set_sd_clk_div(sdio_instance_en id, uint16_t clkDiv)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    int i=0;
    sdio_status_en ret     = SDIO_ERROR_INVALID_PARAMETER;

    /* Check for the NULL pointer */
    if (NULL != ctx->base_addr) {

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_INTERNAL_CLK_EN,
                                                0);

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_FREQ_SEL,
                                                clkDiv);

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_UPPER_FREQ_SEL,
                                                (clkDiv>>8));
                                                                    
        vTaskDelayUs(SDIO_3_PERIODS_US); /* Wait for at least 3 card clock periods */

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_FREQ_SEL,
                                                clkDiv);

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_UPPER_FREQ_SEL,
                                                (clkDiv>>8));

        SDIO_CLK_CTRL_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_CLK_CTRL_R(ctx->base_addr),
                                                SDIO_CLK_CTRL_R_INTERNAL_CLK_EN,
                                                1);

        do {
            vTaskDelayUs(SDIO_INT_CLK_STABLE_TIMEOUT_MS);
            i++;
        } while ((!(_FLD2BOOL(SDIO_CLK_CTRL_R_INTERNAL_CLK_STABLE,
                             SDIO_CLK_CTRL_R(ctx->base_addr))))&&(i<150));

        if(i>=150)
            ret = SDIO_ERROR_TIMEOUT;
        else
            ret = SDIO_OK;
    }

    return ret;
}

/**
 * \brief Returns the state of the write protect switch on the SD card.
 * \param id SDIO Instance ID
 * \return bool true - the write protect is set, false - the write protect is not set.
 */
__WEAK bool sdio_is_wp_set(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    if (ctx->supports_wp == true) {
        return _FLD2BOOL(SDIO_PSTATE_REG_WR_PROTECT_SW_LVL, 
                        SDIO_PSTATE_REG(SDIO_BASE_ADDR_FROM_ID(id)));
    } else {
        return false;
    }
}



/**
 * \brief Only changes the bus width on the host side.
 *  It doesn't change the bus width on the card side.
 *  To change the bus width on the card, call sdio_set_bus_width().
 * \param id SDIO Instance ID
 * \param width The width of the data bus.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_set_host_bus_width(sdio_instance_en id, sdio_bus_width_en width)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret = SDIO_ERROR_INVALID_PARAMETER;

    /* Check for the NULL pointer */
    if (NULL != ctx->base_addr) {

        SDIO_HOST_CTRL1_R(ctx->base_addr) = _CLR_SET_FLD16U(
                                               SDIO_HOST_CTRL1_R(ctx->base_addr),
                                               SDIO_HOST_CTRL1_R_EXT_DAT_XFER,
                                               0U);

        SDIO_HOST_CTRL1_R(ctx->base_addr) = _CLR_SET_FLD16U(
                                               SDIO_HOST_CTRL1_R(ctx->base_addr),
                                               SDIO_HOST_CTRL1_R_DAT_XFER_WIDTH,
                                               (SDIO_BUS_WIDTH_4_BIT == width) ? 1U : 0U);

        ret = SDIO_OK;
    }

    return ret;
}



/**
 * \brief Only updates the host register to indicate bus speed mode and the general
 *  purpose output register to select card clock input and output delay.
 *  This function doesn't change the speed on the bus, or change anything
 *  in the card.
 * \param id SDIO Instance ID
 * \param speedMode Bus Speed mode.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_set_host_speed_mode(sdio_instance_en id,
                                                  sdio_bus_speed_mode_en speedMode)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret      = SDIO_OK;
    uint32_t ultraHighSpeed = 0UL;

    /* Check for the NULL pointer */
    if (NULL != ctx->base_addr) {
        /* UHS Mode Select */
        switch (speedMode) {
            case SDIO_BUS_SPEED_DEFAULT:
            case SDIO_BUS_SPEED_SDR12_5:
                ultraHighSpeed = SDIO_SDR12_SPEED; /* Max clock = 25 MHz */
                break;
            case SDIO_BUS_SPEED_SDR25:
            case SDIO_BUS_SPEED_HIGHSPEED:
                ultraHighSpeed = SDIO_SDR25_SPEED; /* Max clock = 50 MHz */
                break;
            case SDIO_BUS_SPEED_SDR50:
                ultraHighSpeed = SDIO_SDR50_SPEED; /* Max clock = 100 MHz */
                break;
            default:
                ret = SDIO_ERROR_INVALID_PARAMETER;
                break;
        }

        if (SDIO_ERROR_INVALID_PARAMETER != ret) {
            SDIO_HOST_CTRL1_R(ctx->base_addr) = (uint8_t)_CLR_SET_FLD8U(
                                               SDIO_HOST_CTRL1_R(ctx->base_addr),
                                               SDIO_HOST_CTRL1_R_HIGH_SPEED_EN,
                                            ((SDIO_BUS_SPEED_HIGHSPEED == speedMode) ? 1UL : 0UL));

            SDIO_HOST_CTRL2_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                                SDIO_HOST_CTRL2_R(ctx->base_addr),
                                                SDIO_HOST_CTRL2_R_UHS_MODE_SEL,
                                                ultraHighSpeed);
        }
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}



/**
 * \brief Negotiates with the card to change the bus speed mode of the card
 *  and the host. It doesn't change the SD clock frequency that must be done
 *  separately.
 * \param id SDIO Instance ID
 * \param speedMode Bus speed mode.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_set_bus_speed_mode(sdio_instance_en id,
                                                  sdio_bus_speed_mode_en speedMode)
{
    sdio_ctx_t *ctx  = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en  ret     = SDIO_OK;
    uint32_t highSpeedValue = SDIO_DEFAULT_SPEED;
    uint32_t cmdArgument    = 0UL;
    uint32_t response[SDIO_RESPONSE_SIZE] = { 0UL };

    /* Check for the NULL pointer */
    if (NULL != ctx->base_addr) {
        /* 1. Does the card support memory? */
        if ((SDIO_SD == ctx->cardType) ||
            (SDIO_COMBO == ctx->cardType)) {
            /* 2. Change Bus Speed Mode: Issue CMD6 with mode 1 */
            switch (speedMode) {
                case SDIO_BUS_SPEED_DEFAULT:
                case SDIO_BUS_SPEED_SDR12_5:
                    highSpeedValue = SDIO_SDR12_SPEED; /* Max clock = 25 MHz */
                    break;
                case SDIO_BUS_SPEED_SDR25:
                case SDIO_BUS_SPEED_HIGHSPEED:
                    highSpeedValue = SDIO_SDR25_SPEED; /* Max clock = 50 MHz */
                    break;
                case SDIO_BUS_SPEED_SDR50:
                    highSpeedValue = SDIO_SDR50_SPEED; /* Max clock = 100 MHz */
                    break;
                default:
                    ret = SDIO_ERROR_INVALID_PARAMETER;
                    break;
            }

            if (SDIO_OK == ret) {
                if ((SDIO_SD == ctx->cardType) ||
                    (SDIO_COMBO == ctx->cardType)) {
                    /* Set the mode bit to 1 and select the default function */
                    cmdArgument = (1UL << SDIO_SWITCH_FUNCTION_BIT);

                    /* Set the High Speed/SDR25 bit */
                    cmdArgument |= highSpeedValue & 0xFUL;

                    /* Send CMD6 and parse response */
                    ret = sdio_sd_card_switch_func(id, cmdArgument);
                }
            }
        }

        /* 5. Is SDIO Supported? */
        if ((SDIO_SDIO == ctx->cardType) ||
            (SDIO_COMBO == ctx->cardType)) {
            /* 6. Change Bus Speed Mode: Set EHS or BSS[2:0] in CCCR */
            ret = sdio_ops_send_io_rw_direct_cmd(id,
                                            0UL,
                                            0UL,
                                            0UL,
                                            SDIO_CCCR_SPEED_CONTROL,
                                            0UL);

            (void)sdio_get_response(id, (uint32_t *)response, false);

            /* Check the SHS bit - the High Speed mode operation ability  */
            if (0UL != (response[0] & SDIO_CCCR_SPEED_SHS_MASK)) {
                switch (speedMode) {
                    case SDIO_BUS_SPEED_DEFAULT:
                    case SDIO_BUS_SPEED_SDR12_5:
                        /* BSS0 = 0, BSS1 = 0  */
                        break;
                    case SDIO_BUS_SPEED_SDR25:
                    case SDIO_BUS_SPEED_HIGHSPEED:
                        response[0] |= SDIO_CCCR_SPEED_BSS0_MASK;
                        break;
                    case SDIO_BUS_SPEED_SDR50:
                        response[0] |= SDIO_CCCR_SPEED_BSS1_MASK;
                        break;
                    default:
                        ret = SDIO_ERROR_INVALID_PARAMETER;
                        break;
                }

                /* Set the EHS bit to enable High Speed mode */
                if (SDIO_OK == ret) {
                    highSpeedValue = response[0] & (SDIO_CCCR_SPEED_BSS0_MASK |
                                             SDIO_CCCR_SPEED_BSS1_MASK |
                                             SDIO_CCCR_SPEED_SHS_MASK);

                    ret = sdio_ops_send_io_rw_direct_cmd(id,
                                                    1UL,
                                                    0UL,
                                                    0UL,
                                                    SDIO_CCCR_SPEED_CONTROL,
                                                    response[0]);

                    (void)sdio_get_response(id, (uint32_t *)response, false);

                    response[0] = response[0] & (SDIO_CCCR_SPEED_BSS0_MASK |
                                   SDIO_CCCR_SPEED_BSS1_MASK |
                                   SDIO_CCCR_SPEED_SHS_MASK);

                    if(highSpeedValue != response[0]) {
                        ret = SDIO_ERROR_UNINITIALIZED;
                    }
                }
            } else {
                /* The card can operate in High Speed mode only. */
            }
        }

        /* 3 and 7. Bus Speed Mode changed Successfully  */
        if (SDIO_OK == ret) {
            /* 4 and 8. Set the same bus speed mode in the host controller */
            ret = sdio_set_host_speed_mode(id, speedMode);
        }
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}

/**
 * \brief Negotiates with the card to find the highest supported bus speed mode
 *  of the card.
 * \param id SDIO Instance ID
 * \param lowVoltageSignaling Support for 1.8V signaling in card and host.
 * \param cardType The type of card.
 * \return \ref sdio_bus_speed_mode_en
 */
__STATIC_INLINE sdio_bus_speed_mode_en sdio_find_bus_speed_mode(sdio_instance_en id,
                                                  bool lowVoltageSignaling)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    sdio_cmd_config_t  cmd;
    sdio_data_config_t dataConfig;
    uint32_t status[SDIO_SWITCH_STATUS_LEN];
    sdio_status_en  ret = SDIO_OK;
    sdio_bus_speed_mode_en speedMode = SDIO_BUS_SPEED_DEFAULT;

    cmd.commandIndex    = SDIO_SD_CMD6;
    cmd.commandArgument = 0x0UL;
    cmd.dataPresent     = true;
    cmd.enableAutoResponseErrorCheck = false;
    cmd.respType        = SDIO_RESPONSE_LEN_48;
    cmd.enableCrcCheck  = true;
    cmd.enableIdxCheck  = true;
    cmd.cmdType         = SDIO_CMD_NORMAL;

    dataConfig.blockSize           = SDIO_SD_STATUS_BLOCKS;
    dataConfig.numberOfBlock       = 1UL;
    dataConfig.enableDma           = false;
    dataConfig.autoCommand         = SDIO_AUTO_CMD_NONE;
    dataConfig.read                = true;
    dataConfig.data                = status;
    dataConfig.dataTimeout         = SDIO_MAX_TIMEOUT;
    dataConfig.enableIntAtBlockGap = false;
    dataConfig.enReliableWrite     = false;

    /* Check for the NULL pointer */
    if (NULL != ctx->base_addr) {
        if ((ctx->cardType == SDIO_SD) || (ctx->cardType == SDIO_COMBO)) {
            (void)sdio_init_data_transfer(id, &dataConfig);

            ret = sdio_send_command(id, &cmd);

            if (SDIO_OK == ret) {
                /* Wait for the Command Complete event. */
                ret = sdio_poll_cmd_complete(id);
            }

            if (SDIO_OK == ret) {
                /* Wait for the response on the DAT lines. */
                ret = sdio_cmd_rx_data(id, &dataConfig);
            }

            if (SDIO_OK == ret) {
                /* Parse the response on DAT lines and assign bus.speed mode */
                /* Bit 402 refers to SDR50 support in 512 bit SD status  */
                if ((bool)(status[3] & 0x00002000UL)) {
                    speedMode = SDIO_BUS_SPEED_SDR50;
                    /* Bit 401 refers to SDR25/High-Speed support in 512 bit SD status */
                } else if ((bool)(status[3] & 0x00004000UL)) {
                    if (lowVoltageSignaling) {
                        speedMode = SDIO_BUS_SPEED_SDR25;
                    } else {
                        speedMode = SDIO_BUS_SPEED_HIGHSPEED;
                    }
                    /* Bit 400 refers to SDR12_5/Default support in 512 bit SD status */
                } else if ((bool)(status[3] & 0x00008000UL)) {
                    if (lowVoltageSignaling) {
                        speedMode = SDIO_BUS_SPEED_SDR12_5;
                    } else {
                        speedMode = SDIO_BUS_SPEED_DEFAULT;
                    }
                } else {
                    speedMode = SDIO_BUS_SPEED_DEFAULT;
                }
            }

        vTaskDelayUs(SDIO_NCC_MIN_US);
        }
    }

    return speedMode;
}



/**
 * \brief with the SD card to change the bus signaling level to 1.8V.
 *  After this function is called, the card is in the ready state.
 * \param id SDIO Instance ID
 * \param enable18VSignal If true, use the 1.8V signaling, false - use the 3.3V signaling.
 * \return \ref sdio_status_en
 */ 

sdio_status_en sdio_sel_bus_voltage(sdio_instance_en id,
                                                bool enable18VSignal)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret;
    uint32_t  ocrReg;               /* The Operation Condition register. */
    uint32_t  s18aFlag  = 0UL;      /* The S18A flag. */
    bool      f8Flag    = false;    /* The CMD8 flag. */
    bool      mpFlag    = false;    /* The MEM flag. */

    ctx->RCA = 0UL;

    /* Send CMD0 and CMD8 commands. */
    f8Flag = sdio_voltage_check(id);

    /* Clear the insert event */
    sdio_normal_reset(id);

    /* Send ACMD41 */
    ret = sdio_sd_ocr(id,
                    enable18VSignal,
                    &s18aFlag,
                    &mpFlag,
                    f8Flag,
                    &ocrReg);

    if ((SDIO_OK == ret) && (enable18VSignal) && (1UL == s18aFlag)) {
        /* Voltage switch (CMD11). */
        ret = sdio_ops_voltage_switch(id);
    }

    return ret;
}


/**
 * \brief Sets the card_if_pwr_en pin high.
 *  This pin can be used to enable a voltage regulator used to power the card.
 * \param id SDIO Instance ID
 * \return None
 */
__WEAK void sdio_enable_card_voltage(sdio_instance_en id)
{
    if (id == SDIO1) {
        sdio_set_voltage_signal(SDIO_GPIO_3V3_EN_SDIO1,1); /*3.3v en pin from expander*/ 
    } else if (id == SDIO0) {
        sdio_set_voltage_signal(SDIO_GPIO_3V3_EN_SDIO0,1); /*3.3v en pin from expander*/ 
    }
}

/**
 * \brief Sets the card_if_pwr_en pin low.
 *  This pin can be used to disable a voltage regulator used to power the card.
 * \param id SDIO Instance ID
 * \return None
 */ 
__WEAK void sdio_disable_card_voltage(sdio_instance_en id)
{
    if (id == SDIO1) {
        sdio_set_voltage_signal(SDIO_GPIO_3V3_EN_SDIO1,0); /*3.3v en pin from expander*/ 
    } else if (id == SDIO0) {
        sdio_set_voltage_signal(SDIO_GPIO_3V3_EN_SDIO0,0); /*3.3v en pin from expander*/ 
    }
}

/**
 * \brief This function reads the response register from the last completed command.
 * \param id SDIO Instance ID
 * \param *responsePtr The pointer to response data.
 * \param largeResponse If true, the response is 136 bits, false - 32 bits.
 * \return \ref sdio_status_en
 */
sdio_status_en  sdio_get_response(sdio_instance_en id, uint32_t *responsePtr, bool largeResponse)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en  ret    = SDIO_ERROR_INVALID_PARAMETER;
    volatile uint32_t const *responseBaseAddr;
    uint8_t i;
    uint8_t responseLength = (true == largeResponse) ? SDIO_RESPONSE_SIZE : 1U;

    if ((NULL != ctx->base_addr) &&
        (NULL != responsePtr)) {
        /* Get the Response Register 0 address */
        responseBaseAddr = &SDIO_RESP01_R(ctx->base_addr);

        /* Read the largeResponse Response registers values */
        for (i = 0U; i < responseLength; i++) {
            *responsePtr = *responseBaseAddr;
            responsePtr++;
            responseBaseAddr++;
        }

        ret = SDIO_OK;
    }

    return ret;
}

/**
 * \brief Initializes the SD block for a data transfer. It does not start a transfer.
 *  To start a transfer call sdio_send_command() after calling this function.
 *  If DMA is not used for data transfer, the buffer needs to be filled
 *  with data first if this is a write.
 * \param id SDIO Instance ID
 * \param dataConfig The pointer to the data transfer configuration structure.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_init_data_transfer(sdio_instance_en id,
                                                   sdio_data_config_t const *dataConfig)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret     = SDIO_ERROR_TIMEOUT;
    uint32_t  retry        = SDIO_RETRY_TIME;
    uint32_t  dmaMode;
    uint32_t  transferMode = 0UL;

    if ((NULL != ctx->base_addr) && (NULL != dataConfig) && (NULL != dataConfig->data)) {
        while (retry > 0UL) {
            if((!_FLD2BOOL(SDIO_PSTATE_REG_CMD_INHIBIT, SDIO_PSTATE_REG(ctx->base_addr))) && \
                (!_FLD2BOOL(SDIO_PSTATE_REG_CMD_INHIBIT_DAT, SDIO_PSTATE_REG(ctx->base_addr))))
            {
                ret = SDIO_OK;
                dmaMode = _FLD2VAL(SDIO_HOST_CTRL1_R_DMA_SEL, SDIO_HOST_CTRL1_R(ctx->base_addr));

                SDIO_BLOCKSIZE_R(ctx->base_addr) = 0U;
                SDIO_XFER_MODE_R(ctx->base_addr) = 0U;

                if (dataConfig->enableDma) {
                    if ((uint32_t)SDIO_DMA_SDMA == dmaMode) {
                        /* Set 512K bytes SDMA Buffer Boundary. */
                        SDIO_BLOCKSIZE_R(ctx->base_addr) = _CLR_SET_FLD16U(
                                                             SDIO_BLOCKSIZE_R(ctx->base_addr),
                                                             SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY,
                                                             SDIO_SDMA_BUF_BYTES_512K);

                        if (true == _FLD2BOOL(SDIO_HOST_CTRL2_R_HOST_VER4_ENABLE, 
                                              SDIO_HOST_CTRL2_R(ctx->base_addr))) {
                            /* The data address. */
                            SDIO_ADMA_SA_LOW_R(ctx->base_addr) = (uint32_t)dataConfig->data;

                            /* Set the block count. */
                            SDIO_SDMASA_R(ctx->base_addr) = dataConfig->numberOfBlock;
                        } else {
                            /* The data address. */
                            SDIO_SDMASA_R(ctx->base_addr) = (uint32_t)dataConfig->data;
                        }
                    } else {
                        /* The data address. */
#if (CONFIG_SDIO_HOST_DMA_TYPE == 0) /* SDMA */
                        SDIO_ADMA_SA_LOW_R(ctx->base_addr) = (uint32_t)dataConfig->data;
#else
                        sdio_sd_setupADMA(id, dataConfig->read, dataConfig->byteCnt, (unsigned int*)dataConfig->data);

                        SDIO_BLOCKSIZE_R(ctx->base_addr) = _CLR_SET_FLD16U(
                            SDIO_BLOCKSIZE_R(ctx->base_addr),
                            SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY,
                            SDIO_SDMA_BUF_BYTES_512K);

                        SDIO_SDMASA_R(ctx->base_addr) = (uint32_t)dataConfig->data;
#endif
                    }
                } else {
                    /* Set the block count. */
                    SDIO_SDMASA_R(ctx->base_addr) = 0;

                    SDIO_BLOCKSIZE_R(ctx->base_addr) = _CLR_SET_FLD16U(
                        SDIO_BLOCKSIZE_R(ctx->base_addr),
                        SDIO_BLOCKSIZE_R_SDMA_BUF_BDARY,
                        0);
                }

                /* Set the block size. */
                SDIO_BLOCKSIZE_R(ctx->base_addr) = _CLR_SET_FLD16U(SDIO_BLOCKSIZE_R(ctx->base_addr),
                                                SDIO_BLOCKSIZE_R_XFER_BLOCK_SIZE,
                                                dataConfig->blockSize);

                /* Set the block count. */
                SDIO_BLOCKCOUNT_R(ctx->base_addr) = (uint16_t)dataConfig->numberOfBlock;


                /* Set a multi- or single-block transfer.*/
                transferMode = _BOOL2FLD(SDIO_XFER_MODE_R_MULTI_BLK_SEL, 
                                         (1U < dataConfig->numberOfBlock));

                /* Set the data transfer direction. */
                transferMode |= _BOOL2FLD(SDIO_XFER_MODE_R_DATA_XFER_DIR, dataConfig->read);

                /* Set the block count enable. */
                if( dataConfig->blockMode ) {
                    transferMode |= SDIO_XFER_MODE_R_BLOCK_COUNT_ENABLE_Msk;
                }

                /* Enable the DMA or not. */
                transferMode |= _BOOL2FLD(SDIO_XFER_MODE_R_DMA_ENABLE, dataConfig->enableDma);

                /* Set an interrupt at the block gap. */
                SDIO_BGAP_CTRL_R(ctx->base_addr) = (uint8_t)_CLR_SET_FLD8U(
                                                SDIO_BGAP_CTRL_R(ctx->base_addr),
                                                SDIO_BGAP_CTRL_R_INT_AT_BGAP,
                                                ((dataConfig->enableIntAtBlockGap) ? 1UL : 0UL));

                /* Set the data timeout (Base clock*2^27). */
                SDIO_TOUT_CTRL_R(ctx->base_addr) = _CLR_SET_FLD8U(SDIO_TOUT_CTRL_R(ctx->base_addr),
                                                                        SDIO_TOUT_CTRL_R_TOUT_CNT,
                                                                        dataConfig->dataTimeout);

                /* The reliable write setting. */
                if (dataConfig->enReliableWrite) {
                    ret = sdio_ops_set_block_count(id,
                                                dataConfig->enReliableWrite,
                                                dataConfig->numberOfBlock);
                }

                /* The auto-command setting. */
                switch (dataConfig->autoCommand) {
                    case SDIO_AUTO_CMD_NONE:
                        transferMode |= _VAL2FLD(SDIO_XFER_MODE_R_AUTO_CMD_ENABLE, 0UL);
                        break;
                    case SDIO_AUTO_CMD_12:
                        transferMode |= _VAL2FLD(SDIO_XFER_MODE_R_AUTO_CMD_ENABLE, 1UL);
                        break;
                    case SDIO_AUTO_CMD_23:
                        transferMode |= _VAL2FLD(SDIO_XFER_MODE_R_AUTO_CMD_ENABLE, 2UL);
                        break;
                    case SDIO_AUTO_CMD_AUTO:
                        transferMode |= _VAL2FLD(SDIO_XFER_MODE_R_AUTO_CMD_ENABLE, 3UL);
                        break;
                    default:
                        ret = SDIO_ERROR_INVALID_PARAMETER;
                        break;
                }

                SDIO_XFER_MODE_R(ctx->base_addr) = (uint16_t)transferMode;

                break;
            }
            retry--;
        }
    }

    return ret;
}

/**
 * \brief Checks to see if a card is currently connected.
 * \param id SDIO Instance ID
 * \return bool
 *     true - the card is connected, false - the card is removed (not connected).
 */
__WEAK bool sdio_is_card_connected(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    if (ctx->supports_cd == true) {
        uint32_t timeout_ms = 10000; /* e.g., 10ms timeout */ 
        while (!_FLD2BOOL(SDIO_PSTATE_REG_CARD_STABLE, SDIO_PSTATE_REG(ctx->base_addr))) {
            if (--timeout_ms == 0) {
                return false; /* Card didn't stabilize in time */ 
            }
            vTaskDelayUs(1);
        }

        return _FLD2BOOL(SDIO_PSTATE_REG_CARD_INSERTED, SDIO_PSTATE_REG(ctx->base_addr));
    } else {
        return false;
    }
}

/**
 * \brief Issues the software reset command to the SD card.
 * \param id SDIO Instance ID
 * \param reset The reset type.
 */
sdio_status_en sdio_software_reset(sdio_instance_en id, sdio_reset_en reset)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }
    uint32_t timeout_ms;

    switch (reset) {
        case SDIO_RESET_DATALINE:
            SDIO_SW_RST_R(ctx->base_addr) = (uint8_t)_VAL2FLD(SDIO_SW_RST_R_SW_RST_DAT, 1UL);
            vTaskDelayUs(SDIO_3_PERIODS_US);

            timeout_ms = 10000;  /* 10 ms timeout */ 
            while (_FLD2BOOL(SDIO_SW_RST_R_SW_RST_DAT, SDIO_SW_RST_R(ctx->base_addr))) {
                if (--timeout_ms == 0)
                    return SDIO_ERROR_TIMEOUT;
                vTaskDelayUs(1);
            }
            break;

        case SDIO_RESET_CMD_LINE:
            SDIO_SW_RST_R(ctx->base_addr) = (uint8_t)_VAL2FLD(SDIO_SW_RST_R_SW_RST_CMD, 1UL);
            vTaskDelayUs(SDIO_3_PERIODS_US);

            timeout_ms = 10000;
            while (_FLD2BOOL(SDIO_SW_RST_R_SW_RST_CMD, SDIO_SW_RST_R(ctx->base_addr))) {
                if (--timeout_ms == 0)
                    return SDIO_ERROR_TIMEOUT;
                vTaskDelayUs(1);
            }
            break;

        case SDIO_RESET_ALL:
            SDIO_CLK_CTRL_R(ctx->base_addr) = 0U;
            vTaskDelayUs(SDIO_3_PERIODS_US);

            SDIO_SW_RST_R(ctx->base_addr) = (uint8_t)_VAL2FLD(SDIO_SW_RST_R_SW_RST_ALL, 1UL);

            timeout_ms = 10000;
            while (_FLD2BOOL(SDIO_SW_RST_R_SW_RST_ALL, SDIO_SW_RST_R(ctx->base_addr))) {
                if (--timeout_ms == 0)
                    return SDIO_ERROR_TIMEOUT;
                vTaskDelayUs(1);
            }

            SDIO_CLK_CTRL_R(ctx->base_addr) = (uint16_t)_CLR_SET_FLD16U(
                                                  SDIO_CLK_CTRL_R(ctx->base_addr),
                                                  SDIO_CLK_CTRL_R_INTERNAL_CLK_EN,
                                                  1UL);

            timeout_ms = 10000;
            while (!_FLD2BOOL(SDIO_CLK_CTRL_R_INTERNAL_CLK_STABLE, SDIO_CLK_CTRL_R(ctx->base_addr))) {
                if (--timeout_ms == 0) {
                    return SDIO_ERROR_TIMEOUT;
                }
                vTaskDelayUs(1);
            }

            break;

        default:
            return SDIO_ERROR_INVALID_PARAMETER;
    }

    return SDIO_OK;
}

/**
 * \brief Returns the values of the present state register.
 * \param id SDIO Instance ID
 * \return The value of the present state register.
 */
uint32_t sdio_get_present_state(sdio_instance_en id)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);

    uint32_t ret;

    ret = SDIO_PSTATE_REG(ctx->base_addr);

    return ret;
}
 
/**
 * \brief Returns the Block count in SD Card.
 * \param id SDIO Instance ID
 * \param *block_count The pointer to store the block_count.
 * \return \ref sdio_status_en
 */
sdio_status_en sdio_get_block_count(sdio_instance_en id,uint32_t *block_count)
{
    sdio_ctx_t *ctx = get_sdio_ctx(id);
        
    if (!ctx) {
        return SDIO_ERROR_INVALID_PARAMETER;
    }

    sdio_status_en ret     = SDIO_OK;

    /* Check for the NULL pointer */
    if ((NULL != ctx->base_addr) && (NULL != block_count)) {
        if ((SDIO_SD == ctx->cardType)) {
            *block_count = ctx->maxSectorNum;
        }
    } else {
        ret = SDIO_ERROR_INVALID_PARAMETER;
    }

    return ret;
}
