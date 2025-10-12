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

/*
 * devapp.h
 *
 * MIPI CSI-2 Device tool main
 * 
 * author: Luís Oliveira 
 * email: lolivei@synopsys.com
 *
 * Copyright (C) 2015, 2016 Synopsys, Inc. (www.synopsys.com)
 *
 *
 */

#ifndef DEVAPP_H
#define DEVAPP_H

//#include <sys/types.h>
#include <stdio.h>
//#include "csi2_dev.h"

#define MSK(n,m) ~(~0 << m) << n    /*	00..0 11..1 00..0
						k      m     n  -> k can be set by 
						the integer type */
#define SET(a,b,x) \
             (b==0) ? (a &= ~(((~b) & 0x1) << x)) : (a |= ((b & 0x1) << x))

/* Define to disable the bit masking */
#define UNMASK_VPG_ERROR 
#define UNMASK_IDI_ERROR
#define UNMASK_IPI_ERROR
#define UNMASK_PHY_ERROR

#define  G118_GLUEIFTESTER   0
#define  IDLYCFG_EN          0
#define  ODLYCFG_EN          0
#define  DPHY_EN             0

/* Enable the Configuration File option, this allows te system to read 
 * a .cfg file that loads configuration variables */
#define CFG_FILE ON
#define DEFAULT_FILE "default.ini"

/* Define maximum number of tries to execute self check on fundamental 
 * status bits */
#define MAX_NUM_TRIES 20

/* Define if Interruption polling is active */
#define INT_POLL_OFF

/* Implementation specific parameters */
#define DELAY 1
#define DEFAULT_BYTE_CLOCK 432000
#define AUTOFREQRANGE OFF
#define PLL_LOCK OFF

struct SIM_VAR 
{
	/* Used to correct the M,N,P output */
	int correction;               
	/* Used to turn ON/OFF ULPM */
	uint8_t ulps_on;    
	/* Used to turn ON/OFF IDI */
	uint8_t idi_on;     
	/* USed to turn ON/OFF IPI */
	uint8_t ipi_on;    
	/* HS Frequency in HEX */
	uint32_t hs_freq;  
	/* HS Bit Rate in Mbps */
	uint32_t mbps;     
	/* Min HS Freq range */
	float min_range;    
	/* Max HS Freq range */
	float max_range;    
	/* HS Freq Range difference */
	int delta;     
	/* Not important, Reference CLK period, just prints to the screen */
	unsigned int refclk_period;  
	/* Not important, Config CLK period, just prints to the screen */
	unsigned int cfg_clk_period; 
	/* Not important, IDI CLK period, just prints to the screen */
	unsigned int idi_clk_period;
	/* Not important, PCLK period, just prints to the screen */
	unsigned int pclk_period;  
};

struct CFG_VAR 
{
	/* Data Type string */
	char * type;
	/* Data Type Hex */
	uint8_t dt;
	/* Virtual Channel selection */
	uint8_t virtual_channel;
	/* Image direction */
	uint8_t direction;
	/* Horizontal Synch Paclet Enable/Disable */
	uint8_t hsync_packet_en;
	/* Clock Mode: Continuous ON/OFF */
	uint8_t clock_mode;  
	/* VPG frame numbering mode */
	uint16_t  vpg_frame_num_mode; 
	/* VPG line numbering mode */
	uint16_t  vpg_line_num_mode;  
	/* IPI frame numbering mode */
	uint16_t  ipi_frame_num_mode; 
	uint16_t  ipi_line_num_mode;  
	uint16_t  ipi_data_send_start;
	uint8_t   ipi_mode;
	uint32_t  ipi_lines;
	/* VPG mode ON/OFF */  
	uint8_t   vpg_mode;  
	/* Packet Size : Horizontal resolution: The number of pixels in a 
	 * single video pattern packet */
	uint32_t  pkt_size;  
	/* Horizontal Sync Active : The configuration of horizontal 
	 * synchronism active */
	uint16_t  hsa_time;  
	/* Horizontal Back Porch : The configuration of horizontal back porch */   
	uint16_t  hbp_time;  
	/* Vertical Sync Active : The vertical synchronism active period 
	 * measured */
	uint16_t  vsa_lines;  
	/* Vertical Back Porch  : The vertical back porch period measured in 
	 * number of Lines */    
	uint16_t  vbp_lines; 
	/* Vertical Front Porch : The vertical front porch period measured in 
	 * number of Lines */
	uint16_t  vfp_lines; 
	/* Vertical Active Lines : The vertical active period measured in number 
	 * of horizontal lines. */
	uint16_t  vactive_lines;   
	/* Horizontal Line Time : The size of total line time(HSA+HBP+HACT+HFP)*/
	uint16_t  hline_time;  
};

