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

#ifndef _DW_MIPI_WRAPPER_H_
#define _DW_MIPI_WRAPPER_H_
#include "dw_mipi_csi.h"

#define  DW_MIPI_DEV_MAX  2

#define EQ_REG_LANE0  	0x509
#define EQ_REG_LANE1  	0x709
#define RX_TERM_CLK   	0x302
#define RX_TERM_LANE0 	0x502
#define RX_TERM_LANE1 	0x702

#define RX_LANE0_DDL_0  0x5e0
#define RX_LANE0_DDL_5  0x5e5
#define RX_LANE1_DDL_0  0x7e0
#define RX_LANE1_DDL_5 	0x7e5
#define RX_STARTUP_OVR 	0xe5

#define MSB_OFFSET 	0x0

typedef struct
{
    unsigned int csi2_base;
    unsigned int dphy_base;
    unsigned int phyctrl_base;
    unsigned int phyate_base;
    unsigned int irq_num;
}mipi_csi_wrapper;

typedef struct
{
    int code; //8/10/12/14/16
    int width;
    int height;
    int num_lanes;
    unsigned int dphy_freq; //in KHz
    int timing; //0 - camera timing, 1 - controller timing
    int interface; //0 - 48-bit interface, 1 - 16-bit interface
    int virt_ch; //virtual channel 0 - 3
    int auto_flush; //auto flush on/off 0 - 1
    int comp_en;
}mipi_csi_fmt_info;

void dw_mipi_csi_ate_dump(int index);
int  dw_mipi_csi_status(int index);
void dw_mipi_csi_dphy_reset(int index);
void dw_mipi_csi_host_reset(int index);
void dw_mipi_csi_host_wakeup(int index);
void dw_mipi_csi_power_on(int index, int on);
void dw_mipi_csi_init(int index);
void dw_mipi_csi_set_info(int index, int fmt, int width, int height, int lanes, int dphy_freq);
void dw_mipi_csi_set_dphy_param(int index, int comp_en);
void csi_dphy_seteq(int index, int eq);
void csi_dphy_set_termination(int index, int term);

#endif
