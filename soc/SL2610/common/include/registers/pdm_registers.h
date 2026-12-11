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

#ifndef _DMIC_REGISTERS_H_
#define _DMIC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Include Files
*******************************************************************************/

#include <stdint.h>
#include "sl2610_device.h"
#include "nexus_memmap.h"

/**
* \addtogroup group_dmic_driver_register
* \{
* Driver for the DMIC peripheral
*
* The DMIC driver contains the register definition and their structures
*
*/

/*******************************************************************************
*                               Register Definition
*******************************************************************************/

/**
 * \addtogroup group_dmic_register_definition
 * \{
 * \brief Register Definition for DMIC driver
 */

/**
 * \brief Structure defining DMIC driver registers.
 */
typedef struct
{
    __IO uint32_t ADC_CLK_CTRL0;        /* 0x00 */
    __IO uint32_t ADC_RST_CTRL0;        /* 0x04 */
    __IO uint32_t ADC_CTRL;             /* 0x08 */
    __IO uint32_t ADC_CH0_CTRL0;        /* 0x0C */
    __IO uint32_t ADC_CH0_CTRL1;        /* 0x10 */
    __IO uint32_t ADC_CH1_CTRL0;        /* 0x14 */
    __IO uint32_t ADC_CH1_CTRL1;        /* 0x18 */
    __IO uint32_t DMIC_CTRL0;           /* 0x1C */
    __IO uint32_t DMIC_CTRL1;           /* 0x20 */
    __IO uint32_t RX_FIFO_INT_EN;       /* 0x24 */
    __O  uint32_t RX_FIFO_INT;          /* 0x28 */
    __IO uint32_t RX_FIFO_CTR;          /* 0x2C */
    __IO uint32_t RX_FIFO_STA;          /* 0x30 */
    __IO uint32_t RSVD_1[3];            /* 0x34 - 0x3C reserved */
    __I  uint32_t RX_FIFO_DAT_CH0;      /* 0x40 */
    __I  uint32_t RX_FIFO_DAT_CH1;      /* 0x44 */
    __I  uint32_t RX_FIFO_DAT_INTLEA;   /* 0x48 */
} DMIC_REG_Type;
/** \} group_dmic_register_definition */
/************************************************************************
                            DMIC Register
*************************************************************************/

/**
 * \addtogroup group_dmic_register_access
 * \{
 * \brief Register Access for DMIC driver
 */
#define ADC_CLK_CTRL0(base)        (((DMIC_REG_Type *)(base))->ADC_CLK_CTRL0)
#define ADC_RST_CTRL0(base)        (((DMIC_REG_Type *)(base))->ADC_RST_CTRL0)
#define ADC_CTRL(base)             (((DMIC_REG_Type *)(base))->ADC_CTRL)
#define ADC_CH0_CTRL0(base)        (((DMIC_REG_Type *)(base))->ADC_CH0_CTRL0)
#define ADC_CH0_CTRL1(base)        (((DMIC_REG_Type *)(base))->ADC_CH0_CTRL1)
#define ADC_CH1_CTRL0(base)        (((DMIC_REG_Type *)(base))->ADC_CH1_CTRL0)
#define ADC_CH1_CTRL1(base)        (((DMIC_REG_Type *)(base))->ADC_CH1_CTRL1)
#define DMIC_CTRL0(base)           (((DMIC_REG_Type *)(base))->DMIC_CTRL0)
#define DMIC_CTRL1(base)           (((DMIC_REG_Type *)(base))->DMIC_CTRL1)
#define RX_FIFO_INT_EN(base)       (((DMIC_REG_Type *)(base))->RX_FIFO_INT_EN)
#define RX_FIFO_INT(base)          (((DMIC_REG_Type *)(base))->RX_FIFO_INT)
#define RX_FIFO_CTR(base)          (((DMIC_REG_Type *)(base))->RX_FIFO_CTR)
#define RX_FIFO_STA(base)          (((DMIC_REG_Type *)(base))->RX_FIFO_STA)
#define RX_FIFO_DAT_CH0(base)      (((DMIC_REG_Type *)(base))->RX_FIFO_DAT_CH0)
#define RX_FIFO_DAT_CH1(base)      (((DMIC_REG_Type *)(base))->RX_FIFO_DAT_CH1)
#define RX_FIFO_DAT_INTLEA(base)   (((DMIC_REG_Type *)(base))->RX_FIFO_DAT_INTLEA)

