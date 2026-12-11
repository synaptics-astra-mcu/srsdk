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

#include "mipi_misc_hal.h"
#include "snps_dphy_csi2.h"
#include "sr100_memmap.h"
#include "imgp_util.h"
#include "logger.h"

// Bitfield helpers
#define _bSETMASK_(b)                       ((b) < 32 ? (1U << ((b) & 31)) : 0U)
#define _NSETMASK_(msb, lsb)                (_bSETMASK_((msb) + 1) - _bSETMASK_(lsb))
#define _NCLRMASK_(msb, lsb)                (~_NSETMASK_(msb, lsb))
#define _BFGET_(r, msb, lsb)                (_NSETMASK_((msb) - (lsb), 0) & ((uint32_t)(r) >> (lsb)))
#define _BFSET_(r, msb, lsb, v)             do { (r) &= _NCLRMASK_(msb, lsb); (r) |= (_NSETMASK_(msb, lsb) & ((uint32_t)(v) << (lsb))); } while (0)

// GENH.PHYCTRL field setters used here
#define SET32GENH_PHYCTRL_cfgclkfreqrange(r32, v) _BFSET_(r32, 14, 7, v)
#define SET32GENH_PHYCTRL_hsfreqrange(r32, v)     _BFSET_(r32, 6, 0, v)
#define SET32GENH_PHYCTRL_cfg_clk_off(r32, v)     _BFSET_(r32, 17, 17, v)

// DPHYRX.PPI_CTRL field setter used here
#define SET32DPHYRX_PPI_CTRL_forcerxmode_N(r32, v) _BFSET_(r32, 24, 23, v)
#define SET32DPHYRX_PPI_CTRL_basedir_0(r32,v)      _BFSET_(r32, 0, 0,v)

// Types used in this file (minimal representation)
typedef union T32GENH_PHYCTRL {
    uint32_t u32;
} T32GENH_PHYCTRL;

typedef union T32DPHYRX_PPI_CTRL {
    uint32_t u32;
} T32DPHYRX_PPI_CTRL;

// DPHYRX.PPI_STATUS2 layout (only fields referenced here)
typedef union TDPHYRX_PPI_STATUS2 {
    uint32_t u32[1];
    struct {
        uint32_t rxdatahs_0                 : 8;  // [7:0]
        uint32_t rxdatahs_1                 : 8;  // [15:8]
        uint32_t uSTATUS2_rxskewcalhs       : 1;  // [16]
        uint32_t uSTATUS2_stopstateclk      : 1;  // [17]
        uint32_t uSTATUS2_rxulpsclknot      : 1;  // [18]
        uint32_t uSTATUS2_rxclkactivehs     : 1;  // [19]
        uint32_t uSTATUS2_stopstatedata_N   : 2;  // [21:20]
        uint32_t RSVDx22_b10                : 10; // [31:22]
    };
} TDPHYRX_PPI_STATUS2;


#define STOP_STATE_WAIT_COUNT  0x2F00
#define iowrite32( val, reg)    IMGP_WriteReg(NULL, reg, val)
#define ioread32(reg)           IMGP_ReadReg(reg)

enum ISP_PHY_REGS{
RA_ispPhyCtrl_CTRL = 0,
RA_ispPhyCtrl_PPI_CTRL = 0x24,
RA_ispPhy_PPI_STATUS0 = 0x28,
RA_ispPhy_PPI_STATUS1 = 0x2C,
RA_ispPhy_PPI_STATUS2 = 0x30,
};

