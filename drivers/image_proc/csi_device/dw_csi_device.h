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

#ifndef _DW_CSI_DEVICE_H_
#define _DW_CSI_DEVICE_H_

#define SECURE_REG_BASE 1

#ifdef SECURE_REG_BASE
#define IMG_CSI_DEV_REG_BASE MEMMAP_CSI2_DEV_REG_BASE
#else
#define IMG_CSI_DEV_REG_BASE (MEMMAP_CSI2_DEV_REG_BASE - 0x10000000)
#endif
//*********************** General Control Register Address *********************
/* This register contains the version of the CSI2 device controller. */
#define CSI2_DEVICE_VERSION_OS  0x0000
/* CSI-2 device controller reset. */
#define CSI2_DEVICE_CSI2_RESETN_OS  0x0004
//******************* Interrupt Related Register Address ***********************
/* Interrupt Main Status. */
#define CSI2_DEVICE_INT_ST_MAIN_OS  0x0100
/* Video pattern generator related errors.*/
#define CSI2_DEVICE_INT_ST_VPG_OS   0x0104
/* IDI interface related errors.*/
#define CSI2_DEVICE_INT_ST_IDI_OS   0x0108
/* FIFO Memory related errors.*/
#define CSI2_DEVICE_INT_ST_IPI_OS   0x010c
/**/
#define CSI2_DEVICE_INT_ST_PHY_OS   0x0110
/* Mask int_st_vpg.*/
#define CSI2_DEVICE_INT_MASK_VPG_OS 0x0160
/* Force int_st_vpg.*/
#define CSI2_DEVICE_INT_FORCE_VPG_OS    0x0164
/* Mask int_st_idi.*/
#define CSI2_DEVICE_INT_MASK_IDI_OS 0x0168
/* Force int_st_idi.*/
#define CSI2_DEVICE_INT_FORCE_IDI_OS    0x016c
/* Mask int_st_mem.*/
#define CSI2_DEVICE_INT_MASK_IPI_OS 0x0170
/* Force int_st_mem.*/
#define CSI2_DEVICE_INT_FORCE_IPI_OS    0x0174
/* Mask int_st_phy.*/
#define CSI2_DEVICE_INT_MASK_PHY_OS 0x0178
/**/
#define CSI2_DEVICE_INT_FORCE_PHY_OS    0x017c
/* This register contains the enable signal of video pattern generator.*/
#define CSI2_DEVICE_VPG_EN_OS   0x0200
/* This register contains the status of video pattern generator.*/
#define CSI2_DEVICE_VPG_ACTIVE_OS   0x0204
/* Test Mode Configuration of video pattern generator*/
#define CSI2_DEVICE_VPG_MODE_CFG_OS 0x0208
/* This register indicates the packet configuration of video pattern generator.*/
#define CSI2_DEVICE_VPG_PKT_CFG_OS  0x020c
/* Test packet size.*/
#define CSI2_DEVICE_VPG_PKT_SIZE_OS 0x0210
/* Horizontal Synchronism ActiveHSA time.*/
#define CSI2_DEVICE_VPG_HSA_TIME_OS 0x0214
/* Horizontal Back PorchHBP time.*/
#define CSI2_DEVICE_VPG_HBP_TIME_OS 0x0218
/* Overall time for each video line.*/
#define CSI2_DEVICE_VPG_HLINE_TIME_OS   0x021c
/* Vertical Synchronism ActiveVSA period.*/
#define CSI2_DEVICE_VPG_VSA_LINES_OS    0x0220
/* Vertical Back PorchVBP period.*/
#define CSI2_DEVICE_VPG_VBP_LINES_OS    0x0224
/* Vertical Front PorchVFP period.*/
#define CSI2_DEVICE_VPG_VFP_LINES_OS    0x0228
/* Vertical resolution of video pattern.*/
#define CSI2_DEVICE_VPG_ACT_LINES_OS    0x022c
/* Maximum Frame Number.*/
#define CSI2_DEVICE_VPG_MAX_FRAME_NUM_OS    0x0230
/* Start Line Number.*/
#define CSI2_DEVICE_VPG_START_LINE_NUM_OS   0x0234
/* Step Line Number.*/
#define CSI2_DEVICE_VPG_STEP_LINE_NUM_OS    0x0238
//****************** PHY Related Register Address *****************************
/* This register controls resets and the PLL of the D-PHY */
#define CSI2_DEVICE_PHY_INIT_CTRL_OS    0x0300
/* This register configures the number of active lanes.*/
#define CSI2_DEVICE_PHY_IF_CFG_OS   0x0304
/* This register configures the possibility for
    * using non continuous clock in the clock lane */
#define CSI2_DEVICE_PHY_TXREQCLKHS_CON_OS   0x0308
/* This register configures entering and leaving ULPS in the D-PHY.*/
#define CSI2_DEVICE_PHY_ULPS_CTRL_OS    0x030c
/* This register configures the factor for internal
    * dividers to divide lanebyteclk for timeout...*/
