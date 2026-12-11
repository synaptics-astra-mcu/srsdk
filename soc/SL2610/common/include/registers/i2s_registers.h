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

#ifndef _I2S_REGISTERS_H_
#define _I2S_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

/* Generic register field helpers (driver-agnostic). */
#define I2S_REG_FIELD_MASK(reg, field)             I2S_##reg##__##field##_MASK
#define I2S_REG_FIELD_POS(reg, field)              I2S_##reg##__##field##_POS
#define I2S_REG_FIELD_SET(reg, field, value) \
    (((uint32_t)(value) << I2S_REG_FIELD_POS(reg, field)) & I2S_REG_FIELD_MASK(reg, field))
#define I2S_REG_FIELD_GET(regval, reg, field) \
    (((uint32_t)(regval) & I2S_REG_FIELD_MASK(reg, field)) >> I2S_REG_FIELD_POS(reg, field))
#define I2S_REG_FIELD_UPDATE(regval, reg, field, value) \
    (((regval) & ~I2S_REG_FIELD_MASK(reg, field)) | I2S_REG_FIELD_SET(reg, field, value))

typedef struct {
    __IO uint32_t SECAUD_CLKDIV;   /* +0x00 */
    __IO uint32_t SECAUD_CTRL;     /* +0x04 */
    __IO uint32_t SECAUD_CTRL1;    /* +0x08 */
    __IO uint32_t TSD0_SEC_CTRL;   /* +0x0C */
    __IO uint32_t DBG_DEBUGHI;     /* +0x10 */
    __IO uint32_t DBG_DEBUGLO;     /* +0x14 */
    __IO uint32_t SECPORT;         /* +0x18 */
    __IO uint32_t APRKT;           /* +0x1C */
    __IO uint32_t INT;             /* +0x20 */
    __IO uint32_t PSC;             /* +0x24 */
    __IO uint32_t STOP;            /* +0x28 */
    __IO uint32_t UFCNT;           /* +0x2C */
} SEC_Type;

typedef struct {
    __IO uint32_t MICCTRL_CLKDIV;   /* +0x00 */
    __IO uint32_t MICCTRL_CTRL;     /* +0x04 */
    __IO uint32_t MICCTRL_CTRL1;    /* +0x08 */
    __IO uint32_t RSD0_CTRL;        /* +0x0C */
    __IO uint32_t DBG_DBG;          /* +0x10 */
    __IO uint32_t DBG_DEBUGHI;      /* +0x14 */
    __IO uint32_t DBG_DEBUGLO;      /* +0x18 */
    __IO uint32_t MM_MODE;          /* +0x1C */
    __IO uint32_t RXPORT;           /* +0x20 */
    __IO uint32_t INT;              /* +0x24 */
    __IO uint32_t APRKT;            /* +0x28 */
    __IO uint32_t PSC;              /* +0x2C */
    __IO uint32_t STOP;             /* +0x30 */
} MIC_Type;

typedef struct {
    __IO uint32_t ACLK_CTRL;   /* +0x00 */
} MCLKSEC_Type;

typedef struct
{
    __IO uint32_t REG;
} IOSELTX_REG_Type;

typedef struct
{
    /* ===================== 0x0000 : SEC[3] ===================== */
    SEC_Type SEC[3];  /* SEC1 = SEC[0], SEC2 = SEC[1], SEC3 = SEC[2] */

    /* ===================== MIC Blocks ===================== */
    MIC_Type MIC[3];  // MIC21 = MIC[0], MIC22 = MIC[1], MIC23 = MIC[2]

    /* ===================== 0x012C : SPDIF ===================== */
    __IO uint32_t FA_AIO_SPDIF_CLKDIV;              /* 0x012C */
    __IO uint32_t FA_AIO_SPDIF_SPDIF_CTRL;          /* 0x0130 */
    __IO uint32_t FA_AIO_SPDIF_DBG_DEBUGHI;         /* 0x0134 */
    __IO uint32_t FA_AIO_SPDIF_DBG_DEBUGLO;         /* 0x0138 */
    __IO uint32_t FA_AIO_SPDIF_CTRL1;               /* 0x013C */
    __IO uint32_t FA_AIO_SPDIF_CTRL2;               /* 0x0140 */
    __IO uint32_t FA_AIO_SPDIF_CTRL3;               /* 0x0144 */
    __IO uint32_t FA_AIO_SPDIF_CTRL4;               /* 0x0148 */

    /* ===================== 0x014C : SPDIF RX ===================== */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL1;        /* 0x014C */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL2;        /* 0x0150 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL3;        /* 0x0154 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL4;        /* 0x0158 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL5;        /* 0x015C */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL6;        /* 0x0160 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL7;        /* 0x0164 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL8;        /* 0x0168 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL9;        /* 0x016C */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL10;       /* 0x0170 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL11;       /* 0x0174 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL_CTRL12;       /* 0x0178 */
    __I  uint32_t FA_AIO_SPDIFRX_STATUS_STATUS;     /* 0x017C */

    __IO uint32_t FA_AIO_SPDIFRX_CTRL1;             /* 0x0180 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL2;             /* 0x0184 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL3;             /* 0x0188 */
    __IO uint32_t FA_AIO_SPDIFRX_CTRL4;             /* 0x018C */

    /* ===================== 0x0190 : PDM ===================== */
    __IO uint32_t FA_AIO_PDM_CTRL1;                 /* 0x0190 */
    __IO uint32_t FA_AIO_PDM_APRKT;                 /* 0x0194 */
    __IO uint32_t FA_AIO_PDM_INT;                   /* 0x0198 */
    __I  uint32_t FA_AIO_PDM_RXDATA;                /* 0x019C */
    __IO uint32_t FA_AIO_PDM_INTLMODE;              /* 0x01A0 */
    __IO uint32_t FA_AIO_PDM_INTLMAP;               /* 0x01A4 */
    __IO uint32_t FA_AIO_PDM_PDM0_CTRL;             /* 0x01A8 */
    __IO uint32_t FA_AIO_PDM_PDM0_CTRL2;            /* 0x01AC */
    __IO uint32_t FA_AIO_PDM_PDM1_CTRL;             /* 0x01B0 */
    __IO uint32_t FA_AIO_PDM_PDM1_CTRL2;            /* 0x01B4 */
    __IO uint32_t FA_AIO_PDM_PDM2_CTRL;             /* 0x01B8 */
    __IO uint32_t FA_AIO_PDM_PDM2_CTRL2;            /* 0x01BC */
    __IO uint32_t FA_AIO_PDM_PDM3_CTRL;             /* 0x01C0 */
    __IO uint32_t FA_AIO_PDM_PDM3_CTRL2;            /* 0x01C4 */

    /* ===================== 0x01C8 : DMIC ===================== */
    __IO uint32_t FA_AIO_DMIC_CLK_DMIC_Reset;       /* 0x01C8 */
    __IO uint32_t FA_AIO_DMIC_CLK_DMIC_Core_Clock_Config; /* 0x01CC */
    __IO uint32_t FA_AIO_DMIC_CLK_DMIC_EXTIFABC_Clock_Config; /* 0x01D0 */
    __IO uint32_t FA_AIO_DMIC_CLK_DMIC_EXTIFD_Clock_Config;   /* 0x01D4 */
    __IO uint32_t FA_AIO_DMIC_CLK_PDMICLKO;         /* 0x01D8 */
    __I  uint32_t FA_AIO_DMIC_STATUS;               /* 0x01DC */
    __IO uint32_t FA_AIO_DMIC_CONTROL;              /* 0x01E0 */
    __IO uint32_t FA_AIO_DMIC_APRKT;                /* 0x01E4 */
    __IO uint32_t FA_AIO_DMIC_INT;                  /* 0x01E8 */
    __IO uint32_t FA_AIO_DMIC_FLUSH;                /* 0x01EC */
    __IO uint32_t FA_AIO_DMIC_DECIMATION_CONTROL;   /* 0x01F0 */
    __IO uint32_t FA_AIO_DMIC_MICROPHONE_CONFIGURATION; /* 0x01F4 */
    __IO uint32_t FA_AIO_DMIC_GAIN_MIC_PAIR_A;      /* 0x01F8 */
    __IO uint32_t FA_AIO_DMIC_GAIN_MIC_PAIR_B;      /* 0x01FC */
    __IO uint32_t FA_AIO_DMIC_GAIN_MIC_PAIR_C;      /* 0x0200 */
    __IO uint32_t FA_AIO_DMIC_GAIN_MIC_PAIR_D;      /* 0x0204 */
    __IO uint32_t FA_AIO_DMIC_GAIN_RAMP_CONTROL;    /* 0x0208 */

    /* ===================== 0x020C : IOSEL ===================== */
    IOSELTX_REG_Type IOSELTX_SECBCLK[5];   /* 0x020C – 0x021C */
    IOSELTX_REG_Type IOSELTX_SECFSYNC[5];  /* 0x0220 – 0x0230 */

    /* ===================== 0x0234 : IRQ ===================== */
    __IO uint32_t FA_AIO_IRQENABLE;                 /* 0x0234 */
    __IO uint32_t FA_AIO_IRQENBSTOP;                /* 0x0238 */
    __IO uint32_t FA_AIO_IRQENABLE1;                /* 0x023C */
    __IO uint32_t FA_AIO_IRQENABLE2;                /* 0x0240 */
    __IO uint32_t FA_AIO_IRQENABLE3;                /* 0x0244 */
    __IO uint32_t FA_AIO_IRQENABLE4;                /* 0x0248 */
    __IO uint32_t FA_AIO_IRQENABLE5;                /* 0x024C */
    __IO uint32_t FA_AIO_IRQENABLE6;                /* 0x0250 */
    __IO uint32_t FA_AIO_IRQENABLE7;                /* 0x0254 */
    __IO uint32_t FA_AIO_IRQENABLE8;                /* 0x0258 */
    __IO uint32_t FA_AIO_IRQENABLE9;                /* 0x025C */
    __IO uint32_t FA_AIO_IRQENABLE10;               /* 0x0260 */
    __IO uint32_t FA_AIO_IRQENABLE11;               /* 0x0264 */
    __IO uint32_t FA_AIO_IRQENABLE12;               /* 0x0268 */
    __IO uint32_t FA_AIO_IRQENABLE13;               /* 0x026C */
    __IO uint32_t FA_AIO_IRQENSPDIF;                /* 0x0270 */
    __I  uint32_t FA_AIO_IRQSTS;                    /* 0x0274 */
    __IO uint32_t FA_AIO_IRQSTOP;                   /* 0x0278 */
    __I  uint32_t FA_AIO_IRQSTS1;                   /* 0x027C */
    __I  uint32_t FA_AIO_IRQSTS2;                   /* 0x0280 */
    __I  uint32_t FA_AIO_IRQSTS3;                   /* 0x0284 */
    __I  uint32_t FA_AIO_IRQSTS4;                   /* 0x0288 */
    __I  uint32_t FA_AIO_IRQSTS5;                   /* 0x028C */
    __I  uint32_t FA_AIO_IRQSTS6;                   /* 0x0290 */
    __I  uint32_t FA_AIO_IRQSTS7;                   /* 0x0294 */
    __I  uint32_t FA_AIO_IRQSTS8;                   /* 0x0298 */
    __I  uint32_t FA_AIO_IRQSTS9;                   /* 0x029C */
    __I  uint32_t FA_AIO_IRQSTS10;                  /* 0x02A0 */
    __I  uint32_t FA_AIO_IRQSTS11;                  /* 0x02A4 */
    __I  uint32_t FA_AIO_IRQSTS12;                  /* 0x02A8 */
    __I  uint32_t FA_AIO_IRQSTS13;                  /* 0x02AC */
    __I  uint32_t FA_AIO_IRQSTS14;                  /* 0x02B0 */

    /* ===================== 0x02B4 : CLOCK / SYS ===================== */
    MCLKSEC_Type MCLKSEC[5];                        /* 0x02B4 – 0x02C4 */
    __IO uint32_t FA_AIO_MCLKPDM_ACLK_CTRL;         /* 0x02C8 */
    __IO uint32_t FA_AIO_MCLKSPF_ACLK_CTRL;         /* 0x02CC */
    __IO uint32_t FA_AIO_SW_RST;                    /* 0x02D0 */
    __IO uint32_t FA_AIO_CLK_GATE_EN;               /* 0x02D4 */
    __IO uint32_t FA_AIO_SAMP_CTRL;                 /* 0x02D8 */
    __IO uint32_t FA_AIO_SAMPINFO_REQ;              /* 0x02DC */

    /* ===================== 0x02E0 : SCR / STR ===================== */

    __IO uint32_t FA_AIO_SCR[17];                   /* 0x02E0 – 0x0320 */
    __IO uint32_t FA_AIO_STR[17];                   /* 0x0324 – 0x0364 */

    __IO uint32_t FA_AIO_ATR;                       /* 0x0368 */
    __IO uint32_t FA_AIO_XFEED1;                    /* 0x036C */
    __IO uint32_t FA_AIO_XFEED2;                    /* 0x0370 */

    /* ===================== 0x0374 : FINAL ===================== */
    __IO uint32_t FA_AIO_DMIC_SRAMPWR_ctrl;         /* 0x0374 */
    __IO uint32_t FA_AIO_DRT_DA_CTRL;               /* 0x0378 */
    __IO uint32_t FA_AIO_DRT_DA_APRKT;              /* 0x037C */
    __IO uint32_t FA_AIO_DRT_DA_INT;                /* 0x0380 */
    __IO uint32_t FA_AIO_DRT_AD_CTRL;               /* 0x0384 */
    __IO uint32_t FA_AIO_DRT_AD_APRKT;              /* 0x0388 */
    __IO uint32_t FA_AIO_DRT_AD_INT;                /* 0x038C */
    __IO uint32_t FA_AIO_DCLASS_CTRL;               /* 0x0390 */
    __IO uint32_t FA_AIO_DCLASS_APRKT;              /* 0x0394 */
    __IO uint32_t FA_AIO_DCLASS_INT;                /* 0x0398 */
    __IO uint32_t FA_AIO_APRKT_EN;                  /* 0x039C */
    __I  uint32_t FA_AIO_STARTED;                  /* 0x03A0 */
    __IO uint32_t FA_AIO_APRPR;                     /* 0x03A4 */
    __IO uint32_t FA_AIO_STOP;                      /* 0x03A8 */
    __IO uint32_t FA_AIO_GPIO_ETM;                  /* 0x03AC */
    __IO uint32_t FA_AIO_GPIO_TRIG;                 /* 0x03B0 */
    __IO uint32_t FA_AIO_GPIO_TRIG_SEL;             /* 0x03B4 */
    __IO uint32_t FA_AIO_GPIO_TRIG_SEL1;            /* 0x03B8 */
    __IO uint32_t FA_AIO_GPIO_TRIG_CLR;             /* 0x03BC */
    __I  uint32_t FA_AIO_PAUSED;                   /* 0x03C0 */
    __I  uint32_t FA_AIO_STOPPED;                  /* 0x03C4 */
    __IO uint32_t FA_AIO_INT_SCNT_CLR;              /* 0x03C8 */
    __IO uint32_t FA_AIO_FORCEMUTE;                 /* 0x03CC */

    /* ===================== RESERVED ===================== */
    __I uint32_t RESERVED[12];   /* 0x03D0 – 0x03FC */

} AIO_REG_Type;

