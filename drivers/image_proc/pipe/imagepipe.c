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

/// @file imagepipe.c

#include <string.h>
#include <math.h>
#include "imgproc.h"
#include "img_pipeline.h"
#include "imagepipe.h"
#include "imgp_util.h"
#include "sr100_memmap.h"
#include "global.h"
#include "imageProcGbl.h"
#include "imgPipe.h"
#include "imageProc.h"
#include "dw_mipi_csi_wrapper.h"
#include "imgproc_bcmbuf.h"
//#include "sr100_irq.h"

// TODO: ethan 
//#include "diag_gic.h"
#include "missing_api.h"

#include "imgproc_api_dhub.h"
#include "osal_shm.h"
#include "imgproc_common.h"
//#include "diag_misc.h"
#include "imgproc_com.h"
#ifdef CSI_DEV
#include "dw_csi_device.h"
#endif

extern HDL_dhub2d IMGP_dhubHandle;

#define IS_EOF_IRQ(a) a // sample test data
#define IS_ERR_IRQ(a) a // sample test data
#define IS_DH2DEV_ACTIVE(pl)   (pl == IMGP_DHUB_TO_DV)
#define IS_HOST2DH_ACTIVE(pl)  (pl == IMGP_CSI2HOST_TO_DH)
#define IS_HOST2DEV_ACTIVE(pl) (pl == IMGP_CSI2HOST_TO_DV)
#define IS_IMGRESTODH_ACTIVE(pl) (pl == IMGP_CSI2IMGRES_TO_DH_LPSENSE)

/**
 * Enable CPU interrupt
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_enable_irq(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl, uint8_t host_id)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t gintr_ctrl;
    uint32_t irq_en;
    uint32_t sink_index;

    if (IS_HOST2DH_ACTIVE(pl) ) {
        sink_index = SINK_DHUB;
    } else if (IS_IMGRESTODH_ACTIVE(pl) ) {
        sink_index = SINK_IMGRES;
    } else if (IS_DH2DEV_ACTIVE(pl) || IS_HOST2DEV_ACTIVE(pl) ) {
        sink_index = SINK_DEV;
    } else {
        sink_index = SINK_LPSENSE;
    } 

    if (ctx->p_curr_bcmq[sink_index] != NULL) {
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    }
    irq_en = IMGP_ReadReg(IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN);
    gintr_ctrl = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL);
    if (pl == IMGP_DHUB_TO_DV) {
        // Dhub to Device
        SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_DH2DV_EOF, bIMGPIPE_IRQEN_DH2DV_EOF);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_dh2dv_eof_irq_en,
                                         bimageProcGbl_INTR_CTRL_dh2dv_eof_irq_en);
    }
    if ( IS_HOST2DH_ACTIVE(pl) ) {
        // Host to Dhub
        if (host_id == 0) {
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DH0_EOF, bIMGPIPE_IRQEN_H2DH0_EOF);
            // enable the EOF interrupt going to BCMQ
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DH0_EOF_BCMQ, bIMGPIPE_IRQEN_H2DH0_EOF_BCMQ);
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_HC0IPI_EOF, bIMGPIPE_IRQEN_HC0IPI_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dh0_eof_irq_en,
                                            bimageProcGbl_INTR_CTRL_h2dh0_eof_irq_en);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dh0_eof_bcm_irq_en,
                                            bimageProcGbl_INTR_CTRL_h2dh0_eof_bcm_irq_en);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_hc0ipi_eof_irq_en,
                                            bimageProcGbl_INTR_CTRL_hc0ipi_eof_irq_en);
        } else {
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DH1_EOF, bIMGPIPE_IRQEN_H2DH1_EOF);
            // enable the EOF interrupt going to BCMQ
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DH1_EOF_BCMQ, bIMGPIPE_IRQEN_H2DH1_EOF_BCMQ);
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_HC1IPI_EOF, bIMGPIPE_IRQEN_HC1IPI_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dh1_eof_irq_en,
                                            bimageProcGbl_INTR_CTRL_h2dh1_eof_irq_en);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dh1_eof_bcm_irq_en,
                                            bimageProcGbl_INTR_CTRL_h2dh1_eof_bcm_irq_en);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_hc1ipi_eof_irq_en,
                                            bimageProcGbl_INTR_CTRL_hc1ipi_eof_irq_en);
        }
    }
    if ( IS_HOST2DEV_ACTIVE(pl) ) {
        // Host to Device
        if (host_id == 0) {
#if USE_HOST_EOF
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_HC0IPI_EOF, bIMGPIPE_IRQEN_HC0IPI_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_hc0ipi_eof_irq_en,
                                             bimageProcGbl_INTR_CTRL_hc0ipi_eof_irq_en);
#else
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DV0_EOF, bIMGPIPE_IRQEN_H2DV0_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dv0_eof_irq_en,
                                                    bimageProcGbl_INTR_CTRL_h2dv0_eof_irq_en);
#endif
        } else {
#if USE_HOST_EOF
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_HC1IPI_EOF, bIMGPIPE_IRQEN_HC1IPI_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_hc1ipi_eof_irq_en,
                                             bimageProcGbl_INTR_CTRL_hc1ipi_eof_irq_en);
#else
            SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_H2DV1_EOF, bIMGPIPE_IRQEN_H2DV1_EOF);
            SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_h2dv1_eof_irq_en,
                                                    bimageProcGbl_INTR_CTRL_h2dv1_eof_irq_en);
#endif
        }
    }
    if ( IS_DH2DEV_ACTIVE(pl) ) {
        SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_DH2DV_EOF, bIMGPIPE_IRQEN_DH2DV_EOF);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_dh2dv_eof_irq_en,
                                     bimageProcGbl_INTR_CTRL_dh2dv_eof_irq_en);
    }
    if ( IS_IMGRESTODH_ACTIVE(pl) ) {
        SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_IMGRES_EOF, bIMGPIPE_IRQEN_IMGRES_EOF);
        SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_IMGRES_EOF_BCMQ, bIMGPIPE_IRQEN_IMGRES_EOF_BCMQ);
        SET_BIT(irq_en, 1, LSb32IMGPIPE_IRQEN_IMGRES_LPS_EOF, bIMGPIPE_IRQEN_IMGRES_LPS_EOF);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_imgres_eof_irq_en,
                                                   bimageProcGbl_INTR_CTRL_imgres_eof_irq_en);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_imgres_LPS_eof_irq_en,
                                                   bimageProcGbl_INTR_CTRL_imgres_LPS_eof_irq_en);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_imgres_eof_bcm_irq_en,
                                                   bimageProcGbl_INTR_CTRL_imgres_eof_bcm_irq_en);
#ifdef OVFLOW_DEBUG
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_buf0Ovflow_en,
                                                   bimageProcGbl_INTR_CTRL_buf0Ovflow_en);
        SET_BIT(gintr_ctrl, 1, LSb32imageProcGbl_INTR_CTRL_buf1Ovflow_en,
                                                   bimageProcGbl_INTR_CTRL_buf1Ovflow_en);
        SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh0_eof_irq_n1_sel2,
                                                   bimageProcGbl_INTR_CTRL_h2dh0_eof_irq_n1_sel2);
        SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh1_eof_irq_n1_sel2,
                                                   bimageProcGbl_INTR_CTRL_h2dh1_eof_irq_n1_sel2);
        TRACE(LOG_LEVEL_INFO, "Enable Overflow Interrupts reg[0x%x] val[0x%x]\n",
                                        IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL, gintr_ctrl);
#endif
    }

    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN, irq_en);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL, gintr_ctrl);
}

/**
 * Config write client
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_write_client_clear(IMG_PL_CTX_t *ctx, uint8_t host_id, IMGP_PIPELINES_t pl)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    uint32_t base_addr = IS_IMGRESTODH_ACTIVE(pl) ? ctx->pipe_base_addr + RA_IMAGERESWRAP_WrClient
                                                  : ctx->pipe_base_addr + RA_HOST2DHUB_WrClient;
    uint32_t sink_index;
    if (IS_HOST2DH_ACTIVE(pl)) {
        sink_index = SINK_DHUB;
    } else {
        sink_index = SINK_IMGRES;
    }

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    val = IMGP_ReadReg(base_addr + RA_WriteClient_Wr);
    SET_BIT(val, 1, LSb32WriteClient_Wr_clear, bWriteClient_Wr_clear);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_Wr, val);
}

/**
 * Config write client
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_write_client_config(IMG_PL_CTX_t *ctx, uint8_t host_id, IMGP_PIPELINES_t pl)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    uint32_t frame_size_px;
    uint32_t line_length_bits;
    uint32_t width;
    uint32_t height;
    uint32_t scale = ctx->crop.scale > 1 ? ctx->crop.scale : 1;
    uint32_t base_addr = IS_IMGRESTODH_ACTIVE(pl) ? ctx->pipe_base_addr + RA_IMAGERESWRAP_WrClient
                                                  : ctx->pipe_base_addr + RA_HOST2DHUB_WrClient;
    uint32_t sink_index;
    if (IS_HOST2DH_ACTIVE(pl)) {
        sink_index = SINK_DHUB;
    } else {
        sink_index = SINK_IMGRES;
    }
    
    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    if (IS_IMGRESTODH_ACTIVE(pl)) {
        width = (ctx->crop.x_end + 1 - ctx->crop.x_st) / scale;
        height = (ctx->crop.y_end + 1 - ctx->crop.y_st) / scale;
    } else {
        width = ctx->hres;
        height = ctx->vres;
    }

    if (IS_IMGRESTODH_ACTIVE(pl) ) { //8bit interface - 1pixel/cycle
        frame_size_px = width * height;
    } else { //48bit IPI interface
        if ( IS_FMT_RAW(ctx->src_fmt) ) // 3 pixel per cycle
            frame_size_px = width * height / 3;
        else // 1 pixel per cycle
            frame_size_px = width * height;
    }
    line_length_bits = width * 8; // stride_len is in bytes
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_pix,
                                                frame_size_px & MSK32WriteClient_pix_tot);
    /// If line-size is not in multiple of 64bits, configure below registers
    /// so that client can start every line at 64bits aligned address in DRAM
    val = 0;
    if (line_length_bits % 64 != 0) {
        SET_BIT(val, 1, LSb32WriteClient_NonStdRes_enable, bWriteClient_NonStdRes_enable);
        SET_BIT(val, width / 3, LSb32WriteClient_NonStdRes_pixlineTot,
                                                       bWriteClient_NonStdRes_pixlineTot);
    }
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_NonStdRes, val);
}

/**
 * Start write client
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_write_client_start(IMG_PL_CTX_t *ctx, uint8_t host_id, IMGP_PIPELINES_t pl)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    uint32_t base_addr = IS_IMGRESTODH_ACTIVE(pl) ? ctx->pipe_base_addr + RA_IMAGERESWRAP_WrClient
                                                  : ctx->pipe_base_addr + RA_HOST2DHUB_WrClient;
    uint32_t sink_index;
    if (IS_HOST2DH_ACTIVE(pl)) {
        sink_index = SINK_DHUB;
    } else {
        sink_index = SINK_IMGRES;
    }
    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    val = IMGP_ReadReg(base_addr + RA_WriteClient_Wr);
    SET_BIT(val, 0, LSb32WriteClient_Wr_clear, bWriteClient_Wr_clear);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_Wr, val);
    SET_BIT(val, 1, LSb32WriteClient_Wr_start, bWriteClient_Wr_start);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_Wr, val);
    SET_BIT(val, 0, LSb32WriteClient_Wr_start, bWriteClient_Wr_start);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_WriteClient_Wr, val);
}

/**
 * Clear read client
 * @param[in] ctx - pipeline context
 * @param[out] void
 */
