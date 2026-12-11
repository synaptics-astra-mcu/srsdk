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

#ifndef _I3C_REGISTERS_H_
#define _I3C_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include "stdint.h"
#include "syna_device.h"

/**
* \addtogroup group_i3c_driver_register
* \{
* Driver for the I3C peripheral
*
* The I3C driver contains the register definition and their structures
*
*/

/*******************************************************************************
*                               Register Definition
*******************************************************************************/
/**
 * \addtogroup group_i3c_register_definition
 * \{
 * \brief Register Definition for I3C driver
 */

/**
 * \brief Structure defining I3C driver registers.
 */
typedef struct {
    __IOM uint32_t DEVICE_CTRL;                    /* 0x000 */
    __IOM uint32_t DEVICE_ADDR;                    /* 0x004 */
    __IM  uint32_t HW_CAPABILITY;                  /* 0x008 */
    __IOM uint32_t COMMAND_QUEUE_PORT;             /* 0x00C */
    __IM  uint32_t RESPONSE_QUEUE_PORT;            /* 0x010 */
    __IOM uint32_t XFER_DATA_PORT;                 /* 0x014 */
    __IM  uint32_t IBI_QUEUE_PORT;                 /* 0x018 */
    __IOM uint32_t QUEUE_THLD_CTRL;                /* 0x01C */
    __IOM uint32_t DATA_BUFFER_THLD_CTRL;          /* 0x020 */
    __IOM uint32_t IBI_QUEUE_CTRL;                 /* 0x024 */
    uint32_t RESERVED_0x028_0x033[3];              /* 0x028 – 0x033 */
    __IOM uint32_t RESET_CTRL;                     /* 0x034 */
    __IOM uint32_t SLV_EVENT_STATUS;               /* 0x038 */
    __IOM uint32_t INTR_STATUS;                    /* 0x03C */
    __IOM uint32_t INTR_STATUS_EN;                 /* 0x040 */
    __IOM uint32_t INTR_SIGNAL_EN;                 /* 0x044 */
    __IOM uint32_t INTR_FORCE;                     /* 0x048 */
    __IM  uint32_t QUEUE_STATUS_LEVEL;             /* 0x04C */
    __IM  uint32_t DATA_BUFFER_STATUS_LEVEL;       /* 0x050 */
    __IM  uint32_t PRESENT_STATE;                  /* 0x054 */
    __IM  uint32_t CCC_DEVICE_STATUS;              /* 0x058 */
    __IOM uint32_t DEVICE_ADDR_TABLE_POINTER;      /* 0x05C */
    __IOM uint32_t DEV_CHAR_TABLE_POINTER;         /* 0x060 */
    uint32_t RESERVED_0x064_0x06B[2];              /* 0x064 – 0x06B */
    __IOM uint32_t VENDOR_SPECIFIC_REG_POINTER;    /* 0x06C */
    __IOM uint32_t SLV_MIPI_ID_VALUE;              /* 0x070 */
    __IOM uint32_t SLV_PID_VALUE;                  /* 0x074 */
    __IOM uint32_t SLV_CHAR_CTRL;                  /* 0x078 */
    __IOM uint32_t SLV_MAX_LEN;                    /* 0x07C */
    __IOM uint32_t MAX_READ_TURNAROUND;            /* 0x080 */
    __IOM uint32_t MAX_DATA_SPEED;                 /* 0x084 */
    uint32_t RESERVED_0x088_0x08B;                 /* 0x088 – 0x08B */
    __IOM uint32_t SLV_INTR_REQ;                   /* 0x08C */
    uint32_t RESERVED_0x090_0x093;                 /* 0x090 – 0x093 */
    __IOM uint32_t SLV_SIR_DATA;                   /* 0x094 */
    __IM  uint32_t SLV_IBI_RESP;                   /* 0x098 */
    uint32_t RESERVED_0x09C_0x0AF[5];              /* 0x09C – 0x0AF */
    __IOM uint32_t DEVICE_CTRL_EXTENDED;           /* 0x0B0 */
    __IOM uint32_t SCL_I3C_OD_TIMING;              /* 0x0B4 */
    __IOM uint32_t SCL_I3C_PP_TIMING;              /* 0x0B8 */
    __IOM uint32_t SCL_I2C_FM_TIMING;              /* 0x0BC */
    __IOM uint32_t SCL_I2C_FMP_TIMING;             /* 0x0C0 */
    uint32_t RESERVED_0x0C4_0x0C7;                 /* 0x0C4 – 0x0C7 */
    __IOM uint32_t SCL_EXT_LCNT_TIMING;            /* 0x0C8 */
    __IOM uint32_t SCL_EXT_TERMN_LCNT_TIMING;      /* 0x0CC */
    __IOM uint32_t SDA_HOLD_SWITCH_DLY_TIMING;     /* 0x0D0 */
    __IOM uint32_t BUS_FREE_AVAIL_TIMING;          /* 0x0D4 */
    __IOM uint32_t BUS_IDLE_TIMING;                /* 0x0D8 */
    uint32_t RESERVED_0x0DC_0x0DF;                 /* 0x0DC – 0x0DF */
    __IM  uint32_t I3C_VER_ID;                     /* 0x0E0 */
    __IM  uint32_t I3C_VER_TYPE;                   /* 0x0E4 */
    __IM  uint32_t QUEUE_SIZE_CAPABILITY;          /* 0x0E8 */
    uint32_t RESERVED_0x0EC_0x1FF[69];             /* 0x0EC – 0x1FF */
    __IM  uint32_t DEV_CHAR_TABLE1_LOC1;           /* 0x200 */
    __IM  uint32_t SEC_DEV_CHAR_TABLE1;            /* 0x200 (alias) */
    __IM  uint32_t DEV_CHAR_TABLE1_LOC2;           /* 0x204 */
    __IM  uint32_t DEV_CHAR_TABLE1_LOC3;           /* 0x208 */
    __IM  uint32_t DEV_CHAR_TABLE1_LOC4;           /* 0x20C */
    uint32_t RESERVED_0x210_0x23F[12];             /* 0x210 – 0x23F */
    __IM  uint32_t DEV_ADDR_TABLE1_LOC1;           /* 0x240 */
} I3C_REG_Type;
/** \} group_i3c_register_definition */
/************************************************************************
                            I3C Register
*************************************************************************/

/**
 * \addtogroup group_i3c_register_access
 * \{
 * \brief Register Access for I3C driver
 */

/* Access macros for I3C group registers */
#define I3C_DEVICE_CTRL(base)               (((I3C_REG_Type *)(base))->DEVICE_CTRL)
#define I3C_DEVICE_ADDR(base)               (((I3C_REG_Type *)(base))->DEVICE_ADDR)
#define I3C_HW_CAPABILITY(base)             (((I3C_REG_Type *)(base))->HW_CAPABILITY)
#define I3C_COMMAND_QUEUE_PORT(base)        (((I3C_REG_Type *)(base))->COMMAND_QUEUE_PORT)
#define I3C_RESPONSE_QUEUE_PORT(base)       (((I3C_REG_Type *)(base))->RESPONSE_QUEUE_PORT)
#define I3C_XFER_DATA_PORT(base)            (((I3C_REG_Type *)(base))->XFER_DATA_PORT)
#define I3C_IBI_QUEUE_PORT(base)            (((I3C_REG_Type *)(base))->IBI_QUEUE_PORT)
#define I3C_QUEUE_THLD_CTRL(base)           (((I3C_REG_Type *)(base))->QUEUE_THLD_CTRL)
#define I3C_DATA_BUFFER_THLD_CTRL(base)     (((I3C_REG_Type *)(base))->DATA_BUFFER_THLD_CTRL)
#define I3C_IBI_QUEUE_CTRL(base)            (((I3C_REG_Type *)(base))->IBI_QUEUE_CTRL)
#define I3C_RESET_CTRL(base)                (((I3C_REG_Type *)(base))->RESET_CTRL)
#define I3C_SLV_EVENT_STATUS(base)          (((I3C_REG_Type *)(base))->SLV_EVENT_STATUS)
#define I3C_INTR_STATUS(base)               (((I3C_REG_Type *)(base))->INTR_STATUS)
#define I3C_INTR_STATUS_EN(base)            (((I3C_REG_Type *)(base))->INTR_STATUS_EN)
#define I3C_INTR_SIGNAL_EN(base)            (((I3C_REG_Type *)(base))->INTR_SIGNAL_EN)
#define I3C_INTR_FORCE(base)                (((I3C_REG_Type *)(base))->INTR_FORCE)
#define I3C_QUEUE_STATUS_LEVEL(base)        (((I3C_REG_Type *)(base))->QUEUE_STATUS_LEVEL)
#define I3C_DATA_BUFFER_STATUS_LEVEL(base)  (((I3C_REG_Type *)(base))->DATA_BUFFER_STATUS_LEVEL)
#define I3C_PRESENT_STATE(base)             (((I3C_REG_Type *)(base))->PRESENT_STATE)
#define I3C_CCC_DEVICE_STATUS(base)         (((I3C_REG_Type *)(base))->CCC_DEVICE_STATUS)
#define I3C_DEVICE_ADDR_TABLE_POINTER(base)    \
                                            (((I3C_REG_Type *)(base))->DEVICE_ADDR_TABLE_POINTER)
#define I3C_DEV_CHAR_TABLE_POINTER(base)    (((I3C_REG_Type *)(base))->DEV_CHAR_TABLE_POINTER)
#define I3C_VENDOR_SPECIFIC_REG_POINTER(base)   \
                                            (((I3C_REG_Type *)(base))->VENDOR_SPECIFIC_REG_POINTER)
#define I3C_SLV_MIPI_ID_VALUE(base)         (((I3C_REG_Type *)(base))->SLV_MIPI_ID_VALUE)
#define I3C_SLV_PID_VALUE(base)             (((I3C_REG_Type *)(base))->SLV_PID_VALUE)
#define I3C_SLV_CHAR_CTRL(base)             (((I3C_REG_Type *)(base))->SLV_CHAR_CTRL)
#define I3C_SLV_MAX_LEN(base)               (((I3C_REG_Type *)(base))->SLV_MAX_LEN)
#define I3C_MAX_READ_TURNAROUND(base)       (((I3C_REG_Type *)(base))->MAX_READ_TURNAROUND)
#define I3C_MAX_DATA_SPEED(base)            (((I3C_REG_Type *)(base))->MAX_DATA_SPEED)
#define I3C_SLV_INTR_REQ(base)              (((I3C_REG_Type *)(base))->SLV_INTR_REQ)
#define I3C_SLV_SIR_DATA(base)              (((I3C_REG_Type *)(base))->SLV_SIR_DATA)
#define I3C_SLV_IBI_RESP(base)              (((I3C_REG_Type *)(base))->SLV_IBI_RESP)
#define I3C_DEVICE_CTRL_EXTENDED(base)      (((I3C_REG_Type *)(base))->DEVICE_CTRL_EXTENDED)
#define I3C_SCL_I3C_OD_TIMING(base)         (((I3C_REG_Type *)(base))->SCL_I3C_OD_TIMING)
#define I3C_SCL_I3C_PP_TIMING(base)         (((I3C_REG_Type *)(base))->SCL_I3C_PP_TIMING)
#define I3C_SCL_I2C_FM_TIMING(base)         (((I3C_REG_Type *)(base))->SCL_I2C_FM_TIMING)
#define I3C_SCL_I2C_FMP_TIMING(base)        (((I3C_REG_Type *)(base))->SCL_I2C_FMP_TIMING)
#define I3C_SCL_EXT_LCNT_TIMING(base)       (((I3C_REG_Type *)(base))->SCL_EXT_LCNT_TIMING)
#define I3C_SCL_EXT_TERMN_LCNT_TIMING(base)    \
                                            (((I3C_REG_Type *)(base))->SCL_EXT_TERMN_LCNT_TIMING)
#define I3C_SDA_HOLD_SWITCH_DLY_TIMING(base)   \
                                            (((I3C_REG_Type *)(base))->SDA_HOLD_SWITCH_DLY_TIMING)
#define I3C_BUS_FREE_AVAIL_TIMING(base)     (((I3C_REG_Type *)(base))->BUS_FREE_AVAIL_TIMING)
#define I3C_BUS_IDLE_TIMING(base)           (((I3C_REG_Type *)(base))->BUS_IDLE_TIMING)
#define I3C_VER_ID(base)                    (((I3C_REG_Type *)(base))->I3C_VER_ID)
#define I3C_VER_TYPE(base)                  (((I3C_REG_Type *)(base))->I3C_VER_TYPE)
#define I3C_QUEUE_SIZE_CAPABILITY(base)     (((I3C_REG_Type *)(base))->QUEUE_SIZE_CAPABILITY)
#define I3C_DEV_CHAR_TABLE1_LOC1(base)      (((I3C_REG_Type *)(base))->DEV_CHAR_TABLE1_LOC1)
#define I3C_SEC_DEV_CHAR_TABLE1(base)       (((I3C_REG_Type *)(base))->SEC_DEV_CHAR_TABLE1)
#define I3C_DEV_CHAR_TABLE1_LOC2(base)      (((I3C_REG_Type *)(base))->DEV_CHAR_TABLE1_LOC2)
#define I3C_DEV_CHAR_TABLE1_LOC3(base)      (((I3C_REG_Type *)(base))->DEV_CHAR_TABLE1_LOC3)
#define I3C_DEV_CHAR_TABLE1_LOC4(base)      (((I3C_REG_Type *)(base))->DEV_CHAR_TABLE1_LOC4)
#define I3C_DEV_ADDR_TABLE1_LOC1(base)      (((I3C_REG_Type *)(base))->DEV_ADDR_TABLE1_LOC1)
/** \} group_i3c_register_access */


/* Register DEVICE_CTRL */
#define DEVICE_CTRL_OFFSET                        0x0
#define DEVICE_CTRL_SIZE                          32
#define DEVICE_CTRL_RESET                         0x0

/* Fields for register DEVICE_CTRL */

/* Field ENABLE definitions */
#define DEVICE_CTRL__ENABLE_POS                   31
#define DEVICE_CTRL__ENABLE_WIDTH                 1
#define DEVICE_CTRL__ENABLE_MASK                  (0x1 << DEVICE_CTRL__ENABLE_POS)
#define DEVICE_CTRL__ENABLE_SET(x)                (((x) & 0x1) << DEVICE_CTRL__ENABLE_POS)
#define DEVICE_CTRL__ENABLE_CLEAR                 (~DEVICE_CTRL__ENABLE_MASK)
#define DEVICE_CTRL__ENABLE_RESET                 0x0

/* Field RESUME definitions */
#define DEVICE_CTRL__RESUME_POS                   30
#define DEVICE_CTRL__RESUME_WIDTH                 1
#define DEVICE_CTRL__RESUME_MASK                  (0x1 << DEVICE_CTRL__RESUME_POS)
#define DEVICE_CTRL__RESUME_SET(x)                (((x) & 0x1) << DEVICE_CTRL__RESUME_POS)
#define DEVICE_CTRL__RESUME_CLEAR                 (~DEVICE_CTRL__RESUME_MASK)
#define DEVICE_CTRL__RESUME_RESET                 0x0

/* Field ABORT definitions */
#define DEVICE_CTRL__ABORT_POS                    29
#define DEVICE_CTRL__ABORT_WIDTH                  1
#define DEVICE_CTRL__ABORT_MASK                   (0x1 << DEVICE_CTRL__ABORT_POS)
#define DEVICE_CTRL__ABORT_SET(x)                 (((x) & 0x1) << DEVICE_CTRL__ABORT_POS)
#define DEVICE_CTRL__ABORT_CLEAR                  (~DEVICE_CTRL__ABORT_MASK)
#define DEVICE_CTRL__ABORT_RESET                  0x0

/* Field DMA_ENABLE definitions */
#define DEVICE_CTRL__DMA_ENABLE_POS               28
#define DEVICE_CTRL__DMA_ENABLE_WIDTH             1
#define DEVICE_CTRL__DMA_ENABLE_MASK              (0x1 << DEVICE_CTRL__DMA_ENABLE_POS)
#define DEVICE_CTRL__DMA_ENABLE_SET(x)            (((x) & 0x1) << DEVICE_CTRL__DMA_ENABLE_POS)
#define DEVICE_CTRL__DMA_ENABLE_CLEAR             (~DEVICE_CTRL__DMA_ENABLE_MASK)
#define DEVICE_CTRL__DMA_ENABLE_RESET             0x0

/* Field ADAPTIVE_I2C_I3C definitions */
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS         27
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_WIDTH       1
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_MASK        (0x1 << DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS)
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_SET(x)      (((x) & 0x1) <<   \
                                                    DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS)
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_CLEAR       (~DEVICE_CTRL__ADAPTIVE_I2C_I3C_MASK)
#define DEVICE_CTRL__ADAPTIVE_I2C_I3C_RESET       0x0

/* Field  definitions */
#define DEVICE_CTRL__RSVD26_POS                   26
#define DEVICE_CTRL__RSVD26_WIDTH                 1
#define DEVICE_CTRL__RSVD26_MASK                  (0x1 << DEVICE_CTRL__RSVD26_POS)
#define DEVICE_CTRL__RSVD26_SET(x)                (((x) & 0x1) << DEVICE_CTRL__RSVD26_POS)
#define DEVICE_CTRL__RSVD26_CLEAR                 (~DEVICE_CTRL__RSVD26_MASK)
#define DEVICE_CTRL__RSVD26_RESET                 0x0

/* Field IDLE_CNT_MULTPLIER definitions */
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS       24
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_WIDTH     2
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_MASK      (0x3 << DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS)
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_SET(x)    (((x) & 0x3) <<   \
                                                    DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS)
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_CLEAR     (~DEVICE_CTRL__IDLE_CNT_MULTPLIER_MASK)
#define DEVICE_CTRL__IDLE_CNT_MULTPLIER_RESET     0x0

/* Field  definitions */
#define DEVICE_CTRL__RSVD9_POS                    9
#define DEVICE_CTRL__RSVD9_WIDTH                  15
#define DEVICE_CTRL__RSVD9_MASK                   (0x7fff << DEVICE_CTRL__RSVD9_POS)
#define DEVICE_CTRL__RSVD9_SET(x)                 (((x) & 0x7fff) << DEVICE_CTRL__RSVD9_POS)
#define DEVICE_CTRL__RSVD9_CLEAR                  (~DEVICE_CTRL__RSVD9_MASK)
#define DEVICE_CTRL__RSVD9_RESET                  0x0

/* Field HOT_JOIN_CTRL definitions */
#define DEVICE_CTRL__HOT_JOIN_CTRL_POS            8
#define DEVICE_CTRL__HOT_JOIN_CTRL_WIDTH          1
#define DEVICE_CTRL__HOT_JOIN_CTRL_MASK           (0x1 << DEVICE_CTRL__HOT_JOIN_CTRL_POS)
#define DEVICE_CTRL__HOT_JOIN_CTRL_SET(x)         (((x) & 0x1) << DEVICE_CTRL__HOT_JOIN_CTRL_POS)
#define DEVICE_CTRL__HOT_JOIN_CTRL_CLEAR          (~DEVICE_CTRL__HOT_JOIN_CTRL_MASK)
#define DEVICE_CTRL__HOT_JOIN_CTRL_RESET          0x0

/* Field I2C_SLAVE_PRESENT definitions */
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_POS        7
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_WIDTH      1
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_MASK       (0x1 << DEVICE_CTRL__I2C_SLAVE_PRESENT_POS)
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_SET(x)     (((x) & 0x1) <<   \
                                                    DEVICE_CTRL__I2C_SLAVE_PRESENT_POS)
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_CLEAR      (~DEVICE_CTRL__I2C_SLAVE_PRESENT_MASK)
#define DEVICE_CTRL__I2C_SLAVE_PRESENT_RESET      0x0

/* Field  definitions */
#define DEVICE_CTRL__RSVD1_POS                    1
#define DEVICE_CTRL__RSVD1_WIDTH                  6
#define DEVICE_CTRL__RSVD1_MASK                   (0x3f << DEVICE_CTRL__RSVD1_POS)
#define DEVICE_CTRL__RSVD1_SET(x)                 (((x) & 0x3f) << DEVICE_CTRL__RSVD1_POS)
#define DEVICE_CTRL__RSVD1_CLEAR                  (~DEVICE_CTRL__RSVD1_MASK)
#define DEVICE_CTRL__RSVD1_RESET                  0x0

/* Field IBA_INCLUDE definitions */
#define DEVICE_CTRL__IBA_INCLUDE_POS              0
#define DEVICE_CTRL__IBA_INCLUDE_WIDTH            1
#define DEVICE_CTRL__IBA_INCLUDE_MASK             (0x1 << DEVICE_CTRL__IBA_INCLUDE_POS)
#define DEVICE_CTRL__IBA_INCLUDE_SET(x)           (((x) & 0x1) << DEVICE_CTRL__IBA_INCLUDE_POS)
#define DEVICE_CTRL__IBA_INCLUDE_CLEAR            (~DEVICE_CTRL__IBA_INCLUDE_MASK)
#define DEVICE_CTRL__IBA_INCLUDE_RESET            0x0


/* Register DEVICE_ADDR */
#define DEVICE_ADDR_OFFSET                        0x4
#define DEVICE_ADDR_SIZE                          32
#define DEVICE_ADDR_RESET                         0x0

/* Fields for register DEVICE_ADDR */

