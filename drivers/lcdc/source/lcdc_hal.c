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

/**
* \file    lcdc_hal.c
*
* \brief   This file contains the HAL implementation
*          for the LCDC driver, including low-level hardware interface functions
*          and register access routines.
*
*/

#include "vppGbl.h"
#include "avio.h"
#include "lcdc_regs.h"
#include "global.h"
#include "lcdc.h"
#include "lcdc_device.h"
#include "lcdc_hal.h"
#include "lcdc_log.h"
#include "lcdc_bcm.h"
#include "lcdc_fb.h"
#include "lcdc_dhub.h"
#include "syna_device.h"

#define lcdc_bitset(byte,nbit)   ((byte) |=  (1<<(nbit)))
#define lcdc_bitclear(byte,nbit) ((byte) &= ~(1<<(nbit)))
#define lcdc_bitflip(byte,nbit)  ((byte) ^=  (1<<(nbit)))
#define lcdc_bitcheck(byte,nbit) ((byte) &   (1<<(nbit)))

//BGRA output bitmap table for pixel reordering
unsigned char lcdc_bitmap_table[LCDC_PIXFMT_MAX][LCDC_PIX_ORDER_MAX][32] = {
    {//ARGB32 input
        {//Order
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //ARGB
        },
        {
            8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4 ,5, 6, 7, //ABGR
        },
        {
            16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, 24, 25, 26, 27, 28, 29, 30, 31, //RGBA
        },
        {
            0, 1, 2, 3, 4 ,5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, //BGRA
        }
    },
    { //ARGB32_PM
        {//Order
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //ARGB
        },
        {
            8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4 ,5, 6, 7, //ABGR
        },
        {
            16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, 24, 25, 26, 27, 28, 29, 30, 31, //RGBA
        },
        {
            0, 1, 2, 3, 4 ,5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, //BGRA
        }
    },
    { //RGB565
        {//Order
            11, 12, 13, 14, 15, 5, 6, 7, 8, 9, 10, 0, 1, 2, 3, 4, 27, 28, 29, 30, 31, 21, 22, 23, 24, 25, 26, 16, 17, 18, 19, 20, //RGB
        },
        {
            0, 1, 2, 3, 4 ,5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, //BGR
        },
        {
            11, 12, 13, 14, 15, 5, 6, 7, 8, 9, 10, 0, 1, 2, 3, 4, 27, 28, 29, 30, 31, 21, 22, 23, 24, 25, 26, 16, 17, 18, 19, 20, //RGB
        },
        {
            0, 1, 2, 3, 4 ,5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, //BGR
        }
    },
    { //RGB888
        {//Order
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //RGB
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7,8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,  //BGR
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //RGB
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7,8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,  //BGR
        }
    },
    { //YUV444
        {//Order
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //RGB
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7,8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,  //BGR
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 16, 17, 18, 19, 20, 21, 22, 23, 8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4 ,5, 6, 7, //RGB
        },
        {
            24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7,8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,  //BGR
        }
    }
};

#define DHUB_DONE_INTR_EN    0
#define BCM_REG_REGION(addr)            ((addr-0xD0000000) + 0xF0000000)

#define START_2NDDMA(dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, cfgQ) \
        dhub2nd_channel_cfg((HDL_dhub2d *)(uintptr_t)dhubID, dmaID, start_addr, burst, step1, size1, step2, size2, 0, 0, DHUB_DONE_INTR_EN, 1, (UNSG32 (*)[2])(uintptr_t)cfgQ)