struct PHY_VAR 
{
	/* PHY Gen selector (0:1:2) */
	int phygen;     
	/* Maximum Lane number */
	int max_lane_num;   
	/* Active Lanes */
	uint8_t lanes;      
	/* Active output frequency */
	uint32_t output_freq;  
	/* Active input frequency */
	uint32_t input_freq;  
	/* Reference Frequency */
	uint32_t reference_freq;  
	/* vcorange */
	uint16_t vco_range;      
	/* (M) */
	uint32_t loop_divider;   
	/* icpctrl */ 
	uint16_t cp_current;       
	/* lpfctrl */
	uint16_t lpf_resistor;    
	/* (N) */
	uint32_t input_divider;  
	/* (P) */ 
	uint8_t output_divider;  
	uint8_t ready_dly;
	uint8_t PCLK_FREQ; 
	uint8_t IDI_CLK_FREQ;
	uint8_t CFG_CLK_FREQ;
	uint8_t REF_CLK_FREQ;
	uint16_t DPHY_DIV_UPPER_LIMIT;
	uint16_t DPHY_DIV_LOWER_LIMIT;
	uint8_t MIN_OUTPUT_FREQ;             
	/* phy clk and data lanes HS2LP LP2HS cycles */
	float Tclk_phy;
	unsigned int phy_clk_lp2hs;
	unsigned int phy_clk_hs2lp;
	unsigned int phy_data_lp2hs;
	unsigned int phy_data_hs2lp;
	unsigned int stop_to_rqst;   
	unsigned int rqst_to_prep; 
	unsigned int prep_to_hzero; 
	unsigned int hzero_to_hsyc;
	unsigned int hsyc_to_hdata;    
	unsigned int hdata_to_htrail;     
	unsigned int htrail_to_hstop;
	unsigned int lp_to_hs;    
	unsigned int hs_to_lp;
	unsigned int phy_rdy_time;
	unsigned int payload_bits; 
	unsigned int phystopstate_latency;
	unsigned int hline_intv_cycles;
	unsigned int idi_lp_cycles;
	unsigned int idi_sp_cycles;
	unsigned int phy_lp_cycles;
	unsigned int phy_sp_cycles;
	float Tclk_idi;
};

typedef struct {
    unsigned int pkt_size;
    unsigned int hsa_time;
    unsigned int hbp_time;
    unsigned int hfp_time;
    unsigned int vsa_lines;
    unsigned int vbp_lines;
    unsigned int vfp_lines;
    unsigned int vactive_lines;
    unsigned int lanes;
    unsigned int ulps_on;
    unsigned int mbps;
    int pat_sel;
    int hsync;
    int vc;
    int dt;
    const char *dn;
    int f_num;
    int l_num;
    int clk_mode;

    // [phycfg]
    int   phy_gen;

} configuration;

#ifdef CSI2_DEVICE_IDI_IF
   int	idi_clk;    // IDI clk
#endif

#ifdef CSI2_DEVICE_IPI_IF  
  int	ipi_clk;    // IPI clk
#endif

struct range_dphy_gen2  
{
      int default_mbps; 
      uint8_t vco_range;
      uint8_t icpctrl;
      uint8_t lpfctrl;
};
struct range_dphy_gen2 range_gen_2[43] =
{     
	{  80, 0x00, 0x01, 0x02}, 
	{  90, 0x00, 0x01, 0x02}, 
	{ 100, 0x00, 0x01, 0x02},
	{ 110, 0x00, 0x01, 0x01}, 
	{ 120, 0x00, 0x01, 0x01}, 
	{ 130, 0x00, 0x01, 0x01},
	{ 140, 0x00, 0x01, 0x01}, 
	{ 150, 0x00, 0x09, 0x02}, 
	{ 160, 0x00, 0x09, 0x02},
	{ 170, 0x00, 0x09, 0x02}, 
	{ 180, 0x00, 0x09, 0x02}, 
	{ 200, 0x01, 0x02, 0x02},
	{ 205, 0x01, 0x02, 0x02},
	{ 220, 0x01, 0x02, 0x02}, 
	{ 235, 0x01, 0x02, 0x02}, 
	{ 250, 0x01, 0x09, 0x04},
	{ 275, 0x01, 0x09, 0x04}, 
	{ 300, 0x02, 0x01, 0x01}, 
	{ 325, 0x02, 0x01, 0x01},
	{ 350, 0x02, 0x01, 0x01}, 
	{ 400, 0x02, 0x06, 0x04}, 
	{ 450, 0x02, 0x06, 0x04},
	{ 500, 0x03, 0x06, 0x08}, 
	{ 550, 0x03, 0x06, 0x08}, 
	{ 600, 0x03, 0x06, 0x04},
	{ 650, 0x03, 0x06, 0x04}, 
	{ 700, 0x04, 0x06, 0x04}, 
	{ 750, 0x04, 0x06, 0x04},
	{ 800, 0x04, 0x06, 0x04}, 
	{ 850, 0x04, 0x06, 0x04}, 
	{ 900, 0x05, 0x0B, 0x10},
	{ 950, 0x05, 0x0B, 0x10}, 
	{1000, 0x05, 0x0B, 0x10}, 
	{1050, 0x05, 0x0B, 0x10},
	{1100, 0x06, 0x0B, 0x08}, 
	{1150, 0x06, 0x0B, 0x08}, 
	{1200, 0x06, 0x0B, 0x08},
	{1250, 0x06, 0x0B, 0x08}, 
	{1300, 0x07, 0x0B, 0x08}, 
	{1350, 0x07, 0x0B, 0x08},
	{1400, 0x07, 0x0B, 0x08}, 
	{1450, 0x07, 0x0B, 0x08}, 
	{1500, 0x07, 0x0B, 0x08}};
