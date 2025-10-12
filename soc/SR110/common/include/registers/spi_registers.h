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

#ifndef _SPI_REGISTERS_H_
#define _SPI_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
  SPI Register Structure Definition
  ----------------------------------------------------------------------------
  The following structure defines the complete register map of the spi
  block. The offsets listed in the comments correspond to the memory map.
----------------------------------------------------------------------------*/
#include "stdint.h"
#include "syna_device.h"

typedef struct {
    __IOM uint32_t CTRLR0;        /* 0x00 */
    __IOM uint32_t CTRLR1;        /* 0x04 (ignore in peripheral) */
    __IOM uint32_t SSIENR;        /* 0x08 */
    __IOM uint32_t MWCR;          /* 0x0C */
    __IOM uint32_t SER;           /* 0x10 (ignore in peripheral) */
    __IOM uint32_t BAUDR;         /* 0x14 (ignore in peripheral) */
    __IOM uint32_t TXFTLR;        /* 0x18 */
    __IOM uint32_t RXFTLR;        /* 0x1C */
    __IOM uint32_t TXFLR;         /* 0x20 */
    __IOM uint32_t RXFLR;         /* 0x24 */
    __IM uint32_t SR;             /* 0x28 */
    __IOM uint32_t IMR;           /* 0x2C */
    __IOM uint32_t ISR;           /* 0x30 */
    __IM uint32_t RISR;           /* 0x34 */
    __IM uint32_t TXOICR;         /* 0x38 */
    __IM uint32_t RXOICR;         /* 0x3C */
    __IM uint32_t RXUICR;         /* 0x40 */
    __IM uint32_t MSTICR;         /* 0x44 */
    __IOM uint32_t ICR;           /* 0x48 */
    __IOM uint32_t DMACR;         /* 0x4C */
    __IOM uint32_t DMATDLR;       /* 0x50 */
    __IOM uint32_t DMARDLR;       /* 0x54 */
    __IM uint32_t IDR;            /* 0x58 */
    __IM uint32_t SSI_VERSION_ID; /* 0x5C */
    __IOM uint32_t DR[36];        /* 0x60 to 0xEC */
    __IOM uint32_t RX_SAMPLE_DLY; /* 0xF0 */
    uint32_t RSVD[3];             /* 0xF4 - 0xFC to pad till 0xFC */
} SPI_REG_Type;

#define SPI_CTRLR0(base)           (((SPI_REG_Type *)(base))->CTRLR0)
#define SPI_CTRLR1(base)           (((SPI_REG_Type *)(base))->CTRLR1)
#define SPI_SSIENR(base)           (((SPI_REG_Type *)(base))->SSIENR)
#define SPI_MWCR(base)             (((SPI_REG_Type *)(base))->MWCR)
#define SPI_SER(base)              (((SPI_REG_Type *)(base))->SER)
#define SPI_BAUDR(base)            (((SPI_REG_Type *)(base))->BAUDR)
#define SPI_TXFTLR(base)           (((SPI_REG_Type *)(base))->TXFTLR)
#define SPI_RXFTLR(base)           (((SPI_REG_Type *)(base))->RXFTLR)
#define SPI_TXFLR(base)            (((SPI_REG_Type *)(base))->TXFLR)
#define SPI_RXFLR(base)            (((SPI_REG_Type *)(base))->RXFLR)
#define SPI_SR(base)               (((SPI_REG_Type *)(base))->SR)
#define SPI_IMR(base)              (((SPI_REG_Type *)(base))->IMR)
#define SPI_ISR(base)              (((SPI_REG_Type *)(base))->ISR)
#define SPI_RISR(base)             (((SPI_REG_Type *)(base))->RISR)
#define SPI_TXOICR(base)           (((SPI_REG_Type *)(base))->TXOICR)
#define SPI_RXOICR(base)           (((SPI_REG_Type *)(base))->RXOICR)
#define SPI_RXUICR(base)           (((SPI_REG_Type *)(base))->RXUICR)
#define SPI_MSTICR(base)           (((SPI_REG_Type *)(base))->MSTICR)
#define SPI_ICR(base)              (((SPI_REG_Type *)(base))->ICR)
#define SPI_DMACR(base)            (((SPI_REG_Type *)(base))->DMACR)
#define SPI_DMATDLR(base)          (((SPI_REG_Type *)(base))->DMATDLR)
#define SPI_DMARDLR(base)          (((SPI_REG_Type *)(base))->DMARDLR)
#define SPI_IDR(base)              (((SPI_REG_Type *)(base))->IDR)
#define SPI_VERSION(base)          (((SPI_REG_Type *)(base))->SSI_VERSION_ID)
#define SPI_DR(base, index)    (((SPI_REG_Type *)(base))->DR[(index)])
#define SPI_RX_SAMPLE_DLY(base)    (((SPI_REG_Type *)(base))->RX_SAMPLE_DLY)

/**
 * \addtogroup group_spi_macros
 * \{
 * \brief Macros for SPI driver
 */

/**
 * \defgroup group_spi_macros_status SPI Statuses
 * \brief Macros to check SPI status returned by \ref spi_get_status.
 * Each SPI status is encoded in a separate bit, therefore multiple bits
 * may be set to indicate the current status.
 *
 * \{
 */

/**
 * Set when SPI controller detects a data collision; cleared when read
 */
#define SPI_STATUS_MASTER_COLLISION                (SPI_SR__DCOL_MASK)

/**
 * Set if TX FIFO is empty when a transfer is started, cleared when read
 */
#define SPI_STATUS_TRANSMIT_ERROR                  (SPI_SR__RSVD_TXE_MASK)

/**
 * Set if RX FIFO is completely full
 */
#define SPI_STATUS_RX_FIFO_FULL                    (SPI_SR__RFF_MASK)

/**
 * Set when there is data in the RX FIFO
 */
#define SPI_STATUS_RECEIVE_FIFO_NOT_EMPTY          (SPI_SR__RFNE_MASK)

/**
 * Set when TX FIFO is Empty
 */
#define SPI_STATUS_TRANSMIT_FIFO_EMPTY             (SPI_SR__TFE_MASK)

/**
 * Set when the TX FIFO is not full
 */
#define SPI_STATUS_TRANSMIT_FIFO_NOT_FULL          (SPI_SR__TFNF_MASK)

/**
 * Set when an SPI transfer is in progress
 */
#define SPI_STATUS_BUSY                            (SPI_SR__BUSY_MASK)

/**
 * \} group_spi_macros_status
 */

/**
 * \defgroup group_spi_macros_interrupt_status SPI Interrupt Statuses
 * \brief Macros to set interrupt mask in \ref spi_set_interrupt_mask,
 * and get interrupt status in \ref spi_get_masked_interrupt_status,
 * and \ref spi_get_raw_interrupt_status.
 * Each SPI interrupt status is encoded in a separate bit, therefore multiple
 * bits may be set to indicate the current status.
 * \{
 */

/**
 * Set when a multi controller collision is detected; cleared by
 * \ref spi_master_clear_multi_master_interrupt or \ref spi_clear_interrupts
 */
#define SPI_INT_MASTER_COLLISION                   (SPI_IMR__MSTIM_MASK)

/**
 * Set when RX FIFO is at or above RX FIFO Level. RX FIFO level set by
 * \ref spi_set_rx_fifo_level
 */
#define SPI_INT_RX_FIFO_FULL                       (SPI_IMR__RXFIM_MASK)

/**
 * Set when a data frame is written into a completely full RX FIFO
 * cleared by \ref spi_clear_rx_fifo_overflow_interrupt or
 * \ref spi_clear_interrupts
 */
#define SPI_INT_RX_FIFO_OVERFLOW                   (SPI_IMR__RXOIM_MASK)

/**
 * Set when attempting to read from an empty RX FIFO
 * cleared by \ref spi_clear_rx_fifo_underflow_interrupt
 * or \ref spi_clear_interrupts
 */
#define SPI_INT_RX_FIFO_UNDERFLOW                  (SPI_IMR__RXUIM_MASK)

/**
 * Set when attempting to write to a full TX FIFO
 * cleared by \ref spi_clear_tx_fifo_overflow_interrupt
 * or \ref spi_clear_interrupts
 */
#define SPI_INT_TX_FIFO_OVERFLOW                   (SPI_IMR__TXOIM_MASK)

/**
 * Set when TX FIFO is empty
 */
#define SPI_INT_TX_FIFO_EMPTY                      (SPI_IMR__TXEIM_MASK)

/**
 * \} group_spi_macros_interrupt_status
 */

/**
 * \} group_spi_macros
 */

/* Register CTRLR0 */
#define SPI_CTRLR0_OFFSET                          0x0
#define SPI_CTRLR0_SIZE                            32
#define SPI_CTRLR0_RESET                           0x1070000

/* Fields for register CTRLR0 */

/* Field RSVD_CTRLR0 definitions */
#define SPI_CTRLR0__RSVD_CTRLR0_POS                26
#define SPI_CTRLR0__RSVD_CTRLR0_WIDTH              6
#define SPI_CTRLR0__RSVD_CTRLR0_MASK               (0x3f << SPI_CTRLR0__RSVD_CTRLR0_POS)
#define SPI_CTRLR0__RSVD_CTRLR0_SET(x)             (((x) & 0x3f) << SPI_CTRLR0__RSVD_CTRLR0_POS)
#define SPI_CTRLR0__RSVD_CTRLR0_CLEAR              (~SPI_CTRLR0__RSVD_CTRLR0_MASK)
#define SPI_CTRLR0__RSVD_CTRLR0_RESET              0x0

/* Field Rsvd definitions */
#define SPI_CTRLR0__Rsvd_POS                       25
#define SPI_CTRLR0__Rsvd_WIDTH                     1
#define SPI_CTRLR0__Rsvd_MASK                      (0x1 << SPI_CTRLR0__Rsvd_POS)
#define SPI_CTRLR0__Rsvd_SET(x)                    (((x) & 0x1) << SPI_CTRLR0__Rsvd_POS)
#define SPI_CTRLR0__Rsvd_CLEAR                     (~SPI_CTRLR0__Rsvd_MASK)
#define SPI_CTRLR0__Rsvd_RESET                     0x0

/* Field SSTE definitions */
#define SPI_CTRLR0__SSTE_POS                       24
#define SPI_CTRLR0__SSTE_WIDTH                     1
#define SPI_CTRLR0__SSTE_MASK                      (0x1 << SPI_CTRLR0__SSTE_POS)
#define SPI_CTRLR0__SSTE_SET(x)                    (((x) & 0x1) << SPI_CTRLR0__SSTE_POS)
#define SPI_CTRLR0__SSTE_CLEAR                     (~SPI_CTRLR0__SSTE_MASK)
#define SPI_CTRLR0__SSTE_RESET                     0x1

/* Field RSVD_CTRLR0_23 definitions */
#define SPI_CTRLR0__RSVD_CTRLR0_23_POS             23
#define SPI_CTRLR0__RSVD_CTRLR0_23_WIDTH           1
#define SPI_CTRLR0__RSVD_CTRLR0_23_MASK            (0x1 << SPI_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPI_CTRLR0__RSVD_CTRLR0_23_SET(x)          (((x) & 0x1) << SPI_CTRLR0__RSVD_CTRLR0_23_POS)
#define SPI_CTRLR0__RSVD_CTRLR0_23_CLEAR           (~SPI_CTRLR0__RSVD_CTRLR0_23_MASK)
#define SPI_CTRLR0__RSVD_CTRLR0_23_RESET           0x0

