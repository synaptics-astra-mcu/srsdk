/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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

#ifndef _FC_REGISTERS_H_
#define _FC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include "stdint.h"
#include "syna_device.h"

/**
* \addtogroup group_fc_driver_register
* \{
* Driver for the Flight Control peripheral
*
* The Flight Control driver contains the register definition and their structures
*
*/

/*******************************************************************************
*                               Macro Definition
*******************************************************************************/
#define FC_CONFIG_LOG_DEPTH                256
#define FC_CONFIG_FAULT_GRP_NUM            2
#define FC_CONFIG_ASSO_ENTRY_NUM           2
#define FC_CONFIG_INTERRUPT_NUM            16
#define FC_CONFIG_TRIGGER_NUM              8
#define FC_CONFIG_RESET_NUM                8
#define FC_CONFIG_FLOGARRAY_MEM_SIZE       0x400

/*******************************************************************************
*                               Register Definition
*******************************************************************************/
/**
 * \addtogroup group_fc_register_definition
 * \{
 * \brief Register Definition for Flight Control driver
 */

/**
 * \brief Structure defining FC fault registers.
 */
typedef struct {
    __IOM uint32_t INPUT;                         /* 0x000 */
    __IOM uint32_t FLMASK;                        /* 0x004 */
} FC_FAULT_REG_Type;

/**
 * \brief Structure defining FC interrupt registers.
 */
typedef struct {
    __IOM uint32_t CLEAR;                         /* 0x000 */
    __IOM uint32_t TOCTRL;                        /* 0x004 */
    __IOM uint32_t MASK;                          /* 0x008 */
    __IOM uint32_t EDGE;                          /* 0x00C */
    __IM  uint32_t STATUS;                        /* 0x010 */
} FC_INTR_REG_Type;

/**
 * \brief Structure defining FC fault association registers.
 */
typedef struct {
    __IOM uint32_t ENTRY[FC_CONFIG_ASSO_ENTRY_NUM]; /* 0x000 - 0x007 */
} FC_ASSO_REG_Type;

/**
 * \brief Structure defining FC log entry registers.
 */
typedef struct {
    __IOM uint32_t ENTRY;                         /* 0x000 */
} FC_LOG_REG_Type;

/**
 * \brief Structure defining FC driver registers.
 */
typedef struct {
    FC_FAULT_REG_Type FAULT_GRP[FC_CONFIG_FAULT_GRP_NUM]; /* 0x000 - 0x00F */
    FC_INTR_REG_Type INTR_GRP;                   /* 0x010 - 0x023 */
    __IOM uint32_t FLCTRL;                       /* 0x024 */
    __IOM uint32_t INTRCTRL;                     /* 0x028 */
    __IOM uint32_t TRIGCTRL;                     /* 0x02C */
    __IOM uint32_t RSTNCTRL;                     /* 0x030 */
    FC_ASSO_REG_Type INTERRUPT[FC_CONFIG_INTERRUPT_NUM]; /* 0x034 - 0x0B3 */
    FC_ASSO_REG_Type TRIGGER[FC_CONFIG_TRIGGER_NUM];     /* 0x0B4 - 0x0F3 */
    FC_ASSO_REG_Type RESET[FC_CONFIG_RESET_NUM];         /* 0x0F4 - 0x133 */
    uint32_t RESERVED_0x134_0x3FF[179];          /* 0x134 - 0x3FF */
    FC_LOG_REG_Type FCLOG[FC_CONFIG_LOG_DEPTH];  /* 0x400 - 0x7FF */
    __IOM uint32_t SWLOG;                        /* 0x800 */
    __IM  uint32_t FLWCNT;                       /* 0x804 */
    uint32_t RESERVED_0x808_0xBFF[254];          /* 0x808 - 0xBFF */
} FC_REG_Type;
/** \} group_fc_register_definition */
/************************************************************************
                            FC Register
*************************************************************************/

