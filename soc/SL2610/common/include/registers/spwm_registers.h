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

#ifndef _SPWM_REGISTERS_H_
#define _SPWM_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include "stdint.h"
#include "syna_device.h"

/**
* \addtogroup group_spwm_driver_register
* \{
* Driver for the SPWM peripheral
*
* The SPWM driver contains the register definition and their structures
*
*/
/*******************************************************************************
*                               Macro Definition
*******************************************************************************/
#define SPWM_CONFIG_GROUP_INSTANCE_NUM     12
#define SPWM_CONFIG_CLKDIV_INSTANCE_NUM    6
#define SPWM_CONFIG_DESC_INSTANCE_NUM      3
#define SPWM_CONFIG_DESC_MEM_SIZE          0x800
#define SPWM_CONFIG_GROUP_TRIGGER_NUM      8

/*******************************************************************************
*                               Register Definition
*******************************************************************************/
/**
 * \addtogroup group_spwm_register_definition
 * \{
 * \brief Register Definition for SPWM driver
 */

/**
 * \brief Structure defining SPWM driver registers.
 */
typedef struct {
    struct {
        __IOM uint32_t CLK_CTRL;             /* 0x000 + 0x00 */
        __IOM uint32_t CTRL;                 /* 0x000 + 0x04 */
        __IM  uint32_t STATUS;               /* 0x000 + 0x08 */
        __IOM uint32_t CC0;                  /* 0x000 + 0x0C */
        __IOM uint32_t CC1;                  /* 0x000 + 0x10 */
        __IOM uint32_t PERIOD;               /* 0x000 + 0x14 */
        __IOM uint32_t COUNTER;              /* 0x000 + 0x18 */
        __IOM uint32_t PWM_CTRL;             /* 0x000 + 0x1C */
        __IOM uint32_t LINE_SEL;             /* 0x000 + 0x20 */
        __IOM uint32_t CC0_BUFF;             /* 0x000 + 0x24 */
        __IOM uint32_t CC1_BUFF;             /* 0x000 + 0x28 */
        __IOM uint32_t PERIOD_BUFF;          /* 0x000 + 0x2C */
        __IOM uint32_t LINE_SEL_BUFF;        /* 0x000 + 0x30 */
        __IOM uint32_t TRIN_CTRL0;           /* 0x000 + 0x34 */
        __IOM uint32_t TRIN_CTRL1;           /* 0x000 + 0x38 */
        __IOM uint32_t TRIN_EDGE_SEL;        /* 0x000 + 0x3C */
        __IOM uint32_t TROUT_SEL;            /* 0x000 + 0x40 */
        __IOM uint32_t TR_CMD;               /* 0x000 + 0x44 */
        __IOM uint32_t INTR_STA;             /* 0x000 + 0x48 */
        __IOM uint32_t INTR_SET;             /* 0x000 + 0x4C */
        __IOM uint32_t INTR_MASK;            /* 0x000 + 0x50 */
        __IM  uint32_t INTR_MASKED;          /* 0x000 + 0x54 */
        __IOM uint32_t DEADTIME;             /* 0x000 + 0x58 */
        __IOM uint32_t SEMA_CTRL;            /* 0x000 + 0x5C */
        __IOM  uint32_t SEMA_STS;            /* 0x000 + 0x60 */
    } GROUP[SPWM_CONFIG_GROUP_INSTANCE_NUM]; /* 0x000 - 0x4AF */

    struct {
        __IOM uint32_t DIVCTRL;                /* 0x4B0 */
        __IM  uint32_t DIVSTS;                 /* 0x4B4 */
    } CLKDIV[SPWM_CONFIG_CLKDIV_INSTANCE_NUM]; /* 0x4B0 - 0x4DF */

    struct {
        __IOM uint32_t CTRL;                   /* 0x4E0 */
        __IOM uint32_t BASE;                   /* 0x4E4 */
        __IOM  uint32_t STS;                   /* 0x4E8 */
    } DSCCFG[SPWM_CONFIG_DESC_INSTANCE_NUM];   /* 0x4E0 - 0x503 */

    __IOM uint32_t DIV_CMD;                    /* 0x504 */
    __IOM uint32_t OTRIGCLK_CTRL;              /* 0x508 */
    __IOM uint32_t GRP_TR_CMD;                 /* 0x50C */
    uint32_t RESERVED_0x510_0x7FC[188];        /* 0x510 - 0x7FC */
    __IOM uint32_t MEM[SPWM_CONFIG_DESC_MEM_SIZE / sizeof(uint32_t)]; /* 0x800 - 0xFFC */
} SPWM_REG_Type;