#define LCDC_SETF(regvar, field, val) \
        ((regvar) = ((regvar) & LCDC_##field##_CLEAR) | LCDC_##field##_SET(val))

#define VPPGBL_SETF(regvar, field, val) \
        ((regvar) = ((regvar) & VPPGBL_##field##_CLEAR) | VPPGBL_##field##_SET(val))

// Forward declarations
static void lcdc_config_csc(lcdc_device_t *dev, VBUF_INFO *pinfo);
static void lcdc_ups420to422_enable(lcdc_device_t *dev, int enable);
static void lcdc_ups422to444_enable(lcdc_device_t *dev, int enable);
static void lcdc_dlr_setbitmap(lcdc_device_t *dev, int src_fmt, int order);
static void lcdc_dlr_setdisplay_bpp(lcdc_device_t *dev, int srcfmt, int m_bits_per_pixel, int move_alpha);

static int lcdc_dhub_addr(unsigned int *addr)
{
    uint32_t translated = 0U;
    if ((addr == NULL) ||
           (disp_addr_xlat(*addr, &translated) != 0)) {
        return -1;
    }
    *addr = (unsigned int)translated;
    return 0;
}

void lcdc_writel(lcdc_device_t *dev, unsigned long addr, unsigned long val)
{
    addr += dev->base_addr;

    if(dev->res.bcm_enable) {
        addr = BCM_REG_REGION(addr);
        LCDC_BCMBUF_Write(dev->res.bcm_buffers.current, addr, val);
    }
    else {
        BFM_HOST_Bus_Write32(addr, val);
    }
    //LOG_INFO(LOG_MOD_LCDC, "lcdc_writel [0x%x]: 0x%x <= 0x%x\r\n", dev, addr, val);
}

void lcdc_sw_reset(unsigned int sel)
{
    unsigned int swrst;
    unsigned int addr;
    LOG_INFO(LOG_MOD_LCDC, "LCDC SW Reset SEL %d \n", sel);

    addr = VPP_GBL_BASE + VPPGBL_SWRST_CTRL_OFFSET;
    BFM_HOST_Bus_Read32(addr, &swrst);
    if(sel == 0)
        VPPGBL_SETF(swrst, SWRST_CTRL__DPISYNCRSTN, 0);
    else if(sel == 1)
        VPPGBL_SETF(swrst, SWRST_CTRL__LCDC2SYNCRSTN, 0);
    else if(sel == 2)
        VPPGBL_SETF(swrst, SWRST_CTRL__LCDC2SYSSYNCRSTN, 0);
    BFM_HOST_Bus_Write32(addr, swrst);

    if(sel == 0)
        VPPGBL_SETF(swrst, SWRST_CTRL__DPISYNCRSTN, 1);
    else if(sel == 1)
        VPPGBL_SETF(swrst, SWRST_CTRL__LCDC2SYNCRSTN, 1);
    else if(sel == 2)
        VPPGBL_SETF(swrst, SWRST_CTRL__LCDC2SYSSYNCRSTN, 1);
    BFM_HOST_Bus_Write32(addr, swrst);
}

void lcdc_stop(lcdc_device_t *dev)
{
   lcdc_writel(dev, LCDC_REG_LCDCCR, 0);
}

void lcdc_dlr_startClient(lcdc_device_t *dev, int scrfmt) {
    unsigned int ctrl3 = 0;
    ctrl3 |= LCDC_CTRL3__CLIENTR0_START_SET(1);
    if((scrfmt == LCDC_PIXFMT_YUV422_SP) || (scrfmt == LCDC_PIXFMT_YUV420_SP)) {
        ctrl3 |= LCDC_CTRL3__CLIENTR1_START_SET(1);
    }
    lcdc_writel(dev, LCDC_CTRL3_OFFSET, ctrl3);
}

void lcdc_dlr_clearClient(lcdc_device_t *dev, int scrfmt) {
    unsigned int ctrl3 = 0;
    ctrl3 |= LCDC_CTRL3__CLIENTR0_CLEAR_SET(1);
    if((scrfmt == LCDC_PIXFMT_YUV422_SP) || (scrfmt == LCDC_PIXFMT_YUV420_SP)) {
        ctrl3 |= LCDC_CTRL3__CLIENTR1_CLEAR_SET(1);
    }
    lcdc_writel(dev, LCDC_CTRL3_OFFSET, ctrl3);
}

void lcdc_dlr_clearTg(lcdc_device_t *dev)
{
    unsigned int dynctrl_nf0;
    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_DYNCTRL_NF0_OFFSET, &dynctrl_nf0);
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__TG_CLEAR, 1);
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__TG_START, 0);
    lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
}

void lcdc_dlr_startTg(lcdc_device_t *dev)
{
    unsigned int dynctrl_nf0;
    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_DYNCTRL_NF0_OFFSET, &dynctrl_nf0);
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__TG_CLEAR, 0);
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__TG_START, 1);
    lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
}

void lcdc_dlr_fifoflush(lcdc_device_t *dev, VBUF_INFO *pinfo)
{
    unsigned int dynctrl_nf0;
    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_DYNCTRL_NF0_OFFSET, &dynctrl_nf0);
    //flush fifo every frame boundary
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__FIFO_FLUSH, 1);
    lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
    LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__FIFO_FLUSH, 0);
    lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
    if(pinfo->m_srcfmt == LCDC_PIXFMT_1BPP) {
        LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH, 1);
        lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
        LCDC_SETF(dynctrl_nf0, DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH, 0);
        lcdc_writel(dev, LCDC_DYNCTRL_NF0_OFFSET, dynctrl_nf0);
    }
}

