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

#include "dw_csi_device.h"
#include "imagepipe.h"
#include "imgp_util.h"
#include "syna_device.h"
#include "imageProcGbl.h"

//TODO: ethan
//#include "missing_api.h"
void dw_mipi_csi_dphy_configure(struct dw_csi_device *dev);
void dw_mipi_csi_dphy_init();

void usleep(unsigned int us)
{
    int i;
    for (i = 0; i < (us * 100); i++);
}

unsigned int csi2_readl(unsigned long address)
{
    unsigned int data;

    data = IMGP_ReadReg(address);
    return data;
}

void csi2_writel(unsigned long address, unsigned long value)
{
    IMGP_WriteReg(NULL, address, value);
    return;
}

void dw_csi_device_soft_reset(struct dw_csi_device *dev)
{
    /**1. Soft reset DWC_mipicsi2_device by setting CSI2_RESETN.csi2_resetn_rw=1b0.*/
    csi2_writel (dev->base_address + CSI2_DEVICE_CSI2_RESETN_OS, 0x00);
}

static void  __attribute__((unused)) dw_mipi_csi_apb_reset(void)
{
    unsigned int data;

    /**1. Reset DWC_mipicsi2_device using the global reset presetn.
      *For information about presetn, see the “AMBA Slave Interface Signalssection
      *in the DWC MIPI CSI-2 Device Databook.*/
    data = csi2_readl(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET32imageProcGbl_SWRST_CTRL_presetn_csiTx(data, 0);
    csi2_writel(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, data);

    usleep(1000);

    SET32imageProcGbl_SWRST_CTRL_presetn_csiTx(data, 1);
    csi2_writel(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, data);
}

static void dw_csi_device_configure(struct dw_csi_device *dev, int index)
{
    unsigned int wdata, vc = 0;
    unsigned int ipi_lines;
    unsigned int ipi_offset[MAX_IPI_INSTANCE] = {CSI2_DEVICE_IPI1_OFFSET, CSI2_DEVICE_IPI2_OFFSET, CSI2_DEVICE_IPI3_OFFSET, CSI2_DEVICE_IPI4_OFFSET};

    // IPI lines takes all lines
    if(ipi_offset[index] < CSI2_DEVICE_IPI3_OFFSET) {
        //minimum ipi_lines for H2DV cases
#if TG_BYPASS
        ipi_lines = dev->data[index].vactive + 1;
        //controller timing
        //ipi_lines = dev->data[index].vactive + dev->data[index].vsa + dev->data[index].vbp + dev->data[index].vfp;
#else
        ipi_lines = dev->data[index].vactive + 1;
#endif
    }
    else {
        //ipi_lines = dev->data[index].vactive + dev->data[index].vsa + dev->data[index].vbp + dev->data[index].vfp + 1; //OLD TG config
        ipi_lines = dev->data[index].vactive + dev->data[index].vsa + dev->data[index].vbp + dev->data[index].vfp;
    }

    vc = index;
    wdata = ( ((dev->data[index].mode & 0x3) << 16 ) \
            | ((dev->data[index].frame_num_mode & 0x1 ) << 11) \
            | ((dev->data[index].line_num_mode & 0x3 ) << 9) \
            | ((dev->data[index].hsync_pkt_en & 1) << 8) \
            | ((vc & 0x3) << 6)\
            | ((dev->data[index].dt & 0x3F)));
    /* 31 - ipi_mode R/W
     * This field is to select the IPI mode: 0: Store and
     * Forward Mode Stores the full pixel packet before
     * forwarding. 1: Cut through Mode Initiates the HS
     * transmission to D/CPHY after delay the configured
     * cycles number. Makes use of very shallow memory.
     * Value After Reset: 0x0

     * 30:29 reserved_30_29 R
     * Reserved and read as zero.
     * Value After Reset: 0x0

     * 28:12 ipi_data_send_start R/W
     * This field configures the cycle number for start to
     * send data packet after the ipi_data_en is asserted in
     * Cut through Mode.
     * Value After Reset: 0x0


     * 11 ipi_frame_num_mode R/W
     * This field indicates the IPI frame number mode:
     * 0: Frame Number Zero mode.
     * 1: Frame Number Increments One mode.

     * 10:9 ipi_line_num_mode R/W
     * This field indicates IPI line number mode:
     * 00: Line Number Zero mode.
     * 01: Line Number Increments One mode.
     * 10: Line Number Increments Arbitrary Value mode.
     * 11: Reserved
     * Value After Reset: 0x0

     * 8 reserved_8 R
     * Reserved and read as zero.
     * Value After Reset: 0x0
     * 7:6 ipi_vc R/W
     * The Virtual Channel of IPI packet.
     * Value After Reset: 0x0

     * 5:0 ipi_dt R/W
     * The Data Type of IPI packet.
     */
    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_PKT_CFG_OS, wdata);
    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_MAX_FRAME_NUM_OS, 0xFF);

    //FIXME: update
    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_STEP_LINE_NUM_OS, 0x0);

    /* This field configures horizontal resolution for IPI.
     * For YUV,RGB and RAW, this field configures pixel
     * number of data packet for IPI; For User Defined Byte-based Data,
     * this field configures byte number of
     * data packet for IPI. */
    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_PIXELS_OS, dev->data[index].hactive & 0x1FFFF);

    /* This field configures line number of a frame for IPI
     * The step value must be greater than one. */
    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_LINES_OS, ipi_lines & 0x1FFFF);

    csi2_writel (dev->base_address + ipi_offset[index] + CSI2_DEVICE_IPI_DATA_SEND_START, dev->data[index].data_send_start & 0x1FFFF);

    return;
}

