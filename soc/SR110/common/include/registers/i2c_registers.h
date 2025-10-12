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

#ifndef _I2C_REGISTERS_H_
#define _I2C_REGISTERS_H_

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include <stdint.h>
#include "syna_device.h"

/**
* \addtogroup group_i2c_driver_register
* \{
* Driver for the I2C peripheral
*
* The I2C driver contains the register definition and their structures
*
*/

/*******************************************************************************
*                               Register Definition
*******************************************************************************/

/**
 * \addtogroup group_i2c_register_definition
 * \{
 * \brief Register Definition for I²C driver
 */

/**
 * \brief Structure defining I²C driver registers.
 */
typedef struct
{ 
    __IO uint32_t IC_CON;                          /* 0x00 */
    __IO uint32_t IC_TAR;                          /* 0x04 */
    __IO uint32_t IC_SAR;                          /* 0x8  */
    __IO uint32_t RSVD_1;                          /* reserved */
    __IO uint32_t IC_DATA_CMD;                     /* 0x10 */
    __IO uint32_t IC_SS_SCL_HCNT;                  /* 0x14 */
    __IO uint32_t IC_SS_SCL_LCNT;                  /* 0x18 */
    __IO uint32_t IC_FS_SCL_HCNT;                  /* 0x1c */
    __IO uint32_t IC_FS_SCL_LCNT;                  /* 0x20 */
    __IO uint32_t RSVD_2[2];                       /* reserved */
    __I  uint32_t IC_INTR_STAT;                    /* 0x2c */
    __IO uint32_t IC_INTR_MASK;                    /* 0x30 */
    __I  uint32_t IC_RAW_INTR_STAT;                /* 0x34 */
    __IO uint32_t IC_RX_TL;                        /* 0x38 */
    __IO uint32_t IC_TX_TL;                        /* 0x3c */
    __I  uint32_t IC_CLR_INTR;                     /* 0x40 */
    __I  uint32_t IC_CLR_RX_UNDER;                 /* 0x44 */
    __I  uint32_t IC_CLR_RX_OVER;                  /* 0x48 */
    __I  uint32_t IC_CLR_TX_OVER;                  /* 0x4c */
    __I  uint32_t IC_CLR_RD_REQ;                   /* 0x50 */
    __I  uint32_t IC_CLR_TX_ABRT;                  /* 0x54 */
    __I  uint32_t IC_CLR_RX_DONE;                  /* 0x58 */
    __I  uint32_t IC_CLR_ACTIVITY;                 /* 0x5c */
    __I  uint32_t IC_CLR_STOP_DET;                 /* 0x60 */
    __I  uint32_t IC_CLR_START_DET;                /* 0x64 */
    __IO uint32_t IC_CLR_GEN_CALL;                 /* 0x68 */
    __IO uint32_t IC_ENABLE;                       /* 0x6c */
    __I  uint32_t IC_STATUS;                       /* 0x70 */
    __I  uint32_t IC_TXFLR;                        /* 0x74 */
    __I  uint32_t IC_RXFLR;                        /* 0x78 */
    __IO uint32_t IC_SDA_HOLD;                     /* 0x7c */
    __I  uint32_t IC_TX_ABRT_SOURCE;               /* 0x80 */
    __IO uint32_t RSVD_3;                          /* reserved */
    __IO uint32_t IC_DMA_CR;                       /* 0x88 */
    __IO uint32_t IC_DMA_TDLR;                     /* 0x8c */
    __IO uint32_t IC_DMA_RDLR;                     /* 0x90 */
    __IO uint32_t IC_SDA_SETUP;                    /* 0x94 */
    __IO uint32_t IC_ACK_GENERAL_CALL;             /* 0x98 */
    __I  uint32_t IC_ENABLE_STATUS;                /* 0x9c */
    __IO uint32_t IC_FS_SPKLEN;                    /* 0xa0 */
    __IO uint32_t RSVD_4;                          /* reserved */
    __I  uint32_t IC_CLR_RESTART_DET;              /* 0xa8 */
    __IO uint32_t IC_SCL_STUCK_AT_LOW_TIMEOUT;     /* 0xac */
    __IO uint32_t IC_SDA_STUCK_AT_LOW_TIMEOUT;     /* 0xb0 */
    __I  uint32_t IC_CLR_SCL_STUCK_DET;            /* 0xb4 */
    __IO uint32_t RSVD_5[14];                      /* reserved */
    __IO uint32_t REG_TIMEOUT_RST;                 /* 0xf0 */
    __I  uint32_t IC_COMP_PARAM_1;                 /* 0xf4 */
    __I  uint32_t IC_COMP_VERSION;                 /* 0xf8 */
    __I  uint32_t IC_COMP_TYPE;                    /* 0xfc */
} I2C_REG_Type;
/** \} group_i2c_register_definition */
/************************************************************************
                            I2C Register
*************************************************************************/

/**
 * \addtogroup group_i2c_register_access
 * \{
 * \brief Register Access for I2C driver
 */
#define IC_CON(base)                          (((I2C_REG_Type *)(base))->IC_CON)
#define IC_TAR(base)                          (((I2C_REG_Type *)(base))->IC_TAR)
#define IC_SAR(base)                          (((I2C_REG_Type *)(base))->IC_SAR)
#define IC_DATA_CMD(base)                     (((I2C_REG_Type *)(base))->IC_DATA_CMD)
#define IC_SS_SCL_HCNT(base)                  (((I2C_REG_Type *)(base))->IC_SS_SCL_HCNT)
#define IC_SS_SCL_LCNT(base)                  (((I2C_REG_Type *)(base))->IC_SS_SCL_LCNT)
#define IC_FS_SCL_HCNT(base)                  (((I2C_REG_Type *)(base))->IC_FS_SCL_HCNT)
#define IC_FS_SCL_LCNT(base)                  (((I2C_REG_Type *)(base))->IC_FS_SCL_LCNT)
#define IC_INTR_STAT(base)                    (((I2C_REG_Type *)(base))->IC_INTR_STAT)
#define IC_INTR_MASK(base)                    (((I2C_REG_Type *)(base))->IC_INTR_MASK)
#define IC_RAW_INTR_STAT(base)                (((I2C_REG_Type *)(base))->IC_RAW_INTR_STAT)
#define IC_RX_TL(base)                        (((I2C_REG_Type *)(base))->IC_RX_TL)
#define IC_TX_TL(base)                        (((I2C_REG_Type *)(base))->IC_TX_TL)
#define IC_CLR_INTR(base)                     (((I2C_REG_Type *)(base))->IC_CLR_INTR)
#define IC_CLR_RX_UNDER(base)                 (((I2C_REG_Type *)(base))->IC_CLR_RX_UNDER)
#define IC_CLR_RX_OVER(base)                  (((I2C_REG_Type *)(base))->IC_CLR_RX_OVER)
#define IC_CLR_TX_OVER(base)                  (((I2C_REG_Type *)(base))->IC_CLR_TX_OVER)
#define IC_CLR_RD_REQ(base)                   (((I2C_REG_Type *)(base))->IC_CLR_RD_REQ)
#define IC_CLR_TX_ABRT(base)                  (((I2C_REG_Type *)(base))->IC_CLR_TX_ABRT)
#define IC_CLR_RX_DONE(base)                  (((I2C_REG_Type *)(base))->IC_CLR_RX_DONE)
#define IC_CLR_ACTIVITY(base)                 (((I2C_REG_Type *)(base))->IC_CLR_ACTIVITY)
#define IC_CLR_STOP_DET(base)                 (((I2C_REG_Type *)(base))->IC_CLR_STOP_DET)
#define IC_CLR_START_DET(base)                (((I2C_REG_Type *)(base))->IC_CLR_START_DET)
#define IC_CLR_GEN_CALL(base)                 (((I2C_REG_Type *)(base))->IC_CLR_GEN_CALL)
#define IC_ENABLE(base)                       (((I2C_REG_Type *)(base))->IC_ENABLE)
#define IC_STATUS(base)                       (((I2C_REG_Type *)(base))->IC_STATUS)
#define IC_TXFLR(base)                        (((I2C_REG_Type *)(base))->IC_TXFLR)
#define IC_RXFLR(base)                        (((I2C_REG_Type *)(base))->IC_RXFLR)
#define IC_SDA_HOLD(base)                     (((I2C_REG_Type *)(base))->IC_SDA_HOLD)
#define IC_TX_ABRT_SOURCE(base)               (((I2C_REG_Type *)(base))->IC_TX_ABRT_SOURCE)
#define IC_DMA_CR(base)                       (((I2C_REG_Type *)(base))->IC_DMA_CR)
#define IC_DMA_TDLR(base)                     (((I2C_REG_Type *)(base))->IC_DMA_TDLR)
#define IC_DMA_RDLR(base)                     (((I2C_REG_Type *)(base))->IC_DMA_RDLR)
#define IC_SDA_SETUP(base)                    (((I2C_REG_Type *)(base))->IC_SDA_SETUP)
#define IC_ACK_GENERAL_CALL(base)             (((I2C_REG_Type *)(base))->IC_ACK_GENERAL_CALL)
#define IC_ENABLE_STATUS(base)                (((I2C_REG_Type *)(base))->IC_ENABLE_STATUS)
#define IC_FS_SPKLEN(base)                    (((I2C_REG_Type *)(base))->IC_FS_SPKLEN)
#define IC_CLR_RESTART_DET(base)              (((I2C_REG_Type *)(base))->IC_CLR_RESTART_DET)
#define IC_SCL_STUCK_AT_LOW_TIMEOUT(base)     (((I2C_REG_Type *)(base))->IC_SCL_STUCK_AT_LOW_TIMEOUT)
#define IC_SDA_STUCK_AT_LOW_TIMEOUT(base)     (((I2C_REG_Type *)(base))->IC_SDA_STUCK_AT_LOW_TIMEOUT)
#define IC_CLR_SCL_STUCK_DET(base)            (((I2C_REG_Type *)(base))->IC_CLR_SCL_STUCK_DET)
#define REG_TIMEOUT_RST(base)                 (((I2C_REG_Type *)(base))->REG_TIMEOUT_RST)
#define IC_COMP_PARAM_1(base)                 (((I2C_REG_Type *)(base))->IC_COMP_PARAM_1)
#define IC_COMP_VERSION(base)                 (((I2C_REG_Type *)(base))->IC_COMP_VERSION)
#define IC_COMP_TYPE(base)                    (((I2C_REG_Type *)(base))->IC_COMP_TYPE)
/** \} group_i2c_register_access */


/* Register IC_CON */
#define I2C_IC_CON_OFFSET                                                          0x0
#define I2C_IC_CON_SIZE                                                            32
#define I2C_IC_CON_RESET                                                           0x1c

/* Fields for register IC_CON */

/* Field RSVD_IC_CON_2 definitions */
#define I2C_IC_CON__RSVD_IC_CON_2_POS                                              26
#define I2C_IC_CON__RSVD_IC_CON_2_WIDTH                                            6
#define I2C_IC_CON__RSVD_IC_CON_2_MASK                                             (0x3f << I2C_IC_CON__RSVD_IC_CON_2_POS)
#define I2C_IC_CON__RSVD_IC_CON_2_SET(x)                                           (((x) & 0x3f ) << I2C_IC_CON__RSVD_IC_CON_2_POS)
#define I2C_IC_CON__RSVD_IC_CON_2_CLEAR                                            (~I2C_IC_CON__RSVD_IC_CON_2_MASK)
#define I2C_IC_CON__RSVD_IC_CON_2_RESET                                            0x0