static void lcdc_dlr_start2DDMA(lcdc_device_t *dev, VBUF_INFO *pinfo)
{
    int *cfgQ = NULL;
    int *cfgQ_shadow = NULL;
    int *cfgQ_len = NULL;
    unsigned int start_addr, start_addr_uv;
    unsigned int stride, yuvsp_div = 0;
    unsigned int width_byte;

    start_addr = (unsigned int)(uintptr_t)pinfo->m_pbuf_start;
    start_addr_uv = (unsigned int)(uintptr_t)pinfo->m_buf_pbuf_start_UV;

    if(pinfo->m_srcfmt == LCDC_PIXFMT_YUV422_SP)
        yuvsp_div = 1;
    else if(pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP)
        yuvsp_div = 2;

    if (lcdc_dhub_addr(&start_addr) != 0) {
        LOG_INFO(LOG_MOD_LCDC, "lcdc_dlr_start2DDMA: invalid Y addr\r\n");
        return;
    }
    if (yuvsp_div && (lcdc_dhub_addr(&start_addr_uv) != 0)) {
        LOG_INFO(LOG_MOD_LCDC, "lcdc_dlr_start2DDMA: invalid UV addr\r\n");
        return;
    }

    if(pinfo->m_srcfmt == LCDC_PIXFMT_1BPP) {
        width_byte = (pinfo->m_content_width + 7)/8;
        stride = pinfo->m_buf_stride;
    }
    else {
        width_byte = (pinfo->m_content_width * pinfo->m_bits_per_pixel)/8;
        stride = (width_byte + 15)/16; /*16-byte alignment*/
        stride = stride * 16;
    }

    if(dev->res.bcm_enable) {
        cfgQ_shadow = dev->res.dma_config_queues.current->addr;
        cfgQ_len = &dev->res.dma_config_queues.current->len;
        cfgQ = cfgQ_shadow + *cfgQ_len * 2;

        *cfgQ_len += START_2NDDMA(dev->dhubID, dev->dmaRID_Y_R, start_addr, width_byte, width_byte, 1, stride, pinfo->m_content_height, cfgQ);

        if(yuvsp_div) {
            cfgQ = cfgQ_shadow + *cfgQ_len * 2;
            *cfgQ_len += START_2NDDMA(dev->dhubID, dev->dmaRID_C_R, start_addr_uv, width_byte, width_byte, 1, stride, pinfo->m_content_height/yuvsp_div, cfgQ);
        }
    }
    else {
        START_2NDDMA(dev->dhubID, dev->dmaRID_Y_R, start_addr, width_byte, width_byte, 1, stride, pinfo->m_content_height, NULL);
        if(yuvsp_div) {
            START_2NDDMA(dev->dhubID, dev->dmaRID_C_R, start_addr_uv, width_byte, width_byte, 1, stride, pinfo->m_content_height/yuvsp_div, NULL);
        }
    }
}

