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

#define CONFIG_MODULE_IMAGE_PROC_LITE_ENABLED				0

#if (CONFIG_MODULE_LP_SENSE_ENABLED == 0) && (CONFIG_MODULE_IMAGE_PROC_LITE_ENABLED)
#if RUN_UNITY_TEST


#include "syna_device.h"

#include "imgproc_wrapper_lite.h"
#include "sr100_memmap.h"
#include "gear1_cfg.h"
#include "global.h"
#include "imageProcGbl.h"
#include "lp_sense_registers.h"
#include "dw_mipi_wrapper.h"
#include "dev_common.h"
#include "logger.h"

#include "missing_api.h" // TODO:Move only CSI function to another file in M4
    /* helper MACROs */
#define GETL_BIT_MASK(N_BIT)     ( (1<<N_BIT) - 1 )
#define GETL_BIT(VALUE, BIT_POS, N_BIT)  ( (VALUE & (GETL_BIT_MASK(N_BIT) << BIT_POS ) ) >> BIT_POS )
#define SETL_BIT(VARIABLE, VALUE, BIT_POS, N_BIT)    ( VARIABLE = (VARIABLE & (~(GETL_BIT_MASK(N_BIT) << BIT_POS) ) ) | ( (VALUE & GETL_BIT_MASK(N_BIT)) << BIT_POS ) )

#ifdef SECURE_REG_BASE
#define IMGL_GBL_REG_BASE MEMMAP_IMG_GBL_REG_BASE
#define IMGL_LPS_LPSENSE_REG_BASE MEMMAP_LPS_LPSENSE_REG_BASE
#else
#define IMGL_GBL_REG_BASE  (MEMMAP_IMG_GBL_REG_BASE - 0x10000000)
#define IMGL_LPS_LPSENSE_REG_BASE (MEMMAP_LPS_LPSENSE_REG_BASE - 0x10000000)
#endif

#define IMGL_ReadReg(reg)                 (*(volatile unsigned int*)(reg))
#define IMGL_WriteReg(reg, val)     ((*(volatile unsigned int*)(reg))=val)

static int g_frameprocessing_done_intr_count = 0;
static int g_fmin1_frame_stored_intr_count = 0;

#define DIRECT_CSI

/*********** ISR ****************/
/**
 * ISR handles the event
 * ISR acknowledge the interrupt (Write 1 to clear)
 *
 * Interrupts are enabled via LPS_INT_EN_CFG register
 *
 *
 *	FRAME_PROCESSING_DONE, FMIN1_FRAME_STORED, AMIN_THRESHOLD_IND, AMIN_BLOCK_RDY,
 *	IMAGE_CHANGE_DETECTED, VOICE_ACTIVITY_DETECTED get each a unique ICU input.
 *	All the rest of the interrupt sources share the same ICU input.
 *	INVALID_FRAME interrupt combines multiple frame error indications from FVF according to FVF_INT_EN_CFG register.
 *
 */
ISR_CODE void LPSENSE_frm_prcssing_done_Handler(void)
{
	uint32_t	status = 0;
	status = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE  + RA_LP_SENSE_LPS_STATUS);

	//TODO: send the status to application
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE  + RA_LP_SENSE_LPS_STATUS, MSK32LP_SENSE_LPS_STATUS_FRAME_PROCESSING_DONE_STAT);

	g_frameprocessing_done_intr_count ++;
}

ISR_CODE void LPSENSE_fmin1_frm_stored_Handler(void)
{
	uint32_t	status = 0;
	status = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE  + RA_LP_SENSE_LPS_STATUS);

	//TODO: send the status to application
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE  + RA_LP_SENSE_LPS_STATUS, MSK32LP_SENSE_LPS_STATUS_FMIN1_FRAME_STORED_STAT);

	g_fmin1_frame_stored_intr_count ++;
}