struct range_dphy_gen2 range_gen22[53] =
{     
	{  80, 0x00, 0x00, 0x00}, 
	{  90, 0x00, 0x00, 0x00}, 
	{ 100, 0x00, 0x00, 0x00},
	{ 110, 0x00, 0x00, 0x00}, 
	{ 120, 0x00, 0x00, 0x00}, 
	{ 130, 0x00, 0x00, 0x00},
	{ 140, 0x00, 0x00, 0x00}, 
	{ 150, 0x00, 0x00, 0x00}, 
	{ 160, 0x00, 0x00, 0x00},
	{ 170, 0x00, 0x00, 0x00}, 
	{ 180, 0x00, 0x00, 0x00}, 
	{ 200, 0x00, 0x00, 0x00},
	{ 205, 0x00, 0x00, 0x00},
	{ 220, 0x00, 0x00, 0x00}, 
	{ 235, 0x00, 0x00, 0x00}, 
	{ 250, 0x00, 0x00, 0x00},
	{ 275, 0x00, 0x00, 0x00}, 
	{ 300, 0x00, 0x00, 0x00}, 
	{ 325, 0x00, 0x00, 0x00},
	{ 350, 0x00, 0x00, 0x00}, 
	{ 400, 0x00, 0x00, 0x00}, 
	{ 450, 0x00, 0x00, 0x00},
	{ 500, 0x00, 0x07, 0x10}, 
	{ 550, 0x00, 0x07, 0x10}, 
	{ 600, 0x00, 0x07, 0x10},
	{ 650, 0x00, 0x07, 0x10}, 
	{ 700, 0x01, 0x05, 0x04}, 
	{ 750, 0x01, 0x05, 0x04},
	{ 800, 0x01, 0x05, 0x04}, 
	{ 850, 0x01, 0x05, 0x04}, 
	{ 900, 0x01, 0x05, 0x04},
	{ 950, 0x01, 0x05, 0x04}, 
	{1000, 0x02, 0x05, 0x04}, 
	{1050, 0x02, 0x05, 0x04},
	{1100, 0x02, 0x05, 0x04}, 
	{1150, 0x02, 0x05, 0x04}, 
	{1200, 0x02, 0x05, 0x04},
	{1250, 0x02, 0x05, 0x04}, 
	{1300, 0x02, 0x05, 0x04}, 
	{1350, 0x02, 0x06, 0x08},
	{1400, 0x03, 0x06, 0x08}, 
	{1450, 0x03, 0x06, 0x08}, 
	{1500, 0x03, 0x06, 0x08},
	{1550, 0x03, 0x06, 0x08},
	{1600, 0x03, 0x06, 0x08}, 
	{1650, 0x03, 0x06, 0x08}, 
	{1700, 0x03, 0x06, 0x08},
	{1750, 0x03, 0x06, 0x08}, 
	{1800, 0x03, 0x06, 0x08}, 
	{1850, 0x03, 0x06, 0x08},
	{1900, 0x03, 0x06, 0x08}, 
	{1950, 0x03, 0x06, 0x08}, 
	{2000, 0x03, 0x06, 0x08}};
