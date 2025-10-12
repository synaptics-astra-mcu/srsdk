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

#ifndef _UART_REGISTERS_H_
#define _UART_REGISTERS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include "syna_device.h"

/*******************************************************************************
*                               UART REGISTERS
*******************************************************************************/
typedef struct
{
  /* RBR / THR / DLL Register (32-bit) */
  union
  {
    __I uint32_t RBR;               /* (R) RBR Register */
    __IO uint32_t THR;              /* (R/W) THR Register */
    __O uint32_t DLL;               /* (W) DLL Register */
  };

  /* IER / DLH Register (32-bit) */
  union
  {
    __IO uint32_t IER;              /* (R/W) IER Register */
    __IO uint32_t DLH;              /* (R/W) DLH Register */
  };

  /* IIR / FCR Register (32-bit) */
  union
  {
    __IO uint32_t IIR;             /* (R) IIR Register */
    __IO uint32_t FCR;             /* (R/W) FCR Register */
  };
  /* LCR Register (32-bit) */
  __IO uint32_t LCR;               /* (R/W) LCR Register */

  /* MCR Register (32-bit) */
  __IO uint32_t MCR;               /* (R/W) MCR Register */

  /* LSR Register (32-bit) */
  __I uint32_t LSR;                /* (R) LSR Register */

  /* MSR Register (32-bit) */
  __I uint32_t MSR;                /* (R) MSR Register */

  /* SCR Register (32-bit) */
  __IO uint32_t SCR;               /* (R/W) SCR Register */

  uint32_t RESERVED_0[4];          /* Reserved memory space to match the register offset */

  /* SRBR0/STHR0 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR0;            /* (R) SRBR0 Register */
    __O uint32_t STHR0;            /* (W) STHR0 Register */
  };

  /* SRBR1/STHR1 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR1;            /* (R) SRBR1 Register */
    __O uint32_t STHR1;            /* (W) STHR1 Register */
  };

  /* SRBR2/STHR2 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR2;            /* (R) SRBR2 Register */
    __O uint32_t STHR2;            /* (W) STHR2 Register */
  };

  /* SRBR3/STHR3 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR3;            /* (R) SRBR3 Register */
    __O uint32_t STHR3;            /* (W) STHR3 Register */
  };

  /* SRBR4/STHR4 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR4;            /* (R) SRBR4 Register */
    __O uint32_t STHR4;            /* (W) STHR4 Register */
  };

  /* SRBR5/STHR5 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR5;            /* (R) SRBR5 Register */
    __O uint32_t STHR5;            /* (W) STHR5 Register */
  };

  /* SRBR6/STHR6 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR6;            /* (R) SRBR6 Register */
    __O uint32_t STHR6;            /* (W) STHR6 Register */
  };

  /* SRBR7/STHR7 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR7;            /* (R) SRBR7 Register */
    __O uint32_t STHR7;            /* (W) STHR7 Register */
  };

  /* SRBR8/STHR8 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR8;            /* (R) SRBR8 Register */
    __O uint32_t STHR8;            /* (W) STHR8 Register */
  };

  /* SRBR9/STHR9 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR9;            /* (R) SRBR9 Register */
    __O uint32_t STHR9;            /* (W) STHR9 Register */
  };

  /* SRBR10/STHR10 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR10;           /* (R) SRBR10 Register */
    __O uint32_t STHR10;           /* (W) STHR10 Register */
  };

  /* SRBR11/STHR11 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR11;           /* (R) SRBR11 Register */
    __O uint32_t STHR11;           /* (W) STHR11 Register */
  };

  /* SRBR12/STHR12 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR12;           /* (R) SRBR12 Register */
    __O uint32_t STHR12;           /* (W) STHR12 Register */
  };

  /* SRBR13/STHR13 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR13;           /* (R) SRBR13 Register */
    __O uint32_t STHR13;           /* (W) STHR13 Register */
  };

  /* SRBR14/STHR14 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR14;           /* (R) SRBR14 Register */
    __O uint32_t STHR14;           /* (W) STHR14 Register */
  };

  /* SRBR15/STHR15 Register Pair (32-bit) */
  union
  {
    __I uint32_t SRBR15;           /* (R) SRBR15 Register */
    __O uint32_t STHR15;           /* (W) STHR15 Register */
  };

  /* FAR Register (32-bit) */
  __IO uint32_t FAR;               /* (R/W) FAR Register */

  uint32_t RESERVED_1[2];          /* Reserved memory space to match the register offset */

  /* USR Register (32-bit) */
  __I uint32_t USR;                /* (R) USR Register */

  /* TFL Register (32-bit) */
  __I uint32_t TFL;                /* (R) TFL Register */

  /* RFL Register (32-bit) */
  __I uint32_t RFL;                /* (R) RFL Register */

  /* SRR Register (32-bit) */
  __IO uint32_t SRR;               /* (R/W) SRR Register */

  /* SRTS Register (32-bit) */
  __IO uint32_t SRTS;              /* (R/W) SRTS Register */

  /* SBCR Register (32-bit) */
  __IO uint32_t SBCR;              /* (R/W) SBCR Register */

  /* SDMAM Register (32-bit) */
  __IO uint32_t SDMAM;             /* (R/W) SDMAM Register */

  /* SFE Register (32-bit) */
  __IO uint32_t SFE;               /* (R/W) SFE Register */

  /* SRT Register (32-bit) */
  __IO uint32_t SRT;               /* (R/W) SRT Register */

  /* STET Register (32-bit) */
  __IO uint32_t STET;              /* (R/W) STET Register */

  /* HTX Register (32-bit) */
  __IO uint32_t HTX;               /* (R/W) HTX Register */

  /* DMASA Register (32-bit) */
  __IO uint32_t DMASA;             /* (R/W) DMASA Register */

  uint32_t RESERVED_2[5];          /* Reserved memory space to match the register offset */

  /* DLF Register (32-bit) */
  __IO uint32_t DLF;               /* (R/W) DLF Register */

  uint32_t RESERVED_3[4];          /* Reserved memory space to match the register offset */

  /* REG_TIMEOUT_RST Register (32-bit) */
  __IO uint32_t REG_TIMEOUT_RST;   /* (R/W) REG_TIMEOUT_RST Register */

  uint32_t RESERVED_4[7];          /* Reserved memory space to match the register offset */

  /* CPR Register (32-bit) */
  __I uint32_t CPR;                /* (R) CPR Register */

  /* UCV Register (32-bit) */
  __I uint32_t UCV;                /* (R) UCV Register */

  /* CTR Register (32-bit) */
  __I uint32_t CTR;                /* (R) CTR Register */
} UART_REG_TYPE;


#define UART_RBR(base)                (((UART_REG_TYPE *)(base))->RBR)
#define UART_THR(base)                (((UART_REG_TYPE *)(base))->THR)
#define UART_DLL(base)                (((UART_REG_TYPE *)(base))->DLL)
#define UART_IER(base)                (((UART_REG_TYPE *)(base))->IER)
#define UART_DLH(base)                (((UART_REG_TYPE *)(base))->DLH)
#define UART_IIR(base)                (((UART_REG_TYPE *)(base))->IIR)
#define UART_FCR(base)                (((UART_REG_TYPE *)(base))->FCR)
#define UART_LCR(base)                (((UART_REG_TYPE *)(base))->LCR)
#define UART_MCR(base)                (((UART_REG_TYPE *)(base))->MCR)
#define UART_LSR(base)                (((UART_REG_TYPE *)(base))->LSR)
#define UART_MSR(base)                (((UART_REG_TYPE *)(base))->MSR)
#define UART_SCR(base)                (((UART_REG_TYPE *)(base))->SCR)
#define UART_SRBR0(base)              (((UART_REG_TYPE *)(base))->SRBR0)
#define UART_STHR0(base)              (((UART_REG_TYPE *)(base))->STHR0)
#define UART_SRBR1(base)              (((UART_REG_TYPE *)(base))->SRBR1)
#define UART_STHR1(base)              (((UART_REG_TYPE *)(base))->STHR1)
#define UART_SRBR2(base)              (((UART_REG_TYPE *)(base))->SRBR2)
#define UART_STHR2(base)              (((UART_REG_TYPE *)(base))->STHR2)
#define UART_SRBR3(base)              (((UART_REG_TYPE *)(base))->SRBR3)
#define UART_STHR3(base)              (((UART_REG_TYPE *)(base))->STHR3)
#define UART_SRBR4(base)              (((UART_REG_TYPE *)(base))->SRBR4)
#define UART_STHR4(base)              (((UART_REG_TYPE *)(base))->STHR4)
#define UART_SRBR5(base)              (((UART_REG_TYPE *)(base))->SRBR5)
#define UART_STHR5(base)              (((UART_REG_TYPE *)(base))->STHR5)
#define UART_SRBR6(base)              (((UART_REG_TYPE *)(base))->SRBR6)
#define UART_STHR6(base)              (((UART_REG_TYPE *)(base))->STHR6)
#define UART_SRBR7(base)              (((UART_REG_TYPE *)(base))->SRBR7)
#define UART_STHR7(base)              (((UART_REG_TYPE *)(base))->STHR7)
#define UART_SRBR8(base)              (((UART_REG_TYPE *)(base))->SRBR8)
#define UART_STHR8(base)              (((UART_REG_TYPE *)(base))->STHR8)
#define UART_SRBR9(base)              (((UART_REG_TYPE *)(base))->SRBR9)
#define UART_STHR9(base)              (((UART_REG_TYPE *)(base))->STHR9)
#define UART_SRBR10(base)             (((UART_REG_TYPE *)(base))->SRBR10)
#define UART_STHR10(base)             (((UART_REG_TYPE *)(base))->STHR10)
#define UART_SRBR11(base)             (((UART_REG_TYPE *)(base))->SRBR11)
#define UART_STHR11(base)             (((UART_REG_TYPE *)(base))->STHR11)
#define UART_SRBR12(base)             (((UART_REG_TYPE *)(base))->SRBR12)
#define UART_STHR12(base)             (((UART_REG_TYPE *)(base))->STHR12)
#define UART_SRBR13(base)             (((UART_REG_TYPE *)(base))->SRBR13)
#define UART_STHR13(base)             (((UART_REG_TYPE *)(base))->STHR13)
#define UART_SRBR14(base)             (((UART_REG_TYPE *)(base))->SRBR14)
#define UART_STHR14(base)             (((UART_REG_TYPE *)(base))->STHR14)
#define UART_SRBR15(base)             (((UART_REG_TYPE *)(base))->SRBR15)
#define UART_STHR15(base)             (((UART_REG_TYPE *)(base))->STHR15)
#define UART_FAR(base)                (((UART_REG_TYPE *)(base))->FAR)
#define UART_USR(base)                (((UART_REG_TYPE *)(base))->USR)
#define UART_TFL(base)                (((UART_REG_TYPE *)(base))->TFL)
#define UART_RFL(base)                (((UART_REG_TYPE *)(base))->RFL)
#define UART_SRR(base)                (((UART_REG_TYPE *)(base))->SRR)
#define UART_SRTS(base)               (((UART_REG_TYPE *)(base))->SRTS)
#define UART_SBCR(base)               (((UART_REG_TYPE *)(base))->SBCR)
#define UART_SDMAM(base)              (((UART_REG_TYPE *)(base))->SDMAM)
#define UART_SFE(base)                (((UART_REG_TYPE *)(base))->SFE)
#define UART_SRT(base)                (((UART_REG_TYPE *)(base))->SRT)
#define UART_STET(base)               (((UART_REG_TYPE *)(base))->STET)
#define UART_HTX(base)                (((UART_REG_TYPE *)(base))->HTX)
#define UART_DMASA(base)              (((UART_REG_TYPE *)(base))->DMASA)
#define UART_DLF(base)                (((UART_REG_TYPE *)(base))->DLF)
#define UART_REG_TIMEOUT_RST(base)    (((UART_REG_TYPE *)(base))->REG_TIMEOUT_RST)
#define UART_CPR(base)                (((UART_REG_TYPE *)(base))->CPR)
#define UART_UCV(base)                (((UART_REG_TYPE *)(base))->UCV)
#define UART_CTR(base)                (((UART_REG_TYPE *)(base))->CTR)

/* UART Register Details */

/* Fields for register RBR */

/* Field RSVD_RBR definitions */
#define UART_RBR__RSVD_RBR_POS                      8
#define UART_RBR__RSVD_RBR_WIDTH                    24
#define UART_RBR__RSVD_RBR_MASK                     (0xffffff << UART_RBR__RSVD_RBR_POS)
#define UART_RBR__RSVD_RBR_SET(x)                   (((x) & 0xffffff ) << UART_RBR__RSVD_RBR_POS)
#define UART_RBR__RSVD_RBR_CLEAR                    (~UART_RBR__RSVD_RBR_MASK)
#define UART_RBR__RSVD_RBR_RESET                    0x0

/* Field RBR definitions */
#define UART_RBR__RBR_POS                           0
#define UART_RBR__RBR_WIDTH                         8
#define UART_RBR__RBR_MASK                          (0xff << UART_RBR__RBR_POS)
#define UART_RBR__RBR_SET(x)                        (((x) & 0xff ) << UART_RBR__RBR_POS)
#define UART_RBR__RBR_CLEAR                         (~UART_RBR__RBR_MASK)
#define UART_RBR__RBR_RESET                         0x0

/* Fields for register THR */

/* Field RSVD_THR definitions */
#define UART_THR__RSVD_THR_POS                      8
#define UART_THR__RSVD_THR_WIDTH                    24
#define UART_THR__RSVD_THR_MASK                     (0xffffff << UART_THR__RSVD_THR_POS)
#define UART_THR__RSVD_THR_SET(x)                   (((x) & 0xffffff ) << UART_THR__RSVD_THR_POS)
#define UART_THR__RSVD_THR_CLEAR                    (~UART_THR__RSVD_THR_MASK)
#define UART_THR__RSVD_THR_RESET                    0x0

/* Field THR definitions */
#define UART_THR__THR_POS                           0
#define UART_THR__THR_WIDTH                         8
#define UART_THR__THR_MASK                          (0xff << UART_THR__THR_POS)
#define UART_THR__THR_SET(x)                        (((x) & 0xff ) << UART_THR__THR_POS)
#define UART_THR__THR_CLEAR                         (~UART_THR__THR_MASK)
#define UART_THR__THR_RESET                         0x0

/* Fields for register DLL */

/* Field RSVD_DLL_31to8 definitions */
#define UART_DLL__RSVD_DLL_31to8_POS                8
#define UART_DLL__RSVD_DLL_31to8_WIDTH              24
#define UART_DLL__RSVD_DLL_31to8_MASK               (0xffffff << UART_DLL__RSVD_DLL_31to8_POS)
#define UART_DLL__RSVD_DLL_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                      UART_DLL__RSVD_DLL_31to8_POS)
#define UART_DLL__RSVD_DLL_31to8_CLEAR              (~UART_DLL__RSVD_DLL_31to8_MASK)
#define UART_DLL__RSVD_DLL_31to8_RESET              0x0