/* Access macros for SPWM group registers */
#define SPWM_GRP_CLK_CTRL(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].CLK_CTRL)
#define SPWM_GRP_CTRL(base, grp)            (((SPWM_REG_Type *)(base))->GROUP[(grp)].CTRL)
#define SPWM_GRP_STATUS(base, grp)          (((SPWM_REG_Type *)(base))->GROUP[(grp)].STATUS)
#define SPWM_GRP_CC0(base, grp)             (((SPWM_REG_Type *)(base))->GROUP[(grp)].CC0)
#define SPWM_GRP_CC1(base, grp)             (((SPWM_REG_Type *)(base))->GROUP[(grp)].CC1)
#define SPWM_GRP_PERIOD(base, grp)          (((SPWM_REG_Type *)(base))->GROUP[(grp)].PERIOD)
#define SPWM_GRP_COUNTER(base, grp)         (((SPWM_REG_Type *)(base))->GROUP[(grp)].COUNTER)
#define SPWM_GRP_PWM_CTRL(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].PWM_CTRL)
#define SPWM_GRP_LINE_SEL(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].LINE_SEL)
#define SPWM_GRP_CC0_BUFF(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].CC0_BUFF)
#define SPWM_GRP_CC1_BUFF(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].CC1_BUFF)
#define SPWM_GRP_PERIOD_BUFF(base, grp)     (((SPWM_REG_Type *)(base))->GROUP[(grp)].PERIOD_BUFF)
#define SPWM_GRP_LINE_SEL_BUFF(base, grp)   (((SPWM_REG_Type *)(base))->GROUP[(grp)].LINE_SEL_BUFF)
#define SPWM_GRP_TRIN_CTRL0(base, grp)      (((SPWM_REG_Type *)(base))->GROUP[(grp)].TRIN_CTRL0)
#define SPWM_GRP_TRIN_CTRL1(base, grp)      (((SPWM_REG_Type *)(base))->GROUP[(grp)].TRIN_CTRL1)
#define SPWM_GRP_TRIN_EDGE_SEL(base, grp)   (((SPWM_REG_Type *)(base))->GROUP[(grp)].TRIN_EDGE_SEL)
#define SPWM_GRP_TROUT_SEL(base, grp)       (((SPWM_REG_Type *)(base))->GROUP[(grp)].TROUT_SEL)
#define SPWM_GRP_TR_CMD(base, grp)          (((SPWM_REG_Type *)(base))->GROUP[(grp)].TR_CMD)
#define SPWM_GRP_INTR_STA(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].INTR_STA)
#define SPWM_GRP_INTR_SET(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].INTR_SET)
#define SPWM_GRP_INTR_MASK(base, grp)       (((SPWM_REG_Type *)(base))->GROUP[(grp)].INTR_MASK)
#define SPWM_GRP_INTR_MASKED(base, grp)     (((SPWM_REG_Type *)(base))->GROUP[(grp)].INTR_MASKED)
#define SPWM_GRP_DEADTIME(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].DEADTIME)
#define SPWM_GRP_SEMA_CTRL(base, grp)       (((SPWM_REG_Type *)(base))->GROUP[(grp)].SEMA_CTRL)
#define SPWM_GRP_SEMA_STS(base, grp)        (((SPWM_REG_Type *)(base))->GROUP[(grp)].SEMA_STS)

/* Access macros for SPWM clock dividers */
#define SPWM_CLKDIV_DIVCTRL(base, id)       (((SPWM_REG_Type *)(base))->CLKDIV[(id)].DIVCTRL)
#define SPWM_CLKDIV_DIVSTS(base, id)        (((SPWM_REG_Type *)(base))->CLKDIV[(id)].DIVSTS)

