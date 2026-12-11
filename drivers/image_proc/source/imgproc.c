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
#include <stdbool.h>

#include "imgproc_api.h"
#include "img_pipeline.h"
#include "imgproc_api_dhub.h"
#include "imagepipe.h"
#include "imgp_util.h"
#include "sr100_memmap.h"
#include "global.h"
#include "imageProcGbl.h"
#include "imgPipe.h"
#include "imageProc.h"
#include "dw_mipi_csi_wrapper.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_api_dhub.h"
#include "imgproc_common.h"
#ifdef CSI_DEV
#include "dw_csi_device.h"
#endif
#include "dw_mipi_wrapper.h"

//#include "diag_gic.h" ethan
#include "errors.h"
#include "missing_api.h"
#include "lp_sense_registers.h"

#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "gear1_cfg.h"
#define MAX_FRAME_QUEUE_SIZE     10
#define MAX_FRAME_DELAY_MS       2000
#define IS_SW_CAPTURE_MODE(mode) ((mode == SINGLE_CAPTURE_SW) ||\
                                  (mode == NTH_CAPTURE_SW))
#define IS_HW_CAPTURE_MODE(mode) ((mode == SINGLE_CAPTURE_HW) ||\
                                  (mode == NTH_CAPTURE_HW))
#define IMMDT_QUEUE              12
#define CSI_RX1_DHUB_QUEUE       0
#define CSI_RX1_DEV_QUEUE        1
#define CSI_RX1_IMGRES_QUEUE     2
#define CSI_RX1_LPSENSE_QUEUE    3
#define CSI_RX2_DHUB_QUEUE       4
#define CSI_RX2_DEV_QUEUE        5
#define CSI_RX2_IMGRES_QUEUE     6
#define CSI_RX2_LPSENSE_QUEUE    7
#define DHUB_QUEUE               8
#define DUMMY_TG_HBLANK          16
#define CSIHOST_DPHYRX_PPI_CTRL  0x00004024
#define ALIGN(wt, x)             ( ( (wt + x - 1) / x ) * x )

typedef struct IMGP_CTX_s
{
    IMG_PL_CTX_t *pl_obj[IMGP_MAX_PL];
    IMGP_EventCallback callback;
    void *cb_ctxt; /// To store context and pass on callback
    uint8_t pl_count;
    struct dw_csi_device *dev;
    int cpu_id;
} IMGP_CTX_t;

#ifdef CSI_DEV
typedef dw_csi_config configuration;
#endif

extern HDL_dhub2d IMGP_dhubHandle;

extern int g_clk_mode;
#ifdef CSI_DEV
extern dw_csi_config csi_config;
#endif
volatile bool wait_stop_flag = true;

static RESULT IMGP_PipelineConnectSrc(IMG_PL_CTX_t *ctx, IMGP_SRC_TYPE_t src_id,
                                                         IMGP_SRC_CONFIG_t *config);

//-----------------------------------------------------------------------------------------------
// Name             : em_check_tick_diff_32bit
// Overview         : This function gets start and end tick time measured and returns the range
// Inputs           : uint32_t tickStart, uint32_t tickEnd
// Outputs          : none.
// Return value     : 32bit tick difference (wrap around 0xffffffff)
//-----------------------------------------------------------------------------------------------
static uint32_t check_tick_diff_32bit (uint32_t tickStart, uint32_t tickEnd)
{
	if (tickEnd > tickStart)
	{
		return (tickEnd-tickStart);
	}
	else
	{	// wrap around
		if (tickStart > tickEnd)
		{
			return ((0xFFFFFFFF - tickStart) + tickEnd);
		}
	}
	return 0;
} /* em_check_tick_diff_32bit */


struct dw_csi_device *IMGP_GetCsiDev(IMG_PL_CTX_t *ctx)
{
    IMGP_CTX_t *imgpCtx = (IMGP_CTX_t *)ctx->parent;

    return imgpCtx->dev;
}

/**
 * Check to return the bit position set
 * sink activate simulataneously, then logic has to be changed
 * @param[in] value to be checked
 * @param[out] index of set bit
 */
static int SINK_INDEX(int a)
{
    int position = 0;
    while ((a & 1) == 0) {
        a = a >> 1;
        position ++;
    }
    return position;
}

/**
 * Call APIs and stream on EOF or start
 * @param[in] ctx - Pipeline context
 * @param[in] active_sink - enabled sinks(id) or disable(0)
 * @param[out] RESULT
 */
