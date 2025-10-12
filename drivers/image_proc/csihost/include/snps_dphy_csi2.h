/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/**
 * @file snps_dphy_csi2.h
 * @brief Synopsys D-PHY CSI-2 header
 *
 * Copyright (C) 2015 Synopsys, Inc. All rights reserved.
 *
 * @version 1.0 first release
 */

#ifndef __SNPS_DPHY_CSI2_H__
#define __SNPS_DPHY_CSI2_H__
#ifdef LINUX
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/phy/phy.h>
#include <linux/platform_device.h>
#include <linux/spinlock.h>
#else
#include <stddef.h>
#include "mipi_misc_hal.h"
#include <stddef.h>
#endif

/** @short DPHY interface register bank*/
#define R_CSI2_DPHY_SHUTDOWNZ   0x0
#define R_CSI2_DPHY_RSTZ    0x4
#define R_CSI2_DPHY_RX      0x8
#define R_CSI2_DPHY_STOPSTATE   0xC
#define R_CSI2_DPHY_TST_CTRL0   0x10
#define R_CSI2_DPHY_TST_CTRL1   0x14
#define R_CSI2_DPHY2_TST_CTRL0  0x18
#define R_CSI2_DPHY2_TST_CTRL1  0x1C

enum tst_ctrl0{
    PHY_TESTCLR     = 0,
    PHY_TESTCLK     = 1,
};

enum tst_ctrl1{
    PHY_TESTDIN     = 0,
    PHY_TESTDOUT    = 8,
    PHY_TESTEN  = 16,
};

/** @short Gen3 interface register bank*/
#define IDLYCFG         0x00
#define IDLYSEL         0x04
#define IDLYCNTINVAL        0x08
#define IDLYCNTOUTVAL       0x0c
#define DPHY1REGRSTN        0x10
#define DPHYZCALSTAT        0x14
#define DPHYZCALCTRL        0x18
#define DPHYLANE0STAT       0x1c
#define DPHYLANE1STAT       0x20
#define DPHYLANE2STAT       0x24
#define DPHYLANE3STAT       0x28
#define DPHYCLKSTAT     0x2c
#define DPHYZCLKCTRL        0x30
#define TCGENPURPOSOUT      0x34
#define TCGENPURPOSIN       0x38
#define DPHYGENERICOUT      0x3c
#define DPHYGENERICIN       0x40
#define DPHYGLUEIFTESTER    0x44

#define phy_write(dev, addr, data) IMGP_WriteReg(NULL, dev->base_address + (addr), data)
#define phy_read(dev, addr) IMGP_ReadReg(dev->base_address + (addr))

#define MIPI_CSI2_GUIDELINES 1
enum glueiftester{
    GLUELOGIC = 0x4,
    RX_PHY = 0x2,
    TX_PHY = 0x1,
    RESET = 0x0,
};

enum n_lanes{
    LANES_4 = 0,
    LANES_8 = 1,
};


/** @short DPHY struct configuration */

struct snps_dphy {
    spinlock_t  slock;
    struct phy  *phy;
    uint32_t    dphy_freq;
    uint32_t    ref_clk;
    uint32_t    lanes;
    uint32_t    max_lanes;
    uint32_t    compat_mode;
    uint32_t    phyctrl_base;
    uint32_t    phyate_base;
    void __iomem    *base_address;
    void __iomem    *gen3_regbank1;
    void __iomem    *gen3_regbank2;
};

struct range_dphy
{
    unsigned long freq; /* upper margin of frequency range */
    unsigned char hsfregrange;
    unsigned int osc_freq_target;
};
#endif