/* Field DYNAMIC_ADDR_VALID definitions */
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS       31
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_WIDTH     1
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK      (0x1 << DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS)
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_SET(x)    (((x) & 0x1) <<   \
                                                    DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS)
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_CLEAR     (~DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK)
#define DEVICE_ADDR__DYNAMIC_ADDR_VALID_RESET     0x1

/* Field  definitions */
#define DEVICE_ADDR__RSVD23_POS                   23
#define DEVICE_ADDR__RSVD23_WIDTH                 8
#define DEVICE_ADDR__RSVD23_MASK                  (0xff << DEVICE_ADDR__RSVD23_POS)
#define DEVICE_ADDR__RSVD23_SET(x)                (((x) & 0xff) << DEVICE_ADDR__RSVD23_POS)
#define DEVICE_ADDR__RSVD23_CLEAR                 (~DEVICE_ADDR__RSVD23_MASK)
#define DEVICE_ADDR__RSVD23_RESET                 0x0

/* Field DYNAMIC_ADDR definitions */
#define DEVICE_ADDR__DYNAMIC_ADDR_POS             16
#define DEVICE_ADDR__DYNAMIC_ADDR_WIDTH           7
#define DEVICE_ADDR__DYNAMIC_ADDR_MASK            (0x7f << DEVICE_ADDR__DYNAMIC_ADDR_POS)
#define DEVICE_ADDR__DYNAMIC_ADDR_SET(x)          (((x) & 0x7f) << \
                                                    DEVICE_ADDR__DYNAMIC_ADDR_POS)
#define DEVICE_ADDR__DYNAMIC_ADDR_CLEAR           (~DEVICE_ADDR__DYNAMIC_ADDR_MASK)
#define DEVICE_ADDR__DYNAMIC_ADDR_RESET           0x0

/* Field STATIC_ADDR_VALID definitions */
#define DEVICE_ADDR__STATIC_ADDR_VALID_POS         15
#define DEVICE_ADDR__STATIC_ADDR_VALID_WIDTH       1
#define DEVICE_ADDR__STATIC_ADDR_VALID_MASK        (0x1 << DEVICE_ADDR__STATIC_ADDR_VALID_POS)
#define DEVICE_ADDR__STATIC_ADDR_VALID_SET(x)      (((x) & 0x1) <<  \
                                                    DEVICE_ADDR__STATIC_ADDR_VALID_POS)
#define DEVICE_ADDR__STATIC_ADDR_VALID_CLEAR       (~DEVICE_ADDR__STATIC_ADDR_VALID_MASK)
#define DEVICE_ADDR__STATIC_ADDR_VALID_RESET       0x0

/* Field  definitions */
#define DEVICE_ADDR__RSVD7_POS                     7
#define DEVICE_ADDR__RSVD7_WIDTH                   8
#define DEVICE_ADDR__RSVD7_MASK                    (0xff << DEVICE_ADDR__RSVD7_POS)
#define DEVICE_ADDR__RSVD7_SET(x)                  (((x) & 0xff) << DEVICE_ADDR__RSVD7_POS)
#define DEVICE_ADDR__RSVD7_CLEAR                   (~DEVICE_ADDR__RSVD7_SET)
#define DEVICE_ADDR__RSVD7_RESET                   0x0

/* Field STATIC_ADDR definitions */
#define DEVICE_ADDR__STATIC_ADDR_POS               0
#define DEVICE_ADDR__STATIC_ADDR_WIDTH             7
#define DEVICE_ADDR__STATIC_ADDR_MASK              (0x7f << DEVICE_ADDR__STATIC_ADDR_POS)
#define DEVICE_ADDR__STATIC_ADDR_SET(x)            (((x) & 0x7f) << \
                                                    DEVICE_ADDR__STATIC_ADDR_POS)
#define DEVICE_ADDR__STATIC_ADDR_CLEAR             (~DEVICE_ADDR__STATIC_ADDR_MASK)
#define DEVICE_ADDR__STATIC_ADDR_RESET             0x0


/* Register HW_CAPABILITY */
#define HW_CAPABILITY_OFFSET                       0x8
#define HW_CAPABILITY_SIZE                         32
#define HW_CAPABILITY_RESET                        0x0

/* Fields for register HW_CAPABILITY */

/* Field  definitions */
#define HW_CAPABILITY___POS                        20
#define HW_CAPABILITY___WIDTH                      12
#define HW_CAPABILITY___MASK                       (0xfff << HW_CAPABILITY___POS)
#define HW_CAPABILITY___SET(x)                     (((x) & 0xfff) << HW_CAPABILITY___POS)
#define HW_CAPABILITY___CLEAR                      (~HW_CAPABILITY___MASK)
#define HW_CAPABILITY___RESET                      0x0

/* Field SLV_IBI_CAP definitions */
#define HW_CAPABILITY__SLV_IBI_CAP_POS             19
#define HW_CAPABILITY__SLV_IBI_CAP_WIDTH           1
#define HW_CAPABILITY__SLV_IBI_CAP_MASK            (0x1 << HW_CAPABILITY__SLV_IBI_CAP_POS)
#define HW_CAPABILITY__SLV_IBI_CAP_SET(x)          (((x) & 0x1) << HW_CAPABILITY__SLV_IBI_CAP_POS)
#define HW_CAPABILITY__SLV_IBI_CAP_CLEAR           (~HW_CAPABILITY__SLV_IBI_CAP_MASK)
#define HW_CAPABILITY__SLV_IBI_CAP_RESET           0x1

/* Field SLV_HJ_CAP definitions */
#define HW_CAPABILITY__SLV_HJ_CAP_POS              18
#define HW_CAPABILITY__SLV_HJ_CAP_WIDTH            1
#define HW_CAPABILITY__SLV_HJ_CAP_MASK             (0x1 << HW_CAPABILITY__SLV_HJ_CAP_POS)
#define HW_CAPABILITY__SLV_HJ_CAP_SET(x)           (((x) & 0x1) << HW_CAPABILITY__SLV_HJ_CAP_POS)
#define HW_CAPABILITY__SLV_HJ_CAP_CLEAR            (~HW_CAPABILITY__SLV_HJ_CAP_MASK)
#define HW_CAPABILITY__SLV_HJ_CAP_RESET            0x1

/* Field DMA_EN definitions */
#define HW_CAPABILITY__DMA_EN_POS                  17
#define HW_CAPABILITY__DMA_EN_WIDTH                1
#define HW_CAPABILITY__DMA_EN_MASK                 (0x1 << HW_CAPABILITY__DMA_EN_POS)
#define HW_CAPABILITY__DMA_EN_SET(x)               (((x) & 0x1) << HW_CAPABILITY__DMA_EN_POS)
#define HW_CAPABILITY__DMA_EN_CLEAR                (~HW_CAPABILITY__DMA_EN_MASK)
#define HW_CAPABILITY__DMA_EN_RESET                0x1

/* Field HDR_TX_CLOCK_PERIOD definitions */
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS     11
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_WIDTH   6
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_MASK    (0x3f << HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS)
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_SET(x)  (((x) & 0x3f) << \
                                                    HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS)
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_CLEAR   (~HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_MASK)
#define HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_RESET   0x28

/* Field CLOCK_PERIOD definitions */
#define HW_CAPABILITY__CLOCK_PERIOD_POS            5
#define HW_CAPABILITY__CLOCK_PERIOD_WIDTH          6
#define HW_CAPABILITY__CLOCK_PERIOD_MASK           (0x3f << HW_CAPABILITY__CLOCK_PERIOD_POS)
#define HW_CAPABILITY__CLOCK_PERIOD_SET(x)         (((x) & 0x3f) << HW_CAPABILITY__CLOCK_PERIOD_POS)
#define HW_CAPABILITY__CLOCK_PERIOD_CLEAR          (~HW_CAPABILITY__CLOCK_PERIOD_MASK)
#define HW_CAPABILITY__CLOCK_PERIOD_RESET          0x8

/* Field HDR_TS_EN definitions */
#define HW_CAPABILITY__HDR_TS_EN_POS               4
#define HW_CAPABILITY__HDR_TS_EN_WIDTH             1
#define HW_CAPABILITY__HDR_TS_EN_MASK              (0x1 << HW_CAPABILITY__HDR_TS_EN_POS)
#define HW_CAPABILITY__HDR_TS_EN_SET(x)            (((x) & 0x1) << HW_CAPABILITY__HDR_TS_EN_POS)
#define HW_CAPABILITY__HDR_TS_EN_CLEAR             (~HW_CAPABILITY__HDR_TS_EN_MASK)
#define HW_CAPABILITY__HDR_TS_EN_RESET             0x0

/* Field HDR_DDR_EN definitions */
#define HW_CAPABILITY__HDR_DDR_EN_POS              3
#define HW_CAPABILITY__HDR_DDR_EN_WIDTH            1
#define HW_CAPABILITY__HDR_DDR_EN_MASK             (0x1 << HW_CAPABILITY__HDR_DDR_EN_POS)
#define HW_CAPABILITY__HDR_DDR_EN_SET(x)           (((x) & 0x1) << HW_CAPABILITY__HDR_DDR_EN_POS)
#define HW_CAPABILITY__HDR_DDR_EN_CLEAR            (~HW_CAPABILITY__HDR_DDR_EN_MASK)
#define HW_CAPABILITY__HDR_DDR_EN_RESET            0x1

/* Field DEVICE_ROLE_CONFIG definitions */
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS      0
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_WIDTH    3
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_MASK     (0x7 << HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS)
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_SET(x)   (((x) & 0x7) <<  \
                                                    HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS)
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_CLEAR    (~HW_CAPABILITY__DEVICE_ROLE_CONFIG_MASK)
#define HW_CAPABILITY__DEVICE_ROLE_CONFIG_RESET    0x3


/* Register COMMAND_QUEUE_PORT */
#define COMMAND_QUEUE_PORT_OFFSET                  0xc
#define COMMAND_QUEUE_PORT_SIZE                    32
#define COMMAND_QUEUE_PORT_RESET                   0x0

/* Fields for register COMMAND_QUEUE_PORT */

/* Field COMMAND definitions */
#define COMMAND_QUEUE_PORT__COMMAND_POS            0
#define COMMAND_QUEUE_PORT__COMMAND_WIDTH          32
#define COMMAND_QUEUE_PORT__COMMAND_MASK           (0xffffffff << COMMAND_QUEUE_PORT__COMMAND_POS)
#define COMMAND_QUEUE_PORT__COMMAND_SET(x)         (((x) & 0xffffffff) <<   \
                                                    COMMAND_QUEUE_PORT__COMMAND_POS)
#define COMMAND_QUEUE_PORT__COMMAND_CLEAR          (~COMMAND_QUEUE_PORT__COMMAND_MASK)
#define COMMAND_QUEUE_PORT__COMMAND_RESET          0x0


/* Register RESPONSE_QUEUE_PORT */
#define RESPONSE_QUEUE_PORT_OFFSET                 0x10
#define RESPONSE_QUEUE_PORT_SIZE                   32
#define RESPONSE_QUEUE_PORT_RESET                  0x0

/* Fields for register RESPONSE_QUEUE_PORT */

/* Field RESPONSE definitions */
#define RESPONSE_QUEUE_PORT__RESPONSE_POS          0
#define RESPONSE_QUEUE_PORT__RESPONSE_WIDTH        32
#define RESPONSE_QUEUE_PORT__RESPONSE_MASK         (0xffffffff <<   \
                                                    RESPONSE_QUEUE_PORT__RESPONSE_POS)
#define RESPONSE_QUEUE_PORT__RESPONSE_SET(x)       (((x) & 0xffffffff) <<   \
                                                    RESPONSE_QUEUE_PORT__RESPONSE_POS)
#define RESPONSE_QUEUE_PORT__RESPONSE_CLEAR        (~RESPONSE_QUEUE_PORT__RESPONSE_MASK)
#define RESPONSE_QUEUE_PORT__RESPONSE_RESET        0x0


/* Register XFER_DATA_PORT */
#define XFER_DATA_PORT_OFFSET                      0x14
#define XFER_DATA_PORT_SIZE                        32
#define XFER_DATA_PORT_RESET                       0x0

/* Fields for register XFER_DATA_PORT */

/* Field XFER_DATA_PORT definitions */
#define XFER_DATA_PORT__XFER_DATA_PORT_POS         0
#define XFER_DATA_PORT__XFER_DATA_PORT_WIDTH       32
#define XFER_DATA_PORT__XFER_DATA_PORT_MASK        (0xffffffff <<   \
                                                    XFER_DATA_PORT__XFER_DATA_PORT_POS)
#define XFER_DATA_PORT__XFER_DATA_PORT_SET(x)      (((x) & 0xffffffff) <<   \
                                                    XFER_DATA_PORT__XFER_DATA_PORT_POS)
#define XFER_DATA_PORT__XFER_DATA_PORT_CLEAR       (~XFER_DATA_PORT__XFER_DATA_PORT_MASK)
#define XFER_DATA_PORT__XFER_DATA_PORT_RESET       0x0


/* Register IBI_QUEUE_PORT */
#define IBI_QUEUE_PORT_OFFSET                      0x18
#define IBI_QUEUE_PORT_SIZE                        32
#define IBI_QUEUE_PORT_RESET                       0x0

/* Fields for register IBI_QUEUE_PORT */

/* Field IBI_STATUS_DATA definitions */
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_POS        0
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_WIDTH      32
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_MASK       (0xffffffff <<   \
                                                    IBI_QUEUE_PORT__IBI_STATUS_DATA_POS)
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_SET(x)     (((x) & 0xffffffff) <<   \
                                                    IBI_QUEUE_PORT__IBI_STATUS_DATA_POS)
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_CLEAR      (~IBI_QUEUE_PORT__IBI_STATUS_DATA_MASK)
#define IBI_QUEUE_PORT__IBI_STATUS_DATA_RESET      0x0


/* Register QUEUE_THLD_CTRL */
#define QUEUE_THLD_CTRL_OFFSET                     0x1c
#define QUEUE_THLD_CTRL_SIZE                       32
#define QUEUE_THLD_CTRL_RESET                      0x0

/* Fields for register QUEUE_THLD_CTRL */

/* Field IBI_STATUS_THLD definitions */
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS       24
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_WIDTH     8
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_MASK      (0xff << QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS)
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_SET(x)    (((x) & 0xff) <<   \
                                                    QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS)
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_CLEAR     (~QUEUE_THLD_CTRL__IBI_STATUS_THLD_MASK)
#define QUEUE_THLD_CTRL__IBI_STATUS_THLD_RESET     0x1

/* Field IBI_DATA_THLD definitions */
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_POS         16
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_WIDTH       8
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_MASK        (0xff << QUEUE_THLD_CTRL__IBI_DATA_THLD_POS)
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_SET(x)      (((x) & 0xff) <<   \
                                                    QUEUE_THLD_CTRL__IBI_DATA_THLD_POS)
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_CLEAR       (~QUEUE_THLD_CTRL__IBI_DATA_THLD_MASK)
#define QUEUE_THLD_CTRL__IBI_DATA_THLD_RESET       0x1

/* Field RESP_BUF_THLD definitions */
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_POS         8
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_WIDTH       8
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_MASK        (0xff << QUEUE_THLD_CTRL__RESP_BUF_THLD_POS)
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_SET(x)      (((x) & 0xff) <<   \
                                                    QUEUE_THLD_CTRL__RESP_BUF_THLD_POS)
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_CLEAR       (~QUEUE_THLD_CTRL__RESP_BUF_THLD_MASK)
#define QUEUE_THLD_CTRL__RESP_BUF_THLD_RESET       0x1

/* Field CMD_EMPTY_BUF_THLD definitions */
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS    0
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_WIDTH  8
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_MASK   (0xff <<   \
                                                    QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS)
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_SET(x) (((x) & 0xff) <<   \
                                                    QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS)
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_CLEAR  (~QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_MASK)
#define QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_RESET  0x1


/* Register DATA_BUFFER_THLD_CTRL */
#define DATA_BUFFER_THLD_CTRL_OFFSET               0x20
#define DATA_BUFFER_THLD_CTRL_SIZE                 32
#define DATA_BUFFER_THLD_CTRL_RESET                0x0

/* Fields for register DATA_BUFFER_THLD_CTRL */

/* Field  definitions */
#define DATA_BUFFER_THLD_CTRL__RSVD27_POS          27
#define DATA_BUFFER_THLD_CTRL__RSVD27_WIDTH        5
#define DATA_BUFFER_THLD_CTRL__RSVD27_MASK         (0x1f << DATA_BUFFER_THLD_CTRL__RSVD27_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD27_SET(x)       (((x) & 0x1f) <<   \
                                                    DATA_BUFFER_THLD_CTRL__RSVD27_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD27_CLEAR        (~DATA_BUFFER_THLD_CTRL__RSVD27_MASK)
#define DATA_BUFFER_THLD_CTRL__RSVD27_RESET        0x0