/* Field DLL definitions */
#define UART_DLL__DLL_POS                           0
#define UART_DLL__DLL_WIDTH                         8
#define UART_DLL__DLL_MASK                          (0xff << UART_DLL__DLL_POS)
#define UART_DLL__DLL_SET(x)                        (((x) & 0xff ) << UART_DLL__DLL_POS)
#define UART_DLL__DLL_CLEAR                         (~UART_DLL__DLL_MASK)
#define UART_DLL__DLL_RESET                         0x0

/* Fields for register IER */

/* Field RSVD_IER_31to8 definitions */
#define UART_IER__RSVD_IER_31to8_POS                8
#define UART_IER__RSVD_IER_31to8_WIDTH              24
#define UART_IER__RSVD_IER_31to8_MASK               (0xffffff << UART_IER__RSVD_IER_31to8_POS)
#define UART_IER__RSVD_IER_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                      UART_IER__RSVD_IER_31to8_POS)
#define UART_IER__RSVD_IER_31to8_CLEAR              (~UART_IER__RSVD_IER_31to8_MASK)
#define UART_IER__RSVD_IER_31to8_RESET              0x0

/* Field PTIME definitions */
#define UART_IER__PTIME_POS                         7
#define UART_IER__PTIME_WIDTH                       1
#define UART_IER__PTIME_MASK                        (0x1 << UART_IER__PTIME_POS)
#define UART_IER__PTIME_SET(x)                      (((x) & 0x1 ) << UART_IER__PTIME_POS)
#define UART_IER__PTIME_CLEAR                       (~UART_IER__PTIME_MASK)
#define UART_IER__PTIME_RESET                       0x0

/* Field RSVD_IER_6to5 definitions */
#define UART_IER__RSVD_IER_6to5_POS                 5
#define UART_IER__RSVD_IER_6to5_WIDTH               2
#define UART_IER__RSVD_IER_6to5_MASK                (0x3 << UART_IER__RSVD_IER_6to5_POS)
#define UART_IER__RSVD_IER_6to5_SET(x)              (((x) & 0x3 ) << UART_IER__RSVD_IER_6to5_POS)
#define UART_IER__RSVD_IER_6to5_CLEAR               (~UART_IER__RSVD_IER_6to5_MASK)
#define UART_IER__RSVD_IER_6to5_RESET               0x0

/* Field ELCOLR definitions */
#define UART_IER__ELCOLR_POS                        4
#define UART_IER__ELCOLR_WIDTH                      1
#define UART_IER__ELCOLR_MASK                       (0x1 << UART_IER__ELCOLR_POS)
#define UART_IER__ELCOLR_SET(x)                     (((x) & 0x1 ) << UART_IER__ELCOLR_POS)
#define UART_IER__ELCOLR_CLEAR                      (~UART_IER__ELCOLR_MASK)
#define UART_IER__ELCOLR_RESET                      0x0

/* Field EDSSI definitions */
#define UART_IER__EDSSI_POS                         3
#define UART_IER__EDSSI_WIDTH                       1
#define UART_IER__EDSSI_MASK                        (0x1 << UART_IER__EDSSI_POS)
#define UART_IER__EDSSI_SET(x)                      (((x) & 0x1 ) << UART_IER__EDSSI_POS)
#define UART_IER__EDSSI_CLEAR                       (~UART_IER__EDSSI_MASK)
#define UART_IER__EDSSI_RESET                       0x0

/* Field ELSI definitions */
#define UART_IER__ELSI_POS                          2
#define UART_IER__ELSI_WIDTH                        1
#define UART_IER__ELSI_MASK                         (0x1 << UART_IER__ELSI_POS)
#define UART_IER__ELSI_SET(x)                       (((x) & 0x1 ) << UART_IER__ELSI_POS)
#define UART_IER__ELSI_CLEAR                        (~UART_IER__ELSI_MASK)
#define UART_IER__ELSI_RESET                        0x0

/* Field ETBEI definitions */
#define UART_IER__ETBEI_POS                         1
#define UART_IER__ETBEI_WIDTH                       1
#define UART_IER__ETBEI_MASK                        (0x1 << UART_IER__ETBEI_POS)
#define UART_IER__ETBEI_SET(x)                      (((x) & 0x1 ) << UART_IER__ETBEI_POS)
#define UART_IER__ETBEI_CLEAR                       (~UART_IER__ETBEI_MASK)
#define UART_IER__ETBEI_RESET                       0x0

/* Field ERBFI definitions */
#define UART_IER__ERBFI_POS                         0
#define UART_IER__ERBFI_WIDTH                       1
#define UART_IER__ERBFI_MASK                        (0x1 << UART_IER__ERBFI_POS)
#define UART_IER__ERBFI_SET(x)                      (((x) & 0x1 ) << UART_IER__ERBFI_POS)
#define UART_IER__ERBFI_CLEAR                       (~UART_IER__ERBFI_MASK)
#define UART_IER__ERBFI_RESET                       0x0

/* Fields for register DLH */

/* Field RSVD_DLH definitions */
#define UART_DLH__RSVD_DLH_POS                      8
#define UART_DLH__RSVD_DLH_WIDTH                    24
#define UART_DLH__RSVD_DLH_MASK                     (0xffffff << UART_DLH__RSVD_DLH_POS)
#define UART_DLH__RSVD_DLH_SET(x)                   (((x) & 0xffffff ) << UART_DLH__RSVD_DLH_POS)
#define UART_DLH__RSVD_DLH_CLEAR                    (~UART_DLH__RSVD_DLH_MASK)
#define UART_DLH__RSVD_DLH_RESET                    0x0

/* Field dlh definitions */
#define UART_DLH__dlh_POS                           0
#define UART_DLH__dlh_WIDTH                         8
#define UART_DLH__dlh_MASK                          (0xff << UART_DLH__dlh_POS)
#define UART_DLH__dlh_SET(x)                        (((x) & 0xff ) << UART_DLH__dlh_POS)
#define UART_DLH__dlh_CLEAR                         (~UART_DLH__dlh_MASK)
#define UART_DLH__dlh_RESET                         0x0

/* Fields for register IIR */

/* Field RSVD_IIR_31to8 definitions */
#define UART_IIR__RSVD_IIR_31to8_POS                8
#define UART_IIR__RSVD_IIR_31to8_WIDTH              24
#define UART_IIR__RSVD_IIR_31to8_MASK               (0xffffff << UART_IIR__RSVD_IIR_31to8_POS)
#define UART_IIR__RSVD_IIR_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                      UART_IIR__RSVD_IIR_31to8_POS)
#define UART_IIR__RSVD_IIR_31to8_CLEAR              (~UART_IIR__RSVD_IIR_31to8_MASK)
#define UART_IIR__RSVD_IIR_31to8_RESET              0x0

/* Field FIFOSE definitions */
#define UART_IIR__FIFOSE_POS                        6
#define UART_IIR__FIFOSE_WIDTH                      2
#define UART_IIR__FIFOSE_MASK                       (0x3 << UART_IIR__FIFOSE_POS)
#define UART_IIR__FIFOSE_SET(x)                     (((x) & 0x3 ) << UART_IIR__FIFOSE_POS)
#define UART_IIR__FIFOSE_CLEAR                      (~UART_IIR__FIFOSE_MASK)
#define UART_IIR__FIFOSE_RESET                      0x0

/* Field RSVD_IIR_5to4 definitions */
#define UART_IIR__RSVD_IIR_5to4_POS                 4
#define UART_IIR__RSVD_IIR_5to4_WIDTH               2
#define UART_IIR__RSVD_IIR_5to4_MASK                (0x3 << UART_IIR__RSVD_IIR_5to4_POS)
#define UART_IIR__RSVD_IIR_5to4_SET(x)              (((x) & 0x3 ) << UART_IIR__RSVD_IIR_5to4_POS)
#define UART_IIR__RSVD_IIR_5to4_CLEAR               (~UART_IIR__RSVD_IIR_5to4_MASK)
#define UART_IIR__RSVD_IIR_5to4_RESET               0x0

/* Field IID definitions */
#define UART_IIR__IID_POS                           0
#define UART_IIR__IID_WIDTH                         4
#define UART_IIR__IID_MASK                          (0xf << UART_IIR__IID_POS)
#define UART_IIR__IID_SET(x)                        (((x) & 0xf ) << UART_IIR__IID_POS)
#define UART_IIR__IID_CLEAR                         (~UART_IIR__IID_MASK)
#define UART_IIR__IID_RESET                         0x1

/* Fields for register FCR */

/* Field RSVD_FCR_31to8 definitions */
#define UART_FCR__RSVD_FCR_31to8_POS                8
#define UART_FCR__RSVD_FCR_31to8_WIDTH              24
#define UART_FCR__RSVD_FCR_31to8_MASK               (0xffffff << UART_FCR__RSVD_FCR_31to8_POS)
#define UART_FCR__RSVD_FCR_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_FCR__RSVD_FCR_31to8_POS)
#define UART_FCR__RSVD_FCR_31to8_CLEAR              (~UART_FCR__RSVD_FCR_31to8_MASK)
#define UART_FCR__RSVD_FCR_31to8_RESET              0x0

/* Field RT definitions */
#define UART_FCR__RT_POS                            6
#define UART_FCR__RT_WIDTH                          2
#define UART_FCR__RT_MASK                           (0x3 << UART_FCR__RT_POS)
#define UART_FCR__RT_SET(x)                         (((x) & 0x3 ) << UART_FCR__RT_POS)
#define UART_FCR__RT_CLEAR                          (~UART_FCR__RT_MASK)
#define UART_FCR__RT_RESET                          0x0

/* Field TET definitions */
#define UART_FCR__TET_POS                           4
#define UART_FCR__TET_WIDTH                         2
#define UART_FCR__TET_MASK                          (0x3 << UART_FCR__TET_POS)
#define UART_FCR__TET_SET(x)                        (((x) & 0x3 ) << UART_FCR__TET_POS)
#define UART_FCR__TET_CLEAR                         (~UART_FCR__TET_MASK)
#define UART_FCR__TET_RESET                         0x0

/* Field DMAM definitions */
#define UART_FCR__DMAM_POS                          3
#define UART_FCR__DMAM_WIDTH                        1
#define UART_FCR__DMAM_MASK                         (0x1 << UART_FCR__DMAM_POS)
#define UART_FCR__DMAM_SET(x)                       (((x) & 0x1 ) << UART_FCR__DMAM_POS)
#define UART_FCR__DMAM_CLEAR                        (~UART_FCR__DMAM_MASK)
#define UART_FCR__DMAM_RESET                        0x0

/* Field XFIFOR definitions */
#define UART_FCR__XFIFOR_POS                        2
#define UART_FCR__XFIFOR_WIDTH                      1
#define UART_FCR__XFIFOR_MASK                       (0x1 << UART_FCR__XFIFOR_POS)
#define UART_FCR__XFIFOR_SET(x)                     (((x) & 0x1 ) << UART_FCR__XFIFOR_POS)
#define UART_FCR__XFIFOR_CLEAR                      (~UART_FCR__XFIFOR_MASK)
#define UART_FCR__XFIFOR_RESET                      0x0

/* Field RFIFOR definitions */
#define UART_FCR__RFIFOR_POS                        1
#define UART_FCR__RFIFOR_WIDTH                      1
#define UART_FCR__RFIFOR_MASK                       (0x1 << UART_FCR__RFIFOR_POS)
#define UART_FCR__RFIFOR_SET(x)                     (((x) & 0x1 ) << UART_FCR__RFIFOR_POS)
#define UART_FCR__RFIFOR_CLEAR                      (~UART_FCR__RFIFOR_MASK)
#define UART_FCR__RFIFOR_RESET                      0x0

/* Field FIFOE definitions */
#define UART_FCR__FIFOE_POS                         0
#define UART_FCR__FIFOE_WIDTH                       1
#define UART_FCR__FIFOE_MASK                        (0x1 << UART_FCR__FIFOE_POS)
#define UART_FCR__FIFOE_SET(x)                      (((x) & 0x1 ) << UART_FCR__FIFOE_POS)
#define UART_FCR__FIFOE_CLEAR                       (~UART_FCR__FIFOE_MASK)
#define UART_FCR__FIFOE_RESET                       0x0

/* Fields for register LCR */

/* Field RSVD_LCR_31to8 definitions */
#define UART_LCR__RSVD_LCR_31to8_POS                8
#define UART_LCR__RSVD_LCR_31to8_WIDTH              24
#define UART_LCR__RSVD_LCR_31to8_MASK               (0xffffff << UART_LCR__RSVD_LCR_31to8_POS)
#define UART_LCR__RSVD_LCR_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_LCR__RSVD_LCR_31to8_POS)
#define UART_LCR__RSVD_LCR_31to8_CLEAR              (~UART_LCR__RSVD_LCR_31to8_MASK)
#define UART_LCR__RSVD_LCR_31to8_RESET              0x0

/* Field DLAB definitions */
#define UART_LCR__DLAB_POS                          7
#define UART_LCR__DLAB_WIDTH                        1
#define UART_LCR__DLAB_MASK                         (0x1 << UART_LCR__DLAB_POS)
#define UART_LCR__DLAB_SET(x)                       (((x) & 0x1 ) << UART_LCR__DLAB_POS)
#define UART_LCR__DLAB_CLEAR                        (~UART_LCR__DLAB_MASK)
#define UART_LCR__DLAB_RESET                        0x0

/* Field BC definitions */
#define UART_LCR__BC_POS                            6
#define UART_LCR__BC_WIDTH                          1
#define UART_LCR__BC_MASK                           (0x1 << UART_LCR__BC_POS)
#define UART_LCR__BC_SET(x)                         (((x) & 0x1 ) << UART_LCR__BC_POS)
#define UART_LCR__BC_CLEAR                          (~UART_LCR__BC_MASK)
#define UART_LCR__BC_RESET                          0x0

/* Field SP definitions */
#define UART_LCR__SP_POS                            5
#define UART_LCR__SP_WIDTH                          1
#define UART_LCR__SP_MASK                           (0x1 << UART_LCR__SP_POS)
#define UART_LCR__SP_SET(x)                         (((x) & 0x1 ) << UART_LCR__SP_POS)
#define UART_LCR__SP_CLEAR                          (~UART_LCR__SP_MASK)
#define UART_LCR__SP_RESET                          0x0

/* Field EPS definitions */
#define UART_LCR__EPS_POS                           4
#define UART_LCR__EPS_WIDTH                         1
#define UART_LCR__EPS_MASK                          (0x1 << UART_LCR__EPS_POS)
#define UART_LCR__EPS_SET(x)                        (((x) & 0x1 ) << UART_LCR__EPS_POS)
#define UART_LCR__EPS_CLEAR                         (~UART_LCR__EPS_MASK)
#define UART_LCR__EPS_RESET                         0x0

