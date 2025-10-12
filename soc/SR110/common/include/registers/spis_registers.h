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

#ifndef _SPIS_REGISTERS_H_
#define _SPIS_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define SPIS_S_BASE_ADDRESS                                                         MEMMAP_SPIS_BASE_ADDRESS
#define SPIS_S_END_ADDRESS                                                          MEMMAP_SPIS_END_ADDRESS

#define SPIS_NS_BASE_ADDRESS                                                        MEMMAP_SPIS_NS_BASE_ADDRESS
#define SPIS_NS_END_ADDRESS                                                         MEMMAP_SPIS_NS_END_ADDRESS

#define SPIS_BASE_ADDRESS                                                           SPIS_S_BASE_ADDRESS
#define SPIS_END_ADDRESS                                                            SPIS_S_END_ADDRESS

/* Register CTRLR0 */
#define SPIS_CTRLR0_OFFSET                                                          0x0
#define SPIS_CTRLR0_SIZE                                                            32
#define SPIS_CTRLR0_RESET                                                           0x1070000

/* Fields for register CTRLR0 */

/* Field RSVD_CTRLR0 definitions */
#define SPIS_CTRLR0__RSVD_CTRLR0_POS                                                26
#define SPIS_CTRLR0__RSVD_CTRLR0_WIDTH                                              6
#define SPIS_CTRLR0__RSVD_CTRLR0_MASK                                               (0x3f << SPIS_CTRLR0__RSVD_CTRLR0_POS)
#define SPIS_CTRLR0__RSVD_CTRLR0_SET(x)                                             (((x) & 0x3f ) << SPIS_CTRLR0__RSVD_CTRLR0_POS)
#define SPIS_CTRLR0__RSVD_CTRLR0_CLEAR                                              (~SPIS_CTRLR0__RSVD_CTRLR0_MASK)
#define SPIS_CTRLR0__RSVD_CTRLR0_RESET                                              0x0

/* Field Rsvd definitions */
#define SPIS_CTRLR0__Rsvd_POS                                                       25
#define SPIS_CTRLR0__Rsvd_WIDTH                                                     1
#define SPIS_CTRLR0__Rsvd_MASK                                                      (0x1 << SPIS_CTRLR0__Rsvd_POS)
#define SPIS_CTRLR0__Rsvd_SET(x)                                                    (((x) & 0x1 ) << SPIS_CTRLR0__Rsvd_POS)
#define SPIS_CTRLR0__Rsvd_CLEAR                                                     (~SPIS_CTRLR0__Rsvd_MASK)
#define SPIS_CTRLR0__Rsvd_RESET                                                     0x0

/* Field SSTE definitions */
#define SPIS_CTRLR0__SSTE_POS                                                       24
#define SPIS_CTRLR0__SSTE_WIDTH                                                     1
#define SPIS_CTRLR0__SSTE_MASK                                                      (0x1 << SPIS_CTRLR0__SSTE_POS)
#define SPIS_CTRLR0__SSTE_SET(x)                                                    (((x) & 0x1 ) << SPIS_CTRLR0__SSTE_POS)
#define SPIS_CTRLR0__SSTE_CLEAR                                                     (~SPIS_CTRLR0__SSTE_MASK)
#define SPIS_CTRLR0__SSTE_RESET                                                     0x1

/* Field RSVD_CTRLR0_23 definitions */
#define SPIS_CTRLR0__RSVD_CTRLR0_23_POS                                             23
#define SPIS_CTRLR0__RSVD_CTRLR0_23_WIDTH                                           1
#define SPIS_CTRLR0__RSVD_CTRLR0_23_MASK                                            (0x1 << SPIS_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPIS_CTRLR0__RSVD_CTRLR0_23_SET(x)                                          (((x) & 0x1 ) << SPIS_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPIS_CTRLR0__RSVD_CTRLR0_23_CLEAR                                           (~SPIS_CTRLR0__RSVD_CTRLR0_23_MASK)
#define SPIS_CTRLR0__RSVD_CTRLR0_23_RESET                                           0x0

/* Field SPI_FRF definitions */
#define SPIS_CTRLR0__SPI_FRF_POS                                                    21
#define SPIS_CTRLR0__SPI_FRF_WIDTH                                                  2
#define SPIS_CTRLR0__SPI_FRF_MASK                                                   (0x3 << SPIS_CTRLR0__SPI_FRF_POS)
#define SPIS_CTRLR0__SPI_FRF_SET(x)                                                 (((x) & 0x3 ) << SPIS_CTRLR0__SPI_FRF_POS)
#define SPIS_CTRLR0__SPI_FRF_CLEAR                                                  (~SPIS_CTRLR0__SPI_FRF_MASK)
#define SPIS_CTRLR0__SPI_FRF_RESET                                                  0x0

/* Field DFS_32 definitions */
#define SPIS_CTRLR0__DFS_32_POS                                                     16
#define SPIS_CTRLR0__DFS_32_WIDTH                                                   5
#define SPIS_CTRLR0__DFS_32_MASK                                                    (0x1f << SPIS_CTRLR0__DFS_32_POS)
#define SPIS_CTRLR0__DFS_32_SET(x)                                                  (((x) & 0x1f ) << SPIS_CTRLR0__DFS_32_POS)
#define SPIS_CTRLR0__DFS_32_CLEAR                                                   (~SPIS_CTRLR0__DFS_32_MASK)
#define SPIS_CTRLR0__DFS_32_RESET                                                   0x7

/* Field CFS definitions */
#define SPIS_CTRLR0__CFS_POS                                                        12
#define SPIS_CTRLR0__CFS_WIDTH                                                      4
#define SPIS_CTRLR0__CFS_MASK                                                       (0xf << SPIS_CTRLR0__CFS_POS)
#define SPIS_CTRLR0__CFS_SET(x)                                                     (((x) & 0xf ) << SPIS_CTRLR0__CFS_POS)
#define SPIS_CTRLR0__CFS_CLEAR                                                      (~SPIS_CTRLR0__CFS_MASK)
#define SPIS_CTRLR0__CFS_RESET                                                      0x0

/* Field SRL definitions */
#define SPIS_CTRLR0__SRL_POS                                                        11
#define SPIS_CTRLR0__SRL_WIDTH                                                      1
#define SPIS_CTRLR0__SRL_MASK                                                       (0x1 << SPIS_CTRLR0__SRL_POS)
#define SPIS_CTRLR0__SRL_SET(x)                                                     (((x) & 0x1 ) << SPIS_CTRLR0__SRL_POS)
#define SPIS_CTRLR0__SRL_CLEAR                                                      (~SPIS_CTRLR0__SRL_MASK)
#define SPIS_CTRLR0__SRL_RESET                                                      0x0

/* Field SLV_OE definitions */
#define SPIS_CTRLR0__SLV_OE_POS                                                     10
#define SPIS_CTRLR0__SLV_OE_WIDTH                                                   1
#define SPIS_CTRLR0__SLV_OE_MASK                                                    (0x1 << SPIS_CTRLR0__SLV_OE_POS)
#define SPIS_CTRLR0__SLV_OE_SET(x)                                                  (((x) & 0x1 ) << SPIS_CTRLR0__SLV_OE_POS)
#define SPIS_CTRLR0__SLV_OE_CLEAR                                                   (~SPIS_CTRLR0__SLV_OE_MASK)
#define SPIS_CTRLR0__SLV_OE_RESET                                                   0x0

/* Field TMOD definitions */
#define SPIS_CTRLR0__TMOD_POS                                                       8
#define SPIS_CTRLR0__TMOD_WIDTH                                                     2
#define SPIS_CTRLR0__TMOD_MASK                                                      (0x3 << SPIS_CTRLR0__TMOD_POS)
#define SPIS_CTRLR0__TMOD_SET(x)                                                    (((x) & 0x3 ) << SPIS_CTRLR0__TMOD_POS)
#define SPIS_CTRLR0__TMOD_CLEAR                                                     (~SPIS_CTRLR0__TMOD_MASK)
#define SPIS_CTRLR0__TMOD_RESET                                                     0x0

/* Field SCPOL definitions */
#define SPIS_CTRLR0__SCPOL_POS                                                      7
#define SPIS_CTRLR0__SCPOL_WIDTH                                                    1
#define SPIS_CTRLR0__SCPOL_MASK                                                     (0x1 << SPIS_CTRLR0__SCPOL_POS)
#define SPIS_CTRLR0__SCPOL_SET(x)                                                   (((x) & 0x1 ) << SPIS_CTRLR0__SCPOL_POS)
#define SPIS_CTRLR0__SCPOL_CLEAR                                                    (~SPIS_CTRLR0__SCPOL_MASK)
#define SPIS_CTRLR0__SCPOL_RESET                                                    0x0

/* Field SCPH definitions */
#define SPIS_CTRLR0__SCPH_POS                                                       6
#define SPIS_CTRLR0__SCPH_WIDTH                                                     1
#define SPIS_CTRLR0__SCPH_MASK                                                      (0x1 << SPIS_CTRLR0__SCPH_POS)
#define SPIS_CTRLR0__SCPH_SET(x)                                                    (((x) & 0x1 ) << SPIS_CTRLR0__SCPH_POS)
#define SPIS_CTRLR0__SCPH_CLEAR                                                     (~SPIS_CTRLR0__SCPH_MASK)
#define SPIS_CTRLR0__SCPH_RESET                                                     0x0

/* Field FRF definitions */
#define SPIS_CTRLR0__FRF_POS                                                        4
#define SPIS_CTRLR0__FRF_WIDTH                                                      2
#define SPIS_CTRLR0__FRF_MASK                                                       (0x3 << SPIS_CTRLR0__FRF_POS)
#define SPIS_CTRLR0__FRF_SET(x)                                                     (((x) & 0x3 ) << SPIS_CTRLR0__FRF_POS)
#define SPIS_CTRLR0__FRF_CLEAR                                                      (~SPIS_CTRLR0__FRF_MASK)
#define SPIS_CTRLR0__FRF_RESET                                                      0x0

/* Field DFS definitions */
#define SPIS_CTRLR0__DFS_POS                                                        0
#define SPIS_CTRLR0__DFS_WIDTH                                                      4
#define SPIS_CTRLR0__DFS_MASK                                                       (0xf << SPIS_CTRLR0__DFS_POS)
#define SPIS_CTRLR0__DFS_SET(x)                                                     (((x) & 0xf ) << SPIS_CTRLR0__DFS_POS)
#define SPIS_CTRLR0__DFS_CLEAR                                                      (~SPIS_CTRLR0__DFS_MASK)
#define SPIS_CTRLR0__DFS_RESET                                                      0x0