/**
 * \addtogroup group_fc_register_access
 * \{
 * \brief Register Access for Flight Control driver
 */

/* Access macros for FC group registers */
#define FC_FAULT_INPUT(base, grp)           (((FC_REG_Type *)(base))->FAULT_GRP[(grp)].INPUT)
#define FC_FAULT_FLMASK(base, grp)          (((FC_REG_Type *)(base))->FAULT_GRP[(grp)].FLMASK)
#define FC_INTR_CLEAR(base)                 (((FC_REG_Type *)(base))->INTR_GRP.CLEAR)
#define FC_INTR_TOCTRL(base)                (((FC_REG_Type *)(base))->INTR_GRP.TOCTRL)
#define FC_INTR_MASK(base)                  (((FC_REG_Type *)(base))->INTR_GRP.MASK)
#define FC_INTR_EDGE(base)                  (((FC_REG_Type *)(base))->INTR_GRP.EDGE)
#define FC_INTR_STATUS(base)                (((FC_REG_Type *)(base))->INTR_GRP.STATUS)
#define FC_FLCTRL(base)                     (((FC_REG_Type *)(base))->FLCTRL)
#define FC_INTRCTRL(base)                   (((FC_REG_Type *)(base))->INTRCTRL)
#define FC_TRIGCTRL(base)                   (((FC_REG_Type *)(base))->TRIGCTRL)
#define FC_RSTNCTRL(base)                   (((FC_REG_Type *)(base))->RSTNCTRL)
#define FC_INTERRUPT(base, id, entry)       (((FC_REG_Type *)(base))->INTERRUPT[(id)].ENTRY[(entry)])
#define FC_TRIGGER(base, id, entry)         (((FC_REG_Type *)(base))->TRIGGER[(id)].ENTRY[(entry)])
#define FC_RESET(base, id, entry)           (((FC_REG_Type *)(base))->RESET[(id)].ENTRY[(entry)])
#define FC_FCLOG(base, index)               (((FC_REG_Type *)(base))->FCLOG[(index)].ENTRY)
#define FC_SWLOG(base)                      (((FC_REG_Type *)(base))->SWLOG)
#define FC_FLWCNT(base)                     (((FC_REG_Type *)(base))->FLWCNT)
/** \} group_fc_register_access */


/* Register LOG */
#define FC_LOG_OFFSET                       0x0
#define FC_LOG_SIZE                         32
#define FC_LOG_RESET                        0x0

/* Fields for register LOG */

/* Field ID definitions */
#define FC_LOG__ID_POS                      0
#define FC_LOG__ID_WIDTH                    16
#define FC_LOG__ID_MASK                     (0xffff << FC_LOG__ID_POS)
#define FC_LOG__ID_SET(x)                   (((x) & 0xffff) << FC_LOG__ID_POS)
#define FC_LOG__ID_CLEAR                    (~FC_LOG__ID_MASK)
#define FC_LOG__ID_RESET                    0x0


/* Register FAULT */
#define FC_FAULT_OFFSET                     0x0
#define FC_FAULT_SIZE                       32
#define FC_FAULT_RESET                      0x0

/* Fields for register FAULT */

/* Field ENTRY definitions */
#define FC_FAULT__ENTRY_POS                 0
#define FC_FAULT__ENTRY_WIDTH               32
#define FC_FAULT__ENTRY_MASK                (0xffffffff << FC_FAULT__ENTRY_POS)
#define FC_FAULT__ENTRY_SET(x)              (((x) & 0xffffffff) << FC_FAULT__ENTRY_POS)
#define FC_FAULT__ENTRY_CLEAR               (~FC_FAULT__ENTRY_MASK)
#define FC_FAULT__ENTRY_RESET               0x0


/* Register ASSO */
#define FC_ASSO_OFFSET                      0x0
#define FC_ASSO_SIZE                        32
#define FC_ASSO_RESET                       0x0

/* Fields for register ASSO */