void dw_csi_device_wakeup(struct dw_csi_device *dev)
{
    /**5. Wake up DWC_mipicsi2_device by activating the csi2_resetn_rw field of the CSI2_RESETN register.*/
    csi2_writel (dev->base_address + CSI2_DEVICE_CSI2_RESETN_OS, 0x01);
}

void dw_csi_device_reconfigure(struct dw_csi_device *dev)
{
    int i;

    dw_csi_device_soft_reset(dev);

    for(i = 0; i < MAX_IPI_INSTANCE; i++) {
        if(dev->data[i].active) {
            /*Controller Configuration*/
            dw_csi_device_configure(dev, i);
        }
    }

    dw_csi_device_wakeup(dev);
}

void dw_csi_device_init(struct dw_csi_device *dev, unsigned char instance)
{
    //// TODO: ethan int i;

    if(instance >= MAX_IPI_INSTANCE)
        return;

    dw_csi_device_soft_reset(dev);

    /*PHY Configuration*/
    dw_mipi_csi_dphy_configure(dev);

    /*PHY Initialization*/
    dw_mipi_csi_dphy_init(/*dev*/); // TODO: ethan

    dw_csi_device_configure(dev, instance);
    /*Wake-upCore*/
    dw_csi_device_wakeup(dev);
}

void dw_csi_device_setconfig(struct dw_csi_device *dev, int index, dw_csi_config *config)
{
    if(index >= MAX_IPI_INSTANCE)
        return;

    //update parameters
    dev->lanes = config->lanes;
    dev->continuous_clock_mode = config->clk_mode;
    dev->datarate = config->mbps; 
    dev->data[index].dt = config->dt;
    dev->data[index].vc = config->vc;
    dev->data[index].hsync_pkt_en = config->hsync;
    if(config->hsync) {
        dev->data[index].line_num_mode = config->l_num;
    }
    else {
        dev->data[index].line_num_mode = 0;
    }
    dev->data[index].frame_num_mode = config->f_num;
    dev->data[index].mode = 2;

    dev->data[index].max_frame_num = 0;
    dev->data[index].start_line_num = 0;
    dev->data[index].step_line_num = 0;
    dev->data[index].data_send_start = 0;

    dev->data[index].frame_blanking = 0;

    dev->data[index].fb_insert_en = 0;
    dev->data[index].vact_insert_en = 0;

    dev->data[index].hactive = config->pkt_size;
    dev->data[index].hsa = config->hsa_time;
    dev->data[index].hbp = config->hbp_time;
    dev->data[index].hfp = config->hfp_time;

    dev->data[index].vsa = config->vsa_lines;
    dev->data[index].vbp = config->vbp_lines;
    dev->data[index].vactive = config->vactive_lines;
    dev->data[index].vfp = config->vfp_lines;
    dev->data[index].active = 1;
}

struct dw_csi_device *dw_csi_device_create(unsigned int base_addr)
{
    struct dw_csi_device *dev;
    int i;

    dev = malloc(sizeof(*dev));

    if(!dev) {
        printf("dw_csi_device_create failed\r\n");
        return NULL;
    }
    dev->base_address = base_addr;

    for(i = 0; i < MAX_IPI_INSTANCE; i++) {
        dev->data[i].active = 0;
    }
    return dev;
}