static RESULT IMGP_PipelineStream(IMG_PL_CTX_t *ctx, int active_sink)
{
    int queue;
    int i;
    int doStop = 1;
    if (ctx->state == IMGP_PIPELINE_STATE_SUSPEND) {
    	if (ctx->src.id == IMGP_SRC_DHUB) {
    	} else {
    		int host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;

    		if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id & active_sink) {
    			if (ctx->p_curr_bcmq[SINK_DHUB]) {
    				IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_DHUB], ctx->p_curr_bcmq[SINK_DHUB]); // push last used
    				ctx->p_curr_bcmq[SINK_DHUB] = NULL;
    			}
    			IMGP_PIPE_Disable(ctx, IMGP_CSI2HOST_TO_DH);
    			IMGP_PIPE_Flush(ctx, IMGP_CSI2HOST_TO_DH);

        		if (ctx->curr_frame) {
        			IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
        			ctx->curr_frame = NULL;
        		}

    			ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id = 0;
    		}
    		if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id & active_sink) {
    			if (ctx->p_curr_bcmq[SINK_DEV]) {
    				IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_DEV], ctx->p_curr_bcmq[SINK_DEV]); // push last used
    				ctx->p_curr_bcmq[SINK_DEV] = NULL;
    			}
    			IMGP_PIPE_Disable(ctx, IMGP_CSI2HOST_TO_DV);
    			IMGP_PIPE_Flush(ctx, IMGP_CSI2HOST_TO_DV);

    			ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id = 0;
    		}
    		if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id) {
    			if (ctx->p_curr_bcmq[SINK_IMGRES]) {
    				IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_IMGRES], ctx->p_curr_bcmq[SINK_IMGRES]);
    				ctx->p_curr_bcmq[SINK_IMGRES] = NULL;
    			}
    			IMGP_PIPE_Disable(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);
    			IMGP_PIPE_Flush(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);

        		if (ctx->curr_frame) {
        			IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
        			ctx->curr_frame = NULL;
        		}

    			ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id = 0;
    			IMGP_PIPE_imageres_reset();
    			IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP + RA_IMAGERESWRAP_CTRL, 0);

    			//IMGP_WriteReg(NULL, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, 0);
    			//IMGP_WriteReg(NULL, IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, 0xffff);
    		}
    		if (ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id) {
    			if (ctx->p_curr_bcmq[SINK_LPSENSE]) {
    				IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_LPSENSE], ctx->p_curr_bcmq[SINK_LPSENSE]);
                    ctx->p_curr_bcmq[SINK_LPSENSE] = NULL;
                }

    			ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id = 0;
            }
    		for (i = 0; i < MAX_PL_SINK; ++i) {
    			if (ctx->sink[i].id != 0) {
    				LOG_DEBUG(LOG_MOD_CSI, "Stop operation Waiting for interrupt from sink:%d \n", ctx->sink[i].id);
    				doStop = 0;
    				break;
    			}
    		}
    		if (doStop) {
    			dw_mipi_csi_host_reset(host_id);
    			LOG_DEBUG(LOG_MOD_CSI, "Stop Operation Completed for host_id:%d\n", host_id);
    			wait_stop_flag = false;
    		}
        }
    } else {
        if (ctx->state == IMGP_PIPELINE_STATE_RUNNING) {
            ctx->state = IMGP_PIPELINE_STATE_STREAMING;
        }

        if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id & active_sink) {
            if (ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)] != NULL) {
                //push last used bcm buffer
                IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DEV)], ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]);
            }
            //pop new bcm buffer
            IMGP_BCMBUF_QUEUE_pop(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DEV)], (void**) &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]);
            IMGP_BCMBUF_QUEUE_pop_commit(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DEV)]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pBcmBuf[IMGP_BCMBUF_ITEM_PRE_BCM_NDX]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX]);
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].len = 0;
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX].len = 0;
        }
        if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id & active_sink) {
            if (ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)] != NULL) {
                //push last used bcm buffer
                IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DHUB)], ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]);
            }
            //pop new bcm buffer
            IMGP_BCMBUF_QUEUE_pop(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DHUB)], (void**) &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]);
            IMGP_BCMBUF_QUEUE_pop_commit(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_DHUB)]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pBcmBuf[IMGP_BCMBUF_ITEM_PRE_BCM_NDX]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX]);
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].len = 0;
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX].len = 0;
        }
        if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id & active_sink) {
            if (ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)] != NULL) {
                //push last used bcm buffer
                IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_IMGRES)], ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]);
            }
            //pop new bcm buffer
            IMGP_BCMBUF_QUEUE_pop(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_IMGRES)], (void**) &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]);
            IMGP_BCMBUF_QUEUE_pop_commit(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_IMGRES)]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pBcmBuf[IMGP_BCMBUF_ITEM_PRE_BCM_NDX]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX]);
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].len = 0;
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX].len = 0;
        }

        if (ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id & active_sink) {
            if (ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)] != NULL) {
                //push last used bcm buffer
                IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_LPSENSE)], ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]);
            }
            //pop new bcm buffer
            IMGP_BCMBUF_QUEUE_pop(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_LPSENSE)], (void**) &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]);
            IMGP_BCMBUF_QUEUE_pop_commit(&ctx->bcmbuf_q[SINK_INDEX(IMGP_SINK_LPSENSE)]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pBcmBuf[IMGP_BCMBUF_ITEM_PRE_BCM_NDX]);
            IMGP_BCMBUF_Reset(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX]);
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].len = 0;
            ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX].len = 0;
        }

        IMGP_PipelineConnectSink(ctx, active_sink);

        if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id & active_sink) {

            if (ctx->src.id == IMGP_SRC_CSI_RX1) {
                queue = CSI_RX1_DEV_QUEUE;
            } else if (ctx->src.id == IMGP_SRC_CSI_RX2) {
                queue = CSI_RX2_DEV_QUEUE;
            } else {
                queue = DHUB_QUEUE;
            }

            IMGP_BCMBUF_To_CFGQ(ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pBcmBuf,
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMBUF_To_CFGQ(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX],
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMDHUB_CFGQ_Commit(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DEV)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX],
                                    CPCB_1, queue);
        }

        if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id & active_sink) {

            if (ctx->src.id == IMGP_SRC_CSI_RX1) {
                queue =  CSI_RX1_DHUB_QUEUE;
            } else if (ctx->src.id == IMGP_SRC_CSI_RX2) {
                queue = CSI_RX2_DHUB_QUEUE;
            } else {
                printf("Unsuported queue \n");
            }
            IMGP_BCMBUF_To_CFGQ(ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pBcmBuf,
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMBUF_To_CFGQ(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX],
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMDHUB_CFGQ_Commit(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_DHUB)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX],
                                    CPCB_1, queue);
        }

        if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id & active_sink) {

            if (ctx->src.id == IMGP_SRC_CSI_RX1) {
                queue =  CSI_RX1_IMGRES_QUEUE;
            } else if (ctx->src.id == IMGP_SRC_CSI_RX2) {
                queue = CSI_RX2_IMGRES_QUEUE;
            } else {
                printf("Unsuported queue \n");
            }
            IMGP_BCMBUF_To_CFGQ(ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pBcmBuf,
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMBUF_To_CFGQ(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX],
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMDHUB_CFGQ_Commit(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_IMGRES)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX],
                                    CPCB_1, queue);
        }

        if (ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id & active_sink) {

            if (ctx->src.id == IMGP_SRC_CSI_RX1) {
                queue =  CSI_RX1_LPSENSE_QUEUE;
            } else if (ctx->src.id == IMGP_SRC_CSI_RX2) {
                queue = CSI_RX2_LPSENSE_QUEUE;
            } else {
                printf("Unsuported queue \n");
            }
            IMGP_BCMBUF_To_CFGQ(ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pBcmBuf,
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMBUF_To_CFGQ(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX],
                        &ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX]);
            IMGP_BCMDHUB_CFGQ_Commit(&ctx->p_curr_bcmq[SINK_INDEX(IMGP_SINK_LPSENSE)]->pCfgQ[IMGP_CFGQ_ITEM_FINAL_CGQ_NDX],
                                    CPCB_1, queue);
        }
    }
    return IMGP_SUCCESS;
}

/**
 * Receive EOF interrupt and process
 * @param[in] mis - interrupt
 * @param[out] void
 */
static int IMGP_EOFHandler(unsigned int intr_num, void *param)
{
    //uint32_t irq = 0; /// TODO: use irq id from incoming ctx
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)param;
    IMGP_CTX_t *imgpCtx = (IMGP_CTX_t *)ctx->parent;
    IMGP_EVENT_t event;
    int streaming_en;
    int cb_en = 0;

    switch(intr_num) {
        case imageProcDhubSemMap_imageProc64b_imageProc_intr12:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr13:
            if (intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr12) {
                 IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                MSK32IMGPIPE_IRQSTS_HC0IPI_EOF);
            } else {
                 IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                MSK32IMGPIPE_IRQSTS_HC1IPI_EOF);
            }
            if (!ctx->is_frame_available) {
                 ctx->is_frame_available = 1;
            }
            ctx->ipi_eof_count ++;
            break;
        /// CSIRxDev
#if USE_HOST_EOF
        case imageProcDhubSemMap_imageProc64b_imageProc_intr12:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr13:
            if (intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr12) {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                    MSK32IMGPIPE_IRQSTS_HC0IPI_EOF);
            } else {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                    MSK32IMGPIPE_IRQSTS_HC1IPI_EOF);
            }
            streaming_en = (ctx->state == IMGP_PIPELINE_STATE_STREAMING) ? IMGP_SINK_DEV : 0;
            IMGP_PipelineStream(ctx, streaming_en); // Need to reprogram Pipe+Dev on EOF
            ctx->frameCount[1]++;
            break;
#else
        case imageProcDhubSemMap_imageProc64b_imageProc_intr3:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr4:
            if (intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr3) {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                						MSK32IMGPIPE_IRQSTS_H2DV0_EOF);
            } else {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                						MSK32IMGPIPE_IRQSTS_H2DV1_EOF);
            }
            streaming_en = IMGP_SINK_DEV;
            IMGP_PipelineStream(ctx, streaming_en); // Need to reprogram Pipe+Dev on EOF
            ctx->frameCount[1]++;
            break;
#endif
        /// CSIRxDhub
        case imageProcDhubSemMap_imageProc64b_imageProc_intr5:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr6:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr0:
#ifdef ENABLE_CHANNEL_INTR
        case imageProcDhubSemMap_imageProc64b_CH1_intr: //Dhub1 completion
        case imageProcDhubSemMap_imageProc64b_CH2_intr: //Dhub2 completion
#endif
            if (intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr0) {
                ctx->frameCount[2]++;
            } else {
                ctx->frameCount[0]++;
            }
            if ((ctx->capture_mode == CONTINUOUS_CAPTURE_SW) ||
                IS_HW_CAPTURE_MODE(ctx->capture_mode)) {
                cb_en = 1;
            } else if (ctx->capture_mode == SINGLE_CAPTURE_SW) {
                if (ctx->triggerCapture) {
                    if (ctx->triggerCount == 0) {
                        cb_en = 1;
                        ctx->triggerCapture = 0;
                    } else {
                        ctx->triggerCount --;
                        IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
                    }
                } else {
                    IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
                }
            } else if (ctx->capture_mode == NTH_CAPTURE_SW) {
                if (ctx->frameCount[0] % ctx->capture_frame_interval == 0) {
                    cb_en = 1;
                } else {
                    IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
                }
            }
            if (cb_en) {
                event.payload.frame = ctx->curr_frame;
                event.payload.handle = ctx;
                imgpCtx->callback(event, NULL);
            }
            /// BCM update frame automatically, now SW follow the same
            ctx->curr_frame = ctx->next_frame;
            if ( (intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr0) ) {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                    MSK32IMGPIPE_IRQSTS_IMGRES_LPS_EOF);
                streaming_en = IMGP_SINK_IMGRES;
            } else if ((intr_num == imageProcDhubSemMap_imageProc64b_imageProc_intr5) ||
                (intr_num == imageProcDhubSemMap_imageProc64b_CH1_intr)) {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                    MSK32IMGPIPE_IRQSTS_H2DH0_EOF);
                streaming_en = IMGP_SINK_DHUB;
            } else {
                IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                    MSK32IMGPIPE_IRQSTS_H2DH1_EOF);
                streaming_en = IMGP_SINK_DHUB;
            }
            if (ctx->capture_mode != CONTINUOUS_CAPTURE_SW || streaming_en == IMGP_SINK_IMGRES) {
            	IMGP_PipelineStream(ctx, streaming_en); // Need to reprogram Pipe+Dhub on EOF
            }
            break;
        /// DHUB2DEV
        case imageProcDhubSemMap_imageProc64b_imageProc_intr7:
            ctx->frameCount[0]++;
            /// Send completed input frame
            event.payload.frame = ctx->curr_frame;
            event.payload.handle = ctx;
            imgpCtx->callback(event, imgpCtx->cb_ctxt);
            /// BCM update frame automatically, now SW follow the same
            ctx->curr_frame = ctx->next_frame;
            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                                MSK32IMGPIPE_IRQSTS_DH2DV_EOF);
            streaming_en = IMGP_SINK_DEV;
            IMGP_PipelineStream(ctx, streaming_en); // Need to reprogram Pipe+Dhub on EOF
            break;
        case imageProcDhubSemMap_imageProc64b_imageProc_intr11:
            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IRQSTS,
                                MSK32IMGPIPE_IRQSTS_IMGRES_EOF);
            break;