/* Field FAULTASSO definitions */
#define FC_ASSO__FAULTASSO_POS              0
#define FC_ASSO__FAULTASSO_WIDTH            32
#define FC_ASSO__FAULTASSO_MASK             (0xffffffff << FC_ASSO__FAULTASSO_POS)
#define FC_ASSO__FAULTASSO_SET(x)           (((x) & 0xffffffff) << FC_ASSO__FAULTASSO_POS)
#define FC_ASSO__FAULTASSO_CLEAR            (~FC_ASSO__FAULTASSO_MASK)
#define FC_ASSO__FAULTASSO_RESET            0x0


/* Register INPUT */
#define FC_INPUT_OFFSET                     0x0
#define FC_INPUT_SIZE                       32
#define FC_INPUT_RESET                      0x0

/* Fields for register INPUT */

/* Field IS_PULSE definitions */
#define FC_INPUT__IS_PULSE_POS              0
#define FC_INPUT__IS_PULSE_WIDTH            32
#define FC_INPUT__IS_PULSE_MASK             (0xffffffff << FC_INPUT__IS_PULSE_POS)
#define FC_INPUT__IS_PULSE_SET(x)           (((x) & 0xffffffff) << FC_INPUT__IS_PULSE_POS)
#define FC_INPUT__IS_PULSE_CLEAR            (~FC_INPUT__IS_PULSE_MASK)
#define FC_INPUT__IS_PULSE_RESET            0x0


/* Register FLMASK */
#define FC_FLMASK_OFFSET                    0x4
#define FC_FLMASK_SIZE                      32
#define FC_FLMASK_RESET                     0x0

/* Fields for register FLMASK */

/* Field MASKBIT definitions */
#define FC_FLMASK__MASKBIT_POS              0
#define FC_FLMASK__MASKBIT_WIDTH            32
#define FC_FLMASK__MASKBIT_MASK             (0xffffffff << FC_FLMASK__MASKBIT_POS)
#define FC_FLMASK__MASKBIT_SET(x)           (((x) & 0xffffffff) << FC_FLMASK__MASKBIT_POS)
#define FC_FLMASK__MASKBIT_CLEAR            (~FC_FLMASK__MASKBIT_MASK)
#define FC_FLMASK__MASKBIT_RESET            0x0


/* Register CLEAR */
#define FC_CLEAR_OFFSET                     0x0
#define FC_CLEAR_SIZE                       32
#define FC_CLEAR_RESET                      0x0

/* Fields for register CLEAR */

/* Field CLEAR definitions */
#define FC_CLEAR__CLEAR_POS                 0
#define FC_CLEAR__CLEAR_WIDTH               32
#define FC_CLEAR__CLEAR_MASK                (0xffffffff << FC_CLEAR__CLEAR_POS)
#define FC_CLEAR__CLEAR_SET(x)              (((x) & 0xffffffff) << FC_CLEAR__CLEAR_POS)
#define FC_CLEAR__CLEAR_CLEAR               (~FC_CLEAR__CLEAR_MASK)
#define FC_CLEAR__CLEAR_RESET               0x0


/* Register TOCTRL */
#define FC_TOCTRL_OFFSET                    0x4
#define FC_TOCTRL_SIZE                      32
#define FC_TOCTRL_RESET                     0x0

/* Fields for register TOCTRL */

/* Field TOC_EN definitions */
#define FC_TOCTRL__TOC_EN_POS               0
#define FC_TOCTRL__TOC_EN_WIDTH             32
#define FC_TOCTRL__TOC_EN_MASK              (0xffffffff << FC_TOCTRL__TOC_EN_POS)
#define FC_TOCTRL__TOC_EN_SET(x)            (((x) & 0xffffffff) << FC_TOCTRL__TOC_EN_POS)
#define FC_TOCTRL__TOC_EN_CLEAR             (~FC_TOCTRL__TOC_EN_MASK)
#define FC_TOCTRL__TOC_EN_RESET             0x0


