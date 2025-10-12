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

#ifndef _SPIM_REGISTERS_H_
#define _SPIM_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define SPIM_S_BASE_ADDRESS                                                         MEMMAP_SPIM_BASE_ADDRESS
#define SPIM_S_END_ADDRESS                                                          MEMMAP_SPIM_END_ADDRESS

#define SPIM_NS_BASE_ADDRESS                                                        MEMMAP_SPIM_NS_BASE_ADDRESS
#define SPIM_NS_END_ADDRESS                                                         MEMMAP_SPIM_NS_END_ADDRESS

#define SPIM_BASE_ADDRESS                                                           SPIM_S_BASE_ADDRESS
#define SPIM_END_ADDRESS                                                            SPIM_S_END_ADDRESS

/* Register CTRLR0 */
#define SPIM_CTRLR0_OFFSET                                                          0x0
#define SPIM_CTRLR0_SIZE                                                            32
#define SPIM_CTRLR0_RESET                                                           0x1070000

/* Fields for register CTRLR0 */

/* Field RSVD_CTRLR0 definitions */
#define SPIM_CTRLR0__RSVD_CTRLR0_POS                                                26
#define SPIM_CTRLR0__RSVD_CTRLR0_WIDTH                                              6
#define SPIM_CTRLR0__RSVD_CTRLR0_MASK                                               (0x3f << SPIM_CTRLR0__RSVD_CTRLR0_POS)
#define SPIM_CTRLR0__RSVD_CTRLR0_SET(x)                                             (((x) & 0x3f ) << SPIM_CTRLR0__RSVD_CTRLR0_POS)
#define SPIM_CTRLR0__RSVD_CTRLR0_CLEAR                                              (~SPIM_CTRLR0__RSVD_CTRLR0_MASK)
#define SPIM_CTRLR0__RSVD_CTRLR0_RESET                                              0x0

/* Field Rsvd definitions */
#define SPIM_CTRLR0__Rsvd_POS                                                       25
#define SPIM_CTRLR0__Rsvd_WIDTH                                                     1
#define SPIM_CTRLR0__Rsvd_MASK                                                      (0x1 << SPIM_CTRLR0__Rsvd_POS)
#define SPIM_CTRLR0__Rsvd_SET(x)                                                    (((x) & 0x1 ) << SPIM_CTRLR0__Rsvd_POS)
#define SPIM_CTRLR0__Rsvd_CLEAR                                                     (~SPIM_CTRLR0__Rsvd_MASK)
#define SPIM_CTRLR0__Rsvd_RESET                                                     0x0

/* Field SSTE definitions */
#define SPIM_CTRLR0__SSTE_POS                                                       24
#define SPIM_CTRLR0__SSTE_WIDTH                                                     1
#define SPIM_CTRLR0__SSTE_MASK                                                      (0x1 << SPIM_CTRLR0__SSTE_POS)
#define SPIM_CTRLR0__SSTE_SET(x)                                                    (((x) & 0x1 ) << SPIM_CTRLR0__SSTE_POS)
#define SPIM_CTRLR0__SSTE_CLEAR                                                     (~SPIM_CTRLR0__SSTE_MASK)
#define SPIM_CTRLR0__SSTE_RESET                                                     0x1

/* Field RSVD_CTRLR0_23 definitions */
#define SPIM_CTRLR0__RSVD_CTRLR0_23_POS                                             23
#define SPIM_CTRLR0__RSVD_CTRLR0_23_WIDTH                                           1
#define SPIM_CTRLR0__RSVD_CTRLR0_23_MASK                                            (0x1 << SPIM_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPIM_CTRLR0__RSVD_CTRLR0_23_SET(x)                                          (((x) & 0x1 ) << SPIM_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPIM_CTRLR0__RSVD_CTRLR0_23_CLEAR                                           (~SPIM_CTRLR0__RSVD_CTRLR0_23_MASK)
#define SPIM_CTRLR0__RSVD_CTRLR0_23_RESET                                           0x0

/* Field SPI_FRF definitions */
#define SPIM_CTRLR0__SPI_FRF_POS                                                    21
#define SPIM_CTRLR0__SPI_FRF_WIDTH                                                  2
#define SPIM_CTRLR0__SPI_FRF_MASK                                                   (0x3 << SPIM_CTRLR0__SPI_FRF_POS)
#define SPIM_CTRLR0__SPI_FRF_SET(x)                                                 (((x) & 0x3 ) << SPIM_CTRLR0__SPI_FRF_POS)
#define SPIM_CTRLR0__SPI_FRF_CLEAR                                                  (~SPIM_CTRLR0__SPI_FRF_MASK)
#define SPIM_CTRLR0__SPI_FRF_RESET                                                  0x0

/* Field DFS_32 definitions */
#define SPIM_CTRLR0__DFS_32_POS                                                     16
#define SPIM_CTRLR0__DFS_32_WIDTH                                                   5
#define SPIM_CTRLR0__DFS_32_MASK                                                    (0x1f << SPIM_CTRLR0__DFS_32_POS)
#define SPIM_CTRLR0__DFS_32_SET(x)                                                  (((x) & 0x1f ) << SPIM_CTRLR0__DFS_32_POS)
#define SPIM_CTRLR0__DFS_32_CLEAR                                                   (~SPIM_CTRLR0__DFS_32_MASK)
#define SPIM_CTRLR0__DFS_32_RESET                                                   0x7

/* Field CFS definitions */
#define SPIM_CTRLR0__CFS_POS                                                        12
#define SPIM_CTRLR0__CFS_WIDTH                                                      4
#define SPIM_CTRLR0__CFS_MASK                                                       (0xf << SPIM_CTRLR0__CFS_POS)
#define SPIM_CTRLR0__CFS_SET(x)                                                     (((x) & 0xf ) << SPIM_CTRLR0__CFS_POS)
#define SPIM_CTRLR0__CFS_CLEAR                                                      (~SPIM_CTRLR0__CFS_MASK)
#define SPIM_CTRLR0__CFS_RESET                                                      0x0

/* Field SRL definitions */
#define SPIM_CTRLR0__SRL_POS                                                        11
#define SPIM_CTRLR0__SRL_WIDTH                                                      1
#define SPIM_CTRLR0__SRL_MASK                                                       (0x1 << SPIM_CTRLR0__SRL_POS)
#define SPIM_CTRLR0__SRL_SET(x)                                                     (((x) & 0x1 ) << SPIM_CTRLR0__SRL_POS)
#define SPIM_CTRLR0__SRL_CLEAR                                                      (~SPIM_CTRLR0__SRL_MASK)
#define SPIM_CTRLR0__SRL_RESET                                                      0x0

/* Field SLV_OE definitions */
#define SPIM_CTRLR0__SLV_OE_POS                                                     10
#define SPIM_CTRLR0__SLV_OE_WIDTH                                                   1
#define SPIM_CTRLR0__SLV_OE_MASK                                                    (0x1 << SPIM_CTRLR0__SLV_OE_POS)
#define SPIM_CTRLR0__SLV_OE_SET(x)                                                  (((x) & 0x1 ) << SPIM_CTRLR0__SLV_OE_POS)
#define SPIM_CTRLR0__SLV_OE_CLEAR                                                   (~SPIM_CTRLR0__SLV_OE_MASK)
#define SPIM_CTRLR0__SLV_OE_RESET                                                   0x0

/* Field TMOD definitions */
#define SPIM_CTRLR0__TMOD_POS                                                       8
#define SPIM_CTRLR0__TMOD_WIDTH                                                     2
#define SPIM_CTRLR0__TMOD_MASK                                                      (0x3 << SPIM_CTRLR0__TMOD_POS)
#define SPIM_CTRLR0__TMOD_SET(x)                                                    (((x) & 0x3 ) << SPIM_CTRLR0__TMOD_POS)
#define SPIM_CTRLR0__TMOD_CLEAR                                                     (~SPIM_CTRLR0__TMOD_MASK)
#define SPIM_CTRLR0__TMOD_RESET                                                     0x0

/* Field SCPOL definitions */
#define SPIM_CTRLR0__SCPOL_POS                                                      7
#define SPIM_CTRLR0__SCPOL_WIDTH                                                    1
#define SPIM_CTRLR0__SCPOL_MASK                                                     (0x1 << SPIM_CTRLR0__SCPOL_POS)
#define SPIM_CTRLR0__SCPOL_SET(x)                                                   (((x) & 0x1 ) << SPIM_CTRLR0__SCPOL_POS)
#define SPIM_CTRLR0__SCPOL_CLEAR                                                    (~SPIM_CTRLR0__SCPOL_MASK)
#define SPIM_CTRLR0__SCPOL_RESET                                                    0x0

/* Field SCPH definitions */
#define SPIM_CTRLR0__SCPH_POS                                                       6
#define SPIM_CTRLR0__SCPH_WIDTH                                                     1
#define SPIM_CTRLR0__SCPH_MASK                                                      (0x1 << SPIM_CTRLR0__SCPH_POS)
#define SPIM_CTRLR0__SCPH_SET(x)                                                    (((x) & 0x1 ) << SPIM_CTRLR0__SCPH_POS)
#define SPIM_CTRLR0__SCPH_CLEAR                                                     (~SPIM_CTRLR0__SCPH_MASK)
#define SPIM_CTRLR0__SCPH_RESET                                                     0x0

/* Field FRF definitions */
#define SPIM_CTRLR0__FRF_POS                                                        4
#define SPIM_CTRLR0__FRF_WIDTH                                                      2
#define SPIM_CTRLR0__FRF_MASK                                                       (0x3 << SPIM_CTRLR0__FRF_POS)
#define SPIM_CTRLR0__FRF_SET(x)                                                     (((x) & 0x3 ) << SPIM_CTRLR0__FRF_POS)
#define SPIM_CTRLR0__FRF_CLEAR                                                      (~SPIM_CTRLR0__FRF_MASK)
#define SPIM_CTRLR0__FRF_RESET                                                      0x0

/* Field DFS definitions */
#define SPIM_CTRLR0__DFS_POS                                                        0
#define SPIM_CTRLR0__DFS_WIDTH                                                      4
#define SPIM_CTRLR0__DFS_MASK                                                       (0xf << SPIM_CTRLR0__DFS_POS)
#define SPIM_CTRLR0__DFS_SET(x)                                                     (((x) & 0xf ) << SPIM_CTRLR0__DFS_POS)
#define SPIM_CTRLR0__DFS_CLEAR                                                      (~SPIM_CTRLR0__DFS_MASK)
#define SPIM_CTRLR0__DFS_RESET                                                      0x0

/* Register CTRLR1 */
#define SPIM_CTRLR1_OFFSET                                                          0x4
#define SPIM_CTRLR1_SIZE                                                            32
#define SPIM_CTRLR1_RESET                                                           0x0

/* Fields for register CTRLR1 */