static void IMGP_PIPE_read_client_clear(IMG_PL_CTX_t *ctx)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    uint32_t base_addr = ctx->pipe_base_addr + RA_DHUB2DEV_RdClient;
    uint32_t sink_index = SINK_DEV;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    // Host to Device
    val = IMGP_ReadReg(base_addr + RA_ReadClient_Rd);
    SET_BIT(val, 1, LSb32ReadClient_Rd_clear, bReadClient_Rd_clear);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_Rd, val);
}

/**
 * Configure read client
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_read_client_config(IMG_PL_CTX_t *ctx, uint8_t host_id)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    uint32_t wordline_tot, pixline_tot, word;
//    uint32_t bpp = 8; //TODO: handle 10-bit cases
    uint32_t base_addr = ctx->pipe_base_addr + RA_DHUB2DEV_RdClient;
    uint32_t sink_index = SINK_DEV;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    val = IMGP_ReadReg(base_addr + RA_ReadClient_NonStdRes);
    if(IS_FMT_RAW(ctx->src_fmt)) {
        //(640 + 2)/3 = 214
        pixline_tot = (ctx->hres + 2)/3;
    }
    else {
        pixline_tot = ctx->hres;
    }

    //214*24/8 = 214
    wordline_tot = (pixline_tot * 24)/8;
    if((wordline_tot % 8) != 0) {
        //(642+7)/8 = 81
        wordline_tot = wordline_tot/8 + 1;
        SET_BIT(val, 1, LSb32ReadClient_NonStdRes_enable, bReadClient_NonStdRes_enable);
    }
    else {
        wordline_tot = wordline_tot/8;
        SET_BIT(val, 0, LSb32ReadClient_NonStdRes_enable, bReadClient_NonStdRes_enable);
    }
    word = wordline_tot * ctx->vres;

    //81 * 480
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_Word, word);
    SET_BIT(val, pixline_tot, LSb32ReadClient_NonStdRes_pixlineTot, bReadClient_NonStdRes_pixlineTot);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_NonStdRes, val);
}

/**
 * Start read client
 * @param[in] ctx - pipeline context
 * @param[out] void
 */