struct range_dphy_gen3
{
	int default_mbps;	/* upper margin of frequency range */
	uint8_t hs_freq; 	/* hsfreqrange */
	uint8_t vco_range;	 /* vcorange */
	uint8_t ready_dly;	 /* ready delay */
};      
struct range_dphy_gen3 range_gen3_118[63] = 
{
	{  80, 0x00, 0x37, 0x0},
	{  90, 0x10, 0x2F, 0x0},
	{ 100, 0x20, 0x2F, 0x0},
	{ 110, 0x30, 0x27, 0x0},
	{ 120, 0x01, 0x27, 0x0},
	{ 130, 0x11, 0x27, 0x0},
	{ 140, 0x21, 0x27, 0x0},
	{ 150, 0x31, 0x27, 0x0},
	{ 160, 0x02, 0x27, 0x0},
	{ 170, 0x12, 0x1F, 0x0},
	{ 180, 0x22, 0x1F, 0x0},
	{ 190, 0x32, 0x1F, 0x0},
	{ 205, 0x03, 0x1F, 0x0},
	{ 220, 0x13, 0x17, 0x0},
	{ 235, 0x23, 0x17, 0x0},
	{ 250, 0x33, 0x17, 0x0},
	{ 275, 0x04, 0x17, 0x0},
	{ 300, 0x14, 0x17, 0x0},
	{ 325, 0x25, 0x17, 0x0},
	{ 350, 0x35, 0x0F, 0x0},
	{ 400, 0x05, 0x0F, 0x0},
	{ 450, 0x16, 0x07, 0x0},
	{ 500, 0x26, 0x07, 0x0},
	{ 550, 0x37, 0x07, 0x0},
	{ 600, 0x07, 0x07, 0x1},
	{ 650, 0x18, 0x07, 0x1},
	{ 700, 0x28, 0x03, 0x1},
	{ 750, 0x39, 0x03, 0x1},
	{ 800, 0x09, 0x03, 0x1},
	{ 850, 0x19, 0x03, 0x1},
	{ 900, 0x29, 0x03, 0x1},
	{ 950, 0x3A, 0x03, 0x1},
	{1000, 0x0A, 0x03, 0x1},
	{1050, 0x1A, 0x03, 0x1},
	{1100, 0x2A, 0x03, 0x1},
	{1150, 0x3B, 0x01, 0x2},
	{1200, 0x0B, 0x01, 0x2},
	{1250, 0x1B, 0x01, 0x2},
	{1300, 0x2B, 0x01, 0x2},
	{1350, 0x3C, 0x01, 0x2},
	{1400, 0x0C, 0x01, 0x2},
	{1450, 0x1C, 0x01, 0x2},
	{1500, 0x2C, 0x01, 0x2},
	{1550, 0x3D, 0x01, 0x2},
	{1600, 0x0D, 0x01, 0x3},
	{1650, 0x1D, 0x01, 0x3},
	{1700, 0x2E, 0x01, 0x3},
	{1750, 0x3E, 0x01, 0x3},
	{1800, 0x0E, 0x01, 0x3}, 
	{1850, 0x1E, 0x01, 0x3},
	{1900, 0x2F, 0x01, 0x3},
	{1950, 0x3F, 0x01, 0x3},
	{2000, 0x0F, 0x00, 0x3},
	{2050, 0x40, 0x00, 0x3},
	{2100, 0x41, 0x00, 0x3},
	{2150, 0x42, 0x00, 0x3},
	{2200, 0x43, 0x00, 0x3},
	{2250, 0x44, 0x00, 0x3},
	{2300, 0x45, 0x00, 0x3},
	{2350, 0x46, 0x00, 0x3},
	{2400, 0x47, 0x00, 0x3},
	{2450, 0x48, 0x00, 0x3},
	{2500, 0x49, 0x00, 0x3}
};
struct range_dphy_gen3 range_gen_3[63] = 
{
	{  80, 0x00, 0x37, 0x0},
	{  90, 0x10, 0x2F, 0x0},
	{ 100, 0x20, 0x2F, 0x0},
	{ 110, 0x30, 0x27, 0x0},
	{ 120, 0x01, 0x27, 0x0},
	{ 130, 0x11, 0x27, 0x0},
	{ 140, 0x21, 0x27, 0x0},
	{ 150, 0x31, 0x27, 0x0},
	{ 160, 0x02, 0x27, 0x0},
	{ 170, 0x12, 0x1F, 0x0},
	{ 180, 0x22, 0x1F, 0x0},
	{ 190, 0x32, 0x1F, 0x0},
	{ 205, 0x03, 0x1F, 0x0},
	{ 220, 0x13, 0x17, 0x0},
	{ 235, 0x23, 0x17, 0x0},
	{ 250, 0x33, 0x17, 0x0},
	{ 275, 0x04, 0x17, 0x0},
	{ 300, 0x14, 0x17, 0x0},
	{ 325, 0x25, 0x17, 0x0},
	{ 350, 0x35, 0x0F, 0x0},
	{ 400, 0x05, 0x0F, 0x0},
	{ 450, 0x16, 0x07, 0x0},
	{ 500, 0x26, 0x07, 0x0},
	{ 550, 0x37, 0x07, 0x0},
	{ 600, 0x07, 0x07, 0x1},
	{ 650, 0x18, 0x07, 0x1},
	{ 700, 0x28, 0x03, 0x1},
	{ 750, 0x39, 0x03, 0x1},
	{ 800, 0x09, 0x03, 0x1},
	{ 850, 0x19, 0x03, 0x1},
	{ 900, 0x29, 0x03, 0x1},
	{ 950, 0x3A, 0x03, 0x1},
	{1000, 0x0A, 0x03, 0x1},
	{1050, 0x1A, 0x03, 0x1},
	{1100, 0x2A, 0x03, 0x1},
	{1150, 0x3B, 0x01, 0x2},
	{1200, 0x0B, 0x01, 0x2},
	{1250, 0x1B, 0x01, 0x2},
	{1300, 0x2B, 0x01, 0x2},
	{1350, 0x3C, 0x01, 0x2},
	{1400, 0x0C, 0x01, 0x2},
	{1450, 0x1C, 0x01, 0x2},
	{1500, 0x2C, 0x01, 0x2},
	{1550, 0x3D, 0x01, 0x2},
	{1600, 0x0D, 0x01, 0x3},
	{1650, 0x1D, 0x01, 0x3},
	{1700, 0x2E, 0x01, 0x3},
	{1750, 0x3E, 0x01, 0x3},
	{1800, 0x0E, 0x01, 0x3}, 
	{1850, 0x1E, 0x01, 0x3},
	{1900, 0x2F, 0x01, 0x3},
	{1950, 0x3F, 0x01, 0x3},
	{2000, 0x0F, 0x00, 0x3},
	{2050, 0x40, 0x00, 0x3},
	{2100, 0x41, 0x00, 0x3},
	{2150, 0x42, 0x00, 0x3},
	{2200, 0x43, 0x00, 0x3},
	{2250, 0x44, 0x00, 0x3},
	{2300, 0x45, 0x00, 0x3},
	{2350, 0x46, 0x00, 0x3},
	{2400, 0x47, 0x00, 0x3},
	{2450, 0x48, 0x00, 0x3},
	{2500, 0x49, 0x00, 0x3}
};
/* Timing settings per D-PHY GEN */
struct timing_gen 
{
	uint16_t	mbps;
	uint8_t 	hex;
	uint16_t 	phy_clk_lp2hs;
	uint8_t  	phy_clk_hs2lp;
	uint8_t  	phy_data_lp2hs;
	uint8_t  	phy_data_hs2lp;
};
struct timing_gen timing_gen2[40] =
{     
	{80  ,0x00,32, 20, 26,13},
	{90  ,0x10,35, 23, 28,14},
	{100 ,0x20,32, 22, 26,13},
	{110 ,0x01,31, 20, 27,13},
	{130 ,0x11,33, 22, 26,14},
	{140 ,0x21,33, 21, 26,14},
	{150 ,0x02,32, 20, 27,13},
	{170 ,0x12,36, 23, 30,15},
	{180 ,0x22,40, 22, 33,15},
	{200 ,0x03,40, 22, 33,15},
	{220 ,0x13,44, 24, 36,16},
	{240 ,0x23,48, 24, 38,17},
	{250 ,0x04,48, 24, 38,17},
	{270 ,0x14,50, 27, 41,18},
	{300 ,0x05,56, 28, 45,18},
	{330 ,0x15,59, 28, 48,19},
	{360 ,0x25,61, 30, 50,20},
	{400 ,0x06,67, 31, 55,21},
	{450 ,0x16,73, 31, 59,22},
	{500 ,0x07,79, 36, 63,24},
	{550 ,0x17,83, 37, 68,25},
	{600 ,0x08,90, 38, 73,27},
	{650 ,0x18,95, 40, 77,28},
	{700 ,0x09,102,40, 84,28},
	{750 ,0x19,106,42, 87,30},
	{800 ,0x29,113,44, 93,31},
	{850 ,0x39,118,47, 98,32},
	{900 ,0x0A,124,47,102,34},
	{950 ,0x1A,130,49,107,35},
	{1000,0x2A,135,51,111,37},
	{1050,0x3A,139,51,114,38},
	{1100,0x0B,146,54,120,40},
	{1150,0x1B,153,57,125,41},
	{1200,0x2B,158,58,130,42},
	{1250,0x3B,163,58,135,44},
	{1300,0x0C,168,60,140,45},
	{1350,0x1C,172,64,144,47},
	{1400,0x2C,176,65,148,48},
	{1450,0x3C,181,66,153,50},
	{1500,0x3C,181,66,153,50}};