/* Field RX_START_THLD definitions */
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS    24
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_WIDTH  3
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_MASK   (0x7 <<   \
                                                    DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_SET(x) (((x) & 0x7) <<   \
                                                    DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_CLEAR  (~DATA_BUFFER_THLD_CTRL__RX_START_THLD_MASK)
#define DATA_BUFFER_THLD_CTRL__RX_START_THLD_RESET  0x1

/* Field  definitions */
#define DATA_BUFFER_THLD_CTRL__RSVD19_POS          19
#define DATA_BUFFER_THLD_CTRL__RSVD19_WIDTH        5
#define DATA_BUFFER_THLD_CTRL__RSVD19_MASK         (0x1f << DATA_BUFFER_THLD_CTRL__RSVD19_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD19_SET(x)        (((x) & 0x1f) <<   \
                                                   DATA_BUFFER_THLD_CTRL__RSVD19_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD19_CLEAR        (~DATA_BUFFER_THLD_CTRL__RSVD19_MASK)
#define DATA_BUFFER_THLD_CTRL__RSVD19_RESET        0x0

/* Field TX_START_THLD definitions */
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS    16
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_WIDTH  3
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_MASK   (0x7 <<   \
                                                    DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_SET(x) (((x) & 0x7) <<   \
                                                    DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_CLEAR  (~DATA_BUFFER_THLD_CTRL__TX_START_THLD_MASK)
#define DATA_BUFFER_THLD_CTRL__TX_START_THLD_RESET  0x1

/* Field  definitions */
#define DATA_BUFFER_THLD_CTRL__RSVD11_POS          11
#define DATA_BUFFER_THLD_CTRL__RSVD11_WIDTH        5
#define DATA_BUFFER_THLD_CTRL__RSVD11_MASK         (0x1f << DATA_BUFFER_THLD_CTRL__RSVD11_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD11_SET(x)       (((x) & 0x1f) <<   \
                                                    DATA_BUFFER_THLD_CTRL__RSVD11_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD11_CLEAR        (~DATA_BUFFER_THLD_CTRL__RSVD11_MASK)
#define DATA_BUFFER_THLD_CTRL__RSVD11_RESET        0x0

/* Field RX_BUF_THLD definitions */
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS     8
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_WIDTH   3
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_MASK    (0x7 << DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_SET(x)  (((x) & 0x7) <<   \
                                                    DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_CLEAR   (~DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_MASK)
#define DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_RESET   0x1

/* Field  definitions */
#define DATA_BUFFER_THLD_CTRL__RSVD3_POS           3
#define DATA_BUFFER_THLD_CTRL__RSVD3_WIDTH         5
#define DATA_BUFFER_THLD_CTRL__RSVD3_MASK          (0x1f << DATA_BUFFER_THLD_CTRL__RSVD3_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD3_SET(x)        (((x) & 0x1f) <<   \
                                                    DATA_BUFFER_THLD_CTRL__RSVD3_POS)
#define DATA_BUFFER_THLD_CTRL__RSVD3_CLEAR         (~DATA_BUFFER_THLD_CTRL__RSVD3_MASK)
#define DATA_BUFFER_THLD_CTRL__RSVD3_RESET         0x0

/* Field TX_EMPTY_BUF_THLD definitions */
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS    0
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_WIDTH  3
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_MASK   (0x7 <<           \
                                                DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_SET(x) (((x) & 0x7) <<   \
                                                   DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS)
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_CLEAR                    \
                                                (~DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_MASK)
#define DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_RESET  0x1


/* Register IBI_QUEUE_CTRL */
#define IBI_QUEUE_CTRL_OFFSET                      0x24
#define IBI_QUEUE_CTRL_SIZE                        32
#define IBI_QUEUE_CTRL_RESET                       0x0

/* Fields for register IBI_QUEUE_CTRL */

/* Field  definitions */
#define IBI_QUEUE_CTRL__RSVD4_POS                  4
#define IBI_QUEUE_CTRL__RSVD4_WIDTH                28
#define IBI_QUEUE_CTRL__RSVD4_MASK                 (0xfffffff << IBI_QUEUE_CTRL__RSVD4_POS)
#define IBI_QUEUE_CTRL__RSVD4_SET(x)               (((x) & 0xfffffff) << IBI_QUEUE_CTRL__RSVD4_POS)
#define IBI_QUEUE_CTRL__RSVD4_CLEAR                (~IBI_QUEUE_CTRL__RSVD4_MASK)
#define IBI_QUEUE_CTRL__RSVD4_RESET                0x0

/* Field NOTIFY_SIR_REJECTED definitions */
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS    3
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_WIDTH  1
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_MASK   (0x1 << IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_SET(x) (((x) & 0x1) <<   \
                                                    IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_CLEAR  (~IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_MASK)
#define IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_RESET  0x0

/* Field  definitions */
#define IBI_QUEUE_CTRL__RSVD2_POS                  2
#define IBI_QUEUE_CTRL__RSVD2_WIDTH                1
#define IBI_QUEUE_CTRL__RSVD2_MASK                 (0x1 << IBI_QUEUE_CTRL__RSVD2_POS)
#define IBI_QUEUE_CTRL__RSVD2_SET(x)               (((x) & 0x1) << IBI_QUEUE_CTRL__RSVD2_POS)
#define IBI_QUEUE_CTRL__RSVD2_CLEAR                (~IBI_QUEUE_CTRL__RSVD2_MASK)
#define IBI_QUEUE_CTRL__RSVD2_RESET                0x0

/* Field NOTIFY_MR_REJECTED definitions */
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS     1
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_WIDTH   1
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_MASK    (0x1 << IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_SET(x)  (((x) & 0x1) <<   \
                                                    IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_CLEAR   (~IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_MASK)
#define IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_RESET   0x0

/* Field NOTIFY_HJ_REJECTED definitions */
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS     0
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_WIDTH   1
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_MASK    (0x1 << IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_SET(x)  (((x) & 0x1) <<   \
                                                    IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS)
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_CLEAR   (~IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_MASK)
#define IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_RESET   0x0


/* Register RESET_CTRL */
#define RESET_CTRL_OFFSET                          0x34
#define RESET_CTRL_SIZE                            32
#define RESET_CTRL_RESET                           0x0

/* Fields for register RESET_CTRL */

/* Field  definitions */
#define RESET_CTRL___POS                           6
#define RESET_CTRL___WIDTH                         26
#define RESET_CTRL___MASK                          (0x3ffffff << RESET_CTRL___POS)
#define RESET_CTRL___SET(x)                        (((x) & 0x3ffffff) << RESET_CTRL___POS)
#define RESET_CTRL___CLEAR                         (~RESET_CTRL___MASK)
#define RESET_CTRL___RESET                         0x0

/* Field IBI_QUEUE_RST definitions */
#define RESET_CTRL__IBI_QUEUE_RST_POS              5
#define RESET_CTRL__IBI_QUEUE_RST_WIDTH            1
#define RESET_CTRL__IBI_QUEUE_RST_MASK             (0x1 << RESET_CTRL__IBI_QUEUE_RST_POS)
#define RESET_CTRL__IBI_QUEUE_RST_SET(x)           (((x) & 0x1) << RESET_CTRL__IBI_QUEUE_RST_POS)
#define RESET_CTRL__IBI_QUEUE_RST_CLEAR            (~RESET_CTRL__IBI_QUEUE_RST_MASK)
#define RESET_CTRL__IBI_QUEUE_RST_RESET            0x0

/* Field RX_FIFO_RST definitions */
#define RESET_CTRL__RX_FIFO_RST_POS                4
#define RESET_CTRL__RX_FIFO_RST_WIDTH              1
#define RESET_CTRL__RX_FIFO_RST_MASK               (0x1 << RESET_CTRL__RX_FIFO_RST_POS)
#define RESET_CTRL__RX_FIFO_RST_SET(x)             (((x) & 0x1) << RESET_CTRL__RX_FIFO_RST_POS)
#define RESET_CTRL__RX_FIFO_RST_CLEAR              (~RESET_CTRL__RX_FIFO_RST_MASK)
#define RESET_CTRL__RX_FIFO_RST_RESET              0x0

/* Field TX_FIFO_RST definitions */
#define RESET_CTRL__TX_FIFO_RST_POS                3
#define RESET_CTRL__TX_FIFO_RST_WIDTH              1
#define RESET_CTRL__TX_FIFO_RST_MASK               (0x1 << RESET_CTRL__TX_FIFO_RST_POS)
#define RESET_CTRL__TX_FIFO_RST_SET(x)             (((x) & 0x1) << RESET_CTRL__TX_FIFO_RST_POS)
#define RESET_CTRL__TX_FIFO_RST_CLEAR              (~RESET_CTRL__TX_FIFO_RST_MASK)
#define RESET_CTRL__TX_FIFO_RST_RESET              0x0

/* Field RESP_QUEUE_RST definitions */
#define RESET_CTRL__RESP_QUEUE_RST_POS             2
#define RESET_CTRL__RESP_QUEUE_RST_WIDTH           1
#define RESET_CTRL__RESP_QUEUE_RST_MASK            (0x1 << RESET_CTRL__RESP_QUEUE_RST_POS)
#define RESET_CTRL__RESP_QUEUE_RST_SET(x)          (((x) & 0x1) << RESET_CTRL__RESP_QUEUE_RST_POS)
#define RESET_CTRL__RESP_QUEUE_RST_CLEAR           (~RESET_CTRL__RESP_QUEUE_RST_MASK)
#define RESET_CTRL__RESP_QUEUE_RST_RESET           0x0

/* Field CMD_QUEUE_RST definitions */
#define RESET_CTRL__CMD_QUEUE_RST_POS              1
#define RESET_CTRL__CMD_QUEUE_RST_WIDTH            1
#define RESET_CTRL__CMD_QUEUE_RST_MASK             (0x1 << RESET_CTRL__CMD_QUEUE_RST_POS)
#define RESET_CTRL__CMD_QUEUE_RST_SET(x)           (((x) & 0x1) << RESET_CTRL__CMD_QUEUE_RST_POS)
#define RESET_CTRL__CMD_QUEUE_RST_CLEAR            (~RESET_CTRL__CMD_QUEUE_RST_MASK)
#define RESET_CTRL__CMD_QUEUE_RST_RESET            0x0

/* Field SOFT_RST definitions */
#define RESET_CTRL__SOFT_RST_POS                   0
#define RESET_CTRL__SOFT_RST_WIDTH                 1
#define RESET_CTRL__SOFT_RST_MASK                  (0x1 << RESET_CTRL__SOFT_RST_POS)
#define RESET_CTRL__SOFT_RST_SET(x)                (((x) & 0x1) << RESET_CTRL__SOFT_RST_POS)
#define RESET_CTRL__SOFT_RST_CLEAR                 (~RESET_CTRL__SOFT_RST_MASK)
#define RESET_CTRL__SOFT_RST_RESET                 0x0


/* Register SLV_EVENT_STATUS */
#define SLV_EVENT_STATUS_OFFSET                    0x38
#define SLV_EVENT_STATUS_SIZE                      32
#define SLV_EVENT_STATUS_RESET                     0x0

/* Fields for register SLV_EVENT_STATUS */

/* Field  definitions */
#define SLV_EVENT_STATUS__RSVD8_POS                8
#define SLV_EVENT_STATUS__RSVD8_WIDTH              24
#define SLV_EVENT_STATUS__RSVD8_MASK               (0xffffff << SLV_EVENT_STATUS__RSVD8_POS)
#define SLV_EVENT_STATUS__RSVD8_SET(x)             (((x) & 0xffffff) <<   \
                                                    SLV_EVENT_STATUS__RSVD8_POS)
#define SLV_EVENT_STATUS__RSVD8_CLEAR              (~SLV_EVENT_STATUS__RSVD8_MASK)
#define SLV_EVENT_STATUS__RSVD8_RESET              0x0

/* Field MWL_UPDATED definitions */
#define SLV_EVENT_STATUS__MWL_UPDATED_POS          7
#define SLV_EVENT_STATUS__MWL_UPDATED_WIDTH        1
#define SLV_EVENT_STATUS__MWL_UPDATED_MASK         (0x1 << SLV_EVENT_STATUS__MWL_UPDATED_POS)
#define SLV_EVENT_STATUS__MWL_UPDATED_SET(x)       (((x) & 0x1) <<   \
                                                    SLV_EVENT_STATUS__MWL_UPDATED_POS)
#define SLV_EVENT_STATUS__MWL_UPDATED_CLEAR        (~SLV_EVENT_STATUS__MWL_UPDATED_MASK)
#define SLV_EVENT_STATUS__MWL_UPDATED_RESET        0x0

/* Field MRL_UPDATED definitions */
#define SLV_EVENT_STATUS__MRL_UPDATED_POS          6
#define SLV_EVENT_STATUS__MRL_UPDATED_WIDTH        1
#define SLV_EVENT_STATUS__MRL_UPDATED_MASK         (0x1 << SLV_EVENT_STATUS__MRL_UPDATED_POS)
#define SLV_EVENT_STATUS__MRL_UPDATED_SET(x)       (((x) & 0x1) <<   \
                                                    SLV_EVENT_STATUS__MRL_UPDATED_POS)
#define SLV_EVENT_STATUS__MRL_UPDATED_CLEAR        (~SLV_EVENT_STATUS__MRL_UPDATED_MASK)
#define SLV_EVENT_STATUS__MRL_UPDATED_RESET        0x0

/* Field ACTIVITY_STATE definitions */
#define SLV_EVENT_STATUS__ACTIVITY_STATE_POS       4
#define SLV_EVENT_STATUS__ACTIVITY_STATE_WIDTH     2
#define SLV_EVENT_STATUS__ACTIVITY_STATE_MASK      (0x3 << SLV_EVENT_STATUS__ACTIVITY_STATE_POS)
#define SLV_EVENT_STATUS__ACTIVITY_STATE_SET(x)    (((x) & 0x3) <<   \
                                                    SLV_EVENT_STATUS__ACTIVITY_STATE_POS)
#define SLV_EVENT_STATUS__ACTIVITY_STATE_CLEAR     (~SLV_EVENT_STATUS__ACTIVITY_STATE_MASK)
#define SLV_EVENT_STATUS__ACTIVITY_STATE_RESET     0x0

/* Field HJ_EN definitions */
#define SLV_EVENT_STATUS__HJ_EN_POS                3
#define SLV_EVENT_STATUS__HJ_EN_WIDTH              1
#define SLV_EVENT_STATUS__HJ_EN_MASK               (0x1 << SLV_EVENT_STATUS__HJ_EN_POS)
#define SLV_EVENT_STATUS__HJ_EN_SET(x)             (((x) & 0x1) << SLV_EVENT_STATUS__HJ_EN_POS)
#define SLV_EVENT_STATUS__HJ_EN_CLEAR              (~SLV_EVENT_STATUS__HJ_EN_MASK)
#define SLV_EVENT_STATUS__HJ_EN_RESET              0x1

/* Field  definitions */
#define SLV_EVENT_STATUS__RSVD2_POS                2
#define SLV_EVENT_STATUS__RSVD2_WIDTH              1
#define SLV_EVENT_STATUS__RSVD2_MASK               (0x1 << SLV_EVENT_STATUS__RSVD2_POS)
#define SLV_EVENT_STATUS__RSVD2_SET(x)             (((x) & 0x1) << SLV_EVENT_STATUS__RSVD2_POS)
#define SLV_EVENT_STATUS__RSVD2_CLEAR              (~SLV_EVENT_STATUS__RSVD2_MASK)
#define SLV_EVENT_STATUS__RSVD2_RESET              0x0

/* Field MR_EN definitions */
#define SLV_EVENT_STATUS__MR_EN_POS                1
#define SLV_EVENT_STATUS__MR_EN_WIDTH              1
#define SLV_EVENT_STATUS__MR_EN_MASK               (0x1 << SLV_EVENT_STATUS__MR_EN_POS)
#define SLV_EVENT_STATUS__MR_EN_SET(x)             (((x) & 0x1) << SLV_EVENT_STATUS__MR_EN_POS)
#define SLV_EVENT_STATUS__MR_EN_CLEAR              (~SLV_EVENT_STATUS__MR_EN_MASK)
#define SLV_EVENT_STATUS__MR_EN_RESET              0x1

/* Field SIR_EN definitions */
#define SLV_EVENT_STATUS__SIR_EN_POS               0
#define SLV_EVENT_STATUS__SIR_EN_WIDTH             1
#define SLV_EVENT_STATUS__SIR_EN_MASK              (0x1 << SLV_EVENT_STATUS__SIR_EN_POS)
#define SLV_EVENT_STATUS__SIR_EN_SET(x)            (((x) & 0x1) << SLV_EVENT_STATUS__SIR_EN_POS)
#define SLV_EVENT_STATUS__SIR_EN_CLEAR             (~SLV_EVENT_STATUS__SIR_EN_MASK)
#define SLV_EVENT_STATUS__SIR_EN_RESET             0x1


/* Register INTR_STATUS */
#define INTR_STATUS_OFFSET                         0x3c
#define INTR_STATUS_SIZE                           32
#define INTR_STATUS_RESET                          0x0

/* Fields for register INTR_STATUS */

/* Field  definitions */
#define INTR_STATUS__RSVD14_POS                    14
#define INTR_STATUS__RSVD14_WIDTH                  18
#define INTR_STATUS__RSVD14_MASK                   (0x3ffff << INTR_STATUS__RSVD14_POS)
#define INTR_STATUS__RSVD14_SET(x)                 (((x) & 0x3ffff) << INTR_STATUS__RSVD14_POS)
#define INTR_STATUS__RSVD14_CLEAR                  (~INTR_STATUS__RSVD14_MASK)
#define INTR_STATUS__RSVD14_RESET                  0x0

/* Field BUSOWNER_UPDATED_STS definitions */
#define INTR_STATUS__BUSOWNER_UPDATED_STS_POS      13
#define INTR_STATUS__BUSOWNER_UPDATED_STS_WIDTH    1
#define INTR_STATUS__BUSOWNER_UPDATED_STS_MASK     (0x1 << INTR_STATUS__BUSOWNER_UPDATED_STS_POS)
#define INTR_STATUS__BUSOWNER_UPDATED_STS_SET(x)   (((x) & 0x1) <<   \
                                                    INTR_STATUS__BUSOWNER_UPDATED_STS_POS)
#define INTR_STATUS__BUSOWNER_UPDATED_STS_CLEAR    (~INTR_STATUS__BUSOWNER_UPDATED_STS_MASK)
#define INTR_STATUS__BUSOWNER_UPDATED_STS_RESET    0x0

/* Field IBI_UPDATED_STS definitions */
#define INTR_STATUS__IBI_UPDATED_STS_POS           12
#define INTR_STATUS__IBI_UPDATED_STS_WIDTH         1
#define INTR_STATUS__IBI_UPDATED_STS_MASK          (0x1 << INTR_STATUS__IBI_UPDATED_STS_POS)
#define INTR_STATUS__IBI_UPDATED_STS_SET(x)        (((x) & 0x1) <<   \
                                                    INTR_STATUS__IBI_UPDATED_STS_POS)
#define INTR_STATUS__IBI_UPDATED_STS_CLEAR         (~INTR_STATUS__IBI_UPDATED_STS_MASK)
#define INTR_STATUS__IBI_UPDATED_STS_RESET         0x0

/* Field READ_REQ_RECV_STS definitions */
#define INTR_STATUS__READ_REQ_RECV_STS_POS         11
#define INTR_STATUS__READ_REQ_RECV_STS_WIDTH       1
#define INTR_STATUS__READ_REQ_RECV_STS_MASK        (0x1 << INTR_STATUS__READ_REQ_RECV_STS_POS)
#define INTR_STATUS__READ_REQ_RECV_STS_SET(x)      (((x) & 0x1) <<   \
                                                    INTR_STATUS__READ_REQ_RECV_STS_POS)
#define INTR_STATUS__READ_REQ_RECV_STS_CLEAR       (~INTR_STATUS__READ_REQ_RECV_STS_MASK)
#define INTR_STATUS__READ_REQ_RECV_STS_RESET       0x0

/* Field DEFSLV_STS definitions */
#define INTR_STATUS__DEFSLV_STS_POS                10
#define INTR_STATUS__DEFSLV_STS_WIDTH              1
#define INTR_STATUS__DEFSLV_STS_MASK               (0x1 << INTR_STATUS__DEFSLV_STS_POS)
#define INTR_STATUS__DEFSLV_STS_SET(x)             (((x) & 0x1) << INTR_STATUS__DEFSLV_STS_POS)
#define INTR_STATUS__DEFSLV_STS_CLEAR              (~INTR_STATUS__DEFSLV_STS_MASK)
#define INTR_STATUS__DEFSLV_STS_RESET              0x0

/* Field TRANSFER_ERR_STS definitions */
#define INTR_STATUS__TRANSFER_ERR_STS_POS          9
#define INTR_STATUS__TRANSFER_ERR_STS_WIDTH        1
#define INTR_STATUS__TRANSFER_ERR_STS_MASK         (0x1 << INTR_STATUS__TRANSFER_ERR_STS_POS)
#define INTR_STATUS__TRANSFER_ERR_STS_SET(x)       (((x) & 0x1) <<   \
                                                    INTR_STATUS__TRANSFER_ERR_STS_POS)
#define INTR_STATUS__TRANSFER_ERR_STS_CLEAR        (~INTR_STATUS__TRANSFER_ERR_STS_MASK)
#define INTR_STATUS__TRANSFER_ERR_STS_RESET        0x0

/* Field DYN_ADDR_ASSGN_STS definitions */
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_POS        8
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_WIDTH      1
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK       (0x1 << INTR_STATUS__DYN_ADDR_ASSGN_STS_POS)
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_SET(x)     (((x) & 0x1) <<   \
                                                    INTR_STATUS__DYN_ADDR_ASSGN_STS_POS)
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_CLEAR      (~INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK)
#define INTR_STATUS__DYN_ADDR_ASSGN_STS_RESET      0x0

/* Field  definitions */
#define INTR_STATUS__RSVD7_POS                     7
#define INTR_STATUS__RSVD7_WIDTH                   1
#define INTR_STATUS__RSVD7_MASK                    (0x1 << INTR_STATUS__RSVD7_POS)
#define INTR_STATUS__RSVD7_SET(x)                  (((x) & 0x1) << INTR_STATUS__RSVD7_POS)
#define INTR_STATUS__RSVD7_CLEAR                   (~INTR_STATUS__RSVD7_MASK)
#define INTR_STATUS__RSVD7_RESET                   0x0

/* Field CCC_UPDATED_STS definitions */
#define INTR_STATUS__CCC_UPDATED_STS_POS           6
#define INTR_STATUS__CCC_UPDATED_STS_WIDTH         1
#define INTR_STATUS__CCC_UPDATED_STS_MASK          (0x1 << INTR_STATUS__CCC_UPDATED_STS_POS)
#define INTR_STATUS__CCC_UPDATED_STS_SET(x)        (((x) & 0x1) <<   \
                                                    INTR_STATUS__CCC_UPDATED_STS_POS)
#define INTR_STATUS__CCC_UPDATED_STS_CLEAR         (~INTR_STATUS__CCC_UPDATED_STS_MASK)
#define INTR_STATUS__CCC_UPDATED_STS_RESET         0x0

/* Field TRANSFER_ABORT_STS definitions */
#define INTR_STATUS__TRANSFER_ABORT_STS_POS        5
#define INTR_STATUS__TRANSFER_ABORT_STS_WIDTH      1
#define INTR_STATUS__TRANSFER_ABORT_STS_MASK       (0x1 << INTR_STATUS__TRANSFER_ABORT_STS_POS)
#define INTR_STATUS__TRANSFER_ABORT_STS_SET(x)     (((x) & 0x1) <<   \
                                                    INTR_STATUS__TRANSFER_ABORT_STS_POS)
#define INTR_STATUS__TRANSFER_ABORT_STS_CLEAR      (~INTR_STATUS__TRANSFER_ABORT_STS_MASK)
#define INTR_STATUS__TRANSFER_ABORT_STS_RESET      0x0

/* Field RESP_READY_STS definitions */
#define INTR_STATUS__RESP_READY_STS_POS            4
#define INTR_STATUS__RESP_READY_STS_WIDTH          1
#define INTR_STATUS__RESP_READY_STS_MASK           (0x1 << INTR_STATUS__RESP_READY_STS_POS)
#define INTR_STATUS__RESP_READY_STS_SET(x)         (((x) & 0x1) <<   \
                                                    INTR_STATUS__RESP_READY_STS_POS)
#define INTR_STATUS__RESP_READY_STS_CLEAR          (~INTR_STATUS__RESP_READY_STS_MASK)
#define INTR_STATUS__RESP_READY_STS_RESET          0x0

/* Field CMD_QUEUE_READY_STS definitions */
#define INTR_STATUS__CMD_QUEUE_READY_STS_POS       3
#define INTR_STATUS__CMD_QUEUE_READY_STS_WIDTH     1
#define INTR_STATUS__CMD_QUEUE_READY_STS_MASK      (0x1 << INTR_STATUS__CMD_QUEUE_READY_STS_POS)
#define INTR_STATUS__CMD_QUEUE_READY_STS_SET(x)    (((x) & 0x1) <<   \
                                                    INTR_STATUS__CMD_QUEUE_READY_STS_POS)
#define INTR_STATUS__CMD_QUEUE_READY_STS_CLEAR     (~INTR_STATUS__CMD_QUEUE_READY_STS_MASK)
#define INTR_STATUS__CMD_QUEUE_READY_STS_RESET     0x0