/* Field SPI_FRF definitions */
#define SPI_CTRLR0__SPI_FRF_POS                    21
#define SPI_CTRLR0__SPI_FRF_WIDTH                  2
#define SPI_CTRLR0__SPI_FRF_MASK                   (0x3 << SPI_CTRLR0__SPI_FRF_POS)
#define SPI_CTRLR0__SPI_FRF_SET(x)                 (((x) & 0x3) << SPI_CTRLR0__SPI_FRF_POS)
#define SPI_CTRLR0__SPI_FRF_CLEAR                  (~SPI_CTRLR0__SPI_FRF_MASK)
#define SPI_CTRLR0__SPI_FRF_RESET                  0x0

/* Field DFS_32 definitions */
#define SPI_CTRLR0__DFS_32_POS                     16
#define SPI_CTRLR0__DFS_32_WIDTH                   5
#define SPI_CTRLR0__DFS_32_MASK                    (0x1f << SPI_CTRLR0__DFS_32_POS)
#define SPI_CTRLR0__DFS_32_SET(x)                  (((x) & 0x1f) << SPI_CTRLR0__DFS_32_POS)
#define SPI_CTRLR0__DFS_32_CLEAR                   (~SPI_CTRLR0__DFS_32_MASK)
#define SPI_CTRLR0__DFS_32_RESET                   0x7

/* Field CFS definitions */
#define SPI_CTRLR0__CFS_POS                        12
#define SPI_CTRLR0__CFS_WIDTH                      4
#define SPI_CTRLR0__CFS_MASK                       (0xf << SPI_CTRLR0__CFS_POS)
#define SPI_CTRLR0__CFS_SET(x)                     (((x) & 0xf) << SPI_CTRLR0__CFS_POS)
#define SPI_CTRLR0__CFS_CLEAR                      (~SPI_CTRLR0__CFS_MASK)
#define SPI_CTRLR0__CFS_RESET                      0x0

/* Field SRL definitions */
#define SPI_CTRLR0__SRL_POS                        11
#define SPI_CTRLR0__SRL_WIDTH                      1
#define SPI_CTRLR0__SRL_MASK                       (0x1 << SPI_CTRLR0__SRL_POS)
#define SPI_CTRLR0__SRL_SET(x)                     (((x) & 0x1) << SPI_CTRLR0__SRL_POS)
#define SPI_CTRLR0__SRL_CLEAR                      (~SPI_CTRLR0__SRL_MASK)
#define SPI_CTRLR0__SRL_RESET                      0x0

/* Field SLV_OE definitions */
#define SPI_CTRLR0__SLV_OE_POS                     10
#define SPI_CTRLR0__SLV_OE_WIDTH                   1
#define SPI_CTRLR0__SLV_OE_MASK                    (0x1 << SPI_CTRLR0__SLV_OE_POS)
#define SPI_CTRLR0__SLV_OE_SET(x)                  (((x) & 0x1) << SPI_CTRLR0__SLV_OE_POS)
#define SPI_CTRLR0__SLV_OE_CLEAR                   (~SPI_CTRLR0__SLV_OE_MASK)
#define SPI_CTRLR0__SLV_OE_RESET                   0x0

/* Field TMOD definitions */
#define SPI_CTRLR0__TMOD_POS                       8
#define SPI_CTRLR0__TMOD_WIDTH                     2
#define SPI_CTRLR0__TMOD_MASK                      (0x3 << SPI_CTRLR0__TMOD_POS)
#define SPI_CTRLR0__TMOD_SET(x)                    (((x) & 0x3) << SPI_CTRLR0__TMOD_POS)
#define SPI_CTRLR0__TMOD_CLEAR                     (~SPI_CTRLR0__TMOD_MASK)
#define SPI_CTRLR0__TMOD_RESET                     0x0

/* Field SCPOL definitions */
#define SPI_CTRLR0__SCPOL_POS                      7
#define SPI_CTRLR0__SCPOL_WIDTH                    1
#define SPI_CTRLR0__SCPOL_MASK                     (0x1 << SPI_CTRLR0__SCPOL_POS)
#define SPI_CTRLR0__SCPOL_SET(x)                   (((x) & 0x1) << SPI_CTRLR0__SCPOL_POS)
#define SPI_CTRLR0__SCPOL_CLEAR                    (~SPI_CTRLR0__SCPOL_MASK)
#define SPI_CTRLR0__SCPOL_RESET                    0x0

/* Field SCPH definitions */
#define SPI_CTRLR0__SCPH_POS                       6
#define SPI_CTRLR0__SCPH_WIDTH                     1
#define SPI_CTRLR0__SCPH_MASK                      (0x1 << SPI_CTRLR0__SCPH_POS)
#define SPI_CTRLR0__SCPH_SET(x)                    (((x) & 0x1) << SPI_CTRLR0__SCPH_POS)
#define SPI_CTRLR0__SCPH_CLEAR                     (~SPI_CTRLR0__SCPH_MASK)
#define SPI_CTRLR0__SCPH_RESET                     0x0

/* Field FRF definitions */
#define SPI_CTRLR0__FRF_POS                        4
#define SPI_CTRLR0__FRF_WIDTH                      2
#define SPI_CTRLR0__FRF_MASK                       (0x3 << SPI_CTRLR0__FRF_POS)
#define SPI_CTRLR0__FRF_SET(x)                     (((x) & 0x3) << SPI_CTRLR0__FRF_POS)
#define SPI_CTRLR0__FRF_CLEAR                      (~SPI_CTRLR0__FRF_MASK)
#define SPI_CTRLR0__FRF_RESET                      0x0

/* Field DFS definitions */
#define SPI_CTRLR0__DFS_POS                        0
#define SPI_CTRLR0__DFS_WIDTH                      4
#define SPI_CTRLR0__DFS_MASK                       (0xf << SPI_CTRLR0__DFS_POS)
#define SPI_CTRLR0__DFS_SET(x)                     (((x) & 0xf) << SPI_CTRLR0__DFS_POS)
#define SPI_CTRLR0__DFS_CLEAR                      (~SPI_CTRLR0__DFS_MASK)
#define SPI_CTRLR0__DFS_RESET                      0x0

/* Register CTRLR1 */
#define SPI_CTRLR1_OFFSET                          0x4
#define SPI_CTRLR1_SIZE                            32
#define SPI_CTRLR1_RESET                           0x0

/* Fields for register CTRLR1 */

/* Field RSVD_CTRLR1 definitions */
#define SPI_CTRLR1__RSVD_CTRLR1_POS                16
#define SPI_CTRLR1__RSVD_CTRLR1_WIDTH              16
#define SPI_CTRLR1__RSVD_CTRLR1_MASK               (0xffff << SPI_CTRLR1__RSVD_CTRLR1_POS)
#define SPI_CTRLR1__RSVD_CTRLR1_SET(x)             (((x) & 0xffff) << SPI_CTRLR1__RSVD_CTRLR1_POS)
#define SPI_CTRLR1__RSVD_CTRLR1_CLEAR              (~SPI_CTRLR1__RSVD_CTRLR1_MASK)
#define SPI_CTRLR1__RSVD_CTRLR1_RESET              0x0

/* Field NDF definitions */
#define SPI_CTRLR1__NDF_POS                        0
#define SPI_CTRLR1__NDF_WIDTH                      16
#define SPI_CTRLR1__NDF_MASK                       (0xffff << SPI_CTRLR1__NDF_POS)
#define SPI_CTRLR1__NDF_SET(x)                     (((x) & 0xffff) << SPI_CTRLR1__NDF_POS)
#define SPI_CTRLR1__NDF_CLEAR                      (~SPI_CTRLR1__NDF_MASK)
#define SPI_CTRLR1__NDF_RESET                      0x0

/* Register SSIENR */
#define SPI_SSIENR_OFFSET                          0x8
#define SPI_SSIENR_SIZE                            32
#define SPI_SSIENR_RESET                           0x0

/* Fields for register SSIENR */

/* Field RSVD_SSIENR definitions */
#define SPI_SSIENR__RSVD_SSIENR_POS                1
#define SPI_SSIENR__RSVD_SSIENR_WIDTH              31
#define SPI_SSIENR__RSVD_SSIENR_MASK               (0x7fffffff << SPI_SSIENR__RSVD_SSIENR_POS)
#define SPI_SSIENR__RSVD_SSIENR_SET(x)             (((x) & 0x7fffffff) <<     \
                                                   SPI_SSIENR__RSVD_SSIENR_POS)
#define SPI_SSIENR__RSVD_SSIENR_CLEAR              (~SPI_SSIENR__RSVD_SSIENR_MASK)
#define SPI_SSIENR__RSVD_SSIENR_RESET              0x0

/* Field SSI_EN definitions */
#define SPI_SSIENR__SSI_EN_POS                     0
#define SPI_SSIENR__SSI_EN_WIDTH                   1
#define SPI_SSIENR__SSI_EN_MASK                    (0x1 << SPI_SSIENR__SSI_EN_POS)
#define SPI_SSIENR__SSI_EN_SET(x)                  (((x) & 0x1) << SPI_SSIENR__SSI_EN_POS)
#define SPI_SSIENR__SSI_EN_CLEAR                   (~SPI_SSIENR__SSI_EN_MASK)
#define SPI_SSIENR__SSI_EN_RESET                   0x0

/* Register MWCR */
#define SPI_MWCR_OFFSET                            0xc
#define SPI_MWCR_SIZE                              32
#define SPI_MWCR_RESET                             0x0

/* Fields for register MWCR */

/* Field RSVD_MWCR definitions */
#define SPI_MWCR__RSVD_MWCR_POS                    3
#define SPI_MWCR__RSVD_MWCR_WIDTH                  29
#define SPI_MWCR__RSVD_MWCR_MASK                   (0x1fffffff << SPI_MWCR__RSVD_MWCR_POS)
#define SPI_MWCR__RSVD_MWCR_SET(x)                 (((x) & 0x1fffffff) << SPI_MWCR__RSVD_MWCR_POS)
#define SPI_MWCR__RSVD_MWCR_CLEAR                  (~SPI_MWCR__RSVD_MWCR_MASK)
#define SPI_MWCR__RSVD_MWCR_RESET                  0x0

/* Field MHS definitions */
#define SPI_MWCR__MHS_POS                          2
#define SPI_MWCR__MHS_WIDTH                        1
#define SPI_MWCR__MHS_MASK                         (0x1 << SPI_MWCR__MHS_POS)
#define SPI_MWCR__MHS_SET(x)                       (((x) & 0x1) << SPI_MWCR__MHS_POS)
#define SPI_MWCR__MHS_CLEAR                        (~SPI_MWCR__MHS_MASK)
#define SPI_MWCR__MHS_RESET                        0x0

/* Field MDD definitions */
#define SPI_MWCR__MDD_POS                          1
#define SPI_MWCR__MDD_WIDTH                        1
#define SPI_MWCR__MDD_MASK                         (0x1 << SPI_MWCR__MDD_POS)
#define SPI_MWCR__MDD_SET(x)                       (((x) & 0x1) << SPI_MWCR__MDD_POS)
#define SPI_MWCR__MDD_CLEAR                        (~SPI_MWCR__MDD_MASK)
#define SPI_MWCR__MDD_RESET                        0x0

