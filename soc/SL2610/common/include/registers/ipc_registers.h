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

#ifndef _IPC_REGISTERS_H_
#define _IPC_REGISTERS_H_

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include <stdint.h>
#include "syna_device.h"

/**
* \addtogroup group_ipc_driver_register
* \{
* Driver for the IPC peripheral
*
* The IPC driver contains the register definition and their structures
*
*/

/*******************************************************************************
*                               Register Definition
*******************************************************************************/

/**
 * \addtogroup group_ipc_register_definition
 * \{
 * \brief Register Definition for IPC driver
 */

/**
 * \brief Structure defining IPC driver registers.
 */
typedef struct
{
    /* Port 0 Registers */
    __IO uint32_t IPC_P0_INT_STATUS;            /* 0x00 */
    __IO uint32_t IPC_P0_INT_MASK;              /* 0x04 */
    __I  uint32_t IPC_P0_MASK_INT;              /* 0x08 */
    __IO uint32_t IPC_P0_LOCK_INT_ENABLE;       /* 0x0C */
    __I  uint32_t IPC_P0_LOCK_STATUS;           /* 0x10 */
    __O  uint32_t IPC_P0_LOCK_SET;              /* 0x14 */
    __O  uint32_t IPC_P0_LOCK_CLR;              /* 0x18 */
    __IO uint32_t IPC_P0_MBX_INT_ENABLE;        /* 0x1C */
    __IO uint32_t IPC_P0_MBX0;                  /* 0x20 */
    __IO uint32_t IPC_P0_MBX1;                  /* 0x24 */
    __IO uint32_t IPC_P0_MBX2;                  /* 0x28 */
    __IO uint32_t IPC_P0_MBX3;                  /* 0x2C */

    /* Port 1 Registers (SYSMGR) */
    __IO uint32_t IPC_P1_INT_STATUS;         /* 0x30 */
    __IO uint32_t IPC_P1_INT_MASK;           /* 0x34 */
    __I  uint32_t IPC_P1_MASK_INT;           /* 0x38 */
    __IO uint32_t IPC_P1_LOCK_INT_ENABLE;    /* 0x3C */
    __I  uint32_t IPC_P1_LOCK_STATUS;        /* 0x40 */
    __O  uint32_t IPC_P1_LOCK_SET;           /* 0x44 */
    __O  uint32_t IPC_P1_LOCK_CLR;           /* 0x48 */
    __IO uint32_t IPC_P1_MBX_INT_ENABLE;     /* 0x4C */
    __IO uint32_t IPC_P1_MBX0;               /* 0x50 */
    __IO uint32_t IPC_P1_MBX1;               /* 0x54 */
    __IO uint32_t IPC_P1_MBX2;               /* 0x58 */
    __IO uint32_t IPC_P1_MBX3;               /* 0x5C */
} IPC_REG_Type;

/** \} group_ipc_register_definition */
/************************************************************************
                            IPC Register
*************************************************************************/

/**
 * \addtogroup group_ipc_register_access
 * \{
 * \brief Register Access for IPC driver
 */
#define IPC_P0_INT_STATUS(base)            (((IPC_REG_Type *)(base))->IPC_P0_INT_STATUS)
#define IPC_P0_INT_MASK(base)              (((IPC_REG_Type *)(base))->IPC_P0_INT_MASK)
#define IPC_P0_MASK_INT(base)              (((IPC_REG_Type *)(base))->IPC_P0_MASK_INT)
#define IPC_P0_LOCK_INT_ENABLE(base)       (((IPC_REG_Type *)(base))->IPC_P0_LOCK_INT_ENABLE)
#define IPC_P0_LOCK_STATUS(base)           (((IPC_REG_Type *)(base))->IPC_P0_LOCK_STATUS)
#define IPC_P0_LOCK_SET(base)              (((IPC_REG_Type *)(base))->IPC_P0_LOCK_SET)
#define IPC_P0_LOCK_CLR(base)              (((IPC_REG_Type *)(base))->IPC_P0_LOCK_CLR)
#define IPC_P0_MBX_INT_ENABLE(base)        (((IPC_REG_Type *)(base))->IPC_P0_MBX_INT_ENABLE)
#define IPC_P0_MBX0(base)                  (((IPC_REG_Type *)(base))->IPC_P0_MBX0)
#define IPC_P0_MBX1(base)                  (((IPC_REG_Type *)(base))->IPC_P0_MBX1)
#define IPC_P0_MBX2(base)                  (((IPC_REG_Type *)(base))->IPC_P0_MBX2)
#define IPC_P0_MBX3(base)                  (((IPC_REG_Type *)(base))->IPC_P0_MBX3)