/* Register SSIENR */
#define SPIS_SSIENR_OFFSET                                                          0x8
#define SPIS_SSIENR_SIZE                                                            32
#define SPIS_SSIENR_RESET                                                           0x0

/* Fields for register SSIENR */

/* Field RSVD_SSIENR definitions */
#define SPIS_SSIENR__RSVD_SSIENR_POS                                                1
#define SPIS_SSIENR__RSVD_SSIENR_WIDTH                                              31
#define SPIS_SSIENR__RSVD_SSIENR_MASK                                               (0x7fffffff << SPIS_SSIENR__RSVD_SSIENR_POS)
#define SPIS_SSIENR__RSVD_SSIENR_SET(x)                                             (((x) & 0x7fffffff ) << SPIS_SSIENR__RSVD_SSIENR_POS)
#define SPIS_SSIENR__RSVD_SSIENR_CLEAR                                              (~SPIS_SSIENR__RSVD_SSIENR_MASK)
#define SPIS_SSIENR__RSVD_SSIENR_RESET                                              0x0

/* Field SSI_EN definitions */
#define SPIS_SSIENR__SSI_EN_POS                                                     0
#define SPIS_SSIENR__SSI_EN_WIDTH                                                   1
#define SPIS_SSIENR__SSI_EN_MASK                                                    (0x1 << SPIS_SSIENR__SSI_EN_POS)
#define SPIS_SSIENR__SSI_EN_SET(x)                                                  (((x) & 0x1 ) << SPIS_SSIENR__SSI_EN_POS)
#define SPIS_SSIENR__SSI_EN_CLEAR                                                   (~SPIS_SSIENR__SSI_EN_MASK)
#define SPIS_SSIENR__SSI_EN_RESET                                                   0x0

/* Register MWCR */
#define SPIS_MWCR_OFFSET                                                            0xc
#define SPIS_MWCR_SIZE                                                              32
#define SPIS_MWCR_RESET                                                             0x0

/* Fields for register MWCR */

/* Field RSVD_MWCR definitions */
#define SPIS_MWCR__RSVD_MWCR_POS                                                    3
#define SPIS_MWCR__RSVD_MWCR_WIDTH                                                  29
#define SPIS_MWCR__RSVD_MWCR_MASK                                                   (0x1fffffff << SPIS_MWCR__RSVD_MWCR_POS)
#define SPIS_MWCR__RSVD_MWCR_SET(x)                                                 (((x) & 0x1fffffff ) << SPIS_MWCR__RSVD_MWCR_POS)
#define SPIS_MWCR__RSVD_MWCR_CLEAR                                                  (~SPIS_MWCR__RSVD_MWCR_MASK)
#define SPIS_MWCR__RSVD_MWCR_RESET                                                  0x0

/* Field RSVD_MHS definitions */
#define SPIS_MWCR__RSVD_MHS_POS                                                     2
#define SPIS_MWCR__RSVD_MHS_WIDTH                                                   1
#define SPIS_MWCR__RSVD_MHS_MASK                                                    (0x1 << SPIS_MWCR__RSVD_MHS_POS)
#define SPIS_MWCR__RSVD_MHS_SET(x)                                                  (((x) & 0x1 ) << SPIS_MWCR__RSVD_MHS_POS)
#define SPIS_MWCR__RSVD_MHS_CLEAR                                                   (~SPIS_MWCR__RSVD_MHS_MASK)
#define SPIS_MWCR__RSVD_MHS_RESET                                                   0x0

/* Field MDD definitions */
#define SPIS_MWCR__MDD_POS                                                          1
#define SPIS_MWCR__MDD_WIDTH                                                        1
#define SPIS_MWCR__MDD_MASK                                                         (0x1 << SPIS_MWCR__MDD_POS)
#define SPIS_MWCR__MDD_SET(x)                                                       (((x) & 0x1 ) << SPIS_MWCR__MDD_POS)
#define SPIS_MWCR__MDD_CLEAR                                                        (~SPIS_MWCR__MDD_MASK)
#define SPIS_MWCR__MDD_RESET                                                        0x0

/* Field MWMOD definitions */
#define SPIS_MWCR__MWMOD_POS                                                        0
#define SPIS_MWCR__MWMOD_WIDTH                                                      1
#define SPIS_MWCR__MWMOD_MASK                                                       (0x1 << SPIS_MWCR__MWMOD_POS)
#define SPIS_MWCR__MWMOD_SET(x)                                                     (((x) & 0x1 ) << SPIS_MWCR__MWMOD_POS)
#define SPIS_MWCR__MWMOD_CLEAR                                                      (~SPIS_MWCR__MWMOD_MASK)
#define SPIS_MWCR__MWMOD_RESET                                                      0x0

/* Register TXFTLR */
#define SPIS_TXFTLR_OFFSET                                                          0x18
#define SPIS_TXFTLR_SIZE                                                            32
#define SPIS_TXFTLR_RESET                                                           0x0

/* Fields for register TXFTLR */

/* Field RSVD_TXFTLR definitions */
#define SPIS_TXFTLR__RSVD_TXFTLR_POS                                                5
#define SPIS_TXFTLR__RSVD_TXFTLR_WIDTH                                              27
#define SPIS_TXFTLR__RSVD_TXFTLR_MASK                                               (0x7ffffff << SPIS_TXFTLR__RSVD_TXFTLR_POS)
#define SPIS_TXFTLR__RSVD_TXFTLR_SET(x)                                             (((x) & 0x7ffffff ) << SPIS_TXFTLR__RSVD_TXFTLR_POS)
#define SPIS_TXFTLR__RSVD_TXFTLR_CLEAR                                              (~SPIS_TXFTLR__RSVD_TXFTLR_MASK)
#define SPIS_TXFTLR__RSVD_TXFTLR_RESET                                              0x0

/* Field TFT definitions */
#define SPIS_TXFTLR__TFT_POS                                                        0
#define SPIS_TXFTLR__TFT_WIDTH                                                      5
#define SPIS_TXFTLR__TFT_MASK                                                       (0x1f << SPIS_TXFTLR__TFT_POS)
#define SPIS_TXFTLR__TFT_SET(x)                                                     (((x) & 0x1f ) << SPIS_TXFTLR__TFT_POS)
#define SPIS_TXFTLR__TFT_CLEAR                                                      (~SPIS_TXFTLR__TFT_MASK)
#define SPIS_TXFTLR__TFT_RESET                                                      0x0

/* Register RXFTLR */
#define SPIS_RXFTLR_OFFSET                                                          0x1c
#define SPIS_RXFTLR_SIZE                                                            32
#define SPIS_RXFTLR_RESET                                                           0x0

/* Fields for register RXFTLR */

/* Field RSVD_RXFTLR definitions */
#define SPIS_RXFTLR__RSVD_RXFTLR_POS                                                5
#define SPIS_RXFTLR__RSVD_RXFTLR_WIDTH                                              27
#define SPIS_RXFTLR__RSVD_RXFTLR_MASK                                               (0x7ffffff << SPIS_RXFTLR__RSVD_RXFTLR_POS)
#define SPIS_RXFTLR__RSVD_RXFTLR_SET(x)                                             (((x) & 0x7ffffff ) << SPIS_RXFTLR__RSVD_RXFTLR_POS)
#define SPIS_RXFTLR__RSVD_RXFTLR_CLEAR                                              (~SPIS_RXFTLR__RSVD_RXFTLR_MASK)
#define SPIS_RXFTLR__RSVD_RXFTLR_RESET                                              0x0

/* Field RFT definitions */
#define SPIS_RXFTLR__RFT_POS                                                        0
#define SPIS_RXFTLR__RFT_WIDTH                                                      5
#define SPIS_RXFTLR__RFT_MASK                                                       (0x1f << SPIS_RXFTLR__RFT_POS)
#define SPIS_RXFTLR__RFT_SET(x)                                                     (((x) & 0x1f ) << SPIS_RXFTLR__RFT_POS)
#define SPIS_RXFTLR__RFT_CLEAR                                                      (~SPIS_RXFTLR__RFT_MASK)
#define SPIS_RXFTLR__RFT_RESET                                                      0x0

/* Register TXFLR */
#define SPIS_TXFLR_OFFSET                                                           0x20
#define SPIS_TXFLR_SIZE                                                             32
#define SPIS_TXFLR_RESET                                                            0x0

/* Fields for register TXFLR */

/* Field RSVD_TXFLR definitions */
#define SPIS_TXFLR__RSVD_TXFLR_POS                                                  6
#define SPIS_TXFLR__RSVD_TXFLR_WIDTH                                                26
#define SPIS_TXFLR__RSVD_TXFLR_MASK                                                 (0x3ffffff << SPIS_TXFLR__RSVD_TXFLR_POS)
#define SPIS_TXFLR__RSVD_TXFLR_SET(x)                                               (((x) & 0x3ffffff ) << SPIS_TXFLR__RSVD_TXFLR_POS)
#define SPIS_TXFLR__RSVD_TXFLR_CLEAR                                                (~SPIS_TXFLR__RSVD_TXFLR_MASK)
#define SPIS_TXFLR__RSVD_TXFLR_RESET                                                0x0

/* Field TXTFL definitions */
#define SPIS_TXFLR__TXTFL_POS                                                       0
#define SPIS_TXFLR__TXTFL_WIDTH                                                     6
#define SPIS_TXFLR__TXTFL_MASK                                                      (0x3f << SPIS_TXFLR__TXTFL_POS)
#define SPIS_TXFLR__TXTFL_SET(x)                                                    (((x) & 0x3f ) << SPIS_TXFLR__TXTFL_POS)
#define SPIS_TXFLR__TXTFL_CLEAR                                                     (~SPIS_TXFLR__TXTFL_MASK)
#define SPIS_TXFLR__TXTFL_RESET                                                     0x0

/* Register RXFLR */
#define SPIS_RXFLR_OFFSET                                                           0x24
#define SPIS_RXFLR_SIZE                                                             32
#define SPIS_RXFLR_RESET                                                            0x0

/* Fields for register RXFLR */