typedef struct {
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_CLK1_CTRL;  /* 0x0000 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_CTRL0;           /* 0x0004 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlA;      /* 0x0008 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlB;      /* 0x000C */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlC;      /* 0x0010 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlD;      /* 0x0014 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlE;      /* 0x0018 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlF;      /* 0x001C */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_ctrlG;      /* 0x0020 */
    __IO uint32_t FA_aioGbl_APLL0_WRAP_APLL_status;     /* 0x0024 */

    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_CLK1_CTRL;  /* 0x0028 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_CTRL0;           /* 0x002C */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlA;      /* 0x0030 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlB;      /* 0x0034 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlC;      /* 0x0038 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlD;      /* 0x003C */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlE;      /* 0x0040 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlF;      /* 0x0044 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_ctrlG;      /* 0x0048 */
    __IO uint32_t FA_aioGbl_APLL1_WRAP_APLL_status;     /* 0x004C */

    __IO uint32_t FA_aioGbl_AVIO_debug_ctrl_Ctrl0;      /* 0x0050 */
    __IO uint32_t FA_aioGbl_AVPLLA_CLK_EN;              /* 0x0054 */
    __IO uint32_t FA_aioGbl_SWPDWN_CTRL;                /* 0x0058 */
    __IO uint32_t FA_aioGbl_CTRL;                       /* 0x005C */
    __IO uint32_t FA_aioGbl_CTRL0;                      /* 0x0060 */
    __IO uint32_t FA_aioGbl_AIO64bDHUB_SRAMPWR_ctrl;    /* 0x0064 */

    __IO uint32_t FA_aioGbl_SRAMRWTC_ctrl0;             /* 0x0068 */
    __IO uint32_t FA_aioGbl_SRAMRWTC_ctrl1;             /* 0x006C */
    __IO uint32_t FA_aioGbl_SRAMRWTC_ctrl2;             /* 0x0070 */

    __IO uint32_t FA_aioGbl_GIC_INT0_EN;               /* 0x0074 */
    __IO uint32_t FA_aioGbl_GIC_INT0_STS;              /* 0x0078 */
    __IO uint32_t FA_aioGbl_GIC_INT1_EN;               /* 0x007C */
    __IO uint32_t FA_aioGbl_GIC_INT1_STS;              /* 0x0080 */
    __IO uint32_t FA_aioGbl_GIC_INT2_EN;               /* 0x0084 */
    __IO uint32_t FA_aioGbl_GIC_INT2_STS;              /* 0x0088 */
    __IO uint32_t FA_aioGbl_GIC_INT3_EN;               /* 0x008C */
    __IO uint32_t FA_aioGbl_GIC_INT3_STS;              /* 0x0090 */
    __IO uint32_t FA_aioGbl_GIC_INT4_EN;               /* 0x0094 */
    __IO uint32_t FA_aioGbl_GIC_INT4_STS;              /* 0x0098 */
    __IO uint32_t FA_aioGbl_GIC_INT5_EN;               /* 0x009C */
    __IO uint32_t FA_aioGbl_GIC_INT5_STS;              /* 0x00A0 */
    __IO uint32_t FA_aioGbl_GIC_INT6_EN;               /* 0x00A4 */
    __IO uint32_t FA_aioGbl_GIC_INT6_STS;              /* 0x00A8 */
    __IO uint32_t FA_aioGbl_GIC_INT7_EN;               /* 0x00AC */
    __IO uint32_t FA_aioGbl_GIC_INT7_STS;              /* 0x00B0 */
    __IO uint32_t FA_aioGbl_GIC_INT8_EN;               /* 0x00B4 */
    __IO uint32_t FA_aioGbl_GIC_INT8_STS;              /* 0x00B8 */
    __IO uint32_t FA_aioGbl_GIC_INT9_EN;               /* 0x00BC */
    __IO uint32_t FA_aioGbl_GIC_INT9_STS;              /* 0x00C0 */
    __IO uint32_t FA_aioGbl_GIC_INT10_EN;              /* 0x00C4 */
    __IO uint32_t FA_aioGbl_GIC_INT10_STS;             /* 0x00C8 */
    __IO uint32_t FA_aioGbl_GIC_INT11_EN;              /* 0x00CC */
    __IO uint32_t FA_aioGbl_GIC_INT11_STS;             /* 0x00D0 */
    __IO uint32_t FA_aioGbl_GIC_INT12_EN;              /* 0x00D4 */
    __IO uint32_t FA_aioGbl_GIC_INT12_STS;             /* 0x00D8 */
    __IO uint32_t FA_aioGbl_GIC_INT13_EN;              /* 0x00DC */
    __IO uint32_t FA_aioGbl_GIC_INT13_STS;             /* 0x00E0 */

    __IO uint32_t FA_aioGbl_GIC_INT;                   /* 0x00E4 */
    __IO uint32_t FA_aioGbl_INTR_CTRL;                 /* 0x00E8 */
    __IO uint32_t FA_aioGbl_SWRST_CTRL;                /* 0x00EC */
    __IO uint32_t FA_aioGbl_PTRACK_CTRL;               /* 0x00F0 */
    __IO uint32_t FA_aioGbl_CG_CTRL;                   /* 0x00F4 */
    __IO uint32_t RESERVED_ARRAY[4034];                /* Remaining bytes as array */

} AVIO_GBL_REG_Type;

/* -------------------- AIO/AVIO Register Offsets and Field Definitions -------------------- */
/* AIO SEC register offsets (per SEC block) */
#define I2S_AIO_SEC_SECAUD_CLKDIV_OFFSET                                          0x0000
#define I2S_AIO_SEC_SECAUD_CTRL_OFFSET                                            0x0004
#define I2S_AIO_SEC_SECAUD_CTRL1_OFFSET                                           0x0008
#define I2S_AIO_SEC_TSD0_SEC_CTRL_OFFSET                                          0x000C
#define I2S_AIO_SEC_SECPORT_OFFSET                                                0x0018
#define I2S_AIO_SEC_APRKT_OFFSET                                                  0x001C
#define I2S_AIO_SEC_UFCNT_OFFSET                                                  0x002C

/* AIO MIC register offsets (per MIC block) */
#define I2S_AIO_MIC_MICCTRL_CLKDIV_OFFSET                                         0x0000
#define I2S_AIO_MIC_MICCTRL_CTRL_OFFSET                                           0x0004
#define I2S_AIO_MIC_MICCTRL_CTRL1_OFFSET                                          0x0008
#define I2S_AIO_MIC_RSD0_CTRL_OFFSET                                              0x000C
#define I2S_AIO_MIC_RXPORT_OFFSET                                                 0x0020
#define I2S_AIO_MIC_APRKT_OFFSET                                                  0x0028

/* AIO SEC: SECAUD_CLKDIV */
#define I2S_AIO_SECAUD_CLKDIV__SETTING_POS                                        0
#define I2S_AIO_SECAUD_CLKDIV__SETTING_WIDTH                                      4
#define I2S_AIO_SECAUD_CLKDIV__SETTING_MASK                                       (0xF << I2S_AIO_SECAUD_CLKDIV__SETTING_POS)
#define I2S_AIO_SECAUD_CLKDIV__SETTING_SET(x)                                     (((x) & 0xF) << I2S_AIO_SECAUD_CLKDIV__SETTING_POS)
#define I2S_AIO_SECAUD_CLKDIV__SETTING_CLEAR                                      (~I2S_AIO_SECAUD_CLKDIV__SETTING_MASK)
#define I2S_AIO_SECAUD_CLKDIV__SETTING_RESET                                      0x0

/* AIO MIC: MICCTRL_CLKDIV */
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_POS                                       0
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_WIDTH                                     4
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_MASK                                      (0xF << I2S_AIO_MICCTRL_CLKDIV__SETTING_POS)
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_SET(x)                                    (((x) & 0xF) << I2S_AIO_MICCTRL_CLKDIV__SETTING_POS)
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_CLEAR                                     (~I2S_AIO_MICCTRL_CLKDIV__SETTING_MASK)
#define I2S_AIO_MICCTRL_CLKDIV__SETTING_RESET                                     0x0

/* AIO SEC: SECAUD_CTRL */
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_POS                                          0
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_WIDTH                                        1
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_MASK                                         (0x1 << I2S_AIO_SECAUD_CTRL__LEFTJFY_POS)
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_SET(x)                                       (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__LEFTJFY_POS)
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_CLEAR                                        (~I2S_AIO_SECAUD_CTRL__LEFTJFY_MASK)
#define I2S_AIO_SECAUD_CTRL__LEFTJFY_RESET                                        0x0

#define I2S_AIO_SECAUD_CTRL__INVCLK_POS                                           1
#define I2S_AIO_SECAUD_CTRL__INVCLK_WIDTH                                         1
#define I2S_AIO_SECAUD_CTRL__INVCLK_MASK                                          (0x1 << I2S_AIO_SECAUD_CTRL__INVCLK_POS)
#define I2S_AIO_SECAUD_CTRL__INVCLK_SET(x)                                        (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__INVCLK_POS)
#define I2S_AIO_SECAUD_CTRL__INVCLK_CLEAR                                         (~I2S_AIO_SECAUD_CTRL__INVCLK_MASK)
#define I2S_AIO_SECAUD_CTRL__INVCLK_RESET                                         0x0