/* Field MWMOD definitions */
#define SPI_MWCR__MWMOD_POS                        0
#define SPI_MWCR__MWMOD_WIDTH                      1
#define SPI_MWCR__MWMOD_MASK                       (0x1 << SPI_MWCR__MWMOD_POS)
#define SPI_MWCR__MWMOD_SET(x)                     (((x) & 0x1) << SPI_MWCR__MWMOD_POS)
#define SPI_MWCR__MWMOD_CLEAR                      (~SPI_MWCR__MWMOD_MASK)
#define SPI_MWCR__MWMOD_RESET                      0x0

/* Register SER */
#define SPI_SER_OFFSET                             0x10
#define SPI_SER_SIZE                               32
#define SPI_SER_RESET                              0x0

/* Fields for register SER */

/* Field RSVD_SER definitions */
#define SPI_SER__RSVD_SER_POS                      1
#define SPI_SER__RSVD_SER_WIDTH                    31
#define SPI_SER__RSVD_SER_MASK                     (0x7fffffff << SPI_SER__RSVD_SER_POS)
#define SPI_SER__RSVD_SER_SET(x)                   (((x) & 0x7fffffff) << SPI_SER__RSVD_SER_POS)
#define SPI_SER__RSVD_SER_CLEAR                    (~SPI_SER__RSVD_SER_MASK)
#define SPI_SER__RSVD_SER_RESET                    0x0

/* Field SER definitions */
#define SPI_SER__SER_POS                           0
#define SPI_SER__SER_WIDTH                         1
#define SPI_SER__SER_MASK                          (0x1 << SPI_SER__SER_POS)
#define SPI_SER__SER_SET(x)                        (((x) & 0x1) << SPI_SER__SER_POS)
#define SPI_SER__SER_CLEAR                         (~SPI_SER__SER_MASK)
#define SPI_SER__SER_RESET                         0x0

/* Register BAUDR */
#define SPI_BAUDR_OFFSET                           0x14
#define SPI_BAUDR_SIZE                             32
#define SPI_BAUDR_RESET                            0x0

/* Fields for register BAUDR */

/* Field RSVD_BAUDR definitions */
#define SPI_BAUDR__RSVD_BAUDR_POS                  16
#define SPI_BAUDR__RSVD_BAUDR_WIDTH                16
#define SPI_BAUDR__RSVD_BAUDR_MASK                 (0xffff << SPI_BAUDR__RSVD_BAUDR_POS)
#define SPI_BAUDR__RSVD_BAUDR_SET(x)               (((x) & 0xffff) << SPI_BAUDR__RSVD_BAUDR_POS)
#define SPI_BAUDR__RSVD_BAUDR_CLEAR                (~SPI_BAUDR__RSVD_BAUDR_MASK)
#define SPI_BAUDR__RSVD_BAUDR_RESET                0x0

/* Field SCKDV definitions */
#define SPI_BAUDR__SCKDV_POS                       0
#define SPI_BAUDR__SCKDV_WIDTH                     16
#define SPI_BAUDR__SCKDV_MASK                      (0xffff << SPI_BAUDR__SCKDV_POS)
#define SPI_BAUDR__SCKDV_SET(x)                    (((x) & 0xffff) << SPI_BAUDR__SCKDV_POS)
#define SPI_BAUDR__SCKDV_CLEAR                     (~SPI_BAUDR__SCKDV_MASK)
#define SPI_BAUDR__SCKDV_RESET                     0x0

/* Register TXFTLR */
#define SPI_TXFTLR_OFFSET                          0x18
#define SPI_TXFTLR_SIZE                            32
#define SPI_TXFTLR_RESET                           0x0

/* Fields for register TXFTLR */

/* Field RSVD_TXFTLR definitions */
#define SPI_TXFTLR__RSVD_TXFTLR_POS                3
#define SPI_TXFTLR__RSVD_TXFTLR_WIDTH              29
#define SPI_TXFTLR__RSVD_TXFTLR_MASK               (0x1fffffff << SPI_TXFTLR__RSVD_TXFTLR_POS)
#define SPI_TXFTLR__RSVD_TXFTLR_SET(x)             (((x) & 0x1fffffff) <<     \
                                                   SPI_TXFTLR__RSVD_TXFTLR_POS)
#define SPI_TXFTLR__RSVD_TXFTLR_CLEAR              (~SPI_TXFTLR__RSVD_TXFTLR_MASK)
#define SPI_TXFTLR__RSVD_TXFTLR_RESET              0x0

/* Field TFT definitions */
#define SPI_TXFTLR__TFT_POS                        0
#define SPI_TXFTLR__TFT_WIDTH                      3
#define SPI_TXFTLR__TFT_MASK                       (0x7 << SPI_TXFTLR__TFT_POS)
#define SPI_TXFTLR__TFT_SET(x)                     (((x) & 0x7) << SPI_TXFTLR__TFT_POS)
#define SPI_TXFTLR__TFT_CLEAR                      (~SPI_TXFTLR__TFT_MASK)
#define SPI_TXFTLR__TFT_RESET                      0x0

/* Register RXFTLR */
#define SPI_RXFTLR_OFFSET                          0x1c
#define SPI_RXFTLR_SIZE                            32
#define SPI_RXFTLR_RESET                           0x0

/* Fields for register RXFTLR */

/* Field RSVD_RXFTLR definitions */
#define SPI_RXFTLR__RSVD_RXFTLR_POS                3
#define SPI_RXFTLR__RSVD_RXFTLR_WIDTH              29
#define SPI_RXFTLR__RSVD_RXFTLR_MASK               (0x1fffffff << SPI_RXFTLR__RSVD_RXFTLR_POS)
#define SPI_RXFTLR__RSVD_RXFTLR_SET(x)             (((x) & 0x1fffffff) <<     \
                                                   SPI_RXFTLR__RSVD_RXFTLR_POS)
#define SPI_RXFTLR__RSVD_RXFTLR_CLEAR              (~SPI_RXFTLR__RSVD_RXFTLR_MASK)
#define SPI_RXFTLR__RSVD_RXFTLR_RESET              0x0

/* Field RFT definitions */
#define SPI_RXFTLR__RFT_POS                        0
#define SPI_RXFTLR__RFT_WIDTH                      3
#define SPI_RXFTLR__RFT_MASK                       (0x7 << SPI_RXFTLR__RFT_POS)
#define SPI_RXFTLR__RFT_SET(x)                     (((x) & 0x7) << SPI_RXFTLR__RFT_POS)
#define SPI_RXFTLR__RFT_CLEAR                      (~SPI_RXFTLR__RFT_MASK)
#define SPI_RXFTLR__RFT_RESET                      0x0

/* Register TXFLR */
#define SPI_TXFLR_OFFSET                           0x20
#define SPI_TXFLR_SIZE                             32
#define SPI_TXFLR_RESET                            0x0

/* Fields for register TXFLR */

/* Field RSVD_TXFLR definitions */
#define SPI_TXFLR__RSVD_TXFLR_POS                  4
#define SPI_TXFLR__RSVD_TXFLR_WIDTH                28
#define SPI_TXFLR__RSVD_TXFLR_MASK                 (0xfffffff << SPI_TXFLR__RSVD_TXFLR_POS)
#define SPI_TXFLR__RSVD_TXFLR_SET(x)               (((x) & 0xfffffff) << SPI_TXFLR__RSVD_TXFLR_POS)
#define SPI_TXFLR__RSVD_TXFLR_CLEAR                (~SPI_TXFLR__RSVD_TXFLR_MASK)
#define SPI_TXFLR__RSVD_TXFLR_RESET                0x0

/* Field TXTFL definitions */
#define SPI_TXFLR__TXTFL_POS                       0
#define SPI_TXFLR__TXTFL_WIDTH                     4
#define SPI_TXFLR__TXTFL_MASK                      (0xf << SPI_TXFLR__TXTFL_POS)
#define SPI_TXFLR__TXTFL_SET(x)                    (((x) & 0xf) << SPI_TXFLR__TXTFL_POS)
#define SPI_TXFLR__TXTFL_CLEAR                     (~SPI_TXFLR__TXTFL_MASK)
#define SPI_TXFLR__TXTFL_RESET                     0x0

/* Register RXFLR */
#define SPI_RXFLR_OFFSET                           0x24
#define SPI_RXFLR_SIZE                             32
#define SPI_RXFLR_RESET                            0x0

/* Fields for register RXFLR */

/* Field RSVD_RXFLR definitions */
#define SPI_RXFLR__RSVD_RXFLR_POS                  4
#define SPI_RXFLR__RSVD_RXFLR_WIDTH                28
#define SPI_RXFLR__RSVD_RXFLR_MASK                 (0xfffffff << SPI_RXFLR__RSVD_RXFLR_POS)
#define SPI_RXFLR__RSVD_RXFLR_SET(x)               (((x) & 0xfffffff) << SPI_RXFLR__RSVD_RXFLR_POS)
#define SPI_RXFLR__RSVD_RXFLR_CLEAR                (~SPI_RXFLR__RSVD_RXFLR_MASK)
#define SPI_RXFLR__RSVD_RXFLR_RESET                0x0

/* Field RXTFL definitions */
#define SPI_RXFLR__RXTFL_POS                       0
#define SPI_RXFLR__RXTFL_WIDTH                     4
#define SPI_RXFLR__RXTFL_MASK                      (0xf << SPI_RXFLR__RXTFL_POS)
#define SPI_RXFLR__RXTFL_SET(x)                    (((x) & 0xf) << SPI_RXFLR__RXTFL_POS)
#define SPI_RXFLR__RXTFL_CLEAR                     (~SPI_RXFLR__RXTFL_MASK)
#define SPI_RXFLR__RXTFL_RESET                     0x0

/* Register SR */
#define SPI_SR_OFFSET                              0x28
#define SPI_SR_SIZE                                32
#define SPI_SR_RESET                               0x6

/* Fields for register SR */

/* Field RSVD_SR definitions */
#define SPI_SR__RSVD_SR_POS                        7
#define SPI_SR__RSVD_SR_WIDTH                      25
#define SPI_SR__RSVD_SR_MASK                       (0x1ffffff << SPI_SR__RSVD_SR_POS)
#define SPI_SR__RSVD_SR_SET(x)                     (((x) & 0x1ffffff) << SPI_SR__RSVD_SR_POS)
#define SPI_SR__RSVD_SR_CLEAR                      (~SPI_SR__RSVD_SR_MASK)
#define SPI_SR__RSVD_SR_RESET                      0x0

/* Field DCOL definitions */
#define SPI_SR__DCOL_POS                           6
#define SPI_SR__DCOL_WIDTH                         1
#define SPI_SR__DCOL_MASK                          (0x1 << SPI_SR__DCOL_POS)
#define SPI_SR__DCOL_SET(x)                        (((x) & 0x1) << SPI_SR__DCOL_POS)
#define SPI_SR__DCOL_CLEAR                         (~SPI_SR__DCOL_MASK)
#define SPI_SR__DCOL_RESET                         0x0