/* Field IBI_THLD_STS definitions */
#define INTR_STATUS__IBI_THLD_STS_POS              2
#define INTR_STATUS__IBI_THLD_STS_WIDTH            1
#define INTR_STATUS__IBI_THLD_STS_MASK             (0x1 << INTR_STATUS__IBI_THLD_STS_POS)
#define INTR_STATUS__IBI_THLD_STS_SET(x)           (((x) & 0x1) << INTR_STATUS__IBI_THLD_STS_POS)
#define INTR_STATUS__IBI_THLD_STS_CLEAR            (~INTR_STATUS__IBI_THLD_STS_MASK)
#define INTR_STATUS__IBI_THLD_STS_RESET            0x0

/* Field RX_THLD_STS definitions */
#define INTR_STATUS__RX_THLD_STS_POS               1
#define INTR_STATUS__RX_THLD_STS_WIDTH             1
#define INTR_STATUS__RX_THLD_STS_MASK              (0x1 << INTR_STATUS__RX_THLD_STS_POS)
#define INTR_STATUS__RX_THLD_STS_SET(x)            (((x) & 0x1) << INTR_STATUS__RX_THLD_STS_POS)
#define INTR_STATUS__RX_THLD_STS_CLEAR             (~INTR_STATUS__RX_THLD_STS_MASK)
#define INTR_STATUS__RX_THLD_STS_RESET             0x0

/* Field TX_THLD_STS definitions */
#define INTR_STATUS__TX_THLD_STS_POS               0
#define INTR_STATUS__TX_THLD_STS_WIDTH             1
#define INTR_STATUS__TX_THLD_STS_MASK              (0x1 << INTR_STATUS__TX_THLD_STS_POS)
#define INTR_STATUS__TX_THLD_STS_SET(x)            (((x) & 0x1) << INTR_STATUS__TX_THLD_STS_POS)
#define INTR_STATUS__TX_THLD_STS_CLEAR             (~INTR_STATUS__TX_THLD_STS_MASK)
#define INTR_STATUS__TX_THLD_STS_RESET             0x0


/* Register INTR_STATUS_EN */
#define INTR_STATUS_EN_OFFSET                      0x40
#define INTR_STATUS_EN_SIZE                        32
#define INTR_STATUS_EN_RESET                       0x0

/* Fields for register INTR_STATUS_EN */

/* Field  definitions */
#define INTR_STATUS_EN__RSVD14_POS                 14
#define INTR_STATUS_EN__RSVD14_WIDTH               18
#define INTR_STATUS_EN__RSVD14_MASK                (0x3ffff << INTR_STATUS_EN__RSVD14_POS)
#define INTR_STATUS_EN__RSVD14_SET(x)              (((x) & 0x3ffff) << INTR_STATUS_EN__RSVD14_POS)
#define INTR_STATUS_EN__RSVD14_CLEAR               (~INTR_STATUS_EN__RSVD14_MASK)
#define INTR_STATUS_EN__RSVD14_RESET               0x0

/* Field BUSOWNER_UPDATED_STS_EN definitions */
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS    13
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_WIDTH  1
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_MASK   (0x1 <<   \
                                                    INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_CLEAR  \
                                                    (~INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_MASK)
#define INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_RESET  0x0

/* Field IBI_UPDATED_STS_EN definitions */
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS     12
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_WIDTH   1
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK    (0x1 << INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_SET(x)  (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_CLEAR   (~INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK)
#define INTR_STATUS_EN__IBI_UPDATED_STS_EN_RESET   0x0

/* Field READ_REQ_RECV_STS_EN definitions */
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS    11
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_WIDTH  1
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK   (0x1 <<   \
                                                    INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS)
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS)
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_CLEAR  (~INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK)
#define INTR_STATUS_EN__READ_REQ_RECV_STS_EN_RESET  0x0

/* Field DEFSLV_STS_EN definitions */
#define INTR_STATUS_EN__DEFSLV_STS_EN_POS          10
#define INTR_STATUS_EN__DEFSLV_STS_EN_WIDTH        1
#define INTR_STATUS_EN__DEFSLV_STS_EN_MASK         (0x1 << INTR_STATUS_EN__DEFSLV_STS_EN_POS)
#define INTR_STATUS_EN__DEFSLV_STS_EN_SET(x)       (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__DEFSLV_STS_EN_POS)
#define INTR_STATUS_EN__DEFSLV_STS_EN_CLEAR        (~INTR_STATUS_EN__DEFSLV_STS_EN_MASK)
#define INTR_STATUS_EN__DEFSLV_STS_EN_RESET        0x0

/* Field TRANSFER_ERR_STS_EN definitions */
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS    9
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_WIDTH  1
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK   (0x1 << INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS)
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS)
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_CLEAR   (~INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK)
#define INTR_STATUS_EN__TRANSFER_ERR_STS_EN_RESET   0x0

/* Field DYN_ADDR_ASSGN_STS_EN definitions */
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS    8
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_WIDTH  1
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK   (0x1 <<   \
                                                     INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS)
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                     INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS)
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_CLEAR  (~INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK)
#define INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_RESET  0x0

/* Field  definitions */
#define INTR_STATUS_EN__RSVD7_POS                  7
#define INTR_STATUS_EN__RSVD7_WIDTH                1
#define INTR_STATUS_EN__RSVD7_MASK                 (0x1 << INTR_STATUS_EN__RSVD7_POS)
#define INTR_STATUS_EN__RSVD7_SET(x)               (((x) & 0x1) << INTR_STATUS_EN__RSVD7_POS)
#define INTR_STATUS_EN__RSVD7_CLEAR                (~INTR_STATUS_EN__RSVD7_MASK)
#define INTR_STATUS_EN__RSVD7_RESET                0x0

/* Field CCC_UPDATED_STS_EN definitions */
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS     6
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_WIDTH   1
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK    (0x1 << INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_SET(x)  (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS)
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_CLEAR   (~INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK)
#define INTR_STATUS_EN__CCC_UPDATED_STS_EN_RESET   0x0

/* Field TRANSFER_ABORT_STS_EN definitions */
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS    5
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_WIDTH  1
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK   (0x1 <<   \
                                                     INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS)
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                     INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS)
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_CLEAR  (~INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK)
#define INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_RESET  0x0

/* Field RESP_READY_STS_EN definitions */
#define INTR_STATUS_EN__RESP_READY_STS_EN_POS      4
#define INTR_STATUS_EN__RESP_READY_STS_EN_WIDTH    1
#define INTR_STATUS_EN__RESP_READY_STS_EN_MASK     (0x1 << INTR_STATUS_EN__RESP_READY_STS_EN_POS)
#define INTR_STATUS_EN__RESP_READY_STS_EN_SET(x)   (((x) & 0x1) << INTR_STATUS_EN__RESP_READY_STS_EN_POS)
#define INTR_STATUS_EN__RESP_READY_STS_EN_CLEAR    (~INTR_STATUS_EN__RESP_READY_STS_EN_MASK)
#define INTR_STATUS_EN__RESP_READY_STS_EN_RESET    0x0

/* Field CMD_QUEUE_READY_STS_EN definitions */
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS    3
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_WIDTH  1
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK   (0x1 <<   \
                                                      INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS)
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_SET(x) (((x) & 0x1) <<   \
                                                      INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS)
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_CLEAR  \
                                                     (~INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK)
#define INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_RESET  0x0

/* Field IBI_THLD_STS_EN definitions */
#define INTR_STATUS_EN__IBI_THLD_STS_EN_POS        2
#define INTR_STATUS_EN__IBI_THLD_STS_EN_WIDTH      1
#define INTR_STATUS_EN__IBI_THLD_STS_EN_MASK       (0x1 << INTR_STATUS_EN__IBI_THLD_STS_EN_POS)
#define INTR_STATUS_EN__IBI_THLD_STS_EN_SET(x)     (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__IBI_THLD_STS_EN_POS)
#define INTR_STATUS_EN__IBI_THLD_STS_EN_CLEAR      (~INTR_STATUS_EN__IBI_THLD_STS_EN_MASK)
#define INTR_STATUS_EN__IBI_THLD_STS_EN_RESET      0x0

/* Field RX_THLD_STS_EN definitions */
#define INTR_STATUS_EN__RX_THLD_STS_EN_POS         1
#define INTR_STATUS_EN__RX_THLD_STS_EN_WIDTH       1
#define INTR_STATUS_EN__RX_THLD_STS_EN_MASK        (0x1 << INTR_STATUS_EN__RX_THLD_STS_EN_POS)
#define INTR_STATUS_EN__RX_THLD_STS_EN_SET(x)      (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__RX_THLD_STS_EN_POS)
#define INTR_STATUS_EN__RX_THLD_STS_EN_CLEAR       (~INTR_STATUS_EN__RX_THLD_STS_EN_MASK)
#define INTR_STATUS_EN__RX_THLD_STS_EN_RESET       0x0

/* Field TX_THLD_STS_EN definitions */
#define INTR_STATUS_EN__TX_THLD_STS_EN_POS         0
#define INTR_STATUS_EN__TX_THLD_STS_EN_WIDTH       1
#define INTR_STATUS_EN__TX_THLD_STS_EN_MASK        (0x1 << INTR_STATUS_EN__TX_THLD_STS_EN_POS)
#define INTR_STATUS_EN__TX_THLD_STS_EN_SET(x)      (((x) & 0x1) <<   \
                                                    INTR_STATUS_EN__TX_THLD_STS_EN_POS)
#define INTR_STATUS_EN__TX_THLD_STS_EN_CLEAR       (~INTR_STATUS_EN__TX_THLD_STS_EN_MASK)
#define INTR_STATUS_EN__TX_THLD_STS_EN_RESET       0x0


/* Register INTR_SIGNAL_EN */
#define INTR_SIGNAL_EN_OFFSET                      0x44
#define INTR_SIGNAL_EN_SIZE                        32
#define INTR_SIGNAL_EN_RESET                       0x0

/* Fields for register INTR_SIGNAL_EN */

/* Field  definitions */
#define INTR_SIGNAL_EN__RSVD14_POS                 14
#define INTR_SIGNAL_EN__RSVD14_WIDTH               18
#define INTR_SIGNAL_EN__RSVD14_MASK                (0x3ffff << INTR_SIGNAL_EN__RSVD14_POS)
#define INTR_SIGNAL_EN__RSVD14_SET(x)              (((x) & 0x3ffff) << INTR_SIGNAL_EN__RSVD14_POS)
#define INTR_SIGNAL_EN__RSVD14_CLEAR               (~INTR_SIGNAL_EN__RSVD14_MASK)
#define INTR_SIGNAL_EN__RSVD14_RESET               0x0

/* Field BUSOWNER_UPDATED_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS     13
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_WIDTH   1
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_MASK    (0x1 <<           \
                                                INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_SET(x)  (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_CLEAR                     \
                                                (~INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_RESET   0x0

/* Field IBI_UPDATED_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS          12
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_WIDTH        1
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK         (0x1 << INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_SET(x)       (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_CLEAR                          \
                                                (~INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_RESET        0x0

/* Field READ_REQ_RECV_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS        11
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_WIDTH      1
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK       (0x1 <<           \
                                                INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_SET(x)     (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_CLEAR                        \
                                                (~INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_RESET      0x0

/* Field DEFSLV_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS       10
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_WIDTH     1
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_MASK      (0x1 << INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_SET(x)    (((x) & 0x1) <<           \
                                                    INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_CLEAR     (~INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_RESET     0x0

/* Field TRANSFER_ERR_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS         9
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_WIDTH       1
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK        (0x1 <<           \
                                                INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_SET(x)      (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_CLEAR                         \
                                                (~INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_RESET       0x0

/* Field DYN_ADDR_ASSGN_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS       8
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_WIDTH     1
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_MASK      (0x1 <<           \
                                                INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_SET(x)    (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_CLEAR                       \
                                                (~INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_RESET     0x0

/* Field  definitions */
#define INTR_SIGNAL_EN__RSVD7_POS                  7
#define INTR_SIGNAL_EN__RSVD7_WIDTH                1
#define INTR_SIGNAL_EN__RSVD7_MASK                 (0x1 << INTR_SIGNAL_EN__RSVD7_POS)
#define INTR_SIGNAL_EN__RSVD7_SET(x)               (((x) & 0x1) << INTR_SIGNAL_EN__RSVD7_POS)
#define INTR_SIGNAL_EN__RSVD7_CLEAR                (~INTR_SIGNAL_EN__RSVD7_MASK)
#define INTR_SIGNAL_EN__RSVD7_RESET                0x0

/* Field CCC_UPDATED_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS          6
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_WIDTH        1
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_MASK         (0x1 <<           \
                                                INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_SET(x)       (((x) & 0x1) <<   \
                                                INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_CLEAR                          \
                                                (~INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_RESET        0x0

/* Field TRANSFER_ABORT_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS       5
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_WIDTH     1
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK      (0x1 <<           \
                                                    INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_SET(x)    (((x) & 0x1) <<   \
                                                    INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_CLEAR                       \
                                                    (~INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_RESET     0x0

/* Field RESP_READY_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS             4
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_WIDTH           1
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK            (0x1 <<         \
                                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_SET(x)          (((x) & 0x1) << \
                                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_CLEAR                           \
                                                (~INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_RESET           0x0

/* Field CMD_QUEUE_READY_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS        3
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_WIDTH      1
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK       (0x1 <<         \
                                                INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_SET(x)     (((x) & 0x1) << \
                                                INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_CLEAR                      \
                                                (~INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_RESET      0x0

/* Field IBI_THLD_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS     2
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_WIDTH   1
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK    (0x1 << INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_SET(x)  (((x) & 0x1) <<           \
                                                    INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_CLEAR   (~INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_RESET   0x0

/* Field RX_THLD_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS      1
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_WIDTH    1
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK     (0x1 << INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_SET(x)   (((x) & 0x1) <<           \
                                                    INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_CLEAR    (~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_RESET    0x0

/* Field TX_THLD_SIGNAL_EN definitions */
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS      0
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_WIDTH    1
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK     (0x1 << INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_SET(x)   (((x) & 0x1) <<           \
                                                    INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS)
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_CLEAR    (~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK)
#define INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_RESET    0x0


/* Register INTR_FORCE */
#define INTR_FORCE_OFFSET                          0x48
#define INTR_FORCE_SIZE                            32
#define INTR_FORCE_RESET                           0x0

/* Fields for register INTR_FORCE */

/* Field  definitions */
#define INTR_FORCE__RSVD14_POS                     14
#define INTR_FORCE__RSVD14_WIDTH                   18
#define INTR_FORCE__RSVD14_MASK                    (0x3ffff << INTR_FORCE__RSVD14_POS)
#define INTR_FORCE__RSVD14_SET(x)                  (((x) & 0x3ffff) << INTR_FORCE__RSVD14_POS)
#define INTR_FORCE__RSVD14_CLEAR                   (~INTR_FORCE__RSVD14_MASK)
#define INTR_FORCE__RSVD14_RESET                   0x0

/* Field BUSOWNER_UPDATED_FORCE_EN definitions */
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS     13
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_WIDTH   1
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_MASK    (0x1 <<             \
                                                    INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_SET(x)  (((x) & 0x1) <<     \
                                                    INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_CLEAR   (~INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_MASK)
#define INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_RESET   0x0

/* Field IBI_UPDATED_FORCE_EN definitions */
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_POS          12
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_WIDTH        1
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_MASK         (0x1 << INTR_FORCE__IBI_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_SET(x)       (((x) & 0x1) <<    \
                                                        INTR_FORCE__IBI_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_CLEAR        (~INTR_FORCE__IBI_UPDATED_FORCE_EN_MASK)
#define INTR_FORCE__IBI_UPDATED_FORCE_EN_RESET        0x0

/* Field READ_REQ_FORCE_EN definitions */
#define INTR_FORCE__READ_REQ_FORCE_EN_POS          11
#define INTR_FORCE__READ_REQ_FORCE_EN_WIDTH        1
#define INTR_FORCE__READ_REQ_FORCE_EN_MASK         (0x1 << INTR_FORCE__READ_REQ_FORCE_EN_POS)
#define INTR_FORCE__READ_REQ_FORCE_EN_SET(x)       (((x) & 0x1) << INTR_FORCE__READ_REQ_FORCE_EN_POS)
#define INTR_FORCE__READ_REQ_FORCE_EN_CLEAR        (~INTR_FORCE__READ_REQ_FORCE_EN_MASK)
#define INTR_FORCE__READ_REQ_FORCE_EN_RESET        0x0

/* Field DEFSLV_FORCE_EN definitions */
#define INTR_FORCE__DEFSLV_FORCE_EN_POS            10
#define INTR_FORCE__DEFSLV_FORCE_EN_WIDTH          1
#define INTR_FORCE__DEFSLV_FORCE_EN_MASK           (0x1 << INTR_FORCE__DEFSLV_FORCE_EN_POS)
#define INTR_FORCE__DEFSLV_FORCE_EN_SET(x)         (((x) & 0x1) << INTR_FORCE__DEFSLV_FORCE_EN_POS)
#define INTR_FORCE__DEFSLV_FORCE_EN_CLEAR          (~INTR_FORCE__DEFSLV_FORCE_EN_MASK)
#define INTR_FORCE__DEFSLV_FORCE_EN_RESET          0x0

/* Field TRANSFER_ERR_FORCE_EN definitions */
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS      9
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_WIDTH    1
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_MASK     (0x1 << INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS)
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_SET(x)   (((x) & 0x1) <<      \
                                                    INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS)
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_CLEAR    (~INTR_FORCE__TRANSFER_ERR_FORCE_EN_MASK)
#define INTR_FORCE__TRANSFER_ERR_FORCE_EN_RESET    0x0

/* Field DYN_ADDR_ASSGN_FORCE_EN definitions */
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS    8
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_WIDTH  1
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_MASK   (0x1 << INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS)
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_SET(x) (((x) & 0x1) <<      \
                                                    INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS)
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_CLEAR  (~INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_MASK)
#define INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_RESET  0x0

/* Field  definitions */
#define INTR_FORCE__RSVD7_POS                      7
#define INTR_FORCE__RSVD7_WIDTH                    1
#define INTR_FORCE__RSVD7_MASK                     (0x1 << INTR_FORCE__RSVD7_POS)
#define INTR_FORCE__RSVD7_SET(x)                   (((x) & 0x1) << INTR_FORCE__RSVD7_POS)
#define INTR_FORCE__RSVD7_CLEAR                    (~INTR_FORCE__RSVD7_MASK)
#define INTR_FORCE__RSVD7_RESET                    0x0

/* Field CCC_UPDATED_FORCE_EN definitions */
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_POS       6
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_WIDTH     1
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_MASK      (0x1 << INTR_FORCE__CCC_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_SET(x)    (((x) & 0x1) <<      \
                                                    INTR_FORCE__CCC_UPDATED_FORCE_EN_POS)
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_CLEAR     (~INTR_FORCE__CCC_UPDATED_FORCE_EN_MASK)
#define INTR_FORCE__CCC_UPDATED_FORCE_EN_RESET     0x0

/* Field TRANSFER_ABORT_FORCE_EN definitions */
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS    5
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_WIDTH  1
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_MASK   (0x1 << INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS)
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_SET(x) (((x) & 0x1) <<      \
                                                    INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS)
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_CLEAR  (~INTR_FORCE__TRANSFER_ABORT_FORCE_EN_MASK)
#define INTR_FORCE__TRANSFER_ABORT_FORCE_EN_RESET  0x0

/* Field RESP_READY_FORCE_EN definitions */
#define INTR_FORCE__RESP_READY_FORCE_EN_POS        4
#define INTR_FORCE__RESP_READY_FORCE_EN_WIDTH      1
#define INTR_FORCE__RESP_READY_FORCE_EN_MASK       (0x1 << INTR_FORCE__RESP_READY_FORCE_EN_POS)
#define INTR_FORCE__RESP_READY_FORCE_EN_SET(x)     (((x) & 0x1) <<      \
                                                    INTR_FORCE__RESP_READY_FORCE_EN_POS)
#define INTR_FORCE__RESP_READY_FORCE_EN_CLEAR      (~INTR_FORCE__RESP_READY_FORCE_EN_MASK)
#define INTR_FORCE__RESP_READY_FORCE_EN_RESET      0x0

/* Field CMD_QUEUE_READY_FORCE_EN definitions */
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS    3
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_WIDTH  1
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_MASK   (0x1 <<             \
                                                    INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS)
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_SET(x) (((x) & 0x1) <<     \
                                                    INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS)
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_CLEAR  (~INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_MASK)
#define INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_RESET  0x0

/* Field IBI_THLD_FORCE_EN definitions */
#define INTR_FORCE__IBI_THLD_FORCE_EN_POS           2
#define INTR_FORCE__IBI_THLD_FORCE_EN_WIDTH         1
#define INTR_FORCE__IBI_THLD_FORCE_EN_MASK          (0x1 << INTR_FORCE__IBI_THLD_FORCE_EN_POS)
#define INTR_FORCE__IBI_THLD_FORCE_EN_SET(x)        (((x) & 0x1) <<   \
                                                    INTR_FORCE__IBI_THLD_FORCE_EN_POS)
#define INTR_FORCE__IBI_THLD_FORCE_EN_CLEAR         (~INTR_FORCE__IBI_THLD_FORCE_EN_MASK)
#define INTR_FORCE__IBI_THLD_FORCE_EN_RESET         0x0

/* Field RX_THLD_FORCE_EN definitions */
#define INTR_FORCE__RX_THLD_FORCE_EN_POS            1
#define INTR_FORCE__RX_THLD_FORCE_EN_WIDTH          1
#define INTR_FORCE__RX_THLD_FORCE_EN_MASK           (0x1 << INTR_FORCE__RX_THLD_FORCE_EN_POS)
#define INTR_FORCE__RX_THLD_FORCE_EN_SET(x)         (((x) & 0x1) <<   \
                                                    INTR_FORCE__RX_THLD_FORCE_EN_POS)
#define INTR_FORCE__RX_THLD_FORCE_EN_CLEAR          (~INTR_FORCE__RX_THLD_FORCE_EN_MASK)
#define INTR_FORCE__RX_THLD_FORCE_EN_RESET          0x0

/* Field TX_THLD_FORCE_EN definitions */
#define INTR_FORCE__TX_THLD_FORCE_EN_POS            0
#define INTR_FORCE__TX_THLD_FORCE_EN_WIDTH          1
#define INTR_FORCE__TX_THLD_FORCE_EN_MASK           (0x1 << INTR_FORCE__TX_THLD_FORCE_EN_POS)
#define INTR_FORCE__TX_THLD_FORCE_EN_SET(x)         (((x) & 0x1) <<   \
                                                    INTR_FORCE__TX_THLD_FORCE_EN_POS)
#define INTR_FORCE__TX_THLD_FORCE_EN_CLEAR          (~INTR_FORCE__TX_THLD_FORCE_EN_MASK)
#define INTR_FORCE__TX_THLD_FORCE_EN_RESET          0x0


/* Register QUEUE_STATUS_LEVEL */
#define QUEUE_STATUS_LEVEL_OFFSET                   0x4c
#define QUEUE_STATUS_LEVEL_SIZE                     32
#define QUEUE_STATUS_LEVEL_RESET                    0x0

/* Fields for register QUEUE_STATUS_LEVEL */

/* Field  definitions */
#define QUEUE_STATUS_LEVEL___POS                    29
#define QUEUE_STATUS_LEVEL___WIDTH                  3
#define QUEUE_STATUS_LEVEL___MASK                   (0x7 << QUEUE_STATUS_LEVEL___POS)
#define QUEUE_STATUS_LEVEL___SET(x)                 (((x) & 0x7) << QUEUE_STATUS_LEVEL___POS)
#define QUEUE_STATUS_LEVEL___CLEAR                  (~QUEUE_STATUS_LEVEL___MASK)
#define QUEUE_STATUS_LEVEL___RESET                  0x0

/* Field IBI_STS_CNT definitions */
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS         24
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_WIDTH       5
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK        (0x1f << QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS)
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_SET(x)      (((x) & 0x1f) <<    \
                                                    QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS)
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_CLEAR       (~QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK)
#define QUEUE_STATUS_LEVEL__IBI_STS_CNT_RESET       0x0

/* Field IBI_BUF_BLR definitions */
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS         16
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_WIDTH       8
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_MASK        (0xff << QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS)
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_SET(x)      (((x) & 0xff) <<    \
                                                    QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS)
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_CLEAR       (~QUEUE_STATUS_LEVEL__IBI_BUF_BLR_MASK)
#define QUEUE_STATUS_LEVEL__IBI_BUF_BLR_RESET       0x0

/* Field RESP_BUF_BLR definitions */
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS        8
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_WIDTH      8
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK       (0xff << QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS)
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_SET(x)     (((x) & 0xff) <<    \
                                                    QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS)
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_CLEAR      (~QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK)
#define QUEUE_STATUS_LEVEL__RESP_BUF_BLR_RESET      0x0

/* Field CMD_QUEUE_EMPTY_LOC definitions */
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS    0
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_WIDTH  8
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_MASK   (0xff <<         \
                                                    QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS)
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_SET(x) (((x) & 0xff) << \
                                                    QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS)
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_CLEAR                    \
                                                    (~QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_MASK)
#define QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_RESET  0x8


/* Register DATA_BUFFER_STATUS_LEVEL */
#define DATA_BUFFER_STATUS_LEVEL_OFFSET             0x50
#define DATA_BUFFER_STATUS_LEVEL_SIZE               32
#define DATA_BUFFER_STATUS_LEVEL_RESET              0x0

/* Fields for register DATA_BUFFER_STATUS_LEVEL */

/* Field  definitions */
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_POS        24
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_WIDTH      8
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_MASK       (0xff << DATA_BUFFER_STATUS_LEVEL__RSVD24_POS)
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_SET(x)     (((x) & 0xff) <<    \
                                                    DATA_BUFFER_STATUS_LEVEL__RSVD24_POS)
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_CLEAR      (~DATA_BUFFER_STATUS_LEVEL__RSVD24_MASK)
#define DATA_BUFFER_STATUS_LEVEL__RSVD24_RESET      0x0

/* Field RX_BUF_BLR definitions */
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS    16
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_WIDTH  8
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK   (0xff <<            \
                                                    DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS)
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_SET(x) (((x) & 0xff) <<    \
                                                    DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS)
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_CLEAR  (~DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK)
#define DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_RESET  0x0

/* Field  definitions */
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_POS         8
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_WIDTH       8
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_MASK        (0xff << DATA_BUFFER_STATUS_LEVEL__RSVD8_POS)
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_SET(x)      (((x) & 0xff) <<    \
                                                    DATA_BUFFER_STATUS_LEVEL__RSVD8_POS)
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_CLEAR       (~DATA_BUFFER_STATUS_LEVEL__RSVD8_MASK)
#define DATA_BUFFER_STATUS_LEVEL__RSVD8_RESET       0x0

/* Field TX_BUF_EMPTY_LOC definitions */
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS    0
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_WIDTH  8
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK   (0xff <<          \
                                            DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS)
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_SET(x) (((x) & 0xff) <<  \
                                            DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS)
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_CLEAR                    \
                                            (~DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK)
#define DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_RESET  0x20


/* Register PRESENT_STATE */
#define PRESENT_STATE_OFFSET                        0x54
#define PRESENT_STATE_SIZE                          32
#define PRESENT_STATE_RESET                         0x0

/* Fields for register PRESENT_STATE */

/* Field  definitions */
#define PRESENT_STATE__RSVD29_POS                   29
#define PRESENT_STATE__RSVD29_WIDTH                 3
#define PRESENT_STATE__RSVD29_MASK                  (0x7 << PRESENT_STATE__RSVD29_POS)
#define PRESENT_STATE__RSVD29_SET(x)                (((x) & 0x7) << PRESENT_STATE__RSVD29_POS)
#define PRESENT_STATE__RSVD29_CLEAR                 (~PRESENT_STATE__RSVD29_MASK)
#define PRESENT_STATE__RSVD29_RESET                 0x0

/* Field CONTROLLER_IDLE definitions */
#define PRESENT_STATE__CONTROLLER_IDLE_POS          28
#define PRESENT_STATE__CONTROLLER_IDLE_WIDTH        1
#define PRESENT_STATE__CONTROLLER_IDLE_MASK         (0x1 << PRESENT_STATE__CONTROLLER_IDLE_POS)
#define PRESENT_STATE__CONTROLLER_IDLE_SET(x)       (((x) & 0x1) <<     \
                                                    PRESENT_STATE__CONTROLLER_IDLE_POS)
#define PRESENT_STATE__CONTROLLER_IDLE_CLEAR        (~PRESENT_STATE__CONTROLLER_IDLE_MASK)
#define PRESENT_STATE__CONTROLLER_IDLE_RESET        0x1

/* Field CMD_TID definitions */
#define PRESENT_STATE__CMD_TID_POS                  24
#define PRESENT_STATE__CMD_TID_WIDTH                4
#define PRESENT_STATE__CMD_TID_MASK                 (0xf << PRESENT_STATE__CMD_TID_POS)
#define PRESENT_STATE__CMD_TID_SET(x)               (((x) & 0xf) << PRESENT_STATE__CMD_TID_POS)
#define PRESENT_STATE__CMD_TID_CLEAR                (~PRESENT_STATE__CMD_TID_MASK)
#define PRESENT_STATE__CMD_TID_RESET                0x0

/* Field  definitions */
#define PRESENT_STATE__RSVD22_POS                   22
#define PRESENT_STATE__RSVD22_WIDTH                 2
#define PRESENT_STATE__RSVD22_MASK                  (0x3 << PRESENT_STATE__RSVD22_POS)
#define PRESENT_STATE__RSVD22_SET(x)                (((x) & 0x3) << PRESENT_STATE__RSVD22_POS)
#define PRESENT_STATE__RSVD22_CLEAR                 (~PRESENT_STATE__RSVD22_MASK)
#define PRESENT_STATE__RSVD22_RESET                 0x0

/* Field CM_TFR_ST_STS definitions */
#define PRESENT_STATE__CM_TFR_ST_STS_POS            16
#define PRESENT_STATE__CM_TFR_ST_STS_WIDTH          6
#define PRESENT_STATE__CM_TFR_ST_STS_MASK           (0x3f << PRESENT_STATE__CM_TFR_ST_STS_POS)
#define PRESENT_STATE__CM_TFR_ST_STS_SET(x)         (((x) & 0x3f) <<    \
                                                    PRESENT_STATE__CM_TFR_ST_STS_POS)