/* Register MASK */
#define FC_MASK_OFFSET                      0x8
#define FC_MASK_SIZE                        32
#define FC_MASK_RESET                       0x0

/* Fields for register MASK */

/* Field MASKBIT definitions */
#define FC_MASK__MASKBIT_POS                0
#define FC_MASK__MASKBIT_WIDTH              32
#define FC_MASK__MASKBIT_MASK               (0xffffffff << FC_MASK__MASKBIT_POS)
#define FC_MASK__MASKBIT_SET(x)             (((x) & 0xffffffff) << FC_MASK__MASKBIT_POS)
#define FC_MASK__MASKBIT_CLEAR              (~FC_MASK__MASKBIT_MASK)
#define FC_MASK__MASKBIT_RESET              0x0


/* Register EDGE */
#define FC_EDGE_OFFSET                      0xC
#define FC_EDGE_SIZE                        32
#define FC_EDGE_RESET                       0x0

/* Fields for register EDGE */

/* Field IS_EDGE definitions */
#define FC_EDGE__IS_EDGE_POS                0
#define FC_EDGE__IS_EDGE_WIDTH              32
#define FC_EDGE__IS_EDGE_MASK               (0xffffffff << FC_EDGE__IS_EDGE_POS)
#define FC_EDGE__IS_EDGE_SET(x)             (((x) & 0xffffffff) << FC_EDGE__IS_EDGE_POS)
#define FC_EDGE__IS_EDGE_CLEAR              (~FC_EDGE__IS_EDGE_MASK)
#define FC_EDGE__IS_EDGE_RESET              0x0


/* Register STATUS */
#define FC_STATUS_OFFSET                    0x10
#define FC_STATUS_SIZE                      32
#define FC_STATUS_RESET                     0x0

/* Fields for register STATUS */

/* Field FLAG definitions */
#define FC_STATUS__FLAG_POS                 0
#define FC_STATUS__FLAG_WIDTH               32
#define FC_STATUS__FLAG_MASK                (0xffffffff << FC_STATUS__FLAG_POS)
#define FC_STATUS__FLAG_SET(x)              (((x) & 0xffffffff) << FC_STATUS__FLAG_POS)
#define FC_STATUS__FLAG_CLEAR               (~FC_STATUS__FLAG_MASK)
#define FC_STATUS__FLAG_RESET               0x0


/* Register FLCTRL */
#define FC_FLCTRL_OFFSET                    0x24
#define FC_FLCTRL_SIZE                      32
#define FC_FLCTRL_RESET                     0x0

/* Fields for register FLCTRL */

/* Field ERASE definitions */
#define FC_FLCTRL__ERASE_POS                0
#define FC_FLCTRL__ERASE_WIDTH              1
#define FC_FLCTRL__ERASE_MASK               (0x1 << FC_FLCTRL__ERASE_POS)
#define FC_FLCTRL__ERASE_SET(x)             (((x) & 0x1) << FC_FLCTRL__ERASE_POS)
#define FC_FLCTRL__ERASE_CLEAR              (~FC_FLCTRL__ERASE_MASK)
#define FC_FLCTRL__ERASE_RESET              0x0


/* Register INTRCTRL */
#define FC_INTRCTRL_OFFSET                  0x28
#define FC_INTRCTRL_SIZE                    32
#define FC_INTRCTRL_RESET                   0x0

/* Fields for register INTRCTRL */

/* Field TIMEOUT definitions */
#define FC_INTRCTRL__TIMEOUT_POS            0
#define FC_INTRCTRL__TIMEOUT_WIDTH          12
#define FC_INTRCTRL__TIMEOUT_MASK           (0xfff << FC_INTRCTRL__TIMEOUT_POS)
#define FC_INTRCTRL__TIMEOUT_SET(x)         (((x) & 0xfff) << FC_INTRCTRL__TIMEOUT_POS)
#define FC_INTRCTRL__TIMEOUT_CLEAR          (~FC_INTRCTRL__TIMEOUT_MASK)
#define FC_INTRCTRL__TIMEOUT_RESET          0x0


