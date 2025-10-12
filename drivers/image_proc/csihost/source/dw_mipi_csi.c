/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/**
 * @file dw_mipi_csi.c
 * @brief MIPI CSI-2 controller driver
 *
 * Copyright (C) 2010 Synopsys, Inc. All rights reserved.
 *
 * @version 1.0 first release
 */

#include "dw_mipi_csi.h"
#include "v4l2_wrapper.h"
#include "dw_mipi_wrapper.h"
#include "imgp_util.h"
#ifdef CSI_DEV
#include "dw_csi_device.h"
#endif
#include "missing_api.h"
#include "v4l2-dv-timings.h"


static unsigned debug = 1;
extern mipi_csi_wrapper mipi_gbl_info[DW_MIPI_DEV_MAX];
extern mipi_csi_fmt_info g_csi_info[DW_MIPI_DEV_MAX];

#ifndef LINUX
const struct v4l2_dv_timings v4l2_dv_timings_presets[] = {
    V4L2_DV_BT_CEA_480X360P59_94,
    V4L2_DV_BT_CEA_480X270P59_94,
    V4L2_DV_BT_CEA_640X480P59_94,
    V4L2_DV_BT_CEA_640X256P59_94,
    V4L2_DV_BT_CEA_960X540I59_94,
    V4L2_DV_BT_CEA_720X576P50,
    V4L2_DV_BT_CEA_1280X720P60,
    V4L2_DV_BT_CEA_1920X1080P60,
    V4L2_DV_BT_CEA_2200X2720P60,
    V4L2_DV_BT_DMT_800X600P60,
    V4L2_DV_BT_DMT_848X480P60,
    V4L2_DV_BT_DMT_1024X768P60,
    V4L2_DV_BT_DMT_1152X864P75,
    V4L2_DV_BT_DMT_1280X768P60,
    V4L2_DV_BT_DMT_1280X800P60,
    V4L2_DV_BT_DMT_1280X960P60,
    V4L2_DV_BT_DMT_1280X1024P60,
    V4L2_DV_BT_DMT_1360X768P60,
    V4L2_DV_BT_DMT_1366X768P60,
    V4L2_DV_BT_DMT_1400X1050P60,
    V4L2_DV_BT_DMT_1440X900P60,
    V4L2_DV_BT_DMT_1600X1200P60,
    V4L2_DV_BT_DMT_1680X1050P60,
    V4L2_DV_BT_DMT_1792X1344P60,
    V4L2_DV_BT_DMT_1856X1392P60,
    V4L2_DV_BT_DMT_1920X1200P60,
    V4L2_DV_BT_DMT_1920X1440P60,
    V4L2_DV_BT_DMT_2560X1600P60,
    V4L2_DV_BT_CEA_3840X2160P60,
    V4L2_DV_BT_CEA_3840X128P30,
    V4L2_DV_BT_CEA_3840X160P30,
    V4L2_DV_BT_CEA_4096X2160P60,
    V4L2_DV_BT_CEA_1920X128P30,
    { }
};
#endif
/*
 * Basic IO read and write operations
 */

/**
 * @short Video formats supported by the MIPI CSI-2
 */
static const struct mipi_fmt dw_mipi_csi_formats[] = {
    {
        .name = "RAW BGGR 8",
        .code = V4L2_MBUS_FMT_SBGGR8_1X8,
        .depth = 8,
    },
    {
        .name = "RAW10",
        .code = V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_BE,
        .depth = 10,
    },
    {
        .name = "RGB565",
        .code = V4L2_MBUS_FMT_RGB565_2X8_BE,
        .depth = 16,
    },
    {
        .name = "BGR565",
        .code = V4L2_MBUS_FMT_RGB565_2X8_LE,
        .depth = 16,
    },
    {
        .name = "RGB888",
        .code = V4L2_MBUS_FMT_RGB888_2X12_LE,
        .depth = 24,
    },
    {
        .name = "BGR888",
        .code = V4L2_MBUS_FMT_RGB888_2X12_BE,
        .depth = 24,
    },
    {
        .name = "YUV422_8",
        .code = V4L2_MBUS_FMT_YUYV8_2X8,
        .depth = 16,
    },
    {
        .name = "YUV422_10",
        .code = V4L2_MBUS_FMT_YUYV10_2X10,
        .depth = 20,
    },
};

#ifdef LINUX
static inline struct v4l2_mbus_framefmt *
v4l2_subdev_get_try_format(struct v4l2_subdev_fh *fh, unsigned int pad)
{
        return &fh->try_fmt[pad];
}

static struct mipi_csi_dev *sd_to_mipi_csi_dev(struct v4l2_subdev *sdev)
{
    return container_of(sdev, struct mipi_csi_dev, sd);
}
#endif

void dw_mipi_csi_write(struct mipi_csi_dev *dev,
        unsigned int address, unsigned int data)
{
	// TODO: ethan cast
    IMGP_WriteReg(NULL, (unsigned int)(dev->base_address + address), data);
    //LOG_DEBUG(LOG_MOD_CSI,"csi_write addr<0x%x> value<0x%x>\n",(unsigned int)(dev->base_address + address), data);
}

u32 dw_mipi_csi_read(struct mipi_csi_dev *dev,unsigned long address)
{
    return IMGP_ReadReg(dev->base_address + address);
}