/* Access macros for SPWM descriptor config */
#define SPWM_DSCCFG_CTRL(base, id)          (((SPWM_REG_Type *)(base))->DSCCFG[(id)].CTRL)
#define SPWM_DSCCFG_BASE(base, id)          (((SPWM_REG_Type *)(base))->DSCCFG[(id)].BASE)
#define SPWM_DSCCFG_STS(base, id)           (((SPWM_REG_Type *)(base))->DSCCFG[(id)].STS)

/* Access macros for global SPWM registers */
#define SPWM_DIV_CMD(base)                  (((SPWM_REG_Type *)(base))->DIV_CMD)
#define SPWM_OTRIGCLK_CTRL(base)            (((SPWM_REG_Type *)(base))->OTRIGCLK_CTRL)
#define SPWM_TR_CMD(base)                   (((SPWM_REG_Type *)(base))->GRP_TR_CMD)
#define SPWM_MEM(base, index)               (((SPWM_REG_Type *)(base))->MEM[(index)])

/* SPWM Registers Warpper Macros */
#define SPWM_MASK(reg,field)       (SPWM_##reg##_##field##_MASK)
#define SPWM_LSB(reg,field)        (SPWM_##reg##_##field##_LSB)
#define SPWM_BITS(reg,field)       ((SPWM_##reg##_##field##_MASK) << (SPWM_##reg##_##field##_LSB))

#define SPWM_INTR_MASK(field)      (0x1)
#define SPWM_INTR_LSB(field)       (SPWM_INTR_##field##_LSB)
#define SPWM_INTR_BIT(field)       (0x1 << (SPWM_INTR_##field##_LSB))


/* SPWM Registers Helper Macros*/
#define SPWM_REG_FORMAT_LINE_SEL(out,compl)  ((((uint32_t)(out) &                               \
                                SPWM_GRP_LINE_SEL_OUT_SEL_MASK) <<                              \
                                SPWM_GRP_LINE_SEL_OUT_SEL_LSB) |                                \
                                (((uint32_t)(compl) & SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_MASK) <<  \
                                SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_LSB))

/* SPWM Registers Defs */

/* Fields for Register CLK_CTRL */
#define SPWM_GRP_CLK_CTRL_CLKDIV_SEL_MASK                0xF
#define SPWM_GRP_CLK_CTRL_CLKDIV_SEL_LSB                 0

/* Fields for Register CTRL */
#define SPWM_GRP_CTRL_AUTO_RELOAD_CC0_MASK               0x1
#define SPWM_GRP_CTRL_AUTO_RELOAD_CC0_LSB                0

#define SPWM_GRP_CTRL_AUTO_RELOAD_CC1_MASK               0x1
#define SPWM_GRP_CTRL_AUTO_RELOAD_CC1_LSB                1

#define SPWM_GRP_CTRL_AUTO_RELOAD_PERIOD_MASK            0x1
#define SPWM_GRP_CTRL_AUTO_RELOAD_PERIOD_LSB             2

#define SPWM_GRP_CTRL_AUTO_RELOAD_LINE_SEL_MASK          0x1
#define SPWM_GRP_CTRL_AUTO_RELOAD_LINE_SEL_LSB           3

#define SPWM_GRP_CTRL_CC0_MATCH_UP_EN_MASK               0x1
#define SPWM_GRP_CTRL_CC0_MATCH_UP_EN_LSB                4

#define SPWM_GRP_CTRL_CC0_MATCH_DOWN_EN_MASK             0x1
#define SPWM_GRP_CTRL_CC0_MATCH_DOWN_EN_LSB              5

#define SPWM_GRP_CTRL_CC1_MATCH_UP_EN_MASK               0x1
#define SPWM_GRP_CTRL_CC1_MATCH_UP_EN_LSB                6

#define SPWM_GRP_CTRL_CC1_MATCH_DOWN_EN_MASK             0x1
#define SPWM_GRP_CTRL_CC1_MATCH_DOWN_EN_LSB              7

#define SPWM_GRP_CTRL_PWM_IMM_KILL_MASK                  0x1
#define SPWM_GRP_CTRL_PWM_IMM_KILL_LSB                   8

