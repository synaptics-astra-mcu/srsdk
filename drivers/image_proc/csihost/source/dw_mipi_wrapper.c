/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/// @file dw_mipi_wrapper.c

#include "dw_mipi_wrapper.h"
#include "dw_mipi_csi.h"

#include "global.h"
#include "soc.h"
#include "gear1_cfg.h"
#include "lp_sense_registers.h"
#include  "sr100_memmap.h"

#include "missing_api.h"
#include "logger.h"

#define SECURE_REG_BASE 1

#ifdef SECURE_REG_BASE
#define MIPI_CSI0_BASE  (MEMMAP_LPS_CSI2_HOST_REG_BASE)
#define MIPI_CSI1_BASE  (MEMMAP_CSI2_HOST1_REG_BASE)
#else
#define MIPI_CSI0_BASE  (MEMMAP_LPS_CSI2_HOST_REG_BASE - 0x10000000)
#define MIPI_CSI1_BASE  (MEMMAP_CSI2_HOST1_REG_BASE - 0x10000000)
#endif

#define CSI2_BaseAddress 0x0
#define PHY_SHUTDOWNZ (CSI2_BaseAddress + 0x40)
#define MIPI_DPHY_BASE  PHY_SHUTDOWNZ /*Base address for PHY_SHUTDOWNZ*/


#if CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
	#define RA_IspFE_ph0  0x4000
	#define RA_IspFE_ph1  0x4000
	#define RA_IspFE_ph0Ate  0x4000
	#define RA_IspFE_ph1Ate  0x4000
#else
	#define RA_IspFE_ph0  0x4000
	#define RA_IspFE_ph1  0x4000
	#define MIPI_PHYATE0_BASE  0x0
	#define MIPI_PHYATE1_BASE  0x0
#endif // CONFIG_MODULE_IMAGEPROC_COMPILE_FIX

#define MIPI_PHYCTRL0_BASE (MIPI_CSI0_BASE + RA_IspFE_ph0)
#define MIPI_PHYCTRL1_BASE (MIPI_CSI1_BASE + RA_IspFE_ph1)

#define MIPI_PHYATE0_BASE  (MIPI_CSI0_BASE + RA_IspFE_ph0Ate)
#define MIPI_PHYATE1_BASE  (MIPI_CSI1_BASE + RA_IspFE_ph1Ate)

enum
{
    COLOR_FMT_BAYER8 = 0,
    COLOR_FMT_BAYER10,
    COLOR_FMT_BAYER12,
    COLOR_FMT_BAYER14,
    COLOR_FMT_BAYER16,
    COLOR_FMT_RGB565,
    COLOR_FMT_RGB888,
    COLOR_FMT_UYVY8,
    COLOR_FMT_UYVY10,
    COLOR_FMT_YUYV8,
    COLOR_FMT_YUYV10,
};

struct mipi_csi_dev g_mipi_csi_dev[DW_MIPI_DEV_MAX];

mipi_csi_wrapper mipi_gbl_info[DW_MIPI_DEV_MAX] =
{
  {MIPI_CSI0_BASE, (MIPI_CSI0_BASE + MIPI_DPHY_BASE), MIPI_PHYCTRL0_BASE, MIPI_PHYATE0_BASE,0x1},
  {MIPI_CSI1_BASE, (MIPI_CSI1_BASE + MIPI_DPHY_BASE), MIPI_PHYCTRL1_BASE, MIPI_PHYATE1_BASE,0x1},
};

mipi_csi_fmt_info g_csi_info[DW_MIPI_DEV_MAX] =
{
    //fmt_code, width, height, lanes, dphy_freq
    {V4L2_MBUS_FMT_SBGGR12_1X12, 480, 360, 4, 96000, 0, 1, 0, 1},
    {V4L2_MBUS_FMT_SBGGR12_1X12, 480, 360, 4, 96000, 0, 1, 0, 1},
};

int dw_mipi_irq_handler1();

/**
 * 
 * @param[in] index - 
 * @param[out] void
 */

