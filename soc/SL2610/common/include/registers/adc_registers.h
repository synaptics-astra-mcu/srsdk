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

#ifndef _ADC_REGISTERS_H_
#define _ADC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
 *                               Include Files
 ******************************************************************************/

#include <stdint.h>
#include "syna_device.h"

/**
 * \addtogroup group_adc_driver_register
 * \{
 * Driver for the SAR ADC peripheral
 *
 * The ADC driver contains the register definitions and their structures
 * for the Successive Approximation Register (SAR) ADC block.
 */

/*******************************************************************************
 *                            Register Definition
 ******************************************************************************/

/**
 * \addtogroup group_adc_register_definition
 * \{
 * \brief Register Definition for SAR ADC driver
 */

/**
 * \brief Structure defining SAR ADC hardware registers.
 *
 * The register block spans from offset 0x000 to 0xFF4.
 * The BIST registers reside at the top of the address space (0xFF0, 0xFF4).
 */
typedef struct
{
    __IO uint32_t SAR_ADC_CTRL;           /* 0x000 - ADC Main Control Register          */
    __IO uint32_t SAR_ADC_CTRL1;          /* 0x004 - ADC Analog Control Register         */
    __IO uint32_t SAR_ADC_DATA_ULIMIT;    /* 0x008 - ADC Data Upper Limit Register       */
    __IO uint32_t SAR_ADC_DATA_LLIMIT;    /* 0x00C - ADC Data Lower Limit Register       */
    __IO uint32_t SAR_ADC_STATUS;         /* 0x010 - ADC Conversion Status Register (W1C) */
    __IO uint32_t SAR_ADC_INT_EN;         /* 0x014 - ADC Interrupt Enable Register       */
    __I  uint32_t SAR_ADC_DATA;           /* 0x018 - ADC Conversion Data Register        */
    __IO uint32_t RSVD[1013];             /* 0x01C - 0xFEC Reserved                      */
    __IO uint32_t SAR_ADC_BIST_CTRL;      /* 0xFF0 - ADC BIST Control Register           */
    __IO uint32_t SAR_ADC_BIST_STS;       /* 0xFF4 - ADC BIST Status Register (W1C)      */
} ADC_REG_Type;
/** \} group_adc_register_definition */

/*****************************************************************************
 *                           ADC Register Access
 *****************************************************************************/

/**
 * \addtogroup group_adc_register_access
 * \{
 * \brief Register Access Macros for SAR ADC driver
 */
#define SAR_ADC_CTRL(base)              (((ADC_REG_Type *)(base))->SAR_ADC_CTRL)
#define SAR_ADC_CTRL1(base)             (((ADC_REG_Type *)(base))->SAR_ADC_CTRL1)
#define SAR_ADC_DATA_ULIMIT(base)       (((ADC_REG_Type *)(base))->SAR_ADC_DATA_ULIMIT)
#define SAR_ADC_DATA_LLIMIT(base)       (((ADC_REG_Type *)(base))->SAR_ADC_DATA_LLIMIT)
#define SAR_ADC_STATUS(base)            (((ADC_REG_Type *)(base))->SAR_ADC_STATUS)
#define SAR_ADC_INT_EN(base)            (((ADC_REG_Type *)(base))->SAR_ADC_INT_EN)
#define SAR_ADC_DATA(base)              (((ADC_REG_Type *)(base))->SAR_ADC_DATA)
#define SAR_ADC_BIST_CTRL(base)         (((ADC_REG_Type *)(base))->SAR_ADC_BIST_CTRL)
#define SAR_ADC_BIST_STS(base)          (((ADC_REG_Type *)(base))->SAR_ADC_BIST_STS)
/** \} group_adc_register_access */


/*******************************************************************************
 * Register SAR_ADC_CTRL (offset 0x000)
 *
 * Main ADC control register. Controls power-down, reset, channel selection,
 * conversion mode, clock divider, and continuous conversion parameters.
 ******************************************************************************/
#define ADC_SAR_ADC_CTRL_OFFSET                                    0x00000000UL
#define ADC_SAR_ADC_CTRL_SIZE                                      32
#define ADC_SAR_ADC_CTRL_RESET                                     0x00009001UL