#define SPWM_GRP_CTRL_PWM_STOP_ON_KILL_MASK              0x1
#define SPWM_GRP_CTRL_PWM_STOP_ON_KILL_LSB               9

#define SPWM_GRP_CTRL_PWM_SYNC_KILL_MASK                 0x1
#define SPWM_GRP_CTRL_PWM_SYNC_KILL_LSB                  10

#define SPWM_GRP_CTRL_PWM_DISABLE_MODE_MASK              0x3
#define SPWM_GRP_CTRL_PWM_DISABLE_MODE_LSB               12

#define SPWM_GRP_CTRL_UP_DOWN_MODE_MASK                  0x3
#define SPWM_GRP_CTRL_UP_DOWN_MODE_LSB                   16

#define SPWM_GRP_CTRL_ONE_SHOT_MASK                      0x1
#define SPWM_GRP_CTRL_ONE_SHOT_LSB                       18

#define SPWM_GRP_CTRL_QUAD_ENCODING_MODE_MASK            0x3
#define SPWM_GRP_CTRL_QUAD_ENCODING_MODE_LSB             20

#define SPWM_GRP_CTRL_LINE_OUT_INV_MASK                  0x1
#define SPWM_GRP_CTRL_LINE_OUT_INV_LSB                   20

#define SPWM_GRP_CTRL_LINE_COMPL_OUT_INV_MASK            0x1
#define SPWM_GRP_CTRL_LINE_COMPL_OUT_INV_LSB             21

#define SPWM_GRP_CTRL_MODE_MASK                          0x7
#define SPWM_GRP_CTRL_MODE_LSB                           24

#define SPWM_GRP_CTRL_DBG_FREEZE_EN_MASK                 0x1
#define SPWM_GRP_CTRL_DBG_FREEZE_EN_LSB                  30

#define SPWM_GRP_CTRL_ENABLED_MASK                       0x1
#define SPWM_GRP_CTRL_ENABLED_LSB                        31

/* Fields for Register STATUS */
#define SPWM_GRP_STATUS_DOWN_MASK                        0x1
#define SPWM_GRP_STATUS_DOWN_LSB                         0

#define SPWM_GRP_STATUS_TR_CAPTURE0_MASK                 0x1
#define SPWM_GRP_STATUS_TR_CAPTURE0_LSB                  4

#define SPWM_GRP_STATUS_TR_COUNT_MASK                    0x1
#define SPWM_GRP_STATUS_TR_COUNT_LSB                     5

#define SPWM_GRP_STATUS_TR_RELOAD_MASK                   0x1
#define SPWM_GRP_STATUS_TR_RELOAD_LSB                    6

#define SPWM_GRP_STATUS_TR_STOP_MASK                     0x1
#define SPWM_GRP_STATUS_TR_STOP_LSB                      7

#define SPWM_GRP_STATUS_TR_START_MASK                    0x1
#define SPWM_GRP_STATUS_TR_START_LSB                     8

#define SPWM_GRP_STATUS_TR_CAPTURE1_MASK                 0x1
#define SPWM_GRP_STATUS_TR_CAPTURE1_LSB                  9

#define SPWM_GRP_STATUS_LINE_OUT_MASK                    0x1
#define SPWM_GRP_STATUS_LINE_OUT_LSB                     10

#define SPWM_GRP_STATUS_LINE_COMPL_OUT_MASK              0x1
#define SPWM_GRP_STATUS_LINE_COMPL_OUT_LSB               11

#define SPWM_GRP_STATUS_RUNNING_MASK                     0x1
#define SPWM_GRP_STATUS_RUNNING_LSB                      15

#define SPWM_GRP_STATUS_DT_CNT_MASK                      0xFFFF
#define SPWM_GRP_STATUS_DT_CNT_LSB                       16

/* Fields for Register PWM_CTRL */
#define SPWM_GRP_PWM_CTRL_CC0_MATCH_MODE_MASK            0x3
#define SPWM_GRP_PWM_CTRL_CC0_MATCH_MODE_LSB             0