/* Field RSVD_CTRLR1 definitions */
#define SPIM_CTRLR1__RSVD_CTRLR1_POS                                                16
#define SPIM_CTRLR1__RSVD_CTRLR1_WIDTH                                              16
#define SPIM_CTRLR1__RSVD_CTRLR1_MASK                                               (0xffff << SPIM_CTRLR1__RSVD_CTRLR1_POS)
#define SPIM_CTRLR1__RSVD_CTRLR1_SET(x)                                             (((x) & 0xffff ) << SPIM_CTRLR1__RSVD_CTRLR1_POS)
#define SPIM_CTRLR1__RSVD_CTRLR1_CLEAR                                              (~SPIM_CTRLR1__RSVD_CTRLR1_MASK)
#define SPIM_CTRLR1__RSVD_CTRLR1_RESET                                              0x0

/* Field NDF definitions */
#define SPIM_CTRLR1__NDF_POS                                                        0
#define SPIM_CTRLR1__NDF_WIDTH                                                      16
#define SPIM_CTRLR1__NDF_MASK                                                       (0xffff << SPIM_CTRLR1__NDF_POS)
#define SPIM_CTRLR1__NDF_SET(x)                                                     (((x) & 0xffff ) << SPIM_CTRLR1__NDF_POS)
#define SPIM_CTRLR1__NDF_CLEAR                                                      (~SPIM_CTRLR1__NDF_MASK)
#define SPIM_CTRLR1__NDF_RESET                                                      0x0

/* Register SSIENR */
#define SPIM_SSIENR_OFFSET                                                          0x8
#define SPIM_SSIENR_SIZE                                                            32
#define SPIM_SSIENR_RESET                                                           0x0

/* Fields for register SSIENR */

/* Field RSVD_SSIENR definitions */
#define SPIM_SSIENR__RSVD_SSIENR_POS                                                1
#define SPIM_SSIENR__RSVD_SSIENR_WIDTH                                              31
#define SPIM_SSIENR__RSVD_SSIENR_MASK                                               (0x7fffffff << SPIM_SSIENR__RSVD_SSIENR_POS)
#define SPIM_SSIENR__RSVD_SSIENR_SET(x)                                             (((x) & 0x7fffffff ) << SPIM_SSIENR__RSVD_SSIENR_POS)
#define SPIM_SSIENR__RSVD_SSIENR_CLEAR                                              (~SPIM_SSIENR__RSVD_SSIENR_MASK)
#define SPIM_SSIENR__RSVD_SSIENR_RESET                                              0x0

/* Field SSI_EN definitions */
#define SPIM_SSIENR__SSI_EN_POS                                                     0
#define SPIM_SSIENR__SSI_EN_WIDTH                                                   1
#define SPIM_SSIENR__SSI_EN_MASK                                                    (0x1 << SPIM_SSIENR__SSI_EN_POS)
#define SPIM_SSIENR__SSI_EN_SET(x)                                                  (((x) & 0x1 ) << SPIM_SSIENR__SSI_EN_POS)
#define SPIM_SSIENR__SSI_EN_CLEAR                                                   (~SPIM_SSIENR__SSI_EN_MASK)
#define SPIM_SSIENR__SSI_EN_RESET                                                   0x0

/* Register MWCR */
#define SPIM_MWCR_OFFSET                                                            0xc
#define SPIM_MWCR_SIZE                                                              32
#define SPIM_MWCR_RESET                                                             0x0

/* Fields for register MWCR */

/* Field RSVD_MWCR definitions */
#define SPIM_MWCR__RSVD_MWCR_POS                                                    3
#define SPIM_MWCR__RSVD_MWCR_WIDTH                                                  29
#define SPIM_MWCR__RSVD_MWCR_MASK                                                   (0x1fffffff << SPIM_MWCR__RSVD_MWCR_POS)
#define SPIM_MWCR__RSVD_MWCR_SET(x)                                                 (((x) & 0x1fffffff ) << SPIM_MWCR__RSVD_MWCR_POS)
#define SPIM_MWCR__RSVD_MWCR_CLEAR                                                  (~SPIM_MWCR__RSVD_MWCR_MASK)
#define SPIM_MWCR__RSVD_MWCR_RESET                                                  0x0

/* Field MHS definitions */
#define SPIM_MWCR__MHS_POS                                                          2
#define SPIM_MWCR__MHS_WIDTH                                                        1
#define SPIM_MWCR__MHS_MASK                                                         (0x1 << SPIM_MWCR__MHS_POS)
#define SPIM_MWCR__MHS_SET(x)                                                       (((x) & 0x1 ) << SPIM_MWCR__MHS_POS)
#define SPIM_MWCR__MHS_CLEAR                                                        (~SPIM_MWCR__MHS_MASK)
#define SPIM_MWCR__MHS_RESET                                                        0x0

/* Field MDD definitions */
#define SPIM_MWCR__MDD_POS                                                          1
#define SPIM_MWCR__MDD_WIDTH                                                        1
#define SPIM_MWCR__MDD_MASK                                                         (0x1 << SPIM_MWCR__MDD_POS)
#define SPIM_MWCR__MDD_SET(x)                                                       (((x) & 0x1 ) << SPIM_MWCR__MDD_POS)
#define SPIM_MWCR__MDD_CLEAR                                                        (~SPIM_MWCR__MDD_MASK)
#define SPIM_MWCR__MDD_RESET                                                        0x0

/* Field MWMOD definitions */
#define SPIM_MWCR__MWMOD_POS                                                        0
#define SPIM_MWCR__MWMOD_WIDTH                                                      1
#define SPIM_MWCR__MWMOD_MASK                                                       (0x1 << SPIM_MWCR__MWMOD_POS)
#define SPIM_MWCR__MWMOD_SET(x)                                                     (((x) & 0x1 ) << SPIM_MWCR__MWMOD_POS)
#define SPIM_MWCR__MWMOD_CLEAR                                                      (~SPIM_MWCR__MWMOD_MASK)
#define SPIM_MWCR__MWMOD_RESET                                                      0x0

/* Register SER */
#define SPIM_SER_OFFSET                                                             0x10
#define SPIM_SER_SIZE                                                               32
#define SPIM_SER_RESET                                                              0x0

/* Fields for register SER */

/* Field RSVD_SER definitions */
#define SPIM_SER__RSVD_SER_POS                                                      1
#define SPIM_SER__RSVD_SER_WIDTH                                                    31
#define SPIM_SER__RSVD_SER_MASK                                                     (0x7fffffff << SPIM_SER__RSVD_SER_POS)
#define SPIM_SER__RSVD_SER_SET(x)                                                   (((x) & 0x7fffffff ) << SPIM_SER__RSVD_SER_POS)
#define SPIM_SER__RSVD_SER_CLEAR                                                    (~SPIM_SER__RSVD_SER_MASK)
#define SPIM_SER__RSVD_SER_RESET                                                    0x0

/* Field SER definitions */
#define SPIM_SER__SER_POS                                                           0
#define SPIM_SER__SER_WIDTH                                                         1
#define SPIM_SER__SER_MASK                                                          (0x1 << SPIM_SER__SER_POS)
#define SPIM_SER__SER_SET(x)                                                        (((x) & 0x1 ) << SPIM_SER__SER_POS)
#define SPIM_SER__SER_CLEAR                                                         (~SPIM_SER__SER_MASK)
#define SPIM_SER__SER_RESET                                                         0x0

/* Register BAUDR */
#define SPIM_BAUDR_OFFSET                                                           0x14
#define SPIM_BAUDR_SIZE                                                             32
#define SPIM_BAUDR_RESET                                                            0x0

/* Fields for register BAUDR */

/* Field RSVD_BAUDR definitions */
#define SPIM_BAUDR__RSVD_BAUDR_POS                                                  16
#define SPIM_BAUDR__RSVD_BAUDR_WIDTH                                                16
#define SPIM_BAUDR__RSVD_BAUDR_MASK                                                 (0xffff << SPIM_BAUDR__RSVD_BAUDR_POS)
#define SPIM_BAUDR__RSVD_BAUDR_SET(x)                                               (((x) & 0xffff ) << SPIM_BAUDR__RSVD_BAUDR_POS)
#define SPIM_BAUDR__RSVD_BAUDR_CLEAR                                                (~SPIM_BAUDR__RSVD_BAUDR_MASK)
#define SPIM_BAUDR__RSVD_BAUDR_RESET                                                0x0

/* Field SCKDV definitions */
#define SPIM_BAUDR__SCKDV_POS                                                       0
#define SPIM_BAUDR__SCKDV_WIDTH                                                     16
#define SPIM_BAUDR__SCKDV_MASK                                                      (0xffff << SPIM_BAUDR__SCKDV_POS)
#define SPIM_BAUDR__SCKDV_SET(x)                                                    (((x) & 0xffff ) << SPIM_BAUDR__SCKDV_POS)
#define SPIM_BAUDR__SCKDV_CLEAR                                                     (~SPIM_BAUDR__SCKDV_MASK)
#define SPIM_BAUDR__SCKDV_RESET                                                     0x0

/* Register TXFTLR */
#define SPIM_TXFTLR_OFFSET                                                          0x18
#define SPIM_TXFTLR_SIZE                                                            32
#define SPIM_TXFTLR_RESET                                                           0x0

/* Fields for register TXFTLR */

/* Field RSVD_TXFTLR definitions */
#define SPIM_TXFTLR__RSVD_TXFTLR_POS                                                3
#define SPIM_TXFTLR__RSVD_TXFTLR_WIDTH                                              29
#define SPIM_TXFTLR__RSVD_TXFTLR_MASK                                               (0x1fffffff << SPIM_TXFTLR__RSVD_TXFTLR_POS)
#define SPIM_TXFTLR__RSVD_TXFTLR_SET(x)                                             (((x) & 0x1fffffff ) << SPIM_TXFTLR__RSVD_TXFTLR_POS)
#define SPIM_TXFTLR__RSVD_TXFTLR_CLEAR                                              (~SPIM_TXFTLR__RSVD_TXFTLR_MASK)
#define SPIM_TXFTLR__RSVD_TXFTLR_RESET                                              0x0

/* Field TFT definitions */
#define SPIM_TXFTLR__TFT_POS                                                        0
#define SPIM_TXFTLR__TFT_WIDTH                                                      3
#define SPIM_TXFTLR__TFT_MASK                                                       (0x7 << SPIM_TXFTLR__TFT_POS)
#define SPIM_TXFTLR__TFT_SET(x)                                                     (((x) & 0x7 ) << SPIM_TXFTLR__TFT_POS)
#define SPIM_TXFTLR__TFT_CLEAR                                                      (~SPIM_TXFTLR__TFT_MASK)
#define SPIM_TXFTLR__TFT_RESET                                                      0x0

/* Register RXFTLR */
#define SPIM_RXFTLR_OFFSET                                                          0x1c
#define SPIM_RXFTLR_SIZE                                                            32
#define SPIM_RXFTLR_RESET                                                           0x0

