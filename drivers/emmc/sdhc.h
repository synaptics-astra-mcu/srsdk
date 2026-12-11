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

#ifndef __SDIO_CONTROLLER_H
#define __SDIO_CONTROLLER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sdmmc.h"
#include "emmchc.h"

#define NO_OF_SDIO_CARDS 2

#define PHY_COMMDL_CNFG_REG_OFFSET 0x031C
#define PHY_SMPLDL_CNFG_REG_OFFSET 0x0320
#define PHY_AT_CTRL_R_REG_OFFSET 0x540

/* Function Prototypes */
void sdhc_high_speed_select(p_mm4_sdmmc_context_t pContext, uint_t hs_mode);
void sdhc_bus_width_select(p_mm4_sdmmc_context_t pContext, uint_t sd_4bit);
void sdhc_dma_select(p_mm4_sdmmc_context_t pContext, uint_t select);
void sd_host_v_4_enable(p_mm4_sdmmc_context_t pContext, unsigned int enable);
uint_t sdhc_switch_internal_bus_clock(p_mm4_sdmmc_context_t pContext,
                                      int enable,
                                      uint_t rate);
uint_t sdhc_enable_internal_bus_clock(p_mm4_sdmmc_context_t pContext,
                                      int enable);
uint_t sdhc_clock_pll_enable(p_mm4_sdmmc_context_t pContext, int enable);
void sdhc_switch_bus_clock(p_mm4_sdmmc_context_t pContext, int enable);
uint_t sdhc_set_bus_rate(p_mm4_sdmmc_context_t pContext, uint_t rate);
uint_t sdhc_get_bus_rate(p_mm4_sdmmc_context_t pContext);

void sdhc_enable_disable_int_sources(p_mm4_sdmmc_context_t pContext,
                                     unsigned char Desire,
                                     uint32_t sdma_intr_enable,
                                     uint32_t platform_type);
void sdhc_set_data_timeout(p_mm4_sdmmc_context_t pContext,
                           unsigned int CounterValue);
void sdhc_data_swreset(p_mm4_sdmmc_context_t pContext);
void sdhc_full_swreset(p_mm4_sdmmc_context_t pContext);
void sdhc_cmdswreset(p_mm4_sdmmc_context_t pContext);
void sdhc_stop_at_block_gap(p_mm4_sdmmc_context_t pContext);

void sdhc_send_command(p_sdmmc_properties_t pSDMMCP, p_cmd_descriptor pCMD);

/* extern UINT_T SDHC_SetControllerVoltage (P_MM4_SDMMC_CONTEXT_T pContext); */
uint_t sdhc_get_dat_level(p_mm4_sdmmc_context_t pContext);
void sdhc_switch_1_p_8_signal(p_mm4_sdmmc_context_t pContext, int enable);
uint_t sdhc_get_1_p_8_signal(p_mm4_sdmmc_context_t pContext);
void sdhc_cd_int_enable(p_mm4_sdmmc_context_t pContext, uint8_t Desire);
void sdhc_enable_cmd_interrupt(p_mm4_sdmmc_context_t pContext,
                               unsigned int enable);
void sdhc_enable_xfr_interrupt(p_mm4_sdmmc_context_t pContext,
                               unsigned int enable);
void sdhc_enable_interrupt(p_mm4_sdmmc_context_t pContext,
                           int loc,
                           unsigned int enable);
void delay_loops(unsigned int n);
void sdhc_bus_power_control(p_mm4_sdmmc_context_t pContext,
                            unsigned int enable);

#ifdef __cplusplus
}
#endif

#endif