void lcdc_dlr_start(lcdc_device_t *dev, VBUF_INFO *pinfo, lcdc_display_config_t *dispcfg) {
    unsigned int ctrl1;
    unsigned int ctrl2;
    unsigned int nf0_ctrl2;
    unsigned int res_1b;
    unsigned int width, height, xpos, ypos;
    unsigned int data;

    // Format detection array for different pixel formats
    unsigned int idata_format_sel[LCDC_PIXFMT_MAX] = {0x4, 0x4, 0x2, 0x3, 0x3, 0x0, 0x1, 0x1, 0x5};

    width = pinfo->m_content_width;
    height = pinfo->m_content_height;
    xpos = dispcfg->position & 0xFFFF;
    ypos = dispcfg->position >> 16;
    if((xpos + width > dispcfg->timing.width) || (ypos + height > dispcfg->timing.height)) {
        xpos = 0; ypos = 0;
    }

    // Check if format or dimensions changed - trigger reconfiguration
    if((pinfo->m_srcfmt != dev->m_srcfmt) || (pinfo->m_order != dev->m_order) ||
       (pinfo->scale_mode != dev->m_1bpp_scl) ||
       (pinfo->m_content_width != dev->content_width) ||
       (pinfo->m_content_height != dev->content_height) || (dev->updateCfg == 1)) {

        ctrl2 = 0;
        nf0_ctrl2 = 0;
        dev->updateCfg = 0;
        ctrl2 |= LCDC_CTRL2__FLUSHCNT_R0_SET(0x5);
        nf0_ctrl2 |= LCDC_CTRL2_NF0__FLUSHCNT_R1_SET(0x5);

        // Pack selection based on bits per pixel
        if((pinfo->m_bits_per_pixel == 32) || ((pinfo->m_bits_per_pixel == 16) &&
           (pinfo->m_srcfmt == LCDC_PIXFMT_RGB565))) {
            ctrl2 |= LCDC_CTRL2__PACKSEL_R0_SET(0); //32-bit packing
        }
        else if(pinfo->m_bits_per_pixel == 24) {
            ctrl2 |= LCDC_CTRL2__PACKSEL_R0_SET(1); //24-bit packing
        }
        else if(pinfo->m_bits_per_pixel == 16) {
            ctrl2 |= LCDC_CTRL2__PACKSEL_R0_SET(2); //16-bit packing
        }
        else {
            ctrl2 |= LCDC_CTRL2__PACKSEL_R0_SET(3); //8-bit packing
        }

        // Special handling for 1BPP format - use original implementation
        if( pinfo->m_srcfmt == LCDC_PIXFMT_1BPP ) {
            LCDC_SETF(ctrl2, CTRL2__PACKSEL_R0, 4); //1-bit packing

            // Use original 1BPP scaling logic with scale_mode
            if( pinfo->scale_mode == 1 ) width = pinfo->m_content_width*2;
            if( pinfo->scale_mode == 2 ) height = pinfo->m_content_height*2;
            if( pinfo->scale_mode == 3 ) {
                width = pinfo->m_content_width*2;
                height = pinfo->m_content_height*2;
            }

            res_1b = LCDC_LCDC_1BIT_RESOLUTION__HSIZE_SET(width) |
                     LCDC_LCDC_1BIT_RESOLUTION__VSIZE_SET(height);
            lcdc_writel(dev, LCDC_LCDC_1BIT_RESOLUTION_OFFSET, res_1b);
            lcdc_writel(dev, LCDC_LCDC_1BIT_COLOR_0_OFFSET, dispcfg->color_1bpp_0);
            lcdc_writel(dev, LCDC_LCDC_1BIT_COLOR_1_OFFSET, dispcfg->color_1bpp_1);
        }

        // Handle planar YUV formats
        if(( pinfo->m_srcfmt == LCDC_PIXFMT_YUV422_SP) || ( pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP ))
            LCDC_SETF(nf0_ctrl2, CTRL2_NF0__PACKSEL_R1, 0);

        // Configure pixel line totals and word totals
        LCDC_SETF(ctrl2, CTRL2__PIXLINETOT_R0, pinfo->m_content_width);
        LCDC_SETF(nf0_ctrl2, CTRL2_NF0__PIXLINETOT_R1, pinfo->m_content_width);
        ctrl1 = (pinfo->m_content_width * pinfo->m_bits_per_pixel)/8;

        if(ctrl1 % 16) {
            LCDC_SETF(ctrl2, CTRL2__NONSTDRESEN_R0, 1);
            LCDC_SETF(nf0_ctrl2, CTRL2_NF0__NONSTDRESEN_R1, 1);
            ctrl1 = ctrl1/16 + 1;
        }
        else {
             LCDC_SETF(ctrl2, CTRL2__NONSTDRESEN_R0, 0);
             LCDC_SETF(nf0_ctrl2, CTRL2_NF0__NONSTDRESEN_R1, 0);
             ctrl1 = ctrl1/16;
        }
        ctrl1 *= pinfo->m_content_height;
        lcdc_writel(dev, LCDC_CTRL1_OFFSET, ctrl1);
        lcdc_writel(dev, LCDC_CTRL2_OFFSET, ctrl2);

        // Configure CTRL3 settings
        data = 0;
        data |= LCDC_CTRL3_NF0__CLKEN_CTRL0_SET(1);
        data |= LCDC_CTRL3_NF0__CLKEN_CTRL2_SET(1);
        data |= LCDC_CTRL3_NF0__CLKEN_CTRL3_SET(1);
        LCDC_SETF(data, CTRL3_NF0__CLKEN_CTRL1, 0);

        if (pinfo->m_srcfmt > LCDC_PIXFMT_RGB888) {
            LCDC_SETF(data, CTRL3_NF0__DHUB_READ_BACK_COMP, 0);
            if((pinfo->m_srcfmt == LCDC_PIXFMT_YUV422_SP) || (pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP)) {
                //dual client formats
                LCDC_SETF(data, CTRL3_NF0__CLKEN_CTRL1, 1);
                if(pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP)
                    ctrl1 = ctrl1/2;
                lcdc_writel(dev, LCDC_CTRL1_NF0_OFFSET, ctrl1);
                lcdc_writel(dev, LCDC_CTRL2_NF0_OFFSET, nf0_ctrl2);

                LCDC_SETF(data, CTRL3_NF0__RD_MASK_INITVAL0, 1);
                LCDC_SETF(data, CTRL3_NF0__RD_MASK_INITVAL1, 1);
                LCDC_SETF(data, CTRL3_NF0__CHROMA_RE, 1);
                if(pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP)
                   LCDC_SETF(data, CTRL3_NF0__CHROMA_MASK_EN, 1);
                else
                   LCDC_SETF(data, CTRL3_NF0__CHROMA_MASK_EN, 0);
            }
        }
        else {
            LCDC_SETF(data, CTRL3_NF0__DHUB_READ_BACK_COMP, 1); //Legacy mode for RGB
        }
        lcdc_writel(dev, LCDC_CTRL3_NF0_OFFSET, data);

        // Configure CTRL4 settings
        data = 0;
        data |= LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_SET(idata_format_sel[pinfo->m_srcfmt]);
        data |= LCDC_CTRL4_NF0__UPS420_BYPASS_SET(1);
        data |= LCDC_CTRL4_NF0__UPS422_BYPASS_SET(1);

        // Handle 1BPP scaling - use original scale_mode
        if(pinfo->m_srcfmt == LCDC_PIXFMT_1BPP) {
            LCDC_SETF(data, CTRL4_NF0__LCDC_1BIT_SCALE, pinfo->scale_mode);
        }

        if((pinfo->m_srcfmt <= LCDC_PIXFMT_RGB888)||(pinfo->m_srcfmt == LCDC_PIXFMT_1BPP)) {
            data |= LCDC_CTRL4_NF0__CSC_BYPASS_SET(1);
            data |= LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_SET(1); /* For 1BPP always 1 */
        }
        else {
            //configure CSC for YUV formats
            lcdc_config_csc(dev, pinfo);
            LCDC_SETF(data, CTRL4_NF0__CSC_BYPASS, 0);
            LCDC_SETF(data, CTRL4_NF0__OUT_FIFO_IN_SEL, 0);

            if(pinfo->m_srcfmt == LCDC_PIXFMT_YUV420_SP) {
                LCDC_SETF(data, CTRL4_NF0__UPS420_BYPASS, 0);
                LCDC_SETF(data, CTRL4_NF0__UPS422_BYPASS, 0);
                lcdc_ups420to422_enable(dev, 1);
                lcdc_ups422to444_enable(dev, 1);
            }
            else if ((pinfo->m_srcfmt == LCDC_PIXFMT_YUV422_SP) || (pinfo->m_srcfmt == LCDC_PIXFMT_YUV422)) {
                LCDC_SETF(data, CTRL4_NF0__UPS422_BYPASS, 0);
                lcdc_ups422to444_enable(dev, 1);
            }
        }
        lcdc_writel(dev, LCDC_CTRL4_NF0_OFFSET, data);

        // Configure display BPP and bitmap settings
        lcdc_dlr_setdisplay_bpp(dev, pinfo->m_srcfmt, pinfo->m_bits_per_pixel, 1);

        // Set plane position - 1BPP scaling already handled above

        lcdc_writel(dev, LCDC_REG_INDXSR, width - 1);
        lcdc_writel(dev, LCDC_REG_INDYSR, height - 1);
        lcdc_writel(dev, LCDC_REG_DISPXSPOSR, xpos);
        lcdc_writel(dev, LCDC_REG_DISPYSPOS1R, ypos);
        lcdc_writel(dev, LCDC_REG_DISPXEPOSR, xpos + width - 1);
        lcdc_writel(dev, LCDC_REG_DISPYEPOS1R, ypos + height - 1);

        // Configure bitmap for pixel reordering
        lcdc_dlr_setbitmap(dev, pinfo->m_srcfmt, pinfo->m_order);

        if(pinfo->m_content_width != dispcfg->timing.width || pinfo->m_content_height != dispcfg->timing.height) {
            lcdc_writel(dev, LCDC_REG_BACKCPR, dispcfg->background_color);
        }

        // Update device state
        dev->m_srcfmt = pinfo->m_srcfmt;
        dev->m_order = pinfo->m_order;
        dev->m_1bpp_scl = pinfo->scale_mode;
        dev->content_width = pinfo->m_content_width;
        dev->content_height = pinfo->m_content_height;
    }

    lcdc_dlr_fifoflush(dev, pinfo);
    lcdc_dlr_start2DDMA(dev, pinfo);
}