uint32_t imgproc_lite_init(void)
{
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_init >>> \n");
	uint32_t val;
	/* enable all clocks in gear1*/
	val = 0x7FFFFF;
	IMGL_WriteReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_clk_enable, val);

	//val = ~MSK32gear1_cfg_ref_pll_gear3_clk_sel;
	//IMGL_WriteReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_ref_pll, val);

	/*TOCHECK if required*/
	val = 0xffffffff;
	IMGL_WriteReg(MEMMAP_GLOBAL_REG_BASE + RA_global_clk_enable1, val);
	IMGL_WriteReg(MEMMAP_GLOBAL_REG_BASE + RA_global_clk_enable2, val);

	/* Update clock configuration */
	val = IMGL_ReadReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_update);
	val = val|MSK32gear1_cfg_update_all_clk_cfg;
	IMGL_WriteReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_update, val);

	/*  Release all lpsense module from reset */
	val = IMGL_ReadReg(MEMMAP_LPS_G1_REG_BASE  + RA_gear1_cfg_sticky_rstn);
	SETL_BIT(val, 1, LSb32gear1_cfg_sticky_rstn_csi_rstn, bgear1_cfg_sticky_rstn_csi_rstn);
	val = 0x1FFFF;// TODO enable only required modules in m4
	IMGL_WriteReg(MEMMAP_LPS_G1_REG_BASE  + RA_gear1_cfg_sticky_rstn, val);

	/* Always configure CSI0 IPI from lpsense clk in M4 */
	val = IMGL_ReadReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_ref_pll);
	SETL_BIT(val, 0, LSb32gear1_cfg_ref_pll_lps_ipi_clk_sel, bgear1_cfg_ref_pll_lps_ipi_clk_sel);
	IMGL_WriteReg(MEMMAP_LPS_G1_REG_BASE + RA_gear1_cfg_ref_pll, val);

	/* Reset for CSIrx0 and CSIrx0 registers*/
	val = IMGL_ReadReg(IMGL_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
	SETL_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_presetn_csiRx0, bimageProcGbl_SWRST_CTRL_presetn_csiRx0);
	SETL_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_resetn_csiRx0, bimageProcGbl_SWRST_CTRL_resetn_csiRx0);
	IMGL_WriteReg(IMGL_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

	SETL_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_presetn_csiRx0, bimageProcGbl_SWRST_CTRL_presetn_csiRx0);
	SETL_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_resetn_csiRx0, bimageProcGbl_SWRST_CTRL_resetn_csiRx0);
	IMGL_WriteReg(IMGL_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);

	/*LpSense Global Reset*/
	val = IMGL_ReadReg(MEMMAP_IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL);
	SETL_BIT(val, 0, LSb32imageProcGbl_SWRST_CTRL_lpsense_rstn, bimageProcGbl_SWRST_CTRL_lpsense_rstn);
	IMGL_WriteReg(MEMMAP_IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);
	SETL_BIT(val, 1, LSb32imageProcGbl_SWRST_CTRL_lpsense_rstn, bimageProcGbl_SWRST_CTRL_lpsense_rstn);
	IMGL_WriteReg(MEMMAP_IMG_GBL_REG_BASE + RA_imageProcGbl_SWRST_CTRL, val);


	/*Disable FVF and IPI2PIXEL during Initialization */

	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0);
	SETL_BIT( val, 0, LSb32LP_SENSE_FVF_CFG0_FVF_ENABLE, bLP_SENSE_FVF_CFG0_FVF_ENABLE );
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0, val);

	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IPI2P_CFG);
	SETL_BIT( val, 0, LSb32LP_SENSE_IPI2P_CFG_IPI2P_EN, bLP_SENSE_IPI2P_CFG_IPI2P_EN );
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IPI2P_CFG, val);

	/* Configure IPI halt src as FVF */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG);
	SETL_BIT( val, 0, LSb32LP_SENSE_LPS_CFG_IPI_HALT_SRC, bLP_SENSE_LPS_CFG_IPI_HALT_SRC);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG, val);

	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_init <<< \n");
	return 0;

}

uint32_t imgproc_lite_configure(IMGL_SRC_CONFIG_t *pSrcCfg)
{
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_configure >>>\n");
	uint32_t val;

	/* Configure CSI0 Parameters*/
#ifdef DIRECT_CSI
    dw_mipi_csi_set_csi2param(0, pSrcCfg->timing, pSrcCfg->interface,
    		pSrcCfg->virt_ch, 1);
    dw_mipi_csi_set_info(0, pSrcCfg->fmt, pSrcCfg->width, pSrcCfg->height,
    		pSrcCfg->lanes, pSrcCfg->dphy_freq);
    dw_mipi_csi_init(0);
    dw_mipi_csi_host_reset(0);
    dw_mipi_dv_init_seq(0);
#endif

    /* Configure FVF source as IPI2PIXEL */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG);