/* Fields for register RXFTLR */

/* Field RSVD_RXFTLR definitions */
#define SPIM_RXFTLR__RSVD_RXFTLR_POS                                                3
#define SPIM_RXFTLR__RSVD_RXFTLR_WIDTH                                              29
#define SPIM_RXFTLR__RSVD_RXFTLR_MASK                                               (0x1fffffff << SPIM_RXFTLR__RSVD_RXFTLR_POS)
#define SPIM_RXFTLR__RSVD_RXFTLR_SET(x)                                             (((x) & 0x1fffffff ) << SPIM_RXFTLR__RSVD_RXFTLR_POS)
#define SPIM_RXFTLR__RSVD_RXFTLR_CLEAR                                              (~SPIM_RXFTLR__RSVD_RXFTLR_MASK)
#define SPIM_RXFTLR__RSVD_RXFTLR_RESET                                              0x0

/* Field RFT definitions */
#define SPIM_RXFTLR__RFT_POS                                                        0
#define SPIM_RXFTLR__RFT_WIDTH                                                      3
#define SPIM_RXFTLR__RFT_MASK                                                       (0x7 << SPIM_RXFTLR__RFT_POS)
#define SPIM_RXFTLR__RFT_SET(x)                                                     (((x) & 0x7 ) << SPIM_RXFTLR__RFT_POS)
#define SPIM_RXFTLR__RFT_CLEAR                                                      (~SPIM_RXFTLR__RFT_MASK)
#define SPIM_RXFTLR__RFT_RESET                                                      0x0

/* Register TXFLR */
#define SPIM_TXFLR_OFFSET                                                           0x20
#define SPIM_TXFLR_SIZE                                                             32
#define SPIM_TXFLR_RESET                                                            0x0

/* Fields for register TXFLR */

/* Field RSVD_TXFLR definitions */
#define SPIM_TXFLR__RSVD_TXFLR_POS                                                  4
#define SPIM_TXFLR__RSVD_TXFLR_WIDTH                                                28
#define SPIM_TXFLR__RSVD_TXFLR_MASK                                                 (0xfffffff << SPIM_TXFLR__RSVD_TXFLR_POS)
#define SPIM_TXFLR__RSVD_TXFLR_SET(x)                                               (((x) & 0xfffffff ) << SPIM_TXFLR__RSVD_TXFLR_POS)
#define SPIM_TXFLR__RSVD_TXFLR_CLEAR                                                (~SPIM_TXFLR__RSVD_TXFLR_MASK)
#define SPIM_TXFLR__RSVD_TXFLR_RESET                                                0x0

/* Field TXTFL definitions */
#define SPIM_TXFLR__TXTFL_POS                                                       0
#define SPIM_TXFLR__TXTFL_WIDTH                                                     4
#define SPIM_TXFLR__TXTFL_MASK                                                      (0xf << SPIM_TXFLR__TXTFL_POS)
#define SPIM_TXFLR__TXTFL_SET(x)                                                    (((x) & 0xf ) << SPIM_TXFLR__TXTFL_POS)
#define SPIM_TXFLR__TXTFL_CLEAR                                                     (~SPIM_TXFLR__TXTFL_MASK)
#define SPIM_TXFLR__TXTFL_RESET                                                     0x0

/* Register RXFLR */
#define SPIM_RXFLR_OFFSET                                                           0x24
#define SPIM_RXFLR_SIZE                                                             32
#define SPIM_RXFLR_RESET                                                            0x0

/* Fields for register RXFLR */

/* Field RSVD_RXFLR definitions */
#define SPIM_RXFLR__RSVD_RXFLR_POS                                                  4
#define SPIM_RXFLR__RSVD_RXFLR_WIDTH                                                28
#define SPIM_RXFLR__RSVD_RXFLR_MASK                                                 (0xfffffff << SPIM_RXFLR__RSVD_RXFLR_POS)
#define SPIM_RXFLR__RSVD_RXFLR_SET(x)                                               (((x) & 0xfffffff ) << SPIM_RXFLR__RSVD_RXFLR_POS)
#define SPIM_RXFLR__RSVD_RXFLR_CLEAR                                                (~SPIM_RXFLR__RSVD_RXFLR_MASK)
#define SPIM_RXFLR__RSVD_RXFLR_RESET                                                0x0

/* Field RXTFL definitions */
#define SPIM_RXFLR__RXTFL_POS                                                       0
#define SPIM_RXFLR__RXTFL_WIDTH                                                     4
#define SPIM_RXFLR__RXTFL_MASK                                                      (0xf << SPIM_RXFLR__RXTFL_POS)
#define SPIM_RXFLR__RXTFL_SET(x)                                                    (((x) & 0xf ) << SPIM_RXFLR__RXTFL_POS)
#define SPIM_RXFLR__RXTFL_CLEAR                                                     (~SPIM_RXFLR__RXTFL_MASK)
#define SPIM_RXFLR__RXTFL_RESET                                                     0x0

/* Register SR */
#define SPIM_SR_OFFSET                                                              0x28
#define SPIM_SR_SIZE                                                                32
#define SPIM_SR_RESET                                                               0x6

/* Fields for register SR */

/* Field RSVD_SR definitions */
#define SPIM_SR__RSVD_SR_POS                                                        7
#define SPIM_SR__RSVD_SR_WIDTH                                                      25
#define SPIM_SR__RSVD_SR_MASK                                                       (0x1ffffff << SPIM_SR__RSVD_SR_POS)
#define SPIM_SR__RSVD_SR_SET(x)                                                     (((x) & 0x1ffffff ) << SPIM_SR__RSVD_SR_POS)
#define SPIM_SR__RSVD_SR_CLEAR                                                      (~SPIM_SR__RSVD_SR_MASK)
#define SPIM_SR__RSVD_SR_RESET                                                      0x0

/* Field DCOL definitions */
#define SPIM_SR__DCOL_POS                                                           6
#define SPIM_SR__DCOL_WIDTH                                                         1
#define SPIM_SR__DCOL_MASK                                                          (0x1 << SPIM_SR__DCOL_POS)
#define SPIM_SR__DCOL_SET(x)                                                        (((x) & 0x1 ) << SPIM_SR__DCOL_POS)
#define SPIM_SR__DCOL_CLEAR                                                         (~SPIM_SR__DCOL_MASK)
#define SPIM_SR__DCOL_RESET                                                         0x0

/* Field RSVD_TXE definitions */
#define SPIM_SR__RSVD_TXE_POS                                                       5
#define SPIM_SR__RSVD_TXE_WIDTH                                                     1
#define SPIM_SR__RSVD_TXE_MASK                                                      (0x1 << SPIM_SR__RSVD_TXE_POS)
#define SPIM_SR__RSVD_TXE_SET(x)                                                    (((x) & 0x1 ) << SPIM_SR__RSVD_TXE_POS)
#define SPIM_SR__RSVD_TXE_CLEAR                                                     (~SPIM_SR__RSVD_TXE_MASK)
#define SPIM_SR__RSVD_TXE_RESET                                                     0x0

/* Field RFF definitions */
#define SPIM_SR__RFF_POS                                                            4
#define SPIM_SR__RFF_WIDTH                                                          1
#define SPIM_SR__RFF_MASK                                                           (0x1 << SPIM_SR__RFF_POS)
#define SPIM_SR__RFF_SET(x)                                                         (((x) & 0x1 ) << SPIM_SR__RFF_POS)
#define SPIM_SR__RFF_CLEAR                                                          (~SPIM_SR__RFF_MASK)
#define SPIM_SR__RFF_RESET                                                          0x0

/* Field RFNE definitions */
#define SPIM_SR__RFNE_POS                                                           3
#define SPIM_SR__RFNE_WIDTH                                                         1
#define SPIM_SR__RFNE_MASK                                                          (0x1 << SPIM_SR__RFNE_POS)
#define SPIM_SR__RFNE_SET(x)                                                        (((x) & 0x1 ) << SPIM_SR__RFNE_POS)
#define SPIM_SR__RFNE_CLEAR                                                         (~SPIM_SR__RFNE_MASK)
#define SPIM_SR__RFNE_RESET                                                         0x0

/* Field TFE definitions */
#define SPIM_SR__TFE_POS                                                            2
#define SPIM_SR__TFE_WIDTH                                                          1
#define SPIM_SR__TFE_MASK                                                           (0x1 << SPIM_SR__TFE_POS)
#define SPIM_SR__TFE_SET(x)                                                         (((x) & 0x1 ) << SPIM_SR__TFE_POS)
#define SPIM_SR__TFE_CLEAR                                                          (~SPIM_SR__TFE_MASK)
#define SPIM_SR__TFE_RESET                                                          0x1

/* Field TFNF definitions */
#define SPIM_SR__TFNF_POS                                                           1
#define SPIM_SR__TFNF_WIDTH                                                         1
#define SPIM_SR__TFNF_MASK                                                          (0x1 << SPIM_SR__TFNF_POS)
#define SPIM_SR__TFNF_SET(x)                                                        (((x) & 0x1 ) << SPIM_SR__TFNF_POS)
#define SPIM_SR__TFNF_CLEAR                                                         (~SPIM_SR__TFNF_MASK)
#define SPIM_SR__TFNF_RESET                                                         0x1

/* Field BUSY definitions */
#define SPIM_SR__BUSY_POS                                                           0
#define SPIM_SR__BUSY_WIDTH                                                         1
#define SPIM_SR__BUSY_MASK                                                          (0x1 << SPIM_SR__BUSY_POS)
#define SPIM_SR__BUSY_SET(x)                                                        (((x) & 0x1 ) << SPIM_SR__BUSY_POS)
#define SPIM_SR__BUSY_CLEAR                                                         (~SPIM_SR__BUSY_MASK)
#define SPIM_SR__BUSY_RESET                                                         0x0

/* Register IMR */
#define SPIM_IMR_OFFSET                                                             0x2c
#define SPIM_IMR_SIZE                                                               32
#define SPIM_IMR_RESET                                                              0x3f

/* Fields for register IMR */

/* Field RSVD_IMR definitions */
#define SPIM_IMR__RSVD_IMR_POS                                                      6
#define SPIM_IMR__RSVD_IMR_WIDTH                                                    26
#define SPIM_IMR__RSVD_IMR_MASK                                                     (0x3ffffff << SPIM_IMR__RSVD_IMR_POS)
#define SPIM_IMR__RSVD_IMR_SET(x)                                                   (((x) & 0x3ffffff ) << SPIM_IMR__RSVD_IMR_POS)
#define SPIM_IMR__RSVD_IMR_CLEAR                                                    (~SPIM_IMR__RSVD_IMR_MASK)
#define SPIM_IMR__RSVD_IMR_RESET                                                    0x0

