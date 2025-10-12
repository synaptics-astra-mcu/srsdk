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
* @file  chip_clock.h
*
* @brief Include all the clocks in the chip
*
*/

#ifndef _CHIP_CLOCK_H_
#define _CHIP_CLOCK_H_

#ifdef __cplusplus
extern "C" {
#endif


typedef enum en_clk_ids_t 
{
	NULL_CLK,
	XTAL_PAD_CLK,
	SYSPLL0_CLKOUT,
	SYSPLL1_CLKOUT,
	// System Clocks
	SOC_REF_CLK,
	AHB_CLK,
	APB_CLK,
	// CPU Sub System Clocks
	CPU_CLK,
	NPU_CLK,
	AXI_CLK,
	CPU_CNT_CLK,
	DMA0_CLK,
	DMA1_CLK,
	// Perif Clock
	SPI_MSTR_CFG_CLK,
	SPI_MSTR_SSI_CLK,
	SPI_SLV_CFG_CLK,
	SPI_SLV_SSI_CLK,
	I3C0_CFG_CLK,
	I3C0_CORE_CLK,
	I3C1_CFG_CLK,
	I3C1_CORE_CLK,
	UART0_CFG_CLK,
	UART0_CORE_CLK,
	UART1_CFG_CLK,
	UART1_CORE_CLK,
	I2C_SLV_CFG_CLK,
	I2C_SLV_CORE_CLK,
	GPIO_CFG_CLK,
	GPIO_DB_CLK,
	// XSPI
	XSPI_CFG_CLK,
	XSPI_CORE_CLK,
	XSPI_AXI_CLK,
	MAX_CLOCKS_CLK,
} en_clk_ids;

static const char *clk_lookup_table[] = {
	"NULL_CLK",
	"XTAL_PAD_CLK",
	"SYSPLL0_CLKOUT",
	"SYSPLL1_CLKOUT",
	// System Clocks
	"SOC_REF_CLK",
	"AHB_CLK",
	"APB_CLK",
	// CPU Sub System Clocks
	"CPU_CLK",
	"NPU_CLK",
	"AXI_CLK",
	"CPU_CNT_CLK",
	"DMA0_CLK",
	"DMA1_CLK",
	// Perif Clock
	"SPI_MSTR_CFG_CLK",
	"SPI_MSTR_SSI_CLK",
	"SPI_SLV_CFG_CLK",
	"SPI_SLV_SSI_CLK",
	"I3C0_CFG_CLK",
	"I3C0_CORE_CLK",
	"I3C1_CFG_CLK",
	"I3C1_CORE_CLK",
	"UART0_CFG_CLK",
	"UART0_CORE_CLK",
	"UART1_CFG_CLK",
	"UART1_CORE_CLK",
	"I2C_SLV_CFG_CLK",
	"I2C_SLV_CORE_CLK",
	"GPIO_CFG_CLK",
	"GPIO_DB_CLK",
	// XSPI
	"XSPI_CFG_CLK",
	"XSPI_CORE_CLK",
	"XSPI_AXI_CLK",
};

#endif // _CHIP_CLOCK_H_