static void IMGP_PIPE_read_client_start(IMG_PL_CTX_t *ctx)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    uint32_t base_addr = ctx->pipe_base_addr + RA_DHUB2DEV_RdClient;
    uint32_t sink_index = SINK_DEV;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    // Dhub to Device
    val = IMGP_ReadReg(base_addr + RA_ReadClient_Rd);
    SET_BIT(val, 0, LSb32ReadClient_Rd_clear, bReadClient_Rd_clear);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_Rd, val);
    SET_BIT(val, 1, LSb32ReadClient_Rd_start, bReadClient_Rd_start);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_Rd, val);
    SET_BIT(val, 0, LSb32ReadClient_Rd_start, bReadClient_Rd_start);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_ReadClient_Rd, val);
}

/**
 * Reset Timing Generator
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_tg_reset(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl, uint8_t host_id)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    uint32_t sink_index = SINK_DEV;
    uint32_t base_address;
    base_address = ctx->pipe_base_addr;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    if (pl == IMGP_DHUB_TO_DV ) {
        // Dhub to Device TG reset
        val = IMGP_ReadReg(ctx->pipe_base_addr + RA_DHUB2DEV_CTRL);
        SET_BIT(val, 1, LSb32DHUB2DEV_CTRL_tg_clear, bDHUB2DEV_CTRL_tg_clear);
        IMGP_WriteReg(p_bcmbuf, ctx->pipe_base_addr + RA_DHUB2DEV_CTRL, val);
    } else if (IS_HOST2DEV_ACTIVE(pl)) {
        // Host to Device
    	if (host_id == 1) {
    		base_address = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1;
    	} else {
    		base_address = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0;
    	}
        val = IMGP_ReadReg(base_address + RA_HOST2DEV_CTRL);
        SET_BIT(val, 1, LSb32HOST2DEV_CTRL_tg_clear, bHOST2DEV_CTRL_tg_clear);
        IMGP_WriteReg(p_bcmbuf, base_address + RA_HOST2DEV_CTRL, val);
    }
}

/**
 * Disable Timing Generator
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] void
 */
static void IMGP_PIPE_tg_disable(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl)
{
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;

    if (IS_HOST2DEV_ACTIVE(pl)) {
    	if (host_id == 1) {
    		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1 + RA_HOST2DEV_TG;
    	} else {
    		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0 + RA_HOST2DEV_TG;
    	}
    	IMGP_WriteReg(NULL, base_addr + RA_TG_SIZE, 0);
    	IMGP_WriteReg(NULL, base_addr + RA_TG_HS, 0);
    	IMGP_WriteReg(NULL, base_addr + RA_TG_HB, 0);
    	IMGP_WriteReg(NULL, base_addr + RA_TG_VS0, 0);
    	IMGP_WriteReg(NULL, base_addr + RA_TG_VB0, 0);
    }
}

#define DUMMY_TG_SIZE_H_BLANK      22
#define DUMMY_TG_SIZE_V_BLANK      1
#define DUMMY_TG_HB_FE_OFF         (DUMMY_TG_SIZE_H_BLANK/2) + 1  //HB_FE = HRES/3 + HB_FE_OFF
#define DUMMY_TG_HB_BE             (DUMMY_TG_SIZE_H_BLANK/2) //HBP = HBLANK/2
#define DUMMY_TG_HS_FE             2   //1+1
#define DUMMY_TG_HS_BE_OFF         DUMMY_TG_SIZE_H_BLANK   //HS_BE = HRES/3 + HS_BE_OFF = HTOTAL
#define DUMMY_TG_VB_FE_OFF         1   //VB_FE = VRES + VBP + 1
#define DUMMY_TG_VB_BE             0   //VBP = 0
#define DUMMY_TG_VS_FE             2
#define DUMMY_TG_VS_BE_OFF         DUMMY_TG_SIZE_V_BLANK   //VS_BE = VRES + VS_BE_OFF

#ifdef CSI_DEV
/**
 * Configure Timing Generator
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[in] host_id - csi host id
 * @param[out] void
 */
static void IMGP_PIPE_tg_config(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl, uint8_t host_id)
{
    uint32_t val = 0;
    BCMBUF *p_bcmbuf = NULL;
    uint32_t base_addr;
    unsigned char ipi_index = 0;
    unsigned int hb_fe, hb_be, hs_fe, hs_be, htotal, hres;
    unsigned int vb_fe, vb_be, vs_fe, vs_be, vtotal, hbp;
    uint32_t sink_index = SINK_DEV;

    if(IS_FMT_RAW(ctx->src_fmt)) {
        //Align to 3 pixel boundary
        hres = (ctx->hres + 2)/3;
    }
    else {
        hres = ctx->hres;
    }
    if (IS_HOST2DEV_ACTIVE(pl)) {
        base_addr = ctx->pipe_base_addr + RA_HOST2DEV_TG;
        hb_fe = hres + DUMMY_TG_HB_FE_OFF;
        hb_be = DUMMY_TG_HB_BE;
        hs_fe = DUMMY_TG_HS_FE;
        hs_be = hres + DUMMY_TG_HS_BE_OFF;

        vb_fe = ctx->vres + DUMMY_TG_VB_FE_OFF;
        vb_be = DUMMY_TG_VB_BE;
        vs_fe = DUMMY_TG_VS_FE;
        vs_be = ctx->vres + DUMMY_TG_VS_BE_OFF;
        htotal = hres + DUMMY_TG_SIZE_H_BLANK;
        vtotal = ctx->vres + DUMMY_TG_SIZE_V_BLANK;
    } else {
        struct dw_csi_device *dev = IMGP_GetCsiDev(ctx);

        base_addr = ctx->pipe_base_addr + RA_DHUB2DEV_TG;
        ipi_index = 2;
#if 1   //NEW TG config
        //VTOTAL = VRES+VFP, VBP = 0
        vtotal = ctx->vres + dev->data[ipi_index].vfp + dev->data[ipi_index].vbp + dev->data[ipi_index].vsa;

        //HBP = (HOTAL � HRES)/2, VFP>0)
        htotal = hres + dev->data[ipi_index].hbp + dev->data[ipi_index].hsa + dev->data[ipi_index].hfp;
        hbp = (htotal - hres)/2;

        hs_fe = 2;
        hs_be = htotal;
        hb_fe = hres + hbp + 1;
        hb_be = hbp;

        vs_fe = 2;
        vs_be = vtotal;
        vb_fe = ctx->vres + 1; //VBP+VRES+1
        vb_be = 0; //VBP
#else
        //OLD TG config
        hb_fe = hres + dev->data[ipi_index].hbp + dev->data[ipi_index].hsa + 1;
        hb_be = dev->data[ipi_index].hbp + dev->data[ipi_index].hsa;
        hs_fe = 1;
        hs_be = dev->data[ipi_index].hsa;

        vb_fe = ctx->vres + dev->data[ipi_index].vbp + dev->data[ipi_index].vsa + 1;
        vb_be = dev->data[ipi_index].vbp + dev->data[ipi_index].vsa;
        vs_fe = 1;
        vs_be = dev->data[ipi_index].vsa;
        htotal = hres + dev->data[ipi_index].hbp + dev->data[ipi_index].hsa + dev->data[ipi_index].hfp;
        vtotal = ctx->vres + dev->data[ipi_index].vbp + dev->data[ipi_index].vsa + dev->data[ipi_index].vfp;
#endif
        TRACE(LOG_LEVEL_ERROR,"HTIMING:(HFP HSA HBP HACT):(%d %d %d %d)\r\n",
                dev->data[ipi_index].hfp, dev->data[ipi_index].hsa, dev->data[ipi_index].hbp,hres);
        TRACE(LOG_LEVEL_ERROR,"VTIMING:(VFP VSA VBP VACT):(%d %d %d %d)\r\n",
          dev->data[ipi_index].vfp, dev->data[ipi_index].vsa, dev->data[ipi_index].vbp, ctx->vres);
    }
    TRACE(LOG_LEVEL_ERROR,"TG:(%d %d %d %d %d) x (%d %d %d %d %d)\r\n",
                        hb_fe, hs_fe, hs_be, hb_be, htotal, vb_fe, vs_fe, vs_be, vb_be, vtotal);
    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    //NOTE: DH2DV can have bigger blanking. H2DV need blanking from HOST
    //Total number of pixels in a line including blank pixels
    // 3 raw pixels per 48-bit IPI pixel. So divide hres/3
    SET_BIT(val, htotal, LSb32TG_SIZE_X, bTG_SIZE_X);
    SET_BIT(val, vtotal, LSb32TG_SIZE_Y, bTG_SIZE_Y);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_TG_SIZE, val);
    //Total number of lines in a frame including blank lines
    val = 0;
    SET_BIT(val, hs_fe, LSb32TG_HS_FE, bTG_HS_FE);
    SET_BIT(val, hs_be, LSb32TG_HS_BE, bTG_HS_BE);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_TG_HS, val);

    val = 0;
    SET_BIT(val, hb_fe, LSb32TG_HB_FE, bTG_HB_FE);
    SET_BIT(val, hb_be, LSb32TG_HB_BE, bTG_HB_BE);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_TG_HB, val);

    val = 0;
    SET_BIT(val, vs_fe, LSb32TG_VS0_FE, bTG_VS0_FE);
    SET_BIT(val, vs_be, LSb32TG_VS0_BE, bTG_VS0_BE);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_TG_VS0, val);
    val = 0;
    SET_BIT(val, vb_fe, LSb32TG_VB0_FE, bTG_VB0_FE);
    SET_BIT(val, vb_be, LSb32TG_VB0_BE, bTG_VB0_BE);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_TG_VB0, val);
}
#endif
/**
 * Start timing generator
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[in] host_id - csi host id
 * @param[out] void
 */