/* Field RSVD_TXE definitions */
#define SPI_SR__RSVD_TXE_POS                       5
#define SPI_SR__RSVD_TXE_WIDTH                     1
#define SPI_SR__RSVD_TXE_MASK                      (0x1 << SPI_SR__RSVD_TXE_POS)
#define SPI_SR__RSVD_TXE_SET(x)                    (((x) & 0x1) << SPI_SR__RSVD_TXE_POS)
#define SPI_SR__RSVD_TXE_CLEAR                     (~SPI_SR__RSVD_TXE_MASK)
#define SPI_SR__RSVD_TXE_RESET                     0x0

/* Field RFF definitions */
#define SPI_SR__RFF_POS                            4
#define SPI_SR__RFF_WIDTH                          1
#define SPI_SR__RFF_MASK                           (0x1 << SPI_SR__RFF_POS)
#define SPI_SR__RFF_SET(x)                         (((x) & 0x1) << SPI_SR__RFF_POS)
#define SPI_SR__RFF_CLEAR                          (~SPI_SR__RFF_MASK)
#define SPI_SR__RFF_RESET                          0x0

/* Field RFNE definitions */
#define SPI_SR__RFNE_POS                           3
#define SPI_SR__RFNE_WIDTH                         1
#define SPI_SR__RFNE_MASK                          (0x1 << SPI_SR__RFNE_POS)
#define SPI_SR__RFNE_SET(x)                        (((x) & 0x1) << SPI_SR__RFNE_POS)
#define SPI_SR__RFNE_CLEAR                         (~SPI_SR__RFNE_MASK)
#define SPI_SR__RFNE_RESET                         0x0

/* Field TFE definitions */
#define SPI_SR__TFE_POS                            2
#define SPI_SR__TFE_WIDTH                          1
#define SPI_SR__TFE_MASK                           (0x1 << SPI_SR__TFE_POS)
#define SPI_SR__TFE_SET(x)                         (((x) & 0x1) << SPI_SR__TFE_POS)
#define SPI_SR__TFE_CLEAR                          (~SPI_SR__TFE_MASK)
#define SPI_SR__TFE_RESET                          0x1

/* Field TFNF definitions */
#define SPI_SR__TFNF_POS                           1
#define SPI_SR__TFNF_WIDTH                         1
#define SPI_SR__TFNF_MASK                          (0x1 << SPI_SR__TFNF_POS)
#define SPI_SR__TFNF_SET(x)                        (((x) & 0x1) << SPI_SR__TFNF_POS)
#define SPI_SR__TFNF_CLEAR                         (~SPI_SR__TFNF_MASK)
#define SPI_SR__TFNF_RESET                         0x1

/* Field BUSY definitions */
#define SPI_SR__BUSY_POS                           0
#define SPI_SR__BUSY_WIDTH                         1
#define SPI_SR__BUSY_MASK                          (0x1 << SPI_SR__BUSY_POS)
#define SPI_SR__BUSY_SET(x)                        (((x) & 0x1) << SPI_SR__BUSY_POS)
#define SPI_SR__BUSY_CLEAR                         (~SPI_SR__BUSY_MASK)
#define SPI_SR__BUSY_RESET                         0x0

/* Register IMR */
#define SPI_IMR_OFFSET                             0x2c
#define SPI_IMR_SIZE                               32
#define SPI_IMR_RESET                              0x3f

/* Fields for register IMR */

/* Field RSVD_IMR definitions */
#define SPI_IMR__RSVD_IMR_POS                      6
#define SPI_IMR__RSVD_IMR_WIDTH                    26
#define SPI_IMR__RSVD_IMR_MASK                     (0x3ffffff << SPI_IMR__RSVD_IMR_POS)
#define SPI_IMR__RSVD_IMR_SET(x)                   (((x) & 0x3ffffff) << SPI_IMR__RSVD_IMR_POS)
#define SPI_IMR__RSVD_IMR_CLEAR                    (~SPI_IMR__RSVD_IMR_MASK)
#define SPI_IMR__RSVD_IMR_RESET                    0x0

/* Field MSTIM definitions */
#define SPI_IMR__MSTIM_POS                         5
#define SPI_IMR__MSTIM_WIDTH                       1
#define SPI_IMR__MSTIM_MASK                        (0x1 << SPI_IMR__MSTIM_POS)
#define SPI_IMR__MSTIM_SET(x)                      (((x) & 0x1) << SPI_IMR__MSTIM_POS)
#define SPI_IMR__MSTIM_CLEAR                       (~SPI_IMR__MSTIM_MASK)
#define SPI_IMR__MSTIM_RESET                       0x1

/* Field RXFIM definitions */
#define SPI_IMR__RXFIM_POS                         4
#define SPI_IMR__RXFIM_WIDTH                       1
#define SPI_IMR__RXFIM_MASK                        (0x1 << SPI_IMR__RXFIM_POS)
#define SPI_IMR__RXFIM_SET(x)                      (((x) & 0x1) << SPI_IMR__RXFIM_POS)
#define SPI_IMR__RXFIM_CLEAR                       (~SPI_IMR__RXFIM_MASK)
#define SPI_IMR__RXFIM_RESET                       0x1

/* Field RXOIM definitions */
#define SPI_IMR__RXOIM_POS                         3
#define SPI_IMR__RXOIM_WIDTH                       1
#define SPI_IMR__RXOIM_MASK                        (0x1 << SPI_IMR__RXOIM_POS)
#define SPI_IMR__RXOIM_SET(x)                      (((x) & 0x1) << SPI_IMR__RXOIM_POS)
#define SPI_IMR__RXOIM_CLEAR                       (~SPI_IMR__RXOIM_MASK)
#define SPI_IMR__RXOIM_RESET                       0x1

/* Field RXUIM definitions */
#define SPI_IMR__RXUIM_POS                         2
#define SPI_IMR__RXUIM_WIDTH                       1
#define SPI_IMR__RXUIM_MASK                        (0x1 << SPI_IMR__RXUIM_POS)
#define SPI_IMR__RXUIM_SET(x)                      (((x) & 0x1) << SPI_IMR__RXUIM_POS)
#define SPI_IMR__RXUIM_CLEAR                       (~SPI_IMR__RXUIM_MASK)
#define SPI_IMR__RXUIM_RESET                       0x1

/* Field TXOIM definitions */
#define SPI_IMR__TXOIM_POS                         1
#define SPI_IMR__TXOIM_WIDTH                       1
#define SPI_IMR__TXOIM_MASK                        (0x1 << SPI_IMR__TXOIM_POS)
#define SPI_IMR__TXOIM_SET(x)                      (((x) & 0x1) << SPI_IMR__TXOIM_POS)
#define SPI_IMR__TXOIM_CLEAR                       (~SPI_IMR__TXOIM_MASK)
#define SPI_IMR__TXOIM_RESET                       0x1

/* Field TXEIM definitions */
#define SPI_IMR__TXEIM_POS                         0
#define SPI_IMR__TXEIM_WIDTH                       1
#define SPI_IMR__TXEIM_MASK                        (0x1 << SPI_IMR__TXEIM_POS)
#define SPI_IMR__TXEIM_SET(x)                      (((x) & 0x1) << SPI_IMR__TXEIM_POS)
#define SPI_IMR__TXEIM_CLEAR                       (~SPI_IMR__TXEIM_MASK)
#define SPI_IMR__TXEIM_RESET                       0x1

/* Register ISR */
#define SPI_ISR_OFFSET                             0x30
#define SPI_ISR_SIZE                               32
#define SPI_ISR_RESET                              0x0

/* Fields for register ISR */

/* Field RSVD_ISR definitions */
#define SPI_ISR__RSVD_ISR_POS                      6
#define SPI_ISR__RSVD_ISR_WIDTH                    26
#define SPI_ISR__RSVD_ISR_MASK                     (0x3ffffff << SPI_ISR__RSVD_ISR_POS)
#define SPI_ISR__RSVD_ISR_SET(x)                   (((x) & 0x3ffffff) << SPI_ISR__RSVD_ISR_POS)
#define SPI_ISR__RSVD_ISR_CLEAR                    (~SPI_ISR__RSVD_ISR_MASK)
#define SPI_ISR__RSVD_ISR_RESET                    0x0

/* Field MSTIS definitions */
#define SPI_ISR__MSTIS_POS                         5
#define SPI_ISR__MSTIS_WIDTH                       1
#define SPI_ISR__MSTIS_MASK                        (0x1 << SPI_ISR__MSTIS_POS)
#define SPI_ISR__MSTIS_SET(x)                      (((x) & 0x1) << SPI_ISR__MSTIS_POS)
#define SPI_ISR__MSTIS_CLEAR                       (~SPI_ISR__MSTIS_MASK)
#define SPI_ISR__MSTIS_RESET                       0x0

/* Field RXFIS definitions */
#define SPI_ISR__RXFIS_POS                         4
#define SPI_ISR__RXFIS_WIDTH                       1
#define SPI_ISR__RXFIS_MASK                        (0x1 << SPI_ISR__RXFIS_POS)
#define SPI_ISR__RXFIS_SET(x)                      (((x) & 0x1) << SPI_ISR__RXFIS_POS)
#define SPI_ISR__RXFIS_CLEAR                       (~SPI_ISR__RXFIS_MASK)
#define SPI_ISR__RXFIS_RESET                       0x0

/* Field RXOIS definitions */
#define SPI_ISR__RXOIS_POS                         3
#define SPI_ISR__RXOIS_WIDTH                       1
#define SPI_ISR__RXOIS_MASK                        (0x1 << SPI_ISR__RXOIS_POS)
#define SPI_ISR__RXOIS_SET(x)                      (((x) & 0x1) << SPI_ISR__RXOIS_POS)
#define SPI_ISR__RXOIS_CLEAR                       (~SPI_ISR__RXOIS_MASK)
#define SPI_ISR__RXOIS_RESET                       0x0

/* Field RXUIS definitions */
#define SPI_ISR__RXUIS_POS                         2
#define SPI_ISR__RXUIS_WIDTH                       1
#define SPI_ISR__RXUIS_MASK                        (0x1 << SPI_ISR__RXUIS_POS)
#define SPI_ISR__RXUIS_SET(x)                      (((x) & 0x1) << SPI_ISR__RXUIS_POS)
#define SPI_ISR__RXUIS_CLEAR                       (~SPI_ISR__RXUIS_MASK)
#define SPI_ISR__RXUIS_RESET                       0x0

/* Field TXOIS definitions */
#define SPI_ISR__TXOIS_POS                         1
#define SPI_ISR__TXOIS_WIDTH                       1
#define SPI_ISR__TXOIS_MASK                        (0x1 << SPI_ISR__TXOIS_POS)
#define SPI_ISR__TXOIS_SET(x)                      (((x) & 0x1) << SPI_ISR__TXOIS_POS)
#define SPI_ISR__TXOIS_CLEAR                       (~SPI_ISR__TXOIS_MASK)
#define SPI_ISR__TXOIS_RESET                       0x0

/* Field TXEIS definitions */
#define SPI_ISR__TXEIS_POS                         0
#define SPI_ISR__TXEIS_WIDTH                       1
#define SPI_ISR__TXEIS_MASK                        (0x1 << SPI_ISR__TXEIS_POS)
#define SPI_ISR__TXEIS_SET(x)                      (((x) & 0x1) << SPI_ISR__TXEIS_POS)
#define SPI_ISR__TXEIS_CLEAR                       (~SPI_ISR__TXEIS_MASK)
#define SPI_ISR__TXEIS_RESET                       0x0

