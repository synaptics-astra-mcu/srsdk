/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/*
* Synopsys MIPI D-PHY GEN 3 driver
*
* Copyright (C) 2015 Synopsys
* Author: Ramiro Oliveira <roliveir@synopsys.com>
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License version 2 as
* published by the Free Software Foundation.
*/

#if 1//def DPHY_GEN3

#include "snps_dphy_csi2.h"
#include "dw_mipi_wrapper.h"
#include "imgp_util.h"

// TODO: ethan
#include "snps_dphy_wrap.h"
#include "missing_api.h"
extern void csi2_dphy_setphy_cfgclkoff(struct snps_dphy *dev, int off);
extern void csi2_dphy_stopstate_wait(struct snps_dphy *dev, u32 lanes);
extern void csi2_dphy_setphy_ppienableclk(struct snps_dphy *dev, int en);

#define phy_read(dev, addr) IMGP_ReadReg(dev->base_address + (addr))

#ifndef LINUX
#define PTR_ERR1(cond) (cond)?0:-1
#define IS_ERR(cond) (cond)?0:1
extern struct range_dphy range_gen3[65];
#endif
#define COMPATIBITLTY_MODE_WAIT_COUNT 0x2F00
static void phy_write_part(struct snps_dphy *dev,  unsigned long address,
        unsigned long data, unsigned char shift, unsigned char width)
{
    u32 mask = (1 << width) - 1;
    u32 temp = phy_read(dev, address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
//    address -=0x10;
//    phy_write(dev,address,temp);
    IMGP_WriteReg(NULL, (UINT32)dev->base_address+address, temp);
}

void snps_dphy_te_write(struct snps_dphy *dev,
        u8 address, u8 * data, u8 data_length)
{
    unsigned i = 0;

    if (data != 0){
    	phy_write((unsigned int)dev, R_CSI2_DPHY_TST_CTRL0, 0);
    	phy_write((unsigned int)dev, R_CSI2_DPHY_TST_CTRL1, 0);
    	 /* set TESTEN input high  */
    	phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 1, 16, 1);
        /* set the TESTCLK input high in preparation to latch in the desired
           test mode */
        phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 1, 1, 1);
        /* set the desired test code in the input 8-bit bus TESTDIN[7:0] */

        // TODO: ethan remove
        //phy_write((unsigned int)dev,R_CSI2_DPHY_TST_CTRL1, address);
        /* set TESTEN input high  */
        //phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 1, 16, 1);
        phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, address, 0, 8);
        /* drive the TESTCLK input low; the falling edge captures the chosen
           test code into the transceiver */
        phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, 1, 1);
        /* set TESTEN input low to disable further test mode code latching  */
        phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 0, 16, 1);
        /* start writing MSB first */
        for (i = data_length; i > 0; i--)
        {   /* set TESTDIN[7:0] to the desired test data appropriate to the
               chosen test mode */
            phy_write((unsigned int)dev,R_CSI2_DPHY_TST_CTRL1, data[i - 1]);
            /* pulse TESTCLK high to capture this test data into the macrocell;
               repeat these two steps as necessary */
            phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 1, 1, 1);

            phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, 1, 1);
        }

        if (dev->lanes != LANES_8)
            return;//Send codes for second DPHY

        /* set the TESTCLK input high in preparation to latch in the desired
           test mode */
        phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 1, 1, 1);
        /* set the desired test code in the input 8-bit bus TESTDIN[7:0] */

        phy_write((unsigned int)dev,R_CSI2_DPHY2_TST_CTRL1, address);
        /* set TESTEN input high  */
        phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL1, 1, 16, 1);
        /* drive the TESTCLK input low; the falling edge captures the chosen
           test code into the transceiver */
        phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 0, 1, 1);
        /* set TESTEN input low to disable further test mode code latching  */
        phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL1, 0, 16, 1);
        /* start writing MSB first */
        for (i = data_length; i > 0; i--)
        {   /* set TESTDIN[7:0] to the desired test data appropriate to the
               chosen test mode */
            phy_write((unsigned int)dev,R_CSI2_DPHY2_TST_CTRL1, data[i - 1]);
            /* pulse TESTCLK high to capture this test data into the macrocell;
               repeat these two steps as necessary */
            phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 1, 1, 1);
            phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL0, 0, 1, 1);
        }
    }
}

