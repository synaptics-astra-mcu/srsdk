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
* @file
*
* @brief
*
* @details Flow:
*
*/

#ifndef _MISSING_API_H
#define _MISSING_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "img_pipeline.h"
#include "imageProcDhub.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_bcmbuf_queue.h"
#include "imgproc_frmq.h"
#include "imgproc.h"
#include "imgproc_api_dhub_config.h"

#include "mipi_misc_hal.h"
#include "snps_dphy_csi2.h"
#include "dw_mipi_csi.h"
//#include "dw_mipi_wrapper.h"
#include "imgp_util.h"
#include "imgproc_bcmbuf.h"
#ifdef CSI_DEV
#include "dw_csi_device.h"
#endif
#include "imgp_util.h"
#include <stdint.h>

// TODO: remove file
void IMGP_PIPE_csi_host_ctlr_reset( uint8_t host_id);
void IMGP_PIPE_all_path_reset();
void dw_mipi_csi_set_csi2param(int index, int timing, int interface, int virt_ch, int auto_flush);
void dw_mipi_dv_init_seq(int index);
void DhubChannelClear(void *hdl, SIGN32 id, T64b cfgQ[]);
void IMGP_DhubInit(SIGN32 cpuId);
void IMGP_DhubExit(SIGN32 cpuId);
IMGP_HANDLE IMGP_Init();
IMGP_QUEUE_ERROR IMGP_FRMQ_Resize(IMGP_FRMQ *frmq, unsigned int size);
RESULT IMGP_PIPE_Configure(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl);
void IMGP_DhubIntrRegisterHandler(HDL_dhub2d *pdhubHandle, int intr, void *pArgs, IMGP_DHUB_INTR_HANDLER intrHandler) ;
int dw_mipi_csi_irq1(int irq, void *dev_id);
int IMGP_BCMDHUB_AutoPush(int cpcbID, int intrType, int enable);
int snps_dphy_power_off(struct phy *dphy);
int snps_dphy_init(struct phy *dphy);
int snps_dphy_power_on(struct phy *dphy);
void csi2_dphy_setppictrl(int csi, int active,int multich);
void csi2_dphy_basedir(struct snps_dphy *dev, int en);

void dw_mipi_csi2_dphy_reset(struct snps_dphy *dev);
void dphy1_test_clr(struct snps_dphy *dev);
void snps_dphy_check_stopstate(struct snps_dphy *state);
int snps_dphy_te_read(struct snps_dphy *dev, unsigned int addr);
void snps_dphy_te_write(struct snps_dphy *dev, u8 address, u8 * data, u8 data_length);
void snps_dphy_seteq(struct snps_dphy *dev, int eq);
void snps_dphy_set_termination(struct snps_dphy *dev, int term);
int snps_dphy_param_config(struct phy *dphy, int comp_en);


typedef int (*irq_handle_func)(void* param);
int diag_GICSetHandle(int intId, irq_handle_func handle, void* param);
void diag_GICSetInt(int MPid, int intId, int enable);

//#define printf(...) do{} while(0)
//#define assert(...) do{} while(0)
#define exit(...)   do{} while(0)
#define spin_lock_init(...) do{} while(0)
int delay_us_real(int x);
void dw_mipi_get_configure(int index, void *config);

HRESULT SHM_Initialize(int isServer, int bEnableDebug);

void csi2_writel(unsigned long address, unsigned long value);
void IMGP_PIPE_csi_dev_ctlr_reset();
struct dw_csi_device *dw_csi_device_create(unsigned int base_addr);
void dw_csi_device_init(struct dw_csi_device *dev, unsigned char instance);
#ifdef CSI_DEV
void dw_csi_device_setconfig(struct dw_csi_device *dev, int index, dw_csi_config *config);
#endif
void dw_mipi_csi_dphy_configure(struct dw_csi_device *dev);
void dw_mipi_csi_dphy_init();
void dw_mipi_csi_dphy_configure(struct dw_csi_device *dev);
RESULT IMGP_RegisterForEventCallback(IMGP_HANDLE handle, IMGP_EventCallback callback,
                                      void* cbContext);
void IMGP_PIPE_tg_start(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl, uint8_t host_id);
struct dw_csi_device *IMGP_GetCsiDev(IMG_PL_CTX_t *ctx);
int snps_dphy_probe(struct snps_dphy *state, int index);
void gen3_if1_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data);

u32 phy_read_part(struct snps_dphy *dev,unsigned int address,
        unsigned char shift, unsigned char width);
void gen3_if2_write(struct snps_dphy *dev,
        unsigned int address, unsigned int data);

void csi2_dphy_setphy_cfgclkoff(struct snps_dphy *dev, int off);
void csi2_dphy_sethsfreqrange(struct snps_dphy *dev, int hsfreq);
void csi2_dphy_stopstate_wait(struct snps_dphy *dev, unsigned int lanes);
void csi_dphy_phy_off(struct dw_csi_device *dev);

RESULT IMGP_PIPE_Flush(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl);
RESULT IMGP_PIPE_Disable(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl);
void BCM_SCHED_QueueFlush(UNSG32 QID);

void IMGP_PIPE_TriggerFrameCapture(IMG_PL_CTX_t *ctx, IMGP_PIPELINES_t pl);

#ifdef __cplusplus
}
#endif

#endif