void lcdc_dlr_handler(lcdc_device_t *dev, lcdc_display_config_t *dispcfg) {
    VBUF_INFO *pinfo;
    pinfo = lcdc_dlr_frameupdate(dev); //update current frame
    if(pinfo) {
        lcdc_dlr_clearTg(dev);
        lcdc_dlr_clearClient(dev, pinfo->m_srcfmt); //client clear
        lcdc_dlr_start(dev, pinfo, dispcfg); //start channel data loader
        lcdc_dlr_startClient(dev, pinfo->m_srcfmt); //client start
        lcdc_dlr_startTg(dev);
    }
}

void lcdc_config_dlr(lcdc_device_t *dev, lcdc_display_config_t *dispcfg)
{
    lcdc_dlr_handler(dev, dispcfg);
    lcdc_writel(dev, LCDC_REG_PARUP, 1);
    lcdc_writel(dev, LCDC_REG_LCDCCR, 1);
    lcdc_writel(dev, LCDC_REG_DISPCR, 1);
    lcdc_writel(dev, LCDC_REG_LCDCCR, 1);
}

/**
 * \brief Configure bitmap table for pixel reordering
 * \param[in] dev LCDC device handle
 * \param[in] src_fmt Source pixel format
 * \param[in] order Pixel order
 */