#define I2S_AIO_SECAUD_CTRL__INVFS_POS                                            2
#define I2S_AIO_SECAUD_CTRL__INVFS_WIDTH                                          1
#define I2S_AIO_SECAUD_CTRL__INVFS_MASK                                           (0x1 << I2S_AIO_SECAUD_CTRL__INVFS_POS)
#define I2S_AIO_SECAUD_CTRL__INVFS_SET(x)                                         (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__INVFS_POS)
#define I2S_AIO_SECAUD_CTRL__INVFS_CLEAR                                          (~I2S_AIO_SECAUD_CTRL__INVFS_MASK)
#define I2S_AIO_SECAUD_CTRL__INVFS_RESET                                          0x0

#define I2S_AIO_SECAUD_CTRL__INVCLKMS_POS                                         3
#define I2S_AIO_SECAUD_CTRL__INVCLKMS_WIDTH                                       1
#define I2S_AIO_SECAUD_CTRL__INVCLKMS_MASK                                        (0x1 << I2S_AIO_SECAUD_CTRL__INVCLKMS_POS)
#define I2S_AIO_SECAUD_CTRL__INVCLKMS_SET(x)                                      (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__INVCLKMS_POS)
#define I2S_AIO_SECAUD_CTRL__INVCLKMS_CLEAR                                       (~I2S_AIO_SECAUD_CTRL__INVCLKMS_MASK)
#define I2S_AIO_SECAUD_CTRL__INVCLKMS_RESET                                       0x0

#define I2S_AIO_SECAUD_CTRL__INVFSMS_POS                                          4
#define I2S_AIO_SECAUD_CTRL__INVFSMS_WIDTH                                        1
#define I2S_AIO_SECAUD_CTRL__INVFSMS_MASK                                         (0x1 << I2S_AIO_SECAUD_CTRL__INVFSMS_POS)
#define I2S_AIO_SECAUD_CTRL__INVFSMS_SET(x)                                       (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__INVFSMS_POS)
#define I2S_AIO_SECAUD_CTRL__INVFSMS_CLEAR                                        (~I2S_AIO_SECAUD_CTRL__INVFSMS_MASK)
#define I2S_AIO_SECAUD_CTRL__INVFSMS_RESET                                        0x0

#define I2S_AIO_SECAUD_CTRL__TLSB_POS                                             5
#define I2S_AIO_SECAUD_CTRL__TLSB_WIDTH                                           1
#define I2S_AIO_SECAUD_CTRL__TLSB_MASK                                            (0x1 << I2S_AIO_SECAUD_CTRL__TLSB_POS)
#define I2S_AIO_SECAUD_CTRL__TLSB_SET(x)                                          (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__TLSB_POS)
#define I2S_AIO_SECAUD_CTRL__TLSB_CLEAR                                           (~I2S_AIO_SECAUD_CTRL__TLSB_MASK)
#define I2S_AIO_SECAUD_CTRL__TLSB_RESET                                           0x0

#define I2S_AIO_SECAUD_CTRL__TDM_POS                                              6
#define I2S_AIO_SECAUD_CTRL__TDM_WIDTH                                            3
#define I2S_AIO_SECAUD_CTRL__TDM_MASK                                             (0x7 << I2S_AIO_SECAUD_CTRL__TDM_POS)
#define I2S_AIO_SECAUD_CTRL__TDM_SET(x)                                           (((x) & 0x7) << I2S_AIO_SECAUD_CTRL__TDM_POS)
#define I2S_AIO_SECAUD_CTRL__TDM_CLEAR                                            (~I2S_AIO_SECAUD_CTRL__TDM_MASK)
#define I2S_AIO_SECAUD_CTRL__TDM_RESET                                            0x0

#define I2S_AIO_SECAUD_CTRL__TCF_POS                                              9
#define I2S_AIO_SECAUD_CTRL__TCF_WIDTH                                            3
#define I2S_AIO_SECAUD_CTRL__TCF_MASK                                             (0x7 << I2S_AIO_SECAUD_CTRL__TCF_POS)
#define I2S_AIO_SECAUD_CTRL__TCF_SET(x)                                           (((x) & 0x7) << I2S_AIO_SECAUD_CTRL__TCF_POS)
#define I2S_AIO_SECAUD_CTRL__TCF_CLEAR                                            (~I2S_AIO_SECAUD_CTRL__TCF_MASK)
#define I2S_AIO_SECAUD_CTRL__TCF_RESET                                            0x0

#define I2S_AIO_SECAUD_CTRL__TFM_POS                                              12
#define I2S_AIO_SECAUD_CTRL__TFM_WIDTH                                            2
#define I2S_AIO_SECAUD_CTRL__TFM_MASK                                             (0x3 << I2S_AIO_SECAUD_CTRL__TFM_POS)
#define I2S_AIO_SECAUD_CTRL__TFM_SET(x)                                           (((x) & 0x3) << I2S_AIO_SECAUD_CTRL__TFM_POS)
#define I2S_AIO_SECAUD_CTRL__TFM_CLEAR                                            (~I2S_AIO_SECAUD_CTRL__TFM_MASK)
#define I2S_AIO_SECAUD_CTRL__TFM_RESET                                            0x0

#define I2S_AIO_SECAUD_CTRL__TDMMODE_POS                                          14
#define I2S_AIO_SECAUD_CTRL__TDMMODE_WIDTH                                        1
#define I2S_AIO_SECAUD_CTRL__TDMMODE_MASK                                         (0x1 << I2S_AIO_SECAUD_CTRL__TDMMODE_POS)
#define I2S_AIO_SECAUD_CTRL__TDMMODE_SET(x)                                       (((x) & 0x1) << I2S_AIO_SECAUD_CTRL__TDMMODE_POS)
#define I2S_AIO_SECAUD_CTRL__TDMMODE_CLEAR                                        (~I2S_AIO_SECAUD_CTRL__TDMMODE_MASK)
#define I2S_AIO_SECAUD_CTRL__TDMMODE_RESET                                        0x0

#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_POS                                         15
#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_WIDTH                                       3
#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_MASK                                        (0x7 << I2S_AIO_SECAUD_CTRL__TDMCHCNT_POS)
#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_SET(x)                                      (((x) & 0x7) << I2S_AIO_SECAUD_CTRL__TDMCHCNT_POS)
#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_CLEAR                                       (~I2S_AIO_SECAUD_CTRL__TDMCHCNT_MASK)
#define I2S_AIO_SECAUD_CTRL__TDMCHCNT_RESET                                       0x0

#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_POS                                        18
#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_WIDTH                                      9
#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_MASK                                       (0x1FF << I2S_AIO_SECAUD_CTRL__TDMWSHIGH_POS)
#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_SET(x)                                     (((x) & 0x1FF) << I2S_AIO_SECAUD_CTRL__TDMWSHIGH_POS)
#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_CLEAR                                      (~I2S_AIO_SECAUD_CTRL__TDMWSHIGH_MASK)
#define I2S_AIO_SECAUD_CTRL__TDMWSHIGH_RESET                                      0x0

/* AIO MIC: MICCTRL_CTRL (same field layout as SECAUD_CTRL) */
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_POS                                         0
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_WIDTH                                       1
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_MASK                                        (0x1 << I2S_AIO_MICCTRL_CTRL__LEFTJFY_POS)
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_SET(x)                                      (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__LEFTJFY_POS)
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_CLEAR                                       (~I2S_AIO_MICCTRL_CTRL__LEFTJFY_MASK)
#define I2S_AIO_MICCTRL_CTRL__LEFTJFY_RESET                                       0x0

#define I2S_AIO_MICCTRL_CTRL__INVCLK_POS                                          1
#define I2S_AIO_MICCTRL_CTRL__INVCLK_WIDTH                                        1
#define I2S_AIO_MICCTRL_CTRL__INVCLK_MASK                                         (0x1 << I2S_AIO_MICCTRL_CTRL__INVCLK_POS)
#define I2S_AIO_MICCTRL_CTRL__INVCLK_SET(x)                                       (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__INVCLK_POS)
#define I2S_AIO_MICCTRL_CTRL__INVCLK_CLEAR                                        (~I2S_AIO_MICCTRL_CTRL__INVCLK_MASK)
#define I2S_AIO_MICCTRL_CTRL__INVCLK_RESET                                        0x0

#define I2S_AIO_MICCTRL_CTRL__INVFS_POS                                           2
#define I2S_AIO_MICCTRL_CTRL__INVFS_WIDTH                                         1
#define I2S_AIO_MICCTRL_CTRL__INVFS_MASK                                          (0x1 << I2S_AIO_MICCTRL_CTRL__INVFS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVFS_SET(x)                                        (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__INVFS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVFS_CLEAR                                         (~I2S_AIO_MICCTRL_CTRL__INVFS_MASK)
#define I2S_AIO_MICCTRL_CTRL__INVFS_RESET                                         0x0

#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_POS                                        3
#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_WIDTH                                      1
#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_MASK                                       (0x1 << I2S_AIO_MICCTRL_CTRL__INVCLKMS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_SET(x)                                     (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__INVCLKMS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_CLEAR                                      (~I2S_AIO_MICCTRL_CTRL__INVCLKMS_MASK)
#define I2S_AIO_MICCTRL_CTRL__INVCLKMS_RESET                                      0x0

#define I2S_AIO_MICCTRL_CTRL__INVFSMS_POS                                         4
#define I2S_AIO_MICCTRL_CTRL__INVFSMS_WIDTH                                       1
#define I2S_AIO_MICCTRL_CTRL__INVFSMS_MASK                                        (0x1 << I2S_AIO_MICCTRL_CTRL__INVFSMS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVFSMS_SET(x)                                      (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__INVFSMS_POS)
#define I2S_AIO_MICCTRL_CTRL__INVFSMS_CLEAR                                       (~I2S_AIO_MICCTRL_CTRL__INVFSMS_MASK)
#define I2S_AIO_MICCTRL_CTRL__INVFSMS_RESET                                       0x0

#define I2S_AIO_MICCTRL_CTRL__TLSB_POS                                            5
#define I2S_AIO_MICCTRL_CTRL__TLSB_WIDTH                                          1
#define I2S_AIO_MICCTRL_CTRL__TLSB_MASK                                           (0x1 << I2S_AIO_MICCTRL_CTRL__TLSB_POS)
#define I2S_AIO_MICCTRL_CTRL__TLSB_SET(x)                                         (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__TLSB_POS)
#define I2S_AIO_MICCTRL_CTRL__TLSB_CLEAR                                          (~I2S_AIO_MICCTRL_CTRL__TLSB_MASK)
#define I2S_AIO_MICCTRL_CTRL__TLSB_RESET                                          0x0

#define I2S_AIO_MICCTRL_CTRL__TDM_POS                                             6
#define I2S_AIO_MICCTRL_CTRL__TDM_WIDTH                                           3
#define I2S_AIO_MICCTRL_CTRL__TDM_MASK                                            (0x7 << I2S_AIO_MICCTRL_CTRL__TDM_POS)
#define I2S_AIO_MICCTRL_CTRL__TDM_SET(x)                                          (((x) & 0x7) << I2S_AIO_MICCTRL_CTRL__TDM_POS)
#define I2S_AIO_MICCTRL_CTRL__TDM_CLEAR                                           (~I2S_AIO_MICCTRL_CTRL__TDM_MASK)
#define I2S_AIO_MICCTRL_CTRL__TDM_RESET                                           0x0

#define I2S_AIO_MICCTRL_CTRL__TCF_POS                                             9
#define I2S_AIO_MICCTRL_CTRL__TCF_WIDTH                                           3
#define I2S_AIO_MICCTRL_CTRL__TCF_MASK                                            (0x7 << I2S_AIO_MICCTRL_CTRL__TCF_POS)
#define I2S_AIO_MICCTRL_CTRL__TCF_SET(x)                                          (((x) & 0x7) << I2S_AIO_MICCTRL_CTRL__TCF_POS)
#define I2S_AIO_MICCTRL_CTRL__TCF_CLEAR                                           (~I2S_AIO_MICCTRL_CTRL__TCF_MASK)
#define I2S_AIO_MICCTRL_CTRL__TCF_RESET                                           0x0