/* Field PEN definitions */
#define UART_LCR__PEN_POS                           3
#define UART_LCR__PEN_WIDTH                         1
#define UART_LCR__PEN_MASK                          (0x1 << UART_LCR__PEN_POS)
#define UART_LCR__PEN_SET(x)                        (((x) & 0x1 ) << UART_LCR__PEN_POS)
#define UART_LCR__PEN_CLEAR                         (~UART_LCR__PEN_MASK)
#define UART_LCR__PEN_RESET                         0x0

/* Field STOP definitions */
#define UART_LCR__STOP_POS                          2
#define UART_LCR__STOP_WIDTH                        1
#define UART_LCR__STOP_MASK                         (0x1 << UART_LCR__STOP_POS)
#define UART_LCR__STOP_SET(x)                       (((x) & 0x1 ) << UART_LCR__STOP_POS)
#define UART_LCR__STOP_CLEAR                        (~UART_LCR__STOP_MASK)
#define UART_LCR__STOP_RESET                        0x0

/* Field DLS definitions */
#define UART_LCR__DLS_POS                           0
#define UART_LCR__DLS_WIDTH                         2
#define UART_LCR__DLS_MASK                          (0x3 << UART_LCR__DLS_POS)
#define UART_LCR__DLS_SET(x)                        (((x) & 0x3 ) << UART_LCR__DLS_POS)
#define UART_LCR__DLS_CLEAR                         (~UART_LCR__DLS_MASK)
#define UART_LCR__DLS_RESET                         0x0

/* Fields for register MCR */

/* Field RSVD_MCR_31to7 definitions */
#define UART_MCR__RSVD_MCR_31to7_POS                7
#define UART_MCR__RSVD_MCR_31to7_WIDTH              25
#define UART_MCR__RSVD_MCR_31to7_MASK               (0x1ffffff << UART_MCR__RSVD_MCR_31to7_POS)
#define UART_MCR__RSVD_MCR_31to7_SET(x)             (((x) & 0x1ffffff ) << \
                                                     UART_MCR__RSVD_MCR_31to7_POS)
#define UART_MCR__RSVD_MCR_31to7_CLEAR              (~UART_MCR__RSVD_MCR_31to7_MASK)
#define UART_MCR__RSVD_MCR_31to7_RESET              0x0

/* Field SIRE definitions */
#define UART_MCR__SIRE_POS                          6
#define UART_MCR__SIRE_WIDTH                        1
#define UART_MCR__SIRE_MASK                         (0x1 << UART_MCR__SIRE_POS)
#define UART_MCR__SIRE_SET(x)                       (((x) & 0x1 ) << UART_MCR__SIRE_POS)
#define UART_MCR__SIRE_CLEAR                        (~UART_MCR__SIRE_MASK)
#define UART_MCR__SIRE_RESET                        0x0

/* Field AFCE definitions */
#define UART_MCR__AFCE_POS                          5
#define UART_MCR__AFCE_WIDTH                        1
#define UART_MCR__AFCE_MASK                         (0x1 << UART_MCR__AFCE_POS)
#define UART_MCR__AFCE_SET(x)                       (((x) & 0x1 ) << UART_MCR__AFCE_POS)
#define UART_MCR__AFCE_CLEAR                        (~UART_MCR__AFCE_MASK)
#define UART_MCR__AFCE_RESET                        0x0

/* Field LoopBack definitions */
#define UART_MCR__LoopBack_POS                      4
#define UART_MCR__LoopBack_WIDTH                    1
#define UART_MCR__LoopBack_MASK                     (0x1 << UART_MCR__LoopBack_POS)
#define UART_MCR__LoopBack_SET(x)                   (((x) & 0x1 ) << UART_MCR__LoopBack_POS)
#define UART_MCR__LoopBack_CLEAR                    (~UART_MCR__LoopBack_MASK)
#define UART_MCR__LoopBack_RESET                    0x0

/* Field OUT2 definitions */
#define UART_MCR__OUT2_POS                          3
#define UART_MCR__OUT2_WIDTH                        1
#define UART_MCR__OUT2_MASK                         (0x1 << UART_MCR__OUT2_POS)
#define UART_MCR__OUT2_SET(x)                       (((x) & 0x1 ) << UART_MCR__OUT2_POS)
#define UART_MCR__OUT2_CLEAR                        (~UART_MCR__OUT2_MASK)
#define UART_MCR__OUT2_RESET                        0x0

/* Field OUT1 definitions */
#define UART_MCR__OUT1_POS                          2
#define UART_MCR__OUT1_WIDTH                        1
#define UART_MCR__OUT1_MASK                         (0x1 << UART_MCR__OUT1_POS)
#define UART_MCR__OUT1_SET(x)                       (((x) & 0x1 ) << UART_MCR__OUT1_POS)
#define UART_MCR__OUT1_CLEAR                        (~UART_MCR__OUT1_MASK)
#define UART_MCR__OUT1_RESET                        0x0

/* Field RTS definitions */
#define UART_MCR__RTS_POS                           1
#define UART_MCR__RTS_WIDTH                         1
#define UART_MCR__RTS_MASK                          (0x1 << UART_MCR__RTS_POS)
#define UART_MCR__RTS_SET(x)                        (((x) & 0x1 ) << UART_MCR__RTS_POS)
#define UART_MCR__RTS_CLEAR                         (~UART_MCR__RTS_MASK)
#define UART_MCR__RTS_RESET                         0x0

/* Field DTR definitions */
#define UART_MCR__DTR_POS                           0
#define UART_MCR__DTR_WIDTH                         1
#define UART_MCR__DTR_MASK                          (0x1 << UART_MCR__DTR_POS)
#define UART_MCR__DTR_SET(x)                        (((x) & 0x1 ) << UART_MCR__DTR_POS)
#define UART_MCR__DTR_CLEAR                         (~UART_MCR__DTR_MASK)
#define UART_MCR__DTR_RESET                         0x0

/* Fields for register LSR */

/* Field RSVD_LSR_31to9 definitions */
#define UART_LSR__RSVD_LSR_31to9_POS                9
#define UART_LSR__RSVD_LSR_31to9_WIDTH              23
#define UART_LSR__RSVD_LSR_31to9_MASK               (0x7fffff << UART_LSR__RSVD_LSR_31to9_POS)
#define UART_LSR__RSVD_LSR_31to9_SET(x)             (((x) & 0x7fffff ) << \
                                                     UART_LSR__RSVD_LSR_31to9_POS)
#define UART_LSR__RSVD_LSR_31to9_CLEAR              (~UART_LSR__RSVD_LSR_31to9_MASK)
#define UART_LSR__RSVD_LSR_31to9_RESET              0x0

/* Field RSVD_ADDR_RCVD definitions */
#define UART_LSR__RSVD_ADDR_RCVD_POS                8
#define UART_LSR__RSVD_ADDR_RCVD_WIDTH              1
#define UART_LSR__RSVD_ADDR_RCVD_MASK               (0x1 << UART_LSR__RSVD_ADDR_RCVD_POS)
#define UART_LSR__RSVD_ADDR_RCVD_SET(x)             (((x) & 0x1 ) << UART_LSR__RSVD_ADDR_RCVD_POS)
#define UART_LSR__RSVD_ADDR_RCVD_CLEAR              (~UART_LSR__RSVD_ADDR_RCVD_MASK)
#define UART_LSR__RSVD_ADDR_RCVD_RESET              0x0

/* Field RFE definitions */
#define UART_LSR__RFE_POS                           7
#define UART_LSR__RFE_WIDTH                         1
#define UART_LSR__RFE_MASK                          (0x1 << UART_LSR__RFE_POS)
#define UART_LSR__RFE_SET(x)                        (((x) & 0x1 ) << UART_LSR__RFE_POS)
#define UART_LSR__RFE_CLEAR                         (~UART_LSR__RFE_MASK)
#define UART_LSR__RFE_RESET                         0x0

/* Field TEMT definitions */
#define UART_LSR__TEMT_POS                          6
#define UART_LSR__TEMT_WIDTH                        1
#define UART_LSR__TEMT_MASK                         (0x1 << UART_LSR__TEMT_POS)
#define UART_LSR__TEMT_SET(x)                       (((x) & 0x1 ) << UART_LSR__TEMT_POS)
#define UART_LSR__TEMT_CLEAR                        (~UART_LSR__TEMT_MASK)
#define UART_LSR__TEMT_RESET                        0x1

/* Field THRE definitions */
#define UART_LSR__THRE_POS                          5
#define UART_LSR__THRE_WIDTH                        1
#define UART_LSR__THRE_MASK                         (0x1 << UART_LSR__THRE_POS)
#define UART_LSR__THRE_SET(x)                       (((x) & 0x1 ) << UART_LSR__THRE_POS)
#define UART_LSR__THRE_CLEAR                        (~UART_LSR__THRE_MASK)
#define UART_LSR__THRE_RESET                        0x1

/* Field BI definitions */
#define UART_LSR__BI_POS                            4
#define UART_LSR__BI_WIDTH                          1
#define UART_LSR__BI_MASK                           (0x1 << UART_LSR__BI_POS)
#define UART_LSR__BI_SET(x)                         (((x) & 0x1 ) << UART_LSR__BI_POS)
#define UART_LSR__BI_CLEAR                          (~UART_LSR__BI_MASK)
#define UART_LSR__BI_RESET                          0x0

/* Field FE definitions */
#define UART_LSR__FE_POS                            3
#define UART_LSR__FE_WIDTH                          1
#define UART_LSR__FE_MASK                           (0x1 << UART_LSR__FE_POS)
#define UART_LSR__FE_SET(x)                         (((x) & 0x1 ) << UART_LSR__FE_POS)
#define UART_LSR__FE_CLEAR                          (~UART_LSR__FE_MASK)
#define UART_LSR__FE_RESET                          0x0

/* Field PE definitions */
#define UART_LSR__PE_POS                            2
#define UART_LSR__PE_WIDTH                          1
#define UART_LSR__PE_MASK                           (0x1 << UART_LSR__PE_POS)
#define UART_LSR__PE_SET(x)                         (((x) & 0x1 ) << UART_LSR__PE_POS)
#define UART_LSR__PE_CLEAR                          (~UART_LSR__PE_MASK)
#define UART_LSR__PE_RESET                          0x0

/* Field OE definitions */
#define UART_LSR__OE_POS                            1
#define UART_LSR__OE_WIDTH                          1
#define UART_LSR__OE_MASK                           (0x1 << UART_LSR__OE_POS)
#define UART_LSR__OE_SET(x)                         (((x) & 0x1 ) << UART_LSR__OE_POS)
#define UART_LSR__OE_CLEAR                          (~UART_LSR__OE_MASK)
#define UART_LSR__OE_RESET                          0x0

/* Field DR definitions */
#define UART_LSR__DR_POS                            0
#define UART_LSR__DR_WIDTH                          1
#define UART_LSR__DR_MASK                           (0x1 << UART_LSR__DR_POS)
#define UART_LSR__DR_SET(x)                         (((x) & 0x1 ) << UART_LSR__DR_POS)
#define UART_LSR__DR_CLEAR                          (~UART_LSR__DR_MASK)
#define UART_LSR__DR_RESET                          0x0

/* Fields for register MSR */

/* Field RSVD_MSR_31to8 definitions */
#define UART_MSR__RSVD_MSR_31to8_POS                8
#define UART_MSR__RSVD_MSR_31to8_WIDTH              24
#define UART_MSR__RSVD_MSR_31to8_MASK               (0xffffff << UART_MSR__RSVD_MSR_31to8_POS)
#define UART_MSR__RSVD_MSR_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_MSR__RSVD_MSR_31to8_POS)
#define UART_MSR__RSVD_MSR_31to8_CLEAR              (~UART_MSR__RSVD_MSR_31to8_MASK)
#define UART_MSR__RSVD_MSR_31to8_RESET              0x0

/* Field DCD definitions */
#define UART_MSR__DCD_POS                           7
#define UART_MSR__DCD_WIDTH                         1
#define UART_MSR__DCD_MASK                          (0x1 << UART_MSR__DCD_POS)
#define UART_MSR__DCD_SET(x)                        (((x) & 0x1 ) << UART_MSR__DCD_POS)
#define UART_MSR__DCD_CLEAR                         (~UART_MSR__DCD_MASK)
#define UART_MSR__DCD_RESET                         0x0

/* Field RI definitions */
#define UART_MSR__RI_POS                            6
#define UART_MSR__RI_WIDTH                          1
#define UART_MSR__RI_MASK                           (0x1 << UART_MSR__RI_POS)
#define UART_MSR__RI_SET(x)                         (((x) & 0x1 ) << UART_MSR__RI_POS)
#define UART_MSR__RI_CLEAR                          (~UART_MSR__RI_MASK)
#define UART_MSR__RI_RESET                          0x0

/* Field DSR definitions */
#define UART_MSR__DSR_POS                           5
#define UART_MSR__DSR_WIDTH                         1
#define UART_MSR__DSR_MASK                          (0x1 << UART_MSR__DSR_POS)
#define UART_MSR__DSR_SET(x)                        (((x) & 0x1 ) << UART_MSR__DSR_POS)
#define UART_MSR__DSR_CLEAR                         (~UART_MSR__DSR_MASK)
#define UART_MSR__DSR_RESET                         0x0

/* Field CTS definitions */
#define UART_MSR__CTS_POS                           4
#define UART_MSR__CTS_WIDTH                         1
#define UART_MSR__CTS_MASK                          (0x1 << UART_MSR__CTS_POS)
#define UART_MSR__CTS_SET(x)                        (((x) & 0x1 ) << UART_MSR__CTS_POS)
#define UART_MSR__CTS_CLEAR                         (~UART_MSR__CTS_MASK)
#define UART_MSR__CTS_RESET                         0x0

/* Field DDCD definitions */
#define UART_MSR__DDCD_POS                          3
#define UART_MSR__DDCD_WIDTH                        1
#define UART_MSR__DDCD_MASK                         (0x1 << UART_MSR__DDCD_POS)
#define UART_MSR__DDCD_SET(x)                       (((x) & 0x1 ) << UART_MSR__DDCD_POS)
#define UART_MSR__DDCD_CLEAR                        (~UART_MSR__DDCD_MASK)
#define UART_MSR__DDCD_RESET                        0x0

/* Field TERI definitions */
#define UART_MSR__TERI_POS                          2
#define UART_MSR__TERI_WIDTH                        1
#define UART_MSR__TERI_MASK                         (0x1 << UART_MSR__TERI_POS)
#define UART_MSR__TERI_SET(x)                       (((x) & 0x1 ) << UART_MSR__TERI_POS)
#define UART_MSR__TERI_CLEAR                        (~UART_MSR__TERI_MASK)
#define UART_MSR__TERI_RESET                        0x0

