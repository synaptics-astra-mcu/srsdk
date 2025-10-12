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


/**
 * \file	gpio_registers.h
 *
 * \brief	This file contains the information regarding the registers
 * of the GPIO driver.
 *
 * \details
 */

#ifndef _GPIO_REGISTERS_H_
#define _GPIO_REGISTERS_H_

#include "syna_device.h"

/**
 * \addtogroup group_gpio_registers
 * \{
 * Register details of GPIO peripheral
 *
 */

/*******************************************************************************
*                               Register Definition
*******************************************************************************/

/**
 * \addtogroup group_gpio_register_definition
 * \{
 * \brief Register Definition for GPIO driver
 */

/**
 * \brief Structure defining GPIO driver registers.
 */
typedef struct 
{
    /* GPIO_SWPORTA_DR Register */ 
    __IO uint32_t SWPORTA_DR; 

    /*GPIO_SWPORTA_DDR Register */
    __IO uint32_t SWPORTA_DDR;

    /* Reserved bits */
    __IO uint32_t RSVD_1[10];

    /* GPIO_INTEN Register*/
    __IO uint32_t INTEN;

    /* GPIO_INTMASK Register*/
    __IO uint32_t INTMASK;

    /*GPIO_INTTYPE_LEVEL Register*/
    __IO uint32_t INTTYPE_LEVEL;

    /* GPIO_INT_POLARITY Register*/
    __IO uint32_t INT_POLARITY;

    /* GPIO_INTSTATUS Register*/
    __I  uint32_t INTSTATUS;

    /*GPIO_RAW_INTSTATUS Register*/
    __I  uint32_t RAW_INTSTATUS;

    /* GPIO_DEBOUNCE Register*/
    __IO uint32_t DEBOUNCE;

    /*GPIO_PORTA_EOI Register*/
    __O  uint32_t PORTA_EOI;

    /*GPIO_EXT_PORTA Register*/
    __I  uint32_t EXT_PORTA;

    /* Reserved bits */
    __IO uint32_t RSVD_2[3];

    /*GPIO_LS_SYNC Register*/
    __IO uint32_t LS_SYNC;

    /*GPIO_ID_CODE Register*/
    __I  uint32_t ID_CODE;

    /*GPIO_INT_BOTHEDGE Register*/
    __IO uint32_t INT_BOTHEDGE;

    /*GPIO_VER_ID_CODE Register*/
    __I  uint32_t VER_ID_CODE;

    /*GPIO_CONFIG_REG2 Register*/
    __I  uint32_t CONFIG_REG2;

    /*GPIO_CONFIG_REG1 Register*/
    __I  uint32_t CONFIG_REG1;
} GPIO_REG_Type;
/** \} group_gpio_register_definition */

/******************************************************************************* 
                            GPIO Register Access
*******************************************************************************/

/**
 * \addtogroup group_gpio_register_access
 * \{
 * \brief Register Access for GPIO driver
 */
#define GPIO_SWPORTA_DR(base)                       (((GPIO_REG_Type *)(base))->SWPORTA_DR)
#define GPIO_SWPORTA_DDR(base)                      (((GPIO_REG_Type *)(base))->SWPORTA_DDR)
#define GPIO_INTEN(base)                            (((GPIO_REG_Type *)(base))->INTEN)
#define GPIO_INTMASK(base)                          (((GPIO_REG_Type *)(base))->INTMASK)
#define GPIO_INTTYPE_LEVEL(base)                    (((GPIO_REG_Type *)(base))->INTTYPE_LEVEL)
#define GPIO_INT_POLARITY(base)                     (((GPIO_REG_Type *)(base))->INT_POLARITY)
#define GPIO_INTSTATUS(base)                        (((GPIO_REG_Type *)(base))->INTSTATUS)
#define GPIO_RAW_INTSTATUS(base)                    (((GPIO_REG_Type *)(base))->RAW_INTSTATUS)                       
#define GPIO_DEBOUNCE(base)                         (((GPIO_REG_Type *)(base))->DEBOUNCE)
#define GPIO_PORTA_EOI(base)                        (((GPIO_REG_Type *)(base))->PORTA_EOI)
#define GPIO_EXT_PORTA(base)                        (((GPIO_REG_Type *)(base))->EXT_PORTA)
#define GPIO_LS_SYNC(base)                          (((GPIO_REG_Type *)(base))->LS_SYNC)
#define GPIO_ID_CODE(base)                          (((GPIO_REG_Type *)(base))->ID_CODE)
#define GPIO_INT_BOTHEDGE(base)                     (((GPIO_REG_Type *)(base))->INT_BOTHEDGE)
#define GPIO_VER_ID_CODE(base)                      (((GPIO_REG_Type *)(base))->VER_ID_CODE)
#define GPIO_CONFIG_REG2(base)                      (((GPIO_REG_Type *)(base))->CONFIG_REG2)
#define GPIO_CONFIG_REG1(base)                      (((GPIO_REG_Type *)(base))->CONFIG_REG1)
/** \} group_gpio_register_access */