#define I2S_AIO_MICCTRL_CTRL__TFM_POS                                             12
#define I2S_AIO_MICCTRL_CTRL__TFM_WIDTH                                           2
#define I2S_AIO_MICCTRL_CTRL__TFM_MASK                                            (0x3 << I2S_AIO_MICCTRL_CTRL__TFM_POS)
#define I2S_AIO_MICCTRL_CTRL__TFM_SET(x)                                          (((x) & 0x3) << I2S_AIO_MICCTRL_CTRL__TFM_POS)
#define I2S_AIO_MICCTRL_CTRL__TFM_CLEAR                                           (~I2S_AIO_MICCTRL_CTRL__TFM_MASK)
#define I2S_AIO_MICCTRL_CTRL__TFM_RESET                                           0x0

#define I2S_AIO_MICCTRL_CTRL__TDMMODE_POS                                         14
#define I2S_AIO_MICCTRL_CTRL__TDMMODE_WIDTH                                       1
#define I2S_AIO_MICCTRL_CTRL__TDMMODE_MASK                                        (0x1 << I2S_AIO_MICCTRL_CTRL__TDMMODE_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMMODE_SET(x)                                      (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL__TDMMODE_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMMODE_CLEAR                                       (~I2S_AIO_MICCTRL_CTRL__TDMMODE_MASK)
#define I2S_AIO_MICCTRL_CTRL__TDMMODE_RESET                                       0x0

#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_POS                                        15
#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_WIDTH                                      3
#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_MASK                                       (0x7 << I2S_AIO_MICCTRL_CTRL__TDMCHCNT_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_SET(x)                                     (((x) & 0x7) << I2S_AIO_MICCTRL_CTRL__TDMCHCNT_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_CLEAR                                      (~I2S_AIO_MICCTRL_CTRL__TDMCHCNT_MASK)
#define I2S_AIO_MICCTRL_CTRL__TDMCHCNT_RESET                                      0x0

#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_POS                                       18
#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_WIDTH                                     9
#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_MASK                                      (0x1FF << I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_SET(x)                                    (((x) & 0x1FF) << I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_POS)
#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_CLEAR                                     (~I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_MASK)
#define I2S_AIO_MICCTRL_CTRL__TDMWSHIGH_RESET                                     0x0

/* AIO SEC: SECAUD_CTRL1 */
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_POS                                     19
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_WIDTH                                   1
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_MASK                                    (0x1 << I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_POS)
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_SET(x)                                  (((x) & 0x1) << I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_POS)
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_CLEAR                                   (~I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_MASK)
#define I2S_AIO_SECAUD_CTRL1__PCM_MONO_CH_RESET                                   0x0

#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_POS                                     20
#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_WIDTH                                   2
#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_MASK                                    (0x3 << I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_POS)
#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_SET(x)                                  (((x) & 0x3) << I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_POS)
#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_CLEAR                                   (~I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_MASK)
#define I2S_AIO_SECAUD_CTRL1__TEST_PCMONO_RESET                                   0x0

/* AIO MIC: MICCTRL_CTRL1 (same field layout as SECAUD_CTRL1) */
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_POS                                    19
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_WIDTH                                  1
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_MASK                                   (0x1 << I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_POS)
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_SET(x)                                 (((x) & 0x1) << I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_POS)
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_CLEAR                                  (~I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_MASK)
#define I2S_AIO_MICCTRL_CTRL1__PCM_MONO_CH_RESET                                  0x0

#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_POS                                    20
#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_WIDTH                                  2
#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_MASK                                   (0x3 << I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_POS)
#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_SET(x)                                 (((x) & 0x3) << I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_POS)
#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_CLEAR                                  (~I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_MASK)
#define I2S_AIO_MICCTRL_CTRL1__TEST_PCMONO_RESET                                  0x0

/* AIO SEC: TSD0_SEC_CTRL (AUDCH_CTRL) */
#define I2S_AIO_AUDCH_CTRL__ENABLE_POS                                            0
#define I2S_AIO_AUDCH_CTRL__ENABLE_WIDTH                                          1
#define I2S_AIO_AUDCH_CTRL__ENABLE_MASK                                           (0x1 << I2S_AIO_AUDCH_CTRL__ENABLE_POS)
#define I2S_AIO_AUDCH_CTRL__ENABLE_SET(x)                                         (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__ENABLE_POS)
#define I2S_AIO_AUDCH_CTRL__ENABLE_CLEAR                                          (~I2S_AIO_AUDCH_CTRL__ENABLE_MASK)
#define I2S_AIO_AUDCH_CTRL__ENABLE_RESET                                          0x0

#define I2S_AIO_AUDCH_CTRL__MUTE_POS                                              1
#define I2S_AIO_AUDCH_CTRL__MUTE_WIDTH                                            1
#define I2S_AIO_AUDCH_CTRL__MUTE_MASK                                             (0x1 << I2S_AIO_AUDCH_CTRL__MUTE_POS)
#define I2S_AIO_AUDCH_CTRL__MUTE_SET(x)                                           (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__MUTE_POS)
#define I2S_AIO_AUDCH_CTRL__MUTE_CLEAR                                            (~I2S_AIO_AUDCH_CTRL__MUTE_MASK)
#define I2S_AIO_AUDCH_CTRL__MUTE_RESET                                            0x0

#define I2S_AIO_AUDCH_CTRL__DEBUGEN_POS                                           3
#define I2S_AIO_AUDCH_CTRL__DEBUGEN_WIDTH                                         1
#define I2S_AIO_AUDCH_CTRL__DEBUGEN_MASK                                          (0x1 << I2S_AIO_AUDCH_CTRL__DEBUGEN_POS)
#define I2S_AIO_AUDCH_CTRL__DEBUGEN_SET(x)                                        (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__DEBUGEN_POS)
#define I2S_AIO_AUDCH_CTRL__DEBUGEN_CLEAR                                         (~I2S_AIO_AUDCH_CTRL__DEBUGEN_MASK)
#define I2S_AIO_AUDCH_CTRL__DEBUGEN_RESET                                         0x0

#define I2S_AIO_AUDCH_CTRL__FLUSH_POS                                             4
#define I2S_AIO_AUDCH_CTRL__FLUSH_WIDTH                                           1
#define I2S_AIO_AUDCH_CTRL__FLUSH_MASK                                            (0x1 << I2S_AIO_AUDCH_CTRL__FLUSH_POS)
#define I2S_AIO_AUDCH_CTRL__FLUSH_SET(x)                                          (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__FLUSH_POS)
#define I2S_AIO_AUDCH_CTRL__FLUSH_CLEAR                                           (~I2S_AIO_AUDCH_CTRL__FLUSH_MASK)
#define I2S_AIO_AUDCH_CTRL__FLUSH_RESET                                           0x0

#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_POS                                         7
#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_WIDTH                                       1
#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_MASK                                        (0x1 << I2S_AIO_AUDCH_CTRL__FIFO_TXEN_POS)
#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_SET(x)                                      (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__FIFO_TXEN_POS)
#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_CLEAR                                       (~I2S_AIO_AUDCH_CTRL__FIFO_TXEN_MASK)
#define I2S_AIO_AUDCH_CTRL__FIFO_TXEN_RESET                                       0x0

#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_POS                                        8
#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_WIDTH                                      1
#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_MASK                                       (0x1 << I2S_AIO_AUDCH_CTRL__FIFO_CHRST_POS)
#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_SET(x)                                     (((x) & 0x1) << I2S_AIO_AUDCH_CTRL__FIFO_CHRST_POS)
#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_CLEAR                                      (~I2S_AIO_AUDCH_CTRL__FIFO_CHRST_MASK)
#define I2S_AIO_AUDCH_CTRL__FIFO_CHRST_RESET                                      0x0

/* AIO SEC: SECPORT */
#define I2S_AIO_SEC_SECPORT__ENABLE_POS                                           0
#define I2S_AIO_SEC_SECPORT__ENABLE_WIDTH                                         1
#define I2S_AIO_SEC_SECPORT__ENABLE_MASK                                          (0x1 << I2S_AIO_SEC_SECPORT__ENABLE_POS)
#define I2S_AIO_SEC_SECPORT__ENABLE_SET(x)                                        (((x) & 0x1) << I2S_AIO_SEC_SECPORT__ENABLE_POS)
#define I2S_AIO_SEC_SECPORT__ENABLE_CLEAR                                         (~I2S_AIO_SEC_SECPORT__ENABLE_MASK)
#define I2S_AIO_SEC_SECPORT__ENABLE_RESET                                         0x0

#define I2S_AIO_SEC_SECPORT__APRKT_ON_POS                                         2
#define I2S_AIO_SEC_SECPORT__APRKT_ON_WIDTH                                       1
#define I2S_AIO_SEC_SECPORT__APRKT_ON_MASK                                        (0x1 << I2S_AIO_SEC_SECPORT__APRKT_ON_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ON_SET(x)                                      (((x) & 0x1) << I2S_AIO_SEC_SECPORT__APRKT_ON_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ON_CLEAR                                       (~I2S_AIO_SEC_SECPORT__APRKT_ON_MASK)
#define I2S_AIO_SEC_SECPORT__APRKT_ON_RESET                                       0x0

#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_POS                                       3
#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_WIDTH                                     1
#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_MASK                                      (0x1 << I2S_AIO_SEC_SECPORT__APRKT_ABSO_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_SET(x)                                    (((x) & 0x1) << I2S_AIO_SEC_SECPORT__APRKT_ABSO_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_CLEAR                                     (~I2S_AIO_SEC_SECPORT__APRKT_ABSO_MASK)
#define I2S_AIO_SEC_SECPORT__APRKT_ABSO_RESET                                     0x0

#define I2S_AIO_SEC_SECPORT__APRKT_RELA_POS                                       4
#define I2S_AIO_SEC_SECPORT__APRKT_RELA_WIDTH                                     1
#define I2S_AIO_SEC_SECPORT__APRKT_RELA_MASK                                      (0x1 << I2S_AIO_SEC_SECPORT__APRKT_RELA_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_RELA_SET(x)                                    (((x) & 0x1) << I2S_AIO_SEC_SECPORT__APRKT_RELA_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_RELA_CLEAR                                     (~I2S_AIO_SEC_SECPORT__APRKT_RELA_MASK)
#define I2S_AIO_SEC_SECPORT__APRKT_RELA_RESET                                     0x0

#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_POS                                       5
#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_WIDTH                                     1
#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_MASK                                      (0x1 << I2S_AIO_SEC_SECPORT__APRKT_ASAP_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_SET(x)                                    (((x) & 0x1) << I2S_AIO_SEC_SECPORT__APRKT_ASAP_POS)
#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_CLEAR                                     (~I2S_AIO_SEC_SECPORT__APRKT_ASAP_MASK)
#define I2S_AIO_SEC_SECPORT__APRKT_ASAP_RESET                                     0x0

#define I2S_AIO_SEC_SECPORT__MODE_POS                                             6
#define I2S_AIO_SEC_SECPORT__MODE_WIDTH                                           2
#define I2S_AIO_SEC_SECPORT__MODE_MASK                                            (0x3 << I2S_AIO_SEC_SECPORT__MODE_POS)
#define I2S_AIO_SEC_SECPORT__MODE_SET(x)                                          (((x) & 0x3) << I2S_AIO_SEC_SECPORT__MODE_POS)
#define I2S_AIO_SEC_SECPORT__MODE_CLEAR                                           (~I2S_AIO_SEC_SECPORT__MODE_MASK)
#define I2S_AIO_SEC_SECPORT__MODE_RESET                                           0x0

#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_POS                                       16
#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_WIDTH                                     1
#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_MASK                                      (0x1 << I2S_AIO_SEC_SECPORT__FIFO_CG_ON_POS)
#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_SET(x)                                    (((x) & 0x1) << I2S_AIO_SEC_SECPORT__FIFO_CG_ON_POS)
#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_CLEAR                                     (~I2S_AIO_SEC_SECPORT__FIFO_CG_ON_MASK)
#define I2S_AIO_SEC_SECPORT__FIFO_CG_ON_RESET                                     0x0

/* AIO SEC: APRKT */
#define I2S_AIO_SEC_APRKT__VAL_POS                                                0
#define I2S_AIO_SEC_APRKT__VAL_WIDTH                                              32
#define I2S_AIO_SEC_APRKT__VAL_MASK                                               (0xFFFFFFFFu)
#define I2S_AIO_SEC_APRKT__VAL_SET(x)                                             ((uint32_t)(x))
#define I2S_AIO_SEC_APRKT__VAL_CLEAR                                              (0u)
#define I2S_AIO_SEC_APRKT__VAL_RESET                                              0x0