/* Field MSTIM definitions */
#define SPIM_IMR__MSTIM_POS                                                         5
#define SPIM_IMR__MSTIM_WIDTH                                                       1
#define SPIM_IMR__MSTIM_MASK                                                        (0x1 << SPIM_IMR__MSTIM_POS)
#define SPIM_IMR__MSTIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__MSTIM_POS)
#define SPIM_IMR__MSTIM_CLEAR                                                       (~SPIM_IMR__MSTIM_MASK)
#define SPIM_IMR__MSTIM_RESET                                                       0x1

/* Field RXFIM definitions */
#define SPIM_IMR__RXFIM_POS                                                         4
#define SPIM_IMR__RXFIM_WIDTH                                                       1
#define SPIM_IMR__RXFIM_MASK                                                        (0x1 << SPIM_IMR__RXFIM_POS)
#define SPIM_IMR__RXFIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__RXFIM_POS)
#define SPIM_IMR__RXFIM_CLEAR                                                       (~SPIM_IMR__RXFIM_MASK)
#define SPIM_IMR__RXFIM_RESET                                                       0x1

/* Field RXOIM definitions */
#define SPIM_IMR__RXOIM_POS                                                         3
#define SPIM_IMR__RXOIM_WIDTH                                                       1
#define SPIM_IMR__RXOIM_MASK                                                        (0x1 << SPIM_IMR__RXOIM_POS)
#define SPIM_IMR__RXOIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__RXOIM_POS)
#define SPIM_IMR__RXOIM_CLEAR                                                       (~SPIM_IMR__RXOIM_MASK)
#define SPIM_IMR__RXOIM_RESET                                                       0x1

/* Field RXUIM definitions */
#define SPIM_IMR__RXUIM_POS                                                         2
#define SPIM_IMR__RXUIM_WIDTH                                                       1
#define SPIM_IMR__RXUIM_MASK                                                        (0x1 << SPIM_IMR__RXUIM_POS)
#define SPIM_IMR__RXUIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__RXUIM_POS)
#define SPIM_IMR__RXUIM_CLEAR                                                       (~SPIM_IMR__RXUIM_MASK)
#define SPIM_IMR__RXUIM_RESET                                                       0x1

/* Field TXOIM definitions */
#define SPIM_IMR__TXOIM_POS                                                         1
#define SPIM_IMR__TXOIM_WIDTH                                                       1
#define SPIM_IMR__TXOIM_MASK                                                        (0x1 << SPIM_IMR__TXOIM_POS)
#define SPIM_IMR__TXOIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__TXOIM_POS)
#define SPIM_IMR__TXOIM_CLEAR                                                       (~SPIM_IMR__TXOIM_MASK)
#define SPIM_IMR__TXOIM_RESET                                                       0x1

/* Field TXEIM definitions */
#define SPIM_IMR__TXEIM_POS                                                         0
#define SPIM_IMR__TXEIM_WIDTH                                                       1
#define SPIM_IMR__TXEIM_MASK                                                        (0x1 << SPIM_IMR__TXEIM_POS)
#define SPIM_IMR__TXEIM_SET(x)                                                      (((x) & 0x1 ) << SPIM_IMR__TXEIM_POS)
#define SPIM_IMR__TXEIM_CLEAR                                                       (~SPIM_IMR__TXEIM_MASK)
#define SPIM_IMR__TXEIM_RESET                                                       0x1

/* Register ISR */
#define SPIM_ISR_OFFSET                                                             0x30
#define SPIM_ISR_SIZE                                                               32
#define SPIM_ISR_RESET                                                              0x0

/* Fields for register ISR */

/* Field RSVD_ISR definitions */
#define SPIM_ISR__RSVD_ISR_POS                                                      6
#define SPIM_ISR__RSVD_ISR_WIDTH                                                    26
#define SPIM_ISR__RSVD_ISR_MASK                                                     (0x3ffffff << SPIM_ISR__RSVD_ISR_POS)
#define SPIM_ISR__RSVD_ISR_SET(x)                                                   (((x) & 0x3ffffff ) << SPIM_ISR__RSVD_ISR_POS)
#define SPIM_ISR__RSVD_ISR_CLEAR                                                    (~SPIM_ISR__RSVD_ISR_MASK)
#define SPIM_ISR__RSVD_ISR_RESET                                                    0x0

/* Field MSTIS definitions */
#define SPIM_ISR__MSTIS_POS                                                         5
#define SPIM_ISR__MSTIS_WIDTH                                                       1
#define SPIM_ISR__MSTIS_MASK                                                        (0x1 << SPIM_ISR__MSTIS_POS)
#define SPIM_ISR__MSTIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__MSTIS_POS)
#define SPIM_ISR__MSTIS_CLEAR                                                       (~SPIM_ISR__MSTIS_MASK)
#define SPIM_ISR__MSTIS_RESET                                                       0x0

/* Field RXFIS definitions */
#define SPIM_ISR__RXFIS_POS                                                         4
#define SPIM_ISR__RXFIS_WIDTH                                                       1
#define SPIM_ISR__RXFIS_MASK                                                        (0x1 << SPIM_ISR__RXFIS_POS)
#define SPIM_ISR__RXFIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__RXFIS_POS)
#define SPIM_ISR__RXFIS_CLEAR                                                       (~SPIM_ISR__RXFIS_MASK)
#define SPIM_ISR__RXFIS_RESET                                                       0x0

/* Field RXOIS definitions */
#define SPIM_ISR__RXOIS_POS                                                         3
#define SPIM_ISR__RXOIS_WIDTH                                                       1
#define SPIM_ISR__RXOIS_MASK                                                        (0x1 << SPIM_ISR__RXOIS_POS)
#define SPIM_ISR__RXOIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__RXOIS_POS)
#define SPIM_ISR__RXOIS_CLEAR                                                       (~SPIM_ISR__RXOIS_MASK)
#define SPIM_ISR__RXOIS_RESET                                                       0x0

/* Field RXUIS definitions */
#define SPIM_ISR__RXUIS_POS                                                         2
#define SPIM_ISR__RXUIS_WIDTH                                                       1
#define SPIM_ISR__RXUIS_MASK                                                        (0x1 << SPIM_ISR__RXUIS_POS)
#define SPIM_ISR__RXUIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__RXUIS_POS)
#define SPIM_ISR__RXUIS_CLEAR                                                       (~SPIM_ISR__RXUIS_MASK)
#define SPIM_ISR__RXUIS_RESET                                                       0x0

/* Field TXOIS definitions */
#define SPIM_ISR__TXOIS_POS                                                         1
#define SPIM_ISR__TXOIS_WIDTH                                                       1
#define SPIM_ISR__TXOIS_MASK                                                        (0x1 << SPIM_ISR__TXOIS_POS)
#define SPIM_ISR__TXOIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__TXOIS_POS)
#define SPIM_ISR__TXOIS_CLEAR                                                       (~SPIM_ISR__TXOIS_MASK)
#define SPIM_ISR__TXOIS_RESET                                                       0x0

/* Field TXEIS definitions */
#define SPIM_ISR__TXEIS_POS                                                         0
#define SPIM_ISR__TXEIS_WIDTH                                                       1
#define SPIM_ISR__TXEIS_MASK                                                        (0x1 << SPIM_ISR__TXEIS_POS)
#define SPIM_ISR__TXEIS_SET(x)                                                      (((x) & 0x1 ) << SPIM_ISR__TXEIS_POS)
#define SPIM_ISR__TXEIS_CLEAR                                                       (~SPIM_ISR__TXEIS_MASK)
#define SPIM_ISR__TXEIS_RESET                                                       0x0

/* Register RISR */
#define SPIM_RISR_OFFSET                                                            0x34
#define SPIM_RISR_SIZE                                                              32
#define SPIM_RISR_RESET                                                             0x0

/* Fields for register RISR */

/* Field RSVD_RISR definitions */
#define SPIM_RISR__RSVD_RISR_POS                                                    6
#define SPIM_RISR__RSVD_RISR_WIDTH                                                  26
#define SPIM_RISR__RSVD_RISR_MASK                                                   (0x3ffffff << SPIM_RISR__RSVD_RISR_POS)
#define SPIM_RISR__RSVD_RISR_SET(x)                                                 (((x) & 0x3ffffff ) << SPIM_RISR__RSVD_RISR_POS)
#define SPIM_RISR__RSVD_RISR_CLEAR                                                  (~SPIM_RISR__RSVD_RISR_MASK)
#define SPIM_RISR__RSVD_RISR_RESET                                                  0x0

/* Field MSTIR definitions */
#define SPIM_RISR__MSTIR_POS                                                        5
#define SPIM_RISR__MSTIR_WIDTH                                                      1
#define SPIM_RISR__MSTIR_MASK                                                       (0x1 << SPIM_RISR__MSTIR_POS)
#define SPIM_RISR__MSTIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__MSTIR_POS)
#define SPIM_RISR__MSTIR_CLEAR                                                      (~SPIM_RISR__MSTIR_MASK)
#define SPIM_RISR__MSTIR_RESET                                                      0x0

/* Field RXFIR definitions */
#define SPIM_RISR__RXFIR_POS                                                        4
#define SPIM_RISR__RXFIR_WIDTH                                                      1
#define SPIM_RISR__RXFIR_MASK                                                       (0x1 << SPIM_RISR__RXFIR_POS)
#define SPIM_RISR__RXFIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__RXFIR_POS)
#define SPIM_RISR__RXFIR_CLEAR                                                      (~SPIM_RISR__RXFIR_MASK)
#define SPIM_RISR__RXFIR_RESET                                                      0x0

/* Field RXOIR definitions */
#define SPIM_RISR__RXOIR_POS                                                        3
#define SPIM_RISR__RXOIR_WIDTH                                                      1
#define SPIM_RISR__RXOIR_MASK                                                       (0x1 << SPIM_RISR__RXOIR_POS)
#define SPIM_RISR__RXOIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__RXOIR_POS)
#define SPIM_RISR__RXOIR_CLEAR                                                      (~SPIM_RISR__RXOIR_MASK)
#define SPIM_RISR__RXOIR_RESET                                                      0x0

/* Field RXUIR definitions */
#define SPIM_RISR__RXUIR_POS                                                        2
#define SPIM_RISR__RXUIR_WIDTH                                                      1
#define SPIM_RISR__RXUIR_MASK                                                       (0x1 << SPIM_RISR__RXUIR_POS)
#define SPIM_RISR__RXUIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__RXUIR_POS)
#define SPIM_RISR__RXUIR_CLEAR                                                      (~SPIM_RISR__RXUIR_MASK)
#define SPIM_RISR__RXUIR_RESET                                                      0x0

/* Field TXOIR definitions */
#define SPIM_RISR__TXOIR_POS                                                        1
#define SPIM_RISR__TXOIR_WIDTH                                                      1
#define SPIM_RISR__TXOIR_MASK                                                       (0x1 << SPIM_RISR__TXOIR_POS)
#define SPIM_RISR__TXOIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__TXOIR_POS)
#define SPIM_RISR__TXOIR_CLEAR                                                      (~SPIM_RISR__TXOIR_MASK)
#define SPIM_RISR__TXOIR_RESET                                                      0x0