int snps_dphy_te_read(struct snps_dphy *dev, unsigned int addr)
{
    uint8_t ret;

    //phy_write_part(dev,R_CSI2_DPHY_SHUTDOWNZ, 0, 0, 1);
    //phy_write_part(dev,R_CSI2_DPHY_RSTZ, 0, 0, 1);

    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x00);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x02);

    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, 0, 1);
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 1, 16, 1);
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 1, 1, 1);

    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, addr,0,8);

    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, 1, 1);

    //phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 0x00,0,8);//bit [7] = 1 or 0
    phy_write_part(dev,R_CSI2_DPHY2_TST_CTRL1, 0, 16, 1);

    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 0x0, 0, 8);//bit [7] = 1 or 0

    ret = phy_read_part(dev,R_CSI2_DPHY_TST_CTRL1, 8, 8);

    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL1, 0, 16, 1);
    //phy_write_part(dev,R_CSI2_DPHY_RSTZ, 1, 0, 1);
    //phy_write_part(dev,R_CSI2_DPHY_SHUTDOWNZ, 1, 0, 1);

    return ret;
}

void gen3_if1_bringup(struct snps_dphy *dev,unsigned long freq)
{
    unsigned char data1[4];
    unsigned char data2[4];

    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x00);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x04);

    data1[0] = 0x1C;
    snps_dphy_te_write(dev,0x05, data1, 1);

    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x00);
    gen3_if1_write(dev,DPHYGLUEIFTESTER,0x02);

    if (freq == 2500){
        data1[0] = 0x01;
        data2[0] = 0xDD;

    }
    else{
        data1[0] = 0x03;
        data2[0] = 0x02;

    }
    //OSC_FREQ_TARGET_RX0
    snps_dphy_te_write(dev,0x4f, data1, 1);
    snps_dphy_te_write(dev,0x4e, data2, 1);
    //OSC_FREQ_TARGET_RX1
    snps_dphy_te_write(dev,0x5f, data1, 1);
    snps_dphy_te_write(dev,0x5e, data2, 1);
    //OSC_FREQ_TARGET_RX2
    snps_dphy_te_write(dev,0x8f, data1, 1);
    snps_dphy_te_write(dev,0x8e, data2, 1);
    //OSC_FREQ_TARGET_RX3
    snps_dphy_te_write(dev,0x9f, data1, 1);
    snps_dphy_te_write(dev,0x9e, data2, 1);
    //BG CHOP DISABLE
    data1[0] = 0x80;
    snps_dphy_te_write(dev,0x24, data1, 1);

    data1[0] = 0xC0;
    if (freq < 2000){
        //PON Enable RX0
        snps_dphy_te_write(dev,0x42, data1, 1);

    }
    if (freq < 1000){
        //PON Enable RX1
        snps_dphy_te_write(dev,0x52, data1, 1);
        //PON Enable RX2
        snps_dphy_te_write(dev,0x82, data1, 1);
        //PON Enable RX3
        snps_dphy_te_write(dev,0x92, data1, 1);

    }

}