#define IPC_P1_INT_STATUS(base)            (((IPC_REG_Type *)(base))->IPC_P1_INT_STATUS)
#define IPC_P1_INT_MASK(base)              (((IPC_REG_Type *)(base))->IPC_P1_INT_MASK)
#define IPC_P1_MASK_INT(base)              (((IPC_REG_Type *)(base))->IPC_P1_MASK_INT)
#define IPC_P1_LOCK_INT_ENABLE(base)       (((IPC_REG_Type *)(base))->IPC_P1_LOCK_INT_ENABLE)
#define IPC_P1_LOCK_STATUS(base)           (((IPC_REG_Type *)(base))->IPC_P1_LOCK_STATUS)
#define IPC_P1_LOCK_SET(base)              (((IPC_REG_Type *)(base))->IPC_P1_LOCK_SET)
#define IPC_P1_LOCK_CLR(base)              (((IPC_REG_Type *)(base))->IPC_P1_LOCK_CLR)
#define IPC_P1_MBX_INT_ENABLE(base)        (((IPC_REG_Type *)(base))->IPC_P1_MBX_INT_ENABLE)
#define IPC_P1_MBX0(base)                  (((IPC_REG_Type *)(base))->IPC_P1_MBX0)
#define IPC_P1_MBX1(base)                  (((IPC_REG_Type *)(base))->IPC_P1_MBX1)
#define IPC_P1_MBX2(base)                  (((IPC_REG_Type *)(base))->IPC_P1_MBX2)
#define IPC_P1_MBX3(base)                  (((IPC_REG_Type *)(base))->IPC_P1_MBX3)




/* Register IPC_IPC_CSR_P0_IPC_INT_STATUS*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS_OFFSET                                0x0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS_SIZE                                  32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS_RESET                                 0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_INT_STATUS */

/* Field IPC_MBX0_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_POS                    0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX0_INTR_RESET                  0x0

/* Field IPC_MBX1_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_POS                    1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX1_INTR_RESET                  0x0

/* Field IPC_MBX2_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_POS                    2
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX2_INTR_RESET                  0x0

/* Field IPC_MBX3_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_POS                    3
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_MBX3_INTR_RESET                  0x0

/* Field IPC_LOCK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_POS                    4
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_STATUS__IPC_LOCK_INTR_RESET                  0x0


/* Register IPC_IPC_CSR_P0_IPC_INT_MASK*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK_OFFSET                                  0x4
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_INT_MASK */

/* Field IPC_MBX0_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS                  0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX0_INTR_MSK_RESET                0x0

/* Field IPC_MBX1_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX1_INTR_MSK_RESET                0x0

/* Field IPC_MBX2_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS                  2
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX2_INTR_MSK_RESET                0x0

/* Field IPC_MBX3_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS                  3
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_MBX3_INTR_MSK_RESET                0x0

/* Field IPC_LOCK_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS                  4
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_INT_MASK__IPC_LOCK_INTR_MSK_RESET                0x0


/* Register IPC_IPC_CSR_P0_IPC_MASK_INT*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT_OFFSET                                  0x8
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MASK_INT */

/* Field IPC_MBX0_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS                  0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX0_MSK_INTR_RESET                0x0

/* Field IPC_MBX1_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS                  1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX1_MSK_INTR_RESET                0x0

/* Field IPC_MBX2_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS                  2
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX2_MSK_INTR_RESET                0x0

/* Field IPC_MBX3_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS                  3
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_MBX3_MSK_INTR_RESET                0x0

/* Field IPC_LOCK_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS                  4
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MASK_INT__IPC_LOCK_MSK_INTR_RESET                0x0


/* Register IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE_OFFSET                           0xC
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE_SIZE                             32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE_RESET                            0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE */

/* Field IPC_LOCK_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS            0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_WIDTH          32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_MASK           (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_SET(x)         (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_CLEAR          (~IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_RESET          0x0


/* Register IPC_IPC_CSR_P0_IPC_LOCK_STATUS*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS_OFFSET                               0x10
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS_SIZE                                 32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS_RESET                                0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_LOCK_STATUS */

/* Field IPC_LOCK_STATUS definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS                 0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_WIDTH               32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_MASK                (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_SET(x)              (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_CLEAR               (~IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_STATUS__IPC_LOCK_STATUS_RESET               0x0


/* Register IPC_IPC_CSR_P0_IPC_LOCK_SET*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET_OFFSET                                  0x14
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_LOCK_SET */

/* Field IPC_LOCK_SET definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_POS                       0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_WIDTH                     32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_MASK                      (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_SET(x)                    (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_CLEAR                     (~IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_SET__IPC_LOCK_SET_RESET                     0x0


/* Register IPC_IPC_CSR_P0_IPC_LOCK_CLR*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR_OFFSET                                  0x18
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_LOCK_CLR */

/* Field IPC_LOCK_CLR definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_POS                       0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_WIDTH                     32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_MASK                      (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_SET(x)                    (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_CLEAR                     (~IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_LOCK_CLR__IPC_LOCK_CLR_RESET                     0x0


/* Register IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE_OFFSET                            0x1C
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE_SIZE                              32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE_RESET                             0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE */

/* Field IPC_MBX0_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS       0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX1_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS       1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX2_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS       2
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX3_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS       3
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX0_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS         4
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX1_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS         5
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX2_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS         6
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX3_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS         7
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_RESET       0x0


/* Register IPC_IPC_CSR_P0_IPC_MBX0*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0_OFFSET                                      0x20
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MBX0 */

/* Field IPC_MBX0 definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_POS                               0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX0__IPC_MBX0_RESET                             0x0


/* Register IPC_IPC_CSR_P0_IPC_MBX1*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1_OFFSET                                      0x24
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MBX1 */

/* Field IPC_MBX1 definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_POS                               0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX1__IPC_MBX1_RESET                             0x0


/* Register IPC_IPC_CSR_P0_IPC_MBX2*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2_OFFSET                                      0x28
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MBX2 */

/* Field IPC_MBX2 definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_POS                               0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX2__IPC_MBX2_RESET                             0x0


/* Register IPC_IPC_CSR_P0_IPC_MBX3*/
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3_OFFSET                                      0x2C
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P0_IPC_MBX3 */

/* Field IPC_MBX3 definitions */
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_POS                               0
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_POS)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_MASK)
#define IPC_REG_IPC_IPC_CSR_P0_IPC_MBX3__IPC_MBX3_RESET                             0x0


/* Register IPC_IPC_CSR_P1_IPC_INT_STATUS*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS_OFFSET                                0x30
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS_SIZE                                  32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS_RESET                                 0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_INT_STATUS */

/* Field IPC_MBX0_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_POS                    0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX0_INTR_RESET                  0x0

/* Field IPC_MBX1_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_POS                    1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX1_INTR_RESET                  0x0

/* Field IPC_MBX2_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_POS                    2
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX2_INTR_RESET                  0x0

/* Field IPC_MBX3_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_POS                    3
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_MBX3_INTR_RESET                  0x0

/* Field IPC_LOCK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_POS                    4
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_WIDTH                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_MASK                   (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_SET(x)                 (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_CLEAR                  (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_RESET                  0x0


/* Register IPC_IPC_CSR_P1_IPC_INT_MASK*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK_OFFSET                                  0x34
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_INT_MASK */

/* Field IPC_MBX0_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS                  0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX0_INTR_MSK_RESET                0x0

/* Field IPC_MBX1_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX1_INTR_MSK_RESET                0x0

/* Field IPC_MBX2_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS                  2
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX2_INTR_MSK_RESET                0x0

/* Field IPC_MBX3_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS                  3
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_MBX3_INTR_MSK_RESET                0x0

/* Field IPC_LOCK_INTR_MSK definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS                  4
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_INT_MASK__IPC_LOCK_INTR_MSK_RESET                0x0


/* Register IPC_IPC_CSR_P1_IPC_MASK_INT*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT_OFFSET                                  0x38
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MASK_INT */