void dw_mipi_csi_write_part1(struct mipi_csi_dev *dev,
        unsigned long address, unsigned long data,
        unsigned char shift, unsigned char width)
{
    u32 mask = (1 << width) - 1;
    u32 temp = dw_mipi_csi_read(dev, address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
    dw_mipi_csi_write(dev,address,temp);
}

void dw_mipi_csi2_dv_reset_seq(struct mipi_csi_dev *dev)
{
    dw_mipi_csi_write(dev, R_CSI2_VC_EXTENSION, 0);
    dw_mipi_csi_write(dev, R_CSI2_SCRAMBLING, 0);
    dw_mipi_csi_write(dev, R_CSI2_IPI_MODE, 0);
    dw_mipi_csi_write(dev, R_CSI2_IPI2_MODE, 0);
    dw_mipi_csi_write(dev, R_CSI2_IPI2_VCID, 0);
    dw_mipi_csi_write(dev, R_CSI2_IPI3_MODE, 0);
    dw_mipi_csi_write(dev, R_CSI2_IPI3_VCID, 0);
}

void dw_mipi_csi2_host_reset(struct mipi_csi_dev *dev, int on)
{
    dw_mipi_csi_write(dev, R_CSI2_CTRL_RESETN, on);
}

void dw_mipi_csi_intr_enable(struct mipi_csi_dev *dev, int en)
{
    if(en){
        dw_mipi_csi_write(dev,R_CSI2_N_LANES,(dev->hw.num_lanes-1));

        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_PHY_FATAL,0xFFFFFFFF);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_PHY,0xFFFFFFFF);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_LINE,0xFFFFFFFF);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_IPI,0xFFFFFFFF);
    }else{
        /* set only one lane (lane 0) as active (ON) */
        dw_mipi_csi_write(dev,R_CSI2_N_LANES,0);

        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_PHY_FATAL,0);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_PHY,0);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_LINE,0);
        dw_mipi_csi_write(dev,R_CSI2_MASK_INT_IPI,0);
    }
}

int dw_mipi_csi2_status(struct mipi_csi_dev *dev)
{
    u32 version,lanes, data_type;

    version = dw_mipi_csi_read(dev, R_CSI2_VERSION);
    lanes = dw_mipi_csi_read(dev, R_CSI2_N_LANES);
    data_type = dw_mipi_csi_read(dev,R_CSI2_IPI_DATA_TYPE);
    data_type = data_type & 0x3F;
    LOG_DEBUG(LOG_MOD_CSI,"CSI2: [0x%x] \n",(unsigned int)dev->base_address);
    LOG_DEBUG(LOG_MOD_CSI,"VERSION: 0x%x \n", version);
    LOG_DEBUG(LOG_MOD_CSI,"LANES: %d \n", lanes);
    if(data_type <= 0x7)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "SYNC Short Packet");
    else if(data_type <= 0xF)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "GEN Short Packet");
    else if(data_type <= 0x17)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "GEN Long Packet");
    else if(data_type <= 0x1F)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "YUV data");
    else if(data_type <= 0x27)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "RGB data");
    else if(data_type <= 0x2F)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s]\n", data_type, "Raw data");
    else if(data_type <= 0x37)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "User defined");
    else if(data_type <= 0x3F)
        LOG_DEBUG(LOG_MOD_CSI,"DATA_TYPE: %d [%s] \n", data_type, "Reserved");

    return dw_mipi_csi_irq1(0, dev);
}

static const struct mipi_fmt __attribute__((unused)) *find_dw_mipi_csi_format(struct v4l2_mbus_framefmt *mf)  // TODO: ethan
{
    int i;

    for (i = 0; i < sizeof(dw_mipi_csi_formats); i++)
        if (mf->code == dw_mipi_csi_formats[i].code)
            return &dw_mipi_csi_formats[i];
    return NULL;
}

int enable_video_output(struct mipi_csi_dev *dev)
{
    return 0;
}


int disable_video_output(struct mipi_csi_dev *dev)
{
#ifdef LINUX
    phy_power_off(dev->phy);
#else
    snps_dphy_power_off((struct phy *)&dev->phy); // TODO: ethan
#endif
    return 0;
}

#ifdef LINUX
static void dw_mipi_csi_reset(struct mipi_csi_dev *dev)
#else
static void dw_mipi_csi_reset(struct mipi_csi_dev *dev)
#endif
{
    dw_mipi_csi_write(dev, R_CSI2_CTRL_RESETN,0);
    //mdelay(1);
    dw_mipi_csi_write(dev, R_CSI2_CTRL_RESETN,1);
}

static int dw_mipi_csi_mask_irq_power_off(struct mipi_csi_dev *dev)
{
    dw_mipi_csi_intr_enable(dev, 0);
    dw_mipi_csi_write(dev, R_CSI2_CTRL_RESETN,0);

    return 0;
}