#define PRESENT_STATE__CM_TFR_ST_STS_CLEAR          (~PRESENT_STATE__CM_TFR_ST_STS_MASK)
#define PRESENT_STATE__CM_TFR_ST_STS_RESET          0x0

/* Field  definitions */
#define PRESENT_STATE__RSVD14_POS                   14
#define PRESENT_STATE__RSVD14_WIDTH                 2
#define PRESENT_STATE__RSVD14_MASK                  (0x3 << PRESENT_STATE__RSVD14_POS)
#define PRESENT_STATE__RSVD14_SET(x)                (((x) & 0x3) << PRESENT_STATE__RSVD14_POS)
#define PRESENT_STATE__RSVD14_CLEAR                 (~PRESENT_STATE__RSVD14_MASK)
#define PRESENT_STATE__RSVD14_RESET                 0x0

/* Field CM_TFR_STS definitions */
#define PRESENT_STATE__CM_TFR_STS_POS               8
#define PRESENT_STATE__CM_TFR_STS_WIDTH             6
#define PRESENT_STATE__CM_TFR_STS_MASK              (0x3f << PRESENT_STATE__CM_TFR_STS_POS)
#define PRESENT_STATE__CM_TFR_STS_SET(x)            (((x) & 0x3f) <<    \
                                                    PRESENT_STATE__CM_TFR_STS_POS)
#define PRESENT_STATE__CM_TFR_STS_CLEAR             (~PRESENT_STATE__CM_TFR_STS_MASK)
#define PRESENT_STATE__CM_TFR_STS_RESET             0x0

/* Field  definitions */
#define PRESENT_STATE__RSVD3_POS                    3
#define PRESENT_STATE__RSVD3_WIDTH                  5
#define PRESENT_STATE__RSVD3_MASK                   (0x1f << PRESENT_STATE__RSVD3_POS)
#define PRESENT_STATE__RSVD3_SET(x)                 (((x) & 0x1f) << PRESENT_STATE__RSVD3_POS)
#define PRESENT_STATE__RSVD3_CLEAR                  (~PRESENT_STATE__RSVD3_MASK)
#define PRESENT_STATE__RSVD3_RESET                  0x0

/* Field CURRENT_MASTER definitions */
#define PRESENT_STATE__CURRENT_MASTER_POS           2
#define PRESENT_STATE__CURRENT_MASTER_WIDTH         1
#define PRESENT_STATE__CURRENT_MASTER_MASK          (0x1 << PRESENT_STATE__CURRENT_MASTER_POS)
#define PRESENT_STATE__CURRENT_MASTER_SET(x)        (((x) & 0x1) <<   \
                                                    PRESENT_STATE__CURRENT_MASTER_POS)
#define PRESENT_STATE__CURRENT_MASTER_CLEAR         (~PRESENT_STATE__CURRENT_MASTER_MASK)
#define PRESENT_STATE__CURRENT_MASTER_RESET         0x1

/* Field SDA_LINE_SIGNAL_LEVEL definitions */
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS    1
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_WIDTH  1
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_MASK   (0x1 << PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS)
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_SET(x) (((x) & 0x1) <<   \
                                                    PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS)
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_CLEAR  (~PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_MASK)
#define PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_RESET  0x1

/* Field SCL_LINE_SIGNAL_LEVEL definitions */
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS    0
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_WIDTH  1
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_MASK   (0x1 << PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS)
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_SET(x) (((x) & 0x1) <<   \
                                                    PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS)
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_CLEAR  (~PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_MASK)
#define PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_RESET  0x1


/* Register CCC_DEVICE_STATUS */
#define CCC_DEVICE_STATUS_OFFSET                    0x58
#define CCC_DEVICE_STATUS_SIZE                      32
#define CCC_DEVICE_STATUS_RESET                     0x0

/* Fields for register CCC_DEVICE_STATUS */

/* Field  definitions */
#define CCC_DEVICE_STATUS__RSVD14_POS               14
#define CCC_DEVICE_STATUS__RSVD14_WIDTH             18
#define CCC_DEVICE_STATUS__RSVD14_MASK              (0x3ffff << CCC_DEVICE_STATUS__RSVD14_POS)
#define CCC_DEVICE_STATUS__RSVD14_SET(x)            (((x) & 0x3ffff) << CCC_DEVICE_STATUS__RSVD14_POS)
#define CCC_DEVICE_STATUS__RSVD14_CLEAR             (~CCC_DEVICE_STATUS__RSVD14_MASK)
#define CCC_DEVICE_STATUS__RSVD14_RESET             0x0

/* Field FRAME_ERROR definitions */
#define CCC_DEVICE_STATUS__FRAME_ERROR_POS          13
#define CCC_DEVICE_STATUS__FRAME_ERROR_WIDTH        1
#define CCC_DEVICE_STATUS__FRAME_ERROR_MASK         (0x1 << CCC_DEVICE_STATUS__FRAME_ERROR_POS)
#define CCC_DEVICE_STATUS__FRAME_ERROR_SET(x)       (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__FRAME_ERROR_POS)
#define CCC_DEVICE_STATUS__FRAME_ERROR_CLEAR        (~CCC_DEVICE_STATUS__FRAME_ERROR_MASK)
#define CCC_DEVICE_STATUS__FRAME_ERROR_RESET        0x0

/* Field BUFFER_NOT_AVAIL definitions */
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS     12
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_WIDTH   1
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_MASK    (0x1 << CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS)
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_SET(x)  (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS)
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_CLEAR   (~CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_MASK)
#define CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_RESET   0x0

/* Field DATA_NOT_READY definitions */
#define CCC_DEVICE_STATUS__DATA_NOT_READY_POS       11
#define CCC_DEVICE_STATUS__DATA_NOT_READY_WIDTH     1
#define CCC_DEVICE_STATUS__DATA_NOT_READY_MASK      (0x1 << CCC_DEVICE_STATUS__DATA_NOT_READY_POS)
#define CCC_DEVICE_STATUS__DATA_NOT_READY_SET(x)    (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__DATA_NOT_READY_POS)
#define CCC_DEVICE_STATUS__DATA_NOT_READY_CLEAR     (~CCC_DEVICE_STATUS__DATA_NOT_READY_MASK)
#define CCC_DEVICE_STATUS__DATA_NOT_READY_RESET     0x0

/* Field OVERFLOW_ERR definitions */
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_POS         10
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_WIDTH       1
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_MASK        (0x1 << CCC_DEVICE_STATUS__OVERFLOW_ERR_POS)
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_SET(x)      (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__OVERFLOW_ERR_POS)
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_CLEAR       (~CCC_DEVICE_STATUS__OVERFLOW_ERR_MASK)
#define CCC_DEVICE_STATUS__OVERFLOW_ERR_RESET       0x0

/* Field SLAVE_BUSY definitions */
#define CCC_DEVICE_STATUS__SLAVE_BUSY_POS           9
#define CCC_DEVICE_STATUS__SLAVE_BUSY_WIDTH         1
#define CCC_DEVICE_STATUS__SLAVE_BUSY_MASK          (0x1 << CCC_DEVICE_STATUS__SLAVE_BUSY_POS)
#define CCC_DEVICE_STATUS__SLAVE_BUSY_SET(x)        (((x) & 0x1) << CCC_DEVICE_STATUS__SLAVE_BUSY_POS)
#define CCC_DEVICE_STATUS__SLAVE_BUSY_CLEAR         (~CCC_DEVICE_STATUS__SLAVE_BUSY_MASK)
#define CCC_DEVICE_STATUS__SLAVE_BUSY_RESET         0x0

/* Field UNDERFLOW_ERR definitions */
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS        8
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_WIDTH      1
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_MASK       (0x1 << CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS)
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_SET(x)     (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS)
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_CLEAR      (~CCC_DEVICE_STATUS__UNDERFLOW_ERR_MASK)
#define CCC_DEVICE_STATUS__UNDERFLOW_ERR_RESET      0x0

/* Field ACTIVITY_MODE definitions */
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_POS        6
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_WIDTH      2
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_MASK       (0x3 << CCC_DEVICE_STATUS__ACTIVITY_MODE_POS)
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_SET(x)     (((x) & 0x3) <<    \
                                                    CCC_DEVICE_STATUS__ACTIVITY_MODE_POS)
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_CLEAR      (~CCC_DEVICE_STATUS__ACTIVITY_MODE_MASK)
#define CCC_DEVICE_STATUS__ACTIVITY_MODE_RESET      0x0

/* Field PROTOCOL_ERR definitions */
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_POS         5
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_WIDTH       1
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_MASK        (0x1 << CCC_DEVICE_STATUS__PROTOCOL_ERR_POS)
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_SET(x)      (((x) & 0x1) <<    \
                                                    CCC_DEVICE_STATUS__PROTOCOL_ERR_POS)
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_CLEAR       (~CCC_DEVICE_STATUS__PROTOCOL_ERR_MASK)
#define CCC_DEVICE_STATUS__PROTOCOL_ERR_RESET       0x0

/* Field  definitions */
#define CCC_DEVICE_STATUS__RSVD4_POS                4
#define CCC_DEVICE_STATUS__RSVD4_WIDTH              1
#define CCC_DEVICE_STATUS__RSVD4_MASK               (0x1 << CCC_DEVICE_STATUS__RSVD4_POS)
#define CCC_DEVICE_STATUS__RSVD4_SET(x)             (((x) & 0x1) << CCC_DEVICE_STATUS__RSVD4_POS)
#define CCC_DEVICE_STATUS__RSVD4_CLEAR              (~CCC_DEVICE_STATUS__RSVD4_MASK)
#define CCC_DEVICE_STATUS__RSVD4_RESET              0x0

/* Field PENDING_INTR definitions */
#define CCC_DEVICE_STATUS__PENDING_INTR_POS         0
#define CCC_DEVICE_STATUS__PENDING_INTR_WIDTH       4
#define CCC_DEVICE_STATUS__PENDING_INTR_MASK        (0xf << CCC_DEVICE_STATUS__PENDING_INTR_POS)
#define CCC_DEVICE_STATUS__PENDING_INTR_SET(x)      (((x) & 0xf) <<    \
                                                    CCC_DEVICE_STATUS__PENDING_INTR_POS)
#define CCC_DEVICE_STATUS__PENDING_INTR_CLEAR       (~CCC_DEVICE_STATUS__PENDING_INTR_MASK)
#define CCC_DEVICE_STATUS__PENDING_INTR_RESET       0x0


/* Register DEVICE_ADDR_TABLE_POINTER */
#define DEVICE_ADDR_TABLE_POINTER_OFFSET            0x5c
#define DEVICE_ADDR_TABLE_POINTER_SIZE              32
#define DEVICE_ADDR_TABLE_POINTER_RESET             0x0

/* Fields for register DEVICE_ADDR_TABLE_POINTER */

/* Field DEV_ADDR_TABLE_DEPTH definitions */
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS    16
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_WIDTH  16
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_MASK   (0xffff <<          \
                                                DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS)
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_SET(x) (((x) & 0xffff) <<  \
                                                DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS)
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_CLEAR                      \
                                                (~DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_MASK)
#define DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_RESET  0x4

/* Field P_DEV_ADDR_TABLE_START_ADDR definitions */
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS    0
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_WIDTH  16
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_MASK   (0xffff <<         \
                                        DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS)
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_SET(x) (((x) & 0xffff) <<  \
                                        DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS)
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_CLEAR                      \
                                        (~DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_MASK)
#define DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_RESET  0x240


/* Register DEV_CHAR_TABLE_POINTER */
#define DEV_CHAR_TABLE_POINTER_OFFSET               0x60
#define DEV_CHAR_TABLE_POINTER_SIZE                 32
#define DEV_CHAR_TABLE_POINTER_RESET                0x0

/* Fields for register DEV_CHAR_TABLE_POINTER */

/* Field  definitions */
#define DEV_CHAR_TABLE_POINTER___POS                21
#define DEV_CHAR_TABLE_POINTER___WIDTH              11
#define DEV_CHAR_TABLE_POINTER___MASK               (0x7ff << DEV_CHAR_TABLE_POINTER___POS)
#define DEV_CHAR_TABLE_POINTER___SET(x)             (((x) & 0x7ff) << DEV_CHAR_TABLE_POINTER___POS)
#define DEV_CHAR_TABLE_POINTER___CLEAR              (~DEV_CHAR_TABLE_POINTER___MASK)
#define DEV_CHAR_TABLE_POINTER___RESET              0x0