void gen3_if2_bringup(struct snps_dphy *dev,unsigned long freq)
{
    unsigned char data1[4];
    unsigned char data2[4];

    gen3_if2_write(dev,DPHYGLUEIFTESTER,0x00);
    gen3_if2_write(dev,DPHYGLUEIFTESTER,0x04);

    data1[0] = 0x1C;
    snps_dphy_te_write(dev,0x05, data1, 1);

    gen3_if2_write(dev,DPHYGLUEIFTESTER,0x00);
    gen3_if2_write(dev,DPHYGLUEIFTESTER,0x02);

    if (freq == 2500){
        data1[0] = 0x01;
        data2[0] = 0xDD;

    }
    else{
        data1[0] = 0x03;
        data2[0] = 0x02;

    }
    //OSC_FREQ_TARGET_RX0
    snps_dphy_te_write(dev,0x4f, data1, 1);
    snps_dphy_te_write(dev,0x4e, data2, 1);
    //OSC_FREQ_TARGET_RX1
    snps_dphy_te_write(dev,0x5f, data1, 1);
    snps_dphy_te_write(dev,0x5e, data2, 1);
    //OSC_FREQ_TARGET_RX2
    snps_dphy_te_write(dev,0x8f, data1, 1);
    snps_dphy_te_write(dev,0x8e, data2, 1);
    //OSC_FREQ_TARGET_RX3
    snps_dphy_te_write(dev,0x9f, data1, 1);
    snps_dphy_te_write(dev,0x9e, data2, 1);
    //BG CHOP DISABLE
    data1[0] = 0x80;
    snps_dphy_te_write(dev,0x24, data1, 1);

    data1[0] = 0xC0;
    if (freq < 2000){
        //PON Enable RX0
        snps_dphy_te_write(dev,0x42, data1, 1);

    }
    if (freq < 1000){
        //PON Enable RX1
        snps_dphy_te_write(dev,0x52, data1, 1);
        //PON Enable RX2
        snps_dphy_te_write(dev,0x82, data1, 1);
        //PON Enable RX3
        snps_dphy_te_write(dev,0x92, data1, 1);

    }

}
void snps_dphy_testport_write(struct snps_dphy *dev, u8 addr, u8 data, u8 length)
{
    snps_dphy_te_write(dev, addr, &data, length);
}
int snps_dphy_configure(struct snps_dphy *dev)
{
    u32 input_freq = dev->dphy_freq;
    u32 lanes = dev->max_lanes;
    //unsigned char data[4]; /* maximum data for now are 4 bytes per test mode*/// TODO: ethan
    unsigned char range = 0; /* ranges iterator */
    unsigned char osc_freq_target_msb, osc_freq_target_lsb;
    unsigned int timeout = COMPATIBITLTY_MODE_WAIT_COUNT;
    unsigned int isDDlComplete1 = 0;
    unsigned int isDDlComplete2 = 0;
    unsigned int temp =0;
    unsigned int comp_mode = 0;
    unsigned int comp_state;
    int val;
    comp_mode = dev->comp_en;
    for (range = 0;
            (range < (sizeof(range_gen3)/sizeof(range_gen3[0]))-1) &&
            ((input_freq / 1000) > range_gen3[range].freq); range++)
    {
        ;
    }
    csi2_dphy_setphy_cfgclkoff(dev, 1); //switch off config clock

    phy_write_part(dev,R_CSI2_DPHY_RSTZ, 0, 0, 1);
    phy_write_part(dev,R_CSI2_DPHY_SHUTDOWNZ, 0, 0, 1);

    /*phy test clear*/
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 1, 0, 1);
    //FIXME: delay 15ns
    phy_write_part(dev,R_CSI2_DPHY_TST_CTRL0, 0, 0, 1);

    /*program hsfreqrange*/
    snps_dphy_testport_write(dev,0x1, 0x20, 1);
    snps_dphy_testport_write(dev,0x2, range_gen3[range].hsfregrange, 1);
    csi2_dphy_sethsfreqrange(dev, range_gen3[range].hsfregrange);

    snps_dphy_testport_write(dev, 0xe5, 1, 1);
    snps_dphy_testport_write(dev, 0xe4, 0x10, 1);

    /*0x1AB = 6*/
    snps_dphy_testport_write(dev, 0x0, 0x1, 1);
    snps_dphy_testport_write(dev, 0xAB, 0x6, 1);

    /*0x1AC = 1*/
    snps_dphy_testport_write(dev, 0x0, 0x1, 1);
    snps_dphy_testport_write(dev, 0xAC, 0x4B, 1);

    snps_dphy_testport_write(dev, 0x0, 0, 1);
    /*deskew_numedges_rw[7:0] = 0x43*/
    if((comp_mode) || (input_freq/1000) > 1500)
        snps_dphy_testport_write(dev, 0xA, 0x43, 1);
    else
        snps_dphy_testport_write(dev, 0x8, 0x38, 1);/*deskew_polarity_rw signal[bit 5] = 1*/

    /*rxclk_rxhs_pull_long_channel_if_rw signal (bit 7) = 1*/
    snps_dphy_testport_write(dev, 0x0, 0x3, 1);
    snps_dphy_testport_write(dev, 0x7, 0x80, 1);

    snps_dphy_testport_write(dev, 0x0, 0x0, 1);
    if((input_freq/1000) > 1500){
        /*config 0xe2, 0xe3 ; (d460,  for 2.5G)*/
        osc_freq_target_lsb = range_gen3[range].osc_freq_target & 0xFF;
        osc_freq_target_msb = (range_gen3[range].osc_freq_target>>8) & 0xF;
        snps_dphy_testport_write(dev, 0xe2, osc_freq_target_lsb, 1);
        snps_dphy_testport_write(dev, 0xe3, osc_freq_target_msb, 1);
        val = snps_dphy_te_read(dev, 0xe4);
        val |= 0x1;
        snps_dphy_testport_write(dev, 0xe4, val, 1);
    }else{
        /*rx0_rxhs_ddl_tune_ovr_en_rw (bit 5) to 1'b1 and set
          rx0_rxhs_ddl_tune_ovr_rw[4:0] (bits 4:0) to 5'b11111;*/
        snps_dphy_testport_write(dev, 0x0, 0x6, 1);
        snps_dphy_testport_write(dev, 0x7, 0x3F, 1);
        snps_dphy_testport_write(dev, 0x0, 0x8, 1);
        snps_dphy_testport_write(dev, 0x7, 0x3F, 1);
        snps_dphy_testport_write(dev, 0x0, 0xA, 1);
        snps_dphy_testport_write(dev, 0x7, 0x3F, 1);
        snps_dphy_testport_write(dev, 0x0, 0xC, 1);
        snps_dphy_testport_write(dev, 0x7, 0x3F, 1);
    }
    snps_dphy_testport_write(dev, 0x0, 0, 1);
    /*deskew_numedges_rw[7:0] = 0x43*/
    if((input_freq/1000) > 1500)
        snps_dphy_testport_write(dev, 0xA, 0x43, 1);
    else
        snps_dphy_testport_write(dev, 0x8, 0x38, 1);  /*deskew_polarity_rw signal[bit 5] = 1*/

    snps_dphy_testport_write(dev, 0x0, 0x0, 1);

    /*set cfgclk = 25MHz, (25-17) * 4*/
    csi2_dphy_setclkfreqrange(dev, 0x20);


    csi2_dphy_setphy_cfgclkoff(dev, 0); //switch on config clock
    csi2_dphy_basedir (dev, 0x1);

    csi2_dphy_forcerxmode(dev, 0x3);
    csi2_dphy_setphy_ppienableclk(dev, 1);

    /*Compatibility mode*/
    if (comp_mode) {
        do {
            snps_dphy_testport_write(dev, 0x0, 0x5, 1);
            isDDlComplete1 = snps_dphy_te_read(dev, 0xe0);
           snps_dphy_testport_write(dev, 0x0, 0x7, 1);
            isDDlComplete2 = snps_dphy_te_read(dev, 0xe0);
            if(timeout)
                timeout = timeout - 1;
            else
                break;
        } while (!((isDDlComplete1 & (1<<2)) || (isDDlComplete2 & (1<<2))));

        if(!timeout) {
        	LOG_DEBUG(LOG_MOD_CSI, "compatibility_mode_wait timeout\n");
        }
        /* Enable Compatibility Mode - Start */
        snps_dphy_testport_write(dev, 0x0, 0, 1);
        temp = snps_dphy_te_read(dev, 0xe0);
        temp |= (1 << 7);
        snps_dphy_testport_write(dev, 0x0, 0, 1);
        snps_dphy_testport_write(dev, 0xe0, temp, 1);
        snps_dphy_testport_write(dev, 0x0, 0, 1);
        temp = snps_dphy_te_read(dev, 0xe1);
        temp |= (1 << 0);
        snps_dphy_testport_write(dev, 0x0, 0, 1);
        snps_dphy_testport_write(dev, 0xe1, temp, 1);
        LOG_DEBUG(LOG_MOD_CSI, "compatibility_mode enabled\n");
        /* Enable Compatibility Mode - End */
    }
    phy_write_part(dev,R_CSI2_DPHY_SHUTDOWNZ, 1, 0, 1);
    phy_write_part(dev,R_CSI2_DPHY_RSTZ, 1, 0, 1);

    //Check stop state clock and data before releasing rxmode
    csi2_dphy_stopstate_wait(dev, lanes);

    csi2_dphy_forcerxmode(dev, 0x0); //Sujata to be enabled on ASIC

    //csi2_dphy_skewcalib_wait(dev);
    return 0;
}