struct timing_gen timing_gen22[53] =
{    
	{80  ,0x00, 22,17, 19,12},
	{90  ,0x10, 23,17, 19,12},
	{100 ,0x20, 25,17, 20,12},
	{110 ,0x30, 27,18, 21,13},
	{120 ,0x01, 29,19, 22,13},
	{130 ,0x11, 31,19, 23,13},
	{140 ,0x21, 33,20, 24,13},
	{150 ,0x31, 35,21, 25,14},
	{160 ,0x02, 37,21, 27,14},
	{170 ,0x12, 39,21, 29,15},
	{180 ,0x22, 42,21, 31,15},
	{190 ,0x32, 44,22, 33,15},
	{205 ,0x03, 46,24, 35,16},
	{220 ,0x13, 48,26, 37,17},
	{235 ,0x23, 50,28, 39,18},
	{250 ,0x33, 52,31, 41,19},
	{275 ,0x04, 52,31, 41,19},
	{300 ,0x14, 54,34, 44,21},
	{325 ,0x05, 59,34, 48,21},
	{350 ,0x15, 63,35, 51,22},
	{400 ,0x25, 65,36, 52,22},
	{450 ,0x06, 71,37, 59,24},
	{500 ,0x16, 78,38, 63,25},
	{550 ,0x07, 84,42, 67,27},
	{600 ,0x17, 89,43, 74,28},
	{650 ,0x08, 96,45, 78,29},
	{700 ,0x18,101,46, 82,31},
	{750 ,0x09,107,46, 88,31},
	{800 ,0x19,113,48, 93,33},
	{850 ,0x29,119,51, 98,34},
	{900 ,0x39,124,53,103,35},
	{950 ,0x0A,130,54,107,37},
	{1000,0x1A,136,55,112,38},
	{1050,0x2A,142,57,117,40},
	{1100,0x3A,146,58,121,41},
	{1150,0x0B,154,62,127,42},
	{1200,0x1B,159,63,131,44},
	{1250,0x2B,164,64,135,45},
	{1300,0x3B,170,66,142,47},
	{1350,0x0C,174,67,146,48},
	{1400,0x1C,178,70,150,49},
	{1450,0x2C,184,72,156,51},
	{1500,0x3C,188,73,161,52},
	{1550,0x0D,193,74,165,53},
	{1600,0x1D,200,74,171,53},
	{1650,0x2D,205,75,175,54},
	{1700,0x0E,210,76,180,55},
	{1750,0x1E,217,76,186,55},
	{1800,0x2E,222,77,190,56},
	{1850,0x3E,228,79,196,57},
	{1900,0x0F,231,79,199,57},
	{1950,0x1F,233,81,201,58},
	{2000,0x2F,235,81,202,58}};					
struct timing_gen timing_gen3_118[63] =
{    
	{80  ,0x00,21 ,17, 15,10},
	{90  ,0x10,23 ,17, 16,10},
	{100 ,0x20,22 ,17, 16,10},
	{110 ,0x30,25 ,18, 17,11},
	{120 ,0x01,26 ,20, 18,11},
	{130 ,0x11,27 ,19, 19,11},
	{140 ,0x21,27 ,19, 19,11},
	{150 ,0x31,28 ,20, 20,12},
	{160 ,0x02,30 ,21, 22,13},
	{170 ,0x12,30 ,21, 23,13},
	{180 ,0x22,31 ,21, 23,13},
	{190 ,0x32,32 ,22, 24,13},
	{205 ,0x03,35 ,22, 25,13},
	{220 ,0x13,37 ,26, 27,15},
	{235 ,0x23,38 ,28, 27,16},
	{250 ,0x33,41 ,29, 30,17},
	{275 ,0x04,43 ,29, 32,18},
	{300 ,0x14,45 ,32, 35,19},
	{325 ,0x25,48 ,33, 36,18},
	{350 ,0x35,51 ,35, 40,20},
	{400 ,0x05,59 ,37, 44,21},
	{450 ,0x16,65 ,40, 49,23},
	{500 ,0x26,71 ,41, 54,24},
	{550 ,0x37,77 ,44, 57,26},
	{600 ,0x07,82 ,46, 64,27},
	{650 ,0x18,87 ,48, 67,28},
	{700 ,0x28,94 ,52, 71,29},
	{750 ,0x39,99 ,52, 75,31},
	{800 ,0x09,105,55, 82,32},
	{850 ,0x19,110,58, 85,32},
	{900 ,0x29,115,58, 88,35},
	{950 ,0x3A,120,62, 93,36},
	{1000,0x0A,128,63, 99,38},
	{1050,0x1A,132,65,102,38},
	{1100,0x2A,138,67,106,39},
	{1150,0x3B,146,69,112,42},
	{1200,0x0B,151,71,117,43},
	{1250,0x1B,153,74,120,45},
	{1300,0x2B,160,73,124,46},
	{1350,0x3C,165,76,130,47},
	{1400,0x0C,172,78,134,49},
	{1450,0x1C,177,80,138,49},
	{1500,0x2C,183,81,143,52},
	{1550,0x3D,191,84,147,52},
	{1600,0x0D,194,85,152,52},
	{1650,0x1D,201,86,155,53},
	{1700,0x2E,208,88,161,53},
	{1750,0x3E,212,89,165,53},
	{1800,0x0E,220,90,171,54},
	{1850,0x1E,223,92,175,54},
	{1900,0x2F,231,91,180,55},
	{1950,0x3F,236,95,185,56},
	{2000,0x0F,243,97,190,56},
	{2050,0x40,248,99,194,58},
	{2100,0x41,252,100,199,59},
	{2150,0x42,259,102,204,61},
	{2200,0x43,266,105,210,62},
	{2250,0x44,269,109,213,63},
	{2300,0x45,272,109,217,65},
	{2350,0x46,281,112,225,66},
	{2400,0x47,283,115,226,66},
	{2450,0x48,282,115,226,67},
	{2500,0x49,281,118,227,67}};