/* Field RSVD_RXFLR definitions */
#define SPIS_RXFLR__RSVD_RXFLR_POS                                                  6
#define SPIS_RXFLR__RSVD_RXFLR_WIDTH                                                26
#define SPIS_RXFLR__RSVD_RXFLR_MASK                                                 (0x3ffffff << SPIS_RXFLR__RSVD_RXFLR_POS)
#define SPIS_RXFLR__RSVD_RXFLR_SET(x)                                               (((x) & 0x3ffffff ) << SPIS_RXFLR__RSVD_RXFLR_POS)
#define SPIS_RXFLR__RSVD_RXFLR_CLEAR                                                (~SPIS_RXFLR__RSVD_RXFLR_MASK)
#define SPIS_RXFLR__RSVD_RXFLR_RESET                                                0x0

/* Field RXTFL definitions */
#define SPIS_RXFLR__RXTFL_POS                                                       0
#define SPIS_RXFLR__RXTFL_WIDTH                                                     6
#define SPIS_RXFLR__RXTFL_MASK                                                      (0x3f << SPIS_RXFLR__RXTFL_POS)
#define SPIS_RXFLR__RXTFL_SET(x)                                                    (((x) & 0x3f ) << SPIS_RXFLR__RXTFL_POS)
#define SPIS_RXFLR__RXTFL_CLEAR                                                     (~SPIS_RXFLR__RXTFL_MASK)
#define SPIS_RXFLR__RXTFL_RESET                                                     0x0

/* Register SR */
#define SPIS_SR_OFFSET                                                              0x28
#define SPIS_SR_SIZE                                                                32
#define SPIS_SR_RESET                                                               0x6

/* Fields for register SR */

/* Field RSVD_SR definitions */
#define SPIS_SR__RSVD_SR_POS                                                        7
#define SPIS_SR__RSVD_SR_WIDTH                                                      25
#define SPIS_SR__RSVD_SR_MASK                                                       (0x1ffffff << SPIS_SR__RSVD_SR_POS)
#define SPIS_SR__RSVD_SR_SET(x)                                                     (((x) & 0x1ffffff ) << SPIS_SR__RSVD_SR_POS)
#define SPIS_SR__RSVD_SR_CLEAR                                                      (~SPIS_SR__RSVD_SR_MASK)
#define SPIS_SR__RSVD_SR_RESET                                                      0x0

/* Field RSVD_DCOL definitions */
#define SPIS_SR__RSVD_DCOL_POS                                                      6
#define SPIS_SR__RSVD_DCOL_WIDTH                                                    1
#define SPIS_SR__RSVD_DCOL_MASK                                                     (0x1 << SPIS_SR__RSVD_DCOL_POS)
#define SPIS_SR__RSVD_DCOL_SET(x)                                                   (((x) & 0x1 ) << SPIS_SR__RSVD_DCOL_POS)
#define SPIS_SR__RSVD_DCOL_CLEAR                                                    (~SPIS_SR__RSVD_DCOL_MASK)
#define SPIS_SR__RSVD_DCOL_RESET                                                    0x0

/* Field TXE definitions */
#define SPIS_SR__TXE_POS                                                            5
#define SPIS_SR__TXE_WIDTH                                                          1
#define SPIS_SR__TXE_MASK                                                           (0x1 << SPIS_SR__TXE_POS)
#define SPIS_SR__TXE_SET(x)                                                         (((x) & 0x1 ) << SPIS_SR__TXE_POS)
#define SPIS_SR__TXE_CLEAR                                                          (~SPIS_SR__TXE_MASK)
#define SPIS_SR__TXE_RESET                                                          0x0

/* Field RFF definitions */
#define SPIS_SR__RFF_POS                                                            4
#define SPIS_SR__RFF_WIDTH                                                          1
#define SPIS_SR__RFF_MASK                                                           (0x1 << SPIS_SR__RFF_POS)
#define SPIS_SR__RFF_SET(x)                                                         (((x) & 0x1 ) << SPIS_SR__RFF_POS)
#define SPIS_SR__RFF_CLEAR                                                          (~SPIS_SR__RFF_MASK)
#define SPIS_SR__RFF_RESET                                                          0x0

/* Field RFNE definitions */
#define SPIS_SR__RFNE_POS                                                           3
#define SPIS_SR__RFNE_WIDTH                                                         1
#define SPIS_SR__RFNE_MASK                                                          (0x1 << SPIS_SR__RFNE_POS)
#define SPIS_SR__RFNE_SET(x)                                                        (((x) & 0x1 ) << SPIS_SR__RFNE_POS)
#define SPIS_SR__RFNE_CLEAR                                                         (~SPIS_SR__RFNE_MASK)
#define SPIS_SR__RFNE_RESET                                                         0x0

/* Field TFE definitions */
#define SPIS_SR__TFE_POS                                                            2
#define SPIS_SR__TFE_WIDTH                                                          1
#define SPIS_SR__TFE_MASK                                                           (0x1 << SPIS_SR__TFE_POS)
#define SPIS_SR__TFE_SET(x)                                                         (((x) & 0x1 ) << SPIS_SR__TFE_POS)
#define SPIS_SR__TFE_CLEAR                                                          (~SPIS_SR__TFE_MASK)
#define SPIS_SR__TFE_RESET                                                          0x1

/* Field TFNF definitions */
#define SPIS_SR__TFNF_POS                                                           1
#define SPIS_SR__TFNF_WIDTH                                                         1
#define SPIS_SR__TFNF_MASK                                                          (0x1 << SPIS_SR__TFNF_POS)
#define SPIS_SR__TFNF_SET(x)                                                        (((x) & 0x1 ) << SPIS_SR__TFNF_POS)
#define SPIS_SR__TFNF_CLEAR                                                         (~SPIS_SR__TFNF_MASK)
#define SPIS_SR__TFNF_RESET                                                         0x1

/* Field BUSY definitions */
#define SPIS_SR__BUSY_POS                                                           0
#define SPIS_SR__BUSY_WIDTH                                                         1
#define SPIS_SR__BUSY_MASK                                                          (0x1 << SPIS_SR__BUSY_POS)
#define SPIS_SR__BUSY_SET(x)                                                        (((x) & 0x1 ) << SPIS_SR__BUSY_POS)
#define SPIS_SR__BUSY_CLEAR                                                         (~SPIS_SR__BUSY_MASK)
#define SPIS_SR__BUSY_RESET                                                         0x0

/* Register IMR */
#define SPIS_IMR_OFFSET                                                             0x2c
#define SPIS_IMR_SIZE                                                               32
#define SPIS_IMR_RESET                                                              0x1f

/* Fields for register IMR */

/* Field RSVD_IMR definitions */
#define SPIS_IMR__RSVD_IMR_POS                                                      6
#define SPIS_IMR__RSVD_IMR_WIDTH                                                    26
#define SPIS_IMR__RSVD_IMR_MASK                                                     (0x3ffffff << SPIS_IMR__RSVD_IMR_POS)
#define SPIS_IMR__RSVD_IMR_SET(x)                                                   (((x) & 0x3ffffff ) << SPIS_IMR__RSVD_IMR_POS)
#define SPIS_IMR__RSVD_IMR_CLEAR                                                    (~SPIS_IMR__RSVD_IMR_MASK)
#define SPIS_IMR__RSVD_IMR_RESET                                                    0x0

/* Field Rsvd definitions */
#define SPIS_IMR__Rsvd_POS                                                          5
#define SPIS_IMR__Rsvd_WIDTH                                                        1
#define SPIS_IMR__Rsvd_MASK                                                         (0x1 << SPIS_IMR__Rsvd_POS)
#define SPIS_IMR__Rsvd_SET(x)                                                       (((x) & 0x1 ) << SPIS_IMR__Rsvd_POS)
#define SPIS_IMR__Rsvd_CLEAR                                                        (~SPIS_IMR__Rsvd_MASK)
#define SPIS_IMR__Rsvd_RESET                                                        0x0

/* Field RXFIM definitions */
#define SPIS_IMR__RXFIM_POS                                                         4
#define SPIS_IMR__RXFIM_WIDTH                                                       1
#define SPIS_IMR__RXFIM_MASK                                                        (0x1 << SPIS_IMR__RXFIM_POS)
#define SPIS_IMR__RXFIM_SET(x)                                                      (((x) & 0x1 ) << SPIS_IMR__RXFIM_POS)
#define SPIS_IMR__RXFIM_CLEAR                                                       (~SPIS_IMR__RXFIM_MASK)
#define SPIS_IMR__RXFIM_RESET                                                       0x1

/* Field RXOIM definitions */
#define SPIS_IMR__RXOIM_POS                                                         3
#define SPIS_IMR__RXOIM_WIDTH                                                       1
#define SPIS_IMR__RXOIM_MASK                                                        (0x1 << SPIS_IMR__RXOIM_POS)
#define SPIS_IMR__RXOIM_SET(x)                                                      (((x) & 0x1 ) << SPIS_IMR__RXOIM_POS)
#define SPIS_IMR__RXOIM_CLEAR                                                       (~SPIS_IMR__RXOIM_MASK)
#define SPIS_IMR__RXOIM_RESET                                                       0x1

/* Field RXUIM definitions */
#define SPIS_IMR__RXUIM_POS                                                         2
#define SPIS_IMR__RXUIM_WIDTH                                                       1
#define SPIS_IMR__RXUIM_MASK                                                        (0x1 << SPIS_IMR__RXUIM_POS)
#define SPIS_IMR__RXUIM_SET(x)                                                      (((x) & 0x1 ) << SPIS_IMR__RXUIM_POS)
#define SPIS_IMR__RXUIM_CLEAR                                                       (~SPIS_IMR__RXUIM_MASK)
#define SPIS_IMR__RXUIM_RESET                                                       0x1

/* Field TXOIM definitions */
#define SPIS_IMR__TXOIM_POS                                                         1
#define SPIS_IMR__TXOIM_WIDTH                                                       1
#define SPIS_IMR__TXOIM_MASK                                                        (0x1 << SPIS_IMR__TXOIM_POS)
#define SPIS_IMR__TXOIM_SET(x)                                                      (((x) & 0x1 ) << SPIS_IMR__TXOIM_POS)
#define SPIS_IMR__TXOIM_CLEAR                                                       (~SPIS_IMR__TXOIM_MASK)
#define SPIS_IMR__TXOIM_RESET                                                       0x1