/* Field PD - Power-Down control (1 = powered down, 0 = active) */
#define ADC_SAR_ADC_CTRL__PD_POS                                   0
#define ADC_SAR_ADC_CTRL__PD_WIDTH                                 1
#define ADC_SAR_ADC_CTRL__PD_MASK                                  (0x1 << ADC_SAR_ADC_CTRL__PD_POS)
#define ADC_SAR_ADC_CTRL__PD_SET(x)                                (((x) & 0x1) << ADC_SAR_ADC_CTRL__PD_POS)
#define ADC_SAR_ADC_CTRL__PD_CLEAR                                 (~ADC_SAR_ADC_CTRL__PD_MASK)
#define ADC_SAR_ADC_CTRL__PD_RESET                                 0x1

/* Field RESET_N - Active-low ADC reset (0 = reset asserted, 1 = normal operation) */
#define ADC_SAR_ADC_CTRL__RESET_N_POS                              1
#define ADC_SAR_ADC_CTRL__RESET_N_WIDTH                            1
#define ADC_SAR_ADC_CTRL__RESET_N_MASK                             (0x1 << ADC_SAR_ADC_CTRL__RESET_N_POS)
#define ADC_SAR_ADC_CTRL__RESET_N_SET(x)                           (((x) & 0x1) << ADC_SAR_ADC_CTRL__RESET_N_POS)
#define ADC_SAR_ADC_CTRL__RESET_N_CLEAR                            (~ADC_SAR_ADC_CTRL__RESET_N_MASK)
#define ADC_SAR_ADC_CTRL__RESET_N_RESET                            0x0

/* Field SEL - Input channel select (0–7) */
#define ADC_SAR_ADC_CTRL__SEL_POS                                  2
#define ADC_SAR_ADC_CTRL__SEL_WIDTH                                3
#define ADC_SAR_ADC_CTRL__SEL_MASK                                 (0x7 << ADC_SAR_ADC_CTRL__SEL_POS)
#define ADC_SAR_ADC_CTRL__SEL_SET(x)                               (((x) & 0x7) << ADC_SAR_ADC_CTRL__SEL_POS)
#define ADC_SAR_ADC_CTRL__SEL_CLEAR                                (~ADC_SAR_ADC_CTRL__SEL_MASK)
#define ADC_SAR_ADC_CTRL__SEL_RESET                                0x0

/* Field CONV_MODE - Conversion cycle length (0=21-cycle, 1=20-cycle, 2/3=17-cycle fast) */
#define ADC_SAR_ADC_CTRL__CONV_MODE_POS                            5
#define ADC_SAR_ADC_CTRL__CONV_MODE_WIDTH                          2
#define ADC_SAR_ADC_CTRL__CONV_MODE_MASK                           (0x3 << ADC_SAR_ADC_CTRL__CONV_MODE_POS)
#define ADC_SAR_ADC_CTRL__CONV_MODE_SET(x)                         (((x) & 0x3) << ADC_SAR_ADC_CTRL__CONV_MODE_POS)
#define ADC_SAR_ADC_CTRL__CONV_MODE_CLEAR                          (~ADC_SAR_ADC_CTRL__CONV_MODE_MASK)
#define ADC_SAR_ADC_CTRL__CONV_MODE_RESET                          0x0

/* Field SEL_EN - Channel select enable */
#define ADC_SAR_ADC_CTRL__SEL_EN_POS                               7
#define ADC_SAR_ADC_CTRL__SEL_EN_WIDTH                             1
#define ADC_SAR_ADC_CTRL__SEL_EN_MASK                              (0x1 << ADC_SAR_ADC_CTRL__SEL_EN_POS)
#define ADC_SAR_ADC_CTRL__SEL_EN_SET(x)                            (((x) & 0x1) << ADC_SAR_ADC_CTRL__SEL_EN_POS)
#define ADC_SAR_ADC_CTRL__SEL_EN_CLEAR                             (~ADC_SAR_ADC_CTRL__SEL_EN_MASK)
#define ADC_SAR_ADC_CTRL__SEL_EN_RESET                             0x0

