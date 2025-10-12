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
#include "mipi_misc_hal.h"
#include "snps_dphy_csi2.h"
#endif
#include "imgp_util.h"


// TODO: ethan remove
#include "missing_api.h"

/** @short DPHY GEN 3 configuration */
/** @short DPHY GEN 3 configuration */
struct range_dphy range_gen3[] =
{
    {  80, 0x00, 0x1CC},{  90, 0x10, 0x1CC},{ 100, 0x20, 0x1CC},
    { 110, 0x30, 0x1CC},{ 120, 0x01, 0x1CC},{ 130, 0x11, 0x1CC},
    { 140, 0x21, 0x1CC},{ 150, 0x31, 0x1CC},{ 160, 0x02, 0x1CC},
    { 170, 0x12, 0x1CC},{ 180, 0x22, 0x1CC},{ 190, 0x32, 0x1CC},
    { 205, 0x03, 0x1CC},{ 220, 0x13, 0x1CC},{ 235, 0x23, 0x1CC},
    { 250, 0x33, 0x1CC},{ 275, 0x04, 0x1CC},{ 300, 0x14, 0x1CC},
    { 325, 0x25, 0x1CC},{ 350, 0x35, 0x1CC},{ 400, 0x05, 0x1CC},
    { 450, 0x16, 0x1CC},{ 500, 0x26, 0x1CC},{ 550, 0x37, 0x1CC},
    { 600, 0x07, 0x1CC},{ 650, 0x18, 0x1CC},{ 700, 0x28, 0x1CC},
    { 750, 0x39, 0x1CC},{ 800, 0x09, 0x1CC},{ 850, 0x19, 0x1CC},
    { 900, 0x29, 0x1CC},{ 950, 0x3A, 0x1CC},{1000, 0x0A, 0x1CC},
    {1050, 0x1A, 0x1CC},{1100, 0x2A, 0x1CC},{1150, 0x3B, 0x1CC},
    {1200, 0x0B, 0x1CC},{1250, 0x1B, 0x1CC},{1300, 0x2B, 0x1CC},
    {1350, 0x3C, 0x1CC},{1400, 0x0C, 0x1CC},{1450, 0x1C, 0x1CC},
    {1500, 0x2C, 0x1CC},{1550, 0x3D, 0x11D},{1600, 0x0D, 0x127},
    {1650, 0x1D, 0x130},{1700, 0x2E, 0x139},{1750, 0x3E, 0x142},
    {1800, 0x0E, 0x14B},{1850, 0x1E, 0x155},{1900, 0x2F, 0x15E},
    {1950, 0x3F, 0x167},{2000, 0x0F, 0x170},{2050, 0x40, 0x179},
    {2100, 0x41, 0x183},{2150, 0x42, 0x18C},{2200, 0x43, 0x195},
    {2250, 0x44, 0x19E},{2300, 0x45, 0x1A7},{2350, 0x46, 0x1B0},
    {2400, 0x47, 0x1BA},{2450, 0x48, 0x1C3},{2500, 0x49, 0x1CC}
};


/** @short DPHY GEN 2 configuration */
struct range_dphy range_gen2[65] =
{
    {  80,  0x00,   0x00},{  90,    0x10,   0x00},{ 100,    0x20,   0x00},
    { 110,  0x30,   0x00},{ 120,    0x01,   0x00},{ 130,    0x11,   0x00},
    { 140,  0x21,   0x00},{ 150,    0x31,   0x00},{ 160,    0x02,   0x00},
    { 170,  0x12,   0x00},{ 180,    0x22,   0x00},{ 190,    0x32,   0x00},
    { 205,  0x03,   0x00},{ 220,    0x13,   0x00},{ 235,    0x23,   0x00},
    { 250,  0x33,   0x00},{ 275,    0x04,   0x00},{ 300,    0x14,   0x00},
    { 325,  0x05,   0x00},{ 350,    0x15,   0x00},{ 400,    0x25,   0x00},
    { 450,  0x06,   0x00},{ 500,    0x16,   0x00},{ 550,    0x07,   0x00},
    { 600,  0x17,   0x00},{ 650,    0x08,   0x00},{ 700,    0x18,   0x00},
    { 750,  0x09,   0x00},{ 800,    0x19,   0x00},{ 850,    0x29,   0x00},
    { 900,  0x39,   0x00},{ 950,    0x0A,   0x00},{1000,    0x1A,   0x00},
    {1050,  0x2A,   0x00},{1100,    0x3A,   0x00},{1150,    0x0B, 0x00},
    {1200,  0x1B,   0x00},{1250,    0x2B,   0x00},{1300,  0x3B,   0x00},
    {1350,  0x0C,   0x00},{1400,    0x1C,   0x00},{1450,    0x2C,   0x00},
    {1500,  0x3C,   0x00},{1550,    0x0D,   0x00},{1600,    0x1D,   0x00},
    {1650,  0x2D,   0x00},{1700,    0x0E,   0x00},{1750,    0x1E,   0x00},
    {1800,  0x2E,   0x00},{1850,    0x3E,   0x00},{1900,    0x0F,   0x00},
    {1950,  0x1F,   0x00},{2000,    0x2F, 0x00},
};