#ifdef DIRECT_CSI
    SETL_BIT(val, 0, LSb32LP_SENSE_LPS_CFG_IMAGE_SENSE_SCR, bLP_SENSE_LPS_CFG_IMAGE_SENSE_SCR);
#else
    SETL_BIT(val, 1, LSb32LP_SENSE_LPS_CFG_IMAGE_SENSE_SCR, bLP_SENSE_LPS_CFG_IMAGE_SENSE_SCR);
#endif
    SETL_BIT(val, 0, LSb32LP_SENSE_LPS_CFG_JPEG_MEM_PD, bLP_SENSE_LPS_CFG_JPEG_MEM_PD);
    SETL_BIT(val, 0, LSb32LP_SENSE_LPS_CFG_CSI_MEM_PD, bLP_SENSE_LPS_CFG_CSI_MEM_PD);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_CFG, val);

    /* LP Sense LPS_ERROR to AON Enable */
    /* Enable all lpsense errors */
    val = 0xFFFFF;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_LPS_ERROR_EN_CFG, val);

    /* Enable all lpsense interrupts */
    val = 0x1FFFFFF;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_LPS_INT_EN_CFG, val);

    /* Enable all FVF interrupts */
    val = 0x1FF;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE +  RA_LP_SENSE_FVF_INT_EN_CFG, val);

    /* Enable IPI to pixel path since lpsense src is csirx0 */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE +  RA_LP_SENSE_IPI2P_CFG);
#ifdef DIRECT_CSI
    SETL_BIT(val, 1, LSb32LP_SENSE_IPI2P_CFG_IPI2P_EN, bLP_SENSE_IPI2P_CFG_IPI2P_EN);
#else
    SETL_BIT(val, 0, LSb32LP_SENSE_IPI2P_CFG_IPI2P_EN, bLP_SENSE_IPI2P_CFG_IPI2P_EN);