#ifdef OVFLOW_DEBUG
        case imageProcDhubSemMap_imageProc64b_imageProc_intr14:
        case imageProcDhubSemMap_imageProc64b_imageProc_intr15:
            val = IMGP_ReadReg(IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP + RA_IMAGERESWRAP_CTRL);
            if (imageProcDhubSemMap_imageProc64b_imageProc_intr14) {
                SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_ovflowClr0, bIMAGERESWRAP_CTRL_ovflowClr0);
                ctx->imgResOvflow[0]++;
            } else {
                SET_BIT(val, 1, LSb32IMAGERESWRAP_CTRL_ovflowClr1, bIMAGERESWRAP_CTRL_ovflowClr1);
                ctx->imgResOvflow[1]++;
            }
            IMGP_WriteReg(NULL, IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP + RA_IMAGERESWRAP_CTRL, val);
            break;
#endif
        default:
            break;
    }
    return IMGP_SUCCESS;
}

/**
 * Start Dhub
 * @param[in] ctx - pipeline context
 * @param[out] void
 */
static void IMGP_DhubStart(IMG_PL_CTX_t *ctx, DHUB_CHANNEL id)
{
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    uint32_t start_addr;
    int *cfgQ_len = NULL;
    void *frame = NULL;
    int res;
    uint32_t sink_index = 0;
    if (id == DHUB_CHNL_1R) {
        sink_index = SINK_DEV;
    } else if (id == DHUB_CHNL_7W) {
        sink_index = SINK_IMGRES;
    } else if (id == DHUB_CHNL_3W || id == DHUB_CHNL_5W) {
        sink_index = SINK_DHUB;
    } else {
        printf("Unsupported sink index in dhub start\n");
    }

    if (ctx->p_curr_bcmq[sink_index] != NULL)
        cfgQ_len = &ctx->p_curr_bcmq[sink_index]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].len;

    /// Make sure we have minimum of 2 buffers in queue always
    if ( !IMGP_FRMQ_IsEmpty(&ctx->frmq) ) {
        res = IMGP_FRMQ_Pop(&ctx->frmq, &frame);
        if (IMGP_QUEUE_SUCCESS != res) {
            frame = ctx->next_frame;
        }
    }
    if (frame == NULL) {
    	LOG_ERROR(LOG_MOD_CSI, "Frame not available! Exiting\n");
        return;
    }

    if (NULL == ctx->curr_frame) {
        ctx->curr_frame = frame; // submitted to immediate program initially
    } else {
        ctx->next_frame = frame; // submitted to BCM Q0 for next intr program
    }
    // ethan
    start_addr = (uint32_t)((FRAME_BUF_t *)frame)->phy_addr;
    if ((ctx->crop.scale >= 1) && (sink_index == SINK_IMGRES)){
        width = (ctx->crop.x_end + 1 - ctx->crop.x_st) / ctx->crop.scale;
        height = (ctx->crop.y_end + 1 - ctx->crop.y_st) / ctx->crop.scale;
        stride = ALIGN(width, 8);
    } else {
        width = (ctx->hres + 2)/3;
        width *= 3;
        stride = (ctx->hres + 23)/24;
        stride = stride * 24; //align with respect to 24-bytes
        height = ctx->vres;
    }
    if ( !IS_FMT_RAW(ctx->src_fmt) ) {
        width = width * 3;
        stride = stride * 3;
        height = ctx->vres;
    }
    if (ctx->p_curr_bcmq[sink_index] != NULL) {
        *cfgQ_len += START_2DDMA(&IMGP_dhubHandle, id, start_addr, stride, width, height,
                                     (T64b *)ctx->p_curr_bcmq[sink_index]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX].addr);
        IMGP_CFGQ_To_BCMBUF(&ctx->p_curr_bcmq[sink_index]->pCfgQ[IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX],
                            &ctx->p_curr_bcmq[sink_index]->pBcmBuf[IMGP_BCMBUF_ITEM_POST_BCM_NDX]);
    } else {
        START_2DDMA(&IMGP_dhubHandle, id, start_addr, stride, width, height, NULL);
    }
}

static void IMGP_InterruptHandlerRegistration(IMG_PL_CTX_t *ctx, int enable)
{
    int intr;
    IMGP_DHUB_INTR_HANDLER handler = enable ? IMGP_EOFHandler : NULL;

#ifdef ENABLE_CHANNEL_INTR
    if (ctx->capture_mode == CONTINUOUS_CAPTURE_SW) {
#endif
       	intr = (ctx->src.id == IMGP_SRC_CSI_RX1) ?
       			imageProcDhubSemMap_imageProc64b_imageProc_intr5 :
				imageProcDhubSemMap_imageProc64b_imageProc_intr6;
#ifdef ENABLE_CHANNEL_INTR
    } else {
        intr = (ctx->src.id == IMGP_SRC_CSI_RX1) ?
        		imageProcDhubSemMap_imageProc64b_CH1_intr :
        		imageProcDhubSemMap_imageProc64b_CH2_intr;
    }
#endif
    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle, intr, ctx, handler);
}

/**
 * Validate if src and sink can form a valid pipeline
 * @param[in] src - source element
 * @param[in] sink - sink element
 * @param[out] bool - 1:valid, 0:invalid
 */
static inline IMGP_PIPELINES_t IMGP_GetPipelineId(IMGP_SRC_TYPE_t src_id, IMGP_SINK_TYPE_t sink_id)
{
    IMGP_PIPELINES_t pl = IMGP_PIPELINE_INVALID;

    if ( (src_id == IMGP_SRC_CSI_RX1) || (src_id == IMGP_SRC_CSI_RX2) ) {
        if (sink_id & IMGP_SINK_DEV) {
            pl = IMGP_CSI2HOST_TO_DV;
        } else if (sink_id & IMGP_SINK_DHUB) {
            pl = IMGP_CSI2HOST_TO_DH;
        } else if (sink_id & IMGP_SINK_IMGRES) {
            pl = IMGP_CSI2IMGRES_TO_DH_LPSENSE;
        } else if (sink_id & IMGP_SINK_LPSENSE) {
            pl = IMGP_CSI2HOST_TO_LPSENSE;
        }
    } else if ((src_id == IMGP_SRC_DHUB) && (sink_id == IMGP_SINK_DEV) ) {
        pl = IMGP_DHUB_TO_DV;
    }
    return pl;
}

/**
 * Create pipeline for CSI host to Dhub frame transfer
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] RESULT - success[0] / error
 */