/* AIO MIC: APRKT */
#define I2S_AIO_MIC_APRKT__VAL_POS                                                0
#define I2S_AIO_MIC_APRKT__VAL_WIDTH                                              32
#define I2S_AIO_MIC_APRKT__VAL_MASK                                               (0xFFFFFFFFu)
#define I2S_AIO_MIC_APRKT__VAL_SET(x)                                             ((uint32_t)(x))
#define I2S_AIO_MIC_APRKT__VAL_CLEAR                                              (0u)
#define I2S_AIO_MIC_APRKT__VAL_RESET                                              0x0

/* AIO SEC: UFCNT */
#define I2S_AIO_SEC_UFCNT__VAL_POS                                                0
#define I2S_AIO_SEC_UFCNT__VAL_WIDTH                                              16
#define I2S_AIO_SEC_UFCNT__VAL_MASK                                               (0xFFFFu << I2S_AIO_SEC_UFCNT__VAL_POS)
#define I2S_AIO_SEC_UFCNT__VAL_SET(x)                                             (((x) & 0xFFFFu) << I2S_AIO_SEC_UFCNT__VAL_POS)
#define I2S_AIO_SEC_UFCNT__VAL_CLEAR                                              (~I2S_AIO_SEC_UFCNT__VAL_MASK)
#define I2S_AIO_SEC_UFCNT__VAL_RESET                                              0x0

/* AIO MIC: RXPORT */
#define I2S_AIO_MIC_RXPORT__ENABLE_POS                                            0
#define I2S_AIO_MIC_RXPORT__ENABLE_WIDTH                                          1
#define I2S_AIO_MIC_RXPORT__ENABLE_MASK                                           (0x1 << I2S_AIO_MIC_RXPORT__ENABLE_POS)
#define I2S_AIO_MIC_RXPORT__ENABLE_SET(x)                                         (((x) & 0x1) << I2S_AIO_MIC_RXPORT__ENABLE_POS)
#define I2S_AIO_MIC_RXPORT__ENABLE_CLEAR                                          (~I2S_AIO_MIC_RXPORT__ENABLE_MASK)
#define I2S_AIO_MIC_RXPORT__ENABLE_RESET                                          0x0

#define I2S_AIO_MIC_RXPORT__APRKT_ON_POS                                          1
#define I2S_AIO_MIC_RXPORT__APRKT_ON_WIDTH                                        1
#define I2S_AIO_MIC_RXPORT__APRKT_ON_MASK                                         (0x1 << I2S_AIO_MIC_RXPORT__APRKT_ON_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ON_SET(x)                                       (((x) & 0x1) << I2S_AIO_MIC_RXPORT__APRKT_ON_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ON_CLEAR                                        (~I2S_AIO_MIC_RXPORT__APRKT_ON_MASK)
#define I2S_AIO_MIC_RXPORT__APRKT_ON_RESET                                        0x0

#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_POS                                        2
#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__APRKT_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__APRKT_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_CLEAR                                      (~I2S_AIO_MIC_RXPORT__APRKT_ABSO_MASK)
#define I2S_AIO_MIC_RXPORT__APRKT_ABSO_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__APRKT_RELA_POS                                        3
#define I2S_AIO_MIC_RXPORT__APRKT_RELA_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__APRKT_RELA_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__APRKT_RELA_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_RELA_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__APRKT_RELA_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_RELA_CLEAR                                      (~I2S_AIO_MIC_RXPORT__APRKT_RELA_MASK)
#define I2S_AIO_MIC_RXPORT__APRKT_RELA_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_POS                                        4
#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__APRKT_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__APRKT_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_CLEAR                                      (~I2S_AIO_MIC_RXPORT__APRKT_ASAP_MASK)
#define I2S_AIO_MIC_RXPORT__APRKT_ASAP_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__MODE_POS                                              5
#define I2S_AIO_MIC_RXPORT__MODE_WIDTH                                            2
#define I2S_AIO_MIC_RXPORT__MODE_MASK                                             (0x3 << I2S_AIO_MIC_RXPORT__MODE_POS)
#define I2S_AIO_MIC_RXPORT__MODE_SET(x)                                           (((x) & 0x3) << I2S_AIO_MIC_RXPORT__MODE_POS)
#define I2S_AIO_MIC_RXPORT__MODE_CLEAR                                            (~I2S_AIO_MIC_RXPORT__MODE_MASK)
#define I2S_AIO_MIC_RXPORT__MODE_RESET                                            0x0

#define I2S_AIO_MIC_RXPORT__ILB_POS                                               7
#define I2S_AIO_MIC_RXPORT__ILB_WIDTH                                             1
#define I2S_AIO_MIC_RXPORT__ILB_MASK                                              (0x1 << I2S_AIO_MIC_RXPORT__ILB_POS)
#define I2S_AIO_MIC_RXPORT__ILB_SET(x)                                            (((x) & 0x1) << I2S_AIO_MIC_RXPORT__ILB_POS)
#define I2S_AIO_MIC_RXPORT__ILB_CLEAR                                             (~I2S_AIO_MIC_RXPORT__ILB_MASK)
#define I2S_AIO_MIC_RXPORT__ILB_RESET                                             0x0

#define I2S_AIO_MIC_RXPORT__LBD_POS                                               8
#define I2S_AIO_MIC_RXPORT__LBD_WIDTH                                             2
#define I2S_AIO_MIC_RXPORT__LBD_MASK                                              (0x3 << I2S_AIO_MIC_RXPORT__LBD_POS)
#define I2S_AIO_MIC_RXPORT__LBD_SET(x)                                            (((x) & 0x3) << I2S_AIO_MIC_RXPORT__LBD_POS)
#define I2S_AIO_MIC_RXPORT__LBD_CLEAR                                             (~I2S_AIO_MIC_RXPORT__LBD_MASK)
#define I2S_AIO_MIC_RXPORT__LBD_RESET                                             0x0

#define I2S_AIO_MIC_RXPORT__APRPR_ON_POS                                          10
#define I2S_AIO_MIC_RXPORT__APRPR_ON_WIDTH                                        1
#define I2S_AIO_MIC_RXPORT__APRPR_ON_MASK                                         (0x1 << I2S_AIO_MIC_RXPORT__APRPR_ON_POS)
#define I2S_AIO_MIC_RXPORT__APRPR_ON_SET(x)                                       (((x) & 0x1) << I2S_AIO_MIC_RXPORT__APRPR_ON_POS)
#define I2S_AIO_MIC_RXPORT__APRPR_ON_CLEAR                                        (~I2S_AIO_MIC_RXPORT__APRPR_ON_MASK)
#define I2S_AIO_MIC_RXPORT__APRPR_ON_RESET                                        0x0

#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_POS                                        11
#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__PAUSE_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__PAUSE_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_CLEAR                                      (~I2S_AIO_MIC_RXPORT__PAUSE_ABSO_MASK)
#define I2S_AIO_MIC_RXPORT__PAUSE_ABSO_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_POS                                        12
#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__PAUSE_RELA_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__PAUSE_RELA_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_CLEAR                                      (~I2S_AIO_MIC_RXPORT__PAUSE_RELA_MASK)
#define I2S_AIO_MIC_RXPORT__PAUSE_RELA_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_POS                                        13
#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_WIDTH                                      1
#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_MASK                                       (0x1 << I2S_AIO_MIC_RXPORT__PAUSE_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_SET(x)                                     (((x) & 0x1) << I2S_AIO_MIC_RXPORT__PAUSE_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_CLEAR                                      (~I2S_AIO_MIC_RXPORT__PAUSE_ASAP_MASK)
#define I2S_AIO_MIC_RXPORT__PAUSE_ASAP_RESET                                      0x0

#define I2S_AIO_MIC_RXPORT__STOP_ON_POS                                           14
#define I2S_AIO_MIC_RXPORT__STOP_ON_WIDTH                                         1
#define I2S_AIO_MIC_RXPORT__STOP_ON_MASK                                          (0x1 << I2S_AIO_MIC_RXPORT__STOP_ON_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ON_SET(x)                                        (((x) & 0x1) << I2S_AIO_MIC_RXPORT__STOP_ON_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ON_CLEAR                                         (~I2S_AIO_MIC_RXPORT__STOP_ON_MASK)
#define I2S_AIO_MIC_RXPORT__STOP_ON_RESET                                         0x0

#define I2S_AIO_MIC_RXPORT__STOP_ABSO_POS                                         15
#define I2S_AIO_MIC_RXPORT__STOP_ABSO_WIDTH                                       1
#define I2S_AIO_MIC_RXPORT__STOP_ABSO_MASK                                        (0x1 << I2S_AIO_MIC_RXPORT__STOP_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ABSO_SET(x)                                      (((x) & 0x1) << I2S_AIO_MIC_RXPORT__STOP_ABSO_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ABSO_CLEAR                                       (~I2S_AIO_MIC_RXPORT__STOP_ABSO_MASK)
#define I2S_AIO_MIC_RXPORT__STOP_ABSO_RESET                                       0x0

#define I2S_AIO_MIC_RXPORT__STOP_RELA_POS                                         16
#define I2S_AIO_MIC_RXPORT__STOP_RELA_WIDTH                                       1
#define I2S_AIO_MIC_RXPORT__STOP_RELA_MASK                                        (0x1 << I2S_AIO_MIC_RXPORT__STOP_RELA_POS)
#define I2S_AIO_MIC_RXPORT__STOP_RELA_SET(x)                                      (((x) & 0x1) << I2S_AIO_MIC_RXPORT__STOP_RELA_POS)
#define I2S_AIO_MIC_RXPORT__STOP_RELA_CLEAR                                       (~I2S_AIO_MIC_RXPORT__STOP_RELA_MASK)
#define I2S_AIO_MIC_RXPORT__STOP_RELA_RESET                                       0x0

#define I2S_AIO_MIC_RXPORT__STOP_ASAP_POS                                         17
#define I2S_AIO_MIC_RXPORT__STOP_ASAP_WIDTH                                       1
#define I2S_AIO_MIC_RXPORT__STOP_ASAP_MASK                                        (0x1 << I2S_AIO_MIC_RXPORT__STOP_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ASAP_SET(x)                                      (((x) & 0x1) << I2S_AIO_MIC_RXPORT__STOP_ASAP_POS)
#define I2S_AIO_MIC_RXPORT__STOP_ASAP_CLEAR                                       (~I2S_AIO_MIC_RXPORT__STOP_ASAP_MASK)
#define I2S_AIO_MIC_RXPORT__STOP_ASAP_RESET                                       0x0

#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_POS                                       18
#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_WIDTH                                     1
#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_MASK                                      (0x1 << I2S_AIO_MIC_RXPORT__SW_SYNC_RST_POS)
#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_SET(x)                                    (((x) & 0x1) << I2S_AIO_MIC_RXPORT__SW_SYNC_RST_POS)
#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_CLEAR                                     (~I2S_AIO_MIC_RXPORT__SW_SYNC_RST_MASK)
#define I2S_AIO_MIC_RXPORT__SW_SYNC_RST_RESET                                     0x0

/* AIO IOSELTX offsets */
#define I2S_AIO_IOSELTX_SECBCLK_OFFSET                                            0x020C
#define I2S_AIO_IOSELTX_SECBCLK_STRIDE                                            0x0004

/* AIO IOSELTX: SECBCLK */
#define I2S_AIO_IOSELTX_SECBCLK__SEL_POS                                          0
#define I2S_AIO_IOSELTX_SECBCLK__SEL_WIDTH                                        2
#define I2S_AIO_IOSELTX_SECBCLK__SEL_MASK                                         (0x3 << I2S_AIO_IOSELTX_SECBCLK__SEL_POS)
#define I2S_AIO_IOSELTX_SECBCLK__SEL_SET(x)                                       (((x) & 0x3) << I2S_AIO_IOSELTX_SECBCLK__SEL_POS)
#define I2S_AIO_IOSELTX_SECBCLK__SEL_CLEAR                                        (~I2S_AIO_IOSELTX_SECBCLK__SEL_MASK)
#define I2S_AIO_IOSELTX_SECBCLK__SEL_RESET                                        0x0

/* AIO MCLKSEC offsets */
#define I2S_AIO_MCLKSEC_OFFSET                                                    0x02B4
#define I2S_AIO_MCLKSEC_STRIDE                                                    0x0004