/* Field TXEIR definitions */
#define SPIM_RISR__TXEIR_POS                                                        0
#define SPIM_RISR__TXEIR_WIDTH                                                      1
#define SPIM_RISR__TXEIR_MASK                                                       (0x1 << SPIM_RISR__TXEIR_POS)
#define SPIM_RISR__TXEIR_SET(x)                                                     (((x) & 0x1 ) << SPIM_RISR__TXEIR_POS)
#define SPIM_RISR__TXEIR_CLEAR                                                      (~SPIM_RISR__TXEIR_MASK)
#define SPIM_RISR__TXEIR_RESET                                                      0x0

/* Register TXOICR */
#define SPIM_TXOICR_OFFSET                                                          0x38
#define SPIM_TXOICR_SIZE                                                            32
#define SPIM_TXOICR_RESET                                                           0x0

/* Fields for register TXOICR */

/* Field RSVD_TXOICR definitions */
#define SPIM_TXOICR__RSVD_TXOICR_POS                                                1
#define SPIM_TXOICR__RSVD_TXOICR_WIDTH                                              31
#define SPIM_TXOICR__RSVD_TXOICR_MASK                                               (0x7fffffff << SPIM_TXOICR__RSVD_TXOICR_POS)
#define SPIM_TXOICR__RSVD_TXOICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIM_TXOICR__RSVD_TXOICR_POS)
#define SPIM_TXOICR__RSVD_TXOICR_CLEAR                                              (~SPIM_TXOICR__RSVD_TXOICR_MASK)
#define SPIM_TXOICR__RSVD_TXOICR_RESET                                              0x0

/* Field TXOICR definitions */
#define SPIM_TXOICR__TXOICR_POS                                                     0
#define SPIM_TXOICR__TXOICR_WIDTH                                                   1
#define SPIM_TXOICR__TXOICR_MASK                                                    (0x1 << SPIM_TXOICR__TXOICR_POS)
#define SPIM_TXOICR__TXOICR_SET(x)                                                  (((x) & 0x1 ) << SPIM_TXOICR__TXOICR_POS)
#define SPIM_TXOICR__TXOICR_CLEAR                                                   (~SPIM_TXOICR__TXOICR_MASK)
#define SPIM_TXOICR__TXOICR_RESET                                                   0x0

/* Register RXOICR */
#define SPIM_RXOICR_OFFSET                                                          0x3c
#define SPIM_RXOICR_SIZE                                                            32
#define SPIM_RXOICR_RESET                                                           0x0

/* Fields for register RXOICR */

/* Field RSVD_RXOICR definitions */
#define SPIM_RXOICR__RSVD_RXOICR_POS                                                1
#define SPIM_RXOICR__RSVD_RXOICR_WIDTH                                              31
#define SPIM_RXOICR__RSVD_RXOICR_MASK                                               (0x7fffffff << SPIM_RXOICR__RSVD_RXOICR_POS)
#define SPIM_RXOICR__RSVD_RXOICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIM_RXOICR__RSVD_RXOICR_POS)
#define SPIM_RXOICR__RSVD_RXOICR_CLEAR                                              (~SPIM_RXOICR__RSVD_RXOICR_MASK)
#define SPIM_RXOICR__RSVD_RXOICR_RESET                                              0x0

/* Field RXOICR definitions */
#define SPIM_RXOICR__RXOICR_POS                                                     0
#define SPIM_RXOICR__RXOICR_WIDTH                                                   1
#define SPIM_RXOICR__RXOICR_MASK                                                    (0x1 << SPIM_RXOICR__RXOICR_POS)
#define SPIM_RXOICR__RXOICR_SET(x)                                                  (((x) & 0x1 ) << SPIM_RXOICR__RXOICR_POS)
#define SPIM_RXOICR__RXOICR_CLEAR                                                   (~SPIM_RXOICR__RXOICR_MASK)
#define SPIM_RXOICR__RXOICR_RESET                                                   0x0

/* Register RXUICR */
#define SPIM_RXUICR_OFFSET                                                          0x40
#define SPIM_RXUICR_SIZE                                                            32
#define SPIM_RXUICR_RESET                                                           0x0

/* Fields for register RXUICR */

/* Field RSVD_RXUICR definitions */
#define SPIM_RXUICR__RSVD_RXUICR_POS                                                1
#define SPIM_RXUICR__RSVD_RXUICR_WIDTH                                              31
#define SPIM_RXUICR__RSVD_RXUICR_MASK                                               (0x7fffffff << SPIM_RXUICR__RSVD_RXUICR_POS)
#define SPIM_RXUICR__RSVD_RXUICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIM_RXUICR__RSVD_RXUICR_POS)
#define SPIM_RXUICR__RSVD_RXUICR_CLEAR                                              (~SPIM_RXUICR__RSVD_RXUICR_MASK)
#define SPIM_RXUICR__RSVD_RXUICR_RESET                                              0x0

/* Field RXUICR definitions */
#define SPIM_RXUICR__RXUICR_POS                                                     0
#define SPIM_RXUICR__RXUICR_WIDTH                                                   1
#define SPIM_RXUICR__RXUICR_MASK                                                    (0x1 << SPIM_RXUICR__RXUICR_POS)
#define SPIM_RXUICR__RXUICR_SET(x)                                                  (((x) & 0x1 ) << SPIM_RXUICR__RXUICR_POS)
#define SPIM_RXUICR__RXUICR_CLEAR                                                   (~SPIM_RXUICR__RXUICR_MASK)
#define SPIM_RXUICR__RXUICR_RESET                                                   0x0

/* Register MSTICR */
#define SPIM_MSTICR_OFFSET                                                          0x44
#define SPIM_MSTICR_SIZE                                                            32
#define SPIM_MSTICR_RESET                                                           0x0

/* Fields for register MSTICR */

/* Field RSVD_MSTICR definitions */
#define SPIM_MSTICR__RSVD_MSTICR_POS                                                1
#define SPIM_MSTICR__RSVD_MSTICR_WIDTH                                              31
#define SPIM_MSTICR__RSVD_MSTICR_MASK                                               (0x7fffffff << SPIM_MSTICR__RSVD_MSTICR_POS)
#define SPIM_MSTICR__RSVD_MSTICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIM_MSTICR__RSVD_MSTICR_POS)
#define SPIM_MSTICR__RSVD_MSTICR_CLEAR                                              (~SPIM_MSTICR__RSVD_MSTICR_MASK)
#define SPIM_MSTICR__RSVD_MSTICR_RESET                                              0x0

/* Field MSTICR definitions */
#define SPIM_MSTICR__MSTICR_POS                                                     0
#define SPIM_MSTICR__MSTICR_WIDTH                                                   1
#define SPIM_MSTICR__MSTICR_MASK                                                    (0x1 << SPIM_MSTICR__MSTICR_POS)
#define SPIM_MSTICR__MSTICR_SET(x)                                                  (((x) & 0x1 ) << SPIM_MSTICR__MSTICR_POS)
#define SPIM_MSTICR__MSTICR_CLEAR                                                   (~SPIM_MSTICR__MSTICR_MASK)
#define SPIM_MSTICR__MSTICR_RESET                                                   0x0

/* Register ICR */
#define SPIM_ICR_OFFSET                                                             0x48
#define SPIM_ICR_SIZE                                                               32
#define SPIM_ICR_RESET                                                              0x0

/* Fields for register ICR */

/* Field RSVD_ICR definitions */
#define SPIM_ICR__RSVD_ICR_POS                                                      1
#define SPIM_ICR__RSVD_ICR_WIDTH                                                    31
#define SPIM_ICR__RSVD_ICR_MASK                                                     (0x7fffffff << SPIM_ICR__RSVD_ICR_POS)
#define SPIM_ICR__RSVD_ICR_SET(x)                                                   (((x) & 0x7fffffff ) << SPIM_ICR__RSVD_ICR_POS)
#define SPIM_ICR__RSVD_ICR_CLEAR                                                    (~SPIM_ICR__RSVD_ICR_MASK)
#define SPIM_ICR__RSVD_ICR_RESET                                                    0x0

/* Field ICR definitions */
#define SPIM_ICR__ICR_POS                                                           0
#define SPIM_ICR__ICR_WIDTH                                                         1
#define SPIM_ICR__ICR_MASK                                                          (0x1 << SPIM_ICR__ICR_POS)
#define SPIM_ICR__ICR_SET(x)                                                        (((x) & 0x1 ) << SPIM_ICR__ICR_POS)
#define SPIM_ICR__ICR_CLEAR                                                         (~SPIM_ICR__ICR_MASK)
#define SPIM_ICR__ICR_RESET                                                         0x0

/* Register DMACR */
#define SPIM_DMACR_OFFSET                                                           0x4c
#define SPIM_DMACR_SIZE                                                             32
#define SPIM_DMACR_RESET                                                            0x0

/* Fields for register DMACR */

/* Field RSVD_DMACR definitions */
#define SPIM_DMACR__RSVD_DMACR_POS                                                  2
#define SPIM_DMACR__RSVD_DMACR_WIDTH                                                30
#define SPIM_DMACR__RSVD_DMACR_MASK                                                 (0x3fffffff << SPIM_DMACR__RSVD_DMACR_POS)
#define SPIM_DMACR__RSVD_DMACR_SET(x)                                               (((x) & 0x3fffffff ) << SPIM_DMACR__RSVD_DMACR_POS)
#define SPIM_DMACR__RSVD_DMACR_CLEAR                                                (~SPIM_DMACR__RSVD_DMACR_MASK)
#define SPIM_DMACR__RSVD_DMACR_RESET                                                0x0

/* Field TDMAE definitions */
#define SPIM_DMACR__TDMAE_POS                                                       1
#define SPIM_DMACR__TDMAE_WIDTH                                                     1
#define SPIM_DMACR__TDMAE_MASK                                                      (0x1 << SPIM_DMACR__TDMAE_POS)
#define SPIM_DMACR__TDMAE_SET(x)                                                    (((x) & 0x1 ) << SPIM_DMACR__TDMAE_POS)
#define SPIM_DMACR__TDMAE_CLEAR                                                     (~SPIM_DMACR__TDMAE_MASK)
#define SPIM_DMACR__TDMAE_RESET                                                     0x0

/* Field RDMAE definitions */
#define SPIM_DMACR__RDMAE_POS                                                       0
#define SPIM_DMACR__RDMAE_WIDTH                                                     1
#define SPIM_DMACR__RDMAE_MASK                                                      (0x1 << SPIM_DMACR__RDMAE_POS)
#define SPIM_DMACR__RDMAE_SET(x)                                                    (((x) & 0x1 ) << SPIM_DMACR__RDMAE_POS)
#define SPIM_DMACR__RDMAE_CLEAR                                                     (~SPIM_DMACR__RDMAE_MASK)
#define SPIM_DMACR__RDMAE_RESET                                                     0x0