/* Field TXEIM definitions */
#define SPIS_IMR__TXEIM_POS                                                         0
#define SPIS_IMR__TXEIM_WIDTH                                                       1
#define SPIS_IMR__TXEIM_MASK                                                        (0x1 << SPIS_IMR__TXEIM_POS)
#define SPIS_IMR__TXEIM_SET(x)                                                      (((x) & 0x1 ) << SPIS_IMR__TXEIM_POS)
#define SPIS_IMR__TXEIM_CLEAR                                                       (~SPIS_IMR__TXEIM_MASK)
#define SPIS_IMR__TXEIM_RESET                                                       0x1

/* Register ISR */
#define SPIS_ISR_OFFSET                                                             0x30
#define SPIS_ISR_SIZE                                                               32
#define SPIS_ISR_RESET                                                              0x0

/* Fields for register ISR */

/* Field RSVD_ISR definitions */
#define SPIS_ISR__RSVD_ISR_POS                                                      6
#define SPIS_ISR__RSVD_ISR_WIDTH                                                    26
#define SPIS_ISR__RSVD_ISR_MASK                                                     (0x3ffffff << SPIS_ISR__RSVD_ISR_POS)
#define SPIS_ISR__RSVD_ISR_SET(x)                                                   (((x) & 0x3ffffff ) << SPIS_ISR__RSVD_ISR_POS)
#define SPIS_ISR__RSVD_ISR_CLEAR                                                    (~SPIS_ISR__RSVD_ISR_MASK)
#define SPIS_ISR__RSVD_ISR_RESET                                                    0x0

/* Field RSVD_MSTIS definitions */
#define SPIS_ISR__RSVD_MSTIS_POS                                                    5
#define SPIS_ISR__RSVD_MSTIS_WIDTH                                                  1
#define SPIS_ISR__RSVD_MSTIS_MASK                                                   (0x1 << SPIS_ISR__RSVD_MSTIS_POS)
#define SPIS_ISR__RSVD_MSTIS_SET(x)                                                 (((x) & 0x1 ) << SPIS_ISR__RSVD_MSTIS_POS)
#define SPIS_ISR__RSVD_MSTIS_CLEAR                                                  (~SPIS_ISR__RSVD_MSTIS_MASK)
#define SPIS_ISR__RSVD_MSTIS_RESET                                                  0x0

/* Field RXFIS definitions */
#define SPIS_ISR__RXFIS_POS                                                         4
#define SPIS_ISR__RXFIS_WIDTH                                                       1
#define SPIS_ISR__RXFIS_MASK                                                        (0x1 << SPIS_ISR__RXFIS_POS)
#define SPIS_ISR__RXFIS_SET(x)                                                      (((x) & 0x1 ) << SPIS_ISR__RXFIS_POS)
#define SPIS_ISR__RXFIS_CLEAR                                                       (~SPIS_ISR__RXFIS_MASK)
#define SPIS_ISR__RXFIS_RESET                                                       0x0

/* Field RXOIS definitions */
#define SPIS_ISR__RXOIS_POS                                                         3
#define SPIS_ISR__RXOIS_WIDTH                                                       1
#define SPIS_ISR__RXOIS_MASK                                                        (0x1 << SPIS_ISR__RXOIS_POS)
#define SPIS_ISR__RXOIS_SET(x)                                                      (((x) & 0x1 ) << SPIS_ISR__RXOIS_POS)
#define SPIS_ISR__RXOIS_CLEAR                                                       (~SPIS_ISR__RXOIS_MASK)
#define SPIS_ISR__RXOIS_RESET                                                       0x0

/* Field RXUIS definitions */
#define SPIS_ISR__RXUIS_POS                                                         2
#define SPIS_ISR__RXUIS_WIDTH                                                       1
#define SPIS_ISR__RXUIS_MASK                                                        (0x1 << SPIS_ISR__RXUIS_POS)
#define SPIS_ISR__RXUIS_SET(x)                                                      (((x) & 0x1 ) << SPIS_ISR__RXUIS_POS)
#define SPIS_ISR__RXUIS_CLEAR                                                       (~SPIS_ISR__RXUIS_MASK)
#define SPIS_ISR__RXUIS_RESET                                                       0x0

/* Field TXOIS definitions */
#define SPIS_ISR__TXOIS_POS                                                         1
#define SPIS_ISR__TXOIS_WIDTH                                                       1
#define SPIS_ISR__TXOIS_MASK                                                        (0x1 << SPIS_ISR__TXOIS_POS)
#define SPIS_ISR__TXOIS_SET(x)                                                      (((x) & 0x1 ) << SPIS_ISR__TXOIS_POS)
#define SPIS_ISR__TXOIS_CLEAR                                                       (~SPIS_ISR__TXOIS_MASK)
#define SPIS_ISR__TXOIS_RESET                                                       0x0

/* Field TXEIS definitions */
#define SPIS_ISR__TXEIS_POS                                                         0
#define SPIS_ISR__TXEIS_WIDTH                                                       1
#define SPIS_ISR__TXEIS_MASK                                                        (0x1 << SPIS_ISR__TXEIS_POS)
#define SPIS_ISR__TXEIS_SET(x)                                                      (((x) & 0x1 ) << SPIS_ISR__TXEIS_POS)
#define SPIS_ISR__TXEIS_CLEAR                                                       (~SPIS_ISR__TXEIS_MASK)
#define SPIS_ISR__TXEIS_RESET                                                       0x0

/* Register RISR */
#define SPIS_RISR_OFFSET                                                            0x34
#define SPIS_RISR_SIZE                                                              32
#define SPIS_RISR_RESET                                                             0x0

/* Fields for register RISR */

/* Field RSVD_RISR definitions */
#define SPIS_RISR__RSVD_RISR_POS                                                    6
#define SPIS_RISR__RSVD_RISR_WIDTH                                                  26
#define SPIS_RISR__RSVD_RISR_MASK                                                   (0x3ffffff << SPIS_RISR__RSVD_RISR_POS)
#define SPIS_RISR__RSVD_RISR_SET(x)                                                 (((x) & 0x3ffffff ) << SPIS_RISR__RSVD_RISR_POS)
#define SPIS_RISR__RSVD_RISR_CLEAR                                                  (~SPIS_RISR__RSVD_RISR_MASK)
#define SPIS_RISR__RSVD_RISR_RESET                                                  0x0

/* Field RSVD_MSTIR definitions */
#define SPIS_RISR__RSVD_MSTIR_POS                                                   5
#define SPIS_RISR__RSVD_MSTIR_WIDTH                                                 1
#define SPIS_RISR__RSVD_MSTIR_MASK                                                  (0x1 << SPIS_RISR__RSVD_MSTIR_POS)
#define SPIS_RISR__RSVD_MSTIR_SET(x)                                                (((x) & 0x1 ) << SPIS_RISR__RSVD_MSTIR_POS)
#define SPIS_RISR__RSVD_MSTIR_CLEAR                                                 (~SPIS_RISR__RSVD_MSTIR_MASK)
#define SPIS_RISR__RSVD_MSTIR_RESET                                                 0x0

/* Field RXFIR definitions */
#define SPIS_RISR__RXFIR_POS                                                        4
#define SPIS_RISR__RXFIR_WIDTH                                                      1
#define SPIS_RISR__RXFIR_MASK                                                       (0x1 << SPIS_RISR__RXFIR_POS)
#define SPIS_RISR__RXFIR_SET(x)                                                     (((x) & 0x1 ) << SPIS_RISR__RXFIR_POS)
#define SPIS_RISR__RXFIR_CLEAR                                                      (~SPIS_RISR__RXFIR_MASK)
#define SPIS_RISR__RXFIR_RESET                                                      0x0

/* Field RXOIR definitions */
#define SPIS_RISR__RXOIR_POS                                                        3
#define SPIS_RISR__RXOIR_WIDTH                                                      1
#define SPIS_RISR__RXOIR_MASK                                                       (0x1 << SPIS_RISR__RXOIR_POS)
#define SPIS_RISR__RXOIR_SET(x)                                                     (((x) & 0x1 ) << SPIS_RISR__RXOIR_POS)
#define SPIS_RISR__RXOIR_CLEAR                                                      (~SPIS_RISR__RXOIR_MASK)
#define SPIS_RISR__RXOIR_RESET                                                      0x0

/* Field RXUIR definitions */
#define SPIS_RISR__RXUIR_POS                                                        2
#define SPIS_RISR__RXUIR_WIDTH                                                      1
#define SPIS_RISR__RXUIR_MASK                                                       (0x1 << SPIS_RISR__RXUIR_POS)
#define SPIS_RISR__RXUIR_SET(x)                                                     (((x) & 0x1 ) << SPIS_RISR__RXUIR_POS)
#define SPIS_RISR__RXUIR_CLEAR                                                      (~SPIS_RISR__RXUIR_MASK)
#define SPIS_RISR__RXUIR_RESET                                                      0x0

/* Field TXOIR definitions */
#define SPIS_RISR__TXOIR_POS                                                        1
#define SPIS_RISR__TXOIR_WIDTH                                                      1
#define SPIS_RISR__TXOIR_MASK                                                       (0x1 << SPIS_RISR__TXOIR_POS)
#define SPIS_RISR__TXOIR_SET(x)                                                     (((x) & 0x1 ) << SPIS_RISR__TXOIR_POS)
#define SPIS_RISR__TXOIR_CLEAR                                                      (~SPIS_RISR__TXOIR_MASK)
#define SPIS_RISR__TXOIR_RESET                                                      0x0

/* Field TXEIR definitions */
#define SPIS_RISR__TXEIR_POS                                                        0
#define SPIS_RISR__TXEIR_WIDTH                                                      1
#define SPIS_RISR__TXEIR_MASK                                                       (0x1 << SPIS_RISR__TXEIR_POS)
#define SPIS_RISR__TXEIR_SET(x)                                                     (((x) & 0x1 ) << SPIS_RISR__TXEIR_POS)
#define SPIS_RISR__TXEIR_CLEAR                                                      (~SPIS_RISR__TXEIR_MASK)
#define SPIS_RISR__TXEIR_RESET                                                      0x0

/* Register TXOICR */
#define SPIS_TXOICR_OFFSET                                                          0x38
#define SPIS_TXOICR_SIZE                                                            32
#define SPIS_TXOICR_RESET                                                           0x0

/* Fields for register TXOICR */