static RESULT IMGP_PipelineConnectSrc(IMG_PL_CTX_t *ctx, IMGP_SRC_TYPE_t src_id,
                                                         IMGP_SRC_CONFIG_t *config)
{
    uint8_t host_id = 0; // default to CSI0
    RESULT res = IMGP_SUCCESS;

    ctx->src.id = src_id;
    if (config) {
        if (config->csi.interface == 0) {
            ctx->hres = ALIGN(config->width, 3); // for 48 bit interface
        } else {
            LOG_INFO(LOG_MOD_CSI,"Alignment not required for 16 bit interface \n");
            ctx->hres = config->width;
        }
        ctx->vres = config->height;
        ctx->src_fmt = config->fmt;
        ctx->stride_len = ALIGN(ctx->hres, 8); // for dHub alignment
        /// TODO: Handle 10bit case
        //ctx->stride_len = fmt ? config.width: ALIGN_10BIT(config.width);
    }
    //ctx->stride_len = fmt ? config.width: ALIGN_10BIT(config.width);
    switch(src_id) {
        case IMGP_SRC_CSI_RX2:
            host_id = 1;
            // Continue to program CSI with updated host_id (no break)
        case IMGP_SRC_CSI_RX1:
            // Only needed when pipeline is started after power-on. No need on EOF
            if (ctx->state == IMGP_PIPELINE_STATE_STREAMING) {
                /// Need not reconfigure CSI on EOF in running state
                break;
            }
            dw_mipi_csi_set_csi2param(host_id, config->csi.timing, config->csi.interface,
                                      config->csi.virt_ch, 1);
            dw_mipi_csi_set_info(host_id, config->fmt, config->width, config->height,
                                                     config->csi.lanes, config->csi.dphy_freq);
            dw_mipi_csi_set_dphy_param(host_id, config->comp_en);
            dw_mipi_csi_init(host_id);
            dw_mipi_csi_host_reset(host_id);
            dw_mipi_dv_init_seq(host_id);
            csi_dphy_seteq(host_id, config->lane_eq);
            csi_dphy_set_termination(host_id, config->dphy_term);
            //dw_mipi_csi_setclk(g_csi2_sel, g_csi_clk[g_csi2_sel]);
            break;
        case IMGP_SRC_DHUB:
            /// Configuring DHub channel is done during Init
            if (ctx->state != IMGP_PIPELINE_STATE_STREAMING) {
                DhubChannelClear(&IMGP_dhubHandle.dhub, DHUB_CHNL_1R, NULL);
            }
            break;
        default:
            res = IMGP_FAIL;
    }

    return res;
}

#ifdef CSI_DEV
/**
 * Populate Dev parameters
 * @param[in] ctx - pipeline context
 * @param[in] host_id - csi host id
 * @param[out] RESULT - success[0] / error
 */
void IMGP_CsiDevPopulateParams(IMG_PL_CTX_t *ctx, dw_csi_config *config)
{
    int index = 0;

    switch(ctx->src.id) {
        case IMGP_SRC_CSI_RX2:
            index = 1;
            // change index and continue to csi common logic
        case IMGP_SRC_CSI_RX1:
            dw_mipi_get_configure(index, config);
            config->ulps_on = 0;
            config->pat_sel = 0;
            config->f_num = 0;
            config->l_num = 0;
            //set continuous clock mode by default
            config->clk_mode = g_clk_mode;
            config->hsync = 0;
            config->phy_gen = 0;

            /*output datarate and lane, should be independent of input*/
            config->lanes = csi_config.lanes;
            config->mbps = csi_config.mbps;
            break;
        case IMGP_SRC_DHUB:
            memcpy(config, &csi_config, sizeof(dw_csi_config));
            break;
        default:
            break;
    }
}
#endif

/**
 * Initialize image pipeline context
 * @param[in] none
 * @param[out] RESULT - success[0] / error
 */
IMGP_HANDLE IMGP_Init()
{
    uint32_t val;
    IMGP_CTX_t *pImgpCtx;
    BCMBUF *p_bcmbuf = NULL;

    pImgpCtx = malloc(sizeof(IMGP_CTX_t));
    ASSERT(pImgpCtx);
    memset(pImgpCtx, 0, sizeof(IMGP_CTX_t));

    val = IMGP_ReadReg(MEMMAP_GLOBAL_REG_BASE + RA_global_top_sticky_rst);
    SET_BIT(val, 0, LSb32global_top_sticky_rst_imgproc_rstn, bglobal_top_sticky_rst_imgproc_rstn);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_GLOBAL_REG_BASE + RA_global_top_sticky_rst, val);
    SET_BIT(val, 1, LSb32global_top_sticky_rst_imgproc_rstn, bglobal_top_sticky_rst_imgproc_rstn);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_GLOBAL_REG_BASE + RA_global_top_sticky_rst, val);

    // Set clock for ImageProc
    val = IMGP_ReadReg(MEMMAP_GLOBAL_REG_BASE + RA_global_ipi_clk);
    SET_BIT(val, 1, 0, 1); //ipi_clk enable - bit 0
    IMGP_WriteReg(p_bcmbuf, MEMMAP_GLOBAL_REG_BASE + RA_global_ipi_clk, val);
    // Set clock for ImageRes
    val = IMGP_ReadReg(MEMMAP_GLOBAL_REG_BASE + RA_global_img_res_clk);
    SET_BIT(val, 1, LSb32CLKD1_OFF_ctrl_EN, bCLKD1_OFF_ctrl_EN);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_GLOBAL_REG_BASE + RA_global_img_res_clk, val);
    val = 0x7FFFFF; // enable all clocks in gear1
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_clk_enable, val);
    // De-assert LP sense CSI reset
    val = IMGP_ReadReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_sticky_rstn);
    SET_BIT(val, 0, LSb32gear1_cfg_sticky_rstn_csi_rstn, bgear1_cfg_sticky_rstn_csi_rstn);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_sticky_rstn, val);
    val = IMGP_ReadReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_sticky_rstn);
    SET_BIT(val, 1, LSb32gear1_cfg_sticky_rstn_csi_rstn, bgear1_cfg_sticky_rstn_csi_rstn);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_sticky_rstn, val);
    /// Disable all path by default
    /// TODO: Confirm if resetting all bits are okay or not
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH0 + RA_HOST2DHUB_CTRL, 0);
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH1 + RA_HOST2DHUB_CTRL, 0);
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0 + RA_HOST2DEV_CTRL, 0);
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1 + RA_HOST2DEV_CTRL, 0);
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_DH2DV + RA_DHUB2DEV_CTRL, 0);
    IMGP_WriteReg(p_bcmbuf, IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP + RA_IMAGERESWRAP_CTRL, 0);

    pImgpCtx->cpu_id = 0; /// Change cpu_id if needed
    IMGP_DhubInit(pImgpCtx->cpu_id);
    SHM_Initialize(0, 0);

    //IMGP_PIPE_lpsense_reset();

#if 1 // (EM_APP_ACTIVE) support HDR concurrent + lpsense 50mhz
    val = 0; //lpsense clk as 100M
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_G1_DIV1, val);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_update, 0);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_update, 1);
#endif

    val = IMGP_ReadReg(MEMMAP_GLOBAL_REG_BASE + RA_imageProcGbl_CTRL);
    SET_BIT( val, 0, LSb32imageProcGbl_CTRL_imageProcDHUB_dyCG_en, bimageProcGbl_CTRL_imageProcDHUB_dyCG_en);
    SET_BIT( val, 1, LSb32imageProcGbl_CTRL_imageProcDHUB_CG_en, bimageProcGbl_CTRL_imageProcDHUB_CG_en);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_GLOBAL_REG_BASE + RA_imageProcGbl_CTRL, val);

    /* Use ImgProc IPI clock for CSI0 */
    val = IMGP_ReadReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_ref_pll);
    SET_BIT(val, 1, LSb32gear1_cfg_ref_pll_lps_ipi_clk_sel, bgear1_cfg_ref_pll_lps_ipi_clk_sel);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_ref_pll, val);

    //To Fix shift issue for H2DV0 case
    val = IMGP_ReadReg(MEMMAP_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG);
    SET_BIT( val, 1, LSb32LP_SENSE_LPS_CFG_IPI_HALT_SRC, bLP_SENSE_LPS_CFG_IPI_HALT_SRC);
    IMGP_WriteReg(p_bcmbuf, MEMMAP_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG, val);
    val = IMGP_ReadReg(MEMMAP_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IPI2P_CFG);
    SET_BIT( val, 0, LSb32LP_SENSE_IPI2P_CFG_IPI2P_EN, bLP_SENSE_IPI2P_CFG_IPI2P_EN );
    IMGP_WriteReg(NULL, MEMMAP_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IPI2P_CFG, val);

    IMGP_PIPE_csi_host_ctlr_reset(0); // reset host0
    IMGP_PIPE_csi_host_ctlr_reset(1); // reset dev
    IMGP_PIPE_csi_dev_ctlr_reset();
    IMGP_PIPE_imageres_reset();
    TRACE(LOG_LEVEL_TRACE, "Exit %s\n", __func__);

    return (IMGP_HANDLE)pImgpCtx;
}