#endif
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE +  RA_LP_SENSE_IPI2P_CFG, val);

    /* TODO Register interrupt handlers for frame processing done interrupt*/
    diag_GICSetInt(0, LPSENSE_frm_prcssing_done_IRQn, 1);
    diag_GICSetInt(0, LPSENSE_fmin1_frm_stored_IRQn, 1);


    /* Configure FVF */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0);
    SETL_BIT(val, 0, LSb32LP_SENSE_FVF_CFG0_FVF_ENABLE,  bLP_SENSE_FVF_CFG0_FVF_ENABLE);
    SETL_BIT(val, pSrcCfg->width, LSb32LP_SENSE_FVF_CFG0_FVF_FRAME_WIDTH, bLP_SENSE_FVF_CFG0_FVF_FRAME_WIDTH);
    SETL_BIT(val, pSrcCfg->height, LSb32LP_SENSE_FVF_CFG0_FVF_FRAME_HEIGHT, bLP_SENSE_FVF_CFG0_FVF_FRAME_HEIGHT);
    SETL_BIT(val, 1, LSb32LP_SENSE_FVF_CFG0_IGNORE_LINE_CTL, bLP_SENSE_FVF_CFG0_IGNORE_LINE_CTL);
    SETL_BIT(val, 1, LSb32LP_SENSE_FVF_CFG0_FRAME_COUNTERS_EN, bLP_SENSE_FVF_CFG0_FRAME_COUNTERS_EN);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE +  RA_LP_SENSE_FVF_CFG0, val);

    /* Configure FC block */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_GEN_CFG);
    SETL_BIT(val, 0, LSb32LP_SENSE_FC_GEN_CFG_FC_ENABLE, bLP_SENSE_FC_GEN_CFG_FC_ENABLE);
    SETL_BIT(val, pSrcCfg->single_shot_enable,  LSb32LP_SENSE_FC_GEN_CFG_SINGLE_SHOT_MODE_EN, bLP_SENSE_FC_GEN_CFG_SINGLE_SHOT_MODE_EN);
    SETL_BIT(val, pSrcCfg->frame_width, LSb32LP_SENSE_FC_GEN_CFG_FRAME_WIDTH, bLP_SENSE_FC_GEN_CFG_FRAME_WIDTH);
    SETL_BIT(val, pSrcCfg->frame_height, LSb32LP_SENSE_FC_GEN_CFG_FRAME_HEIGHT, bLP_SENSE_FC_GEN_CFG_FRAME_HEIGHT);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE +  RA_LP_SENSE_FC_GEN_CFG, val);

    /* Configure Preprocessing module */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_PRE_PROC_CFG);
    SETL_BIT(val, pSrcCfg->frame_drop_ratio, LSb32LP_SENSE_FC_PRE_PROC_CFG_FRAME_DROP_RATIO, bLP_SENSE_FC_PRE_PROC_CFG_FRAME_DROP_RATIO);
    SETL_BIT(val, pSrcCfg->window_en, LSb32LP_SENSE_FC_PRE_PROC_CFG_WINDOW_EN, bLP_SENSE_FC_PRE_PROC_CFG_WINDOW_EN);
    SETL_BIT(val, pSrcCfg->win_start_h, LSb32LP_SENSE_FC_PRE_PROC_CFG_WIN_START_H, bLP_SENSE_FC_PRE_PROC_CFG_WIN_START_H);
    SETL_BIT(val, pSrcCfg->win_start_v, LSb32LP_SENSE_FC_PRE_PROC_CFG_WIN_START_V, bLP_SENSE_FC_PRE_PROC_CFG_WIN_START_V);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_PRE_PROC_CFG, val);


    /* Disable 2x2 block */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_BLOCK_2X2_CFG);
    SETL_BIT(val, 0, LSb32LP_SENSE_FC_BLOCK_2X2_CFG_BLOCK_2X2_OUT0_MODE, bLP_SENSE_FC_BLOCK_2X2_CFG_BLOCK_2X2_OUT0_MODE);
    SETL_BIT(val, 0, LSb32LP_SENSE_FC_BLOCK_2X2_CFG_BLOCK_2X2_OUT1_MODE, bLP_SENSE_FC_BLOCK_2X2_CFG_BLOCK_2X2_OUT1_MODE);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_BLOCK_2X2_CFG, val);

    /* ConfigureFMIN 1  interface */
    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IS_CFG);
    SETL_BIT(val, 0, LSb32LP_SENSE_IS_CFG_FMIN1_MUX_SELECT, bLP_SENSE_IS_CFG_FMIN1_MUX_SELECT);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_IS_CFG, val);

    int fmin1_b0_sub_buff_size = (pSrcCfg->frame_width * pSrcCfg->frame_height) / 8;
    int fmin1_b1_b2_sub_buff_size = 0;
    int fmin1_b0_buff_block_len = (pSrcCfg->frame_width * pSrcCfg->frame_height) / 8;
    int fmin1_b1_b2_buff_block_len = 0;
    int fmin1_buff0_start = 0;
    LOG_INFO(LOG_MOD_CSI,"fmin1_b0_sub_buff_size:%x fmin1_b0_buff_block_len:%x w:%d h:%d \n", fmin1_b0_sub_buff_size, fmin1_b0_buff_block_len,pSrcCfg->frame_width,pSrcCfg->frame_height);

    val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG);
    SETL_BIT(val, 0, LSb32LP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN, bLP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN);
    SETL_BIT(val, 0, LSb32LP_SENSE_MIF_FMIN1_CFG_FPS1_B1_B2_EN, bLP_SENSE_MIF_FMIN1_CFG_FPS1_B1_B2_EN);
    SETL_BIT(val, 0, LSb32LP_SENSE_MIF_FMIN1_CFG_FMIN1_B0_LINE_PADDING, bLP_SENSE_MIF_FMIN1_CFG_FMIN1_B0_LINE_PADDING);
    SETL_BIT(val, 0, LSb32LP_SENSE_MIF_FMIN1_CFG_FMIN1_B1_B2_LINE_PADDING, bLP_SENSE_MIF_FMIN1_CFG_FMIN1_B1_B2_LINE_PADDING);
    SETL_BIT(val, 1, LSb32LP_SENSE_MIF_FMIN1_CFG_NUM_OF_FMIN_SUB_BUFF, bLP_SENSE_MIF_FMIN1_CFG_NUM_OF_FMIN_SUB_BUFF);
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG, val);

    val = fmin1_buff0_start;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_BUFF0_START, val);

    val = fmin1_b0_sub_buff_size;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_B0_SUB_BUFF_SIZE, val);

    val = fmin1_b1_b2_sub_buff_size;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_B1_B2_SUB_BUFF_SIZE, val);

    val = fmin1_b0_buff_block_len;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_B0_BUFF_BLOCK_LEN, val);

    val = fmin1_b1_b2_buff_block_len;
    IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_B1_B2_BUFF_BLOCK_LEN, val);

    LOG_INFO(LOG_MOD_CSI,"imgproc_lite_configure <<<\n");
    return 0;
}