/******************************************************************************* 
                            GPIO Register Details
*******************************************************************************/
/**
 * \addtogroup group_gpio_register_details
 * \{
 * \brief Register Details for GPIO driver
 */

/* Register GPIO_SWPORTA_DR */
#define GPIO_SWPORTA_DR_OFFSET                                                   0x0
#define GPIO_SWPORTA_DR_SIZE                                                     32
#define GPIO_SWPORTA_DR_RESET                                                    0x0

/* Fields for register GPIO_SWPORTA_DR */

/* Field RSVD_GPIO_SWPORTA_DR definitions */
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS                                4
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_WIDTH                              28
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_MASK                               (0xfffffff << GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS)
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_SET(x)                             (((x) & 0xfffffff ) << GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS)
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_CLEAR                              (~GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_MASK)
#define GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_RESET                              0x0

/* Field GPIO_SWPORTA_DR definitions */
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS                                     0
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_WIDTH                                   4
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_MASK                                    (0xf << GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS)
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_SET(x)                                  (((x) & 0xf ) << GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS)
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_CLEAR                                   (~GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_MASK)
#define GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_RESET                                   0x0


/* Register GPIO_SWPORTA_DDR */
#define GPIO_SWPORTA_DDR_OFFSET                                                  0x4
#define GPIO_SWPORTA_DDR_SIZE                                                    32
#define GPIO_SWPORTA_DDR_RESET                                                   0x0

/* Fields for register GPIO_SWPORTA_DDR */

/* Field RSVD_GPIO_SWPORTA_DDR definitions */
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS                              4
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_WIDTH                            28
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_MASK                             (0xfffffff << GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS)
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_SET(x)                           (((x) & 0xfffffff ) << GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS)
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_CLEAR                            (~GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_MASK)
#define GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_RESET                            0x0

/* Field GPIO_SWPORTA_DDR definitions */
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS                                   0
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_WIDTH                                 4
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_MASK                                  (0xf << GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS)
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_SET(x)                                (((x) & 0xf ) << GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS)
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_CLEAR                                 (~GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_MASK)
#define GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_RESET                                 0x0


/* Register GPIO_INTEN */
#define GPIO_INTEN_OFFSET                                                        0x30
#define GPIO_INTEN_SIZE                                                          32
#define GPIO_INTEN_RESET                                                         0x0
/* Fields for register GPIO_INTEN */

/* Field RSVD_GPIO_INTEN definitions */
#define GPIO_INTEN__RSVD_GPIO_INTEN_POS                                          4
#define GPIO_INTEN__RSVD_GPIO_INTEN_WIDTH                                        28
#define GPIO_INTEN__RSVD_GPIO_INTEN_MASK                                         (0xfffffff << GPIO_INTEN__RSVD_GPIO_INTEN_POS)
#define GPIO_INTEN__RSVD_GPIO_INTEN_SET(x)                                       (((x) & 0xfffffff ) << GPIO_INTEN__RSVD_GPIO_INTEN_POS)
#define GPIO_INTEN__RSVD_GPIO_INTEN_CLEAR                                        (~GPIO_INTEN__RSVD_GPIO_INTEN_MASK)
#define GPIO_INTEN__RSVD_GPIO_INTEN_RESET                                        0x0