/* Register DMATDLR */
#define SPIM_DMATDLR_OFFSET                                                         0x50
#define SPIM_DMATDLR_SIZE                                                           32
#define SPIM_DMATDLR_RESET                                                          0x0

/* Fields for register DMATDLR */

/* Field RSVD_DMATDLR definitions */
#define SPIM_DMATDLR__RSVD_DMATDLR_POS                                              3
#define SPIM_DMATDLR__RSVD_DMATDLR_WIDTH                                            29
#define SPIM_DMATDLR__RSVD_DMATDLR_MASK                                             (0x1fffffff << SPIM_DMATDLR__RSVD_DMATDLR_POS)
#define SPIM_DMATDLR__RSVD_DMATDLR_SET(x)                                           (((x) & 0x1fffffff ) << SPIM_DMATDLR__RSVD_DMATDLR_POS)
#define SPIM_DMATDLR__RSVD_DMATDLR_CLEAR                                            (~SPIM_DMATDLR__RSVD_DMATDLR_MASK)
#define SPIM_DMATDLR__RSVD_DMATDLR_RESET                                            0x0

/* Field DMATDL definitions */
#define SPIM_DMATDLR__DMATDL_POS                                                    0
#define SPIM_DMATDLR__DMATDL_WIDTH                                                  3
#define SPIM_DMATDLR__DMATDL_MASK                                                   (0x7 << SPIM_DMATDLR__DMATDL_POS)
#define SPIM_DMATDLR__DMATDL_SET(x)                                                 (((x) & 0x7 ) << SPIM_DMATDLR__DMATDL_POS)
#define SPIM_DMATDLR__DMATDL_CLEAR                                                  (~SPIM_DMATDLR__DMATDL_MASK)
#define SPIM_DMATDLR__DMATDL_RESET                                                  0x0

/* Register DMARDLR */
#define SPIM_DMARDLR_OFFSET                                                         0x54
#define SPIM_DMARDLR_SIZE                                                           32
#define SPIM_DMARDLR_RESET                                                          0x0

/* Fields for register DMARDLR */

/* Field RSVD_DMARDLR definitions */
#define SPIM_DMARDLR__RSVD_DMARDLR_POS                                              3
#define SPIM_DMARDLR__RSVD_DMARDLR_WIDTH                                            29
#define SPIM_DMARDLR__RSVD_DMARDLR_MASK                                             (0x1fffffff << SPIM_DMARDLR__RSVD_DMARDLR_POS)
#define SPIM_DMARDLR__RSVD_DMARDLR_SET(x)                                           (((x) & 0x1fffffff ) << SPIM_DMARDLR__RSVD_DMARDLR_POS)
#define SPIM_DMARDLR__RSVD_DMARDLR_CLEAR                                            (~SPIM_DMARDLR__RSVD_DMARDLR_MASK)
#define SPIM_DMARDLR__RSVD_DMARDLR_RESET                                            0x0

/* Field DMARDL definitions */
#define SPIM_DMARDLR__DMARDL_POS                                                    0
#define SPIM_DMARDLR__DMARDL_WIDTH                                                  3
#define SPIM_DMARDLR__DMARDL_MASK                                                   (0x7 << SPIM_DMARDLR__DMARDL_POS)
#define SPIM_DMARDLR__DMARDL_SET(x)                                                 (((x) & 0x7 ) << SPIM_DMARDLR__DMARDL_POS)
#define SPIM_DMARDLR__DMARDL_CLEAR                                                  (~SPIM_DMARDLR__DMARDL_MASK)
#define SPIM_DMARDLR__DMARDL_RESET                                                  0x0

/* Register IDR */
#define SPIM_IDR_OFFSET                                                             0x58
#define SPIM_IDR_SIZE                                                               32
#define SPIM_IDR_RESET                                                              0xffffffff

/* Fields for register IDR */

/* Field IDCODE definitions */
#define SPIM_IDR__IDCODE_POS                                                        0
#define SPIM_IDR__IDCODE_WIDTH                                                      32
#define SPIM_IDR__IDCODE_MASK                                                       (0xffffffff << SPIM_IDR__IDCODE_POS)
#define SPIM_IDR__IDCODE_SET(x)                                                     (((x) & 0xffffffff ) << SPIM_IDR__IDCODE_POS)
#define SPIM_IDR__IDCODE_CLEAR                                                      (~SPIM_IDR__IDCODE_MASK)
#define SPIM_IDR__IDCODE_RESET                                                      0xffffffff

/* Register SSI_VERSION_ID */
#define SPIM_SSI_VERSION_ID_OFFSET                                                  0x5c
#define SPIM_SSI_VERSION_ID_SIZE                                                    32
#define SPIM_SSI_VERSION_ID_RESET                                                   0x3430332a

/* Fields for register SSI_VERSION_ID */

