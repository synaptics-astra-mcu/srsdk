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

#ifndef _GLOBAL_REGISTERS_H_
#define _GLOBAL_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define GLOBAL_S_BASE_ADDRESS                                                       MEMMAP_GLOBAL_BASE_ADDRESS
#define GLOBAL_S_END_ADDRESS                                                        MEMMAP_GLOBAL_END_ADDRESS

#define GLOBAL_NS_BASE_ADDRESS                                                      MEMMAP_GLOBAL_NS_BASE_ADDRESS
#define GLOBAL_NS_END_ADDRESS                                                       MEMMAP_GLOBAL_NS_END_ADDRESS

#define GLOBAL_BASE_ADDRESS                                                         GLOBAL_S_BASE_ADDRESS
#define GLOBAL_END_ADDRESS                                                          GLOBAL_S_END_ADDRESS


/* Register PRODUCTID*/
#define GLOBAL_PRODUCTID_OFFSET                                                     0x0
#define GLOBAL_PRODUCTID_SIZE                                                       32
#define GLOBAL_PRODUCTID_RESET                                                      0x0

/* Fields for register PRODUCTID */

/* Field ID definitions */
#define GLOBAL_PRODUCTID__ID_POS                                                    0
#define GLOBAL_PRODUCTID__ID_WIDTH                                                  32
#define GLOBAL_PRODUCTID__ID_MASK                                                   (0xffffffff << GLOBAL_PRODUCTID__ID_POS)
#define GLOBAL_PRODUCTID__ID_SET(x)                                                 (((x) & 0xffffffff ) << GLOBAL_PRODUCTID__ID_POS)
#define GLOBAL_PRODUCTID__ID_CLEAR                                                  (~GLOBAL_PRODUCTID__ID_MASK)
#define GLOBAL_PRODUCTID__ID_RESET                                                  0x0


/* Register PRODUCTID_EXT*/
#define GLOBAL_PRODUCTID_EXT_OFFSET                                                 0x4
#define GLOBAL_PRODUCTID_EXT_SIZE                                                   32
#define GLOBAL_PRODUCTID_EXT_RESET                                                  0x0

/* Fields for register PRODUCTID_EXT */

/* Field ID_EXT definitions */
#define GLOBAL_PRODUCTID_EXT__ID_EXT_POS                                            0
#define GLOBAL_PRODUCTID_EXT__ID_EXT_WIDTH                                          8
#define GLOBAL_PRODUCTID_EXT__ID_EXT_MASK                                           (0xff << GLOBAL_PRODUCTID_EXT__ID_EXT_POS)
#define GLOBAL_PRODUCTID_EXT__ID_EXT_SET(x)                                         (((x) & 0xff ) << GLOBAL_PRODUCTID_EXT__ID_EXT_POS)
#define GLOBAL_PRODUCTID_EXT__ID_EXT_CLEAR                                          (~GLOBAL_PRODUCTID_EXT__ID_EXT_MASK)
#define GLOBAL_PRODUCTID_EXT__ID_EXT_RESET                                          0x0


/* Register INT_ID*/
#define GLOBAL_INT_ID_OFFSET                                                        0x8
#define GLOBAL_INT_ID_SIZE                                                          32
#define GLOBAL_INT_ID_RESET                                                         0x0

/* Fields for register INT_ID */

/* Field VALUE definitions */
#define GLOBAL_INT_ID__VALUE_POS                                                    0
#define GLOBAL_INT_ID__VALUE_WIDTH                                                  8
#define GLOBAL_INT_ID__VALUE_MASK                                                   (0xff << GLOBAL_INT_ID__VALUE_POS)
#define GLOBAL_INT_ID__VALUE_SET(x)                                                 (((x) & 0xff ) << GLOBAL_INT_ID__VALUE_POS)
#define GLOBAL_INT_ID__VALUE_CLEAR                                                  (~GLOBAL_INT_ID__VALUE_MASK)
#define GLOBAL_INT_ID__VALUE_RESET                                                  0x0


/* Register BOOTSTRAP*/
#define GLOBAL_BOOTSTRAP_OFFSET                                                     0xC
#define GLOBAL_BOOTSTRAP_SIZE                                                       32
#define GLOBAL_BOOTSTRAP_RESET                                                      0x0

/* Fields for register BOOTSTRAP */

/* Field STRAP0 definitions */
#define GLOBAL_BOOTSTRAP__STRAP0_POS                                                0
#define GLOBAL_BOOTSTRAP__STRAP0_WIDTH                                              1
#define GLOBAL_BOOTSTRAP__STRAP0_MASK                                               (0x1 << GLOBAL_BOOTSTRAP__STRAP0_POS)
#define GLOBAL_BOOTSTRAP__STRAP0_SET(x)                                             (((x) & 0x1 ) << GLOBAL_BOOTSTRAP__STRAP0_POS)
#define GLOBAL_BOOTSTRAP__STRAP0_CLEAR                                              (~GLOBAL_BOOTSTRAP__STRAP0_MASK)
#define GLOBAL_BOOTSTRAP__STRAP0_RESET                                              0x0

/* Field STRAP1 definitions */
#define GLOBAL_BOOTSTRAP__STRAP1_POS                                                1
#define GLOBAL_BOOTSTRAP__STRAP1_WIDTH                                              1
#define GLOBAL_BOOTSTRAP__STRAP1_MASK                                               (0x1 << GLOBAL_BOOTSTRAP__STRAP1_POS)
#define GLOBAL_BOOTSTRAP__STRAP1_SET(x)                                             (((x) & 0x1 ) << GLOBAL_BOOTSTRAP__STRAP1_POS)
#define GLOBAL_BOOTSTRAP__STRAP1_CLEAR                                              (~GLOBAL_BOOTSTRAP__STRAP1_MASK)
#define GLOBAL_BOOTSTRAP__STRAP1_RESET                                              0x0

/* Field TEST definitions */
#define GLOBAL_BOOTSTRAP__TEST_POS                                                  2
#define GLOBAL_BOOTSTRAP__TEST_WIDTH                                                1
#define GLOBAL_BOOTSTRAP__TEST_MASK                                                 (0x1 << GLOBAL_BOOTSTRAP__TEST_POS)
#define GLOBAL_BOOTSTRAP__TEST_SET(x)                                               (((x) & 0x1 ) << GLOBAL_BOOTSTRAP__TEST_POS)
#define GLOBAL_BOOTSTRAP__TEST_CLEAR                                                (~GLOBAL_BOOTSTRAP__TEST_MASK)
#define GLOBAL_BOOTSTRAP__TEST_RESET                                                0x0

/* Field ENG_EN definitions */
#define GLOBAL_BOOTSTRAP__ENG_EN_POS                                                3
#define GLOBAL_BOOTSTRAP__ENG_EN_WIDTH                                              1
#define GLOBAL_BOOTSTRAP__ENG_EN_MASK                                               (0x1 << GLOBAL_BOOTSTRAP__ENG_EN_POS)
#define GLOBAL_BOOTSTRAP__ENG_EN_SET(x)                                             (((x) & 0x1 ) << GLOBAL_BOOTSTRAP__ENG_EN_POS)
#define GLOBAL_BOOTSTRAP__ENG_EN_CLEAR                                              (~GLOBAL_BOOTSTRAP__ENG_EN_MASK)
#define GLOBAL_BOOTSTRAP__ENG_EN_RESET                                              0x0

/* Field CLR_BOOT definitions */
#define GLOBAL_BOOTSTRAP__CLR_BOOT_POS                                              4
#define GLOBAL_BOOTSTRAP__CLR_BOOT_WIDTH                                            1
#define GLOBAL_BOOTSTRAP__CLR_BOOT_MASK                                             (0x1 << GLOBAL_BOOTSTRAP__CLR_BOOT_POS)
#define GLOBAL_BOOTSTRAP__CLR_BOOT_SET(x)                                           (((x) & 0x1 ) << GLOBAL_BOOTSTRAP__CLR_BOOT_POS)
#define GLOBAL_BOOTSTRAP__CLR_BOOT_CLEAR                                            (~GLOBAL_BOOTSTRAP__CLR_BOOT_MASK)
#define GLOBAL_BOOTSTRAP__CLR_BOOT_RESET                                            0x0


/* Register CHIPCNTL*/
#define GLOBAL_CHIPCNTL_OFFSET                                                      0x40
#define GLOBAL_CHIPCNTL_SIZE                                                        32
#define GLOBAL_CHIPCNTL_RESET                                                       0x0

/* Fields for register CHIPCNTL */

/* Field DBG_SEL definitions */
#define GLOBAL_CHIPCNTL__DBG_SEL_POS                                                0
#define GLOBAL_CHIPCNTL__DBG_SEL_WIDTH                                              5
#define GLOBAL_CHIPCNTL__DBG_SEL_MASK                                               (0x1f << GLOBAL_CHIPCNTL__DBG_SEL_POS)
#define GLOBAL_CHIPCNTL__DBG_SEL_SET(x)                                             (((x) & 0x1f ) << GLOBAL_CHIPCNTL__DBG_SEL_POS)
#define GLOBAL_CHIPCNTL__DBG_SEL_CLEAR                                              (~GLOBAL_CHIPCNTL__DBG_SEL_MASK)
#define GLOBAL_CHIPCNTL__DBG_SEL_RESET                                              0x0


/* Register CLKOUT0_CNTL*/
#define GLOBAL_CLKOUT0_CNTL_OFFSET                                                  0x44
#define GLOBAL_CLKOUT0_CNTL_SIZE                                                    32
#define GLOBAL_CLKOUT0_CNTL_RESET                                                   0x0

/* Fields for register CLKOUT0_CNTL */

/* Field CLK_SEL definitions */
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_POS                                            0
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_WIDTH                                          3
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_MASK                                           (0x7 << GLOBAL_CLKOUT0_CNTL__CLK_SEL_POS)
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_SET(x)                                         (((x) & 0x7 ) << GLOBAL_CLKOUT0_CNTL__CLK_SEL_POS)
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_CLEAR                                          (~GLOBAL_CLKOUT0_CNTL__CLK_SEL_MASK)
#define GLOBAL_CLKOUT0_CNTL__CLK_SEL_RESET                                          0x0

/* Field DIV_SEL definitions */
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_POS                                            3
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_WIDTH                                          8
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_MASK                                           (0xff << GLOBAL_CLKOUT0_CNTL__DIV_SEL_POS)
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_SET(x)                                         (((x) & 0xff ) << GLOBAL_CLKOUT0_CNTL__DIV_SEL_POS)
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_CLEAR                                          (~GLOBAL_CLKOUT0_CNTL__DIV_SEL_MASK)
#define GLOBAL_CLKOUT0_CNTL__DIV_SEL_RESET                                          0x0


/* Register CLKOUT1_CNTL*/
#define GLOBAL_CLKOUT1_CNTL_OFFSET                                                  0x48
#define GLOBAL_CLKOUT1_CNTL_SIZE                                                    32
#define GLOBAL_CLKOUT1_CNTL_RESET                                                   0x0

/* Fields for register CLKOUT1_CNTL */

/* Field CLK_SEL definitions */
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_POS                                            0
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_WIDTH                                          3
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_MASK                                           (0x7 << GLOBAL_CLKOUT1_CNTL__CLK_SEL_POS)
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_SET(x)                                         (((x) & 0x7 ) << GLOBAL_CLKOUT1_CNTL__CLK_SEL_POS)
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_CLEAR                                          (~GLOBAL_CLKOUT1_CNTL__CLK_SEL_MASK)
#define GLOBAL_CLKOUT1_CNTL__CLK_SEL_RESET                                          0x0

/* Field DIV_SEL definitions */
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_POS                                            3
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_WIDTH                                          8
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_MASK                                           (0xff << GLOBAL_CLKOUT1_CNTL__DIV_SEL_POS)
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_SET(x)                                         (((x) & 0xff ) << GLOBAL_CLKOUT1_CNTL__DIV_SEL_POS)
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_CLEAR                                          (~GLOBAL_CLKOUT1_CNTL__DIV_SEL_MASK)
#define GLOBAL_CLKOUT1_CNTL__DIV_SEL_RESET                                          0x0


/* Register SW_GENERIC0*/
#define GLOBAL_SW_GENERIC0_OFFSET                                                   0x80
#define GLOBAL_SW_GENERIC0_SIZE                                                     32
#define GLOBAL_SW_GENERIC0_RESET                                                    0x0

/* Fields for register SW_GENERIC0 */

/* Field SWREG0 definitions */
#define GLOBAL_SW_GENERIC0__SWREG0_POS                                              0
#define GLOBAL_SW_GENERIC0__SWREG0_WIDTH                                            32
#define GLOBAL_SW_GENERIC0__SWREG0_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC0__SWREG0_POS)
#define GLOBAL_SW_GENERIC0__SWREG0_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC0__SWREG0_POS)
#define GLOBAL_SW_GENERIC0__SWREG0_CLEAR                                            (~GLOBAL_SW_GENERIC0__SWREG0_MASK)
#define GLOBAL_SW_GENERIC0__SWREG0_RESET                                            0x0


/* Register SW_GENERIC1*/
#define GLOBAL_SW_GENERIC1_OFFSET                                                   0x84
#define GLOBAL_SW_GENERIC1_SIZE                                                     32
#define GLOBAL_SW_GENERIC1_RESET                                                    0x0

/* Fields for register SW_GENERIC1 */

/* Field SWREG1 definitions */
#define GLOBAL_SW_GENERIC1__SWREG1_POS                                              0
#define GLOBAL_SW_GENERIC1__SWREG1_WIDTH                                            32
#define GLOBAL_SW_GENERIC1__SWREG1_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC1__SWREG1_POS)
#define GLOBAL_SW_GENERIC1__SWREG1_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC1__SWREG1_POS)
#define GLOBAL_SW_GENERIC1__SWREG1_CLEAR                                            (~GLOBAL_SW_GENERIC1__SWREG1_MASK)
#define GLOBAL_SW_GENERIC1__SWREG1_RESET                                            0x0


/* Register SW_GENERIC2*/
#define GLOBAL_SW_GENERIC2_OFFSET                                                   0x88
#define GLOBAL_SW_GENERIC2_SIZE                                                     32
#define GLOBAL_SW_GENERIC2_RESET                                                    0x0

/* Fields for register SW_GENERIC2 */

/* Field SWREG2 definitions */
#define GLOBAL_SW_GENERIC2__SWREG2_POS                                              0
#define GLOBAL_SW_GENERIC2__SWREG2_WIDTH                                            32
#define GLOBAL_SW_GENERIC2__SWREG2_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC2__SWREG2_POS)
#define GLOBAL_SW_GENERIC2__SWREG2_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC2__SWREG2_POS)
#define GLOBAL_SW_GENERIC2__SWREG2_CLEAR                                            (~GLOBAL_SW_GENERIC2__SWREG2_MASK)
#define GLOBAL_SW_GENERIC2__SWREG2_RESET                                            0x0


/* Register SW_GENERIC3*/
#define GLOBAL_SW_GENERIC3_OFFSET                                                   0x8C
#define GLOBAL_SW_GENERIC3_SIZE                                                     32
#define GLOBAL_SW_GENERIC3_RESET                                                    0x0

/* Fields for register SW_GENERIC3 */

/* Field SWREG3 definitions */
#define GLOBAL_SW_GENERIC3__SWREG3_POS                                              0
#define GLOBAL_SW_GENERIC3__SWREG3_WIDTH                                            32
#define GLOBAL_SW_GENERIC3__SWREG3_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC3__SWREG3_POS)
#define GLOBAL_SW_GENERIC3__SWREG3_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC3__SWREG3_POS)
#define GLOBAL_SW_GENERIC3__SWREG3_CLEAR                                            (~GLOBAL_SW_GENERIC3__SWREG3_MASK)
#define GLOBAL_SW_GENERIC3__SWREG3_RESET                                            0x0


/* Register SW_GENERIC4*/
#define GLOBAL_SW_GENERIC4_OFFSET                                                   0x90
#define GLOBAL_SW_GENERIC4_SIZE                                                     32
#define GLOBAL_SW_GENERIC4_RESET                                                    0x0

/* Fields for register SW_GENERIC4 */

/* Field SWREG4 definitions */
#define GLOBAL_SW_GENERIC4__SWREG4_POS                                              0
#define GLOBAL_SW_GENERIC4__SWREG4_WIDTH                                            32
#define GLOBAL_SW_GENERIC4__SWREG4_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC4__SWREG4_POS)
#define GLOBAL_SW_GENERIC4__SWREG4_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC4__SWREG4_POS)
#define GLOBAL_SW_GENERIC4__SWREG4_CLEAR                                            (~GLOBAL_SW_GENERIC4__SWREG4_MASK)
#define GLOBAL_SW_GENERIC4__SWREG4_RESET                                            0x0


/* Register SW_GENERIC5*/
#define GLOBAL_SW_GENERIC5_OFFSET                                                   0x94
#define GLOBAL_SW_GENERIC5_SIZE                                                     32
#define GLOBAL_SW_GENERIC5_RESET                                                    0x0

/* Fields for register SW_GENERIC5 */

/* Field SWREG5 definitions */
#define GLOBAL_SW_GENERIC5__SWREG5_POS                                              0
#define GLOBAL_SW_GENERIC5__SWREG5_WIDTH                                            32
#define GLOBAL_SW_GENERIC5__SWREG5_MASK                                             (0xffffffff << GLOBAL_SW_GENERIC5__SWREG5_POS)
#define GLOBAL_SW_GENERIC5__SWREG5_SET(x)                                           (((x) & 0xffffffff ) << GLOBAL_SW_GENERIC5__SWREG5_POS)
#define GLOBAL_SW_GENERIC5__SWREG5_CLEAR                                            (~GLOBAL_SW_GENERIC5__SWREG5_MASK)
#define GLOBAL_SW_GENERIC5__SWREG5_RESET                                            0x0


/* Register SOC_RWTC_CTRL0*/
#define GLOBAL_SOC_RWTC_CTRL0_OFFSET                                                0x100
#define GLOBAL_SOC_RWTC_CTRL0_SIZE                                                  32
#define GLOBAL_SOC_RWTC_CTRL0_RESET                                                 0xae90b604

/* Fields for register SOC_RWTC_CTRL0 */

/* Field RF1P_HDE definitions */
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_POS                                         0
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_WIDTH                                       12
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_MASK                                        (0xfff << GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_POS)
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_SET(x)                                      (((x) & 0xfff ) << GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_POS)
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_CLEAR                                       (~GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_MASK)
#define GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_RESET                                       0x604

/* Field ROM definitions */
#define GLOBAL_SOC_RWTC_CTRL0__ROM_POS                                              12
#define GLOBAL_SOC_RWTC_CTRL0__ROM_WIDTH                                            6
#define GLOBAL_SOC_RWTC_CTRL0__ROM_MASK                                             (0x3f << GLOBAL_SOC_RWTC_CTRL0__ROM_POS)
#define GLOBAL_SOC_RWTC_CTRL0__ROM_SET(x)                                           (((x) & 0x3f ) << GLOBAL_SOC_RWTC_CTRL0__ROM_POS)
#define GLOBAL_SOC_RWTC_CTRL0__ROM_CLEAR                                            (~GLOBAL_SOC_RWTC_CTRL0__ROM_MASK)
#define GLOBAL_SOC_RWTC_CTRL0__ROM_RESET                                            0xB

/* Field SRDP_HDE definitions */
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_POS                                         18
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_WIDTH                                       14
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_MASK                                        (0x3fff << GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_POS)
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_SET(x)                                      (((x) & 0x3fff ) << GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_POS)
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_CLEAR                                       (~GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_MASK)
#define GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_RESET                                       0x2BA4


/* Register SOC_RWTC_CTRL1*/
#define GLOBAL_SOC_RWTC_CTRL1_OFFSET                                                0x104
#define GLOBAL_SOC_RWTC_CTRL1_SIZE                                                  32
#define GLOBAL_SOC_RWTC_CTRL1_RESET                                                 0x2bc743

/* Fields for register SOC_RWTC_CTRL1 */

/* Field SR1P_UHDE definitions */
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_POS                                        0
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_WIDTH                                      14
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_MASK                                       (0x3fff << GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_POS)
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_SET(x)                                     (((x) & 0x3fff ) << GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_POS)
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_CLEAR                                      (~GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_MASK)
#define GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_RESET                                      0x743

/* Field RF2P_HD2C definitions */
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_POS                                        14
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_WIDTH                                      11
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_MASK                                       (0x7ff << GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_POS)
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_SET(x)                                     (((x) & 0x7ff ) << GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_POS)
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_CLEAR                                      (~GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_MASK)
#define GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_RESET                                      0xAF


/* Register M55_DTAG_PWR_CTRL*/
#define GLOBAL_M55_DTAG_PWR_CTRL_OFFSET                                             0x108
#define GLOBAL_M55_DTAG_PWR_CTRL_SIZE                                               32
#define GLOBAL_M55_DTAG_PWR_CTRL_RESET                                              0x6

/* Fields for register M55_DTAG_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_M55_DTAG_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_DTAG_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_M55_DTAG_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_DTAG_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_M55_DTAG_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_DTAG_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_M55_DTAG_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_M55_DTAG_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_DTAG_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_M55_DTAG_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_DTAG_PWR_CTRL__RET2N_RESET                                       0x1


/* Register M55_ITAG_PWR_CTRL*/
#define GLOBAL_M55_ITAG_PWR_CTRL_OFFSET                                             0x10C
#define GLOBAL_M55_ITAG_PWR_CTRL_SIZE                                               32
#define GLOBAL_M55_ITAG_PWR_CTRL_RESET                                              0x6

/* Fields for register M55_ITAG_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_M55_ITAG_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_ITAG_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_M55_ITAG_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_ITAG_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_M55_ITAG_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_ITAG_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_M55_ITAG_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_M55_ITAG_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_ITAG_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_M55_ITAG_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_ITAG_PWR_CTRL__RET2N_RESET                                       0x1


/* Register M55_DDATA_PWR_CTRL*/
#define GLOBAL_M55_DDATA_PWR_CTRL_OFFSET                                            0x110
#define GLOBAL_M55_DDATA_PWR_CTRL_SIZE                                              32
#define GLOBAL_M55_DDATA_PWR_CTRL_RESET                                             0x6

/* Fields for register M55_DDATA_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_POS                                         0
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_WIDTH                                       1
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_MASK                                        (0x1 << GLOBAL_M55_DDATA_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_DDATA_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_CLEAR                                       (~GLOBAL_M55_DDATA_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_DDATA_PWR_CTRL__PGEN_RESET                                       0x0

/* Field RET1N definitions */
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_POS                                        1
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_WIDTH                                      1
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_MASK                                       (0x1 << GLOBAL_M55_DDATA_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_M55_DDATA_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_CLEAR                                      (~GLOBAL_M55_DDATA_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET1N_RESET                                      0x1

/* Field RET2N definitions */
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_POS                                        2
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_WIDTH                                      1
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_MASK                                       (0x1 << GLOBAL_M55_DDATA_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_M55_DDATA_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_CLEAR                                      (~GLOBAL_M55_DDATA_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_DDATA_PWR_CTRL__RET2N_RESET                                      0x1


/* Register M55_IDATA_PWR_CTRL*/
#define GLOBAL_M55_IDATA_PWR_CTRL_OFFSET                                            0x114
#define GLOBAL_M55_IDATA_PWR_CTRL_SIZE                                              32
#define GLOBAL_M55_IDATA_PWR_CTRL_RESET                                             0x6

/* Fields for register M55_IDATA_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_POS                                         0
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_WIDTH                                       1
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_MASK                                        (0x1 << GLOBAL_M55_IDATA_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_IDATA_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_CLEAR                                       (~GLOBAL_M55_IDATA_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_IDATA_PWR_CTRL__PGEN_RESET                                       0x0

/* Field RET1N definitions */
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_POS                                        1
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_WIDTH                                      1
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_MASK                                       (0x1 << GLOBAL_M55_IDATA_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_M55_IDATA_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_CLEAR                                      (~GLOBAL_M55_IDATA_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET1N_RESET                                      0x1

/* Field RET2N definitions */
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_POS                                        2
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_WIDTH                                      1
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_MASK                                       (0x1 << GLOBAL_M55_IDATA_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_M55_IDATA_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_CLEAR                                      (~GLOBAL_M55_IDATA_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_IDATA_PWR_CTRL__RET2N_RESET                                      0x1


/* Register M55_ITCM_PWR_CTRL*/
#define GLOBAL_M55_ITCM_PWR_CTRL_OFFSET                                             0x118
#define GLOBAL_M55_ITCM_PWR_CTRL_SIZE                                               32
#define GLOBAL_M55_ITCM_PWR_CTRL_RESET                                              0x6

/* Fields for register M55_ITCM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_M55_ITCM_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_ITCM_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_M55_ITCM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_ITCM_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_M55_ITCM_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_ITCM_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_M55_ITCM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_M55_ITCM_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_ITCM_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_M55_ITCM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_ITCM_PWR_CTRL__RET2N_RESET                                       0x1


/* Register M55_DTCM_PWR_CTRL*/
#define GLOBAL_M55_DTCM_PWR_CTRL_OFFSET                                             0x11C
#define GLOBAL_M55_DTCM_PWR_CTRL_SIZE                                               32
#define GLOBAL_M55_DTCM_PWR_CTRL_RESET                                              0x6

/* Fields for register M55_DTCM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_M55_DTCM_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_DTCM_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_M55_DTCM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_DTCM_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_M55_DTCM_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_DTCM_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_M55_DTCM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_M55_DTCM_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_M55_DTCM_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_M55_DTCM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_DTCM_PWR_CTRL__RET2N_RESET                                       0x1


/* Register M55_ETB_PWR_CTRL*/
#define GLOBAL_M55_ETB_PWR_CTRL_OFFSET                                              0x120
#define GLOBAL_M55_ETB_PWR_CTRL_SIZE                                                32
#define GLOBAL_M55_ETB_PWR_CTRL_RESET                                               0x6

/* Fields for register M55_ETB_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_M55_ETB_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_M55_ETB_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_M55_ETB_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_ETB_PWR_CTRL__PGEN_RESET                                         0x0

/* Field RET1N definitions */
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_POS                                          1
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_WIDTH                                        1
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_MASK                                         (0x1 << GLOBAL_M55_ETB_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_ETB_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_CLEAR                                        (~GLOBAL_M55_ETB_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_ETB_PWR_CTRL__RET1N_RESET                                        0x1

/* Field RET2N definitions */
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_POS                                          2
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_WIDTH                                        1
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_MASK                                         (0x1 << GLOBAL_M55_ETB_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_ETB_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_CLEAR                                        (~GLOBAL_M55_ETB_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_ETB_PWR_CTRL__RET2N_RESET                                        0x1


/* Register M55_VM0_PWR_CTRL*/
#define GLOBAL_M55_VM0_PWR_CTRL_OFFSET                                              0x124
#define GLOBAL_M55_VM0_PWR_CTRL_SIZE                                                32
#define GLOBAL_M55_VM0_PWR_CTRL_RESET                                               0x6

/* Fields for register M55_VM0_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_M55_VM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_M55_VM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_M55_VM0_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_VM0_PWR_CTRL__PGEN_RESET                                         0x0

/* Field RET1N definitions */
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_POS                                          1
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_WIDTH                                        1
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_MASK                                         (0x1 << GLOBAL_M55_VM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_VM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_CLEAR                                        (~GLOBAL_M55_VM0_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_VM0_PWR_CTRL__RET1N_RESET                                        0x1

/* Field RET2N definitions */
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_POS                                          2
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_WIDTH                                        1
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_MASK                                         (0x1 << GLOBAL_M55_VM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_VM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_CLEAR                                        (~GLOBAL_M55_VM0_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_VM0_PWR_CTRL__RET2N_RESET                                        0x1


/* Register M55_VM1_PWR_CTRL*/
#define GLOBAL_M55_VM1_PWR_CTRL_OFFSET                                              0x128
#define GLOBAL_M55_VM1_PWR_CTRL_SIZE                                                32
#define GLOBAL_M55_VM1_PWR_CTRL_RESET                                               0x6

/* Fields for register M55_VM1_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_M55_VM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_M55_VM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_M55_VM1_PWR_CTRL__PGEN_MASK)
#define GLOBAL_M55_VM1_PWR_CTRL__PGEN_RESET                                         0x0

/* Field RET1N definitions */
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_POS                                          1
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_WIDTH                                        1
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_MASK                                         (0x1 << GLOBAL_M55_VM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_VM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_CLEAR                                        (~GLOBAL_M55_VM1_PWR_CTRL__RET1N_MASK)
#define GLOBAL_M55_VM1_PWR_CTRL__RET1N_RESET                                        0x1

/* Field RET2N definitions */
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_POS                                          2
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_WIDTH                                        1
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_MASK                                         (0x1 << GLOBAL_M55_VM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_M55_VM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_CLEAR                                        (~GLOBAL_M55_VM1_PWR_CTRL__RET2N_MASK)
#define GLOBAL_M55_VM1_PWR_CTRL__RET2N_RESET                                        0x1


/* Register BCM_RAM0_PWR_CTRL*/
#define GLOBAL_BCM_RAM0_PWR_CTRL_OFFSET                                             0x12C
#define GLOBAL_BCM_RAM0_PWR_CTRL_SIZE                                               32
#define GLOBAL_BCM_RAM0_PWR_CTRL_RESET                                              0x6

/* Fields for register BCM_RAM0_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_MASK)
#define GLOBAL_BCM_RAM0_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_MASK)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_MASK)
#define GLOBAL_BCM_RAM0_PWR_CTRL__RET2N_RESET                                       0x1


/* Register BCM_RAM1_PWR_CTRL*/
#define GLOBAL_BCM_RAM1_PWR_CTRL_OFFSET                                             0x130
#define GLOBAL_BCM_RAM1_PWR_CTRL_SIZE                                               32
#define GLOBAL_BCM_RAM1_PWR_CTRL_RESET                                              0x6

/* Fields for register BCM_RAM1_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_MASK)
#define GLOBAL_BCM_RAM1_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_MASK)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_MASK)
#define GLOBAL_BCM_RAM1_PWR_CTRL__RET2N_RESET                                       0x1


/* Register BCM_ROM_PWR_CTRL*/
#define GLOBAL_BCM_ROM_PWR_CTRL_OFFSET                                              0x134
#define GLOBAL_BCM_ROM_PWR_CTRL_SIZE                                                32
#define GLOBAL_BCM_ROM_PWR_CTRL_RESET                                               0x0

/* Fields for register BCM_ROM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_BCM_ROM_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_BCM_ROM_PWR_CTRL__PGEN_POS)
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_BCM_ROM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_BCM_ROM_PWR_CTRL__PGEN_RESET                                         0x0


/* Register IMG_RAM0_PWR_CTRL*/
#define GLOBAL_IMG_RAM0_PWR_CTRL_OFFSET                                             0x138
#define GLOBAL_IMG_RAM0_PWR_CTRL_SIZE                                               32
#define GLOBAL_IMG_RAM0_PWR_CTRL_RESET                                              0x6

/* Fields for register IMG_RAM0_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_MASK)
#define GLOBAL_IMG_RAM0_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_MASK)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_MASK)
#define GLOBAL_IMG_RAM0_PWR_CTRL__RET2N_RESET                                       0x1


/* Register IMG_RAM1_PWR_CTRL*/
#define GLOBAL_IMG_RAM1_PWR_CTRL_OFFSET                                             0x13C
#define GLOBAL_IMG_RAM1_PWR_CTRL_SIZE                                               32
#define GLOBAL_IMG_RAM1_PWR_CTRL_RESET                                              0x6

/* Fields for register IMG_RAM1_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_MASK)
#define GLOBAL_IMG_RAM1_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_MASK)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_MASK)
#define GLOBAL_IMG_RAM1_PWR_CTRL__RET2N_RESET                                       0x1


/* Register IMG_RAM2_PWR_CTRL*/
#define GLOBAL_IMG_RAM2_PWR_CTRL_OFFSET                                             0x140
#define GLOBAL_IMG_RAM2_PWR_CTRL_SIZE                                               32
#define GLOBAL_IMG_RAM2_PWR_CTRL_RESET                                              0x6

/* Fields for register IMG_RAM2_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_MASK)
#define GLOBAL_IMG_RAM2_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_MASK)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_MASK)
#define GLOBAL_IMG_RAM2_PWR_CTRL__RET2N_RESET                                       0x1


/* Register IMG_RAM3_PWR_CTRL*/
#define GLOBAL_IMG_RAM3_PWR_CTRL_OFFSET                                             0x144
#define GLOBAL_IMG_RAM3_PWR_CTRL_SIZE                                               32
#define GLOBAL_IMG_RAM3_PWR_CTRL_RESET                                              0x6

/* Fields for register IMG_RAM3_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_MASK)
#define GLOBAL_IMG_RAM3_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_MASK)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_POS)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_MASK)
#define GLOBAL_IMG_RAM3_PWR_CTRL__RET2N_RESET                                       0x1


/* Register NPU_RAM_PWR_CTRL*/
#define GLOBAL_NPU_RAM_PWR_CTRL_OFFSET                                              0x148
#define GLOBAL_NPU_RAM_PWR_CTRL_SIZE                                                32
#define GLOBAL_NPU_RAM_PWR_CTRL_RESET                                               0x6

/* Fields for register NPU_RAM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_NPU_RAM_PWR_CTRL__PGEN_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_NPU_RAM_PWR_CTRL__PGEN_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_NPU_RAM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_NPU_RAM_PWR_CTRL__PGEN_RESET                                         0x0

/* Field RET1N definitions */
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_POS                                          1
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_WIDTH                                        1
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_MASK                                         (0x1 << GLOBAL_NPU_RAM_PWR_CTRL__RET1N_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_NPU_RAM_PWR_CTRL__RET1N_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_CLEAR                                        (~GLOBAL_NPU_RAM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET1N_RESET                                        0x1

/* Field RET2N definitions */
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_POS                                          2
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_WIDTH                                        1
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_MASK                                         (0x1 << GLOBAL_NPU_RAM_PWR_CTRL__RET2N_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_NPU_RAM_PWR_CTRL__RET2N_POS)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_CLEAR                                        (~GLOBAL_NPU_RAM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_NPU_RAM_PWR_CTRL__RET2N_RESET                                        0x1


/* Register I3CS_MEM_PWR_CTRL*/
#define GLOBAL_I3CS_MEM_PWR_CTRL_OFFSET                                             0x14C
#define GLOBAL_I3CS_MEM_PWR_CTRL_SIZE                                               32
#define GLOBAL_I3CS_MEM_PWR_CTRL_RESET                                              0x6

/* Fields for register I3CS_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_I3CS_MEM_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_I3CS_MEM_PWR_CTRL__RET2N_RESET                                       0x1


/* Register I3CM_MEM_PWR_CTRL*/
#define GLOBAL_I3CM_MEM_PWR_CTRL_OFFSET                                             0x150
#define GLOBAL_I3CM_MEM_PWR_CTRL_SIZE                                               32
#define GLOBAL_I3CM_MEM_PWR_CTRL_RESET                                              0x6

/* Fields for register I3CM_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_I3CM_MEM_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_I3CM_MEM_PWR_CTRL__RET2N_RESET                                       0x1


/* Register XSPI_MEM_PWR_CTRL*/
#define GLOBAL_XSPI_MEM_PWR_CTRL_OFFSET                                             0x154
#define GLOBAL_XSPI_MEM_PWR_CTRL_SIZE                                               32
#define GLOBAL_XSPI_MEM_PWR_CTRL_RESET                                              0x6

/* Fields for register XSPI_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_POS                                          0
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_WIDTH                                        1
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_MASK                                         (0x1 << GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_CLEAR                                        (~GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_XSPI_MEM_PWR_CTRL__PGEN_RESET                                        0x0

/* Field RET1N definitions */
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_POS                                         1
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_WIDTH                                       1
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_MASK                                        (0x1 << GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_CLEAR                                       (~GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET1N_RESET                                       0x1

/* Field RET2N definitions */
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_POS                                         2
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_WIDTH                                       1
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_MASK                                        (0x1 << GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_SET(x)                                      (((x) & 0x1 ) << GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_CLEAR                                       (~GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_XSPI_MEM_PWR_CTRL__RET2N_RESET                                       0x1


/* Register SDIO0_MEM_PWR_CTRL*/
#define GLOBAL_SDIO0_MEM_PWR_CTRL_OFFSET                                            0x158
#define GLOBAL_SDIO0_MEM_PWR_CTRL_SIZE                                              32
#define GLOBAL_SDIO0_MEM_PWR_CTRL_RESET                                             0x6

/* Fields for register SDIO0_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_POS                                         0
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_WIDTH                                       1
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_MASK                                        (0x1 << GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_CLEAR                                       (~GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__PGEN_RESET                                       0x0

/* Field RET1N definitions */
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_POS                                        1
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_WIDTH                                      1
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_MASK                                       (0x1 << GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_CLEAR                                      (~GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET1N_RESET                                      0x1

/* Field RET2N definitions */
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_POS                                        2
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_WIDTH                                      1
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_MASK                                       (0x1 << GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_CLEAR                                      (~GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_SDIO0_MEM_PWR_CTRL__RET2N_RESET                                      0x1


/* Register SDIO1_MEM_PWR_CTRL*/
#define GLOBAL_SDIO1_MEM_PWR_CTRL_OFFSET                                            0x15C
#define GLOBAL_SDIO1_MEM_PWR_CTRL_SIZE                                              32
#define GLOBAL_SDIO1_MEM_PWR_CTRL_RESET                                             0x6

/* Fields for register SDIO1_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_POS                                         0
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_WIDTH                                       1
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_MASK                                        (0x1 << GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_CLEAR                                       (~GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__PGEN_RESET                                       0x0

/* Field RET1N definitions */
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_POS                                        1
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_WIDTH                                      1
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_MASK                                       (0x1 << GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_CLEAR                                      (~GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET1N_RESET                                      0x1

/* Field RET2N definitions */
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_POS                                        2
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_WIDTH                                      1
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_MASK                                       (0x1 << GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_CLEAR                                      (~GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_SDIO1_MEM_PWR_CTRL__RET2N_RESET                                      0x1


/* Register USB_MEM_PWR_CTRL*/
#define GLOBAL_USB_MEM_PWR_CTRL_OFFSET                                              0x160
#define GLOBAL_USB_MEM_PWR_CTRL_SIZE                                                32
#define GLOBAL_USB_MEM_PWR_CTRL_RESET                                               0x6

/* Fields for register USB_MEM_PWR_CTRL */

/* Field PGEN definitions */
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_POS                                           0
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_WIDTH                                         1
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_MASK                                          (0x1 << GLOBAL_USB_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_USB_MEM_PWR_CTRL__PGEN_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_CLEAR                                         (~GLOBAL_USB_MEM_PWR_CTRL__PGEN_MASK)
#define GLOBAL_USB_MEM_PWR_CTRL__PGEN_RESET                                         0x0

/* Field RET1N definitions */
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_POS                                          1
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_WIDTH                                        1
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_MASK                                         (0x1 << GLOBAL_USB_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_USB_MEM_PWR_CTRL__RET1N_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_CLEAR                                        (~GLOBAL_USB_MEM_PWR_CTRL__RET1N_MASK)
#define GLOBAL_USB_MEM_PWR_CTRL__RET1N_RESET                                        0x1

/* Field RET2N definitions */
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_POS                                          2
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_WIDTH                                        1
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_MASK                                         (0x1 << GLOBAL_USB_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_SET(x)                                       (((x) & 0x1 ) << GLOBAL_USB_MEM_PWR_CTRL__RET2N_POS)
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_CLEAR                                        (~GLOBAL_USB_MEM_PWR_CTRL__RET2N_MASK)
#define GLOBAL_USB_MEM_PWR_CTRL__RET2N_RESET                                        0x1


/* Register FPGAR*/
#define GLOBAL_FPGAR_OFFSET                                                         0x198
#define GLOBAL_FPGAR_SIZE                                                           32
#define GLOBAL_FPGAR_RESET                                                          0xb3a9fa72

/* Fields for register FPGAR */

/* Field FPGAR definitions */
#define GLOBAL_FPGAR__FPGAR_POS                                                     0
#define GLOBAL_FPGAR__FPGAR_WIDTH                                                   32
#define GLOBAL_FPGAR__FPGAR_MASK                                                    (0xffffffff << GLOBAL_FPGAR__FPGAR_POS)
#define GLOBAL_FPGAR__FPGAR_SET(x)                                                  (((x) & 0xffffffff ) << GLOBAL_FPGAR__FPGAR_POS)
#define GLOBAL_FPGAR__FPGAR_CLEAR                                                   (~GLOBAL_FPGAR__FPGAR_MASK)
#define GLOBAL_FPGAR__FPGAR_RESET                                                   0xB3A9FA72


/* Register FPGARW*/
#define GLOBAL_FPGARW_OFFSET                                                        0x19C
#define GLOBAL_FPGARW_SIZE                                                          32
#define GLOBAL_FPGARW_RESET                                                         0x0

/* Fields for register FPGARW */

/* Field FPGARW definitions */
#define GLOBAL_FPGARW__FPGARW_POS                                                   0
#define GLOBAL_FPGARW__FPGARW_WIDTH                                                 32
#define GLOBAL_FPGARW__FPGARW_MASK                                                  (0xffffffff << GLOBAL_FPGARW__FPGARW_POS)
#define GLOBAL_FPGARW__FPGARW_SET(x)                                                (((x) & 0xffffffff ) << GLOBAL_FPGARW__FPGARW_POS)
#define GLOBAL_FPGARW__FPGARW_CLEAR                                                 (~GLOBAL_FPGARW__FPGARW_MASK)
#define GLOBAL_FPGARW__FPGARW_RESET                                                 0x0


/* Register RESET_TRIGGER*/
#define GLOBAL_RESET_TRIGGER_OFFSET                                                 0x600
#define GLOBAL_RESET_TRIGGER_SIZE                                                   32
#define GLOBAL_RESET_TRIGGER_RESET                                                  0x0

/* Fields for register RESET_TRIGGER */

/* Field CHIPRESET definitions */
#define GLOBAL_RESET_TRIGGER__CHIPRESET_POS                                         0
#define GLOBAL_RESET_TRIGGER__CHIPRESET_WIDTH                                       1
#define GLOBAL_RESET_TRIGGER__CHIPRESET_MASK                                        (0x1 << GLOBAL_RESET_TRIGGER__CHIPRESET_POS)
#define GLOBAL_RESET_TRIGGER__CHIPRESET_SET(x)                                      (((x) & 0x1 ) << GLOBAL_RESET_TRIGGER__CHIPRESET_POS)
#define GLOBAL_RESET_TRIGGER__CHIPRESET_CLEAR                                       (~GLOBAL_RESET_TRIGGER__CHIPRESET_MASK)
#define GLOBAL_RESET_TRIGGER__CHIPRESET_RESET                                       0x0


/* Register RESET_STATUS*/
#define GLOBAL_RESET_STATUS_OFFSET                                                  0x604
#define GLOBAL_RESET_STATUS_SIZE                                                    32
#define GLOBAL_RESET_STATUS_RESET                                                   0x0

/* Fields for register RESET_STATUS */

/* Field CHIPRESETSTATUS definitions */
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_POS                                    0
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_WIDTH                                  1
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_MASK                                   (0x1 << GLOBAL_RESET_STATUS__CHIPRESETSTATUS_POS)
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_SET(x)                                 (((x) & 0x1 ) << GLOBAL_RESET_STATUS__CHIPRESETSTATUS_POS)
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_CLEAR                                  (~GLOBAL_RESET_STATUS__CHIPRESETSTATUS_MASK)
#define GLOBAL_RESET_STATUS__CHIPRESETSTATUS_RESET                                  0x0


/* Register IMGPROC_RST*/
#define GLOBAL_IMGPROC_RST_OFFSET                                                   0x620
#define GLOBAL_IMGPROC_RST_SIZE                                                     32
#define GLOBAL_IMGPROC_RST_RESET                                                    0x0

/* Fields for register IMGPROC_RST */

/* Field SYNC_RST definitions */
#define GLOBAL_IMGPROC_RST__SYNC_RST_POS                                            0
#define GLOBAL_IMGPROC_RST__SYNC_RST_WIDTH                                          1
#define GLOBAL_IMGPROC_RST__SYNC_RST_MASK                                           (0x1 << GLOBAL_IMGPROC_RST__SYNC_RST_POS)
#define GLOBAL_IMGPROC_RST__SYNC_RST_SET(x)                                         (((x) & 0x1 ) << GLOBAL_IMGPROC_RST__SYNC_RST_POS)
#define GLOBAL_IMGPROC_RST__SYNC_RST_CLEAR                                          (~GLOBAL_IMGPROC_RST__SYNC_RST_MASK)
#define GLOBAL_IMGPROC_RST__SYNC_RST_RESET                                          0x0


/* Register IMGPROC_RST_STS*/
#define GLOBAL_IMGPROC_RST_STS_OFFSET                                               0x624
#define GLOBAL_IMGPROC_RST_STS_SIZE                                                 32
#define GLOBAL_IMGPROC_RST_STS_RESET                                                0x0

/* Fields for register IMGPROC_RST_STS */

/* Field SYNC_RST definitions */
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_POS                                        0
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_WIDTH                                      1
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_MASK                                       (0x1 << GLOBAL_IMGPROC_RST_STS__SYNC_RST_POS)
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_SET(x)                                     (((x) & 0x1 ) << GLOBAL_IMGPROC_RST_STS__SYNC_RST_POS)
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_CLEAR                                      (~GLOBAL_IMGPROC_RST_STS__SYNC_RST_MASK)
#define GLOBAL_IMGPROC_RST_STS__SYNC_RST_RESET                                      0x0


/* Register NPU_RST*/
#define GLOBAL_NPU_RST_OFFSET                                                       0x630
#define GLOBAL_NPU_RST_SIZE                                                         32
#define GLOBAL_NPU_RST_RESET                                                        0x0

/* Fields for register NPU_RST */

/* Field SYNC_RST definitions */
#define GLOBAL_NPU_RST__SYNC_RST_POS                                                0
#define GLOBAL_NPU_RST__SYNC_RST_WIDTH                                              1
#define GLOBAL_NPU_RST__SYNC_RST_MASK                                               (0x1 << GLOBAL_NPU_RST__SYNC_RST_POS)
#define GLOBAL_NPU_RST__SYNC_RST_SET(x)                                             (((x) & 0x1 ) << GLOBAL_NPU_RST__SYNC_RST_POS)
#define GLOBAL_NPU_RST__SYNC_RST_CLEAR                                              (~GLOBAL_NPU_RST__SYNC_RST_MASK)
#define GLOBAL_NPU_RST__SYNC_RST_RESET                                              0x0


/* Register NPU_RST_STS*/
#define GLOBAL_NPU_RST_STS_OFFSET                                                   0x634
#define GLOBAL_NPU_RST_STS_SIZE                                                     32
#define GLOBAL_NPU_RST_STS_RESET                                                    0x0

/* Fields for register NPU_RST_STS */

/* Field SYNC_RST definitions */
#define GLOBAL_NPU_RST_STS__SYNC_RST_POS                                            0
#define GLOBAL_NPU_RST_STS__SYNC_RST_WIDTH                                          1
#define GLOBAL_NPU_RST_STS__SYNC_RST_MASK                                           (0x1 << GLOBAL_NPU_RST_STS__SYNC_RST_POS)
#define GLOBAL_NPU_RST_STS__SYNC_RST_SET(x)                                         (((x) & 0x1 ) << GLOBAL_NPU_RST_STS__SYNC_RST_POS)
#define GLOBAL_NPU_RST_STS__SYNC_RST_CLEAR                                          (~GLOBAL_NPU_RST_STS__SYNC_RST_MASK)
#define GLOBAL_NPU_RST_STS__SYNC_RST_RESET                                          0x0


/* Register DMA0_RST*/
#define GLOBAL_DMA0_RST_OFFSET                                                      0x640
#define GLOBAL_DMA0_RST_SIZE                                                        32
#define GLOBAL_DMA0_RST_RESET                                                       0x0

/* Fields for register DMA0_RST */

/* Field SYNC_RST definitions */
#define GLOBAL_DMA0_RST__SYNC_RST_POS                                               0
#define GLOBAL_DMA0_RST__SYNC_RST_WIDTH                                             1
#define GLOBAL_DMA0_RST__SYNC_RST_MASK                                              (0x1 << GLOBAL_DMA0_RST__SYNC_RST_POS)
#define GLOBAL_DMA0_RST__SYNC_RST_SET(x)                                            (((x) & 0x1 ) << GLOBAL_DMA0_RST__SYNC_RST_POS)
#define GLOBAL_DMA0_RST__SYNC_RST_CLEAR                                             (~GLOBAL_DMA0_RST__SYNC_RST_MASK)
#define GLOBAL_DMA0_RST__SYNC_RST_RESET                                             0x0


/* Register DMA0_RST_STS*/
#define GLOBAL_DMA0_RST_STS_OFFSET                                                  0x644
#define GLOBAL_DMA0_RST_STS_SIZE                                                    32
#define GLOBAL_DMA0_RST_STS_RESET                                                   0x0

/* Fields for register DMA0_RST_STS */

/* Field SYNC_RST definitions */
#define GLOBAL_DMA0_RST_STS__SYNC_RST_POS                                           0
#define GLOBAL_DMA0_RST_STS__SYNC_RST_WIDTH                                         1
#define GLOBAL_DMA0_RST_STS__SYNC_RST_MASK                                          (0x1 << GLOBAL_DMA0_RST_STS__SYNC_RST_POS)
#define GLOBAL_DMA0_RST_STS__SYNC_RST_SET(x)                                        (((x) & 0x1 ) << GLOBAL_DMA0_RST_STS__SYNC_RST_POS)
#define GLOBAL_DMA0_RST_STS__SYNC_RST_CLEAR                                         (~GLOBAL_DMA0_RST_STS__SYNC_RST_MASK)
#define GLOBAL_DMA0_RST_STS__SYNC_RST_RESET                                         0x0


/* Register DMA1_RST*/
#define GLOBAL_DMA1_RST_OFFSET                                                      0x648
#define GLOBAL_DMA1_RST_SIZE                                                        32
#define GLOBAL_DMA1_RST_RESET                                                       0x0

/* Fields for register DMA1_RST */

/* Field SYNC_RST definitions */
#define GLOBAL_DMA1_RST__SYNC_RST_POS                                               0
#define GLOBAL_DMA1_RST__SYNC_RST_WIDTH                                             1
#define GLOBAL_DMA1_RST__SYNC_RST_MASK                                              (0x1 << GLOBAL_DMA1_RST__SYNC_RST_POS)
#define GLOBAL_DMA1_RST__SYNC_RST_SET(x)                                            (((x) & 0x1 ) << GLOBAL_DMA1_RST__SYNC_RST_POS)
#define GLOBAL_DMA1_RST__SYNC_RST_CLEAR                                             (~GLOBAL_DMA1_RST__SYNC_RST_MASK)
#define GLOBAL_DMA1_RST__SYNC_RST_RESET                                             0x0


/* Register DMA1_RST_STS*/
#define GLOBAL_DMA1_RST_STS_OFFSET                                                  0x64C
#define GLOBAL_DMA1_RST_STS_SIZE                                                    32
#define GLOBAL_DMA1_RST_STS_RESET                                                   0x0

/* Fields for register DMA1_RST_STS */

/* Field SYNC_RST definitions */
#define GLOBAL_DMA1_RST_STS__SYNC_RST_POS                                           0
#define GLOBAL_DMA1_RST_STS__SYNC_RST_WIDTH                                         1
#define GLOBAL_DMA1_RST_STS__SYNC_RST_MASK                                          (0x1 << GLOBAL_DMA1_RST_STS__SYNC_RST_POS)
#define GLOBAL_DMA1_RST_STS__SYNC_RST_SET(x)                                        (((x) & 0x1 ) << GLOBAL_DMA1_RST_STS__SYNC_RST_POS)
#define GLOBAL_DMA1_RST_STS__SYNC_RST_CLEAR                                         (~GLOBAL_DMA1_RST_STS__SYNC_RST_MASK)
#define GLOBAL_DMA1_RST_STS__SYNC_RST_RESET                                         0x0


/* Register AXI_RST*/
#define GLOBAL_AXI_RST_OFFSET                                                       0x650
#define GLOBAL_AXI_RST_SIZE                                                         32
#define GLOBAL_AXI_RST_RESET                                                        0x0

/* Fields for register AXI_RST */

/* Field SYNC_RST definitions */
#define GLOBAL_AXI_RST__SYNC_RST_POS                                                0
#define GLOBAL_AXI_RST__SYNC_RST_WIDTH                                              1
#define GLOBAL_AXI_RST__SYNC_RST_MASK                                               (0x1 << GLOBAL_AXI_RST__SYNC_RST_POS)
#define GLOBAL_AXI_RST__SYNC_RST_SET(x)                                             (((x) & 0x1 ) << GLOBAL_AXI_RST__SYNC_RST_POS)
#define GLOBAL_AXI_RST__SYNC_RST_CLEAR                                              (~GLOBAL_AXI_RST__SYNC_RST_MASK)
#define GLOBAL_AXI_RST__SYNC_RST_RESET                                              0x0


/* Register AXI_RST_STS*/
#define GLOBAL_AXI_RST_STS_OFFSET                                                   0x654
#define GLOBAL_AXI_RST_STS_SIZE                                                     32
#define GLOBAL_AXI_RST_STS_RESET                                                    0x0

/* Fields for register AXI_RST_STS */

/* Field SYNC_RST definitions */
#define GLOBAL_AXI_RST_STS__SYNC_RST_POS                                            0
#define GLOBAL_AXI_RST_STS__SYNC_RST_WIDTH                                          1
#define GLOBAL_AXI_RST_STS__SYNC_RST_MASK                                           (0x1 << GLOBAL_AXI_RST_STS__SYNC_RST_POS)
#define GLOBAL_AXI_RST_STS__SYNC_RST_SET(x)                                         (((x) & 0x1 ) << GLOBAL_AXI_RST_STS__SYNC_RST_POS)
#define GLOBAL_AXI_RST_STS__SYNC_RST_CLEAR                                          (~GLOBAL_AXI_RST_STS__SYNC_RST_MASK)
#define GLOBAL_AXI_RST_STS__SYNC_RST_RESET                                          0x0


/* Register TOP_STICKY_RST*/
#define GLOBAL_TOP_STICKY_RST_OFFSET                                                0x658
#define GLOBAL_TOP_STICKY_RST_SIZE                                                  32
#define GLOBAL_TOP_STICKY_RST_RESET                                                 0x18

/* Fields for register TOP_STICKY_RST */

/* Field NPU_CORE_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_POS                                    0
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_WIDTH                                  1
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_MASK                                   (0x1 << GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_CLEAR                                  (~GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__NPU_CORE_RSTN_RESET                                  0x0

/* Field IMGPROC_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_POS                                     1
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_WIDTH                                   1
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_MASK                                    (0x1 << GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_CLEAR                                   (~GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__IMGPROC_RSTN_RESET                                   0x0

/* Field DMA0_CORE_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_POS                                   2
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_WIDTH                                 1
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_MASK                                  (0x1 << GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_SET(x)                                (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_CLEAR                                 (~GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__DMA0_CORE_RSTN_RESET                                 0x0

/* Field OTP_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_POS                                         3
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_WIDTH                                       1
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_MASK                                        (0x1 << GLOBAL_TOP_STICKY_RST__OTP_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__OTP_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_CLEAR                                       (~GLOBAL_TOP_STICKY_RST__OTP_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__OTP_RSTN_RESET                                       0x1

/* Field OTP_APB_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_POS                                     4
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_WIDTH                                   1
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_MASK                                    (0x1 << GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_CLEAR                                   (~GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__OTP_APB_RSTN_RESET                                   0x1

/* Field DMA1_CORE_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_POS                                   5
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_WIDTH                                 1
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_MASK                                  (0x1 << GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_SET(x)                                (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_CLEAR                                 (~GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__DMA1_CORE_RSTN_RESET                                 0x0

/* Field CALIB_RSTN definitions */
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_POS                                       6
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_WIDTH                                     1
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_MASK                                      (0x1 << GLOBAL_TOP_STICKY_RST__CALIB_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_SET(x)                                    (((x) & 0x1 ) << GLOBAL_TOP_STICKY_RST__CALIB_RSTN_POS)
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_CLEAR                                     (~GLOBAL_TOP_STICKY_RST__CALIB_RSTN_MASK)
#define GLOBAL_TOP_STICKY_RST__CALIB_RSTN_RESET                                     0x0


/* Register PERIF_RST*/
#define GLOBAL_PERIF_RST_OFFSET                                                     0x680
#define GLOBAL_PERIF_RST_SIZE                                                       32
#define GLOBAL_PERIF_RST_RESET                                                      0x0

/* Fields for register PERIF_RST */

/* Field PERIF_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_POS                                        0
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_WIDTH                                      1
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_MASK                                       (0x1 << GLOBAL_PERIF_RST__PERIF_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_SET(x)                                     (((x) & 0x1 ) << GLOBAL_PERIF_RST__PERIF_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_CLEAR                                      (~GLOBAL_PERIF_RST__PERIF_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__PERIF_SYNC_RST_RESET                                      0x0

/* Field AHBAPB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_POS                                       1
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_WIDTH                                     1
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_MASK                                      (0x1 << GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_CLEAR                                     (~GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__AHBAPB_SYNC_RST_RESET                                     0x0

/* Field SD0_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_POS                                          2
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_WIDTH                                        1
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_MASK                                         (0x1 << GLOBAL_PERIF_RST__SD0_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PERIF_RST__SD0_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_CLEAR                                        (~GLOBAL_PERIF_RST__SD0_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__SD0_SYNC_RST_RESET                                        0x0

/* Field SD1_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_POS                                          3
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_WIDTH                                        1
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_MASK                                         (0x1 << GLOBAL_PERIF_RST__SD1_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PERIF_RST__SD1_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_CLEAR                                        (~GLOBAL_PERIF_RST__SD1_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__SD1_SYNC_RST_RESET                                        0x0

/* Field USB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__USB_SYNC_RST_POS                                          4
#define GLOBAL_PERIF_RST__USB_SYNC_RST_WIDTH                                        1
#define GLOBAL_PERIF_RST__USB_SYNC_RST_MASK                                         (0x1 << GLOBAL_PERIF_RST__USB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__USB_SYNC_RST_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PERIF_RST__USB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__USB_SYNC_RST_CLEAR                                        (~GLOBAL_PERIF_RST__USB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__USB_SYNC_RST_RESET                                        0x0

/* Field XSPI_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_POS                                         5
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_WIDTH                                       1
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_MASK                                        (0x1 << GLOBAL_PERIF_RST__XSPI_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_SET(x)                                      (((x) & 0x1 ) << GLOBAL_PERIF_RST__XSPI_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_CLEAR                                       (~GLOBAL_PERIF_RST__XSPI_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__XSPI_SYNC_RST_RESET                                       0x0

/* Field PB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST__PB_SYNC_RST_POS                                           6
#define GLOBAL_PERIF_RST__PB_SYNC_RST_WIDTH                                         1
#define GLOBAL_PERIF_RST__PB_SYNC_RST_MASK                                          (0x1 << GLOBAL_PERIF_RST__PB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__PB_SYNC_RST_SET(x)                                        (((x) & 0x1 ) << GLOBAL_PERIF_RST__PB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST__PB_SYNC_RST_CLEAR                                         (~GLOBAL_PERIF_RST__PB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST__PB_SYNC_RST_RESET                                         0x0


/* Register PERIF_RST_STS*/
#define GLOBAL_PERIF_RST_STS_OFFSET                                                 0x684
#define GLOBAL_PERIF_RST_STS_SIZE                                                   32
#define GLOBAL_PERIF_RST_STS_RESET                                                  0x0

/* Fields for register PERIF_RST_STS */

/* Field PERIF_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_POS                                    0
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_WIDTH                                  1
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_MASK                                   (0x1 << GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_SET(x)                                 (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_CLEAR                                  (~GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__PERIF_SYNC_RST_RESET                                  0x0

/* Field AHBAPB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_POS                                   1
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_WIDTH                                 1
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_MASK                                  (0x1 << GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_SET(x)                                (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_CLEAR                                 (~GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__AHBAPB_SYNC_RST_RESET                                 0x0

/* Field SD0_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS                                      2
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_WIDTH                                    1
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_MASK                                     (0x1 << GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_SET(x)                                   (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_CLEAR                                    (~GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_RESET                                    0x0

/* Field SD1_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS                                      3
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_WIDTH                                    1
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_MASK                                     (0x1 << GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_SET(x)                                   (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_CLEAR                                    (~GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_RESET                                    0x0

/* Field USB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_POS                                      4
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_WIDTH                                    1
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_MASK                                     (0x1 << GLOBAL_PERIF_RST_STS__USB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_SET(x)                                   (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__USB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_CLEAR                                    (~GLOBAL_PERIF_RST_STS__USB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__USB_SYNC_RST_RESET                                    0x0

/* Field XSPI_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_POS                                     5
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_WIDTH                                   1
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_MASK                                    (0x1 << GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_SET(x)                                  (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_CLEAR                                   (~GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_RESET                                   0x0

/* Field PB_SYNC_RST definitions */
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_POS                                       6
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_WIDTH                                     1
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_MASK                                      (0x1 << GLOBAL_PERIF_RST_STS__PB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_RST_STS__PB_SYNC_RST_POS)
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_CLEAR                                     (~GLOBAL_PERIF_RST_STS__PB_SYNC_RST_MASK)
#define GLOBAL_PERIF_RST_STS__PB_SYNC_RST_RESET                                     0x0


/* Register PERIF_STICKY_RST*/
#define GLOBAL_PERIF_STICKY_RST_OFFSET                                              0x688
#define GLOBAL_PERIF_STICKY_RST_SIZE                                                32
#define GLOBAL_PERIF_STICKY_RST_RESET                                               0x0

/* Fields for register PERIF_STICKY_RST */

/* Field USB_PHY_RSTN definitions */
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_POS                                   0
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_WIDTH                                 1
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_MASK                                  (0x1 << GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_SET(x)                                (((x) & 0x1 ) << GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_CLEAR                                 (~GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_MASK)
#define GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_RESET                                 0x0

/* Field USB_CORE_RSTN definitions */
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_POS                                  1
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_WIDTH                                1
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_MASK                                 (0x1 << GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_SET(x)                               (((x) & 0x1 ) << GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_CLEAR                                (~GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_MASK)
#define GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_RESET                                0x0

/* Field USB_MAHB_RSTN definitions */
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_POS                                  2
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_WIDTH                                1
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_MASK                                 (0x1 << GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_SET(x)                               (((x) & 0x1 ) << GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_POS)
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_CLEAR                                (~GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_MASK)
#define GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_RESET                                0x0


/* Register APB_PERIF_RST*/
#define GLOBAL_APB_PERIF_RST_OFFSET                                                 0x68C
#define GLOBAL_APB_PERIF_RST_SIZE                                                   32
#define GLOBAL_APB_PERIF_RST_RESET                                                  0x0

/* Fields for register APB_PERIF_RST */

/* Field UART0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS                                    0
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_WIDTH                                  1
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_MASK                                   (0x1 << GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_SET(x)                                 (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_CLEAR                                  (~GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_RESET                                  0x0

/* Field UART1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS                                    1
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_WIDTH                                  1
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_MASK                                   (0x1 << GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_SET(x)                                 (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_CLEAR                                  (~GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_RESET                                  0x0

/* Field I2C0_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS                                2
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_WIDTH                              1
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_MASK                               (0x1 << GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_SET(x)                             (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_CLEAR                              (~GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_RESET                              0x0

/* Field I2C1_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS                                3
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_WIDTH                              1
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_MASK                               (0x1 << GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_SET(x)                             (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_CLEAR                              (~GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_RESET                              0x0

/* Field I2C_SLV_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS                                  4
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_RESET                                0x0

/* Field I3C0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_POS                                     5
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_WIDTH                                   1
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_MASK                                    (0x1 << GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_SET(x)                                  (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_CLEAR                                   (~GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I3C0_SYNC_RST_RESET                                   0x0

/* Field I3C1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_POS                                     6
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_WIDTH                                   1
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_MASK                                    (0x1 << GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_SET(x)                                  (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_CLEAR                                   (~GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I3C1_SYNC_RST_RESET                                   0x0

/* Field SPI_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_POS                                 7
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_WIDTH                               1
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_MASK                                (0x1 << GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_SET(x)                              (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_CLEAR                               (~GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_RESET                               0x0

/* Field SPI_SLV_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_POS                                  8
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_RESET                                0x0

/* Field GPIO_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS                                     9
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_WIDTH                                   1
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_MASK                                    (0x1 << GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_SET(x)                                  (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_CLEAR                                   (~GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_RESET                                   0x0

/* Field I2S_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_POS                                      10
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_WIDTH                                    1
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_MASK                                     (0x1 << GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_SET(x)                                   (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_CLEAR                                    (~GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_SYNC_RST_RESET                                    0x0

/* Field I2S_TX0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_POS                                  11
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_TX0_SYNC_RST_RESET                                0x0

/* Field I2S_TX1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_POS                                  12
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_TX1_SYNC_RST_RESET                                0x0

/* Field I2S_TX2_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_POS                                  13
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_TX2_SYNC_RST_RESET                                0x0

/* Field I2S_TX3_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_POS                                  14
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_TX3_SYNC_RST_RESET                                0x0

/* Field I2S_RX0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_POS                                  15
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_RX0_SYNC_RST_RESET                                0x0

/* Field I2S_RX1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_POS                                  16
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_RX1_SYNC_RST_RESET                                0x0

/* Field I2S_RX2_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_POS                                  17
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_RX2_SYNC_RST_RESET                                0x0

/* Field I2S_RX3_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_POS                                  18
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__I2S_RX3_SYNC_RST_RESET                                0x0

/* Field SWIRE_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_POS                                    19
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_WIDTH                                  1
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_MASK                                   (0x1 << GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_SET(x)                                 (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_CLEAR                                  (~GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST__SWIRE_SYNC_RST_RESET                                  0x0


/* Register APB_PERIF_RST_STS*/
#define GLOBAL_APB_PERIF_RST_STS_OFFSET                                             0x690
#define GLOBAL_APB_PERIF_RST_STS_SIZE                                               32
#define GLOBAL_APB_PERIF_RST_STS_RESET                                              0x0

/* Fields for register APB_PERIF_RST_STS */

/* Field UART0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_POS                                0
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_WIDTH                              1
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_MASK                               (0x1 << GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_SET(x)                             (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_CLEAR                              (~GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__UART0_SYNC_RST_RESET                              0x0

/* Field UART1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_POS                                1
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_WIDTH                              1
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_MASK                               (0x1 << GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_SET(x)                             (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_CLEAR                              (~GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__UART1_SYNC_RST_RESET                              0x0

/* Field I2C0_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_POS                            2
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_WIDTH                          1
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_MASK                           (0x1 << GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_SET(x)                         (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_CLEAR                          (~GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2C0_MSTR_SYNC_RST_RESET                          0x0

/* Field I2C1_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_POS                            3
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_WIDTH                          1
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_MASK                           (0x1 << GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_SET(x)                         (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_CLEAR                          (~GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2C1_MSTR_SYNC_RST_RESET                          0x0

/* Field I2C_SLV_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_POS                              4
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2C_SLV_SYNC_RST_RESET                            0x0

/* Field I3C0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_POS                                 5
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_WIDTH                               1
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_MASK                                (0x1 << GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_SET(x)                              (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_CLEAR                               (~GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I3C0_SYNC_RST_RESET                               0x0

/* Field I3C1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_POS                                 6
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_WIDTH                               1
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_MASK                                (0x1 << GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_SET(x)                              (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_CLEAR                               (~GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I3C1_SYNC_RST_RESET                               0x0

/* Field SPI_MSTR_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_POS                             7
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_WIDTH                           1
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_MASK                            (0x1 << GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_SET(x)                          (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_CLEAR                           (~GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__SPI_MSTR_SYNC_RST_RESET                           0x0

/* Field SPI_SLV_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_POS                              8
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__SPI_SLV_SYNC_RST_RESET                            0x0

/* Field GPIO_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS                                 9
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_WIDTH                               1
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_MASK                                (0x1 << GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_SET(x)                              (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_CLEAR                               (~GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_RESET                               0x0

/* Field I2S_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_POS                                  10
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_WIDTH                                1
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_MASK                                 (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_SET(x)                               (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_CLEAR                                (~GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_SYNC_RST_RESET                                0x0

/* Field I2S_TX0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_POS                              11
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX0_SYNC_RST_RESET                            0x0

/* Field I2S_TX1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_POS                              12
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX1_SYNC_RST_RESET                            0x0

/* Field I2S_TX2_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_POS                              13
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX2_SYNC_RST_RESET                            0x0

/* Field I2S_TX3_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_POS                              14
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_TX3_SYNC_RST_RESET                            0x0

/* Field I2S_RX0_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_POS                              15
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX0_SYNC_RST_RESET                            0x0

/* Field I2S_RX1_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_POS                              16
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX1_SYNC_RST_RESET                            0x0

/* Field I2S_RX2_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_POS                              17
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX2_SYNC_RST_RESET                            0x0

/* Field I2S_RX3_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_POS                              18
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_WIDTH                            1
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_MASK                             (0x1 << GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_SET(x)                           (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_CLEAR                            (~GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__I2S_RX3_SYNC_RST_RESET                            0x0

/* Field SWIRE_SYNC_RST definitions */
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_POS                                19
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_WIDTH                              1
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_MASK                               (0x1 << GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_SET(x)                             (((x) & 0x1 ) << GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_POS)
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_CLEAR                              (~GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_MASK)
#define GLOBAL_APB_PERIF_RST_STS__SWIRE_SYNC_RST_RESET                              0x0


/* Register CLK_ENABLE1*/
#define GLOBAL_CLK_ENABLE1_OFFSET                                                   0x700
#define GLOBAL_CLK_ENABLE1_SIZE                                                     32
#define GLOBAL_CLK_ENABLE1_RESET                                                    0x2c84

/* Fields for register CLK_ENABLE1 */

/* Field IMG_CAM_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_POS                                      0
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__IMG_CAM_CLK_EN_RESET                                    0x0

/* Field GPIO_DB_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_POS                                      1
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__GPIO_DB_CLK_EN_RESET                                    0x0

/* Field AXI_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_POS                                          2
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_WIDTH                                        1
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_MASK                                         (0x1 << GLOBAL_CLK_ENABLE1__AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_CLEAR                                        (~GLOBAL_CLK_ENABLE1__AXI_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__AXI_CLK_EN_RESET                                        0x1

/* Field NPU_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_POS                                          3
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_WIDTH                                        1
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_MASK                                         (0x1 << GLOBAL_CLK_ENABLE1__NPU_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__NPU_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_CLEAR                                        (~GLOBAL_CLK_ENABLE1__NPU_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__NPU_CLK_EN_RESET                                        0x0

/* Field DMA0_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_POS                                         4
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_WIDTH                                       1
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_MASK                                        (0x1 << GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_CLEAR                                       (~GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__DMA0_CLK_EN_RESET                                       0x0

/* Field SD0_AXI_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_POS                                      5
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__SD0_AXI_CLK_EN_RESET                                    0x0

/* Field SD1_AXI_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_POS                                      6
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__SD1_AXI_CLK_EN_RESET                                    0x0

/* Field XSPI_AXI_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_POS                                     7
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__XSPI_AXI_CLK_EN_RESET                                   0x1

/* Field USB_ACLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_POS                                         8
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_WIDTH                                       1
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_MASK                                        (0x1 << GLOBAL_CLK_ENABLE1__USB_ACLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__USB_ACLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_CLEAR                                       (~GLOBAL_CLK_ENABLE1__USB_ACLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__USB_ACLK_EN_RESET                                       0x0

/* Field IMG_SYS_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_POS                                      9
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__IMG_SYS_CLK_EN_RESET                                    0x0

/* Field IMG_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_POS                                      10
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__IMG_CFG_CLK_EN_RESET                                    0x1

/* Field IMG_APB_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_POS                                      11
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__IMG_APB_CLK_EN_RESET                                    0x1

/* Field DMA1_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_POS                                         12
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_WIDTH                                       1
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_MASK                                        (0x1 << GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_CLEAR                                       (~GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__DMA1_CLK_EN_RESET                                       0x0

/* Field PVT_APB_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_POS                                      13
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE1__PVT_APB_CLK_EN_RESET                                    0x1


/* Register CLK_ENABLE2*/
#define GLOBAL_CLK_ENABLE2_OFFSET                                                   0x704
#define GLOBAL_CLK_ENABLE2_SIZE                                                     32
#define GLOBAL_CLK_ENABLE2_RESET                                                    0xffffff

/* Fields for register CLK_ENABLE2 */

/* Field XSPI_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_POS                                     0
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__XSPI_CFG_CLK_EN_RESET                                   0x1

/* Field SD0_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_POS                                      1
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__SD0_CFG_CLK_EN_RESET                                    0x1

/* Field SD1_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_POS                                      2
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__SD1_CFG_CLK_EN_RESET                                    0x1

/* Field USB_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_POS                                      3
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__USB_CFG_CLK_EN_RESET                                    0x1

/* Field SPI_MSTR_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_POS                                 4
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_WIDTH                               1
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_MASK                                (0x1 << GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_CLEAR                               (~GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__SPI_MSTR_CFG_CLK_EN_RESET                               0x1

/* Field SPI_SLV_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_POS                                  5
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_WIDTH                                1
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_MASK                                 (0x1 << GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_SET(x)                               (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_CLEAR                                (~GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__SPI_SLV_CFG_CLK_EN_RESET                                0x1

/* Field I3C0_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_POS                                     6
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I3C0_CFG_CLK_EN_RESET                                   0x1

/* Field I3C1_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_POS                                     7
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I3C1_CFG_CLK_EN_RESET                                   0x1

/* Field UART0_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_POS                                    8
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_WIDTH                                  1
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_MASK                                   (0x1 << GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_CLEAR                                  (~GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__UART0_CFG_CLK_EN_RESET                                  0x1

/* Field UART1_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_POS                                    9
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_WIDTH                                  1
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_MASK                                   (0x1 << GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_CLEAR                                  (~GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__UART1_CFG_CLK_EN_RESET                                  0x1

/* Field I2C0_MSTR_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_POS                                10
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_WIDTH                              1
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_MASK                               (0x1 << GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_SET(x)                             (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_CLEAR                              (~GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2C0_MSTR_CFG_CLK_EN_RESET                              0x1

/* Field I2C1_MSTR_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_POS                                11
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_WIDTH                              1
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_MASK                               (0x1 << GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_SET(x)                             (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_CLEAR                              (~GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2C1_MSTR_CFG_CLK_EN_RESET                              0x1

/* Field I2C_SLV_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_POS                                  12
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_WIDTH                                1
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_MASK                                 (0x1 << GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_SET(x)                               (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_CLEAR                                (~GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2C_SLV_CFG_CLK_EN_RESET                                0x1

/* Field GPIO_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_POS                                     13
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__GPIO_CFG_CLK_EN_RESET                                   0x1

/* Field I2S_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_POS                                      14
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_WIDTH                                    1
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_MASK                                     (0x1 << GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_CLEAR                                    (~GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_CFG_CLK_EN_RESET                                    0x1

/* Field I2S_TX0_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_POS                                     15
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_TX0_PCLK_EN_RESET                                   0x1

/* Field I2S_TX1_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_POS                                     16
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_TX1_PCLK_EN_RESET                                   0x1

/* Field I2S_TX2_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_POS                                     17
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_TX2_PCLK_EN_RESET                                   0x1

/* Field I2S_TX3_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_POS                                     18
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_TX3_PCLK_EN_RESET                                   0x1

/* Field I2S_RX0_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_POS                                     19
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_RX0_PCLK_EN_RESET                                   0x1

/* Field I2S_RX1_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_POS                                     20
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_RX1_PCLK_EN_RESET                                   0x1

/* Field I2S_RX2_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_POS                                     21
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_RX2_PCLK_EN_RESET                                   0x1

/* Field I2S_RX3_PCLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_POS                                     22
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_WIDTH                                   1
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_MASK                                    (0x1 << GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_CLEAR                                   (~GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__I2S_RX3_PCLK_EN_RESET                                   0x1

/* Field SWIRE_CFG_CLK_EN definitions */
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_POS                                    23
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_WIDTH                                  1
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_MASK                                   (0x1 << GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_POS)
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_CLEAR                                  (~GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_MASK)
#define GLOBAL_CLK_ENABLE2__SWIRE_CFG_CLK_EN_RESET                                  0x1


/* Register CPU_CLK_CTRL*/
#define GLOBAL_CPU_CLK_CTRL_OFFSET                                                  0x720
#define GLOBAL_CPU_CLK_CTRL_SIZE                                                    32
#define GLOBAL_CPU_CLK_CTRL_RESET                                                   0x15

/* Fields for register CPU_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_CPU_CLK_CTRL__EN_POS                                                 0
#define GLOBAL_CPU_CLK_CTRL__EN_WIDTH                                               1
#define GLOBAL_CPU_CLK_CTRL__EN_MASK                                                (0x1 << GLOBAL_CPU_CLK_CTRL__EN_POS)
#define GLOBAL_CPU_CLK_CTRL__EN_SET(x)                                              (((x) & 0x1 ) << GLOBAL_CPU_CLK_CTRL__EN_POS)
#define GLOBAL_CPU_CLK_CTRL__EN_CLEAR                                               (~GLOBAL_CPU_CLK_CTRL__EN_MASK)
#define GLOBAL_CPU_CLK_CTRL__EN_RESET                                               0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_POS                                         1
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_WIDTH                                       1
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_MASK                                        (0x1 << GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_CLEAR                                       (~GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_CPU_CLK_CTRL__PLL_SWITCH_RESET                                       0x0

/* Field SWITCH definitions */
#define GLOBAL_CPU_CLK_CTRL__SWITCH_POS                                             2
#define GLOBAL_CPU_CLK_CTRL__SWITCH_WIDTH                                           1
#define GLOBAL_CPU_CLK_CTRL__SWITCH_MASK                                            (0x1 << GLOBAL_CPU_CLK_CTRL__SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__SWITCH_SET(x)                                          (((x) & 0x1 ) << GLOBAL_CPU_CLK_CTRL__SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__SWITCH_CLEAR                                           (~GLOBAL_CPU_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_CPU_CLK_CTRL__SWITCH_RESET                                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_POS                                           3
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_WIDTH                                         1
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_MASK                                          (0x1 << GLOBAL_CPU_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_CPU_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_CLEAR                                         (~GLOBAL_CPU_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_CPU_CLK_CTRL__D3SWITCH_RESET                                         0x0

/* Field SEL definitions */
#define GLOBAL_CPU_CLK_CTRL__SEL_POS                                                4
#define GLOBAL_CPU_CLK_CTRL__SEL_WIDTH                                              3
#define GLOBAL_CPU_CLK_CTRL__SEL_MASK                                               (0x7 << GLOBAL_CPU_CLK_CTRL__SEL_POS)
#define GLOBAL_CPU_CLK_CTRL__SEL_SET(x)                                             (((x) & 0x7 ) << GLOBAL_CPU_CLK_CTRL__SEL_POS)
#define GLOBAL_CPU_CLK_CTRL__SEL_CLEAR                                              (~GLOBAL_CPU_CLK_CTRL__SEL_MASK)
#define GLOBAL_CPU_CLK_CTRL__SEL_RESET                                              0x1


/* Register BCM_CLK_CTRL*/
#define GLOBAL_BCM_CLK_CTRL_OFFSET                                                  0x724
#define GLOBAL_BCM_CLK_CTRL_SIZE                                                    32
#define GLOBAL_BCM_CLK_CTRL_RESET                                                   0x15

/* Fields for register BCM_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_BCM_CLK_CTRL__EN_POS                                                 0
#define GLOBAL_BCM_CLK_CTRL__EN_WIDTH                                               1
#define GLOBAL_BCM_CLK_CTRL__EN_MASK                                                (0x1 << GLOBAL_BCM_CLK_CTRL__EN_POS)
#define GLOBAL_BCM_CLK_CTRL__EN_SET(x)                                              (((x) & 0x1 ) << GLOBAL_BCM_CLK_CTRL__EN_POS)
#define GLOBAL_BCM_CLK_CTRL__EN_CLEAR                                               (~GLOBAL_BCM_CLK_CTRL__EN_MASK)
#define GLOBAL_BCM_CLK_CTRL__EN_RESET                                               0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_POS                                         1
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_WIDTH                                       1
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_MASK                                        (0x1 << GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_CLEAR                                       (~GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_BCM_CLK_CTRL__PLL_SWITCH_RESET                                       0x0

/* Field SWITCH definitions */
#define GLOBAL_BCM_CLK_CTRL__SWITCH_POS                                             2
#define GLOBAL_BCM_CLK_CTRL__SWITCH_WIDTH                                           1
#define GLOBAL_BCM_CLK_CTRL__SWITCH_MASK                                            (0x1 << GLOBAL_BCM_CLK_CTRL__SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__SWITCH_SET(x)                                          (((x) & 0x1 ) << GLOBAL_BCM_CLK_CTRL__SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__SWITCH_CLEAR                                           (~GLOBAL_BCM_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_BCM_CLK_CTRL__SWITCH_RESET                                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_POS                                           3
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_WIDTH                                         1
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_MASK                                          (0x1 << GLOBAL_BCM_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_BCM_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_CLEAR                                         (~GLOBAL_BCM_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_BCM_CLK_CTRL__D3SWITCH_RESET                                         0x0

/* Field SEL definitions */
#define GLOBAL_BCM_CLK_CTRL__SEL_POS                                                4
#define GLOBAL_BCM_CLK_CTRL__SEL_WIDTH                                              3
#define GLOBAL_BCM_CLK_CTRL__SEL_MASK                                               (0x7 << GLOBAL_BCM_CLK_CTRL__SEL_POS)
#define GLOBAL_BCM_CLK_CTRL__SEL_SET(x)                                             (((x) & 0x7 ) << GLOBAL_BCM_CLK_CTRL__SEL_POS)
#define GLOBAL_BCM_CLK_CTRL__SEL_CLEAR                                              (~GLOBAL_BCM_CLK_CTRL__SEL_MASK)
#define GLOBAL_BCM_CLK_CTRL__SEL_RESET                                              0x1


/* Register AHB_CLK_CTRL*/
#define GLOBAL_AHB_CLK_CTRL_OFFSET                                                  0x728
#define GLOBAL_AHB_CLK_CTRL_SIZE                                                    32
#define GLOBAL_AHB_CLK_CTRL_RESET                                                   0x45

/* Fields for register AHB_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_AHB_CLK_CTRL__EN_POS                                                 0
#define GLOBAL_AHB_CLK_CTRL__EN_WIDTH                                               1
#define GLOBAL_AHB_CLK_CTRL__EN_MASK                                                (0x1 << GLOBAL_AHB_CLK_CTRL__EN_POS)
#define GLOBAL_AHB_CLK_CTRL__EN_SET(x)                                              (((x) & 0x1 ) << GLOBAL_AHB_CLK_CTRL__EN_POS)
#define GLOBAL_AHB_CLK_CTRL__EN_CLEAR                                               (~GLOBAL_AHB_CLK_CTRL__EN_MASK)
#define GLOBAL_AHB_CLK_CTRL__EN_RESET                                               0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_POS                                         1
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_WIDTH                                       1
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_MASK                                        (0x1 << GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_CLEAR                                       (~GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_AHB_CLK_CTRL__PLL_SWITCH_RESET                                       0x0

/* Field SWITCH definitions */
#define GLOBAL_AHB_CLK_CTRL__SWITCH_POS                                             2
#define GLOBAL_AHB_CLK_CTRL__SWITCH_WIDTH                                           1
#define GLOBAL_AHB_CLK_CTRL__SWITCH_MASK                                            (0x1 << GLOBAL_AHB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__SWITCH_SET(x)                                          (((x) & 0x1 ) << GLOBAL_AHB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__SWITCH_CLEAR                                           (~GLOBAL_AHB_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_AHB_CLK_CTRL__SWITCH_RESET                                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_POS                                           3
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_WIDTH                                         1
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_MASK                                          (0x1 << GLOBAL_AHB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_AHB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_CLEAR                                         (~GLOBAL_AHB_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_AHB_CLK_CTRL__D3SWITCH_RESET                                         0x0

/* Field SEL definitions */
#define GLOBAL_AHB_CLK_CTRL__SEL_POS                                                4
#define GLOBAL_AHB_CLK_CTRL__SEL_WIDTH                                              3
#define GLOBAL_AHB_CLK_CTRL__SEL_MASK                                               (0x7 << GLOBAL_AHB_CLK_CTRL__SEL_POS)
#define GLOBAL_AHB_CLK_CTRL__SEL_SET(x)                                             (((x) & 0x7 ) << GLOBAL_AHB_CLK_CTRL__SEL_POS)
#define GLOBAL_AHB_CLK_CTRL__SEL_CLEAR                                              (~GLOBAL_AHB_CLK_CTRL__SEL_MASK)
#define GLOBAL_AHB_CLK_CTRL__SEL_RESET                                              0x4


/* Register APB_CLK_CTRL*/
#define GLOBAL_APB_CLK_CTRL_OFFSET                                                  0x72C
#define GLOBAL_APB_CLK_CTRL_SIZE                                                    32
#define GLOBAL_APB_CLK_CTRL_RESET                                                   0x45

/* Fields for register APB_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_APB_CLK_CTRL__EN_POS                                                 0
#define GLOBAL_APB_CLK_CTRL__EN_WIDTH                                               1
#define GLOBAL_APB_CLK_CTRL__EN_MASK                                                (0x1 << GLOBAL_APB_CLK_CTRL__EN_POS)
#define GLOBAL_APB_CLK_CTRL__EN_SET(x)                                              (((x) & 0x1 ) << GLOBAL_APB_CLK_CTRL__EN_POS)
#define GLOBAL_APB_CLK_CTRL__EN_CLEAR                                               (~GLOBAL_APB_CLK_CTRL__EN_MASK)
#define GLOBAL_APB_CLK_CTRL__EN_RESET                                               0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_POS                                         1
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_WIDTH                                       1
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_MASK                                        (0x1 << GLOBAL_APB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_APB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_CLEAR                                       (~GLOBAL_APB_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_APB_CLK_CTRL__PLL_SWITCH_RESET                                       0x0

/* Field SWITCH definitions */
#define GLOBAL_APB_CLK_CTRL__SWITCH_POS                                             2
#define GLOBAL_APB_CLK_CTRL__SWITCH_WIDTH                                           1
#define GLOBAL_APB_CLK_CTRL__SWITCH_MASK                                            (0x1 << GLOBAL_APB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__SWITCH_SET(x)                                          (((x) & 0x1 ) << GLOBAL_APB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__SWITCH_CLEAR                                           (~GLOBAL_APB_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_APB_CLK_CTRL__SWITCH_RESET                                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_POS                                           3
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_WIDTH                                         1
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_MASK                                          (0x1 << GLOBAL_APB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_APB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_CLEAR                                         (~GLOBAL_APB_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_APB_CLK_CTRL__D3SWITCH_RESET                                         0x0

/* Field SEL definitions */
#define GLOBAL_APB_CLK_CTRL__SEL_POS                                                4
#define GLOBAL_APB_CLK_CTRL__SEL_WIDTH                                              3
#define GLOBAL_APB_CLK_CTRL__SEL_MASK                                               (0x7 << GLOBAL_APB_CLK_CTRL__SEL_POS)
#define GLOBAL_APB_CLK_CTRL__SEL_SET(x)                                             (((x) & 0x7 ) << GLOBAL_APB_CLK_CTRL__SEL_POS)
#define GLOBAL_APB_CLK_CTRL__SEL_CLEAR                                              (~GLOBAL_APB_CLK_CTRL__SEL_MASK)
#define GLOBAL_APB_CLK_CTRL__SEL_RESET                                              0x4


/* Register XSPI_CORE_CLK_CTRL*/
#define GLOBAL_XSPI_CORE_CLK_CTRL_OFFSET                                            0x730
#define GLOBAL_XSPI_CORE_CLK_CTRL_SIZE                                              32
#define GLOBAL_XSPI_CORE_CLK_CTRL_RESET                                             0x45

/* Fields for register XSPI_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_POS                                           0
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_WIDTH                                         1
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_MASK                                          (0x1 << GLOBAL_XSPI_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_XSPI_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_CLEAR                                         (~GLOBAL_XSPI_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_XSPI_CORE_CLK_CTRL__EN_RESET                                         0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_POS                                   1
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                 1
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_MASK                                  (0x1 << GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                 (~GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_XSPI_CORE_CLK_CTRL__PLL_SWITCH_RESET                                 0x0

/* Field SWITCH definitions */
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_POS                                       2
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_WIDTH                                     1
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_MASK                                      (0x1 << GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_CLEAR                                     (~GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SWITCH_RESET                                     0x1

/* Field D3SWITCH definitions */
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_POS                                     3
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_WIDTH                                   1
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_MASK                                    (0x1 << GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_CLEAR                                   (~GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_XSPI_CORE_CLK_CTRL__D3SWITCH_RESET                                   0x0

/* Field SEL definitions */
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_POS                                          4
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_WIDTH                                        3
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_MASK                                         (0x7 << GLOBAL_XSPI_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_SET(x)                                       (((x) & 0x7 ) << GLOBAL_XSPI_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_CLEAR                                        (~GLOBAL_XSPI_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_XSPI_CORE_CLK_CTRL__SEL_RESET                                        0x4


/* Register IPI_CLK_CTRL*/
#define GLOBAL_IPI_CLK_CTRL_OFFSET                                                  0x734
#define GLOBAL_IPI_CLK_CTRL_SIZE                                                    32
#define GLOBAL_IPI_CLK_CTRL_RESET                                                   0x1c

/* Fields for register IPI_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_IPI_CLK_CTRL__EN_POS                                                 0
#define GLOBAL_IPI_CLK_CTRL__EN_WIDTH                                               1
#define GLOBAL_IPI_CLK_CTRL__EN_MASK                                                (0x1 << GLOBAL_IPI_CLK_CTRL__EN_POS)
#define GLOBAL_IPI_CLK_CTRL__EN_SET(x)                                              (((x) & 0x1 ) << GLOBAL_IPI_CLK_CTRL__EN_POS)
#define GLOBAL_IPI_CLK_CTRL__EN_CLEAR                                               (~GLOBAL_IPI_CLK_CTRL__EN_MASK)
#define GLOBAL_IPI_CLK_CTRL__EN_RESET                                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_POS                                         1
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_WIDTH                                       1
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_MASK                                        (0x1 << GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_CLEAR                                       (~GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IPI_CLK_CTRL__PLL_SWITCH_RESET                                       0x0

/* Field SWITCH definitions */
#define GLOBAL_IPI_CLK_CTRL__SWITCH_POS                                             2
#define GLOBAL_IPI_CLK_CTRL__SWITCH_WIDTH                                           1
#define GLOBAL_IPI_CLK_CTRL__SWITCH_MASK                                            (0x1 << GLOBAL_IPI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__SWITCH_SET(x)                                          (((x) & 0x1 ) << GLOBAL_IPI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__SWITCH_CLEAR                                           (~GLOBAL_IPI_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_IPI_CLK_CTRL__SWITCH_RESET                                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_POS                                           3
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_WIDTH                                         1
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_MASK                                          (0x1 << GLOBAL_IPI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_IPI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_CLEAR                                         (~GLOBAL_IPI_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_IPI_CLK_CTRL__D3SWITCH_RESET                                         0x1

/* Field SEL definitions */
#define GLOBAL_IPI_CLK_CTRL__SEL_POS                                                4
#define GLOBAL_IPI_CLK_CTRL__SEL_WIDTH                                              3
#define GLOBAL_IPI_CLK_CTRL__SEL_MASK                                               (0x7 << GLOBAL_IPI_CLK_CTRL__SEL_POS)
#define GLOBAL_IPI_CLK_CTRL__SEL_SET(x)                                             (((x) & 0x7 ) << GLOBAL_IPI_CLK_CTRL__SEL_POS)
#define GLOBAL_IPI_CLK_CTRL__SEL_CLEAR                                              (~GLOBAL_IPI_CLK_CTRL__SEL_MASK)
#define GLOBAL_IPI_CLK_CTRL__SEL_RESET                                              0x1


/* Register SD0_CORE_CLK_CTRL*/
#define GLOBAL_SD0_CORE_CLK_CTRL_OFFSET                                             0x738
#define GLOBAL_SD0_CORE_CLK_CTRL_SIZE                                               32
#define GLOBAL_SD0_CORE_CLK_CTRL_RESET                                              0x24

/* Fields for register SD0_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_POS                                            0
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_WIDTH                                          1
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_MASK                                           (0x1 << GLOBAL_SD0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_SET(x)                                         (((x) & 0x1 ) << GLOBAL_SD0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_CLEAR                                          (~GLOBAL_SD0_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_SD0_CORE_CLK_CTRL__EN_RESET                                          0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_POS                                    1
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                  1
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_MASK                                   (0x1 << GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                  (~GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_SD0_CORE_CLK_CTRL__PLL_SWITCH_RESET                                  0x0

/* Field SWITCH definitions */
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_POS                                        2
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_WIDTH                                      1
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_MASK                                       (0x1 << GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_CLEAR                                      (~GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_SD0_CORE_CLK_CTRL__SWITCH_RESET                                      0x1

/* Field D3SWITCH definitions */
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_POS                                      3
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_WIDTH                                    1
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_MASK                                     (0x1 << GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_CLEAR                                    (~GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_SD0_CORE_CLK_CTRL__D3SWITCH_RESET                                    0x0

/* Field SEL definitions */
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_POS                                           4
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_WIDTH                                         3
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_MASK                                          (0x7 << GLOBAL_SD0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_SET(x)                                        (((x) & 0x7 ) << GLOBAL_SD0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_CLEAR                                         (~GLOBAL_SD0_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_SD0_CORE_CLK_CTRL__SEL_RESET                                         0x2


/* Register SD1_CORE_CLK_CTRL*/
#define GLOBAL_SD1_CORE_CLK_CTRL_OFFSET                                             0x73C
#define GLOBAL_SD1_CORE_CLK_CTRL_SIZE                                               32
#define GLOBAL_SD1_CORE_CLK_CTRL_RESET                                              0x24

/* Fields for register SD1_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_POS                                            0
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_WIDTH                                          1
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_MASK                                           (0x1 << GLOBAL_SD1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_SET(x)                                         (((x) & 0x1 ) << GLOBAL_SD1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_CLEAR                                          (~GLOBAL_SD1_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_SD1_CORE_CLK_CTRL__EN_RESET                                          0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_POS                                    1
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                  1
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_MASK                                   (0x1 << GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                  (~GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_SD1_CORE_CLK_CTRL__PLL_SWITCH_RESET                                  0x0

/* Field SWITCH definitions */
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_POS                                        2
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_WIDTH                                      1
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_MASK                                       (0x1 << GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_CLEAR                                      (~GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_SD1_CORE_CLK_CTRL__SWITCH_RESET                                      0x1

/* Field D3SWITCH definitions */
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_POS                                      3
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_WIDTH                                    1
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_MASK                                     (0x1 << GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_CLEAR                                    (~GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_SD1_CORE_CLK_CTRL__D3SWITCH_RESET                                    0x0

/* Field SEL definitions */
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_POS                                           4
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_WIDTH                                         3
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_MASK                                          (0x7 << GLOBAL_SD1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_SET(x)                                        (((x) & 0x7 ) << GLOBAL_SD1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_CLEAR                                         (~GLOBAL_SD1_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_SD1_CORE_CLK_CTRL__SEL_RESET                                         0x2


/* Register SPI_MSTR_SSI_CLK_CTRL*/
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL_OFFSET                                         0x740
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL_SIZE                                           32
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL_RESET                                          0x24

/* Fields for register SPI_MSTR_SSI_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_POS                                        0
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_WIDTH                                      1
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_MASK                                       (0x1 << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_SET(x)                                     (((x) & 0x1 ) << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_CLEAR                                      (~GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_MASK)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__EN_RESET                                      0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_POS                                1
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_WIDTH                              1
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_MASK                               (0x1 << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_CLEAR                              (~GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__PLL_SWITCH_RESET                              0x0

/* Field SWITCH definitions */
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_POS                                    2
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_WIDTH                                  1
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_MASK                                   (0x1 << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_CLEAR                                  (~GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SWITCH_RESET                                  0x1

/* Field D3SWITCH definitions */
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_POS                                  3
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_WIDTH                                1
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_MASK                                 (0x1 << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_CLEAR                                (~GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__D3SWITCH_RESET                                0x0

/* Field SEL definitions */
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_POS                                       4
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_WIDTH                                     3
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_MASK                                      (0x7 << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_SET(x)                                    (((x) & 0x7 ) << GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_POS)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_CLEAR                                     (~GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_MASK)
#define GLOBAL_SPI_MSTR_SSI_CLK_CTRL__SEL_RESET                                     0x2


/* Register SPI_SLV_SSI_CLK_CTRL*/
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL_OFFSET                                          0x744
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL_SIZE                                            32
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL_RESET                                           0x14

/* Fields for register SPI_SLV_SSI_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_POS                                         0
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_WIDTH                                       1
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_MASK                                        (0x1 << GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_SET(x)                                      (((x) & 0x1 ) << GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_CLEAR                                       (~GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_MASK)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__EN_RESET                                       0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_POS                                 1
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_WIDTH                               1
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_MASK                                (0x1 << GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_SET(x)                              (((x) & 0x1 ) << GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_CLEAR                               (~GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__PLL_SWITCH_RESET                               0x0

/* Field SWITCH definitions */
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_POS                                     2
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_WIDTH                                   1
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_MASK                                    (0x1 << GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_CLEAR                                   (~GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SWITCH_RESET                                   0x1

/* Field D3SWITCH definitions */
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_POS                                   3
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_WIDTH                                 1
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_MASK                                  (0x1 << GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_CLEAR                                 (~GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__D3SWITCH_RESET                                 0x0

/* Field SEL definitions */
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_POS                                        4
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_WIDTH                                      3
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_MASK                                       (0x7 << GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_SET(x)                                     (((x) & 0x7 ) << GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_POS)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_CLEAR                                      (~GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_MASK)
#define GLOBAL_SPI_SLV_SSI_CLK_CTRL__SEL_RESET                                      0x1


/* Register I3C0_CORE_CLK_CTRL*/
#define GLOBAL_I3C0_CORE_CLK_CTRL_OFFSET                                            0x748
#define GLOBAL_I3C0_CORE_CLK_CTRL_SIZE                                              32
#define GLOBAL_I3C0_CORE_CLK_CTRL_RESET                                             0x1c

/* Fields for register I3C0_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_POS                                           0
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_WIDTH                                         1
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_MASK                                          (0x1 << GLOBAL_I3C0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_I3C0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_CLEAR                                         (~GLOBAL_I3C0_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_I3C0_CORE_CLK_CTRL__EN_RESET                                         0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_POS                                   1
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                 1
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_MASK                                  (0x1 << GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                 (~GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_I3C0_CORE_CLK_CTRL__PLL_SWITCH_RESET                                 0x0

/* Field SWITCH definitions */
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_POS                                       2
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_WIDTH                                     1
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_MASK                                      (0x1 << GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_CLEAR                                     (~GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SWITCH_RESET                                     0x1

/* Field D3SWITCH definitions */
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_POS                                     3
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_WIDTH                                   1
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_MASK                                    (0x1 << GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_CLEAR                                   (~GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_I3C0_CORE_CLK_CTRL__D3SWITCH_RESET                                   0x1

/* Field SEL definitions */
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_POS                                          4
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_WIDTH                                        3
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_MASK                                         (0x7 << GLOBAL_I3C0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_SET(x)                                       (((x) & 0x7 ) << GLOBAL_I3C0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_CLEAR                                        (~GLOBAL_I3C0_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_I3C0_CORE_CLK_CTRL__SEL_RESET                                        0x1


/* Register I3C1_CORE_CLK_CTRL*/
#define GLOBAL_I3C1_CORE_CLK_CTRL_OFFSET                                            0x74C
#define GLOBAL_I3C1_CORE_CLK_CTRL_SIZE                                              32
#define GLOBAL_I3C1_CORE_CLK_CTRL_RESET                                             0x1c

/* Fields for register I3C1_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_POS                                           0
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_WIDTH                                         1
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_MASK                                          (0x1 << GLOBAL_I3C1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_I3C1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_CLEAR                                         (~GLOBAL_I3C1_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_I3C1_CORE_CLK_CTRL__EN_RESET                                         0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_POS                                   1
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                 1
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_MASK                                  (0x1 << GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                 (~GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_I3C1_CORE_CLK_CTRL__PLL_SWITCH_RESET                                 0x0

/* Field SWITCH definitions */
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_POS                                       2
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_WIDTH                                     1
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_MASK                                      (0x1 << GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_CLEAR                                     (~GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SWITCH_RESET                                     0x1

/* Field D3SWITCH definitions */
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_POS                                     3
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_WIDTH                                   1
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_MASK                                    (0x1 << GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_CLEAR                                   (~GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_I3C1_CORE_CLK_CTRL__D3SWITCH_RESET                                   0x1

/* Field SEL definitions */
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_POS                                          4
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_WIDTH                                        3
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_MASK                                         (0x7 << GLOBAL_I3C1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_SET(x)                                       (((x) & 0x7 ) << GLOBAL_I3C1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_CLEAR                                        (~GLOBAL_I3C1_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_I3C1_CORE_CLK_CTRL__SEL_RESET                                        0x1


/* Register UART0_CORE_CLK_CTRL*/
#define GLOBAL_UART0_CORE_CLK_CTRL_OFFSET                                           0x750
#define GLOBAL_UART0_CORE_CLK_CTRL_SIZE                                             32
#define GLOBAL_UART0_CORE_CLK_CTRL_RESET                                            0x25

/* Fields for register UART0_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_POS                                          0
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_WIDTH                                        1
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_MASK                                         (0x1 << GLOBAL_UART0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_UART0_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_CLEAR                                        (~GLOBAL_UART0_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_UART0_CORE_CLK_CTRL__EN_RESET                                        0x1

/* Field PLL_SWITCH definitions */
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_POS                                  1
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                1
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_MASK                                 (0x1 << GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                (~GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_UART0_CORE_CLK_CTRL__PLL_SWITCH_RESET                                0x0

/* Field SWITCH definitions */
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_POS                                      2
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_WIDTH                                    1
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_MASK                                     (0x1 << GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_CLEAR                                    (~GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_UART0_CORE_CLK_CTRL__SWITCH_RESET                                    0x1

/* Field D3SWITCH definitions */
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_POS                                    3
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_WIDTH                                  1
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_MASK                                   (0x1 << GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_CLEAR                                  (~GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_UART0_CORE_CLK_CTRL__D3SWITCH_RESET                                  0x0

/* Field SEL definitions */
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_POS                                         4
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_WIDTH                                       3
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_MASK                                        (0x7 << GLOBAL_UART0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_SET(x)                                      (((x) & 0x7 ) << GLOBAL_UART0_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_CLEAR                                       (~GLOBAL_UART0_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_UART0_CORE_CLK_CTRL__SEL_RESET                                       0x2


/* Register UART1_CORE_CLK_CTRL*/
#define GLOBAL_UART1_CORE_CLK_CTRL_OFFSET                                           0x754
#define GLOBAL_UART1_CORE_CLK_CTRL_SIZE                                             32
#define GLOBAL_UART1_CORE_CLK_CTRL_RESET                                            0x24

/* Fields for register UART1_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_POS                                          0
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_WIDTH                                        1
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_MASK                                         (0x1 << GLOBAL_UART1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_UART1_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_CLEAR                                        (~GLOBAL_UART1_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_UART1_CORE_CLK_CTRL__EN_RESET                                        0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_POS                                  1
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                1
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_MASK                                 (0x1 << GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                (~GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_UART1_CORE_CLK_CTRL__PLL_SWITCH_RESET                                0x0

/* Field SWITCH definitions */
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_POS                                      2
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_WIDTH                                    1
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_MASK                                     (0x1 << GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_CLEAR                                    (~GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_UART1_CORE_CLK_CTRL__SWITCH_RESET                                    0x1

/* Field D3SWITCH definitions */
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_POS                                    3
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_WIDTH                                  1
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_MASK                                   (0x1 << GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_CLEAR                                  (~GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_UART1_CORE_CLK_CTRL__D3SWITCH_RESET                                  0x0

/* Field SEL definitions */
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_POS                                         4
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_WIDTH                                       3
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_MASK                                        (0x7 << GLOBAL_UART1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_SET(x)                                      (((x) & 0x7 ) << GLOBAL_UART1_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_CLEAR                                       (~GLOBAL_UART1_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_UART1_CORE_CLK_CTRL__SEL_RESET                                       0x2


/* Register I2C0_MSTR_CORE_CLK_CTRL*/
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL_OFFSET                                       0x758
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL_SIZE                                         32
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL_RESET                                        0x24

/* Fields for register I2C0_MSTR_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_POS                                      0
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_WIDTH                                    1
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_MASK                                     (0x1 << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_CLEAR                                    (~GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__EN_RESET                                    0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS                              1
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                            1
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_MASK                             (0x1 << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                           (((x) & 0x1 ) << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                            (~GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__PLL_SWITCH_RESET                            0x0

/* Field SWITCH definitions */
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_POS                                  2
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_WIDTH                                1
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_MASK                                 (0x1 << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_CLEAR                                (~GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SWITCH_RESET                                0x1

/* Field D3SWITCH definitions */
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_POS                                3
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_WIDTH                              1
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_MASK                               (0x1 << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_CLEAR                              (~GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__D3SWITCH_RESET                              0x0

/* Field SEL definitions */
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_POS                                     4
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_WIDTH                                   3
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_MASK                                    (0x7 << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_SET(x)                                  (((x) & 0x7 ) << GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_CLEAR                                   (~GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_I2C0_MSTR_CORE_CLK_CTRL__SEL_RESET                                   0x2


/* Register I2C1_MSTR_CORE_CLK_CTRL*/
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL_OFFSET                                       0x75C
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL_SIZE                                         32
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL_RESET                                        0x24

/* Fields for register I2C1_MSTR_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_POS                                      0
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_WIDTH                                    1
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_MASK                                     (0x1 << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_SET(x)                                   (((x) & 0x1 ) << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_CLEAR                                    (~GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__EN_RESET                                    0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS                              1
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                            1
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_MASK                             (0x1 << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                           (((x) & 0x1 ) << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                            (~GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__PLL_SWITCH_RESET                            0x0

/* Field SWITCH definitions */
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_POS                                  2
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_WIDTH                                1
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_MASK                                 (0x1 << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_CLEAR                                (~GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SWITCH_RESET                                0x1

/* Field D3SWITCH definitions */
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_POS                                3
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_WIDTH                              1
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_MASK                               (0x1 << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_CLEAR                              (~GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__D3SWITCH_RESET                              0x0

/* Field SEL definitions */
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_POS                                     4
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_WIDTH                                   3
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_MASK                                    (0x7 << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_SET(x)                                  (((x) & 0x7 ) << GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_CLEAR                                   (~GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_I2C1_MSTR_CORE_CLK_CTRL__SEL_RESET                                   0x2


/* Register I2C_SLV_CORE_CLK_CTRL*/
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL_OFFSET                                         0x760
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL_SIZE                                           32
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL_RESET                                          0x24

/* Fields for register I2C_SLV_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_POS                                        0
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_WIDTH                                      1
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_MASK                                       (0x1 << GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_SET(x)                                     (((x) & 0x1 ) << GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_CLEAR                                      (~GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__EN_RESET                                      0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_POS                                1
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                              1
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_MASK                               (0x1 << GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                              (~GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__PLL_SWITCH_RESET                              0x0

/* Field SWITCH definitions */
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_POS                                    2
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_WIDTH                                  1
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_MASK                                   (0x1 << GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_CLEAR                                  (~GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SWITCH_RESET                                  0x1

/* Field D3SWITCH definitions */
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_POS                                  3
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_WIDTH                                1
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_MASK                                 (0x1 << GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_SET(x)                               (((x) & 0x1 ) << GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_CLEAR                                (~GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__D3SWITCH_RESET                                0x0

/* Field SEL definitions */
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_POS                                       4
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_WIDTH                                     3
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_MASK                                      (0x7 << GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_SET(x)                                    (((x) & 0x7 ) << GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_CLEAR                                     (~GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_I2C_SLV_CORE_CLK_CTRL__SEL_RESET                                     0x2


/* Register USB2_CORE_CLK_CTRL*/
#define GLOBAL_USB2_CORE_CLK_CTRL_OFFSET                                            0x764
#define GLOBAL_USB2_CORE_CLK_CTRL_SIZE                                              32
#define GLOBAL_USB2_CORE_CLK_CTRL_RESET                                             0x14

/* Fields for register USB2_CORE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_POS                                           0
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_WIDTH                                         1
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_MASK                                          (0x1 << GLOBAL_USB2_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_SET(x)                                        (((x) & 0x1 ) << GLOBAL_USB2_CORE_CLK_CTRL__EN_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_CLEAR                                         (~GLOBAL_USB2_CORE_CLK_CTRL__EN_MASK)
#define GLOBAL_USB2_CORE_CLK_CTRL__EN_RESET                                         0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_POS                                   1
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_WIDTH                                 1
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_MASK                                  (0x1 << GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_CLEAR                                 (~GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_USB2_CORE_CLK_CTRL__PLL_SWITCH_RESET                                 0x0

/* Field SWITCH definitions */
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_POS                                       2
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_WIDTH                                     1
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_MASK                                      (0x1 << GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_CLEAR                                     (~GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_USB2_CORE_CLK_CTRL__SWITCH_RESET                                     0x1

/* Field D3SWITCH definitions */
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_POS                                     3
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_WIDTH                                   1
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_MASK                                    (0x1 << GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_CLEAR                                   (~GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_USB2_CORE_CLK_CTRL__D3SWITCH_RESET                                   0x0

/* Field SEL definitions */
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_POS                                          4
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_WIDTH                                        3
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_MASK                                         (0x7 << GLOBAL_USB2_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_SET(x)                                       (((x) & 0x7 ) << GLOBAL_USB2_CORE_CLK_CTRL__SEL_POS)
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_CLEAR                                        (~GLOBAL_USB2_CORE_CLK_CTRL__SEL_MASK)
#define GLOBAL_USB2_CORE_CLK_CTRL__SEL_RESET                                        0x1


/* Register IMG_DPHYRX1_TXCLKESC_CTRL*/
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL_OFFSET                                     0x768
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL_SIZE                                       32
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL_RESET                                      0x24

/* Fields for register IMG_DPHYRX1_TXCLKESC_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_POS                                    0
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_WIDTH                                  1
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_MASK                                   (0x1 << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_CLEAR                                  (~GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_MASK)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__EN_RESET                                  0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_POS                            1
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_WIDTH                          1
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_MASK                           (0x1 << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_SET(x)                         (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_CLEAR                          (~GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__PLL_SWITCH_RESET                          0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_POS                                2
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_WIDTH                              1
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_MASK                               (0x1 << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_CLEAR                              (~GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SWITCH_RESET                              0x1

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_POS                              3
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_WIDTH                            1
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_MASK                             (0x1 << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_SET(x)                           (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_CLEAR                            (~GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__D3SWITCH_RESET                            0x0

/* Field SEL definitions */
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_POS                                   4
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_WIDTH                                 3
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_MASK                                  (0x7 << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_SET(x)                                (((x) & 0x7 ) << GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_POS)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_CLEAR                                 (~GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_MASK)
#define GLOBAL_IMG_DPHYRX1_TXCLKESC_CTRL__SEL_RESET                                 0x2


/* Register IMG_DPHYRX2_TXCLKESC_CTRL*/
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL_OFFSET                                     0x76C
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL_SIZE                                       32
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL_RESET                                      0x24

/* Fields for register IMG_DPHYRX2_TXCLKESC_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_POS                                    0
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_WIDTH                                  1
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_MASK                                   (0x1 << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_SET(x)                                 (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_CLEAR                                  (~GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_MASK)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__EN_RESET                                  0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_POS                            1
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_WIDTH                          1
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_MASK                           (0x1 << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_SET(x)                         (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_CLEAR                          (~GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__PLL_SWITCH_RESET                          0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_POS                                2
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_WIDTH                              1
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_MASK                               (0x1 << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_SET(x)                             (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_CLEAR                              (~GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SWITCH_RESET                              0x1

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_POS                              3
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_WIDTH                            1
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_MASK                             (0x1 << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_SET(x)                           (((x) & 0x1 ) << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_CLEAR                            (~GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__D3SWITCH_RESET                            0x0

/* Field SEL definitions */
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_POS                                   4
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_WIDTH                                 3
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_MASK                                  (0x7 << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_SET(x)                                (((x) & 0x7 ) << GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_POS)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_CLEAR                                 (~GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_MASK)
#define GLOBAL_IMG_DPHYRX2_TXCLKESC_CTRL__SEL_RESET                                 0x2


/* Register IMG_SCAN_BYTE_CLK_CTRL*/
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL_OFFSET                                        0x770
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL_SIZE                                          32
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL_RESET                                         0x14

/* Fields for register IMG_SCAN_BYTE_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_POS                                       0
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_WIDTH                                     1
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_MASK                                      (0x1 << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_SET(x)                                    (((x) & 0x1 ) << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_CLEAR                                     (~GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_MASK)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__EN_RESET                                     0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_POS                               1
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_WIDTH                             1
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_MASK                              (0x1 << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_SET(x)                            (((x) & 0x1 ) << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_CLEAR                             (~GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__PLL_SWITCH_RESET                             0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_POS                                   2
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_WIDTH                                 1
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_MASK                                  (0x1 << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_SET(x)                                (((x) & 0x1 ) << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_CLEAR                                 (~GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SWITCH_RESET                                 0x1

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_POS                                 3
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_WIDTH                               1
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_MASK                                (0x1 << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_SET(x)                              (((x) & 0x1 ) << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_CLEAR                               (~GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__D3SWITCH_RESET                               0x0

/* Field SEL definitions */
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_POS                                      4
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_WIDTH                                    3
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_MASK                                     (0x7 << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_SET(x)                                   (((x) & 0x7 ) << GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_POS)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_CLEAR                                    (~GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_MASK)
#define GLOBAL_IMG_SCAN_BYTE_CLK_CTRL__SEL_RESET                                    0x1


/* Register USB_TEST_CLK_CTRL*/
#define GLOBAL_USB_TEST_CLK_CTRL_OFFSET                                             0x774
#define GLOBAL_USB_TEST_CLK_CTRL_SIZE                                               32
#define GLOBAL_USB_TEST_CLK_CTRL_RESET                                              0x24

/* Fields for register USB_TEST_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_USB_TEST_CLK_CTRL__EN_POS                                            0
#define GLOBAL_USB_TEST_CLK_CTRL__EN_WIDTH                                          1
#define GLOBAL_USB_TEST_CLK_CTRL__EN_MASK                                           (0x1 << GLOBAL_USB_TEST_CLK_CTRL__EN_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__EN_SET(x)                                         (((x) & 0x1 ) << GLOBAL_USB_TEST_CLK_CTRL__EN_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__EN_CLEAR                                          (~GLOBAL_USB_TEST_CLK_CTRL__EN_MASK)
#define GLOBAL_USB_TEST_CLK_CTRL__EN_RESET                                          0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_POS                                    1
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_WIDTH                                  1
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_MASK                                   (0x1 << GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_SET(x)                                 (((x) & 0x1 ) << GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_CLEAR                                  (~GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_USB_TEST_CLK_CTRL__PLL_SWITCH_RESET                                  0x0

/* Field SWITCH definitions */
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_POS                                        2
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_WIDTH                                      1
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_MASK                                       (0x1 << GLOBAL_USB_TEST_CLK_CTRL__SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_SET(x)                                     (((x) & 0x1 ) << GLOBAL_USB_TEST_CLK_CTRL__SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_CLEAR                                      (~GLOBAL_USB_TEST_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_USB_TEST_CLK_CTRL__SWITCH_RESET                                      0x1

/* Field D3SWITCH definitions */
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_POS                                      3
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_WIDTH                                    1
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_MASK                                     (0x1 << GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_CLEAR                                    (~GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_USB_TEST_CLK_CTRL__D3SWITCH_RESET                                    0x0

/* Field SEL definitions */
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_POS                                           4
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_WIDTH                                         3
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_MASK                                          (0x7 << GLOBAL_USB_TEST_CLK_CTRL__SEL_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_SET(x)                                        (((x) & 0x7 ) << GLOBAL_USB_TEST_CLK_CTRL__SEL_POS)
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_CLEAR                                         (~GLOBAL_USB_TEST_CLK_CTRL__SEL_MASK)
#define GLOBAL_USB_TEST_CLK_CTRL__SEL_RESET                                         0x2


/* Register PERIF_TEST_CLK480M_GRP0_CTRL*/
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL_OFFSET                                  0x778
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL_RESET                                   0x10

/* Fields for register PERIF_TEST_CLK480M_GRP0_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SWITCH_RESET                           0x0

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP0_CTRL__SEL_RESET                              0x1


/* Register PERIF_TEST_CLK480M_GRP1_CTRL*/
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL_OFFSET                                  0x77C
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL_RESET                                   0x10

/* Fields for register PERIF_TEST_CLK480M_GRP1_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SWITCH_RESET                           0x0

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP1_CTRL__SEL_RESET                              0x1


/* Register PERIF_TEST_CLK480M_GRP2_CTRL*/
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL_OFFSET                                  0x780
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL_RESET                                   0x10

/* Fields for register PERIF_TEST_CLK480M_GRP2_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SWITCH_RESET                           0x0

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK480M_GRP2_CTRL__SEL_RESET                              0x1


/* Register PERIF_TEST_CLK100M_GRP0_CTRL*/
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL_OFFSET                                  0x784
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL_RESET                                   0x24

/* Fields for register PERIF_TEST_CLK100M_GRP0_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SWITCH_RESET                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP0_CTRL__SEL_RESET                              0x2


/* Register PERIF_TEST_CLK100M_GRP1_CTRL*/
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL_OFFSET                                  0x788
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL_RESET                                   0x24

/* Fields for register PERIF_TEST_CLK100M_GRP1_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SWITCH_RESET                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP1_CTRL__SEL_RESET                              0x2


/* Register PERIF_TEST_CLK100M_GRP2_CTRL*/
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL_OFFSET                                  0x78C
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL_RESET                                   0x24

/* Fields for register PERIF_TEST_CLK100M_GRP2_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SWITCH_RESET                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP2_CTRL__SEL_RESET                              0x2


/* Register PERIF_TEST_CLK100M_GRP3_CTRL*/
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL_OFFSET                                  0x790
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL_RESET                                   0x24

/* Fields for register PERIF_TEST_CLK100M_GRP3_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SWITCH_RESET                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP3_CTRL__SEL_RESET                              0x2


/* Register PERIF_TEST_CLK100M_GRP4_CTRL*/
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL_OFFSET                                  0x794
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL_SIZE                                    32
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL_RESET                                   0x24

/* Fields for register PERIF_TEST_CLK100M_GRP4_CTRL */

/* Field EN definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_POS                                 0
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_WIDTH                               1
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_MASK                                (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_CLEAR                               (~GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_POS                             2
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_CLEAR                           (~GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SWITCH_RESET                           0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_POS                           3
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_POS                                4
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_WIDTH                              3
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_MASK                               (0x7 << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_POS)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_CLEAR                              (~GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_MASK)
#define GLOBAL_PERIF_TEST_CLK100M_GRP4_CTRL__SEL_RESET                              0x2


/* Register IMG_TEST_CLK150M_GRP0_CTRL*/
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL_OFFSET                                    0x798
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL_SIZE                                      32
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL_RESET                                     0x1c

/* Fields for register IMG_TEST_CLK150M_GRP0_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_POS                                   0
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_WIDTH                                 1
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_MASK                                  (0x1 << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_SET(x)                                (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_CLEAR                                 (~GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_MASK)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__EN_RESET                                 0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_POS                           1
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_WIDTH                         1
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_MASK                          (0x1 << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_CLEAR                         (~GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__PLL_SWITCH_RESET                         0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_POS                               2
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_WIDTH                             1
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_MASK                              (0x1 << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_SET(x)                            (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_CLEAR                             (~GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SWITCH_RESET                             0x1

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_POS                             3
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_WIDTH                           1
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_MASK                            (0x1 << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_CLEAR                           (~GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__D3SWITCH_RESET                           0x1

/* Field SEL definitions */
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_POS                                  4
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_WIDTH                                3
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_MASK                                 (0x7 << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_SET(x)                               (((x) & 0x7 ) << GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_CLEAR                                (~GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_MASK)
#define GLOBAL_IMG_TEST_CLK150M_GRP0_CTRL__SEL_RESET                                0x1


/* Register IMG_TEST_CLK312P5M_GRP0_CTRL*/
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL_OFFSET                                  0x79C
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL_SIZE                                    32
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL_RESET                                   0x10

/* Fields for register IMG_TEST_CLK312P5M_GRP0_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_POS                                 0
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_WIDTH                               1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_MASK                                (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_CLEAR                               (~GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_POS                             2
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_CLEAR                           (~GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SWITCH_RESET                           0x0

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_POS                           3
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_POS                                4
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_WIDTH                              3
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_MASK                               (0x7 << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_CLEAR                              (~GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP0_CTRL__SEL_RESET                              0x1


/* Register IMG_TEST_CLK312P5M_GRP1_CTRL*/
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL_OFFSET                                  0x7A0
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL_SIZE                                    32
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL_RESET                                   0x10

/* Fields for register IMG_TEST_CLK312P5M_GRP1_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_POS                                 0
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_WIDTH                               1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_MASK                                (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_SET(x)                              (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_CLEAR                               (~GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__EN_RESET                               0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_POS                         1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_WIDTH                       1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_MASK                        (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_SET(x)                      (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_CLEAR                       (~GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__PLL_SWITCH_RESET                       0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_POS                             2
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_WIDTH                           1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_MASK                            (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_CLEAR                           (~GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SWITCH_RESET                           0x0

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_POS                           3
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_WIDTH                         1
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_MASK                          (0x1 << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_CLEAR                         (~GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__D3SWITCH_RESET                         0x0

/* Field SEL definitions */
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_POS                                4
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_WIDTH                              3
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_MASK                               (0x7 << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_CLEAR                              (~GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_MASK)
#define GLOBAL_IMG_TEST_CLK312P5M_GRP1_CTRL__SEL_RESET                              0x1


/* Register IMG_TEST_CLK400M_GRP0_CTRL*/
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL_OFFSET                                    0x7A4
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL_SIZE                                      32
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL_RESET                                     0x10

/* Fields for register IMG_TEST_CLK400M_GRP0_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_POS                                   0
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_WIDTH                                 1
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_MASK                                  (0x1 << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_SET(x)                                (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_CLEAR                                 (~GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_MASK)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__EN_RESET                                 0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_POS                           1
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_WIDTH                         1
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_MASK                          (0x1 << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_SET(x)                        (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_CLEAR                         (~GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__PLL_SWITCH_RESET                         0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_POS                               2
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_WIDTH                             1
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_MASK                              (0x1 << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_SET(x)                            (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_CLEAR                             (~GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SWITCH_RESET                             0x0

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_POS                             3
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_WIDTH                           1
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_MASK                            (0x1 << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_SET(x)                          (((x) & 0x1 ) << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_CLEAR                           (~GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__D3SWITCH_RESET                           0x0

/* Field SEL definitions */
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_POS                                  4
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_WIDTH                                3
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_MASK                                 (0x7 << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_SET(x)                               (((x) & 0x7 ) << GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_POS)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_CLEAR                                (~GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_MASK)
#define GLOBAL_IMG_TEST_CLK400M_GRP0_CTRL__SEL_RESET                                0x1


/* Register PVT_HS_CLK_CTRL*/
#define GLOBAL_PVT_HS_CLK_CTRL_OFFSET                                               0x7A8
#define GLOBAL_PVT_HS_CLK_CTRL_SIZE                                                 32
#define GLOBAL_PVT_HS_CLK_CTRL_RESET                                                0x1c

/* Fields for register PVT_HS_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_PVT_HS_CLK_CTRL__EN_POS                                              0
#define GLOBAL_PVT_HS_CLK_CTRL__EN_WIDTH                                            1
#define GLOBAL_PVT_HS_CLK_CTRL__EN_MASK                                             (0x1 << GLOBAL_PVT_HS_CLK_CTRL__EN_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__EN_SET(x)                                           (((x) & 0x1 ) << GLOBAL_PVT_HS_CLK_CTRL__EN_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__EN_CLEAR                                            (~GLOBAL_PVT_HS_CLK_CTRL__EN_MASK)
#define GLOBAL_PVT_HS_CLK_CTRL__EN_RESET                                            0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_POS                                      1
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_WIDTH                                    1
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_MASK                                     (0x1 << GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_SET(x)                                   (((x) & 0x1 ) << GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_CLEAR                                    (~GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_PVT_HS_CLK_CTRL__PLL_SWITCH_RESET                                    0x0

/* Field SWITCH definitions */
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_POS                                          2
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_WIDTH                                        1
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_MASK                                         (0x1 << GLOBAL_PVT_HS_CLK_CTRL__SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PVT_HS_CLK_CTRL__SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_CLEAR                                        (~GLOBAL_PVT_HS_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_PVT_HS_CLK_CTRL__SWITCH_RESET                                        0x1

/* Field D3SWITCH definitions */
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_POS                                        3
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_WIDTH                                      1
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_MASK                                       (0x1 << GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_SET(x)                                     (((x) & 0x1 ) << GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_CLEAR                                      (~GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_PVT_HS_CLK_CTRL__D3SWITCH_RESET                                      0x1

/* Field SEL definitions */
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_POS                                             4
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_WIDTH                                           3
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_MASK                                            (0x7 << GLOBAL_PVT_HS_CLK_CTRL__SEL_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_SET(x)                                          (((x) & 0x7 ) << GLOBAL_PVT_HS_CLK_CTRL__SEL_POS)
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_CLEAR                                           (~GLOBAL_PVT_HS_CLK_CTRL__SEL_MASK)
#define GLOBAL_PVT_HS_CLK_CTRL__SEL_RESET                                           0x1


/* Register CALIB_CLK_CTRL*/
#define GLOBAL_CALIB_CLK_CTRL_OFFSET                                                0x7AC
#define GLOBAL_CALIB_CLK_CTRL_SIZE                                                  32
#define GLOBAL_CALIB_CLK_CTRL_RESET                                                 0x10

/* Fields for register CALIB_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_CALIB_CLK_CTRL__EN_POS                                               0
#define GLOBAL_CALIB_CLK_CTRL__EN_WIDTH                                             1
#define GLOBAL_CALIB_CLK_CTRL__EN_MASK                                              (0x1 << GLOBAL_CALIB_CLK_CTRL__EN_POS)
#define GLOBAL_CALIB_CLK_CTRL__EN_SET(x)                                            (((x) & 0x1 ) << GLOBAL_CALIB_CLK_CTRL__EN_POS)
#define GLOBAL_CALIB_CLK_CTRL__EN_CLEAR                                             (~GLOBAL_CALIB_CLK_CTRL__EN_MASK)
#define GLOBAL_CALIB_CLK_CTRL__EN_RESET                                             0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_POS                                       1
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_WIDTH                                     1
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_MASK                                      (0x1 << GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_CLEAR                                     (~GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_CALIB_CLK_CTRL__PLL_SWITCH_RESET                                     0x0

/* Field SWITCH definitions */
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_POS                                           2
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_WIDTH                                         1
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_MASK                                          (0x1 << GLOBAL_CALIB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_SET(x)                                        (((x) & 0x1 ) << GLOBAL_CALIB_CLK_CTRL__SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_CLEAR                                         (~GLOBAL_CALIB_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_CALIB_CLK_CTRL__SWITCH_RESET                                         0x0

/* Field D3SWITCH definitions */
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_POS                                         3
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_WIDTH                                       1
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_MASK                                        (0x1 << GLOBAL_CALIB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_CALIB_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_CLEAR                                       (~GLOBAL_CALIB_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_CALIB_CLK_CTRL__D3SWITCH_RESET                                       0x0

/* Field SEL definitions */
#define GLOBAL_CALIB_CLK_CTRL__SEL_POS                                              4
#define GLOBAL_CALIB_CLK_CTRL__SEL_WIDTH                                            3
#define GLOBAL_CALIB_CLK_CTRL__SEL_MASK                                             (0x7 << GLOBAL_CALIB_CLK_CTRL__SEL_POS)
#define GLOBAL_CALIB_CLK_CTRL__SEL_SET(x)                                           (((x) & 0x7 ) << GLOBAL_CALIB_CLK_CTRL__SEL_POS)
#define GLOBAL_CALIB_CLK_CTRL__SEL_CLEAR                                            (~GLOBAL_CALIB_CLK_CTRL__SEL_MASK)
#define GLOBAL_CALIB_CLK_CTRL__SEL_RESET                                            0x1


/* Register IMG_RES_CLK_CTRL*/
#define GLOBAL_IMG_RES_CLK_CTRL_OFFSET                                              0x7B0
#define GLOBAL_IMG_RES_CLK_CTRL_SIZE                                                32
#define GLOBAL_IMG_RES_CLK_CTRL_RESET                                               0x10

/* Fields for register IMG_RES_CLK_CTRL */

/* Field EN definitions */
#define GLOBAL_IMG_RES_CLK_CTRL__EN_POS                                             0
#define GLOBAL_IMG_RES_CLK_CTRL__EN_WIDTH                                           1
#define GLOBAL_IMG_RES_CLK_CTRL__EN_MASK                                            (0x1 << GLOBAL_IMG_RES_CLK_CTRL__EN_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__EN_SET(x)                                          (((x) & 0x1 ) << GLOBAL_IMG_RES_CLK_CTRL__EN_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__EN_CLEAR                                           (~GLOBAL_IMG_RES_CLK_CTRL__EN_MASK)
#define GLOBAL_IMG_RES_CLK_CTRL__EN_RESET                                           0x0

/* Field PLL_SWITCH definitions */
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_POS                                     1
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_WIDTH                                   1
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_MASK                                    (0x1 << GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_SET(x)                                  (((x) & 0x1 ) << GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_CLEAR                                   (~GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_MASK)
#define GLOBAL_IMG_RES_CLK_CTRL__PLL_SWITCH_RESET                                   0x0

/* Field SWITCH definitions */
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_POS                                         2
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_WIDTH                                       1
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_MASK                                        (0x1 << GLOBAL_IMG_RES_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_SET(x)                                      (((x) & 0x1 ) << GLOBAL_IMG_RES_CLK_CTRL__SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_CLEAR                                       (~GLOBAL_IMG_RES_CLK_CTRL__SWITCH_MASK)
#define GLOBAL_IMG_RES_CLK_CTRL__SWITCH_RESET                                       0x0

/* Field D3SWITCH definitions */
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_POS                                       3
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_WIDTH                                     1
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_MASK                                      (0x1 << GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_SET(x)                                    (((x) & 0x1 ) << GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_CLEAR                                     (~GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_MASK)
#define GLOBAL_IMG_RES_CLK_CTRL__D3SWITCH_RESET                                     0x0

/* Field SEL definitions */
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_POS                                            4
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_WIDTH                                          3
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_MASK                                           (0x7 << GLOBAL_IMG_RES_CLK_CTRL__SEL_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_SET(x)                                         (((x) & 0x7 ) << GLOBAL_IMG_RES_CLK_CTRL__SEL_POS)
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_CLEAR                                          (~GLOBAL_IMG_RES_CLK_CTRL__SEL_MASK)
#define GLOBAL_IMG_RES_CLK_CTRL__SEL_RESET                                          0x1


/* Register I2S_CTRL*/
#define GLOBAL_I2S_CTRL_OFFSET                                                      0x7B4
#define GLOBAL_I2S_CTRL_SIZE                                                        32
#define GLOBAL_I2S_CTRL_RESET                                                       0x0

/* Fields for register I2S_CTRL */

/* Field TX_ENABLE definitions */
#define GLOBAL_I2S_CTRL__TX_ENABLE_POS                                              0
#define GLOBAL_I2S_CTRL__TX_ENABLE_WIDTH                                            1
#define GLOBAL_I2S_CTRL__TX_ENABLE_MASK                                             (0x1 << GLOBAL_I2S_CTRL__TX_ENABLE_POS)
#define GLOBAL_I2S_CTRL__TX_ENABLE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2S_CTRL__TX_ENABLE_POS)
#define GLOBAL_I2S_CTRL__TX_ENABLE_CLEAR                                            (~GLOBAL_I2S_CTRL__TX_ENABLE_MASK)
#define GLOBAL_I2S_CTRL__TX_ENABLE_RESET                                            0x0

/* Field RX_ENABLE definitions */
#define GLOBAL_I2S_CTRL__RX_ENABLE_POS                                              1
#define GLOBAL_I2S_CTRL__RX_ENABLE_WIDTH                                            1
#define GLOBAL_I2S_CTRL__RX_ENABLE_MASK                                             (0x1 << GLOBAL_I2S_CTRL__RX_ENABLE_POS)
#define GLOBAL_I2S_CTRL__RX_ENABLE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2S_CTRL__RX_ENABLE_POS)
#define GLOBAL_I2S_CTRL__RX_ENABLE_CLEAR                                            (~GLOBAL_I2S_CTRL__RX_ENABLE_MASK)
#define GLOBAL_I2S_CTRL__RX_ENABLE_RESET                                            0x0

/* Field TX_POL definitions */
#define GLOBAL_I2S_CTRL__TX_POL_POS                                                 2
#define GLOBAL_I2S_CTRL__TX_POL_WIDTH                                               1
#define GLOBAL_I2S_CTRL__TX_POL_MASK                                                (0x1 << GLOBAL_I2S_CTRL__TX_POL_POS)
#define GLOBAL_I2S_CTRL__TX_POL_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_CTRL__TX_POL_POS)
#define GLOBAL_I2S_CTRL__TX_POL_CLEAR                                               (~GLOBAL_I2S_CTRL__TX_POL_MASK)
#define GLOBAL_I2S_CTRL__TX_POL_RESET                                               0x0

/* Field RX_POL definitions */
#define GLOBAL_I2S_CTRL__RX_POL_POS                                                 3
#define GLOBAL_I2S_CTRL__RX_POL_WIDTH                                               1
#define GLOBAL_I2S_CTRL__RX_POL_MASK                                                (0x1 << GLOBAL_I2S_CTRL__RX_POL_POS)
#define GLOBAL_I2S_CTRL__RX_POL_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_CTRL__RX_POL_POS)
#define GLOBAL_I2S_CTRL__RX_POL_CLEAR                                               (~GLOBAL_I2S_CTRL__RX_POL_MASK)
#define GLOBAL_I2S_CTRL__RX_POL_RESET                                               0x0

/* Field TX_LRCK_POL definitions */
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_POS                                            4
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_WIDTH                                          1
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_MASK                                           (0x1 << GLOBAL_I2S_CTRL__TX_LRCK_POL_POS)
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_SET(x)                                         (((x) & 0x1 ) << GLOBAL_I2S_CTRL__TX_LRCK_POL_POS)
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_CLEAR                                          (~GLOBAL_I2S_CTRL__TX_LRCK_POL_MASK)
#define GLOBAL_I2S_CTRL__TX_LRCK_POL_RESET                                          0x0

/* Field RX_BCLK_RST definitions */
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_POS                                            5
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_WIDTH                                          1
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_MASK                                           (0x1 << GLOBAL_I2S_CTRL__RX_BCLK_RST_POS)
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_SET(x)                                         (((x) & 0x1 ) << GLOBAL_I2S_CTRL__RX_BCLK_RST_POS)
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_CLEAR                                          (~GLOBAL_I2S_CTRL__RX_BCLK_RST_MASK)
#define GLOBAL_I2S_CTRL__RX_BCLK_RST_RESET                                          0x0

/* Field TX_BCLK_RST definitions */
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_POS                                            6
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_WIDTH                                          1
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_MASK                                           (0x1 << GLOBAL_I2S_CTRL__TX_BCLK_RST_POS)
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_SET(x)                                         (((x) & 0x1 ) << GLOBAL_I2S_CTRL__TX_BCLK_RST_POS)
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_CLEAR                                          (~GLOBAL_I2S_CTRL__TX_BCLK_RST_MASK)
#define GLOBAL_I2S_CTRL__TX_BCLK_RST_RESET                                          0x0


/* Register SWIRE_CTRL*/
#define GLOBAL_SWIRE_CTRL_OFFSET                                                    0x7B8
#define GLOBAL_SWIRE_CTRL_SIZE                                                      32
#define GLOBAL_SWIRE_CTRL_RESET                                                     0x800000

/* Fields for register SWIRE_CTRL */

/* Field CLK_PAD_GPIO_SEL definitions */
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_POS                                     0
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_WIDTH                                   1
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_MASK                                    (0x1 << GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_SET(x)                                  (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_CLEAR                                   (~GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_MASK)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_GPIO_SEL_RESET                                   0x0

/* Field DAT_PAD_GPIO_SEL definitions */
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_POS                                     1
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_WIDTH                                   1
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_MASK                                    (0x1 << GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_SET(x)                                  (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_CLEAR                                   (~GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_MASK)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_GPIO_SEL_RESET                                   0x0

/* Field CLK_PAD_CNTL_OVERRIDE definitions */
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_POS                                2
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_WIDTH                              1
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_MASK                               (0x1 << GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_SET(x)                             (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_CLEAR                              (~GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_MASK)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_OVERRIDE_RESET                              0x0

/* Field DAT_PAD_CNTL_OVERRIDE definitions */
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_POS                                3
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_WIDTH                              1
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_MASK                               (0x1 << GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_SET(x)                             (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_CLEAR                              (~GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_MASK)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_OVERRIDE_RESET                              0x0

/* Field CLK_PAD_CNTL definitions */
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_POS                                         4
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_WIDTH                                       8
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_MASK                                        (0xff << GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_SET(x)                                      (((x) & 0xff ) << GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_CLEAR                                       (~GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_MASK)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_CNTL_RESET                                       0x0

/* Field DAT_PAD_CNTL definitions */
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_POS                                         12
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_WIDTH                                       8
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_MASK                                        (0xff << GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_SET(x)                                      (((x) & 0xff ) << GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_CLEAR                                       (~GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_MASK)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_CNTL_RESET                                       0x0

/* Field PHY_DLY_CTRL definitions */
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_POS                                         20
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_WIDTH                                       2
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_MASK                                        (0x3 << GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_POS)
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_SET(x)                                      (((x) & 0x3 ) << GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_POS)
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_CLEAR                                       (~GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_MASK)
#define GLOBAL_SWIRE_CTRL__PHY_DLY_CTRL_RESET                                       0x0

/* Field SWIRE_POR_RESETN definitions */
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_POS                                     22
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_WIDTH                                   1
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_MASK                                    (0x1 << GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_POS)
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_POS)
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_CLEAR                                   (~GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_MASK)
#define GLOBAL_SWIRE_CTRL__SWIRE_POR_RESETN_RESET                                   0x0

/* Field SWIRE_POWER_DOWN definitions */
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_POS                                     23
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_WIDTH                                   1
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_MASK                                    (0x1 << GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_POS)
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_POS)
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_CLEAR                                   (~GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_MASK)
#define GLOBAL_SWIRE_CTRL__SWIRE_POWER_DOWN_RESET                                   0x1

/* Field CLK_PAD_I2C1_MS_SEL definitions */
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_POS                                  24
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_WIDTH                                1
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_MASK                                 (0x1 << GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_SET(x)                               (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_POS)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_CLEAR                                (~GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_MASK)
#define GLOBAL_SWIRE_CTRL__CLK_PAD_I2C1_MS_SEL_RESET                                0x0

/* Field DAT_PAD_I2C1_MS_SEL definitions */
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_POS                                  25
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_WIDTH                                1
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_MASK                                 (0x1 << GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_SET(x)                               (((x) & 0x1 ) << GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_POS)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_CLEAR                                (~GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_MASK)
#define GLOBAL_SWIRE_CTRL__DAT_PAD_I2C1_MS_SEL_RESET                                0x0


/* Register PERIF_PHY_DBG_CTRL*/
#define GLOBAL_PERIF_PHY_DBG_CTRL_OFFSET                                            0xA00
#define GLOBAL_PERIF_PHY_DBG_CTRL_SIZE                                              32
#define GLOBAL_PERIF_PHY_DBG_CTRL_RESET                                             0x0

/* Fields for register PERIF_PHY_DBG_CTRL */

/* Field PERIF_DBG_SEL definitions */
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_POS                                0
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_WIDTH                              3
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_MASK                               (0x7 << GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_POS)
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_SET(x)                             (((x) & 0x7 ) << GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_POS)
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_CLEAR                              (~GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_MASK)
#define GLOBAL_PERIF_PHY_DBG_CTRL__PERIF_DBG_SEL_RESET                              0x0


/* Register PERIF_UART_PORT_CTRL*/
#define GLOBAL_PERIF_UART_PORT_CTRL_OFFSET                                          0xA04
#define GLOBAL_PERIF_UART_PORT_CTRL_SIZE                                            32
#define GLOBAL_PERIF_UART_PORT_CTRL_RESET                                           0x0

/* Fields for register PERIF_UART_PORT_CTRL */

/* Field UART0_RX_SEL definitions */
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_POS                               0
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_WIDTH                             2
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_MASK                              (0x3 << GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_POS)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_SET(x)                            (((x) & 0x3 ) << GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_POS)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_CLEAR                             (~GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_MASK)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART0_RX_SEL_RESET                             0x0

/* Field UART1_RX_SEL definitions */
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_POS                               2
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_WIDTH                             1
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_MASK                              (0x1 << GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_POS)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_POS)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_CLEAR                             (~GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_MASK)
#define GLOBAL_PERIF_UART_PORT_CTRL__UART1_RX_SEL_RESET                             0x0


/* Register PERIF_SPI_PORT_CTRL*/
#define GLOBAL_PERIF_SPI_PORT_CTRL_OFFSET                                           0xA08
#define GLOBAL_PERIF_SPI_PORT_CTRL_SIZE                                             32
#define GLOBAL_PERIF_SPI_PORT_CTRL_RESET                                            0x0

/* Fields for register PERIF_SPI_PORT_CTRL */

/* Field SPI_SLV_CLK_SEL definitions */
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_POS                             0
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_WIDTH                           1
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_MASK                            (0x1 << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_CLEAR                           (~GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_MASK)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CLK_SEL_RESET                           0x0

/* Field SPI_SLV_CS_SEL definitions */
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_POS                              1
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_WIDTH                            1
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_MASK                             (0x1 << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_SET(x)                           (((x) & 0x1 ) << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_CLEAR                            (~GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_MASK)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_CS_SEL_RESET                            0x0

/* Field SPI_SLV_MOSI_SEL definitions */
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_POS                            2
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_WIDTH                          1
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_MASK                           (0x1 << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_SET(x)                         (((x) & 0x1 ) << GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_POS)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_CLEAR                          (~GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_MASK)
#define GLOBAL_PERIF_SPI_PORT_CTRL__SPI_SLV_MOSI_SEL_RESET                          0x0


/* Register PERIF_DM_PORT_CTRL*/
#define GLOBAL_PERIF_DM_PORT_CTRL_OFFSET                                            0xA0C
#define GLOBAL_PERIF_DM_PORT_CTRL_SIZE                                              32
#define GLOBAL_PERIF_DM_PORT_CTRL_RESET                                             0x0

/* Fields for register PERIF_DM_PORT_CTRL */

/* Field DM0_CLK_SEL definitions */
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_POS                                  0
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_WIDTH                                2
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_MASK                                 (0x3 << GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_SET(x)                               (((x) & 0x3 ) << GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_CLEAR                                (~GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_MASK)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_CLK_SEL_RESET                                0x0

/* Field DM0_DATA_SEL definitions */
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_POS                                 2
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_WIDTH                               2
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_MASK                                (0x3 << GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_SET(x)                              (((x) & 0x3 ) << GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_CLEAR                               (~GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_MASK)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM0_DATA_SEL_RESET                               0x0

/* Field DM1_CLK_SEL definitions */
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_POS                                  4
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_WIDTH                                1
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_MASK                                 (0x1 << GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_SET(x)                               (((x) & 0x1 ) << GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_CLEAR                                (~GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_MASK)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_CLK_SEL_RESET                                0x0

/* Field DM1_DATA_SEL definitions */
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_POS                                 5
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_WIDTH                               1
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_MASK                                (0x1 << GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_POS)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_CLEAR                               (~GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_MASK)
#define GLOBAL_PERIF_DM_PORT_CTRL__DM1_DATA_SEL_RESET                               0x0


/* Register PERIF_JTAG_PORT_CTRL*/
#define GLOBAL_PERIF_JTAG_PORT_CTRL_OFFSET                                          0xA10
#define GLOBAL_PERIF_JTAG_PORT_CTRL_SIZE                                            32
#define GLOBAL_PERIF_JTAG_PORT_CTRL_RESET                                           0x0

/* Fields for register PERIF_JTAG_PORT_CTRL */

/* Field JTAG_TDO_SEL definitions */
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_POS                               0
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_WIDTH                             1
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_MASK                              (0x1 << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_CLEAR                             (~GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_MASK)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDO_SEL_RESET                             0x0

/* Field JTAG_TDI_SEL definitions */
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_POS                               1
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_WIDTH                             1
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_MASK                              (0x1 << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_CLEAR                             (~GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_MASK)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TDI_SEL_RESET                             0x0

/* Field JTAG_TRSTN_SEL definitions */
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_POS                             2
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_WIDTH                           1
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_MASK                            (0x1 << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_POS)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_CLEAR                           (~GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_MASK)
#define GLOBAL_PERIF_JTAG_PORT_CTRL__JTAG_TRSTN_SEL_RESET                           0x0


/* Register PERIF_CIU_PORT_CTRL*/
#define GLOBAL_PERIF_CIU_PORT_CTRL_OFFSET                                           0xA14
#define GLOBAL_PERIF_CIU_PORT_CTRL_SIZE                                             32
#define GLOBAL_PERIF_CIU_PORT_CTRL_RESET                                            0x0

/* Fields for register PERIF_CIU_PORT_CTRL */

/* Field CIU_VSYNC_SEL definitions */
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_POS                               0
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_WIDTH                             1
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_MASK                              (0x1 << GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_POS)
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_POS)
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_CLEAR                             (~GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_MASK)
#define GLOBAL_PERIF_CIU_PORT_CTRL__CIU_VSYNC_SEL_RESET                             0x0


/* Register PERIF_I2C_PORT_CTRL*/
#define GLOBAL_PERIF_I2C_PORT_CTRL_OFFSET                                           0xA18
#define GLOBAL_PERIF_I2C_PORT_CTRL_SIZE                                             32
#define GLOBAL_PERIF_I2C_PORT_CTRL_RESET                                            0x0

/* Fields for register PERIF_I2C_PORT_CTRL */

/* Field I2C1_MS_SCL_SEL definitions */
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_POS                             0
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_WIDTH                           1
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_MASK                            (0x1 << GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_POS)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_POS)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_CLEAR                           (~GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_MASK)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SCL_SEL_RESET                           0x0

/* Field I2C1_MS_SDA_SEL definitions */
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_POS                             1
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_WIDTH                           1
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_MASK                            (0x1 << GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_POS)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_SET(x)                          (((x) & 0x1 ) << GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_POS)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_CLEAR                           (~GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_MASK)
#define GLOBAL_PERIF_I2C_PORT_CTRL__I2C1_MS_SDA_SEL_RESET                           0x0


/* Register PERIF_I3C0_CTRL0*/
#define GLOBAL_PERIF_I3C0_CTRL0_OFFSET                                              0xA1C
#define GLOBAL_PERIF_I3C0_CTRL0_SIZE                                                32
#define GLOBAL_PERIF_I3C0_CTRL0_RESET                                               0x0

/* Fields for register PERIF_I3C0_CTRL0 */

/* Field MODE_I2C definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_POS                                       0
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_WIDTH                                     1
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_MASK                                      (0x1 << GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_CLEAR                                     (~GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__MODE_I2C_RESET                                     0x0

/* Field ACT_MODE definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_POS                                       1
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_WIDTH                                     2
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_MASK                                      (0x3 << GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_SET(x)                                    (((x) & 0x3 ) << GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_CLEAR                                     (~GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__ACT_MODE_RESET                                     0x0

/* Field PENDING_INT definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_POS                                    3
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_WIDTH                                  4
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_MASK                                   (0xf << GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_SET(x)                                 (((x) & 0xf ) << GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_CLEAR                                  (~GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__PENDING_INT_RESET                                  0x0

/* Field INST_ID definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_POS                                        7
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_WIDTH                                      4
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_MASK                                       (0xf << GLOBAL_PERIF_I3C0_CTRL0__INST_ID_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_SET(x)                                     (((x) & 0xf ) << GLOBAL_PERIF_I3C0_CTRL0__INST_ID_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_CLEAR                                      (~GLOBAL_PERIF_I3C0_CTRL0__INST_ID_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__INST_ID_RESET                                      0x0

/* Field SCL_PU_FROM_CTRL definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_POS                               11
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_WIDTH                             1
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_MASK                              (0x1 << GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_CLEAR                             (~GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__SCL_PU_FROM_CTRL_RESET                             0x0

/* Field SDA_PU_FROM_CTRL definitions */
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_POS                               12
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_WIDTH                             1
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_MASK                              (0x1 << GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_CLEAR                             (~GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_MASK)
#define GLOBAL_PERIF_I3C0_CTRL0__SDA_PU_FROM_CTRL_RESET                             0x0


/* Register PERIF_I3C0_STATIC_ADDR*/
#define GLOBAL_PERIF_I3C0_STATIC_ADDR_OFFSET                                        0xA20
#define GLOBAL_PERIF_I3C0_STATIC_ADDR_SIZE                                          32
#define GLOBAL_PERIF_I3C0_STATIC_ADDR_RESET                                         0x0

/* Fields for register PERIF_I3C0_STATIC_ADDR */

/* Field EN definitions */
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_POS                                       0
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_WIDTH                                     1
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_MASK                                      (0x1 << GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_POS)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_POS)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_CLEAR                                     (~GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_MASK)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__EN_RESET                                     0x0

/* Field ADDR definitions */
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_POS                                     1
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_WIDTH                                   7
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_MASK                                    (0x7f << GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_POS)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_SET(x)                                  (((x) & 0x7f ) << GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_POS)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_CLEAR                                   (~GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_MASK)
#define GLOBAL_PERIF_I3C0_STATIC_ADDR__ADDR_RESET                                   0x0


/* Register PERIF_I3C0_CTRL1*/
#define GLOBAL_PERIF_I3C0_CTRL1_OFFSET                                              0xA24
#define GLOBAL_PERIF_I3C0_CTRL1_SIZE                                                32
#define GLOBAL_PERIF_I3C0_CTRL1_RESET                                               0x0

/* Fields for register PERIF_I3C0_CTRL1 */

/* Field SLV_MAX_RD_SPEED definitions */
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_POS                               0
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_WIDTH                             3
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_MASK                              (0x7 << GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_SET(x)                            (((x) & 0x7 ) << GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_CLEAR                             (~GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_MASK)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_RD_SPEED_RESET                             0x0

/* Field SLV_MAX_WR_SPEED definitions */
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_POS                               3
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_WIDTH                             3
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_MASK                              (0x7 << GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_SET(x)                            (((x) & 0x7 ) << GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_CLEAR                             (~GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_MASK)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_MAX_WR_SPEED_RESET                             0x0

/* Field SLV_CLK_DATA_TURN_TIME definitions */
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_POS                         6
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_WIDTH                       3
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_MASK                        (0x7 << GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_SET(x)                      (((x) & 0x7 ) << GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_CLEAR                       (~GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_MASK)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_CLK_DATA_TURN_TIME_RESET                       0x0

/* Field SLV_DCR definitions */
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_POS                                        9
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_WIDTH                                      8
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_MASK                                       (0xff << GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_SET(x)                                     (((x) & 0xff ) << GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_POS)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_CLEAR                                      (~GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_MASK)
#define GLOBAL_PERIF_I3C0_CTRL1__SLV_DCR_RESET                                      0x0


/* Register PERIF_I3C0_CTRL2*/
#define GLOBAL_PERIF_I3C0_CTRL2_OFFSET                                              0xA28
#define GLOBAL_PERIF_I3C0_CTRL2_SIZE                                                32
#define GLOBAL_PERIF_I3C0_CTRL2_RESET                                               0x0

/* Fields for register PERIF_I3C0_CTRL2 */

/* Field SLV_PID definitions */
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_POS                                        0
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_WIDTH                                      32
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_MASK                                       (0xffffffff << GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_POS)
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_SET(x)                                     (((x) & 0xffffffff ) << GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_POS)
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_CLEAR                                      (~GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_MASK)
#define GLOBAL_PERIF_I3C0_CTRL2__SLV_PID_RESET                                      0x0


/* Register PERIF_I3C0_CTRL3*/
#define GLOBAL_PERIF_I3C0_CTRL3_OFFSET                                              0xA2C
#define GLOBAL_PERIF_I3C0_CTRL3_SIZE                                                32
#define GLOBAL_PERIF_I3C0_CTRL3_RESET                                               0x0

/* Fields for register PERIF_I3C0_CTRL3 */

/* Field SLV_PID definitions */
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_POS                                        0
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_WIDTH                                      16
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_MASK                                       (0xffff << GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_POS)
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_SET(x)                                     (((x) & 0xffff ) << GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_POS)
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_CLEAR                                      (~GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_MASK)
#define GLOBAL_PERIF_I3C0_CTRL3__SLV_PID_RESET                                      0x0


/* Register PERIF_I3C0_STS*/
#define GLOBAL_PERIF_I3C0_STS_OFFSET                                                0xA30
#define GLOBAL_PERIF_I3C0_STS_SIZE                                                  32
#define GLOBAL_PERIF_I3C0_STS_RESET                                                 0x0

/* Fields for register PERIF_I3C0_STS */

/* Field LEGACY_I2C_XFR definitions */
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_POS                                   0
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_WIDTH                                 1
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_MASK                                  (0x1 << GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_POS)
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_SET(x)                                (((x) & 0x1 ) << GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_POS)
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_CLEAR                                 (~GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_MASK)
#define GLOBAL_PERIF_I3C0_STS__LEGACY_I2C_XFR_RESET                                 0x0


/* Register PERIF_I3C0_DEBUG_PORT_REG0*/
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0_OFFSET                                    0xA34
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0_SIZE                                      32
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0_RESET                                     0x0

/* Fields for register PERIF_I3C0_DEBUG_PORT_REG0 */

/* Field DEBUG_PORT definitions */
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_POS                           0
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_WIDTH                         32
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_MASK                          (0xffffffff << GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_SET(x)                        (((x) & 0xffffffff ) << GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_CLEAR                         (~GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_MASK)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG0__DEBUG_PORT_RESET                         0x0


/* Register PERIF_I3C0_DEBUG_PORT_REG1*/
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1_OFFSET                                    0xA38
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1_SIZE                                      32
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1_RESET                                     0x0

/* Fields for register PERIF_I3C0_DEBUG_PORT_REG1 */

/* Field DEBUG_PORT definitions */
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_POS                           0
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_WIDTH                         23
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_MASK                          (0x7fffff << GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_SET(x)                        (((x) & 0x7fffff ) << GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_CLEAR                         (~GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_MASK)
#define GLOBAL_PERIF_I3C0_DEBUG_PORT_REG1__DEBUG_PORT_RESET                         0x0


/* Register PERIF_I3C1_CTRL0*/
#define GLOBAL_PERIF_I3C1_CTRL0_OFFSET                                              0xA3C
#define GLOBAL_PERIF_I3C1_CTRL0_SIZE                                                32
#define GLOBAL_PERIF_I3C1_CTRL0_RESET                                               0x0

/* Fields for register PERIF_I3C1_CTRL0 */

/* Field MODE_I2C definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_POS                                       0
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_WIDTH                                     1
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_MASK                                      (0x1 << GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_CLEAR                                     (~GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__MODE_I2C_RESET                                     0x0

/* Field ACT_MODE definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_POS                                       1
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_WIDTH                                     2
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_MASK                                      (0x3 << GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_SET(x)                                    (((x) & 0x3 ) << GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_CLEAR                                     (~GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__ACT_MODE_RESET                                     0x0

/* Field PENDING_INT definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_POS                                    3
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_WIDTH                                  4
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_MASK                                   (0xf << GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_SET(x)                                 (((x) & 0xf ) << GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_CLEAR                                  (~GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__PENDING_INT_RESET                                  0x0

/* Field INST_ID definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_POS                                        7
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_WIDTH                                      4
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_MASK                                       (0xf << GLOBAL_PERIF_I3C1_CTRL0__INST_ID_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_SET(x)                                     (((x) & 0xf ) << GLOBAL_PERIF_I3C1_CTRL0__INST_ID_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_CLEAR                                      (~GLOBAL_PERIF_I3C1_CTRL0__INST_ID_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__INST_ID_RESET                                      0x0

/* Field SCL_PU_FROM_CTRL definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_POS                               11
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_WIDTH                             1
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_MASK                              (0x1 << GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_CLEAR                             (~GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__SCL_PU_FROM_CTRL_RESET                             0x0

/* Field SDA_PU_FROM_CTRL definitions */
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_POS                               12
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_WIDTH                             1
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_MASK                              (0x1 << GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_SET(x)                            (((x) & 0x1 ) << GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_POS)
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_CLEAR                             (~GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_MASK)
#define GLOBAL_PERIF_I3C1_CTRL0__SDA_PU_FROM_CTRL_RESET                             0x0


/* Register PERIF_I3C1_STATIC_ADDR*/
#define GLOBAL_PERIF_I3C1_STATIC_ADDR_OFFSET                                        0xA40
#define GLOBAL_PERIF_I3C1_STATIC_ADDR_SIZE                                          32
#define GLOBAL_PERIF_I3C1_STATIC_ADDR_RESET                                         0x0

/* Fields for register PERIF_I3C1_STATIC_ADDR */

/* Field EN definitions */
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_POS                                       0
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_WIDTH                                     1
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_MASK                                      (0x1 << GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_POS)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_POS)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_CLEAR                                     (~GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_MASK)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__EN_RESET                                     0x0

/* Field ADDR definitions */
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_POS                                     1
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_WIDTH                                   7
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_MASK                                    (0x7f << GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_POS)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_SET(x)                                  (((x) & 0x7f ) << GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_POS)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_CLEAR                                   (~GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_MASK)
#define GLOBAL_PERIF_I3C1_STATIC_ADDR__ADDR_RESET                                   0x0


/* Register PERIF_I3C1_CTRL1*/
#define GLOBAL_PERIF_I3C1_CTRL1_OFFSET                                              0xA44
#define GLOBAL_PERIF_I3C1_CTRL1_SIZE                                                32
#define GLOBAL_PERIF_I3C1_CTRL1_RESET                                               0x0

/* Fields for register PERIF_I3C1_CTRL1 */

/* Field SLV_MAX_RD_SPEED definitions */
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_POS                               0
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_WIDTH                             3
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_MASK                              (0x7 << GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_SET(x)                            (((x) & 0x7 ) << GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_CLEAR                             (~GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_MASK)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_RD_SPEED_RESET                             0x0

/* Field SLV_MAX_WR_SPEED definitions */
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_POS                               3
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_WIDTH                             3
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_MASK                              (0x7 << GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_SET(x)                            (((x) & 0x7 ) << GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_CLEAR                             (~GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_MASK)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_MAX_WR_SPEED_RESET                             0x0

/* Field SLV_CLK_DATA_TURN_TIME definitions */
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_POS                         6
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_WIDTH                       3
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_MASK                        (0x7 << GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_SET(x)                      (((x) & 0x7 ) << GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_CLEAR                       (~GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_MASK)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_CLK_DATA_TURN_TIME_RESET                       0x0

/* Field SLV_DCR definitions */
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_POS                                        9
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_WIDTH                                      8
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_MASK                                       (0xff << GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_SET(x)                                     (((x) & 0xff ) << GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_POS)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_CLEAR                                      (~GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_MASK)
#define GLOBAL_PERIF_I3C1_CTRL1__SLV_DCR_RESET                                      0x0


/* Register PERIF_I3C1_CTRL2*/
#define GLOBAL_PERIF_I3C1_CTRL2_OFFSET                                              0xA48
#define GLOBAL_PERIF_I3C1_CTRL2_SIZE                                                32
#define GLOBAL_PERIF_I3C1_CTRL2_RESET                                               0x0

/* Fields for register PERIF_I3C1_CTRL2 */

/* Field SLV_PID definitions */
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_POS                                        0
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_WIDTH                                      32
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_MASK                                       (0xffffffff << GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_POS)
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_SET(x)                                     (((x) & 0xffffffff ) << GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_POS)
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_CLEAR                                      (~GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_MASK)
#define GLOBAL_PERIF_I3C1_CTRL2__SLV_PID_RESET                                      0x0


/* Register PERIF_I3C1_CTRL3*/
#define GLOBAL_PERIF_I3C1_CTRL3_OFFSET                                              0xA4C
#define GLOBAL_PERIF_I3C1_CTRL3_SIZE                                                32
#define GLOBAL_PERIF_I3C1_CTRL3_RESET                                               0x0

/* Fields for register PERIF_I3C1_CTRL3 */

/* Field SLV_PID definitions */
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_POS                                        0
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_WIDTH                                      16
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_MASK                                       (0xffff << GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_POS)
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_SET(x)                                     (((x) & 0xffff ) << GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_POS)
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_CLEAR                                      (~GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_MASK)
#define GLOBAL_PERIF_I3C1_CTRL3__SLV_PID_RESET                                      0x0


/* Register PERIF_I3C1_STS*/
#define GLOBAL_PERIF_I3C1_STS_OFFSET                                                0xA50
#define GLOBAL_PERIF_I3C1_STS_SIZE                                                  32
#define GLOBAL_PERIF_I3C1_STS_RESET                                                 0x0

/* Fields for register PERIF_I3C1_STS */

/* Field LEGACY_I2C_XFR definitions */
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_POS                                   0
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_WIDTH                                 1
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_MASK                                  (0x1 << GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_POS)
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_SET(x)                                (((x) & 0x1 ) << GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_POS)
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_CLEAR                                 (~GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_MASK)
#define GLOBAL_PERIF_I3C1_STS__LEGACY_I2C_XFR_RESET                                 0x0


/* Register PERIF_I3C1_DEBUG_PORT_REG0*/
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0_OFFSET                                    0xA54
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0_SIZE                                      32
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0_RESET                                     0x0

/* Fields for register PERIF_I3C1_DEBUG_PORT_REG0 */

/* Field DEBUG_PORT definitions */
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_POS                           0
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_WIDTH                         32
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_MASK                          (0xffffffff << GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_SET(x)                        (((x) & 0xffffffff ) << GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_CLEAR                         (~GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_MASK)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG0__DEBUG_PORT_RESET                         0x0


/* Register PERIF_I3C1_DEBUG_PORT_REG1*/
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1_OFFSET                                    0xA58
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1_SIZE                                      32
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1_RESET                                     0x0

/* Fields for register PERIF_I3C1_DEBUG_PORT_REG1 */

/* Field DEBUG_PORT definitions */
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_POS                           0
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_WIDTH                         23
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_MASK                          (0x7fffff << GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_SET(x)                        (((x) & 0x7fffff ) << GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_POS)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_CLEAR                         (~GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_MASK)
#define GLOBAL_PERIF_I3C1_DEBUG_PORT_REG1__DEBUG_PORT_RESET                         0x0


/* Register PERIF_XSPI_CTRL0*/
#define GLOBAL_PERIF_XSPI_CTRL0_OFFSET                                              0xA5C
#define GLOBAL_PERIF_XSPI_CTRL0_SIZE                                                32
#define GLOBAL_PERIF_XSPI_CTRL0_RESET                                               0x0

/* Fields for register PERIF_XSPI_CTRL0 */

/* Field INHIBIT definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_POS                                        0
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_WIDTH                                      1
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_MASK                                       (0x1 << GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_SET(x)                                     (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_CLEAR                                      (~GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_RESET                                      0x0

/* Field WP_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_POS                                          1
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_WIDTH                                        1
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_MASK                                         (0x1 << GLOBAL_PERIF_XSPI_CTRL0__WP_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__WP_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_CLEAR                                        (~GLOBAL_PERIF_XSPI_CTRL0__WP_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__WP_EN_RESET                                        0x0

/* Field SW_CTRL_HW_RST definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_POS                                 2
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_WIDTH                               1
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_MASK                                (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_CLEAR                               (~GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_RESET                               0x0

/* Field RST_DQ3_ENABLE definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_POS                                 3
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_WIDTH                               1
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_MASK                                (0x1 << GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_SET(x)                              (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_CLEAR                               (~GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_RESET                               0x0

/* Field SEQ_TYPE definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_POS                                       4
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_WIDTH                                     1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_MASK                                      (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_SET(x)                                    (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_CLEAR                                     (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_RESET                                     0x0

/* Field SEQ_DATA_SWAP definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_POS                                  5
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_WIDTH                                1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_MASK                                 (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_SET(x)                               (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_CLEAR                                (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_RESET                                0x0

/* Field SEQ_CRC_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_POS                                     6
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_WIDTH                                   1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_MASK                                    (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_SET(x)                                  (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_CLEAR                                   (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_RESET                                   0x0

/* Field SEQ_CRC_OE definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_POS                                     7
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_WIDTH                                   1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_MASK                                    (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_SET(x)                                  (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_CLEAR                                   (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_RESET                                   0x0

/* Field SEQ_CRC_CHUNK_SIZE definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_POS                             8
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_WIDTH                           3
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_MASK                            (0x7 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_SET(x)                          (((x) & 0x7 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_CLEAR                           (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_RESET                           0x0

/* Field SEQ_CRC_UAL_CHUNK_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_POS                           11
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_WIDTH                         1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_MASK                          (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_CLEAR                         (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_RESET                         0x0

/* Field SEQ_CRC_UAL_CHUNK_CHK definitions */
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_POS                          12
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_WIDTH                        1
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_MASK                         (0x1 << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_SET(x)                       (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_POS)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_CLEAR                        (~GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_MASK)
#define GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_RESET                        0x0


/* Register PERIF_XSPI_CTRL1*/
#define GLOBAL_PERIF_XSPI_CTRL1_OFFSET                                              0xA60
#define GLOBAL_PERIF_XSPI_CTRL1_SIZE                                                32
#define GLOBAL_PERIF_XSPI_CTRL1_RESET                                               0x0

/* Fields for register PERIF_XSPI_CTRL1 */

/* Field IDDQ_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_POS                                        0
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_WIDTH                                      1
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_MASK                                       (0x1 << GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_SET(x)                                     (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_CLEAR                                      (~GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL1__IDDQ_EN_RESET                                      0x0

/* Field DQS_REMOD_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_POS                                   1
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_WIDTH                                 1
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_MASK                                  (0x1 << GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_SET(x)                                (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_CLEAR                                 (~GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL1__DQS_REMOD_EN_RESET                                 0x0

/* Field SDR_EDGE_ACTIVE definitions */
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_POS                                2
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_WIDTH                              1
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_MASK                               (0x1 << GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_SET(x)                             (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_CLEAR                              (~GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL1__SDR_EDGE_ACTIVE_RESET                              0x0

/* Field LAST_DATA_DROP_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_POS                              3
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_WIDTH                            1
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_MASK                             (0x1 << GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_SET(x)                           (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_CLEAR                            (~GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL1__LAST_DATA_DROP_EN_RESET                            0x0


/* Register PERIF_XSPI_CTRL2*/
#define GLOBAL_PERIF_XSPI_CTRL2_OFFSET                                              0xA64
#define GLOBAL_PERIF_XSPI_CTRL2_SIZE                                                32
#define GLOBAL_PERIF_XSPI_CTRL2_RESET                                               0x0

/* Fields for register PERIF_XSPI_CTRL2 */

/* Field READ_SEQ_PL_MB_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_POS                              0
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_WIDTH                            1
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_MASK                             (0x1 << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_SET(x)                           (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_CLEAR                            (~GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_RESET                            0x0

/* Field READ_SEQ_P1_MB_DUMMY_CNT definitions */
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_POS                       1
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_WIDTH                     6
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_MASK                      (0x3f << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_SET(x)                    (((x) & 0x3f ) << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_CLEAR                     (~GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_MASK)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_RESET                     0x0

/* Field READ_SEQ_P1_DUMMY_CNT definitions */
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_POS                          7
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_WIDTH                        6
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_MASK                         (0x3f << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_SET(x)                       (((x) & 0x3f ) << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_CLEAR                        (~GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_MASK)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_RESET                        0x0

/* Field READ_SEQ_P1_CMD_EXT_EN definitions */
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_POS                         13
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_WIDTH                       1
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_MASK                        (0x1 << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_SET(x)                      (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_CLEAR                       (~GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_MASK)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_RESET                       0x0

/* Field READ_SEQ_P1_CMD_EXT_VAL definitions */
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_POS                        14
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_WIDTH                      8
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_MASK                       (0xff << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_SET(x)                     (((x) & 0xff ) << GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_POS)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_CLEAR                      (~GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_MASK)
#define GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_RESET                      0x0


/* Register PERIF_XSPI_CTRL3*/
#define GLOBAL_PERIF_XSPI_CTRL3_OFFSET                                              0xA68
#define GLOBAL_PERIF_XSPI_CTRL3_SIZE                                                32
#define GLOBAL_PERIF_XSPI_CTRL3_RESET                                               0x0

/* Fields for register PERIF_XSPI_CTRL3 */

/* Field READ_SEQ_P1_CMD_VAL definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_POS                            0
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_WIDTH                          8
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_MASK                           (0xff << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_SET(x)                         (((x) & 0xff ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_CLEAR                          (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_RESET                          0x0

/* Field READ_SEQ_P1_CMD_IOS definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_POS                            8
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_WIDTH                          2
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_MASK                           (0x3 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_SET(x)                         (((x) & 0x3 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_CLEAR                          (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_RESET                          0x0

/* Field READ_SEQ_P1_CMD_EDGE definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_POS                           10
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_WIDTH                         1
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_MASK                          (0x1 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_SET(x)                        (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_CLEAR                         (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_RESET                         0x0

/* Field READ_SEQ_P1_ADDR_CNT definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_POS                           11
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_WIDTH                         3
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_MASK                          (0x7 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_SET(x)                        (((x) & 0x7 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_CLEAR                         (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_RESET                         0x0

/* Field READ_SEQ_P1_ADDR_IOS definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_POS                           14
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_WIDTH                         2
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_MASK                          (0x3 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_SET(x)                        (((x) & 0x3 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_CLEAR                         (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_RESET                         0x0

/* Field READ_SEQ_P1_ADDR_EDGE definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_POS                          16
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_WIDTH                        1
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_MASK                         (0x1 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_SET(x)                       (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_CLEAR                        (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_RESET                        0x0

/* Field READ_SEQ_P1_DATA_IOS definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_POS                           17
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_WIDTH                         2
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_MASK                          (0x3 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_SET(x)                        (((x) & 0x3 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_CLEAR                         (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_RESET                         0x0

/* Field READ_SEQ_P1_DATA_EDGE definitions */
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_POS                          19
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_WIDTH                        1
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_MASK                         (0x1 << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_SET(x)                       (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_POS)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_CLEAR                        (~GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_MASK)
#define GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_RESET                        0x0


/* Register PERIF_XSPI_RB_VALID_TIME*/
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME_OFFSET                                      0xA6C
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME_SIZE                                        32
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME_RESET                                       0x0

/* Fields for register PERIF_XSPI_RB_VALID_TIME */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_POS                                  0
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_WIDTH                                32
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_MASK                                 (0xffffffff << GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_POS)
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_SET(x)                               (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_POS)
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_CLEAR                                (~GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_RB_VALID_TIME__VALUE_RESET                                0x0


/* Register PERIF_XSPI_PHY_DQ_TIMING*/
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING_OFFSET                                      0xA70
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING_SIZE                                        32
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING_RESET                                       0x0

/* Fields for register PERIF_XSPI_PHY_DQ_TIMING */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_POS                                  0
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_WIDTH                                32
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_MASK                                 (0xffffffff << GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_SET(x)                               (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_CLEAR                                (~GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_PHY_DQ_TIMING__VALUE_RESET                                0x0


/* Register PERIF_XSPI_PHY_DQS_TIMING*/
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING_OFFSET                                     0xA74
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING_SIZE                                       32
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING_RESET                                      0x0

/* Fields for register PERIF_XSPI_PHY_DQS_TIMING */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_POS                                 0
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_WIDTH                               32
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_MASK                                (0xffffffff << GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_SET(x)                              (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_CLEAR                               (~GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_PHY_DQS_TIMING__VALUE_RESET                               0x0


/* Register PERIF_XSPI_PHY_GATE_LPBK_CTRL*/
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL_OFFSET                                 0xA78
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL_SIZE                                   32
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL_RESET                                  0x0

/* Fields for register PERIF_XSPI_PHY_GATE_LPBK_CTRL */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_POS                             0
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_WIDTH                           32
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_MASK                            (0xffffffff << GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_SET(x)                          (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_CLEAR                           (~GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL__VALUE_RESET                           0x0


/* Register PERIF_XSPI_PHY_DLL_MASTER_CTRL*/
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL_OFFSET                                0xA7C
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL_SIZE                                  32
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL_RESET                                 0x0

/* Fields for register PERIF_XSPI_PHY_DLL_MASTER_CTRL */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_POS                            0
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_WIDTH                          32
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_MASK                           (0xffffffff << GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_SET(x)                         (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_CLEAR                          (~GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL__VALUE_RESET                          0x0


/* Register PERIF_XSPI_PHY_DLL_SLAVE_CTRL*/
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET                                 0xA80
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_SIZE                                   32
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_RESET                                  0x0

/* Fields for register PERIF_XSPI_PHY_DLL_SLAVE_CTRL */

/* Field VALUE definitions */
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_POS                             0
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_WIDTH                           32
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_MASK                            (0xffffffff << GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_SET(x)                          (((x) & 0xffffffff ) << GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_POS)
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_CLEAR                           (~GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_MASK)
#define GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL__VALUE_RESET                           0x0


/* Register PERIF_XSPI_STATUS*/
#define GLOBAL_PERIF_XSPI_STATUS_OFFSET                                             0xA84
#define GLOBAL_PERIF_XSPI_STATUS_SIZE                                               32
#define GLOBAL_PERIF_XSPI_STATUS_RESET                                              0x0

/* Fields for register PERIF_XSPI_STATUS */

/* Field INIT_COMP definitions */
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_POS                                     0
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_WIDTH                                   1
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK                                    (0x1 << GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_POS)
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_SET(x)                                  (((x) & 0x1 ) << GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_POS)
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_CLEAR                                   (~GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK)
#define GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_RESET                                   0x0


/* Register PERIF_I2S_CTRL*/
#define GLOBAL_PERIF_I2S_CTRL_OFFSET                                                0xA88
#define GLOBAL_PERIF_I2S_CTRL_SIZE                                                  32
#define GLOBAL_PERIF_I2S_CTRL_RESET                                                 0x0

/* Fields for register PERIF_I2S_CTRL */

/* Field LRCK_SEL_RX_OUT definitions */
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_POS                                  0
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_WIDTH                                1
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_MASK                                 (0x1 << GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_POS)
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_SET(x)                               (((x) & 0x1 ) << GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_POS)
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_CLEAR                                (~GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_MASK)
#define GLOBAL_PERIF_I2S_CTRL__LRCK_SEL_RX_OUT_RESET                                0x0


/* Register PERIF_RSERVED_CTRL0*/
#define GLOBAL_PERIF_RSERVED_CTRL0_OFFSET                                           0xA8C
#define GLOBAL_PERIF_RSERVED_CTRL0_SIZE                                             32
#define GLOBAL_PERIF_RSERVED_CTRL0_RESET                                            0x0

/* Fields for register PERIF_RSERVED_CTRL0 */

/* Field CTRL definitions */
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_POS                                        0
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_WIDTH                                      32
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_MASK                                       (0xffffffff << GLOBAL_PERIF_RSERVED_CTRL0__CTRL_POS)
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_SET(x)                                     (((x) & 0xffffffff ) << GLOBAL_PERIF_RSERVED_CTRL0__CTRL_POS)
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_CLEAR                                      (~GLOBAL_PERIF_RSERVED_CTRL0__CTRL_MASK)
#define GLOBAL_PERIF_RSERVED_CTRL0__CTRL_RESET                                      0x0


/* Register PLL_COUNTER_CTRL*/
#define GLOBAL_PLL_COUNTER_CTRL_OFFSET                                              0xB00
#define GLOBAL_PLL_COUNTER_CTRL_SIZE                                                32
#define GLOBAL_PLL_COUNTER_CTRL_RESET                                               0x0

/* Fields for register PLL_COUNTER_CTRL */

/* Field REF_COUNT_MAX definitions */
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS                                  0
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_WIDTH                                16
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_MASK                                 (0xffff << GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS)
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_SET(x)                               (((x) & 0xffff ) << GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS)
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_CLEAR                                (~GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_MASK)
#define GLOBAL_PLL_COUNTER_CTRL__REF_COUNT_MAX_RESET                                0x0

/* Field START definitions */
#define GLOBAL_PLL_COUNTER_CTRL__START_POS                                          16
#define GLOBAL_PLL_COUNTER_CTRL__START_WIDTH                                        1
#define GLOBAL_PLL_COUNTER_CTRL__START_MASK                                         (0x1 << GLOBAL_PLL_COUNTER_CTRL__START_POS)
#define GLOBAL_PLL_COUNTER_CTRL__START_SET(x)                                       (((x) & 0x1 ) << GLOBAL_PLL_COUNTER_CTRL__START_POS)
#define GLOBAL_PLL_COUNTER_CTRL__START_CLEAR                                        (~GLOBAL_PLL_COUNTER_CTRL__START_MASK)
#define GLOBAL_PLL_COUNTER_CTRL__START_RESET                                        0x0

/* Field CLK_SEL definitions */
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_POS                                        17
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_WIDTH                                      3
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_MASK                                       (0x7 << GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_POS)
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_SET(x)                                     (((x) & 0x7 ) << GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_POS)
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_CLEAR                                      (~GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_MASK)
#define GLOBAL_PLL_COUNTER_CTRL__CLK_SEL_RESET                                      0x0


/* Register PLL_COUNTER_STATUS*/
#define GLOBAL_PLL_COUNTER_STATUS_OFFSET                                            0xB04
#define GLOBAL_PLL_COUNTER_STATUS_SIZE                                              32
#define GLOBAL_PLL_COUNTER_STATUS_RESET                                             0x0

/* Fields for register PLL_COUNTER_STATUS */

/* Field DONE definitions */
#define GLOBAL_PLL_COUNTER_STATUS__DONE_POS                                         0
#define GLOBAL_PLL_COUNTER_STATUS__DONE_WIDTH                                       1
#define GLOBAL_PLL_COUNTER_STATUS__DONE_MASK                                        (0x1 << GLOBAL_PLL_COUNTER_STATUS__DONE_POS)
#define GLOBAL_PLL_COUNTER_STATUS__DONE_SET(x)                                      (((x) & 0x1 ) << GLOBAL_PLL_COUNTER_STATUS__DONE_POS)
#define GLOBAL_PLL_COUNTER_STATUS__DONE_CLEAR                                       (~GLOBAL_PLL_COUNTER_STATUS__DONE_MASK)
#define GLOBAL_PLL_COUNTER_STATUS__DONE_RESET                                       0x0


/* Register PLL_COUNTER_RESULT*/
#define GLOBAL_PLL_COUNTER_RESULT_OFFSET                                            0xB08
#define GLOBAL_PLL_COUNTER_RESULT_SIZE                                              32
#define GLOBAL_PLL_COUNTER_RESULT_RESET                                             0x0

/* Fields for register PLL_COUNTER_RESULT */

/* Field PLL_COUNT definitions */
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_POS                                    0
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_WIDTH                                  24
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_MASK                                   (0xffffff << GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_POS)
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_SET(x)                                 (((x) & 0xffffff ) << GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_POS)
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_CLEAR                                  (~GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_MASK)
#define GLOBAL_PLL_COUNTER_RESULT__PLL_COUNT_RESET                                  0x0


/* Register CLK_CALIB_HPCALIB_CTRL*/
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL_OFFSET                                        0xC00
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL_SIZE                                          32
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL_RESET                                         0x0

/* Fields for register CLK_CALIB_HPCALIB_CTRL */

/* Field START definitions */
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_POS                                    0
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_WIDTH                                  1
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_MASK                                   (0x1 << GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_SET(x)                                 (((x) & 0x1 ) << GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_CLEAR                                  (~GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_MASK)
#define GLOBAL_CLK_CALIB_HPCALIB_CTRL__START_RESET                                  0x0


/* Register CLK_CALIB_HPCALIB_CNTR*/
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR_OFFSET                                        0xC04
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR_SIZE                                          32
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR_RESET                                         0x0

/* Fields for register CLK_CALIB_HPCALIB_CNTR */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_POS                                    0
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_WIDTH                                  16
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_MASK                                   (0xffff << GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_SET(x)                                 (((x) & 0xffff ) << GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_CLEAR                                  (~GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_MASK)
#define GLOBAL_CLK_CALIB_HPCALIB_CNTR__VALUE_RESET                                  0x0


/* Register CLK_CALIB_HPCALIB_RESULT*/
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT_OFFSET                                      0xC08
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT_SIZE                                        32
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT_RESET                                       0x0

/* Fields for register CLK_CALIB_HPCALIB_RESULT */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_POS                                  0
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_WIDTH                                16
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_MASK                                 (0xffff << GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_SET(x)                               (((x) & 0xffff ) << GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_CLEAR                                (~GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_MASK)
#define GLOBAL_CLK_CALIB_HPCALIB_RESULT__VALUE_RESET                                0x0


/* Register CLK_CALIB_LPCALIB_CTRL*/
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL_OFFSET                                        0xC0C
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL_SIZE                                          32
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL_RESET                                         0x0

/* Fields for register CLK_CALIB_LPCALIB_CTRL */

/* Field START definitions */
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_POS                                    0
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_WIDTH                                  1
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_MASK                                   (0x1 << GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_SET(x)                                 (((x) & 0x1 ) << GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_CLEAR                                  (~GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_MASK)
#define GLOBAL_CLK_CALIB_LPCALIB_CTRL__START_RESET                                  0x0


/* Register CLK_CALIB_LPCALIB_CNTR*/
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR_OFFSET                                        0xC10
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR_SIZE                                          32
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR_RESET                                         0x0

/* Fields for register CLK_CALIB_LPCALIB_CNTR */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_POS                                    0
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_WIDTH                                  3
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_MASK                                   (0x7 << GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_SET(x)                                 (((x) & 0x7 ) << GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_CLEAR                                  (~GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_MASK)
#define GLOBAL_CLK_CALIB_LPCALIB_CNTR__VALUE_RESET                                  0x0


/* Register CLK_CALIB_LPCALIB_RESULT*/
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT_OFFSET                                      0xC14
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT_SIZE                                        32
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT_RESET                                       0x0

/* Fields for register CLK_CALIB_LPCALIB_RESULT */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_POS                                  0
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_WIDTH                                16
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_MASK                                 (0xffff << GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_SET(x)                               (((x) & 0xffff ) << GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_CLEAR                                (~GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_MASK)
#define GLOBAL_CLK_CALIB_LPCALIB_RESULT__VALUE_RESET                                0x0


/* Register CLK_CALIB_DLYCALIB_CTRL*/
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL_OFFSET                                       0xC18
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL_SIZE                                         32
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL_RESET                                        0x0

/* Fields for register CLK_CALIB_DLYCALIB_CTRL */

/* Field START definitions */
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_POS                                   0
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_WIDTH                                 1
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_MASK                                  (0x1 << GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_SET(x)                                (((x) & 0x1 ) << GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_CLEAR                                 (~GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_MASK)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__START_RESET                                 0x0

/* Field BYPASS definitions */
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS                                  1
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_WIDTH                                1
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_MASK                                 (0x1 << GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_SET(x)                               (((x) & 0x1 ) << GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_CLEAR                                (~GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_MASK)
#define GLOBAL_CLK_CALIB_DLYCALIB_CTRL__BYPASS_RESET                                0x0


/* Register CLK_CALIB_DLYCALIB_PWM_DS*/
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS_OFFSET                                     0xC1C
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS_SIZE                                       32
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS_RESET                                      0x0

/* Fields for register CLK_CALIB_DLYCALIB_PWM_DS */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS                                 0
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_WIDTH                               20
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_MASK                                (0xfffff << GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_SET(x)                              (((x) & 0xfffff ) << GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_CLEAR                               (~GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_MASK)
#define GLOBAL_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_RESET                               0x0


/* Register CLK_CALIB_DLYCALIB_RESULT*/
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT_OFFSET                                     0xC20
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT_SIZE                                       32
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT_RESET                                      0x0

/* Fields for register CLK_CALIB_DLYCALIB_RESULT */

/* Field VALUE definitions */
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS                                 0
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_WIDTH                               8
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_MASK                                (0xff << GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_SET(x)                              (((x) & 0xff ) << GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS)
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_CLEAR                               (~GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_MASK)
#define GLOBAL_CLK_CALIB_DLYCALIB_RESULT__VALUE_RESET                               0x0


/* Register PINMUX_CNTL_BUS*/
#define GLOBAL_PINMUX_CNTL_BUS_OFFSET                                               0x8000
#define GLOBAL_PINMUX_CNTL_BUS_SIZE                                                 32
#define GLOBAL_PINMUX_CNTL_BUS_RESET                                                0x0

/* Fields for register PINMUX_CNTL_BUS */

/* Field I2C_SLV_SDA definitions */
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_POS                                     0
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_WIDTH                                   3
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_MASK                                    (0x7 << GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_SET(x)                                  (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_CLEAR                                   (~GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_RESET                                   0x0

/* Field I2C_SLV_SCL definitions */
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_POS                                     3
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_WIDTH                                   3
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_MASK                                    (0x7 << GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_SET(x)                                  (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_CLEAR                                   (~GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_RESET                                   0x0

/* Field I3C_SLV_SDA definitions */
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_POS                                     6
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_WIDTH                                   3
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_MASK                                    (0x7 << GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_SET(x)                                  (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_CLEAR                                   (~GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_RESET                                   0x0

/* Field I3C_SLV_SCL definitions */
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_POS                                     9
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_WIDTH                                   3
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_MASK                                    (0x7 << GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_SET(x)                                  (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_POS)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_CLEAR                                   (~GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_RESET                                   0x0

/* Field SD0_CMD definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_POS                                         12
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_RESET                                       0x0

/* Field SD0_D0 definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_POS                                          15
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_WIDTH                                        3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_MASK                                         (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_D0_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_SET(x)                                       (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_D0_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_CLEAR                                        (~GLOBAL_PINMUX_CNTL_BUS__SD0_D0_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D0_RESET                                        0x0

/* Field SD0_CLK definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_POS                                         18
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_RESET                                       0x0

/* Field SD0_D1 definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_POS                                          21
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_WIDTH                                        3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_MASK                                         (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_D1_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_SET(x)                                       (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_D1_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_CLEAR                                        (~GLOBAL_PINMUX_CNTL_BUS__SD0_D1_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D1_RESET                                        0x0

/* Field SD0_D2 definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_POS                                          24
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_WIDTH                                        3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_MASK                                         (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_D2_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_SET(x)                                       (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_D2_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_CLEAR                                        (~GLOBAL_PINMUX_CNTL_BUS__SD0_D2_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D2_RESET                                        0x0

/* Field SD0_D3 definitions */
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_POS                                          27
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_WIDTH                                        3
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_MASK                                         (0x7 << GLOBAL_PINMUX_CNTL_BUS__SD0_D3_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_SET(x)                                       (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS__SD0_D3_POS)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_CLEAR                                        (~GLOBAL_PINMUX_CNTL_BUS__SD0_D3_MASK)
#define GLOBAL_PINMUX_CNTL_BUS__SD0_D3_RESET                                        0x0


/* Register PINMUX_CNTL_BUS1*/
#define GLOBAL_PINMUX_CNTL_BUS1_OFFSET                                              0x8004
#define GLOBAL_PINMUX_CNTL_BUS1_SIZE                                                32
#define GLOBAL_PINMUX_CNTL_BUS1_RESET                                               0x0

/* Fields for register PINMUX_CNTL_BUS1 */

/* Field CAMERA_MUTE definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_POS                                    0
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_WIDTH                                  3
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_MASK                                   (0x7 << GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_SET(x)                                 (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_CLEAR                                  (~GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_RESET                                  0x0

/* Field AUDIO_MUTE definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_POS                                     3
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_WIDTH                                   3
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_MASK                                    (0x7 << GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_SET(x)                                  (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_CLEAR                                   (~GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_RESET                                   0x0

/* Field SD1_CMD definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_POS                                        6
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_WIDTH                                      3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_MASK                                       (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_SET(x)                                     (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_CLEAR                                      (~GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_RESET                                      0x0

/* Field SD1_CLK definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_POS                                        9
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_WIDTH                                      3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_MASK                                       (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_SET(x)                                     (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_CLEAR                                      (~GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_RESET                                      0x0

/* Field SD1_D0 definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_POS                                         12
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_RESET                                       0x0

/* Field SD1_D1 definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_POS                                         15
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_RESET                                       0x0

/* Field SD1_D2 definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_POS                                         18
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_RESET                                       0x0

/* Field SD1_D3 definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_POS                                         21
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_RESET                                       0x0

/* Field I2S_DI definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_POS                                         24
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_RESET                                       0x0

/* Field I2S_DO definitions */
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_POS                                         27
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_POS)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_MASK)
#define GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_RESET                                       0x0


/* Register PINMUX_CNTL_BUS2*/
#define GLOBAL_PINMUX_CNTL_BUS2_OFFSET                                              0x8008
#define GLOBAL_PINMUX_CNTL_BUS2_SIZE                                                32
#define GLOBAL_PINMUX_CNTL_BUS2_RESET                                               0x0

/* Fields for register PINMUX_CNTL_BUS2 */

/* Field I2S_FSYNC definitions */
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_POS                                      0
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_WIDTH                                    3
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_MASK                                     (0x7 << GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_SET(x)                                   (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_CLEAR                                    (~GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_MASK)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_RESET                                    0x0

/* Field I2S_BCLK definitions */
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_POS                                       3
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_WIDTH                                     3
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_MASK                                      (0x7 << GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_SET(x)                                    (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_CLEAR                                     (~GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_MASK)
#define GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_RESET                                     0x0

/* Field ENG_EN definitions */
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_POS                                         6
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_WIDTH                                       3
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_MASK                                        (0x7 << GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_SET(x)                                      (((x) & 0x7 ) << GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_POS)
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_CLEAR                                       (~GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_MASK)
#define GLOBAL_PINMUX_CNTL_BUS2__ENG_EN_RESET                                       0x0


/* Register I2C_SLV_SDACNTL*/
#define GLOBAL_I2C_SLV_SDACNTL_OFFSET                                               0x8800
#define GLOBAL_I2C_SLV_SDACNTL_SIZE                                                 32
#define GLOBAL_I2C_SLV_SDACNTL_RESET                                                0x38

/* Fields for register I2C_SLV_SDACNTL */

/* Field DS0 definitions */
#define GLOBAL_I2C_SLV_SDACNTL__DS0_POS                                             0
#define GLOBAL_I2C_SLV_SDACNTL__DS0_WIDTH                                           1
#define GLOBAL_I2C_SLV_SDACNTL__DS0_MASK                                            (0x1 << GLOBAL_I2C_SLV_SDACNTL__DS0_POS)
#define GLOBAL_I2C_SLV_SDACNTL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__DS0_POS)
#define GLOBAL_I2C_SLV_SDACNTL__DS0_CLEAR                                           (~GLOBAL_I2C_SLV_SDACNTL__DS0_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_I2C_SLV_SDACNTL__DS1_POS                                             1
#define GLOBAL_I2C_SLV_SDACNTL__DS1_WIDTH                                           1
#define GLOBAL_I2C_SLV_SDACNTL__DS1_MASK                                            (0x1 << GLOBAL_I2C_SLV_SDACNTL__DS1_POS)
#define GLOBAL_I2C_SLV_SDACNTL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__DS1_POS)
#define GLOBAL_I2C_SLV_SDACNTL__DS1_CLEAR                                           (~GLOBAL_I2C_SLV_SDACNTL__DS1_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_I2C_SLV_SDACNTL__HE_POS                                              2
#define GLOBAL_I2C_SLV_SDACNTL__HE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SDACNTL__HE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SDACNTL__HE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__HE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__HE_CLEAR                                            (~GLOBAL_I2C_SLV_SDACNTL__HE_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_I2C_SLV_SDACNTL__IE_POS                                              3
#define GLOBAL_I2C_SLV_SDACNTL__IE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SDACNTL__IE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SDACNTL__IE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__IE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__IE_CLEAR                                            (~GLOBAL_I2C_SLV_SDACNTL__IE_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_I2C_SLV_SDACNTL__PE_POS                                              4
#define GLOBAL_I2C_SLV_SDACNTL__PE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SDACNTL__PE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SDACNTL__PE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__PE_POS)
#define GLOBAL_I2C_SLV_SDACNTL__PE_CLEAR                                            (~GLOBAL_I2C_SLV_SDACNTL__PE_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define GLOBAL_I2C_SLV_SDACNTL__PS_POS                                              5
#define GLOBAL_I2C_SLV_SDACNTL__PS_WIDTH                                            1
#define GLOBAL_I2C_SLV_SDACNTL__PS_MASK                                             (0x1 << GLOBAL_I2C_SLV_SDACNTL__PS_POS)
#define GLOBAL_I2C_SLV_SDACNTL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__PS_POS)
#define GLOBAL_I2C_SLV_SDACNTL__PS_CLEAR                                            (~GLOBAL_I2C_SLV_SDACNTL__PS_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define GLOBAL_I2C_SLV_SDACNTL__SL_POS                                              6
#define GLOBAL_I2C_SLV_SDACNTL__SL_WIDTH                                            1
#define GLOBAL_I2C_SLV_SDACNTL__SL_MASK                                             (0x1 << GLOBAL_I2C_SLV_SDACNTL__SL_POS)
#define GLOBAL_I2C_SLV_SDACNTL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__SL_POS)
#define GLOBAL_I2C_SLV_SDACNTL__SL_CLEAR                                            (~GLOBAL_I2C_SLV_SDACNTL__SL_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_I2C_SLV_SDACNTL__ST0_POS                                             7
#define GLOBAL_I2C_SLV_SDACNTL__ST0_WIDTH                                           1
#define GLOBAL_I2C_SLV_SDACNTL__ST0_MASK                                            (0x1 << GLOBAL_I2C_SLV_SDACNTL__ST0_POS)
#define GLOBAL_I2C_SLV_SDACNTL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__ST0_POS)
#define GLOBAL_I2C_SLV_SDACNTL__ST0_CLEAR                                           (~GLOBAL_I2C_SLV_SDACNTL__ST0_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_I2C_SLV_SDACNTL__ST1_POS                                             8
#define GLOBAL_I2C_SLV_SDACNTL__ST1_WIDTH                                           1
#define GLOBAL_I2C_SLV_SDACNTL__ST1_MASK                                            (0x1 << GLOBAL_I2C_SLV_SDACNTL__ST1_POS)
#define GLOBAL_I2C_SLV_SDACNTL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SDACNTL__ST1_POS)
#define GLOBAL_I2C_SLV_SDACNTL__ST1_CLEAR                                           (~GLOBAL_I2C_SLV_SDACNTL__ST1_MASK)
#define GLOBAL_I2C_SLV_SDACNTL__ST1_RESET                                           0x0


/* Register I2C_SLV_SCLCNTL*/
#define GLOBAL_I2C_SLV_SCLCNTL_OFFSET                                               0x8804
#define GLOBAL_I2C_SLV_SCLCNTL_SIZE                                                 32
#define GLOBAL_I2C_SLV_SCLCNTL_RESET                                                0x38

/* Fields for register I2C_SLV_SCLCNTL */

/* Field DS0 definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_POS                                             0
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_WIDTH                                           1
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_MASK                                            (0x1 << GLOBAL_I2C_SLV_SCLCNTL__DS0_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__DS0_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_CLEAR                                           (~GLOBAL_I2C_SLV_SCLCNTL__DS0_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_POS                                             1
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_WIDTH                                           1
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_MASK                                            (0x1 << GLOBAL_I2C_SLV_SCLCNTL__DS1_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__DS1_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_CLEAR                                           (~GLOBAL_I2C_SLV_SCLCNTL__DS1_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__HE_POS                                              2
#define GLOBAL_I2C_SLV_SCLCNTL__HE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SCLCNTL__HE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SCLCNTL__HE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__HE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__HE_CLEAR                                            (~GLOBAL_I2C_SLV_SCLCNTL__HE_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__IE_POS                                              3
#define GLOBAL_I2C_SLV_SCLCNTL__IE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SCLCNTL__IE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SCLCNTL__IE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__IE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__IE_CLEAR                                            (~GLOBAL_I2C_SLV_SCLCNTL__IE_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__PE_POS                                              4
#define GLOBAL_I2C_SLV_SCLCNTL__PE_WIDTH                                            1
#define GLOBAL_I2C_SLV_SCLCNTL__PE_MASK                                             (0x1 << GLOBAL_I2C_SLV_SCLCNTL__PE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__PE_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__PE_CLEAR                                            (~GLOBAL_I2C_SLV_SCLCNTL__PE_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__PS_POS                                              5
#define GLOBAL_I2C_SLV_SCLCNTL__PS_WIDTH                                            1
#define GLOBAL_I2C_SLV_SCLCNTL__PS_MASK                                             (0x1 << GLOBAL_I2C_SLV_SCLCNTL__PS_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__PS_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__PS_CLEAR                                            (~GLOBAL_I2C_SLV_SCLCNTL__PS_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__SL_POS                                              6
#define GLOBAL_I2C_SLV_SCLCNTL__SL_WIDTH                                            1
#define GLOBAL_I2C_SLV_SCLCNTL__SL_MASK                                             (0x1 << GLOBAL_I2C_SLV_SCLCNTL__SL_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__SL_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__SL_CLEAR                                            (~GLOBAL_I2C_SLV_SCLCNTL__SL_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_POS                                             7
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_WIDTH                                           1
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_MASK                                            (0x1 << GLOBAL_I2C_SLV_SCLCNTL__ST0_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__ST0_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_CLEAR                                           (~GLOBAL_I2C_SLV_SCLCNTL__ST0_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_POS                                             8
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_WIDTH                                           1
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_MASK                                            (0x1 << GLOBAL_I2C_SLV_SCLCNTL__ST1_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I2C_SLV_SCLCNTL__ST1_POS)
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_CLEAR                                           (~GLOBAL_I2C_SLV_SCLCNTL__ST1_MASK)
#define GLOBAL_I2C_SLV_SCLCNTL__ST1_RESET                                           0x0


/* Register I3C_SLV_SDACNTL*/
#define GLOBAL_I3C_SLV_SDACNTL_OFFSET                                               0x8808
#define GLOBAL_I3C_SLV_SDACNTL_SIZE                                                 32
#define GLOBAL_I3C_SLV_SDACNTL_RESET                                                0x38

/* Fields for register I3C_SLV_SDACNTL */

/* Field DS0 definitions */
#define GLOBAL_I3C_SLV_SDACNTL__DS0_POS                                             0
#define GLOBAL_I3C_SLV_SDACNTL__DS0_WIDTH                                           1
#define GLOBAL_I3C_SLV_SDACNTL__DS0_MASK                                            (0x1 << GLOBAL_I3C_SLV_SDACNTL__DS0_POS)
#define GLOBAL_I3C_SLV_SDACNTL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__DS0_POS)
#define GLOBAL_I3C_SLV_SDACNTL__DS0_CLEAR                                           (~GLOBAL_I3C_SLV_SDACNTL__DS0_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_I3C_SLV_SDACNTL__DS1_POS                                             1
#define GLOBAL_I3C_SLV_SDACNTL__DS1_WIDTH                                           1
#define GLOBAL_I3C_SLV_SDACNTL__DS1_MASK                                            (0x1 << GLOBAL_I3C_SLV_SDACNTL__DS1_POS)
#define GLOBAL_I3C_SLV_SDACNTL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__DS1_POS)
#define GLOBAL_I3C_SLV_SDACNTL__DS1_CLEAR                                           (~GLOBAL_I3C_SLV_SDACNTL__DS1_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_I3C_SLV_SDACNTL__HE_POS                                              2
#define GLOBAL_I3C_SLV_SDACNTL__HE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SDACNTL__HE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SDACNTL__HE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__HE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__HE_CLEAR                                            (~GLOBAL_I3C_SLV_SDACNTL__HE_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_I3C_SLV_SDACNTL__IE_POS                                              3
#define GLOBAL_I3C_SLV_SDACNTL__IE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SDACNTL__IE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SDACNTL__IE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__IE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__IE_CLEAR                                            (~GLOBAL_I3C_SLV_SDACNTL__IE_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_I3C_SLV_SDACNTL__PE_POS                                              4
#define GLOBAL_I3C_SLV_SDACNTL__PE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SDACNTL__PE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SDACNTL__PE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__PE_POS)
#define GLOBAL_I3C_SLV_SDACNTL__PE_CLEAR                                            (~GLOBAL_I3C_SLV_SDACNTL__PE_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define GLOBAL_I3C_SLV_SDACNTL__PS_POS                                              5
#define GLOBAL_I3C_SLV_SDACNTL__PS_WIDTH                                            1
#define GLOBAL_I3C_SLV_SDACNTL__PS_MASK                                             (0x1 << GLOBAL_I3C_SLV_SDACNTL__PS_POS)
#define GLOBAL_I3C_SLV_SDACNTL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__PS_POS)
#define GLOBAL_I3C_SLV_SDACNTL__PS_CLEAR                                            (~GLOBAL_I3C_SLV_SDACNTL__PS_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define GLOBAL_I3C_SLV_SDACNTL__SL_POS                                              6
#define GLOBAL_I3C_SLV_SDACNTL__SL_WIDTH                                            1
#define GLOBAL_I3C_SLV_SDACNTL__SL_MASK                                             (0x1 << GLOBAL_I3C_SLV_SDACNTL__SL_POS)
#define GLOBAL_I3C_SLV_SDACNTL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__SL_POS)
#define GLOBAL_I3C_SLV_SDACNTL__SL_CLEAR                                            (~GLOBAL_I3C_SLV_SDACNTL__SL_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_I3C_SLV_SDACNTL__ST0_POS                                             7
#define GLOBAL_I3C_SLV_SDACNTL__ST0_WIDTH                                           1
#define GLOBAL_I3C_SLV_SDACNTL__ST0_MASK                                            (0x1 << GLOBAL_I3C_SLV_SDACNTL__ST0_POS)
#define GLOBAL_I3C_SLV_SDACNTL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__ST0_POS)
#define GLOBAL_I3C_SLV_SDACNTL__ST0_CLEAR                                           (~GLOBAL_I3C_SLV_SDACNTL__ST0_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_I3C_SLV_SDACNTL__ST1_POS                                             8
#define GLOBAL_I3C_SLV_SDACNTL__ST1_WIDTH                                           1
#define GLOBAL_I3C_SLV_SDACNTL__ST1_MASK                                            (0x1 << GLOBAL_I3C_SLV_SDACNTL__ST1_POS)
#define GLOBAL_I3C_SLV_SDACNTL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SDACNTL__ST1_POS)
#define GLOBAL_I3C_SLV_SDACNTL__ST1_CLEAR                                           (~GLOBAL_I3C_SLV_SDACNTL__ST1_MASK)
#define GLOBAL_I3C_SLV_SDACNTL__ST1_RESET                                           0x0


/* Register I3C_SLV_SCLCNTL*/
#define GLOBAL_I3C_SLV_SCLCNTL_OFFSET                                               0x880C
#define GLOBAL_I3C_SLV_SCLCNTL_SIZE                                                 32
#define GLOBAL_I3C_SLV_SCLCNTL_RESET                                                0x38

/* Fields for register I3C_SLV_SCLCNTL */

/* Field DS0 definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_POS                                             0
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_WIDTH                                           1
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_MASK                                            (0x1 << GLOBAL_I3C_SLV_SCLCNTL__DS0_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__DS0_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_CLEAR                                           (~GLOBAL_I3C_SLV_SCLCNTL__DS0_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_POS                                             1
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_WIDTH                                           1
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_MASK                                            (0x1 << GLOBAL_I3C_SLV_SCLCNTL__DS1_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__DS1_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_CLEAR                                           (~GLOBAL_I3C_SLV_SCLCNTL__DS1_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__HE_POS                                              2
#define GLOBAL_I3C_SLV_SCLCNTL__HE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SCLCNTL__HE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SCLCNTL__HE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__HE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__HE_CLEAR                                            (~GLOBAL_I3C_SLV_SCLCNTL__HE_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__IE_POS                                              3
#define GLOBAL_I3C_SLV_SCLCNTL__IE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SCLCNTL__IE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SCLCNTL__IE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__IE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__IE_CLEAR                                            (~GLOBAL_I3C_SLV_SCLCNTL__IE_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__PE_POS                                              4
#define GLOBAL_I3C_SLV_SCLCNTL__PE_WIDTH                                            1
#define GLOBAL_I3C_SLV_SCLCNTL__PE_MASK                                             (0x1 << GLOBAL_I3C_SLV_SCLCNTL__PE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__PE_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__PE_CLEAR                                            (~GLOBAL_I3C_SLV_SCLCNTL__PE_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__PS_POS                                              5
#define GLOBAL_I3C_SLV_SCLCNTL__PS_WIDTH                                            1
#define GLOBAL_I3C_SLV_SCLCNTL__PS_MASK                                             (0x1 << GLOBAL_I3C_SLV_SCLCNTL__PS_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__PS_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__PS_CLEAR                                            (~GLOBAL_I3C_SLV_SCLCNTL__PS_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__SL_POS                                              6
#define GLOBAL_I3C_SLV_SCLCNTL__SL_WIDTH                                            1
#define GLOBAL_I3C_SLV_SCLCNTL__SL_MASK                                             (0x1 << GLOBAL_I3C_SLV_SCLCNTL__SL_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__SL_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__SL_CLEAR                                            (~GLOBAL_I3C_SLV_SCLCNTL__SL_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_POS                                             7
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_WIDTH                                           1
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_MASK                                            (0x1 << GLOBAL_I3C_SLV_SCLCNTL__ST0_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__ST0_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_CLEAR                                           (~GLOBAL_I3C_SLV_SCLCNTL__ST0_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_POS                                             8
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_WIDTH                                           1
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_MASK                                            (0x1 << GLOBAL_I3C_SLV_SCLCNTL__ST1_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_I3C_SLV_SCLCNTL__ST1_POS)
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_CLEAR                                           (~GLOBAL_I3C_SLV_SCLCNTL__ST1_MASK)
#define GLOBAL_I3C_SLV_SCLCNTL__ST1_RESET                                           0x0


/* Register SD0_CMDCNTL*/
#define GLOBAL_SD0_CMDCNTL_OFFSET                                                   0x8810
#define GLOBAL_SD0_CMDCNTL_SIZE                                                     32
#define GLOBAL_SD0_CMDCNTL_RESET                                                    0x38

/* Fields for register SD0_CMDCNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_CMDCNTL__DS0_POS                                                 0
#define GLOBAL_SD0_CMDCNTL__DS0_WIDTH                                               1
#define GLOBAL_SD0_CMDCNTL__DS0_MASK                                                (0x1 << GLOBAL_SD0_CMDCNTL__DS0_POS)
#define GLOBAL_SD0_CMDCNTL__DS0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__DS0_POS)
#define GLOBAL_SD0_CMDCNTL__DS0_CLEAR                                               (~GLOBAL_SD0_CMDCNTL__DS0_MASK)
#define GLOBAL_SD0_CMDCNTL__DS0_RESET                                               0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_CMDCNTL__DS1_POS                                                 1
#define GLOBAL_SD0_CMDCNTL__DS1_WIDTH                                               1
#define GLOBAL_SD0_CMDCNTL__DS1_MASK                                                (0x1 << GLOBAL_SD0_CMDCNTL__DS1_POS)
#define GLOBAL_SD0_CMDCNTL__DS1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__DS1_POS)
#define GLOBAL_SD0_CMDCNTL__DS1_CLEAR                                               (~GLOBAL_SD0_CMDCNTL__DS1_MASK)
#define GLOBAL_SD0_CMDCNTL__DS1_RESET                                               0x0

/* Field HE definitions */
#define GLOBAL_SD0_CMDCNTL__HE_POS                                                  2
#define GLOBAL_SD0_CMDCNTL__HE_WIDTH                                                1
#define GLOBAL_SD0_CMDCNTL__HE_MASK                                                 (0x1 << GLOBAL_SD0_CMDCNTL__HE_POS)
#define GLOBAL_SD0_CMDCNTL__HE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__HE_POS)
#define GLOBAL_SD0_CMDCNTL__HE_CLEAR                                                (~GLOBAL_SD0_CMDCNTL__HE_MASK)
#define GLOBAL_SD0_CMDCNTL__HE_RESET                                                0x0

/* Field IE definitions */
#define GLOBAL_SD0_CMDCNTL__IE_POS                                                  3
#define GLOBAL_SD0_CMDCNTL__IE_WIDTH                                                1
#define GLOBAL_SD0_CMDCNTL__IE_MASK                                                 (0x1 << GLOBAL_SD0_CMDCNTL__IE_POS)
#define GLOBAL_SD0_CMDCNTL__IE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__IE_POS)
#define GLOBAL_SD0_CMDCNTL__IE_CLEAR                                                (~GLOBAL_SD0_CMDCNTL__IE_MASK)
#define GLOBAL_SD0_CMDCNTL__IE_RESET                                                0x1

/* Field PE definitions */
#define GLOBAL_SD0_CMDCNTL__PE_POS                                                  4
#define GLOBAL_SD0_CMDCNTL__PE_WIDTH                                                1
#define GLOBAL_SD0_CMDCNTL__PE_MASK                                                 (0x1 << GLOBAL_SD0_CMDCNTL__PE_POS)
#define GLOBAL_SD0_CMDCNTL__PE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__PE_POS)
#define GLOBAL_SD0_CMDCNTL__PE_CLEAR                                                (~GLOBAL_SD0_CMDCNTL__PE_MASK)
#define GLOBAL_SD0_CMDCNTL__PE_RESET                                                0x1

/* Field PS definitions */
#define GLOBAL_SD0_CMDCNTL__PS_POS                                                  5
#define GLOBAL_SD0_CMDCNTL__PS_WIDTH                                                1
#define GLOBAL_SD0_CMDCNTL__PS_MASK                                                 (0x1 << GLOBAL_SD0_CMDCNTL__PS_POS)
#define GLOBAL_SD0_CMDCNTL__PS_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__PS_POS)
#define GLOBAL_SD0_CMDCNTL__PS_CLEAR                                                (~GLOBAL_SD0_CMDCNTL__PS_MASK)
#define GLOBAL_SD0_CMDCNTL__PS_RESET                                                0x1

/* Field SL definitions */
#define GLOBAL_SD0_CMDCNTL__SL_POS                                                  6
#define GLOBAL_SD0_CMDCNTL__SL_WIDTH                                                1
#define GLOBAL_SD0_CMDCNTL__SL_MASK                                                 (0x1 << GLOBAL_SD0_CMDCNTL__SL_POS)
#define GLOBAL_SD0_CMDCNTL__SL_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__SL_POS)
#define GLOBAL_SD0_CMDCNTL__SL_CLEAR                                                (~GLOBAL_SD0_CMDCNTL__SL_MASK)
#define GLOBAL_SD0_CMDCNTL__SL_RESET                                                0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_CMDCNTL__ST0_POS                                                 7
#define GLOBAL_SD0_CMDCNTL__ST0_WIDTH                                               1
#define GLOBAL_SD0_CMDCNTL__ST0_MASK                                                (0x1 << GLOBAL_SD0_CMDCNTL__ST0_POS)
#define GLOBAL_SD0_CMDCNTL__ST0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__ST0_POS)
#define GLOBAL_SD0_CMDCNTL__ST0_CLEAR                                               (~GLOBAL_SD0_CMDCNTL__ST0_MASK)
#define GLOBAL_SD0_CMDCNTL__ST0_RESET                                               0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_CMDCNTL__ST1_POS                                                 8
#define GLOBAL_SD0_CMDCNTL__ST1_WIDTH                                               1
#define GLOBAL_SD0_CMDCNTL__ST1_MASK                                                (0x1 << GLOBAL_SD0_CMDCNTL__ST1_POS)
#define GLOBAL_SD0_CMDCNTL__ST1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CMDCNTL__ST1_POS)
#define GLOBAL_SD0_CMDCNTL__ST1_CLEAR                                               (~GLOBAL_SD0_CMDCNTL__ST1_MASK)
#define GLOBAL_SD0_CMDCNTL__ST1_RESET                                               0x0


/* Register SD0_D0CNTL*/
#define GLOBAL_SD0_D0CNTL_OFFSET                                                    0x8814
#define GLOBAL_SD0_D0CNTL_SIZE                                                      32
#define GLOBAL_SD0_D0CNTL_RESET                                                     0x8

/* Fields for register SD0_D0CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_D0CNTL__DS0_POS                                                  0
#define GLOBAL_SD0_D0CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD0_D0CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD0_D0CNTL__DS0_POS)
#define GLOBAL_SD0_D0CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__DS0_POS)
#define GLOBAL_SD0_D0CNTL__DS0_CLEAR                                                (~GLOBAL_SD0_D0CNTL__DS0_MASK)
#define GLOBAL_SD0_D0CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_D0CNTL__DS1_POS                                                  1
#define GLOBAL_SD0_D0CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD0_D0CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD0_D0CNTL__DS1_POS)
#define GLOBAL_SD0_D0CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__DS1_POS)
#define GLOBAL_SD0_D0CNTL__DS1_CLEAR                                                (~GLOBAL_SD0_D0CNTL__DS1_MASK)
#define GLOBAL_SD0_D0CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD0_D0CNTL__HE_POS                                                   2
#define GLOBAL_SD0_D0CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD0_D0CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD0_D0CNTL__HE_POS)
#define GLOBAL_SD0_D0CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__HE_POS)
#define GLOBAL_SD0_D0CNTL__HE_CLEAR                                                 (~GLOBAL_SD0_D0CNTL__HE_MASK)
#define GLOBAL_SD0_D0CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD0_D0CNTL__IE_POS                                                   3
#define GLOBAL_SD0_D0CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD0_D0CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD0_D0CNTL__IE_POS)
#define GLOBAL_SD0_D0CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__IE_POS)
#define GLOBAL_SD0_D0CNTL__IE_CLEAR                                                 (~GLOBAL_SD0_D0CNTL__IE_MASK)
#define GLOBAL_SD0_D0CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD0_D0CNTL__PE_POS                                                   4
#define GLOBAL_SD0_D0CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD0_D0CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD0_D0CNTL__PE_POS)
#define GLOBAL_SD0_D0CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__PE_POS)
#define GLOBAL_SD0_D0CNTL__PE_CLEAR                                                 (~GLOBAL_SD0_D0CNTL__PE_MASK)
#define GLOBAL_SD0_D0CNTL__PE_RESET                                                 0x0

/* Field PS definitions */
#define GLOBAL_SD0_D0CNTL__PS_POS                                                   5
#define GLOBAL_SD0_D0CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD0_D0CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD0_D0CNTL__PS_POS)
#define GLOBAL_SD0_D0CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__PS_POS)
#define GLOBAL_SD0_D0CNTL__PS_CLEAR                                                 (~GLOBAL_SD0_D0CNTL__PS_MASK)
#define GLOBAL_SD0_D0CNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_SD0_D0CNTL__SL_POS                                                   6
#define GLOBAL_SD0_D0CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD0_D0CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD0_D0CNTL__SL_POS)
#define GLOBAL_SD0_D0CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__SL_POS)
#define GLOBAL_SD0_D0CNTL__SL_CLEAR                                                 (~GLOBAL_SD0_D0CNTL__SL_MASK)
#define GLOBAL_SD0_D0CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_D0CNTL__ST0_POS                                                  7
#define GLOBAL_SD0_D0CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD0_D0CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD0_D0CNTL__ST0_POS)
#define GLOBAL_SD0_D0CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__ST0_POS)
#define GLOBAL_SD0_D0CNTL__ST0_CLEAR                                                (~GLOBAL_SD0_D0CNTL__ST0_MASK)
#define GLOBAL_SD0_D0CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_D0CNTL__ST1_POS                                                  8
#define GLOBAL_SD0_D0CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD0_D0CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD0_D0CNTL__ST1_POS)
#define GLOBAL_SD0_D0CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D0CNTL__ST1_POS)
#define GLOBAL_SD0_D0CNTL__ST1_CLEAR                                                (~GLOBAL_SD0_D0CNTL__ST1_MASK)
#define GLOBAL_SD0_D0CNTL__ST1_RESET                                                0x0


/* Register SD0_CLKCNTL*/
#define GLOBAL_SD0_CLKCNTL_OFFSET                                                   0x8818
#define GLOBAL_SD0_CLKCNTL_SIZE                                                     32
#define GLOBAL_SD0_CLKCNTL_RESET                                                    0x18

/* Fields for register SD0_CLKCNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_CLKCNTL__DS0_POS                                                 0
#define GLOBAL_SD0_CLKCNTL__DS0_WIDTH                                               1
#define GLOBAL_SD0_CLKCNTL__DS0_MASK                                                (0x1 << GLOBAL_SD0_CLKCNTL__DS0_POS)
#define GLOBAL_SD0_CLKCNTL__DS0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__DS0_POS)
#define GLOBAL_SD0_CLKCNTL__DS0_CLEAR                                               (~GLOBAL_SD0_CLKCNTL__DS0_MASK)
#define GLOBAL_SD0_CLKCNTL__DS0_RESET                                               0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_CLKCNTL__DS1_POS                                                 1
#define GLOBAL_SD0_CLKCNTL__DS1_WIDTH                                               1
#define GLOBAL_SD0_CLKCNTL__DS1_MASK                                                (0x1 << GLOBAL_SD0_CLKCNTL__DS1_POS)
#define GLOBAL_SD0_CLKCNTL__DS1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__DS1_POS)
#define GLOBAL_SD0_CLKCNTL__DS1_CLEAR                                               (~GLOBAL_SD0_CLKCNTL__DS1_MASK)
#define GLOBAL_SD0_CLKCNTL__DS1_RESET                                               0x0

/* Field HE definitions */
#define GLOBAL_SD0_CLKCNTL__HE_POS                                                  2
#define GLOBAL_SD0_CLKCNTL__HE_WIDTH                                                1
#define GLOBAL_SD0_CLKCNTL__HE_MASK                                                 (0x1 << GLOBAL_SD0_CLKCNTL__HE_POS)
#define GLOBAL_SD0_CLKCNTL__HE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__HE_POS)
#define GLOBAL_SD0_CLKCNTL__HE_CLEAR                                                (~GLOBAL_SD0_CLKCNTL__HE_MASK)
#define GLOBAL_SD0_CLKCNTL__HE_RESET                                                0x0

/* Field IE definitions */
#define GLOBAL_SD0_CLKCNTL__IE_POS                                                  3
#define GLOBAL_SD0_CLKCNTL__IE_WIDTH                                                1
#define GLOBAL_SD0_CLKCNTL__IE_MASK                                                 (0x1 << GLOBAL_SD0_CLKCNTL__IE_POS)
#define GLOBAL_SD0_CLKCNTL__IE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__IE_POS)
#define GLOBAL_SD0_CLKCNTL__IE_CLEAR                                                (~GLOBAL_SD0_CLKCNTL__IE_MASK)
#define GLOBAL_SD0_CLKCNTL__IE_RESET                                                0x1

/* Field PE definitions */
#define GLOBAL_SD0_CLKCNTL__PE_POS                                                  4
#define GLOBAL_SD0_CLKCNTL__PE_WIDTH                                                1
#define GLOBAL_SD0_CLKCNTL__PE_MASK                                                 (0x1 << GLOBAL_SD0_CLKCNTL__PE_POS)
#define GLOBAL_SD0_CLKCNTL__PE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__PE_POS)
#define GLOBAL_SD0_CLKCNTL__PE_CLEAR                                                (~GLOBAL_SD0_CLKCNTL__PE_MASK)
#define GLOBAL_SD0_CLKCNTL__PE_RESET                                                0x1

/* Field PS definitions */
#define GLOBAL_SD0_CLKCNTL__PS_POS                                                  5
#define GLOBAL_SD0_CLKCNTL__PS_WIDTH                                                1
#define GLOBAL_SD0_CLKCNTL__PS_MASK                                                 (0x1 << GLOBAL_SD0_CLKCNTL__PS_POS)
#define GLOBAL_SD0_CLKCNTL__PS_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__PS_POS)
#define GLOBAL_SD0_CLKCNTL__PS_CLEAR                                                (~GLOBAL_SD0_CLKCNTL__PS_MASK)
#define GLOBAL_SD0_CLKCNTL__PS_RESET                                                0x0

/* Field SL definitions */
#define GLOBAL_SD0_CLKCNTL__SL_POS                                                  6
#define GLOBAL_SD0_CLKCNTL__SL_WIDTH                                                1
#define GLOBAL_SD0_CLKCNTL__SL_MASK                                                 (0x1 << GLOBAL_SD0_CLKCNTL__SL_POS)
#define GLOBAL_SD0_CLKCNTL__SL_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__SL_POS)
#define GLOBAL_SD0_CLKCNTL__SL_CLEAR                                                (~GLOBAL_SD0_CLKCNTL__SL_MASK)
#define GLOBAL_SD0_CLKCNTL__SL_RESET                                                0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_CLKCNTL__ST0_POS                                                 7
#define GLOBAL_SD0_CLKCNTL__ST0_WIDTH                                               1
#define GLOBAL_SD0_CLKCNTL__ST0_MASK                                                (0x1 << GLOBAL_SD0_CLKCNTL__ST0_POS)
#define GLOBAL_SD0_CLKCNTL__ST0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__ST0_POS)
#define GLOBAL_SD0_CLKCNTL__ST0_CLEAR                                               (~GLOBAL_SD0_CLKCNTL__ST0_MASK)
#define GLOBAL_SD0_CLKCNTL__ST0_RESET                                               0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_CLKCNTL__ST1_POS                                                 8
#define GLOBAL_SD0_CLKCNTL__ST1_WIDTH                                               1
#define GLOBAL_SD0_CLKCNTL__ST1_MASK                                                (0x1 << GLOBAL_SD0_CLKCNTL__ST1_POS)
#define GLOBAL_SD0_CLKCNTL__ST1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD0_CLKCNTL__ST1_POS)
#define GLOBAL_SD0_CLKCNTL__ST1_CLEAR                                               (~GLOBAL_SD0_CLKCNTL__ST1_MASK)
#define GLOBAL_SD0_CLKCNTL__ST1_RESET                                               0x0


/* Register SD0_D1CNTL*/
#define GLOBAL_SD0_D1CNTL_OFFSET                                                    0x881C
#define GLOBAL_SD0_D1CNTL_SIZE                                                      32
#define GLOBAL_SD0_D1CNTL_RESET                                                     0x8

/* Fields for register SD0_D1CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_D1CNTL__DS0_POS                                                  0
#define GLOBAL_SD0_D1CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD0_D1CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD0_D1CNTL__DS0_POS)
#define GLOBAL_SD0_D1CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__DS0_POS)
#define GLOBAL_SD0_D1CNTL__DS0_CLEAR                                                (~GLOBAL_SD0_D1CNTL__DS0_MASK)
#define GLOBAL_SD0_D1CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_D1CNTL__DS1_POS                                                  1
#define GLOBAL_SD0_D1CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD0_D1CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD0_D1CNTL__DS1_POS)
#define GLOBAL_SD0_D1CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__DS1_POS)
#define GLOBAL_SD0_D1CNTL__DS1_CLEAR                                                (~GLOBAL_SD0_D1CNTL__DS1_MASK)
#define GLOBAL_SD0_D1CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD0_D1CNTL__HE_POS                                                   2
#define GLOBAL_SD0_D1CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD0_D1CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD0_D1CNTL__HE_POS)
#define GLOBAL_SD0_D1CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__HE_POS)
#define GLOBAL_SD0_D1CNTL__HE_CLEAR                                                 (~GLOBAL_SD0_D1CNTL__HE_MASK)
#define GLOBAL_SD0_D1CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD0_D1CNTL__IE_POS                                                   3
#define GLOBAL_SD0_D1CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD0_D1CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD0_D1CNTL__IE_POS)
#define GLOBAL_SD0_D1CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__IE_POS)
#define GLOBAL_SD0_D1CNTL__IE_CLEAR                                                 (~GLOBAL_SD0_D1CNTL__IE_MASK)
#define GLOBAL_SD0_D1CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD0_D1CNTL__PE_POS                                                   4
#define GLOBAL_SD0_D1CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD0_D1CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD0_D1CNTL__PE_POS)
#define GLOBAL_SD0_D1CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__PE_POS)
#define GLOBAL_SD0_D1CNTL__PE_CLEAR                                                 (~GLOBAL_SD0_D1CNTL__PE_MASK)
#define GLOBAL_SD0_D1CNTL__PE_RESET                                                 0x0

/* Field PS definitions */
#define GLOBAL_SD0_D1CNTL__PS_POS                                                   5
#define GLOBAL_SD0_D1CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD0_D1CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD0_D1CNTL__PS_POS)
#define GLOBAL_SD0_D1CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__PS_POS)
#define GLOBAL_SD0_D1CNTL__PS_CLEAR                                                 (~GLOBAL_SD0_D1CNTL__PS_MASK)
#define GLOBAL_SD0_D1CNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_SD0_D1CNTL__SL_POS                                                   6
#define GLOBAL_SD0_D1CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD0_D1CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD0_D1CNTL__SL_POS)
#define GLOBAL_SD0_D1CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__SL_POS)
#define GLOBAL_SD0_D1CNTL__SL_CLEAR                                                 (~GLOBAL_SD0_D1CNTL__SL_MASK)
#define GLOBAL_SD0_D1CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_D1CNTL__ST0_POS                                                  7
#define GLOBAL_SD0_D1CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD0_D1CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD0_D1CNTL__ST0_POS)
#define GLOBAL_SD0_D1CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__ST0_POS)
#define GLOBAL_SD0_D1CNTL__ST0_CLEAR                                                (~GLOBAL_SD0_D1CNTL__ST0_MASK)
#define GLOBAL_SD0_D1CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_D1CNTL__ST1_POS                                                  8
#define GLOBAL_SD0_D1CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD0_D1CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD0_D1CNTL__ST1_POS)
#define GLOBAL_SD0_D1CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D1CNTL__ST1_POS)
#define GLOBAL_SD0_D1CNTL__ST1_CLEAR                                                (~GLOBAL_SD0_D1CNTL__ST1_MASK)
#define GLOBAL_SD0_D1CNTL__ST1_RESET                                                0x0


/* Register SD0_D2CNTL*/
#define GLOBAL_SD0_D2CNTL_OFFSET                                                    0x8820
#define GLOBAL_SD0_D2CNTL_SIZE                                                      32
#define GLOBAL_SD0_D2CNTL_RESET                                                     0x8

/* Fields for register SD0_D2CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_D2CNTL__DS0_POS                                                  0
#define GLOBAL_SD0_D2CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD0_D2CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD0_D2CNTL__DS0_POS)
#define GLOBAL_SD0_D2CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__DS0_POS)
#define GLOBAL_SD0_D2CNTL__DS0_CLEAR                                                (~GLOBAL_SD0_D2CNTL__DS0_MASK)
#define GLOBAL_SD0_D2CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_D2CNTL__DS1_POS                                                  1
#define GLOBAL_SD0_D2CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD0_D2CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD0_D2CNTL__DS1_POS)
#define GLOBAL_SD0_D2CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__DS1_POS)
#define GLOBAL_SD0_D2CNTL__DS1_CLEAR                                                (~GLOBAL_SD0_D2CNTL__DS1_MASK)
#define GLOBAL_SD0_D2CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD0_D2CNTL__HE_POS                                                   2
#define GLOBAL_SD0_D2CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD0_D2CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD0_D2CNTL__HE_POS)
#define GLOBAL_SD0_D2CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__HE_POS)
#define GLOBAL_SD0_D2CNTL__HE_CLEAR                                                 (~GLOBAL_SD0_D2CNTL__HE_MASK)
#define GLOBAL_SD0_D2CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD0_D2CNTL__IE_POS                                                   3
#define GLOBAL_SD0_D2CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD0_D2CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD0_D2CNTL__IE_POS)
#define GLOBAL_SD0_D2CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__IE_POS)
#define GLOBAL_SD0_D2CNTL__IE_CLEAR                                                 (~GLOBAL_SD0_D2CNTL__IE_MASK)
#define GLOBAL_SD0_D2CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD0_D2CNTL__PE_POS                                                   4
#define GLOBAL_SD0_D2CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD0_D2CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD0_D2CNTL__PE_POS)
#define GLOBAL_SD0_D2CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__PE_POS)
#define GLOBAL_SD0_D2CNTL__PE_CLEAR                                                 (~GLOBAL_SD0_D2CNTL__PE_MASK)
#define GLOBAL_SD0_D2CNTL__PE_RESET                                                 0x0

/* Field PS definitions */
#define GLOBAL_SD0_D2CNTL__PS_POS                                                   5
#define GLOBAL_SD0_D2CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD0_D2CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD0_D2CNTL__PS_POS)
#define GLOBAL_SD0_D2CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__PS_POS)
#define GLOBAL_SD0_D2CNTL__PS_CLEAR                                                 (~GLOBAL_SD0_D2CNTL__PS_MASK)
#define GLOBAL_SD0_D2CNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_SD0_D2CNTL__SL_POS                                                   6
#define GLOBAL_SD0_D2CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD0_D2CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD0_D2CNTL__SL_POS)
#define GLOBAL_SD0_D2CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__SL_POS)
#define GLOBAL_SD0_D2CNTL__SL_CLEAR                                                 (~GLOBAL_SD0_D2CNTL__SL_MASK)
#define GLOBAL_SD0_D2CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_D2CNTL__ST0_POS                                                  7
#define GLOBAL_SD0_D2CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD0_D2CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD0_D2CNTL__ST0_POS)
#define GLOBAL_SD0_D2CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__ST0_POS)
#define GLOBAL_SD0_D2CNTL__ST0_CLEAR                                                (~GLOBAL_SD0_D2CNTL__ST0_MASK)
#define GLOBAL_SD0_D2CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_D2CNTL__ST1_POS                                                  8
#define GLOBAL_SD0_D2CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD0_D2CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD0_D2CNTL__ST1_POS)
#define GLOBAL_SD0_D2CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D2CNTL__ST1_POS)
#define GLOBAL_SD0_D2CNTL__ST1_CLEAR                                                (~GLOBAL_SD0_D2CNTL__ST1_MASK)
#define GLOBAL_SD0_D2CNTL__ST1_RESET                                                0x0


/* Register SD0_D3CNTL*/
#define GLOBAL_SD0_D3CNTL_OFFSET                                                    0x8824
#define GLOBAL_SD0_D3CNTL_SIZE                                                      32
#define GLOBAL_SD0_D3CNTL_RESET                                                     0x8

/* Fields for register SD0_D3CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD0_D3CNTL__DS0_POS                                                  0
#define GLOBAL_SD0_D3CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD0_D3CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD0_D3CNTL__DS0_POS)
#define GLOBAL_SD0_D3CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__DS0_POS)
#define GLOBAL_SD0_D3CNTL__DS0_CLEAR                                                (~GLOBAL_SD0_D3CNTL__DS0_MASK)
#define GLOBAL_SD0_D3CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD0_D3CNTL__DS1_POS                                                  1
#define GLOBAL_SD0_D3CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD0_D3CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD0_D3CNTL__DS1_POS)
#define GLOBAL_SD0_D3CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__DS1_POS)
#define GLOBAL_SD0_D3CNTL__DS1_CLEAR                                                (~GLOBAL_SD0_D3CNTL__DS1_MASK)
#define GLOBAL_SD0_D3CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD0_D3CNTL__HE_POS                                                   2
#define GLOBAL_SD0_D3CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD0_D3CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD0_D3CNTL__HE_POS)
#define GLOBAL_SD0_D3CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__HE_POS)
#define GLOBAL_SD0_D3CNTL__HE_CLEAR                                                 (~GLOBAL_SD0_D3CNTL__HE_MASK)
#define GLOBAL_SD0_D3CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD0_D3CNTL__IE_POS                                                   3
#define GLOBAL_SD0_D3CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD0_D3CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD0_D3CNTL__IE_POS)
#define GLOBAL_SD0_D3CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__IE_POS)
#define GLOBAL_SD0_D3CNTL__IE_CLEAR                                                 (~GLOBAL_SD0_D3CNTL__IE_MASK)
#define GLOBAL_SD0_D3CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD0_D3CNTL__PE_POS                                                   4
#define GLOBAL_SD0_D3CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD0_D3CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD0_D3CNTL__PE_POS)
#define GLOBAL_SD0_D3CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__PE_POS)
#define GLOBAL_SD0_D3CNTL__PE_CLEAR                                                 (~GLOBAL_SD0_D3CNTL__PE_MASK)
#define GLOBAL_SD0_D3CNTL__PE_RESET                                                 0x0

/* Field PS definitions */
#define GLOBAL_SD0_D3CNTL__PS_POS                                                   5
#define GLOBAL_SD0_D3CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD0_D3CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD0_D3CNTL__PS_POS)
#define GLOBAL_SD0_D3CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__PS_POS)
#define GLOBAL_SD0_D3CNTL__PS_CLEAR                                                 (~GLOBAL_SD0_D3CNTL__PS_MASK)
#define GLOBAL_SD0_D3CNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_SD0_D3CNTL__SL_POS                                                   6
#define GLOBAL_SD0_D3CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD0_D3CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD0_D3CNTL__SL_POS)
#define GLOBAL_SD0_D3CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__SL_POS)
#define GLOBAL_SD0_D3CNTL__SL_CLEAR                                                 (~GLOBAL_SD0_D3CNTL__SL_MASK)
#define GLOBAL_SD0_D3CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD0_D3CNTL__ST0_POS                                                  7
#define GLOBAL_SD0_D3CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD0_D3CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD0_D3CNTL__ST0_POS)
#define GLOBAL_SD0_D3CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__ST0_POS)
#define GLOBAL_SD0_D3CNTL__ST0_CLEAR                                                (~GLOBAL_SD0_D3CNTL__ST0_MASK)
#define GLOBAL_SD0_D3CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD0_D3CNTL__ST1_POS                                                  8
#define GLOBAL_SD0_D3CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD0_D3CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD0_D3CNTL__ST1_POS)
#define GLOBAL_SD0_D3CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD0_D3CNTL__ST1_POS)
#define GLOBAL_SD0_D3CNTL__ST1_CLEAR                                                (~GLOBAL_SD0_D3CNTL__ST1_MASK)
#define GLOBAL_SD0_D3CNTL__ST1_RESET                                                0x0


/* Register XTAL24M_INCNTL*/
#define GLOBAL_XTAL24M_INCNTL_OFFSET                                                0x8828
#define GLOBAL_XTAL24M_INCNTL_SIZE                                                  32
#define GLOBAL_XTAL24M_INCNTL_RESET                                                 0xc

/* Fields for register XTAL24M_INCNTL */

/* Field DS0 definitions */
#define GLOBAL_XTAL24M_INCNTL__DS0_POS                                              0
#define GLOBAL_XTAL24M_INCNTL__DS0_WIDTH                                            1
#define GLOBAL_XTAL24M_INCNTL__DS0_MASK                                             (0x1 << GLOBAL_XTAL24M_INCNTL__DS0_POS)
#define GLOBAL_XTAL24M_INCNTL__DS0_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XTAL24M_INCNTL__DS0_POS)
#define GLOBAL_XTAL24M_INCNTL__DS0_CLEAR                                            (~GLOBAL_XTAL24M_INCNTL__DS0_MASK)
#define GLOBAL_XTAL24M_INCNTL__DS0_RESET                                            0x0

/* Field DS1 definitions */
#define GLOBAL_XTAL24M_INCNTL__DS1_POS                                              1
#define GLOBAL_XTAL24M_INCNTL__DS1_WIDTH                                            1
#define GLOBAL_XTAL24M_INCNTL__DS1_MASK                                             (0x1 << GLOBAL_XTAL24M_INCNTL__DS1_POS)
#define GLOBAL_XTAL24M_INCNTL__DS1_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XTAL24M_INCNTL__DS1_POS)
#define GLOBAL_XTAL24M_INCNTL__DS1_CLEAR                                            (~GLOBAL_XTAL24M_INCNTL__DS1_MASK)
#define GLOBAL_XTAL24M_INCNTL__DS1_RESET                                            0x0

/* Field DS2 definitions */
#define GLOBAL_XTAL24M_INCNTL__DS2_POS                                              2
#define GLOBAL_XTAL24M_INCNTL__DS2_WIDTH                                            1
#define GLOBAL_XTAL24M_INCNTL__DS2_MASK                                             (0x1 << GLOBAL_XTAL24M_INCNTL__DS2_POS)
#define GLOBAL_XTAL24M_INCNTL__DS2_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XTAL24M_INCNTL__DS2_POS)
#define GLOBAL_XTAL24M_INCNTL__DS2_CLEAR                                            (~GLOBAL_XTAL24M_INCNTL__DS2_MASK)
#define GLOBAL_XTAL24M_INCNTL__DS2_RESET                                            0x1

/* Field XE definitions */
#define GLOBAL_XTAL24M_INCNTL__XE_POS                                               3
#define GLOBAL_XTAL24M_INCNTL__XE_WIDTH                                             1
#define GLOBAL_XTAL24M_INCNTL__XE_MASK                                              (0x1 << GLOBAL_XTAL24M_INCNTL__XE_POS)
#define GLOBAL_XTAL24M_INCNTL__XE_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XTAL24M_INCNTL__XE_POS)
#define GLOBAL_XTAL24M_INCNTL__XE_CLEAR                                             (~GLOBAL_XTAL24M_INCNTL__XE_MASK)
#define GLOBAL_XTAL24M_INCNTL__XE_RESET                                             0x1


/* Register CAMERA_MUTECNTL*/
#define GLOBAL_CAMERA_MUTECNTL_OFFSET                                               0x882C
#define GLOBAL_CAMERA_MUTECNTL_SIZE                                                 32
#define GLOBAL_CAMERA_MUTECNTL_RESET                                                0x18

/* Fields for register CAMERA_MUTECNTL */

/* Field DS0 definitions */
#define GLOBAL_CAMERA_MUTECNTL__DS0_POS                                             0
#define GLOBAL_CAMERA_MUTECNTL__DS0_WIDTH                                           1
#define GLOBAL_CAMERA_MUTECNTL__DS0_MASK                                            (0x1 << GLOBAL_CAMERA_MUTECNTL__DS0_POS)
#define GLOBAL_CAMERA_MUTECNTL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__DS0_POS)
#define GLOBAL_CAMERA_MUTECNTL__DS0_CLEAR                                           (~GLOBAL_CAMERA_MUTECNTL__DS0_MASK)
#define GLOBAL_CAMERA_MUTECNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_CAMERA_MUTECNTL__DS1_POS                                             1
#define GLOBAL_CAMERA_MUTECNTL__DS1_WIDTH                                           1
#define GLOBAL_CAMERA_MUTECNTL__DS1_MASK                                            (0x1 << GLOBAL_CAMERA_MUTECNTL__DS1_POS)
#define GLOBAL_CAMERA_MUTECNTL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__DS1_POS)
#define GLOBAL_CAMERA_MUTECNTL__DS1_CLEAR                                           (~GLOBAL_CAMERA_MUTECNTL__DS1_MASK)
#define GLOBAL_CAMERA_MUTECNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_CAMERA_MUTECNTL__HE_POS                                              2
#define GLOBAL_CAMERA_MUTECNTL__HE_WIDTH                                            1
#define GLOBAL_CAMERA_MUTECNTL__HE_MASK                                             (0x1 << GLOBAL_CAMERA_MUTECNTL__HE_POS)
#define GLOBAL_CAMERA_MUTECNTL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__HE_POS)
#define GLOBAL_CAMERA_MUTECNTL__HE_CLEAR                                            (~GLOBAL_CAMERA_MUTECNTL__HE_MASK)
#define GLOBAL_CAMERA_MUTECNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_CAMERA_MUTECNTL__IE_POS                                              3
#define GLOBAL_CAMERA_MUTECNTL__IE_WIDTH                                            1
#define GLOBAL_CAMERA_MUTECNTL__IE_MASK                                             (0x1 << GLOBAL_CAMERA_MUTECNTL__IE_POS)
#define GLOBAL_CAMERA_MUTECNTL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__IE_POS)
#define GLOBAL_CAMERA_MUTECNTL__IE_CLEAR                                            (~GLOBAL_CAMERA_MUTECNTL__IE_MASK)
#define GLOBAL_CAMERA_MUTECNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_CAMERA_MUTECNTL__PE_POS                                              4
#define GLOBAL_CAMERA_MUTECNTL__PE_WIDTH                                            1
#define GLOBAL_CAMERA_MUTECNTL__PE_MASK                                             (0x1 << GLOBAL_CAMERA_MUTECNTL__PE_POS)
#define GLOBAL_CAMERA_MUTECNTL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__PE_POS)
#define GLOBAL_CAMERA_MUTECNTL__PE_CLEAR                                            (~GLOBAL_CAMERA_MUTECNTL__PE_MASK)
#define GLOBAL_CAMERA_MUTECNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define GLOBAL_CAMERA_MUTECNTL__PS_POS                                              5
#define GLOBAL_CAMERA_MUTECNTL__PS_WIDTH                                            1
#define GLOBAL_CAMERA_MUTECNTL__PS_MASK                                             (0x1 << GLOBAL_CAMERA_MUTECNTL__PS_POS)
#define GLOBAL_CAMERA_MUTECNTL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__PS_POS)
#define GLOBAL_CAMERA_MUTECNTL__PS_CLEAR                                            (~GLOBAL_CAMERA_MUTECNTL__PS_MASK)
#define GLOBAL_CAMERA_MUTECNTL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_CAMERA_MUTECNTL__SL_POS                                              6
#define GLOBAL_CAMERA_MUTECNTL__SL_WIDTH                                            1
#define GLOBAL_CAMERA_MUTECNTL__SL_MASK                                             (0x1 << GLOBAL_CAMERA_MUTECNTL__SL_POS)
#define GLOBAL_CAMERA_MUTECNTL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__SL_POS)
#define GLOBAL_CAMERA_MUTECNTL__SL_CLEAR                                            (~GLOBAL_CAMERA_MUTECNTL__SL_MASK)
#define GLOBAL_CAMERA_MUTECNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_CAMERA_MUTECNTL__ST0_POS                                             7
#define GLOBAL_CAMERA_MUTECNTL__ST0_WIDTH                                           1
#define GLOBAL_CAMERA_MUTECNTL__ST0_MASK                                            (0x1 << GLOBAL_CAMERA_MUTECNTL__ST0_POS)
#define GLOBAL_CAMERA_MUTECNTL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__ST0_POS)
#define GLOBAL_CAMERA_MUTECNTL__ST0_CLEAR                                           (~GLOBAL_CAMERA_MUTECNTL__ST0_MASK)
#define GLOBAL_CAMERA_MUTECNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_CAMERA_MUTECNTL__ST1_POS                                             8
#define GLOBAL_CAMERA_MUTECNTL__ST1_WIDTH                                           1
#define GLOBAL_CAMERA_MUTECNTL__ST1_MASK                                            (0x1 << GLOBAL_CAMERA_MUTECNTL__ST1_POS)
#define GLOBAL_CAMERA_MUTECNTL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_CAMERA_MUTECNTL__ST1_POS)
#define GLOBAL_CAMERA_MUTECNTL__ST1_CLEAR                                           (~GLOBAL_CAMERA_MUTECNTL__ST1_MASK)
#define GLOBAL_CAMERA_MUTECNTL__ST1_RESET                                           0x0


/* Register AUDIO_MUTECNTL*/
#define GLOBAL_AUDIO_MUTECNTL_OFFSET                                                0x8830
#define GLOBAL_AUDIO_MUTECNTL_SIZE                                                  32
#define GLOBAL_AUDIO_MUTECNTL_RESET                                                 0x18

/* Fields for register AUDIO_MUTECNTL */

/* Field DS0 definitions */
#define GLOBAL_AUDIO_MUTECNTL__DS0_POS                                              0
#define GLOBAL_AUDIO_MUTECNTL__DS0_WIDTH                                            1
#define GLOBAL_AUDIO_MUTECNTL__DS0_MASK                                             (0x1 << GLOBAL_AUDIO_MUTECNTL__DS0_POS)
#define GLOBAL_AUDIO_MUTECNTL__DS0_SET(x)                                           (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__DS0_POS)
#define GLOBAL_AUDIO_MUTECNTL__DS0_CLEAR                                            (~GLOBAL_AUDIO_MUTECNTL__DS0_MASK)
#define GLOBAL_AUDIO_MUTECNTL__DS0_RESET                                            0x0

/* Field DS1 definitions */
#define GLOBAL_AUDIO_MUTECNTL__DS1_POS                                              1
#define GLOBAL_AUDIO_MUTECNTL__DS1_WIDTH                                            1
#define GLOBAL_AUDIO_MUTECNTL__DS1_MASK                                             (0x1 << GLOBAL_AUDIO_MUTECNTL__DS1_POS)
#define GLOBAL_AUDIO_MUTECNTL__DS1_SET(x)                                           (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__DS1_POS)
#define GLOBAL_AUDIO_MUTECNTL__DS1_CLEAR                                            (~GLOBAL_AUDIO_MUTECNTL__DS1_MASK)
#define GLOBAL_AUDIO_MUTECNTL__DS1_RESET                                            0x0

/* Field HE definitions */
#define GLOBAL_AUDIO_MUTECNTL__HE_POS                                               2
#define GLOBAL_AUDIO_MUTECNTL__HE_WIDTH                                             1
#define GLOBAL_AUDIO_MUTECNTL__HE_MASK                                              (0x1 << GLOBAL_AUDIO_MUTECNTL__HE_POS)
#define GLOBAL_AUDIO_MUTECNTL__HE_SET(x)                                            (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__HE_POS)
#define GLOBAL_AUDIO_MUTECNTL__HE_CLEAR                                             (~GLOBAL_AUDIO_MUTECNTL__HE_MASK)
#define GLOBAL_AUDIO_MUTECNTL__HE_RESET                                             0x0

/* Field IE definitions */
#define GLOBAL_AUDIO_MUTECNTL__IE_POS                                               3
#define GLOBAL_AUDIO_MUTECNTL__IE_WIDTH                                             1
#define GLOBAL_AUDIO_MUTECNTL__IE_MASK                                              (0x1 << GLOBAL_AUDIO_MUTECNTL__IE_POS)
#define GLOBAL_AUDIO_MUTECNTL__IE_SET(x)                                            (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__IE_POS)
#define GLOBAL_AUDIO_MUTECNTL__IE_CLEAR                                             (~GLOBAL_AUDIO_MUTECNTL__IE_MASK)
#define GLOBAL_AUDIO_MUTECNTL__IE_RESET                                             0x1

/* Field PE definitions */
#define GLOBAL_AUDIO_MUTECNTL__PE_POS                                               4
#define GLOBAL_AUDIO_MUTECNTL__PE_WIDTH                                             1
#define GLOBAL_AUDIO_MUTECNTL__PE_MASK                                              (0x1 << GLOBAL_AUDIO_MUTECNTL__PE_POS)
#define GLOBAL_AUDIO_MUTECNTL__PE_SET(x)                                            (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__PE_POS)
#define GLOBAL_AUDIO_MUTECNTL__PE_CLEAR                                             (~GLOBAL_AUDIO_MUTECNTL__PE_MASK)
#define GLOBAL_AUDIO_MUTECNTL__PE_RESET                                             0x1

/* Field PS definitions */
#define GLOBAL_AUDIO_MUTECNTL__PS_POS                                               5
#define GLOBAL_AUDIO_MUTECNTL__PS_WIDTH                                             1
#define GLOBAL_AUDIO_MUTECNTL__PS_MASK                                              (0x1 << GLOBAL_AUDIO_MUTECNTL__PS_POS)
#define GLOBAL_AUDIO_MUTECNTL__PS_SET(x)                                            (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__PS_POS)
#define GLOBAL_AUDIO_MUTECNTL__PS_CLEAR                                             (~GLOBAL_AUDIO_MUTECNTL__PS_MASK)
#define GLOBAL_AUDIO_MUTECNTL__PS_RESET                                             0x0

/* Field SL definitions */
#define GLOBAL_AUDIO_MUTECNTL__SL_POS                                               6
#define GLOBAL_AUDIO_MUTECNTL__SL_WIDTH                                             1
#define GLOBAL_AUDIO_MUTECNTL__SL_MASK                                              (0x1 << GLOBAL_AUDIO_MUTECNTL__SL_POS)
#define GLOBAL_AUDIO_MUTECNTL__SL_SET(x)                                            (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__SL_POS)
#define GLOBAL_AUDIO_MUTECNTL__SL_CLEAR                                             (~GLOBAL_AUDIO_MUTECNTL__SL_MASK)
#define GLOBAL_AUDIO_MUTECNTL__SL_RESET                                             0x0

/* Field ST0 definitions */
#define GLOBAL_AUDIO_MUTECNTL__ST0_POS                                              7
#define GLOBAL_AUDIO_MUTECNTL__ST0_WIDTH                                            1
#define GLOBAL_AUDIO_MUTECNTL__ST0_MASK                                             (0x1 << GLOBAL_AUDIO_MUTECNTL__ST0_POS)
#define GLOBAL_AUDIO_MUTECNTL__ST0_SET(x)                                           (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__ST0_POS)
#define GLOBAL_AUDIO_MUTECNTL__ST0_CLEAR                                            (~GLOBAL_AUDIO_MUTECNTL__ST0_MASK)
#define GLOBAL_AUDIO_MUTECNTL__ST0_RESET                                            0x0

/* Field ST1 definitions */
#define GLOBAL_AUDIO_MUTECNTL__ST1_POS                                              8
#define GLOBAL_AUDIO_MUTECNTL__ST1_WIDTH                                            1
#define GLOBAL_AUDIO_MUTECNTL__ST1_MASK                                             (0x1 << GLOBAL_AUDIO_MUTECNTL__ST1_POS)
#define GLOBAL_AUDIO_MUTECNTL__ST1_SET(x)                                           (((x) & 0x1 ) << GLOBAL_AUDIO_MUTECNTL__ST1_POS)
#define GLOBAL_AUDIO_MUTECNTL__ST1_CLEAR                                            (~GLOBAL_AUDIO_MUTECNTL__ST1_MASK)
#define GLOBAL_AUDIO_MUTECNTL__ST1_RESET                                            0x0


/* Register SD1_CMDCNTL*/
#define GLOBAL_SD1_CMDCNTL_OFFSET                                                   0x8834
#define GLOBAL_SD1_CMDCNTL_SIZE                                                     32
#define GLOBAL_SD1_CMDCNTL_RESET                                                    0x38

/* Fields for register SD1_CMDCNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_CMDCNTL__DS0_POS                                                 0
#define GLOBAL_SD1_CMDCNTL__DS0_WIDTH                                               1
#define GLOBAL_SD1_CMDCNTL__DS0_MASK                                                (0x1 << GLOBAL_SD1_CMDCNTL__DS0_POS)
#define GLOBAL_SD1_CMDCNTL__DS0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__DS0_POS)
#define GLOBAL_SD1_CMDCNTL__DS0_CLEAR                                               (~GLOBAL_SD1_CMDCNTL__DS0_MASK)
#define GLOBAL_SD1_CMDCNTL__DS0_RESET                                               0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_CMDCNTL__DS1_POS                                                 1
#define GLOBAL_SD1_CMDCNTL__DS1_WIDTH                                               1
#define GLOBAL_SD1_CMDCNTL__DS1_MASK                                                (0x1 << GLOBAL_SD1_CMDCNTL__DS1_POS)
#define GLOBAL_SD1_CMDCNTL__DS1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__DS1_POS)
#define GLOBAL_SD1_CMDCNTL__DS1_CLEAR                                               (~GLOBAL_SD1_CMDCNTL__DS1_MASK)
#define GLOBAL_SD1_CMDCNTL__DS1_RESET                                               0x0

/* Field HE definitions */
#define GLOBAL_SD1_CMDCNTL__HE_POS                                                  2
#define GLOBAL_SD1_CMDCNTL__HE_WIDTH                                                1
#define GLOBAL_SD1_CMDCNTL__HE_MASK                                                 (0x1 << GLOBAL_SD1_CMDCNTL__HE_POS)
#define GLOBAL_SD1_CMDCNTL__HE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__HE_POS)
#define GLOBAL_SD1_CMDCNTL__HE_CLEAR                                                (~GLOBAL_SD1_CMDCNTL__HE_MASK)
#define GLOBAL_SD1_CMDCNTL__HE_RESET                                                0x0

/* Field IE definitions */
#define GLOBAL_SD1_CMDCNTL__IE_POS                                                  3
#define GLOBAL_SD1_CMDCNTL__IE_WIDTH                                                1
#define GLOBAL_SD1_CMDCNTL__IE_MASK                                                 (0x1 << GLOBAL_SD1_CMDCNTL__IE_POS)
#define GLOBAL_SD1_CMDCNTL__IE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__IE_POS)
#define GLOBAL_SD1_CMDCNTL__IE_CLEAR                                                (~GLOBAL_SD1_CMDCNTL__IE_MASK)
#define GLOBAL_SD1_CMDCNTL__IE_RESET                                                0x1

/* Field PE definitions */
#define GLOBAL_SD1_CMDCNTL__PE_POS                                                  4
#define GLOBAL_SD1_CMDCNTL__PE_WIDTH                                                1
#define GLOBAL_SD1_CMDCNTL__PE_MASK                                                 (0x1 << GLOBAL_SD1_CMDCNTL__PE_POS)
#define GLOBAL_SD1_CMDCNTL__PE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__PE_POS)
#define GLOBAL_SD1_CMDCNTL__PE_CLEAR                                                (~GLOBAL_SD1_CMDCNTL__PE_MASK)
#define GLOBAL_SD1_CMDCNTL__PE_RESET                                                0x1

/* Field PS definitions */
#define GLOBAL_SD1_CMDCNTL__PS_POS                                                  5
#define GLOBAL_SD1_CMDCNTL__PS_WIDTH                                                1
#define GLOBAL_SD1_CMDCNTL__PS_MASK                                                 (0x1 << GLOBAL_SD1_CMDCNTL__PS_POS)
#define GLOBAL_SD1_CMDCNTL__PS_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__PS_POS)
#define GLOBAL_SD1_CMDCNTL__PS_CLEAR                                                (~GLOBAL_SD1_CMDCNTL__PS_MASK)
#define GLOBAL_SD1_CMDCNTL__PS_RESET                                                0x1

/* Field SL definitions */
#define GLOBAL_SD1_CMDCNTL__SL_POS                                                  6
#define GLOBAL_SD1_CMDCNTL__SL_WIDTH                                                1
#define GLOBAL_SD1_CMDCNTL__SL_MASK                                                 (0x1 << GLOBAL_SD1_CMDCNTL__SL_POS)
#define GLOBAL_SD1_CMDCNTL__SL_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__SL_POS)
#define GLOBAL_SD1_CMDCNTL__SL_CLEAR                                                (~GLOBAL_SD1_CMDCNTL__SL_MASK)
#define GLOBAL_SD1_CMDCNTL__SL_RESET                                                0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_CMDCNTL__ST0_POS                                                 7
#define GLOBAL_SD1_CMDCNTL__ST0_WIDTH                                               1
#define GLOBAL_SD1_CMDCNTL__ST0_MASK                                                (0x1 << GLOBAL_SD1_CMDCNTL__ST0_POS)
#define GLOBAL_SD1_CMDCNTL__ST0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__ST0_POS)
#define GLOBAL_SD1_CMDCNTL__ST0_CLEAR                                               (~GLOBAL_SD1_CMDCNTL__ST0_MASK)
#define GLOBAL_SD1_CMDCNTL__ST0_RESET                                               0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_CMDCNTL__ST1_POS                                                 8
#define GLOBAL_SD1_CMDCNTL__ST1_WIDTH                                               1
#define GLOBAL_SD1_CMDCNTL__ST1_MASK                                                (0x1 << GLOBAL_SD1_CMDCNTL__ST1_POS)
#define GLOBAL_SD1_CMDCNTL__ST1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CMDCNTL__ST1_POS)
#define GLOBAL_SD1_CMDCNTL__ST1_CLEAR                                               (~GLOBAL_SD1_CMDCNTL__ST1_MASK)
#define GLOBAL_SD1_CMDCNTL__ST1_RESET                                               0x0


/* Register SD1_CLKCNTL*/
#define GLOBAL_SD1_CLKCNTL_OFFSET                                                   0x8838
#define GLOBAL_SD1_CLKCNTL_SIZE                                                     32
#define GLOBAL_SD1_CLKCNTL_RESET                                                    0x38

/* Fields for register SD1_CLKCNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_CLKCNTL__DS0_POS                                                 0
#define GLOBAL_SD1_CLKCNTL__DS0_WIDTH                                               1
#define GLOBAL_SD1_CLKCNTL__DS0_MASK                                                (0x1 << GLOBAL_SD1_CLKCNTL__DS0_POS)
#define GLOBAL_SD1_CLKCNTL__DS0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__DS0_POS)
#define GLOBAL_SD1_CLKCNTL__DS0_CLEAR                                               (~GLOBAL_SD1_CLKCNTL__DS0_MASK)
#define GLOBAL_SD1_CLKCNTL__DS0_RESET                                               0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_CLKCNTL__DS1_POS                                                 1
#define GLOBAL_SD1_CLKCNTL__DS1_WIDTH                                               1
#define GLOBAL_SD1_CLKCNTL__DS1_MASK                                                (0x1 << GLOBAL_SD1_CLKCNTL__DS1_POS)
#define GLOBAL_SD1_CLKCNTL__DS1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__DS1_POS)
#define GLOBAL_SD1_CLKCNTL__DS1_CLEAR                                               (~GLOBAL_SD1_CLKCNTL__DS1_MASK)
#define GLOBAL_SD1_CLKCNTL__DS1_RESET                                               0x0

/* Field HE definitions */
#define GLOBAL_SD1_CLKCNTL__HE_POS                                                  2
#define GLOBAL_SD1_CLKCNTL__HE_WIDTH                                                1
#define GLOBAL_SD1_CLKCNTL__HE_MASK                                                 (0x1 << GLOBAL_SD1_CLKCNTL__HE_POS)
#define GLOBAL_SD1_CLKCNTL__HE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__HE_POS)
#define GLOBAL_SD1_CLKCNTL__HE_CLEAR                                                (~GLOBAL_SD1_CLKCNTL__HE_MASK)
#define GLOBAL_SD1_CLKCNTL__HE_RESET                                                0x0

/* Field IE definitions */
#define GLOBAL_SD1_CLKCNTL__IE_POS                                                  3
#define GLOBAL_SD1_CLKCNTL__IE_WIDTH                                                1
#define GLOBAL_SD1_CLKCNTL__IE_MASK                                                 (0x1 << GLOBAL_SD1_CLKCNTL__IE_POS)
#define GLOBAL_SD1_CLKCNTL__IE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__IE_POS)
#define GLOBAL_SD1_CLKCNTL__IE_CLEAR                                                (~GLOBAL_SD1_CLKCNTL__IE_MASK)
#define GLOBAL_SD1_CLKCNTL__IE_RESET                                                0x1

/* Field PE definitions */
#define GLOBAL_SD1_CLKCNTL__PE_POS                                                  4
#define GLOBAL_SD1_CLKCNTL__PE_WIDTH                                                1
#define GLOBAL_SD1_CLKCNTL__PE_MASK                                                 (0x1 << GLOBAL_SD1_CLKCNTL__PE_POS)
#define GLOBAL_SD1_CLKCNTL__PE_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__PE_POS)
#define GLOBAL_SD1_CLKCNTL__PE_CLEAR                                                (~GLOBAL_SD1_CLKCNTL__PE_MASK)
#define GLOBAL_SD1_CLKCNTL__PE_RESET                                                0x1

/* Field PS definitions */
#define GLOBAL_SD1_CLKCNTL__PS_POS                                                  5
#define GLOBAL_SD1_CLKCNTL__PS_WIDTH                                                1
#define GLOBAL_SD1_CLKCNTL__PS_MASK                                                 (0x1 << GLOBAL_SD1_CLKCNTL__PS_POS)
#define GLOBAL_SD1_CLKCNTL__PS_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__PS_POS)
#define GLOBAL_SD1_CLKCNTL__PS_CLEAR                                                (~GLOBAL_SD1_CLKCNTL__PS_MASK)
#define GLOBAL_SD1_CLKCNTL__PS_RESET                                                0x1

/* Field SL definitions */
#define GLOBAL_SD1_CLKCNTL__SL_POS                                                  6
#define GLOBAL_SD1_CLKCNTL__SL_WIDTH                                                1
#define GLOBAL_SD1_CLKCNTL__SL_MASK                                                 (0x1 << GLOBAL_SD1_CLKCNTL__SL_POS)
#define GLOBAL_SD1_CLKCNTL__SL_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__SL_POS)
#define GLOBAL_SD1_CLKCNTL__SL_CLEAR                                                (~GLOBAL_SD1_CLKCNTL__SL_MASK)
#define GLOBAL_SD1_CLKCNTL__SL_RESET                                                0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_CLKCNTL__ST0_POS                                                 7
#define GLOBAL_SD1_CLKCNTL__ST0_WIDTH                                               1
#define GLOBAL_SD1_CLKCNTL__ST0_MASK                                                (0x1 << GLOBAL_SD1_CLKCNTL__ST0_POS)
#define GLOBAL_SD1_CLKCNTL__ST0_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__ST0_POS)
#define GLOBAL_SD1_CLKCNTL__ST0_CLEAR                                               (~GLOBAL_SD1_CLKCNTL__ST0_MASK)
#define GLOBAL_SD1_CLKCNTL__ST0_RESET                                               0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_CLKCNTL__ST1_POS                                                 8
#define GLOBAL_SD1_CLKCNTL__ST1_WIDTH                                               1
#define GLOBAL_SD1_CLKCNTL__ST1_MASK                                                (0x1 << GLOBAL_SD1_CLKCNTL__ST1_POS)
#define GLOBAL_SD1_CLKCNTL__ST1_SET(x)                                              (((x) & 0x1 ) << GLOBAL_SD1_CLKCNTL__ST1_POS)
#define GLOBAL_SD1_CLKCNTL__ST1_CLEAR                                               (~GLOBAL_SD1_CLKCNTL__ST1_MASK)
#define GLOBAL_SD1_CLKCNTL__ST1_RESET                                               0x0


/* Register SD1_D0CNTL*/
#define GLOBAL_SD1_D0CNTL_OFFSET                                                    0x883C
#define GLOBAL_SD1_D0CNTL_SIZE                                                      32
#define GLOBAL_SD1_D0CNTL_RESET                                                     0x38

/* Fields for register SD1_D0CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_D0CNTL__DS0_POS                                                  0
#define GLOBAL_SD1_D0CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD1_D0CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD1_D0CNTL__DS0_POS)
#define GLOBAL_SD1_D0CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__DS0_POS)
#define GLOBAL_SD1_D0CNTL__DS0_CLEAR                                                (~GLOBAL_SD1_D0CNTL__DS0_MASK)
#define GLOBAL_SD1_D0CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_D0CNTL__DS1_POS                                                  1
#define GLOBAL_SD1_D0CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD1_D0CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD1_D0CNTL__DS1_POS)
#define GLOBAL_SD1_D0CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__DS1_POS)
#define GLOBAL_SD1_D0CNTL__DS1_CLEAR                                                (~GLOBAL_SD1_D0CNTL__DS1_MASK)
#define GLOBAL_SD1_D0CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD1_D0CNTL__HE_POS                                                   2
#define GLOBAL_SD1_D0CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD1_D0CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD1_D0CNTL__HE_POS)
#define GLOBAL_SD1_D0CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__HE_POS)
#define GLOBAL_SD1_D0CNTL__HE_CLEAR                                                 (~GLOBAL_SD1_D0CNTL__HE_MASK)
#define GLOBAL_SD1_D0CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD1_D0CNTL__IE_POS                                                   3
#define GLOBAL_SD1_D0CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD1_D0CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD1_D0CNTL__IE_POS)
#define GLOBAL_SD1_D0CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__IE_POS)
#define GLOBAL_SD1_D0CNTL__IE_CLEAR                                                 (~GLOBAL_SD1_D0CNTL__IE_MASK)
#define GLOBAL_SD1_D0CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD1_D0CNTL__PE_POS                                                   4
#define GLOBAL_SD1_D0CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD1_D0CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD1_D0CNTL__PE_POS)
#define GLOBAL_SD1_D0CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__PE_POS)
#define GLOBAL_SD1_D0CNTL__PE_CLEAR                                                 (~GLOBAL_SD1_D0CNTL__PE_MASK)
#define GLOBAL_SD1_D0CNTL__PE_RESET                                                 0x1

/* Field PS definitions */
#define GLOBAL_SD1_D0CNTL__PS_POS                                                   5
#define GLOBAL_SD1_D0CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD1_D0CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD1_D0CNTL__PS_POS)
#define GLOBAL_SD1_D0CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__PS_POS)
#define GLOBAL_SD1_D0CNTL__PS_CLEAR                                                 (~GLOBAL_SD1_D0CNTL__PS_MASK)
#define GLOBAL_SD1_D0CNTL__PS_RESET                                                 0x1

/* Field SL definitions */
#define GLOBAL_SD1_D0CNTL__SL_POS                                                   6
#define GLOBAL_SD1_D0CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD1_D0CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD1_D0CNTL__SL_POS)
#define GLOBAL_SD1_D0CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__SL_POS)
#define GLOBAL_SD1_D0CNTL__SL_CLEAR                                                 (~GLOBAL_SD1_D0CNTL__SL_MASK)
#define GLOBAL_SD1_D0CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_D0CNTL__ST0_POS                                                  7
#define GLOBAL_SD1_D0CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD1_D0CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD1_D0CNTL__ST0_POS)
#define GLOBAL_SD1_D0CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__ST0_POS)
#define GLOBAL_SD1_D0CNTL__ST0_CLEAR                                                (~GLOBAL_SD1_D0CNTL__ST0_MASK)
#define GLOBAL_SD1_D0CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_D0CNTL__ST1_POS                                                  8
#define GLOBAL_SD1_D0CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD1_D0CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD1_D0CNTL__ST1_POS)
#define GLOBAL_SD1_D0CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D0CNTL__ST1_POS)
#define GLOBAL_SD1_D0CNTL__ST1_CLEAR                                                (~GLOBAL_SD1_D0CNTL__ST1_MASK)
#define GLOBAL_SD1_D0CNTL__ST1_RESET                                                0x0


/* Register SD1_D1CNTL*/
#define GLOBAL_SD1_D1CNTL_OFFSET                                                    0x8840
#define GLOBAL_SD1_D1CNTL_SIZE                                                      32
#define GLOBAL_SD1_D1CNTL_RESET                                                     0x38

/* Fields for register SD1_D1CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_D1CNTL__DS0_POS                                                  0
#define GLOBAL_SD1_D1CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD1_D1CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD1_D1CNTL__DS0_POS)
#define GLOBAL_SD1_D1CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__DS0_POS)
#define GLOBAL_SD1_D1CNTL__DS0_CLEAR                                                (~GLOBAL_SD1_D1CNTL__DS0_MASK)
#define GLOBAL_SD1_D1CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_D1CNTL__DS1_POS                                                  1
#define GLOBAL_SD1_D1CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD1_D1CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD1_D1CNTL__DS1_POS)
#define GLOBAL_SD1_D1CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__DS1_POS)
#define GLOBAL_SD1_D1CNTL__DS1_CLEAR                                                (~GLOBAL_SD1_D1CNTL__DS1_MASK)
#define GLOBAL_SD1_D1CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD1_D1CNTL__HE_POS                                                   2
#define GLOBAL_SD1_D1CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD1_D1CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD1_D1CNTL__HE_POS)
#define GLOBAL_SD1_D1CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__HE_POS)
#define GLOBAL_SD1_D1CNTL__HE_CLEAR                                                 (~GLOBAL_SD1_D1CNTL__HE_MASK)
#define GLOBAL_SD1_D1CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD1_D1CNTL__IE_POS                                                   3
#define GLOBAL_SD1_D1CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD1_D1CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD1_D1CNTL__IE_POS)
#define GLOBAL_SD1_D1CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__IE_POS)
#define GLOBAL_SD1_D1CNTL__IE_CLEAR                                                 (~GLOBAL_SD1_D1CNTL__IE_MASK)
#define GLOBAL_SD1_D1CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD1_D1CNTL__PE_POS                                                   4
#define GLOBAL_SD1_D1CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD1_D1CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD1_D1CNTL__PE_POS)
#define GLOBAL_SD1_D1CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__PE_POS)
#define GLOBAL_SD1_D1CNTL__PE_CLEAR                                                 (~GLOBAL_SD1_D1CNTL__PE_MASK)
#define GLOBAL_SD1_D1CNTL__PE_RESET                                                 0x1

/* Field PS definitions */
#define GLOBAL_SD1_D1CNTL__PS_POS                                                   5
#define GLOBAL_SD1_D1CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD1_D1CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD1_D1CNTL__PS_POS)
#define GLOBAL_SD1_D1CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__PS_POS)
#define GLOBAL_SD1_D1CNTL__PS_CLEAR                                                 (~GLOBAL_SD1_D1CNTL__PS_MASK)
#define GLOBAL_SD1_D1CNTL__PS_RESET                                                 0x1

/* Field SL definitions */
#define GLOBAL_SD1_D1CNTL__SL_POS                                                   6
#define GLOBAL_SD1_D1CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD1_D1CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD1_D1CNTL__SL_POS)
#define GLOBAL_SD1_D1CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__SL_POS)
#define GLOBAL_SD1_D1CNTL__SL_CLEAR                                                 (~GLOBAL_SD1_D1CNTL__SL_MASK)
#define GLOBAL_SD1_D1CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_D1CNTL__ST0_POS                                                  7
#define GLOBAL_SD1_D1CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD1_D1CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD1_D1CNTL__ST0_POS)
#define GLOBAL_SD1_D1CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__ST0_POS)
#define GLOBAL_SD1_D1CNTL__ST0_CLEAR                                                (~GLOBAL_SD1_D1CNTL__ST0_MASK)
#define GLOBAL_SD1_D1CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_D1CNTL__ST1_POS                                                  8
#define GLOBAL_SD1_D1CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD1_D1CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD1_D1CNTL__ST1_POS)
#define GLOBAL_SD1_D1CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D1CNTL__ST1_POS)
#define GLOBAL_SD1_D1CNTL__ST1_CLEAR                                                (~GLOBAL_SD1_D1CNTL__ST1_MASK)
#define GLOBAL_SD1_D1CNTL__ST1_RESET                                                0x0


/* Register SD1_D2CNTL*/
#define GLOBAL_SD1_D2CNTL_OFFSET                                                    0x8844
#define GLOBAL_SD1_D2CNTL_SIZE                                                      32
#define GLOBAL_SD1_D2CNTL_RESET                                                     0x38

/* Fields for register SD1_D2CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_D2CNTL__DS0_POS                                                  0
#define GLOBAL_SD1_D2CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD1_D2CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD1_D2CNTL__DS0_POS)
#define GLOBAL_SD1_D2CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__DS0_POS)
#define GLOBAL_SD1_D2CNTL__DS0_CLEAR                                                (~GLOBAL_SD1_D2CNTL__DS0_MASK)
#define GLOBAL_SD1_D2CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_D2CNTL__DS1_POS                                                  1
#define GLOBAL_SD1_D2CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD1_D2CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD1_D2CNTL__DS1_POS)
#define GLOBAL_SD1_D2CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__DS1_POS)
#define GLOBAL_SD1_D2CNTL__DS1_CLEAR                                                (~GLOBAL_SD1_D2CNTL__DS1_MASK)
#define GLOBAL_SD1_D2CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD1_D2CNTL__HE_POS                                                   2
#define GLOBAL_SD1_D2CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD1_D2CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD1_D2CNTL__HE_POS)
#define GLOBAL_SD1_D2CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__HE_POS)
#define GLOBAL_SD1_D2CNTL__HE_CLEAR                                                 (~GLOBAL_SD1_D2CNTL__HE_MASK)
#define GLOBAL_SD1_D2CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD1_D2CNTL__IE_POS                                                   3
#define GLOBAL_SD1_D2CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD1_D2CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD1_D2CNTL__IE_POS)
#define GLOBAL_SD1_D2CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__IE_POS)
#define GLOBAL_SD1_D2CNTL__IE_CLEAR                                                 (~GLOBAL_SD1_D2CNTL__IE_MASK)
#define GLOBAL_SD1_D2CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD1_D2CNTL__PE_POS                                                   4
#define GLOBAL_SD1_D2CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD1_D2CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD1_D2CNTL__PE_POS)
#define GLOBAL_SD1_D2CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__PE_POS)
#define GLOBAL_SD1_D2CNTL__PE_CLEAR                                                 (~GLOBAL_SD1_D2CNTL__PE_MASK)
#define GLOBAL_SD1_D2CNTL__PE_RESET                                                 0x1

/* Field PS definitions */
#define GLOBAL_SD1_D2CNTL__PS_POS                                                   5
#define GLOBAL_SD1_D2CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD1_D2CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD1_D2CNTL__PS_POS)
#define GLOBAL_SD1_D2CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__PS_POS)
#define GLOBAL_SD1_D2CNTL__PS_CLEAR                                                 (~GLOBAL_SD1_D2CNTL__PS_MASK)
#define GLOBAL_SD1_D2CNTL__PS_RESET                                                 0x1

/* Field SL definitions */
#define GLOBAL_SD1_D2CNTL__SL_POS                                                   6
#define GLOBAL_SD1_D2CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD1_D2CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD1_D2CNTL__SL_POS)
#define GLOBAL_SD1_D2CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__SL_POS)
#define GLOBAL_SD1_D2CNTL__SL_CLEAR                                                 (~GLOBAL_SD1_D2CNTL__SL_MASK)
#define GLOBAL_SD1_D2CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_D2CNTL__ST0_POS                                                  7
#define GLOBAL_SD1_D2CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD1_D2CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD1_D2CNTL__ST0_POS)
#define GLOBAL_SD1_D2CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__ST0_POS)
#define GLOBAL_SD1_D2CNTL__ST0_CLEAR                                                (~GLOBAL_SD1_D2CNTL__ST0_MASK)
#define GLOBAL_SD1_D2CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_D2CNTL__ST1_POS                                                  8
#define GLOBAL_SD1_D2CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD1_D2CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD1_D2CNTL__ST1_POS)
#define GLOBAL_SD1_D2CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D2CNTL__ST1_POS)
#define GLOBAL_SD1_D2CNTL__ST1_CLEAR                                                (~GLOBAL_SD1_D2CNTL__ST1_MASK)
#define GLOBAL_SD1_D2CNTL__ST1_RESET                                                0x0


/* Register SD1_D3CNTL*/
#define GLOBAL_SD1_D3CNTL_OFFSET                                                    0x8848
#define GLOBAL_SD1_D3CNTL_SIZE                                                      32
#define GLOBAL_SD1_D3CNTL_RESET                                                     0x38

/* Fields for register SD1_D3CNTL */

/* Field DS0 definitions */
#define GLOBAL_SD1_D3CNTL__DS0_POS                                                  0
#define GLOBAL_SD1_D3CNTL__DS0_WIDTH                                                1
#define GLOBAL_SD1_D3CNTL__DS0_MASK                                                 (0x1 << GLOBAL_SD1_D3CNTL__DS0_POS)
#define GLOBAL_SD1_D3CNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__DS0_POS)
#define GLOBAL_SD1_D3CNTL__DS0_CLEAR                                                (~GLOBAL_SD1_D3CNTL__DS0_MASK)
#define GLOBAL_SD1_D3CNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_SD1_D3CNTL__DS1_POS                                                  1
#define GLOBAL_SD1_D3CNTL__DS1_WIDTH                                                1
#define GLOBAL_SD1_D3CNTL__DS1_MASK                                                 (0x1 << GLOBAL_SD1_D3CNTL__DS1_POS)
#define GLOBAL_SD1_D3CNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__DS1_POS)
#define GLOBAL_SD1_D3CNTL__DS1_CLEAR                                                (~GLOBAL_SD1_D3CNTL__DS1_MASK)
#define GLOBAL_SD1_D3CNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_SD1_D3CNTL__HE_POS                                                   2
#define GLOBAL_SD1_D3CNTL__HE_WIDTH                                                 1
#define GLOBAL_SD1_D3CNTL__HE_MASK                                                  (0x1 << GLOBAL_SD1_D3CNTL__HE_POS)
#define GLOBAL_SD1_D3CNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__HE_POS)
#define GLOBAL_SD1_D3CNTL__HE_CLEAR                                                 (~GLOBAL_SD1_D3CNTL__HE_MASK)
#define GLOBAL_SD1_D3CNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_SD1_D3CNTL__IE_POS                                                   3
#define GLOBAL_SD1_D3CNTL__IE_WIDTH                                                 1
#define GLOBAL_SD1_D3CNTL__IE_MASK                                                  (0x1 << GLOBAL_SD1_D3CNTL__IE_POS)
#define GLOBAL_SD1_D3CNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__IE_POS)
#define GLOBAL_SD1_D3CNTL__IE_CLEAR                                                 (~GLOBAL_SD1_D3CNTL__IE_MASK)
#define GLOBAL_SD1_D3CNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_SD1_D3CNTL__PE_POS                                                   4
#define GLOBAL_SD1_D3CNTL__PE_WIDTH                                                 1
#define GLOBAL_SD1_D3CNTL__PE_MASK                                                  (0x1 << GLOBAL_SD1_D3CNTL__PE_POS)
#define GLOBAL_SD1_D3CNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__PE_POS)
#define GLOBAL_SD1_D3CNTL__PE_CLEAR                                                 (~GLOBAL_SD1_D3CNTL__PE_MASK)
#define GLOBAL_SD1_D3CNTL__PE_RESET                                                 0x1

/* Field PS definitions */
#define GLOBAL_SD1_D3CNTL__PS_POS                                                   5
#define GLOBAL_SD1_D3CNTL__PS_WIDTH                                                 1
#define GLOBAL_SD1_D3CNTL__PS_MASK                                                  (0x1 << GLOBAL_SD1_D3CNTL__PS_POS)
#define GLOBAL_SD1_D3CNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__PS_POS)
#define GLOBAL_SD1_D3CNTL__PS_CLEAR                                                 (~GLOBAL_SD1_D3CNTL__PS_MASK)
#define GLOBAL_SD1_D3CNTL__PS_RESET                                                 0x1

/* Field SL definitions */
#define GLOBAL_SD1_D3CNTL__SL_POS                                                   6
#define GLOBAL_SD1_D3CNTL__SL_WIDTH                                                 1
#define GLOBAL_SD1_D3CNTL__SL_MASK                                                  (0x1 << GLOBAL_SD1_D3CNTL__SL_POS)
#define GLOBAL_SD1_D3CNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__SL_POS)
#define GLOBAL_SD1_D3CNTL__SL_CLEAR                                                 (~GLOBAL_SD1_D3CNTL__SL_MASK)
#define GLOBAL_SD1_D3CNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_SD1_D3CNTL__ST0_POS                                                  7
#define GLOBAL_SD1_D3CNTL__ST0_WIDTH                                                1
#define GLOBAL_SD1_D3CNTL__ST0_MASK                                                 (0x1 << GLOBAL_SD1_D3CNTL__ST0_POS)
#define GLOBAL_SD1_D3CNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__ST0_POS)
#define GLOBAL_SD1_D3CNTL__ST0_CLEAR                                                (~GLOBAL_SD1_D3CNTL__ST0_MASK)
#define GLOBAL_SD1_D3CNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_SD1_D3CNTL__ST1_POS                                                  8
#define GLOBAL_SD1_D3CNTL__ST1_WIDTH                                                1
#define GLOBAL_SD1_D3CNTL__ST1_MASK                                                 (0x1 << GLOBAL_SD1_D3CNTL__ST1_POS)
#define GLOBAL_SD1_D3CNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_SD1_D3CNTL__ST1_POS)
#define GLOBAL_SD1_D3CNTL__ST1_CLEAR                                                (~GLOBAL_SD1_D3CNTL__ST1_MASK)
#define GLOBAL_SD1_D3CNTL__ST1_RESET                                                0x0


/* Register I2S_DICNTL*/
#define GLOBAL_I2S_DICNTL_OFFSET                                                    0x884C
#define GLOBAL_I2S_DICNTL_SIZE                                                      32
#define GLOBAL_I2S_DICNTL_RESET                                                     0x8

/* Fields for register I2S_DICNTL */

/* Field DS0 definitions */
#define GLOBAL_I2S_DICNTL__DS0_POS                                                  0
#define GLOBAL_I2S_DICNTL__DS0_WIDTH                                                1
#define GLOBAL_I2S_DICNTL__DS0_MASK                                                 (0x1 << GLOBAL_I2S_DICNTL__DS0_POS)
#define GLOBAL_I2S_DICNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__DS0_POS)
#define GLOBAL_I2S_DICNTL__DS0_CLEAR                                                (~GLOBAL_I2S_DICNTL__DS0_MASK)
#define GLOBAL_I2S_DICNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_I2S_DICNTL__DS1_POS                                                  1
#define GLOBAL_I2S_DICNTL__DS1_WIDTH                                                1
#define GLOBAL_I2S_DICNTL__DS1_MASK                                                 (0x1 << GLOBAL_I2S_DICNTL__DS1_POS)
#define GLOBAL_I2S_DICNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__DS1_POS)
#define GLOBAL_I2S_DICNTL__DS1_CLEAR                                                (~GLOBAL_I2S_DICNTL__DS1_MASK)
#define GLOBAL_I2S_DICNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_I2S_DICNTL__HE_POS                                                   2
#define GLOBAL_I2S_DICNTL__HE_WIDTH                                                 1
#define GLOBAL_I2S_DICNTL__HE_MASK                                                  (0x1 << GLOBAL_I2S_DICNTL__HE_POS)
#define GLOBAL_I2S_DICNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__HE_POS)
#define GLOBAL_I2S_DICNTL__HE_CLEAR                                                 (~GLOBAL_I2S_DICNTL__HE_MASK)
#define GLOBAL_I2S_DICNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_I2S_DICNTL__IE_POS                                                   3
#define GLOBAL_I2S_DICNTL__IE_WIDTH                                                 1
#define GLOBAL_I2S_DICNTL__IE_MASK                                                  (0x1 << GLOBAL_I2S_DICNTL__IE_POS)
#define GLOBAL_I2S_DICNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__IE_POS)
#define GLOBAL_I2S_DICNTL__IE_CLEAR                                                 (~GLOBAL_I2S_DICNTL__IE_MASK)
#define GLOBAL_I2S_DICNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_I2S_DICNTL__PE_POS                                                   4
#define GLOBAL_I2S_DICNTL__PE_WIDTH                                                 1
#define GLOBAL_I2S_DICNTL__PE_MASK                                                  (0x1 << GLOBAL_I2S_DICNTL__PE_POS)
#define GLOBAL_I2S_DICNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__PE_POS)
#define GLOBAL_I2S_DICNTL__PE_CLEAR                                                 (~GLOBAL_I2S_DICNTL__PE_MASK)
#define GLOBAL_I2S_DICNTL__PE_RESET                                                 0x0

/* Field PS definitions */
#define GLOBAL_I2S_DICNTL__PS_POS                                                   5
#define GLOBAL_I2S_DICNTL__PS_WIDTH                                                 1
#define GLOBAL_I2S_DICNTL__PS_MASK                                                  (0x1 << GLOBAL_I2S_DICNTL__PS_POS)
#define GLOBAL_I2S_DICNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__PS_POS)
#define GLOBAL_I2S_DICNTL__PS_CLEAR                                                 (~GLOBAL_I2S_DICNTL__PS_MASK)
#define GLOBAL_I2S_DICNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_I2S_DICNTL__SL_POS                                                   6
#define GLOBAL_I2S_DICNTL__SL_WIDTH                                                 1
#define GLOBAL_I2S_DICNTL__SL_MASK                                                  (0x1 << GLOBAL_I2S_DICNTL__SL_POS)
#define GLOBAL_I2S_DICNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__SL_POS)
#define GLOBAL_I2S_DICNTL__SL_CLEAR                                                 (~GLOBAL_I2S_DICNTL__SL_MASK)
#define GLOBAL_I2S_DICNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_I2S_DICNTL__ST0_POS                                                  7
#define GLOBAL_I2S_DICNTL__ST0_WIDTH                                                1
#define GLOBAL_I2S_DICNTL__ST0_MASK                                                 (0x1 << GLOBAL_I2S_DICNTL__ST0_POS)
#define GLOBAL_I2S_DICNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__ST0_POS)
#define GLOBAL_I2S_DICNTL__ST0_CLEAR                                                (~GLOBAL_I2S_DICNTL__ST0_MASK)
#define GLOBAL_I2S_DICNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_I2S_DICNTL__ST1_POS                                                  8
#define GLOBAL_I2S_DICNTL__ST1_WIDTH                                                1
#define GLOBAL_I2S_DICNTL__ST1_MASK                                                 (0x1 << GLOBAL_I2S_DICNTL__ST1_POS)
#define GLOBAL_I2S_DICNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DICNTL__ST1_POS)
#define GLOBAL_I2S_DICNTL__ST1_CLEAR                                                (~GLOBAL_I2S_DICNTL__ST1_MASK)
#define GLOBAL_I2S_DICNTL__ST1_RESET                                                0x0


/* Register I2S_DOCNTL*/
#define GLOBAL_I2S_DOCNTL_OFFSET                                                    0x8850
#define GLOBAL_I2S_DOCNTL_SIZE                                                      32
#define GLOBAL_I2S_DOCNTL_RESET                                                     0x18

/* Fields for register I2S_DOCNTL */

/* Field DS0 definitions */
#define GLOBAL_I2S_DOCNTL__DS0_POS                                                  0
#define GLOBAL_I2S_DOCNTL__DS0_WIDTH                                                1
#define GLOBAL_I2S_DOCNTL__DS0_MASK                                                 (0x1 << GLOBAL_I2S_DOCNTL__DS0_POS)
#define GLOBAL_I2S_DOCNTL__DS0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__DS0_POS)
#define GLOBAL_I2S_DOCNTL__DS0_CLEAR                                                (~GLOBAL_I2S_DOCNTL__DS0_MASK)
#define GLOBAL_I2S_DOCNTL__DS0_RESET                                                0x0

/* Field DS1 definitions */
#define GLOBAL_I2S_DOCNTL__DS1_POS                                                  1
#define GLOBAL_I2S_DOCNTL__DS1_WIDTH                                                1
#define GLOBAL_I2S_DOCNTL__DS1_MASK                                                 (0x1 << GLOBAL_I2S_DOCNTL__DS1_POS)
#define GLOBAL_I2S_DOCNTL__DS1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__DS1_POS)
#define GLOBAL_I2S_DOCNTL__DS1_CLEAR                                                (~GLOBAL_I2S_DOCNTL__DS1_MASK)
#define GLOBAL_I2S_DOCNTL__DS1_RESET                                                0x0

/* Field HE definitions */
#define GLOBAL_I2S_DOCNTL__HE_POS                                                   2
#define GLOBAL_I2S_DOCNTL__HE_WIDTH                                                 1
#define GLOBAL_I2S_DOCNTL__HE_MASK                                                  (0x1 << GLOBAL_I2S_DOCNTL__HE_POS)
#define GLOBAL_I2S_DOCNTL__HE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__HE_POS)
#define GLOBAL_I2S_DOCNTL__HE_CLEAR                                                 (~GLOBAL_I2S_DOCNTL__HE_MASK)
#define GLOBAL_I2S_DOCNTL__HE_RESET                                                 0x0

/* Field IE definitions */
#define GLOBAL_I2S_DOCNTL__IE_POS                                                   3
#define GLOBAL_I2S_DOCNTL__IE_WIDTH                                                 1
#define GLOBAL_I2S_DOCNTL__IE_MASK                                                  (0x1 << GLOBAL_I2S_DOCNTL__IE_POS)
#define GLOBAL_I2S_DOCNTL__IE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__IE_POS)
#define GLOBAL_I2S_DOCNTL__IE_CLEAR                                                 (~GLOBAL_I2S_DOCNTL__IE_MASK)
#define GLOBAL_I2S_DOCNTL__IE_RESET                                                 0x1

/* Field PE definitions */
#define GLOBAL_I2S_DOCNTL__PE_POS                                                   4
#define GLOBAL_I2S_DOCNTL__PE_WIDTH                                                 1
#define GLOBAL_I2S_DOCNTL__PE_MASK                                                  (0x1 << GLOBAL_I2S_DOCNTL__PE_POS)
#define GLOBAL_I2S_DOCNTL__PE_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__PE_POS)
#define GLOBAL_I2S_DOCNTL__PE_CLEAR                                                 (~GLOBAL_I2S_DOCNTL__PE_MASK)
#define GLOBAL_I2S_DOCNTL__PE_RESET                                                 0x1

/* Field PS definitions */
#define GLOBAL_I2S_DOCNTL__PS_POS                                                   5
#define GLOBAL_I2S_DOCNTL__PS_WIDTH                                                 1
#define GLOBAL_I2S_DOCNTL__PS_MASK                                                  (0x1 << GLOBAL_I2S_DOCNTL__PS_POS)
#define GLOBAL_I2S_DOCNTL__PS_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__PS_POS)
#define GLOBAL_I2S_DOCNTL__PS_CLEAR                                                 (~GLOBAL_I2S_DOCNTL__PS_MASK)
#define GLOBAL_I2S_DOCNTL__PS_RESET                                                 0x0

/* Field SL definitions */
#define GLOBAL_I2S_DOCNTL__SL_POS                                                   6
#define GLOBAL_I2S_DOCNTL__SL_WIDTH                                                 1
#define GLOBAL_I2S_DOCNTL__SL_MASK                                                  (0x1 << GLOBAL_I2S_DOCNTL__SL_POS)
#define GLOBAL_I2S_DOCNTL__SL_SET(x)                                                (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__SL_POS)
#define GLOBAL_I2S_DOCNTL__SL_CLEAR                                                 (~GLOBAL_I2S_DOCNTL__SL_MASK)
#define GLOBAL_I2S_DOCNTL__SL_RESET                                                 0x0

/* Field ST0 definitions */
#define GLOBAL_I2S_DOCNTL__ST0_POS                                                  7
#define GLOBAL_I2S_DOCNTL__ST0_WIDTH                                                1
#define GLOBAL_I2S_DOCNTL__ST0_MASK                                                 (0x1 << GLOBAL_I2S_DOCNTL__ST0_POS)
#define GLOBAL_I2S_DOCNTL__ST0_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__ST0_POS)
#define GLOBAL_I2S_DOCNTL__ST0_CLEAR                                                (~GLOBAL_I2S_DOCNTL__ST0_MASK)
#define GLOBAL_I2S_DOCNTL__ST0_RESET                                                0x0

/* Field ST1 definitions */
#define GLOBAL_I2S_DOCNTL__ST1_POS                                                  8
#define GLOBAL_I2S_DOCNTL__ST1_WIDTH                                                1
#define GLOBAL_I2S_DOCNTL__ST1_MASK                                                 (0x1 << GLOBAL_I2S_DOCNTL__ST1_POS)
#define GLOBAL_I2S_DOCNTL__ST1_SET(x)                                               (((x) & 0x1 ) << GLOBAL_I2S_DOCNTL__ST1_POS)
#define GLOBAL_I2S_DOCNTL__ST1_CLEAR                                                (~GLOBAL_I2S_DOCNTL__ST1_MASK)
#define GLOBAL_I2S_DOCNTL__ST1_RESET                                                0x0


/* Register I2S_FSYNCCNTL*/
#define GLOBAL_I2S_FSYNCCNTL_OFFSET                                                 0x8854
#define GLOBAL_I2S_FSYNCCNTL_SIZE                                                   32
#define GLOBAL_I2S_FSYNCCNTL_RESET                                                  0x8

/* Fields for register I2S_FSYNCCNTL */

/* Field DS0 definitions */
#define GLOBAL_I2S_FSYNCCNTL__DS0_POS                                               0
#define GLOBAL_I2S_FSYNCCNTL__DS0_WIDTH                                             1
#define GLOBAL_I2S_FSYNCCNTL__DS0_MASK                                              (0x1 << GLOBAL_I2S_FSYNCCNTL__DS0_POS)
#define GLOBAL_I2S_FSYNCCNTL__DS0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__DS0_POS)
#define GLOBAL_I2S_FSYNCCNTL__DS0_CLEAR                                             (~GLOBAL_I2S_FSYNCCNTL__DS0_MASK)
#define GLOBAL_I2S_FSYNCCNTL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define GLOBAL_I2S_FSYNCCNTL__DS1_POS                                               1
#define GLOBAL_I2S_FSYNCCNTL__DS1_WIDTH                                             1
#define GLOBAL_I2S_FSYNCCNTL__DS1_MASK                                              (0x1 << GLOBAL_I2S_FSYNCCNTL__DS1_POS)
#define GLOBAL_I2S_FSYNCCNTL__DS1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__DS1_POS)
#define GLOBAL_I2S_FSYNCCNTL__DS1_CLEAR                                             (~GLOBAL_I2S_FSYNCCNTL__DS1_MASK)
#define GLOBAL_I2S_FSYNCCNTL__DS1_RESET                                             0x0

/* Field HE definitions */
#define GLOBAL_I2S_FSYNCCNTL__HE_POS                                                2
#define GLOBAL_I2S_FSYNCCNTL__HE_WIDTH                                              1
#define GLOBAL_I2S_FSYNCCNTL__HE_MASK                                               (0x1 << GLOBAL_I2S_FSYNCCNTL__HE_POS)
#define GLOBAL_I2S_FSYNCCNTL__HE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__HE_POS)
#define GLOBAL_I2S_FSYNCCNTL__HE_CLEAR                                              (~GLOBAL_I2S_FSYNCCNTL__HE_MASK)
#define GLOBAL_I2S_FSYNCCNTL__HE_RESET                                              0x0

/* Field IE definitions */
#define GLOBAL_I2S_FSYNCCNTL__IE_POS                                                3
#define GLOBAL_I2S_FSYNCCNTL__IE_WIDTH                                              1
#define GLOBAL_I2S_FSYNCCNTL__IE_MASK                                               (0x1 << GLOBAL_I2S_FSYNCCNTL__IE_POS)
#define GLOBAL_I2S_FSYNCCNTL__IE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__IE_POS)
#define GLOBAL_I2S_FSYNCCNTL__IE_CLEAR                                              (~GLOBAL_I2S_FSYNCCNTL__IE_MASK)
#define GLOBAL_I2S_FSYNCCNTL__IE_RESET                                              0x1

/* Field PE definitions */
#define GLOBAL_I2S_FSYNCCNTL__PE_POS                                                4
#define GLOBAL_I2S_FSYNCCNTL__PE_WIDTH                                              1
#define GLOBAL_I2S_FSYNCCNTL__PE_MASK                                               (0x1 << GLOBAL_I2S_FSYNCCNTL__PE_POS)
#define GLOBAL_I2S_FSYNCCNTL__PE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__PE_POS)
#define GLOBAL_I2S_FSYNCCNTL__PE_CLEAR                                              (~GLOBAL_I2S_FSYNCCNTL__PE_MASK)
#define GLOBAL_I2S_FSYNCCNTL__PE_RESET                                              0x0

/* Field PS definitions */
#define GLOBAL_I2S_FSYNCCNTL__PS_POS                                                5
#define GLOBAL_I2S_FSYNCCNTL__PS_WIDTH                                              1
#define GLOBAL_I2S_FSYNCCNTL__PS_MASK                                               (0x1 << GLOBAL_I2S_FSYNCCNTL__PS_POS)
#define GLOBAL_I2S_FSYNCCNTL__PS_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__PS_POS)
#define GLOBAL_I2S_FSYNCCNTL__PS_CLEAR                                              (~GLOBAL_I2S_FSYNCCNTL__PS_MASK)
#define GLOBAL_I2S_FSYNCCNTL__PS_RESET                                              0x0

/* Field SL definitions */
#define GLOBAL_I2S_FSYNCCNTL__SL_POS                                                6
#define GLOBAL_I2S_FSYNCCNTL__SL_WIDTH                                              1
#define GLOBAL_I2S_FSYNCCNTL__SL_MASK                                               (0x1 << GLOBAL_I2S_FSYNCCNTL__SL_POS)
#define GLOBAL_I2S_FSYNCCNTL__SL_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__SL_POS)
#define GLOBAL_I2S_FSYNCCNTL__SL_CLEAR                                              (~GLOBAL_I2S_FSYNCCNTL__SL_MASK)
#define GLOBAL_I2S_FSYNCCNTL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define GLOBAL_I2S_FSYNCCNTL__ST0_POS                                               7
#define GLOBAL_I2S_FSYNCCNTL__ST0_WIDTH                                             1
#define GLOBAL_I2S_FSYNCCNTL__ST0_MASK                                              (0x1 << GLOBAL_I2S_FSYNCCNTL__ST0_POS)
#define GLOBAL_I2S_FSYNCCNTL__ST0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__ST0_POS)
#define GLOBAL_I2S_FSYNCCNTL__ST0_CLEAR                                             (~GLOBAL_I2S_FSYNCCNTL__ST0_MASK)
#define GLOBAL_I2S_FSYNCCNTL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define GLOBAL_I2S_FSYNCCNTL__ST1_POS                                               8
#define GLOBAL_I2S_FSYNCCNTL__ST1_WIDTH                                             1
#define GLOBAL_I2S_FSYNCCNTL__ST1_MASK                                              (0x1 << GLOBAL_I2S_FSYNCCNTL__ST1_POS)
#define GLOBAL_I2S_FSYNCCNTL__ST1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_I2S_FSYNCCNTL__ST1_POS)
#define GLOBAL_I2S_FSYNCCNTL__ST1_CLEAR                                             (~GLOBAL_I2S_FSYNCCNTL__ST1_MASK)
#define GLOBAL_I2S_FSYNCCNTL__ST1_RESET                                             0x0


/* Register I2S_BCLKCNTL*/
#define GLOBAL_I2S_BCLKCNTL_OFFSET                                                  0x8858
#define GLOBAL_I2S_BCLKCNTL_SIZE                                                    32
#define GLOBAL_I2S_BCLKCNTL_RESET                                                   0x8

/* Fields for register I2S_BCLKCNTL */

/* Field DS0 definitions */
#define GLOBAL_I2S_BCLKCNTL__DS0_POS                                                0
#define GLOBAL_I2S_BCLKCNTL__DS0_WIDTH                                              1
#define GLOBAL_I2S_BCLKCNTL__DS0_MASK                                               (0x1 << GLOBAL_I2S_BCLKCNTL__DS0_POS)
#define GLOBAL_I2S_BCLKCNTL__DS0_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__DS0_POS)
#define GLOBAL_I2S_BCLKCNTL__DS0_CLEAR                                              (~GLOBAL_I2S_BCLKCNTL__DS0_MASK)
#define GLOBAL_I2S_BCLKCNTL__DS0_RESET                                              0x0

/* Field DS1 definitions */
#define GLOBAL_I2S_BCLKCNTL__DS1_POS                                                1
#define GLOBAL_I2S_BCLKCNTL__DS1_WIDTH                                              1
#define GLOBAL_I2S_BCLKCNTL__DS1_MASK                                               (0x1 << GLOBAL_I2S_BCLKCNTL__DS1_POS)
#define GLOBAL_I2S_BCLKCNTL__DS1_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__DS1_POS)
#define GLOBAL_I2S_BCLKCNTL__DS1_CLEAR                                              (~GLOBAL_I2S_BCLKCNTL__DS1_MASK)
#define GLOBAL_I2S_BCLKCNTL__DS1_RESET                                              0x0

/* Field HE definitions */
#define GLOBAL_I2S_BCLKCNTL__HE_POS                                                 2
#define GLOBAL_I2S_BCLKCNTL__HE_WIDTH                                               1
#define GLOBAL_I2S_BCLKCNTL__HE_MASK                                                (0x1 << GLOBAL_I2S_BCLKCNTL__HE_POS)
#define GLOBAL_I2S_BCLKCNTL__HE_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__HE_POS)
#define GLOBAL_I2S_BCLKCNTL__HE_CLEAR                                               (~GLOBAL_I2S_BCLKCNTL__HE_MASK)
#define GLOBAL_I2S_BCLKCNTL__HE_RESET                                               0x0

/* Field IE definitions */
#define GLOBAL_I2S_BCLKCNTL__IE_POS                                                 3
#define GLOBAL_I2S_BCLKCNTL__IE_WIDTH                                               1
#define GLOBAL_I2S_BCLKCNTL__IE_MASK                                                (0x1 << GLOBAL_I2S_BCLKCNTL__IE_POS)
#define GLOBAL_I2S_BCLKCNTL__IE_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__IE_POS)
#define GLOBAL_I2S_BCLKCNTL__IE_CLEAR                                               (~GLOBAL_I2S_BCLKCNTL__IE_MASK)
#define GLOBAL_I2S_BCLKCNTL__IE_RESET                                               0x1

/* Field PE definitions */
#define GLOBAL_I2S_BCLKCNTL__PE_POS                                                 4
#define GLOBAL_I2S_BCLKCNTL__PE_WIDTH                                               1
#define GLOBAL_I2S_BCLKCNTL__PE_MASK                                                (0x1 << GLOBAL_I2S_BCLKCNTL__PE_POS)
#define GLOBAL_I2S_BCLKCNTL__PE_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__PE_POS)
#define GLOBAL_I2S_BCLKCNTL__PE_CLEAR                                               (~GLOBAL_I2S_BCLKCNTL__PE_MASK)
#define GLOBAL_I2S_BCLKCNTL__PE_RESET                                               0x0

/* Field PS definitions */
#define GLOBAL_I2S_BCLKCNTL__PS_POS                                                 5
#define GLOBAL_I2S_BCLKCNTL__PS_WIDTH                                               1
#define GLOBAL_I2S_BCLKCNTL__PS_MASK                                                (0x1 << GLOBAL_I2S_BCLKCNTL__PS_POS)
#define GLOBAL_I2S_BCLKCNTL__PS_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__PS_POS)
#define GLOBAL_I2S_BCLKCNTL__PS_CLEAR                                               (~GLOBAL_I2S_BCLKCNTL__PS_MASK)
#define GLOBAL_I2S_BCLKCNTL__PS_RESET                                               0x0

/* Field SL definitions */
#define GLOBAL_I2S_BCLKCNTL__SL_POS                                                 6
#define GLOBAL_I2S_BCLKCNTL__SL_WIDTH                                               1
#define GLOBAL_I2S_BCLKCNTL__SL_MASK                                                (0x1 << GLOBAL_I2S_BCLKCNTL__SL_POS)
#define GLOBAL_I2S_BCLKCNTL__SL_SET(x)                                              (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__SL_POS)
#define GLOBAL_I2S_BCLKCNTL__SL_CLEAR                                               (~GLOBAL_I2S_BCLKCNTL__SL_MASK)
#define GLOBAL_I2S_BCLKCNTL__SL_RESET                                               0x0

/* Field ST0 definitions */
#define GLOBAL_I2S_BCLKCNTL__ST0_POS                                                7
#define GLOBAL_I2S_BCLKCNTL__ST0_WIDTH                                              1
#define GLOBAL_I2S_BCLKCNTL__ST0_MASK                                               (0x1 << GLOBAL_I2S_BCLKCNTL__ST0_POS)
#define GLOBAL_I2S_BCLKCNTL__ST0_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__ST0_POS)
#define GLOBAL_I2S_BCLKCNTL__ST0_CLEAR                                              (~GLOBAL_I2S_BCLKCNTL__ST0_MASK)
#define GLOBAL_I2S_BCLKCNTL__ST0_RESET                                              0x0

/* Field ST1 definitions */
#define GLOBAL_I2S_BCLKCNTL__ST1_POS                                                8
#define GLOBAL_I2S_BCLKCNTL__ST1_WIDTH                                              1
#define GLOBAL_I2S_BCLKCNTL__ST1_MASK                                               (0x1 << GLOBAL_I2S_BCLKCNTL__ST1_POS)
#define GLOBAL_I2S_BCLKCNTL__ST1_SET(x)                                             (((x) & 0x1 ) << GLOBAL_I2S_BCLKCNTL__ST1_POS)
#define GLOBAL_I2S_BCLKCNTL__ST1_CLEAR                                              (~GLOBAL_I2S_BCLKCNTL__ST1_MASK)
#define GLOBAL_I2S_BCLKCNTL__ST1_RESET                                              0x0


/* Register XSPI_DATA0_CTRL*/
#define GLOBAL_XSPI_DATA0_CTRL_OFFSET                                               0x885C
#define GLOBAL_XSPI_DATA0_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA0_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA0_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA0_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA0_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA0_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA0_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA0_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA0_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA0_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA0_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA0_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA0_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA0_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA0_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA0_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA0_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA0_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA0_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA0_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA0_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA0_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA0_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA0_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA0_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA0_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA0_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA0_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA0_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA0_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA0_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA0_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA0_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA0_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA0_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA0_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA0_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA0_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA0_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA0_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA0_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA0_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA0_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA0_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA0_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA0_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA0_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA0_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA0_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA0_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA0_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA0_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA0_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA0_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA0_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA0_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA0_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA0_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA0_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA0_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA0_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA0_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA0_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA1_CTRL*/
#define GLOBAL_XSPI_DATA1_CTRL_OFFSET                                               0x8860
#define GLOBAL_XSPI_DATA1_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA1_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA1_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA1_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA1_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA1_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA1_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA1_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA1_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA1_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA1_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA1_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA1_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA1_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA1_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA1_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA1_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA1_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA1_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA1_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA1_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA1_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA1_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA1_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA1_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA1_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA1_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA1_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA1_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA1_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA1_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA1_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA1_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA1_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA1_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA1_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA1_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA1_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA1_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA1_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA1_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA1_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA1_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA1_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA1_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA1_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA1_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA1_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA1_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA1_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA1_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA1_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA1_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA1_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA1_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA1_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA1_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA1_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA1_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA1_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA1_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA1_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA1_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA2_CTRL*/
#define GLOBAL_XSPI_DATA2_CTRL_OFFSET                                               0x8864
#define GLOBAL_XSPI_DATA2_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA2_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA2_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA2_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA2_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA2_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA2_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA2_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA2_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA2_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA2_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA2_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA2_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA2_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA2_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA2_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA2_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA2_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA2_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA2_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA2_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA2_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA2_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA2_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA2_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA2_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA2_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA2_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA2_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA2_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA2_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA2_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA2_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA2_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA2_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA2_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA2_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA2_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA2_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA2_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA2_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA2_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA2_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA2_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA2_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA2_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA2_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA2_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA2_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA2_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA2_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA2_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA2_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA2_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA2_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA2_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA2_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA2_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA2_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA2_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA2_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA2_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA2_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA3_CTRL*/
#define GLOBAL_XSPI_DATA3_CTRL_OFFSET                                               0x8868
#define GLOBAL_XSPI_DATA3_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA3_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA3_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA3_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA3_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA3_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA3_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA3_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA3_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA3_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA3_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA3_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA3_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA3_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA3_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA3_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA3_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA3_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA3_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA3_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA3_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA3_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA3_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA3_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA3_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA3_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA3_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA3_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA3_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA3_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA3_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA3_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA3_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA3_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA3_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA3_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA3_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA3_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA3_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA3_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA3_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA3_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA3_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA3_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA3_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA3_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA3_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA3_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA3_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA3_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA3_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA3_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA3_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA3_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA3_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA3_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA3_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA3_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA3_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA3_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA3_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA3_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA3_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA4_CTRL*/
#define GLOBAL_XSPI_DATA4_CTRL_OFFSET                                               0x886C
#define GLOBAL_XSPI_DATA4_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA4_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA4_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA4_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA4_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA4_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA4_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA4_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA4_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA4_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA4_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA4_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA4_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA4_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA4_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA4_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA4_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA4_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA4_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA4_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA4_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA4_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA4_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA4_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA4_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA4_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA4_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA4_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA4_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA4_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA4_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA4_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA4_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA4_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA4_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA4_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA4_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA4_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA4_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA4_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA4_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA4_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA4_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA4_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA4_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA4_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA4_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA4_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA4_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA4_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA4_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA4_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA4_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA4_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA4_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA4_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA4_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA4_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA4_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA4_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA4_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA4_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA4_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA5_CTRL*/
#define GLOBAL_XSPI_DATA5_CTRL_OFFSET                                               0x8870
#define GLOBAL_XSPI_DATA5_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA5_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA5_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA5_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA5_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA5_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA5_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA5_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA5_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA5_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA5_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA5_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA5_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA5_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA5_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA5_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA5_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA5_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA5_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA5_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA5_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA5_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA5_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA5_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA5_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA5_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA5_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA5_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA5_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA5_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA5_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA5_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA5_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA5_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA5_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA5_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA5_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA5_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA5_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA5_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA5_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA5_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA5_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA5_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA5_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA5_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA5_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA5_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA5_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA5_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA5_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA5_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA5_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA5_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA5_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA5_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA5_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA5_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA5_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA5_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA5_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA5_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA5_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA6_CTRL*/
#define GLOBAL_XSPI_DATA6_CTRL_OFFSET                                               0x8874
#define GLOBAL_XSPI_DATA6_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA6_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA6_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA6_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA6_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA6_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA6_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA6_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA6_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA6_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA6_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA6_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA6_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA6_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA6_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA6_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA6_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA6_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA6_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA6_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA6_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA6_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA6_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA6_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA6_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA6_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA6_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA6_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA6_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA6_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA6_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA6_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA6_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA6_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA6_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA6_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA6_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA6_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA6_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA6_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA6_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA6_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA6_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA6_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA6_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA6_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA6_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA6_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA6_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA6_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA6_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA6_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA6_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA6_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA6_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA6_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA6_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA6_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA6_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA6_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA6_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA6_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA6_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DATA7_CTRL*/
#define GLOBAL_XSPI_DATA7_CTRL_OFFSET                                               0x8878
#define GLOBAL_XSPI_DATA7_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_DATA7_CTRL_RESET                                                0x8

/* Fields for register XSPI_DATA7_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DATA7_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_DATA7_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_DATA7_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_DATA7_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA7_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__DS0_POS)
#define GLOBAL_XSPI_DATA7_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_DATA7_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DATA7_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_DATA7_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_DATA7_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_DATA7_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA7_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__DS1_POS)
#define GLOBAL_XSPI_DATA7_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_DATA7_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DATA7_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_DATA7_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_DATA7_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_DATA7_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__HE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_DATA7_CTRL__HE_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DATA7_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_DATA7_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_DATA7_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_DATA7_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__IE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_DATA7_CTRL__IE_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DATA7_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_DATA7_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_DATA7_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_DATA7_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__PE_POS)
#define GLOBAL_XSPI_DATA7_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_DATA7_CTRL__PE_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DATA7_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_DATA7_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_DATA7_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_DATA7_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA7_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__PS_POS)
#define GLOBAL_XSPI_DATA7_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_DATA7_CTRL__PS_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DATA7_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_DATA7_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_DATA7_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_DATA7_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA7_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__SL_POS)
#define GLOBAL_XSPI_DATA7_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_DATA7_CTRL__SL_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DATA7_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_DATA7_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_DATA7_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_DATA7_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA7_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__ST0_POS)
#define GLOBAL_XSPI_DATA7_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_DATA7_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DATA7_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_DATA7_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_DATA7_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_DATA7_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA7_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_DATA7_CTRL__ST1_POS)
#define GLOBAL_XSPI_DATA7_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_DATA7_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DATA7_CTRL__ST1_RESET                                           0x0


/* Register XSPI_DQS_CTRL*/
#define GLOBAL_XSPI_DQS_CTRL_OFFSET                                                 0x887C
#define GLOBAL_XSPI_DQS_CTRL_SIZE                                                   32
#define GLOBAL_XSPI_DQS_CTRL_RESET                                                  0x8

/* Fields for register XSPI_DQS_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_DQS_CTRL__DS0_POS                                               0
#define GLOBAL_XSPI_DQS_CTRL__DS0_WIDTH                                             1
#define GLOBAL_XSPI_DQS_CTRL__DS0_MASK                                              (0x1 << GLOBAL_XSPI_DQS_CTRL__DS0_POS)
#define GLOBAL_XSPI_DQS_CTRL__DS0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__DS0_POS)
#define GLOBAL_XSPI_DQS_CTRL__DS0_CLEAR                                             (~GLOBAL_XSPI_DQS_CTRL__DS0_MASK)
#define GLOBAL_XSPI_DQS_CTRL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_DQS_CTRL__DS1_POS                                               1
#define GLOBAL_XSPI_DQS_CTRL__DS1_WIDTH                                             1
#define GLOBAL_XSPI_DQS_CTRL__DS1_MASK                                              (0x1 << GLOBAL_XSPI_DQS_CTRL__DS1_POS)
#define GLOBAL_XSPI_DQS_CTRL__DS1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__DS1_POS)
#define GLOBAL_XSPI_DQS_CTRL__DS1_CLEAR                                             (~GLOBAL_XSPI_DQS_CTRL__DS1_MASK)
#define GLOBAL_XSPI_DQS_CTRL__DS1_RESET                                             0x0

/* Field HE definitions */
#define GLOBAL_XSPI_DQS_CTRL__HE_POS                                                2
#define GLOBAL_XSPI_DQS_CTRL__HE_WIDTH                                              1
#define GLOBAL_XSPI_DQS_CTRL__HE_MASK                                               (0x1 << GLOBAL_XSPI_DQS_CTRL__HE_POS)
#define GLOBAL_XSPI_DQS_CTRL__HE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__HE_POS)
#define GLOBAL_XSPI_DQS_CTRL__HE_CLEAR                                              (~GLOBAL_XSPI_DQS_CTRL__HE_MASK)
#define GLOBAL_XSPI_DQS_CTRL__HE_RESET                                              0x0

/* Field IE definitions */
#define GLOBAL_XSPI_DQS_CTRL__IE_POS                                                3
#define GLOBAL_XSPI_DQS_CTRL__IE_WIDTH                                              1
#define GLOBAL_XSPI_DQS_CTRL__IE_MASK                                               (0x1 << GLOBAL_XSPI_DQS_CTRL__IE_POS)
#define GLOBAL_XSPI_DQS_CTRL__IE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__IE_POS)
#define GLOBAL_XSPI_DQS_CTRL__IE_CLEAR                                              (~GLOBAL_XSPI_DQS_CTRL__IE_MASK)
#define GLOBAL_XSPI_DQS_CTRL__IE_RESET                                              0x1

/* Field PE definitions */
#define GLOBAL_XSPI_DQS_CTRL__PE_POS                                                4
#define GLOBAL_XSPI_DQS_CTRL__PE_WIDTH                                              1
#define GLOBAL_XSPI_DQS_CTRL__PE_MASK                                               (0x1 << GLOBAL_XSPI_DQS_CTRL__PE_POS)
#define GLOBAL_XSPI_DQS_CTRL__PE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__PE_POS)
#define GLOBAL_XSPI_DQS_CTRL__PE_CLEAR                                              (~GLOBAL_XSPI_DQS_CTRL__PE_MASK)
#define GLOBAL_XSPI_DQS_CTRL__PE_RESET                                              0x0

/* Field PS definitions */
#define GLOBAL_XSPI_DQS_CTRL__PS_POS                                                5
#define GLOBAL_XSPI_DQS_CTRL__PS_WIDTH                                              1
#define GLOBAL_XSPI_DQS_CTRL__PS_MASK                                               (0x1 << GLOBAL_XSPI_DQS_CTRL__PS_POS)
#define GLOBAL_XSPI_DQS_CTRL__PS_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__PS_POS)
#define GLOBAL_XSPI_DQS_CTRL__PS_CLEAR                                              (~GLOBAL_XSPI_DQS_CTRL__PS_MASK)
#define GLOBAL_XSPI_DQS_CTRL__PS_RESET                                              0x0

/* Field SL definitions */
#define GLOBAL_XSPI_DQS_CTRL__SL_POS                                                6
#define GLOBAL_XSPI_DQS_CTRL__SL_WIDTH                                              1
#define GLOBAL_XSPI_DQS_CTRL__SL_MASK                                               (0x1 << GLOBAL_XSPI_DQS_CTRL__SL_POS)
#define GLOBAL_XSPI_DQS_CTRL__SL_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__SL_POS)
#define GLOBAL_XSPI_DQS_CTRL__SL_CLEAR                                              (~GLOBAL_XSPI_DQS_CTRL__SL_MASK)
#define GLOBAL_XSPI_DQS_CTRL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_DQS_CTRL__ST0_POS                                               7
#define GLOBAL_XSPI_DQS_CTRL__ST0_WIDTH                                             1
#define GLOBAL_XSPI_DQS_CTRL__ST0_MASK                                              (0x1 << GLOBAL_XSPI_DQS_CTRL__ST0_POS)
#define GLOBAL_XSPI_DQS_CTRL__ST0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__ST0_POS)
#define GLOBAL_XSPI_DQS_CTRL__ST0_CLEAR                                             (~GLOBAL_XSPI_DQS_CTRL__ST0_MASK)
#define GLOBAL_XSPI_DQS_CTRL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_DQS_CTRL__ST1_POS                                               8
#define GLOBAL_XSPI_DQS_CTRL__ST1_WIDTH                                             1
#define GLOBAL_XSPI_DQS_CTRL__ST1_MASK                                              (0x1 << GLOBAL_XSPI_DQS_CTRL__ST1_POS)
#define GLOBAL_XSPI_DQS_CTRL__ST1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_DQS_CTRL__ST1_POS)
#define GLOBAL_XSPI_DQS_CTRL__ST1_CLEAR                                             (~GLOBAL_XSPI_DQS_CTRL__ST1_MASK)
#define GLOBAL_XSPI_DQS_CTRL__ST1_RESET                                             0x0


/* Register XSPI_CLK_CTRL*/
#define GLOBAL_XSPI_CLK_CTRL_OFFSET                                                 0x8880
#define GLOBAL_XSPI_CLK_CTRL_SIZE                                                   32
#define GLOBAL_XSPI_CLK_CTRL_RESET                                                  0x8

/* Fields for register XSPI_CLK_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_CLK_CTRL__DS0_POS                                               0
#define GLOBAL_XSPI_CLK_CTRL__DS0_WIDTH                                             1
#define GLOBAL_XSPI_CLK_CTRL__DS0_MASK                                              (0x1 << GLOBAL_XSPI_CLK_CTRL__DS0_POS)
#define GLOBAL_XSPI_CLK_CTRL__DS0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__DS0_POS)
#define GLOBAL_XSPI_CLK_CTRL__DS0_CLEAR                                             (~GLOBAL_XSPI_CLK_CTRL__DS0_MASK)
#define GLOBAL_XSPI_CLK_CTRL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_CLK_CTRL__DS1_POS                                               1
#define GLOBAL_XSPI_CLK_CTRL__DS1_WIDTH                                             1
#define GLOBAL_XSPI_CLK_CTRL__DS1_MASK                                              (0x1 << GLOBAL_XSPI_CLK_CTRL__DS1_POS)
#define GLOBAL_XSPI_CLK_CTRL__DS1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__DS1_POS)
#define GLOBAL_XSPI_CLK_CTRL__DS1_CLEAR                                             (~GLOBAL_XSPI_CLK_CTRL__DS1_MASK)
#define GLOBAL_XSPI_CLK_CTRL__DS1_RESET                                             0x0

/* Field HE definitions */
#define GLOBAL_XSPI_CLK_CTRL__HE_POS                                                2
#define GLOBAL_XSPI_CLK_CTRL__HE_WIDTH                                              1
#define GLOBAL_XSPI_CLK_CTRL__HE_MASK                                               (0x1 << GLOBAL_XSPI_CLK_CTRL__HE_POS)
#define GLOBAL_XSPI_CLK_CTRL__HE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__HE_POS)
#define GLOBAL_XSPI_CLK_CTRL__HE_CLEAR                                              (~GLOBAL_XSPI_CLK_CTRL__HE_MASK)
#define GLOBAL_XSPI_CLK_CTRL__HE_RESET                                              0x0

/* Field IE definitions */
#define GLOBAL_XSPI_CLK_CTRL__IE_POS                                                3
#define GLOBAL_XSPI_CLK_CTRL__IE_WIDTH                                              1
#define GLOBAL_XSPI_CLK_CTRL__IE_MASK                                               (0x1 << GLOBAL_XSPI_CLK_CTRL__IE_POS)
#define GLOBAL_XSPI_CLK_CTRL__IE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__IE_POS)
#define GLOBAL_XSPI_CLK_CTRL__IE_CLEAR                                              (~GLOBAL_XSPI_CLK_CTRL__IE_MASK)
#define GLOBAL_XSPI_CLK_CTRL__IE_RESET                                              0x1

/* Field PE definitions */
#define GLOBAL_XSPI_CLK_CTRL__PE_POS                                                4
#define GLOBAL_XSPI_CLK_CTRL__PE_WIDTH                                              1
#define GLOBAL_XSPI_CLK_CTRL__PE_MASK                                               (0x1 << GLOBAL_XSPI_CLK_CTRL__PE_POS)
#define GLOBAL_XSPI_CLK_CTRL__PE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__PE_POS)
#define GLOBAL_XSPI_CLK_CTRL__PE_CLEAR                                              (~GLOBAL_XSPI_CLK_CTRL__PE_MASK)
#define GLOBAL_XSPI_CLK_CTRL__PE_RESET                                              0x0

/* Field PS definitions */
#define GLOBAL_XSPI_CLK_CTRL__PS_POS                                                5
#define GLOBAL_XSPI_CLK_CTRL__PS_WIDTH                                              1
#define GLOBAL_XSPI_CLK_CTRL__PS_MASK                                               (0x1 << GLOBAL_XSPI_CLK_CTRL__PS_POS)
#define GLOBAL_XSPI_CLK_CTRL__PS_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__PS_POS)
#define GLOBAL_XSPI_CLK_CTRL__PS_CLEAR                                              (~GLOBAL_XSPI_CLK_CTRL__PS_MASK)
#define GLOBAL_XSPI_CLK_CTRL__PS_RESET                                              0x0

/* Field SL definitions */
#define GLOBAL_XSPI_CLK_CTRL__SL_POS                                                6
#define GLOBAL_XSPI_CLK_CTRL__SL_WIDTH                                              1
#define GLOBAL_XSPI_CLK_CTRL__SL_MASK                                               (0x1 << GLOBAL_XSPI_CLK_CTRL__SL_POS)
#define GLOBAL_XSPI_CLK_CTRL__SL_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__SL_POS)
#define GLOBAL_XSPI_CLK_CTRL__SL_CLEAR                                              (~GLOBAL_XSPI_CLK_CTRL__SL_MASK)
#define GLOBAL_XSPI_CLK_CTRL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_CLK_CTRL__ST0_POS                                               7
#define GLOBAL_XSPI_CLK_CTRL__ST0_WIDTH                                             1
#define GLOBAL_XSPI_CLK_CTRL__ST0_MASK                                              (0x1 << GLOBAL_XSPI_CLK_CTRL__ST0_POS)
#define GLOBAL_XSPI_CLK_CTRL__ST0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__ST0_POS)
#define GLOBAL_XSPI_CLK_CTRL__ST0_CLEAR                                             (~GLOBAL_XSPI_CLK_CTRL__ST0_MASK)
#define GLOBAL_XSPI_CLK_CTRL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_CLK_CTRL__ST1_POS                                               8
#define GLOBAL_XSPI_CLK_CTRL__ST1_WIDTH                                             1
#define GLOBAL_XSPI_CLK_CTRL__ST1_MASK                                              (0x1 << GLOBAL_XSPI_CLK_CTRL__ST1_POS)
#define GLOBAL_XSPI_CLK_CTRL__ST1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CLK_CTRL__ST1_POS)
#define GLOBAL_XSPI_CLK_CTRL__ST1_CLEAR                                             (~GLOBAL_XSPI_CLK_CTRL__ST1_MASK)
#define GLOBAL_XSPI_CLK_CTRL__ST1_RESET                                             0x0


/* Register XSPI_CLK_N_CTRL*/
#define GLOBAL_XSPI_CLK_N_CTRL_OFFSET                                               0x8884
#define GLOBAL_XSPI_CLK_N_CTRL_SIZE                                                 32
#define GLOBAL_XSPI_CLK_N_CTRL_RESET                                                0x8

/* Fields for register XSPI_CLK_N_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_POS                                             0
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_WIDTH                                           1
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_MASK                                            (0x1 << GLOBAL_XSPI_CLK_N_CTRL__DS0_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__DS0_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_CLEAR                                           (~GLOBAL_XSPI_CLK_N_CTRL__DS0_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_POS                                             1
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_WIDTH                                           1
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_MASK                                            (0x1 << GLOBAL_XSPI_CLK_N_CTRL__DS1_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__DS1_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_CLEAR                                           (~GLOBAL_XSPI_CLK_N_CTRL__DS1_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__DS1_RESET                                           0x0

/* Field HE definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__HE_POS                                              2
#define GLOBAL_XSPI_CLK_N_CTRL__HE_WIDTH                                            1
#define GLOBAL_XSPI_CLK_N_CTRL__HE_MASK                                             (0x1 << GLOBAL_XSPI_CLK_N_CTRL__HE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__HE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__HE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__HE_CLEAR                                            (~GLOBAL_XSPI_CLK_N_CTRL__HE_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__HE_RESET                                            0x0

/* Field IE definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__IE_POS                                              3
#define GLOBAL_XSPI_CLK_N_CTRL__IE_WIDTH                                            1
#define GLOBAL_XSPI_CLK_N_CTRL__IE_MASK                                             (0x1 << GLOBAL_XSPI_CLK_N_CTRL__IE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__IE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__IE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__IE_CLEAR                                            (~GLOBAL_XSPI_CLK_N_CTRL__IE_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__IE_RESET                                            0x1

/* Field PE definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__PE_POS                                              4
#define GLOBAL_XSPI_CLK_N_CTRL__PE_WIDTH                                            1
#define GLOBAL_XSPI_CLK_N_CTRL__PE_MASK                                             (0x1 << GLOBAL_XSPI_CLK_N_CTRL__PE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__PE_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__PE_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__PE_CLEAR                                            (~GLOBAL_XSPI_CLK_N_CTRL__PE_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__PE_RESET                                            0x0

/* Field PS definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__PS_POS                                              5
#define GLOBAL_XSPI_CLK_N_CTRL__PS_WIDTH                                            1
#define GLOBAL_XSPI_CLK_N_CTRL__PS_MASK                                             (0x1 << GLOBAL_XSPI_CLK_N_CTRL__PS_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__PS_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__PS_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__PS_CLEAR                                            (~GLOBAL_XSPI_CLK_N_CTRL__PS_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__PS_RESET                                            0x0

/* Field SL definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__SL_POS                                              6
#define GLOBAL_XSPI_CLK_N_CTRL__SL_WIDTH                                            1
#define GLOBAL_XSPI_CLK_N_CTRL__SL_MASK                                             (0x1 << GLOBAL_XSPI_CLK_N_CTRL__SL_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__SL_SET(x)                                           (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__SL_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__SL_CLEAR                                            (~GLOBAL_XSPI_CLK_N_CTRL__SL_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_POS                                             7
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_WIDTH                                           1
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_MASK                                            (0x1 << GLOBAL_XSPI_CLK_N_CTRL__ST0_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__ST0_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_CLEAR                                           (~GLOBAL_XSPI_CLK_N_CTRL__ST0_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_POS                                             8
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_WIDTH                                           1
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_MASK                                            (0x1 << GLOBAL_XSPI_CLK_N_CTRL__ST1_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_SET(x)                                          (((x) & 0x1 ) << GLOBAL_XSPI_CLK_N_CTRL__ST1_POS)
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_CLEAR                                           (~GLOBAL_XSPI_CLK_N_CTRL__ST1_MASK)
#define GLOBAL_XSPI_CLK_N_CTRL__ST1_RESET                                           0x0


/* Register XSPI_CS0_CTRL*/
#define GLOBAL_XSPI_CS0_CTRL_OFFSET                                                 0x8888
#define GLOBAL_XSPI_CS0_CTRL_SIZE                                                   32
#define GLOBAL_XSPI_CS0_CTRL_RESET                                                  0x8

/* Fields for register XSPI_CS0_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_CS0_CTRL__DS0_POS                                               0
#define GLOBAL_XSPI_CS0_CTRL__DS0_WIDTH                                             1
#define GLOBAL_XSPI_CS0_CTRL__DS0_MASK                                              (0x1 << GLOBAL_XSPI_CS0_CTRL__DS0_POS)
#define GLOBAL_XSPI_CS0_CTRL__DS0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__DS0_POS)
#define GLOBAL_XSPI_CS0_CTRL__DS0_CLEAR                                             (~GLOBAL_XSPI_CS0_CTRL__DS0_MASK)
#define GLOBAL_XSPI_CS0_CTRL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_CS0_CTRL__DS1_POS                                               1
#define GLOBAL_XSPI_CS0_CTRL__DS1_WIDTH                                             1
#define GLOBAL_XSPI_CS0_CTRL__DS1_MASK                                              (0x1 << GLOBAL_XSPI_CS0_CTRL__DS1_POS)
#define GLOBAL_XSPI_CS0_CTRL__DS1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__DS1_POS)
#define GLOBAL_XSPI_CS0_CTRL__DS1_CLEAR                                             (~GLOBAL_XSPI_CS0_CTRL__DS1_MASK)
#define GLOBAL_XSPI_CS0_CTRL__DS1_RESET                                             0x0

/* Field HE definitions */
#define GLOBAL_XSPI_CS0_CTRL__HE_POS                                                2
#define GLOBAL_XSPI_CS0_CTRL__HE_WIDTH                                              1
#define GLOBAL_XSPI_CS0_CTRL__HE_MASK                                               (0x1 << GLOBAL_XSPI_CS0_CTRL__HE_POS)
#define GLOBAL_XSPI_CS0_CTRL__HE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__HE_POS)
#define GLOBAL_XSPI_CS0_CTRL__HE_CLEAR                                              (~GLOBAL_XSPI_CS0_CTRL__HE_MASK)
#define GLOBAL_XSPI_CS0_CTRL__HE_RESET                                              0x0

/* Field IE definitions */
#define GLOBAL_XSPI_CS0_CTRL__IE_POS                                                3
#define GLOBAL_XSPI_CS0_CTRL__IE_WIDTH                                              1
#define GLOBAL_XSPI_CS0_CTRL__IE_MASK                                               (0x1 << GLOBAL_XSPI_CS0_CTRL__IE_POS)
#define GLOBAL_XSPI_CS0_CTRL__IE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__IE_POS)
#define GLOBAL_XSPI_CS0_CTRL__IE_CLEAR                                              (~GLOBAL_XSPI_CS0_CTRL__IE_MASK)
#define GLOBAL_XSPI_CS0_CTRL__IE_RESET                                              0x1

/* Field PE definitions */
#define GLOBAL_XSPI_CS0_CTRL__PE_POS                                                4
#define GLOBAL_XSPI_CS0_CTRL__PE_WIDTH                                              1
#define GLOBAL_XSPI_CS0_CTRL__PE_MASK                                               (0x1 << GLOBAL_XSPI_CS0_CTRL__PE_POS)
#define GLOBAL_XSPI_CS0_CTRL__PE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__PE_POS)
#define GLOBAL_XSPI_CS0_CTRL__PE_CLEAR                                              (~GLOBAL_XSPI_CS0_CTRL__PE_MASK)
#define GLOBAL_XSPI_CS0_CTRL__PE_RESET                                              0x0

/* Field PS definitions */
#define GLOBAL_XSPI_CS0_CTRL__PS_POS                                                5
#define GLOBAL_XSPI_CS0_CTRL__PS_WIDTH                                              1
#define GLOBAL_XSPI_CS0_CTRL__PS_MASK                                               (0x1 << GLOBAL_XSPI_CS0_CTRL__PS_POS)
#define GLOBAL_XSPI_CS0_CTRL__PS_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__PS_POS)
#define GLOBAL_XSPI_CS0_CTRL__PS_CLEAR                                              (~GLOBAL_XSPI_CS0_CTRL__PS_MASK)
#define GLOBAL_XSPI_CS0_CTRL__PS_RESET                                              0x0

/* Field SL definitions */
#define GLOBAL_XSPI_CS0_CTRL__SL_POS                                                6
#define GLOBAL_XSPI_CS0_CTRL__SL_WIDTH                                              1
#define GLOBAL_XSPI_CS0_CTRL__SL_MASK                                               (0x1 << GLOBAL_XSPI_CS0_CTRL__SL_POS)
#define GLOBAL_XSPI_CS0_CTRL__SL_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__SL_POS)
#define GLOBAL_XSPI_CS0_CTRL__SL_CLEAR                                              (~GLOBAL_XSPI_CS0_CTRL__SL_MASK)
#define GLOBAL_XSPI_CS0_CTRL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_CS0_CTRL__ST0_POS                                               7
#define GLOBAL_XSPI_CS0_CTRL__ST0_WIDTH                                             1
#define GLOBAL_XSPI_CS0_CTRL__ST0_MASK                                              (0x1 << GLOBAL_XSPI_CS0_CTRL__ST0_POS)
#define GLOBAL_XSPI_CS0_CTRL__ST0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__ST0_POS)
#define GLOBAL_XSPI_CS0_CTRL__ST0_CLEAR                                             (~GLOBAL_XSPI_CS0_CTRL__ST0_MASK)
#define GLOBAL_XSPI_CS0_CTRL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_CS0_CTRL__ST1_POS                                               8
#define GLOBAL_XSPI_CS0_CTRL__ST1_WIDTH                                             1
#define GLOBAL_XSPI_CS0_CTRL__ST1_MASK                                              (0x1 << GLOBAL_XSPI_CS0_CTRL__ST1_POS)
#define GLOBAL_XSPI_CS0_CTRL__ST1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS0_CTRL__ST1_POS)
#define GLOBAL_XSPI_CS0_CTRL__ST1_CLEAR                                             (~GLOBAL_XSPI_CS0_CTRL__ST1_MASK)
#define GLOBAL_XSPI_CS0_CTRL__ST1_RESET                                             0x0


/* Register XSPI_CS1_CTRL*/
#define GLOBAL_XSPI_CS1_CTRL_OFFSET                                                 0x888C
#define GLOBAL_XSPI_CS1_CTRL_SIZE                                                   32
#define GLOBAL_XSPI_CS1_CTRL_RESET                                                  0x8

/* Fields for register XSPI_CS1_CTRL */

/* Field DS0 definitions */
#define GLOBAL_XSPI_CS1_CTRL__DS0_POS                                               0
#define GLOBAL_XSPI_CS1_CTRL__DS0_WIDTH                                             1
#define GLOBAL_XSPI_CS1_CTRL__DS0_MASK                                              (0x1 << GLOBAL_XSPI_CS1_CTRL__DS0_POS)
#define GLOBAL_XSPI_CS1_CTRL__DS0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__DS0_POS)
#define GLOBAL_XSPI_CS1_CTRL__DS0_CLEAR                                             (~GLOBAL_XSPI_CS1_CTRL__DS0_MASK)
#define GLOBAL_XSPI_CS1_CTRL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define GLOBAL_XSPI_CS1_CTRL__DS1_POS                                               1
#define GLOBAL_XSPI_CS1_CTRL__DS1_WIDTH                                             1
#define GLOBAL_XSPI_CS1_CTRL__DS1_MASK                                              (0x1 << GLOBAL_XSPI_CS1_CTRL__DS1_POS)
#define GLOBAL_XSPI_CS1_CTRL__DS1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__DS1_POS)
#define GLOBAL_XSPI_CS1_CTRL__DS1_CLEAR                                             (~GLOBAL_XSPI_CS1_CTRL__DS1_MASK)
#define GLOBAL_XSPI_CS1_CTRL__DS1_RESET                                             0x0

/* Field HE definitions */
#define GLOBAL_XSPI_CS1_CTRL__HE_POS                                                2
#define GLOBAL_XSPI_CS1_CTRL__HE_WIDTH                                              1
#define GLOBAL_XSPI_CS1_CTRL__HE_MASK                                               (0x1 << GLOBAL_XSPI_CS1_CTRL__HE_POS)
#define GLOBAL_XSPI_CS1_CTRL__HE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__HE_POS)
#define GLOBAL_XSPI_CS1_CTRL__HE_CLEAR                                              (~GLOBAL_XSPI_CS1_CTRL__HE_MASK)
#define GLOBAL_XSPI_CS1_CTRL__HE_RESET                                              0x0

/* Field IE definitions */
#define GLOBAL_XSPI_CS1_CTRL__IE_POS                                                3
#define GLOBAL_XSPI_CS1_CTRL__IE_WIDTH                                              1
#define GLOBAL_XSPI_CS1_CTRL__IE_MASK                                               (0x1 << GLOBAL_XSPI_CS1_CTRL__IE_POS)
#define GLOBAL_XSPI_CS1_CTRL__IE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__IE_POS)
#define GLOBAL_XSPI_CS1_CTRL__IE_CLEAR                                              (~GLOBAL_XSPI_CS1_CTRL__IE_MASK)
#define GLOBAL_XSPI_CS1_CTRL__IE_RESET                                              0x1

/* Field PE definitions */
#define GLOBAL_XSPI_CS1_CTRL__PE_POS                                                4
#define GLOBAL_XSPI_CS1_CTRL__PE_WIDTH                                              1
#define GLOBAL_XSPI_CS1_CTRL__PE_MASK                                               (0x1 << GLOBAL_XSPI_CS1_CTRL__PE_POS)
#define GLOBAL_XSPI_CS1_CTRL__PE_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__PE_POS)
#define GLOBAL_XSPI_CS1_CTRL__PE_CLEAR                                              (~GLOBAL_XSPI_CS1_CTRL__PE_MASK)
#define GLOBAL_XSPI_CS1_CTRL__PE_RESET                                              0x0

/* Field PS definitions */
#define GLOBAL_XSPI_CS1_CTRL__PS_POS                                                5
#define GLOBAL_XSPI_CS1_CTRL__PS_WIDTH                                              1
#define GLOBAL_XSPI_CS1_CTRL__PS_MASK                                               (0x1 << GLOBAL_XSPI_CS1_CTRL__PS_POS)
#define GLOBAL_XSPI_CS1_CTRL__PS_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__PS_POS)
#define GLOBAL_XSPI_CS1_CTRL__PS_CLEAR                                              (~GLOBAL_XSPI_CS1_CTRL__PS_MASK)
#define GLOBAL_XSPI_CS1_CTRL__PS_RESET                                              0x0

/* Field SL definitions */
#define GLOBAL_XSPI_CS1_CTRL__SL_POS                                                6
#define GLOBAL_XSPI_CS1_CTRL__SL_WIDTH                                              1
#define GLOBAL_XSPI_CS1_CTRL__SL_MASK                                               (0x1 << GLOBAL_XSPI_CS1_CTRL__SL_POS)
#define GLOBAL_XSPI_CS1_CTRL__SL_SET(x)                                             (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__SL_POS)
#define GLOBAL_XSPI_CS1_CTRL__SL_CLEAR                                              (~GLOBAL_XSPI_CS1_CTRL__SL_MASK)
#define GLOBAL_XSPI_CS1_CTRL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define GLOBAL_XSPI_CS1_CTRL__ST0_POS                                               7
#define GLOBAL_XSPI_CS1_CTRL__ST0_WIDTH                                             1
#define GLOBAL_XSPI_CS1_CTRL__ST0_MASK                                              (0x1 << GLOBAL_XSPI_CS1_CTRL__ST0_POS)
#define GLOBAL_XSPI_CS1_CTRL__ST0_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__ST0_POS)
#define GLOBAL_XSPI_CS1_CTRL__ST0_CLEAR                                             (~GLOBAL_XSPI_CS1_CTRL__ST0_MASK)
#define GLOBAL_XSPI_CS1_CTRL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define GLOBAL_XSPI_CS1_CTRL__ST1_POS                                               8
#define GLOBAL_XSPI_CS1_CTRL__ST1_WIDTH                                             1
#define GLOBAL_XSPI_CS1_CTRL__ST1_MASK                                              (0x1 << GLOBAL_XSPI_CS1_CTRL__ST1_POS)
#define GLOBAL_XSPI_CS1_CTRL__ST1_SET(x)                                            (((x) & 0x1 ) << GLOBAL_XSPI_CS1_CTRL__ST1_POS)
#define GLOBAL_XSPI_CS1_CTRL__ST1_CLEAR                                             (~GLOBAL_XSPI_CS1_CTRL__ST1_MASK)
#define GLOBAL_XSPI_CS1_CTRL__ST1_RESET                                             0x0


#ifdef __cplusplus
}
#endif

#endif // _GLOBAL_REGISTERS_H_