/* Field DDSR definitions */
#define UART_MSR__DDSR_POS                          1
#define UART_MSR__DDSR_WIDTH                        1
#define UART_MSR__DDSR_MASK                         (0x1 << UART_MSR__DDSR_POS)
#define UART_MSR__DDSR_SET(x)                       (((x) & 0x1 ) << UART_MSR__DDSR_POS)
#define UART_MSR__DDSR_CLEAR                        (~UART_MSR__DDSR_MASK)
#define UART_MSR__DDSR_RESET                        0x0

/* Field DCTS definitions */
#define UART_MSR__DCTS_POS                          0
#define UART_MSR__DCTS_WIDTH                        1
#define UART_MSR__DCTS_MASK                         (0x1 << UART_MSR__DCTS_POS)
#define UART_MSR__DCTS_SET(x)                       (((x) & 0x1 ) << UART_MSR__DCTS_POS)
#define UART_MSR__DCTS_CLEAR                        (~UART_MSR__DCTS_MASK)
#define UART_MSR__DCTS_RESET                        0x0

/* Fields for register SCR */

/* Field RSVD_SCR_31to8 definitions */
#define UART_SCR__RSVD_SCR_31to8_POS                8
#define UART_SCR__RSVD_SCR_31to8_WIDTH              24
#define UART_SCR__RSVD_SCR_31to8_MASK               (0xffffff << UART_SCR__RSVD_SCR_31to8_POS)
#define UART_SCR__RSVD_SCR_31to8_SET(x)             (((x) & 0xffffff ) << \
                                                      UART_SCR__RSVD_SCR_31to8_POS)
#define UART_SCR__RSVD_SCR_31to8_CLEAR              (~UART_SCR__RSVD_SCR_31to8_MASK)
#define UART_SCR__RSVD_SCR_31to8_RESET              0x0

/* Field SCR definitions */
#define UART_SCR__SCR_POS                           0
#define UART_SCR__SCR_WIDTH                         8
#define UART_SCR__SCR_MASK                          (0xff << UART_SCR__SCR_POS)
#define UART_SCR__SCR_SET(x)                        (((x) & 0xff ) << UART_SCR__SCR_POS)
#define UART_SCR__SCR_CLEAR                         (~UART_SCR__SCR_MASK)
#define UART_SCR__SCR_RESET                         0x0

/* Fields for register SRBR0 */

/* Field RSVD_SRBRn definitions */
#define UART_SRBR0__RSVD_SRBRn_POS                  8
#define UART_SRBR0__RSVD_SRBRn_WIDTH                24
#define UART_SRBR0__RSVD_SRBRn_MASK                 (0xffffff << UART_SRBR0__RSVD_SRBRn_POS)
#define UART_SRBR0__RSVD_SRBRn_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR0__RSVD_SRBRn_POS)
#define UART_SRBR0__RSVD_SRBRn_CLEAR                (~UART_SRBR0__RSVD_SRBRn_MASK)
#define UART_SRBR0__RSVD_SRBRn_RESET                0x0

/* Field SRBRn definitions */
#define UART_SRBR0__SRBRn_POS                       0
#define UART_SRBR0__SRBRn_WIDTH                     8
#define UART_SRBR0__SRBRn_MASK                      (0xff << UART_SRBR0__SRBRn_POS)
#define UART_SRBR0__SRBRn_SET(x)                    (((x) & 0xff ) << UART_SRBR0__SRBRn_POS)
#define UART_SRBR0__SRBRn_CLEAR                     (~UART_SRBR0__SRBRn_MASK)
#define UART_SRBR0__SRBRn_RESET                     0x0

/* Fields for register STHR0 */

/* Field RSVD_STHRn definitions */
#define UART_STHR0__RSVD_STHRn_POS                  8
#define UART_STHR0__RSVD_STHRn_WIDTH                24
#define UART_STHR0__RSVD_STHRn_MASK                 (0xffffff << UART_STHR0__RSVD_STHRn_POS)
#define UART_STHR0__RSVD_STHRn_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR0__RSVD_STHRn_POS)
#define UART_STHR0__RSVD_STHRn_CLEAR                (~UART_STHR0__RSVD_STHRn_MASK)
#define UART_STHR0__RSVD_STHRn_RESET                0x0

/* Field STHRn definitions */
#define UART_STHR0__STHRn_POS                       0
#define UART_STHR0__STHRn_WIDTH                     8
#define UART_STHR0__STHRn_MASK                      (0xff << UART_STHR0__STHRn_POS)
#define UART_STHR0__STHRn_SET(x)                    (((x) & 0xff ) << UART_STHR0__STHRn_POS)
#define UART_STHR0__STHRn_CLEAR                     (~UART_STHR0__STHRn_MASK)
#define UART_STHR0__STHRn_RESET                     0x0

/* Fields for register SRBR1 */

/* Field RSVD_SRBR1 definitions */
#define UART_SRBR1__RSVD_SRBR1_POS                  8
#define UART_SRBR1__RSVD_SRBR1_WIDTH                24
#define UART_SRBR1__RSVD_SRBR1_MASK                 (0xffffff << UART_SRBR1__RSVD_SRBR1_POS)
#define UART_SRBR1__RSVD_SRBR1_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR1__RSVD_SRBR1_POS)
#define UART_SRBR1__RSVD_SRBR1_CLEAR                (~UART_SRBR1__RSVD_SRBR1_MASK)
#define UART_SRBR1__RSVD_SRBR1_RESET                0x0

/* Field SRBR1 definitions */
#define UART_SRBR1__SRBR1_POS                       0
#define UART_SRBR1__SRBR1_WIDTH                     8
#define UART_SRBR1__SRBR1_MASK                      (0xff << UART_SRBR1__SRBR1_POS)
#define UART_SRBR1__SRBR1_SET(x)                    (((x) & 0xff ) << UART_SRBR1__SRBR1_POS)
#define UART_SRBR1__SRBR1_CLEAR                     (~UART_SRBR1__SRBR1_MASK)
#define UART_SRBR1__SRBR1_RESET                     0x0

/* Fields for register STHR1 */

/* Field RSVD_STHR1 definitions */
#define UART_STHR1__RSVD_STHR1_POS                  8
#define UART_STHR1__RSVD_STHR1_WIDTH                24
#define UART_STHR1__RSVD_STHR1_MASK                 (0xffffff << UART_STHR1__RSVD_STHR1_POS)
#define UART_STHR1__RSVD_STHR1_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR1__RSVD_STHR1_POS)
#define UART_STHR1__RSVD_STHR1_CLEAR                (~UART_STHR1__RSVD_STHR1_MASK)
#define UART_STHR1__RSVD_STHR1_RESET                0x0

/* Field STHR1 definitions */
#define UART_STHR1__STHR1_POS                       0
#define UART_STHR1__STHR1_WIDTH                     8
#define UART_STHR1__STHR1_MASK                      (0xff << UART_STHR1__STHR1_POS)
#define UART_STHR1__STHR1_SET(x)                    (((x) & 0xff ) << UART_STHR1__STHR1_POS)
#define UART_STHR1__STHR1_CLEAR                     (~UART_STHR1__STHR1_MASK)
#define UART_STHR1__STHR1_RESET                     0x0

/* Fields for register SRBR2 */

/* Field RSVD_SRBR2 definitions */
#define UART_SRBR2__RSVD_SRBR2_POS                  8
#define UART_SRBR2__RSVD_SRBR2_WIDTH                24
#define UART_SRBR2__RSVD_SRBR2_MASK                 (0xffffff << UART_SRBR2__RSVD_SRBR2_POS)
#define UART_SRBR2__RSVD_SRBR2_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR2__RSVD_SRBR2_POS)
#define UART_SRBR2__RSVD_SRBR2_CLEAR                (~UART_SRBR2__RSVD_SRBR2_MASK)
#define UART_SRBR2__RSVD_SRBR2_RESET                0x0

/* Field SRBR2 definitions */
#define UART_SRBR2__SRBR2_POS                       0
#define UART_SRBR2__SRBR2_WIDTH                     8
#define UART_SRBR2__SRBR2_MASK                      (0xff << UART_SRBR2__SRBR2_POS)
#define UART_SRBR2__SRBR2_SET(x)                    (((x) & 0xff ) << UART_SRBR2__SRBR2_POS)
#define UART_SRBR2__SRBR2_CLEAR                     (~UART_SRBR2__SRBR2_MASK)
#define UART_SRBR2__SRBR2_RESET                     0x0

/* Fields for register STHR2 */

/* Field RSVD_STHR2 definitions */
#define UART_STHR2__RSVD_STHR2_POS                  8
#define UART_STHR2__RSVD_STHR2_WIDTH                24
#define UART_STHR2__RSVD_STHR2_MASK                 (0xffffff << UART_STHR2__RSVD_STHR2_POS)
#define UART_STHR2__RSVD_STHR2_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR2__RSVD_STHR2_POS)
#define UART_STHR2__RSVD_STHR2_CLEAR                (~UART_STHR2__RSVD_STHR2_MASK)
#define UART_STHR2__RSVD_STHR2_RESET                0x0

/* Field sthr2 definitions */
#define UART_STHR2__sthr2_POS                       0
#define UART_STHR2__sthr2_WIDTH                     8
#define UART_STHR2__sthr2_MASK                      (0xff << UART_STHR2__sthr2_POS)
#define UART_STHR2__sthr2_SET(x)                    (((x) & 0xff ) << UART_STHR2__sthr2_POS)
#define UART_STHR2__sthr2_CLEAR                     (~UART_STHR2__sthr2_MASK)
#define UART_STHR2__sthr2_RESET                     0x0

/* Fields for register SRBR3 */

/* Field RSVD_SRBR3 definitions */
#define UART_SRBR3__RSVD_SRBR3_POS                  8
#define UART_SRBR3__RSVD_SRBR3_WIDTH                24
#define UART_SRBR3__RSVD_SRBR3_MASK                 (0xffffff << UART_SRBR3__RSVD_SRBR3_POS)
#define UART_SRBR3__RSVD_SRBR3_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR3__RSVD_SRBR3_POS)
#define UART_SRBR3__RSVD_SRBR3_CLEAR                (~UART_SRBR3__RSVD_SRBR3_MASK)
#define UART_SRBR3__RSVD_SRBR3_RESET                0x0

/* Field SRBR3 definitions */
#define UART_SRBR3__SRBR3_POS                       0
#define UART_SRBR3__SRBR3_WIDTH                     8
#define UART_SRBR3__SRBR3_MASK                      (0xff << UART_SRBR3__SRBR3_POS)
#define UART_SRBR3__SRBR3_SET(x)                    (((x) & 0xff ) << UART_SRBR3__SRBR3_POS)
#define UART_SRBR3__SRBR3_CLEAR                     (~UART_SRBR3__SRBR3_MASK)
#define UART_SRBR3__SRBR3_RESET                     0x0

/* Fields for register STHR3 */

/* Field RSVD_STHR3 definitions */
#define UART_STHR3__RSVD_STHR3_POS                  8
#define UART_STHR3__RSVD_STHR3_WIDTH                24
#define UART_STHR3__RSVD_STHR3_MASK                 (0xffffff << UART_STHR3__RSVD_STHR3_POS)
#define UART_STHR3__RSVD_STHR3_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR3__RSVD_STHR3_POS)
#define UART_STHR3__RSVD_STHR3_CLEAR                (~UART_STHR3__RSVD_STHR3_MASK)
#define UART_STHR3__RSVD_STHR3_RESET                0x0

/* Field sthr3 definitions */
#define UART_STHR3__sthr3_POS                       0
#define UART_STHR3__sthr3_WIDTH                     8
#define UART_STHR3__sthr3_MASK                      (0xff << UART_STHR3__sthr3_POS)
#define UART_STHR3__sthr3_SET(x)                    (((x) & 0xff ) << UART_STHR3__sthr3_POS)
#define UART_STHR3__sthr3_CLEAR                     (~UART_STHR3__sthr3_MASK)
#define UART_STHR3__sthr3_RESET                     0x0

/* Fields for register SRBR4 */

/* Field RSVD_SRBR4 definitions */
#define UART_SRBR4__RSVD_SRBR4_POS                  8
#define UART_SRBR4__RSVD_SRBR4_WIDTH                24
#define UART_SRBR4__RSVD_SRBR4_MASK                 (0xffffff << UART_SRBR4__RSVD_SRBR4_POS)
#define UART_SRBR4__RSVD_SRBR4_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR4__RSVD_SRBR4_POS)
#define UART_SRBR4__RSVD_SRBR4_CLEAR                (~UART_SRBR4__RSVD_SRBR4_MASK)
#define UART_SRBR4__RSVD_SRBR4_RESET                0x0

/* Field SRBR4 definitions */
#define UART_SRBR4__SRBR4_POS                       0
#define UART_SRBR4__SRBR4_WIDTH                     8
#define UART_SRBR4__SRBR4_MASK                      (0xff << UART_SRBR4__SRBR4_POS)
#define UART_SRBR4__SRBR4_SET(x)                    (((x) & 0xff ) << UART_SRBR4__SRBR4_POS)
#define UART_SRBR4__SRBR4_CLEAR                     (~UART_SRBR4__SRBR4_MASK)
#define UART_SRBR4__SRBR4_RESET                     0x0

/* Fields for register STHR4 */

/* Field RSVD_STHR4 definitions */
#define UART_STHR4__RSVD_STHR4_POS                  8
#define UART_STHR4__RSVD_STHR4_WIDTH                24
#define UART_STHR4__RSVD_STHR4_MASK                 (0xffffff << UART_STHR4__RSVD_STHR4_POS)
#define UART_STHR4__RSVD_STHR4_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR4__RSVD_STHR4_POS)
#define UART_STHR4__RSVD_STHR4_CLEAR                (~UART_STHR4__RSVD_STHR4_MASK)
#define UART_STHR4__RSVD_STHR4_RESET                0x0

/* Field sthr4 definitions */
#define UART_STHR4__sthr4_POS                       0
#define UART_STHR4__sthr4_WIDTH                     8
#define UART_STHR4__sthr4_MASK                      (0xff << UART_STHR4__sthr4_POS)
#define UART_STHR4__sthr4_SET(x)                    (((x) & 0xff ) << UART_STHR4__sthr4_POS)
#define UART_STHR4__sthr4_CLEAR                     (~UART_STHR4__sthr4_MASK)
#define UART_STHR4__sthr4_RESET                     0x0

/* Fields for register SRBR5 */

/* Field RSVD_SRBR5 definitions */
#define UART_SRBR5__RSVD_SRBR5_POS                  8
#define UART_SRBR5__RSVD_SRBR5_WIDTH                24
#define UART_SRBR5__RSVD_SRBR5_MASK                 (0xffffff << UART_SRBR5__RSVD_SRBR5_POS)
#define UART_SRBR5__RSVD_SRBR5_SET(x)               (((x) & 0xffffff ) << \
                                                      UART_SRBR5__RSVD_SRBR5_POS)
#define UART_SRBR5__RSVD_SRBR5_CLEAR                (~UART_SRBR5__RSVD_SRBR5_MASK)
#define UART_SRBR5__RSVD_SRBR5_RESET                0x0