#ifdef LINUX
static int dw_mipi_csi_hw_stdby(struct mipi_csi_dev *dev)
#else
static int dw_mipi_csi_hw_stdby(struct mipi_csi_dev *dev)
#endif
{
    /* set only one lane (lane 0) as active (ON) */
    dw_mipi_csi_reset(dev);

    dw_mipi_csi_intr_enable(dev, 1);
#ifdef LINUX
    phy_init(dev->phy);
#else
    snps_dphy_init((struct phy *)&dev->phy);// TODO: ethan
#endif

    return 0;
}
#ifdef LINUX
void dw_mipi_csi_set_ipi_fmt1(struct mipi_csi_dev *dev)
#else
void dw_mipi_csi_set_ipi_fmt1(struct mipi_csi_dev *dev, enum v4l2_mbus_pixelcode code)
#endif
{
    int fmt;
    unsigned int feature;
#ifndef LINUX
    switch(code)
#else
    switch(dev->fmt->code)
#endif
    {
        case V4L2_MBUS_FMT_RGB565_2X8_BE:
        case V4L2_MBUS_FMT_RGB565_2X8_LE:
            fmt = CSI_2_RGB565;
            v4l2_dbg(1, debug,&dev->sd, "DT: RGB 565\r\n");
            break;

        case V4L2_MBUS_FMT_RGB888_2X12_LE:
        case V4L2_MBUS_FMT_RGB888_2X12_BE:
            fmt = CSI_2_RGB888;
            v4l2_dbg(1, debug,&dev->sd, "DT: RGB 888\r\n");
            break;
        case V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_LE:
        case V4L2_MBUS_FMT_SBGGR10_2X8_PADLO_BE:
        case V4L2_MBUS_FMT_SBGGR10_2X8_PADLO_LE:
        case V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_BE:
            fmt = CSI_2_RAW10;
            v4l2_dbg(1, debug,&dev->sd, "DT: RAW 10\r\n");
            break;
        case V4L2_MBUS_FMT_YUYV8_2X8:
            fmt = CSI_2_YUV422_8;
            v4l2_dbg(1, debug,&dev->sd, "DT: YUV422\r\n");
            break; 
        case V4L2_MBUS_FMT_YUYV10_2X10:
            fmt = CSI_2_YUV422_10;
            v4l2_dbg(1, debug,&dev->sd, "DT: YUV422 10\r\n");
            break; 
        case V4L2_MBUS_FMT_SGBRG8_1X8:
        case V4L2_MBUS_FMT_SGRBG8_1X8:
        case V4L2_MBUS_FMT_SRGGB8_1X8:
        case V4L2_MBUS_FMT_SBGGR8_1X8:
            fmt = CSI_2_RAW8;
            v4l2_dbg(1, debug,&dev->sd, "DT: RAW 8\r\n");
            break;

        case V4L2_MBUS_FMT_SBGGR12_1X12:
        case V4L2_MBUS_FMT_SGBRG12_1X12:
        case V4L2_MBUS_FMT_SGRBG12_1X12:
        case V4L2_MBUS_FMT_SRGGB12_1X12:
            fmt = CSI_2_RAW12;
            v4l2_dbg(1, debug,&dev->sd, "DT: RAW 12\r\n");
            break;

        case V4L2_MBUS_FMT_SRGGB14_1X14:
            fmt = CSI_2_RAW14;
            v4l2_dbg(1, debug,&dev->sd, "DT: RAW 4\r\n");
            break;
        case V4L2_MBUS_FMT_SRGGB16_1X16:
            fmt = CSI_2_RAW16;
            v4l2_dbg(1, debug,&dev->sd, "DT: RAW 16\r\n");
            break;
        case V4L2_MBUS_FMT_UYVY8_2X8:
            fmt = CSI_2_YUV422_8;
            v4l2_dbg(1, debug,&dev->sd, "DT: YUV 8\r\n");
            break;
        case V4L2_MBUS_FMT_UYVY10_2X10:
            fmt = CSI_2_YUV422_10;
            v4l2_dbg(1, debug,&dev->sd, "DT: YUV 10\r\n");
            break;

        default:
            v4l2_dbg(1, debug,&dev->sd, "Error\r\n");
            return;// TODO: ethan
            break;
    }
    dw_mipi_csi_write(dev,R_CSI2_IPI_DATA_TYPE,fmt);
    dev->hw.data_type = fmt;

    //To handle embedded metadata
    feature = ((1<<24)|(1<<17)|(1<<16));
    dw_mipi_csi_write(dev,R_CSI2_IPI_ADV_FEATURES, feature);
}