/** @short DPHY GEN 1 configuration */
struct range_dphy range_gen1[] =
{
    { 90, 0x00, 0x00}, { 100, 0x20, 0x00}, {110, 0x40, 0x00},
    {125, 0x02, 0x00}, { 140, 0x22, 0x00}, {150, 0x42, 0x00},
    {160, 0x04, 0x00}, { 180, 0x24, 0x00}, {200, 0x44, 0x00},
    {210, 0x06, 0x00}, { 240, 0x26, 0x00}, {250, 0x46, 0x00},
    {270, 0x08, 0x00}, { 300, 0x28, 0x00}, {330, 0x08, 0x00},
    {360, 0x2A, 0x00}, { 400, 0x4A, 0x00}, {450, 0x0C, 0x00},
    {500, 0x2C, 0x00}, { 550, 0x0E, 0x00}, {600, 0x2E, 0x00},
    {650, 0x10, 0x00}, { 700, 0x30, 0x00}, {750, 0x12, 0x00},
    {800, 0x32, 0x00}, { 850, 0x14, 0x00}, {900, 0x34, 0x00},
    {950, 0x54, 0x00}, {1000, 0x74, 0x00}
};

#ifdef SYNOPSIS_GEN3_IF
/*
 * Basic IO read and write operations
 */
void gen3_if1_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data)
{
    iowrite32(data,dev->gen3_regbank1 + address);
}

u32 gen3_if1_read(struct snps_dphy *dev,unsigned long address)
{
    return ioread32(dev->gen3_regbank1 + address);
}


void gen3_if1_write_part(struct snps_dphy *dev, unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
    u32 mask = (1 << width) - 1;
    u32 temp = gen3_if1_read(dev, address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
    gen3_if1_write(dev,address,temp);
}

u32 gen3_if1_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width)
{
    return (gen3_if1_read(dev,address) >> shift) & ((1 << width) - 1);
}
/*++++++++++++++++++++++++++++++++++++++++++++++++++*/
void gen3_if2_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data)
{
    iowrite32(data,dev->gen3_regbank2 + address);
}

u32 gen3_if2_read(struct snps_dphy *dev,unsigned long address)
{
    return ioread32(dev->gen3_regbank2 + address);
}


void gen3_if2_write_part(struct snps_dphy *dev, unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
    u32 mask = (1 << width) - 1;
    u32 temp = gen3_if2_read(dev, address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
    gen3_if2_write(dev,address,temp);
}

u32 gen3_if2_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width)
{
    return (gen3_if2_read(dev,address) >> shift) & ((1 << width) - 1);
}
#else
void gen3_if1_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data)
{
}
u32 gen3_if1_read(struct snps_dphy *dev,unsigned long address)
{
    return 0;
}
void gen3_if1_write_part(struct snps_dphy *dev, unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
}
u32 gen3_if1_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width)
{
    return 0;
}
void gen3_if2_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data)
{
}
u32 gen3_if2_read(struct snps_dphy *dev,unsigned long address)
{
    return 0;
}
void gen3_if2_write_part(struct snps_dphy *dev, unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
}
u32 gen3_if2_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width)
{
    return 0;
}
#endif