/* Frequency range per D-PHY GEN */
struct freqrange_gen
{
  uint8_t hex;
  float min_range;
  float max_range;
  int   default_mbps;
};
struct freqrange_gen freqrange_gen2[39] =
{    
	 {0x00,  80,  89,  85},
	{0x10,  90,  99,  95},
	{0x20, 100, 109, 105},
	{0x01, 110, 129, 120},
	{0x11, 130, 139, 135},
	{0x21, 140, 149, 145},
	{0x02, 150, 169, 160},
	{0x12, 170, 179, 175},
	{0x22, 180, 199, 190},
	{0x03, 200, 219, 210},
	{0x13, 220, 239, 230},
	{0x23, 240, 249, 245},
	{0x04, 250, 269, 260},
	{0x14, 270, 299, 280},
	{0x05, 300, 329, 310},
	{0x15, 330, 359, 340},
	{0x25, 360, 399, 380},
	{0x06, 400, 449, 425},
	{0x16, 450, 499, 475},
	{0x07, 500, 549, 525},
	{0x17, 550, 599, 575},
	{0x08, 600, 649, 625},
	{0x18, 650, 699, 675},
	{0x09, 700, 749, 725},
	{0x19, 750, 799, 775},
	{0x29, 800, 849, 825},
	{0x39, 850, 899, 875},
	{0x0A, 900, 949, 925},
	{0x1A, 950, 999, 975},
	{0x2A,1000,1049,1025},
	{0x3A,1050,1099,1075},
	{0x0B,1100,1149,1125},
	{0x1B,1150,1199,1175},
	{0x2B,1200,1249,1225},
	{0x3B,1250,1299,1275},
	{0x0C,1300,1349,1325},
	{0x1C,1350,1399,1375},
	{0x2C,1400,1449,1425},
	{0x3C,1450,1500,1475}};
struct freqrange_gen freqrange_gen22[56] =
{    
	 {0x00,80     ,110.25 ,80  },
	{0x01,90.25  ,152.25 ,120 },
	{0x02,128.25 ,194.25 ,160 },
	{0x03,171    ,241.5  ,205 },
	{0x04,249.375,301.875,275 },
	{0x05,296.875,354.375,325 },
	{0x06,403.75 ,498.75 ,450 },
	{0x07,498.75 ,603.75 ,550 },
	{0x08,593.75 ,708.75 ,650 },
	{0x09,688.75 ,813.75 ,750 },
	{0x0A,878.75 ,1023.75,950 },
	{0x0B,1068.75,1233.75,1150},
	{0x0C,1258.75,1443.75,1350},
	{0x0D,1448.75,1653.75,1550},
	{0x0E,1591.25,1811.25,1700},
	{0x0F,1781.25,2000   ,1900},
	{0x10,80     ,120.75 ,90  },
	{0x11,99.75  ,162.75 ,130 },
	{0x12,137.75 ,204.75 ,170 },
	{0x13,185.25 ,257.25 ,220 },
	{0x14,273.125,328.125,300 },
	{0x15,320.625,393.75 ,350 },
	{0x16,451.25 ,551.25 ,500 },
	{0x17,546.25 ,656.25 ,600 },
	{0x18,641.25 ,761.25 ,700 },
	{0x19,736.25 ,866.25 ,800 },
	{0x1A,926.25 ,1076.25,1000},
	{0x1B,1116.25,1286.25,1200},
	{0x1C,1306.25,1496.25,1400},
	{0x1D,1496.25,1706.25,1600},
	{0x1E,1638.75,1863.75,1750},
	{0x1F,1828.75,2000   ,1950},
	{0x20,80     ,131.25 ,100 },
	{0x21,109.25 ,173.25 ,140 },
	{0x22,147.25 ,215.25 ,180 },
	{0x23,199.5  ,273    ,235 },
	{0x25,356.25 ,446.25 ,400 },
	{0x29,783.75 ,918.75 ,850 },
	{0x2A,973.75 ,1128.75,1050},
	{0x2B,1163.75,1338.75,1250},
	{0x2C,1353.75,1548.75,1450},
	{0x2D,1543.75,1758.75,1650},
	{0x2E,1686.25,1916.25,1800},
	{0x2F,1876.25,2000   ,2000},
	{0x30,80.75  ,141.75 ,110 },
	{0x31,118.75 ,183.75 ,150 },
	{0x32,156.75 ,225.75 ,190 },
	{0x33,237.5  ,275.625,250 },
	{0x39,831.25 ,971.25 ,900 },
	{0x3A,1021.25,1181.25,1100},
	{0x3B,1211.25,1391.25,1300},
	{0x3C,1401.25,1601.25,1500},
	{0x3E,1733.75,1968.75,1850},
	{0x0F,1781.25,2000   ,1900},
	{0x1F,1828.75,2000   ,1950},
	{0x2F,1876.25,2000   ,2000}};