/* Field RSVD_TXOICR definitions */
#define SPIS_TXOICR__RSVD_TXOICR_POS                                                1
#define SPIS_TXOICR__RSVD_TXOICR_WIDTH                                              31
#define SPIS_TXOICR__RSVD_TXOICR_MASK                                               (0x7fffffff << SPIS_TXOICR__RSVD_TXOICR_POS)
#define SPIS_TXOICR__RSVD_TXOICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIS_TXOICR__RSVD_TXOICR_POS)
#define SPIS_TXOICR__RSVD_TXOICR_CLEAR                                              (~SPIS_TXOICR__RSVD_TXOICR_MASK)
#define SPIS_TXOICR__RSVD_TXOICR_RESET                                              0x0

/* Field TXOICR definitions */
#define SPIS_TXOICR__TXOICR_POS                                                     0
#define SPIS_TXOICR__TXOICR_WIDTH                                                   1
#define SPIS_TXOICR__TXOICR_MASK                                                    (0x1 << SPIS_TXOICR__TXOICR_POS)
#define SPIS_TXOICR__TXOICR_SET(x)                                                  (((x) & 0x1 ) << SPIS_TXOICR__TXOICR_POS)
#define SPIS_TXOICR__TXOICR_CLEAR                                                   (~SPIS_TXOICR__TXOICR_MASK)
#define SPIS_TXOICR__TXOICR_RESET                                                   0x0

/* Register RXOICR */
#define SPIS_RXOICR_OFFSET                                                          0x3c
#define SPIS_RXOICR_SIZE                                                            32
#define SPIS_RXOICR_RESET                                                           0x0

/* Fields for register RXOICR */

/* Field RSVD_RXOICR definitions */
#define SPIS_RXOICR__RSVD_RXOICR_POS                                                1
#define SPIS_RXOICR__RSVD_RXOICR_WIDTH                                              31
#define SPIS_RXOICR__RSVD_RXOICR_MASK                                               (0x7fffffff << SPIS_RXOICR__RSVD_RXOICR_POS)
#define SPIS_RXOICR__RSVD_RXOICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIS_RXOICR__RSVD_RXOICR_POS)
#define SPIS_RXOICR__RSVD_RXOICR_CLEAR                                              (~SPIS_RXOICR__RSVD_RXOICR_MASK)
#define SPIS_RXOICR__RSVD_RXOICR_RESET                                              0x0

/* Field RXOICR definitions */
#define SPIS_RXOICR__RXOICR_POS                                                     0
#define SPIS_RXOICR__RXOICR_WIDTH                                                   1
#define SPIS_RXOICR__RXOICR_MASK                                                    (0x1 << SPIS_RXOICR__RXOICR_POS)
#define SPIS_RXOICR__RXOICR_SET(x)                                                  (((x) & 0x1 ) << SPIS_RXOICR__RXOICR_POS)
#define SPIS_RXOICR__RXOICR_CLEAR                                                   (~SPIS_RXOICR__RXOICR_MASK)
#define SPIS_RXOICR__RXOICR_RESET                                                   0x0

/* Register RXUICR */
#define SPIS_RXUICR_OFFSET                                                          0x40
#define SPIS_RXUICR_SIZE                                                            32
#define SPIS_RXUICR_RESET                                                           0x0

/* Fields for register RXUICR */

/* Field RSVD_RXUICR definitions */
#define SPIS_RXUICR__RSVD_RXUICR_POS                                                1
#define SPIS_RXUICR__RSVD_RXUICR_WIDTH                                              31
#define SPIS_RXUICR__RSVD_RXUICR_MASK                                               (0x7fffffff << SPIS_RXUICR__RSVD_RXUICR_POS)
#define SPIS_RXUICR__RSVD_RXUICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIS_RXUICR__RSVD_RXUICR_POS)
#define SPIS_RXUICR__RSVD_RXUICR_CLEAR                                              (~SPIS_RXUICR__RSVD_RXUICR_MASK)
#define SPIS_RXUICR__RSVD_RXUICR_RESET                                              0x0

/* Field RXUICR definitions */
#define SPIS_RXUICR__RXUICR_POS                                                     0
#define SPIS_RXUICR__RXUICR_WIDTH                                                   1
#define SPIS_RXUICR__RXUICR_MASK                                                    (0x1 << SPIS_RXUICR__RXUICR_POS)
#define SPIS_RXUICR__RXUICR_SET(x)                                                  (((x) & 0x1 ) << SPIS_RXUICR__RXUICR_POS)
#define SPIS_RXUICR__RXUICR_CLEAR                                                   (~SPIS_RXUICR__RXUICR_MASK)
#define SPIS_RXUICR__RXUICR_RESET                                                   0x0

/* Register MSTICR */
#define SPIS_MSTICR_OFFSET                                                          0x44
#define SPIS_MSTICR_SIZE                                                            32
#define SPIS_MSTICR_RESET                                                           0x0

/* Fields for register MSTICR */

/* Field RSVD_MSTICR definitions */
#define SPIS_MSTICR__RSVD_MSTICR_POS                                                1
#define SPIS_MSTICR__RSVD_MSTICR_WIDTH                                              31
#define SPIS_MSTICR__RSVD_MSTICR_MASK                                               (0x7fffffff << SPIS_MSTICR__RSVD_MSTICR_POS)
#define SPIS_MSTICR__RSVD_MSTICR_SET(x)                                             (((x) & 0x7fffffff ) << SPIS_MSTICR__RSVD_MSTICR_POS)
#define SPIS_MSTICR__RSVD_MSTICR_CLEAR                                              (~SPIS_MSTICR__RSVD_MSTICR_MASK)
#define SPIS_MSTICR__RSVD_MSTICR_RESET                                              0x0

/* Field MSTICR definitions */
#define SPIS_MSTICR__MSTICR_POS                                                     0
#define SPIS_MSTICR__MSTICR_WIDTH                                                   1
#define SPIS_MSTICR__MSTICR_MASK                                                    (0x1 << SPIS_MSTICR__MSTICR_POS)
#define SPIS_MSTICR__MSTICR_SET(x)                                                  (((x) & 0x1 ) << SPIS_MSTICR__MSTICR_POS)
#define SPIS_MSTICR__MSTICR_CLEAR                                                   (~SPIS_MSTICR__MSTICR_MASK)
#define SPIS_MSTICR__MSTICR_RESET                                                   0x0

/* Register ICR */
#define SPIS_ICR_OFFSET                                                             0x48
#define SPIS_ICR_SIZE                                                               32
#define SPIS_ICR_RESET                                                              0x0

/* Fields for register ICR */

/* Field RSVD_ICR definitions */
#define SPIS_ICR__RSVD_ICR_POS                                                      1
#define SPIS_ICR__RSVD_ICR_WIDTH                                                    31
#define SPIS_ICR__RSVD_ICR_MASK                                                     (0x7fffffff << SPIS_ICR__RSVD_ICR_POS)
#define SPIS_ICR__RSVD_ICR_SET(x)                                                   (((x) & 0x7fffffff ) << SPIS_ICR__RSVD_ICR_POS)
#define SPIS_ICR__RSVD_ICR_CLEAR                                                    (~SPIS_ICR__RSVD_ICR_MASK)
#define SPIS_ICR__RSVD_ICR_RESET                                                    0x0

/* Field ICR definitions */
#define SPIS_ICR__ICR_POS                                                           0
#define SPIS_ICR__ICR_WIDTH                                                         1
#define SPIS_ICR__ICR_MASK                                                          (0x1 << SPIS_ICR__ICR_POS)
#define SPIS_ICR__ICR_SET(x)                                                        (((x) & 0x1 ) << SPIS_ICR__ICR_POS)
#define SPIS_ICR__ICR_CLEAR                                                         (~SPIS_ICR__ICR_MASK)
#define SPIS_ICR__ICR_RESET                                                         0x0

/* Register DMACR */
#define SPIS_DMACR_OFFSET                                                           0x4c
#define SPIS_DMACR_SIZE                                                             32
#define SPIS_DMACR_RESET                                                            0x0

/* Fields for register DMACR */

/* Field RSVD_DMACR definitions */
#define SPIS_DMACR__RSVD_DMACR_POS                                                  2
#define SPIS_DMACR__RSVD_DMACR_WIDTH                                                30
#define SPIS_DMACR__RSVD_DMACR_MASK                                                 (0x3fffffff << SPIS_DMACR__RSVD_DMACR_POS)
#define SPIS_DMACR__RSVD_DMACR_SET(x)                                               (((x) & 0x3fffffff ) << SPIS_DMACR__RSVD_DMACR_POS)
#define SPIS_DMACR__RSVD_DMACR_CLEAR                                                (~SPIS_DMACR__RSVD_DMACR_MASK)
#define SPIS_DMACR__RSVD_DMACR_RESET                                                0x0

/* Field TDMAE definitions */
#define SPIS_DMACR__TDMAE_POS                                                       1
#define SPIS_DMACR__TDMAE_WIDTH                                                     1
#define SPIS_DMACR__TDMAE_MASK                                                      (0x1 << SPIS_DMACR__TDMAE_POS)
#define SPIS_DMACR__TDMAE_SET(x)                                                    (((x) & 0x1 ) << SPIS_DMACR__TDMAE_POS)
#define SPIS_DMACR__TDMAE_CLEAR                                                     (~SPIS_DMACR__TDMAE_MASK)
#define SPIS_DMACR__TDMAE_RESET                                                     0x0

/* Field RDMAE definitions */
#define SPIS_DMACR__RDMAE_POS                                                       0
#define SPIS_DMACR__RDMAE_WIDTH                                                     1
#define SPIS_DMACR__RDMAE_MASK                                                      (0x1 << SPIS_DMACR__RDMAE_POS)
#define SPIS_DMACR__RDMAE_SET(x)                                                    (((x) & 0x1 ) << SPIS_DMACR__RDMAE_POS)
#define SPIS_DMACR__RDMAE_CLEAR                                                     (~SPIS_DMACR__RDMAE_MASK)
#define SPIS_DMACR__RDMAE_RESET                                                     0x0

/* Register DMATDLR */
#define SPIS_DMATDLR_OFFSET                                                         0x50
#define SPIS_DMATDLR_SIZE                                                           32
#define SPIS_DMATDLR_RESET                                                          0x0

/* Fields for register DMATDLR */