void phy_write_part(struct snps_dphy *dev,  unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
    u32 mask = (1 << width) - 1;
    u32 temp = phy_read(dev, address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
    //TODO: ethan
    phy_write((unsigned int)dev,address,temp);
}

u32 phy_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width)
{
    return (phy_read(dev,address) >> shift) & ((1 << width) - 1);
}

void snps_dphy_reset(struct snps_dphy *dev)
{
    phy_write((unsigned int)dev, R_CSI2_DPHY_RSTZ,0);
    //mdelay(1);
    phy_write((unsigned int)dev, R_CSI2_DPHY_RSTZ,1);
}

void dphy1_test_clr(struct snps_dphy *dev)
{
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 1, PHY_TESTCLR, 1);
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, PHY_TESTCLR, 1);
}

void dphy2_test_clr(struct snps_dphy *dev)
{
    phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 1, PHY_TESTCLR, 1);
    phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 0, PHY_TESTCLR, 1);

}

void gen3_if1_clr(struct snps_dphy *dev)
{
    gen3_if1_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,TX_PHY);

    dphy1_test_clr(dev);

    gen3_if1_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,GLUELOGIC);

    dphy1_test_clr(dev);

    gen3_if1_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,RX_PHY);

    dphy1_test_clr(dev);

}

void gen3_if2_clr(struct snps_dphy *dev)
{
    gen3_if2_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if2_write(dev,DPHYGLUEIFTESTER,TX_PHY);

    dphy2_test_clr(dev);

    gen3_if2_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if2_write(dev,DPHYGLUEIFTESTER,GLUELOGIC);

    dphy2_test_clr(dev);

    gen3_if2_write(dev,DPHYGLUEIFTESTER,RESET);
    gen3_if2_write(dev,DPHYGLUEIFTESTER,RX_PHY);

    dphy2_test_clr(dev);

}
#ifndef LINUX
#define phy_get_drvdata(X)   X
#endif
int __set_phy_state(struct snps_dphy *state, unsigned int on);

int snps_dphy_power_on(struct phy *dphy)
{
    struct snps_dphy *dev = (struct snps_dphy *)phy_get_drvdata(dphy);// TODO: ethan
    return __set_phy_state(dev, 1);
}

int snps_dphy_power_off(struct phy *dphy)
{
    struct snps_dphy *dev = (struct snps_dphy *)phy_get_drvdata(dphy);// TODO: ethan

//#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
    return __set_phy_state(dev, 0);
//#endif
}

int snps_dphy_init(struct phy *dphy)
{
    struct snps_dphy *dev = (struct snps_dphy *)phy_get_drvdata(dphy);

    snps_dphy_reset(dev);

    phy_write_part(dev,R_CSI2_DPHY_SHUTDOWNZ, 0, 0, 1);

    return 0;
}

void snps_dphy_check_stopstate(struct snps_dphy *state)
{
    unsigned int stop_state, phy_rx;
    stop_state = phy_read(state, R_CSI2_DPHY_STOPSTATE);
    phy_rx = phy_read(state, R_CSI2_DPHY_RX);
    printf("phy_stop_state: 0x%x phy_rx: 0x%x\r\n", stop_state, phy_rx);
}

void snps_dphy_ctrl_write(unsigned int BA, int hsfregrange, int osc_freq_target)
{
    ///unsigned int pht_ctrl;// TODO: ethan
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
    //cfgclkfreqrange[5:0] = round[ (Fcfg_clk(MHz)-17)*4]
    pht_ctrl = ioread32(BA + 0);
    pht_ctrl = (pht_ctrl & 0xFFFFFF80)|hsfregrange;
    iowrite32(pht_ctrl, BA + 0);
#endif
}

void dw_mipi_csi2_dphy_reset(struct snps_dphy *dev)
{
#ifdef MIPI_CSI2_GUIDELINES
    phy_write((unsigned int)dev,R_CSI2_DPHY_SHUTDOWNZ,0);
#endif
    phy_write((unsigned int)dev,R_CSI2_DPHY_RSTZ,0);

    mdelay(100);
#ifdef MIPI_CSI2_GUIDELINES
    phy_write((unsigned int)dev,R_CSI2_DPHY_SHUTDOWNZ,1);
#endif
    phy_write((unsigned int)dev,R_CSI2_DPHY_RSTZ,1);
}