void IMGP_PIPE_tg_start(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl, uint8_t host_id)
{
    uint32_t val;
    BCMBUF *p_bcmbuf = NULL;
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t sink_index = SINK_DEV;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = &ctx->p_curr_bcmq[sink_index]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX];

    if (IS_DH2DEV_ACTIVE(pl)) {
        // Dhub to Device
        val = IMGP_ReadReg(base_addr + RA_DHUB2DEV_CTRL);
        SET_BIT(val, 0, LSb32DHUB2DEV_CTRL_tg_clear, bDHUB2DEV_CTRL_tg_clear);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_DHUB2DEV_CTRL, val);
        SET_BIT(val, 1, LSb32DHUB2DEV_CTRL_tg_start, bDHUB2DEV_CTRL_tg_start);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_DHUB2DEV_CTRL, val);
        SET_BIT(val, 0, LSb32DHUB2DEV_CTRL_tg_start, bDHUB2DEV_CTRL_tg_start);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_DHUB2DEV_CTRL, val);
    } else if (IS_HOST2DEV_ACTIVE(pl)) {
        // Host to Device
        val = IMGP_ReadReg(base_addr + RA_HOST2DEV_CTRL);
        SET_BIT(val, 0, LSb32HOST2DEV_CTRL_tg_clear, bHOST2DEV_CTRL_tg_clear);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
        SET_BIT(val, 1, LSb32HOST2DEV_CTRL_tg_start, bHOST2DEV_CTRL_tg_start);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
        SET_BIT(val, 0, LSb32HOST2DEV_CTRL_tg_start, bHOST2DEV_CTRL_tg_start);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
    }
}

/**
 * Create pipeline for CSI ImageRes to Dhub frame transfer
 * @param[in] ctx - pipeline context
 * @param[in] req_pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiImgResToDhub/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
 */