/* Field PRESENT_DEV_CHAR_TABLE_INDX definitions */
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS    19
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_WIDTH  2
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_MASK   (0x3 <<         \
                                        DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS)
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_SET(x) (((x) & 0x3) << \
                                        DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS)
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_CLEAR                  \
                                        (~DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_MASK)
#define DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_RESET  0x0

/* Field DEV_CHAR_TABLE_DEPTH definitions */
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS    12
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_WIDTH  7
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_MASK   (0x7f <<               \
                                            DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS)
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_SET(x) (((x) & 0x7f) <<       \
                                            DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS)
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_CLEAR                         \
                                            (~DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_MASK)
#define DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_RESET  0x10

/* Field P_DEV_CHAR_TABLE_START_ADDR definitions */
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS     0
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_WIDTH   12
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_MASK    (0xfff <<          \
                                        DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS)
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_SET(x)  (((x) & 0xfff) <<  \
                                        DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS)
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_CLEAR                      \
                                        (~DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_MASK)
#define DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_RESET   0x200


/* Register VENDOR_SPECIFIC_REG_POINTER */
#define VENDOR_SPECIFIC_REG_POINTER_OFFSET          0x6c
#define VENDOR_SPECIFIC_REG_POINTER_SIZE            32
#define VENDOR_SPECIFIC_REG_POINTER_RESET           0x0

/* Fields for register VENDOR_SPECIFIC_REG_POINTER */

/* Field  definitions */
#define VENDOR_SPECIFIC_REG_POINTER___POS           16
#define VENDOR_SPECIFIC_REG_POINTER___WIDTH         16
#define VENDOR_SPECIFIC_REG_POINTER___MASK          (0xffff << VENDOR_SPECIFIC_REG_POINTER___POS)
#define VENDOR_SPECIFIC_REG_POINTER___SET(x)        (((x) & 0xffff) <<           \
                                                    VENDOR_SPECIFIC_REG_POINTER___POS)
#define VENDOR_SPECIFIC_REG_POINTER___CLEAR         (~VENDOR_SPECIFIC_REG_POINTER___MASK)
#define VENDOR_SPECIFIC_REG_POINTER___RESET         0x0

/* Field P_VENDOR_REG_START_ADDR definitions */
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS    0
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_WIDTH  16
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_MASK   (0xffff <<            \
                                        VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS)
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_SET(x) (((x) & 0xffff) <<    \
                                        VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS)
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_CLEAR                        \
                                        (~VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_MASK)
#define VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_RESET  0xb0


/* Register SLV_MIPI_ID_VALUE */
#define SLV_MIPI_ID_VALUE_OFFSET                    0x70
#define SLV_MIPI_ID_VALUE_SIZE                      32
#define SLV_MIPI_ID_VALUE_RESET                     0x0

/* Fields for register SLV_MIPI_ID_VALUE */

/* Field  definitions */
#define SLV_MIPI_ID_VALUE___POS                     16
#define SLV_MIPI_ID_VALUE___WIDTH                   16
#define SLV_MIPI_ID_VALUE___MASK                    (0xffff << SLV_MIPI_ID_VALUE___POS)
#define SLV_MIPI_ID_VALUE___SET(x)                  (((x) & 0xffff) << SLV_MIPI_ID_VALUE___POS)
#define SLV_MIPI_ID_VALUE___CLEAR                   (~SLV_MIPI_ID_VALUE___MASK)
#define SLV_MIPI_ID_VALUE___RESET                   0x0

/* Field SLV_MIPI_MFG_ID definitions */
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS      1
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_WIDTH    15
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_MASK     (0x7fff <<         \
                                                    SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS)
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_SET(x)   (((x) & 0x7fff) << \
                                                    SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS)
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_CLEAR    (~SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_MASK)
#define SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_RESET    0x0

/* Field SLV_PROV_ID_SEL definitions */
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS      0
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_WIDTH    1
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_MASK     (0x1 << SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS)
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_SET(x)   (((x) & 0x1) <<   \
                                                    SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS)
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_CLEAR    (~SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_MASK)
#define SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_RESET    0x0


/* Register SLV_PID_VALUE */
#define SLV_PID_VALUE_OFFSET                        0x74
#define SLV_PID_VALUE_SIZE                          32
#define SLV_PID_VALUE_RESET                         0x0

/* Fields for register SLV_PID_VALUE */

/* Field SLV_PART_ID definitions */
#define SLV_PID_VALUE__SLV_PART_ID_POS              16
#define SLV_PID_VALUE__SLV_PART_ID_WIDTH            16
#define SLV_PID_VALUE__SLV_PART_ID_MASK             (0xffff << SLV_PID_VALUE__SLV_PART_ID_POS)
#define SLV_PID_VALUE__SLV_PART_ID_SET(x)           (((x) & 0xffff) << SLV_PID_VALUE__SLV_PART_ID_POS)
#define SLV_PID_VALUE__SLV_PART_ID_CLEAR            (~SLV_PID_VALUE__SLV_PART_ID_MASK)
#define SLV_PID_VALUE__SLV_PART_ID_RESET            0x0

/* Field SLV_INST_ID definitions */
#define SLV_PID_VALUE__SLV_INST_ID_POS              12
#define SLV_PID_VALUE__SLV_INST_ID_WIDTH            4
#define SLV_PID_VALUE__SLV_INST_ID_MASK             (0xf << SLV_PID_VALUE__SLV_INST_ID_POS)
#define SLV_PID_VALUE__SLV_INST_ID_SET(x)           (((x) & 0xf) << SLV_PID_VALUE__SLV_INST_ID_POS)
#define SLV_PID_VALUE__SLV_INST_ID_CLEAR            (~SLV_PID_VALUE__SLV_INST_ID_MASK)
#define SLV_PID_VALUE__SLV_INST_ID_RESET            0x0

/* Field SLV_PID_DCR definitions */
#define SLV_PID_VALUE__SLV_PID_DCR_POS              0
#define SLV_PID_VALUE__SLV_PID_DCR_WIDTH            12
#define SLV_PID_VALUE__SLV_PID_DCR_MASK             (0xfff << SLV_PID_VALUE__SLV_PID_DCR_POS)
#define SLV_PID_VALUE__SLV_PID_DCR_SET(x)           (((x) & 0xfff) << SLV_PID_VALUE__SLV_PID_DCR_POS)
#define SLV_PID_VALUE__SLV_PID_DCR_CLEAR            (~SLV_PID_VALUE__SLV_PID_DCR_MASK)
#define SLV_PID_VALUE__SLV_PID_DCR_RESET            0x0


/* Register SLV_CHAR_CTRL */
#define SLV_CHAR_CTRL_OFFSET                        0x78
#define SLV_CHAR_CTRL_SIZE                          32
#define SLV_CHAR_CTRL_RESET                         0x0

/* Fields for register SLV_CHAR_CTRL */

/* Field  definitions */
#define SLV_CHAR_CTRL___POS                         24
#define SLV_CHAR_CTRL___WIDTH                       8
#define SLV_CHAR_CTRL___MASK                        (0xff << SLV_CHAR_CTRL___POS)
#define SLV_CHAR_CTRL___SET(x)                      (((x) & 0xff) << SLV_CHAR_CTRL___POS)
#define SLV_CHAR_CTRL___CLEAR                       (~SLV_CHAR_CTRL___MASK)
#define SLV_CHAR_CTRL___RESET                       0x0

/* Field HDR_CAP definitions */
#define SLV_CHAR_CTRL__HDR_CAP_POS                  16
#define SLV_CHAR_CTRL__HDR_CAP_WIDTH                8
#define SLV_CHAR_CTRL__HDR_CAP_MASK                 (0xff << SLV_CHAR_CTRL__HDR_CAP_POS)
#define SLV_CHAR_CTRL__HDR_CAP_SET(x)               (((x) & 0xff) << SLV_CHAR_CTRL__HDR_CAP_POS)
#define SLV_CHAR_CTRL__HDR_CAP_CLEAR                (~SLV_CHAR_CTRL__HDR_CAP_MASK)
#define SLV_CHAR_CTRL__HDR_CAP_RESET                0x1

/* Field DCR definitions */
#define SLV_CHAR_CTRL__DCR_POS                      8
#define SLV_CHAR_CTRL__DCR_WIDTH                    8
#define SLV_CHAR_CTRL__DCR_MASK                     (0xff << SLV_CHAR_CTRL__DCR_POS)
#define SLV_CHAR_CTRL__DCR_SET(x)                   (((x) & 0xff) << SLV_CHAR_CTRL__DCR_POS)
#define SLV_CHAR_CTRL__DCR_CLEAR                    (~SLV_CHAR_CTRL__DCR_MASK)
#define SLV_CHAR_CTRL__DCR_RESET                    0x0

/* Field DEVICE_ROLE definitions */
#define SLV_CHAR_CTRL__DEVICE_ROLE_POS              6
#define SLV_CHAR_CTRL__DEVICE_ROLE_WIDTH            2
#define SLV_CHAR_CTRL__DEVICE_ROLE_MASK             (0x3 << SLV_CHAR_CTRL__DEVICE_ROLE_POS)
#define SLV_CHAR_CTRL__DEVICE_ROLE_SET(x)           (((x) & 0x3) << SLV_CHAR_CTRL__DEVICE_ROLE_POS)
#define SLV_CHAR_CTRL__DEVICE_ROLE_CLEAR            (~SLV_CHAR_CTRL__DEVICE_ROLE_MASK)
#define SLV_CHAR_CTRL__DEVICE_ROLE_RESET            0x1

/* Field HDR_CAPABLE definitions */
#define SLV_CHAR_CTRL__HDR_CAPABLE_POS              5
#define SLV_CHAR_CTRL__HDR_CAPABLE_WIDTH            1
#define SLV_CHAR_CTRL__HDR_CAPABLE_MASK             (0x1 << SLV_CHAR_CTRL__HDR_CAPABLE_POS)
#define SLV_CHAR_CTRL__HDR_CAPABLE_SET(x)           (((x) & 0x1) << SLV_CHAR_CTRL__HDR_CAPABLE_POS)
#define SLV_CHAR_CTRL__HDR_CAPABLE_CLEAR            (~SLV_CHAR_CTRL__HDR_CAPABLE_MASK)
#define SLV_CHAR_CTRL__HDR_CAPABLE_RESET            0x1

/* Field BRIDGE_IDENTIFIER definitions */
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS        4
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_WIDTH      1
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_MASK       (0x1 << SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS)
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_SET(x)     (((x) & 0x1) <<      \
                                                    SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS)
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_CLEAR      (~SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_MASK)
#define SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_RESET      0x0

/* Field OFFLINE_CAPABLE definitions */
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS          3
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_WIDTH        1
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_MASK         (0x1 << SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS)
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_SET(x)       (((x) & 0x1) <<      \
                                                    SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS)
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_CLEAR        (~SLV_CHAR_CTRL__OFFLINE_CAPABLE_MASK)
#define SLV_CHAR_CTRL__OFFLINE_CAPABLE_RESET        0x0

/* Field IBI_PAYLOAD definitions */
#define SLV_CHAR_CTRL__IBI_PAYLOAD_POS              2
#define SLV_CHAR_CTRL__IBI_PAYLOAD_WIDTH            1
#define SLV_CHAR_CTRL__IBI_PAYLOAD_MASK             (0x1 << SLV_CHAR_CTRL__IBI_PAYLOAD_POS)
#define SLV_CHAR_CTRL__IBI_PAYLOAD_SET(x)           (((x) & 0x1) << SLV_CHAR_CTRL__IBI_PAYLOAD_POS)
#define SLV_CHAR_CTRL__IBI_PAYLOAD_CLEAR            (~SLV_CHAR_CTRL__IBI_PAYLOAD_MASK)
#define SLV_CHAR_CTRL__IBI_PAYLOAD_RESET            0x1

/* Field IBI_REQUEST_CAPABLE definitions */
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS      1
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_WIDTH    1
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_MASK     (0x1 <<              \
                                                    SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS)
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_SET(x)   (((x) & 0x1) <<      \
                                                    SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS)
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_CLEAR    (~SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_MASK)
#define SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_RESET    0x1

/* Field MAX_DATA_SPEED_LIMIT definitions */
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS     0
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_WIDTH   1
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_MASK    (0x1 <<              \
                                                    SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS)
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_SET(x)  (((x) & 0x1) <<      \
                                                    SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS)
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_CLEAR   (~SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_MASK)
#define SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_RESET   0x1


/* Register SLV_MAX_LEN */
#define SLV_MAX_LEN_OFFSET                          0x7c
#define SLV_MAX_LEN_SIZE                            32
#define SLV_MAX_LEN_RESET                           0x0

/* Fields for register SLV_MAX_LEN */

/* Field MRL definitions */
#define SLV_MAX_LEN__MRL_POS                        16
#define SLV_MAX_LEN__MRL_WIDTH                      16
#define SLV_MAX_LEN__MRL_MASK                       (0xffff << SLV_MAX_LEN__MRL_POS)
#define SLV_MAX_LEN__MRL_SET(x)                     (((x) & 0xffff) << SLV_MAX_LEN__MRL_POS)
#define SLV_MAX_LEN__MRL_CLEAR                      (~SLV_MAX_LEN__MRL_MASK)
#define SLV_MAX_LEN__MRL_RESET                      0xff

/* Field MWL definitions */
#define SLV_MAX_LEN__MWL_POS                        0
#define SLV_MAX_LEN__MWL_WIDTH                      16
#define SLV_MAX_LEN__MWL_MASK                       (0xffff << SLV_MAX_LEN__MWL_POS)
#define SLV_MAX_LEN__MWL_SET(x)                     (((x) & 0xffff) << SLV_MAX_LEN__MWL_POS)
#define SLV_MAX_LEN__MWL_CLEAR                      (~SLV_MAX_LEN__MWL_MASK)
#define SLV_MAX_LEN__MWL_RESET                      0xff


/* Register MAX_READ_TURNAROUND */
#define MAX_READ_TURNAROUND_OFFSET                  0x80
#define MAX_READ_TURNAROUND_SIZE                    32
#define MAX_READ_TURNAROUND_RESET                   0x0

/* Fields for register MAX_READ_TURNAROUND */

/* Field RSVD_MAX_READ_TURNAROUND_31_24 definitions */
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_POS    24
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_WIDTH  8
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_MASK   (0xff <<         \
                                        MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_POS)
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_SET(x) (((x) & 0xff) << \
                                        MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_POS)
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_CLEAR                   \
                                        (~MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_MASK)
#define MAX_READ_TURNAROUND__RSVD_MAX_READ_TURNAROUND_31_24_RESET  0x0

/* Field MXDS_MAX_RD_TURN definitions */
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS    0
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_WIDTH  24
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_MASK   (0xffffff <<            \
                                                    MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS)
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_SET(x) (((x) & 0xffffff) <<    \
                                                    MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS)
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_CLEAR  (~MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_MASK)
#define MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_RESET  0x0


/* Register MAX_DATA_SPEED */
#define MAX_DATA_SPEED_OFFSET                       0x84
#define MAX_DATA_SPEED_SIZE                         32
#define MAX_DATA_SPEED_RESET                        0x0

/* Fields for register MAX_DATA_SPEED */

/* Field  definitions */
#define MAX_DATA_SPEED__RSVD19_POS                  19
#define MAX_DATA_SPEED__RSVD19_WIDTH                13
#define MAX_DATA_SPEED__RSVD19_MASK                 (0x1fff << MAX_DATA_SPEED__RSVD19_POS)
#define MAX_DATA_SPEED__RSVD19_SET(x)               (((x) & 0x1fff) << MAX_DATA_SPEED__RSVD19_POS)
#define MAX_DATA_SPEED__RSVD19_CLEAR                (~MAX_DATA_SPEED__RSVD19_MASK)
#define MAX_DATA_SPEED__RSVD19_RESET                0x0

/* Field MXDS_CLK_DATA_TURN definitions */
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS      16
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_WIDTH    3
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_MASK     (0x7 <<             \
                                                    MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS)
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_SET(x)   (((x) & 0x7) <<     \
                                                    MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS)
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_CLEAR    (~MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_MASK)
#define MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_RESET    0x0

/* Field  definitions */
#define MAX_DATA_SPEED__RSVD11_POS                  11
#define MAX_DATA_SPEED__RSVD11_WIDTH                5
#define MAX_DATA_SPEED__RSVD11_MASK                 (0x1f << MAX_DATA_SPEED__RSVD11_POS)
#define MAX_DATA_SPEED__RSVD11_SET(x)               (((x) & 0x1f) << MAX_DATA_SPEED__RSVD11_POS)
#define MAX_DATA_SPEED__RSVD11_CLEAR                (~MAX_DATA_SPEED__RSVD11_MASK)
#define MAX_DATA_SPEED__RSVD11_RESET                0x0

/* Field MXDS_MAX_RD_SPEED definitions */
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS       8
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_WIDTH     3
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_MASK      (0x7 << MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS)
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_SET(x)    (((x) & 0x7) <<     \
                                                    MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS)
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_CLEAR     (~MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_MASK)
#define MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_RESET     0x0

/* Field  definitions */
#define MAX_DATA_SPEED__RSVD3_POS                   3
#define MAX_DATA_SPEED__RSVD3_WIDTH                 5
#define MAX_DATA_SPEED__RSVD3_MASK                  (0x1f << MAX_DATA_SPEED__RSVD3_POS)
#define MAX_DATA_SPEED__RSVD3_SET(x)                (((x) & 0x1f) << MAX_DATA_SPEED__RSVD3_POS)
#define MAX_DATA_SPEED__RSVD3_CLEAR                 (~MAX_DATA_SPEED__RSVD3_MASK)
#define MAX_DATA_SPEED__RSVD3_RESET                 0x0

/* Field MXDS_MAX_WR_SPEED definitions */
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS       0
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_WIDTH     3
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_MASK      (0x7 << MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS)
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_SET(x)    (((x) & 0x7) <<     \
                                                    MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS)
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_CLEAR     (~MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_MASK)
#define MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_RESET     0x0


/* Register SLV_INTR_REQ */
#define SLV_INTR_REQ_OFFSET                         0x8c
#define SLV_INTR_REQ_SIZE                           32
#define SLV_INTR_REQ_RESET                          0x0

/* Fields for register SLV_INTR_REQ */

/* Field  definitions */
#define SLV_INTR_REQ__RSVD24_POS                    24
#define SLV_INTR_REQ__RSVD24_WIDTH                  8
#define SLV_INTR_REQ__RSVD24_MASK                   (0xff << SLV_INTR_REQ__RSVD24_POS)
#define SLV_INTR_REQ__RSVD24_SET(x)                 (((x) & 0xff) << SLV_INTR_REQ__RSVD24_POS)
#define SLV_INTR_REQ__RSVD24_CLEAR                  (~SLV_INTR_REQ__RSVD24_MASK)
#define SLV_INTR_REQ__RSVD24_RESET                  0x0

/* Field SIR_DATA_LENGTH definitions */
#define SLV_INTR_REQ__SIR_DATA_LENGTH_POS           16
#define SLV_INTR_REQ__SIR_DATA_LENGTH_WIDTH         8
#define SLV_INTR_REQ__SIR_DATA_LENGTH_MASK          (0xff << SLV_INTR_REQ__SIR_DATA_LENGTH_POS)
#define SLV_INTR_REQ__SIR_DATA_LENGTH_SET(x)        (((x) & 0xff) <<    \
                                                    SLV_INTR_REQ__SIR_DATA_LENGTH_POS)
#define SLV_INTR_REQ__SIR_DATA_LENGTH_CLEAR         (~SLV_INTR_REQ__SIR_DATA_LENGTH_MASK)
#define SLV_INTR_REQ__SIR_DATA_LENGTH_RESET         0x0

/* Field MDB definitions */
#define SLV_INTR_REQ__MDB_POS                       8
#define SLV_INTR_REQ__MDB_WIDTH                     8
#define SLV_INTR_REQ__MDB_MASK                      (0xff << SLV_INTR_REQ__MDB_POS)
#define SLV_INTR_REQ__MDB_SET(x)                    (((x) & 0xff) << SLV_INTR_REQ__MDB_POS)
#define SLV_INTR_REQ__MDB_CLEAR                     (~SLV_INTR_REQ__MDB_MASK)
#define SLV_INTR_REQ__MDB_RESET                     0x0

/* Field  definitions */
#define SLV_INTR_REQ__RSVD4_POS                     4
#define SLV_INTR_REQ__RSVD4_WIDTH                   4
#define SLV_INTR_REQ__RSVD4_MASK                    (0xf << SLV_INTR_REQ__RSVD4_POS)
#define SLV_INTR_REQ__RSVD4_SET(x)                  (((x) & 0xf) << SLV_INTR_REQ__RSVD4_POS)
#define SLV_INTR_REQ__RSVD4_CLEAR                   (~SLV_INTR_REQ__RSVD4_MASK)
#define SLV_INTR_REQ__RSVD4_RESET                   0x0

/* Field MR definitions */
#define SLV_INTR_REQ__MR_POS                        3
#define SLV_INTR_REQ__MR_WIDTH                      1
#define SLV_INTR_REQ__MR_MASK                       (0x1 << SLV_INTR_REQ__MR_POS)
#define SLV_INTR_REQ__MR_SET(x)                     (((x) & 0x1) << SLV_INTR_REQ__MR_POS)
#define SLV_INTR_REQ__MR_CLEAR                      (~SLV_INTR_REQ__MR_MASK)
#define SLV_INTR_REQ__MR_RESET                      0x0

