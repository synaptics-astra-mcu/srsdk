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

#ifndef _LP_CLKRST_REGISTERS_H_
#define _LP_CLKRST_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LP_CLKRST_S_BASE_ADDRESS                                                    MEMMAP_LP_CLKRST_BASE_ADDRESS
#define LP_CLKRST_S_END_ADDRESS                                                     MEMMAP_LP_CLKRST_END_ADDRESS

#define LP_CLKRST_NS_BASE_ADDRESS                                                   MEMMAP_LP_CLKRST_NS_BASE_ADDRESS
#define LP_CLKRST_NS_END_ADDRESS                                                    MEMMAP_LP_CLKRST_NS_END_ADDRESS

#define LP_CLKRST_BASE_ADDRESS                                                      LP_CLKRST_S_BASE_ADDRESS
#define LP_CLKRST_END_ADDRESS                                                       LP_CLKRST_S_END_ADDRESS


/* Register LP_PROC_CLK_RST_CLK_ENABLE*/
#define LP_PROC_CLK_RST_CLK_ENABLE_OFFSET                                           0x0
#define LP_PROC_CLK_RST_CLK_ENABLE_SIZE                                             32
#define LP_PROC_CLK_RST_CLK_ENABLE_RESET                                            0x24043f

/* Fields for register LP_PROC_CLK_RST_CLK_ENABLE */

/* Field LPP_MEMA_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_POS                             0
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_WIDTH                           1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_MASK                            (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_SET(x)                          (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_CLEAR                           (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMA_CLK_EN_RESET                           0x1

/* Field LPP_MEMB_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_POS                             1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_WIDTH                           1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_MASK                            (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_SET(x)                          (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_CLEAR                           (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_MEMB_CLK_EN_RESET                           0x1

/* Field LPP_M4CACHE_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_POS                          2
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_WIDTH                        1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_MASK                         (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_CLEAR                        (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4CACHE_CLK_EN_RESET                        0x1

/* Field LPP_M4_HCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_POS                              3
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_WIDTH                            1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_MASK                             (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_SET(x)                           (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_CLEAR                            (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_HCLK_EN_RESET                            0x1

/* Field LPP_M4_DAP_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_POS                           4
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_WIDTH                         1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_MASK                          (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_CLEAR                         (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_DAP_CLK_EN_RESET                         0x1

/* Field LPP_M4_CTI_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_POS                           5
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_WIDTH                         1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_MASK                          (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_CLEAR                         (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_M4_CTI_CLK_EN_RESET                         0x1

/* Field LPP_LX7_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_POS                              6
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_WIDTH                            1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_MASK                             (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_SET(x)                           (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_CLEAR                            (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_CLK_EN_RESET                            0x0

/* Field LPP_LX7_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_POS                             7
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_WIDTH                           1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_MASK                            (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_SET(x)                          (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_CLEAR                           (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_LX7_PCLK_EN_RESET                           0x0

/* Field LPP_NNMSS_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_POS                            8
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNMSS_CLK_EN_RESET                          0x0

/* Field LPP_NNENG_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_POS                            9
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_NNENG_CLK_EN_RESET                          0x0

/* Field LPP_CFG_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_POS                              10
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_WIDTH                            1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_MASK                             (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_SET(x)                           (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_CLEAR                            (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_CFG_CLK_EN_RESET                            0x1

/* Field LPP_WDOG_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_POS                            11
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_PCLK_EN_RESET                          0x0

/* Field LPP_TIMER1_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_POS                          12
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_WIDTH                        1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_MASK                         (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_CLEAR                        (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_PCLK_EN_RESET                        0x0

/* Field LPP_TIMER2_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_POS                          13
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_WIDTH                        1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_MASK                         (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_CLEAR                        (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_PCLK_EN_RESET                        0x0

/* Field LPP_TIMER1_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_POS                           14
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_WIDTH                         1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_MASK                          (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_CLEAR                         (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER1_CLK_EN_RESET                         0x0

/* Field LPP_TIMER2_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_POS                           15
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_WIDTH                         1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_MASK                          (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_CLEAR                         (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_TIMER2_CLK_EN_RESET                         0x0

/* Field LPP_WDOG_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_POS                             16
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_WIDTH                           1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_MASK                            (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_SET(x)                          (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_CLEAR                           (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_WDOG_CLK_EN_RESET                           0x0

/* Field LPP_GPIO_DB_CLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_POS                          17
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_WIDTH                        1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_MASK                         (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_CLEAR                        (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_DB_CLK_EN_RESET                        0x0

/* Field LPP_UART_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_POS                            18
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_PCLK_EN_RESET                          0x1

/* Field LPP_GPIO_PCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_POS                            19
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_EN_RESET                          0x0

/* Field LPP_GPIO_PCLK_INT_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_POS                        20
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_WIDTH                      1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_MASK                       (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_SET(x)                     (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_CLEAR                      (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_GPIO_PCLK_INT_EN_RESET                      0x0

/* Field LPP_UART_SCLK_EN definitions */
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_POS                            21
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_WIDTH                          1
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_MASK                           (0x1 << LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_POS)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_CLEAR                          (~LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_MASK)
#define LP_PROC_CLK_RST_CLK_ENABLE__LPP_UART_SCLK_EN_RESET                          0x1