/* Field GPIO_INTEN definitions */
#define GPIO_INTEN__GPIO_INTEN_POS                                               0
#define GPIO_INTEN__GPIO_INTEN_WIDTH                                             4
#define GPIO_INTEN__GPIO_INTEN_MASK                                              (0xf << GPIO_INTEN__GPIO_INTEN_POS)
#define GPIO_INTEN__GPIO_INTEN_SET(x)                                            (((x) & 0xf ) << GPIO_INTEN__GPIO_INTEN_POS)
#define GPIO_INTEN__GPIO_INTEN_CLEAR                                             (~GPIO_INTEN__GPIO_INTEN_MASK)
#define GPIO_INTEN__GPIO_INTEN_RESET                                             0x0


/* Register GPIO_INTMASK */
#define GPIO_INTMASK_OFFSET                                                      0x34
#define GPIO_INTMASK_SIZE                                                        32
#define GPIO_INTMASK_RESET                                                       0x0
/* Fields for register GPIO_INTMASK */

/* Field RSVD_GPIO_INTMASK definitions */
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_POS                                      4
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_WIDTH                                    28
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_MASK                                     (0xfffffff << GPIO_INTMASK__RSVD_GPIO_INTMASK_POS)
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_SET(x)                                   (((x) & 0xfffffff ) << GPIO_INTMASK__RSVD_GPIO_INTMASK_POS)
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_CLEAR                                    (~GPIO_INTMASK__RSVD_GPIO_INTMASK_MASK)
#define GPIO_INTMASK__RSVD_GPIO_INTMASK_RESET                                    0x0

/* Field GPIO_INTMASK definitions */
#define GPIO_INTMASK__GPIO_INTMASK_POS                                           0
#define GPIO_INTMASK__GPIO_INTMASK_WIDTH                                         4
#define GPIO_INTMASK__GPIO_INTMASK_MASK                                          (0xf << GPIO_INTMASK__GPIO_INTMASK_POS)
#define GPIO_INTMASK__GPIO_INTMASK_SET(x)                                        (((x) & 0xf ) << GPIO_INTMASK__GPIO_INTMASK_POS)
#define GPIO_INTMASK__GPIO_INTMASK_CLEAR                                         (~GPIO_INTMASK__GPIO_INTMASK_MASK)
#define GPIO_INTMASK__GPIO_INTMASK_RESET                                         0x0


/* Register GPIO_INTTYPE_LEVEL */
#define GPIO_INTTYPE_LEVEL_OFFSET                                                0x38
#define GPIO_INTTYPE_LEVEL_SIZE                                                  32
#define GPIO_INTTYPE_LEVEL_RESET                                                 0x0

/* Fields for register GPIO_INTTYPE_LEVEL */

/* Field RSVD_GPIO_INTTYPE_LEVEL definitions */
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS                          4
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_WIDTH                        28
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_MASK                         (0xfffffff << GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS)
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_SET(x)                       (((x) & 0xfffffff ) << GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS)
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_CLEAR                        (~GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_MASK)
#define GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_RESET                        0x0

/* Field GPIO_INTTYPE_LEVEL definitions */
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS                               0
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_WIDTH                             4
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_MASK                              (0xf << GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS)
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_SET(x)                            (((x) & 0xf ) << GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS)
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_CLEAR                             (~GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_MASK)
#define GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_RESET                             0x0


/* Register GPIO_INT_POLARITY */
#define GPIO_INT_POLARITY_OFFSET                                                 0x3c
#define GPIO_INT_POLARITY_SIZE                                                   32
#define GPIO_INT_POLARITY_RESET                                                  0x0

/* Fields for register GPIO_INT_POLARITY */

/* Field RSVD_GPIO_INT_POLARITY definitions */
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS                            4
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_WIDTH                          28
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_MASK                           (0xfffffff << GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS)
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_SET(x)                         (((x) & 0xfffffff ) << GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS)
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_CLEAR                          (~GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_MASK)
#define GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_RESET                          0x0