void __dw_mipi_csi_fill_timings(struct mipi_csi_dev *dev,const struct v4l2_bt_timings *bt){

    if (bt == NULL)
        return;
    dev->hw.hsa =       bt->hsync;
    dev->hw.hbp =       bt->hbackporch;
    dev->hw.hsd =       bt->hsync;
    dev->hw.htotal =    bt->width + bt->hfrontporch +
        bt->hsync + bt->hbackporch;
    dev->hw.hactive = bt->width;
    dev->hw.vsa =       bt->vsync;
    dev->hw.vbp =       bt->vbackporch;
    dev->hw.vfp =       bt->vfrontporch;
    dev->hw.vactive =   bt->height;
}
#ifndef LINUX
void dw_mipi_csi_set_timings(struct mipi_csi_dev *dev, int width, int height, int dphy_freq)
{
    //const struct v4l2_bt_timings *bt_r = &v4l2_dv_timings_presets[0].bt; //// TODO: ethan
    struct v4l2_bt_timings cust_bt = {0};
    int i = 0;

    if(!dphy_freq)
    {
        cust_bt.width = width;
        cust_bt.height = height;
        cust_bt.hsync = 10;
        cust_bt.hbackporch = 35;
        cust_bt.hfrontporch = 35;
        cust_bt.vsync = 2;
        cust_bt.vbackporch = 4;
        cust_bt.vfrontporch = 4;
        __dw_mipi_csi_fill_timings(dev,&cust_bt);

        //TODO: ethan remove
        //return 0;
		return;
    }
    while (v4l2_dv_timings_presets[i].bt.width){
        const struct v4l2_bt_timings *bt = &v4l2_dv_timings_presets[i].bt;
        if (width == bt->width && height == bt->height){
            __dw_mipi_csi_fill_timings(dev,bt);
            //TODO: ethan remove
            //return 0;
			return;
        }
        i++;
    }
    cust_bt.width = width;
    cust_bt.height = height;
    __dw_mipi_csi_fill_timings(dev,&cust_bt);

    return;
}
#endif
int getVC(int ipi, int vc)
{
    ipi = (ipi<< 1);
    vc = (vc>>ipi)&0x3;
    return vc;
}
void dw_mipi_csi_configure(struct mipi_csi_dev *dev)
{
    int hbp,hsa, hsd, vc = 0;
    unsigned int offset = 0, index;
    unsigned int dataid, vcs, mask;
    unsigned int ipi_offsets[4] = {R_CSI2_IPI_MODE,R_CSI2_IPI2_MODE,R_CSI2_IPI3_MODE,R_CSI2_IPI4_MODE};

    dw_mipi_csi_write(dev,R_CSI2_N_LANES,(dev->hw.num_lanes-1));
    v4l2_dbg(1, debug,&dev->sd, "N Lanes: %d\n",dev->hw.num_lanes);

    /*IPI Related Configuration*/
    if ((dev->hw.output_type == IPI_OUT) || (dev->hw.output_type == BOTH_OUT)){
        for(index = 0; index < 4; index++)
        {
            vc = getVC(index, dev->hw.virtual_ch);
            if((!vc) && index)
                continue;
            offset = ipi_offsets[index] - ipi_offsets[0];
            if(index)
                dw_mipi_csi_write(dev,offset + R_CSI2_IPI_DATA_TYPE,dev->hw.data_type);

            dataid = dw_mipi_csi_read(dev, R_CSI2_DATA_IDS_1);
            vcs = dw_mipi_csi_read(dev, R_CSI2_DATA_IDS_VC_1);

            mask = ~((1 << (index * 8 + 8)) - 1);
            vcs = (vcs & mask) | (vc << (index * 8));
            dw_mipi_csi_write(dev, R_CSI2_DATA_IDS_VC_1, vcs);

            dataid = (dataid & mask) | (dev->hw.data_type << (index * 8));
            dw_mipi_csi_write(dev, R_CSI2_DATA_IDS_1, vcs);

            dw_mipi_csi_write_part1(dev,offset + R_CSI2_IPI_MODE,dev->hw.ipi_mode,0,1);
            v4l2_dbg(1, debug,&dev->sd, "IPI MODE: %d\n",dev->hw.ipi_mode);

            dw_mipi_csi_write_part1(dev,offset + R_CSI2_IPI_MODE,dev->hw.ipi_color_mode,8,1);
            v4l2_dbg(1, debug,&dev->sd, "Color Mode: %d\n",dev->hw.ipi_color_mode);

            dw_mipi_csi_write_part1(dev,offset + R_CSI2_IPI_MODE,1,16,1);//XXX: Force cut-through mode
            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_VCID,vc);
            v4l2_dbg(1, debug,&dev->sd, "Virtual Channel: %d\n",vc);

            dw_mipi_csi_write_part1(dev,offset + R_CSI2_IPI_MEM_FLUSH,dev->hw.ipi_auto_flush,8,1);
            v4l2_dbg(1, debug,&dev->sd, "Auto-flush: %d\n",dev->hw.ipi_auto_flush);

            hsa = dev->hw.hsa;
            hsd = hsa;
            if(dev->hw.ipi_mode == AUTO_TIMING){
                hbp = dev->hw.hbp;
            }else{
                //FIXME: hbp value should be greater than hblank
                hbp = dev->hw.htotal - dev->hw.hactive;
                if(hbp < 100) {
                    hbp = hbp * 4;
                }
                else
                {
                    hbp = 32;
                    hsa = 32;
                    hsd = 32;
                }
            }
            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_HSA_TIME,hsa);
            v4l2_dbg(1, debug,&dev->sd, "HSA: %d\n",hsa);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_HBP_TIME,hbp);
            v4l2_dbg(1, debug,&dev->sd, "HBP: %d\n",hbp);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_HSD_TIME,hsd);
            v4l2_dbg(1, debug,&dev->sd, "HSD: %d\n",hsd);

            //controller timings
            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_HLINE_TIME,dev->hw.htotal);
            v4l2_dbg(1, debug,&dev->sd, "H total: %d\n",dev->hw.htotal);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_VSA_LINES,dev->hw.vsa);
            v4l2_dbg(1, debug,&dev->sd, "VSA: %d\n",dev->hw.vsa);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_VBP_LINES,dev->hw.vbp);
            v4l2_dbg(1, debug,&dev->sd, "VBP: %d\n",dev->hw.vbp);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_VFP_LINES,dev->hw.vfp);
            v4l2_dbg(1, debug,&dev->sd, "VFP: %d\n",dev->hw.vfp);

            dw_mipi_csi_write(dev,offset + R_CSI2_IPI_VACTIVE_LINES,dev->hw.vactive);
            v4l2_dbg(1, debug,&dev->sd, "V Active: %d\n",dev->hw.vactive);

            dw_mipi_csi_write_part1(dev,offset + R_CSI2_IPI_MODE,1,24,1);
            v4l2_dbg(1, debug,&dev->sd, "IPI enable\n");
        }
    }
}