#define CSI2_DEVICE_CLKMGR_CFG_OS   0x0310
/* This register configures the pins that activate triggers in the D-PHY.*/
#define CSI2_DEVICE_PHY_TX_TRIGGERS_OS  0x0314
/* This register configures the calibration of D-PHY.*/
#define CSI2_DEVICE_PHY_CAL_OS  0x0318
/**/
#define CSI2_DEVICE_TO_CNT_CFG_OS   0x031c
/**/
#define CSI2_DEVICE_PHY_MODE_OS     0x0320
/* This register contains information about the status of the D-PHY.*/
#define CSI2_DEVICE_PHY_STATUS_ALL_OS   0x0334
/* This register controls clock and clear
    * pins of the D-PHY0 vendor specific interface.*/
#define CSI2_DEVICE_PHY0_TEST_CTRL0_OS  0x0338
/* This register controls data and enable
    * pins of the D-PHY0 vendor specific interface.*/
#define CSI2_DEVICE_PHY0_TEST_CTRL1_OS  0x033c
/* This register controls clock and clear
    * pins of the D-PHY0 vendor specific interface.*/
#define CSI2_DEVICE_PHY1_TEST_CTRL0_OS  0x0340
/* This register controls data and enable
    * pins of the D-PHY0 vendor specific interface.*/
#define CSI2_DEVICE_PHY1_TEST_CTRL1_OS  0x0344
/**/
#define CSI2_DEVICE_IPI_PKT_CFG_OS  0x0600
/**/
#define CSI2_DEVICE_IPI_PIXELS_OS   0x0604
/**/
#define CSI2_DEVICE_IPI_MAX_FRAME_NUM_OS    0x0608
/**/
#define CSI2_DEVICE_IPI_START_LINE_NUM_OS   0x060c
/**/
#define CSI2_DEVICE_IPI_STEP_LINE_NUM_OS    0x0610
/**/
#define CSI2_DEVICE_IPI_LINES_OS    0x0614
/**/
#define CSI2_DEVICE_IPI_DATA_SEND_START 0x0618

#define CSI2_DEVICE_IPI1_OFFSET             0x0000
#define CSI2_DEVICE_IPI2_OFFSET             0x0080
#define CSI2_DEVICE_IPI3_OFFSET             0x00c0
#define CSI2_DEVICE_IPI4_OFFSET             0x0100

typedef enum {
    IPI_STORE_FORWARD_MODE = 0,
    IPI_CUT_THROUGH_MODE   = 1,
    IPI_BACK_PRESSURE_MODE = 2,
    IPI_RESERVED_MODE
}IPI_MODE1; // TODO: ethan
typedef enum {
    IPI_FRAME_NUM_ZERO_MODE = 0,
    IPI_FRAME_NUM_INC1_MODE = 1
}IPI_FRAME_NUM_MODE;

typedef enum {
    IPI_LINE_NUM0_MODE = 0,
    IPI_LINE_NUM_INC1_MODE = 1,
    IPI_LINE_NUM_INC_ARBTRY_MODE = 2,
    IPI_LINE_NUM_RESERVED = 3
}IPI_LINE_NUM_MODE;

typedef struct {
    //required
    unsigned char dt;  //data_type
    unsigned char vc;
    IPI_LINE_NUM_MODE line_num_mode;
    IPI_FRAME_NUM_MODE frame_num_mode;
    IPI_MODE1 mode; // // ethan

    //optional
    unsigned char hsync_pkt_en; //1: Transmit line synchronization packets
    unsigned int max_frame_num; //For IPI_FRAME_NUM_INC1_MODE
    unsigned int start_line_num; //IPI_LINE_NUM_INC_ARBTRY_MODE
    unsigned int step_line_num;  //IPI_LINE_NUM_INC_ARBTRY_MODE
    unsigned int data_send_start; //cut through mode

    unsigned int frame_blanking; //min 0
    unsigned char fb_insert_en;
    unsigned char vact_insert_en;

    unsigned int hsa;
    unsigned int hbp;  //hsa + hbp >= 2*CSI2_DEVICE_DFLT_F_SYNC_TYPE  in byteclk cycles
    unsigned int hfp;

    //required
    unsigned int hactive; //pkt_size
    unsigned int vsa;   //min 1
    unsigned int vbp;   //min 1
    unsigned int vfp;   //min 1
    unsigned int vactive; //min 1

    unsigned char active; //IPI parameters configured or not
}dw_csi_ipi_config;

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
}dw_csi_config;

#define MAX_IPI_INSTANCE  4
struct dw_csi_device {
    unsigned int base_address;

    unsigned char lanes;  //max 2
    unsigned int datarate; //in Mbps
    unsigned char continuous_clock_mode;
    dw_csi_ipi_config data[MAX_IPI_INSTANCE];
    unsigned int phy_rstz;
};

//TODO: ethan added
void csi2_writel(unsigned long address, unsigned long value);

#endif