static void lcdc_dlr_setbitmap(lcdc_device_t *dev, int src_fmt, int order) {
    unsigned char *bitmap_table = NULL;
    unsigned int ctrl4;

    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_CTRL4_OFFSET, &ctrl4);

    if(src_fmt >= LCDC_PIXFMT_YUV444) {
        LCDC_SETF(ctrl4, CTRL4__BITMAP32_EN_R0, 0);
        LCDC_SETF(ctrl4, CTRL4__BITMAP32_EN_R1, 0);
        lcdc_writel(dev, LCDC_CTRL4_OFFSET, ctrl4);
    }
    else {
        unsigned int sel;
        int index = 0;

        DISP_LOG_INFO("setbitmap: fmt: %d order: %d\r\n", src_fmt, order);
        LCDC_SETF(ctrl4, CTRL4__BITMAP32_EN_R0, 1);
        LCDC_SETF(ctrl4, CTRL4__BITMAP32_EN_R1, 1);
        lcdc_writel(dev, LCDC_CTRL4_OFFSET, ctrl4);

        bitmap_table = &lcdc_bitmap_table[src_fmt][order][0];

        /* Each LCDC_BITMAP32_CTRL_R{0,1}_SEL[1-5] register packs six 5-bit
         * bitmap_table entries at bit offsets 0,5,10,15,20,25. */
        do {
            sel = ((unsigned int)bitmap_table[index + 0] << 0)  |
                  ((unsigned int)bitmap_table[index + 1] << 5)  |
                  ((unsigned int)bitmap_table[index + 2] << 10) |
                  ((unsigned int)bitmap_table[index + 3] << 15) |
                  ((unsigned int)bitmap_table[index + 4] << 20) |
                  ((unsigned int)bitmap_table[index + 5] << 25);
            lcdc_writel(dev, LCDC_BITMAP32_CTRL_R0_SEL_OFFSET + 4 * (index / 6), sel);
            lcdc_writel(dev, LCDC_BITMAP32_CTRL_R1_SEL_OFFSET + 4 * (index / 6), sel);
            index += 6;
        }while(index < 30);

        /* Last (partial) register only packs the two remaining entries
         * (bit_pos30/31) at bit offsets 0 and 5. */
        sel = ((unsigned int)bitmap_table[index + 0] << 0) |
              ((unsigned int)bitmap_table[index + 1] << 5);
        lcdc_writel(dev, LCDC_BITMAP32_CTRL_R0_SEL_OFFSET + 4 * (index / 6), sel);
        lcdc_writel(dev, LCDC_BITMAP32_CTRL_R1_SEL_OFFSET + 4 * (index / 6), sel);
    }
}

/**
 * \brief Configure display BPP settings
 * \param[in] dev LCDC device handle
 * \param[in] srcfmt Source format
 * \param[in] m_bits_per_pixel Bits per pixel
 * \param[in] move_alpha Alpha channel handling
 */
static void lcdc_dlr_setdisplay_bpp(lcdc_device_t *dev, int srcfmt, int m_bits_per_pixel, int move_alpha)
{
    unsigned int bpp = 0;

    if(m_bits_per_pixel != 16){
        bpp = 1;
        if(m_bits_per_pixel == 24) {
            //Bit map setting for RGB888
            bpp |= 1 << 4;
        }
        else if(m_bits_per_pixel == 32){
            //Bit map setting = A[31:24] B[23:16] G[15:8] R[7:0]
            bpp |= 1 << 4;

            //MSB Alpha
            if (move_alpha)
                bpp |= 1 << 3;
        }
    }

    if(srcfmt >= LCDC_PIXFMT_YUV444) {
        bpp = 0x19;  /* for all YUV inputs & 1bpp */
    }

    //Input type mode register (IBCR)
    lcdc_writel(dev, LCDC_REG_INTMR, bpp);
}