#ifdef CSI_DEV
void dw_mipi_csi_get_configure(struct mipi_csi_dev *dev, dw_csi_config *csi_config)
{
    int hbp,hsa, hsd = 0; // TODO: ethan

    hsa = dev->hw.hsa;
    hsd = hsa;
    if(dev->hw.ipi_mode == AUTO_TIMING) {
        hbp = dev->hw.hbp;
    } else {
        //FIXME: hbp value should be greater than hblank
        hbp = dev->hw.htotal - dev->hw.hactive;
        if(hbp < 100) {
            hbp = hbp * 4;
        }
        else
        {
            hbp = 32;
            hsa = 32;
            hsd = 32;
        }
    }

    csi_config->pkt_size = dev->hw.hactive;
    csi_config->hsa_time = hsa;
    csi_config->hbp_time = hbp;
    csi_config->hsync = hsd;
    csi_config->vsa_lines = dev->hw.vsa;
    csi_config->vbp_lines = dev->hw.vbp;
    csi_config->vfp_lines = dev->hw.vfp;
    csi_config->vactive_lines = dev->hw.vactive;
    csi_config->lanes = dev->hw.num_lanes;
    csi_config->mbps = dev->phy.dphy_freq;
    csi_config->vc = dev->hw.virtual_ch;
    csi_config->dt = dev->hw.data_type;
}
#endif
static void dw_mipi_csi_start(struct mipi_csi_dev *dev)
{
#ifdef LINUX
    const struct v4l2_bt_timings *bt = &v4l2_dv_timings_presets[0].bt;
    __dw_mipi_csi_fill_timings(dev,bt);
#endif
    dw_mipi_csi_configure(dev);
#ifdef LINUX
    phy_power_on(dev->phy);
#else
    snps_dphy_power_on((struct phy *)&dev->phy); // TODO: ethan
#endif
}

#ifdef LINUX
static int dw_mipi_csi_enum_mbus_code(struct v4l2_subdev *sd,
        struct v4l2_subdev_fh *fh,
        struct v4l2_subdev_mbus_code_enum *code)
{
    if (code->index >= sizeof(dw_mipi_csi_formats))
        return -EINVAL;

    code->code = dw_mipi_csi_formats[code->index].code;
    return 0;
}

static struct mipi_fmt const *dw_mipi_csi_try_format(
        struct v4l2_mbus_framefmt *mf)
{
    struct mipi_fmt const *fmt;

    fmt = find_dw_mipi_csi_format(mf);
    if (fmt == NULL)
        fmt = &dw_mipi_csi_formats[0];

    mf->code = fmt->code;
    return fmt;
}

static struct v4l2_mbus_framefmt *__dw_mipi_csi_get_format(
        struct mipi_csi_dev *dev, struct v4l2_subdev_fh *fh,
        enum v4l2_subdev_format_whence which)
{
    if (which == V4L2_SUBDEV_FORMAT_TRY)
        return fh ? v4l2_subdev_get_try_format(fh, 0) : NULL;

    return &dev->format;
}

static int dw_mipi_csi_set_fmt(struct v4l2_subdev *sd, struct v4l2_subdev_fh *fh,
        struct v4l2_subdev_format *fmt)
{
    struct mipi_csi_dev *dev = sd_to_mipi_csi_dev(sd);
    struct mipi_fmt const *dev_fmt;
    struct v4l2_mbus_framefmt *mf;
    int i = 0;
    const struct v4l2_bt_timings *bt_r = &v4l2_dv_timings_presets[0].bt;

    mf = __dw_mipi_csi_get_format(dev, fh, fmt->which);

    dev_fmt = dw_mipi_csi_try_format(&fmt->format);
    if (dev_fmt) {
        *mf = fmt->format;
        if (fmt->which == V4L2_SUBDEV_FORMAT_ACTIVE)
            dev->fmt = dev_fmt;
        dw_mipi_csi_set_ipi_fmt1(dev);
    }
    while (v4l2_dv_timings_presets[i].bt.width){
        const struct v4l2_bt_timings *bt = &v4l2_dv_timings_presets[i].bt;
        if (mf->width == bt->width && mf->height == bt->width){
            __dw_mipi_csi_fill_timings(dev,bt);
            return 0;
        }
        i++;
    }

    __dw_mipi_csi_fill_timings(dev,bt_r);
    return 0;

}

static int dw_mipi_csi_get_fmt(struct v4l2_subdev *sd, struct v4l2_subdev_fh *fh,
        struct v4l2_subdev_format *fmt)
{
    struct mipi_csi_dev *dev = sd_to_mipi_csi_dev(sd);
    struct v4l2_mbus_framefmt *mf;