/* Field RSVD_DMATDLR definitions */
#define SPIS_DMATDLR__RSVD_DMATDLR_POS                                              5
#define SPIS_DMATDLR__RSVD_DMATDLR_WIDTH                                            27
#define SPIS_DMATDLR__RSVD_DMATDLR_MASK                                             (0x7ffffff << SPIS_DMATDLR__RSVD_DMATDLR_POS)
#define SPIS_DMATDLR__RSVD_DMATDLR_SET(x)                                           (((x) & 0x7ffffff ) << SPIS_DMATDLR__RSVD_DMATDLR_POS)
#define SPIS_DMATDLR__RSVD_DMATDLR_CLEAR                                            (~SPIS_DMATDLR__RSVD_DMATDLR_MASK)
#define SPIS_DMATDLR__RSVD_DMATDLR_RESET                                            0x0

/* Field DMATDL definitions */
#define SPIS_DMATDLR__DMATDL_POS                                                    0
#define SPIS_DMATDLR__DMATDL_WIDTH                                                  5
#define SPIS_DMATDLR__DMATDL_MASK                                                   (0x1f << SPIS_DMATDLR__DMATDL_POS)
#define SPIS_DMATDLR__DMATDL_SET(x)                                                 (((x) & 0x1f ) << SPIS_DMATDLR__DMATDL_POS)
#define SPIS_DMATDLR__DMATDL_CLEAR                                                  (~SPIS_DMATDLR__DMATDL_MASK)
#define SPIS_DMATDLR__DMATDL_RESET                                                  0x0

/* Register DMARDLR */
#define SPIS_DMARDLR_OFFSET                                                         0x54
#define SPIS_DMARDLR_SIZE                                                           32
#define SPIS_DMARDLR_RESET                                                          0x0

/* Fields for register DMARDLR */

/* Field RSVD_DMARDLR definitions */
#define SPIS_DMARDLR__RSVD_DMARDLR_POS                                              5
#define SPIS_DMARDLR__RSVD_DMARDLR_WIDTH                                            27
#define SPIS_DMARDLR__RSVD_DMARDLR_MASK                                             (0x7ffffff << SPIS_DMARDLR__RSVD_DMARDLR_POS)
#define SPIS_DMARDLR__RSVD_DMARDLR_SET(x)                                           (((x) & 0x7ffffff ) << SPIS_DMARDLR__RSVD_DMARDLR_POS)
#define SPIS_DMARDLR__RSVD_DMARDLR_CLEAR                                            (~SPIS_DMARDLR__RSVD_DMARDLR_MASK)
#define SPIS_DMARDLR__RSVD_DMARDLR_RESET                                            0x0

/* Field DMARDL definitions */
#define SPIS_DMARDLR__DMARDL_POS                                                    0
#define SPIS_DMARDLR__DMARDL_WIDTH                                                  5
#define SPIS_DMARDLR__DMARDL_MASK                                                   (0x1f << SPIS_DMARDLR__DMARDL_POS)
#define SPIS_DMARDLR__DMARDL_SET(x)                                                 (((x) & 0x1f ) << SPIS_DMARDLR__DMARDL_POS)
#define SPIS_DMARDLR__DMARDL_CLEAR                                                  (~SPIS_DMARDLR__DMARDL_MASK)
#define SPIS_DMARDLR__DMARDL_RESET                                                  0x0

/* Register IDR */
#define SPIS_IDR_OFFSET                                                             0x58
#define SPIS_IDR_SIZE                                                               32
#define SPIS_IDR_RESET                                                              0xffffffff

/* Fields for register IDR */

/* Field IDCODE definitions */
#define SPIS_IDR__IDCODE_POS                                                        0
#define SPIS_IDR__IDCODE_WIDTH                                                      32
#define SPIS_IDR__IDCODE_MASK                                                       (0xffffffff << SPIS_IDR__IDCODE_POS)
#define SPIS_IDR__IDCODE_SET(x)                                                     (((x) & 0xffffffff ) << SPIS_IDR__IDCODE_POS)
#define SPIS_IDR__IDCODE_CLEAR                                                      (~SPIS_IDR__IDCODE_MASK)
#define SPIS_IDR__IDCODE_RESET                                                      0xffffffff

/* Register SSI_VERSION_ID */
#define SPIS_SSI_VERSION_ID_OFFSET                                                  0x5c
#define SPIS_SSI_VERSION_ID_SIZE                                                    32
#define SPIS_SSI_VERSION_ID_RESET                                                   0x3430332a

/* Fields for register SSI_VERSION_ID */