/* Field SIR_CTRL definitions */
#define SLV_INTR_REQ__SIR_CTRL_POS                  1
#define SLV_INTR_REQ__SIR_CTRL_WIDTH                2
#define SLV_INTR_REQ__SIR_CTRL_MASK                 (0x3 << SLV_INTR_REQ__SIR_CTRL_POS)
#define SLV_INTR_REQ__SIR_CTRL_SET(x)               (((x) & 0x3) << SLV_INTR_REQ__SIR_CTRL_POS)
#define SLV_INTR_REQ__SIR_CTRL_CLEAR                (~SLV_INTR_REQ__SIR_CTRL_MASK)
#define SLV_INTR_REQ__SIR_CTRL_RESET                0x0

/* Field SIR definitions */
#define SLV_INTR_REQ__SIR_POS                       0
#define SLV_INTR_REQ__SIR_WIDTH                     1
#define SLV_INTR_REQ__SIR_MASK                      (0x1 << SLV_INTR_REQ__SIR_POS)
#define SLV_INTR_REQ__SIR_SET(x)                    (((x) & 0x1) << SLV_INTR_REQ__SIR_POS)
#define SLV_INTR_REQ__SIR_CLEAR                     (~SLV_INTR_REQ__SIR_MASK)
#define SLV_INTR_REQ__SIR_RESET                     0x0


/* Register SLV_SIR_DATA */
#define SLV_SIR_DATA_OFFSET                         0x94
#define SLV_SIR_DATA_SIZE                           32
#define SLV_SIR_DATA_RESET                          0x0

/* Fields for register SLV_SIR_DATA */

/* Field SIR_DATA_BYTE3 definitions */
#define SLV_SIR_DATA__SIR_DATA_BYTE3_POS            24
#define SLV_SIR_DATA__SIR_DATA_BYTE3_WIDTH          8
#define SLV_SIR_DATA__SIR_DATA_BYTE3_MASK           (0xff << SLV_SIR_DATA__SIR_DATA_BYTE3_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE3_SET(x)         (((x) & 0xff) <<     \
                                                    SLV_SIR_DATA__SIR_DATA_BYTE3_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE3_CLEAR          (~SLV_SIR_DATA__SIR_DATA_BYTE3_MASK)
#define SLV_SIR_DATA__SIR_DATA_BYTE3_RESET          0x0

/* Field SIR_DATA_BYTE2 definitions */
#define SLV_SIR_DATA__SIR_DATA_BYTE2_POS            16
#define SLV_SIR_DATA__SIR_DATA_BYTE2_WIDTH          8
#define SLV_SIR_DATA__SIR_DATA_BYTE2_MASK           (0xff << SLV_SIR_DATA__SIR_DATA_BYTE2_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE2_SET(x)         (((x) & 0xff) <<      \
                                                    SLV_SIR_DATA__SIR_DATA_BYTE2_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE2_CLEAR          (~SLV_SIR_DATA__SIR_DATA_BYTE2_MASK)
#define SLV_SIR_DATA__SIR_DATA_BYTE2_RESET          0x0

/* Field SIR_DATA_BYTE1 definitions */
#define SLV_SIR_DATA__SIR_DATA_BYTE1_POS            8
#define SLV_SIR_DATA__SIR_DATA_BYTE1_WIDTH          8
#define SLV_SIR_DATA__SIR_DATA_BYTE1_MASK           (0xff << SLV_SIR_DATA__SIR_DATA_BYTE1_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE1_SET(x)         (((x) & 0xff) <<      \
                                                    SLV_SIR_DATA__SIR_DATA_BYTE1_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE1_CLEAR          (~SLV_SIR_DATA__SIR_DATA_BYTE1_MASK)
#define SLV_SIR_DATA__SIR_DATA_BYTE1_RESET          0x0

/* Field SIR_DATA_BYTE0 definitions */
#define SLV_SIR_DATA__SIR_DATA_BYTE0_POS            0
#define SLV_SIR_DATA__SIR_DATA_BYTE0_WIDTH          8
#define SLV_SIR_DATA__SIR_DATA_BYTE0_MASK           (0xff << SLV_SIR_DATA__SIR_DATA_BYTE0_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE0_SET(x)         (((x) & 0xff) <<       \
                                                    SLV_SIR_DATA__SIR_DATA_BYTE0_POS)
#define SLV_SIR_DATA__SIR_DATA_BYTE0_CLEAR          (~SLV_SIR_DATA__SIR_DATA_BYTE0_MASK)
#define SLV_SIR_DATA__SIR_DATA_BYTE0_RESET          0x0


/* Register SLV_IBI_RESP */
#define SLV_IBI_RESP_OFFSET                         0x98
#define SLV_IBI_RESP_SIZE                           32
#define SLV_IBI_RESP_RESET                          0x0

/* Fields for register SLV_IBI_RESP */

/* Field  definitions */
#define SLV_IBI_RESP__RSVD24_POS                    24
#define SLV_IBI_RESP__RSVD24_WIDTH                  8
#define SLV_IBI_RESP__RSVD24_MASK                   (0xff << SLV_IBI_RESP__RSVD24_POS)
#define SLV_IBI_RESP__RSVD24_SET(x)                 (((x) & 0xff) << SLV_IBI_RESP__RSVD24_POS)
#define SLV_IBI_RESP__RSVD24_CLEAR                  (~SLV_IBI_RESP__RSVD24_MASK)
#define SLV_IBI_RESP__RSVD24_RESET                  0x0

/* Field SIR_RESP_DATA_LENGTH definitions */
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS      8
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_WIDTH    16
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_MASK     (0xffff <<            \
                                                    SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS)
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_SET(x)   (((x) & 0xffff) <<    \
                                                    SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS)
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_CLEAR    (~SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_MASK)
#define SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_RESET    0x0

/* Field  definitions */
#define SLV_IBI_RESP__RSVD2_POS                     2
#define SLV_IBI_RESP__RSVD2_WIDTH                   6
#define SLV_IBI_RESP__RSVD2_MASK                    (0x3f << SLV_IBI_RESP__RSVD2_POS)
#define SLV_IBI_RESP__RSVD2_SET(x)                  (((x) & 0x3f) << SLV_IBI_RESP__RSVD2_POS)
#define SLV_IBI_RESP__RSVD2_CLEAR                   (~SLV_IBI_RESP__RSVD2_MASK)
#define SLV_IBI_RESP__RSVD2_RESET                   0x0

/* Field IBI_STS definitions */
#define SLV_IBI_RESP__IBI_STS_POS                   0
#define SLV_IBI_RESP__IBI_STS_WIDTH                 2
#define SLV_IBI_RESP__IBI_STS_MASK                  (0x3 << SLV_IBI_RESP__IBI_STS_POS)
#define SLV_IBI_RESP__IBI_STS_SET(x)                (((x) & 0x3) << SLV_IBI_RESP__IBI_STS_POS)
#define SLV_IBI_RESP__IBI_STS_CLEAR                 (~SLV_IBI_RESP__IBI_STS_MASK)
#define SLV_IBI_RESP__IBI_STS_RESET                 0x0


/* Register DEVICE_CTRL_EXTENDED */
#define DEVICE_CTRL_EXTENDED_OFFSET                 0xb0
#define DEVICE_CTRL_EXTENDED_SIZE                   32
#define DEVICE_CTRL_EXTENDED_RESET                  0x0

/* Fields for register DEVICE_CTRL_EXTENDED */

/* Field  definitions */
#define DEVICE_CTRL_EXTENDED__RSVD4_POS             4
#define DEVICE_CTRL_EXTENDED__RSVD4_WIDTH           28
#define DEVICE_CTRL_EXTENDED__RSVD4_MASK            (0xfffffff << DEVICE_CTRL_EXTENDED__RSVD4_POS)
#define DEVICE_CTRL_EXTENDED__RSVD4_SET(x)          (((x) & 0xfffffff) <<   \
                                                    DEVICE_CTRL_EXTENDED__RSVD4_POS)
#define DEVICE_CTRL_EXTENDED__RSVD4_CLEAR           (~DEVICE_CTRL_EXTENDED__RSVD4_MASK)
#define DEVICE_CTRL_EXTENDED__RSVD4_RESET           0x0

/* Field REQMST_ACK_CTRL definitions */
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS    3
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_WIDTH  1
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_MASK   (0x1 <<                \
                                                    DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS)
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_SET(x) (((x) & 0x1) <<        \
                                                    DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS)
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_CLEAR  (~DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_MASK)
#define DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_RESET  0x0

/* Field  definitions */
#define DEVICE_CTRL_EXTENDED__RSVD2_POS             2
#define DEVICE_CTRL_EXTENDED__RSVD2_WIDTH           1
#define DEVICE_CTRL_EXTENDED__RSVD2_MASK            (0x1 << DEVICE_CTRL_EXTENDED__RSVD2_POS)
#define DEVICE_CTRL_EXTENDED__RSVD2_SET(x)          (((x) & 0x1) <<       \
                                                    DEVICE_CTRL_EXTENDED__RSVD2_POS)
#define DEVICE_CTRL_EXTENDED__RSVD2_CLEAR           (~DEVICE_CTRL_EXTENDED__RSVD2_MASK)
#define DEVICE_CTRL_EXTENDED__RSVD2_RESET           0x0

/* Field DEV_OPERATION_MODE definitions */
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS    0
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_WIDTH  2
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_MASK   (0x3 <<            \
                                                DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS)
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_SET(x) (((x) & 0x3) <<    \
                                                DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS)
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_CLEAR                     \
                                                (~DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_MASK)
#define DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_RESET  0x0


/* Register SCL_I3C_OD_TIMING */
#define SCL_I3C_OD_TIMING_OFFSET                    0xb4
#define SCL_I3C_OD_TIMING_SIZE                      32
#define SCL_I3C_OD_TIMING_RESET                     0x0

/* Fields for register SCL_I3C_OD_TIMING */

/* Field  definitions */
#define SCL_I3C_OD_TIMING__RSVD24_POS               24
#define SCL_I3C_OD_TIMING__RSVD24_WIDTH             8
#define SCL_I3C_OD_TIMING__RSVD24_MASK              (0xff << SCL_I3C_OD_TIMING__RSVD24_POS)
#define SCL_I3C_OD_TIMING__RSVD24_SET(x)            (((x) & 0xff) << SCL_I3C_OD_TIMING__RSVD24_POS)
#define SCL_I3C_OD_TIMING__RSVD24_CLEAR             (~SCL_I3C_OD_TIMING__RSVD24_MASK)
#define SCL_I3C_OD_TIMING__RSVD24_RESET             0x0

/* Field I3C_OD_HCNT definitions */
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS          16
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_WIDTH        8
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_MASK         (0xff << SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS)
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_SET(x)       (((x) & 0xff) <<   \
                                                    SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS)
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_CLEAR        (~SCL_I3C_OD_TIMING__I3C_OD_HCNT_MASK)
#define SCL_I3C_OD_TIMING__I3C_OD_HCNT_RESET        0xa

/* Field  definitions */
#define SCL_I3C_OD_TIMING__RSVD8_POS                8
#define SCL_I3C_OD_TIMING__RSVD8_WIDTH              8
#define SCL_I3C_OD_TIMING__RSVD8_MASK               (0xff << SCL_I3C_OD_TIMING__RSVD8_POS)
#define SCL_I3C_OD_TIMING__RSVD8_SET(x)             (((x) & 0xff) << SCL_I3C_OD_TIMING__RSVD8_POS)
#define SCL_I3C_OD_TIMING__RSVD8_CLEAR              (~SCL_I3C_OD_TIMING__RSVD8_MASK)
#define SCL_I3C_OD_TIMING__RSVD8_RESET              0x0

/* Field I3C_OD_LCNT definitions */
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS          0
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_WIDTH        8
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_MASK         (0xff << SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS)
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_SET(x)       (((x) & 0xff) <<      \
                                                    SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS)
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_CLEAR        (~SCL_I3C_OD_TIMING__I3C_OD_LCNT_MASK)
#define SCL_I3C_OD_TIMING__I3C_OD_LCNT_RESET        0x10


/* Register SCL_I3C_PP_TIMING */
#define SCL_I3C_PP_TIMING_OFFSET                    0xb8
#define SCL_I3C_PP_TIMING_SIZE                      32
#define SCL_I3C_PP_TIMING_RESET                     0x0

/* Fields for register SCL_I3C_PP_TIMING */

/* Field  definitions */
#define SCL_I3C_PP_TIMING__RSVD24_POS               24
#define SCL_I3C_PP_TIMING__RSVD24_WIDTH             8
#define SCL_I3C_PP_TIMING__RSVD24_MASK              (0xff << SCL_I3C_PP_TIMING__RSVD24_POS)
#define SCL_I3C_PP_TIMING__RSVD24_SET(x)            (((x) & 0xff) << SCL_I3C_PP_TIMING__RSVD24_POS)
#define SCL_I3C_PP_TIMING__RSVD24_CLEAR             (~SCL_I3C_PP_TIMING__RSVD24_MASK)
#define SCL_I3C_PP_TIMING__RSVD24_RESET             0x0

/* Field I3C_PP_HCNT definitions */
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS          16
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_WIDTH        8
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_MASK         (0xff << SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS)
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_SET(x)       (((x) & 0xff) <<      \
                                                    SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS)
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_CLEAR        (~SCL_I3C_PP_TIMING__I3C_PP_HCNT_MASK)
#define SCL_I3C_PP_TIMING__I3C_PP_HCNT_RESET        0xa

/* Field  definitions */
#define SCL_I3C_PP_TIMING__RSVD8_POS                8
#define SCL_I3C_PP_TIMING__RSVD8_WIDTH              8
#define SCL_I3C_PP_TIMING__RSVD8_MASK               (0xff << SCL_I3C_PP_TIMING__RSVD8_POS)
#define SCL_I3C_PP_TIMING__RSVD8_SET(x)             (((x) & 0xff) << SCL_I3C_PP_TIMING__RSVD8_POS)
#define SCL_I3C_PP_TIMING__RSVD8_CLEAR              (~SCL_I3C_PP_TIMING__RSVD8_MASK)
#define SCL_I3C_PP_TIMING__RSVD8_RESET              0x0

/* Field I3C_PP_LCNT definitions */
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS          0
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_WIDTH        8
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_MASK         (0xff << SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS)
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_SET(x)       (((x) & 0xff) <<      \
                                                    SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS)
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_CLEAR        (~SCL_I3C_PP_TIMING__I3C_PP_LCNT_MASK)
#define SCL_I3C_PP_TIMING__I3C_PP_LCNT_RESET        0xa


/* Register SCL_I2C_FM_TIMING */
#define SCL_I2C_FM_TIMING_OFFSET                    0xbc
#define SCL_I2C_FM_TIMING_SIZE                      32
#define SCL_I2C_FM_TIMING_RESET                     0x0

/* Fields for register SCL_I2C_FM_TIMING */

/* Field I2C_FM_HCNT definitions */
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS          16
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_WIDTH        16
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_MASK         (0xffff <<              \
                                                    SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS)
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_SET(x)       (((x) & 0xffff) <<      \
                                                    SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS)
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_CLEAR        (~SCL_I2C_FM_TIMING__I2C_FM_HCNT_MASK)
#define SCL_I2C_FM_TIMING__I2C_FM_HCNT_RESET        0x10

/* Field I2C_FM_LCNT definitions */
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS          0
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_WIDTH        16
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_MASK         (0xffff <<              \
                                                    SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS)
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_SET(x)       (((x) & 0xffff) <<      \
                                                    SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS)
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_CLEAR        (~SCL_I2C_FM_TIMING__I2C_FM_LCNT_MASK)
#define SCL_I2C_FM_TIMING__I2C_FM_LCNT_RESET        0x10


/* Register SCL_I2C_FMP_TIMING */
#define SCL_I2C_FMP_TIMING_OFFSET                   0xc0
#define SCL_I2C_FMP_TIMING_SIZE                     32
#define SCL_I2C_FMP_TIMING_RESET                    0x0

/* Fields for register SCL_I2C_FMP_TIMING */

/* Field  definitions */
#define SCL_I2C_FMP_TIMING___POS                    24
#define SCL_I2C_FMP_TIMING___WIDTH                  8
#define SCL_I2C_FMP_TIMING___MASK                   (0xff << SCL_I2C_FMP_TIMING___POS)
#define SCL_I2C_FMP_TIMING___SET(x)                 (((x) & 0xff) << SCL_I2C_FMP_TIMING___POS)
#define SCL_I2C_FMP_TIMING___CLEAR                  (~SCL_I2C_FMP_TIMING___MASK)
#define SCL_I2C_FMP_TIMING___RESET                  0x0

/* Field I2C_FMP_HCNT definitions */
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS        16
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_WIDTH      8
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_MASK       (0xff <<                \
                                                    SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS)
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_SET(x)     (((x) & 0xff) <<        \
                                                    SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS)
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_CLEAR      (~SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_MASK)
#define SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_RESET      0x10

/* Field I2C_FMP_LCNT definitions */
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS        0
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_WIDTH      16
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_MASK       (0xffff <<              \
                                                    SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS)
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_SET(x)     (((x) & 0xffff) <<      \
                                                    SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS)
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_CLEAR      (~SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_MASK)
#define SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_RESET      0x10


/* Register SCL_EXT_LCNT_TIMING */
#define SCL_EXT_LCNT_TIMING_OFFSET                  0xc8
#define SCL_EXT_LCNT_TIMING_SIZE                    32
#define SCL_EXT_LCNT_TIMING_RESET                   0x0

/* Fields for register SCL_EXT_LCNT_TIMING */