/* Field GPIO_INT_POLARITY definitions */
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS                                 0
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_WIDTH                               4
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_MASK                                (0xf << GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS)
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_SET(x)                              (((x) & 0xf ) << GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS)
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_CLEAR                               (~GPIO_INT_POLARITY__GPIO_INT_POLARITY_MASK)
#define GPIO_INT_POLARITY__GPIO_INT_POLARITY_RESET                               0x0

/* Register GPIO_INTSTATUS */
#define GPIO_INTSTATUS_OFFSET                                                    0x40
#define GPIO_INTSTATUS_SIZE                                                      32
#define GPIO_INTSTATUS_RESET                                                     0x0

/* Fields for register GPIO_INTSTATUS */

/* Field RSVD_GPIO_INTSTATUS definitions */
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS                                  4
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_WIDTH                                28
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_MASK                                 (0xfffffff << GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS)
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_SET(x)                               (((x) & 0xfffffff ) << GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS)
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_CLEAR                                (~GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_MASK)
#define GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_RESET                                0x0

/* Field GPIO_INTSTATUS definitions */
#define GPIO_INTSTATUS__GPIO_INTSTATUS_POS                                       0
#define GPIO_INTSTATUS__GPIO_INTSTATUS_WIDTH                                     4
#define GPIO_INTSTATUS__GPIO_INTSTATUS_MASK                                      (0xf << GPIO_INTSTATUS__GPIO_INTSTATUS_POS)
#define GPIO_INTSTATUS__GPIO_INTSTATUS_SET(x)                                    (((x) & 0xf ) << GPIO_INTSTATUS__GPIO_INTSTATUS_POS)
#define GPIO_INTSTATUS__GPIO_INTSTATUS_CLEAR                                     (~GPIO_INTSTATUS__GPIO_INTSTATUS_MASK)
#define GPIO_INTSTATUS__GPIO_INTSTATUS_RESET                                     0x0


/* Register GPIO_RAW_INTSTATUS */
#define GPIO_RAW_INTSTATUS_OFFSET                                                0x44
#define GPIO_RAW_INTSTATUS_SIZE                                                  32
#define GPIO_RAW_INTSTATUS_RESET                                                 0x0

/* Fields for register GPIO_RAW_INTSTATUS */

/* Field RSVD_GPIO_RAW_INTMASK definitions */
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS                            4
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_WIDTH                          28
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_MASK                           (0xfffffff << GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS)
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_SET(x)                         (((x) & 0xfffffff ) << GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS)
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_CLEAR                          (~GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_MASK)
#define GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_RESET                          0x0

/* Field GPIO_RAW_INTSTATUS definitions */
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS                               0
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_WIDTH                             4
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_MASK                              (0xf << GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS)
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_SET(x)                            (((x) & 0xf ) << GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS)
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_CLEAR                             (~GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_MASK)
#define GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_RESET                             0x0

/* Register GPIO_DEBOUNCE */
#define GPIO_DEBOUNCE_OFFSET                                                     0x48
#define GPIO_DEBOUNCE_SIZE                                                       32
#define GPIO_DEBOUNCE_RESET                                                      0x0

/* Fields for register GPIO_DEBOUNCE */

/* Field RSVD_GPIO_DEBOUNCE definitions */
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS                                    4
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_WIDTH                                  28
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_MASK                                   (0xfffffff << GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS)
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_SET(x)                                 (((x) & 0xfffffff ) << GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS)
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_CLEAR                                  (~GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_MASK)
#define GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_RESET                                  0x0

/* Field GPIO_DEBOUNCE definitions */
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS                                         0
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_WIDTH                                       4
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_MASK                                        (0xf << GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS)
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_SET(x)                                      (((x) & 0xf ) << GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS)
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_CLEAR                                       (~GPIO_DEBOUNCE__GPIO_DEBOUNCE_MASK)
#define GPIO_DEBOUNCE__GPIO_DEBOUNCE_RESET                                       0x0

/* Register GPIO_PORTA_EOI */
#define GPIO_PORTA_EOI_OFFSET                                                    0x4c
#define GPIO_PORTA_EOI_SIZE                                                      32
#define GPIO_PORTA_EOI_RESET                                                     0x0

/* Fields for register GPIO_PORTA_EOI */