#define SPWM_GRP_PWM_CTRL_OVERFLOW_MODE_MASK             0x3
#define SPWM_GRP_PWM_CTRL_OVERFLOW_MODE_LSB              2

#define SPWM_GRP_PWM_CTRL_UNDERFLOW_MODE_MASK            0x3
#define SPWM_GRP_PWM_CTRL_UNDERFLOW_MODE_LSB             4

#define SPWM_GRP_PWM_CTRL_CC1_MATCH_MODE_MASK            0x3
#define SPWM_GRP_PWM_CTRL_CC1_MATCH_MODE_LSB             6

/* Fields for Register LINE_SEL */
#define SPWM_GRP_LINE_SEL_OUT_SEL_MASK                   0x7
#define SPWM_GRP_LINE_SEL_OUT_SEL_LSB                    0

#define SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_MASK             0x7
#define SPWM_GRP_LINE_SEL_COMPL_OUT_SEL_LSB              4

/* Fields for Register TRIN_CTRL0 */
#define SPWM_GRP_TRIN_CTRL0_CAPTURE0_SEL_MASK            0xFF
#define SPWM_GRP_TRIN_CTRL0_CAPTURE0_SEL_LSB             0

#define SPWM_GRP_TRIN_CTRL0_COUNT_SEL_MASK               0xFF
#define SPWM_GRP_TRIN_CTRL0_COUNT_SEL_LSB                8

#define SPWM_GRP_TRIN_CTRL0_RELOAD_SEL_MASK              0xFF
#define SPWM_GRP_TRIN_CTRL0_RELOAD_SEL_LSB               16

#define SPWM_GRP_TRIN_CTRL0_STOP_SEL_MASK                0xFF
#define SPWM_GRP_TRIN_CTRL0_STOP_SEL_LSB                 24

/* Fields for Register TRIN_CTRL1 */
#define SPWM_GRP_TRIN_CTRL1_START_SEL_MASK               0xFF
#define SPWM_GRP_TRIN_CTRL1_START_SEL_LSB                0

#define SPWM_GRP_TRIN_CTRL1_CAPTURE1_SEL_MASK            0xFF
#define SPWM_GRP_TRIN_CTRL1_CAPTURE1_SEL_LSB             8

#define SPWM_GRP_TRIN_CTRL1_CAPTURE0_INV_MASK            0x1
#define SPWM_GRP_TRIN_CTRL1_CAPTURE0_INV_LSB             16

#define SPWM_GRP_TRIN_CTRL1_COUNT_INV_MASK               0x1
#define SPWM_GRP_TRIN_CTRL1_COUNT_INV_LSB                17

#define SPWM_GRP_TRIN_CTRL1_RELOAD_INV_MASK              0x1
#define SPWM_GRP_TRIN_CTRL1_RELOAD_INV_LSB               18

#define SPWM_GRP_TRIN_CTRL1_STOP_INV_MASK                0x1
#define SPWM_GRP_TRIN_CTRL1_STOP_INV_LSB                 19

#define SPWM_GRP_TRIN_CTRL1_START_INV_MASK               0x1
#define SPWM_GRP_TRIN_CTRL1_START_INV_LSB                20

#define SPWM_GRP_TRIN_CTRL1_CAPTURE1_INV_MASK            0x1
#define SPWM_GRP_TRIN_CTRL1_CAPTURE1_INV_LSB             21

/* Fields for Register TRIN_EDGE_SEL */
#define SPWM_GRP_TRIN_EDGE_SEL_CAPTURE0_EDGE_MASK        0x3
#define SPWM_GRP_TRIN_EDGE_SEL_CAPTURE0_EDGE_LSB         0

#define SPWM_GRP_TRIN_EDGE_SEL_COUNT_EDGE_MASK           0x3
#define SPWM_GRP_TRIN_EDGE_SEL_COUNT_EDGE_LSB            2

#define SPWM_GRP_TRIN_EDGE_SEL_RELOAD_EDGE_MASK          0x3
#define SPWM_GRP_TRIN_EDGE_SEL_RELOAD_EDGE_LSB           4

#define SPWM_GRP_TRIN_EDGE_SEL_STOP_EDGE_MASK            0x3
#define SPWM_GRP_TRIN_EDGE_SEL_STOP_EDGE_LSB             6