void dw_mipi_csi_init(int index)
{
    // static int oti = 0; // TODO: ethan
    struct mipi_csi_dev *pcsi = NULL;
   // unsigned int addr, data;// TODO: ethan
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX // Register reset expected from Image pipeline */
    addr = MEMMAP_CHIP_CTRL_REG_BASE + RA_Gbl_perifStickyResetN;
    data = ioread32(addr);
    data = data | MSK32Gbl_perifStickyResetN_ispGRstn;
    iowrite32(data, addr);
#endif

    if(index >= DW_MIPI_DEV_MAX)
    {
        LOG_DEBUG(LOG_MOD_CSI,"Invalid device [%d] selected..!!! \n", index);
        return;
    }

   LOG_DEBUG(LOG_MOD_CSI,"mipi_csi_init[%d] \n", index);
    pcsi = &g_mipi_csi_dev[index];
    if (mipi_csi_probe(index, pcsi) >= 0) {
        LOG_DEBUG(LOG_MOD_CSI,"mipi_csi_init[%d] success \n", index);
    }
    else {
    	LOG_ERROR(LOG_MOD_CSI,"mipi_csi_init[%d] error \n", index);
    }
    //diag_GICSetHandle(MP_BERLIN_INTR_ID(IRQ_ispMipiIrq), dw_mipi_irq_handler1, IRQ_ispMipiIrq);
    //diag_GICSetInt(getMPid(), MP_BERLIN_INTR_ID(IRQ_ispMipiIrq), 1);
    return;
}

/**
 * 
 * @param[in] index -
 * @param[in] config -
 * @param[out] void
 */
void dw_mipi_get_configure(int index, void *config)
{
    struct mipi_csi_dev *pcsi = NULL;
    pcsi = &g_mipi_csi_dev[index];
#ifdef CSI_DEV
    dw_mipi_csi_get_configure(pcsi, config);
#endif
}

/**
 * 
 * @param[in] index -
 * @param[out] void
 */
void dw_mipi_dv_init_seq(int index)
{
    struct mipi_csi_dev *pcsi = NULL;
    pcsi = &g_mipi_csi_dev[index];

    if (g_csi_info[index].virt_ch & 0xFC)
        csi2_dphy_setppictrl(index, g_csi_info[index].width, 1);
    else
        csi2_dphy_setppictrl(index, g_csi_info[index].width, 0);
//    dw_mipi_csi2_dphy_reset(&g_mipi_csi_dev[index].phy);
    dw_mipi_csi2_host_reset(pcsi, 0);
    dw_mipi_csi2_dv_reset_seq(pcsi);
    dw_mipi_csi_set_ipi_fmt1(pcsi, g_csi_info[index].code);
    dw_mipi_csi_set_timings(pcsi,g_csi_info[index].width, g_csi_info[index].height, g_csi_info[index].dphy_freq);
    dw_mipi_csi_intr_enable(pcsi, 1);
    snps_dphy_param_config(g_mipi_csi_dev[index].phy.phy, g_csi_info[index].comp_en);
    snps_dphy_power_on((struct phy *)&g_mipi_csi_dev[index].phy);
    dw_mipi_csi_configure(pcsi);
    //snps_ate_enable(mipi_gbl_info[index].phyate_base);
    LOG_DEBUG(LOG_MOD_CSI,"mipi_dv_init[%d]: success \n", index);
}

/**
 * 
 * @param[in] void 
 * @param[out] return 0 -succeed 
 */
int dw_mipi_irq_handler1()
{
    int index;

    for (index = 0; index < DW_MIPI_DEV_MAX; index++)
        dw_mipi_csi_irq1(index, &g_mipi_csi_dev[index]);
    return 0;
}

/**
 * 
 * @param[in] index 
 * @param[in] on
 * @param[out] void
 */