/* Register RISR */
#define SPI_RISR_OFFSET                            0x34
#define SPI_RISR_SIZE                              32
#define SPI_RISR_RESET                             0x0

/* Fields for register RISR */

/* Field RSVD_RISR definitions */
#define SPI_RISR__RSVD_RISR_POS                    6
#define SPI_RISR__RSVD_RISR_WIDTH                  26
#define SPI_RISR__RSVD_RISR_MASK                   (0x3ffffff << SPI_RISR__RSVD_RISR_POS)
#define SPI_RISR__RSVD_RISR_SET(x)                 (((x) & 0x3ffffff) << SPI_RISR__RSVD_RISR_POS)
#define SPI_RISR__RSVD_RISR_CLEAR                  (~SPI_RISR__RSVD_RISR_MASK)
#define SPI_RISR__RSVD_RISR_RESET                  0x0

/* Field MSTIR definitions */
#define SPI_RISR__MSTIR_POS                        5
#define SPI_RISR__MSTIR_WIDTH                      1
#define SPI_RISR__MSTIR_MASK                       (0x1 << SPI_RISR__MSTIR_POS)
#define SPI_RISR__MSTIR_SET(x)                     (((x) & 0x1) << SPI_RISR__MSTIR_POS)
#define SPI_RISR__MSTIR_CLEAR                      (~SPI_RISR__MSTIR_MASK)
#define SPI_RISR__MSTIR_RESET                      0x0

/* Field RXFIR definitions */
#define SPI_RISR__RXFIR_POS                        4
#define SPI_RISR__RXFIR_WIDTH                      1
#define SPI_RISR__RXFIR_MASK                       (0x1 << SPI_RISR__RXFIR_POS)
#define SPI_RISR__RXFIR_SET(x)                     (((x) & 0x1) << SPI_RISR__RXFIR_POS)
#define SPI_RISR__RXFIR_CLEAR                      (~SPI_RISR__RXFIR_MASK)
#define SPI_RISR__RXFIR_RESET                      0x0

/* Field RXOIR definitions */
#define SPI_RISR__RXOIR_POS                        3
#define SPI_RISR__RXOIR_WIDTH                      1
#define SPI_RISR__RXOIR_MASK                       (0x1 << SPI_RISR__RXOIR_POS)
#define SPI_RISR__RXOIR_SET(x)                     (((x) & 0x1) << SPI_RISR__RXOIR_POS)
#define SPI_RISR__RXOIR_CLEAR                      (~SPI_RISR__RXOIR_MASK)
#define SPI_RISR__RXOIR_RESET                      0x0

/* Field RXUIR definitions */
#define SPI_RISR__RXUIR_POS                        2
#define SPI_RISR__RXUIR_WIDTH                      1
#define SPI_RISR__RXUIR_MASK                       (0x1 << SPI_RISR__RXUIR_POS)
#define SPI_RISR__RXUIR_SET(x)                     (((x) & 0x1) << SPI_RISR__RXUIR_POS)
#define SPI_RISR__RXUIR_CLEAR                      (~SPI_RISR__RXUIR_MASK)
#define SPI_RISR__RXUIR_RESET                      0x0

/* Field TXOIR definitions */
#define SPI_RISR__TXOIR_POS                        1
#define SPI_RISR__TXOIR_WIDTH                      1
#define SPI_RISR__TXOIR_MASK                       (0x1 << SPI_RISR__TXOIR_POS)
#define SPI_RISR__TXOIR_SET(x)                     (((x) & 0x1) << SPI_RISR__TXOIR_POS)
#define SPI_RISR__TXOIR_CLEAR                      (~SPI_RISR__TXOIR_MASK)
#define SPI_RISR__TXOIR_RESET                      0x0

/* Field TXEIR definitions */
#define SPI_RISR__TXEIR_POS                        0
#define SPI_RISR__TXEIR_WIDTH                      1
#define SPI_RISR__TXEIR_MASK                       (0x1 << SPI_RISR__TXEIR_POS)
#define SPI_RISR__TXEIR_SET(x)                     (((x) & 0x1) << SPI_RISR__TXEIR_POS)
#define SPI_RISR__TXEIR_CLEAR                      (~SPI_RISR__TXEIR_MASK)
#define SPI_RISR__TXEIR_RESET                      0x0

/* Register TXOICR */
#define SPI_TXOICR_OFFSET                          0x38
#define SPI_TXOICR_SIZE                            32
#define SPI_TXOICR_RESET                           0x0

/* Fields for register TXOICR */

/* Field RSVD_TXOICR definitions */
#define SPI_TXOICR__RSVD_TXOICR_POS                1
#define SPI_TXOICR__RSVD_TXOICR_WIDTH              31
#define SPI_TXOICR__RSVD_TXOICR_MASK               (0x7fffffff << SPI_TXOICR__RSVD_TXOICR_POS)
#define SPI_TXOICR__RSVD_TXOICR_SET(x)             (((x) & 0x7fffffff) <<     \
                                                   SPI_TXOICR__RSVD_TXOICR_POS)
#define SPI_TXOICR__RSVD_TXOICR_CLEAR              (~SPI_TXOICR__RSVD_TXOICR_MASK)
#define SPI_TXOICR__RSVD_TXOICR_RESET              0x0

/* Field TXOICR definitions */
#define SPI_TXOICR__TXOICR_POS                     0
#define SPI_TXOICR__TXOICR_WIDTH                   1
#define SPI_TXOICR__TXOICR_MASK                    (0x1 << SPI_TXOICR__TXOICR_POS)
#define SPI_TXOICR__TXOICR_SET(x)                  (((x) & 0x1) << SPI_TXOICR__TXOICR_POS)
#define SPI_TXOICR__TXOICR_CLEAR                   (~SPI_TXOICR__TXOICR_MASK)
#define SPI_TXOICR__TXOICR_RESET                   0x0

/* Register RXOICR */
#define SPI_RXOICR_OFFSET                          0x3c
#define SPI_RXOICR_SIZE                            32
#define SPI_RXOICR_RESET                           0x0

/* Fields for register RXOICR */

/* Field RSVD_RXOICR definitions */
#define SPI_RXOICR__RSVD_RXOICR_POS                1
#define SPI_RXOICR__RSVD_RXOICR_WIDTH              31
#define SPI_RXOICR__RSVD_RXOICR_MASK               (0x7fffffff << SPI_RXOICR__RSVD_RXOICR_POS)
#define SPI_RXOICR__RSVD_RXOICR_SET(x)             (((x) & 0x7fffffff) <<     \
                                                   SPI_RXOICR__RSVD_RXOICR_POS)
#define SPI_RXOICR__RSVD_RXOICR_CLEAR              (~SPI_RXOICR__RSVD_RXOICR_MASK)
#define SPI_RXOICR__RSVD_RXOICR_RESET              0x0

/* Field RXOICR definitions */
#define SPI_RXOICR__RXOICR_POS                     0
#define SPI_RXOICR__RXOICR_WIDTH                   1
#define SPI_RXOICR__RXOICR_MASK                    (0x1 << SPI_RXOICR__RXOICR_POS)
#define SPI_RXOICR__RXOICR_SET(x)                  (((x) & 0x1) << SPI_RXOICR__RXOICR_POS)
#define SPI_RXOICR__RXOICR_CLEAR                   (~SPI_RXOICR__RXOICR_MASK)
#define SPI_RXOICR__RXOICR_RESET                   0x0

/* Register RXUICR */
#define SPI_RXUICR_OFFSET                          0x40
#define SPI_RXUICR_SIZE                            32
#define SPI_RXUICR_RESET                           0x0

/* Fields for register RXUICR */

/* Field RSVD_RXUICR definitions */
#define SPI_RXUICR__RSVD_RXUICR_POS                1
#define SPI_RXUICR__RSVD_RXUICR_WIDTH              31
#define SPI_RXUICR__RSVD_RXUICR_MASK               (0x7fffffff << SPI_RXUICR__RSVD_RXUICR_POS)
#define SPI_RXUICR__RSVD_RXUICR_SET(x)             (((x) & 0x7fffffff) <<     \
                                                   SPI_RXUICR__RSVD_RXUICR_POS)
#define SPI_RXUICR__RSVD_RXUICR_CLEAR              (~SPI_RXUICR__RSVD_RXUICR_MASK)
#define SPI_RXUICR__RSVD_RXUICR_RESET              0x0

/* Field RXUICR definitions */
#define SPI_RXUICR__RXUICR_POS                     0
#define SPI_RXUICR__RXUICR_WIDTH                   1
#define SPI_RXUICR__RXUICR_MASK                    (0x1 << SPI_RXUICR__RXUICR_POS)
#define SPI_RXUICR__RXUICR_SET(x)                  (((x) & 0x1) << SPI_RXUICR__RXUICR_POS)
#define SPI_RXUICR__RXUICR_CLEAR                   (~SPI_RXUICR__RXUICR_MASK)
#define SPI_RXUICR__RXUICR_RESET                   0x0

/* Register MSTICR */
#define SPI_MSTICR_OFFSET                          0x44
#define SPI_MSTICR_SIZE                            32
#define SPI_MSTICR_RESET                           0x0

/* Fields for register MSTICR */

/* Field RSVD_MSTICR definitions */
#define SPI_MSTICR__RSVD_MSTICR_POS                1
#define SPI_MSTICR__RSVD_MSTICR_WIDTH              31
#define SPI_MSTICR__RSVD_MSTICR_MASK               (0x7fffffff << SPI_MSTICR__RSVD_MSTICR_POS)
#define SPI_MSTICR__RSVD_MSTICR_SET(x)             (((x) & 0x7fffffff) <<     \
                                                   SPI_MSTICR__RSVD_MSTICR_POS)
#define SPI_MSTICR__RSVD_MSTICR_CLEAR              (~SPI_MSTICR__RSVD_MSTICR_MASK)
#define SPI_MSTICR__RSVD_MSTICR_RESET              0x0

/* Field MSTICR definitions */
#define SPI_MSTICR__MSTICR_POS                     0
#define SPI_MSTICR__MSTICR_WIDTH                   1
#define SPI_MSTICR__MSTICR_MASK                    (0x1 << SPI_MSTICR__MSTICR_POS)
#define SPI_MSTICR__MSTICR_SET(x)                  (((x) & 0x1) << SPI_MSTICR__MSTICR_POS)
#define SPI_MSTICR__MSTICR_CLEAR                   (~SPI_MSTICR__MSTICR_MASK)
#define SPI_MSTICR__MSTICR_RESET                   0x0

/* Register ICR */
#define SPI_ICR_OFFSET                             0x48
#define SPI_ICR_SIZE                               32
#define SPI_ICR_RESET                              0x0

/* Fields for register ICR */

/* Field RSVD_ICR definitions */
#define SPI_ICR__RSVD_ICR_POS                      1
#define SPI_ICR__RSVD_ICR_WIDTH                    31
#define SPI_ICR__RSVD_ICR_MASK                     (0x7fffffff << SPI_ICR__RSVD_ICR_POS)
#define SPI_ICR__RSVD_ICR_SET(x)                   (((x) & 0x7fffffff) << SPI_ICR__RSVD_ICR_POS)
#define SPI_ICR__RSVD_ICR_CLEAR                    (~SPI_ICR__RSVD_ICR_MASK)
#define SPI_ICR__RSVD_ICR_RESET                    0x0