#define SPWM_GRP_TRIN_EDGE_SEL_START_EDGE_MASK           0x3
#define SPWM_GRP_TRIN_EDGE_SEL_START_EDGE_LSB            8

#define SPWM_GRP_TRIN_EDGE_SEL_CAPTURE1_EDGE_MASK        0x3
#define SPWM_GRP_TRIN_EDGE_SEL_CAPTURE1_EDGE_LSB         10

/* Fields for Register TROUT_SEL */
#define SPWM_GRP_TROUT_SEL_OUT0_MASK                     0x7
#define SPWM_GRP_TROUT_SEL_OUT0_LSB                      0

#define SPWM_GRP_TROUT_SEL_OUT1_MASK                     0x7
#define SPWM_GRP_TROUT_SEL_OUT1_LSB                      4

/* Fields for Register TR_CMD */
#define SPWM_GRP_TR_CMD_CAPTURE0_MASK                    0x1
#define SPWM_GRP_TR_CMD_CAPTURE0_LSB                     0

#define SPWM_GRP_TR_CMD_RELOAD_MASK                      0x1
#define SPWM_GRP_TR_CMD_RELOAD_LSB                       2

#define SPWM_GRP_TR_CMD_STOP_MASK                        0x1
#define SPWM_GRP_TR_CMD_STOP_LSB                         3

#define SPWM_GRP_TR_CMD_START_MASK                       0x1
#define SPWM_GRP_TR_CMD_START_LSB                        4

#define SPWM_GRP_TR_CMD_CAPTURE1_MASK                    0x1
#define SPWM_GRP_TR_CMD_CAPTURE1_LSB                     5

/* Fields for Register INTR_STA */
#define SPWM_GRP_INTR_STA_TC_MASK                        0x1
#define SPWM_GRP_INTR_STA_TC_LSB                         0

#define SPWM_GRP_INTR_STA_CC0_MATCH_MASK                 0x1
#define SPWM_GRP_INTR_STA_CC0_MATCH_LSB                  1

#define SPWM_GRP_INTR_STA_CC1_MATCH_MASK                 0x1
#define SPWM_GRP_INTR_STA_CC1_MATCH_LSB                  2

/* Fields for Register INTR_SET */
#define SPWM_GRP_INTR_SET_TC_MASK                        0x1
#define SPWM_GRP_INTR_SET_TC_LSB                         0

#define SPWM_GRP_INTR_SET_CC0_MATCH_MASK                 0x1
#define SPWM_GRP_INTR_SET_CC0_MATCH_LSB                  1

#define SPWM_GRP_INTR_SET_CC1_MATCH_MASK                 0x1
#define SPWM_GRP_INTR_SET_CC1_MATCH_LSB                  2

/* Fields for Register INTR_MASK */
#define SPWM_GRP_INTR_MASK_TC_MASK                       0x1
#define SPWM_GRP_INTR_MASK_TC_LSB                        0

#define SPWM_GRP_INTR_MASK_CC0_MATCH_MASK                0x1
#define SPWM_GRP_INTR_MASK_CC0_MATCH_LSB                 1

#define SPWM_GRP_INTR_MASK_CC1_MATCH_MASK                0x1
#define SPWM_GRP_INTR_MASK_CC1_MATCH_LSB                 2

/* Fields for Register INTR Masked */
#define SPWM_GRP_INTR_MASKED_TC_MASK                     0x1
#define SPWM_GRP_INTR_MASKED_TC_LSB                      0

#define SPWM_GRP_INTR_MASKED_CC0_MATCH_MASK              0x1
#define SPWM_GRP_INTR_MASKED_CC0_MATCH_LSB               1

#define SPWM_GRP_INTR_MASKED_CC1_MATCH_MASK              0x1
#define SPWM_GRP_INTR_MASKED_CC1_MATCH_LSB               2

/* Fields for Register DEADTIME */
#define SPWM_GRP_DEADTIME_DT_LINE_OUT_MASK               0xFFFF
#define SPWM_GRP_DEADTIME_DT_LINE_OUT_LSB                0