/* Field SRBR5 definitions */
#define UART_SRBR5__SRBR5_POS                       0
#define UART_SRBR5__SRBR5_WIDTH                     8
#define UART_SRBR5__SRBR5_MASK                      (0xff << UART_SRBR5__SRBR5_POS)
#define UART_SRBR5__SRBR5_SET(x)                    (((x) & 0xff ) << UART_SRBR5__SRBR5_POS)
#define UART_SRBR5__SRBR5_CLEAR                     (~UART_SRBR5__SRBR5_MASK)
#define UART_SRBR5__SRBR5_RESET                     0x0

/* Fields for register STHR5 */

/* Field RSVD_STHR5 definitions */
#define UART_STHR5__RSVD_STHR5_POS                  8
#define UART_STHR5__RSVD_STHR5_WIDTH                24
#define UART_STHR5__RSVD_STHR5_MASK                 (0xffffff << UART_STHR5__RSVD_STHR5_POS)
#define UART_STHR5__RSVD_STHR5_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR5__RSVD_STHR5_POS)
#define UART_STHR5__RSVD_STHR5_CLEAR                (~UART_STHR5__RSVD_STHR5_MASK)
#define UART_STHR5__RSVD_STHR5_RESET                0x0

/* Field sthr5 definitions */
#define UART_STHR5__sthr5_POS                       0
#define UART_STHR5__sthr5_WIDTH                     8
#define UART_STHR5__sthr5_MASK                      (0xff << UART_STHR5__sthr5_POS)
#define UART_STHR5__sthr5_SET(x)                    (((x) & 0xff ) << UART_STHR5__sthr5_POS)
#define UART_STHR5__sthr5_CLEAR                     (~UART_STHR5__sthr5_MASK)
#define UART_STHR5__sthr5_RESET                     0x0

/* Fields for register SRBR6 */

/* Field RSVD_SRBR6 definitions */
#define UART_SRBR6__RSVD_SRBR6_POS                  8
#define UART_SRBR6__RSVD_SRBR6_WIDTH                24
#define UART_SRBR6__RSVD_SRBR6_MASK                 (0xffffff << UART_SRBR6__RSVD_SRBR6_POS)
#define UART_SRBR6__RSVD_SRBR6_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR6__RSVD_SRBR6_POS)
#define UART_SRBR6__RSVD_SRBR6_CLEAR                (~UART_SRBR6__RSVD_SRBR6_MASK)
#define UART_SRBR6__RSVD_SRBR6_RESET                0x0

/* Field SRBR6 definitions */
#define UART_SRBR6__SRBR6_POS                       0
#define UART_SRBR6__SRBR6_WIDTH                     8
#define UART_SRBR6__SRBR6_MASK                      (0xff << UART_SRBR6__SRBR6_POS)
#define UART_SRBR6__SRBR6_SET(x)                    (((x) & 0xff ) << UART_SRBR6__SRBR6_POS)
#define UART_SRBR6__SRBR6_CLEAR                     (~UART_SRBR6__SRBR6_MASK)
#define UART_SRBR6__SRBR6_RESET                     0x0

/* Fields for register STHR6 */

/* Field RSVD_STHR6 definitions */
#define UART_STHR6__RSVD_STHR6_POS                  8
#define UART_STHR6__RSVD_STHR6_WIDTH                24
#define UART_STHR6__RSVD_STHR6_MASK                 (0xffffff << UART_STHR6__RSVD_STHR6_POS)
#define UART_STHR6__RSVD_STHR6_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR6__RSVD_STHR6_POS)
#define UART_STHR6__RSVD_STHR6_CLEAR                (~UART_STHR6__RSVD_STHR6_MASK)
#define UART_STHR6__RSVD_STHR6_RESET                0x0

/* Field sthr6 definitions */
#define UART_STHR6__sthr6_POS                       0
#define UART_STHR6__sthr6_WIDTH                     8
#define UART_STHR6__sthr6_MASK                      (0xff << UART_STHR6__sthr6_POS)
#define UART_STHR6__sthr6_SET(x)                    (((x) & 0xff ) << UART_STHR6__sthr6_POS)
#define UART_STHR6__sthr6_CLEAR                     (~UART_STHR6__sthr6_MASK)
#define UART_STHR6__sthr6_RESET                     0x0

/* Fields for register SRBR7 */

/* Field RSVD_SRBR7 definitions */
#define UART_SRBR7__RSVD_SRBR7_POS                  8
#define UART_SRBR7__RSVD_SRBR7_WIDTH                24
#define UART_SRBR7__RSVD_SRBR7_MASK                 (0xffffff << UART_SRBR7__RSVD_SRBR7_POS)
#define UART_SRBR7__RSVD_SRBR7_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR7__RSVD_SRBR7_POS)
#define UART_SRBR7__RSVD_SRBR7_CLEAR                (~UART_SRBR7__RSVD_SRBR7_MASK)
#define UART_SRBR7__RSVD_SRBR7_RESET                0x0

/* Field SRBR7 definitions */
#define UART_SRBR7__SRBR7_POS                       0
#define UART_SRBR7__SRBR7_WIDTH                     8
#define UART_SRBR7__SRBR7_MASK                      (0xff << UART_SRBR7__SRBR7_POS)
#define UART_SRBR7__SRBR7_SET(x)                    (((x) & 0xff ) << UART_SRBR7__SRBR7_POS)
#define UART_SRBR7__SRBR7_CLEAR                     (~UART_SRBR7__SRBR7_MASK)
#define UART_SRBR7__SRBR7_RESET                     0x0

/* Fields for register STHR7 */

/* Field RSVD_STHR7 definitions */
#define UART_STHR7__RSVD_STHR7_POS                  8
#define UART_STHR7__RSVD_STHR7_WIDTH                24
#define UART_STHR7__RSVD_STHR7_MASK                 (0xffffff << UART_STHR7__RSVD_STHR7_POS)
#define UART_STHR7__RSVD_STHR7_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR7__RSVD_STHR7_POS)
#define UART_STHR7__RSVD_STHR7_CLEAR                (~UART_STHR7__RSVD_STHR7_MASK)
#define UART_STHR7__RSVD_STHR7_RESET                0x0

/* Field sthr7 definitions */
#define UART_STHR7__sthr7_POS                       0
#define UART_STHR7__sthr7_WIDTH                     8
#define UART_STHR7__sthr7_MASK                      (0xff << UART_STHR7__sthr7_POS)
#define UART_STHR7__sthr7_SET(x)                    (((x) & 0xff ) << UART_STHR7__sthr7_POS)
#define UART_STHR7__sthr7_CLEAR                     (~UART_STHR7__sthr7_MASK)
#define UART_STHR7__sthr7_RESET                     0x0

/* Fields for register SRBR8 */

/* Field RSVD_SRBR8 definitions */
#define UART_SRBR8__RSVD_SRBR8_POS                  8
#define UART_SRBR8__RSVD_SRBR8_WIDTH                24
#define UART_SRBR8__RSVD_SRBR8_MASK                 (0xffffff << UART_SRBR8__RSVD_SRBR8_POS)
#define UART_SRBR8__RSVD_SRBR8_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR8__RSVD_SRBR8_POS)
#define UART_SRBR8__RSVD_SRBR8_CLEAR                (~UART_SRBR8__RSVD_SRBR8_MASK)
#define UART_SRBR8__RSVD_SRBR8_RESET                0x0

/* Field SRBR8 definitions */
#define UART_SRBR8__SRBR8_POS                       0
#define UART_SRBR8__SRBR8_WIDTH                     8
#define UART_SRBR8__SRBR8_MASK                      (0xff << UART_SRBR8__SRBR8_POS)
#define UART_SRBR8__SRBR8_SET(x)                    (((x) & 0xff ) << UART_SRBR8__SRBR8_POS)
#define UART_SRBR8__SRBR8_CLEAR                     (~UART_SRBR8__SRBR8_MASK)
#define UART_SRBR8__SRBR8_RESET                     0x0

/* Fields for register STHR8 */

/* Field RSVD_STHR8 definitions */
#define UART_STHR8__RSVD_STHR8_POS                  8
#define UART_STHR8__RSVD_STHR8_WIDTH                24
#define UART_STHR8__RSVD_STHR8_MASK                 (0xffffff << UART_STHR8__RSVD_STHR8_POS)
#define UART_STHR8__RSVD_STHR8_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR8__RSVD_STHR8_POS)
#define UART_STHR8__RSVD_STHR8_CLEAR                (~UART_STHR8__RSVD_STHR8_MASK)
#define UART_STHR8__RSVD_STHR8_RESET                0x0

/* Field sthr8 definitions */
#define UART_STHR8__sthr8_POS                       0
#define UART_STHR8__sthr8_WIDTH                     8
#define UART_STHR8__sthr8_MASK                      (0xff << UART_STHR8__sthr8_POS)
#define UART_STHR8__sthr8_SET(x)                    (((x) & 0xff ) << UART_STHR8__sthr8_POS)
#define UART_STHR8__sthr8_CLEAR                     (~UART_STHR8__sthr8_MASK)
#define UART_STHR8__sthr8_RESET                     0x0

/* Fields for register SRBR9 */

/* Field RSVD_SRBR9 definitions */
#define UART_SRBR9__RSVD_SRBR9_POS                  8
#define UART_SRBR9__RSVD_SRBR9_WIDTH                24
#define UART_SRBR9__RSVD_SRBR9_MASK                 (0xffffff << UART_SRBR9__RSVD_SRBR9_POS)
#define UART_SRBR9__RSVD_SRBR9_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_SRBR9__RSVD_SRBR9_POS)
#define UART_SRBR9__RSVD_SRBR9_CLEAR                (~UART_SRBR9__RSVD_SRBR9_MASK)
#define UART_SRBR9__RSVD_SRBR9_RESET                0x0

/* Field SRBR9 definitions */
#define UART_SRBR9__SRBR9_POS                       0
#define UART_SRBR9__SRBR9_WIDTH                     8
#define UART_SRBR9__SRBR9_MASK                      (0xff << UART_SRBR9__SRBR9_POS)
#define UART_SRBR9__SRBR9_SET(x)                    (((x) & 0xff ) << UART_SRBR9__SRBR9_POS)
#define UART_SRBR9__SRBR9_CLEAR                     (~UART_SRBR9__SRBR9_MASK)
#define UART_SRBR9__SRBR9_RESET                     0x0

/* Fields for register STHR9 */

/* Field RSVD_STHR9 definitions */
#define UART_STHR9__RSVD_STHR9_POS                  8
#define UART_STHR9__RSVD_STHR9_WIDTH                24
#define UART_STHR9__RSVD_STHR9_MASK                 (0xffffff << UART_STHR9__RSVD_STHR9_POS)
#define UART_STHR9__RSVD_STHR9_SET(x)               (((x) & 0xffffff ) << \
                                                     UART_STHR9__RSVD_STHR9_POS)
#define UART_STHR9__RSVD_STHR9_CLEAR                (~UART_STHR9__RSVD_STHR9_MASK)
#define UART_STHR9__RSVD_STHR9_RESET                0x0

/* Field sthr9 definitions */
#define UART_STHR9__sthr9_POS                       0
#define UART_STHR9__sthr9_WIDTH                     8
#define UART_STHR9__sthr9_MASK                      (0xff << UART_STHR9__sthr9_POS)
#define UART_STHR9__sthr9_SET(x)                    (((x) & 0xff ) << UART_STHR9__sthr9_POS)
#define UART_STHR9__sthr9_CLEAR                     (~UART_STHR9__sthr9_MASK)
#define UART_STHR9__sthr9_RESET                     0x0

/* Fields for register SRBR10 */

/* Field RSVD_SRBR10 definitions */
#define UART_SRBR10__RSVD_SRBR10_POS                8
#define UART_SRBR10__RSVD_SRBR10_WIDTH              24
#define UART_SRBR10__RSVD_SRBR10_MASK               (0xffffff << UART_SRBR10__RSVD_SRBR10_POS)
#define UART_SRBR10__RSVD_SRBR10_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR10__RSVD_SRBR10_POS)
#define UART_SRBR10__RSVD_SRBR10_CLEAR              (~UART_SRBR10__RSVD_SRBR10_MASK)
#define UART_SRBR10__RSVD_SRBR10_RESET              0x0

/* Field SRBR10 definitions */
#define UART_SRBR10__SRBR10_POS                     0
#define UART_SRBR10__SRBR10_WIDTH                   8
#define UART_SRBR10__SRBR10_MASK                    (0xff << UART_SRBR10__SRBR10_POS)
#define UART_SRBR10__SRBR10_SET(x)                  (((x) & 0xff ) << UART_SRBR10__SRBR10_POS)
#define UART_SRBR10__SRBR10_CLEAR                   (~UART_SRBR10__SRBR10_MASK)
#define UART_SRBR10__SRBR10_RESET                   0x0

/* Fields for register STHR10 */

/* Field RSVD_STHR10 definitions */
#define UART_STHR10__RSVD_STHR10_POS                8
#define UART_STHR10__RSVD_STHR10_WIDTH              24
#define UART_STHR10__RSVD_STHR10_MASK               (0xffffff << UART_STHR10__RSVD_STHR10_POS)
#define UART_STHR10__RSVD_STHR10_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR10__RSVD_STHR10_POS)
#define UART_STHR10__RSVD_STHR10_CLEAR              (~UART_STHR10__RSVD_STHR10_MASK)
#define UART_STHR10__RSVD_STHR10_RESET              0x0

/* Field sthr10 definitions */
#define UART_STHR10__sthr10_POS                     0
#define UART_STHR10__sthr10_WIDTH                   8
#define UART_STHR10__sthr10_MASK                    (0xff << UART_STHR10__sthr10_POS)
#define UART_STHR10__sthr10_SET(x)                  (((x) & 0xff ) << UART_STHR10__sthr10_POS)
#define UART_STHR10__sthr10_CLEAR                   (~UART_STHR10__sthr10_MASK)
#define UART_STHR10__sthr10_RESET                   0x0

/* Fields for register SRBR11 */

/* Field RSVD_SRBR11 definitions */
#define UART_SRBR11__RSVD_SRBR11_POS                8
#define UART_SRBR11__RSVD_SRBR11_WIDTH              24
#define UART_SRBR11__RSVD_SRBR11_MASK               (0xffffff << UART_SRBR11__RSVD_SRBR11_POS)
#define UART_SRBR11__RSVD_SRBR11_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR11__RSVD_SRBR11_POS)
#define UART_SRBR11__RSVD_SRBR11_CLEAR              (~UART_SRBR11__RSVD_SRBR11_MASK)
#define UART_SRBR11__RSVD_SRBR11_RESET              0x0

/* Field SRBR11 definitions */
#define UART_SRBR11__SRBR11_POS                     0
#define UART_SRBR11__SRBR11_WIDTH                   8
#define UART_SRBR11__SRBR11_MASK                    (0xff << UART_SRBR11__SRBR11_POS)
#define UART_SRBR11__SRBR11_SET(x)                  (((x) & 0xff ) << UART_SRBR11__SRBR11_POS)
#define UART_SRBR11__SRBR11_CLEAR                   (~UART_SRBR11__SRBR11_MASK)
#define UART_SRBR11__SRBR11_RESET                   0x0