/* Field SSI_COMP_VERSION definitions */
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_POS                                   0
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_WIDTH                                 32
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_MASK                                  (0xffffffff << SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_SET(x)                                (((x) & 0xffffffff ) << SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_CLEAR                                 (~SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_MASK)
#define SPIS_SSI_VERSION_ID__SSI_COMP_VERSION_RESET                                 0x3430332a

/* Register DR0 */
#define SPIS_DR0_OFFSET                                                             0x60
#define SPIS_DR0_SIZE                                                               32
#define SPIS_DR0_RESET                                                              0x0

/* Fields for register DR0 */

/* Field DR definitions */
#define SPIS_DR0__DR_POS                                                            0
#define SPIS_DR0__DR_WIDTH                                                          32
#define SPIS_DR0__DR_MASK                                                           (0xffffffff << SPIS_DR0__DR_POS)
#define SPIS_DR0__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR0__DR_POS)
#define SPIS_DR0__DR_CLEAR                                                          (~SPIS_DR0__DR_MASK)
#define SPIS_DR0__DR_RESET                                                          0x0

/* Register DR1 */
#define SPIS_DR1_OFFSET                                                             0x64
#define SPIS_DR1_SIZE                                                               32
#define SPIS_DR1_RESET                                                              0x0

/* Fields for register DR1 */

/* Field DR definitions */
#define SPIS_DR1__DR_POS                                                            0
#define SPIS_DR1__DR_WIDTH                                                          32
#define SPIS_DR1__DR_MASK                                                           (0xffffffff << SPIS_DR1__DR_POS)
#define SPIS_DR1__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR1__DR_POS)
#define SPIS_DR1__DR_CLEAR                                                          (~SPIS_DR1__DR_MASK)
#define SPIS_DR1__DR_RESET                                                          0x0

/* Register DR2 */
#define SPIS_DR2_OFFSET                                                             0x68
#define SPIS_DR2_SIZE                                                               32
#define SPIS_DR2_RESET                                                              0x0

/* Fields for register DR2 */

/* Field DR definitions */
#define SPIS_DR2__DR_POS                                                            0
#define SPIS_DR2__DR_WIDTH                                                          32
#define SPIS_DR2__DR_MASK                                                           (0xffffffff << SPIS_DR2__DR_POS)
#define SPIS_DR2__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR2__DR_POS)
#define SPIS_DR2__DR_CLEAR                                                          (~SPIS_DR2__DR_MASK)
#define SPIS_DR2__DR_RESET                                                          0x0

/* Register DR3 */
#define SPIS_DR3_OFFSET                                                             0x6c
#define SPIS_DR3_SIZE                                                               32
#define SPIS_DR3_RESET                                                              0x0

/* Fields for register DR3 */

/* Field DR definitions */
#define SPIS_DR3__DR_POS                                                            0
#define SPIS_DR3__DR_WIDTH                                                          32
#define SPIS_DR3__DR_MASK                                                           (0xffffffff << SPIS_DR3__DR_POS)
#define SPIS_DR3__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR3__DR_POS)
#define SPIS_DR3__DR_CLEAR                                                          (~SPIS_DR3__DR_MASK)
#define SPIS_DR3__DR_RESET                                                          0x0

/* Register DR4 */
#define SPIS_DR4_OFFSET                                                             0x70
#define SPIS_DR4_SIZE                                                               32
#define SPIS_DR4_RESET                                                              0x0

/* Fields for register DR4 */

/* Field DR definitions */
#define SPIS_DR4__DR_POS                                                            0
#define SPIS_DR4__DR_WIDTH                                                          32
#define SPIS_DR4__DR_MASK                                                           (0xffffffff << SPIS_DR4__DR_POS)
#define SPIS_DR4__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR4__DR_POS)
#define SPIS_DR4__DR_CLEAR                                                          (~SPIS_DR4__DR_MASK)
#define SPIS_DR4__DR_RESET                                                          0x0

/* Register DR5 */
#define SPIS_DR5_OFFSET                                                             0x74
#define SPIS_DR5_SIZE                                                               32
#define SPIS_DR5_RESET                                                              0x0

/* Fields for register DR5 */

/* Field DR definitions */
#define SPIS_DR5__DR_POS                                                            0
#define SPIS_DR5__DR_WIDTH                                                          32
#define SPIS_DR5__DR_MASK                                                           (0xffffffff << SPIS_DR5__DR_POS)
#define SPIS_DR5__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR5__DR_POS)
#define SPIS_DR5__DR_CLEAR                                                          (~SPIS_DR5__DR_MASK)
#define SPIS_DR5__DR_RESET                                                          0x0

/* Register DR6 */
#define SPIS_DR6_OFFSET                                                             0x78
#define SPIS_DR6_SIZE                                                               32
#define SPIS_DR6_RESET                                                              0x0

/* Fields for register DR6 */

/* Field DR definitions */
#define SPIS_DR6__DR_POS                                                            0
#define SPIS_DR6__DR_WIDTH                                                          32
#define SPIS_DR6__DR_MASK                                                           (0xffffffff << SPIS_DR6__DR_POS)
#define SPIS_DR6__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR6__DR_POS)
#define SPIS_DR6__DR_CLEAR                                                          (~SPIS_DR6__DR_MASK)
#define SPIS_DR6__DR_RESET                                                          0x0

/* Register DR7 */
#define SPIS_DR7_OFFSET                                                             0x7c
#define SPIS_DR7_SIZE                                                               32
#define SPIS_DR7_RESET                                                              0x0

/* Fields for register DR7 */

/* Field DR definitions */
#define SPIS_DR7__DR_POS                                                            0
#define SPIS_DR7__DR_WIDTH                                                          32
#define SPIS_DR7__DR_MASK                                                           (0xffffffff << SPIS_DR7__DR_POS)
#define SPIS_DR7__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR7__DR_POS)
#define SPIS_DR7__DR_CLEAR                                                          (~SPIS_DR7__DR_MASK)
#define SPIS_DR7__DR_RESET                                                          0x0

/* Register DR8 */
#define SPIS_DR8_OFFSET                                                             0x80
#define SPIS_DR8_SIZE                                                               32
#define SPIS_DR8_RESET                                                              0x0

/* Fields for register DR8 */

/* Field DR definitions */
#define SPIS_DR8__DR_POS                                                            0
#define SPIS_DR8__DR_WIDTH                                                          32
#define SPIS_DR8__DR_MASK                                                           (0xffffffff << SPIS_DR8__DR_POS)
#define SPIS_DR8__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR8__DR_POS)
#define SPIS_DR8__DR_CLEAR                                                          (~SPIS_DR8__DR_MASK)
#define SPIS_DR8__DR_RESET                                                          0x0

/* Register DR9 */
#define SPIS_DR9_OFFSET                                                             0x84
#define SPIS_DR9_SIZE                                                               32
#define SPIS_DR9_RESET                                                              0x0

/* Fields for register DR9 */

/* Field DR definitions */
#define SPIS_DR9__DR_POS                                                            0
#define SPIS_DR9__DR_WIDTH                                                          32
#define SPIS_DR9__DR_MASK                                                           (0xffffffff << SPIS_DR9__DR_POS)
#define SPIS_DR9__DR_SET(x)                                                         (((x) & 0xffffffff ) << SPIS_DR9__DR_POS)
#define SPIS_DR9__DR_CLEAR                                                          (~SPIS_DR9__DR_MASK)
#define SPIS_DR9__DR_RESET                                                          0x0

/* Register DR10 */
#define SPIS_DR10_OFFSET                                                            0x88
#define SPIS_DR10_SIZE                                                              32
#define SPIS_DR10_RESET                                                             0x0

/* Fields for register DR10 */

/* Field DR definitions */
#define SPIS_DR10__DR_POS                                                           0
#define SPIS_DR10__DR_WIDTH                                                         32
#define SPIS_DR10__DR_MASK                                                          (0xffffffff << SPIS_DR10__DR_POS)
#define SPIS_DR10__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR10__DR_POS)
#define SPIS_DR10__DR_CLEAR                                                         (~SPIS_DR10__DR_MASK)
#define SPIS_DR10__DR_RESET                                                         0x0

/* Register DR11 */
#define SPIS_DR11_OFFSET                                                            0x8c
#define SPIS_DR11_SIZE                                                              32
#define SPIS_DR11_RESET                                                             0x0

/* Fields for register DR11 */

/* Field DR definitions */
#define SPIS_DR11__DR_POS                                                           0
#define SPIS_DR11__DR_WIDTH                                                         32
#define SPIS_DR11__DR_MASK                                                          (0xffffffff << SPIS_DR11__DR_POS)
#define SPIS_DR11__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR11__DR_POS)
#define SPIS_DR11__DR_CLEAR                                                         (~SPIS_DR11__DR_MASK)
#define SPIS_DR11__DR_RESET                                                         0x0

/* Register DR12 */
#define SPIS_DR12_OFFSET                                                            0x90
#define SPIS_DR12_SIZE                                                              32
#define SPIS_DR12_RESET                                                             0x0

/* Fields for register DR12 */

/* Field DR definitions */
#define SPIS_DR12__DR_POS                                                           0
#define SPIS_DR12__DR_WIDTH                                                         32
#define SPIS_DR12__DR_MASK                                                          (0xffffffff << SPIS_DR12__DR_POS)
#define SPIS_DR12__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR12__DR_POS)
#define SPIS_DR12__DR_CLEAR                                                         (~SPIS_DR12__DR_MASK)
#define SPIS_DR12__DR_RESET                                                         0x0

/* Register DR13 */
#define SPIS_DR13_OFFSET                                                            0x94
#define SPIS_DR13_SIZE                                                              32
#define SPIS_DR13_RESET                                                             0x0

/* Fields for register DR13 */

/* Field DR definitions */
#define SPIS_DR13__DR_POS                                                           0
#define SPIS_DR13__DR_WIDTH                                                         32
#define SPIS_DR13__DR_MASK                                                          (0xffffffff << SPIS_DR13__DR_POS)
#define SPIS_DR13__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR13__DR_POS)
#define SPIS_DR13__DR_CLEAR                                                         (~SPIS_DR13__DR_MASK)
#define SPIS_DR13__DR_RESET                                                         0x0

/* Register DR14 */
#define SPIS_DR14_OFFSET                                                            0x98
#define SPIS_DR14_SIZE                                                              32
#define SPIS_DR14_RESET                                                             0x0

/* Fields for register DR14 */

/* Field DR definitions */
#define SPIS_DR14__DR_POS                                                           0
#define SPIS_DR14__DR_WIDTH                                                         32
#define SPIS_DR14__DR_MASK                                                          (0xffffffff << SPIS_DR14__DR_POS)
#define SPIS_DR14__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR14__DR_POS)
#define SPIS_DR14__DR_CLEAR                                                         (~SPIS_DR14__DR_MASK)
#define SPIS_DR14__DR_RESET                                                         0x0

/* Register DR15 */
#define SPIS_DR15_OFFSET                                                            0x9c
#define SPIS_DR15_SIZE                                                              32
#define SPIS_DR15_RESET                                                             0x0

/* Fields for register DR15 */

/* Field DR definitions */
#define SPIS_DR15__DR_POS                                                           0
#define SPIS_DR15__DR_WIDTH                                                         32
#define SPIS_DR15__DR_MASK                                                          (0xffffffff << SPIS_DR15__DR_POS)
#define SPIS_DR15__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR15__DR_POS)
#define SPIS_DR15__DR_CLEAR                                                         (~SPIS_DR15__DR_MASK)
#define SPIS_DR15__DR_RESET                                                         0x0

/* Register DR16 */
#define SPIS_DR16_OFFSET                                                            0xa0
#define SPIS_DR16_SIZE                                                              32
#define SPIS_DR16_RESET                                                             0x0

/* Fields for register DR16 */

/* Field DR definitions */
#define SPIS_DR16__DR_POS                                                           0
#define SPIS_DR16__DR_WIDTH                                                         32
#define SPIS_DR16__DR_MASK                                                          (0xffffffff << SPIS_DR16__DR_POS)
#define SPIS_DR16__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR16__DR_POS)
#define SPIS_DR16__DR_CLEAR                                                         (~SPIS_DR16__DR_MASK)
#define SPIS_DR16__DR_RESET                                                         0x0

/* Register DR17 */
#define SPIS_DR17_OFFSET                                                            0xa4
#define SPIS_DR17_SIZE                                                              32
#define SPIS_DR17_RESET                                                             0x0

/* Fields for register DR17 */

/* Field DR definitions */
#define SPIS_DR17__DR_POS                                                           0
#define SPIS_DR17__DR_WIDTH                                                         32
#define SPIS_DR17__DR_MASK                                                          (0xffffffff << SPIS_DR17__DR_POS)
#define SPIS_DR17__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR17__DR_POS)
#define SPIS_DR17__DR_CLEAR                                                         (~SPIS_DR17__DR_MASK)
#define SPIS_DR17__DR_RESET                                                         0x0

/* Register DR18 */
#define SPIS_DR18_OFFSET                                                            0xa8
#define SPIS_DR18_SIZE                                                              32
#define SPIS_DR18_RESET                                                             0x0

/* Fields for register DR18 */

/* Field DR definitions */
#define SPIS_DR18__DR_POS                                                           0
#define SPIS_DR18__DR_WIDTH                                                         32
#define SPIS_DR18__DR_MASK                                                          (0xffffffff << SPIS_DR18__DR_POS)
#define SPIS_DR18__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR18__DR_POS)
#define SPIS_DR18__DR_CLEAR                                                         (~SPIS_DR18__DR_MASK)
#define SPIS_DR18__DR_RESET                                                         0x0

/* Register DR19 */
#define SPIS_DR19_OFFSET                                                            0xac
#define SPIS_DR19_SIZE                                                              32
#define SPIS_DR19_RESET                                                             0x0

/* Fields for register DR19 */

/* Field DR definitions */
#define SPIS_DR19__DR_POS                                                           0
#define SPIS_DR19__DR_WIDTH                                                         32
#define SPIS_DR19__DR_MASK                                                          (0xffffffff << SPIS_DR19__DR_POS)
#define SPIS_DR19__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR19__DR_POS)
#define SPIS_DR19__DR_CLEAR                                                         (~SPIS_DR19__DR_MASK)
#define SPIS_DR19__DR_RESET                                                         0x0

/* Register DR20 */
#define SPIS_DR20_OFFSET                                                            0xb0
#define SPIS_DR20_SIZE                                                              32
#define SPIS_DR20_RESET                                                             0x0

/* Fields for register DR20 */

/* Field DR definitions */
#define SPIS_DR20__DR_POS                                                           0
#define SPIS_DR20__DR_WIDTH                                                         32
#define SPIS_DR20__DR_MASK                                                          (0xffffffff << SPIS_DR20__DR_POS)
#define SPIS_DR20__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR20__DR_POS)
#define SPIS_DR20__DR_CLEAR                                                         (~SPIS_DR20__DR_MASK)
#define SPIS_DR20__DR_RESET                                                         0x0

/* Register DR21 */
#define SPIS_DR21_OFFSET                                                            0xb4
#define SPIS_DR21_SIZE                                                              32
#define SPIS_DR21_RESET                                                             0x0

/* Fields for register DR21 */

/* Field DR definitions */
#define SPIS_DR21__DR_POS                                                           0
#define SPIS_DR21__DR_WIDTH                                                         32
#define SPIS_DR21__DR_MASK                                                          (0xffffffff << SPIS_DR21__DR_POS)
#define SPIS_DR21__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR21__DR_POS)
#define SPIS_DR21__DR_CLEAR                                                         (~SPIS_DR21__DR_MASK)
#define SPIS_DR21__DR_RESET                                                         0x0

/* Register DR22 */
#define SPIS_DR22_OFFSET                                                            0xb8
#define SPIS_DR22_SIZE                                                              32
#define SPIS_DR22_RESET                                                             0x0

/* Fields for register DR22 */

/* Field DR definitions */
#define SPIS_DR22__DR_POS                                                           0
#define SPIS_DR22__DR_WIDTH                                                         32
#define SPIS_DR22__DR_MASK                                                          (0xffffffff << SPIS_DR22__DR_POS)
#define SPIS_DR22__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR22__DR_POS)
#define SPIS_DR22__DR_CLEAR                                                         (~SPIS_DR22__DR_MASK)
#define SPIS_DR22__DR_RESET                                                         0x0

/* Register DR23 */
#define SPIS_DR23_OFFSET                                                            0xbc
#define SPIS_DR23_SIZE                                                              32
#define SPIS_DR23_RESET                                                             0x0

/* Fields for register DR23 */

/* Field DR definitions */
#define SPIS_DR23__DR_POS                                                           0
#define SPIS_DR23__DR_WIDTH                                                         32
#define SPIS_DR23__DR_MASK                                                          (0xffffffff << SPIS_DR23__DR_POS)
#define SPIS_DR23__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR23__DR_POS)
#define SPIS_DR23__DR_CLEAR                                                         (~SPIS_DR23__DR_MASK)
#define SPIS_DR23__DR_RESET                                                         0x0

/* Register DR24 */
#define SPIS_DR24_OFFSET                                                            0xc0
#define SPIS_DR24_SIZE                                                              32
#define SPIS_DR24_RESET                                                             0x0

/* Fields for register DR24 */

/* Field DR definitions */
#define SPIS_DR24__DR_POS                                                           0
#define SPIS_DR24__DR_WIDTH                                                         32
#define SPIS_DR24__DR_MASK                                                          (0xffffffff << SPIS_DR24__DR_POS)
#define SPIS_DR24__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR24__DR_POS)
#define SPIS_DR24__DR_CLEAR                                                         (~SPIS_DR24__DR_MASK)
#define SPIS_DR24__DR_RESET                                                         0x0

/* Register DR25 */
#define SPIS_DR25_OFFSET                                                            0xc4
#define SPIS_DR25_SIZE                                                              32
#define SPIS_DR25_RESET                                                             0x0

/* Fields for register DR25 */

/* Field DR definitions */
#define SPIS_DR25__DR_POS                                                           0
#define SPIS_DR25__DR_WIDTH                                                         32
#define SPIS_DR25__DR_MASK                                                          (0xffffffff << SPIS_DR25__DR_POS)
#define SPIS_DR25__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR25__DR_POS)
#define SPIS_DR25__DR_CLEAR                                                         (~SPIS_DR25__DR_MASK)
#define SPIS_DR25__DR_RESET                                                         0x0

/* Register DR26 */
#define SPIS_DR26_OFFSET                                                            0xc8
#define SPIS_DR26_SIZE                                                              32
#define SPIS_DR26_RESET                                                             0x0

/* Fields for register DR26 */

/* Field DR definitions */
#define SPIS_DR26__DR_POS                                                           0
#define SPIS_DR26__DR_WIDTH                                                         32
#define SPIS_DR26__DR_MASK                                                          (0xffffffff << SPIS_DR26__DR_POS)
#define SPIS_DR26__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR26__DR_POS)
#define SPIS_DR26__DR_CLEAR                                                         (~SPIS_DR26__DR_MASK)
#define SPIS_DR26__DR_RESET                                                         0x0

/* Register DR27 */
#define SPIS_DR27_OFFSET                                                            0xcc
#define SPIS_DR27_SIZE                                                              32
#define SPIS_DR27_RESET                                                             0x0

/* Fields for register DR27 */

/* Field DR definitions */
#define SPIS_DR27__DR_POS                                                           0
#define SPIS_DR27__DR_WIDTH                                                         32
#define SPIS_DR27__DR_MASK                                                          (0xffffffff << SPIS_DR27__DR_POS)
#define SPIS_DR27__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR27__DR_POS)
#define SPIS_DR27__DR_CLEAR                                                         (~SPIS_DR27__DR_MASK)
#define SPIS_DR27__DR_RESET                                                         0x0

/* Register DR28 */
#define SPIS_DR28_OFFSET                                                            0xd0
#define SPIS_DR28_SIZE                                                              32
#define SPIS_DR28_RESET                                                             0x0

/* Fields for register DR28 */

/* Field DR definitions */
#define SPIS_DR28__DR_POS                                                           0
#define SPIS_DR28__DR_WIDTH                                                         32
#define SPIS_DR28__DR_MASK                                                          (0xffffffff << SPIS_DR28__DR_POS)
#define SPIS_DR28__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR28__DR_POS)
#define SPIS_DR28__DR_CLEAR                                                         (~SPIS_DR28__DR_MASK)
#define SPIS_DR28__DR_RESET                                                         0x0

/* Register DR29 */
#define SPIS_DR29_OFFSET                                                            0xd4
#define SPIS_DR29_SIZE                                                              32
#define SPIS_DR29_RESET                                                             0x0

/* Fields for register DR29 */

/* Field DR definitions */
#define SPIS_DR29__DR_POS                                                           0
#define SPIS_DR29__DR_WIDTH                                                         32
#define SPIS_DR29__DR_MASK                                                          (0xffffffff << SPIS_DR29__DR_POS)
#define SPIS_DR29__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR29__DR_POS)
#define SPIS_DR29__DR_CLEAR                                                         (~SPIS_DR29__DR_MASK)
#define SPIS_DR29__DR_RESET                                                         0x0

/* Register DR30 */
#define SPIS_DR30_OFFSET                                                            0xd8
#define SPIS_DR30_SIZE                                                              32
#define SPIS_DR30_RESET                                                             0x0

/* Fields for register DR30 */

/* Field DR definitions */
#define SPIS_DR30__DR_POS                                                           0
#define SPIS_DR30__DR_WIDTH                                                         32
#define SPIS_DR30__DR_MASK                                                          (0xffffffff << SPIS_DR30__DR_POS)
#define SPIS_DR30__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR30__DR_POS)
#define SPIS_DR30__DR_CLEAR                                                         (~SPIS_DR30__DR_MASK)
#define SPIS_DR30__DR_RESET                                                         0x0

/* Register DR31 */
#define SPIS_DR31_OFFSET                                                            0xdc
#define SPIS_DR31_SIZE                                                              32
#define SPIS_DR31_RESET                                                             0x0

/* Fields for register DR31 */

/* Field DR definitions */
#define SPIS_DR31__DR_POS                                                           0
#define SPIS_DR31__DR_WIDTH                                                         32
#define SPIS_DR31__DR_MASK                                                          (0xffffffff << SPIS_DR31__DR_POS)
#define SPIS_DR31__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR31__DR_POS)
#define SPIS_DR31__DR_CLEAR                                                         (~SPIS_DR31__DR_MASK)
#define SPIS_DR31__DR_RESET                                                         0x0

/* Register DR32 */
#define SPIS_DR32_OFFSET                                                            0xe0
#define SPIS_DR32_SIZE                                                              32
#define SPIS_DR32_RESET                                                             0x0

/* Fields for register DR32 */

/* Field DR definitions */
#define SPIS_DR32__DR_POS                                                           0
#define SPIS_DR32__DR_WIDTH                                                         32
#define SPIS_DR32__DR_MASK                                                          (0xffffffff << SPIS_DR32__DR_POS)
#define SPIS_DR32__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR32__DR_POS)
#define SPIS_DR32__DR_CLEAR                                                         (~SPIS_DR32__DR_MASK)
#define SPIS_DR32__DR_RESET                                                         0x0

/* Register DR33 */
#define SPIS_DR33_OFFSET                                                            0xe4
#define SPIS_DR33_SIZE                                                              32
#define SPIS_DR33_RESET                                                             0x0

/* Fields for register DR33 */

/* Field DR definitions */
#define SPIS_DR33__DR_POS                                                           0
#define SPIS_DR33__DR_WIDTH                                                         32
#define SPIS_DR33__DR_MASK                                                          (0xffffffff << SPIS_DR33__DR_POS)
#define SPIS_DR33__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR33__DR_POS)
#define SPIS_DR33__DR_CLEAR                                                         (~SPIS_DR33__DR_MASK)
#define SPIS_DR33__DR_RESET                                                         0x0

/* Register DR34 */
#define SPIS_DR34_OFFSET                                                            0xe8
#define SPIS_DR34_SIZE                                                              32
#define SPIS_DR34_RESET                                                             0x0

/* Fields for register DR34 */

/* Field DR definitions */
#define SPIS_DR34__DR_POS                                                           0
#define SPIS_DR34__DR_WIDTH                                                         32
#define SPIS_DR34__DR_MASK                                                          (0xffffffff << SPIS_DR34__DR_POS)
#define SPIS_DR34__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR34__DR_POS)
#define SPIS_DR34__DR_CLEAR                                                         (~SPIS_DR34__DR_MASK)
#define SPIS_DR34__DR_RESET                                                         0x0

/* Register DR35 */
#define SPIS_DR35_OFFSET                                                            0xec
#define SPIS_DR35_SIZE                                                              32
#define SPIS_DR35_RESET                                                             0x0

/* Fields for register DR35 */

/* Field DR definitions */
#define SPIS_DR35__DR_POS                                                           0
#define SPIS_DR35__DR_WIDTH                                                         32
#define SPIS_DR35__DR_MASK                                                          (0xffffffff << SPIS_DR35__DR_POS)
#define SPIS_DR35__DR_SET(x)                                                        (((x) & 0xffffffff ) << SPIS_DR35__DR_POS)
#define SPIS_DR35__DR_CLEAR                                                         (~SPIS_DR35__DR_MASK)
#define SPIS_DR35__DR_RESET                                                         0x0

/* Register RSVD */
#define SPIS_RSVD_OFFSET                                                            0xfc
#define SPIS_RSVD_SIZE                                                              32
#define SPIS_RSVD_RESET                                                             0x0

/* Fields for register RSVD */

/* Field RSVD definitions */
#define SPIS_RSVD__RSVD_POS                                                         0
#define SPIS_RSVD__RSVD_WIDTH                                                       32
#define SPIS_RSVD__RSVD_MASK                                                        (0xffffffff << SPIS_RSVD__RSVD_POS)
#define SPIS_RSVD__RSVD_SET(x)                                                      (((x) & 0xffffffff ) << SPIS_RSVD__RSVD_POS)
#define SPIS_RSVD__RSVD_CLEAR                                                       (~SPIS_RSVD__RSVD_MASK)
#define SPIS_RSVD__RSVD_RESET                                                       0x0


#ifdef __cplusplus
}
#endif

#endif // _SPIS_REGISTERS_H_