/**
 * Terminate image pipeline context - reset IP
 * @param[in] none
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_Exit(IMGP_HANDLE handle)
{
    IMGP_CTX_t *pImgpCtx = (IMGP_CTX_t *)handle;
    int pl;
    for (pl = 0; pl < pImgpCtx->pl_count; pl++) {
        if (pImgpCtx->pl_obj[pl] != NULL)
            IMGP_PipelineDestroy(pImgpCtx, pImgpCtx->pl_obj[pl]);
    }
    if (pImgpCtx->dev)
        free(pImgpCtx->dev);
    IMGP_DhubExit(pImgpCtx->cpu_id);
    free(handle);

    return IMGP_SUCCESS;
}

/**
 * Create image pipeline context
 * @param[in] none
 * @param[out] IMG_PL_CTX_t - allocated context pointer
 */
IMGP_PIPE_HANDLE IMGP_PipelineCreate(IMGP_HANDLE handle, IMGP_SRC_TYPE_t src_id,
                                                            IMGP_SRC_CONFIG_t *src_cfg)
{
    RESULT res;
    IMGP_CTX_t *imgpCtx = (IMGP_CTX_t *) handle;
    int pl = 0, i;

    while(pl < imgpCtx->pl_count) {
        if (imgpCtx->pl_obj[pl]->src.id == src_id) {
            LOG_DEBUG(LOG_MOD_CSI, "Pipeline already exist!\n");
            return imgpCtx->pl_obj[pl];
        }
        pl++;
    }

    IMG_PL_CTX_t *ctx = malloc(sizeof(IMG_PL_CTX_t));
    ASSERT(ctx);
    memset(ctx, 0, sizeof(IMG_PL_CTX_t));
    imgpCtx->pl_obj[imgpCtx->pl_count] = ctx;
    imgpCtx->pl_count++;
    ctx->parent = imgpCtx;
    ctx->p_curr_bcmq[SINK_DHUB] = NULL; /// Initial programming will use direct programming
    ctx->p_curr_bcmq[SINK_DEV] = NULL;
    ctx->p_curr_bcmq[SINK_IMGRES] = NULL;
    ctx->p_curr_bcmq[SINK_LPSENSE] = NULL;
    ctx->exit_count = 0;
    ctx->prgmd_sink = 0;
    ctx->is_frame_available = 0;
    ctx->ipi_eof_count = 0;

    for (i = 0; i < MAX_PL_SINK; ++i) {
        ctx->bcmbuf_q[i].queueCfg.maxQueueLen = BCM_BUFFER_LEN;
        ctx->bcmbuf_q[i].queueCfg.maxBcmBuf = IMGP_BCMBUF_ITEM_MAX;
        ctx->bcmbuf_q[i].queueCfg.bcmBufSize = BCM_BUFFER_SIZE;
        ctx->bcmbuf_q[i].queueCfg.maxDhubCfgQ = IMGP_CFGQ_ITEM_MAX;
        ctx->bcmbuf_q[i].queueCfg.dmaCmdSize = DMA_CMD_BUFFER_SIZE;
        IMGP_BCMBUF_QUEUE_Reset(&ctx->bcmbuf_q[i]);
        IMGP_BCMBUF_QUEUE_Create(&ctx->bcmbuf_q[i]);
    }

    IMGP_FRMQ_Reset(&ctx->frmq);
    IMGP_FRMQ_Resize(&ctx->frmq, MAX_FRAME_QUEUE_SIZE);

    res = IMGP_PipelineConnectSrc(ctx, src_id, src_cfg);
    // TODO: ethan
    //CHECK_RESULT_EXIT(res);
    if (res != IMGP_SUCCESS)
    { return (IMGP_PIPE_HANDLE)-1; }

    ctx->src.id = src_id;
    ctx->state = IMGP_PIPELINE_STATE_INIT;

    return (IMGP_PIPE_HANDLE)ctx;
}