void csi2_dphy_setclkfreqrange(struct snps_dphy *dev, int cfgclk)
{
    T32GENH_PHYCTRL ctrl;
    ctrl.u32 = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
    SET32GENH_PHYCTRL_cfgclkfreqrange(ctrl.u32, cfgclk);
    iowrite32(ctrl.u32, dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
}

void csi2_dphy_sethsfreqrange(struct snps_dphy *dev, int hsfreq)
{
    T32GENH_PHYCTRL ctrl;
    ctrl.u32 = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
    SET32GENH_PHYCTRL_hsfreqrange(ctrl.u32, hsfreq);
    iowrite32(ctrl.u32, dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
}

void csi2_dphy_basedir(struct snps_dphy *dev, int en)
{
    T32DPHYRX_PPI_CTRL ctrl;
    ctrl.u32 = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
    SET32DPHYRX_PPI_CTRL_basedir_0(ctrl.u32, en);
    iowrite32(ctrl.u32, dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
}

void csi2_dphy_forcerxmode(struct snps_dphy *dev, int rx)
{
    T32DPHYRX_PPI_CTRL ctrl;
    ctrl.u32 = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
    SET32DPHYRX_PPI_CTRL_forcerxmode_N(ctrl.u32, rx);
    iowrite32(ctrl.u32, dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
}

void csi2_dphy_setphy_cfgclkoff(struct snps_dphy *dev, int off)
{
    T32GENH_PHYCTRL ctrl;
    ctrl.u32 = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
    SET32GENH_PHYCTRL_cfg_clk_off(ctrl.u32, off);
    iowrite32(ctrl.u32, dev->phyctrl_base + RA_ispPhyCtrl_CTRL);
}

void csi2_dphy_setphy_ppienableclk(struct snps_dphy *dev, int en)
{
    uint32_t ctrl;
    ctrl = ioread32(dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
    SET_BIT(ctrl, en, 18, 1); // enableclk
    SET_BIT(ctrl, en, 25, 1); // enable_N_lane0
    SET_BIT(ctrl, en, 26, 1); // enable_N lane1
    iowrite32(ctrl, dev->phyctrl_base + RA_ispPhyCtrl_PPI_CTRL);
}

void csi2_dphy_stopstate_wait(struct snps_dphy *dev, unsigned int lanes)
{
     TDPHYRX_PPI_STATUS2 status;
    unsigned int timeout = STOP_STATE_WAIT_COUNT;//, rc = 0; // TODO: ethan
    unsigned int lane_mask = ((1<<lanes) - 1);
    LOG_DEBUG(LOG_MOD_CSI, "csi2_dphy_stopstate_wait start \n");
    do{
        status.u32[0] = ioread32(dev->phyate_base + RA_ispPhy_PPI_STATUS2);
        if(timeout)
            timeout = timeout - 1;
        else
            break;
    }while(!status.uSTATUS2_stopstateclk);
    //}while(!(status.u32[0] & 0x20000));//status0.uPPI_STATUS_rxskewcalhs);
    if(!timeout){
    	LOG_DEBUG(LOG_MOD_CSI, "state clock wait timeout:0x%x \n", status.u32[0]);
        //rc = 1;// TODO: ethan
    }
    timeout = STOP_STATE_WAIT_COUNT;
    do{
        status.u32[0] = ioread32(dev->phyate_base + RA_ispPhy_PPI_STATUS2);
        if(timeout)
            timeout = timeout - 1;
        else
            break;
    }while(!(status.uSTATUS2_stopstatedata_N & lane_mask));
    //}while(!(status.u32[0] & 0x300000));//status0.uPPI_STATUS_rxskewcalhs);
    if(!timeout){
        LOG_DEBUG(LOG_MOD_CSI,"state clock data timeout:0x%x \n", status.u32[0]);
        // rc = 1; // TODO: ethan
    }
    LOG_DEBUG(LOG_MOD_CSI,"base: 0x%x status: 0x%x \n", dev->phyate_base, status.u32[0]);

    // TODO: ethan remove
    //return 0;
    return;
}

void csi2_dphy_skewcalib_wait(struct snps_dphy *dev)
{
     TDPHYRX_PPI_STATUS2 status0;
    unsigned int timeout = 0xC7380000; // , rc = 0; // TODO: ethan

    do{
        status0.u32[0] = ioread32(dev->phyate_base + RA_ispPhy_PPI_STATUS2);
        if(timeout)
            timeout = timeout - 1;
        else
            break;
    }while(!(status0.uSTATUS2_rxskewcalhs));
    if(!timeout){
        LOG_DEBUG(LOG_MOD_CSI,"wait timeout:0x%x\n", (unsigned int)status0.u32); // TODO: ethan
        //rc = 1; // TODO: ethan
    }else{
        LOG_DEBUG(LOG_MOD_CSI,"deskew pattern received: 0x%x\n", (unsigned int)status0.u32);// TODO: ethan
    }
    return;
}

void csi2_dphy_setppictrl(int csi, int active,int multich)
{

}