/* REGISTER ADC_CLK_CTRL0 */
#define DMIC_S_ADC_CLK_CTRL0_OFFSET                                                          0X0
#define DMIC_S_ADC_CLK_CTRL0_SIZE                                                            32
#define DMIC_S_ADC_CLK_CTRL0_RESET                                                           0X0

/* FIELDS FOR REGISTER ADC_CLK_CTRL0 */

/* FIELD O_ADC_CH_HPF_CLK_EN DEFINITIONS */
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_POS                                        4
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_WIDTH                                      2
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_MASK                                       (0X3 << DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_SET(X)                                     (((X) & 0X3) << DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_CLEAR                                      (~DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_MASK)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_RESET                                      0X0

/* FIELD O_ADC_CLK_EN DEFINITIONS */
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_POS                                               2
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_WIDTH                                             2
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_MASK                                              (0X3 << DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_SET(X)                                            (((X) & 0X3) << DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_CLEAR                                             (~DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_MASK)
#define DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_RESET                                             0X0

/* FIELD O_ANC_CLK_EN DEFINITIONS */
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_POS                                               0
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_WIDTH                                             2
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_MASK                                              (0X3 << DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_SET(X)                                            (((X) & 0X3) << DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_POS)
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_CLEAR                                             (~DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_MASK)
#define DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_RESET                                             0X0

/* REGISTER ADC_RST_CTRL0 */
#define DMIC_S_ADC_RST_CTRL0_OFFSET                                                          0X4
#define DMIC_S_ADC_RST_CTRL0_SIZE                                                            32
#define DMIC_S_ADC_RST_CTRL0_RESET                                                           0X0

/* FIELDS FOR REGISTER ADC_RST_CTRL0 */

/* FIELD O_DMIC_SOFT_RST DEFINITIONS */
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_POS                                            6
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_WIDTH                                          1
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_MASK                                           (0X1 << DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_SET(X)                                         (((X) & 0X1) << DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_CLEAR                                          (~DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_MASK)
#define DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_RESET                                          0X0

/* FIELD O_ADC_CH_HPF_SOFT_RST DEFINITIONS */
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_POS                                      4
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_WIDTH                                    2
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_MASK                                     (0X3 << DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_SET(X)                                   (((X) & 0X3) << DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_CLEAR                                    (~DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_MASK)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_HPF_SOFT_RST_RESET                                    0X0

/* FIELD O_ADC_CH_SOFT_RST DEFINITIONS */
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_POS                                          2
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_WIDTH                                        2
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_MASK                                         (0X3 << DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_SET(X)                                       (((X) & 0X3) << DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_CLEAR                                        (~DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_MASK)
#define DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_RESET                                        0X0

/* FIELD O_ANC_CH_SOFT_RST DEFINITIONS */
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_POS                                          0
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_WIDTH                                        2
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_MASK                                         (0X3 << DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_SET(X)                                       (((X) & 0X3) << DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_POS)
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_CLEAR                                        (~DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_MASK)
#define DMIC_S_ADC_RST_CTRL0__O_ANC_CH_SOFT_RST_RESET                                        0X0

/* REGISTER ADC_CTRL */
#define DMIC_S_ADC_CTRL_OFFSET                                                               0X8
#define DMIC_S_ADC_CTRL_SIZE                                                                 32
#define DMIC_S_ADC_CTRL_RESET                                                                0X0

/* FIELDS FOR REGISTER ADC_CTRL */

/* FIELD O_ADC_ALLCH_EN DEFINITIONS */
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_POS                                                  4
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_WIDTH                                                1
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_MASK                                                 (0X1 << DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_POS)
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_SET(X)                                               (((X) & 0X1) << DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_POS)
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_CLEAR                                                (~DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_MASK)
#define DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_RESET                                                0X0

/* FIELD O_ADC_CH_EN DEFINITIONS */
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_POS                                                     2
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_WIDTH                                                   2
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_MASK                                                    (0X3 << DMIC_S_ADC_CTRL__O_ADC_CH_EN_POS)
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_SET(X)                                                  (((X) & 0X3) << DMIC_S_ADC_CTRL__O_ADC_CH_EN_POS)
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_CLEAR                                                   (~DMIC_S_ADC_CTRL__O_ADC_CH_EN_MASK)
#define DMIC_S_ADC_CTRL__O_ADC_CH_EN_RESET                                                   0X0

/* FIELD O_LL_FILTER_EN DEFINITIONS */
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_POS                                                  0
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_WIDTH                                                2
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_MASK                                                 (0X3 << DMIC_S_ADC_CTRL__O_LL_FILTER_EN_POS)
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_SET(X)                                               (((X) & 0X3) << DMIC_S_ADC_CTRL__O_LL_FILTER_EN_POS)
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_CLEAR                                                (~DMIC_S_ADC_CTRL__O_LL_FILTER_EN_MASK)
#define DMIC_S_ADC_CTRL__O_LL_FILTER_EN_RESET                                                0X0

/* REGISTER ADC_CH0_CTRL0 */
#define DMIC_S_ADC_CH0_CTRL0_OFFSET                                                          0XC
#define DMIC_S_ADC_CH0_CTRL0_SIZE                                                            32
#define DMIC_S_ADC_CH0_CTRL0_RESET                                                           0X24000

/* FIELDS FOR REGISTER ADC_CH0_CTRL0 */

/* FIELD O_LL_FILTER_CH0_LWF_REG_BYP DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_POS                                21
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_WIDTH                              1
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_MASK                               (0X1 << DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_SET(X)                             (((X) & 0X1) << DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_CLEAR                              (~DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_RESET                              0X0

/* FIELD O_ADC_CH0_HP_LP_SEL DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_POS                                        20
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_WIDTH                                      1
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_MASK                                       (0X1 << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_SET(X)                                     (((X) & 0X1) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_CLEAR                                      (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_RESET                                      0X0

/* FIELD O_ADC_CH0_HPF_BYPASS DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_POS                                       19
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_WIDTH                                     1
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_MASK                                      (0X1 << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_SET(X)                                    (((X) & 0X1) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_CLEAR                                     (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_RESET                                     0X0

/* FIELD O_TST_CH0_HPF_SPOLE DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_POS                                        18
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_WIDTH                                      1
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_MASK                                       (0X1 << DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_SET(X)                                     (((X) & 0X1) << DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_CLEAR                                      (~DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_TST_CH0_HPF_SPOLE_RESET                                      0X0

/* FIELD O_ADC_CH0_HPF_SEL_K2 DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_POS                                       13
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_WIDTH                                     5
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_MASK                                      (0X1F << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_SET(X)                                    (((X) & 0X1f) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_CLEAR                                     (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_RESET                                     0X12

/* FIELD O_ADC_CH0_HPF_RATE_SEL DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_POS                                     10
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_WIDTH                                   3
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_MASK                                    (0X7 << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_SET(X)                                  (((X) & 0X7) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_CLEAR                                   (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_RATE_SEL_RESET                                   0X0

/* FIELD O_ADC_CH0_HPF_SEL_K1 DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_POS                                       5
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_WIDTH                                     5
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_MASK                                      (0X1F << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_SET(X)                                    (((X) & 0X1f) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_CLEAR                                     (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_RESET                                     0X0

/* FIELD O_ADC_CH0_HPF_EN DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_POS                                           4
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_WIDTH                                         1
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_MASK                                          (0X1 << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_SET(X)                                        (((X) & 0X1) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_CLEAR                                         (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_RESET                                         0X0

/* FIELD O_LL_FILTER_CH0_FILTER_SEL DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_POS                                 2
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_WIDTH                               2
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_MASK                                (0X3 << DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_SET(X)                              (((X) & 0X3) << DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_CLEAR                               (~DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_RESET                               0X0

/* FIELD O_ADC_CH0_DOWN_SAMPLE_RATIO DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_POS                                0
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_WIDTH                              2
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_MASK                               (0X3 << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_SET(X)                             (((X) & 0X3) << DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_POS)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_CLEAR                              (~DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_MASK)
#define DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_RESET                              0X0

/* REGISTER ADC_CH0_CTRL1 */
#define DMIC_S_ADC_CH0_CTRL1_OFFSET                                                          0X10
#define DMIC_S_ADC_CH0_CTRL1_SIZE                                                            32
#define DMIC_S_ADC_CH0_CTRL1_RESET                                                           0X695

/* FIELDS FOR REGISTER ADC_CH0_CTRL1 */

/* FIELD O_ADC_CH0_BOOST DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_POS                                            12
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_WIDTH                                          3
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_MASK                                           (0X7 << DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_SET(X)                                         (((X) & 0X7) << DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_CLEAR                                          (~DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_MASK)
#define DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_RESET                                          0X0

/* FIELD O_CH0_MIC_GAIN_CTRL DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_POS                                        8
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_WIDTH                                      4
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_MASK                                       (0XF << DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_SET(X)                                     (((X) & 0Xf) << DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_CLEAR                                      (~DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_MASK)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_RESET                                      0X6

/* FIELD O_CH0_VOLUME_CTRL DEFINITIONS */
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_POS                                          0
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_WIDTH                                        8
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_MASK                                         (0XFF << DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_SET(X)                                       (((X) & 0Xff) << DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_POS)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_CLEAR                                        (~DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_MASK)
#define DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_RESET                                        0X95

/* REGISTER ADC_CH1_CTRL0 */
#define DMIC_S_ADC_CH1_CTRL0_OFFSET                                                          0X14
#define DMIC_S_ADC_CH1_CTRL0_SIZE                                                            32
#define DMIC_S_ADC_CH1_CTRL0_RESET                                                           0X24000

/* FIELDS FOR REGISTER ADC_CH1_CTRL0 */

/* FIELD O_LL_FILTER_CH1_LWF_REG_BYP DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_POS                                21
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_WIDTH                              1
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_MASK                               (0X1 << DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_SET(X)                             (((X) & 0X1) << DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_CLEAR                              (~DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_RESET                              0X0

/* FIELD O_ADC_CH1_HP_LP_SEL DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_POS                                        20
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_WIDTH                                      1
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_MASK                                       (0X1 << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_SET(X)                                     (((X) & 0X1) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_CLEAR                                      (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_RESET                                      0X0

/* FIELD O_ADC_CH1_HPF_BYPASS DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_POS                                       19
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_WIDTH                                     1
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_MASK                                      (0X1 << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_SET(X)                                    (((X) & 0X1) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_CLEAR                                     (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_RESET                                     0X0

/* FIELD O_TST_CH1_HPF_SPOLE DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_POS                                        18
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_WIDTH                                      1
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_MASK                                       (0X1 << DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_SET(X)                                     (((X) & 0X1) << DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_CLEAR                                      (~DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_TST_CH1_HPF_SPOLE_RESET                                      0X0

/* FIELD O_ADC_CH1_HPF_SEL_K2 DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_POS                                       13
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_WIDTH                                     5
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_MASK                                      (0X1F << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_SET(X)                                    (((X) & 0X1f) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_CLEAR                                     (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_RESET                                     0X12

/* FIELD O_ADC_CH1_HPF_RATE_SEL DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_POS                                     10
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_WIDTH                                   3
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_MASK                                    (0X7 << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_SET(X)                                  (((X) & 0X7) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_CLEAR                                   (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_RATE_SEL_RESET                                   0X0

/* FIELD O_ADC_CH1_HPF_SEL_K1 DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_POS                                       5
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_WIDTH                                     5
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_MASK                                      (0X1F << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_SET(X)                                    (((X) & 0X1f) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_CLEAR                                     (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_RESET                                     0X0

/* FIELD O_ADC_CH1_HPF_EN DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_POS                                           4
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_WIDTH                                         1
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_MASK                                          (0X1 << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_SET(X)                                        (((X) & 0X1) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_CLEAR                                         (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_RESET                                         0X0

/* FIELD O_LL_FILTER_CH1_FILTER_SEL DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_POS                                 2
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_WIDTH                               2
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_MASK                                (0X3 << DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_SET(X)                              (((X) & 0X3) << DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_CLEAR                               (~DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_RESET                               0X0

/* FIELD O_ADC_CH1_DOWN_SAMPLE_RATIO DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_POS                                0
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_WIDTH                              2
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_MASK                               (0X3 << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_SET(X)                             (((X) & 0X3) << DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_POS)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_CLEAR                              (~DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_MASK)
#define DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_RESET                              0X0

/* REGISTER ADC_CH1_CTRL1 */
#define DMIC_S_ADC_CH1_CTRL1_OFFSET                                                          0X18
#define DMIC_S_ADC_CH1_CTRL1_SIZE                                                            32
#define DMIC_S_ADC_CH1_CTRL1_RESET                                                           0X695

/* FIELDS FOR REGISTER ADC_CH1_CTRL1 */

/* FIELD O_ADC_CH1_BOOST DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_POS                                            12
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_WIDTH                                          3
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_MASK                                           (0X7 << DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_SET(X)                                         (((X) & 0X7) << DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_CLEAR                                          (~DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_MASK)
#define DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_RESET                                          0X0

/* FIELD O_CH1_MIC_GAIN_CTRL DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_POS                                        8
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_WIDTH                                      4
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_MASK                                       (0XF << DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_SET(X)                                     (((X) & 0Xf) << DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_CLEAR                                      (~DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_MASK)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_RESET                                      0X6

/* FIELD O_CH1_VOLUME_CTRL DEFINITIONS */
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_POS                                          0
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_WIDTH                                        8
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_MASK                                         (0XFF << DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_SET(X)                                       (((X) & 0Xff) << DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_POS)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_CLEAR                                        (~DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_MASK)
#define DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_RESET                                        0X95

/* REGISTER DMIC_CTRL0 */
#define DMIC_S_DMIC_CTRL0_OFFSET                                                             0X1C
#define DMIC_S_DMIC_CTRL0_SIZE                                                               32
#define DMIC_S_DMIC_CTRL0_RESET                                                              0X1

/* FIELDS FOR REGISTER DMIC_CTRL0 */

/* FIELD O_DMIC_CLK_CHG_EN DEFINITIONS */
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_POS                                             4
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_WIDTH                                           1
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_MASK                                            (0X1 << DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_POS)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_SET(X)                                          (((X) & 0X1) << DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_POS)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_CLEAR                                           (~DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_MASK)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_RESET                                           0X0

/* FIELD O_DMIC_CLK_DIV DEFINITIONS */
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_POS                                                0
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_WIDTH                                              4
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_MASK                                               (0XF << DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_POS)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_SET(X)                                             (((X) & 0Xf) << DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_POS)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_CLEAR                                              (~DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_MASK)
#define DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_RESET                                              0X1

/* REGISTER DMIC_CTRL1 */
#define DMIC_S_DMIC_CTRL1_OFFSET                                                             0X20
#define DMIC_S_DMIC_CTRL1_SIZE                                                               32
#define DMIC_S_DMIC_CTRL1_RESET                                                              0X0

/* FIELDS FOR REGISTER DMIC_CTRL1 */

/* FIELD O_DMIC_IN_PHASE DEFINITIONS */
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_POS                                               2
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_WIDTH                                             2
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_MASK                                              (0X3 << DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_SET(X)                                            (((X) & 0X3) << DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_CLEAR                                             (~DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_MASK)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_RESET                                             0X0

/* FIELD O_DMIC_IF_OUT_CHL_REVS DEFINITIONS */
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_POS                                        1
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_WIDTH                                      1
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_MASK                                       (0X1 << DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_SET(X)                                     (((X) & 0X1) << DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_CLEAR                                      (~DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_MASK)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_RESET                                      0X0

/* FIELD O_DMIC_IF_OUT_POL_REVS DEFINITIONS */
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_POS                                        0
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_WIDTH                                      1
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_MASK                                       (0X1 << DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_SET(X)                                     (((X) & 0X1) << DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_POS)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_CLEAR                                      (~DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_MASK)
#define DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_RESET                                      0X0

/* REGISTER RX_FIFO_INT_EN */
#define DMIC_S_RX_FIFO_INT_EN_OFFSET                                                         0X24
#define DMIC_S_RX_FIFO_INT_EN_SIZE                                                           32
#define DMIC_S_RX_FIFO_INT_EN_RESET                                                          0X0

/* FIELDS FOR REGISTER RX_FIFO_INT_EN */

/* FIELD ADC_RX_FIFO_OVR_FLO_INT_EN DEFINITIONS */
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_POS                                4
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_WIDTH                              2
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_MASK                               (0X3 << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_SET(X)                             (((X) & 0X3) << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_CLEAR                              (~DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_MASK)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_RESET                              0X0

/* FIELD ADC_RX_FIFO_FULL_INT_EN DEFINITIONS */
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_POS                                   2
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_WIDTH                                 2
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_MASK                                  (0X3 << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_SET(X)                                (((X) & 0X3) << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_CLEAR                                 (~DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_MASK)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_RESET                                 0X0

/* FIELD ADC_RX_FIFO_AFULL_INT_EN DEFINITIONS */
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_POS                                  0
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_WIDTH                                2
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_MASK                                 (0X3 << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_SET(X)                               (((X) & 0X3) << DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_POS)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_CLEAR                                (~DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_MASK)
#define DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_RESET                                0X0

/* REGISTER RX_FIFO_INT */
#define DMIC_S_RX_FIFO_INT_OFFSET                                                            0X28
#define DMIC_S_RX_FIFO_INT_SIZE                                                              32
#define DMIC_S_RX_FIFO_INT_RESET                                                             0X0

/* FIELDS FOR REGISTER RX_FIFO_INT */

/* FIELD ADC_RX_FIFO_OVR_FLO_INT DEFINITIONS */
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_POS                                      4
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_WIDTH                                    2
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_MASK                                     (0X3 << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_SET(X)                                   (((X) & 0X3) << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_CLEAR                                    (~DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_MASK)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_OVR_FLO_INT_RESET                                    0X0

/* FIELD ADC_RX_FIFO_FULL_INT DEFINITIONS */
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_POS                                         2
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_WIDTH                                       2
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_MASK                                        (0X3 << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_SET(X)                                      (((X) & 0X3) << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_CLEAR                                       (~DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_MASK)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_RESET                                       0X0

/* FIELD ADC_RX_FIFO_AFULL_INT DEFINITIONS */
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_POS                                        0
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_WIDTH                                      2
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_MASK                                       (0X3 << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_SET(X)                                     (((X) & 0X3) << DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_POS)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_CLEAR                                      (~DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_MASK)
#define DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_RESET                                      0X0

/* REGISTER RX_FIFO_CTR */
#define DMIC_S_RX_FIFO_CTR_OFFSET                                                            0X2C
#define DMIC_S_RX_FIFO_CTR_SIZE                                                              32
#define DMIC_S_RX_FIFO_CTR_RESET                                                             0X0

/* FIELDS FOR REGISTER RX_FIFO_CTR */

/* FIELD O_RX_CFG_AFULL_THRESHOLD_CH1 DEFINITIONS */
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_POS                                 9
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_WIDTH                               7
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_MASK                                (0X7F << DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_SET(X)                              (((X) & 0X7f) << DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_CLEAR                               (~DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_MASK)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_RESET                               0X0

/* FIELD O_RX_CFG_AFULL_THRESHOLD_CH0 DEFINITIONS */
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_POS                                 2
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_WIDTH                               7
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_MASK                                (0X7F << DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_SET(X)                              (((X) & 0X7f) << DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_CLEAR                               (~DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_MASK)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_RESET                               0X0

/* FIELD O_RX_CFG_FIFO_EN DEFINITIONS */
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_POS                                             0
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_WIDTH                                           2
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_MASK                                            (0X3 << DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_SET(X)                                          (((X) & 0X3) << DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_POS)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_CLEAR                                           (~DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_MASK)
#define DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_RESET                                           0X0

/* REGISTER RX_FIFO_STA */
#define DMIC_S_RX_FIFO_STA_OFFSET                                                            0X30
#define DMIC_S_RX_FIFO_STA_SIZE                                                              32
#define DMIC_S_RX_FIFO_STA_RESET                                                             0X40

/* FIELDS FOR REGISTER RX_FIFO_STA */

/* FIELD ADC_RX_FIFO_EMPTY DEFINITIONS */
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_POS                                            6
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_WIDTH                                          2
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_MASK                                           (0X3 << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(X)                                         (((X) & 0X3) << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_CLEAR                                          (~DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_MASK)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_RESET                                          0X1

/* FIELD ADC_RX_FIFO_OVR_FLO DEFINITIONS */
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_POS                                          4
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_WIDTH                                        2
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_MASK                                         (0X3 << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_SET(X)                                       (((X) & 0X3) << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_CLEAR                                        (~DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_MASK)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_RESET                                        0X0

/* FIELD ADC_RX_FIFO_FULL DEFINITIONS */
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_POS                                             2
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_WIDTH                                           2
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_MASK                                            (0X3 << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_SET(X)                                          (((X) & 0X3) << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_CLEAR                                           (~DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_MASK)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_FULL_RESET                                           0X0

/* FIELD ADC_RX_FIFO_AFULL DEFINITIONS */
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_POS                                            0
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_WIDTH                                          2
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_MASK                                           (0X3 << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_SET(X)                                         (((X) & 0X3) << DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_POS)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_CLEAR                                          (~DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_MASK)
#define DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_AFULL_RESET                                          0X0

/* REGISTER RX_FIFO_DAT_CH0 */
#define DMIC_S_RX_FIFO_DAT_CH0_OFFSET                                                        0X40
#define DMIC_S_RX_FIFO_DAT_CH0_SIZE                                                          32
#define DMIC_S_RX_FIFO_DAT_CH0_RESET                                                         0X0

/* FIELDS FOR REGISTER RX_FIFO_DAT_CH0 */

/* FIELD RX_FIFO_DAT_CH0 DEFINITIONS */
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_POS                                          0
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_WIDTH                                        24
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_MASK                                         (0xffffff << DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_POS)
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_SET(X)                                       (((X) & 0xffffff) << DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_POS)
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_CLEAR                                        (~DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_MASK)
#define DMIC_S_RX_FIFO_DAT_CH0__RX_FIFO_DAT_CH0_RESET                                        0X0

/* REGISTER RX_FIFO_DAT_CH1 */
#define DMIC_S_RX_FIFO_DAT_CH1_OFFSET                                                        0X44
#define DMIC_S_RX_FIFO_DAT_CH1_SIZE                                                          32
#define DMIC_S_RX_FIFO_DAT_CH1_RESET                                                         0X0

/* FIELDS FOR REGISTER RX_FIFO_DAT_CH1 */

/* FIELD RX_FIFO_DAT_CH1 DEFINITIONS */
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_POS                                          0
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_WIDTH                                        24
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_MASK                                         (0xffffff << DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_POS)
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_SET(X)                                       (((X) & 0xffffff) << DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_POS)
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_CLEAR                                        (~DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_MASK)
#define DMIC_S_RX_FIFO_DAT_CH1__RX_FIFO_DAT_CH1_RESET                                        0X0

/* REGISTER RX_FIFO_DAT_INTLEA */
#define DMIC_S_RX_FIFO_DAT_INTLEA_OFFSET                                                     0X48
#define DMIC_S_RX_FIFO_DAT_INTLEA_SIZE                                                       32
#define DMIC_S_RX_FIFO_DAT_INTLEA_RESET                                                      0X0

/* FIELDS FOR REGISTER RX_FIFO_DAT_INTLEA */

/* FIELD RX_FIFO_DAT_INTLEA DEFINITIONS */
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_POS                                    0
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_WIDTH                                  24
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_MASK                                   (0xffffff << DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_POS)
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_SET(X)                                 (((X) & 0xffffff) << DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_POS)
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_CLEAR                                  (~DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_MASK)
#define DMIC_S_RX_FIFO_DAT_INTLEA__RX_FIFO_DAT_INTLEA_RESET                                  0X0


#ifdef __cplusplus
}
#endif

#endif // _DMIC_REGISTERS_H_