/**
 * \brief Configure Color Space Conversion for YUV formats
 * \param[in] dev LCDC device handle
 * \param[in] pinfo Video buffer information
 */
#define CSC_SWIZZLE_RGB     0
#define CSC_SWIZZLE_RBG     1
#define CSC_SWIZZLE_GRB     2
#define CSC_SWIZZLE_GBR     3
#define CSC_SWIZZLE_BGR     4
#define CSC_SWIZZLE_BRG     5

#define YUV444_ORDER_UYV    0
#define YUV444_ORDER_VYU    1
#define YUV444_ORDER_YUV    2
#define YUV444_ORDER_VUY    3

#define YUV422_ORDER_UYVY   0
#define YUV422_ORDER_VYUY   1
#define YUV422_ORDER_YUYV   2
#define YUV422_ORDER_YVYU   3

static void lcdc_config_csc(lcdc_device_t *dev, VBUF_INFO *pinfo)
{
    unsigned int coeff, offset;
    unsigned int in_swizzle = CSC_SWIZZLE_RGB;
    unsigned int out_swizzle = CSC_SWIZZLE_BGR;
    unsigned int bt709_csc_coeff[9] = {0x21C8,    0x12A0,    0x0,
                                       0x10368,   0x12A0,    0x10888,
                                       0x0,       0x12A0,    0x1CB0};
    unsigned int bt709_csc_offset[3] = { 0x8243E6,  0x009A6E,  0x81F1B4 };

    if (pinfo->m_srcfmt == LCDC_PIXFMT_YUV444) {
        if (pinfo->m_order == YUV444_ORDER_YUV) {
            in_swizzle = CSC_SWIZZLE_GRB;
            out_swizzle = CSC_SWIZZLE_RGB;
        } else if (pinfo->m_order == YUV444_ORDER_VYU) {
            in_swizzle = CSC_SWIZZLE_BGR;
            out_swizzle = CSC_SWIZZLE_RGB;
        } else if (pinfo->m_order == YUV444_ORDER_UYV) {
            in_swizzle = CSC_SWIZZLE_BGR;
            out_swizzle = CSC_SWIZZLE_BGR;
        } else {
            in_swizzle = CSC_SWIZZLE_RBG;
            out_swizzle = CSC_SWIZZLE_BGR;
        }
    } else { /* YUV422, YUV422SP, YUV420SP */
        if ((pinfo->m_order == YUV422_ORDER_UYVY) || (pinfo->m_order == YUV422_ORDER_YUYV)) {
            in_swizzle = CSC_SWIZZLE_BGR;
            out_swizzle = CSC_SWIZZLE_RGB;
        } else if ((pinfo->m_order == YUV422_ORDER_VYUY) || (pinfo->m_order == YUV422_ORDER_YVYU)) {
            in_swizzle = CSC_SWIZZLE_BGR;
            out_swizzle = CSC_SWIZZLE_BGR;
        }
        if ((pinfo->m_srcfmt == LCDC_PIXFMT_YUV422) &&
            ((pinfo->m_order == YUV422_ORDER_YUYV) || (pinfo->m_order == YUV422_ORDER_YVYU))) {
            /* KLMTH-376 : register value 6 or 7 can be used for Y and U/V placement swap for 422packed input formats form dhub */
            unsigned int ctrl4_nf0;
            BFM_HOST_Bus_Read32(dev->base_addr + LCDC_CTRL4_NF0_OFFSET, &ctrl4_nf0);
            LCDC_SETF(ctrl4_nf0, CTRL4_NF0__IDATA_FORMAT_SEL, 0x6);
            lcdc_writel(dev, LCDC_CTRL4_NF0_OFFSET, ctrl4_nf0);
        }
    }

    unsigned int ctrl4_nf0;
    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_CTRL4_NF0_OFFSET, &ctrl4_nf0);
    LCDC_SETF(ctrl4_nf0, CTRL4_NF0__CSC_IN_SWIZZLE, in_swizzle);
    LCDC_SETF(ctrl4_nf0, CTRL4_NF0__CSC_SWIZZLE, out_swizzle);
    lcdc_writel(dev, LCDC_CTRL4_NF0_OFFSET, ctrl4_nf0);

    for(coeff = 0; coeff < 9; coeff++) {
        lcdc_writel(dev, LCDC_CSC_CFG0_OFFSET + coeff * 4, bt709_csc_coeff[coeff]);
    }
    for(offset = 0; offset < 3; offset++) {
        lcdc_writel(dev, LCDC_CSC_CFG9_OFFSET + offset * 4, bt709_csc_offset[offset]);
    }
}