/* Field EN_CTRL - ADC enable control */
#define ADC_SAR_ADC_CTRL__EN_CTRL_POS                              8
#define ADC_SAR_ADC_CTRL__EN_CTRL_WIDTH                            1
#define ADC_SAR_ADC_CTRL__EN_CTRL_MASK                             (0x1 << ADC_SAR_ADC_CTRL__EN_CTRL_POS)
#define ADC_SAR_ADC_CTRL__EN_CTRL_SET(x)                           (((x) & 0x1) << ADC_SAR_ADC_CTRL__EN_CTRL_POS)
#define ADC_SAR_ADC_CTRL__EN_CTRL_CLEAR                            (~ADC_SAR_ADC_CTRL__EN_CTRL_MASK)
#define ADC_SAR_ADC_CTRL__EN_CTRL_RESET                            0x0

/* Field START_CONV - Write 1 to start a conversion (auto-clears) */
#define ADC_SAR_ADC_CTRL__START_CONV_POS                           9
#define ADC_SAR_ADC_CTRL__START_CONV_WIDTH                         1
#define ADC_SAR_ADC_CTRL__START_CONV_MASK                          (0x1 << ADC_SAR_ADC_CTRL__START_CONV_POS)
#define ADC_SAR_ADC_CTRL__START_CONV_SET(x)                        (((x) & 0x1) << ADC_SAR_ADC_CTRL__START_CONV_POS)
#define ADC_SAR_ADC_CTRL__START_CONV_CLEAR                         (~ADC_SAR_ADC_CTRL__START_CONV_MASK)
#define ADC_SAR_ADC_CTRL__START_CONV_RESET                         0x0

/* Field ADC_CONV_TYPE - Trigger/sequencer mode (0=single-shot, 1=continuous, 2=ext-trigger, 3=reserved) */
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_POS                        10
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_WIDTH                      2
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_MASK                       (0x3 << ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_POS)
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_SET(x)                     (((x) & 0x3) << ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_POS)
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_CLEAR                      (~ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_MASK)
#define ADC_SAR_ADC_CTRL__ADC_CONV_TYPE_RESET                      0x0

/* Field BGCLK_DIV - Background clock divider value */
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_POS                            12
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_WIDTH                          4
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_MASK                           (0xF << ADC_SAR_ADC_CTRL__BGCLK_DIV_POS)
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_SET(x)                         (((x) & 0xF) << ADC_SAR_ADC_CTRL__BGCLK_DIV_POS)
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_CLEAR                          (~ADC_SAR_ADC_CTRL__BGCLK_DIV_MASK)
#define ADC_SAR_ADC_CTRL__BGCLK_DIV_RESET                          0x9

/* Field CONT_CONV_INTV - Continuous conversion interval (in ADC clock cycles) */
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_POS                       16
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_WIDTH                     8
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_MASK                      (0xFF << ADC_SAR_ADC_CTRL__CONT_CONV_INTV_POS)
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_SET(x)                    (((x) & 0xFF) << ADC_SAR_ADC_CTRL__CONT_CONV_INTV_POS)
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_CLEAR                     (~ADC_SAR_ADC_CTRL__CONT_CONV_INTV_MASK)
#define ADC_SAR_ADC_CTRL__CONT_CONV_INTV_RESET                     0x0

/* Field CON_DATA_LT - Continuous conversion data latency (in ADC clock cycles) */
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_POS                          24
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_WIDTH                        6
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_MASK                         (0x3F << ADC_SAR_ADC_CTRL__CON_DATA_LT_POS)
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_SET(x)                       (((x) & 0x3F) << ADC_SAR_ADC_CTRL__CON_DATA_LT_POS)
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_CLEAR                        (~ADC_SAR_ADC_CTRL__CON_DATA_LT_MASK)
#define ADC_SAR_ADC_CTRL__CON_DATA_LT_RESET                        0x0


/*******************************************************************************
 * Register SAR_ADC_CTRL1 (offset 0x004)
 *
 * Analog configuration register. Exposes raw analog tuning bits
 * for ADC characterization and calibration.
 ******************************************************************************/
#define ADC_SAR_ADC_CTRL1_OFFSET                                   0x00000004UL
#define ADC_SAR_ADC_CTRL1_SIZE                                     32
#define ADC_SAR_ADC_CTRL1_RESET                                    0x00000000UL