/* Field RSVD_GPIO_PORTA_EOI definitions */
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS                                  4
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_WIDTH                                28
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_MASK                                 (0xfffffff << GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS)
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_SET(x)                               (((x) & 0xfffffff ) << GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS)
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_CLEAR                                (~GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_MASK)
#define GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_RESET                                0x0

/* Field GPIO_PORTA_EOI definitions */
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS                                       0
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_WIDTH                                     4
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_MASK                                      (0xf << GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS)
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_SET(x)                                    (((x) & 0xf ) << GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS)
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_CLEAR                                     (~GPIO_PORTA_EOI__GPIO_PORTA_EOI_MASK)
#define GPIO_PORTA_EOI__GPIO_PORTA_EOI_RESET                                     0x0


/* Register GPIO_EXT_PORTA */
#define GPIO_EXT_PORTA_OFFSET                                                    0x50
#define GPIO_EXT_PORTA_SIZE                                                      32
#define GPIO_EXT_PORTA_RESET                                                     0x0

/* Fields for register GPIO_EXT_PORTA */

/* Field RSVD_GPIO_EXT_PORTA definitions */
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS                                  4
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_WIDTH                                28
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_MASK                                 (0xfffffff << GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS)
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_SET(x)                               (((x) & 0xfffffff ) << GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS)
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_CLEAR                                (~GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_MASK)
#define GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_RESET                                0x0

/* Field GPIO_EXT_PORTA definitions */
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS                                       0
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_WIDTH                                     4
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_MASK                                      (0xf << GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS)
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_SET(x)                                    (((x) & 0xf ) << GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS)
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_CLEAR                                     (~GPIO_EXT_PORTA__GPIO_EXT_PORTA_MASK)
#define GPIO_EXT_PORTA__GPIO_EXT_PORTA_RESET                                     0x0

/* Register GPIO_LS_SYNC */
#define GPIO_LS_SYNC_OFFSET                                                      0x60
#define GPIO_LS_SYNC_SIZE                                                        32
#define GPIO_LS_SYNC_RESET                                                       0x0

/* Fields for register GPIO_LS_SYNC */

/* Field RSVD_GPIO_LS_SYNC definitions */
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS                                      1
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_WIDTH                                    31
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_MASK                                     (0x7fffffff << GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS)
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_SET(x)                                   (((x) & 0x7fffffff ) << GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS)
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_CLEAR                                    (~GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_MASK)
#define GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_RESET                                    0x0

/* Field GPIO_LS_SYNC definitions */
#define GPIO_LS_SYNC__GPIO_LS_SYNC_POS                                           0
#define GPIO_LS_SYNC__GPIO_LS_SYNC_WIDTH                                         1
#define GPIO_LS_SYNC__GPIO_LS_SYNC_MASK                                          (0x1 << GPIO_LS_SYNC__GPIO_LS_SYNC_POS)
#define GPIO_LS_SYNC__GPIO_LS_SYNC_SET(x)                                        (((x) & 0x1 ) << GPIO_LS_SYNC__GPIO_LS_SYNC_POS)
#define GPIO_LS_SYNC__GPIO_LS_SYNC_CLEAR                                         (~GPIO_LS_SYNC__GPIO_LS_SYNC_MASK)
#define GPIO_LS_SYNC__GPIO_LS_SYNC_RESET                                         0x0

/* Register GPIO_ID_CODE */
#define GPIO_ID_CODE_OFFSET                                                      0x64
#define GPIO_ID_CODE_SIZE                                                        32
#define GPIO_ID_CODE_RESET                                                       0x0

/* Fields for register GPIO_ID_CODE */

/* Field GPIO_ID_CODE definitions */
#define GPIO_ID_CODE__GPIO_ID_CODE_POS                                           0
#define GPIO_ID_CODE__GPIO_ID_CODE_WIDTH                                         32
#define GPIO_ID_CODE__GPIO_ID_CODE_MASK                                          (0xffffffff << GPIO_ID_CODE__GPIO_ID_CODE_POS)
#define GPIO_ID_CODE__GPIO_ID_CODE_SET(x)                                        (((x) & 0xffffffff ) << GPIO_ID_CODE__GPIO_ID_CODE_POS)
#define GPIO_ID_CODE__GPIO_ID_CODE_CLEAR                                         (~GPIO_ID_CODE__GPIO_ID_CODE_MASK)
#define GPIO_ID_CODE__GPIO_ID_CODE_RESET                                         0x0