void snps_dphy_seteq(struct snps_dphy *dev, int eq)
{
    uint8_t data, addr;
    // Lane0
    addr = (EQ_REG_LANE0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE0 & 0xff;
    data = snps_dphy_te_read(dev, addr);

    data = (data & ~0x7) | eq;
    addr = (EQ_REG_LANE0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE0 & 0xff;
    snps_dphy_te_write(dev, addr, &data,1);
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Lane0 EQ = 0x%x\n", data);

    // Lane1
    addr = (EQ_REG_LANE1 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE1 & 0xff;
    data = snps_dphy_te_read(dev, addr);

    data = (data & ~0x7) | eq;
    addr = (EQ_REG_LANE1 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE1 & 0xff;
    snps_dphy_te_write(dev, addr, &data, 1);
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Lane1 EQ = 0x%x\n", data);
}

static void print_register_for_debug(struct snps_dphy *dev)
{
    uint8_t data, addr;

    LOG_DEBUG(LOG_MOD_CSI, "EC Register Dump - START\n");

    LOG_DEBUG(LOG_MOD_CSI, "Compatibility Mode Register Dump: \n");

    addr = 0x0;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = 0xe0;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = 0xe1;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = 0xe2;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = 0xe3;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = 0xe4;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    vTaskDelay(100);
    LOG_DEBUG(LOG_MOD_CSI, "Equalizer Settings Register Dump: \n");
    addr = (EQ_REG_LANE0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE0 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = (EQ_REG_LANE1 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = EQ_REG_LANE1 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    vTaskDelay(100);
    LOG_DEBUG(LOG_MOD_CSI, "Termination Settings Register Dump: \n");
    addr = (RX_TERM_CLK >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_CLK & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    addr = (RX_TERM_LANE0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_LANE0 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    addr = (RX_TERM_LANE1 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_LANE1 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);
    vTaskDelay(100);

    LOG_DEBUG(LOG_MOD_CSI, "DPHY Settings Register Dump: \n");

    addr = (RX_LANE0_DDL_0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_LANE0_DDL_0 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    addr = (RX_LANE0_DDL_5 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_LANE0_DDL_5 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    addr = (RX_LANE1_DDL_0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_LANE1_DDL_0 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    addr = (RX_LANE1_DDL_5 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_LANE1_DDL_5 & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    addr = (RX_STARTUP_OVR >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_STARTUP_OVR & 0xff;
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Reg[0x%x] : Value[0x%x] \n", addr, data);

    LOG_DEBUG(LOG_MOD_CSI, "EC Register Dump - END\n");
}

void snps_dphy_set_termination(struct snps_dphy *dev, int term)
{
    uint8_t data=0, addr;

    // Clk
    data = term;
    addr = (RX_TERM_CLK >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_CLK & 0xff;
    snps_dphy_te_write(dev, addr, &data,1);
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Termination Clock = 0x%x\n", data);

    // Lane0
    data = term;
    addr = (RX_TERM_LANE0 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_LANE0 & 0xff;
    snps_dphy_te_write(dev, addr, &data,1);
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Termination Lane0 = 0x%x\n", data);

    // Lane1
    data = term;
    addr = (RX_TERM_LANE1 >> 8) & 0xf;
    snps_dphy_te_write(dev, MSB_OFFSET, &addr, 1);
    addr = RX_TERM_LANE1 & 0xff;
    snps_dphy_te_write(dev, addr, &data, 1);
    data = snps_dphy_te_read(dev, addr);
    LOG_DEBUG(LOG_MOD_CSI, "Termination Lane1 = 0x%x\n", data);

    //print_register_for_debug(dev);
}

#ifdef LINUX
static struct phy *snps_dphy_xlate(struct device *dev,
        struct of_phandle_args *args)
{
    struct snps_dphy *state = dev_get_drvdata(dev);

    return state->phy;
}
#endif

int __set_phy_state(struct snps_dphy *state, unsigned int on)
{
    //spin_lock(&state->slock);
    if (on){
        snps_dphy_configure(state);
    }
    else {
        phy_write_part(state,R_CSI2_DPHY_SHUTDOWNZ, 0, 0, 1);
        phy_write_part(state,R_CSI2_DPHY_TST_CTRL0, 0, 1, 1);

        if (state->lanes == LANES_8)
            phy_write_part(state,R_CSI2_DPHY2_TST_CTRL0, 0, 1, 1);
    }
    //spin_unlock(&state->slock);
    return 0;
}
#ifdef LINUX
static struct phy_ops snps_dphy_ops = {
    .init       = snps_dphy_init,
    .power_on   = snps_dphy_power_on,
    .power_off  = snps_dphy_power_off,
    .owner      = THIS_MODULE,
};

static ssize_t lanes_store(struct device *dev,struct device_attribute *attr,const char *buf, size_t count)
{
    char *endp;
    unsigned long lanes;

    struct platform_device *pdev = to_platform_device(dev);
    struct snps_dphy *state = platform_get_drvdata(pdev);

    lanes = simple_strtoul(buf, &endp, 16);

    if (state->max_lanes == 4)
        return count;

    if (lanes == LANES_8)
        pr_info("8 L\n");
    else if (lanes == LANES_4)
        pr_info("4 L\n");
    else return count;

    state->lanes = lanes;

    return count;

}

static ssize_t lanes_show(struct device *dev,struct device_attribute *attr, char *buf)
{
    struct platform_device *pdev = to_platform_device(dev);
    struct snps_dphy *state = platform_get_drvdata(pdev);
    char buffer[10];

    snprintf (buffer, 10, "Lanes %d\n",state->lanes);

    return strlcpy(buf,buffer,PAGE_SIZE);
}

static DEVICE_ATTR(phy_config, S_IWUSR | S_IRUGO,
        lanes_show, lanes_store);

static int snps_dphy_probe(struct platform_device *pdev)
{
    struct snps_dphy *state;
    struct device *dev = &pdev->dev;
    struct resource *res;
    struct phy_provider *phy_provider;
    struct phy *dphy;

    state = devm_kzalloc(dev, sizeof(*state), GFP_KERNEL);
    if (!state)
        return -ENOMEM;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);

    state->base_address = devm_ioremap(dev, res->start,resource_size(res));
    if (IS_ERR(state->base_address)){
        dev_err(dev, "error requesting base address\n");
        return PTR_ERR(state->base_address);
    }

    res = platform_get_resource(pdev, IORESOURCE_MEM, 1);

    state->gen3_regbank1 = devm_ioremap_resource(dev, res);
    if (IS_ERR(state->gen3_regbank1)){
        dev_err(dev, "error requesting gen 3 regbank 1 address\n");
        return PTR_ERR(state->gen3_regbank1);
    }

    if (of_property_read_u32(dev->of_node, "dphy-frequency", &state->dphy_freq)) {
        dev_err(dev, "failed to find dphy frequency\n");
        return -EINVAL;
    }

    if (of_property_read_u32(dev->of_node, "max-lanes", &state->max_lanes)) {
        dev_err(dev, "failed to find max lanes\n");
        return -EINVAL;
    }

    if (state->max_lanes == 4)
        state->lanes = LANES_4;
    else{
        state->lanes = LANES_8;

        res = platform_get_resource(pdev, IORESOURCE_MEM, 2);
        state->gen3_regbank2 = devm_ioremap(dev, res->start,resource_size(res));
        if (IS_ERR(state->gen3_regbank2)){
            dev_err(dev, "error requesting gen 3 regbank 2 address\n");
            return PTR_ERR(state->gen3_regbank1);
        }
    }

    dev_set_drvdata(dev, state);
    spin_lock_init(&state->slock);

    //dphy = devm_phy_create(dev,&snps_dphy_ops, NULL);
    dphy = devm_phy_create(dev, NULL,&snps_dphy_ops, NULL);
    if (IS_ERR(dphy)) {
        dev_err(dev, "failed to create PHY \n");
        return PTR_ERR(dphy);
    }

    state->phy = dphy;
    phy_set_drvdata(dphy, state);


    phy_provider = devm_of_phy_provider_register(dev,
            snps_dphy_xlate);
    if (IS_ERR(phy_provider)){
        dev_err(dev, "error getting phy provider\n");
        return PTR_ERR(phy_provider);
    }

    dev_info(dev, "DPHY GEN 3 Created\n");

    device_create_file(&pdev->dev, &dev_attr_phy_config);

    return 0;
}

static const struct of_device_id snps_dphy_gen3_of_match[] = {
    { .compatible = "snps,dphy-gen3" },
    { },
};
MODULE_DEVICE_TABLE(of, snps_dphy_gen3_of_match);

static struct platform_driver snps_dphy_gen3_driver = {
    .probe  = snps_dphy_probe,
    .driver = {
        .of_match_table = snps_dphy_gen3_of_match,
        .name  = "snps-dphy-gen3",
        .owner = THIS_MODULE,
    }
};
module_platform_driver(snps_dphy_gen3_driver);
MODULE_DESCRIPTION("SNPS MIPI CSI-2 Gen 3 PHY driver");
MODULE_AUTHOR("Ramiro Oliveira <roliveir@synopsys.com>");
MODULE_LICENSE("GPL v2");

#else
extern mipi_csi_fmt_info g_csi_info[DW_MIPI_DEV_MAX];
extern mipi_csi_wrapper mipi_gbl_info[DW_MIPI_DEV_MAX];
int snps_dphy_probe(struct snps_dphy *state, int index)
{
    state->base_address = (void *)mipi_gbl_info[index].dphy_base;
    state->phyctrl_base = mipi_gbl_info[index].phyctrl_base;
    state->phyate_base = mipi_gbl_info[index].phyate_base;
    if (IS_ERR(state->base_address)){
        printf("Error requesting base address\n");
        return PTR_ERR1(state->base_address);
    }
    state->dphy_freq = g_csi_info[index].dphy_freq; //80Mbps default
    if(!state->dphy_freq)
        state->dphy_freq = 80000;
    state->ref_clk = 25000;
    state->max_lanes = g_csi_info[index].num_lanes;
    if (state->max_lanes == 4)
        state->lanes = LANES_4;
    else
        state->lanes = LANES_8;
    return 0;
}
#endif
#endif