/* Field IPC_MBX0_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS                  0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX0_MSK_INTR_RESET                0x0

/* Field IPC_MBX1_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS                  1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX1_MSK_INTR_RESET                0x0

/* Field IPC_MBX2_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS                  2
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX2_MSK_INTR_RESET                0x0

/* Field IPC_MBX3_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS                  3
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_MBX3_MSK_INTR_RESET                0x0

/* Field IPC_LOCK_MSK_INTR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS                  4
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_WIDTH                1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_MASK                 (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_SET(x)               (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_CLEAR                (~IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_RESET                0x0


/* Register IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE_OFFSET                           0x3C
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE_SIZE                             32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE_RESET                            0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE */

/* Field IPC_LOCK_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS            0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_WIDTH          32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_MASK           (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_SET(x)         (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_CLEAR          (~IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_INT_ENABLE__IPC_LOCK_INTR_EN_RESET          0x0


/* Register IPC_IPC_CSR_P1_IPC_LOCK_STATUS*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS_OFFSET                               0x40
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS_SIZE                                 32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS_RESET                                0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_LOCK_STATUS */

/* Field IPC_LOCK_STATUS definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS                 0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_WIDTH               32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_MASK                (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_SET(x)              (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_CLEAR               (~IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_STATUS__IPC_LOCK_STATUS_RESET               0x0


/* Register IPC_IPC_CSR_P1_IPC_LOCK_SET*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET_OFFSET                                  0x44
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_LOCK_SET */

/* Field IPC_LOCK_SET definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_POS                       0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_WIDTH                     32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_MASK                      (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_SET(x)                    (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_CLEAR                     (~IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_SET__IPC_LOCK_SET_RESET                     0x0


/* Register IPC_IPC_CSR_P1_IPC_LOCK_CLR*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR_OFFSET                                  0x48
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR_SIZE                                    32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR_RESET                                   0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_LOCK_CLR */

/* Field IPC_LOCK_CLR definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_POS                       0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_WIDTH                     32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_MASK                      (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_SET(x)                    (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_CLEAR                     (~IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_LOCK_CLR__IPC_LOCK_CLR_RESET                     0x0


/* Register IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE_OFFSET                            0x4C
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE_SIZE                              32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE_RESET                             0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE */

/* Field IPC_MBX0_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS       0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX1_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS       1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX2_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS       2
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX3_WRITE_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS       3
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_WIDTH     1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_MASK      (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_SET(x)    (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_CLEAR     (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_WRITE_INTR_EN_RESET     0x0

/* Field IPC_MBX0_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS         4
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX1_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS         5
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX1_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX2_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS         6
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX2_CHG_INTR_EN_RESET       0x0

/* Field IPC_MBX3_CHG_INTR_EN definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS         7
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_WIDTH       1
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_MASK        (0x1 << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_SET(x)      (((x) & 0x1 ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_CLEAR       (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX3_CHG_INTR_EN_RESET       0x0


/* Register IPC_IPC_CSR_P1_IPC_MBX0*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0_OFFSET                                      0x50
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MBX0 */

/* Field IPC_MBX0 definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_POS                               0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX0__IPC_MBX0_RESET                             0x0


/* Register IPC_IPC_CSR_P1_IPC_MBX1*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1_OFFSET                                      0x54
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MBX1 */

/* Field IPC_MBX1 definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_POS                               0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX1__IPC_MBX1_RESET                             0x0


/* Register IPC_IPC_CSR_P1_IPC_MBX2*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2_OFFSET                                      0x58
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MBX2 */

/* Field IPC_MBX2 definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_POS                               0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX2__IPC_MBX2_RESET                             0x0


/* Register IPC_IPC_CSR_P1_IPC_MBX3*/
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3_OFFSET                                      0x5C
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3_SIZE                                        32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3_RESET                                       0x0

/* Fields for register IPC_IPC_CSR_P1_IPC_MBX3 */

/* Field IPC_MBX3 definitions */
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_POS                               0
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_WIDTH                             32
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_MASK                              (0xffffffff << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_SET(x)                            (((x) & 0xffffffff ) << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_POS)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_CLEAR                             (~IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_MASK)
#define IPC_REG_IPC_IPC_CSR_P1_IPC_MBX3__IPC_MBX3_RESET                             0x0

/** \} group_ipc_register_definition */

#endif /* _IPC_REGISTERS_H_ */