/* Fields for register STHR11 */

/* Field RSVD_STHR11 definitions */
#define UART_STHR11__RSVD_STHR11_POS                8
#define UART_STHR11__RSVD_STHR11_WIDTH              24
#define UART_STHR11__RSVD_STHR11_MASK               (0xffffff << UART_STHR11__RSVD_STHR11_POS)
#define UART_STHR11__RSVD_STHR11_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR11__RSVD_STHR11_POS)
#define UART_STHR11__RSVD_STHR11_CLEAR              (~UART_STHR11__RSVD_STHR11_MASK)
#define UART_STHR11__RSVD_STHR11_RESET              0x0

/* Field sthr11 definitions */
#define UART_STHR11__sthr11_POS                     0
#define UART_STHR11__sthr11_WIDTH                   8
#define UART_STHR11__sthr11_MASK                    (0xff << UART_STHR11__sthr11_POS)
#define UART_STHR11__sthr11_SET(x)                  (((x) & 0xff ) << UART_STHR11__sthr11_POS)
#define UART_STHR11__sthr11_CLEAR                   (~UART_STHR11__sthr11_MASK)
#define UART_STHR11__sthr11_RESET                   0x0

/* Fields for register SRBR12 */

/* Field RSVD_SRBR12 definitions */
#define UART_SRBR12__RSVD_SRBR12_POS                8
#define UART_SRBR12__RSVD_SRBR12_WIDTH              24
#define UART_SRBR12__RSVD_SRBR12_MASK               (0xffffff << UART_SRBR12__RSVD_SRBR12_POS)
#define UART_SRBR12__RSVD_SRBR12_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR12__RSVD_SRBR12_POS)
#define UART_SRBR12__RSVD_SRBR12_CLEAR              (~UART_SRBR12__RSVD_SRBR12_MASK)
#define UART_SRBR12__RSVD_SRBR12_RESET              0x0

/* Field SRBR12 definitions */
#define UART_SRBR12__SRBR12_POS                     0
#define UART_SRBR12__SRBR12_WIDTH                   8
#define UART_SRBR12__SRBR12_MASK                    (0xff << UART_SRBR12__SRBR12_POS)
#define UART_SRBR12__SRBR12_SET(x)                  (((x) & 0xff ) << UART_SRBR12__SRBR12_POS)
#define UART_SRBR12__SRBR12_CLEAR                   (~UART_SRBR12__SRBR12_MASK)
#define UART_SRBR12__SRBR12_RESET                   0x0

/* Fields for register STHR12 */

/* Field RSVD_STHR12 definitions */
#define UART_STHR12__RSVD_STHR12_POS                8
#define UART_STHR12__RSVD_STHR12_WIDTH              24
#define UART_STHR12__RSVD_STHR12_MASK               (0xffffff << UART_STHR12__RSVD_STHR12_POS)
#define UART_STHR12__RSVD_STHR12_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR12__RSVD_STHR12_POS)
#define UART_STHR12__RSVD_STHR12_CLEAR              (~UART_STHR12__RSVD_STHR12_MASK)
#define UART_STHR12__RSVD_STHR12_RESET              0x0

/* Field sthr12 definitions */
#define UART_STHR12__sthr12_POS                     0
#define UART_STHR12__sthr12_WIDTH                   8
#define UART_STHR12__sthr12_MASK                    (0xff << UART_STHR12__sthr12_POS)
#define UART_STHR12__sthr12_SET(x)                  (((x) & 0xff ) << UART_STHR12__sthr12_POS)
#define UART_STHR12__sthr12_CLEAR                   (~UART_STHR12__sthr12_MASK)
#define UART_STHR12__sthr12_RESET                   0x0

/* Fields for register SRBR13 */

/* Field RSVD_SRBR13 definitions */
#define UART_SRBR13__RSVD_SRBR13_POS                8
#define UART_SRBR13__RSVD_SRBR13_WIDTH              24
#define UART_SRBR13__RSVD_SRBR13_MASK               (0xffffff << UART_SRBR13__RSVD_SRBR13_POS)
#define UART_SRBR13__RSVD_SRBR13_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR13__RSVD_SRBR13_POS)
#define UART_SRBR13__RSVD_SRBR13_CLEAR              (~UART_SRBR13__RSVD_SRBR13_MASK)
#define UART_SRBR13__RSVD_SRBR13_RESET              0x0

/* Field SRBR13 definitions */
#define UART_SRBR13__SRBR13_POS                     0
#define UART_SRBR13__SRBR13_WIDTH                   8
#define UART_SRBR13__SRBR13_MASK                    (0xff << UART_SRBR13__SRBR13_POS)
#define UART_SRBR13__SRBR13_SET(x)                  (((x) & 0xff ) << UART_SRBR13__SRBR13_POS)
#define UART_SRBR13__SRBR13_CLEAR                   (~UART_SRBR13__SRBR13_MASK)
#define UART_SRBR13__SRBR13_RESET                   0x0

/* Fields for register STHR13 */

/* Field RSVD_STHR13 definitions */
#define UART_STHR13__RSVD_STHR13_POS                8
#define UART_STHR13__RSVD_STHR13_WIDTH              24
#define UART_STHR13__RSVD_STHR13_MASK               (0xffffff << UART_STHR13__RSVD_STHR13_POS)
#define UART_STHR13__RSVD_STHR13_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR13__RSVD_STHR13_POS)
#define UART_STHR13__RSVD_STHR13_CLEAR              (~UART_STHR13__RSVD_STHR13_MASK)
#define UART_STHR13__RSVD_STHR13_RESET              0x0

/* Field sthr13 definitions */
#define UART_STHR13__sthr13_POS                     0
#define UART_STHR13__sthr13_WIDTH                   8
#define UART_STHR13__sthr13_MASK                    (0xff << UART_STHR13__sthr13_POS)
#define UART_STHR13__sthr13_SET(x)                  (((x) & 0xff ) << UART_STHR13__sthr13_POS)
#define UART_STHR13__sthr13_CLEAR                   (~UART_STHR13__sthr13_MASK)
#define UART_STHR13__sthr13_RESET                   0x0

/* Fields for register SRBR14 */

/* Field RSVD_SRBR14 definitions */
#define UART_SRBR14__RSVD_SRBR14_POS                8
#define UART_SRBR14__RSVD_SRBR14_WIDTH              24
#define UART_SRBR14__RSVD_SRBR14_MASK               (0xffffff << UART_SRBR14__RSVD_SRBR14_POS)
#define UART_SRBR14__RSVD_SRBR14_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR14__RSVD_SRBR14_POS)
#define UART_SRBR14__RSVD_SRBR14_CLEAR              (~UART_SRBR14__RSVD_SRBR14_MASK)
#define UART_SRBR14__RSVD_SRBR14_RESET              0x0

/* Field SRBR14 definitions */
#define UART_SRBR14__SRBR14_POS                     0
#define UART_SRBR14__SRBR14_WIDTH                   8
#define UART_SRBR14__SRBR14_MASK                    (0xff << UART_SRBR14__SRBR14_POS)
#define UART_SRBR14__SRBR14_SET(x)                  (((x) & 0xff ) << UART_SRBR14__SRBR14_POS)
#define UART_SRBR14__SRBR14_CLEAR                   (~UART_SRBR14__SRBR14_MASK)
#define UART_SRBR14__SRBR14_RESET                   0x0

/* Fields for register STHR14 */

/* Field RSVD_STHR14 definitions */
#define UART_STHR14__RSVD_STHR14_POS                8
#define UART_STHR14__RSVD_STHR14_WIDTH              24
#define UART_STHR14__RSVD_STHR14_MASK               (0xffffff << UART_STHR14__RSVD_STHR14_POS)
#define UART_STHR14__RSVD_STHR14_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR14__RSVD_STHR14_POS)
#define UART_STHR14__RSVD_STHR14_CLEAR              (~UART_STHR14__RSVD_STHR14_MASK)
#define UART_STHR14__RSVD_STHR14_RESET              0x0

/* Field sthr14 definitions */
#define UART_STHR14__sthr14_POS                     0
#define UART_STHR14__sthr14_WIDTH                   8
#define UART_STHR14__sthr14_MASK                    (0xff << UART_STHR14__sthr14_POS)
#define UART_STHR14__sthr14_SET(x)                  (((x) & 0xff ) << UART_STHR14__sthr14_POS)
#define UART_STHR14__sthr14_CLEAR                   (~UART_STHR14__sthr14_MASK)
#define UART_STHR14__sthr14_RESET                   0x0

/* Fields for register SRBR15 */

/* Field RSVD_SRBR15 definitions */
#define UART_SRBR15__RSVD_SRBR15_POS                8
#define UART_SRBR15__RSVD_SRBR15_WIDTH              24
#define UART_SRBR15__RSVD_SRBR15_MASK               (0xffffff << UART_SRBR15__RSVD_SRBR15_POS)
#define UART_SRBR15__RSVD_SRBR15_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_SRBR15__RSVD_SRBR15_POS)
#define UART_SRBR15__RSVD_SRBR15_CLEAR              (~UART_SRBR15__RSVD_SRBR15_MASK)
#define UART_SRBR15__RSVD_SRBR15_RESET              0x0

/* Field SRBR15 definitions */
#define UART_SRBR15__SRBR15_POS                     0
#define UART_SRBR15__SRBR15_WIDTH                   8
#define UART_SRBR15__SRBR15_MASK                    (0xff << UART_SRBR15__SRBR15_POS)
#define UART_SRBR15__SRBR15_SET(x)                  (((x) & 0xff ) << UART_SRBR15__SRBR15_POS)
#define UART_SRBR15__SRBR15_CLEAR                   (~UART_SRBR15__SRBR15_MASK)
#define UART_SRBR15__SRBR15_RESET                   0x0

/* Fields for register STHR15 */

/* Field RSVD_STHR15 definitions */
#define UART_STHR15__RSVD_STHR15_POS                8
#define UART_STHR15__RSVD_STHR15_WIDTH              24
#define UART_STHR15__RSVD_STHR15_MASK               (0xffffff << UART_STHR15__RSVD_STHR15_POS)
#define UART_STHR15__RSVD_STHR15_SET(x)             (((x) & 0xffffff ) << \
                                                     UART_STHR15__RSVD_STHR15_POS)
#define UART_STHR15__RSVD_STHR15_CLEAR              (~UART_STHR15__RSVD_STHR15_MASK)
#define UART_STHR15__RSVD_STHR15_RESET              0x0

/* Field STHR15 definitions */
#define UART_STHR15__STHR15_POS                     0
#define UART_STHR15__STHR15_WIDTH                   8
#define UART_STHR15__STHR15_MASK                    (0xff << UART_STHR15__STHR15_POS)
#define UART_STHR15__STHR15_SET(x)                  (((x) & 0xff ) << UART_STHR15__STHR15_POS)
#define UART_STHR15__STHR15_CLEAR                   (~UART_STHR15__STHR15_MASK)
#define UART_STHR15__STHR15_RESET                   0x0

/* Fields for register FAR */

/* Field RSVD_FAR_31to1 definitions */
#define UART_FAR__RSVD_FAR_31to1_POS                1
#define UART_FAR__RSVD_FAR_31to1_WIDTH              31
#define UART_FAR__RSVD_FAR_31to1_MASK               (0x7fffffff << UART_FAR__RSVD_FAR_31to1_POS)
#define UART_FAR__RSVD_FAR_31to1_SET(x)             (((x) & 0x7fffffff ) << \
                                                     UART_FAR__RSVD_FAR_31to1_POS)
#define UART_FAR__RSVD_FAR_31to1_CLEAR              (~UART_FAR__RSVD_FAR_31to1_MASK)
#define UART_FAR__RSVD_FAR_31to1_RESET              0x0

/* Field FAR definitions */
#define UART_FAR__FAR_POS                           0
#define UART_FAR__FAR_WIDTH                         1
#define UART_FAR__FAR_MASK                          (0x1 << UART_FAR__FAR_POS)
#define UART_FAR__FAR_SET(x)                        (((x) & 0x1 ) << UART_FAR__FAR_POS)
#define UART_FAR__FAR_CLEAR                         (~UART_FAR__FAR_MASK)
#define UART_FAR__FAR_RESET                         0x0

/* Fields for register USR */

/* Field RSVD_USR_31to5 definitions */
#define UART_USR__RSVD_USR_31to5_POS                5
#define UART_USR__RSVD_USR_31to5_WIDTH              27
#define UART_USR__RSVD_USR_31to5_MASK               (0x7ffffff << UART_USR__RSVD_USR_31to5_POS)
#define UART_USR__RSVD_USR_31to5_SET(x)             (((x) & 0x7ffffff ) << \
                                                     UART_USR__RSVD_USR_31to5_POS)
#define UART_USR__RSVD_USR_31to5_CLEAR              (~UART_USR__RSVD_USR_31to5_MASK)
#define UART_USR__RSVD_USR_31to5_RESET              0x0

/* Field RFF definitions */
#define UART_USR__RFF_POS                           4
#define UART_USR__RFF_WIDTH                         1
#define UART_USR__RFF_MASK                          (0x1 << UART_USR__RFF_POS)
#define UART_USR__RFF_SET(x)                        (((x) & 0x1 ) << UART_USR__RFF_POS)
#define UART_USR__RFF_CLEAR                         (~UART_USR__RFF_MASK)
#define UART_USR__RFF_RESET                         0x0

/* Field RFNE definitions */
#define UART_USR__RFNE_POS                          3
#define UART_USR__RFNE_WIDTH                        1
#define UART_USR__RFNE_MASK                         (0x1 << UART_USR__RFNE_POS)
#define UART_USR__RFNE_SET(x)                       (((x) & 0x1 ) << UART_USR__RFNE_POS)
#define UART_USR__RFNE_CLEAR                        (~UART_USR__RFNE_MASK)
#define UART_USR__RFNE_RESET                        0x0

/* Field TFE definitions */
#define UART_USR__TFE_POS                           2
#define UART_USR__TFE_WIDTH                         1
#define UART_USR__TFE_MASK                          (0x1 << UART_USR__TFE_POS)
#define UART_USR__TFE_SET(x)                        (((x) & 0x1 ) << UART_USR__TFE_POS)
#define UART_USR__TFE_CLEAR                         (~UART_USR__TFE_MASK)
#define UART_USR__TFE_RESET                         0x1

/* Field TFNF definitions */
#define UART_USR__TFNF_POS                          1
#define UART_USR__TFNF_WIDTH                        1
#define UART_USR__TFNF_MASK                         (0x1 << UART_USR__TFNF_POS)
#define UART_USR__TFNF_SET(x)                       (((x) & 0x1 ) << UART_USR__TFNF_POS)
#define UART_USR__TFNF_CLEAR                        (~UART_USR__TFNF_MASK)
#define UART_USR__TFNF_RESET                        0x1