/* Field ICR definitions */
#define SPI_ICR__ICR_POS                           0
#define SPI_ICR__ICR_WIDTH                         1
#define SPI_ICR__ICR_MASK                          (0x1 << SPI_ICR__ICR_POS)
#define SPI_ICR__ICR_SET(x)                        (((x) & 0x1) << SPI_ICR__ICR_POS)
#define SPI_ICR__ICR_CLEAR                         (~SPI_ICR__ICR_MASK)
#define SPI_ICR__ICR_RESET                         0x0

/* Register DMACR */
#define SPI_DMACR_OFFSET                           0x4c
#define SPI_DMACR_SIZE                             32
#define SPI_DMACR_RESET                            0x0

/* Fields for register DMACR */

/* Field RSVD_DMACR definitions */
#define SPI_DMACR__RSVD_DMACR_POS                  2
#define SPI_DMACR__RSVD_DMACR_WIDTH                30
#define SPI_DMACR__RSVD_DMACR_MASK                 (0x3fffffff << SPI_DMACR__RSVD_DMACR_POS)
#define SPI_DMACR__RSVD_DMACR_SET(x)               (((x) & 0x3fffffff) <<   \
                                                   SPI_DMACR__RSVD_DMACR_POS)
#define SPI_DMACR__RSVD_DMACR_CLEAR                (~SPI_DMACR__RSVD_DMACR_MASK)
#define SPI_DMACR__RSVD_DMACR_RESET                0x0

/* Field TDMAE definitions */
#define SPI_DMACR__TDMAE_POS                       1
#define SPI_DMACR__TDMAE_WIDTH                     1
#define SPI_DMACR__TDMAE_MASK                      (0x1 << SPI_DMACR__TDMAE_POS)
#define SPI_DMACR__TDMAE_SET(x)                    (((x) & 0x1) << SPI_DMACR__TDMAE_POS)
#define SPI_DMACR__TDMAE_CLEAR                     (~SPI_DMACR__TDMAE_MASK)
#define SPI_DMACR__TDMAE_RESET                     0x0

/* Field RDMAE definitions */
#define SPI_DMACR__RDMAE_POS                       0
#define SPI_DMACR__RDMAE_WIDTH                     1
#define SPI_DMACR__RDMAE_MASK                      (0x1 << SPI_DMACR__RDMAE_POS)
#define SPI_DMACR__RDMAE_SET(x)                    (((x) & 0x1) << SPI_DMACR__RDMAE_POS)
#define SPI_DMACR__RDMAE_CLEAR                     (~SPI_DMACR__RDMAE_MASK)
#define SPI_DMACR__RDMAE_RESET                     0x0

/* Register DMATDLR */
#define SPI_DMATDLR_OFFSET                         0x50
#define SPI_DMATDLR_SIZE                           32
#define SPI_DMATDLR_RESET                          0x0

/* Fields for register DMATDLR */

/* Field RSVD_DMATDLR definitions */
#define SPI_DMATDLR__RSVD_DMATDLR_POS              3
#define SPI_DMATDLR__RSVD_DMATDLR_WIDTH            29
#define SPI_DMATDLR__RSVD_DMATDLR_MASK             (0x1fffffff << SPI_DMATDLR__RSVD_DMATDLR_POS)
#define SPI_DMATDLR__RSVD_DMATDLR_SET(x)           (((x) & 0x1fffffff) <<       \
                                                   SPI_DMATDLR__RSVD_DMATDLR_POS)
#define SPI_DMATDLR__RSVD_DMATDLR_CLEAR            (~SPI_DMATDLR__RSVD_DMATDLR_MASK)
#define SPI_DMATDLR__RSVD_DMATDLR_RESET            0x0

/* Field DMATDL definitions */
#define SPI_DMATDLR__DMATDL_POS                    0
#define SPI_DMATDLR__DMATDL_WIDTH                  3
#define SPI_DMATDLR__DMATDL_MASK                   (0x7 << SPI_DMATDLR__DMATDL_POS)
#define SPI_DMATDLR__DMATDL_SET(x)                 (((x) & 0x7) << SPI_DMATDLR__DMATDL_POS)
#define SPI_DMATDLR__DMATDL_CLEAR                  (~SPI_DMATDLR__DMATDL_MASK)
#define SPI_DMATDLR__DMATDL_RESET                  0x0

/* Register DMARDLR */
#define SPI_DMARDLR_OFFSET                         0x54
#define SPI_DMARDLR_SIZE                           32
#define SPI_DMARDLR_RESET                          0x0

/* Fields for register DMARDLR */

/* Field RSVD_DMARDLR definitions */
#define SPI_DMARDLR__RSVD_DMARDLR_POS              3
#define SPI_DMARDLR__RSVD_DMARDLR_WIDTH            29
#define SPI_DMARDLR__RSVD_DMARDLR_MASK             (0x1fffffff << SPI_DMARDLR__RSVD_DMARDLR_POS)
#define SPI_DMARDLR__RSVD_DMARDLR_SET(x)           (((x) & 0x1fffffff) <<       \
                                                   SPI_DMARDLR__RSVD_DMARDLR_POS)
#define SPI_DMARDLR__RSVD_DMARDLR_CLEAR            (~SPI_DMARDLR__RSVD_DMARDLR_MASK)
#define SPI_DMARDLR__RSVD_DMARDLR_RESET            0x0

/* Field DMARDL definitions */
#define SPI_DMARDLR__DMARDL_POS                    0
#define SPI_DMARDLR__DMARDL_WIDTH                  3
#define SPI_DMARDLR__DMARDL_MASK                   (0x7 << SPI_DMARDLR__DMARDL_POS)
#define SPI_DMARDLR__DMARDL_SET(x)                 (((x) & 0x7) << SPI_DMARDLR__DMARDL_POS)
#define SPI_DMARDLR__DMARDL_CLEAR                  (~SPI_DMARDLR__DMARDL_MASK)
#define SPI_DMARDLR__DMARDL_RESET                  0x0

/* Register IDR */
#define SPI_IDR_OFFSET                             0x58
#define SPI_IDR_SIZE                               32
#define SPI_IDR_RESET                              0xffffffff

/* Fields for register IDR */

/* Field IDCODE definitions */
#define SPI_IDR__IDCODE_POS                        0
#define SPI_IDR__IDCODE_WIDTH                      32
#define SPI_IDR__IDCODE_MASK                       (0xffffffff << SPI_IDR__IDCODE_POS)
#define SPI_IDR__IDCODE_SET(x)                     (((x) & 0xffffffff) << SPI_IDR__IDCODE_POS)
#define SPI_IDR__IDCODE_CLEAR                      (~SPI_IDR__IDCODE_MASK)
#define SPI_IDR__IDCODE_RESET                      0xffffffff

/* Register SSI_VERSION_ID */
#define SPI_SSI_VERSION_ID_OFFSET                  0x5c
#define SPI_SSI_VERSION_ID_SIZE                    32
#define SPI_SSI_VERSION_ID_RESET                   0x3430332a

/* Fields for register SSI_VERSION_ID */