    mf = __dw_mipi_csi_get_format(dev, fh, fmt->which);
    if (!mf)
        return -EINVAL;

    mutex_lock(&dev->lock);
    fmt->format = *mf;
    mutex_unlock(&dev->lock);
    return 0;
}


static int dw_mipi_csi_s_power1(struct v4l2_subdev *sd, int on)
{
    struct mipi_csi_dev *dev = sd_to_mipi_csi_dev(sd);

    if (on){
        dw_mipi_csi_hw_stdby(dev);
        dw_mipi_csi_start(dev);
    }
    else{
        dw_mipi_csi_mask_irq_power_off(dev);
    }

    return 0;
}

static int dw_mipi_csi_open(struct v4l2_subdev *sd, struct v4l2_subdev_fh *fh)
{
    struct v4l2_mbus_framefmt *format = v4l2_subdev_get_try_format(fh, 0);

    format->colorspace = V4L2_COLORSPACE_SRGB;
    format->code = dw_mipi_csi_formats[0].code;
    format->width = MIN_WIDTH;
    format->height = MIN_HEIGHT;
    format->field = V4L2_FIELD_NONE;

    return 0;
}
static const struct v4l2_subdev_internal_ops dw_mipi_csi_sd_internal_ops = {
    .open = dw_mipi_csi_open,
};

static struct v4l2_subdev_core_ops dw_mipi_csi_core_ops = {
    .s_power = dw_mipi_csi_s_power1,
};

static struct v4l2_subdev_pad_ops dw_mipi_csi_pad_ops = {
    .enum_mbus_code = dw_mipi_csi_enum_mbus_code,
    .get_fmt = dw_mipi_csi_get_fmt,
    .set_fmt = dw_mipi_csi_set_fmt,
};

static struct v4l2_subdev_ops dw_mipi_csi_subdev_ops = {
    .core = &dw_mipi_csi_core_ops,
    .pad = &dw_mipi_csi_pad_ops,
};
#else
//Diag
int dw_mipi_csi_s_power1(struct mipi_csi_dev *dev, int on)
{
    if (on){
        dw_mipi_csi_hw_stdby(dev);
        dw_mipi_csi_start(dev);
    }
    else{
        dw_mipi_csi_mask_irq_power_off(dev);
    }

    return 0;
}
#endif
#ifdef LINUX
static irqreturn_t dw_mipi_csi_irq1(int irq, void *dev_id)
#else
int dw_mipi_csi_irq1(int irq, void *dev_id)
#endif
{
    struct mipi_csi_dev *dev = dev_id;
    u32 int_status,ind_status;
   // unsigned long flags; // TODO: ethan

    int_status = dw_mipi_csi_read(dev , R_CSI2_INTERRUPT);
    spin_lock_irqsave(&dev->slock, flags);

    if(int_status)
        pr_info_ratelimited("R_CSI2_INTERRUPT[%d]: 0x%x\n",irq,int_status);
    if (int_status & CSI2_INT_PHY_FATAL){
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_PHY_FATAL);
        pr_info_ratelimited("%08X CSI INT PHY FATAL: %08X\n",(uint32_t)dev->base_address,ind_status);
    }

    if (int_status & CSI2_INT_PKT_FATAL){
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_PKT_FATAL);
        pr_info_ratelimited("%08X CSI INT PKT FATAL: %08X\n",(uint32_t)dev->base_address,ind_status);
    }

    if(int_status & CSI2_INT_FRAME_FATAL)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_BNDRY_FRAME_FATAL);
        pr_info_ratelimited("%08X CSI INT BNDRY FRAME FATAL: %08X\n", (uint32_t)dev->base_address,\
                ind_status);
    }

    if(int_status & CSI2_INT_SEQ_FRAME_FATAL)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_SEQ_FRAME_FATAL);
        pr_info_ratelimited("%08X CSI INT SEQ FRAME FATAL: %08X\n", (uint32_t)dev->base_address, \
                ind_status);
    }

    if(int_status & CSI2_INT_CRC_FRAME_FATAL)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_CRC_FRAME_FATAL);
        pr_info_ratelimited("%08X CSI INT CRC FRAME FATAL: %08X\n", (uint32_t)dev->base_address, \
                ind_status);
    }

    if(int_status & CSI2_INT_PLD_CRC_FATAL)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_PLD_CRC_FATAL);
        pr_info_ratelimited("%08X CSI INT PLD CRC FATAL: %08X\n", (uint32_t)dev->base_address, \
                ind_status);
    }
    if(int_status & CSI2_INT_DATA_ID)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_DATA_ID);
        pr_info_ratelimited("%08X CSI INT DATA ID: %08X\n", (uint32_t)dev->base_address, ind_status);
    }
    if(int_status & CSI2_INT_ECC_CORRECTED)
    {
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_ECC_CORRECT);
        pr_info_ratelimited("%08X CSI INT ECC CORRECTED: %08X\n", (uint32_t)dev->base_address, \
                ind_status);
    }
    if(int_status & CSI2_INT_IPI2)
    {
        pr_info_ratelimited("%08X CSI INT IPI2 \n", (uint32_t)dev->base_address);
    }
    if(int_status & CSI2_INT_IPI3)
    {
        pr_info_ratelimited("%08X CSI INT IPI3 \n", (uint32_t)dev->base_address);
    }
    if(int_status & CSI2_INT_IPI4)
    {
        pr_info_ratelimited("%08X CSI INT IPI4 \n", (uint32_t)dev->base_address);
    }
    if (int_status & CSI2_INT_PHY){
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_PHY);
        pr_info_ratelimited("%08X CSI INT PHY: %08X\n",(uint32_t)dev->base_address,ind_status);
    }

    if (int_status & CSI2_INT_LINE){
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_LINE);
        pr_info_ratelimited("%08X CSI INT LINE: %08X\n",(uint32_t)dev->base_address,ind_status);
    }

    if (int_status & CSI2_INT_IPI){
        ind_status = dw_mipi_csi_read(dev , R_CSI2_INT_IPI);
        pr_info_ratelimited("%08X CSI INT IPI: %08X\n",(uint32_t)dev->base_address,ind_status);
    }
    spin_unlock_irqrestore(&dev->slock, flags);
    return int_status;//IRQ_HANDLED;
}