/**
 * \brief Enable/disable 422 to 444 upsampling
 * \param[in] dev LCDC device handle
 * \param[in] enable Enable flag
 */
static void lcdc_ups422to444_enable(lcdc_device_t *dev, int enable)
{
    if(enable) {
        lcdc_writel(dev, LCDC_UPS8_CFG0_OFFSET, 0x01);
    }
    else {
        lcdc_writel(dev, LCDC_UPS8_CFG0_OFFSET, 0x00);
    }
}

/**
 * \brief Enable/disable 420 to 422 upsampling
 * \param[in] dev LCDC device handle
 * \param[in] enable Enable flag
 */
static void lcdc_ups420to422_enable(lcdc_device_t *dev, int enable)
{
    unsigned int value, xres;
    unsigned int t_ups_sp_cfg5;
    unsigned int t_ups_sp_cfg7;

    // Use display config values - simplified for MCU implementation
    xres = 640; // Default width, should be passed from display config
    t_ups_sp_cfg5 = LCDC_UPS420_SP_CFG5__HRES_REGS_SET(400) |
                    LCDC_UPS420_SP_CFG5__HTOT_REGS_SET(xres) |
                    LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_SET(1);
    t_ups_sp_cfg7 = LCDC_UPS420_SP_CFG7__VRES_REGS_SET(640);
    lcdc_writel(dev, LCDC_UPS420_SP_CFG5_OFFSET, t_ups_sp_cfg5);
    lcdc_writel(dev, LCDC_UPS420_SP_CFG7_OFFSET, t_ups_sp_cfg7);

    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_UPS420_SP_CFG0_OFFSET, &value);
    if(enable) {
        LCDC_SETF(value, UPS420_SP_CFG0__ENABLE, 1);
    }
    else {
        LCDC_SETF(value, UPS420_SP_CFG0__ENABLE, 0);
    }
    lcdc_writel(dev, LCDC_UPS420_SP_CFG0_OFFSET, value);
}

void lcdc_interrupt_enable(void)
{
    unsigned int addr;
    unsigned int lcdc_intr;
    unsigned int lcdc_ctrl5;

    addr = VPP_GBL_BASE + VPPGBL_INTR_CTRL_OFFSET;
    BFM_HOST_Bus_Read32(addr, &lcdc_intr);
    VPPGBL_SETF(lcdc_intr, INTR_CTRL__MIPI_INT_EN, 1);
    VPPGBL_SETF(lcdc_intr, INTR_CTRL__LCDC2_INT_EN, 1);
    VPPGBL_SETF(lcdc_intr, INTR_CTRL__BCM_INVALID_INT_EN, 0);
    BFM_HOST_Bus_Write32(addr, lcdc_intr);

    addr = LCDC2_REG_BASE + LCDC_CTRL5_OFFSET;
    BFM_HOST_Bus_Read32(addr, &lcdc_ctrl5);
    LCDC_SETF(lcdc_ctrl5, CTRL5__AUTO_INT_CLEAR_SEL, 0x3);
    BFM_HOST_Bus_Write32(addr, lcdc_ctrl5);
}

void lcdc_irq(lcdc_device_t *dev, lcdc_display_config_t *dCfg)
{
    unsigned int stat;
    unsigned int dispir;

    /* read & clear active interrupts */
    BFM_HOST_Bus_Read32(dev->base_addr + LCDC_REG_INTSR, &stat);
    BFM_HOST_Bus_Write32(dev->base_addr + LCDC_REG_INTSR, stat); //clear

    if (stat & INT_FRAME_DONE) {
        ++dev->interrupt_count;

        LCDC_BCM_Lock(&dev->res);
        lcdc_dlr_handler(dev, dCfg);
        lcdc_writel(dev, LCDC_REG_PARUP, 1);
        if(dCfg->frame_sync_type == FRAME_SYNC_TE) { //DSI command mode
            lcdc_writel(dev, LCDC_REG_DISPCR, 1);
            BFM_HOST_Bus_Read32(dev->base_addr + LCDC_REG_DISPIR, &dispir);
            lcdc_writel(dev, LCDC_REG_DISPIR, dispir|LCDC_DSI_CMD_MODE);
            lcdc_writel(dev, LCDC_REG_LCDCCR, 1);
        }
        LCDC_BCM_Unlock(&dev->res, 1);
        stat &= (~INT_FRAME_DONE);
    }
    if (stat & INT_FRAME_START)
        stat &= (~INT_FRAME_START);
    /* handle error interrupts */
    if (stat & INT_UNDERRUN) {
        stat &= (~INT_UNDERRUN);
        dev->underrun_count++;
    }
}