/* Register TRIGCTRL */
#define FC_TRIGCTRL_OFFSET                  0x2C
#define FC_TRIGCTRL_SIZE                    32
#define FC_TRIGCTRL_RESET                   0x0

/* Fields for register TRIGCTRL */

/* Field TPLS_WIDTH definitions */
#define FC_TRIGCTRL__TPLS_WIDTH_POS         0
#define FC_TRIGCTRL__TPLS_WIDTH_WIDTH       12
#define FC_TRIGCTRL__TPLS_WIDTH_MASK        (0xfff << FC_TRIGCTRL__TPLS_WIDTH_POS)
#define FC_TRIGCTRL__TPLS_WIDTH_SET(x)      (((x) & 0xfff) << FC_TRIGCTRL__TPLS_WIDTH_POS)
#define FC_TRIGCTRL__TPLS_WIDTH_CLEAR       (~FC_TRIGCTRL__TPLS_WIDTH_MASK)
#define FC_TRIGCTRL__TPLS_WIDTH_RESET       0x0


/* Register RSTNCTRL */
#define FC_RSTNCTRL_OFFSET                  0x30
#define FC_RSTNCTRL_SIZE                    32
#define FC_RSTNCTRL_RESET                   0x0

/* Fields for register RSTNCTRL */

/* Field RPLS_WIDTH definitions */
#define FC_RSTNCTRL__RPLS_WIDTH_POS         0
#define FC_RSTNCTRL__RPLS_WIDTH_WIDTH       12
#define FC_RSTNCTRL__RPLS_WIDTH_MASK        (0xfff << FC_RSTNCTRL__RPLS_WIDTH_POS)
#define FC_RSTNCTRL__RPLS_WIDTH_SET(x)      (((x) & 0xfff) << FC_RSTNCTRL__RPLS_WIDTH_POS)
#define FC_RSTNCTRL__RPLS_WIDTH_CLEAR       (~FC_RSTNCTRL__RPLS_WIDTH_MASK)
#define FC_RSTNCTRL__RPLS_WIDTH_RESET       0x0


/* Register SWLOG */
#define FC_SWLOG_OFFSET                     0x800
#define FC_SWLOG_SIZE                       32
#define FC_SWLOG_RESET                      0x0

/* Fields for register SWLOG */

/* Field VAL definitions */
#define FC_SWLOG__VAL_POS                   0
#define FC_SWLOG__VAL_WIDTH                 32
#define FC_SWLOG__VAL_MASK                  (0xffffffff << FC_SWLOG__VAL_POS)
#define FC_SWLOG__VAL_SET(x)                (((x) & 0xffffffff) << FC_SWLOG__VAL_POS)
#define FC_SWLOG__VAL_CLEAR                 (~FC_SWLOG__VAL_MASK)
#define FC_SWLOG__VAL_RESET                 0x0


/* Register FLWCNT */
#define FC_FLWCNT_OFFSET                    0x804
#define FC_FLWCNT_SIZE                      32
#define FC_FLWCNT_RESET                     0x0

/* Fields for register FLWCNT */

/* Field COUNTER definitions */
#define FC_FLWCNT__COUNTER_POS              0
#define FC_FLWCNT__COUNTER_WIDTH            16
#define FC_FLWCNT__COUNTER_MASK             (0xffff << FC_FLWCNT__COUNTER_POS)
#define FC_FLWCNT__COUNTER_SET(x)           (((x) & 0xffff) << FC_FLWCNT__COUNTER_POS)
#define FC_FLWCNT__COUNTER_CLEAR            (~FC_FLWCNT__COUNTER_MASK)
#define FC_FLWCNT__COUNTER_RESET            0x0

#ifdef __cplusplus
}
#endif

#endif /* _FC_REGISTERS_H_ */