struct freqrange_gen freqrange_gen3_118[63] =
{     
	{0x00,80      ,97.125, 80    },
	{0x10,80      ,107.62, 90   },
	{0x20,83.125  ,118.12, 100  },
	{0x30,92.625  ,128.62, 110  },
	{0x01,102.125 ,139.12, 120  },
	{0x11,111.625 ,149.62, 130  },
	{0x21,121.125 ,160.12, 140  },
	{0x31,130.625 ,170.62, 150  },
	{0x02,140.125 ,181.12, 160  },
	{0x12,149.625 ,191.62, 170  },
	{0x22,159.125 ,202.12, 180  },
	{0x32,168.625 ,212.62, 190  },
	{0x03,182.875 ,228.37, 205  },
	{0x13,197.125 ,244.12, 220  },
	{0x23,211.375 ,259.87, 235  },
	{0x33,225.625 ,275.62, 250  },
	{0x04,249.375 ,301.87, 275  },
	{0x14,273.125 ,328.12, 300  },
	{0x25,296.875 ,354.37, 325  },
	{0x35,320.625 ,380.62, 350  },
	{0x05,368.125 ,433.12, 400  },
	{0x16,415.625 ,485.62, 450  },
	{0x26,463.125 ,538.12, 500  },
	{0x37,510.625 ,590.62, 550  },
	{0x07,558.125 ,643.12, 600  },
	{0x18,605.625 ,695.62, 650  },
	{0x28,653.125 ,748.12, 700  },
	{0x39,700.625 ,800.62, 750  },
	{0x09,748.125 ,853.12, 800  },
	{0x19,795.625 ,905.62, 850  },
	{0x29,843.125 ,958.12, 900  },
	{0x3A,890.625 ,1010.6, 950 },
	{0x0A,938.125 ,1063.1,1000 },
	{0x1A,985.625 ,1115.6,1050 },
	{0x2A,1033.125,1168.1,1100 },
	{0x3B,1080.625,1220.6,1150 },
	{0x0B,1128.125,1273.1,1200 },
	{0x1B,1175.625,1325.6,1250 },
	{0x2B,1223.125,1378.1,1300 },
	{0x3C,1270.625,1430.6,1350 },
	{0x0C,1318.125,1483.1,1400 },
	{0x1C,1365.625,1535.6,1450 },
	{0x2C,1413.125,1588.1,1500 },
	{0x3D,1460.625,1640.6,1550 },
	{0x0D,1508.125,1693.1,1600 },
	{0x1D,1555.625,1745.6,1650 },
	{0x2E,1603.125,1798.1,1700 },
	{0x3E,1650.625,1850.6,1750 },
	{0x0E,1698.125,1903.1,1800 },
	{0x1E,1745.625,1955.6,1850 },
	{0x2F,1793.125,2008.1,1900 },
	{0x3F,1840.625,2060.6,1950 },
	{0x0F,1888.125,2113.1,2000 },
	{0x40,1935.625,2165.6,2050 },
	{0x41,1983.125,2218.1,2100 },
	{0x42,2030.625,2270.6,2150 },
	{0x43,2078.125,2323.1,2200 },
	{0x44,2125.625,2375.6,2250 },
	{0x45,2173.125,2428.1,2300 },
	{0x46,2220.625,2480.6,2350 },
	{0x47,2268.125,2500  ,2400 },
	{0x48,2315.625,2500  ,2450 },
	{0x49,2363.125,2500  ,2500 }};

char  guide[][1][100] = 
{ 
	{"TEST 1  --> width*height  RAW8  \
		 BER with line synchronization packet"},
	{"TEST 2  --> width*height  RAW8  \
		 BER without line synchronization packet"},
	{"TEST 3  --> width*height  RAW6  \
		 horizontal color bar with line synchronization packet "},
	{"TEST 4  --> width*height  RAW6  \
		 horizontal color bar without line synchronization packet"},
	{"TEST 5  --> width*height  RAW6  \
		 vertical color bar with line synchronization packet"},
	{"TEST 6  --> width*height  RAW6  \
		 vertical color bar without line synchronization packet"},
	{"TEST 7  --> width*height  RAW7  \
		 horizontal color bar with line synchronization packet"},
	{"TEST 8  --> width*height  RAW7  \
		 horizontal color bar without line synchronization packet"},
	{"TEST 9  --> width*height  RAW7  \
		 vertical color bar with line synchronization packet"},
	{"TEST 10 --> width*height  RAW7  \
		 vertical color bar without line synchronization packet"},
	{"TEST 11 --> width*height  RAW8  \
		 horizontal color bar with line synchronization packet"},
	{"TEST 12 --> width*height  RAW8  \
		 horizontal color bar without line synchronization packet"},
	{"TEST 13 --> width*height  RAW8  \
		 vertical color bar with line synchronization packet"},
	{"TEST 14 --> width*height  RAW8  \
		 vertical color bar without line synchronization packet"},
	{"TEST 15 --> width*height  RAW10 \
		 horizontal color bar with line synchronization packet"},
	{"TEST 16 --> width*height  RAW10 \
		 horizontal color bar without line synchronization packet"},
	{"TEST 17 --> width*height  RAW10 \
		 vertical color bar with line synchronization packet"},
	{"TEST 18 --> width*height  RAW10 \
		 vertical color bar without line synchronization packet"},
	{"TEST 19 --> width*height  RAW12 \
		 horizontal color bar with line synchronization packet"},
	{"TEST 20 --> width*height  RAW12 \
		 horizontal color bar without line synchronization packet"},
	{"TEST 21 --> width*height  RAW12 \
		 vertical color bar with line synchronization packet"},
	{"TEST 22 --> width*height  RAW12 \
		 vertical color bar without line synchronization packet"},
	{"TEST 23 --> width*height  RAW14 \
		 horizontal color bar with line synchronization packet "},
	{"TEST 24 --> width*height  RAW14 \
		 horizontal color bar without line synchronization packet"},
	{"TEST 25 --> width*height  RAW14 \
		 vertical color bar with line synchronization packet"},
	{"TEST 26 --> width*height  RAW14 \
		 vertical color bar without line synchronization packet"}};

