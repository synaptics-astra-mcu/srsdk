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
* @file  clk_ids_b0.h
*
* @brief Include all the clocks in the chip
*
*/

#ifndef _CLK_IDS_B0_H_
#define _CLK_IDS_B0_H_

#ifdef __cplusplus
extern "C" {
#endif


typedef enum hal_clk_ids
{
	NULL_CLK, // 0
	XTAL_PAD_CLK, // 1
	SYSPLL0_CLKOUT, // 2
	SYSPLL1_CLKOUT, // 3
	// System Clocks
	SOC_REF_CLK, // 4
	BCM_CLK, // 5
	AHB_CLK, // 6
	APB_CLK, // 7
	// CPU Sub System Clocks
	CPU_CLK, // 8
	NPU_CLK, // 9
	AXI_CLK, // 10
	CPU_CNT_CLK, // 11
	DMA0_CLK,
	DMA1_CLK,
	// Calib
	CALIB_CLK, // 14
	// PVT
	PVT_HS_CLK, // 15
	PVT_APB_CLK, // 16
	// image_proc Clocks
	// Perif Clock

	SPI_SLV_CFG_CLK, // 33
	SPI_SLV_SSI_CLK, // 34
	I3C0_CFG_CLK, // 35
	I3C0_CORE_CLK, // 36
	I3C1_CFG_CLK, // 37
	I3C1_CORE_CLK, // 38
	//UART0_CFG_CLK, // 39
	//UART0_CORE_CLK, // 40
	//UART1_CFG_CLK, // 41
	//UART1_CORE_CLK, // 42

	I2C_SLV_CFG_CLK, // 47
	I2C_SLV_CORE_CLK, // 48
	GPIO_CFG_CLK, // 49
	GPIO_DB_CLK, // 50

	// XSPI
	XSPI_CFG_CLK, // 61
	XSPI_CORE_CLK, // 62
	XSPI_AXI_CLK, // 63

// #endif // SR100_CORE_CM55

	// LP Sense Clocks
	LP_BASE_CLK, // 108
	GEAR2_BASE_CLK, // 109
	GEAR3_BASE_CLK, // 130
	CFG_CLK, // 133
	AON_BASE_CLK, // 134
	AON_SLEEP_CLK, // 135
	MAX_CLOCKS_CLK
} en_hal_clk_ids;

#ifdef __cplusplus
}
#endif

#endif // _CLK_IDS_B0_H_