/* Field RSVD_BUSY definitions */
#define UART_USR__RSVD_BUSY_POS                     0
#define UART_USR__RSVD_BUSY_WIDTH                   1
#define UART_USR__RSVD_BUSY_MASK                    (0x1 << UART_USR__RSVD_BUSY_POS)
#define UART_USR__RSVD_BUSY_SET(x)                  (((x) & 0x1 ) << UART_USR__RSVD_BUSY_POS)
#define UART_USR__RSVD_BUSY_CLEAR                   (~UART_USR__RSVD_BUSY_MASK)
#define UART_USR__RSVD_BUSY_RESET                   0x0

/* Fields for register TFL */

/* Field RSVD_TFL_31toADDR_WIDTH definitions */
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_POS       7
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_WIDTH     25
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_MASK      (0x1ffffff << \
                                                     UART_TFL__RSVD_TFL_31toADDR_WIDTH_POS)
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_SET(x)    (((x) & 0x1ffffff ) << \
                                                     UART_TFL__RSVD_TFL_31toADDR_WIDTH_POS)
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_CLEAR     (~UART_TFL__RSVD_TFL_31toADDR_WIDTH_MASK)
#define UART_TFL__RSVD_TFL_31toADDR_WIDTH_RESET     0x0

/* Field tfl definitions */
#define UART_TFL__tfl_POS                           0
#define UART_TFL__tfl_WIDTH                         7
#define UART_TFL__tfl_MASK                          (0x7f << UART_TFL__tfl_POS)
#define UART_TFL__tfl_SET(x)                        (((x) & 0x7f ) << UART_TFL__tfl_POS)
#define UART_TFL__tfl_CLEAR                         (~UART_TFL__tfl_MASK)
#define UART_TFL__tfl_RESET                         0x0

/* Fields for register RFL */

/* Field RSVD_RFL_31toADDR_WIDTH definitions */
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_POS       7
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_WIDTH     25
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_MASK      (0x1ffffff << \
                                                     UART_RFL__RSVD_RFL_31toADDR_WIDTH_POS)
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_SET(x)    (((x) & 0x1ffffff ) << \
                                                     UART_RFL__RSVD_RFL_31toADDR_WIDTH_POS)
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_CLEAR     (~UART_RFL__RSVD_RFL_31toADDR_WIDTH_MASK)
#define UART_RFL__RSVD_RFL_31toADDR_WIDTH_RESET     0x0

/* Field rfl definitions */
#define UART_RFL__rfl_POS                           0
#define UART_RFL__rfl_WIDTH                         7
#define UART_RFL__rfl_MASK                          (0x7f << UART_RFL__rfl_POS)
#define UART_RFL__rfl_SET(x)                        (((x) & 0x7f ) << UART_RFL__rfl_POS)
#define UART_RFL__rfl_CLEAR                         (~UART_RFL__rfl_MASK)
#define UART_RFL__rfl_RESET                         0x0

/* Fields for register SRR */

/* Field RSVD_SRR_31to3 definitions */
#define UART_SRR__RSVD_SRR_31to3_POS                3
#define UART_SRR__RSVD_SRR_31to3_WIDTH              29
#define UART_SRR__RSVD_SRR_31to3_MASK               (0x1fffffff << UART_SRR__RSVD_SRR_31to3_POS)
#define UART_SRR__RSVD_SRR_31to3_SET(x)             (((x) & 0x1fffffff ) << \
                                                    UART_SRR__RSVD_SRR_31to3_POS)
#define UART_SRR__RSVD_SRR_31to3_CLEAR              (~UART_SRR__RSVD_SRR_31to3_MASK)
#define UART_SRR__RSVD_SRR_31to3_RESET              0x0

/* Field XFR definitions */
#define UART_SRR__XFR_POS                           2
#define UART_SRR__XFR_WIDTH                         1
#define UART_SRR__XFR_MASK                          (0x1 << UART_SRR__XFR_POS)
#define UART_SRR__XFR_SET(x)                        (((x) & 0x1 ) << UART_SRR__XFR_POS)
#define UART_SRR__XFR_CLEAR                         (~UART_SRR__XFR_MASK)
#define UART_SRR__XFR_RESET                         0x0

/* Field RFR definitions */
#define UART_SRR__RFR_POS                           1
#define UART_SRR__RFR_WIDTH                         1
#define UART_SRR__RFR_MASK                          (0x1 << UART_SRR__RFR_POS)
#define UART_SRR__RFR_SET(x)                        (((x) & 0x1 ) << UART_SRR__RFR_POS)
#define UART_SRR__RFR_CLEAR                         (~UART_SRR__RFR_MASK)
#define UART_SRR__RFR_RESET                         0x0

/* Field UR definitions */
#define UART_SRR__UR_POS                            0
#define UART_SRR__UR_WIDTH                          1
#define UART_SRR__UR_MASK                           (0x1 << UART_SRR__UR_POS)
#define UART_SRR__UR_SET(x)                         (((x) & 0x1 ) << UART_SRR__UR_POS)
#define UART_SRR__UR_CLEAR                          (~UART_SRR__UR_MASK)
#define UART_SRR__UR_RESET                          0x0

/* Fields for register SRTS */

/* Field RSVD_SRTS_31to1 definitions */
#define UART_SRTS__RSVD_SRTS_31to1_POS              1
#define UART_SRTS__RSVD_SRTS_31to1_WIDTH            31
#define UART_SRTS__RSVD_SRTS_31to1_MASK             (0x7fffffff << UART_SRTS__RSVD_SRTS_31to1_POS)
#define UART_SRTS__RSVD_SRTS_31to1_SET(x)           (((x) & 0x7fffffff ) << \
                                                     UART_SRTS__RSVD_SRTS_31to1_POS)
#define UART_SRTS__RSVD_SRTS_31to1_CLEAR            (~UART_SRTS__RSVD_SRTS_31to1_MASK)
#define UART_SRTS__RSVD_SRTS_31to1_RESET            0x0

/* Field SRTS definitions */
#define UART_SRTS__SRTS_POS                         0
#define UART_SRTS__SRTS_WIDTH                       1
#define UART_SRTS__SRTS_MASK                        (0x1 << UART_SRTS__SRTS_POS)
#define UART_SRTS__SRTS_SET(x)                      (((x) & 0x1 ) << UART_SRTS__SRTS_POS)
#define UART_SRTS__SRTS_CLEAR                       (~UART_SRTS__SRTS_MASK)
#define UART_SRTS__SRTS_RESET                       0x0

/* Fields for register SBCR */

/* Field RSVD_SBCR_31to1 definitions */
#define UART_SBCR__RSVD_SBCR_31to1_POS              1
#define UART_SBCR__RSVD_SBCR_31to1_WIDTH            31
#define UART_SBCR__RSVD_SBCR_31to1_MASK             (0x7fffffff << UART_SBCR__RSVD_SBCR_31to1_POS)
#define UART_SBCR__RSVD_SBCR_31to1_SET(x)           (((x) & 0x7fffffff ) << \
                                                     UART_SBCR__RSVD_SBCR_31to1_POS)
#define UART_SBCR__RSVD_SBCR_31to1_CLEAR            (~UART_SBCR__RSVD_SBCR_31to1_MASK)
#define UART_SBCR__RSVD_SBCR_31to1_RESET            0x0

/* Field SBCB definitions */
#define UART_SBCR__SBCB_POS                         0
#define UART_SBCR__SBCB_WIDTH                       1
#define UART_SBCR__SBCB_MASK                        (0x1 << UART_SBCR__SBCB_POS)
#define UART_SBCR__SBCB_SET(x)                      (((x) & 0x1 ) << UART_SBCR__SBCB_POS)
#define UART_SBCR__SBCB_CLEAR                       (~UART_SBCR__SBCB_MASK)
#define UART_SBCR__SBCB_RESET                       0x0

/* Fields for register SDMAM */

/* Field RSVD_SDMAM_31to1 definitions */
#define UART_SDMAM__RSVD_SDMAM_31to1_POS            1
#define UART_SDMAM__RSVD_SDMAM_31to1_WIDTH          31
#define UART_SDMAM__RSVD_SDMAM_31to1_MASK           (0x7fffffff << \
                                                     UART_SDMAM__RSVD_SDMAM_31to1_POS)
#define UART_SDMAM__RSVD_SDMAM_31to1_SET(x)         (((x) & 0x7fffffff ) << \
                                                     UART_SDMAM__RSVD_SDMAM_31to1_POS)
#define UART_SDMAM__RSVD_SDMAM_31to1_CLEAR          (~UART_SDMAM__RSVD_SDMAM_31to1_MASK)
#define UART_SDMAM__RSVD_SDMAM_31to1_RESET          0x0

/* Field SDMAM definitions */
#define UART_SDMAM__SDMAM_POS                       0
#define UART_SDMAM__SDMAM_WIDTH                     1
#define UART_SDMAM__SDMAM_MASK                      (0x1 << UART_SDMAM__SDMAM_POS)
#define UART_SDMAM__SDMAM_SET(x)                    (((x) & 0x1 ) << UART_SDMAM__SDMAM_POS)
#define UART_SDMAM__SDMAM_CLEAR                     (~UART_SDMAM__SDMAM_MASK)
#define UART_SDMAM__SDMAM_RESET                     0x0

/* Fields for register SFE */

/* Field RSVD_SFE_31to1 definitions */
#define UART_SFE__RSVD_SFE_31to1_POS                1
#define UART_SFE__RSVD_SFE_31to1_WIDTH              31
#define UART_SFE__RSVD_SFE_31to1_MASK               (0x7fffffff << UART_SFE__RSVD_SFE_31to1_POS)
#define UART_SFE__RSVD_SFE_31to1_SET(x)             (((x) & 0x7fffffff ) << \
                                                     UART_SFE__RSVD_SFE_31to1_POS)
#define UART_SFE__RSVD_SFE_31to1_CLEAR              (~UART_SFE__RSVD_SFE_31to1_MASK)
#define UART_SFE__RSVD_SFE_31to1_RESET              0x0

/* Field SFE definitions */
#define UART_SFE__SFE_POS                           0
#define UART_SFE__SFE_WIDTH                         1
#define UART_SFE__SFE_MASK                          (0x1 << UART_SFE__SFE_POS)
#define UART_SFE__SFE_SET(x)                        (((x) & 0x1 ) << UART_SFE__SFE_POS)
#define UART_SFE__SFE_CLEAR                         (~UART_SFE__SFE_MASK)
#define UART_SFE__SFE_RESET                         0x0

/* Fields for register SRT */

/* Field RSVD_SRT_31to2 definitions */
#define UART_SRT__RSVD_SRT_31to2_POS                2
#define UART_SRT__RSVD_SRT_31to2_WIDTH              30
#define UART_SRT__RSVD_SRT_31to2_MASK               (0x3fffffff << UART_SRT__RSVD_SRT_31to2_POS)
#define UART_SRT__RSVD_SRT_31to2_SET(x)             (((x) & 0x3fffffff ) << \
                                                     UART_SRT__RSVD_SRT_31to2_POS)
#define UART_SRT__RSVD_SRT_31to2_CLEAR              (~UART_SRT__RSVD_SRT_31to2_MASK)
#define UART_SRT__RSVD_SRT_31to2_RESET              0x0

/* Field SRT definitions */
#define UART_SRT__SRT_POS                           0
#define UART_SRT__SRT_WIDTH                         2
#define UART_SRT__SRT_MASK                          (0x3 << UART_SRT__SRT_POS)
#define UART_SRT__SRT_SET(x)                        (((x) & 0x3 ) << UART_SRT__SRT_POS)
#define UART_SRT__SRT_CLEAR                         (~UART_SRT__SRT_MASK)
#define UART_SRT__SRT_RESET                         0x0

/* Fields for register STET */

/* Field RSVD_STET_31to2 definitions */
#define UART_STET__RSVD_STET_31to2_POS              2
#define UART_STET__RSVD_STET_31to2_WIDTH            30
#define UART_STET__RSVD_STET_31to2_MASK             (0x3fffffff << UART_STET__RSVD_STET_31to2_POS)
#define UART_STET__RSVD_STET_31to2_SET(x)           (((x) & 0x3fffffff ) << \
                                                     UART_STET__RSVD_STET_31to2_POS)
#define UART_STET__RSVD_STET_31to2_CLEAR            (~UART_STET__RSVD_STET_31to2_MASK)
#define UART_STET__RSVD_STET_31to2_RESET            0x0

/* Field STET definitions */
#define UART_STET__STET_POS                         0
#define UART_STET__STET_WIDTH                       2
#define UART_STET__STET_MASK                        (0x3 << UART_STET__STET_POS)
#define UART_STET__STET_SET(x)                      (((x) & 0x3 ) << UART_STET__STET_POS)
#define UART_STET__STET_CLEAR                       (~UART_STET__STET_MASK)
#define UART_STET__STET_RESET                       0x0

/* Fields for register HTX */

/* Field RSVD_HTX_31to1 definitions */
#define UART_HTX__RSVD_HTX_31to1_POS                1
#define UART_HTX__RSVD_HTX_31to1_WIDTH              31
#define UART_HTX__RSVD_HTX_31to1_MASK               (0x7fffffff << UART_HTX__RSVD_HTX_31to1_POS)
#define UART_HTX__RSVD_HTX_31to1_SET(x)             (((x) & 0x7fffffff ) << \
                                                     UART_HTX__RSVD_HTX_31to1_POS)
#define UART_HTX__RSVD_HTX_31to1_CLEAR              (~UART_HTX__RSVD_HTX_31to1_MASK)
#define UART_HTX__RSVD_HTX_31to1_RESET              0x0

/* Field HTX definitions */
#define UART_HTX__HTX_POS                            0
#define UART_HTX__HTX_WIDTH                          1
#define UART_HTX__HTX_MASK                           (0x1 << UART_HTX__HTX_POS)
#define UART_HTX__HTX_SET(x)                         (((x) & 0x1 ) << UART_HTX__HTX_POS)
#define UART_HTX__HTX_CLEAR                          (~UART_HTX__HTX_MASK)
#define UART_HTX__HTX_RESET                          0x0

/* Fields for register DMASA */

/* Field RSVD_DMASA_31to1 definitions */
#define UART_DMASA__RSVD_DMASA_31to1_POS            1
#define UART_DMASA__RSVD_DMASA_31to1_WIDTH          31
#define UART_DMASA__RSVD_DMASA_31to1_MASK           (0x7fffffff << \
                                                     UART_DMASA__RSVD_DMASA_31to1_POS)
#define UART_DMASA__RSVD_DMASA_31to1_SET(x)         (((x) & 0x7fffffff ) << \
                                                     UART_DMASA__RSVD_DMASA_31to1_POS)
#define UART_DMASA__RSVD_DMASA_31to1_CLEAR          (~UART_DMASA__RSVD_DMASA_31to1_MASK)
#define UART_DMASA__RSVD_DMASA_31to1_RESET          0x0