void dw_mipi_csi_power_on(int index, int on)
{
    struct mipi_csi_dev *pcsi = NULL;

    if ((index < DW_MIPI_DEV_MAX) && (index >= 0))
	{
        pcsi = &g_mipi_csi_dev[index];
#ifdef MIPI_CSI2_GUIDELINES
        dw_mipi_csi2_host_reset(pcsi, 1); //Release host from reset 1.1
        //TODO: Configure CSI2 host 1.2
        dw_mipi_csi2_dphy_reset(&pcsi->phy); //1.3
        dphy1_test_clr(&pcsi->phy); //1.4 2.1

        snps_dphy_power_on((struct phy *)&pcsi->phy); //Set D-PHY frequency range 2.2 2.4
        dw_mipi_csi_intr_enable(pcsi, 1); //2.5,2.7
        dw_mipi_csi2_host_reset(pcsi, 1); //Release host from reset 2.8
        //Check if data lanes are in stop state 2.9
        snps_dphy_check_stopstate(&pcsi->phy);

        //Update the timings
        dw_mipi_csi_set_timings(pcsi,g_csi_info[index].width, g_csi_info[index].height, g_csi_info[index].dphy_freq);
        //Set the IPI format type
        dw_mipi_csi_set_ipi_fmt1(pcsi, g_csi_info[index].code); //3.2
        dw_mipi_csi_configure(pcsi); //3.1, 3.3

        //start highspeed reception
        //TODO:4.1 Check if clock lane is in HS Mode
        //TODO:4.2 Start camera image capture
        //Monitor interruptions for error report
        snps_dphy_check_stopstate(&pcsi->phy);
#else
        //Set the IPI format type
        dw_mipi_csi_set_ipi_fmt1(pcsi, g_csi_info[index].code);
        //Update the timings
        dw_mipi_csi_set_timings(pcsi,g_csi_info[index].width, g_csi_info[index].height, g_csi_info[index].dphy_freq);
#endif

        dw_mipi_csi_s_power1(&g_mipi_csi_dev[index], on);
    }
    return;
}

/**
 * 
 * @param[in] index 
 * @param[in] code
 * @param[in] width
 * @param[in] height
 * @param[in] lanes
 * @param[in] dphy_freq
 * @param[out] void
 */ 
void dw_mipi_csi_set_info(int index, int code, int width, int height, int lanes, int dphy_freq)
{
    if ((index < DW_MIPI_DEV_MAX) && (index >= 0))
	{
        g_csi_info[index].width = width;
        g_csi_info[index].height = height;
        g_csi_info[index].dphy_freq = dphy_freq;

        if (lanes)
            g_csi_info[index].num_lanes = lanes;

        if(code == COLOR_FMT_BAYER8)
            g_csi_info[index].code = V4L2_MBUS_FMT_SBGGR8_1X8;
        else if(code == COLOR_FMT_BAYER10)
            g_csi_info[index].code = V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_BE;
        else if(code == COLOR_FMT_BAYER12)
            g_csi_info[index].code = V4L2_MBUS_FMT_SBGGR12_1X12;
        else if(code == COLOR_FMT_BAYER14)
            g_csi_info[index].code = V4L2_MBUS_FMT_SRGGB14_1X14;
        else if(code == COLOR_FMT_BAYER16)
            g_csi_info[index].code = V4L2_MBUS_FMT_SRGGB16_1X16;
        else if(code == COLOR_FMT_RGB565)
            g_csi_info[index].code = V4L2_MBUS_FMT_RGB565_2X8_BE;
        else if(code == COLOR_FMT_RGB888)
            g_csi_info[index].code = V4L2_MBUS_FMT_RGB888_2X12_BE;
        else if(code == COLOR_FMT_UYVY8)
            g_csi_info[index].code = V4L2_MBUS_FMT_UYVY8_2X8;
        else if(code == COLOR_FMT_UYVY10)
            g_csi_info[index].code = V4L2_MBUS_FMT_UYVY10_2X10;
        else if(code == COLOR_FMT_YUYV8)
            g_csi_info[index].code = V4L2_MBUS_FMT_YUYV8_2X8;
        else if(code == COLOR_FMT_YUYV10)
            g_csi_info[index].code = V4L2_MBUS_FMT_YUYV10_2X10;
        else
        {
            LOG_DEBUG(LOG_MOD_CSI,"Unsupported format: %d \n", code);
            g_csi_info[index].code = V4L2_MBUS_FMT_SBGGR8_1X8;
        }
        LOG_DEBUG(LOG_MOD_CSI,"dw_mipi_csi_set_info: %d %d %d %d %d \n", code, width, height, lanes, dphy_freq);
    }
    return;
}

void dw_mipi_csi_set_dphy_param(int index, int comp_en)
{
    g_csi_info[index].comp_en = comp_en;
}
/**
 * 
 * @param[in] index 
 * @param[in] timing
 * @param[in] interface
 * @param[in] virt_ch
 * @param[in] auto_flush
 * @param[out] void
 */ 