/* Field ANA_REG - Analog configuration bits (full 32-bit analog register) */
#define ADC_SAR_ADC_CTRL1__ANA_REG_POS                             0
#define ADC_SAR_ADC_CTRL1__ANA_REG_WIDTH                           32
#define ADC_SAR_ADC_CTRL1__ANA_REG_MASK                            (0xFFFFFFFFUL << ADC_SAR_ADC_CTRL1__ANA_REG_POS)
#define ADC_SAR_ADC_CTRL1__ANA_REG_SET(x)                          (((x) & 0xFFFFFFFFUL) << ADC_SAR_ADC_CTRL1__ANA_REG_POS)
#define ADC_SAR_ADC_CTRL1__ANA_REG_CLEAR                           (~ADC_SAR_ADC_CTRL1__ANA_REG_MASK)
#define ADC_SAR_ADC_CTRL1__ANA_REG_RESET                           0x0


/*******************************************************************************
 * Register SAR_ADC_DATA_ULIMIT (offset 0x008)
 *
 * Upper limit for window-mode comparison. If conversion result exceeds
 * this value, DATA_ULIMIT_FAIL is set in SAR_ADC_STATUS.
 ******************************************************************************/
#define ADC_SAR_ADC_DATA_ULIMIT_OFFSET                             0x00000008UL
#define ADC_SAR_ADC_DATA_ULIMIT_SIZE                               32
#define ADC_SAR_ADC_DATA_ULIMIT_RESET                              0x00000FFFUL

/* Field VALUE - 12-bit upper limit threshold */
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_POS                         0
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_WIDTH                       12
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_MASK                        (0xFFF << ADC_SAR_ADC_DATA_ULIMIT__VALUE_POS)
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_SET(x)                      (((x) & 0xFFF) << ADC_SAR_ADC_DATA_ULIMIT__VALUE_POS)
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_CLEAR                       (~ADC_SAR_ADC_DATA_ULIMIT__VALUE_MASK)
#define ADC_SAR_ADC_DATA_ULIMIT__VALUE_RESET                       0xFFF


/*******************************************************************************
 * Register SAR_ADC_DATA_LLIMIT (offset 0x00C)
 *
 * Lower limit for window-mode comparison. If conversion result falls
 * below this value, DATA_LLIMIT_FAIL is set in SAR_ADC_STATUS.
 ******************************************************************************/
#define ADC_SAR_ADC_DATA_LLIMIT_OFFSET                             0x0000000CUL
#define ADC_SAR_ADC_DATA_LLIMIT_SIZE                               32
#define ADC_SAR_ADC_DATA_LLIMIT_RESET                              0x00000000UL

/* Field VALUE - 12-bit lower limit threshold */
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_POS                         0
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_WIDTH                       12
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_MASK                        (0xFFF << ADC_SAR_ADC_DATA_LLIMIT__VALUE_POS)
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_SET(x)                      (((x) & 0xFFF) << ADC_SAR_ADC_DATA_LLIMIT__VALUE_POS)
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_CLEAR                       (~ADC_SAR_ADC_DATA_LLIMIT__VALUE_MASK)
#define ADC_SAR_ADC_DATA_LLIMIT__VALUE_RESET                       0x0


/*******************************************************************************
 * Register SAR_ADC_STATUS (offset 0x010)  [Read-Only]
 *
 * Reflects the current ADC conversion status flags. Flags are sticky
 * and must be cleared by writing to the corresponding clear register
 * (or by clearing via the interrupt path).
 ******************************************************************************/
#define ADC_SAR_ADC_STATUS_OFFSET                                  0x00000010UL
#define ADC_SAR_ADC_STATUS_SIZE                                    32
#define ADC_SAR_ADC_STATUS_RESET                                   0x00000000UL

/* Field CONV_DONE - Conversion complete flag (1 = conversion finished) */
#define ADC_SAR_ADC_STATUS__CONV_DONE_POS                          0
#define ADC_SAR_ADC_STATUS__CONV_DONE_WIDTH                        1
#define ADC_SAR_ADC_STATUS__CONV_DONE_MASK                         (0x1 << ADC_SAR_ADC_STATUS__CONV_DONE_POS)
#define ADC_SAR_ADC_STATUS__CONV_DONE_SET(x)                       (((x) & 0x1) << ADC_SAR_ADC_STATUS__CONV_DONE_POS)
#define ADC_SAR_ADC_STATUS__CONV_DONE_CLEAR                        (~ADC_SAR_ADC_STATUS__CONV_DONE_MASK)
#define ADC_SAR_ADC_STATUS__CONV_DONE_RESET                        0x0