/* Register GPIO_INT_BOTHEDGE */
#define GPIO_INT_BOTHEDGE_OFFSET                                                 0x68
#define GPIO_INT_BOTHEDGE_SIZE                                                   32
#define GPIO_INT_BOTHEDGE_RESET                                                  0x0

/* Fields for register GPIO_INT_BOTHEDGE */

/* Field RSVD_GPIO_INT_BOTHEDGE definitions */
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS                            4
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_WIDTH                          28
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_MASK                           (0xfffffff << GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS)
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_SET(x)                         (((x) & 0xfffffff ) << GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS)
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_CLEAR                          (~GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_MASK)
#define GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_RESET                          0x0

/* Field GPIO_INT_BOTHEDGE definitions */
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS                                 0
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_WIDTH                               4
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_MASK                                (0xf << GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS)
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_SET(x)                              (((x) & 0xf ) << GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS)
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_CLEAR                               (~GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_MASK)
#define GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_RESET                               0x0


/* Register GPIO_VER_ID_CODE */
#define GPIO_VER_ID_CODE_OFFSET                                                  0x6c
#define GPIO_VER_ID_CODE_SIZE                                                    32
#define GPIO_VER_ID_CODE_RESET                                                   0x3231342a

/* Fields for register GPIO_VER_ID_CODE */

/* Field GPIO_VER_ID_CODE definitions */
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS                                   0
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_WIDTH                                 32
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_MASK                                  (0xffffffff << GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS)
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_SET(x)                                (((x) & 0xffffffff ) << GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS)
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_CLEAR                                 (~GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_MASK)
#define GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_RESET                                 0x3231342a


/* Register GPIO_CONFIG_REG2 */
#define GPIO_CONFIG_REG2_OFFSET                                                  0x70
#define GPIO_CONFIG_REG2_SIZE                                                    32
#define GPIO_CONFIG_REG2_RESET                                                   0x39ce3

/* Fields for register GPIO_CONFIG_REG2 */

/* Field RSVD_GPIO_CONFIG_REG2 definitions */
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS                              20
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_WIDTH                            12
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_MASK                             (0xfff << GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS)
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_SET(x)                           (((x) & 0xfff ) << GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS)
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_CLEAR                            (~GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_MASK)
#define GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_RESET                            0x0