static RESULT IMGP_PIPE_csi2imgres_to_dhub(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t req_pl)
{
    uint8_t host_id = 0; // default to CSI0
    uint8_t capture_mode = ctx->capture_mode;
    uint32_t frame_num = ctx->capture_frame_interval;
    uint32_t skip_frame = ctx->skip_frame_num;
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t scale = ctx->crop.scale > 1 ? ctx->crop.scale : 1;
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    RESULT res;
    uint32_t sink_index = SINK_IMGRES;
    uint8_t activated_sinks = ctx->crop.imgres_paths;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
    if (activated_sinks & IMGRES_DHUB) {
        IMGP_PIPE_write_client_clear(ctx, host_id, req_pl);
        if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
            IMGP_PIPE_write_client_config(ctx, host_id, req_pl);
        }
        IMGP_PIPE_write_client_start(ctx, host_id, req_pl);
    }
    val = 0;
    val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_CTRL);
    if (ctx->state == IMGP_PIPELINE_STATE_INIT || ctx->state == IMGP_PIPELINE_STATE_SUSPEND) {
        if (activated_sinks & IMGRES_DHUB) {
            SET_BIT(val, 0, LSb32IMAGERESWRAP_CTRL_WrClient_rdy_en, bIMAGERESWRAP_CTRL_WrClient_rdy_en);
        } else {
            SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_WrClient_rdy_en, bIMAGERESWRAP_CTRL_WrClient_rdy_en);
        }
        if (activated_sinks & IMGRES_LPS) {
            SET_BIT(val, 0, LSb32IMAGERESWRAP_CTRL_lps_pixReq_en, bIMAGERESWRAP_CTRL_lps_pixReq_en);
        } else {
            SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_lps_pixReq_en, bIMAGERESWRAP_CTRL_lps_pixReq_en);
        }

        SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_WrClient_rdy_en, bIMAGERESWRAP_CTRL_WrClient_rdy_en);
        SET_BIT(val, 0, LSb32IMAGERESWRAP_CTRL_lps_pixReq_en, bIMAGERESWRAP_CTRL_lps_pixReq_en);


        SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_enable, bIMAGERESWRAP_CTRL_enable);
        if (ctx->src.id == IMGP_SRC_CSI_RX1) {
            SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_host0_halt_en, bIMAGERESWRAP_CTRL_host0_halt_en);
            SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_input_sel, bIMAGERESWRAP_CTRL_input_sel);
        } else {
            SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_host1_halt_en, bIMAGERESWRAP_CTRL_host1_halt_en);
            SET_BIT(val, 2, LSb32IMAGERESWRAP_CTRL_input_sel, bIMAGERESWRAP_CTRL_input_sel);
        }
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_CTRL, val);
        if (skip_frame > 0) {
            skip_frame = skip_frame - 1;
        }
        SET_BIT(val, skip_frame, LSb32IMAGERESWRAP_CTRL_nframes_skip,
                                 bIMAGERESWRAP_CTRL_nframes_skip);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_CTRL, val);
        IMGP_PIPE_enable_irq(ctx, req_pl, host_id);
    }

    /// TODO: Validate if the parameters are suitable for ImageRes Operation
    if (capture_mode == SINGLE_CAPTURE_SW || capture_mode == SINGLE_CAPTURE_HW) {
        int sw_mode = capture_mode == SINGLE_CAPTURE_SW ? 1: 0;
        SET_BIT(val, sw_mode, LSb32IMAGERESWRAP_CTRL_capture_sw, bIMAGERESWRAP_CTRL_capture_sw);
        SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_one_shot_capture_on,
                                                    bIMAGERESWRAP_CTRL_one_shot_capture_on);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_CTRL, val);
    }
    if (capture_mode == NTH_CAPTURE_SW || capture_mode == NTH_CAPTURE_HW) {
        int sw_mode = capture_mode == NTH_CAPTURE_SW ? 1: 0;
        SET_BIT(val, sw_mode, LSb32IMAGERESWRAP_CTRL_capture_sw, bIMAGERESWRAP_CTRL_capture_sw);
        SET_BIT(val, (frame_num - 1), LSb32IMAGERESWRAP_CTRL_n_eof, bIMAGERESWRAP_CTRL_n_eof);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_CTRL, val);
    }

    val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL);
    SET_BIT(val, 3, LSb32IMAGERES_CTRL_fifoFlush, bIMAGERES_CTRL_fifoFlush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);
    SET_BIT(val, 0,  LSb32IMAGERES_CTRL_fifoFlush, bIMAGERES_CTRL_fifoFlush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);

    /// TODO: Handle grayscale
    if (ctx->src_fmt <= FMT_BAYER16) { // Bayer pattern
        SET_BIT(val, 1, LSb32IMAGERES_CTRL_imgType, bIMAGERES_CTRL_imgType);
    } else if (ctx->src_fmt == FMT_GRAYSCALE) {
        SET_BIT(val, 0, LSb32IMAGERES_CTRL_imgType, bIMAGERES_CTRL_imgType);
    } else {
        TRACE(LOG_LEVEL_ERROR, "Format not supported by ImageRes\n");
        return IMGP_INVALID_FORMAT;
    }
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);

    /// Input resolution settings
    val =  0;
    SET_BIT(val, ctx->hres, LSb32IMAGERES_IMGINSIZE_imgInHSize, bIMAGERES_IMGINSIZE_imgInHSize);
    SET_BIT(val, ctx->vres, LSb32IMAGERES_IMGINSIZE_imgInVSize, bIMAGERES_IMGINSIZE_imgInVSize);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_IMGINSIZE, val);

    /// Output resolution settings
    val =  0;
    SET_BIT(val, (ctx->crop.x_end + 1 - ctx->crop.x_st) / scale,
                    LSb32IMAGERES_IMGOUTSIZE_imgOutHSize, bIMAGERES_IMGOUTSIZE_imgOutHSize);
    SET_BIT(val, (ctx->crop.y_end + 1 - ctx->crop.y_st) / scale,
                    LSb32IMAGERES_IMGOUTSIZE_imgOutVSize, bIMAGERES_IMGOUTSIZE_imgOutVSize);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_IMGOUTSIZE, val);

    /// Crop settings
    val = 0;
    SET_BIT(val, ctx->crop.x_st, LSb32IMAGERES_CROPSTART_cropHStart, bIMAGERES_CROPSTART_cropHStart);
    SET_BIT(val, ctx->crop.y_st, LSb32IMAGERES_CROPSTART_cropVStart, bIMAGERES_CROPSTART_cropVStart);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CROPSTART, val);

    val = 0;
    SET_BIT(val, ctx->crop.x_end, LSb32IMAGERES_CROPEND_cropHEnd, bIMAGERES_CROPEND_cropHEnd);
    SET_BIT(val, ctx->crop.y_end, LSb32IMAGERES_CROPEND_cropVEnd, bIMAGERES_CROPEND_cropVEnd);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CROPEND, val);

    /// Scale settings
    val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL);
    ctx->crop.imgres_oprn = (ctx->crop.imgres_oprn < IMGRES_OPRN_MAX) ?
                                            ctx->crop.imgres_oprn : IMGRES_OPRN_BINNING;
    TRACE(LOG_LEVEL_INFO, "ImgRes %s mode Opn \n", ctx->crop.imgres_oprn ?
                                                       "binning" : "subsampling");
    SET_BIT( val, ctx->crop.imgres_oprn, LSb32IMAGERES_CTRL_imgResOpr, bIMAGERES_CTRL_imgResOpr);
    SET_BIT( val, scale - 1, LSb32IMAGERES_CTRL_ratio, bIMAGERES_CTRL_ratio);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);

    return IMGP_SUCCESS;
}

/**
 * Create pipeline for CSI host to Dhub frame transfer
 * @param[in] ctx - pipeline context
 * @param[in] req_pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
 */