#define SPWM_GRP_DEADTIME_PRE_SCALING_MASK               0x7
#define SPWM_GRP_DEADTIME_PRE_SCALING_LSB                0

#define SPWM_GRP_DEADTIME_DT_LINE_COMPL_OUT_MASK         0xFFFF
#define SPWM_GRP_DEADTIME_DT_LINE_COMPL_OUT_LSB          16

/* Fields for Register SEMA_CTRL */
#define SPWM_GRP_SEMA_CTRL_SEMA0_SEL_MASK                0x7
#define SPWM_GRP_SEMA_CTRL_SEMA0_SEL_LSB                 0

#define SPWM_GRP_SEMA_CTRL_SEMA1_SEL_MASK                0x7
#define SPWM_GRP_SEMA_CTRL_SEMA1_SEL_LSB                 4

/* Fields for Register SEMA_STS */
#define SPWM_GRP_SEMA_STS_SEMA0_VAL_MASK                 0x1
#define SPWM_GRP_SEMA_STS_SEMA0_VAL_LSB                  0

#define SPWM_GRP_SEMA_STS_SEMA1_VAL_MASK                 0x1
#define SPWM_GRP_SEMA_STS_SEMA1_VAL_LSB                  1

/* Fields for Register CLKDIV_DIVCTRL */
#define SPWM_CLKDIV_DIVCTRL_INT_DIV_MASK                 0xFFFFFF
#define SPWM_CLKDIV_DIVCTRL_INT_DIV_LSB                  0

#define SPWM_CLKDIV_DIVCTRL_FRA_DIV_MASK                 0x1F
#define SPWM_CLKDIV_DIVCTRL_FRA_DIV_LSB                  24

/* Fields for Register CLKDIV_DIVSTS */
#define SPWM_CLKDIV_DIVSTS_EN_MASK                       0x1
#define SPWM_CLKDIV_DIVSTS_EN_LSB                        0

/* Fields for Register DSCCFG_CTRL */
#define SPWM_DSCCFG_CTRL_CMD_REQ_MASK                    0x1
#define SPWM_DSCCFG_CTRL_CMD_REQ_LSB                     0

#define SPWM_DSCCFG_CTRL_CMD_DONE_MASK_MASK              0x1
#define SPWM_DSCCFG_CTRL_CMD_DONE_MASK_LSB               31

/* Fields for Register DSCCFG_BASE */
#define SPWM_DSCCFG_BASE_DSCMEM_ADDR_MASK                0x7FF
#define SPWM_DSCCFG_BASE_DSCMEM_ADDR_LSB                 0

/* Fields for Register DSCCFG_STS */
#define SPWM_DSCCFG_STS_IDLE_MASK                        0x1
#define SPWM_DSCCFG_STS_IDLE_LSB                         0

#define SPWM_DSCCFG_STS_CMD_DONE_MASK                    0x1
#define SPWM_DSCCFG_STS_CMD_DONE_LSB                     1

/* Fields for Register DIV_CMD */
#define SPWM_DIV_CMD_DIV_SEL_MASK                        0xF
#define SPWM_DIV_CMD_DIV_SEL_LSB                         0

#define SPWM_DIV_CMD_PA_DIV_SEL_MASK                     0x1
#define SPWM_DIV_CMD_PA_DIV_SEL_LSB                      8

#define SPWM_DIV_CMD_DISABLE_MASK                        0x1
#define SPWM_DIV_CMD_DISABLE_LSB                         30

#define SPWM_DIV_CMD_ENABLE_MASK                         0x1
#define SPWM_DIV_CMD_ENABLE_LSB                          31

/* Fields for Register OTRIGCLK_CTRL */
#define SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_MASK               0xF
#define SPWM_OTRIGCLK_CTRL_CLKDIV_SEL_LSB                0

/* Bit-field definitions for SPWM Descriptor CFG Header */
#define SPWM_CFG_HDR_REG_OFFSET_MASK                     0x0000FFFFu
#define SPWM_CFG_HDR_REG_OFFSET_SHIFT                    0

#define SPWM_CFG_HDR_NUM_VAL_MASK                        0x0FFF0000u
#define SPWM_CFG_HDR_NUM_VAL_SHIFT                       16