#ifdef LINUX
static int dw_mipi_csi_parse_dt(struct platform_device *pdev,
        struct mipi_csi_dev *dev)
{
    struct device_node *node = pdev->dev.of_node;
    int reg;
    int ret = 0;

    // Device tree information
    ret = of_property_read_u32(node, "data-lanes",&dev->hw.num_lanes);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read data-lanes\n");
        return ret;
    }

    ret = of_property_read_u32(node, "output-type", &dev->hw.output_type);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read output-type\n");
        return ret;
    }

    ret = of_property_read_u32(node, "ipi-mode",&dev->hw.ipi_mode);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read ipi-mode\n");
        return ret;
    }

    ret = of_property_read_u32(node, "ipi-auto-flush",&dev->hw.ipi_auto_flush);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read ipi-auto-flush\n");
        return ret;
    }

    ret = of_property_read_u32(node, "ipi-color-mode",&dev->hw.ipi_color_mode);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read ipi-color-mode\n");
        return ret;
    }

    ret = of_property_read_u32(node, "virtual-channel",&dev->hw.virtual_ch);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read virtual-channel\n");
        return ret;
    }

    node = of_get_child_by_name(node, "port");
    if (!node)
        return -EINVAL;

    ret = of_property_read_u32(node, "reg", &reg);
    if (ret){
        dev_err(&pdev->dev,"Couldn't read reg value \n");
        return ret;
    }
    dev->index = reg - 1;

    if (dev->index >= CSI_MAX_ENTITIES)
        return -ENXIO;

    return 0;
}

static const struct of_device_id dw_mipi_csi_of_match[];

/**
 * @short Initialization routine - Entry point of the driver
 * @param[in] pdev pointer to the platform device structure
 * @return 0 on success and a negative number on failure
 * Refer to Linux errors.
 */
static int mipi_csi_probe(struct platform_device *pdev)
{
    const struct of_device_id *of_id;
    struct device *dev = &pdev->dev;
    struct resource *res = NULL;
    struct mipi_csi_dev *mipi_csi;
    int ret = -ENOMEM;

    dev_info(&pdev->dev,"Installing MIPI CSI-2 module\n");

    dev_dbg(&pdev->dev,"Device registration\n");
    mipi_csi = devm_kzalloc(dev,sizeof(*mipi_csi), GFP_KERNEL);
    if (!dev)
        return -ENOMEM;

    mutex_init(&mipi_csi->lock);
    spin_lock_init(&mipi_csi->slock);
    mipi_csi->pdev = pdev;

    of_id = of_match_node(dw_mipi_csi_of_match, dev->of_node);
    if (WARN_ON(of_id == NULL))
        return -EINVAL;

    ret = dw_mipi_csi_parse_dt(pdev, mipi_csi);
    if (ret < 0)
        return ret;

    dev_info(dev,"Request DPHY\n");
    mipi_csi->phy = devm_phy_get(dev, "csi2-dphy");
    if (IS_ERR(mipi_csi->phy))
        return PTR_ERR(mipi_csi->phy);

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    mipi_csi->base_address = devm_ioremap_resource(dev, res);

    if (IS_ERR(mipi_csi->base_address))
        return PTR_ERR(mipi_csi->base_address);

    mipi_csi->ctrl_irq_number = platform_get_irq(pdev, 0);
    if(mipi_csi->ctrl_irq_number <= 0){
        dev_err(dev,"IRQ number not set.\n");
        return mipi_csi->ctrl_irq_number;
    }

    ret = devm_request_irq(dev, mipi_csi->ctrl_irq_number,
            dw_mipi_csi_irq1, IRQF_SHARED,
            dev_name(dev), mipi_csi);
    if (ret){
        dev_err(dev,"IRQ failed\n");
        goto end;
    }

    v4l2_subdev_init(&mipi_csi->sd, &dw_mipi_csi_subdev_ops);
    mipi_csi->sd.owner = THIS_MODULE;
    snprintf(mipi_csi->sd.name, sizeof(mipi_csi->sd.name), "%s.%d",
            CSI_DEVICE_NAME, mipi_csi->index);
    mipi_csi->sd.flags |= V4L2_SUBDEV_FL_HAS_DEVNODE;
    mipi_csi->fmt = &dw_mipi_csi_formats[0];

    mipi_csi->format.code = dw_mipi_csi_formats[0].code;
    mipi_csi->format.width = MIN_WIDTH;
    mipi_csi->format.height = MIN_HEIGHT;

    mipi_csi->pads[CSI_PAD_SINK].flags = MEDIA_PAD_FL_SINK;
    mipi_csi->pads[CSI_PAD_SOURCE].flags = MEDIA_PAD_FL_SOURCE;
    ret = media_entity_init(&mipi_csi->sd.entity,
            CSI_PADS_NUM, mipi_csi->pads, 0);
    if (ret < 0){
        dev_err(dev,"Media Entity init failed\n");
        goto entity_cleanup;
    }

    /* This allows to retrieve the platform device id by the host driver */
    v4l2_set_subdevdata(&mipi_csi->sd, pdev);

    /* .. and a pointer to the subdev. */
    platform_set_drvdata(pdev, &mipi_csi->sd);

    dw_mipi_csi_mask_irq_power_off(mipi_csi);
    dev_info(dev, "DW MIPI CSI-2 Host registered successfully\n");
    return 0;

entity_cleanup:
    media_entity_cleanup(&mipi_csi->sd.entity);
end:
    return ret;
}