/* Field DMASA definitions */
#define UART_DMASA__DMASA_POS                       0
#define UART_DMASA__DMASA_WIDTH                     1
#define UART_DMASA__DMASA_MASK                      (0x1 << UART_DMASA__DMASA_POS)
#define UART_DMASA__DMASA_SET(x)                    (((x) & 0x1 ) << UART_DMASA__DMASA_POS)
#define UART_DMASA__DMASA_CLEAR                     (~UART_DMASA__DMASA_MASK)
#define UART_DMASA__DMASA_RESET                     0x0

/* Fields for register DLF */

/* Field RSVD_DLF definitions */
#define UART_DLF__RSVD_DLF_POS                      4
#define UART_DLF__RSVD_DLF_WIDTH                    28
#define UART_DLF__RSVD_DLF_MASK                     (0xfffffff << UART_DLF__RSVD_DLF_POS)
#define UART_DLF__RSVD_DLF_SET(x)                   (((x) & 0xfffffff ) << UART_DLF__RSVD_DLF_POS)
#define UART_DLF__RSVD_DLF_CLEAR                    (~UART_DLF__RSVD_DLF_MASK)
#define UART_DLF__RSVD_DLF_RESET                    0x0

/* Field DLF definitions */
#define UART_DLF__DLF_POS                           0
#define UART_DLF__DLF_WIDTH                         4
#define UART_DLF__DLF_MASK                          (0xf << UART_DLF__DLF_POS)
#define UART_DLF__DLF_SET(x)                        (((x) & 0xf ) << UART_DLF__DLF_POS)
#define UART_DLF__DLF_CLEAR                         (~UART_DLF__DLF_MASK)
#define UART_DLF__DLF_RESET                         0x0

/* Fields for register REG_TIMEOUT_RST */

/* Field RSVD_REG_TIMEOUT_RST definitions */
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS        4
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_WIDTH      28
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK       (0xfffffff << \
                                                  UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_SET(x)     (((x) & 0xfffffff ) << \
                                                  UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_CLEAR      \
                                                 (~UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK)
#define UART_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_RESET      0x0

/* Field REG_TIMEOUT_RST definitions */
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS     0
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_WIDTH   4
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_MASK    (0xf << \
                                                      UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS)
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_SET(x)  (((x) & 0xf ) << \
                                                      UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS)
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_CLEAR   (~UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_MASK)
#define UART_REG_TIMEOUT_RST__REG_TIMEOUT_RST_RESET   0x8

/* Fields for register CPR */

/* Field RSVD_CPR_31to24 definitions */
#define UART_CPR__RSVD_CPR_31to24_POS               24
#define UART_CPR__RSVD_CPR_31to24_WIDTH             8
#define UART_CPR__RSVD_CPR_31to24_MASK              (0xff << UART_CPR__RSVD_CPR_31to24_POS)
#define UART_CPR__RSVD_CPR_31to24_SET(x)            (((x) & 0xff ) << \
                                                     UART_CPR__RSVD_CPR_31to24_POS)
#define UART_CPR__RSVD_CPR_31to24_CLEAR             (~UART_CPR__RSVD_CPR_31to24_MASK)
#define UART_CPR__RSVD_CPR_31to24_RESET             0x0

/* Field FIFO_MODE definitions */
#define UART_CPR__FIFO_MODE_POS                     16
#define UART_CPR__FIFO_MODE_WIDTH                   8
#define UART_CPR__FIFO_MODE_MASK                    (0xff << UART_CPR__FIFO_MODE_POS)
#define UART_CPR__FIFO_MODE_SET(x)                  (((x) & 0xff ) << UART_CPR__FIFO_MODE_POS)
#define UART_CPR__FIFO_MODE_CLEAR                   (~UART_CPR__FIFO_MODE_MASK)
#define UART_CPR__FIFO_MODE_RESET                   0x4

/* Field RSVD_CPR_15to14 definitions */
#define UART_CPR__RSVD_CPR_15to14_POS               14
#define UART_CPR__RSVD_CPR_15to14_WIDTH             2
#define UART_CPR__RSVD_CPR_15to14_MASK              (0x3 << UART_CPR__RSVD_CPR_15to14_POS)
#define UART_CPR__RSVD_CPR_15to14_SET(x)            (((x) & 0x3 ) << UART_CPR__RSVD_CPR_15to14_POS)
#define UART_CPR__RSVD_CPR_15to14_CLEAR             (~UART_CPR__RSVD_CPR_15to14_MASK)
#define UART_CPR__RSVD_CPR_15to14_RESET             0x0

/* Field DMA_EXTRA definitions */
#define UART_CPR__DMA_EXTRA_POS                     13
#define UART_CPR__DMA_EXTRA_WIDTH                   1
#define UART_CPR__DMA_EXTRA_MASK                    (0x1 << UART_CPR__DMA_EXTRA_POS)
#define UART_CPR__DMA_EXTRA_SET(x)                  (((x) & 0x1 ) << UART_CPR__DMA_EXTRA_POS)
#define UART_CPR__DMA_EXTRA_CLEAR                   (~UART_CPR__DMA_EXTRA_MASK)
#define UART_CPR__DMA_EXTRA_RESET                   0x1

/* Field UART_ADD_ENCODED_PARAMS definitions */
#define UART_CPR__UART_ADD_ENCODED_PARAMS_POS       12
#define UART_CPR__UART_ADD_ENCODED_PARAMS_WIDTH     1
#define UART_CPR__UART_ADD_ENCODED_PARAMS_MASK      (0x1 << UART_CPR__UART_ADD_ENCODED_PARAMS_POS)
#define UART_CPR__UART_ADD_ENCODED_PARAMS_SET(x)    (((x) & 0x1 ) << \
                                                     UART_CPR__UART_ADD_ENCODED_PARAMS_POS)
#define UART_CPR__UART_ADD_ENCODED_PARAMS_CLEAR     (~UART_CPR__UART_ADD_ENCODED_PARAMS_MASK)
#define UART_CPR__UART_ADD_ENCODED_PARAMS_RESET     0x1

/* Field SHADOW definitions */
#define UART_CPR__SHADOW_POS                        11
#define UART_CPR__SHADOW_WIDTH                      1
#define UART_CPR__SHADOW_MASK                       (0x1 << UART_CPR__SHADOW_POS)
#define UART_CPR__SHADOW_SET(x)                     (((x) & 0x1 ) << UART_CPR__SHADOW_POS)
#define UART_CPR__SHADOW_CLEAR                      (~UART_CPR__SHADOW_MASK)
#define UART_CPR__SHADOW_RESET                      0x1

/* Field FIFO_STAT definitions */
#define UART_CPR__FIFO_STAT_POS                     10
#define UART_CPR__FIFO_STAT_WIDTH                   1
#define UART_CPR__FIFO_STAT_MASK                    (0x1 << UART_CPR__FIFO_STAT_POS)
#define UART_CPR__FIFO_STAT_SET(x)                  (((x) & 0x1 ) << UART_CPR__FIFO_STAT_POS)
#define UART_CPR__FIFO_STAT_CLEAR                   (~UART_CPR__FIFO_STAT_MASK)
#define UART_CPR__FIFO_STAT_RESET                   0x1

/* Field FIFO_ACCESS definitions */
#define UART_CPR__FIFO_ACCESS_POS                   9
#define UART_CPR__FIFO_ACCESS_WIDTH                 1
#define UART_CPR__FIFO_ACCESS_MASK                  (0x1 << UART_CPR__FIFO_ACCESS_POS)
#define UART_CPR__FIFO_ACCESS_SET(x)                (((x) & 0x1 ) << UART_CPR__FIFO_ACCESS_POS)
#define UART_CPR__FIFO_ACCESS_CLEAR                 (~UART_CPR__FIFO_ACCESS_MASK)
#define UART_CPR__FIFO_ACCESS_RESET                 0x0

/* Field ADDITIONAL_FEAT definitions */
#define UART_CPR__ADDITIONAL_FEAT_POS               8
#define UART_CPR__ADDITIONAL_FEAT_WIDTH             1
#define UART_CPR__ADDITIONAL_FEAT_MASK              (0x1 << UART_CPR__ADDITIONAL_FEAT_POS)
#define UART_CPR__ADDITIONAL_FEAT_SET(x)            (((x) & 0x1 ) << UART_CPR__ADDITIONAL_FEAT_POS)
#define UART_CPR__ADDITIONAL_FEAT_CLEAR             (~UART_CPR__ADDITIONAL_FEAT_MASK)
#define UART_CPR__ADDITIONAL_FEAT_RESET             0x1

/* Field SIR_LP_MODE definitions */
#define UART_CPR__SIR_LP_MODE_POS                   7
#define UART_CPR__SIR_LP_MODE_WIDTH                 1
#define UART_CPR__SIR_LP_MODE_MASK                  (0x1 << UART_CPR__SIR_LP_MODE_POS)
#define UART_CPR__SIR_LP_MODE_SET(x)                (((x) & 0x1 ) << UART_CPR__SIR_LP_MODE_POS)
#define UART_CPR__SIR_LP_MODE_CLEAR                 (~UART_CPR__SIR_LP_MODE_MASK)
#define UART_CPR__SIR_LP_MODE_RESET                 0x0

/* Field SIR_MODE definitions */
#define UART_CPR__SIR_MODE_POS                      6
#define UART_CPR__SIR_MODE_WIDTH                    1
#define UART_CPR__SIR_MODE_MASK                     (0x1 << UART_CPR__SIR_MODE_POS)
#define UART_CPR__SIR_MODE_SET(x)                   (((x) & 0x1 ) << UART_CPR__SIR_MODE_POS)
#define UART_CPR__SIR_MODE_CLEAR                    (~UART_CPR__SIR_MODE_MASK)
#define UART_CPR__SIR_MODE_RESET                    0x0

/* Field THRE_MODE definitions */
#define UART_CPR__THRE_MODE_POS                     5
#define UART_CPR__THRE_MODE_WIDTH                   1
#define UART_CPR__THRE_MODE_MASK                    (0x1 << UART_CPR__THRE_MODE_POS)
#define UART_CPR__THRE_MODE_SET(x)                  (((x) & 0x1 ) << UART_CPR__THRE_MODE_POS)
#define UART_CPR__THRE_MODE_CLEAR                   (~UART_CPR__THRE_MODE_MASK)
#define UART_CPR__THRE_MODE_RESET                   0x1

/* Field AFCE_MODE definitions */
#define UART_CPR__AFCE_MODE_POS                     4
#define UART_CPR__AFCE_MODE_WIDTH                   1
#define UART_CPR__AFCE_MODE_MASK                    (0x1 << UART_CPR__AFCE_MODE_POS)
#define UART_CPR__AFCE_MODE_SET(x)                  (((x) & 0x1 ) << UART_CPR__AFCE_MODE_POS)
#define UART_CPR__AFCE_MODE_CLEAR                   (~UART_CPR__AFCE_MODE_MASK)
#define UART_CPR__AFCE_MODE_RESET                   0x1

/* Field RSVD_CPR_3to2 definitions */
#define UART_CPR__RSVD_CPR_3to2_POS                 2
#define UART_CPR__RSVD_CPR_3to2_WIDTH               2
#define UART_CPR__RSVD_CPR_3to2_MASK                (0x3 << UART_CPR__RSVD_CPR_3to2_POS)
#define UART_CPR__RSVD_CPR_3to2_SET(x)              (((x) & 0x3 ) << UART_CPR__RSVD_CPR_3to2_POS)
#define UART_CPR__RSVD_CPR_3to2_CLEAR               (~UART_CPR__RSVD_CPR_3to2_MASK)
#define UART_CPR__RSVD_CPR_3to2_RESET               0x0

/* Field APB_DATA_WIDTH definitions */
#define UART_CPR__APB_DATA_WIDTH_POS                0
#define UART_CPR__APB_DATA_WIDTH_WIDTH              2
#define UART_CPR__APB_DATA_WIDTH_MASK               (0x3 << UART_CPR__APB_DATA_WIDTH_POS)
#define UART_CPR__APB_DATA_WIDTH_SET(x)             (((x) & 0x3 ) << UART_CPR__APB_DATA_WIDTH_POS)
#define UART_CPR__APB_DATA_WIDTH_CLEAR              (~UART_CPR__APB_DATA_WIDTH_MASK)
#define UART_CPR__APB_DATA_WIDTH_RESET              0x2

/* Fields for register UCV */

/* Field UART_Component_Version definitions */
#define UART_UCV__UART_Component_Version_POS        0
#define UART_UCV__UART_Component_Version_WIDTH      32
#define UART_UCV__UART_Component_Version_MASK       (0xffffffff << \
                                                    UART_UCV__UART_Component_Version_POS)
#define UART_UCV__UART_Component_Version_SET(x)     (((x) & 0xffffffff ) << \
                                                    UART_UCV__UART_Component_Version_POS)
#define UART_UCV__UART_Component_Version_CLEAR      (~UART_UCV__UART_Component_Version_MASK)
#define UART_UCV__UART_Component_Version_RESET      0x3430332a

/* Fields for register CTR */

/* Field Peripheral_ID definitions */
#define UART_CTR__Peripheral_ID_POS                 0
#define UART_CTR__Peripheral_ID_WIDTH               32
#define UART_CTR__Peripheral_ID_MASK                (0xffffffff << UART_CTR__Peripheral_ID_POS)
#define UART_CTR__Peripheral_ID_SET(x)              (((x) & 0xffffffff ) << \
                                                     UART_CTR__Peripheral_ID_POS)
#define UART_CTR__Peripheral_ID_CLEAR               (~UART_CTR__Peripheral_ID_MASK)
#define UART_CTR__Peripheral_ID_RESET               0x44570110

/* For HW Register and Field access */
#define UART_REG_FIELD_MASK(reg, field)             UART_##reg##__##field##_MASK
#define UART_REG_FIELD_POS(reg, field)              UART_##reg##__##field##_POS
#define UART_REG_FIELD_CLEAR(reg, field)            UART_##reg##__##field##_CLEAR
#define UART_REG_FIELD_WIDTH(reg, field)            UART_##reg##__##field##_WIDTH
#define UART_REG_FIELD_SET(reg, field, x)           UART_##reg##__##field##_SET(x)

#define UART_REG_GET_FIELD(reg, reg_val, field) \
    (((reg_val) & UART_REG_FIELD_MASK(reg, field)) >> UART_REG_FIELD_POS(reg, field))

#define UART_REG_SET_FIELD(reg, base_addr, field, value)   \
{                                                          \
  uint32_t temp = UART_##reg(base_addr);	           \
  temp &= UART_REG_FIELD_CLEAR(reg, field);		   \
  temp |= UART_REG_FIELD_SET(reg, field, value);           \
  UART_##reg(base_addr) = temp;	                           \
}

#ifdef __cplusplus
}
#endif

#endif /* _UART_REGISTERS_H_ */