/* Field SSI_COMP_VERSION definitions */
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_POS   0
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_WIDTH 32
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_MASK  (0xffffffff <<                          \
                                                   SPI_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_SET(x) (((x) & 0xffffffff) << \
                                                    SPI_SSI_VERSION_ID__SSI_COMP_VERSION_POS)
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_CLEAR  (~SPI_SSI_VERSION_ID__SSI_COMP_VERSION_MASK)
#define SPI_SSI_VERSION_ID__SSI_COMP_VERSION_RESET  0x3430332a

/* Register DR0 */
#define SPI_DR0_OFFSET                              0x60
#define SPI_DR0_SIZE                                32
#define SPI_DR0_RESET                               0x0

/* Fields for register DR0 */

/* Field DR definitions */
#define SPI_DR0__DR_POS                             0
#define SPI_DR0__DR_WIDTH                           32
#define SPI_DR0__DR_MASK                            (0xffffffff << SPI_DR0__DR_POS)
#define SPI_DR0__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR0__DR_POS)
#define SPI_DR0__DR_CLEAR                           (~SPI_DR0__DR_MASK)
#define SPI_DR0__DR_RESET                           0x0

/* Register DR1 */
#define SPI_DR1_OFFSET                              0x64
#define SPI_DR1_SIZE                                32
#define SPI_DR1_RESET                               0x0

/* Fields for register DR1 */

/* Field DR definitions */
#define SPI_DR1__DR_POS                             0
#define SPI_DR1__DR_WIDTH                           32
#define SPI_DR1__DR_MASK                            (0xffffffff << SPI_DR1__DR_POS)
#define SPI_DR1__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR1__DR_POS)
#define SPI_DR1__DR_CLEAR                           (~SPI_DR1__DR_MASK)
#define SPI_DR1__DR_RESET                           0x0

/* Register DR2 */
#define SPI_DR2_OFFSET                              0x68
#define SPI_DR2_SIZE                                32
#define SPI_DR2_RESET                               0x0

/* Fields for register DR2 */

/* Field DR definitions */
#define SPI_DR2__DR_POS                             0
#define SPI_DR2__DR_WIDTH                           32
#define SPI_DR2__DR_MASK                            (0xffffffff << SPI_DR2__DR_POS)
#define SPI_DR2__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR2__DR_POS)
#define SPI_DR2__DR_CLEAR                           (~SPI_DR2__DR_MASK)
#define SPI_DR2__DR_RESET                           0x0

/* Register DR3 */
#define SPI_DR3_OFFSET                              0x6c
#define SPI_DR3_SIZE                                32
#define SPI_DR3_RESET                               0x0

/* Fields for register DR3 */

/* Field DR definitions */
#define SPI_DR3__DR_POS                             0
#define SPI_DR3__DR_WIDTH                           32
#define SPI_DR3__DR_MASK                            (0xffffffff << SPI_DR3__DR_POS)
#define SPI_DR3__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR3__DR_POS)
#define SPI_DR3__DR_CLEAR                           (~SPI_DR3__DR_MASK)
#define SPI_DR3__DR_RESET                           0x0

/* Register DR4 */
#define SPI_DR4_OFFSET                              0x70
#define SPI_DR4_SIZE                                32
#define SPI_DR4_RESET                               0x0

/* Fields for register DR4 */

/* Field DR definitions */
#define SPI_DR4__DR_POS                             0
#define SPI_DR4__DR_WIDTH                           32
#define SPI_DR4__DR_MASK                            (0xffffffff << SPI_DR4__DR_POS)
#define SPI_DR4__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR4__DR_POS)
#define SPI_DR4__DR_CLEAR                           (~SPI_DR4__DR_MASK)
#define SPI_DR4__DR_RESET                           0x0

/* Register DR5 */
#define SPI_DR5_OFFSET                              0x74
#define SPI_DR5_SIZE                                32
#define SPI_DR5_RESET                               0x0

/* Fields for register DR5 */

/* Field DR definitions */
#define SPI_DR5__DR_POS                             0
#define SPI_DR5__DR_WIDTH                           32
#define SPI_DR5__DR_MASK                            (0xffffffff << SPI_DR5__DR_POS)
#define SPI_DR5__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR5__DR_POS)
#define SPI_DR5__DR_CLEAR                           (~SPI_DR5__DR_MASK)
#define SPI_DR5__DR_RESET                           0x0

/* Register DR6 */
#define SPI_DR6_OFFSET                              0x78
#define SPI_DR6_SIZE                                32
#define SPI_DR6_RESET                               0x0

/* Fields for register DR6 */

/* Field DR definitions */
#define SPI_DR6__DR_POS                             0
#define SPI_DR6__DR_WIDTH                           32
#define SPI_DR6__DR_MASK                            (0xffffffff << SPI_DR6__DR_POS)
#define SPI_DR6__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR6__DR_POS)
#define SPI_DR6__DR_CLEAR                           (~SPI_DR6__DR_MASK)
#define SPI_DR6__DR_RESET                           0x0

/* Register DR7 */
#define SPI_DR7_OFFSET                              0x7c
#define SPI_DR7_SIZE                                32
#define SPI_DR7_RESET                               0x0

/* Fields for register DR7 */

/* Field DR definitions */
#define SPI_DR7__DR_POS                             0
#define SPI_DR7__DR_WIDTH                           32
#define SPI_DR7__DR_MASK                            (0xffffffff << SPI_DR7__DR_POS)
#define SPI_DR7__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR7__DR_POS)
#define SPI_DR7__DR_CLEAR                           (~SPI_DR7__DR_MASK)
#define SPI_DR7__DR_RESET                           0x0

/* Register DR8 */
#define SPI_DR8_OFFSET                              0x80
#define SPI_DR8_SIZE                                32
#define SPI_DR8_RESET                               0x0

/* Fields for register DR8 */

/* Field DR definitions */
#define SPI_DR8__DR_POS                             0
#define SPI_DR8__DR_WIDTH                           32
#define SPI_DR8__DR_MASK                            (0xffffffff << SPI_DR8__DR_POS)
#define SPI_DR8__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR8__DR_POS)
#define SPI_DR8__DR_CLEAR                           (~SPI_DR8__DR_MASK)
#define SPI_DR8__DR_RESET                           0x0

/* Register DR9 */
#define SPI_DR9_OFFSET                              0x84
#define SPI_DR9_SIZE                                32
#define SPI_DR9_RESET                               0x0

/* Fields for register DR9 */

/* Field DR definitions */
#define SPI_DR9__DR_POS                             0
#define SPI_DR9__DR_WIDTH                           32
#define SPI_DR9__DR_MASK                            (0xffffffff << SPI_DR9__DR_POS)
#define SPI_DR9__DR_SET(x)                          (((x) & 0xffffffff) << SPI_DR9__DR_POS)
#define SPI_DR9__DR_CLEAR                           (~SPI_DR9__DR_MASK)
#define SPI_DR9__DR_RESET                           0x0

/* Register DR10 */
#define SPI_DR10_OFFSET                             0x88
#define SPI_DR10_SIZE                               32
#define SPI_DR10_RESET                              0x0

/* Fields for register DR10 */

/* Field DR definitions */
#define SPI_DR10__DR_POS                            0
#define SPI_DR10__DR_WIDTH                          32
#define SPI_DR10__DR_MASK                           (0xffffffff << SPI_DR10__DR_POS)
#define SPI_DR10__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR10__DR_POS)
#define SPI_DR10__DR_CLEAR                          (~SPI_DR10__DR_MASK)
#define SPI_DR10__DR_RESET                          0x0

/* Register DR11 */
#define SPI_DR11_OFFSET                             0x8c
#define SPI_DR11_SIZE                               32
#define SPI_DR11_RESET                              0x0

/* Fields for register DR11 */

/* Field DR definitions */
#define SPI_DR11__DR_POS                            0
#define SPI_DR11__DR_WIDTH                          32
#define SPI_DR11__DR_MASK                           (0xffffffff << SPI_DR11__DR_POS)
#define SPI_DR11__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR11__DR_POS)
#define SPI_DR11__DR_CLEAR                          (~SPI_DR11__DR_MASK)
#define SPI_DR11__DR_RESET                          0x0

/* Register DR12 */
#define SPI_DR12_OFFSET                             0x90
#define SPI_DR12_SIZE                               32
#define SPI_DR12_RESET                              0x0

/* Fields for register DR12 */

/* Field DR definitions */
#define SPI_DR12__DR_POS                            0
#define SPI_DR12__DR_WIDTH                          32
#define SPI_DR12__DR_MASK                           (0xffffffff << SPI_DR12__DR_POS)
#define SPI_DR12__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR12__DR_POS)
#define SPI_DR12__DR_CLEAR                          (~SPI_DR12__DR_MASK)
#define SPI_DR12__DR_RESET                          0x0

/* Register DR13 */
#define SPI_DR13_OFFSET                             0x94
#define SPI_DR13_SIZE                               32
#define SPI_DR13_RESET                              0x0

/* Fields for register DR13 */

/* Field DR definitions */
#define SPI_DR13__DR_POS                            0
#define SPI_DR13__DR_WIDTH                          32
#define SPI_DR13__DR_MASK                           (0xffffffff << SPI_DR13__DR_POS)
#define SPI_DR13__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR13__DR_POS)
#define SPI_DR13__DR_CLEAR                          (~SPI_DR13__DR_MASK)
#define SPI_DR13__DR_RESET                          0x0

/* Register DR14 */
#define SPI_DR14_OFFSET                             0x98
#define SPI_DR14_SIZE                               32
#define SPI_DR14_RESET                              0x0

/* Fields for register DR14 */

/* Field DR definitions */
#define SPI_DR14__DR_POS                            0
#define SPI_DR14__DR_WIDTH                          32
#define SPI_DR14__DR_MASK                           (0xffffffff << SPI_DR14__DR_POS)
#define SPI_DR14__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR14__DR_POS)
#define SPI_DR14__DR_CLEAR                          (~SPI_DR14__DR_MASK)
#define SPI_DR14__DR_RESET                          0x0

/* Register DR15 */
#define SPI_DR15_OFFSET                             0x9c
#define SPI_DR15_SIZE                               32
#define SPI_DR15_RESET                              0x0

/* Fields for register DR15 */

/* Field DR definitions */
#define SPI_DR15__DR_POS                            0
#define SPI_DR15__DR_WIDTH                          32
#define SPI_DR15__DR_MASK                           (0xffffffff << SPI_DR15__DR_POS)
#define SPI_DR15__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR15__DR_POS)
#define SPI_DR15__DR_CLEAR                          (~SPI_DR15__DR_MASK)
#define SPI_DR15__DR_RESET                          0x0

/* Register DR16 */
#define SPI_DR16_OFFSET                             0xa0
#define SPI_DR16_SIZE                               32
#define SPI_DR16_RESET                              0x0

/* Fields for register DR16 */

/* Field DR definitions */
#define SPI_DR16__DR_POS                            0
#define SPI_DR16__DR_WIDTH                          32
#define SPI_DR16__DR_MASK                           (0xffffffff << SPI_DR16__DR_POS)
#define SPI_DR16__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR16__DR_POS)
#define SPI_DR16__DR_CLEAR                          (~SPI_DR16__DR_MASK)
#define SPI_DR16__DR_RESET                          0x0

/* Register DR17 */
#define SPI_DR17_OFFSET                             0xa4
#define SPI_DR17_SIZE                               32
#define SPI_DR17_RESET                              0x0

/* Fields for register DR17 */

/* Field DR definitions */
#define SPI_DR17__DR_POS                            0
#define SPI_DR17__DR_WIDTH                          32
#define SPI_DR17__DR_MASK                           (0xffffffff << SPI_DR17__DR_POS)
#define SPI_DR17__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR17__DR_POS)
#define SPI_DR17__DR_CLEAR                          (~SPI_DR17__DR_MASK)
#define SPI_DR17__DR_RESET                          0x0

/* Register DR18 */
#define SPI_DR18_OFFSET                             0xa8
#define SPI_DR18_SIZE                               32
#define SPI_DR18_RESET                              0x0

/* Fields for register DR18 */

/* Field DR definitions */
#define SPI_DR18__DR_POS                            0
#define SPI_DR18__DR_WIDTH                          32
#define SPI_DR18__DR_MASK                           (0xffffffff << SPI_DR18__DR_POS)
#define SPI_DR18__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR18__DR_POS)
#define SPI_DR18__DR_CLEAR                          (~SPI_DR18__DR_MASK)
#define SPI_DR18__DR_RESET                          0x0

/* Register DR19 */
#define SPI_DR19_OFFSET                             0xac
#define SPI_DR19_SIZE                               32
#define SPI_DR19_RESET                              0x0

/* Fields for register DR19 */

/* Field DR definitions */
#define SPI_DR19__DR_POS                            0
#define SPI_DR19__DR_WIDTH                          32
#define SPI_DR19__DR_MASK                           (0xffffffff << SPI_DR19__DR_POS)
#define SPI_DR19__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR19__DR_POS)
#define SPI_DR19__DR_CLEAR                          (~SPI_DR19__DR_MASK)
#define SPI_DR19__DR_RESET                          0x0

/* Register DR20 */
#define SPI_DR20_OFFSET                             0xb0
#define SPI_DR20_SIZE                               32
#define SPI_DR20_RESET                              0x0

/* Fields for register DR20 */

/* Field DR definitions */
#define SPI_DR20__DR_POS                            0
#define SPI_DR20__DR_WIDTH                          32
#define SPI_DR20__DR_MASK                           (0xffffffff << SPI_DR20__DR_POS)
#define SPI_DR20__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR20__DR_POS)
#define SPI_DR20__DR_CLEAR                          (~SPI_DR20__DR_MASK)
#define SPI_DR20__DR_RESET                          0x0

/* Register DR21 */
#define SPI_DR21_OFFSET                             0xb4
#define SPI_DR21_SIZE                               32
#define SPI_DR21_RESET                              0x0

/* Fields for register DR21 */

/* Field DR definitions */
#define SPI_DR21__DR_POS                            0
#define SPI_DR21__DR_WIDTH                          32
#define SPI_DR21__DR_MASK                           (0xffffffff << SPI_DR21__DR_POS)
#define SPI_DR21__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR21__DR_POS)
#define SPI_DR21__DR_CLEAR                          (~SPI_DR21__DR_MASK)
#define SPI_DR21__DR_RESET                          0x0

/* Register DR22 */
#define SPI_DR22_OFFSET                             0xb8
#define SPI_DR22_SIZE                               32
#define SPI_DR22_RESET                              0x0

/* Fields for register DR22 */

/* Field DR definitions */
#define SPI_DR22__DR_POS                            0
#define SPI_DR22__DR_WIDTH                          32
#define SPI_DR22__DR_MASK                           (0xffffffff << SPI_DR22__DR_POS)
#define SPI_DR22__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR22__DR_POS)
#define SPI_DR22__DR_CLEAR                          (~SPI_DR22__DR_MASK)
#define SPI_DR22__DR_RESET                          0x0

/* Register DR23 */
#define SPI_DR23_OFFSET                             0xbc
#define SPI_DR23_SIZE                               32
#define SPI_DR23_RESET                              0x0

/* Fields for register DR23 */

/* Field DR definitions */
#define SPI_DR23__DR_POS                            0
#define SPI_DR23__DR_WIDTH                          32
#define SPI_DR23__DR_MASK                           (0xffffffff << SPI_DR23__DR_POS)
#define SPI_DR23__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR23__DR_POS)
#define SPI_DR23__DR_CLEAR                          (~SPI_DR23__DR_MASK)
#define SPI_DR23__DR_RESET                          0x0

/* Register DR24 */
#define SPI_DR24_OFFSET                             0xc0
#define SPI_DR24_SIZE                               32
#define SPI_DR24_RESET                              0x0

/* Fields for register DR24 */

/* Field DR definitions */
#define SPI_DR24__DR_POS                            0
#define SPI_DR24__DR_WIDTH                          32
#define SPI_DR24__DR_MASK                           (0xffffffff << SPI_DR24__DR_POS)
#define SPI_DR24__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR24__DR_POS)
#define SPI_DR24__DR_CLEAR                          (~SPI_DR24__DR_MASK)
#define SPI_DR24__DR_RESET                          0x0

/* Register DR25 */
#define SPI_DR25_OFFSET                             0xc4
#define SPI_DR25_SIZE                               32
#define SPI_DR25_RESET                              0x0

/* Fields for register DR25 */

/* Field DR definitions */
#define SPI_DR25__DR_POS                            0
#define SPI_DR25__DR_WIDTH                          32
#define SPI_DR25__DR_MASK                           (0xffffffff << SPI_DR25__DR_POS)
#define SPI_DR25__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR25__DR_POS)
#define SPI_DR25__DR_CLEAR                          (~SPI_DR25__DR_MASK)
#define SPI_DR25__DR_RESET                          0x0

/* Register DR26 */
#define SPI_DR26_OFFSET                             0xc8
#define SPI_DR26_SIZE                               32
#define SPI_DR26_RESET                              0x0

/* Fields for register DR26 */

/* Field DR definitions */
#define SPI_DR26__DR_POS                            0
#define SPI_DR26__DR_WIDTH                          32
#define SPI_DR26__DR_MASK                           (0xffffffff << SPI_DR26__DR_POS)
#define SPI_DR26__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR26__DR_POS)
#define SPI_DR26__DR_CLEAR                          (~SPI_DR26__DR_MASK)
#define SPI_DR26__DR_RESET                          0x0

/* Register DR27 */
#define SPI_DR27_OFFSET                             0xcc
#define SPI_DR27_SIZE                               32
#define SPI_DR27_RESET                              0x0

/* Fields for register DR27 */

/* Field DR definitions */
#define SPI_DR27__DR_POS                            0
#define SPI_DR27__DR_WIDTH                          32
#define SPI_DR27__DR_MASK                           (0xffffffff << SPI_DR27__DR_POS)
#define SPI_DR27__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR27__DR_POS)
#define SPI_DR27__DR_CLEAR                          (~SPI_DR27__DR_MASK)
#define SPI_DR27__DR_RESET                          0x0

/* Register DR28 */
#define SPI_DR28_OFFSET                             0xd0
#define SPI_DR28_SIZE                               32
#define SPI_DR28_RESET                              0x0

/* Fields for register DR28 */

/* Field DR definitions */
#define SPI_DR28__DR_POS                            0
#define SPI_DR28__DR_WIDTH                          32
#define SPI_DR28__DR_MASK                           (0xffffffff << SPI_DR28__DR_POS)
#define SPI_DR28__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR28__DR_POS)
#define SPI_DR28__DR_CLEAR                          (~SPI_DR28__DR_MASK)
#define SPI_DR28__DR_RESET                          0x0

/* Register DR29 */
#define SPI_DR29_OFFSET                             0xd4
#define SPI_DR29_SIZE                               32
#define SPI_DR29_RESET                              0x0

/* Fields for register DR29 */

/* Field DR definitions */
#define SPI_DR29__DR_POS                            0
#define SPI_DR29__DR_WIDTH                          32
#define SPI_DR29__DR_MASK                           (0xffffffff << SPI_DR29__DR_POS)
#define SPI_DR29__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR29__DR_POS)
#define SPI_DR29__DR_CLEAR                          (~SPI_DR29__DR_MASK)
#define SPI_DR29__DR_RESET                          0x0

/* Register DR30 */
#define SPI_DR30_OFFSET                             0xd8
#define SPI_DR30_SIZE                               32
#define SPI_DR30_RESET                              0x0

/* Fields for register DR30 */

/* Field DR definitions */
#define SPI_DR30__DR_POS                            0
#define SPI_DR30__DR_WIDTH                          32
#define SPI_DR30__DR_MASK                           (0xffffffff << SPI_DR30__DR_POS)
#define SPI_DR30__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR30__DR_POS)
#define SPI_DR30__DR_CLEAR                          (~SPI_DR30__DR_MASK)
#define SPI_DR30__DR_RESET                          0x0

/* Register DR31 */
#define SPI_DR31_OFFSET                             0xdc
#define SPI_DR31_SIZE                               32
#define SPI_DR31_RESET                              0x0

/* Fields for register DR31 */

/* Field DR definitions */
#define SPI_DR31__DR_POS                            0
#define SPI_DR31__DR_WIDTH                          32
#define SPI_DR31__DR_MASK                           (0xffffffff << SPI_DR31__DR_POS)
#define SPI_DR31__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR31__DR_POS)
#define SPI_DR31__DR_CLEAR                          (~SPI_DR31__DR_MASK)
#define SPI_DR31__DR_RESET                          0x0

/* Register DR32 */
#define SPI_DR32_OFFSET                             0xe0
#define SPI_DR32_SIZE                               32
#define SPI_DR32_RESET                              0x0

/* Fields for register DR32 */

/* Field DR definitions */
#define SPI_DR32__DR_POS                            0
#define SPI_DR32__DR_WIDTH                          32
#define SPI_DR32__DR_MASK                           (0xffffffff << SPI_DR32__DR_POS)
#define SPI_DR32__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR32__DR_POS)
#define SPI_DR32__DR_CLEAR                          (~SPI_DR32__DR_MASK)
#define SPI_DR32__DR_RESET                          0x0

/* Register DR33 */
#define SPI_DR33_OFFSET                             0xe4
#define SPI_DR33_SIZE                               32
#define SPI_DR33_RESET                              0x0

/* Fields for register DR33 */

/* Field DR definitions */
#define SPI_DR33__DR_POS                            0
#define SPI_DR33__DR_WIDTH                          32
#define SPI_DR33__DR_MASK                           (0xffffffff << SPI_DR33__DR_POS)
#define SPI_DR33__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR33__DR_POS)
#define SPI_DR33__DR_CLEAR                          (~SPI_DR33__DR_MASK)
#define SPI_DR33__DR_RESET                          0x0

/* Register DR34 */
#define SPI_DR34_OFFSET                             0xe8
#define SPI_DR34_SIZE                               32
#define SPI_DR34_RESET                              0x0

/* Fields for register DR34 */

/* Field DR definitions */
#define SPI_DR34__DR_POS                            0
#define SPI_DR34__DR_WIDTH                          32
#define SPI_DR34__DR_MASK                           (0xffffffff << SPI_DR34__DR_POS)
#define SPI_DR34__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR34__DR_POS)
#define SPI_DR34__DR_CLEAR                          (~SPI_DR34__DR_MASK)
#define SPI_DR34__DR_RESET                          0x0

/* Register DR35 */
#define SPI_DR35_OFFSET                             0xec
#define SPI_DR35_SIZE                               32
#define SPI_DR35_RESET                              0x0

/* Fields for register DR35 */

/* Field DR definitions */
#define SPI_DR35__DR_POS                            0
#define SPI_DR35__DR_WIDTH                          32
#define SPI_DR35__DR_MASK                           (0xffffffff << SPI_DR35__DR_POS)
#define SPI_DR35__DR_SET(x)                         (((x) & 0xffffffff) << SPI_DR35__DR_POS)
#define SPI_DR35__DR_CLEAR                          (~SPI_DR35__DR_MASK)
#define SPI_DR35__DR_RESET                          0x0

/* Register RX_SAMPLE_DLY */
#define SPI_RX_SAMPLE_DLY_OFFSET                    0xf0
#define SPI_RX_SAMPLE_DLY_SIZE                      32
#define SPI_RX_SAMPLE_DLY_RESET                     0x0

/* Fields for register RX_SAMPLE_DLY */

/* Field RSVD_RX_SAMPLE_DLY definitions */
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS    8
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_WIDTH  24
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_MASK   (0xffffff <<                            \
                                                     SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS)
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_SET(x) (((x) & 0xffffff) <<                     \
                                                     SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_POS)
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_CLEAR  (~SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_MASK)
#define SPI_RX_SAMPLE_DLY__RSVD_RX_SAMPLE_DLY_RESET  0x0

/* Field RSD definitions */
#define SPI_RX_SAMPLE_DLY__RSD_POS                  0
#define SPI_RX_SAMPLE_DLY__RSD_WIDTH                8
#define SPI_RX_SAMPLE_DLY__RSD_MASK                 (0xff << SPI_RX_SAMPLE_DLY__RSD_POS)
#define SPI_RX_SAMPLE_DLY__RSD_SET(x)               (((x) & 0xff) << SPI_RX_SAMPLE_DLY__RSD_POS)
#define SPI_RX_SAMPLE_DLY__RSD_CLEAR                (~SPI_RX_SAMPLE_DLY__RSD_MASK)
#define SPI_RX_SAMPLE_DLY__RSD_RESET                0x0

/* Register RSVD */
#define SPI_RSVD_OFFSET                             0xfc
#define SPI_RSVD_SIZE                               32
#define SPI_RSVD_RESET                              0x0

/* Fields for register RSVD */

/* Field RSVD definitions */
#define SPI_RSVD__RSVD_POS                          0
#define SPI_RSVD__RSVD_WIDTH                        32
#define SPI_RSVD__RSVD_MASK                         (0xffffffff << SPI_RSVD__RSVD_POS)
#define SPI_RSVD__RSVD_SET(x)                       (((x) & 0xffffffff) << SPI_RSVD__RSVD_POS)
#define SPI_RSVD__RSVD_CLEAR                        (~SPI_RSVD__RSVD_MASK)
#define SPI_RSVD__RSVD_RESET                        0x0

/* For SPI HW Register and Field Access */
#define SPI_REG_FIELD_MASK(reg, field)              SPI_##reg##__##field##_MASK
#define SPI_REG_FIELD_POS(reg, field)               SPI_##reg##__##field##_POS
#define SPI_REG_FIELD_CLEAR(reg, field)             SPI_##reg##__##field##_CLEAR
#define SPI_REG_FIELD_WIDTH(reg, field)             SPI_##reg##__##field##_WIDTH
#define SPI_REG_FIELD_SET(reg, field, x)            SPI_##reg##__##field##_SET(x)

#define SPI_REG_GET_FIELD(reg, reg_val, field) \
    (((reg_val) & SPI_REG_FIELD_MASK(reg, field)) >> SPI_REG_FIELD_POS(reg, field))

#define SPI_REG_SET_FIELD(reg, base_addr, field, value)   \
    do {                                                  \
        uint32_t temp = (base_addr)->reg;                 \
        temp &= SPI_REG_FIELD_CLEAR(reg, field);          \
        temp |= SPI_REG_FIELD_SET(reg, field, value);     \
        (base_addr)->reg = temp;                          \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* _SPI_REGISTERS_H_ */