/* Field DATA_ULIMIT_FAIL - Upper limit exceeded flag (1 = result > ULIMIT) */
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_POS                   1
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_WIDTH                 1
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_MASK                  (0x1 << ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_POS)
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_SET(x)                (((x) & 0x1) << ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_POS)
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_CLEAR                 (~ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_MASK)
#define ADC_SAR_ADC_STATUS__DATA_ULIMIT_FAIL_RESET                 0x0

/* Field DATA_LLIMIT_FAIL - Lower limit underflow flag (1 = result < LLIMIT) */
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_POS                   2
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_WIDTH                 1
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_MASK                  (0x1 << ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_POS)
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_SET(x)                (((x) & 0x1) << ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_POS)
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_CLEAR                 (~ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_MASK)
#define ADC_SAR_ADC_STATUS__DATA_LLIMIT_FAIL_RESET                 0x0


/*******************************************************************************
 * Register SAR_ADC_INT_EN (offset 0x014)
 *
 * Interrupt enable register. Each bit enables the corresponding interrupt
 * source from SAR_ADC_STATUS to propagate to the interrupt controller.
 ******************************************************************************/
#define ADC_SAR_ADC_INT_EN_OFFSET                                  0x00000014UL
#define ADC_SAR_ADC_INT_EN_SIZE                                    32
#define ADC_SAR_ADC_INT_EN_RESET                                   0x00000000UL

/* Field CONV_DONE_EN - Enable interrupt on conversion complete */
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_POS                       0
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_WIDTH                     1
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_MASK                      (0x1 << ADC_SAR_ADC_INT_EN__CONV_DONE_EN_POS)
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_SET(x)                    (((x) & 0x1) << ADC_SAR_ADC_INT_EN__CONV_DONE_EN_POS)
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_CLEAR                     (~ADC_SAR_ADC_INT_EN__CONV_DONE_EN_MASK)
#define ADC_SAR_ADC_INT_EN__CONV_DONE_EN_RESET                     0x0

/* Field DATA_ULIMIT_FAIL_EN - Enable interrupt on upper limit fail */
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_POS                1
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_WIDTH              1
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_MASK               (0x1 << ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_POS)
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_SET(x)             (((x) & 0x1) << ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_POS)
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_CLEAR              (~ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_MASK)
#define ADC_SAR_ADC_INT_EN__DATA_ULIMIT_FAIL_EN_RESET              0x0

/* Field DATA_LLIMIT_FAIL_EN - Enable interrupt on lower limit fail */
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_POS                2
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_WIDTH              1
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_MASK               (0x1 << ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_POS)
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_SET(x)             (((x) & 0x1) << ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_POS)
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_CLEAR              (~ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_MASK)
#define ADC_SAR_ADC_INT_EN__DATA_LLIMIT_FAIL_EN_RESET              0x0


/*******************************************************************************
 * Register SAR_ADC_DATA (offset 0x018)  [Read-Only]
 *
 * Holds the 12-bit result of the most recent ADC conversion. Valid only
 * after CONV_DONE is set in SAR_ADC_STATUS.
 ******************************************************************************/
#define ADC_SAR_ADC_DATA_OFFSET                                    0x00000018UL
#define ADC_SAR_ADC_DATA_SIZE                                      32
#define ADC_SAR_ADC_DATA_RESET                                     0x00000000UL

/* Field DATA - 12-bit ADC conversion result */
#define ADC_SAR_ADC_DATA__DATA_POS                                 0
#define ADC_SAR_ADC_DATA__DATA_WIDTH                               12
#define ADC_SAR_ADC_DATA__DATA_MASK                                (0xFFF << ADC_SAR_ADC_DATA__DATA_POS)
#define ADC_SAR_ADC_DATA__DATA_SET(x)                              (((x) & 0xFFF) << ADC_SAR_ADC_DATA__DATA_POS)
#define ADC_SAR_ADC_DATA__DATA_CLEAR                               (~ADC_SAR_ADC_DATA__DATA_MASK)
#define ADC_SAR_ADC_DATA__DATA_RESET                               0x0