static RESULT IMGP_PIPE_csi2host_to_dhub(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t req_pl)
{
    uint8_t host_id = 0; // default to CSI0
    uint8_t capture_mode = ctx->capture_mode;
    uint32_t frame_num = ctx->capture_frame_interval;
    uint32_t skip_frame = ctx->skip_frame_num;
    uint32_t base_addr = ctx->pipe_base_addr;
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;
    RESULT res;
    uint32_t sink_index = SINK_DHUB;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
    IMGP_PIPE_write_client_clear(ctx, host_id, req_pl);
    if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
        IMGP_PIPE_write_client_config(ctx, host_id, req_pl);
    }
    IMGP_PIPE_write_client_start(ctx, host_id, req_pl);

    /* Flush FIFO */
    val = 0;
    val = IMGP_ReadReg(base_addr + RA_HOST2DHUB_CTRL);
    SET_BIT(val, 1, LSb32HOST2DHUB_CTRL_flush, bHOST2DHUB_CTRL_flush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
    SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_flush, bHOST2DHUB_CTRL_flush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
    if (ctx->state == IMGP_PIPELINE_STATE_INIT || ctx->state == IMGP_PIPELINE_STATE_SUSPEND) {
        /* Enable Host to DHUB path */
        SET_BIT(val, 1, LSb32HOST2DHUB_CTRL_enable, bHOST2DHUB_CTRL_enable);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
        if (skip_frame > 0) {
            skip_frame = skip_frame - 1;
        }
        SET_BIT(val, skip_frame, LSb32HOST2DHUB_CTRL_nframes_skip,
                                      bHOST2DHUB_CTRL_nframes_skip);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
        IMGP_PIPE_enable_irq(ctx, req_pl, host_id);
    }
    if (capture_mode == SINGLE_CAPTURE_SW || capture_mode == SINGLE_CAPTURE_HW) {
        int sw_mode = capture_mode == SINGLE_CAPTURE_SW ? 1: 0;
        SET_BIT(val, sw_mode, LSb32HOST2DHUB_CTRL_capture_sw, bHOST2DHUB_CTRL_capture_sw);
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_n_eof, bHOST2DHUB_CTRL_n_eof);
        SET_BIT(val, 1, LSb32HOST2DHUB_CTRL_one_shot_capture_on,
                                                    bHOST2DHUB_CTRL_one_shot_capture_on);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
    } else if (capture_mode == NTH_CAPTURE_SW || capture_mode == NTH_CAPTURE_HW) {
        int sw_mode = capture_mode == NTH_CAPTURE_SW ? 1: 0;
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_one_shot_capture_on,
                                                    bHOST2DHUB_CTRL_one_shot_capture_on);
        SET_BIT(val, sw_mode, LSb32HOST2DHUB_CTRL_capture_sw, bHOST2DHUB_CTRL_capture_sw);
        SET_BIT(val, (frame_num - 1), LSb32HOST2DHUB_CTRL_n_eof, bHOST2DHUB_CTRL_n_eof);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
    } else {
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_capture_sw, bHOST2DHUB_CTRL_capture_sw);
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_one_shot_capture_on,
                                                    bHOST2DHUB_CTRL_one_shot_capture_on);
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_n_eof, bHOST2DHUB_CTRL_n_eof);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DHUB_CTRL, val);
    }

    return IMGP_SUCCESS;
}

#ifdef CSI_DEV
/**
 * Create pipeline for CSI host to CSI Device frame transfer
 * @param[in] ctx - pipeline context
 * @param[in] req_pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
 */
static RESULT IMGP_PIPE_csi2host_to_csidev(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t req_pl)
{
    uint32_t skip_frame = ctx->skip_frame_num;
    uint8_t host_id = 0; // default to CSI0
    BCMBUF *p_bcmbuf = NULL;
    uint32_t tot_pix;
    uint32_t val;
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t sink_index = SINK_DEV;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;

    host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
    val = IMGP_ReadReg(base_addr + RA_HOST2DEV_CTRL);
#if TG_BYPASS
    /// Set TG Bypass mode
    SET_BIT(val, 0x1, LSb32HOST2DEV_CTRL_bypass_tg_fifo, bHOST2DEV_CTRL_bypass_tg_fifo);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
#endif
    IMGP_PIPE_tg_reset(ctx, req_pl, host_id);
    /// Flush FIFO
    SET_BIT(val, 1, LSb32HOST2DEV_CTRL_flush, bHOST2DEV_CTRL_flush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
    SET_BIT(val, 0, LSb32HOST2DEV_CTRL_flush, bHOST2DEV_CTRL_flush);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
    if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
        IMGP_PIPE_tg_config(ctx, req_pl, host_id);
        IMGP_PIPE_enable_irq(ctx, req_pl, host_id);
    }

    /// Set aemp - as per DV test sequence
    SET_BIT(val, 0x1, LSb32HOST2DEV_CTRL_fifo_aemp, bHOST2DEV_CTRL_fifo_aemp);
    SET_BIT(val, 0x1, LSb32HOST2DEV_CTRL_ipi_halt, bHOST2DEV_CTRL_ipi_halt);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
    /// Configure total number of IPI pixels to be transferred in a frame
    if(IS_FMT_RAW(ctx->src_fmt)) {
        tot_pix = (ctx->hres + 2)/3;
    }
    else {
        tot_pix = ctx->hres;
    }
    tot_pix *= ctx->vres;

    SET_BIT(val, tot_pix, LSb32HOST2DEV_CTRL_pix_tot, bHOST2DEV_CTRL_pix_tot);
    IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
    if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
        /// Enable Host to Device path
        SET_BIT(val, 1, LSb32HOST2DEV_CTRL_enable, bHOST2DEV_CTRL_enable);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL, val);
        if (skip_frame > 0) {
            skip_frame = skip_frame - 1;
        }
        val = IMGP_ReadReg(base_addr + RA_HOST2DEV_CTRL1);
        SET_BIT(val, skip_frame, LSb32HOST2DEV_CTRL_nframes_skip,
                                        bHOST2DEV_CTRL_nframes_skip);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_HOST2DEV_CTRL1, val);
    }
    IMGP_PIPE_tg_start(ctx, req_pl, host_id);

    return IMGP_SUCCESS;
}
#endif

#ifdef CSI_DEV
/**
 * Create pipeline for Dhub to CSI Device frame transfer
 * @param[in] ctx - pipeline context
 * @param[in] req_pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
 */
static RESULT IMGP_PIPE_dhub_to_csidev(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t req_pl)
{
    uint8_t host_id = 0; //dummy id for Dhub to Dev path
    uint32_t tot_pix;
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val;

    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t sink_index = SINK_DEV;

    if(IS_FMT_RAW(ctx->src_fmt)) {
        tot_pix = (ctx->hres + 2)/3;
    }
    else {
        tot_pix = ctx->hres;
    }
    tot_pix *= ctx->vres;

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        p_bcmbuf = ctx->p_curr_bcmq[sink_index]->pBcmBuf;
    IMGP_PIPE_tg_reset(ctx, req_pl, host_id);
    IMGP_PIPE_read_client_clear(ctx);
    // Only needed when pipeline is started after power-on. No need on EOF
    if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
        IMGP_PIPE_read_client_config(ctx, host_id);
        IMGP_PIPE_tg_config(ctx, req_pl, host_id);
       /* Configure total number of IPI pixels to be transferred in a frame */
        val = IMGP_ReadReg(base_addr + RA_DHUB2DEV_CTRL);
        SET_BIT(val, tot_pix, LSb32DHUB2DEV_CTRL_pix_tot, bDHUB2DEV_CTRL_pix_tot);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_DHUB2DEV_CTRL, val);
        IMGP_PIPE_enable_irq(ctx, req_pl, host_id);
        SET_BIT(val, 1, LSb32DHUB2DEV_CTRL_ipi_halt, bDHUB2DEV_CTRL_ipi_halt);
        SET_BIT(val, 1, LSb32DHUB2DEV_CTRL_fifo_aemp, bDHUB2DEV_CTRL_fifo_aemp);
        /* Enable DHUB to Device path */
        SET_BIT(val, 1, LSb32DHUB2DEV_CTRL_enable, bDHUB2DEV_CTRL_enable);
        IMGP_WriteReg(p_bcmbuf, base_addr + RA_DHUB2DEV_CTRL, val);
    }
    IMGP_PIPE_read_client_start(ctx);

    return IMGP_SUCCESS;
}
#endif
/**
 * Reset host controller
 * @param[in] host_id - csi host id
 * @param[out] void
 */