/* Field RSVD_IC_SAR4_SMBUS_ARP_EN definitions */
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_POS                                  25
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_WIDTH                                1
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_MASK                                 (0x1 << I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_SET(x)                               (((x) & 0x1 ) << I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_CLEAR                                (~I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_MASK)
#define I2C_IC_CON__RSVD_IC_SAR4_SMBUS_ARP_EN_RESET                                0x0

/* Field RSVD_IC_SAR3_SMBUS_ARP_EN definitions */
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_POS                                  24
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_WIDTH                                1
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_MASK                                 (0x1 << I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_SET(x)                               (((x) & 0x1 ) << I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_CLEAR                                (~I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_MASK)
#define I2C_IC_CON__RSVD_IC_SAR3_SMBUS_ARP_EN_RESET                                0x0

/* Field RSVD_IC_SAR2_SMBUS_ARP_EN definitions */
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_POS                                  23
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_WIDTH                                1
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_MASK                                 (0x1 << I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_SET(x)                               (((x) & 0x1 ) << I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_CLEAR                                (~I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_MASK)
#define I2C_IC_CON__RSVD_IC_SAR2_SMBUS_ARP_EN_RESET                                0x0

/* Field RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_POS                         22
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_WIDTH                       1
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_MASK                        (0x1 << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_SET(x)                      (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_CLEAR                       (~I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR4_EN_RESET                       0x0

/* Field RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_POS                         21
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_WIDTH                       1
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_MASK                        (0x1 << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_SET(x)                      (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_CLEAR                       (~I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR3_EN_RESET                       0x0

/* Field RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_POS                         20
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_WIDTH                       1
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_MASK                        (0x1 << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_SET(x)                      (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_CLEAR                       (~I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR2_EN_RESET                       0x0

/* Field RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_POS                          19
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_WIDTH                        1
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_MASK                         (0x1 << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_SET(x)                       (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_CLEAR                        (~I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_PERSISTENT_SLV_ADDR_EN_RESET                        0x0

/* Field RSVD_SMBUS_ARP_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_POS                                          18
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_WIDTH                                        1
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_MASK                                         (0x1 << I2C_IC_CON__RSVD_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_SET(x)                                       (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_ARP_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_CLEAR                                        (~I2C_IC_CON__RSVD_SMBUS_ARP_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_ARP_EN_RESET                                        0x0

/* Field RSVD_SMBUS_SLAVE_QUICK_EN definitions */
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_POS                                  17
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_WIDTH                                1
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_MASK                                 (0x1 << I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_SET(x)                               (((x) & 0x1 ) << I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_POS)
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_CLEAR                                (~I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_MASK)
#define I2C_IC_CON__RSVD_SMBUS_SLAVE_QUICK_EN_RESET                                0x0

/* Field RSVD_OPTIONAL_SAR_CTRL definitions */
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_POS                                     16
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_WIDTH                                   1
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_MASK                                    (0x1 << I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_POS)
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_SET(x)                                  (((x) & 0x1 ) << I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_POS)
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_CLEAR                                   (~I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_MASK)
#define I2C_IC_CON__RSVD_OPTIONAL_SAR_CTRL_RESET                                   0x0

/* Field RSVD_IC_CON_1 definitions */
#define I2C_IC_CON__RSVD_IC_CON_1_POS                                              12
#define I2C_IC_CON__RSVD_IC_CON_1_WIDTH                                            4
#define I2C_IC_CON__RSVD_IC_CON_1_MASK                                             (0xf << I2C_IC_CON__RSVD_IC_CON_1_POS)
#define I2C_IC_CON__RSVD_IC_CON_1_SET(x)                                           (((x) & 0xf ) << I2C_IC_CON__RSVD_IC_CON_1_POS)
#define I2C_IC_CON__RSVD_IC_CON_1_CLEAR                                            (~I2C_IC_CON__RSVD_IC_CON_1_MASK)
#define I2C_IC_CON__RSVD_IC_CON_1_RESET                                            0x0

/* Field BUS_CLEAR_FEATURE_CTRL definitions */
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_POS                                     11
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_WIDTH                                   1
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_MASK                                    (0x1 << I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_POS)
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_SET(x)                                  (((x) & 0x1 ) << I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_POS)
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_CLEAR                                   (~I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_MASK)
#define I2C_IC_CON__BUS_CLEAR_FEATURE_CTRL_RESET                                   0x0

/* Field STOP_DET_IF_MASTER_ACTIVE definitions */
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_POS                                  10
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_WIDTH                                1
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_MASK                                 (0x1 << I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_POS)
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_SET(x)                               (((x) & 0x1 ) << I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_POS)
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_CLEAR                                (~I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_MASK)
#define I2C_IC_CON__STOP_DET_IF_MASTER_ACTIVE_RESET                                0x0

/* Field RX_FIFO_FULL_HLD_CTRL definitions */
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_POS                                      9
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_WIDTH                                    1
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_MASK                                     (0x1 << I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_POS)
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_SET(x)                                   (((x) & 0x1 ) << I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_POS)
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_CLEAR                                    (~I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_MASK)
#define I2C_IC_CON__RX_FIFO_FULL_HLD_CTRL_RESET                                    0x0

/* Field TX_EMPTY_CTRL definitions */
#define I2C_IC_CON__TX_EMPTY_CTRL_POS                                              8
#define I2C_IC_CON__TX_EMPTY_CTRL_WIDTH                                            1
#define I2C_IC_CON__TX_EMPTY_CTRL_MASK                                             (0x1 << I2C_IC_CON__TX_EMPTY_CTRL_POS)
#define I2C_IC_CON__TX_EMPTY_CTRL_SET(x)                                           (((x) & 0x1 ) << I2C_IC_CON__TX_EMPTY_CTRL_POS)
#define I2C_IC_CON__TX_EMPTY_CTRL_CLEAR                                            (~I2C_IC_CON__TX_EMPTY_CTRL_MASK)
#define I2C_IC_CON__TX_EMPTY_CTRL_RESET                                            0x0

/* Field STOP_DET_IFADDRESSED definitions */
#define I2C_IC_CON__STOP_DET_IFADDRESSED_POS                                       7
#define I2C_IC_CON__STOP_DET_IFADDRESSED_WIDTH                                     1
#define I2C_IC_CON__STOP_DET_IFADDRESSED_MASK                                      (0x1 << I2C_IC_CON__STOP_DET_IFADDRESSED_POS)
#define I2C_IC_CON__STOP_DET_IFADDRESSED_SET(x)                                    (((x) & 0x1 ) << I2C_IC_CON__STOP_DET_IFADDRESSED_POS)
#define I2C_IC_CON__STOP_DET_IFADDRESSED_CLEAR                                     (~I2C_IC_CON__STOP_DET_IFADDRESSED_MASK)
#define I2C_IC_CON__STOP_DET_IFADDRESSED_RESET                                     0x0

/* Field IC_SLAVE_DISABLE definitions */
#define I2C_IC_CON__IC_SLAVE_DISABLE_POS                                           6
#define I2C_IC_CON__IC_SLAVE_DISABLE_WIDTH                                         1
#define I2C_IC_CON__IC_SLAVE_DISABLE_MASK                                          (0x1 << I2C_IC_CON__IC_SLAVE_DISABLE_POS)
#define I2C_IC_CON__IC_SLAVE_DISABLE_SET(x)                                        (((x) & 0x1 ) << I2C_IC_CON__IC_SLAVE_DISABLE_POS)
#define I2C_IC_CON__IC_SLAVE_DISABLE_CLEAR                                         (~I2C_IC_CON__IC_SLAVE_DISABLE_MASK)
#define I2C_IC_CON__IC_SLAVE_DISABLE_RESET                                         0x0

/* Field IC_RESTART_EN definitions */
#define I2C_IC_CON__IC_RESTART_EN_POS                                              5
#define I2C_IC_CON__IC_RESTART_EN_WIDTH                                            1
#define I2C_IC_CON__IC_RESTART_EN_MASK                                             (0x1 << I2C_IC_CON__IC_RESTART_EN_POS)
#define I2C_IC_CON__IC_RESTART_EN_SET(x)                                           (((x) & 0x1 ) << I2C_IC_CON__IC_RESTART_EN_POS)
#define I2C_IC_CON__IC_RESTART_EN_CLEAR                                            (~I2C_IC_CON__IC_RESTART_EN_MASK)
#define I2C_IC_CON__IC_RESTART_EN_RESET                                            0x0

/* Field IC_10BITADDR_MASTER definitions */
#define I2C_IC_CON__IC_10BITADDR_MASTER_POS                                        4
#define I2C_IC_CON__IC_10BITADDR_MASTER_WIDTH                                      1
#define I2C_IC_CON__IC_10BITADDR_MASTER_MASK                                       (0x1 << I2C_IC_CON__IC_10BITADDR_MASTER_POS)
#define I2C_IC_CON__IC_10BITADDR_MASTER_SET(x)                                     (((x) & 0x1 ) << I2C_IC_CON__IC_10BITADDR_MASTER_POS)
#define I2C_IC_CON__IC_10BITADDR_MASTER_CLEAR                                      (~I2C_IC_CON__IC_10BITADDR_MASTER_MASK)
#define I2C_IC_CON__IC_10BITADDR_MASTER_RESET                                      0x1

/* Field IC_10BITADDR_SLAVE definitions */
#define I2C_IC_CON__IC_10BITADDR_SLAVE_POS                                         3
#define I2C_IC_CON__IC_10BITADDR_SLAVE_WIDTH                                       1
#define I2C_IC_CON__IC_10BITADDR_SLAVE_MASK                                        (0x1 << I2C_IC_CON__IC_10BITADDR_SLAVE_POS)
#define I2C_IC_CON__IC_10BITADDR_SLAVE_SET(x)                                      (((x) & 0x1 ) << I2C_IC_CON__IC_10BITADDR_SLAVE_POS)
#define I2C_IC_CON__IC_10BITADDR_SLAVE_CLEAR                                       (~I2C_IC_CON__IC_10BITADDR_SLAVE_MASK)
#define I2C_IC_CON__IC_10BITADDR_SLAVE_RESET                                       0x1

/* Field SPEED definitions */
#define I2C_IC_CON__SPEED_POS                                                      1
#define I2C_IC_CON__SPEED_WIDTH                                                    2
#define I2C_IC_CON__SPEED_MASK                                                     (0x3 << I2C_IC_CON__SPEED_POS)
#define I2C_IC_CON__SPEED_SET(x)                                                   (((x) & 0x3 ) << I2C_IC_CON__SPEED_POS)
#define I2C_IC_CON__SPEED_CLEAR                                                    (~I2C_IC_CON__SPEED_MASK)
#define I2C_IC_CON__SPEED_RESET                                                    0x2

/* Field MASTER_MODE definitions */
#define I2C_IC_CON__MASTER_MODE_POS                                                0
#define I2C_IC_CON__MASTER_MODE_WIDTH                                              1
#define I2C_IC_CON__MASTER_MODE_MASK                                               (0x1 << I2C_IC_CON__MASTER_MODE_POS)
#define I2C_IC_CON__MASTER_MODE_SET(x)                                             (((x) & 0x1 ) << I2C_IC_CON__MASTER_MODE_POS)
#define I2C_IC_CON__MASTER_MODE_CLEAR                                              (~I2C_IC_CON__MASTER_MODE_MASK)
#define I2C_IC_CON__MASTER_MODE_RESET                                              0x0

/* Register IC_TAR */
#define I2C_IC_TAR_OFFSET                                                          0x4
#define I2C_IC_TAR_SIZE                                                            32
#define I2C_IC_TAR_RESET                                                           0x55

/* Fields for register IC_TAR */

/* Field RSVD_IC_TAR_2 definitions */
#define I2C_IC_TAR__RSVD_IC_TAR_2_POS                                              17
#define I2C_IC_TAR__RSVD_IC_TAR_2_WIDTH                                            15
#define I2C_IC_TAR__RSVD_IC_TAR_2_MASK                                             (0x7fff << I2C_IC_TAR__RSVD_IC_TAR_2_POS)
#define I2C_IC_TAR__RSVD_IC_TAR_2_SET(x)                                           (((x) & 0x7fff ) << I2C_IC_TAR__RSVD_IC_TAR_2_POS)
#define I2C_IC_TAR__RSVD_IC_TAR_2_CLEAR                                            (~I2C_IC_TAR__RSVD_IC_TAR_2_MASK)
#define I2C_IC_TAR__RSVD_IC_TAR_2_RESET                                            0x0

/* Field RSVD_SMBUS_QUICK_CMD definitions */
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_POS                                       16
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_WIDTH                                     1
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_MASK                                      (0x1 << I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_POS)
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_SET(x)                                    (((x) & 0x1 ) << I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_POS)
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_CLEAR                                     (~I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_MASK)
#define I2C_IC_TAR__RSVD_SMBUS_QUICK_CMD_RESET                                     0x0

/* Field RSVD_IC_TAR_1 definitions */
#define I2C_IC_TAR__RSVD_IC_TAR_1_POS                                              14
#define I2C_IC_TAR__RSVD_IC_TAR_1_WIDTH                                            2
#define I2C_IC_TAR__RSVD_IC_TAR_1_MASK                                             (0x3 << I2C_IC_TAR__RSVD_IC_TAR_1_POS)
#define I2C_IC_TAR__RSVD_IC_TAR_1_SET(x)                                           (((x) & 0x3 ) << I2C_IC_TAR__RSVD_IC_TAR_1_POS)
#define I2C_IC_TAR__RSVD_IC_TAR_1_CLEAR                                            (~I2C_IC_TAR__RSVD_IC_TAR_1_MASK)
#define I2C_IC_TAR__RSVD_IC_TAR_1_RESET                                            0x0

/* Field RSVD_DEVICE_ID definitions */
#define I2C_IC_TAR__RSVD_DEVICE_ID_POS                                             13
#define I2C_IC_TAR__RSVD_DEVICE_ID_WIDTH                                           1
#define I2C_IC_TAR__RSVD_DEVICE_ID_MASK                                            (0x1 << I2C_IC_TAR__RSVD_DEVICE_ID_POS)
#define I2C_IC_TAR__RSVD_DEVICE_ID_SET(x)                                          (((x) & 0x1 ) << I2C_IC_TAR__RSVD_DEVICE_ID_POS)
#define I2C_IC_TAR__RSVD_DEVICE_ID_CLEAR                                           (~I2C_IC_TAR__RSVD_DEVICE_ID_MASK)
#define I2C_IC_TAR__RSVD_DEVICE_ID_RESET                                           0x0

/* Field RSVD_IC_10BITADDR_MASTER definitions */
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_POS                                   12
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_WIDTH                                 1
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_MASK                                  (0x1 << I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_POS)
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_SET(x)                                (((x) & 0x1 ) << I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_POS)
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_CLEAR                                 (~I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_MASK)
#define I2C_IC_TAR__RSVD_IC_10BITADDR_MASTER_RESET                                 0x0

/* Field SPECIAL definitions */
#define I2C_IC_TAR__SPECIAL_POS                                                    11
#define I2C_IC_TAR__SPECIAL_WIDTH                                                  1
#define I2C_IC_TAR__SPECIAL_MASK                                                   (0x1 << I2C_IC_TAR__SPECIAL_POS)
#define I2C_IC_TAR__SPECIAL_SET(x)                                                 (((x) & 0x1 ) << I2C_IC_TAR__SPECIAL_POS)
#define I2C_IC_TAR__SPECIAL_CLEAR                                                  (~I2C_IC_TAR__SPECIAL_MASK)
#define I2C_IC_TAR__SPECIAL_RESET                                                  0x0

/* Field GC_OR_START definitions */
#define I2C_IC_TAR__GC_OR_START_POS                                                10
#define I2C_IC_TAR__GC_OR_START_WIDTH                                              1
#define I2C_IC_TAR__GC_OR_START_MASK                                               (0x1 << I2C_IC_TAR__GC_OR_START_POS)
#define I2C_IC_TAR__GC_OR_START_SET(x)                                             (((x) & 0x1 ) << I2C_IC_TAR__GC_OR_START_POS)
#define I2C_IC_TAR__GC_OR_START_CLEAR                                              (~I2C_IC_TAR__GC_OR_START_MASK)
#define I2C_IC_TAR__GC_OR_START_RESET                                              0x0

/* Field IC_TAR definitions */
#define I2C_IC_TAR__IC_TAR_POS                                                     0
#define I2C_IC_TAR__IC_TAR_WIDTH                                                   10
#define I2C_IC_TAR__IC_TAR_MASK                                                    (0x3ff << I2C_IC_TAR__IC_TAR_POS)
#define I2C_IC_TAR__IC_TAR_SET(x)                                                  (((x) & 0x3ff ) << I2C_IC_TAR__IC_TAR_POS)
#define I2C_IC_TAR__IC_TAR_CLEAR                                                   (~I2C_IC_TAR__IC_TAR_MASK)
#define I2C_IC_TAR__IC_TAR_RESET                                                   0x55

/* Register IC_SAR */
#define I2C_IC_SAR_OFFSET                                                          0x8
#define I2C_IC_SAR_SIZE                                                            32
#define I2C_IC_SAR_RESET                                                           0x55

/* Fields for register IC_SAR */

/* Field RSVD_IC_SAR definitions */
#define I2C_IC_SAR__RSVD_IC_SAR_POS                                                10
#define I2C_IC_SAR__RSVD_IC_SAR_WIDTH                                              22
#define I2C_IC_SAR__RSVD_IC_SAR_MASK                                               (0x3fffff << I2C_IC_SAR__RSVD_IC_SAR_POS)
#define I2C_IC_SAR__RSVD_IC_SAR_SET(x)                                             (((x) & 0x3fffff ) << I2C_IC_SAR__RSVD_IC_SAR_POS)
#define I2C_IC_SAR__RSVD_IC_SAR_CLEAR                                              (~I2C_IC_SAR__RSVD_IC_SAR_MASK)
#define I2C_IC_SAR__RSVD_IC_SAR_RESET                                              0x0

/* Field IC_SAR definitions */
#define I2C_IC_SAR__IC_SAR_POS                                                     0
#define I2C_IC_SAR__IC_SAR_WIDTH                                                   10
#define I2C_IC_SAR__IC_SAR_MASK                                                    (0x3ff << I2C_IC_SAR__IC_SAR_POS)
#define I2C_IC_SAR__IC_SAR_SET(x)                                                  (((x) & 0x3ff ) << I2C_IC_SAR__IC_SAR_POS)
#define I2C_IC_SAR__IC_SAR_CLEAR                                                   (~I2C_IC_SAR__IC_SAR_MASK)
#define I2C_IC_SAR__IC_SAR_RESET                                                   0x55

/* Register IC_DATA_CMD */
#define I2C_IC_DATA_CMD_OFFSET                                                     0x10
#define I2C_IC_DATA_CMD_SIZE                                                       32
#define I2C_IC_DATA_CMD_RESET                                                      0x0

/* Fields for register IC_DATA_CMD */

/* Field RSVD_IC_DATA_CMD definitions */
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_POS                                      12
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_WIDTH                                    20
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_MASK                                     (0xfffff << I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_POS)
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_SET(x)                                   (((x) & 0xfffff ) << I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_POS)
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_CLEAR                                    (~I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_MASK)
#define I2C_IC_DATA_CMD__RSVD_IC_DATA_CMD_RESET                                    0x0

/* Field FIRST_DATA_BYTE definitions */
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_POS                                       11
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_WIDTH                                     1
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_MASK                                      (0x1 << I2C_IC_DATA_CMD__FIRST_DATA_BYTE_POS)
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_SET(x)                                    (((x) & 0x1 ) << I2C_IC_DATA_CMD__FIRST_DATA_BYTE_POS)
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_CLEAR                                     (~I2C_IC_DATA_CMD__FIRST_DATA_BYTE_MASK)
#define I2C_IC_DATA_CMD__FIRST_DATA_BYTE_RESET                                     0x0

/* Field RESTART definitions */
#define I2C_IC_DATA_CMD__RESTART_POS                                               10
#define I2C_IC_DATA_CMD__RESTART_WIDTH                                             1
#define I2C_IC_DATA_CMD__RESTART_MASK                                              (0x1 << I2C_IC_DATA_CMD__RESTART_POS)
#define I2C_IC_DATA_CMD__RESTART_SET(x)                                            (((x) & 0x1 ) << I2C_IC_DATA_CMD__RESTART_POS)
#define I2C_IC_DATA_CMD__RESTART_CLEAR                                             (~I2C_IC_DATA_CMD__RESTART_MASK)
#define I2C_IC_DATA_CMD__RESTART_RESET                                             0x0

/* Field STOP definitions */
#define I2C_IC_DATA_CMD__STOP_POS                                                  9
#define I2C_IC_DATA_CMD__STOP_WIDTH                                                1
#define I2C_IC_DATA_CMD__STOP_MASK                                                 (0x1 << I2C_IC_DATA_CMD__STOP_POS)
#define I2C_IC_DATA_CMD__STOP_SET(x)                                               (((x) & 0x1 ) << I2C_IC_DATA_CMD__STOP_POS)
#define I2C_IC_DATA_CMD__STOP_CLEAR                                                (~I2C_IC_DATA_CMD__STOP_MASK)
#define I2C_IC_DATA_CMD__STOP_RESET                                                0x0

/* Field CMD definitions */
#define I2C_IC_DATA_CMD__CMD_POS                                                   8
#define I2C_IC_DATA_CMD__CMD_WIDTH                                                 1
#define I2C_IC_DATA_CMD__CMD_MASK                                                  (0x1 << I2C_IC_DATA_CMD__CMD_POS)
#define I2C_IC_DATA_CMD__CMD_SET(x)                                                (((x) & 0x1 ) << I2C_IC_DATA_CMD__CMD_POS)
#define I2C_IC_DATA_CMD__CMD_CLEAR                                                 (~I2C_IC_DATA_CMD__CMD_MASK)
#define I2C_IC_DATA_CMD__CMD_RESET                                                 0x0

/* Field DAT definitions */
#define I2C_IC_DATA_CMD__DAT_POS                                                   0
#define I2C_IC_DATA_CMD__DAT_WIDTH                                                 8
#define I2C_IC_DATA_CMD__DAT_MASK                                                  (0xff << I2C_IC_DATA_CMD__DAT_POS)
#define I2C_IC_DATA_CMD__DAT_SET(x)                                                (((x) & 0xff ) << I2C_IC_DATA_CMD__DAT_POS)
#define I2C_IC_DATA_CMD__DAT_CLEAR                                                 (~I2C_IC_DATA_CMD__DAT_MASK)
#define I2C_IC_DATA_CMD__DAT_RESET                                                 0x0

/* Register IC_SS_SCL_HCNT */
#define I2C_IC_SS_SCL_HCNT_OFFSET                                                  0x14
#define I2C_IC_SS_SCL_HCNT_SIZE                                                    32
#define I2C_IC_SS_SCL_HCNT_RESET                                                   0x190

/* Fields for register IC_SS_SCL_HCNT */

/* Field RSVD_IC_SS_SCL_HIGH_COUNT definitions */
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_POS                          16
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_WIDTH                        16
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_MASK                         (0xffff << I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_POS)
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_SET(x)                       (((x) & 0xffff ) << I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_POS)
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_CLEAR                        (~I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_MASK)
#define I2C_IC_SS_SCL_HCNT__RSVD_IC_SS_SCL_HIGH_COUNT_RESET                        0x0

/* Field IC_SS_SCL_HCNT definitions */
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_POS                                     0
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_WIDTH                                   16
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_MASK                                    (0xffff << I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_POS)
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_SET(x)                                  (((x) & 0xffff ) << I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_POS)
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_CLEAR                                   (~I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_MASK)
#define I2C_IC_SS_SCL_HCNT__IC_SS_SCL_HCNT_RESET                                   0x190

/* Register IC_SS_SCL_LCNT */
#define I2C_IC_SS_SCL_LCNT_OFFSET                                                  0x18
#define I2C_IC_SS_SCL_LCNT_SIZE                                                    32
#define I2C_IC_SS_SCL_LCNT_RESET                                                   0x1d6

/* Fields for register IC_SS_SCL_LCNT */

/* Field RSVD_IC_SS_SCL_LOW_COUNT definitions */
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_POS                           16
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_WIDTH                         16
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_MASK                          (0xffff << I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_POS)
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_SET(x)                        (((x) & 0xffff ) << I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_POS)
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_CLEAR                         (~I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_MASK)
#define I2C_IC_SS_SCL_LCNT__RSVD_IC_SS_SCL_LOW_COUNT_RESET                         0x0

/* Field IC_SS_SCL_LCNT definitions */
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_POS                                     0
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_WIDTH                                   16
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_MASK                                    (0xffff << I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_POS)
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_SET(x)                                  (((x) & 0xffff ) << I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_POS)
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_CLEAR                                   (~I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_MASK)
#define I2C_IC_SS_SCL_LCNT__IC_SS_SCL_LCNT_RESET                                   0x1d6

/* Register IC_FS_SCL_HCNT */
#define I2C_IC_FS_SCL_HCNT_OFFSET                                                  0x1c
#define I2C_IC_FS_SCL_HCNT_SIZE                                                    32
#define I2C_IC_FS_SCL_HCNT_RESET                                                   0x3c

/* Fields for register IC_FS_SCL_HCNT */

/* Field RSVD_IC_FS_SCL_HCNT definitions */
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_POS                                16
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_WIDTH                              16
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_MASK                               (0xffff << I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_POS)
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_SET(x)                             (((x) & 0xffff ) << I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_POS)
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_CLEAR                              (~I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_MASK)
#define I2C_IC_FS_SCL_HCNT__RSVD_IC_FS_SCL_HCNT_RESET                              0x0

/* Field IC_FS_SCL_HCNT definitions */
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_POS                                     0
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_WIDTH                                   16
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_MASK                                    (0xffff << I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_POS)
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_SET(x)                                  (((x) & 0xffff ) << I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_POS)
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_CLEAR                                   (~I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_MASK)
#define I2C_IC_FS_SCL_HCNT__IC_FS_SCL_HCNT_RESET                                   0x3c

/* Register IC_FS_SCL_LCNT */
#define I2C_IC_FS_SCL_LCNT_OFFSET                                                  0x20
#define I2C_IC_FS_SCL_LCNT_SIZE                                                    32
#define I2C_IC_FS_SCL_LCNT_RESET                                                   0x82

/* Fields for register IC_FS_SCL_LCNT */

/* Field RSVD_IC_FS_SCL_LCNT definitions */
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_POS                                16
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_WIDTH                              16
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_MASK                               (0xffff << I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_POS)
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_SET(x)                             (((x) & 0xffff ) << I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_POS)
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_CLEAR                              (~I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_MASK)
#define I2C_IC_FS_SCL_LCNT__RSVD_IC_FS_SCL_LCNT_RESET                              0x0

/* Field IC_FS_SCL_LCNT definitions */
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_POS                                     0
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_WIDTH                                   16
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_MASK                                    (0xffff << I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_POS)
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_SET(x)                                  (((x) & 0xffff ) << I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_POS)
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_CLEAR                                   (~I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_MASK)
#define I2C_IC_FS_SCL_LCNT__IC_FS_SCL_LCNT_RESET                                   0x82

/* Register IC_INTR_STAT */
#define I2C_IC_INTR_STAT_OFFSET                                                    0x2c
#define I2C_IC_INTR_STAT_SIZE                                                      32
#define I2C_IC_INTR_STAT_RESET                                                     0x0

/* Fields for register IC_INTR_STAT */

/* Field RSVD_IC_INTR_STAT definitions */
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_POS                                    20
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_WIDTH                                  12
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_MASK                                   (0xfff << I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_POS)
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_SET(x)                                 (((x) & 0xfff ) << I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_POS)
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_CLEAR                                  (~I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_MASK)
#define I2C_IC_INTR_STAT__RSVD_IC_INTR_STAT_RESET                                  0x0

/* Field RSVD_R_SLV_ADDR4_TAG definitions */
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_POS                                 19
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_WIDTH                               1
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_MASK                                (0x1 << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_CLEAR                               (~I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_MASK)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR4_TAG_RESET                               0x0

/* Field RSVD_R_SLV_ADDR3_TAG definitions */
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_POS                                 18
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_WIDTH                               1
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_MASK                                (0x1 << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_CLEAR                               (~I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_MASK)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR3_TAG_RESET                               0x0

/* Field RSVD_R_SLV_ADDR2_TAG definitions */
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_POS                                 17
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_WIDTH                               1
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_MASK                                (0x1 << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_CLEAR                               (~I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_MASK)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR2_TAG_RESET                               0x0

/* Field RSVD_R_SLV_ADDR1_TAG definitions */
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_POS                                 16
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_WIDTH                               1
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_MASK                                (0x1 << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_POS)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_CLEAR                               (~I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_MASK)
#define I2C_IC_INTR_STAT__RSVD_R_SLV_ADDR1_TAG_RESET                               0x0

/* Field RSVD_R_WR_REQ definitions */
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_POS                                        15
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_WIDTH                                      1
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_MASK                                       (0x1 << I2C_IC_INTR_STAT__RSVD_R_WR_REQ_POS)
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_SET(x)                                     (((x) & 0x1 ) << I2C_IC_INTR_STAT__RSVD_R_WR_REQ_POS)
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_CLEAR                                      (~I2C_IC_INTR_STAT__RSVD_R_WR_REQ_MASK)
#define I2C_IC_INTR_STAT__RSVD_R_WR_REQ_RESET                                      0x0

/* Field R_SCL_STUCK_AT_LOW definitions */
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_POS                                   14
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_WIDTH                                 1
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_MASK                                  (0x1 << I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_POS)
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_SET(x)                                (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_POS)
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_CLEAR                                 (~I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_MASK)
#define I2C_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_RESET                                 0x0

/* Field R_MASTER_ON_HOLD definitions */
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_POS                                     13
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_WIDTH                                   1
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_MASK                                    (0x1 << I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_POS)
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_SET(x)                                  (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_POS)
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_CLEAR                                   (~I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_MASK)
#define I2C_IC_INTR_STAT__R_MASTER_ON_HOLD_RESET                                   0x0

/* Field R_RESTART_DET definitions */
#define I2C_IC_INTR_STAT__R_RESTART_DET_POS                                        12
#define I2C_IC_INTR_STAT__R_RESTART_DET_WIDTH                                      1
#define I2C_IC_INTR_STAT__R_RESTART_DET_MASK                                       (0x1 << I2C_IC_INTR_STAT__R_RESTART_DET_POS)
#define I2C_IC_INTR_STAT__R_RESTART_DET_SET(x)                                     (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RESTART_DET_POS)
#define I2C_IC_INTR_STAT__R_RESTART_DET_CLEAR                                      (~I2C_IC_INTR_STAT__R_RESTART_DET_MASK)
#define I2C_IC_INTR_STAT__R_RESTART_DET_RESET                                      0x0

/* Field R_GEN_CALL definitions */
#define I2C_IC_INTR_STAT__R_GEN_CALL_POS                                           11
#define I2C_IC_INTR_STAT__R_GEN_CALL_WIDTH                                         1
#define I2C_IC_INTR_STAT__R_GEN_CALL_MASK                                          (0x1 << I2C_IC_INTR_STAT__R_GEN_CALL_POS)
#define I2C_IC_INTR_STAT__R_GEN_CALL_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_GEN_CALL_POS)
#define I2C_IC_INTR_STAT__R_GEN_CALL_CLEAR                                         (~I2C_IC_INTR_STAT__R_GEN_CALL_MASK)
#define I2C_IC_INTR_STAT__R_GEN_CALL_RESET                                         0x0

/* Field R_START_DET definitions */
#define I2C_IC_INTR_STAT__R_START_DET_POS                                          10
#define I2C_IC_INTR_STAT__R_START_DET_WIDTH                                        1
#define I2C_IC_INTR_STAT__R_START_DET_MASK                                         (0x1 << I2C_IC_INTR_STAT__R_START_DET_POS)
#define I2C_IC_INTR_STAT__R_START_DET_SET(x)                                       (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_START_DET_POS)
#define I2C_IC_INTR_STAT__R_START_DET_CLEAR                                        (~I2C_IC_INTR_STAT__R_START_DET_MASK)
#define I2C_IC_INTR_STAT__R_START_DET_RESET                                        0x0

/* Field R_STOP_DET definitions */
#define I2C_IC_INTR_STAT__R_STOP_DET_POS                                           9
#define I2C_IC_INTR_STAT__R_STOP_DET_WIDTH                                         1
#define I2C_IC_INTR_STAT__R_STOP_DET_MASK                                          (0x1 << I2C_IC_INTR_STAT__R_STOP_DET_POS)
#define I2C_IC_INTR_STAT__R_STOP_DET_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_STOP_DET_POS)
#define I2C_IC_INTR_STAT__R_STOP_DET_CLEAR                                         (~I2C_IC_INTR_STAT__R_STOP_DET_MASK)
#define I2C_IC_INTR_STAT__R_STOP_DET_RESET                                         0x0

/* Field R_ACTIVITY definitions */
#define I2C_IC_INTR_STAT__R_ACTIVITY_POS                                           8
#define I2C_IC_INTR_STAT__R_ACTIVITY_WIDTH                                         1
#define I2C_IC_INTR_STAT__R_ACTIVITY_MASK                                          (0x1 << I2C_IC_INTR_STAT__R_ACTIVITY_POS)
#define I2C_IC_INTR_STAT__R_ACTIVITY_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_ACTIVITY_POS)
#define I2C_IC_INTR_STAT__R_ACTIVITY_CLEAR                                         (~I2C_IC_INTR_STAT__R_ACTIVITY_MASK)
#define I2C_IC_INTR_STAT__R_ACTIVITY_RESET                                         0x0

/* Field R_RX_DONE definitions */
#define I2C_IC_INTR_STAT__R_RX_DONE_POS                                            7
#define I2C_IC_INTR_STAT__R_RX_DONE_WIDTH                                          1
#define I2C_IC_INTR_STAT__R_RX_DONE_MASK                                           (0x1 << I2C_IC_INTR_STAT__R_RX_DONE_POS)
#define I2C_IC_INTR_STAT__R_RX_DONE_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RX_DONE_POS)
#define I2C_IC_INTR_STAT__R_RX_DONE_CLEAR                                          (~I2C_IC_INTR_STAT__R_RX_DONE_MASK)
#define I2C_IC_INTR_STAT__R_RX_DONE_RESET                                          0x0

/* Field R_TX_ABRT definitions */
#define I2C_IC_INTR_STAT__R_TX_ABRT_POS                                            6
#define I2C_IC_INTR_STAT__R_TX_ABRT_WIDTH                                          1
#define I2C_IC_INTR_STAT__R_TX_ABRT_MASK                                           (0x1 << I2C_IC_INTR_STAT__R_TX_ABRT_POS)
#define I2C_IC_INTR_STAT__R_TX_ABRT_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_TX_ABRT_POS)
#define I2C_IC_INTR_STAT__R_TX_ABRT_CLEAR                                          (~I2C_IC_INTR_STAT__R_TX_ABRT_MASK)
#define I2C_IC_INTR_STAT__R_TX_ABRT_RESET                                          0x0

/* Field R_RD_REQ definitions */
#define I2C_IC_INTR_STAT__R_RD_REQ_POS                                             5
#define I2C_IC_INTR_STAT__R_RD_REQ_WIDTH                                           1
#define I2C_IC_INTR_STAT__R_RD_REQ_MASK                                            (0x1 << I2C_IC_INTR_STAT__R_RD_REQ_POS)
#define I2C_IC_INTR_STAT__R_RD_REQ_SET(x)                                          (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RD_REQ_POS)
#define I2C_IC_INTR_STAT__R_RD_REQ_CLEAR                                           (~I2C_IC_INTR_STAT__R_RD_REQ_MASK)
#define I2C_IC_INTR_STAT__R_RD_REQ_RESET                                           0x0

/* Field R_TX_EMPTY definitions */
#define I2C_IC_INTR_STAT__R_TX_EMPTY_POS                                           4
#define I2C_IC_INTR_STAT__R_TX_EMPTY_WIDTH                                         1
#define I2C_IC_INTR_STAT__R_TX_EMPTY_MASK                                          (0x1 << I2C_IC_INTR_STAT__R_TX_EMPTY_POS)
#define I2C_IC_INTR_STAT__R_TX_EMPTY_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_TX_EMPTY_POS)
#define I2C_IC_INTR_STAT__R_TX_EMPTY_CLEAR                                         (~I2C_IC_INTR_STAT__R_TX_EMPTY_MASK)
#define I2C_IC_INTR_STAT__R_TX_EMPTY_RESET                                         0x0

/* Field R_TX_OVER definitions */
#define I2C_IC_INTR_STAT__R_TX_OVER_POS                                            3
#define I2C_IC_INTR_STAT__R_TX_OVER_WIDTH                                          1
#define I2C_IC_INTR_STAT__R_TX_OVER_MASK                                           (0x1 << I2C_IC_INTR_STAT__R_TX_OVER_POS)
#define I2C_IC_INTR_STAT__R_TX_OVER_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_TX_OVER_POS)
#define I2C_IC_INTR_STAT__R_TX_OVER_CLEAR                                          (~I2C_IC_INTR_STAT__R_TX_OVER_MASK)
#define I2C_IC_INTR_STAT__R_TX_OVER_RESET                                          0x0

/* Field R_RX_FULL definitions */
#define I2C_IC_INTR_STAT__R_RX_FULL_POS                                            2
#define I2C_IC_INTR_STAT__R_RX_FULL_WIDTH                                          1
#define I2C_IC_INTR_STAT__R_RX_FULL_MASK                                           (0x1 << I2C_IC_INTR_STAT__R_RX_FULL_POS)
#define I2C_IC_INTR_STAT__R_RX_FULL_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RX_FULL_POS)
#define I2C_IC_INTR_STAT__R_RX_FULL_CLEAR                                          (~I2C_IC_INTR_STAT__R_RX_FULL_MASK)
#define I2C_IC_INTR_STAT__R_RX_FULL_RESET                                          0x0

/* Field R_RX_OVER definitions */
#define I2C_IC_INTR_STAT__R_RX_OVER_POS                                            1
#define I2C_IC_INTR_STAT__R_RX_OVER_WIDTH                                          1
#define I2C_IC_INTR_STAT__R_RX_OVER_MASK                                           (0x1 << I2C_IC_INTR_STAT__R_RX_OVER_POS)
#define I2C_IC_INTR_STAT__R_RX_OVER_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RX_OVER_POS)
#define I2C_IC_INTR_STAT__R_RX_OVER_CLEAR                                          (~I2C_IC_INTR_STAT__R_RX_OVER_MASK)
#define I2C_IC_INTR_STAT__R_RX_OVER_RESET                                          0x0

/* Field R_RX_UNDER definitions */
#define I2C_IC_INTR_STAT__R_RX_UNDER_POS                                           0
#define I2C_IC_INTR_STAT__R_RX_UNDER_WIDTH                                         1
#define I2C_IC_INTR_STAT__R_RX_UNDER_MASK                                          (0x1 << I2C_IC_INTR_STAT__R_RX_UNDER_POS)
#define I2C_IC_INTR_STAT__R_RX_UNDER_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_STAT__R_RX_UNDER_POS)
#define I2C_IC_INTR_STAT__R_RX_UNDER_CLEAR                                         (~I2C_IC_INTR_STAT__R_RX_UNDER_MASK)
#define I2C_IC_INTR_STAT__R_RX_UNDER_RESET                                         0x0

/* Register IC_INTR_MASK */
#define I2C_IC_INTR_MASK_OFFSET                                                    0x30
#define I2C_IC_INTR_MASK_SIZE                                                      32
#define I2C_IC_INTR_MASK_RESET                                                     0x48ff

/* Fields for register IC_INTR_MASK */

/* Field RSVD_IC_INTR_STAT definitions */
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_POS                                    20
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_WIDTH                                  12
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_MASK                                   (0xfff << I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_POS)
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_SET(x)                                 (((x) & 0xfff ) << I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_POS)
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_CLEAR                                  (~I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_MASK)
#define I2C_IC_INTR_MASK__RSVD_IC_INTR_STAT_RESET                                  0x0

/* Field RSVD_M_SLV_ADDR4_TAG definitions */
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_POS                                 19
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_WIDTH                               1
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_MASK                                (0x1 << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_CLEAR                               (~I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_MASK)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR4_TAG_RESET                               0x0

/* Field RSVD_M_SLV_ADDR3_TAG definitions */
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_POS                                 18
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_WIDTH                               1
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_MASK                                (0x1 << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_CLEAR                               (~I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_MASK)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR3_TAG_RESET                               0x0

/* Field RSVD_M_SLV_ADDR2_TAG definitions */
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_POS                                 17
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_WIDTH                               1
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_MASK                                (0x1 << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_CLEAR                               (~I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_MASK)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR2_TAG_RESET                               0x0

/* Field RSVD_M_SLV_ADDR1_TAG definitions */
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_POS                                 16
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_WIDTH                               1
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_MASK                                (0x1 << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_SET(x)                              (((x) & 0x1 ) << I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_POS)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_CLEAR                               (~I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_MASK)
#define I2C_IC_INTR_MASK__RSVD_M_SLV_ADDR1_TAG_RESET                               0x0

/* Field RSVD_M_WR_REQ definitions */
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_POS                                        15
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_WIDTH                                      1
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_MASK                                       (0x1 << I2C_IC_INTR_MASK__RSVD_M_WR_REQ_POS)
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_SET(x)                                     (((x) & 0x1 ) << I2C_IC_INTR_MASK__RSVD_M_WR_REQ_POS)
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_CLEAR                                      (~I2C_IC_INTR_MASK__RSVD_M_WR_REQ_MASK)
#define I2C_IC_INTR_MASK__RSVD_M_WR_REQ_RESET                                      0x0

/* Field M_SCL_STUCK_AT_LOW definitions */
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_POS                                   14
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_WIDTH                                 1
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_MASK                                  (0x1 << I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_POS)
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_SET(x)                                (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_POS)
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_CLEAR                                 (~I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_MASK)
#define I2C_IC_INTR_MASK__M_SCL_STUCK_AT_LOW_RESET                                 0x1

/* Field M_MASTER_ON_HOLD_read_only definitions */
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_POS                           13
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_WIDTH                         1
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_MASK                          (0x1 << I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_POS)
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_SET(x)                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_POS)
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_CLEAR                         (~I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_MASK)
#define I2C_IC_INTR_MASK__M_MASTER_ON_HOLD_read_only_RESET                         0x0

/* Field M_RESTART_DET definitions */
#define I2C_IC_INTR_MASK__M_RESTART_DET_POS                                        12
#define I2C_IC_INTR_MASK__M_RESTART_DET_WIDTH                                      1
#define I2C_IC_INTR_MASK__M_RESTART_DET_MASK                                       (0x1 << I2C_IC_INTR_MASK__M_RESTART_DET_POS)
#define I2C_IC_INTR_MASK__M_RESTART_DET_SET(x)                                     (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RESTART_DET_POS)
#define I2C_IC_INTR_MASK__M_RESTART_DET_CLEAR                                      (~I2C_IC_INTR_MASK__M_RESTART_DET_MASK)
#define I2C_IC_INTR_MASK__M_RESTART_DET_RESET                                      0x0

/* Field M_GEN_CALL definitions */
#define I2C_IC_INTR_MASK__M_GEN_CALL_POS                                           11
#define I2C_IC_INTR_MASK__M_GEN_CALL_WIDTH                                         1
#define I2C_IC_INTR_MASK__M_GEN_CALL_MASK                                          (0x1 << I2C_IC_INTR_MASK__M_GEN_CALL_POS)
#define I2C_IC_INTR_MASK__M_GEN_CALL_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_GEN_CALL_POS)
#define I2C_IC_INTR_MASK__M_GEN_CALL_CLEAR                                         (~I2C_IC_INTR_MASK__M_GEN_CALL_MASK)
#define I2C_IC_INTR_MASK__M_GEN_CALL_RESET                                         0x1

/* Field M_START_DET definitions */
#define I2C_IC_INTR_MASK__M_START_DET_POS                                          10
#define I2C_IC_INTR_MASK__M_START_DET_WIDTH                                        1
#define I2C_IC_INTR_MASK__M_START_DET_MASK                                         (0x1 << I2C_IC_INTR_MASK__M_START_DET_POS)
#define I2C_IC_INTR_MASK__M_START_DET_SET(x)                                       (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_START_DET_POS)
#define I2C_IC_INTR_MASK__M_START_DET_CLEAR                                        (~I2C_IC_INTR_MASK__M_START_DET_MASK)
#define I2C_IC_INTR_MASK__M_START_DET_RESET                                        0x0

/* Field M_STOP_DET definitions */
#define I2C_IC_INTR_MASK__M_STOP_DET_POS                                           9
#define I2C_IC_INTR_MASK__M_STOP_DET_WIDTH                                         1
#define I2C_IC_INTR_MASK__M_STOP_DET_MASK                                          (0x1 << I2C_IC_INTR_MASK__M_STOP_DET_POS)
#define I2C_IC_INTR_MASK__M_STOP_DET_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_STOP_DET_POS)
#define I2C_IC_INTR_MASK__M_STOP_DET_CLEAR                                         (~I2C_IC_INTR_MASK__M_STOP_DET_MASK)
#define I2C_IC_INTR_MASK__M_STOP_DET_RESET                                         0x0

/* Field M_ACTIVITY definitions */
#define I2C_IC_INTR_MASK__M_ACTIVITY_POS                                           8
#define I2C_IC_INTR_MASK__M_ACTIVITY_WIDTH                                         1
#define I2C_IC_INTR_MASK__M_ACTIVITY_MASK                                          (0x1 << I2C_IC_INTR_MASK__M_ACTIVITY_POS)
#define I2C_IC_INTR_MASK__M_ACTIVITY_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_ACTIVITY_POS)
#define I2C_IC_INTR_MASK__M_ACTIVITY_CLEAR                                         (~I2C_IC_INTR_MASK__M_ACTIVITY_MASK)
#define I2C_IC_INTR_MASK__M_ACTIVITY_RESET                                         0x0

/* Field M_RX_DONE definitions */
#define I2C_IC_INTR_MASK__M_RX_DONE_POS                                            7
#define I2C_IC_INTR_MASK__M_RX_DONE_WIDTH                                          1
#define I2C_IC_INTR_MASK__M_RX_DONE_MASK                                           (0x1 << I2C_IC_INTR_MASK__M_RX_DONE_POS)
#define I2C_IC_INTR_MASK__M_RX_DONE_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RX_DONE_POS)
#define I2C_IC_INTR_MASK__M_RX_DONE_CLEAR                                          (~I2C_IC_INTR_MASK__M_RX_DONE_MASK)
#define I2C_IC_INTR_MASK__M_RX_DONE_RESET                                          0x1

/* Field M_TX_ABRT definitions */
#define I2C_IC_INTR_MASK__M_TX_ABRT_POS                                            6
#define I2C_IC_INTR_MASK__M_TX_ABRT_WIDTH                                          1
#define I2C_IC_INTR_MASK__M_TX_ABRT_MASK                                           (0x1 << I2C_IC_INTR_MASK__M_TX_ABRT_POS)
#define I2C_IC_INTR_MASK__M_TX_ABRT_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_TX_ABRT_POS)
#define I2C_IC_INTR_MASK__M_TX_ABRT_CLEAR                                          (~I2C_IC_INTR_MASK__M_TX_ABRT_MASK)
#define I2C_IC_INTR_MASK__M_TX_ABRT_RESET                                          0x1

/* Field M_RD_REQ definitions */
#define I2C_IC_INTR_MASK__M_RD_REQ_POS                                             5
#define I2C_IC_INTR_MASK__M_RD_REQ_WIDTH                                           1
#define I2C_IC_INTR_MASK__M_RD_REQ_MASK                                            (0x1 << I2C_IC_INTR_MASK__M_RD_REQ_POS)
#define I2C_IC_INTR_MASK__M_RD_REQ_SET(x)                                          (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RD_REQ_POS)
#define I2C_IC_INTR_MASK__M_RD_REQ_CLEAR                                           (~I2C_IC_INTR_MASK__M_RD_REQ_MASK)
#define I2C_IC_INTR_MASK__M_RD_REQ_RESET                                           0x1

/* Field M_TX_EMPTY definitions */
#define I2C_IC_INTR_MASK__M_TX_EMPTY_POS                                           4
#define I2C_IC_INTR_MASK__M_TX_EMPTY_WIDTH                                         1
#define I2C_IC_INTR_MASK__M_TX_EMPTY_MASK                                          (0x1 << I2C_IC_INTR_MASK__M_TX_EMPTY_POS)
#define I2C_IC_INTR_MASK__M_TX_EMPTY_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_TX_EMPTY_POS)
#define I2C_IC_INTR_MASK__M_TX_EMPTY_CLEAR                                         (~I2C_IC_INTR_MASK__M_TX_EMPTY_MASK)
#define I2C_IC_INTR_MASK__M_TX_EMPTY_RESET                                         0x1

/* Field M_TX_OVER definitions */
#define I2C_IC_INTR_MASK__M_TX_OVER_POS                                            3
#define I2C_IC_INTR_MASK__M_TX_OVER_WIDTH                                          1
#define I2C_IC_INTR_MASK__M_TX_OVER_MASK                                           (0x1 << I2C_IC_INTR_MASK__M_TX_OVER_POS)
#define I2C_IC_INTR_MASK__M_TX_OVER_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_TX_OVER_POS)
#define I2C_IC_INTR_MASK__M_TX_OVER_CLEAR                                          (~I2C_IC_INTR_MASK__M_TX_OVER_MASK)
#define I2C_IC_INTR_MASK__M_TX_OVER_RESET                                          0x1

/* Field M_RX_FULL definitions */
#define I2C_IC_INTR_MASK__M_RX_FULL_POS                                            2
#define I2C_IC_INTR_MASK__M_RX_FULL_WIDTH                                          1
#define I2C_IC_INTR_MASK__M_RX_FULL_MASK                                           (0x1 << I2C_IC_INTR_MASK__M_RX_FULL_POS)
#define I2C_IC_INTR_MASK__M_RX_FULL_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RX_FULL_POS)
#define I2C_IC_INTR_MASK__M_RX_FULL_CLEAR                                          (~I2C_IC_INTR_MASK__M_RX_FULL_MASK)
#define I2C_IC_INTR_MASK__M_RX_FULL_RESET                                          0x1

/* Field M_RX_OVER definitions */
#define I2C_IC_INTR_MASK__M_RX_OVER_POS                                            1
#define I2C_IC_INTR_MASK__M_RX_OVER_WIDTH                                          1
#define I2C_IC_INTR_MASK__M_RX_OVER_MASK                                           (0x1 << I2C_IC_INTR_MASK__M_RX_OVER_POS)
#define I2C_IC_INTR_MASK__M_RX_OVER_SET(x)                                         (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RX_OVER_POS)
#define I2C_IC_INTR_MASK__M_RX_OVER_CLEAR                                          (~I2C_IC_INTR_MASK__M_RX_OVER_MASK)
#define I2C_IC_INTR_MASK__M_RX_OVER_RESET                                          0x1

/* Field M_RX_UNDER definitions */
#define I2C_IC_INTR_MASK__M_RX_UNDER_POS                                           0
#define I2C_IC_INTR_MASK__M_RX_UNDER_WIDTH                                         1
#define I2C_IC_INTR_MASK__M_RX_UNDER_MASK                                          (0x1 << I2C_IC_INTR_MASK__M_RX_UNDER_POS)
#define I2C_IC_INTR_MASK__M_RX_UNDER_SET(x)                                        (((x) & 0x1 ) << I2C_IC_INTR_MASK__M_RX_UNDER_POS)
#define I2C_IC_INTR_MASK__M_RX_UNDER_CLEAR                                         (~I2C_IC_INTR_MASK__M_RX_UNDER_MASK)
#define I2C_IC_INTR_MASK__M_RX_UNDER_RESET                                         0x1

/* Register IC_RAW_INTR_STAT */
#define I2C_IC_RAW_INTR_STAT_OFFSET                                                0x34
#define I2C_IC_RAW_INTR_STAT_SIZE                                                  32
#define I2C_IC_RAW_INTR_STAT_RESET                                                 0x0

/* Fields for register IC_RAW_INTR_STAT */

/* Field RSVD_IC_RAW_INTR_STAT definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_POS                            20
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_WIDTH                          12
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_MASK                           (0xfff << I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_SET(x)                         (((x) & 0xfff ) << I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_CLEAR                          (~I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_IC_RAW_INTR_STAT_RESET                          0x0

/* Field RSVD_SLV_ADDR4_TAG definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_POS                               19
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_WIDTH                             1
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_MASK                              (0x1 << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_SET(x)                            (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_CLEAR                             (~I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR4_TAG_RESET                             0x0

/* Field RSVD_SLV_ADDR3_TAG definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_POS                               18
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_WIDTH                             1
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_MASK                              (0x1 << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_SET(x)                            (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_CLEAR                             (~I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR3_TAG_RESET                             0x0

/* Field RSVD_SLV_ADDR2_TAG definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_POS                               17
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_WIDTH                             1
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_MASK                              (0x1 << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_SET(x)                            (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_CLEAR                             (~I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR2_TAG_RESET                             0x0

/* Field RSVD_SLV_ADDR1_TAG definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_POS                               16
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_WIDTH                             1
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_MASK                              (0x1 << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_SET(x)                            (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_CLEAR                             (~I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_SLV_ADDR1_TAG_RESET                             0x0

/* Field RSVD_WR_REQ definitions */
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_POS                                      15
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_WIDTH                                    1
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_MASK                                     (0x1 << I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_SET(x)                                   (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_POS)
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_CLEAR                                    (~I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_MASK)
#define I2C_IC_RAW_INTR_STAT__RSVD_WR_REQ_RESET                                    0x0

/* Field SCL_STUCK_AT_LOW definitions */
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_POS                                 14
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_WIDTH                               1
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_MASK                                (0x1 << I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_POS)
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_SET(x)                              (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_POS)
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_CLEAR                               (~I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_MASK)
#define I2C_IC_RAW_INTR_STAT__SCL_STUCK_AT_LOW_RESET                               0x0

/* Field MASTER_ON_HOLD definitions */
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_POS                                   13
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_WIDTH                                 1
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_MASK                                  (0x1 << I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_POS)
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_SET(x)                                (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_POS)
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_CLEAR                                 (~I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_MASK)
#define I2C_IC_RAW_INTR_STAT__MASTER_ON_HOLD_RESET                                 0x0

/* Field RESTART_DET definitions */
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_POS                                      12
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_WIDTH                                    1
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_MASK                                     (0x1 << I2C_IC_RAW_INTR_STAT__RESTART_DET_POS)
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_SET(x)                                   (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RESTART_DET_POS)
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_CLEAR                                    (~I2C_IC_RAW_INTR_STAT__RESTART_DET_MASK)
#define I2C_IC_RAW_INTR_STAT__RESTART_DET_RESET                                    0x0

/* Field GEN_CALL definitions */
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_POS                                         11
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_WIDTH                                       1
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_MASK                                        (0x1 << I2C_IC_RAW_INTR_STAT__GEN_CALL_POS)
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_SET(x)                                      (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__GEN_CALL_POS)
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_CLEAR                                       (~I2C_IC_RAW_INTR_STAT__GEN_CALL_MASK)
#define I2C_IC_RAW_INTR_STAT__GEN_CALL_RESET                                       0x0

/* Field START_DET definitions */
#define I2C_IC_RAW_INTR_STAT__START_DET_POS                                        10
#define I2C_IC_RAW_INTR_STAT__START_DET_WIDTH                                      1
#define I2C_IC_RAW_INTR_STAT__START_DET_MASK                                       (0x1 << I2C_IC_RAW_INTR_STAT__START_DET_POS)
#define I2C_IC_RAW_INTR_STAT__START_DET_SET(x)                                     (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__START_DET_POS)
#define I2C_IC_RAW_INTR_STAT__START_DET_CLEAR                                      (~I2C_IC_RAW_INTR_STAT__START_DET_MASK)
#define I2C_IC_RAW_INTR_STAT__START_DET_RESET                                      0x0

/* Field STOP_DET definitions */
#define I2C_IC_RAW_INTR_STAT__STOP_DET_POS                                         9
#define I2C_IC_RAW_INTR_STAT__STOP_DET_WIDTH                                       1
#define I2C_IC_RAW_INTR_STAT__STOP_DET_MASK                                        (0x1 << I2C_IC_RAW_INTR_STAT__STOP_DET_POS)
#define I2C_IC_RAW_INTR_STAT__STOP_DET_SET(x)                                      (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__STOP_DET_POS)
#define I2C_IC_RAW_INTR_STAT__STOP_DET_CLEAR                                       (~I2C_IC_RAW_INTR_STAT__STOP_DET_MASK)
#define I2C_IC_RAW_INTR_STAT__STOP_DET_RESET                                       0x0

/* Field ACTIVITY definitions */
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_POS                                         8
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_WIDTH                                       1
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_MASK                                        (0x1 << I2C_IC_RAW_INTR_STAT__ACTIVITY_POS)
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_SET(x)                                      (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__ACTIVITY_POS)
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_CLEAR                                       (~I2C_IC_RAW_INTR_STAT__ACTIVITY_MASK)
#define I2C_IC_RAW_INTR_STAT__ACTIVITY_RESET                                       0x0

/* Field RX_DONE definitions */
#define I2C_IC_RAW_INTR_STAT__RX_DONE_POS                                          7
#define I2C_IC_RAW_INTR_STAT__RX_DONE_WIDTH                                        1
#define I2C_IC_RAW_INTR_STAT__RX_DONE_MASK                                         (0x1 << I2C_IC_RAW_INTR_STAT__RX_DONE_POS)
#define I2C_IC_RAW_INTR_STAT__RX_DONE_SET(x)                                       (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RX_DONE_POS)
#define I2C_IC_RAW_INTR_STAT__RX_DONE_CLEAR                                        (~I2C_IC_RAW_INTR_STAT__RX_DONE_MASK)
#define I2C_IC_RAW_INTR_STAT__RX_DONE_RESET                                        0x0

/* Field TX_ABRT definitions */
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_POS                                          6
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_WIDTH                                        1
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK                                         (0x1 << I2C_IC_RAW_INTR_STAT__TX_ABRT_POS)
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_SET(x)                                       (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__TX_ABRT_POS)
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_CLEAR                                        (~I2C_IC_RAW_INTR_STAT__TX_ABRT_MASK)
#define I2C_IC_RAW_INTR_STAT__TX_ABRT_RESET                                        0x0

/* Field RD_REQ definitions */
#define I2C_IC_RAW_INTR_STAT__RD_REQ_POS                                           5
#define I2C_IC_RAW_INTR_STAT__RD_REQ_WIDTH                                         1
#define I2C_IC_RAW_INTR_STAT__RD_REQ_MASK                                          (0x1 << I2C_IC_RAW_INTR_STAT__RD_REQ_POS)
#define I2C_IC_RAW_INTR_STAT__RD_REQ_SET(x)                                        (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RD_REQ_POS)
#define I2C_IC_RAW_INTR_STAT__RD_REQ_CLEAR                                         (~I2C_IC_RAW_INTR_STAT__RD_REQ_MASK)
#define I2C_IC_RAW_INTR_STAT__RD_REQ_RESET                                         0x0

/* Field TX_EMPTY definitions */
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_POS                                         4
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_WIDTH                                       1
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_MASK                                        (0x1 << I2C_IC_RAW_INTR_STAT__TX_EMPTY_POS)
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_SET(x)                                      (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__TX_EMPTY_POS)
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_CLEAR                                       (~I2C_IC_RAW_INTR_STAT__TX_EMPTY_MASK)
#define I2C_IC_RAW_INTR_STAT__TX_EMPTY_RESET                                       0x0

/* Field TX_OVER definitions */
#define I2C_IC_RAW_INTR_STAT__TX_OVER_POS                                          3
#define I2C_IC_RAW_INTR_STAT__TX_OVER_WIDTH                                        1
#define I2C_IC_RAW_INTR_STAT__TX_OVER_MASK                                         (0x1 << I2C_IC_RAW_INTR_STAT__TX_OVER_POS)
#define I2C_IC_RAW_INTR_STAT__TX_OVER_SET(x)                                       (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__TX_OVER_POS)
#define I2C_IC_RAW_INTR_STAT__TX_OVER_CLEAR                                        (~I2C_IC_RAW_INTR_STAT__TX_OVER_MASK)
#define I2C_IC_RAW_INTR_STAT__TX_OVER_RESET                                        0x0

/* Field RX_FULL definitions */
#define I2C_IC_RAW_INTR_STAT__RX_FULL_POS                                          2
#define I2C_IC_RAW_INTR_STAT__RX_FULL_WIDTH                                        1
#define I2C_IC_RAW_INTR_STAT__RX_FULL_MASK                                         (0x1 << I2C_IC_RAW_INTR_STAT__RX_FULL_POS)
#define I2C_IC_RAW_INTR_STAT__RX_FULL_SET(x)                                       (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RX_FULL_POS)
#define I2C_IC_RAW_INTR_STAT__RX_FULL_CLEAR                                        (~I2C_IC_RAW_INTR_STAT__RX_FULL_MASK)
#define I2C_IC_RAW_INTR_STAT__RX_FULL_RESET                                        0x0

/* Field RX_OVER definitions */
#define I2C_IC_RAW_INTR_STAT__RX_OVER_POS                                          1
#define I2C_IC_RAW_INTR_STAT__RX_OVER_WIDTH                                        1
#define I2C_IC_RAW_INTR_STAT__RX_OVER_MASK                                         (0x1 << I2C_IC_RAW_INTR_STAT__RX_OVER_POS)
#define I2C_IC_RAW_INTR_STAT__RX_OVER_SET(x)                                       (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RX_OVER_POS)
#define I2C_IC_RAW_INTR_STAT__RX_OVER_CLEAR                                        (~I2C_IC_RAW_INTR_STAT__RX_OVER_MASK)
#define I2C_IC_RAW_INTR_STAT__RX_OVER_RESET                                        0x0

/* Field RX_UNDER definitions */
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_POS                                         0
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_WIDTH                                       1
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_MASK                                        (0x1 << I2C_IC_RAW_INTR_STAT__RX_UNDER_POS)
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_SET(x)                                      (((x) & 0x1 ) << I2C_IC_RAW_INTR_STAT__RX_UNDER_POS)
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_CLEAR                                       (~I2C_IC_RAW_INTR_STAT__RX_UNDER_MASK)
#define I2C_IC_RAW_INTR_STAT__RX_UNDER_RESET                                       0x0

/* Register IC_RX_TL */
#define I2C_IC_RX_TL_OFFSET                                                        0x38
#define I2C_IC_RX_TL_SIZE                                                          32
#define I2C_IC_RX_TL_RESET                                                         0x4

/* Fields for register IC_RX_TL */

/* Field RSVD_IC_RX_TL definitions */
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_POS                                            8
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_WIDTH                                          24
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_MASK                                           (0xffffff << I2C_IC_RX_TL__RSVD_IC_RX_TL_POS)
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_SET(x)                                         (((x) & 0xffffff ) << I2C_IC_RX_TL__RSVD_IC_RX_TL_POS)
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_CLEAR                                          (~I2C_IC_RX_TL__RSVD_IC_RX_TL_MASK)
#define I2C_IC_RX_TL__RSVD_IC_RX_TL_RESET                                          0x0

/* Field RX_TL definitions */
#define I2C_IC_RX_TL__RX_TL_POS                                                    0
#define I2C_IC_RX_TL__RX_TL_WIDTH                                                  8
#define I2C_IC_RX_TL__RX_TL_MASK                                                   (0xff << I2C_IC_RX_TL__RX_TL_POS)
#define I2C_IC_RX_TL__RX_TL_SET(x)                                                 (((x) & 0xff ) << I2C_IC_RX_TL__RX_TL_POS)
#define I2C_IC_RX_TL__RX_TL_CLEAR                                                  (~I2C_IC_RX_TL__RX_TL_MASK)
#define I2C_IC_RX_TL__RX_TL_RESET                                                  0x4

/* Register IC_TX_TL */
#define I2C_IC_TX_TL_OFFSET                                                        0x3c
#define I2C_IC_TX_TL_SIZE                                                          32
#define I2C_IC_TX_TL_RESET                                                         0x4

/* Fields for register IC_TX_TL */

/* Field RSVD_IC_TX_TL definitions */
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_POS                                            8
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_WIDTH                                          24
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_MASK                                           (0xffffff << I2C_IC_TX_TL__RSVD_IC_TX_TL_POS)
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_SET(x)                                         (((x) & 0xffffff ) << I2C_IC_TX_TL__RSVD_IC_TX_TL_POS)
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_CLEAR                                          (~I2C_IC_TX_TL__RSVD_IC_TX_TL_MASK)
#define I2C_IC_TX_TL__RSVD_IC_TX_TL_RESET                                          0x0

/* Field TX_TL definitions */
#define I2C_IC_TX_TL__TX_TL_POS                                                    0
#define I2C_IC_TX_TL__TX_TL_WIDTH                                                  8
#define I2C_IC_TX_TL__TX_TL_MASK                                                   (0xff << I2C_IC_TX_TL__TX_TL_POS)
#define I2C_IC_TX_TL__TX_TL_SET(x)                                                 (((x) & 0xff ) << I2C_IC_TX_TL__TX_TL_POS)
#define I2C_IC_TX_TL__TX_TL_CLEAR                                                  (~I2C_IC_TX_TL__TX_TL_MASK)
#define I2C_IC_TX_TL__TX_TL_RESET                                                  0x4

/* Register IC_CLR_INTR */
#define I2C_IC_CLR_INTR_OFFSET                                                     0x40
#define I2C_IC_CLR_INTR_SIZE                                                       32
#define I2C_IC_CLR_INTR_RESET                                                      0x0

/* Fields for register IC_CLR_INTR */

/* Field RSVD_IC_CLR_INTR definitions */
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_POS                                      1
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_WIDTH                                    31
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_MASK                                     (0x7fffffff << I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_POS)
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_SET(x)                                   (((x) & 0x7fffffff ) << I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_POS)
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_CLEAR                                    (~I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_MASK)
#define I2C_IC_CLR_INTR__RSVD_IC_CLR_INTR_RESET                                    0x0

/* Field CLR_INTR definitions */
#define I2C_IC_CLR_INTR__CLR_INTR_POS                                              0
#define I2C_IC_CLR_INTR__CLR_INTR_WIDTH                                            1
#define I2C_IC_CLR_INTR__CLR_INTR_MASK                                             (0x1 << I2C_IC_CLR_INTR__CLR_INTR_POS)
#define I2C_IC_CLR_INTR__CLR_INTR_SET(x)                                           (((x) & 0x1 ) << I2C_IC_CLR_INTR__CLR_INTR_POS)
#define I2C_IC_CLR_INTR__CLR_INTR_CLEAR                                            (~I2C_IC_CLR_INTR__CLR_INTR_MASK)
#define I2C_IC_CLR_INTR__CLR_INTR_RESET                                            0x0

/* Register IC_CLR_RX_UNDER */
#define I2C_IC_CLR_RX_UNDER_OFFSET                                                 0x44
#define I2C_IC_CLR_RX_UNDER_SIZE                                                   32
#define I2C_IC_CLR_RX_UNDER_RESET                                                  0x0

/* Fields for register IC_CLR_RX_UNDER */

/* Field RSVD_IC_CLR_RX_UNDER definitions */
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_POS                              1
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_WIDTH                            31
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_MASK                             (0x7fffffff << I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_POS)
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_SET(x)                           (((x) & 0x7fffffff ) << I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_POS)
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_CLEAR                            (~I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_MASK)
#define I2C_IC_CLR_RX_UNDER__RSVD_IC_CLR_RX_UNDER_RESET                            0x0

/* Field CLR_RX_UNDER definitions */
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_POS                                      0
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_WIDTH                                    1
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_MASK                                     (0x1 << I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_POS)
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_SET(x)                                   (((x) & 0x1 ) << I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_POS)
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_CLEAR                                    (~I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_MASK)
#define I2C_IC_CLR_RX_UNDER__CLR_RX_UNDER_RESET                                    0x0

/* Register IC_CLR_RX_OVER */
#define I2C_IC_CLR_RX_OVER_OFFSET                                                  0x48
#define I2C_IC_CLR_RX_OVER_SIZE                                                    32
#define I2C_IC_CLR_RX_OVER_RESET                                                   0x0

/* Fields for register IC_CLR_RX_OVER */

/* Field RSVD_IC_CLR_RX_OVER definitions */
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_POS                                1
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_WIDTH                              31
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_MASK                               (0x7fffffff << I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_POS)
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_SET(x)                             (((x) & 0x7fffffff ) << I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_POS)
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_CLEAR                              (~I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_MASK)
#define I2C_IC_CLR_RX_OVER__RSVD_IC_CLR_RX_OVER_RESET                              0x0

/* Field CLR_RX_OVER definitions */
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_POS                                        0
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_WIDTH                                      1
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_MASK                                       (0x1 << I2C_IC_CLR_RX_OVER__CLR_RX_OVER_POS)
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_SET(x)                                     (((x) & 0x1 ) << I2C_IC_CLR_RX_OVER__CLR_RX_OVER_POS)
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_CLEAR                                      (~I2C_IC_CLR_RX_OVER__CLR_RX_OVER_MASK)
#define I2C_IC_CLR_RX_OVER__CLR_RX_OVER_RESET                                      0x0

/* Register IC_CLR_TX_OVER */
#define I2C_IC_CLR_TX_OVER_OFFSET                                                  0x4c
#define I2C_IC_CLR_TX_OVER_SIZE                                                    32
#define I2C_IC_CLR_TX_OVER_RESET                                                   0x0

/* Fields for register IC_CLR_TX_OVER */

/* Field RSVD_IC_CLR_TX_OVER definitions */
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_POS                                1
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_WIDTH                              31
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_MASK                               (0x7fffffff << I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_POS)
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_SET(x)                             (((x) & 0x7fffffff ) << I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_POS)
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_CLEAR                              (~I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_MASK)
#define I2C_IC_CLR_TX_OVER__RSVD_IC_CLR_TX_OVER_RESET                              0x0

/* Field CLR_TX_OVER definitions */
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_POS                                        0
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_WIDTH                                      1
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_MASK                                       (0x1 << I2C_IC_CLR_TX_OVER__CLR_TX_OVER_POS)
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_SET(x)                                     (((x) & 0x1 ) << I2C_IC_CLR_TX_OVER__CLR_TX_OVER_POS)
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_CLEAR                                      (~I2C_IC_CLR_TX_OVER__CLR_TX_OVER_MASK)
#define I2C_IC_CLR_TX_OVER__CLR_TX_OVER_RESET                                      0x0

/* Register IC_CLR_RD_REQ */
#define I2C_IC_CLR_RD_REQ_OFFSET                                                   0x50
#define I2C_IC_CLR_RD_REQ_SIZE                                                     32
#define I2C_IC_CLR_RD_REQ_RESET                                                    0x0

/* Fields for register IC_CLR_RD_REQ */

/* Field RSVD_IC_CLR_RD_REQ definitions */
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_POS                                  1
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_WIDTH                                31
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_MASK                                 (0x7fffffff << I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_POS)
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_SET(x)                               (((x) & 0x7fffffff ) << I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_POS)
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_CLEAR                                (~I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_MASK)
#define I2C_IC_CLR_RD_REQ__RSVD_IC_CLR_RD_REQ_RESET                                0x0

/* Field CLR_RD_REQ definitions */
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_POS                                          0
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_WIDTH                                        1
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_MASK                                         (0x1 << I2C_IC_CLR_RD_REQ__CLR_RD_REQ_POS)
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_SET(x)                                       (((x) & 0x1 ) << I2C_IC_CLR_RD_REQ__CLR_RD_REQ_POS)
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_CLEAR                                        (~I2C_IC_CLR_RD_REQ__CLR_RD_REQ_MASK)
#define I2C_IC_CLR_RD_REQ__CLR_RD_REQ_RESET                                        0x0

/* Register IC_CLR_TX_ABRT */
#define I2C_IC_CLR_TX_ABRT_OFFSET                                                  0x54
#define I2C_IC_CLR_TX_ABRT_SIZE                                                    32
#define I2C_IC_CLR_TX_ABRT_RESET                                                   0x0

/* Fields for register IC_CLR_TX_ABRT */

/* Field RSVD_IC_CLR_TX_ABRT definitions */
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_POS                                1
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_WIDTH                              31
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_MASK                               (0x7fffffff << I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_POS)
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_SET(x)                             (((x) & 0x7fffffff ) << I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_POS)
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_CLEAR                              (~I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_MASK)
#define I2C_IC_CLR_TX_ABRT__RSVD_IC_CLR_TX_ABRT_RESET                              0x0

/* Field CLR_TX_ABRT definitions */
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_POS                                        0
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_WIDTH                                      1
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_MASK                                       (0x1 << I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_POS)
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_SET(x)                                     (((x) & 0x1 ) << I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_POS)
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_CLEAR                                      (~I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_MASK)
#define I2C_IC_CLR_TX_ABRT__CLR_TX_ABRT_RESET                                      0x0

/* Register IC_CLR_RX_DONE */
#define I2C_IC_CLR_RX_DONE_OFFSET                                                  0x58
#define I2C_IC_CLR_RX_DONE_SIZE                                                    32
#define I2C_IC_CLR_RX_DONE_RESET                                                   0x0

/* Fields for register IC_CLR_RX_DONE */

/* Field RSVD_IC_CLR_RX_DONE definitions */
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_POS                                1
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_WIDTH                              31
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_MASK                               (0x7fffffff << I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_POS)
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_SET(x)                             (((x) & 0x7fffffff ) << I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_POS)
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_CLEAR                              (~I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_MASK)
#define I2C_IC_CLR_RX_DONE__RSVD_IC_CLR_RX_DONE_RESET                              0x0

/* Field CLR_RX_DONE definitions */
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_POS                                        0
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_WIDTH                                      1
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_MASK                                       (0x1 << I2C_IC_CLR_RX_DONE__CLR_RX_DONE_POS)
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_SET(x)                                     (((x) & 0x1 ) << I2C_IC_CLR_RX_DONE__CLR_RX_DONE_POS)
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_CLEAR                                      (~I2C_IC_CLR_RX_DONE__CLR_RX_DONE_MASK)
#define I2C_IC_CLR_RX_DONE__CLR_RX_DONE_RESET                                      0x0

/* Register IC_CLR_ACTIVITY */
#define I2C_IC_CLR_ACTIVITY_OFFSET                                                 0x5c
#define I2C_IC_CLR_ACTIVITY_SIZE                                                   32
#define I2C_IC_CLR_ACTIVITY_RESET                                                  0x0

/* Fields for register IC_CLR_ACTIVITY */

/* Field RSVD_IC_CLR_ACTIVITY definitions */
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_POS                              1
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_WIDTH                            31
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_MASK                             (0x7fffffff << I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_POS)
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_SET(x)                           (((x) & 0x7fffffff ) << I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_POS)
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_CLEAR                            (~I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_MASK)
#define I2C_IC_CLR_ACTIVITY__RSVD_IC_CLR_ACTIVITY_RESET                            0x0

/* Field CLR_ACTIVITY definitions */
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_POS                                      0
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_WIDTH                                    1
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_MASK                                     (0x1 << I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_POS)
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_SET(x)                                   (((x) & 0x1 ) << I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_POS)
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_CLEAR                                    (~I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_MASK)
#define I2C_IC_CLR_ACTIVITY__CLR_ACTIVITY_RESET                                    0x0

/* Register IC_CLR_STOP_DET */
#define I2C_IC_CLR_STOP_DET_OFFSET                                                 0x60
#define I2C_IC_CLR_STOP_DET_SIZE                                                   32
#define I2C_IC_CLR_STOP_DET_RESET                                                  0x0

/* Fields for register IC_CLR_STOP_DET */

/* Field RSVD_IC_CLR_STOP_DET definitions */
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_POS                              1
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_WIDTH                            31
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_MASK                             (0x7fffffff << I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_POS)
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_SET(x)                           (((x) & 0x7fffffff ) << I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_POS)
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_CLEAR                            (~I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_MASK)
#define I2C_IC_CLR_STOP_DET__RSVD_IC_CLR_STOP_DET_RESET                            0x0

/* Field CLR_STOP_DET definitions */
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_POS                                      0
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_WIDTH                                    1
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_MASK                                     (0x1 << I2C_IC_CLR_STOP_DET__CLR_STOP_DET_POS)
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_SET(x)                                   (((x) & 0x1 ) << I2C_IC_CLR_STOP_DET__CLR_STOP_DET_POS)
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_CLEAR                                    (~I2C_IC_CLR_STOP_DET__CLR_STOP_DET_MASK)
#define I2C_IC_CLR_STOP_DET__CLR_STOP_DET_RESET                                    0x0

/* Register IC_CLR_START_DET */
#define I2C_IC_CLR_START_DET_OFFSET                                                0x64
#define I2C_IC_CLR_START_DET_SIZE                                                  32
#define I2C_IC_CLR_START_DET_RESET                                                 0x0

/* Fields for register IC_CLR_START_DET */

/* Field RSVD_IC_CLR_START_DET definitions */
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_POS                            1
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_WIDTH                          31
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_MASK                           (0x7fffffff << I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_POS)
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_SET(x)                         (((x) & 0x7fffffff ) << I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_POS)
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_CLEAR                          (~I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_MASK)
#define I2C_IC_CLR_START_DET__RSVD_IC_CLR_START_DET_RESET                          0x0

/* Field CLR_START_DET definitions */
#define I2C_IC_CLR_START_DET__CLR_START_DET_POS                                    0
#define I2C_IC_CLR_START_DET__CLR_START_DET_WIDTH                                  1
#define I2C_IC_CLR_START_DET__CLR_START_DET_MASK                                   (0x1 << I2C_IC_CLR_START_DET__CLR_START_DET_POS)
#define I2C_IC_CLR_START_DET__CLR_START_DET_SET(x)                                 (((x) & 0x1 ) << I2C_IC_CLR_START_DET__CLR_START_DET_POS)
#define I2C_IC_CLR_START_DET__CLR_START_DET_CLEAR                                  (~I2C_IC_CLR_START_DET__CLR_START_DET_MASK)
#define I2C_IC_CLR_START_DET__CLR_START_DET_RESET                                  0x0

/* Register IC_CLR_GEN_CALL */
#define I2C_IC_CLR_GEN_CALL_OFFSET                                                 0x68
#define I2C_IC_CLR_GEN_CALL_SIZE                                                   32
#define I2C_IC_CLR_GEN_CALL_RESET                                                  0x0

/* Fields for register IC_CLR_GEN_CALL */

/* Field RSVD_IC_CLR_GEN_CALL definitions */
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_POS                              1
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_WIDTH                            31
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_MASK                             (0x7fffffff << I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_POS)
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_SET(x)                           (((x) & 0x7fffffff ) << I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_POS)
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_CLEAR                            (~I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_MASK)
#define I2C_IC_CLR_GEN_CALL__RSVD_IC_CLR_GEN_CALL_RESET                            0x0

/* Field CLR_GEN_CALL definitions */
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_POS                                      0
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_WIDTH                                    1
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_MASK                                     (0x1 << I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_POS)
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_SET(x)                                   (((x) & 0x1 ) << I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_POS)
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_CLEAR                                    (~I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_MASK)
#define I2C_IC_CLR_GEN_CALL__CLR_GEN_CALL_RESET                                    0x0

/* Register IC_ENABLE */
#define I2C_IC_ENABLE_OFFSET                                                       0x6c
#define I2C_IC_ENABLE_SIZE                                                         32
#define I2C_IC_ENABLE_RESET                                                        0x0

/* Fields for register IC_ENABLE */

/* Field RSVD_IC_ENABLE_2 definitions */
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_POS                                        23
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_WIDTH                                      9
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_MASK                                       (0x1ff << I2C_IC_ENABLE__RSVD_IC_ENABLE_2_POS)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_SET(x)                                     (((x) & 0x1ff ) << I2C_IC_ENABLE__RSVD_IC_ENABLE_2_POS)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_CLEAR                                      (~I2C_IC_ENABLE__RSVD_IC_ENABLE_2_MASK)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_2_RESET                                      0x0

/* Field RSVD_IC_SAR4_EN definitions */
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_POS                                         22
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_WIDTH                                       1
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_MASK                                        (0x1 << I2C_IC_ENABLE__RSVD_IC_SAR4_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_SET(x)                                      (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_IC_SAR4_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_CLEAR                                       (~I2C_IC_ENABLE__RSVD_IC_SAR4_EN_MASK)
#define I2C_IC_ENABLE__RSVD_IC_SAR4_EN_RESET                                       0x0

/* Field RSVD_IC_SAR3_EN definitions */
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_POS                                         21
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_WIDTH                                       1
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_MASK                                        (0x1 << I2C_IC_ENABLE__RSVD_IC_SAR3_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_SET(x)                                      (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_IC_SAR3_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_CLEAR                                       (~I2C_IC_ENABLE__RSVD_IC_SAR3_EN_MASK)
#define I2C_IC_ENABLE__RSVD_IC_SAR3_EN_RESET                                       0x0

/* Field RSVD_IC_SAR2_EN definitions */
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_POS                                         20
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_WIDTH                                       1
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_MASK                                        (0x1 << I2C_IC_ENABLE__RSVD_IC_SAR2_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_SET(x)                                      (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_IC_SAR2_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_CLEAR                                       (~I2C_IC_ENABLE__RSVD_IC_SAR2_EN_MASK)
#define I2C_IC_ENABLE__RSVD_IC_SAR2_EN_RESET                                       0x0

/* Field RSVD_IC_SAR_EN definitions */
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_POS                                          19
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_WIDTH                                        1
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_MASK                                         (0x1 << I2C_IC_ENABLE__RSVD_IC_SAR_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_SET(x)                                       (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_IC_SAR_EN_POS)
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_CLEAR                                        (~I2C_IC_ENABLE__RSVD_IC_SAR_EN_MASK)
#define I2C_IC_ENABLE__RSVD_IC_SAR_EN_RESET                                        0x0

/* Field RSVD_SMBUS_ALERT_EN definitions */
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_POS                                     18
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_WIDTH                                   1
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_MASK                                    (0x1 << I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_SET(x)                                  (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_CLEAR                                   (~I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_MASK)
#define I2C_IC_ENABLE__RSVD_SMBUS_ALERT_EN_RESET                                   0x0

/* Field RSVD_SMBUS_SUSPEND_EN definitions */
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_POS                                   17
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_WIDTH                                 1
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_MASK                                  (0x1 << I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_SET(x)                                (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_CLEAR                                 (~I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_MASK)
#define I2C_IC_ENABLE__RSVD_SMBUS_SUSPEND_EN_RESET                                 0x0

/* Field RSVD_SMBUS_CLK_RESET definitions */
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_POS                                    16
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_WIDTH                                  1
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_MASK                                   (0x1 << I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_SET(x)                                 (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_POS)
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_CLEAR                                  (~I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_MASK)
#define I2C_IC_ENABLE__RSVD_SMBUS_CLK_RESET_RESET                                  0x0

/* Field RSVD_IC_ENABLE_1 definitions */
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_POS                                        4
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_WIDTH                                      12
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_MASK                                       (0xfff << I2C_IC_ENABLE__RSVD_IC_ENABLE_1_POS)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_SET(x)                                     (((x) & 0xfff ) << I2C_IC_ENABLE__RSVD_IC_ENABLE_1_POS)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_CLEAR                                      (~I2C_IC_ENABLE__RSVD_IC_ENABLE_1_MASK)
#define I2C_IC_ENABLE__RSVD_IC_ENABLE_1_RESET                                      0x0

/* Field SDA_STUCK_RECOVERY_ENABLE definitions */
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_POS                               3
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_WIDTH                             1
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_MASK                              (0x1 << I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_POS)
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_SET(x)                            (((x) & 0x1 ) << I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_POS)
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_CLEAR                             (~I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_MASK)
#define I2C_IC_ENABLE__SDA_STUCK_RECOVERY_ENABLE_RESET                             0x0

/* Field RSVD_TX_CMD_BLOCK definitions */
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_POS                                       2
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_WIDTH                                     1
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_MASK                                      (0x1 << I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_POS)
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_SET(x)                                    (((x) & 0x1 ) << I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_POS)
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_CLEAR                                     (~I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_MASK)
#define I2C_IC_ENABLE__RSVD_TX_CMD_BLOCK_RESET                                     0x0

/* Field ABORT definitions */
#define I2C_IC_ENABLE__ABORT_POS                                                   1
#define I2C_IC_ENABLE__ABORT_WIDTH                                                 1
#define I2C_IC_ENABLE__ABORT_MASK                                                  (0x1 << I2C_IC_ENABLE__ABORT_POS)
#define I2C_IC_ENABLE__ABORT_SET(x)                                                (((x) & 0x1 ) << I2C_IC_ENABLE__ABORT_POS)
#define I2C_IC_ENABLE__ABORT_CLEAR                                                 (~I2C_IC_ENABLE__ABORT_MASK)
#define I2C_IC_ENABLE__ABORT_RESET                                                 0x0

/* Field ENABLE definitions */
#define I2C_IC_ENABLE__ENABLE_POS                                                  0
#define I2C_IC_ENABLE__ENABLE_WIDTH                                                1
#define I2C_IC_ENABLE__ENABLE_MASK                                                 (0x1 << I2C_IC_ENABLE__ENABLE_POS)
#define I2C_IC_ENABLE__ENABLE_SET(x)                                               (((x) & 0x1 ) << I2C_IC_ENABLE__ENABLE_POS)
#define I2C_IC_ENABLE__ENABLE_CLEAR                                                (~I2C_IC_ENABLE__ENABLE_MASK)
#define I2C_IC_ENABLE__ENABLE_RESET                                                0x0

/* Register IC_STATUS */
#define I2C_IC_STATUS_OFFSET                                                       0x70
#define I2C_IC_STATUS_SIZE                                                         32
#define I2C_IC_STATUS_RESET                                                        0x6

/* Fields for register IC_STATUS */

/* Field RSVD_IC_STATUS_2 definitions */
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_POS                                        27
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_WIDTH                                      5
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_MASK                                       (0x1f << I2C_IC_STATUS__RSVD_IC_STATUS_2_POS)
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_SET(x)                                     (((x) & 0x1f ) << I2C_IC_STATUS__RSVD_IC_STATUS_2_POS)
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_CLEAR                                      (~I2C_IC_STATUS__RSVD_IC_STATUS_2_MASK)
#define I2C_IC_STATUS__RSVD_IC_STATUS_2_RESET                                      0x0

/* Field RSVD_SMBUS_SLAVE_ADDR4_RESOLVED definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_POS                         26
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_WIDTH                       1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_MASK                        (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_SET(x)                      (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_CLEAR                       (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_RESOLVED_RESET                       0x0

/* Field RSVD_SMBUS_SLAVE_ADDR4_VALID definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_POS                            25
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_WIDTH                          1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_MASK                           (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_SET(x)                         (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_CLEAR                          (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR4_VALID_RESET                          0x0

/* Field RSVD_SMBUS_SLAVE_ADDR3_RESOLVED definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_POS                         24
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_WIDTH                       1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_MASK                        (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_SET(x)                      (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_CLEAR                       (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_RESOLVED_RESET                       0x0

/* Field RSVD_SMBUS_SLAVE_ADDR3_VALID definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_POS                            23
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_WIDTH                          1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_MASK                           (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_SET(x)                         (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_CLEAR                          (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR3_VALID_RESET                          0x0

/* Field RSVD_SMBUS_SLAVE_ADDR2_RESOLVED definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_POS                         22
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_WIDTH                       1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_MASK                        (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_SET(x)                      (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_CLEAR                       (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_RESOLVED_RESET                       0x0

/* Field RSVD_SMBUS_SLAVE_ADDR2_VALID definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_POS                            21
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_WIDTH                          1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_MASK                           (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_SET(x)                         (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_CLEAR                          (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR2_VALID_RESET                          0x0

/* Field RSVD_SMBUS_ALERT_STATUS definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_POS                                 20
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_WIDTH                               1
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_MASK                                (0x1 << I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_SET(x)                              (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_CLEAR                               (~I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_ALERT_STATUS_RESET                               0x0

/* Field RSVD_SMBUS_SUSPEND_STATUS definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_POS                               19
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_WIDTH                             1
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_MASK                              (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_SET(x)                            (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_CLEAR                             (~I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SUSPEND_STATUS_RESET                             0x0

/* Field RSVD_SMBUS_SLAVE_ADDR_RESOLVED definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_POS                          18
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_WIDTH                        1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_MASK                         (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_SET(x)                       (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_CLEAR                        (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_RESOLVED_RESET                        0x0

/* Field RSVD_SMBUS_SLAVE_ADDR_VALID definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_POS                             17
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_WIDTH                           1
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_MASK                            (0x1 << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_SET(x)                          (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_CLEAR                           (~I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_SLAVE_ADDR_VALID_RESET                           0x0

/* Field RSVD_SMBUS_QUICK_CMD_BIT definitions */
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_POS                                16
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_WIDTH                              1
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_MASK                               (0x1 << I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_SET(x)                             (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_POS)
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_CLEAR                              (~I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_MASK)
#define I2C_IC_STATUS__RSVD_SMBUS_QUICK_CMD_BIT_RESET                              0x0

/* Field RSVD_IC_STATUS_1 definitions */
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_POS                                        13
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_WIDTH                                      3
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_MASK                                       (0x7 << I2C_IC_STATUS__RSVD_IC_STATUS_1_POS)
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_SET(x)                                     (((x) & 0x7 ) << I2C_IC_STATUS__RSVD_IC_STATUS_1_POS)
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_CLEAR                                      (~I2C_IC_STATUS__RSVD_IC_STATUS_1_MASK)
#define I2C_IC_STATUS__RSVD_IC_STATUS_1_RESET                                      0x0

/* Field RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH definitions */
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_POS                       12
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_WIDTH                     1
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_MASK                      (0x1 << I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_POS)
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_SET(x)                    (((x) & 0x1 ) << I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_POS)
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_CLEAR                     (~I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_MASK)
#define I2C_IC_STATUS__RSVD_SLV_ISO_SAR_DATA_CLK_STRETCH_RESET                     0x0

/* Field SDA_STUCK_NOT_RECOVERED definitions */
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_POS                                 11
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_WIDTH                               1
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_MASK                                (0x1 << I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_POS)
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_SET(x)                              (((x) & 0x1 ) << I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_POS)
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_CLEAR                               (~I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_MASK)
#define I2C_IC_STATUS__SDA_STUCK_NOT_RECOVERED_RESET                               0x0

/* Field SLV_HOLD_RX_FIFO_FULL definitions */
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_POS                                   10
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_WIDTH                                 1
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_MASK                                  (0x1 << I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_POS)
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_SET(x)                                (((x) & 0x1 ) << I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_POS)
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_CLEAR                                 (~I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_MASK)
#define I2C_IC_STATUS__SLV_HOLD_RX_FIFO_FULL_RESET                                 0x0

/* Field SLV_HOLD_TX_FIFO_EMPTY definitions */
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_POS                                  9
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_WIDTH                                1
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_MASK                                 (0x1 << I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_POS)
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_SET(x)                               (((x) & 0x1 ) << I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_POS)
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_CLEAR                                (~I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_MASK)
#define I2C_IC_STATUS__SLV_HOLD_TX_FIFO_EMPTY_RESET                                0x0

/* Field MST_HOLD_RX_FIFO_FULL definitions */
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_POS                                   8
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_WIDTH                                 1
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_MASK                                  (0x1 << I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_POS)
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_SET(x)                                (((x) & 0x1 ) << I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_POS)
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_CLEAR                                 (~I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_MASK)
#define I2C_IC_STATUS__MST_HOLD_RX_FIFO_FULL_RESET                                 0x0

/* Field MST_HOLD_TX_FIFO_EMPTY definitions */
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_POS                                  7
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_WIDTH                                1
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_MASK                                 (0x1 << I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_POS)
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_SET(x)                               (((x) & 0x1 ) << I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_POS)
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_CLEAR                                (~I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_MASK)
#define I2C_IC_STATUS__MST_HOLD_TX_FIFO_EMPTY_RESET                                0x0

/* Field SLV_ACTIVITY definitions */
#define I2C_IC_STATUS__SLV_ACTIVITY_POS                                            6
#define I2C_IC_STATUS__SLV_ACTIVITY_WIDTH                                          1
#define I2C_IC_STATUS__SLV_ACTIVITY_MASK                                           (0x1 << I2C_IC_STATUS__SLV_ACTIVITY_POS)
#define I2C_IC_STATUS__SLV_ACTIVITY_SET(x)                                         (((x) & 0x1 ) << I2C_IC_STATUS__SLV_ACTIVITY_POS)
#define I2C_IC_STATUS__SLV_ACTIVITY_CLEAR                                          (~I2C_IC_STATUS__SLV_ACTIVITY_MASK)
#define I2C_IC_STATUS__SLV_ACTIVITY_RESET                                          0x0

/* Field MST_ACTIVITY definitions */
#define I2C_IC_STATUS__MST_ACTIVITY_POS                                            5
#define I2C_IC_STATUS__MST_ACTIVITY_WIDTH                                          1
#define I2C_IC_STATUS__MST_ACTIVITY_MASK                                           (0x1 << I2C_IC_STATUS__MST_ACTIVITY_POS)
#define I2C_IC_STATUS__MST_ACTIVITY_SET(x)                                         (((x) & 0x1 ) << I2C_IC_STATUS__MST_ACTIVITY_POS)
#define I2C_IC_STATUS__MST_ACTIVITY_CLEAR                                          (~I2C_IC_STATUS__MST_ACTIVITY_MASK)
#define I2C_IC_STATUS__MST_ACTIVITY_RESET                                          0x0

/* Field RFF definitions */
#define I2C_IC_STATUS__RFF_POS                                                     4
#define I2C_IC_STATUS__RFF_WIDTH                                                   1
#define I2C_IC_STATUS__RFF_MASK                                                    (0x1 << I2C_IC_STATUS__RFF_POS)
#define I2C_IC_STATUS__RFF_SET(x)                                                  (((x) & 0x1 ) << I2C_IC_STATUS__RFF_POS)
#define I2C_IC_STATUS__RFF_CLEAR                                                   (~I2C_IC_STATUS__RFF_MASK)
#define I2C_IC_STATUS__RFF_RESET                                                   0x0

/* Field RFNE definitions */
#define I2C_IC_STATUS__RFNE_POS                                                    3
#define I2C_IC_STATUS__RFNE_WIDTH                                                  1
#define I2C_IC_STATUS__RFNE_MASK                                                   (0x1 << I2C_IC_STATUS__RFNE_POS)
#define I2C_IC_STATUS__RFNE_SET(x)                                                 (((x) & 0x1 ) << I2C_IC_STATUS__RFNE_POS)
#define I2C_IC_STATUS__RFNE_CLEAR                                                  (~I2C_IC_STATUS__RFNE_MASK)
#define I2C_IC_STATUS__RFNE_RESET                                                  0x0

/* Field TFE definitions */
#define I2C_IC_STATUS__TFE_POS                                                     2
#define I2C_IC_STATUS__TFE_WIDTH                                                   1
#define I2C_IC_STATUS__TFE_MASK                                                    (0x1 << I2C_IC_STATUS__TFE_POS)
#define I2C_IC_STATUS__TFE_SET(x)                                                  (((x) & 0x1 ) << I2C_IC_STATUS__TFE_POS)
#define I2C_IC_STATUS__TFE_CLEAR                                                   (~I2C_IC_STATUS__TFE_MASK)
#define I2C_IC_STATUS__TFE_RESET                                                   0x1

/* Field TFNF definitions */
#define I2C_IC_STATUS__TFNF_POS                                                    1
#define I2C_IC_STATUS__TFNF_WIDTH                                                  1
#define I2C_IC_STATUS__TFNF_MASK                                                   (0x1 << I2C_IC_STATUS__TFNF_POS)
#define I2C_IC_STATUS__TFNF_SET(x)                                                 (((x) & 0x1 ) << I2C_IC_STATUS__TFNF_POS)
#define I2C_IC_STATUS__TFNF_CLEAR                                                  (~I2C_IC_STATUS__TFNF_MASK)
#define I2C_IC_STATUS__TFNF_RESET                                                  0x1

/* Field ACTIVITY definitions */
#define I2C_IC_STATUS__ACTIVITY_POS                                                0
#define I2C_IC_STATUS__ACTIVITY_WIDTH                                              1
#define I2C_IC_STATUS__ACTIVITY_MASK                                               (0x1 << I2C_IC_STATUS__ACTIVITY_POS)
#define I2C_IC_STATUS__ACTIVITY_SET(x)                                             (((x) & 0x1 ) << I2C_IC_STATUS__ACTIVITY_POS)
#define I2C_IC_STATUS__ACTIVITY_CLEAR                                              (~I2C_IC_STATUS__ACTIVITY_MASK)
#define I2C_IC_STATUS__ACTIVITY_RESET                                              0x0

/* Register IC_TXFLR */
#define I2C_IC_TXFLR_OFFSET                                                        0x74
#define I2C_IC_TXFLR_SIZE                                                          32
#define I2C_IC_TXFLR_RESET                                                         0x0

/* Fields for register IC_TXFLR */

/* Field RSVD_TXFLR definitions */
#define I2C_IC_TXFLR__RSVD_TXFLR_POS                                               7
#define I2C_IC_TXFLR__RSVD_TXFLR_WIDTH                                             25
#define I2C_IC_TXFLR__RSVD_TXFLR_MASK                                              (0x1ffffff << I2C_IC_TXFLR__RSVD_TXFLR_POS)
#define I2C_IC_TXFLR__RSVD_TXFLR_SET(x)                                            (((x) & 0x1ffffff ) << I2C_IC_TXFLR__RSVD_TXFLR_POS)
#define I2C_IC_TXFLR__RSVD_TXFLR_CLEAR                                             (~I2C_IC_TXFLR__RSVD_TXFLR_MASK)
#define I2C_IC_TXFLR__RSVD_TXFLR_RESET                                             0x0

/* Field TXFLR definitions */
#define I2C_IC_TXFLR__TXFLR_POS                                                    0
#define I2C_IC_TXFLR__TXFLR_WIDTH                                                  7
#define I2C_IC_TXFLR__TXFLR_MASK                                                   (0x7f << I2C_IC_TXFLR__TXFLR_POS)
#define I2C_IC_TXFLR__TXFLR_SET(x)                                                 (((x) & 0x7f ) << I2C_IC_TXFLR__TXFLR_POS)
#define I2C_IC_TXFLR__TXFLR_CLEAR                                                  (~I2C_IC_TXFLR__TXFLR_MASK)
#define I2C_IC_TXFLR__TXFLR_RESET                                                  0x0

/* Register IC_RXFLR */
#define I2C_IC_RXFLR_OFFSET                                                        0x78
#define I2C_IC_RXFLR_SIZE                                                          32
#define I2C_IC_RXFLR_RESET                                                         0x0

/* Fields for register IC_RXFLR */

/* Field RSVD_RXFLR definitions */
#define I2C_IC_RXFLR__RSVD_RXFLR_POS                                               7
#define I2C_IC_RXFLR__RSVD_RXFLR_WIDTH                                             25
#define I2C_IC_RXFLR__RSVD_RXFLR_MASK                                              (0x1ffffff << I2C_IC_RXFLR__RSVD_RXFLR_POS)
#define I2C_IC_RXFLR__RSVD_RXFLR_SET(x)                                            (((x) & 0x1ffffff ) << I2C_IC_RXFLR__RSVD_RXFLR_POS)
#define I2C_IC_RXFLR__RSVD_RXFLR_CLEAR                                             (~I2C_IC_RXFLR__RSVD_RXFLR_MASK)
#define I2C_IC_RXFLR__RSVD_RXFLR_RESET                                             0x0

/* Field RXFLR definitions */
#define I2C_IC_RXFLR__RXFLR_POS                                                    0
#define I2C_IC_RXFLR__RXFLR_WIDTH                                                  7
#define I2C_IC_RXFLR__RXFLR_MASK                                                   (0x7f << I2C_IC_RXFLR__RXFLR_POS)
#define I2C_IC_RXFLR__RXFLR_SET(x)                                                 (((x) & 0x7f ) << I2C_IC_RXFLR__RXFLR_POS)
#define I2C_IC_RXFLR__RXFLR_CLEAR                                                  (~I2C_IC_RXFLR__RXFLR_MASK)
#define I2C_IC_RXFLR__RXFLR_RESET                                                  0x0

/* Register IC_SDA_HOLD */
#define I2C_IC_SDA_HOLD_OFFSET                                                     0x7c
#define I2C_IC_SDA_HOLD_SIZE                                                       32
#define I2C_IC_SDA_HOLD_RESET                                                      0x1

/* Fields for register IC_SDA_HOLD */

/* Field RSVD_IC_SDA_HOLD definitions */
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_POS                                      24
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_WIDTH                                    8
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_MASK                                     (0xff << I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_POS)
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_SET(x)                                   (((x) & 0xff ) << I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_POS)
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_CLEAR                                    (~I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_MASK)
#define I2C_IC_SDA_HOLD__RSVD_IC_SDA_HOLD_RESET                                    0x0

/* Field IC_SDA_RX_HOLD definitions */
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_POS                                        16
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_WIDTH                                      8
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_MASK                                       (0xff << I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_POS)
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_SET(x)                                     (((x) & 0xff ) << I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_POS)
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_CLEAR                                      (~I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_MASK)
#define I2C_IC_SDA_HOLD__IC_SDA_RX_HOLD_RESET                                      0x0

/* Field IC_SDA_TX_HOLD definitions */
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_POS                                        0
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_WIDTH                                      16
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_MASK                                       (0xffff << I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_POS)
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_SET(x)                                     (((x) & 0xffff ) << I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_POS)
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_CLEAR                                      (~I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_MASK)
#define I2C_IC_SDA_HOLD__IC_SDA_TX_HOLD_RESET                                      0x1

/* Register IC_TX_ABRT_SOURCE */
#define I2C_IC_TX_ABRT_SOURCE_OFFSET                                               0x80
#define I2C_IC_TX_ABRT_SOURCE_SIZE                                                 32
#define I2C_IC_TX_ABRT_SOURCE_RESET                                                0x0

/* Fields for register IC_TX_ABRT_SOURCE */

/* Field TX_FLUSH_CNT definitions */
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_POS                                    23
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_WIDTH                                  9
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_MASK                                   (0x1ff << I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_POS)
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_SET(x)                                 (((x) & 0x1ff ) << I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_POS)
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_CLEAR                                  (~I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_MASK)
#define I2C_IC_TX_ABRT_SOURCE__TX_FLUSH_CNT_RESET                                  0x0

/* Field RSVD_IC_TX_ABRT_SOURCE definitions */
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_POS                          21
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_WIDTH                        2
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_MASK                         (0x3 << I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_POS)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_SET(x)                       (((x) & 0x3 ) << I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_POS)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_CLEAR                        (~I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_MASK)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_IC_TX_ABRT_SOURCE_RESET                        0x0

/* Field RSVD_ABRT_DEVICE_WRITE definitions */
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_POS                          18
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_WIDTH                        3
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_MASK                         (0x7 << I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_POS)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_SET(x)                       (((x) & 0x7 ) << I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_POS)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_CLEAR                        (~I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_MASK)
#define I2C_IC_TX_ABRT_SOURCE__RSVD_ABRT_DEVICE_WRITE_RESET                        0x0

/* Field ABRT_SDA_STUCK_AT_LOW definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_POS                           17
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_WIDTH                         1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_MASK                          (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_SET(x)                        (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_CLEAR                         (~I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SDA_STUCK_AT_LOW_RESET                         0x0

/* Field ABRT_USER_ABRT definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_POS                                  16
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_WIDTH                                1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_MASK                                 (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_SET(x)                               (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_CLEAR                                (~I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_USER_ABRT_RESET                                0x0

/* Field ABRT_SLVRD_INTX definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_POS                                 15
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_WIDTH                               1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_MASK                                (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_SET(x)                              (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_CLEAR                               (~I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVRD_INTX_RESET                               0x0

/* Field ABRT_SLV_ARBLOST definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_POS                                14
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_WIDTH                              1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_MASK                               (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_SET(x)                             (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_CLEAR                              (~I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLV_ARBLOST_RESET                              0x0

/* Field ABRT_SLVFLUSH_TXFIFO definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_POS                            13
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_WIDTH                          1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_MASK                           (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_SET(x)                         (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_CLEAR                          (~I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SLVFLUSH_TXFIFO_RESET                          0x0

/* Field ARB_LOST definitions */
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_POS                                        12
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_WIDTH                                      1
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_MASK                                       (0x1 << I2C_IC_TX_ABRT_SOURCE__ARB_LOST_POS)
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_SET(x)                                     (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ARB_LOST_POS)
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_CLEAR                                      (~I2C_IC_TX_ABRT_SOURCE__ARB_LOST_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ARB_LOST_RESET                                      0x0

/* Field ABRT_MASTER_DIS definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_POS                                 11
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_WIDTH                               1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_MASK                                (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_SET(x)                              (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_CLEAR                               (~I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_MASTER_DIS_RESET                               0x0

/* Field ABRT_10B_RD_NORSTRT definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_POS                             10
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_WIDTH                           1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_MASK                            (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_SET(x)                          (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_CLEAR                           (~I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10B_RD_NORSTRT_RESET                           0x0

/* Field ABRT_SBYTE_NORSTRT definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_POS                              9
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_WIDTH                            1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_MASK                             (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_SET(x)                           (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_CLEAR                            (~I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_NORSTRT_RESET                            0x0

/* Field ABRT_HS_NORSTRT definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_POS                                 8
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_WIDTH                               1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_MASK                                (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_SET(x)                              (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_CLEAR                               (~I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_NORSTRT_RESET                               0x0

/* Field ABRT_SBYTE_ACKDET definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_POS                               7
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_WIDTH                             1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_MASK                              (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_SET(x)                            (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_CLEAR                             (~I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_SBYTE_ACKDET_RESET                             0x0

/* Field ABRT_HS_ACKDET definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_POS                                  6
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_WIDTH                                1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_MASK                                 (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_SET(x)                               (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_CLEAR                                (~I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_HS_ACKDET_RESET                                0x0

/* Field ABRT_GCALL_READ definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_POS                                 5
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_WIDTH                               1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_MASK                                (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_SET(x)                              (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_CLEAR                               (~I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_READ_RESET                               0x0

/* Field ABRT_GCALL_NOACK definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_POS                                4
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_WIDTH                              1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_MASK                               (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_SET(x)                             (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_CLEAR                              (~I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_GCALL_NOACK_RESET                              0x0

/* Field ABRT_TXDATA_NOACK definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_POS                               3
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_WIDTH                             1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_MASK                              (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_SET(x)                            (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_CLEAR                             (~I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_TXDATA_NOACK_RESET                             0x0

/* Field ABRT_10ADDR2_NOACK definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_POS                              2
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_WIDTH                            1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_MASK                             (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_SET(x)                           (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_CLEAR                            (~I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR2_NOACK_RESET                            0x0

/* Field ABRT_10ADDR1_NOACK definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_POS                              1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_WIDTH                            1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_MASK                             (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_SET(x)                           (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_CLEAR                            (~I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_10ADDR1_NOACK_RESET                            0x0

/* Field ABRT_7B_ADDR_NOACK definitions */
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_POS                              0
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_WIDTH                            1
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_MASK                             (0x1 << I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_SET(x)                           (((x) & 0x1 ) << I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_POS)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_CLEAR                            (~I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_MASK)
#define I2C_IC_TX_ABRT_SOURCE__ABRT_7B_ADDR_NOACK_RESET                            0x0

/* Register IC_DMA_CR */
#define I2C_IC_DMA_CR_OFFSET                                                       0x88
#define I2C_IC_DMA_CR_SIZE                                                         32
#define I2C_IC_DMA_CR_RESET                                                        0x0

/* Fields for register IC_DMA_CR */

/* Field RSVD_IC_DMA_CR_2_31 definitions */
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_POS                                     2
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_WIDTH                                   30
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_MASK                                    (0x3fffffff << I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_POS)
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_SET(x)                                  (((x) & 0x3fffffff ) << I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_POS)
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_CLEAR                                   (~I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_MASK)
#define I2C_IC_DMA_CR__RSVD_IC_DMA_CR_2_31_RESET                                   0x0

/* Field TDMAE definitions */
#define I2C_IC_DMA_CR__TDMAE_POS                                                   1
#define I2C_IC_DMA_CR__TDMAE_WIDTH                                                 1
#define I2C_IC_DMA_CR__TDMAE_MASK                                                  (0x1 << I2C_IC_DMA_CR__TDMAE_POS)
#define I2C_IC_DMA_CR__TDMAE_SET(x)                                                (((x) & 0x1 ) << I2C_IC_DMA_CR__TDMAE_POS)
#define I2C_IC_DMA_CR__TDMAE_CLEAR                                                 (~I2C_IC_DMA_CR__TDMAE_MASK)
#define I2C_IC_DMA_CR__TDMAE_RESET                                                 0x0

/* Field RDMAE definitions */
#define I2C_IC_DMA_CR__RDMAE_POS                                                   0
#define I2C_IC_DMA_CR__RDMAE_WIDTH                                                 1
#define I2C_IC_DMA_CR__RDMAE_MASK                                                  (0x1 << I2C_IC_DMA_CR__RDMAE_POS)
#define I2C_IC_DMA_CR__RDMAE_SET(x)                                                (((x) & 0x1 ) << I2C_IC_DMA_CR__RDMAE_POS)
#define I2C_IC_DMA_CR__RDMAE_CLEAR                                                 (~I2C_IC_DMA_CR__RDMAE_MASK)
#define I2C_IC_DMA_CR__RDMAE_RESET                                                 0x0

/* Register IC_DMA_TDLR */
#define I2C_IC_DMA_TDLR_OFFSET                                                     0x8c
#define I2C_IC_DMA_TDLR_SIZE                                                       32
#define I2C_IC_DMA_TDLR_RESET                                                      0x0

/* Fields for register IC_DMA_TDLR */

/* Field RSVD_DMA_TDLR definitions */
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_POS                                         6
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_WIDTH                                       26
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_MASK                                        (0x3ffffff << I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_POS)
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_SET(x)                                      (((x) & 0x3ffffff ) << I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_POS)
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_CLEAR                                       (~I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_MASK)
#define I2C_IC_DMA_TDLR__RSVD_DMA_TDLR_RESET                                       0x0

/* Field DMATDL definitions */
#define I2C_IC_DMA_TDLR__DMATDL_POS                                                0
#define I2C_IC_DMA_TDLR__DMATDL_WIDTH                                              6
#define I2C_IC_DMA_TDLR__DMATDL_MASK                                               (0x3f << I2C_IC_DMA_TDLR__DMATDL_POS)
#define I2C_IC_DMA_TDLR__DMATDL_SET(x)                                             (((x) & 0x3f ) << I2C_IC_DMA_TDLR__DMATDL_POS)
#define I2C_IC_DMA_TDLR__DMATDL_CLEAR                                              (~I2C_IC_DMA_TDLR__DMATDL_MASK)
#define I2C_IC_DMA_TDLR__DMATDL_RESET                                              0x0

/* Register IC_DMA_RDLR */
#define I2C_IC_DMA_RDLR_OFFSET                                                     0x90
#define I2C_IC_DMA_RDLR_SIZE                                                       32
#define I2C_IC_DMA_RDLR_RESET                                                      0x0

/* Fields for register IC_DMA_RDLR */

/* Field RSVD_DMA_RDLR definitions */
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_POS                                         6
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_WIDTH                                       26
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_MASK                                        (0x3ffffff << I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_POS)
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_SET(x)                                      (((x) & 0x3ffffff ) << I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_POS)
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_CLEAR                                       (~I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_MASK)
#define I2C_IC_DMA_RDLR__RSVD_DMA_RDLR_RESET                                       0x0

/* Field DMARDL definitions */
#define I2C_IC_DMA_RDLR__DMARDL_POS                                                0
#define I2C_IC_DMA_RDLR__DMARDL_WIDTH                                              6
#define I2C_IC_DMA_RDLR__DMARDL_MASK                                               (0x3f << I2C_IC_DMA_RDLR__DMARDL_POS)
#define I2C_IC_DMA_RDLR__DMARDL_SET(x)                                             (((x) & 0x3f ) << I2C_IC_DMA_RDLR__DMARDL_POS)
#define I2C_IC_DMA_RDLR__DMARDL_CLEAR                                              (~I2C_IC_DMA_RDLR__DMARDL_MASK)
#define I2C_IC_DMA_RDLR__DMARDL_RESET                                              0x0

/* Register IC_SDA_SETUP */
#define I2C_IC_SDA_SETUP_OFFSET                                                    0x94
#define I2C_IC_SDA_SETUP_SIZE                                                      32
#define I2C_IC_SDA_SETUP_RESET                                                     0x64

/* Fields for register IC_SDA_SETUP */

/* Field RSVD_IC_SDA_SETUP definitions */
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_POS                                    8
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_WIDTH                                  24
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_MASK                                   (0xffffff << I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_POS)
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_SET(x)                                 (((x) & 0xffffff ) << I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_POS)
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_CLEAR                                  (~I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_MASK)
#define I2C_IC_SDA_SETUP__RSVD_IC_SDA_SETUP_RESET                                  0x0

/* Field SDA_SETUP definitions */
#define I2C_IC_SDA_SETUP__SDA_SETUP_POS                                            0
#define I2C_IC_SDA_SETUP__SDA_SETUP_WIDTH                                          8
#define I2C_IC_SDA_SETUP__SDA_SETUP_MASK                                           (0xff << I2C_IC_SDA_SETUP__SDA_SETUP_POS)
#define I2C_IC_SDA_SETUP__SDA_SETUP_SET(x)                                         (((x) & 0xff ) << I2C_IC_SDA_SETUP__SDA_SETUP_POS)
#define I2C_IC_SDA_SETUP__SDA_SETUP_CLEAR                                          (~I2C_IC_SDA_SETUP__SDA_SETUP_MASK)
#define I2C_IC_SDA_SETUP__SDA_SETUP_RESET                                          0x64

/* Register IC_ACK_GENERAL_CALL */
#define I2C_IC_ACK_GENERAL_CALL_OFFSET                                             0x98
#define I2C_IC_ACK_GENERAL_CALL_SIZE                                               32
#define I2C_IC_ACK_GENERAL_CALL_RESET                                              0x1

/* Fields for register IC_ACK_GENERAL_CALL */

/* Field RSVD_IC_ACK_GEN_1_31 definitions */
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_POS                          1
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_WIDTH                        31
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_MASK                         (0x7fffffff << I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_POS)
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_SET(x)                       (((x) & 0x7fffffff ) << I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_POS)
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_CLEAR                        (~I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_MASK)
#define I2C_IC_ACK_GENERAL_CALL__RSVD_IC_ACK_GEN_1_31_RESET                        0x0

/* Field ACK_GEN_CALL definitions */
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_POS                                  0
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_WIDTH                                1
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_MASK                                 (0x1 << I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_POS)
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_SET(x)                               (((x) & 0x1 ) << I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_POS)
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_CLEAR                                (~I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_MASK)
#define I2C_IC_ACK_GENERAL_CALL__ACK_GEN_CALL_RESET                                0x1

/* Register IC_ENABLE_STATUS */
#define I2C_IC_ENABLE_STATUS_OFFSET                                                0x9c
#define I2C_IC_ENABLE_STATUS_SIZE                                                  32
#define I2C_IC_ENABLE_STATUS_RESET                                                 0x0

/* Fields for register IC_ENABLE_STATUS */

/* Field RSVD_IC_ENABLE_STATUS definitions */
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_POS                            3
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_WIDTH                          29
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_MASK                           (0x1fffffff << I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_POS)
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_SET(x)                         (((x) & 0x1fffffff ) << I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_POS)
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_CLEAR                          (~I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_MASK)
#define I2C_IC_ENABLE_STATUS__RSVD_IC_ENABLE_STATUS_RESET                          0x0

/* Field SLV_RX_DATA_LOST definitions */
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_POS                                 2
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_WIDTH                               1
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_MASK                                (0x1 << I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_POS)
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_SET(x)                              (((x) & 0x1 ) << I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_POS)
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_CLEAR                               (~I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_MASK)
#define I2C_IC_ENABLE_STATUS__SLV_RX_DATA_LOST_RESET                               0x0

/* Field SLV_DISABLED_WHILE_BUSY definitions */
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_POS                          1
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_WIDTH                        1
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_MASK                         (0x1 << I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_POS)
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_SET(x)                       (((x) & 0x1 ) << I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_POS)
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_CLEAR                        (~I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_MASK)
#define I2C_IC_ENABLE_STATUS__SLV_DISABLED_WHILE_BUSY_RESET                        0x0

/* Field IC_EN definitions */
#define I2C_IC_ENABLE_STATUS__IC_EN_POS                                            0
#define I2C_IC_ENABLE_STATUS__IC_EN_WIDTH                                          1
#define I2C_IC_ENABLE_STATUS__IC_EN_MASK                                           (0x1 << I2C_IC_ENABLE_STATUS__IC_EN_POS)
#define I2C_IC_ENABLE_STATUS__IC_EN_SET(x)                                         (((x) & 0x1 ) << I2C_IC_ENABLE_STATUS__IC_EN_POS)
#define I2C_IC_ENABLE_STATUS__IC_EN_CLEAR                                          (~I2C_IC_ENABLE_STATUS__IC_EN_MASK)
#define I2C_IC_ENABLE_STATUS__IC_EN_RESET                                          0x0

/* Register IC_FS_SPKLEN */
#define I2C_IC_FS_SPKLEN_OFFSET                                                    0xa0
#define I2C_IC_FS_SPKLEN_SIZE                                                      32
#define I2C_IC_FS_SPKLEN_RESET                                                     0x1

/* Fields for register IC_FS_SPKLEN */

/* Field RSVD_IC_FS_SPKLEN definitions */
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_POS                                    8
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_WIDTH                                  24
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_MASK                                   (0xffffff << I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_POS)
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_SET(x)                                 (((x) & 0xffffff ) << I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_POS)
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_CLEAR                                  (~I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_MASK)
#define I2C_IC_FS_SPKLEN__RSVD_IC_FS_SPKLEN_RESET                                  0x0

/* Field IC_FS_SPKLEN definitions */
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_POS                                         0
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_WIDTH                                       8
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_MASK                                        (0xff << I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_POS)
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_SET(x)                                      (((x) & 0xff ) << I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_POS)
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_CLEAR                                       (~I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_MASK)
#define I2C_IC_FS_SPKLEN__IC_FS_SPKLEN_RESET                                       0x1

/* Register IC_CLR_RESTART_DET */
#define I2C_IC_CLR_RESTART_DET_OFFSET                                              0xa8
#define I2C_IC_CLR_RESTART_DET_SIZE                                                32
#define I2C_IC_CLR_RESTART_DET_RESET                                               0x0

/* Fields for register IC_CLR_RESTART_DET */

/* Field RSVD_IC_CLR_RESTART_DET definitions */
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_POS                        1
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_WIDTH                      31
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_MASK                       (0x7fffffff << I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_POS)
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_SET(x)                     (((x) & 0x7fffffff ) << I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_POS)
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_CLEAR                      (~I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_MASK)
#define I2C_IC_CLR_RESTART_DET__RSVD_IC_CLR_RESTART_DET_RESET                      0x0

/* Field CLR_RESTART_DET definitions */
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_POS                                0
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_WIDTH                              1
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_MASK                               (0x1 << I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_POS)
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_SET(x)                             (((x) & 0x1 ) << I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_POS)
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_CLEAR                              (~I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_MASK)
#define I2C_IC_CLR_RESTART_DET__CLR_RESTART_DET_RESET                              0x0

/* Register IC_SCL_STUCK_AT_LOW_TIMEOUT */
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT_OFFSET                                     0xac
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT_SIZE                                       32
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT_RESET                                      0xffffffff

/* Fields for register IC_SCL_STUCK_AT_LOW_TIMEOUT */

/* Field IC_SCL_STUCK_LOW_TIMEOUT definitions */
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_POS              0
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_WIDTH            32
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_MASK             (0xffffffff << I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_POS)
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_SET(x)           (((x) & 0xffffffff ) << I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_POS)
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_CLEAR            (~I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_MASK)
#define I2C_IC_SCL_STUCK_AT_LOW_TIMEOUT__IC_SCL_STUCK_LOW_TIMEOUT_RESET            0xffffffff

/* Register IC_SDA_STUCK_AT_LOW_TIMEOUT */
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT_OFFSET                                     0xb0
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT_SIZE                                       32
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT_RESET                                      0xffffffff

/* Fields for register IC_SDA_STUCK_AT_LOW_TIMEOUT */

/* Field IC_SDA_STUCK_LOW_TIMEOUT definitions */
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_POS              0
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_WIDTH            32
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_MASK             (0xffffffff << I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_POS)
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_SET(x)           (((x) & 0xffffffff ) << I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_POS)
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_CLEAR            (~I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_MASK)
#define I2C_IC_SDA_STUCK_AT_LOW_TIMEOUT__IC_SDA_STUCK_LOW_TIMEOUT_RESET            0xffffffff

/* Register IC_CLR_SCL_STUCK_DET */
#define I2C_IC_CLR_SCL_STUCK_DET_OFFSET                                            0xb4
#define I2C_IC_CLR_SCL_STUCK_DET_SIZE                                              32
#define I2C_IC_CLR_SCL_STUCK_DET_RESET                                             0x0

/* Fields for register IC_CLR_SCL_STUCK_DET */

/* Field RSVD_CLR_SCL_STUCK_DET definitions */
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_POS                       1
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_WIDTH                     31
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_MASK                      (0x7fffffff << I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_POS)
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_SET(x)                    (((x) & 0x7fffffff ) << I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_POS)
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_CLEAR                     (~I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_MASK)
#define I2C_IC_CLR_SCL_STUCK_DET__RSVD_CLR_SCL_STUCK_DET_RESET                     0x0

/* Field CLR_SCL_STUCK_DET definitions */
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_POS                            0
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_WIDTH                          1
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_MASK                           (0x1 << I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_POS)
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_SET(x)                         (((x) & 0x1 ) << I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_POS)
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_CLEAR                          (~I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_MASK)
#define I2C_IC_CLR_SCL_STUCK_DET__CLR_SCL_STUCK_DET_RESET                          0x0

/* Register REG_TIMEOUT_RST */
#define I2C_REG_TIMEOUT_RST_OFFSET                                                 0xf0
#define I2C_REG_TIMEOUT_RST_SIZE                                                   32
#define I2C_REG_TIMEOUT_RST_RESET                                                  0x8

/* Fields for register REG_TIMEOUT_RST */

/* Field RSVD_REG_TIMEOUT_RST definitions */
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS                               8
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_WIDTH                             24
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK                              (0xffffff << I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_SET(x)                            (((x) & 0xffffff ) << I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_CLEAR                             (~I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK)
#define I2C_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_RESET                             0x0

/* Field REG_TIMEOUT_RST_rw definitions */
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_POS                                 0
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_WIDTH                               8
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_MASK                                (0xff << I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_POS)
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_SET(x)                              (((x) & 0xff ) << I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_POS)
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_CLEAR                               (~I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_MASK)
#define I2C_REG_TIMEOUT_RST__REG_TIMEOUT_RST_rw_RESET                               0x8

/* Register IC_COMP_PARAM_1 */
#define I2C_IC_COMP_PARAM_1_OFFSET                                                   0xf4
#define I2C_IC_COMP_PARAM_1_SIZE                                                     32
#define I2C_IC_COMP_PARAM_1_RESET                                                    0x3f3fea

/* Fields for register IC_COMP_PARAM_1 */

/* Field RSVD_IC_COMP_PARAM_1 definitions */
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_POS                                24
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_WIDTH                              8
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_MASK                               (0xff << I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_POS)
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_SET(x)                             (((x) & 0xff ) << I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_POS)
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_CLEAR                              (~I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_MASK)
#define I2C_IC_COMP_PARAM_1__RSVD_IC_COMP_PARAM_1_RESET                              0x0

/* Field TX_BUFFER_DEPTH definitions */
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_POS                                     16
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_WIDTH                                   8
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_MASK                                    (0xff << I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_POS)
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_SET(x)                                  (((x) & 0xff ) << I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_POS)
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_CLEAR                                   (~I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_MASK)
#define I2C_IC_COMP_PARAM_1__TX_BUFFER_DEPTH_RESET                                   0x3f

/* Field RX_BUFFER_DEPTH definitions */
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_POS                                     8
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_WIDTH                                   8
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_MASK                                    (0xff << I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_POS)
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_SET(x)                                  (((x) & 0xff ) << I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_POS)
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_CLEAR                                   (~I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_MASK)
#define I2C_IC_COMP_PARAM_1__RX_BUFFER_DEPTH_RESET                                   0x3f

/* Field ADD_ENCODED_PARAMS definitions */
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_POS                                  7
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_WIDTH                                1
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_MASK                                 (0x1 << I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_POS)
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_SET(x)                               (((x) & 0x1 ) << I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_POS)
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_CLEAR                                (~I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_MASK)
#define I2C_IC_COMP_PARAM_1__ADD_ENCODED_PARAMS_RESET                                0x1

/* Field HAS_DMA definitions */
#define I2C_IC_COMP_PARAM_1__HAS_DMA_POS                                             6
#define I2C_IC_COMP_PARAM_1__HAS_DMA_WIDTH                                           1
#define I2C_IC_COMP_PARAM_1__HAS_DMA_MASK                                            (0x1 << I2C_IC_COMP_PARAM_1__HAS_DMA_POS)
#define I2C_IC_COMP_PARAM_1__HAS_DMA_SET(x)                                          (((x) & 0x1 ) << I2C_IC_COMP_PARAM_1__HAS_DMA_POS)
#define I2C_IC_COMP_PARAM_1__HAS_DMA_CLEAR                                           (~I2C_IC_COMP_PARAM_1__HAS_DMA_MASK)
#define I2C_IC_COMP_PARAM_1__HAS_DMA_RESET                                           0x1
/* Field INTR_IO definitions */           
#define I2C_IC_COMP_PARAM_1__INTR_IO_POS                                             5
#define I2C_IC_COMP_PARAM_1__INTR_IO_WIDTH                                           1
#define I2C_IC_COMP_PARAM_1__INTR_IO_MASK                                            (0x1 << I2C_IC_COMP_PARAM_1__INTR_IO_POS)
#define I2C_IC_COMP_PARAM_1__INTR_IO_SET(x)                                          (((x) & 0x1 ) << I2C_IC_COMP_PARAM_1__INTR_IO_POS)
#define I2C_IC_COMP_PARAM_1__INTR_IO_CLEAR                                           (~I2C_IC_COMP_PARAM_1__INTR_IO_MASK)
#define I2C_IC_COMP_PARAM_1__INTR_IO_RESET                                           0x1
/* Field HC_COUNT_VALUES definitions */           
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_POS                                     4
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_WIDTH                                   1
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_MASK                                    (0x1 << I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_POS)
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_SET(x)                                  (((x) & 0x1 ) << I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_POS)
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_CLEAR                                   (~I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_MASK)
#define I2C_IC_COMP_PARAM_1__HC_COUNT_VALUES_RESET                                   0x0
/* Field MAX_SPEED_MODE definitions */
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_POS                                      2
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_WIDTH                                    2
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_MASK                                     (0x3 << I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_POS)
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_SET(x)                                   (((x) & 0x3 ) << I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_POS)
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_CLEAR                                    (~I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_MASK)
#define I2C_IC_COMP_PARAM_1__MAX_SPEED_MODE_RESET                                    0x2
/* Field APB_DATA_WIDTH definitions */
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_POS                                      0
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_WIDTH                                    2
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_MASK                                     (0x3 << I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_POS)
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_SET(x)                                   (((x) & 0x3 ) << I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_POS)
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_CLEAR                                    (~I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_MASK)
#define I2C_IC_COMP_PARAM_1__APB_DATA_WIDTH_RESET                                    0x2
/* Register IC_COMP_VERSION */
#define I2C_IC_COMP_VERSION_OFFSET                                                   0xf8
#define I2C_IC_COMP_VERSION_SIZE                                                     32
#define I2C_IC_COMP_VERSION_RESET                                                    0x3230332a
/* Fields for register IC_COMP_VERSION */

/* Field IC_COMP_VERSION definitions */
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_POS                                     0
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_WIDTH                                   32
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_MASK                                    (0xffffffff << I2C_IC_COMP_VERSION__IC_COMP_VERSION_POS)
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_SET(x)                                  (((x) & 0xffffffff ) << I2C_IC_COMP_VERSION__IC_COMP_VERSION_POS)
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_CLEAR                                   (~I2C_IC_COMP_VERSION__IC_COMP_VERSION_MASK)
#define I2C_IC_COMP_VERSION__IC_COMP_VERSION_RESET                                   0x3230332a

/* Register IC_COMP_TYPE */
#define I2C_IC_COMP_TYPE_OFFSET                                                      0xfc
#define I2C_IC_COMP_TYPE_SIZE                                                        32
#define I2C_IC_COMP_TYPE_RESET                                                       0x44570140

/* Fields for register IC_COMP_TYPE */

/* Field IC_COMP_TYPE definitions */
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_POS                                            0
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_WIDTH                                          32
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_MASK                                           (0xffffffff << I2C_IC_COMP_TYPE__IC_COMP_TYPE_POS)
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_SET(x)                                         (((x) & 0xffffffff ) << I2C_IC_COMP_TYPE__IC_COMP_TYPE_POS)
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_CLEAR                                          (~I2C_IC_COMP_TYPE__IC_COMP_TYPE_MASK)
#define I2C_IC_COMP_TYPE__IC_COMP_TYPE_RESET                                          0x44570140

/** \} group_i2c_register_definition */

#endif /* _I2C_REGISTERS_H_ */