/* AIO MCLKSEC: ACLK_CTRL */
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_POS                                 0
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_WIDTH                               1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_MASK                                (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_SET(x)                              (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_CLEAR                               (~I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_ENABLE_RESET                               0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_POS                                  1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_WIDTH                                1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_MASK                                 (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_SET(x)                               (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_CLEAR                                (~I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL0_SEL_RESET                                0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_POS                                  2
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_WIDTH                                1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_MASK                                 (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_SET(x)                               (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_CLEAR                                (~I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__APLL1_SEL_RESET                                0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_POS                                    3
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_WIDTH                                  2
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_MASK                                   (0x3 << I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_SET(x)                                 (((x) & 0x3) << I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_CLEAR                                  (~I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SRC_SEL_RESET                                  0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_POS                                    5
#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_WIDTH                                  6
#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_MASK                                   (0x3F << I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_SET(x)                                 (((x) & 0x3F) << I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_CLEAR                                  (~I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__DIV_VAL_RESET                                  0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_POS                                 11
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_WIDTH                               1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_MASK                                (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_SET(x)                              (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_CLEAR                               (~I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SWITCH_RESET                               0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_POS                               12
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_WIDTH                             1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_MASK                              (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_SET(x)                            (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_CLEAR                             (~I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLKD3_SWITCH_RESET                             0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_POS                                    13
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_WIDTH                                  3
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_MASK                                   (0x7 << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_SET(x)                                 (((x) & 0x7) << I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_CLEAR                                  (~I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__CLK_SEL_RESET                                  0x0

#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_POS                                16
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_WIDTH                              1
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_MASK                               (0x1 << I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_SET(x)                             (((x) & 0x1) << I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_POS)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_CLEAR                              (~I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_MASK)
#define I2S_AIO_MCLKSEC_ACLK_CTRL__SW_SYNC_RST_RESET                              0x0

/* AIO global registers */
#define I2S_AIO_SW_RST_OFFSET                                                     0x02D0
#define I2S_AIO_CLK_GATE_EN_OFFSET                                                0x02D4
#define I2S_AIO_SAMP_CTRL_OFFSET                                                  0x02D8
#define I2S_AIO_SAMPINFO_REQ_OFFSET                                               0x02DC
#define I2S_AIO_APRKT_EN_OFFSET                                                   0x039C

/* AIO: SAMP_CTRL */
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_POS                                          0
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_WIDTH                                        1
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_MASK                                         (0x1 << I2S_AIO_SAMP_CTRL__EN_I2STX1_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMP_CTRL__EN_I2STX1_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_CLEAR                                        (~I2S_AIO_SAMP_CTRL__EN_I2STX1_MASK)
#define I2S_AIO_SAMP_CTRL__EN_I2STX1_RESET                                        0x0

#define I2S_AIO_SAMP_CTRL__EN_I2STX2_POS                                          1
#define I2S_AIO_SAMP_CTRL__EN_I2STX2_WIDTH                                        1
#define I2S_AIO_SAMP_CTRL__EN_I2STX2_MASK                                         (0x1 << I2S_AIO_SAMP_CTRL__EN_I2STX2_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX2_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMP_CTRL__EN_I2STX2_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX2_CLEAR                                        (~I2S_AIO_SAMP_CTRL__EN_I2STX2_MASK)
#define I2S_AIO_SAMP_CTRL__EN_I2STX2_RESET                                        0x0

#define I2S_AIO_SAMP_CTRL__EN_I2STX3_POS                                          2
#define I2S_AIO_SAMP_CTRL__EN_I2STX3_WIDTH                                        1
#define I2S_AIO_SAMP_CTRL__EN_I2STX3_MASK                                         (0x1 << I2S_AIO_SAMP_CTRL__EN_I2STX3_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX3_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMP_CTRL__EN_I2STX3_POS)
#define I2S_AIO_SAMP_CTRL__EN_I2STX3_CLEAR                                        (~I2S_AIO_SAMP_CTRL__EN_I2STX3_MASK)
#define I2S_AIO_SAMP_CTRL__EN_I2STX3_RESET                                        0x0

#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_POS                                       18
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_WIDTH                                     1
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_MASK                                      (0x1 << I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_SET(x)                                    (((x) & 0x1) << I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_CLEAR                                     (~I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_MASK)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX1_RESET                                     0x0

#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_POS                                       19
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_WIDTH                                     1
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_MASK                                      (0x1 << I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_SET(x)                                    (((x) & 0x1) << I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_CLEAR                                     (~I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_MASK)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX2_RESET                                     0x0

#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_POS                                       20
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_WIDTH                                     1
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_MASK                                      (0x1 << I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_SET(x)                                    (((x) & 0x1) << I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_POS)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_CLEAR                                     (~I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_MASK)
#define I2S_AIO_SAMP_CTRL__PAUSE_I2STX3_RESET                                     0x0

/* AIO: SAMPINFO_REQ */
#define I2S_AIO_SAMPINFO_REQ__I2STX1_POS                                          0
#define I2S_AIO_SAMPINFO_REQ__I2STX1_WIDTH                                        1
#define I2S_AIO_SAMPINFO_REQ__I2STX1_MASK                                         (0x1 << I2S_AIO_SAMPINFO_REQ__I2STX1_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX1_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMPINFO_REQ__I2STX1_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX1_CLEAR                                        (~I2S_AIO_SAMPINFO_REQ__I2STX1_MASK)
#define I2S_AIO_SAMPINFO_REQ__I2STX1_RESET                                        0x0

#define I2S_AIO_SAMPINFO_REQ__I2STX2_POS                                          1
#define I2S_AIO_SAMPINFO_REQ__I2STX2_WIDTH                                        1
#define I2S_AIO_SAMPINFO_REQ__I2STX2_MASK                                         (0x1 << I2S_AIO_SAMPINFO_REQ__I2STX2_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX2_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMPINFO_REQ__I2STX2_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX2_CLEAR                                        (~I2S_AIO_SAMPINFO_REQ__I2STX2_MASK)
#define I2S_AIO_SAMPINFO_REQ__I2STX2_RESET                                        0x0

#define I2S_AIO_SAMPINFO_REQ__I2STX3_POS                                          2
#define I2S_AIO_SAMPINFO_REQ__I2STX3_WIDTH                                        1
#define I2S_AIO_SAMPINFO_REQ__I2STX3_MASK                                         (0x1 << I2S_AIO_SAMPINFO_REQ__I2STX3_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX3_SET(x)                                       (((x) & 0x1) << I2S_AIO_SAMPINFO_REQ__I2STX3_POS)
#define I2S_AIO_SAMPINFO_REQ__I2STX3_CLEAR                                        (~I2S_AIO_SAMPINFO_REQ__I2STX3_MASK)
#define I2S_AIO_SAMPINFO_REQ__I2STX3_RESET                                        0x0

/* AIO: APRKT_EN */
#define I2S_AIO_APRKT_EN__SEC1_POS                                                0
#define I2S_AIO_APRKT_EN__SEC1_WIDTH                                              1
#define I2S_AIO_APRKT_EN__SEC1_MASK                                               (0x1 << I2S_AIO_APRKT_EN__SEC1_POS)
#define I2S_AIO_APRKT_EN__SEC1_SET(x)                                             (((x) & 0x1) << I2S_AIO_APRKT_EN__SEC1_POS)
#define I2S_AIO_APRKT_EN__SEC1_CLEAR                                              (~I2S_AIO_APRKT_EN__SEC1_MASK)
#define I2S_AIO_APRKT_EN__SEC1_RESET                                              0x0

#define I2S_AIO_APRKT_EN__SEC2_POS                                                1
#define I2S_AIO_APRKT_EN__SEC2_WIDTH                                              1
#define I2S_AIO_APRKT_EN__SEC2_MASK                                               (0x1 << I2S_AIO_APRKT_EN__SEC2_POS)
#define I2S_AIO_APRKT_EN__SEC2_SET(x)                                             (((x) & 0x1) << I2S_AIO_APRKT_EN__SEC2_POS)
#define I2S_AIO_APRKT_EN__SEC2_CLEAR                                              (~I2S_AIO_APRKT_EN__SEC2_MASK)
#define I2S_AIO_APRKT_EN__SEC2_RESET                                              0x0

#define I2S_AIO_APRKT_EN__SEC3_POS                                                2
#define I2S_AIO_APRKT_EN__SEC3_WIDTH                                              1
#define I2S_AIO_APRKT_EN__SEC3_MASK                                               (0x1 << I2S_AIO_APRKT_EN__SEC3_POS)
#define I2S_AIO_APRKT_EN__SEC3_SET(x)                                             (((x) & 0x1) << I2S_AIO_APRKT_EN__SEC3_POS)
#define I2S_AIO_APRKT_EN__SEC3_CLEAR                                              (~I2S_AIO_APRKT_EN__SEC3_MASK)
#define I2S_AIO_APRKT_EN__SEC3_RESET                                              0x0

/* AIO: SW_RST */
#define I2S_AIO_SW_RST__SW_RST_REFCLK_POS                                         0
#define I2S_AIO_SW_RST__SW_RST_REFCLK_WIDTH                                       1
#define I2S_AIO_SW_RST__SW_RST_REFCLK_MASK                                        (0x1 << I2S_AIO_SW_RST__SW_RST_REFCLK_POS)
#define I2S_AIO_SW_RST__SW_RST_REFCLK_SET(x)                                      (((x) & 0x1) << I2S_AIO_SW_RST__SW_RST_REFCLK_POS)
#define I2S_AIO_SW_RST__SW_RST_REFCLK_CLEAR                                       (~I2S_AIO_SW_RST__SW_RST_REFCLK_MASK)
#define I2S_AIO_SW_RST__SW_RST_REFCLK_RESET                                       0x0

/* AIO: CLK_GATE_EN */
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_POS                                  0
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_WIDTH                                1
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_MASK                                 (0x1 << I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_POS)
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_SET(x)                               (((x) & 0x1) << I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_POS)
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_CLEAR                                (~I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_MASK)
#define I2S_AIO_CLK_GATE_EN__CLK_GATE_EN_GBL_RESET                                0x0

/* AVIO GBL register offsets */
#define I2S_AVIO_GBL_APLL0_WRAP_APLL_CLK1_CTRL_OFFSET                             0x0000
#define I2S_AVIO_GBL_APLL0_WRAP_CTRL0_OFFSET                                      0x0004
#define I2S_AVIO_GBL_APLL1_WRAP_APLL_CLK1_CTRL_OFFSET                             0x0028
#define I2S_AVIO_GBL_APLL1_WRAP_CTRL0_OFFSET                                      0x002C
#define I2S_AVIO_GBL_CTRL_OFFSET                                                  0x005C
#define I2S_AVIO_GBL_CTRL0_OFFSET                                                 0x0060
#define I2S_AVIO_GBL_AIO64bDHUB_SRAMPWR_ctrl_OFFSET                               0x0064

/* AVIO GBL: CTRL */
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_POS                                    0
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_WIDTH                                  1
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_MASK                                   (0x1 << I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_POS)
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_SET(x)                                 (((x) & 0x1) << I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_POS)
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_CLEAR                                  (~I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_MASK)
#define I2S_AVIO_GBL_CTRL__AIODHUB_DYCG_EN_RESET                                  0x0

#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_POS                                      1
#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_WIDTH                                    1
#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_MASK                                     (0x1 << I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_POS)
#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_SET(x)                                   (((x) & 0x1) << I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_POS)
#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_CLEAR                                    (~I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_MASK)
#define I2S_AVIO_GBL_CTRL__AIODHUB_CG_EN_RESET                                    0x0

/* AVIO GBL: CTRL0 */
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_POS                                     0
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_WIDTH                                   3
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_MASK                                    (0x7 << I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_POS)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_SET(x)                                  (((x) & 0x7) << I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_POS)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_CLEAR                                   (~I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_MASK)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_SEL_RESET                                   0x0

#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_POS                                     3
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_WIDTH                                   3
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_MASK                                    (0x7 << I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_POS)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_SET(x)                                  (((x) & 0x7) << I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_POS)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_CLEAR                                   (~I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_MASK)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_SEL_RESET                                   0x0

#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_POS                                     8
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_WIDTH                                   1
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_MASK                                    (0x1 << I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_POS)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_SET(x)                                  (((x) & 0x1) << I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_POS)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_CLEAR                                   (~I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_MASK)
#define I2S_AVIO_GBL_CTRL0__I2S1_MCLK_OEN_RESET                                   0x0

#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_POS                                     9
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_WIDTH                                   1
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_MASK                                    (0x1 << I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_POS)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_SET(x)                                  (((x) & 0x1) << I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_POS)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_CLEAR                                   (~I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_MASK)
#define I2S_AVIO_GBL_CTRL0__I2S2_MCLK_OEN_RESET                                   0x0

/* AVIO GBL: SRAMPWR */
#define I2S_AVIO_GBL_SRAMPWR__SD_POS                                              0
#define I2S_AVIO_GBL_SRAMPWR__SD_WIDTH                                            1
#define I2S_AVIO_GBL_SRAMPWR__SD_MASK                                             (0x1 << I2S_AVIO_GBL_SRAMPWR__SD_POS)
#define I2S_AVIO_GBL_SRAMPWR__SD_SET(x)                                           (((x) & 0x1) << I2S_AVIO_GBL_SRAMPWR__SD_POS)
#define I2S_AVIO_GBL_SRAMPWR__SD_CLEAR                                            (~I2S_AVIO_GBL_SRAMPWR__SD_MASK)
#define I2S_AVIO_GBL_SRAMPWR__SD_RESET                                            0x0

#define I2S_AVIO_GBL_SRAMPWR__DSLP_POS                                            1
#define I2S_AVIO_GBL_SRAMPWR__DSLP_WIDTH                                          1
#define I2S_AVIO_GBL_SRAMPWR__DSLP_MASK                                           (0x1 << I2S_AVIO_GBL_SRAMPWR__DSLP_POS)
#define I2S_AVIO_GBL_SRAMPWR__DSLP_SET(x)                                         (((x) & 0x1) << I2S_AVIO_GBL_SRAMPWR__DSLP_POS)
#define I2S_AVIO_GBL_SRAMPWR__DSLP_CLEAR                                          (~I2S_AVIO_GBL_SRAMPWR__DSLP_MASK)
#define I2S_AVIO_GBL_SRAMPWR__DSLP_RESET                                          0x0

#define I2S_AVIO_GBL_SRAMPWR__SLP_POS                                             2
#define I2S_AVIO_GBL_SRAMPWR__SLP_WIDTH                                           1
#define I2S_AVIO_GBL_SRAMPWR__SLP_MASK                                            (0x1 << I2S_AVIO_GBL_SRAMPWR__SLP_POS)
#define I2S_AVIO_GBL_SRAMPWR__SLP_SET(x)                                          (((x) & 0x1) << I2S_AVIO_GBL_SRAMPWR__SLP_POS)
#define I2S_AVIO_GBL_SRAMPWR__SLP_CLEAR                                           (~I2S_AVIO_GBL_SRAMPWR__SLP_MASK)
#define I2S_AVIO_GBL_SRAMPWR__SLP_RESET                                           0x0

/* AVIO GBL: APLL_WRAP fields */
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_POS                     0
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_WIDTH                   1
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_MASK                    (0x1 << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_SET(x)                  (((x) & 0x1) << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_CLEAR                   (~I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_MASK)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SWITCH_RESET                   0x0

#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_POS                   1
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_WIDTH                 1
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_MASK                  (0x1 << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_SET(x)                (((x) & 0x1) << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_CLEAR                 (~I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_MASK)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLKD3_SWITCH_RESET                 0x0

#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_POS                        2
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_WIDTH                      3
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_MASK                       (0x7 << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_SET(x)                     (((x) & 0x7) << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_CLEAR                      (~I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_MASK)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_SEL_RESET                      0x0

#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_POS                         5
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_WIDTH                       1
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_MASK                        (0x1 << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_SET(x)                      (((x) & 0x1) << I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_POS)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_CLEAR                       (~I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_MASK)
#define I2S_AVIO_GBL_APLL_WRAP_APLL_CLK1_CTRL__CLK_EN_RESET                       0x0

#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_POS                                7
#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_WIDTH                              1
#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_MASK                               (0x1 << I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_POS)
#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_SET(x)                             (((x) & 0x1) << I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_POS)
#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_CLEAR                              (~I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_MASK)
#define I2S_AVIO_GBL_APLL_WRAP_CTRL0__CLK_SEL3_RESET                              0x0

/* -------------------- SEC Blocks (SEC1 = 0, SEC2 = 1, SEC3 = 2) -------------------- */
#define SECAUD_CLKDIV(base,n)        (((AIO_REG_Type*)(base))->SEC[(n)].SECAUD_CLKDIV)
#define SECAUD_CTRL(base,n)          (((AIO_REG_Type*)(base))->SEC[(n)].SECAUD_CTRL)
#define SECAUD_CTRL1(base,n)         (((AIO_REG_Type*)(base))->SEC[(n)].SECAUD_CTRL1)
#define TSD0_SEC_CTRL(base,n)        (((AIO_REG_Type*)(base))->SEC[(n)].TSD0_SEC_CTRL)
#define DBG_DEBUGHI_SEC(base,n)      (((AIO_REG_Type*)(base))->SEC[(n)].DBG_DEBUGHI)
#define DBG_DEBUGLO_SEC(base,n)      (((AIO_REG_Type*)(base))->SEC[(n)].DBG_DEBUGLO)
#define SECPORT(base,n)              (((AIO_REG_Type*)(base))->SEC[(n)].SECPORT)
#define APRKT_SEC(base,n)            (((AIO_REG_Type*)(base))->SEC[(n)].APRKT)
#define INT_SEC(base,n)              (((AIO_REG_Type*)(base))->SEC[(n)].INT)
#define PSC_SEC(base,n)              (((AIO_REG_Type*)(base))->SEC[(n)].PSC)
#define STOP_SEC(base,n)             (((AIO_REG_Type*)(base))->SEC[(n)].STOP)
#define UFCNT(base,n)                (((AIO_REG_Type*)(base))->SEC[(n)].UFCNT)

/* -------------------- MIC Blocks (MIC21 = 0, MIC22 = 1, MIC23 = 2) -------------------- */
#define MICCTRL_CLKDIV(base,n)       (((AIO_REG_Type*)(base))->MIC[(n)].MICCTRL_CLKDIV)
#define MICCTRL_CTRL(base,n)         (((AIO_REG_Type*)(base))->MIC[(n)].MICCTRL_CTRL)
#define MICCTRL_CTRL1(base,n)        (((AIO_REG_Type*)(base))->MIC[(n)].MICCTRL_CTRL1)
#define RSD0_CTRL(base,n)            (((AIO_REG_Type*)(base))->MIC[(n)].RSD0_CTRL)
#define DBG_DBG_MIC(base,n)          (((AIO_REG_Type*)(base))->MIC[(n)].DBG_DBG)
#define DBG_DEBUGHI_MIC(base,n)      (((AIO_REG_Type*)(base))->MIC[(n)].DBG_DEBUGHI)
#define DBG_DEBUGLO_MIC(base,n)      (((AIO_REG_Type*)(base))->MIC[(n)].DBG_DEBUGLO)
#define MM_MODE_MIC(base,n)          (((AIO_REG_Type*)(base))->MIC[(n)].MM_MODE)
#define RXPORT(base,n)               (((AIO_REG_Type*)(base))->MIC[(n)].RXPORT)
#define INT_MIC(base,n)              (((AIO_REG_Type*)(base))->MIC[(n)].INT)
#define APRKT_MIC(base,n)            (((AIO_REG_Type*)(base))->MIC[(n)].APRKT)
#define PSC_MIC(base,n)              (((AIO_REG_Type*)(base))->MIC[(n)].PSC)
#define STOP_MIC(base,n)             (((AIO_REG_Type*)(base))->MIC[(n)].STOP)

/* -------------------- SPDIF -------------------- */
#define SPDIF_CLKDIV(base)           (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_CLKDIV)
#define SPDIF_CTRL(base)             (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_SPDIF_CTRL)
#define SPDIF_DBG_DEBUGHI(base)      (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_DBG_DEBUGHI)
#define SPDIF_DBG_DEBUGLO(base)      (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_DBG_DEBUGLO)
#define SPDIF_CTRL1(base)            (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_CTRL1)
#define SPDIF_CTRL2(base)            (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_CTRL2)
#define SPDIF_CTRL3(base)            (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_CTRL3)
#define SPDIF_CTRL4(base)            (((AIO_REG_Type*)(base))->FA_AIO_SPDIF_CTRL4)

/* -------------------- SPDIF RX -------------------- */
#define SPDIFRX_CTRL_CTRL1(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL1)
#define SPDIFRX_CTRL_CTRL2(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL2)
#define SPDIFRX_CTRL_CTRL3(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL3)
#define SPDIFRX_CTRL_CTRL4(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL4)
#define SPDIFRX_CTRL_CTRL5(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL5)
#define SPDIFRX_CTRL_CTRL6(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL6)
#define SPDIFRX_CTRL_CTRL7(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL7)
#define SPDIFRX_CTRL_CTRL8(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL8)
#define SPDIFRX_CTRL_CTRL9(base)     (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL9)
#define SPDIFRX_CTRL_CTRL10(base)    (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL10)
#define SPDIFRX_CTRL_CTRL11(base)    (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL11)
#define SPDIFRX_CTRL_CTRL12(base)    (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL_CTRL12)
#define SPDIFRX_STATUS_STATUS(base)  (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_STATUS_STATUS)
#define SPDIFRX_CTRL1(base)          (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL1)
#define SPDIFRX_CTRL2(base)          (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL2)
#define SPDIFRX_CTRL3(base)          (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL3)
#define SPDIFRX_CTRL4(base)          (((AIO_REG_Type*)(base))->FA_AIO_SPDIFRX_CTRL4)

/* -------------------- PDM -------------------- */
#define PDM_CTRL1(base)              (((AIO_REG_Type*)(base))->FA_AIO_PDM_CTRL1)
#define PDM_APRKT(base)              (((AIO_REG_Type*)(base))->FA_AIO_PDM_APRKT)
#define PDM_INT(base)                (((AIO_REG_Type*)(base))->FA_AIO_PDM_INT)
#define PDM_RXDATA(base)             (((AIO_REG_Type*)(base))->FA_AIO_PDM_RXDATA)
#define PDM_INTLMODE(base)           (((AIO_REG_Type*)(base))->FA_AIO_PDM_INTLMODE)
#define PDM_INTLMAP(base)            (((AIO_REG_Type*)(base))->FA_AIO_PDM_INTLMAP)
#define PDM_PDM0_CTRL(base)          (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM0_CTRL)
#define PDM_PDM0_CTRL2(base)         (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM0_CTRL2)
#define PDM_PDM1_CTRL(base)          (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM1_CTRL)
#define PDM_PDM1_CTRL2(base)         (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM1_CTRL2)
#define PDM_PDM2_CTRL(base)          (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM2_CTRL)
#define PDM_PDM2_CTRL2(base)         (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM2_CTRL2)
#define PDM_PDM3_CTRL(base)          (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM3_CTRL)
#define PDM_PDM3_CTRL2(base)         (((AIO_REG_Type*)(base))->FA_AIO_PDM_PDM3_CTRL2)

/* -------------------- DMIC -------------------- */
#define DMIC_CLK_DMIC_Reset(base)    (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CLK_DMIC_Reset)
#define DMIC_CLK_DMIC_Core_Clock_Config(base) \
                                     (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CLK_DMIC_Core_Clock_Config)
#define DMIC_CLK_DMIC_EXTIFABC_Clock_Config(base) \
                                     (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CLK_DMIC_EXTIFABC_Clock_Config)
#define DMIC_CLK_DMIC_EXTIFD_Clock_Config(base) \
                                     (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CLK_DMIC_EXTIFD_Clock_Config)
#define DMIC_CLK_PDMICLKO(base)      (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CLK_PDMICLKO)
#define DMIC_STATUS(base)            (((AIO_REG_Type*)(base))->FA_AIO_DMIC_STATUS)
#define DMIC_CONTROL(base)           (((AIO_REG_Type*)(base))->FA_AIO_DMIC_CONTROL)
#define DMIC_APRKT(base)             (((AIO_REG_Type*)(base))->FA_AIO_DMIC_APRKT)
#define DMIC_INT(base)               (((AIO_REG_Type*)(base))->FA_AIO_DMIC_INT)
#define DMIC_FLUSH(base)             (((AIO_REG_Type*)(base))->FA_AIO_DMIC_FLUSH)
#define DMIC_DECIMATION_CONTROL(base)\
                                     (((AIO_REG_Type*)(base))->FA_AIO_DMIC_DECIMATION_CONTROL)
#define DMIC_MICROPHONE_CONFIGURATION(base)\
                                     (((AIO_REG_Type*)(base))->FA_AIO_DMIC_MICROPHONE_CONFIGURATION)
#define DMIC_GAIN_MIC_PAIR_A(base)   (((AIO_REG_Type*)(base))->FA_AIO_DMIC_GAIN_MIC_PAIR_A)
#define DMIC_GAIN_MIC_PAIR_B(base)   (((AIO_REG_Type*)(base))->FA_AIO_DMIC_GAIN_MIC_PAIR_B)
#define DMIC_GAIN_MIC_PAIR_C(base)   (((AIO_REG_Type*)(base))->FA_AIO_DMIC_GAIN_MIC_PAIR_C)
#define DMIC_GAIN_MIC_PAIR_D(base)   (((AIO_REG_Type*)(base))->FA_AIO_DMIC_GAIN_MIC_PAIR_D)
#define DMIC_GAIN_RAMP_CONTROL(base) (((AIO_REG_Type*)(base))->FA_AIO_DMIC_GAIN_RAMP_CONTROL)

/* -------------------- IOSELTX -------------------- */
#define IOSELTX_SECBCLK(base, n)   (((AIO_REG_Type *)(base))->IOSELTX_SECBCLK[(n)].REG)
#define IOSELTX_SECFSYNC(base, n)  (((AIO_REG_Type *)(base))->IOSELTX_SECFSYNC[(n)].REG)

/* -------------------- IRQ ENABLE / STOP / STATUS -------------------- */
#define IRQENABLE(base)              (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE)
#define IRQENBSTOP(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENBSTOP)
#define IRQENABLE1(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE1)
#define IRQENABLE2(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE2)
#define IRQENABLE3(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE3)
#define IRQENABLE4(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE4)
#define IRQENABLE5(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE5)
#define IRQENABLE6(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE6)
#define IRQENABLE7(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE7)
#define IRQENABLE8(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE8)
#define IRQENABLE9(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE9)
#define IRQENABLE10(base)            (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE10)
#define IRQENABLE11(base)            (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE11)
#define IRQENABLE12(base)            (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE12)
#define IRQENABLE13(base)            (((AIO_REG_Type*)(base))->FA_AIO_IRQENABLE13)
#define IRQENSPDIF(base)             (((AIO_REG_Type*)(base))->FA_AIO_IRQENSPDIF)

#define IRQSTS(base)                 (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS)
#define IRQSTOP(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTOP)
#define IRQSTS1(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS1)
#define IRQSTS2(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS2)
#define IRQSTS3(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS3)
#define IRQSTS4(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS4)
#define IRQSTS5(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS5)
#define IRQSTS6(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS6)
#define IRQSTS7(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS7)
#define IRQSTS8(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS8)
#define IRQSTS9(base)                (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS9)
#define IRQSTS10(base)               (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS10)
#define IRQSTS11(base)               (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS11)
#define IRQSTS12(base)               (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS12)
#define IRQSTS13(base)               (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS13)
#define IRQSTS14(base)               (((AIO_REG_Type*)(base))->FA_AIO_IRQSTS14)

/* -------------------- CLOCK / SYSTEM -------------------- */
#define MCLKSEC_ACLK_CTRL(base, n)      (((AIO_REG_Type *)(base))->MCLKSEC[(n)].ACLK_CTRL)

#define MCLKPDM_ACLK_CTRL(base)      (((AIO_REG_Type*)(base))->FA_AIO_MCLKPDM_ACLK_CTRL)
#define MCLKSPF_ACLK_CTRL(base)      (((AIO_REG_Type*)(base))->FA_AIO_MCLKSPF_ACLK_CTRL)
#define SW_RST(base)                 (((AIO_REG_Type*)(base))->FA_AIO_SW_RST)
#define CLK_GATE_EN(base)            (((AIO_REG_Type*)(base))->FA_AIO_CLK_GATE_EN)
#define SAMP_CTRL(base)              (((AIO_REG_Type*)(base))->FA_AIO_SAMP_CTRL)
#define SAMPINFO_REQ(base)           (((AIO_REG_Type*)(base))->FA_AIO_SAMPINFO_REQ)

/* -------------------- SCR / STR -------------------- */
#define SCR(base, n)  (((AIO_REG_Type *)(base))->FA_AIO_SCR[(n)])
#define STR(base, n)  (((AIO_REG_Type *)(base))->FA_AIO_STR[(n)])

#define ATR(base)                    (((AIO_REG_Type*)(base))->FA_AIO_ATR)
#define XFEED1(base)                 (((AIO_REG_Type*)(base))->FA_AIO_XFEED1)
#define XFEED2(base)                 (((AIO_REG_Type*)(base))->FA_AIO_XFEED2)

/* -------------------- FINAL BLOCK -------------------- */
#define DMIC_SRAMPWR_ctrl(base)      (((AIO_REG_Type*)(base))->FA_AIO_DMIC_SRAMPWR_ctrl)
#define DRT_DA_CTRL(base)            (((AIO_REG_Type*)(base))->FA_AIO_DRT_DA_CTRL)
#define DRT_DA_APRKT(base)           (((AIO_REG_Type*)(base))->FA_AIO_DRT_DA_APRKT)
#define DRT_DA_INT(base)             (((AIO_REG_Type*)(base))->FA_AIO_DRT_DA_INT)
#define DRT_AD_CTRL(base)            (((AIO_REG_Type*)(base))->FA_AIO_DRT_AD_CTRL)
#define DRT_AD_APRKT(base)           (((AIO_REG_Type*)(base))->FA_AIO_DRT_AD_APRKT)
#define DRT_AD_INT(base)             (((AIO_REG_Type*)(base))->FA_AIO_DRT_AD_INT)
#define DCLASS_CTRL(base)            (((AIO_REG_Type*)(base))->FA_AIO_DCLASS_CTRL)
#define DCLASS_APRKT(base)           (((AIO_REG_Type*)(base))->FA_AIO_DCLASS_APRKT)
#define DCLASS_INT(base)             (((AIO_REG_Type*)(base))->FA_AIO_DCLASS_INT)
#define APRKT_EN(base)               (((AIO_REG_Type*)(base))->FA_AIO_APRKT_EN)
#define STARTED(base)                (((AIO_REG_Type*)(base))->FA_AIO_STARTED)
#define APRPR(base)                  (((AIO_REG_Type*)(base))->FA_AIO_APRPR)
#define STOP_AIO(base)               (((AIO_REG_Type*)(base))->FA_AIO_STOP)
#define GPIO_ETM(base)               (((AIO_REG_Type*)(base))->FA_AIO_GPIO_ETM)
#define GPIO_TRIG(base)              (((AIO_REG_Type*)(base))->FA_AIO_GPIO_TRIG)
#define GPIO_TRIG_SEL(base)          (((AIO_REG_Type*)(base))->FA_AIO_GPIO_TRIG_SEL)
#define GPIO_TRIG_SEL1(base)         (((AIO_REG_Type*)(base))->FA_AIO_GPIO_TRIG_SEL1)
#define GPIO_TRIG_CLR(base)          (((AIO_REG_Type*)(base))->FA_AIO_GPIO_TRIG_CLR)
#define PAUSED(base)                 (((AIO_REG_Type*)(base))->FA_AIO_PAUSED)
#define STOPPED(base)                (((AIO_REG_Type*)(base))->FA_AIO_STOPPED)
#define INT_SCNT_CLR(base)           (((AIO_REG_Type*)(base))->FA_AIO_INT_SCNT_CLR)
#define FORCEMUTE(base)              (((AIO_REG_Type*)(base))->FA_AIO_FORCEMUTE)

/* -------------------- APLL0 -------------------- */
#define APLL0_WRAP_APLL_CLK1_CTRL(base)  (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_CLK1_CTRL)
#define APLL0_WRAP_CTRL0(base)           (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_CTRL0)
#define APLL0_WRAP_APLL_ctrlA(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlA)
#define APLL0_WRAP_APLL_ctrlB(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlB)
#define APLL0_WRAP_APLL_ctrlC(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlC)
#define APLL0_WRAP_APLL_ctrlD(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlD)
#define APLL0_WRAP_APLL_ctrlE(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlE)
#define APLL0_WRAP_APLL_ctrlF(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlF)
#define APLL0_WRAP_APLL_ctrlG(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_ctrlG)
#define APLL0_WRAP_APLL_status(base)     (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL0_WRAP_APLL_status)

/* -------------------- APLL1 -------------------- */
#define APLL1_WRAP_APLL_CLK1_CTRL(base)  (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_CLK1_CTRL)
#define APLL1_WRAP_CTRL0(base)           (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_CTRL0)
#define APLL1_WRAP_APLL_ctrlA(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlA)
#define APLL1_WRAP_APLL_ctrlB(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlB)
#define APLL1_WRAP_APLL_ctrlC(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlC)
#define APLL1_WRAP_APLL_ctrlD(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlD)
#define APLL1_WRAP_APLL_ctrlE(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlE)
#define APLL1_WRAP_APLL_ctrlF(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlF)
#define APLL1_WRAP_APLL_ctrlG(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_ctrlG)
#define APLL1_WRAP_APLL_status(base)     (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_APLL1_WRAP_APLL_status)

/* -------------------- AVIO GBL CONTROL -------------------- */
#define AVIO_debug_ctrl_Ctrl0(base)      (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_AVIO_debug_ctrl_Ctrl0)
#define AVPLLA_CLK_EN(base)              (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_AVPLLA_CLK_EN)
#define SWPDWN_CTRL(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_SWPDWN_CTRL)
#define AVIO_CTRL(base)                  (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_CTRL)
#define AVIO_CTRL0(base)                 (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_CTRL0)
#define AIO64bDHUB_SRAMPWR_ctrl(base)    (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_AIO64bDHUB_SRAMPWR_ctrl)
#define SRAMRWTC_ctrl0(base)             (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_SRAMRWTC_ctrl0)
#define SRAMRWTC_ctrl1(base)             (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_SRAMRWTC_ctrl1)
#define SRAMRWTC_ctrl2(base)             (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_SRAMRWTC_ctrl2)

/* -------------------- GIC Interrupts -------------------- */
#define GIC_INT0_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT0_EN)
#define GIC_INT0_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT0_STS)
#define GIC_INT1_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT1_EN)
#define GIC_INT1_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT1_STS)
#define GIC_INT2_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT2_EN)
#define GIC_INT2_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT2_STS)
#define GIC_INT3_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT3_EN)
#define GIC_INT3_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT3_STS)
#define GIC_INT4_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT4_EN)
#define GIC_INT4_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT4_STS)
#define GIC_INT5_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT5_EN)
#define GIC_INT5_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT5_STS)
#define GIC_INT6_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT6_EN)
#define GIC_INT6_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT6_STS)
#define GIC_INT7_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT7_EN)
#define GIC_INT7_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT7_STS)
#define GIC_INT8_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT8_EN)
#define GIC_INT8_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT8_STS)
#define GIC_INT9_EN(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT9_EN)
#define GIC_INT9_STS(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT9_STS)
#define GIC_INT10_EN(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT10_EN)
#define GIC_INT10_STS(base)              (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT10_STS)
#define GIC_INT11_EN(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT11_EN)
#define GIC_INT11_STS(base)              (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT11_STS)
#define GIC_INT12_EN(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT12_EN)
#define GIC_INT12_STS(base)              (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT12_STS)
#define GIC_INT13_EN(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT13_EN)
#define GIC_INT13_STS(base)              (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT13_STS)
#define GIC_INT(base)                   (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_GIC_INT)

/* -------------------- INTERRUPT CONTROL -------------------- */
#define INTR_CTRL(base)                 (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_INTR_CTRL)

/* -------------------- SW RESET / PTRACK / CLOCK GATING -------------------- */
#define SWRST_CTRL(base)                (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_SWRST_CTRL)
#define PTRACK_CTRL(base)               (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_PTRACK_CTRL)
#define CG_CTRL(base)                   (((AVIO_GBL_REG_Type*)(base))->FA_aioGbl_CG_CTRL)

#ifdef __cplusplus
}
#endif

#endif // _I2S_REGISTERS_H_