void dw_mipi_csi_set_csi2param(int index, int timing, int interface, int virt_ch, int auto_flush)
{
    if ((index < DW_MIPI_DEV_MAX) && (index >= 0))
	{
        g_csi_info[index].timing = timing;
        g_csi_info[index].interface = interface;
        g_csi_info[index].virt_ch = virt_ch;
        g_csi_info[index].auto_flush = auto_flush;
        LOG_DEBUG(LOG_MOD_CSI,"CSI2[%d]: timing:%d interface: %d virtual chan: 0x%x auto flush: %d \n", index, timing, interface, virt_ch, auto_flush);
    }
    return;
}

/**
 * 
 * @param[in] index 
 * @param[out] void
 */ 
void dw_mipi_csi_ate_dump(int index)
{
    if ((index < DW_MIPI_DEV_MAX) && (index >= 0))
        return;
}

/**
 * 
 * @param[in] index 
 * @param[out] void
 */ 
void dw_mipi_csi_dphy_reset(int index)
{
    dw_mipi_csi2_dphy_reset(&g_mipi_csi_dev[index].phy);
}

/**
 * 
 * @param[in] index 
 * @param[out] void
 */ 
void dw_mipi_csi_host_reset(int index)
{
    dw_mipi_csi2_host_reset(&g_mipi_csi_dev[index], 0);
}

/**
 * 
 * @param[in] index 
 * @param[out] void
 */ 
void dw_mipi_csi_host_wakeup(int index)
{
    dw_mipi_csi2_host_reset(&g_mipi_csi_dev[index], 1);
}

/**
 * 
 * @param[in] index 
 * @param[out] void
 */ 
int dw_mipi_csi_status(int index)
{
    return dw_mipi_csi2_status(&g_mipi_csi_dev[index]);
}

/**
 * 
 * @param[in] index 
 * @param[in] addr
 * @param[in] data
 * @param[out] void
 */ 
void csi_dphy_read(int index, int addr, int *data)
{
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
    *data = snps_dphy_te_read(&g_mipi_csi_dev[index].phy,addr);
#endif
}

/**
 * 
 * @param[in] index 
 * @param[in] addr
 * @param[in] data
 * @param[out] void
 */ 
void csi_dphy_write(int index, int addr, int data)
{
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
    snps_dphy_te_write(&g_mipi_csi_dev[index].phy, addr, &data, 1);
#endif
}

/**
 *
 * @param[in] index
 * @param[in] eq
 * @param[out] void
 */
void csi_dphy_seteq(int index, int eq)
{
    snps_dphy_seteq(&g_mipi_csi_dev[index].phy, eq);
}

/**
 *
 * @param[in] index
 * @param[in] eq
 * @param[out] void
 */
void csi_dphy_set_termination(int index, int term)
{
    snps_dphy_set_termination(&g_mipi_csi_dev[index].phy, term);
}

/**
 * 
 * @param[in] sel 
 * @param[in] clk
 * @param[out] void
 */ 
void dw_mipi_csi_setclk(int sel, int clk)
{
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
    T32clkD2_ctrl d2;
    unsigned int addr;
    char *clock_val[] = {"RESERVED", "600MHz", "300MHz", "200MHz", "150MHz", "100MHz", "50MHz", "25MHz"};

    if (!sel)
	{
        addr = MEMMAP_CHIP_CTRL_REG_BASE + RA_Gbl_ispCsi0Clk;
    }
	else
	{
        addr = MEMMAP_CHIP_CTRL_REG_BASE + RA_Gbl_ispCsi1Clk;
    }
    d2.u32 = ioread32(addr);
    if (clk)
        clk = clk/1000;
    if(clk >= 600)
        d2.uctrl_ClkSel = 1;
    else if(clk >= 300)
        d2.uctrl_ClkSel = 2;
    else if(clk >= 200)
        d2.uctrl_ClkSel = 3;
    else if(clk >= 150)
        d2.uctrl_ClkSel = 4;
    else if(clk >= 100)
        d2.uctrl_ClkSel = 5;
    else if(clk >= 50)
        d2.uctrl_ClkSel = 6;
    else if(clk >= 25)
        d2.uctrl_ClkSel = 7;
    else
        d2.uctrl_ClkSel = 1; //600MHz

    iowrite32(d2.u32, addr);
    LOG_DEBUG(LOG_MOD_CSI,"CSI2[%d] clock set to %s\n",sel, clock_val[d2.uctrl_ClkSel]);
#endif // !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX

    return;
}