void IMGP_PIPE_csi_host_ctlr_reset(uint8_t host_id)
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;

    uint32_t rx_shift = (host_id == 1) ? LSb32imageProcGbl_SWRST_CTRL_resetn_csiRx1 :
                                         LSb32imageProcGbl_SWRST_CTRL_resetn_csiRx0;
    uint32_t pr_rx_shift = (host_id == 1) ? LSb32imageProcGbl_SWRST_CTRL_presetn_csiRx1 :
                                            LSb32imageProcGbl_SWRST_CTRL_presetn_csiRx0;

    // Reset sequence mentioned in section 2.3 ImageProc.pdf
    val = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET_BIT(val, 0, pr_rx_shift, bimageProcGbl_SWRST_CTRL_presetn_csiRx0);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

    SET_BIT(val, 1, pr_rx_shift, bimageProcGbl_SWRST_CTRL_presetn_csiRx0);
    SET_BIT(val, 0, rx_shift, bimageProcGbl_SWRST_CTRL_resetn_csiRx0);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

    SET_BIT(val, 1, rx_shift, 1);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
}

/**
 * Reset dev controller
 * @param[out] void
 */
void IMGP_PIPE_csi_dev_ctlr_reset()
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    val = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_presetn_csiTx,
                                bimageProcGbl_SWRST_CTRL_presetn_csiTx);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_presetn_csiTx,
                                bimageProcGbl_SWRST_CTRL_presetn_csiTx);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_resetn_csiTx,
                                bimageProcGbl_SWRST_CTRL_resetn_csiTx);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_resetn_csiTx,
                                bimageProcGbl_SWRST_CTRL_resetn_csiTx);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
}

/**
 * Reset lp sense block
 * @param[out] void
 */
void IMGP_PIPE_lpsense_reset()
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    val = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_lpsense_rstn,
                        bimageProcGbl_SWRST_CTRL_lpsense_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_lpsense_rstn,
                        bimageProcGbl_SWRST_CTRL_lpsense_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
}

/**
 * Reset imageres block
 * @param[out] void
 */
void IMGP_PIPE_imageres_reset()
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;
    val = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_imageres_rstn,
                        bimageProcGbl_SWRST_CTRL_imageres_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_soft_IMGWP_rstn,
    					bimageProcGbl_SWRST_CTRL_soft_IMGWP_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

    /* Deassert from reset */
    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_imageres_rstn,
                        bimageProcGbl_SWRST_CTRL_imageres_rstn);
    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_soft_IMGWP_rstn,
    					bimageProcGbl_SWRST_CTRL_soft_IMGWP_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
}

/**
 * Stream image pipeline data
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
 */
RESULT IMGP_PIPE_Configure(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl)
{
    int8_t res = IMGP_FAIL;

    switch(pl) {
        case IMGP_DHUB_TO_DV:
#ifdef CSI_DEV
            res = IMGP_PIPE_dhub_to_csidev(ctx, pl);
#endif
            break;
        case IMGP_CSI2HOST_TO_DV:
#ifdef CSI_DEV
            res = IMGP_PIPE_csi2host_to_csidev(ctx, pl);
#endif
            break;
        case IMGP_CSI2HOST_TO_DH:
            res = IMGP_PIPE_csi2host_to_dhub(ctx, pl);
            break;
        case IMGP_CSI2IMGRES_TO_DH_LPSENSE:
            res = IMGP_PIPE_csi2imgres_to_dhub(ctx, pl);
            break;
        default:
            res = IMGP_INVALID_PL_REQ;
            TRACE(LOG_LEVEL_ERROR, "Invalid Pipeline request\n");
            break;
    }

    return res;
}

/**
 * Flush image pipeline
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
*/
RESULT IMGP_PIPE_Flush(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl)
{
    uint32_t val = 0;
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
    uint32_t activated_sink = 0;
    switch(pl) {
        case IMGP_CSI2HOST_TO_DH:
        	if (host_id == 0) {
        		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH0;
        	} else {
        		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH1;
        	}
            val = IMGP_ReadReg(base_addr + RA_HOST2DHUB_CTRL);
            SET_BIT(val, 1, LSb32HOST2DHUB_CTRL_flush, bHOST2DHUB_CTRL_flush);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DHUB_CTRL, val);
            SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_flush, bHOST2DHUB_CTRL_flush);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DHUB_CTRL, val);
            break;
        case IMGP_CSI2HOST_TO_DV:
            if (host_id == 0) {
            	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0;
            } else {
            	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1;
            }
            val = IMGP_ReadReg(base_addr + RA_HOST2DEV_CTRL);
            SET_BIT(val, 1, LSb32HOST2DEV_CTRL_flush, bHOST2DEV_CTRL_flush);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DEV_CTRL, val);
            SET_BIT(val, 0, LSb32HOST2DEV_CTRL_flush, bHOST2DEV_CTRL_flush);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DEV_CTRL, val);
            break;
        case IMGP_CSI2IMGRES_TO_DH_LPSENSE:
        	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP;
        	activated_sink = ctx->crop.imgres_paths;

            val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL);
            /* 1. flush fifo b/w ipi interface and imageRes processing
             * 2. flush fifo b/w imageRes processing and LP Sense
             */
            SET_BIT(val, 3, LSb32IMAGERES_CTRL_fifoFlush, bIMAGERES_CTRL_fifoFlush);
            IMGP_WriteReg(NULL, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);
            SET_BIT(val, 0,  LSb32IMAGERES_CTRL_fifoFlush, bIMAGERES_CTRL_fifoFlush);
            IMGP_WriteReg(NULL, base_addr + RA_IMAGERESWRAP_IMAGERES + RA_IMAGERES_CTRL, val);

        	if (activated_sink & IMGRES_DHUB) {
        		ctx->pipe_base_addr = base_addr;
        		IMGP_PIPE_write_client_clear(ctx, host_id, pl);
        	}

        	break;
        default:
            break;
    }
    return IMGP_SUCCESS;
}