/* Field ENCODED_ID_PWIDTH_D definitions */
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS                                15
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_WIDTH                              5
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK                               (0x1f << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_SET(x)                             (((x) & 0x1f ) << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_CLEAR                              (~GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_C definitions */
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS                                10
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_WIDTH                              5
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK                               (0x1f << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_SET(x)                             (((x) & 0x1f ) << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_CLEAR                              (~GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_B definitions */
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS                                5
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_WIDTH                              5
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK                               (0x1f << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_SET(x)                             (((x) & 0x1f ) << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_CLEAR                              (~GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_A definitions */
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS                                0
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_WIDTH                              5
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK                               (0x1f << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_SET(x)                             (((x) & 0x1f ) << GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_CLEAR                              (~GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK)
#define GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_RESET                              0x3


/* Register GPIO_CONFIG_REG1 */
#define GPIO_CONFIG_REG1_OFFSET                                                  0x74
#define GPIO_CONFIG_REG1_SIZE                                                    32
#define GPIO_CONFIG_REG1_RESET                                                   0x3ff0f2

/* Fields for register GPIO_CONFIG_REG1 */

/* Field RSVD_GPIO_CONFIG_REG1 definitions */
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS                              22
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_WIDTH                            10
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_MASK                             (0x3ff << GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS)
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_SET(x)                           (((x) & 0x3ff ) << GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS)
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_CLEAR                            (~GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_MASK)
#define GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_RESET                            0x0

/* Field INTERRUPT_BOTH_EDGE_TYPE definitions */
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS                           21
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_WIDTH                         1
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK                          (0x1 << GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_SET(x)                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_CLEAR                         (~GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK)
#define GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_RESET                         0x1

/* Field ENCODED_ID_WIDTH definitions */
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS                                   16
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_WIDTH                                 5
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_MASK                                  (0x1f << GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_SET(x)                                (((x) & 0x1f ) << GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_CLEAR                                 (~GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_MASK)
#define GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_RESET                                 0x1f

/* Field GPIO_ID definitions */
#define GPIO_CONFIG_REG1__GPIO_ID_POS                                            15
#define GPIO_CONFIG_REG1__GPIO_ID_WIDTH                                          1
#define GPIO_CONFIG_REG1__GPIO_ID_MASK                                           (0x1 << GPIO_CONFIG_REG1__GPIO_ID_POS)
#define GPIO_CONFIG_REG1__GPIO_ID_SET(x)                                         (((x) & 0x1 ) << GPIO_CONFIG_REG1__GPIO_ID_POS)
#define GPIO_CONFIG_REG1__GPIO_ID_CLEAR                                          (~GPIO_CONFIG_REG1__GPIO_ID_MASK)
#define GPIO_CONFIG_REG1__GPIO_ID_RESET                                          0x1

/* Field ADD_ENCODED_PARAMS definitions */
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS                                 14
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_WIDTH                               1
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK                                (0x1 << GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_SET(x)                              (((x) & 0x1 ) << GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_CLEAR                               (~GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK)
#define GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_RESET                               0x1

/* Field DEBOUNCE definitions */
#define GPIO_CONFIG_REG1__DEBOUNCE_POS                                           13
#define GPIO_CONFIG_REG1__DEBOUNCE_WIDTH                                         1
#define GPIO_CONFIG_REG1__DEBOUNCE_MASK                                          (0x1 << GPIO_CONFIG_REG1__DEBOUNCE_POS)
#define GPIO_CONFIG_REG1__DEBOUNCE_SET(x)                                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__DEBOUNCE_POS)
#define GPIO_CONFIG_REG1__DEBOUNCE_CLEAR                                         (~GPIO_CONFIG_REG1__DEBOUNCE_MASK)
#define GPIO_CONFIG_REG1__DEBOUNCE_RESET                                         0x1

/* Field PORTA_INTR definitions */
#define GPIO_CONFIG_REG1__PORTA_INTR_POS                                         12
#define GPIO_CONFIG_REG1__PORTA_INTR_WIDTH                                       1
#define GPIO_CONFIG_REG1__PORTA_INTR_MASK                                        (0x1 << GPIO_CONFIG_REG1__PORTA_INTR_POS)
#define GPIO_CONFIG_REG1__PORTA_INTR_SET(x)                                      (((x) & 0x1 ) << GPIO_CONFIG_REG1__PORTA_INTR_POS)
#define GPIO_CONFIG_REG1__PORTA_INTR_CLEAR                                       (~GPIO_CONFIG_REG1__PORTA_INTR_MASK)
#define GPIO_CONFIG_REG1__PORTA_INTR_RESET                                       0x1

/* Field HW_PORTD definitions */
#define GPIO_CONFIG_REG1__HW_PORTD_POS                                           11
#define GPIO_CONFIG_REG1__HW_PORTD_WIDTH                                         1
#define GPIO_CONFIG_REG1__HW_PORTD_MASK                                          (0x1 << GPIO_CONFIG_REG1__HW_PORTD_POS)
#define GPIO_CONFIG_REG1__HW_PORTD_SET(x)                                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__HW_PORTD_POS)
#define GPIO_CONFIG_REG1__HW_PORTD_CLEAR                                         (~GPIO_CONFIG_REG1__HW_PORTD_MASK)
#define GPIO_CONFIG_REG1__HW_PORTD_RESET                                         0x0

/* Field HW_PORTC definitions */
#define GPIO_CONFIG_REG1__HW_PORTC_POS                                           10
#define GPIO_CONFIG_REG1__HW_PORTC_WIDTH                                         1
#define GPIO_CONFIG_REG1__HW_PORTC_MASK                                          (0x1 << GPIO_CONFIG_REG1__HW_PORTC_POS)
#define GPIO_CONFIG_REG1__HW_PORTC_SET(x)                                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__HW_PORTC_POS)
#define GPIO_CONFIG_REG1__HW_PORTC_CLEAR                                         (~GPIO_CONFIG_REG1__HW_PORTC_MASK)
#define GPIO_CONFIG_REG1__HW_PORTC_RESET                                         0x0

/* Field HW_PORTB definitions */
#define GPIO_CONFIG_REG1__HW_PORTB_POS                                           9
#define GPIO_CONFIG_REG1__HW_PORTB_WIDTH                                         1
#define GPIO_CONFIG_REG1__HW_PORTB_MASK                                          (0x1 << GPIO_CONFIG_REG1__HW_PORTB_POS)
#define GPIO_CONFIG_REG1__HW_PORTB_SET(x)                                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__HW_PORTB_POS)
#define GPIO_CONFIG_REG1__HW_PORTB_CLEAR                                         (~GPIO_CONFIG_REG1__HW_PORTB_MASK)
#define GPIO_CONFIG_REG1__HW_PORTB_RESET                                         0x0

/* Field HW_PORTA definitions */
#define GPIO_CONFIG_REG1__HW_PORTA_POS                                           8
#define GPIO_CONFIG_REG1__HW_PORTA_WIDTH                                         1
#define GPIO_CONFIG_REG1__HW_PORTA_MASK                                          (0x1 << GPIO_CONFIG_REG1__HW_PORTA_POS)
#define GPIO_CONFIG_REG1__HW_PORTA_SET(x)                                        (((x) & 0x1 ) << GPIO_CONFIG_REG1__HW_PORTA_POS)
#define GPIO_CONFIG_REG1__HW_PORTA_CLEAR                                         (~GPIO_CONFIG_REG1__HW_PORTA_MASK)
#define GPIO_CONFIG_REG1__HW_PORTA_RESET                                         0x0

/* Field PORTD_SINGLE_CTL definitions */
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS                                   7
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_WIDTH                                 1
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_MASK                                  (0x1 << GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_CLEAR                                 (~GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_MASK)
#define GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_RESET                                 0x1

/* Field PORTC_SINGLE_CTL definitions */
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS                                   6
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_WIDTH                                 1
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_MASK                                  (0x1 << GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_CLEAR                                 (~GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_MASK)
#define GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_RESET                                 0x1

/* Field PORTB_SINGLE_CTL definitions */
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS                                   5
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_WIDTH                                 1
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_MASK                                  (0x1 << GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_CLEAR                                 (~GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_MASK)
#define GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_RESET                                 0x1

/* Field PORTA_SINGLE_CTL definitions */
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS                                   4
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_WIDTH                                 1
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_MASK                                  (0x1 << GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_CLEAR                                 (~GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_MASK)
#define GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_RESET                                 0x1

/* Field NUM_PORTS definitions */
#define GPIO_CONFIG_REG1__NUM_PORTS_POS                                          2
#define GPIO_CONFIG_REG1__NUM_PORTS_WIDTH                                        2
#define GPIO_CONFIG_REG1__NUM_PORTS_MASK                                         (0x3 << GPIO_CONFIG_REG1__NUM_PORTS_POS)
#define GPIO_CONFIG_REG1__NUM_PORTS_SET(x)                                       (((x) & 0x3 ) << GPIO_CONFIG_REG1__NUM_PORTS_POS)
#define GPIO_CONFIG_REG1__NUM_PORTS_CLEAR                                        (~GPIO_CONFIG_REG1__NUM_PORTS_MASK)
#define GPIO_CONFIG_REG1__NUM_PORTS_RESET                                        0x0

/* Field APB_DATA_WIDTH definitions */
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS                                     0
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_WIDTH                                   2
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_MASK                                    (0x3 << GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_SET(x)                                  (((x) & 0x3 ) << GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_CLEAR                                   (~GPIO_CONFIG_REG1__APB_DATA_WIDTH_MASK)
#define GPIO_CONFIG_REG1__APB_DATA_WIDTH_RESET                                   0x2

/** \} group_gpio_register_details */

/** \} group_gpio_registers */

#endif    /* _GPIO_REGISTERS_H_ */