/**
 * @short Exit routine - Exit point of the driver
 * @param[in] pdev pointer to the platform device structure
 * @return 0 on success and a negative number on failure
 * Refer to Linux errors.
 */
static int mipi_csi_remove(struct platform_device *pdev)
{
    struct v4l2_subdev *sd = platform_get_drvdata(pdev);
    struct mipi_csi_dev *mipi_csi = sd_to_mipi_csi_dev(sd);

    dev_dbg(&pdev->dev,"Removing MIPI CSI-2 module\n");
    media_entity_cleanup(&mipi_csi->sd.entity);

    return 0;
}

/**
 * @short of_device_id structure
 */
static const struct of_device_id dw_mipi_csi_of_match[] = {
    {
        .compatible = "snps,dw-mipi-csi"
    },
    { /* sentinel */ },
};
MODULE_DEVICE_TABLE(of, dw_mipi_csi_of_match);


/**
 * @short Platform driver structure
 */
static struct platform_driver __refdata dw_mipi_csi_pdrv = {
    .remove = mipi_csi_remove,
    .probe  = mipi_csi_probe,
    .driver   = {
        .name  = CSI_DEVICE_NAME,
        .owner = THIS_MODULE,
        .of_match_table = dw_mipi_csi_of_match,
    },
};
module_platform_driver(dw_mipi_csi_pdrv);
#else
static int dw_mipi_csi_parse_dt(struct mipi_csi_dev *dev, int index)
{
    dev->hw.num_lanes = g_csi_info[index].num_lanes;
    dev->hw.output_type = 0; //Only IPI output supported
    dev->hw.ipi_mode = g_csi_info[index].timing; //CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
    dev->hw.ipi_auto_flush = g_csi_info[index].auto_flush;
    //XXX:Color mode is fixed to 16-bit as per imgproc_Specificication_02042019.pdf
    dev->hw.ipi_color_mode = 0;//0 - 48-bit interface, 1 - 16-bit interface.
    dev->hw.ipi_color_mode = g_csi_info[index].interface;//0 - 48-bit interface, 1 - 16-bit interface.
    LOG_INFO(LOG_MOD_CSI, "IPI color mode :%d \n", dev->hw.ipi_color_mode);

    dev->hw.virtual_ch = g_csi_info[index].virt_ch;
    dev->index = index;
    return 0;
}

int mipi_csi_probe(int index, struct mipi_csi_dev *mipi_csi)
{
    int ret = -1;

    mutex_init(&mipi_csi->lock);

    // TODO: ethan remove
    spin_lock_init(&mipi_csi->slock);
    // TODO: ethan remove

    ret = dw_mipi_csi_parse_dt(mipi_csi, index);
    if (ret < 0)
        return ret;
    ret = snps_dphy_probe(&mipi_csi->phy, index); //Initialize DPHY
    if (ret < 0)
        return ret;

    // TODO: ethan remove
    mipi_csi->base_address = (void *)mipi_gbl_info[index].csi2_base; //update base address

    mipi_csi->ctrl_irq_number = mipi_gbl_info[index].irq_num; //update irq number
    if(mipi_csi->ctrl_irq_number <= 0){
        LOG_DEBUG(LOG_MOD_CSI,"IRQ number not set.\n");
        return mipi_csi->ctrl_irq_number;
    }

    //FIXME:Register IRQ routine

    mipi_csi->fmt = &dw_mipi_csi_formats[0];
    mipi_csi->format.code = dw_mipi_csi_formats[0].code;
    mipi_csi->format.width = MIN_WIDTH;
    mipi_csi->format.height = MIN_HEIGHT;

    dw_mipi_csi_mask_irq_power_off(mipi_csi);

    LOG_DEBUG(LOG_MOD_CSI,"DW MIPI CSI-2[%d: 0x%x] Host registered successfully \n", index, (unsigned int)mipi_csi->base_address);
    return 0;
}
#endif
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ramiro Oliveira <roliveir@synopsys.com>");
MODULE_DESCRIPTION("Synopys DW MIPI CSI-2 Host driver");