uint32_t imgproc_lite_start()
{
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_start >>> \n");
	uint32_t val;

	/* Disable White balance module */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_WB_CFG);
	SETL_BIT(val, 0, LSb32LP_SENSE_FC_WB_CFG_WB_EN, bLP_SENSE_FC_WB_CFG_WB_EN);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_WB_CFG, val);

	/* Enable Fmin1 module */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG);
	SETL_BIT(val, 1, LSb32LP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN, bLP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG, val);

	/* Enable FC module */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_GEN_CFG);
	SETL_BIT(val, 1, LSb32LP_SENSE_FC_GEN_CFG_FC_ENABLE, bLP_SENSE_FC_GEN_CFG_FC_ENABLE);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_GEN_CFG, val);

	/* Enable FVF */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0);
	SETL_BIT(val, 1, LSb32LP_SENSE_FVF_CFG0_FVF_ENABLE,  bLP_SENSE_FVF_CFG0_FVF_ENABLE);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0, val);

	g_frameprocessing_done_intr_count = 0;
	g_fmin1_frame_stored_intr_count = 0;

	/* Start csi0 */
#ifdef DIRECT_CSI
	dw_mipi_csi_host_wakeup(0);
#endif
	g_frameprocessing_done_intr_count = 0;
	g_fmin1_frame_stored_intr_count = 0;

	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_start <<< \n");
	return 0;

}

uint32_t imgproc_lite_stop()
{
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_stop >>> ");
	uint32_t val;
	/* Stop CSI */
#ifdef DIRECT_CSI
	dw_mipi_csi_host_reset(0);
#endif

	/* Disable FVF */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0);
	SETL_BIT(val, 0, LSb32LP_SENSE_FVF_CFG0_FVF_ENABLE,  bLP_SENSE_FVF_CFG0_FVF_ENABLE);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FVF_CFG0, val);

	/* Disable FC module */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_GEN_CFG);
	SETL_BIT(val, 0, LSb32LP_SENSE_FC_GEN_CFG_FC_ENABLE, bLP_SENSE_FC_GEN_CFG_FC_ENABLE);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_FC_GEN_CFG, val);

	/* Disable Fmin1 module */
	val = IMGL_ReadReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG);
	SETL_BIT(val, 0, LSb32LP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN, bLP_SENSE_MIF_FMIN1_CFG_FPS1_B0_EN);
	IMGL_WriteReg(IMGL_LPS_LPSENSE_REG_BASE + RA_LP_SENSE_MIF_FMIN1_CFG, val);

	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_stop <<< ");
	return 0;

}


uint32_t imgproc_lite_status(void)
{
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_status >>> \n");
	dw_mipi_csi_status(0);
	LOG_INFO(LOG_MOD_CSI,"\n IMGP LITE STATUS \n");
	LOG_INFO(LOG_MOD_CSI,"FrameProcessing Done IntrCount:%d framestored intr count:%d \n",g_frameprocessing_done_intr_count, g_fmin1_frame_stored_intr_count);
	LOG_INFO(LOG_MOD_CSI,"imgproc_lite_status <<< \n");
}

#endif // RUN_UNITY_TEST
#endif // CONFIG_MODULE_LP_SENSE_ENABLED