/**
 * Disable image pipeline
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] return - success[0] / error
*/
RESULT IMGP_PIPE_Disable(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl)
{

    uint32_t val = 0;
    //uint32_t skip_frame = ctx->skip_frame_num;
    uint32_t base_addr = ctx->pipe_base_addr;
    uint32_t host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
    uint32_t activated_sink = 0;
    uint32_t irq_en = IMGP_ReadReg(IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN);
    uint32_t gintr_ctrl = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL);

    LOG_DEBUG(LOG_MOD_CSI, "IMGP_PIPE_Disable: host_id%d pl:%d\n", host_id, pl);
    switch(pl) {
        case IMGP_CSI2HOST_TO_DH:
        	if (host_id == 0) {
        		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH0;
        		SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DH0_EOF, bIMGPIPE_IRQEN_H2DH0_EOF);
        		SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DH0_EOF_BCMQ, bIMGPIPE_IRQEN_H2DH0_EOF_BCMQ);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh0_eof_irq_en,
                			bimageProcGbl_INTR_CTRL_h2dh0_eof_irq_en);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh0_eof_bcm_irq_en,
                			bimageProcGbl_INTR_CTRL_h2dh0_eof_bcm_irq_en);
        	} else {
        		base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH1;
        		SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DH1_EOF, bIMGPIPE_IRQEN_H2DH1_EOF);
        		SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DH1_EOF_BCMQ, bIMGPIPE_IRQEN_H2DH1_EOF_BCMQ);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh1_eof_irq_en,
                			bimageProcGbl_INTR_CTRL_h2dh1_eof_irq_en);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dh1_eof_bcm_irq_en,
                			bimageProcGbl_INTR_CTRL_h2dh1_eof_bcm_irq_en);
        	}
            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN, irq_en);
            IMGP_WriteReg(NULL, IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL, gintr_ctrl);

            val = IMGP_ReadReg(base_addr + RA_HOST2DHUB_CTRL);
            SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_enable, bHOST2DHUB_CTRL_enable);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DHUB_CTRL, val);
            break;
        case IMGP_CSI2HOST_TO_DV:
            if (host_id == 0) {
            	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0;
                SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DV0_EOF, bIMGPIPE_IRQEN_H2DV0_EOF);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dv0_eof_irq_en,
                                                 bimageProcGbl_INTR_CTRL_h2dv0_eof_irq_en);
            } else {
            	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1;
                SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_H2DV1_EOF, bIMGPIPE_IRQEN_H2DV1_EOF);
                SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_h2dv1_eof_irq_en,
                                                 bimageProcGbl_INTR_CTRL_h2dv1_eof_irq_en);
            }
            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN, irq_en);
            IMGP_WriteReg(NULL, IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL, gintr_ctrl);
            val = IMGP_ReadReg(base_addr + RA_HOST2DEV_CTRL);
            SET_BIT(val, 0, LSb32HOST2DEV_CTRL_enable, bHOST2DEV_CTRL_enable);
            IMGP_WriteReg(NULL, base_addr + RA_HOST2DEV_CTRL, val);
            IMGP_PIPE_tg_reset(ctx, pl, host_id);
            IMGP_PIPE_tg_disable(ctx, pl);
            break;

        case IMGP_CSI2IMGRES_TO_DH_LPSENSE:
        	base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP;

            SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_IMGRES_EOF, bIMGPIPE_IRQEN_IMGRES_EOF);
            SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_IMGRES_EOF_BCMQ, bIMGPIPE_IRQEN_IMGRES_EOF_BCMQ);
            SET_BIT(irq_en, 0, LSb32IMGPIPE_IRQEN_IMGRES_LPS_EOF, bIMGPIPE_IRQEN_IMGRES_LPS_EOF);
            SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_imgres_eof_irq_en,
                                                       bimageProcGbl_INTR_CTRL_imgres_eof_irq_en);
            SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_imgres_LPS_eof_irq_en,
                                                       bimageProcGbl_INTR_CTRL_imgres_LPS_eof_irq_en);
            SET_BIT(gintr_ctrl, 0, LSb32imageProcGbl_INTR_CTRL_imgres_eof_bcm_irq_en,
                                                       bimageProcGbl_INTR_CTRL_imgres_eof_bcm_irq_en);

            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQEN, irq_en);
            IMGP_WriteReg(NULL, IMG_GBL_REG_BASE + RA_imageProcGbl_INTR_CTRL, gintr_ctrl);

        	activated_sink = ctx->crop.imgres_paths;
        	val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_CTRL);
        	//Set WrClient_rdy_en/lps_pixReq_en to 1 when respective path is not enabled
        	if (activated_sink & IMGRES_DHUB) {
        		SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_WrClient_rdy_en, bIMAGERESWRAP_CTRL_WrClient_rdy_en);
        	}
        	if (activated_sink & IMGRES_LPS) {
        		SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_lps_pixReq_en, bIMAGERESWRAP_CTRL_lps_pixReq_en);
        	}
        	SET_BIT(val, 0, LSb32IMAGERESWRAP_CTRL_enable, bIMAGERESWRAP_CTRL_enable);
        	IMGP_WriteReg(NULL, base_addr + RA_IMAGERESWRAP_CTRL, val);

        	break;
        default:
            break;
    }
    return IMGP_SUCCESS;
}

/**
 * Capture frame from CSI Host - Immediately program to register
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline
 * @param[out] void
*/
void IMGP_PIPE_TriggerFrameCapture(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl)
{
    uint32_t val;
    uint32_t base_addr = ctx->pipe_base_addr;

    TRACE(LOG_LEVEL_TRACE, "Enter %s\n", __func__);

    if (IS_IMGRESTODH_ACTIVE(pl)) {
        base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP;
        val = IMGP_ReadReg(base_addr + RA_IMAGERESWRAP_CTRL);
        SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_one_shot_capture,
                                                    bIMAGERESWRAP_CTRL_one_shot_capture);
        // Immediate Program
        IMGP_WriteReg(NULL, base_addr + RA_IMAGERESWRAP_CTRL, val);
        SET_BIT(val, 0, LSb32IMAGERESWRAP_CTRL_one_shot_capture,
                                                    bIMAGERESWRAP_CTRL_one_shot_capture);
        IMGP_WriteReg(NULL, base_addr + RA_IMAGERESWRAP_CTRL, val);
    } else {
        if (ctx->src.id == IMGP_SRC_CSI_RX1) {
            base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH0;
        } else {
            base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH1;
        }
        val = IMGP_ReadReg(base_addr + RA_HOST2DHUB_CTRL);
        SET_BIT(val, 1, LSb32HOST2DHUB_CTRL_one_shot_capture,
                                                    bHOST2DHUB_CTRL_one_shot_capture);
        // Immediate Program
        IMGP_WriteReg(NULL, base_addr + RA_HOST2DHUB_CTRL, 0x1802); //ToDO
        SET_BIT(val, 0, LSb32HOST2DHUB_CTRL_one_shot_capture,
                                                    bHOST2DHUB_CTRL_one_shot_capture);
        IMGP_WriteReg(NULL, base_addr + RA_HOST2DHUB_CTRL, 0x802);
    }

    TRACE(LOG_LEVEL_TRACE, "Exit %s\n", __func__);
}

/**
 * Reset for image proc pipe
 * @param[out] void
 */
void IMGP_PIPE_all_path_reset()
{
    BCMBUF *p_bcmbuf = NULL;
    uint32_t val = 0;

    val = IMGP_ReadReg(IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
    SET_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_ipi_rstn,
    							bimageProcGbl_SWRST_CTRL_ipi_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
    SET_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_ipi_rstn,
    							bimageProcGbl_SWRST_CTRL_ipi_rstn);
    IMGP_WriteReg(p_bcmbuf, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
}