/* Register LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL*/
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL_OFFSET                                   0x4
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL_SIZE                                     32
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL_RESET                                    0x25

/* Fields for register LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL */

/* Field EN definitions */
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_POS                                  0
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_WIDTH                                1
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_MASK                                 (0x1 << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_SET(x)                               (((x) & 0x1 ) << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_CLEAR                                (~LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_MASK)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__EN_RESET                                0x1

/* Field PLL_SWITCH definitions */
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_POS                          1
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_WIDTH                        1
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_MASK                         (0x1 << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_CLEAR                        (~LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_MASK)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__PLL_SWITCH_RESET                        0x0

/* Field SWITCH definitions */
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_POS                              2
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_WIDTH                            1
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_MASK                             (0x1 << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_SET(x)                           (((x) & 0x1 ) << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_CLEAR                            (~LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_MASK)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SWITCH_RESET                            0x1

/* Field D3SWITCH definitions */
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_POS                            3
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_WIDTH                          1
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_MASK                           (0x1 << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_CLEAR                          (~LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_MASK)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__D3SWITCH_RESET                          0x0

/* Field SEL definitions */
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_POS                                 4
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_WIDTH                               3
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_MASK                                (0x7 << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_SET(x)                              (((x) & 0x7 ) << LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_POS)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_CLEAR                               (~LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_MASK)
#define LP_PROC_CLK_RST_GEAR2_APB_CLK_CTRL__SEL_RESET                               0x2


/* Register LP_PROC_CLK_RST_UART2_SCLK_CTRL*/
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL_OFFSET                                      0x8
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL_SIZE                                        32
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL_RESET                                       0x11

/* Fields for register LP_PROC_CLK_RST_UART2_SCLK_CTRL */

/* Field EN definitions */
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_POS                                     0
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_WIDTH                                   1
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_MASK                                    (0x1 << LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_SET(x)                                  (((x) & 0x1 ) << LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_CLEAR                                   (~LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_MASK)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__EN_RESET                                   0x1

/* Field PLL_SWITCH definitions */
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_POS                             1
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_WIDTH                           1
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_MASK                            (0x1 << LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_SET(x)                          (((x) & 0x1 ) << LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_CLEAR                           (~LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_MASK)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__PLL_SWITCH_RESET                           0x0

/* Field SWITCH definitions */
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_POS                                 2
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_WIDTH                               1
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_MASK                                (0x1 << LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_CLEAR                               (~LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_MASK)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SWITCH_RESET                               0x0

/* Field D3SWITCH definitions */
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_POS                               3
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_WIDTH                             1
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_MASK                              (0x1 << LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_SET(x)                            (((x) & 0x1 ) << LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_CLEAR                             (~LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_MASK)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__D3SWITCH_RESET                             0x0

/* Field SEL definitions */
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_POS                                    4
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_WIDTH                                  3
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_MASK                                   (0x7 << LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_SET(x)                                 (((x) & 0x7 ) << LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_POS)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_CLEAR                                  (~LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_MASK)
#define LP_PROC_CLK_RST_UART2_SCLK_CTRL__SEL_RESET                                  0x1


/* Register LP_PROC_CLK_RST_LP_PROC_RST*/
#define LP_PROC_CLK_RST_LP_PROC_RST_OFFSET                                          0xC
#define LP_PROC_CLK_RST_LP_PROC_RST_SIZE                                            32
#define LP_PROC_CLK_RST_LP_PROC_RST_RESET                                           0x0

/* Fields for register LP_PROC_CLK_RST_LP_PROC_RST */

/* Field LP_UART_S_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_POS                         0
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_S_SYNC_RST_RESET                       0x0

/* Field LP_UART_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_POS                         1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_UART_P_SYNC_RST_RESET                       0x0

/* Field LP_WDOG_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_POS                         2
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_P_SYNC_RST_RESET                       0x0

/* Field LP_WDOG_RES_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_POS                       3
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_WIDTH                     1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_MASK                      (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_CLEAR                     (~LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_WDOG_RES_SYNC_RST_RESET                     0x0

/* Field LP_TIMER1_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_POS                         4
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER1_SYNC_RST_RESET                       0x0

/* Field LP_TIMER2_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_POS                         5
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_TIMER2_SYNC_RST_RESET                       0x0

/* Field LP_GPIO_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_POS                         6
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_P_SYNC_RST_RESET                       0x0

/* Field LP_GPIO_D_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_POS                         7
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_GPIO_D_SYNC_RST_RESET                       0x0

/* Field LP_CFG_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_POS                            8
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_WIDTH                          1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_MASK                           (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_SET(x)                         (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_CLEAR                          (~LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CFG_SYNC_RST_RESET                          0x0

/* Field LP_M4_POR_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_POS                         9
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_POR_SYNC_RST_RESET                       0x0

/* Field LP_M4_SYS_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_POS                         10
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_SYS_SYNC_RST_RESET                       0x0

/* Field LP_M4_CTI_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_POS                         11
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CTI_SYNC_RST_RESET                       0x0

/* Field LP_M4_DAP_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_POS                         12
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_DAP_SYNC_RST_RESET                       0x0

/* Field LP_M4_CACHE_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_POS                       13
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_WIDTH                     1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_MASK                      (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_CLEAR                     (~LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_M4_CACHE_SYNC_RST_RESET                     0x0

/* Field LP_LX7_B_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_POS                          14
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_WIDTH                        1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_MASK                         (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_CLEAR                        (~LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_B_SYNC_RST_RESET                        0x0

/* Field LP_LX7_D_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_POS                          15
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_WIDTH                        1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_MASK                         (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_CLEAR                        (~LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_LX7_D_SYNC_RST_RESET                        0x0

/* Field LP_NNMSS_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_POS                          16
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_WIDTH                        1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_MASK                         (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_CLEAR                        (~LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNMSS_SYNC_RST_RESET                        0x0

/* Field LP_NNENG_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_POS                          17
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_WIDTH                        1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_MASK                         (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_CLEAR                        (~LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_NNENG_SYNC_RST_RESET                        0x0

/* Field LP_CONF_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_POS                         18
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_WIDTH                       1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_MASK                        (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_CLEAR                       (~LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_CONF_P_SYNC_RST_RESET                       0x0

/* Field LP_MEMA_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_POS                           19
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_WIDTH                         1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_MASK                          (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_CLEAR                         (~LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMA_SYNC_RST_RESET                         0x0

/* Field LP_MEMB_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_POS                           20
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_WIDTH                         1
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_MASK                          (0x1 << LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_SET(x)                        (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_CLEAR                         (~LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST__LP_MEMB_SYNC_RST_RESET                         0x0


/* Register LP_PROC_CLK_RST_LP_PROC_RST_STS*/
#define LP_PROC_CLK_RST_LP_PROC_RST_STS_OFFSET                                      0x10
#define LP_PROC_CLK_RST_LP_PROC_RST_STS_SIZE                                        32
#define LP_PROC_CLK_RST_LP_PROC_RST_STS_RESET                                       0x0

/* Fields for register LP_PROC_CLK_RST_LP_PROC_RST_STS */

/* Field LP_UART_S_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_POS                     0
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_S_SYNC_RST_RESET                   0x0

/* Field LP_UART_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_POS                     1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_UART_P_SYNC_RST_RESET                   0x0

/* Field LP_WDOG_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_POS                     2
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_P_SYNC_RST_RESET                   0x0

/* Field LP_WDOG_RES_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_POS                   3
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_WIDTH                 1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_MASK                  (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_SET(x)                (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_CLEAR                 (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_WDOG_RES_SYNC_RST_RESET                 0x0

/* Field LP_TIMER1_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_POS                     4
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER1_SYNC_RST_RESET                   0x0

/* Field LP_TIMER2_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_POS                     5
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_TIMER2_SYNC_RST_RESET                   0x0

/* Field LP_GPIO_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_POS                     6
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_P_SYNC_RST_RESET                   0x0

/* Field LP_GPIO_D_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_POS                     7
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_GPIO_D_SYNC_RST_RESET                   0x0

/* Field LP_CFG_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_POS                        8
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_WIDTH                      1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_MASK                       (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_SET(x)                     (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_CLEAR                      (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CFG_SYNC_RST_RESET                      0x0

/* Field LP_M4_POR_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_POS                     9
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_POR_SYNC_RST_RESET                   0x0

/* Field LP_M4_SYS_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_POS                     10
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_SYS_SYNC_RST_RESET                   0x0

/* Field LP_M4_CTI_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_POS                     11
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CTI_SYNC_RST_RESET                   0x0

/* Field LP_M4_DAP_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_POS                     12
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_DAP_SYNC_RST_RESET                   0x0

/* Field LP_M4_CACHE_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_POS                   13
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_WIDTH                 1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_MASK                  (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_SET(x)                (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_CLEAR                 (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_M4_CACHE_SYNC_RST_RESET                 0x0

/* Field LP_LX7_B_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_POS                      14
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_WIDTH                    1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_MASK                     (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_CLEAR                    (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_B_SYNC_RST_RESET                    0x0

/* Field LP_LX7_D_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_POS                      15
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_WIDTH                    1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_MASK                     (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_CLEAR                    (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_LX7_D_SYNC_RST_RESET                    0x0

/* Field LP_NNMSS_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_POS                      16
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_WIDTH                    1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_MASK                     (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_CLEAR                    (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNMSS_SYNC_RST_RESET                    0x0

/* Field LP_NNENG_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_POS                      17
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_WIDTH                    1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_MASK                     (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_CLEAR                    (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_NNENG_SYNC_RST_RESET                    0x0

/* Field LP_CONF_P_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_POS                     18
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_WIDTH                   1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_MASK                    (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_CLEAR                   (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_CONF_P_SYNC_RST_RESET                   0x0

/* Field LP_MEMA_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_POS                       19
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_WIDTH                     1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_MASK                      (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_CLEAR                     (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMA_SYNC_RST_RESET                     0x0

/* Field LP_MEMB_SYNC_RST definitions */
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_POS                       20
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_WIDTH                     1
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_MASK                      (0x1 << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_POS)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_CLEAR                     (~LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_MASK)
#define LP_PROC_CLK_RST_LP_PROC_RST_STS__LP_MEMB_SYNC_RST_RESET                     0x0


/* Register LP_PROC_CLK_RST_STICKY_RST*/
#define LP_PROC_CLK_RST_STICKY_RST_OFFSET                                           0x14
#define LP_PROC_CLK_RST_STICKY_RST_SIZE                                             32
#define LP_PROC_CLK_RST_STICKY_RST_RESET                                            0x7c

/* Fields for register LP_PROC_CLK_RST_STICKY_RST */

/* Field WDOG_P_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_POS                                 0
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_P_RSTN_RESET                               0x0

/* Field WDOG_R_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_POS                                 1
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__WDOG_R_RSTN_RESET                               0x0

/* Field M4_POR_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_POS                                 2
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__M4_POR_RSTN_RESET                               0x1

/* Field M4_SYS_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_POS                                 3
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__M4_SYS_RSTN_RESET                               0x1

/* Field M4_CTI_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_POS                                 4
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CTI_RSTN_RESET                               0x1

/* Field M4_DAP_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_POS                                 5
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_WIDTH                               1
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_MASK                                (0x1 << LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_SET(x)                              (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_CLEAR                               (~LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__M4_DAP_RSTN_RESET                               0x1

/* Field M4_CACHE_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_POS                               6
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_WIDTH                             1
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_MASK                              (0x1 << LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_SET(x)                            (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_CLEAR                             (~LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__M4_CACHE_RSTN_RESET                             0x1

/* Field LX7_B_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_POS                                  7
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_WIDTH                                1
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_MASK                                 (0x1 << LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_SET(x)                               (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_CLEAR                                (~LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_B_RSTN_RESET                                0x0

/* Field LX7_D_RSTN definitions */
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_POS                                  8
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_WIDTH                                1
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_MASK                                 (0x1 << LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_SET(x)                               (((x) & 0x1 ) << LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_POS)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_CLEAR                                (~LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_MASK)
#define LP_PROC_CLK_RST_STICKY_RST__LX7_D_RSTN_RESET                                0x0


/* Register LP_PROC_CLK_RST_LPP_RWTC_CTRL0*/
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0_OFFSET                                       0x18
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0_SIZE                                         32
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0_RESET                                        0xae90b604

/* Fields for register LP_PROC_CLK_RST_LPP_RWTC_CTRL0 */

/* Field RF1P_HDE definitions */
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_POS                                0
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_WIDTH                              12
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_MASK                               (0xfff << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_SET(x)                             (((x) & 0xfff ) << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_CLEAR                              (~LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_MASK)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_RESET                              0x604

/* Field ROM definitions */
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_POS                                     12
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_WIDTH                                   6
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_MASK                                    (0x3f << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_SET(x)                                  (((x) & 0x3f ) << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_CLEAR                                   (~LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_MASK)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_RESET                                   0xB

/* Field SRDP_HDE definitions */
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_POS                                18
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_WIDTH                              14
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_MASK                               (0x3fff << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_SET(x)                             (((x) & 0x3fff ) << LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_CLEAR                              (~LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_MASK)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_RESET                              0x2BA4


/* Register LP_PROC_CLK_RST_LPP_RWTC_CTRL1*/
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1_OFFSET                                       0x1C
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1_SIZE                                         32
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1_RESET                                        0x2bc743

/* Fields for register LP_PROC_CLK_RST_LPP_RWTC_CTRL1 */

/* Field SR1P_UHDE definitions */
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_POS                               0
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_WIDTH                             14
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_MASK                              (0x3fff << LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_SET(x)                            (((x) & 0x3fff ) << LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_CLEAR                             (~LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_MASK)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_RESET                             0x743

/* Field RF2P_HD2C definitions */
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_POS                               14
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_WIDTH                             11
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_MASK                              (0x7ff << LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_SET(x)                            (((x) & 0x7ff ) << LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_POS)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_CLEAR                             (~LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_MASK)
#define LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_RESET                             0xAF


/* Register LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL*/
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL_OFFSET                             0x20
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL_SIZE                               32
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL_RESET                              0x6

/* Fields for register LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL */

/* Field PGEN definitions */
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_POS                          0
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_WIDTH                        1
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_MASK                         (0x1 << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_SET(x)                       (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_CLEAR                        (~LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_MASK)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__PGEN_RESET                        0x0

/* Field RET1N definitions */
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_POS                         1
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_WIDTH                       1
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_MASK                        (0x1 << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_CLEAR                       (~LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_MASK)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET1N_RESET                       0x1

/* Field RET2N definitions */
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_POS                         2
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_WIDTH                       1
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_MASK                        (0x1 << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_SET(x)                      (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_CLEAR                       (~LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_MASK)
#define LP_PROC_CLK_RST_LPP_ICODE_SRAM_CTRL_CTRL__RET2N_RESET                       0x1


/* Register LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL*/
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL_OFFSET                          0x24
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL_SIZE                            32
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL_RESET                           0x6

/* Fields for register LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL */

/* Field PGEN definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_POS                       0
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_WIDTH                     1
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_MASK                      (0x1 << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_CLEAR                     (~LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__PGEN_RESET                     0x0

/* Field RET1N definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_POS                      1
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_WIDTH                    1
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_MASK                     (0x1 << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_CLEAR                    (~LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET1N_RESET                    0x1

/* Field RET2N definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_POS                      2
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_WIDTH                    1
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_MASK                     (0x1 << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_CLEAR                    (~LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TAGA_SRAM_CTRL_CTRL__RET2N_RESET                    0x1


/* Register LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL*/
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL_OFFSET                           0x28
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL_SIZE                             32
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL_RESET                            0x6

/* Fields for register LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL */

/* Field PGEN definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_POS                        0
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_WIDTH                      1
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_MASK                       (0x1 << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_SET(x)                     (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_CLEAR                      (~LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__PGEN_RESET                      0x0

/* Field RET1N definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_POS                       1
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_WIDTH                     1
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_MASK                      (0x1 << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_CLEAR                     (~LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET1N_RESET                     0x1

/* Field RET2N definitions */
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_POS                       2
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_WIDTH                     1
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_MASK                      (0x1 << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_CLEAR                     (~LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_MASK)
#define LP_PROC_CLK_RST_LPP_MSS_TCM_SRAM_CTRL_CTRL__RET2N_RESET                     0x1


/* Register LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL*/
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL_OFFSET                        0x2C
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL_SIZE                          32
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL_RESET                         0x6

/* Fields for register LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL */

/* Field PGEN definitions */
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_POS                     0
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_WIDTH                   1
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_MASK                    (0x1 << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_SET(x)                  (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_CLEAR                   (~LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__PGEN_RESET                   0x0

/* Field RET1N definitions */
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_POS                    1
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_WIDTH                  1
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_MASK                   (0x1 << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_SET(x)                 (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_CLEAR                  (~LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET1N_RESET                  0x1

/* Field RET2N definitions */
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_POS                    2
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_WIDTH                  1
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_MASK                   (0x1 << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_SET(x)                 (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_CLEAR                  (~LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_ICACHE_SRAM_CTRL_CTRL__RET2N_RESET                  0x1


/* Register LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL*/
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL_OFFSET                          0x30
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL_SIZE                            32
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL_RESET                           0x6

/* Fields for register LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL */

/* Field PGEN definitions */
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_POS                       0
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_WIDTH                     1
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_MASK                      (0x1 << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_SET(x)                    (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_CLEAR                     (~LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__PGEN_RESET                     0x0

/* Field RET1N definitions */
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_POS                      1
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_WIDTH                    1
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_MASK                     (0x1 << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_CLEAR                    (~LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET1N_RESET                    0x1

/* Field RET2N definitions */
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_POS                      2
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_WIDTH                    1
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_MASK                     (0x1 << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_SET(x)                   (((x) & 0x1 ) << LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_POS)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_CLEAR                    (~LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_MASK)
#define LP_PROC_CLK_RST_LPP_LX7_DRAM_SRAM_CTRL_CTRL__RET2N_RESET                    0x1


/* Register LP_PROC_CLK_RST_UART_PORT_SEL*/
#define LP_PROC_CLK_RST_UART_PORT_SEL_OFFSET                                        0x34
#define LP_PROC_CLK_RST_UART_PORT_SEL_SIZE                                          32
#define LP_PROC_CLK_RST_UART_PORT_SEL_RESET                                         0x0

/* Fields for register LP_PROC_CLK_RST_UART_PORT_SEL */

/* Field UART_RX_SEL definitions */
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_POS                              0
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_WIDTH                            1
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_MASK                             (0x1 << LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_POS)
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_SET(x)                           (((x) & 0x1 ) << LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_POS)
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_CLEAR                            (~LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_MASK)
#define LP_PROC_CLK_RST_UART_PORT_SEL__UART_RX_SEL_RESET                            0x0


#ifdef __cplusplus
}
#endif

#endif // _LP_CLKRST_REGISTERS_H_