/* Initialization */
void    app_begin(int);
/* Prints to user the help menu */
void    app_print_usage(void);
/* Prints to user the configuration */
void    app_print_cfg(int);
/* Loads configuration from file */
void    app_load_cfg(char *, int);
/* Dumps configuration from file*/
void    app_dump_cfg(char *);
/* Configures Stop/Wait Time and Active data Lanes.*/
void    dphy_lanes_cfg(int);
/* Shuts down D-PHY*/
void    dphy_shutdown(int);
/* Changes Reset bit*/
void    dphy_reset(int);
/* Changes Force PLL bit*/
void    dphy_force_pll(int);
/* Changes Enable Clk bit*/
void    dphy_enable_clk(int);
/* Configuration of the D-PHY*/
void    dphy_cfg(int);
/* PLL configuration */
void    dphy_pll_ctrl(int);
/* PLL Lock configuration*/
void    dphy_set_base_dir(int);
/* PLL Tx Byte CLK control*/
void    dphy_txbyteclk_ctrl(int,int);
/* Continuous clock ON/OFF*/
void    dphy_continuous_clock_test(int);
/* Writes test codes */
void    dphy_w_test_interface(uint8_t, uint8_t);
/* Reads test codes (not used) */
void    dphy_r_test_interface(uint8_t);
/* Resets/Restarts D-PHY */
void    dphy_restart(void);
/* Open D-PHY for configuration, sets nº of lanes and Clk cfg*/
void    dphy_clk_cfg(int);
/* Releases reset, reads PHY status*/
int     dphy_init(int);
/* Reads D-PHY max lane number*/
int     dphy_rd_max_lane(void);
/* Clear test code register*/
void    dphy_register_clear(void);
/* Sets clock for test code input*/
void    dphy_set_clock(uint8_t);
/* Sets address for test code input*/
void    dphy_register_address(uint8_t);
/* Writes test codes 16bits, 8 bits*/
void    dphy_w_test_interface_12b(uint16_t ,uint8_t);
/* Sets address for test code input 12bits*/
void    dphy_register_address_12b(uint16_t);
/* Sets mode for test code input*/
uint8_t dphy_set_testen(uint8_t);
/* Inputs data to test code*/
void    dphy_register_input_data(uint8_t);
/* Outputs data from test code*/
void    dphy_register_output_data(void);
/* Mipi D-PHY Gen 3 G118 Sequence */
void	 dphy_sequence(int);
/* IDI test begin*/
void    idi_test(int);
/* IPI test begin*/
void    ipi_test(int);
/* Timing config for VPG test*/
int     vpg_cfg_timing(int, int);
/* Enable VPG test*/
int     vpg_enable(int);
/* Disable VPG test*/
int     vpg_disable(void);
/* VPG test configuration*/
void    vpg_test(int);
/* Horizontal Line time calculation*/
uint32_t vpg_hline_cal(int, int, int, int, int);
/* Releases Controller from HARD reset*/
void    controller_release(void);
/* HARD Resets the Controller */
void    controller_reset(void);
/* Interruption polling */
void *  controller_interruption_poll(void *);
/* Interruption check*/
void    controller_interruption_status(void);
/* Sets output delays for HS data*/
void    set_odelay_for_datahs(unsigned int);
/* Sets input delays for HS ready signal*/
void    set_idelay_for_readys(unsigned int);
/* Last DPHY config, gets parameters from all the config: Sets output freq/delays/GEN type*/
void    dphy_get_param(int);
/* Starts ULPM test*/
int     dphy_ulps_test(int, int);
#ifdef SKEW
/* Configures Swek calibration*/
void    dphy_skew_calibraton(void);
#endif
#ifdef TRIGGERS
/* Not used, trigger test*/
void dphy_trigger_test(int);
#endif
/* Helper function for ini files parsing */
//static int inih(void* , const char* , const char* , const char* );
/* Dumper function for ini files */
//static int dumper(void* , const char* , const char* , const char* );
/* Typedef for prototype of handler function. */
typedef int (*ini_handler)(void* user, const char* section, const char* name, const char* value);
/* Typedef for prototype of fgets-style reader function. */
typedef char* (*ini_reader)(char* str, int num, void* stream);

#endif /* DEVAPP_H */