#define SPWM_CFG_HDR_DESC_ID_MASK                        0x70000000u
#define SPWM_CFG_HDR_DESC_ID_SHIFT                       28

#define SPWM_CFG_HDR_LAST_MASK                           0x80000000u
#define SPWM_CFG_HDR_LAST_SHIFT                          31

/* Bit-field definitions for SPWM Descriptor SYNC Header */
#define SPWM_SYN_HDR_SEM_MASK_MASK                       0x0000FFFFu
#define SPWM_SYN_HDR_SEM_MASK_SHIFT                      0

#define SPWM_SYN_HDR_SEM_GRP_MASK                        0x00010000u
#define SPWM_SYN_HDR_SEM_GRP_SHIFT                       16

#define SPWM_SYN_HDR_OP_MASK                             0x0F000000u
#define SPWM_SYN_HDR_OP_SHIFT                            24

#define SPWM_SYN_HDR_DESC_ID_MASK                        0x70000000u
#define SPWM_SYN_HDR_DESC_ID_SHIFT                       28

#define SPWM_SYN_HDR_LAST_MASK                           0x80000000u
#define SPWM_SYN_HDR_LAST_SHIFT                          31

/* Fields for SPWM CTRL register */
#define SPWM_CTRL_DISABLE_SHIFT                          31U
#define SPWM_CTRL_DISABLE_MASK                           (1UL << SPWM_CTRL_DISABLE_SHIFT)

/* SPWM Output Pin register */
#define SPWM_PINS_PER_REG                                6U
#define SPWM_OUTSEL_BITS                                 4U
#define SPWM_OUTSEL_MASK                                 0xFU

#define SPWM_CTRL_REG_ADDR(pin)            (GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_SPWM_CTRL_OFFSET + \
                                           (((pin) / SPWM_PINS_PER_REG) * 4U))

#define SPWM_OUTSEL_SHIFT(pin)             (((pin) % SPWM_PINS_PER_REG) * SPWM_OUTSEL_BITS)

#define SPWM_COMPL_SHIFT(pin) \
    (GLOBAL_PERIF_SPWM_CTRL__PWM0_COMPL_OUT_SEL_POS + ((pin) % SPWM_PINS_PER_REG))

#define SPWM_COMPL_MASK(pin)               (1UL << SPWM_COMPL_SHIFT(pin))

/* SPWM Register Field Macros */
#define SPWM_REG32_READ(addr)                  (*(volatile uint32_t *)(addr))
#define SPWM_REG32_WRITE(addr,v)               (*(volatile uint32_t *)(addr) = (v))
#define SPWM_REG_FIELD_MASK(reg, field)        (SPWM_##reg##_##field##_MASK)
#define SPWM_REG_FIELD_POS(reg, field)         (SPWM_##reg##_##field##_LSB)
#define SPWM_REG_FIELD_CLEAR(reg, field)                                                      \
                            (~(SPWM_##reg##_##field##_MASK << SPWM_##reg##_##field##_LSB))
#define SPWM_REG_FIELD_WIDTH(reg, field)       (__builtin_ctz(SPWM_##reg##_##field##_MASK) + 1)
#define SPWM_REG_FIELD_SET(reg, field, x)                                                     \
                (((uint32_t)(x) & SPWM_##reg##_##field##_MASK) << SPWM_##reg##_##field##_LSB)

#define SPWM_REG_GET_FIELD(reg, reg_val, field) \
    (((reg_val) >> SPWM_REG_FIELD_POS(reg, field)) & SPWM_REG_FIELD_MASK(reg, field))

#define SPWM_REG_SET_FIELD(reg, reg_var, field, value)    \
    do {                                                  \
        uint32_t temp = (reg_var);                        \
        temp &= SPWM_REG_FIELD_CLEAR(reg, field);         \
        temp |= SPWM_REG_FIELD_SET(reg, field, value);    \
        (reg_var) = temp;                                 \
    } while (0)

/** \} group_spwm_register_definition */

#ifdef __cplusplus
}
#endif

#endif /* _SPWM_REGISTERS_H_ */