/* Field I3C_EXT_LCNT_4 definitions */
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS     24
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_WIDTH   8
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_MASK    (0xff <<                \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_SET(x)  (((x) & 0xff) <<        \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_CLEAR   (~SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_MASK)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_RESET   0x20

/* Field I3C_EXT_LCNT_3 definitions */
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS     16
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_WIDTH   8
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_MASK    (0xff <<                \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_SET(x)  (((x) & 0xff) <<        \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_CLEAR   (~SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_MASK)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_RESET   0x20

/* Field I3C_EXT_LCNT_2 definitions */
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS     8
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_WIDTH   8
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_MASK    (0xff <<                \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_SET(x)  (((x) & 0xff) <<        \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_CLEAR   (~SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_MASK)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_RESET   0x20

/* Field I3C_EXT_LCNT_1 definitions */
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS     0
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_WIDTH   8
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_MASK    (0xff <<                \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_SET(x)  (((x) & 0xff) <<        \
                                                    SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_CLEAR   (~SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_MASK)
#define SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_RESET   0x20


/* Register SCL_EXT_TERMN_LCNT_TIMING */
#define SCL_EXT_TERMN_LCNT_TIMING_OFFSET            0xcc
#define SCL_EXT_TERMN_LCNT_TIMING_SIZE              32
#define SCL_EXT_TERMN_LCNT_TIMING_RESET             0x0

/* Fields for register SCL_EXT_TERMN_LCNT_TIMING */

/* Field STOP_HLD_CNT definitions */
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS    28
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_WIDTH  4
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_MASK   (0xf <<             \
                                                SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS)
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_SET(x) (((x) & 0xf) <<     \
                                                SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS)
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_CLEAR                      \
                                                (~SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_MASK)
#define SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_RESET  0x1

/* Field  definitions */
#define SCL_EXT_TERMN_LCNT_TIMING___POS             4
#define SCL_EXT_TERMN_LCNT_TIMING___WIDTH           24
#define SCL_EXT_TERMN_LCNT_TIMING___MASK            (0xffffff << SCL_EXT_TERMN_LCNT_TIMING___POS)
#define SCL_EXT_TERMN_LCNT_TIMING___SET(x)                                 \
                                            (((x) & 0xffffff) << SCL_EXT_TERMN_LCNT_TIMING___POS)
#define SCL_EXT_TERMN_LCNT_TIMING___CLEAR           (~SCL_EXT_TERMN_LCNT_TIMING___MASK)
#define SCL_EXT_TERMN_LCNT_TIMING___RESET           0x0

/* Field I3C_EXT_TERMN_LCNT definitions */
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS    0
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_WIDTH  4
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_MASK   (0xf <<          \
                                            SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS)
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_SET(x) (((x) & 0xf) <<  \
                                            SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS)
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_CLEAR                   \
                                            (~SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_MASK)
#define SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_RESET  0x0


/* Register SDA_HOLD_SWITCH_DLY_TIMING */
#define SDA_HOLD_SWITCH_DLY_TIMING_OFFSET           0xd0
#define SDA_HOLD_SWITCH_DLY_TIMING_SIZE             32
#define SDA_HOLD_SWITCH_DLY_TIMING_RESET            0x0

/* Fields for register SDA_HOLD_SWITCH_DLY_TIMING */

/* Field  definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_POS      19
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_WIDTH    13
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_MASK     (0x1fff <<             \
                                                    SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_SET(x)   (((x) & 0x1fff) <<     \
                                                    SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_CLEAR    (~SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD19_RESET    0x0

/* Field SDA_TX_HOLD definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS    16
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_WIDTH  3
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_MASK   (0x7 <<             \
                                                SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_SET(x) (((x) & 0x7) <<     \
                                                SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_CLEAR                      \
                                                (~SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_RESET  0x1

/* Field  definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_POS      11
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_WIDTH    5
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_MASK     (0x1f <<               \
                                                    SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_SET(x)   (((x) & 0x1f) <<       \
                                                    SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_CLEAR    (~SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD11_RESET    0x0

/* Field SDA_PP_OD_SWITCH_DLY definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_POS    8
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_WIDTH  3
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_MASK   (0x7 <<          \
                                        SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_SET(x) (((x) & 0x7) <<  \
                                        SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_CLEAR                   \
                                        (~SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_RESET  0x0

/* Field  definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_POS       3
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_WIDTH     5
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_MASK      (0x1f << SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_SET(x)    (((x) & 0x1f) <<            \
                                                    SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_CLEAR     (~SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__RSVD3_RESET     0x0

/* Field SDA_OD_PP_SWITCH_DLY definitions */
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_POS    0
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_WIDTH  3
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_MASK   (0x7 <<         \
                                        SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_SET(x) (((x) & 0x7) << \
                                        SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_POS)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_CLEAR                  \
                                        (~SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_MASK)
#define SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_RESET  0x0


/* Register BUS_FREE_AVAIL_TIMING */
#define BUS_FREE_AVAIL_TIMING_OFFSET                0xd4
#define BUS_FREE_AVAIL_TIMING_SIZE                  32
#define BUS_FREE_AVAIL_TIMING_RESET                 0x0

/* Fields for register BUS_FREE_AVAIL_TIMING */

/* Field BUS_AVAILABLE_TIME definitions */
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS    16
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH  16
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_MASK   (0xffff <<         \
                                                BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS)
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_SET(x) (((x) & 0xffff) << \
                                                BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS)
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_CLEAR                     \
                                                (~BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_MASK)
#define BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_RESET  0x20

/* Field BUS_FREE_TIME definitions */
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS    0
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_WIDTH  16
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_MASK   (0xffff <<              \
                                                    BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS)
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_SET(x) (((x) & 0xffff) <<      \
                                                    BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS)
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_CLEAR  (~BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_MASK)
#define BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_RESET  0x20


/* Register BUS_IDLE_TIMING */
#define BUS_IDLE_TIMING_OFFSET                      0xd8
#define BUS_IDLE_TIMING_SIZE                        32
#define BUS_IDLE_TIMING_RESET                       0x0

/* Fields for register BUS_IDLE_TIMING */

/* Field  definitions */
#define BUS_IDLE_TIMING___POS                       20
#define BUS_IDLE_TIMING___WIDTH                     12
#define BUS_IDLE_TIMING___MASK                      (0xfff << BUS_IDLE_TIMING___POS)
#define BUS_IDLE_TIMING___SET(x)                    (((x) & 0xfff) << BUS_IDLE_TIMING___POS)
#define BUS_IDLE_TIMING___CLEAR                     (~BUS_IDLE_TIMING___MASK)
#define BUS_IDLE_TIMING___RESET                     0x0

/* Field BUS_IDLE_TIME definitions */
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_POS          0
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_WIDTH        20
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_MASK         (0xfffff <<           \
                                                    BUS_IDLE_TIMING__BUS_IDLE_TIME_POS)
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_SET(x)       (((x) & 0xfffff) <<   \
                                                    BUS_IDLE_TIMING__BUS_IDLE_TIME_POS)
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_CLEAR        (~BUS_IDLE_TIMING__BUS_IDLE_TIME_MASK)
#define BUS_IDLE_TIMING__BUS_IDLE_TIME_RESET        0x20


/* Register I3C_VER_ID */
#define I3C_VER_ID_OFFSET                           0xe0
#define I3C_VER_ID_SIZE                             32
#define I3C_VER_ID_RESET                            0x0

/* Fields for register I3C_VER_ID */

/* Field I3C_VER_ID definitions */
#define I3C_VER_ID__I3C_VER_ID_POS                  0
#define I3C_VER_ID__I3C_VER_ID_WIDTH                32
#define I3C_VER_ID__I3C_VER_ID_MASK                 (0xffffffff << I3C_VER_ID__I3C_VER_ID_POS)
#define I3C_VER_ID__I3C_VER_ID_SET(x)               (((x) & 0xffffffff) <<  \
                                                    I3C_VER_ID__I3C_VER_ID_POS)
#define I3C_VER_ID__I3C_VER_ID_CLEAR                (~I3C_VER_ID__I3C_VER_ID_MASK)
#define I3C_VER_ID__I3C_VER_ID_RESET                0x3130332a


/* Register I3C_VER_TYPE */
#define I3C_VER_TYPE_OFFSET                         0xe4
#define I3C_VER_TYPE_SIZE                           32
#define I3C_VER_TYPE_RESET                          0x0

/* Fields for register I3C_VER_TYPE */

/* Field I3C_VER_TYPE definitions */
#define I3C_VER_TYPE__I3C_VER_TYPE_POS              0
#define I3C_VER_TYPE__I3C_VER_TYPE_WIDTH            32
#define I3C_VER_TYPE__I3C_VER_TYPE_MASK             (0xffffffff << I3C_VER_TYPE__I3C_VER_TYPE_POS)
#define I3C_VER_TYPE__I3C_VER_TYPE_SET(x)           (((x) & 0xffffffff) <<      \
                                                    I3C_VER_TYPE__I3C_VER_TYPE_POS)
#define I3C_VER_TYPE__I3C_VER_TYPE_CLEAR            (~I3C_VER_TYPE__I3C_VER_TYPE_MASK)
#define I3C_VER_TYPE__I3C_VER_TYPE_RESET            0x6c633030


/* Register QUEUE_SIZE_CAPABILITY */
#define QUEUE_SIZE_CAPABILITY_OFFSET                0xe8
#define QUEUE_SIZE_CAPABILITY_SIZE                  32
#define QUEUE_SIZE_CAPABILITY_RESET                 0x0

/* Fields for register QUEUE_SIZE_CAPABILITY */

/* Field  definitions */
#define QUEUE_SIZE_CAPABILITY___POS                 20
#define QUEUE_SIZE_CAPABILITY___WIDTH               12
#define QUEUE_SIZE_CAPABILITY___MASK                (0xfff << QUEUE_SIZE_CAPABILITY___POS)
#define QUEUE_SIZE_CAPABILITY___SET(x)              (((x) & 0xfff) <<   \
                                                    QUEUE_SIZE_CAPABILITY___POS)
#define QUEUE_SIZE_CAPABILITY___CLEAR               (~QUEUE_SIZE_CAPABILITY___MASK)
#define QUEUE_SIZE_CAPABILITY___RESET               0x0

/* Field IBI_BUF_SIZE definitions */
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS     16
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_WIDTH   4
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_MASK    (0xf <<              \
                                                    QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_SET(x)  (((x) & 0xf) <<      \
                                                    QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_CLEAR   (~QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_MASK)
#define QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_RESET   0x1

/* Field RESP_BUF_SIZE definitions */
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS    12
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_WIDTH  4
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_MASK   (0xf <<              \
                                                    QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_SET(x) (((x) & 0xf) <<      \
                                                    QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_CLEAR  (~QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_MASK)
#define QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_RESET  0x1

/* Field CMD_BUF_SIZE definitions */
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS     8
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_WIDTH   4
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_MASK    (0xf <<             \
                                                    QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_SET(x)  (((x) & 0xf) <<     \
                                                    QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_CLEAR   (~QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_MASK)
#define QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_RESET   0x2

/* Field RX_BUF_SIZE definitions */
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS      4
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_WIDTH    4
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_MASK     (0xf <<             \
                                                    QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_SET(x)   (((x) & 0xf) <<     \
                                                    QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_CLEAR    (~QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_MASK)
#define QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_RESET    0x4

/* Field TX_BUF_SIZE definitions */
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS      0
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_WIDTH    4
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_MASK     (0xf <<             \
                                                    QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_SET(x)   (((x) & 0xf) <<     \
                                                    QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS)
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_CLEAR    (~QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_MASK)
#define QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_RESET    0x4


/* Register DEV_CHAR_TABLE1_LOC1 */
#define DEV_CHAR_TABLE1_LOC1_OFFSET                 0x200
#define DEV_CHAR_TABLE1_LOC1_SIZE                   32
#define DEV_CHAR_TABLE1_LOC1_RESET                  0x0

/* Fields for register DEV_CHAR_TABLE1_LOC1 */

/* Field MSB_PROVISIONAL_ID definitions */
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS    0
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_WIDTH  32
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_MASK   (0xffffffff <<           \
                                                DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS)
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_SET(x) (((x) & 0xffffffff) <<   \
                                                DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS)
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_CLEAR                           \
                                                (~DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_MASK)
#define DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_RESET  0x0


/* Register SEC_DEV_CHAR_TABLE1 */
#define SEC_DEV_CHAR_TABLE1_OFFSET                  0x200
#define SEC_DEV_CHAR_TABLE1_SIZE                    32
#define SEC_DEV_CHAR_TABLE1_RESET                   0x0

/* Fields for register SEC_DEV_CHAR_TABLE1 */

/* Field DYNAMIC_ADDR definitions */
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS       24
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_WIDTH     8
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_MASK      (0xff <<            \
                                                    SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS)
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_SET(x)    (((x) & 0xff) <<    \
                                                    SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS)
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_CLEAR     (~SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_MASK)
#define SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_RESET     0x0

/* Field DCR_TYPE definitions */
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS           16
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_WIDTH         8
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_MASK          (0xff << SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS)
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_SET(x)        (((x) & 0xff) <<    \
                                                    SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS)
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_CLEAR         (~SEC_DEV_CHAR_TABLE1__DCR_TYPE_MASK)
#define SEC_DEV_CHAR_TABLE1__DCR_TYPE_RESET         0x0

/* Field BCR_TYPE definitions */
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS           8
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_WIDTH         8
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_MASK          (0xff << SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS)
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_SET(x)        (((x) & 0xff) <<    \
                                                    SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS)
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_CLEAR         (~SEC_DEV_CHAR_TABLE1__BCR_TYPE_MASK)
#define SEC_DEV_CHAR_TABLE1__BCR_TYPE_RESET         0x0

/* Field STATIC_ADDR definitions */
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS        0
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_WIDTH      8
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_MASK       (0xff <<            \
                                                    SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS)
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_SET(x)     (((x) & 0xff) <<    \
                                                    SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS)
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_CLEAR      (~SEC_DEV_CHAR_TABLE1__STATIC_ADDR_MASK)
#define SEC_DEV_CHAR_TABLE1__STATIC_ADDR_RESET      0x0


/* Register DEV_CHAR_TABLE1_LOC2 */
#define DEV_CHAR_TABLE1_LOC2_OFFSET                 0x204
#define DEV_CHAR_TABLE1_LOC2_SIZE                   32
#define DEV_CHAR_TABLE1_LOC2_RESET                  0x0

/* Fields for register DEV_CHAR_TABLE1_LOC2 */

/* Field  definitions */
#define DEV_CHAR_TABLE1_LOC2___POS                  16
#define DEV_CHAR_TABLE1_LOC2___WIDTH                16
#define DEV_CHAR_TABLE1_LOC2___MASK                 (0xffff << DEV_CHAR_TABLE1_LOC2___POS)
#define DEV_CHAR_TABLE1_LOC2___SET(x)               (((x) & 0xffff) << DEV_CHAR_TABLE1_LOC2___POS)
#define DEV_CHAR_TABLE1_LOC2___CLEAR                (~DEV_CHAR_TABLE1_LOC2___MASK)
#define DEV_CHAR_TABLE1_LOC2___RESET                0x0

/* Field LSB_PROVISIONAL_ID definitions */
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS     0
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_WIDTH   16
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_MASK    (0xffff <<           \
                                                DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS)
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_SET(x)  (((x) & 0xffff) <<   \
                                                DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS)
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_CLEAR                        \
                                                (~DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_MASK)
#define DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_RESET   0x0


/* Register DEV_CHAR_TABLE1_LOC3 */
#define DEV_CHAR_TABLE1_LOC3_OFFSET                 0x208
#define DEV_CHAR_TABLE1_LOC3_SIZE                   32
#define DEV_CHAR_TABLE1_LOC3_RESET                  0x0

/* Fields for register DEV_CHAR_TABLE1_LOC3 */

/* Field  definitions */
#define DEV_CHAR_TABLE1_LOC3___POS                  16
#define DEV_CHAR_TABLE1_LOC3___WIDTH                16
#define DEV_CHAR_TABLE1_LOC3___MASK                 (0xffff << DEV_CHAR_TABLE1_LOC3___POS)
#define DEV_CHAR_TABLE1_LOC3___SET(x)               (((x) & 0xffff) <<    \
                                                    DEV_CHAR_TABLE1_LOC3___POS)
#define DEV_CHAR_TABLE1_LOC3___CLEAR                (~DEV_CHAR_TABLE1_LOC3___MASK)
#define DEV_CHAR_TABLE1_LOC3___RESET                0x0

/* Field BCR definitions */
#define DEV_CHAR_TABLE1_LOC3__BCR_POS               8
#define DEV_CHAR_TABLE1_LOC3__BCR_WIDTH             8
#define DEV_CHAR_TABLE1_LOC3__BCR_MASK              (0xff << DEV_CHAR_TABLE1_LOC3__BCR_POS)
#define DEV_CHAR_TABLE1_LOC3__BCR_SET(x)            (((x) & 0xff) <<      \
                                                    DEV_CHAR_TABLE1_LOC3__BCR_POS)
#define DEV_CHAR_TABLE1_LOC3__BCR_CLEAR             (~DEV_CHAR_TABLE1_LOC3__BCR_MASK)
#define DEV_CHAR_TABLE1_LOC3__BCR_RESET             0x0

/* Field DCR definitions */
#define DEV_CHAR_TABLE1_LOC3__DCR_POS               0
#define DEV_CHAR_TABLE1_LOC3__DCR_WIDTH             8
#define DEV_CHAR_TABLE1_LOC3__DCR_MASK              (0xff << DEV_CHAR_TABLE1_LOC3__DCR_POS)
#define DEV_CHAR_TABLE1_LOC3__DCR_SET(x)            (((x) & 0xff) <<      \
                                                    DEV_CHAR_TABLE1_LOC3__DCR_POS)
#define DEV_CHAR_TABLE1_LOC3__DCR_CLEAR             (~DEV_CHAR_TABLE1_LOC3__DCR_MASK)
#define DEV_CHAR_TABLE1_LOC3__DCR_RESET             0x0


/* Register DEV_CHAR_TABLE1_LOC4 */
#define DEV_CHAR_TABLE1_LOC4_OFFSET                 0x20c
#define DEV_CHAR_TABLE1_LOC4_SIZE                   32
#define DEV_CHAR_TABLE1_LOC4_RESET                  0x0

/* Fields for register DEV_CHAR_TABLE1_LOC4 */

/* Field  definitions */
#define DEV_CHAR_TABLE1_LOC4___POS                  8
#define DEV_CHAR_TABLE1_LOC4___WIDTH                24
#define DEV_CHAR_TABLE1_LOC4___MASK                 (0xffffff << DEV_CHAR_TABLE1_LOC4___POS)
#define DEV_CHAR_TABLE1_LOC4___SET(x)               (((x) & 0xffffff) <<  \
                                                    DEV_CHAR_TABLE1_LOC4___POS)
#define DEV_CHAR_TABLE1_LOC4___CLEAR                (~DEV_CHAR_TABLE1_LOC4___MASK)
#define DEV_CHAR_TABLE1_LOC4___RESET                0x0

/* Field DEV_DYNAMIC_ADDR definitions */
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS    0
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_WIDTH  8
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_MASK   (0xff <<            \
                                                DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS)
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_SET(x) (((x) & 0xff) <<    \
                                                DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS)
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_CLEAR                      \
                                                (~DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_MASK)
#define DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_RESET  0x0


/* Register DEV_ADDR_TABLE1_LOC1 */
#define DEV_ADDR_TABLE1_LOC1_OFFSET                 0x240
#define DEV_ADDR_TABLE1_LOC1_SIZE                   32
#define DEV_ADDR_TABLE1_LOC1_RESET                  0x0

/* Fields for register DEV_ADDR_TABLE1_LOC1 */

/* Field DEVICE definitions */
#define DEV_ADDR_TABLE1_LOC1__DEVICE_POS            31
#define DEV_ADDR_TABLE1_LOC1__DEVICE_WIDTH          1
#define DEV_ADDR_TABLE1_LOC1__DEVICE_MASK           (0x1 << DEV_ADDR_TABLE1_LOC1__DEVICE_POS)
#define DEV_ADDR_TABLE1_LOC1__DEVICE_SET(x)         (((x) & 0x1) <<   \
                                                    DEV_ADDR_TABLE1_LOC1__DEVICE_POS)
#define DEV_ADDR_TABLE1_LOC1__DEVICE_CLEAR          (~DEV_ADDR_TABLE1_LOC1__DEVICE_MASK)
#define DEV_ADDR_TABLE1_LOC1__DEVICE_RESET          0x0

/* Field DEV_NACK_RETRY_CNT definitions */
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS    29
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_WIDTH  2
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_MASK   (0x3 <<          \
                                                DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS)
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_SET(x) (((x) & 0x3) <<  \
                                                DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS)
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_CLEAR                   \
                                                (~DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_MASK)
#define DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_RESET  0x0

/* Field  definitions */
#define DEV_ADDR_TABLE1_LOC1__RSVD24_POS            24
#define DEV_ADDR_TABLE1_LOC1__RSVD24_WIDTH          5
#define DEV_ADDR_TABLE1_LOC1__RSVD24_MASK           (0x1f << DEV_ADDR_TABLE1_LOC1__RSVD24_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD24_SET(x)         (((x) & 0x1f) <<     \
                                                    DEV_ADDR_TABLE1_LOC1__RSVD24_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD24_CLEAR          (~DEV_ADDR_TABLE1_LOC1__RSVD24_MASK)
#define DEV_ADDR_TABLE1_LOC1__RSVD24_RESET          0x0

/* Field DEV_DYNAMIC_ADDR definitions */
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS    16
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_WIDTH  8
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_MASK   (0xff <<           \
                                                    DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS)
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_SET(x) (((x) & 0xff) <<   \
                                                    DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS)
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_CLEAR                     \
                                                    (~DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_MASK)
#define DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_RESET  0x0

/* Field  definitions */
#define DEV_ADDR_TABLE1_LOC1__RSVD15_POS            15
#define DEV_ADDR_TABLE1_LOC1__RSVD15_WIDTH          1
#define DEV_ADDR_TABLE1_LOC1__RSVD15_MASK           (0x1 << DEV_ADDR_TABLE1_LOC1__RSVD15_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD15_SET(x)         (((x) & 0x1) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__RSVD15_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD15_CLEAR          (~DEV_ADDR_TABLE1_LOC1__RSVD15_MASK)
#define DEV_ADDR_TABLE1_LOC1__RSVD15_RESET          0x0

/* Field MR_REJECT definitions */
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS         14
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_WIDTH       1
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_MASK        (0x1 << DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS)
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_SET(x)      (((x) & 0x1) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS)
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_CLEAR       (~DEV_ADDR_TABLE1_LOC1__MR_REJECT_MASK)
#define DEV_ADDR_TABLE1_LOC1__MR_REJECT_RESET       0x0

/* Field SIR_REJECT definitions */
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS        13
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_WIDTH      1
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_MASK       (0x1 << DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS)
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_SET(x)     (((x) & 0x1) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS)
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_CLEAR      (~DEV_ADDR_TABLE1_LOC1__SIR_REJECT_MASK)
#define DEV_ADDR_TABLE1_LOC1__SIR_REJECT_RESET      0x0

/* Field IBI_WITH_DATA definitions */
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS     12
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_WIDTH   1
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_MASK    (0x1 <<              \
                                                    DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS)
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_SET(x)  (((x) & 0x1) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS)
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_CLEAR   (~DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_MASK)
#define DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_RESET   0x0

/* Field IBI_PEC_EN definitions */
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS        11
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_WIDTH      1
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_MASK       (0x1 << DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS)
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_SET(x)     (((x) & 0x1) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS)
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_CLEAR      (~DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_MASK)
#define DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_RESET      0x0

/* Field  definitions */
#define DEV_ADDR_TABLE1_LOC1__RSVD7_POS             7
#define DEV_ADDR_TABLE1_LOC1__RSVD7_WIDTH           4
#define DEV_ADDR_TABLE1_LOC1__RSVD7_MASK            (0xf << DEV_ADDR_TABLE1_LOC1__RSVD7_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD7_SET(x)          (((x) & 0xf) <<      \
                                                    DEV_ADDR_TABLE1_LOC1__RSVD7_POS)
#define DEV_ADDR_TABLE1_LOC1__RSVD7_CLEAR           (~DEV_ADDR_TABLE1_LOC1__RSVD7_MASK)
#define DEV_ADDR_TABLE1_LOC1__RSVD7_RESET           0x0

/* Field STATIC_ADDRESS definitions */
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS    0
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_WIDTH  7
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_MASK   (0x7f <<             \
                                                    DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS)
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_SET(x) (((x) & 0x7f) <<     \
                                                    DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS)
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_CLEAR  (~DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_MASK)
#define DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_RESET  0x0

/** \} group_i3c_register_definition */

#ifdef __cplusplus
}
#endif

#endif /* _I3C_REGISTERS_H_ */