/*******************************************************************************
 * Register SAR_ADC_BIST_CTRL (offset 0xFF0)
 *
 * Built-In Self-Test control register. Enables BIST mode and sets the
 * reference min/max bounds for the self-test sweep.
 ******************************************************************************/
#define ADC_SAR_ADC_BIST_CTRL_OFFSET                               0x00000FF0UL
#define ADC_SAR_ADC_BIST_CTRL_SIZE                                 32
#define ADC_SAR_ADC_BIST_CTRL_RESET                                0x00000000UL

/* Field BIST_MODE - BIST mode enable (1 = BIST active) */
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_POS                       0
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_WIDTH                     1
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_MASK                      (0x1 << ADC_SAR_ADC_BIST_CTRL__BIST_MODE_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_SET(x)                    (((x) & 0x1) << ADC_SAR_ADC_BIST_CTRL__BIST_MODE_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_CLEAR                     (~ADC_SAR_ADC_BIST_CTRL__BIST_MODE_MASK)
#define ADC_SAR_ADC_BIST_CTRL__BIST_MODE_RESET                     0x0

/* Field BIST_START - Write 1 to start BIST sequence (auto-clears) */
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_POS                      1
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_WIDTH                    1
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_MASK                     (0x1 << ADC_SAR_ADC_BIST_CTRL__BIST_START_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_SET(x)                   (((x) & 0x1) << ADC_SAR_ADC_BIST_CTRL__BIST_START_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_CLEAR                    (~ADC_SAR_ADC_BIST_CTRL__BIST_START_MASK)
#define ADC_SAR_ADC_BIST_CTRL__BIST_START_RESET                    0x0

/* Field BIST_REF_MIN - BIST reference minimum value (12-bit) */
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_POS                    2
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_WIDTH                  12
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_MASK                   (0xFFF << ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_SET(x)                 (((x) & 0xFFF) << ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_CLEAR                  (~ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_MASK)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MIN_RESET                  0x0

/* Field BIST_REF_MAX - BIST reference maximum value (12-bit) */
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_POS                    14
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_WIDTH                  12
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_MASK                   (0xFFF << ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_SET(x)                 (((x) & 0xFFF) << ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_POS)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_CLEAR                  (~ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_MASK)
#define ADC_SAR_ADC_BIST_CTRL__BIST_REF_MAX_RESET                  0x0


/*******************************************************************************
 * Register SAR_ADC_BIST_STS (offset 0xFF4)  [Read-Only]
 *
 * BIST status register. Reflects outcome of the last BIST run.
 ******************************************************************************/
#define ADC_SAR_ADC_BIST_STS_OFFSET                                0x00000FF4UL
#define ADC_SAR_ADC_BIST_STS_SIZE                                  32
#define ADC_SAR_ADC_BIST_STS_RESET                                 0x00000000UL

/* Field BIST_DONE - BIST sequence complete (1 = done) */
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_POS                        0
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_WIDTH                      1
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_MASK                       (0x1 << ADC_SAR_ADC_BIST_STS__BIST_DONE_POS)
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_SET(x)                     (((x) & 0x1) << ADC_SAR_ADC_BIST_STS__BIST_DONE_POS)
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_CLEAR                      (~ADC_SAR_ADC_BIST_STS__BIST_DONE_MASK)
#define ADC_SAR_ADC_BIST_STS__BIST_DONE_RESET                      0x0

/* Field BIST_FAIL - BIST result failure flag (1 = test failed) */
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_POS                        1
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_WIDTH                      1
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_MASK                       (0x1 << ADC_SAR_ADC_BIST_STS__BIST_FAIL_POS)
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_SET(x)                     (((x) & 0x1) << ADC_SAR_ADC_BIST_STS__BIST_FAIL_POS)
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_CLEAR                      (~ADC_SAR_ADC_BIST_STS__BIST_FAIL_MASK)
#define ADC_SAR_ADC_BIST_STS__BIST_FAIL_RESET                      0x0

/** \} group_adc_driver_register */

#ifdef __cplusplus
}
#endif

#endif /* _ADC_REGISTERS_H_ */