/* Field SSI_COMP_VERSION definitions */
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_POS                                   0
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_WIDTH                                 32
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_MASK                                  (0xffffffff << SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_SET(x)                                (((x) & 0xffffffff ) << SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_CLEAR                                 (~SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_MASK)
#define SPIM_SSI_VERSION_ID__SSI_COMP_VERSION_RESET                                 0x3430332a

/* Register DR0 */
#define SPIM_DR0_OFFSET                                                             0x60
#define SPIM_DR0_SIZE                                                               32
#define SPIM_DR0_RESET                                                              0x0

/* Fields for register DR0 */

/* Field DR definitions */
#define SPIM_DR0__DR_POS                                                            0
#define SPIM_DR0__DR_WIDTH                                                          32
#define SPIM_DR0__DR_MASK                                                           (0xffffffff << SPIM_DR0__DR_POS)
#define SPIM_DR0__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR0__DR_POS)
#define SPIM_DR0__DR_CLEAR                                                          (~SPIM_DR0__DR_MASK)
#define SPIM_DR0__DR_RESET                                                          0x0

/* Register DR1 */
#define SPIM_DR1_OFFSET                                                             0x64
#define SPIM_DR1_SIZE                                                               32
#define SPIM_DR1_RESET                                                              0x0

/* Fields for register DR1 */

/* Field DR definitions */
#define SPIM_DR1__DR_POS                                                            0
#define SPIM_DR1__DR_WIDTH                                                          32
#define SPIM_DR1__DR_MASK                                                           (0xffffffff << SPIM_DR1__DR_POS)
#define SPIM_DR1__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR1__DR_POS)
#define SPIM_DR1__DR_CLEAR                                                          (~SPIM_DR1__DR_MASK)
#define SPIM_DR1__DR_RESET                                                          0x0

/* Register DR2 */
#define SPIM_DR2_OFFSET                                                             0x68
#define SPIM_DR2_SIZE                                                               32
#define SPIM_DR2_RESET                                                              0x0

/* Fields for register DR2 */

/* Field DR definitions */
#define SPIM_DR2__DR_POS                                                            0
#define SPIM_DR2__DR_WIDTH                                                          32
#define SPIM_DR2__DR_MASK                                                           (0xffffffff << SPIM_DR2__DR_POS)
#define SPIM_DR2__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR2__DR_POS)
#define SPIM_DR2__DR_CLEAR                                                          (~SPIM_DR2__DR_MASK)
#define SPIM_DR2__DR_RESET                                                          0x0

/* Register DR3 */
#define SPIM_DR3_OFFSET                                                             0x6c
#define SPIM_DR3_SIZE                                                               32
#define SPIM_DR3_RESET                                                              0x0

/* Fields for register DR3 */

/* Field DR definitions */
#define SPIM_DR3__DR_POS                                                            0
#define SPIM_DR3__DR_WIDTH                                                          32
#define SPIM_DR3__DR_MASK                                                           (0xffffffff << SPIM_DR3__DR_POS)
#define SPIM_DR3__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR3__DR_POS)
#define SPIM_DR3__DR_CLEAR                                                          (~SPIM_DR3__DR_MASK)
#define SPIM_DR3__DR_RESET                                                          0x0

/* Register DR4 */
#define SPIM_DR4_OFFSET                                                             0x70
#define SPIM_DR4_SIZE                                                               32
#define SPIM_DR4_RESET                                                              0x0

/* Fields for register DR4 */

/* Field DR definitions */
#define SPIM_DR4__DR_POS                                                            0
#define SPIM_DR4__DR_WIDTH                                                          32
#define SPIM_DR4__DR_MASK                                                           (0xffffffff << SPIM_DR4__DR_POS)
#define SPIM_DR4__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR4__DR_POS)
#define SPIM_DR4__DR_CLEAR                                                          (~SPIM_DR4__DR_MASK)
#define SPIM_DR4__DR_RESET                                                          0x0

/* Register DR5 */
#define SPIM_DR5_OFFSET                                                             0x74
#define SPIM_DR5_SIZE                                                               32
#define SPIM_DR5_RESET                                                              0x0

/* Fields for register DR5 */

/* Field DR definitions */
#define SPIM_DR5__DR_POS                                                            0
#define SPIM_DR5__DR_WIDTH                                                          32
#define SPIM_DR5__DR_MASK                                                           (0xffffffff << SPIM_DR5__DR_POS)
#define SPIM_DR5__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR5__DR_POS)
#define SPIM_DR5__DR_CLEAR                                                          (~SPIM_DR5__DR_MASK)
#define SPIM_DR5__DR_RESET                                                          0x0

/* Register DR6 */
#define SPIM_DR6_OFFSET                                                             0x78
#define SPIM_DR6_SIZE                                                               32
#define SPIM_DR6_RESET                                                              0x0

/* Fields for register DR6 */

/* Field DR definitions */
#define SPIM_DR6__DR_POS                                                            0
#define SPIM_DR6__DR_WIDTH                                                          32
#define SPIM_DR6__DR_MASK                                                           (0xffffffff << SPIM_DR6__DR_POS)
#define SPIM_DR6__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR6__DR_POS)
#define SPIM_DR6__DR_CLEAR                                                          (~SPIM_DR6__DR_MASK)
#define SPIM_DR6__DR_RESET                                                          0x0

/* Register DR7 */
#define SPIM_DR7_OFFSET                                                             0x7c
#define SPIM_DR7_SIZE                                                               32
#define SPIM_DR7_RESET                                                              0x0

/* Fields for register DR7 */

/* Field DR definitions */
#define SPIM_DR7__DR_POS                                                            0
#define SPIM_DR7__DR_WIDTH                                                          32
#define SPIM_DR7__DR_MASK                                                           (0xffffffff << SPIM_DR7__DR_POS)
#define SPIM_DR7__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR7__DR_POS)
#define SPIM_DR7__DR_CLEAR                                                          (~SPIM_DR7__DR_MASK)
#define SPIM_DR7__DR_RESET                                                          0x0

/* Register DR8 */
#define SPIM_DR8_OFFSET                                                             0x80
#define SPIM_DR8_SIZE                                                               32
#define SPIM_DR8_RESET                                                              0x0

/* Fields for register DR8 */

/* Field DR definitions */
#define SPIM_DR8__DR_POS                                                            0
#define SPIM_DR8__DR_WIDTH                                                          32
#define SPIM_DR8__DR_MASK                                                           (0xffffffff << SPIM_DR8__DR_POS)
#define SPIM_DR8__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR8__DR_POS)
#define SPIM_DR8__DR_CLEAR                                                          (~SPIM_DR8__DR_MASK)
#define SPIM_DR8__DR_RESET                                                          0x0

/* Register DR9 */
#define SPIM_DR9_OFFSET                                                             0x84
#define SPIM_DR9_SIZE                                                               32
#define SPIM_DR9_RESET                                                              0x0

/* Fields for register DR9 */

/* Field DR definitions */
#define SPIM_DR9__DR_POS                                                            0
#define SPIM_DR9__DR_WIDTH                                                          32
#define SPIM_DR9__DR_MASK                                                           (0xffffffff << SPIM_DR9__DR_POS)
#define SPIM_DR9__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIM_DR9__DR_POS)
#define SPIM_DR9__DR_CLEAR                                                          (~SPIM_DR9__DR_MASK)
#define SPIM_DR9__DR_RESET                                                          0x0

/* Register DR10 */
#define SPIM_DR10_OFFSET                                                            0x88
#define SPIM_DR10_SIZE                                                              32
#define SPIM_DR10_RESET                                                             0x0

/* Fields for register DR10 */

/* Field DR definitions */
#define SPIM_DR10__DR_POS                                                           0
#define SPIM_DR10__DR_WIDTH                                                         32
#define SPIM_DR10__DR_MASK                                                          (0xffffffff << SPIM_DR10__DR_POS)
#define SPIM_DR10__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR10__DR_POS)
#define SPIM_DR10__DR_CLEAR                                                         (~SPIM_DR10__DR_MASK)
#define SPIM_DR10__DR_RESET                                                         0x0

/* Register DR11 */
#define SPIM_DR11_OFFSET                                                            0x8c
#define SPIM_DR11_SIZE                                                              32
#define SPIM_DR11_RESET                                                             0x0

/* Fields for register DR11 */

/* Field DR definitions */
#define SPIM_DR11__DR_POS                                                           0
#define SPIM_DR11__DR_WIDTH                                                         32
#define SPIM_DR11__DR_MASK                                                          (0xffffffff << SPIM_DR11__DR_POS)
#define SPIM_DR11__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR11__DR_POS)
#define SPIM_DR11__DR_CLEAR                                                         (~SPIM_DR11__DR_MASK)
#define SPIM_DR11__DR_RESET                                                         0x0

/* Register DR12 */
#define SPIM_DR12_OFFSET                                                            0x90
#define SPIM_DR12_SIZE                                                              32
#define SPIM_DR12_RESET                                                             0x0

/* Fields for register DR12 */

/* Field DR definitions */
#define SPIM_DR12__DR_POS                                                           0
#define SPIM_DR12__DR_WIDTH                                                         32
#define SPIM_DR12__DR_MASK                                                          (0xffffffff << SPIM_DR12__DR_POS)
#define SPIM_DR12__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR12__DR_POS)
#define SPIM_DR12__DR_CLEAR                                                         (~SPIM_DR12__DR_MASK)
#define SPIM_DR12__DR_RESET                                                         0x0

/* Register DR13 */
#define SPIM_DR13_OFFSET                                                            0x94
#define SPIM_DR13_SIZE                                                              32
#define SPIM_DR13_RESET                                                             0x0

/* Fields for register DR13 */

/* Field DR definitions */
#define SPIM_DR13__DR_POS                                                           0
#define SPIM_DR13__DR_WIDTH                                                         32
#define SPIM_DR13__DR_MASK                                                          (0xffffffff << SPIM_DR13__DR_POS)
#define SPIM_DR13__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR13__DR_POS)
#define SPIM_DR13__DR_CLEAR                                                         (~SPIM_DR13__DR_MASK)
#define SPIM_DR13__DR_RESET                                                         0x0

/* Register DR14 */
#define SPIM_DR14_OFFSET                                                            0x98
#define SPIM_DR14_SIZE                                                              32
#define SPIM_DR14_RESET                                                             0x0

/* Fields for register DR14 */

/* Field DR definitions */
#define SPIM_DR14__DR_POS                                                           0
#define SPIM_DR14__DR_WIDTH                                                         32
#define SPIM_DR14__DR_MASK                                                          (0xffffffff << SPIM_DR14__DR_POS)
#define SPIM_DR14__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR14__DR_POS)
#define SPIM_DR14__DR_CLEAR                                                         (~SPIM_DR14__DR_MASK)
#define SPIM_DR14__DR_RESET                                                         0x0

/* Register DR15 */
#define SPIM_DR15_OFFSET                                                            0x9c
#define SPIM_DR15_SIZE                                                              32
#define SPIM_DR15_RESET                                                             0x0

/* Fields for register DR15 */

/* Field DR definitions */
#define SPIM_DR15__DR_POS                                                           0
#define SPIM_DR15__DR_WIDTH                                                         32
#define SPIM_DR15__DR_MASK                                                          (0xffffffff << SPIM_DR15__DR_POS)
#define SPIM_DR15__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR15__DR_POS)
#define SPIM_DR15__DR_CLEAR                                                         (~SPIM_DR15__DR_MASK)
#define SPIM_DR15__DR_RESET                                                         0x0

/* Register DR16 */
#define SPIM_DR16_OFFSET                                                            0xa0
#define SPIM_DR16_SIZE                                                              32
#define SPIM_DR16_RESET                                                             0x0

/* Fields for register DR16 */

/* Field DR definitions */
#define SPIM_DR16__DR_POS                                                           0
#define SPIM_DR16__DR_WIDTH                                                         32
#define SPIM_DR16__DR_MASK                                                          (0xffffffff << SPIM_DR16__DR_POS)
#define SPIM_DR16__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR16__DR_POS)
#define SPIM_DR16__DR_CLEAR                                                         (~SPIM_DR16__DR_MASK)
#define SPIM_DR16__DR_RESET                                                         0x0

/* Register DR17 */
#define SPIM_DR17_OFFSET                                                            0xa4
#define SPIM_DR17_SIZE                                                              32
#define SPIM_DR17_RESET                                                             0x0

/* Fields for register DR17 */

/* Field DR definitions */
#define SPIM_DR17__DR_POS                                                           0
#define SPIM_DR17__DR_WIDTH                                                         32
#define SPIM_DR17__DR_MASK                                                          (0xffffffff << SPIM_DR17__DR_POS)
#define SPIM_DR17__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR17__DR_POS)
#define SPIM_DR17__DR_CLEAR                                                         (~SPIM_DR17__DR_MASK)
#define SPIM_DR17__DR_RESET                                                         0x0

/* Register DR18 */
#define SPIM_DR18_OFFSET                                                            0xa8
#define SPIM_DR18_SIZE                                                              32
#define SPIM_DR18_RESET                                                             0x0

/* Fields for register DR18 */

/* Field DR definitions */
#define SPIM_DR18__DR_POS                                                           0
#define SPIM_DR18__DR_WIDTH                                                         32
#define SPIM_DR18__DR_MASK                                                          (0xffffffff << SPIM_DR18__DR_POS)
#define SPIM_DR18__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR18__DR_POS)
#define SPIM_DR18__DR_CLEAR                                                         (~SPIM_DR18__DR_MASK)
#define SPIM_DR18__DR_RESET                                                         0x0

/* Register DR19 */
#define SPIM_DR19_OFFSET                                                            0xac
#define SPIM_DR19_SIZE                                                              32
#define SPIM_DR19_RESET                                                             0x0

/* Fields for register DR19 */

/* Field DR definitions */
#define SPIM_DR19__DR_POS                                                           0
#define SPIM_DR19__DR_WIDTH                                                         32
#define SPIM_DR19__DR_MASK                                                          (0xffffffff << SPIM_DR19__DR_POS)
#define SPIM_DR19__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR19__DR_POS)
#define SPIM_DR19__DR_CLEAR                                                         (~SPIM_DR19__DR_MASK)
#define SPIM_DR19__DR_RESET                                                         0x0

/* Register DR20 */
#define SPIM_DR20_OFFSET                                                            0xb0
#define SPIM_DR20_SIZE                                                              32
#define SPIM_DR20_RESET                                                             0x0

/* Fields for register DR20 */

/* Field DR definitions */
#define SPIM_DR20__DR_POS                                                           0
#define SPIM_DR20__DR_WIDTH                                                         32
#define SPIM_DR20__DR_MASK                                                          (0xffffffff << SPIM_DR20__DR_POS)
#define SPIM_DR20__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR20__DR_POS)
#define SPIM_DR20__DR_CLEAR                                                         (~SPIM_DR20__DR_MASK)
#define SPIM_DR20__DR_RESET                                                         0x0

/* Register DR21 */
#define SPIM_DR21_OFFSET                                                            0xb4
#define SPIM_DR21_SIZE                                                              32
#define SPIM_DR21_RESET                                                             0x0

/* Fields for register DR21 */

/* Field DR definitions */
#define SPIM_DR21__DR_POS                                                           0
#define SPIM_DR21__DR_WIDTH                                                         32
#define SPIM_DR21__DR_MASK                                                          (0xffffffff << SPIM_DR21__DR_POS)
#define SPIM_DR21__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR21__DR_POS)
#define SPIM_DR21__DR_CLEAR                                                         (~SPIM_DR21__DR_MASK)
#define SPIM_DR21__DR_RESET                                                         0x0

/* Register DR22 */
#define SPIM_DR22_OFFSET                                                            0xb8
#define SPIM_DR22_SIZE                                                              32
#define SPIM_DR22_RESET                                                             0x0

/* Fields for register DR22 */

/* Field DR definitions */
#define SPIM_DR22__DR_POS                                                           0
#define SPIM_DR22__DR_WIDTH                                                         32
#define SPIM_DR22__DR_MASK                                                          (0xffffffff << SPIM_DR22__DR_POS)
#define SPIM_DR22__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR22__DR_POS)
#define SPIM_DR22__DR_CLEAR                                                         (~SPIM_DR22__DR_MASK)
#define SPIM_DR22__DR_RESET                                                         0x0

/* Register DR23 */
#define SPIM_DR23_OFFSET                                                            0xbc
#define SPIM_DR23_SIZE                                                              32
#define SPIM_DR23_RESET                                                             0x0

/* Fields for register DR23 */

/* Field DR definitions */
#define SPIM_DR23__DR_POS                                                           0
#define SPIM_DR23__DR_WIDTH                                                         32
#define SPIM_DR23__DR_MASK                                                          (0xffffffff << SPIM_DR23__DR_POS)
#define SPIM_DR23__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR23__DR_POS)
#define SPIM_DR23__DR_CLEAR                                                         (~SPIM_DR23__DR_MASK)
#define SPIM_DR23__DR_RESET                                                         0x0

/* Register DR24 */
#define SPIM_DR24_OFFSET                                                            0xc0
#define SPIM_DR24_SIZE                                                              32
#define SPIM_DR24_RESET                                                             0x0

/* Fields for register DR24 */

/* Field DR definitions */
#define SPIM_DR24__DR_POS                                                           0
#define SPIM_DR24__DR_WIDTH                                                         32
#define SPIM_DR24__DR_MASK                                                          (0xffffffff << SPIM_DR24__DR_POS)
#define SPIM_DR24__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR24__DR_POS)
#define SPIM_DR24__DR_CLEAR                                                         (~SPIM_DR24__DR_MASK)
#define SPIM_DR24__DR_RESET                                                         0x0

/* Register DR25 */
#define SPIM_DR25_OFFSET                                                            0xc4
#define SPIM_DR25_SIZE                                                              32
#define SPIM_DR25_RESET                                                             0x0

/* Fields for register DR25 */

/* Field DR definitions */
#define SPIM_DR25__DR_POS                                                           0
#define SPIM_DR25__DR_WIDTH                                                         32
#define SPIM_DR25__DR_MASK                                                          (0xffffffff << SPIM_DR25__DR_POS)
#define SPIM_DR25__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR25__DR_POS)
#define SPIM_DR25__DR_CLEAR                                                         (~SPIM_DR25__DR_MASK)
#define SPIM_DR25__DR_RESET                                                         0x0

/* Register DR26 */
#define SPIM_DR26_OFFSET                                                            0xc8
#define SPIM_DR26_SIZE                                                              32
#define SPIM_DR26_RESET                                                             0x0

/* Fields for register DR26 */

/* Field DR definitions */
#define SPIM_DR26__DR_POS                                                           0
#define SPIM_DR26__DR_WIDTH                                                         32
#define SPIM_DR26__DR_MASK                                                          (0xffffffff << SPIM_DR26__DR_POS)
#define SPIM_DR26__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR26__DR_POS)
#define SPIM_DR26__DR_CLEAR                                                         (~SPIM_DR26__DR_MASK)
#define SPIM_DR26__DR_RESET                                                         0x0

/* Register DR27 */
#define SPIM_DR27_OFFSET                                                            0xcc
#define SPIM_DR27_SIZE                                                              32
#define SPIM_DR27_RESET                                                             0x0

/* Fields for register DR27 */

/* Field DR definitions */
#define SPIM_DR27__DR_POS                                                           0
#define SPIM_DR27__DR_WIDTH                                                         32
#define SPIM_DR27__DR_MASK                                                          (0xffffffff << SPIM_DR27__DR_POS)
#define SPIM_DR27__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR27__DR_POS)
#define SPIM_DR27__DR_CLEAR                                                         (~SPIM_DR27__DR_MASK)
#define SPIM_DR27__DR_RESET                                                         0x0

/* Register DR28 */
#define SPIM_DR28_OFFSET                                                            0xd0
#define SPIM_DR28_SIZE                                                              32
#define SPIM_DR28_RESET                                                             0x0

/* Fields for register DR28 */

/* Field DR definitions */
#define SPIM_DR28__DR_POS                                                           0
#define SPIM_DR28__DR_WIDTH                                                         32
#define SPIM_DR28__DR_MASK                                                          (0xffffffff << SPIM_DR28__DR_POS)
#define SPIM_DR28__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR28__DR_POS)
#define SPIM_DR28__DR_CLEAR                                                         (~SPIM_DR28__DR_MASK)
#define SPIM_DR28__DR_RESET                                                         0x0

/* Register DR29 */
#define SPIM_DR29_OFFSET                                                            0xd4
#define SPIM_DR29_SIZE                                                              32
#define SPIM_DR29_RESET                                                             0x0

/* Fields for register DR29 */

/* Field DR definitions */
#define SPIM_DR29__DR_POS                                                           0
#define SPIM_DR29__DR_WIDTH                                                         32
#define SPIM_DR29__DR_MASK                                                          (0xffffffff << SPIM_DR29__DR_POS)
#define SPIM_DR29__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR29__DR_POS)
#define SPIM_DR29__DR_CLEAR                                                         (~SPIM_DR29__DR_MASK)
#define SPIM_DR29__DR_RESET                                                         0x0

/* Register DR30 */
#define SPIM_DR30_OFFSET                                                            0xd8
#define SPIM_DR30_SIZE                                                              32
#define SPIM_DR30_RESET                                                             0x0

/* Fields for register DR30 */

/* Field DR definitions */
#define SPIM_DR30__DR_POS                                                           0
#define SPIM_DR30__DR_WIDTH                                                         32
#define SPIM_DR30__DR_MASK                                                          (0xffffffff << SPIM_DR30__DR_POS)
#define SPIM_DR30__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR30__DR_POS)
#define SPIM_DR30__DR_CLEAR                                                         (~SPIM_DR30__DR_MASK)
#define SPIM_DR30__DR_RESET                                                         0x0

/* Register DR31 */
#define SPIM_DR31_OFFSET                                                            0xdc
#define SPIM_DR31_SIZE                                                              32
#define SPIM_DR31_RESET                                                             0x0

/* Fields for register DR31 */

/* Field DR definitions */
#define SPIM_DR31__DR_POS                                                           0
#define SPIM_DR31__DR_WIDTH                                                         32
#define SPIM_DR31__DR_MASK                                                          (0xffffffff << SPIM_DR31__DR_POS)
#define SPIM_DR31__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR31__DR_POS)
#define SPIM_DR31__DR_CLEAR                                                         (~SPIM_DR31__DR_MASK)
#define SPIM_DR31__DR_RESET                                                         0x0

/* Register DR32 */
#define SPIM_DR32_OFFSET                                                            0xe0
#define SPIM_DR32_SIZE                                                              32
#define SPIM_DR32_RESET                                                             0x0

/* Fields for register DR32 */

/* Field DR definitions */
#define SPIM_DR32__DR_POS                                                           0
#define SPIM_DR32__DR_WIDTH                                                         32
#define SPIM_DR32__DR_MASK                                                          (0xffffffff << SPIM_DR32__DR_POS)
#define SPIM_DR32__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR32__DR_POS)
#define SPIM_DR32__DR_CLEAR                                                         (~SPIM_DR32__DR_MASK)
#define SPIM_DR32__DR_RESET                                                         0x0

/* Register DR33 */
#define SPIM_DR33_OFFSET                                                            0xe4
#define SPIM_DR33_SIZE                                                              32
#define SPIM_DR33_RESET                                                             0x0

/* Fields for register DR33 */

/* Field DR definitions */
#define SPIM_DR33__DR_POS                                                           0
#define SPIM_DR33__DR_WIDTH                                                         32
#define SPIM_DR33__DR_MASK                                                          (0xffffffff << SPIM_DR33__DR_POS)
#define SPIM_DR33__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR33__DR_POS)
#define SPIM_DR33__DR_CLEAR                                                         (~SPIM_DR33__DR_MASK)
#define SPIM_DR33__DR_RESET                                                         0x0

/* Register DR34 */
#define SPIM_DR34_OFFSET                                                            0xe8
#define SPIM_DR34_SIZE                                                              32
#define SPIM_DR34_RESET                                                             0x0

/* Fields for register DR34 */

/* Field DR definitions */
#define SPIM_DR34__DR_POS                                                           0
#define SPIM_DR34__DR_WIDTH                                                         32
#define SPIM_DR34__DR_MASK                                                          (0xffffffff << SPIM_DR34__DR_POS)
#define SPIM_DR34__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR34__DR_POS)
#define SPIM_DR34__DR_CLEAR                                                         (~SPIM_DR34__DR_MASK)
#define SPIM_DR34__DR_RESET                                                         0x0

/* Register DR35 */
#define SPIM_DR35_OFFSET                                                            0xec
#define SPIM_DR35_SIZE                                                              32
#define SPIM_DR35_RESET                                                             0x0

/* Fields for register DR35 */

/* Field DR definitions */
#define SPIM_DR35__DR_POS                                                           0
#define SPIM_DR35__DR_WIDTH                                                         32
#define SPIM_DR35__DR_MASK                                                          (0xffffffff << SPIM_DR35__DR_POS)
#define SPIM_DR35__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIM_DR35__DR_POS)
#define SPIM_DR35__DR_CLEAR                                                         (~SPIM_DR35__DR_MASK)
#define SPIM_DR35__DR_RESET                                                         0x0

/* Register RX_SAMPLE_DLY */
#define SPIM_RX_SAMPLE_DLY_OFFSET                                                   0xf0
#define SPIM_RX_SAMPLE_DLY_SIZE                                                     32
#define SPIM_RX_SAMPLE_DLY_RESET                                                    0x0

/* Fields for register RX_SAMPLE_DLY */

/* Field RSVD_RX_SAMPLE_DLY definitions */
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS                                  8
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_WIDTH                                24
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_MASK                                 (0xffffff << SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS)
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_SET(x)                               (((x) & 0xffffff ) << SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS)
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_CLEAR                                (~SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_MASK)
#define SPIM_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_RESET                                0x0

/* Field RSD definitions */
#define SPIM_RX_SAMPLE_DLY__RSD_POS                                                 0
#define SPIM_RX_SAMPLE_DLY__RSD_WIDTH                                               8
#define SPIM_RX_SAMPLE_DLY__RSD_MASK                                                (0xff << SPIM_RX_SAMPLE_DLY__RSD_POS)
#define SPIM_RX_SAMPLE_DLY__RSD_SET(x)                                              (((x) & 0xff ) << SPIM_RX_SAMPLE_DLY__RSD_POS)
#define SPIM_RX_SAMPLE_DLY__RSD_CLEAR                                               (~SPIM_RX_SAMPLE_DLY__RSD_MASK)
#define SPIM_RX_SAMPLE_DLY__RSD_RESET                                               0x0

/* Register RSVD */
#define SPIM_RSVD_OFFSET                                                            0xfc
#define SPIM_RSVD_SIZE                                                              32
#define SPIM_RSVD_RESET                                                             0x0

/* Fields for register RSVD */

/* Field RSVD definitions */
#define SPIM_RSVD__RSVD_POS                                                         0
#define SPIM_RSVD__RSVD_WIDTH                                                       32
#define SPIM_RSVD__RSVD_MASK                                                        (0xffffffff << SPIM_RSVD__RSVD_POS)
#define SPIM_RSVD__RSVD_SET(x)                                                      (((x) & 0xffffffff ) << SPIM_RSVD__RSVD_POS)
#define SPIM_RSVD__RSVD_CLEAR                                                       (~SPIM_RSVD__RSVD_MASK)
#define SPIM_RSVD__RSVD_RESET                                                       0x0


#ifdef __cplusplus
}
#endif

#endif // _SPIM_REGISTERS_H_