/**
 * Destroy image pipeline context
 * @param[in] IMG_PL_CTX_t - pipeline context
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_PipelineDestroy(IMGP_HANDLE imgp_handle, IMGP_PIPE_HANDLE handle)
{
    IMGP_CTX_t *imgpCtx = (IMGP_CTX_t *)imgp_handle;
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    int pl;
    LOG_DEBUG(LOG_MOD_CSI, "Enter %s\n", __func__);
    for (pl = 0; pl < imgpCtx->pl_count; pl++) {
        if (imgpCtx->pl_obj[pl] == ctx)
            imgpCtx->pl_obj[pl] = imgpCtx->pl_obj[imgpCtx->pl_count];
    }
    imgpCtx->pl_obj[imgpCtx->pl_count] = NULL;
    imgpCtx->pl_count--;
    for (int i = 0; i < MAX_PL_SINK; ++i) {
        IMGP_BCMBUF_QUEUE_Destroy(&ctx->bcmbuf_q[i]);
    }   
    memset(ctx, 0, sizeof(IMG_PL_CTX_t));
    free(ctx);
    LOG_DEBUG(LOG_MOD_CSI, "Exit %s\n", __func__);
    return IMGP_SUCCESS;
}

/**
 * Initialize image proc context
 * @param[in] ctx - Image proc context
 * @param[in] callback function pointer
 * @param[in] context to come with callback function
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_RegisterForEventCallback(IMGP_HANDLE handle, IMGP_EventCallback callback,
                                      void* cbContext)
{
    IMGP_CTX_t *imgpCtx = (IMGP_CTX_t *) handle;
    imgpCtx->callback = callback;
    imgpCtx->cb_ctxt = cbContext;

    return IMGP_SUCCESS;
}

/**
 * To set properties for a pipeline
 * @param[in] handle - pipeline context
 * @param[in] pointer to get config
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineGetProp(IMGP_PIPE_HANDLE handle, IMGP_CONFIG_t *config)
{
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    config->capture_frame_mode = ctx->capture_mode;
    config->capture_frame_interval = ctx->capture_frame_interval;
    config->skip_frame_num = ctx->skip_frame_num;
    config->hblank = ctx->dev_hblank;
    config->scale = ctx->crop.scale;
    config->imgres_paths = ctx->crop.imgres_paths; // active output paths
    config->imgres_oprn = ctx->crop.imgres_oprn;
    config->crop_x_st = ctx->crop.x_st;
    config->crop_x_end = ctx->crop.x_end;
    config->crop_y_st = ctx->crop.y_st;
    config->crop_y_end = ctx->crop.y_end;

    return IMGP_SUCCESS;
}

/**
 * To set properties for a pipeline
 * @param[in] handle - pipeline context
 * @param[in] config such as capture_mode, skip, width, height etc
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineSetProp(IMGP_PIPE_HANDLE handle, IMGP_CONFIG_t *config)
{
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;

    ctx->capture_mode = config->capture_frame_mode;
    ctx->capture_frame_interval = config->capture_frame_interval;
    ctx->skip_frame_num = config->skip_frame_num;
    ctx->dev_hblank = config->hblank;
    ctx->crop.scale = config->scale;
    ctx->crop.imgres_paths = config->imgres_paths; // active output paths
    ctx->crop.imgres_oprn = config->imgres_oprn;
    ctx->crop.x_st = config->crop_x_st;
    ctx->crop.x_end = config->crop_x_end;
    ctx->crop.y_st = config->crop_y_st;
    ctx->crop.y_end = config->crop_y_end;

    return IMGP_SUCCESS;
}

/**
 * To enqueue frames for pipeline
 * @param[in] handle - pipeline context
 * @param[in] frame - frame handle to be enqueued
 *     For CSIHost to Dhub - push the frame address where frame has to be generated
 *     For Dhub to Dev - push the frames where input is loaded
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineEnqueueBuf(IMGP_PIPE_HANDLE handle, void *frame)
{
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    if ( (NULL != frame) && !IMGP_FRMQ_IsFull(&ctx->frmq) ) {
        IMGP_FRMQ_Push(&ctx->frmq, frame);
    }

    return IMGP_SUCCESS;
}

/**
 * Connect or disconnect sink element to a pipeline.
 * To connect a sink pass the sink to API. To connect multiple sink 'logical OR' sinks
 * To disconnect a sink avoid sink element
 * src-sink Pipe is programmed in this API
 * @param[in] handle - pipeline context
 * @param[in] sink - multiple sink elements can be connected by doing logical OR
 *                   eg: To connect both sink IMGP_SINK_DHUB|IMGP_SINK_DEV
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineConnectSink(IMGP_PIPE_HANDLE handle, IMGP_SINK_TYPE_t sink_id)
{
    IMG_PL_CTX_t *ctx;
    DHUB_CHANNEL dhub_chnl;
    IMGP_PIPELINES_t pl;
    RESULT res;
    int ipi;

    ctx = (IMG_PL_CTX_t *)handle;
    ctx->pipe_base_addr = 0x0;

    /// Program Sink = DEV
    if (sink_id & IMGP_SINK_DEV) {
#ifdef CSI_DEV
        dw_csi_config csi_cfg;
#endif
        pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_DEV);
        if (pl == IMGP_PIPELINE_INVALID) {
            TRACE(LOG_LEVEL_ERROR, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
            return IMGP_INVALID_PL_REQ;
        }

        if (ctx->src.id == IMGP_SRC_CSI_RX1) {
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV0;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
#if USE_HOST_EOF
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                           imageProcDhubSemMap_imageProc64b_imageProc_intr12, ctx, IMGP_EOFHandler);
#else
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                           imageProcDhubSemMap_imageProc64b_imageProc_intr3, ctx, IMGP_EOFHandler);
#endif
            }
            ipi = 0;
        } else if (ctx->src.id == IMGP_SRC_CSI_RX2) {
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DV1;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
#if USE_HOST_EOF
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                           imageProcDhubSemMap_imageProc64b_imageProc_intr13, ctx, IMGP_EOFHandler);
#else
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                        imageProcDhubSemMap_imageProc64b_imageProc_intr4, ctx, IMGP_EOFHandler);
#endif
            }
            ipi = 1;
        } else {
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_DH2DV;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                           imageProcDhubSemMap_imageProc64b_imageProc_intr7, ctx, IMGP_EOFHandler);
            }
            ipi = 2;
        }
        /// Program PIPE ahead of Device since Tx reset is done part of PIPE program
        /// Only needed when pipeline is started after power-on. No need on EOF
        if (ctx->state != IMGP_PIPELINE_STATE_STREAMING) {
            IMGP_CTX_t *imgpCtx;
            imgpCtx = (IMGP_CTX_t *)ctx->parent;
#ifdef CSI_DEV
            if (imgpCtx->dev == NULL) {
                imgpCtx->dev = dw_csi_device_create(IMG_CSI_DEV_REG_BASE);
            }
            ASSERT(imgpCtx->dev);
            IMGP_CsiDevPopulateParams(ctx, &csi_cfg);
//            ctx->dev_hblank = csi_cfg.hbp_time;
            dw_csi_device_setconfig(imgpCtx->dev, ipi, &csi_cfg);
            dw_csi_device_init(imgpCtx->dev, ipi);
#endif
        }
        res = IMGP_PIPE_Configure(ctx, pl);
        CHECK_RESULT_EXIT(res);

        /// Start Dhub source only after setting sink & pipe
        if ((ctx->state == IMGP_PIPELINE_STATE_STREAMING) && (ctx->src.id == IMGP_SRC_DHUB)) {
            IMGP_DhubStart(ctx, DHUB_CHNL_1R);
            IMGP_PIPE_tg_start(ctx, IMGP_DHUB_TO_DV, 0);
        }

        ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id = IMGP_SINK_DEV;
    }

    if (sink_id & IMGP_SINK_IMGRES) {
        pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_IMGRES);
        if (pl == IMGP_PIPELINE_INVALID) {
            TRACE(LOG_LEVEL_ERROR, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
            return IMGP_INVALID_PL_REQ;
        }
        if (ctx->src.id == IMGP_SRC_CSI_RX1 || ctx->src.id == IMGP_SRC_CSI_RX2) {
            dhub_chnl = DHUB_CHNL_7W;
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_IMAGERESWRAP;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                     imageProcDhubSemMap_imageProc64b_imageProc_intr11, ctx, IMGP_EOFHandler);
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                     imageProcDhubSemMap_imageProc64b_imageProc_intr0, ctx, IMGP_EOFHandler);
#ifdef OVFLOW_DEBUG
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                     imageProcDhubSemMap_imageProc64b_imageProc_intr14, ctx, IMGP_EOFHandler);
                IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                     imageProcDhubSemMap_imageProc64b_imageProc_intr15, ctx, IMGP_EOFHandler);
#endif
            }
        }

        if ( (ctx->state != IMGP_PIPELINE_STATE_STREAMING) &&
             (ctx->crop.imgres_paths & IMGRES_DHUB) ) {
            DhubChannelClear(&IMGP_dhubHandle.dhub, dhub_chnl, NULL);
        }
        res = IMGP_PIPE_Configure(ctx, pl);
        CHECK_RESULT_EXIT(res);
        if ( (ctx->crop.imgres_paths & IMGRES_DHUB) &&
            ( (ctx->state == IMGP_PIPELINE_STATE_STREAMING) ||
              !IS_HW_CAPTURE_MODE(ctx->capture_mode) )) {
            IMGP_DhubStart(ctx, dhub_chnl);
        }
        ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id = IMGP_SINK_IMGRES;
    }

    if (sink_id & IMGP_SINK_LPSENSE) {
        pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_LPSENSE);
        if (pl == IMGP_PIPELINE_INVALID) {
            TRACE(LOG_LEVEL_ERROR, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
            return IMGP_INVALID_PL_REQ;
        }
        ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id = IMGP_SINK_LPSENSE;
    }
    /// Program Sink = DHUB
    if (sink_id & IMGP_SINK_DHUB) {
        pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_DHUB);
        if (pl == IMGP_PIPELINE_INVALID) {
            TRACE(LOG_LEVEL_ERROR, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
            return IMGP_INVALID_PL_REQ;
        }

        if (ctx->src.id == IMGP_SRC_CSI_RX1) {
            dhub_chnl = DHUB_CHNL_3W;
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH0;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
#ifdef ENABLE_CHANNEL_INTR
                if (ctx->capture_mode == CONTINUOUS_CAPTURE_SW) {
#endif
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                         imageProcDhubSemMap_imageProc64b_CH1_intr,
                                         ctx, IMGP_EOFHandler);
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                         imageProcDhubSemMap_imageProc64b_imageProc_intr12,
                                         ctx, IMGP_EOFHandler);
#ifdef ENABLE_CHANNEL_INTR
                } else {
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                         imageProcDhubSemMap_imageProc64b_CH1_intr,
                                         ctx, IMGP_EOFHandler);
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                         imageProcDhubSemMap_imageProc64b_imageProc_intr12,
                                         ctx, IMGP_EOFHandler);
                }
#endif
            }
        } else { //IMGP_SRC_CSI_RX2
            dhub_chnl = DHUB_CHNL_5W;
            ctx->pipe_base_addr = IMG_PIPE_REG_BASE + RA_IMGPIPE_H2DH1;
            if (ctx->state == IMGP_PIPELINE_STATE_INIT) {
#ifdef ENABLE_CHANNEL_INTR
                if (ctx->capture_mode == CONTINUOUS_CAPTURE_SW) {
#endif
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                          imageProcDhubSemMap_imageProc64b_CH2_intr, ctx, IMGP_EOFHandler);
#ifdef ENABLE_CHANNEL_INTR
                } else {
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                 imageProcDhubSemMap_imageProc64b_CH2_intr, ctx, IMGP_EOFHandler);
                    IMGP_DhubIntrRegisterHandler(&IMGP_dhubHandle,
                                 imageProcDhubSemMap_imageProc64b_imageProc_intr13,
                                 ctx, IMGP_EOFHandler);
                }
#endif
            }
        }
        if (ctx->state != IMGP_PIPELINE_STATE_STREAMING) {
            DhubChannelClear(&IMGP_dhubHandle.dhub, dhub_chnl, NULL);
        }
        res = IMGP_PIPE_Configure(ctx, pl);
        CHECK_RESULT_EXIT(res);
        if ((ctx->state == IMGP_PIPELINE_STATE_STREAMING) ||
                           !IS_HW_CAPTURE_MODE(ctx->capture_mode) ) {
            IMGP_DhubStart(ctx, dhub_chnl);
        }
        ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id = IMGP_SINK_DHUB;
    }
    if ( (ctx->state == IMGP_PIPELINE_STATE_INIT) ||
         (ctx->state == IMGP_PIPELINE_STATE_SUSPEND) ) {
        ctx->state = IMGP_PIPELINE_STATE_RUNNING;
    }

    return IMGP_SUCCESS;
}

/**
 * Start image pipeline stream
 * @param[in] ctx - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_PipelineStart(IMGP_HANDLE handle)
{
    int8_t res = 0; // TODO: ethan set
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;

    LOG_DEBUG(LOG_MOD_CSI, "Enter %s\n", __func__);
    if (ctx->state < IMGP_PIPELINE_STATE_RUNNING) {
        LOG_ERROR(LOG_MOD_CSI, "Pipeline in wrong state[%d].\n", ctx->state);
        return IMGP_FAIL;
    }
    if (ctx->state == IMGP_PIPELINE_STATE_STREAMING) {
        LOG_ERROR(LOG_MOD_CSI, "Pipeline is already in streaming state[%d].\n", ctx->state);
        return IMGP_FAIL;
    }
    if (ctx->state == IMGP_PIPELINE_STATE_SUSPEND) {
        IMGP_PipelineConnectSink(ctx, ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id |
                                  ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id |
                                  ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id |
                                  ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id);
    } else {
         if (ctx->src.id == IMGP_SRC_CSI_RX1) {
            if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id)
#if USE_HOST_EOF
                BCM_SCHED_SetMux(CSI_RX1_DEV_QUEUE, 17); //IPI HC0 input end-of-frame interrupt
#else
                BCM_SCHED_SetMux(CSI_RX1_DEV_QUEUE, 11);
#endif
            if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id) {
            	if (ctx->capture_mode != CONTINUOUS_CAPTURE_SW) {
            		BCM_SCHED_SetMux(CSI_RX1_DHUB_QUEUE, 13); //Host2Dhub0
            	} else {
            		BCM_SCHED_SetMux(CSI_RX1_DHUB_QUEUE, 1); //Host0Dhub Channel Completion
                        BCM_SCHED_AutoPushCmd(CSI_RX1_DHUB_QUEUE, 1); //Enable auto push for continuous mode
            	}
            }
            if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id)
            {
                if( IS_HW_CAPTURE_MODE(ctx->capture_mode) )
                    BCM_SCHED_SetMux(CSI_RX1_IMGRES_QUEUE, 16); // imageres2dhub
                else
                    BCM_SCHED_SetMux(CSI_RX1_IMGRES_QUEUE, 21); // LPSense EOF
            }
                BCM_SCHED_SetMux(CSI_RX1_IMGRES_QUEUE, 21); // imageres2dhub
        } else if(ctx->src.id == IMGP_SRC_CSI_RX2) {
            if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id) {
#if USE_HOST_EOF
                BCM_SCHED_SetMux(CSI_RX2_DEV_QUEUE, 18); //IPI HC0 input end-of-frame interrupt
#else
                BCM_SCHED_SetMux(CSI_RX2_DEV_QUEUE, 12);
#endif
            }
            if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id) {
				if (ctx->capture_mode != CONTINUOUS_CAPTURE_SW) {
					BCM_SCHED_SetMux(CSI_RX2_DHUB_QUEUE, 14); //Host2Dhub1
				} else {
					BCM_SCHED_SetMux(CSI_RX2_DHUB_QUEUE, 2); //Host1Dhub Channel Completion
                    			BCM_SCHED_AutoPushCmd(CSI_RX2_DHUB_QUEUE, 1); //Enable auto push for continuous mode
				}
            }
            if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id)
                BCM_SCHED_SetMux(CSI_RX2_IMGRES_QUEUE, 21); // imageres2dhub
        } else if(ctx->src.id == IMGP_SRC_DHUB) {
            BCM_SCHED_SetMux(DHUB_QUEUE, 15); //Dhub2Dev
        }
    }
#ifndef DIRECT_WR
    IMGP_PipelineStream(ctx, ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id |
                                  ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id |
                                  ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id|
                                  ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id);
#else
    LOG_INFO(LOG_MOD_CSI,"Using direct program. no bcm\n");

    	ctx->state = IMGP_PIPELINE_STATE_STREAMING;

#endif

    if (ctx->src.id == IMGP_SRC_DHUB) {
        void *tmp_bcm = ctx->p_curr_bcmq[SINK_DEV];
        ctx->p_curr_bcmq[SINK_DEV] = NULL; // To program immediately set BCM buffer as NULL
        IMGP_DhubStart(ctx, DHUB_CHNL_1R);
        IMGP_PIPE_tg_start(ctx, IMGP_DHUB_TO_DV, 0);
        ctx->p_curr_bcmq[SINK_DEV] = tmp_bcm;
    } else {
        int host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
        dw_mipi_csi_host_wakeup(host_id);
        ctx->is_frame_available = 0;
    }

    LOG_DEBUG(LOG_MOD_CSI, "Exit %s\n", __func__);
    return res;
}

/**
 * Stop image pipeline stream
 * @param[in] ctx - pipeline context
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_PipelineStop(IMGP_HANDLE handle)
{
    int8_t res = 0;
    uint32_t host_id = 0;
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    int i = 0;

    LOG_DEBUG(LOG_MOD_CSI, "Enter %s\n", __func__);

    if (ctx->state != IMGP_PIPELINE_STATE_STREAMING) {
        LOG_ERROR(LOG_MOD_CSI, "FAILED: No pipelines are active\n");
    } else {
        ///TODO: Implement stop sequence
        ctx->state = IMGP_PIPELINE_STATE_SUSPEND;
        if (ctx->src.id == IMGP_SRC_DHUB) {
            ctx->exit_count = 1;
        } else {
            host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
            // Wait for last interrupt in case of continuous capture & dev case
            if (ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id & IMGP_SINK_LPSENSE) {
                LOG_INFO(LOG_MOD_CSI,"Stopping csi :%d for lpsense path\n", host_id);
                dw_mipi_csi_host_reset(host_id);
                return res;
            }
            if (IS_HW_CAPTURE_MODE(ctx->capture_mode)) {
            	if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id & IMGP_SINK_DHUB) {
            		if (ctx->p_curr_bcmq[SINK_DHUB]) {
            			IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_DHUB], ctx->p_curr_bcmq[SINK_DHUB]);
            			ctx->p_curr_bcmq[SINK_DHUB] = NULL;
            		}
            		IMGP_PIPE_Disable(ctx, IMGP_CSI2HOST_TO_DH);
            		IMGP_PIPE_Flush(ctx, IMGP_CSI2HOST_TO_DH);
            		ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id = 0;
            	} else if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id & IMGP_SINK_IMGRES) {
            		if (ctx->p_curr_bcmq[SINK_IMGRES]) {
            			IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_IMGRES], ctx->p_curr_bcmq[SINK_IMGRES]);
            			ctx->p_curr_bcmq[SINK_IMGRES] = NULL;
            		}
            		IMGP_PIPE_Disable(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);
            		IMGP_PIPE_Flush(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);
            		ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id = 0;
            	}
            	if (ctx->curr_frame) {
            		IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
            		ctx->curr_frame = NULL;
            	}
            	if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id & IMGP_SINK_DEV) {
            		ctx->exit_count = 1;
            	} else {
            		ctx->exit_count = 0;
            		dw_mipi_csi_host_reset(host_id);
            		LOG_INFO(LOG_MOD_CSI, "Stop Operation Completed for single shot mode\n");
            	}
            } else {
                ctx->exit_count = 1;
            }
            if (ctx->exit_count == 1) {
                LOG_INFO(LOG_MOD_CSI, "Wait for Stop Completion...flag:%d\n", wait_stop_flag);
                volatile TickType_t tickStart = xTaskGetTickCount();
                volatile TickType_t tickEnd = xTaskGetTickCount();
                while((wait_stop_flag == true) && (1000 > check_tick_diff_32bit(tickStart, tickEnd))){
                	tickEnd = xTaskGetTickCount();
                	vTaskDelay(10);
                };
                if (wait_stop_flag == true) {
                	LOG_INFO(LOG_MOD_CSI, "Stop Completion Timeout !!!\n");
                	if (ctx->src.id == IMGP_SRC_DHUB) {
                	    /// Add stop sequence for Dhub2Dev
                	} else {

                		int host_id = ctx->src.id == IMGP_SRC_CSI_RX2 ? 1 : 0;
                		// Wait for last interrupt in case of continuous capture & SW capture
                	    if (ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id && !IS_HW_CAPTURE_MODE(ctx->capture_mode)) {
                	        if (ctx->p_curr_bcmq[SINK_DHUB]) {
                	            IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_DHUB], ctx->p_curr_bcmq[SINK_DHUB]); // push last used
                	             ctx->p_curr_bcmq[SINK_DHUB] = NULL;
                	        }
                            if (host_id == 1) {
                	        	BCM_SCHED_AutoPushCmd(CSI_RX2_DHUB_QUEUE, 0);
                	        } else {
                	        	BCM_SCHED_AutoPushCmd(CSI_RX1_DHUB_QUEUE, 0);
                	        }
                	        IMGP_PIPE_Disable(ctx, IMGP_CSI2HOST_TO_DH);
                	        IMGP_PIPE_Flush(ctx, IMGP_CSI2HOST_TO_DH);

                	        ctx->sink[SINK_INDEX(IMGP_SINK_DHUB)].id = 0;
                	    }
                	    if (ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id) {
                	        if (ctx->p_curr_bcmq[SINK_DEV]) {
                	            IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_DEV], ctx->p_curr_bcmq[SINK_DEV]); // push last used
                	            ctx->p_curr_bcmq[SINK_DEV] = NULL;
                	        }
                	        IMGP_PIPE_Disable(ctx, IMGP_CSI2HOST_TO_DV);
                	        IMGP_PIPE_Flush(ctx, IMGP_CSI2HOST_TO_DV);

                	        ctx->sink[SINK_INDEX(IMGP_SINK_DEV)].id = 0;

                	    }
                	    if (ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id) {
                	        if (ctx->p_curr_bcmq[SINK_IMGRES]) {
                	            IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_IMGRES], ctx->p_curr_bcmq[SINK_IMGRES]);
                	            ctx->p_curr_bcmq[SINK_IMGRES] = NULL;
                	        }
                	        IMGP_PIPE_Disable(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);
                	        IMGP_PIPE_Flush(ctx, IMGP_CSI2IMGRES_TO_DH_LPSENSE);

                	        ctx->sink[SINK_INDEX(IMGP_SINK_IMGRES)].id = 0;
                	    }
                	    if (ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id) {
                	        if (ctx->p_curr_bcmq[SINK_LPSENSE]) {
                	            IMGP_BCMBUF_QUEUE_push(&ctx->bcmbuf_q[SINK_LPSENSE], ctx->p_curr_bcmq[SINK_LPSENSE]);
                	            ctx->p_curr_bcmq[SINK_LPSENSE] = NULL;
                	        }

                	        ctx->sink[SINK_INDEX(IMGP_SINK_LPSENSE)].id = 0;
                	    }
                	    dw_mipi_csi_host_reset(host_id);
                	}
                	if (ctx->curr_frame) {
                		IMGP_PipelineEnqueueBuf(ctx, ctx->curr_frame);
                		ctx->curr_frame = NULL;
                	}
                	LOG_DEBUG(LOG_MOD_CSI, "Stop Operation Completed after timeout\n");
                }
            }
#ifdef CSI_DEV
            csi_dphy_phy_off(ctx->parent);
#endif
            wait_stop_flag = true;
            if (host_id == 1) {
                BCM_SCHED_QueueFlush(CSI_RX2_DHUB_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX2_DEV_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX2_IMGRES_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX2_LPSENSE_QUEUE);
                BCM_SCHED_SetMux(CSI_RX2_DHUB_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX2_DEV_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX2_IMGRES_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX2_LPSENSE_QUEUE, 0x10);

            } else {
                BCM_SCHED_QueueFlush(CSI_RX1_DHUB_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX1_DEV_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX1_IMGRES_QUEUE);
                BCM_SCHED_QueueFlush(CSI_RX1_LPSENSE_QUEUE);
                BCM_SCHED_SetMux(CSI_RX1_DHUB_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX1_DEV_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX1_IMGRES_QUEUE, 0x10);
                BCM_SCHED_SetMux(CSI_RX1_LPSENSE_QUEUE, 0x10);
            }
        }
    	ctx->exit_count = 0;
    }

    return res;
}

/**
 * Capture frame from CSI Host
 * @param[in] handle - pipeline context
 * @param[in] host_id - csi host id
 * @param[in] mode - Single frame, Nth frame, continuous capture. Also Trigger can be SW or HW
 * @param[in] frame_num - frame to capture
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_TriggerFrameCapture(IMGP_PIPE_HANDLE handle, IMGP_SINK_TYPE_t sink_id)
{
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    IMGP_PIPELINES_t pl;
#ifdef ENABLE_CHANNEL_INTR
    if (ctx->capture_mode == SINGLE_CAPTURE_SW) {
        ctx->triggerCapture = 1;
        ctx->triggerCount   = 1;
    }
#endif

    if (sink_id & IMGP_SINK_DHUB) {
    	pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_DHUB);
    	if (pl == IMGP_PIPELINE_INVALID) {
    		LOG_DEBUG(LOG_MOD_CSI, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
    		return IMGP_INVALID_PL_REQ;
    	}
        volatile TickType_t tickStart = xTaskGetTickCount();
        volatile TickType_t tickEnd = xTaskGetTickCount();
        while (!ctx->is_frame_available && (MAX_FRAME_DELAY_MS > check_tick_diff_32bit(tickStart, tickEnd))) {
            LOG_DEBUG(LOG_MOD_CSI, "Cannot trigger now since frame is not reached image pipe. wait for 100ms \n");
            vTaskDelay(100);
            tickEnd = xTaskGetTickCount();
        }
        if (!ctx->is_frame_available) {
            LOG_DEBUG(LOG_MOD_CSI, "Exiting from trigger since frame is not available after timeout \n");
            return IMGP_FAIL;
        }
    } else if (sink_id & IMGP_SINK_IMGRES) {
        pl = IMGP_GetPipelineId(ctx->src.id, IMGP_SINK_IMGRES);
        if (pl == IMGP_PIPELINE_INVALID) {
        	LOG_DEBUG(LOG_MOD_CSI, "%s %d: Invalid Pipeline [%d].\n", __func__, __LINE__, pl);
        	return IMGP_INVALID_PL_REQ;
        }
    } else {
    	LOG_DEBUG(LOG_MOD_CSI, "%s %d: IMGP Capture not supported on sink:%x \n", __func__, __LINE__, sink_id);
    	return IMGP_INVALID_PARAM;
    }
    IMGP_PIPE_TriggerFrameCapture(ctx, pl);

    return IMGP_SUCCESS;
}

RESULT IMGP_GetCounters(IMGP_PIPE_HANDLE handle, uint32_t *counters)
{
	IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
	memcpy(counters, ctx->frameCount, sizeof(ctx->frameCount));
	return IMGP_SUCCESS;
}

/**
 * Print CSI, Dhub status
 * @param[in] ctx - pipeline context
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_DisplayStatus(IMGP_PIPE_HANDLE handle)
{
    int rx_id = 0;
    IMG_PL_CTX_t *ctx = (IMG_PL_CTX_t *)handle;
    ASSERT(ctx);
    if(!ctx) {
        return IMGP_SUCCESS;
    }
    if(ctx->src.id != IMGP_SRC_DHUB) {
        dw_mipi_csi_status(ctx->src.id);
    }
    switch(ctx->src.id) {
        case IMGP_SRC_CSI_RX2:
            rx_id = 1;
        case IMGP_SRC_CSI_RX1:
            LOG_INFO(LOG_MOD_CSI, "IMGP Status:\n");
            LOG_DEBUG(LOG_MOD_CSI, "CSIRx%dToDhub EOF Count: %d\n", rx_id, ctx->frameCount[0]);
            LOG_DEBUG(LOG_MOD_CSI, "CSIRx%dToDev EOF Count: %d\n", rx_id, ctx->frameCount[1]);
            LOG_DEBUG(LOG_MOD_CSI, "CSIRx%dToImgRes EOF Count: %d\r\n", rx_id, ctx->frameCount[2]);
            LOG_DEBUG(LOG_MOD_CSI, "IPI%d EOF Count:%d \n",  rx_id, ctx->ipi_eof_count);
#ifdef OVFLOW_DEBUG
            LOG_DEBUG(LOG_MOD_CSI, "CSIRx%dToImgRes Overflow count: 0x%x    0x%x\r\n",
                                                rx_id, ctx->imgResOvflow[0] , ctx->imgResOvflow[1]);
#endif
        break;
        case IMGP_SRC_DHUB:
        	LOG_INFO(LOG_MOD_CSI, "\nIMGP Status:");
        	LOG_DEBUG(LOG_MOD_CSI, "Dhub2Dev EOF Count: %d\n", ctx->frameCount[0]);
        break;
    }
    return 0; // TODO: ethan return
}
