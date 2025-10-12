/*
 * Copyright (c) 2019-2023 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing software
 * distributed under the License is distributed on an "AS IS" BASIS
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file device_definition.c
 * @brief This file defines exports the structures based on the peripheral
 * definitions from device_cfg.h.
 * This file is meant to be used as a helper for baremetal
 * applications and/or as an example of how to configure the generic
 * driver structures.
 */

//****************************** Include files *********************************
#include "secure_device_definition.h"
#include "sacfg_registers.h"
#include "syna_device.h"
#include "hardware_reg.h"


//**************************** Macro definitions *******************************
#define MPC_VM0_RANGE_LIST_LEN  	2u
#define MPC_VM1_RANGE_LIST_LEN  	2u
#define MPC_ROM_RANGE_LIST_LEN   	2u
#define MPC_XSPI_RANGE_LIST_LEN  	2u


/**
 * SSE-300 PPC driver structures
 */

static struct ppc_sse300_dev_cfg_t PPC_SSE300_MAIN0_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_MAIN0
};
static struct ppc_sse300_dev_data_t PPC_SSE300_MAIN0_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_MAIN0_DEV_S =
{
    &PPC_SSE300_MAIN0_CFG_S,
    &PPC_SSE300_MAIN0_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_MAIN_EXP0_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_MAIN_EXP0
};
static struct ppc_sse300_dev_data_t PPC_SSE300_MAIN_EXP0_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP0_DEV_S =
{
    &PPC_SSE300_MAIN_EXP0_CFG_S,
    &PPC_SSE300_MAIN_EXP0_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_MAIN_EXP1_CFG_S =
{
	.sacfg_base  = SACFG_BASE_ADDRESS,
	.nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_MAIN_EXP1
};
static struct ppc_sse300_dev_data_t PPC_SSE300_MAIN_EXP1_DATA_S =
{
	.sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP1_DEV_S =
{
    &PPC_SSE300_MAIN_EXP1_CFG_S,
    &PPC_SSE300_MAIN_EXP1_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_MAIN_EXP2_CFG_S =
{
	.sacfg_base  = SACFG_BASE_ADDRESS,
	.nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_MAIN_EXP2
};
static struct ppc_sse300_dev_data_t PPC_SSE300_MAIN_EXP2_DATA_S =
{
	.sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP2_DEV_S =
{
    &PPC_SSE300_MAIN_EXP2_CFG_S,
    &PPC_SSE300_MAIN_EXP2_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_MAIN_EXP3_CFG_S =
{
	.sacfg_base  = SACFG_BASE_ADDRESS,
	.nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_MAIN_EXP3
};
static struct ppc_sse300_dev_data_t PPC_SSE300_MAIN_EXP3_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP3_DEV_S =
{
    &PPC_SSE300_MAIN_EXP3_CFG_S,
    &PPC_SSE300_MAIN_EXP3_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH0_CFG_S =
{
	.sacfg_base  = SACFG_BASE_ADDRESS,
	.nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH0
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH0_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH0_DEV_S =
{
    &PPC_SSE300_PERIPH0_CFG_S,
    &PPC_SSE300_PERIPH0_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH1_CFG_S =
{
	.sacfg_base  = SACFG_BASE_ADDRESS,
	.nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH1
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH1_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH1_DEV_S =
{
    &PPC_SSE300_PERIPH1_CFG_S,
    &PPC_SSE300_PERIPH1_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH_EXP0_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH_EXP0
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH_EXP0_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP0_DEV_S =
{
    &PPC_SSE300_PERIPH_EXP0_CFG_S,
    &PPC_SSE300_PERIPH_EXP0_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH_EXP1_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH_EXP1
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH_EXP1_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP1_DEV_S =
{
    &PPC_SSE300_PERIPH_EXP1_CFG_S,
    &PPC_SSE300_PERIPH_EXP1_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH_EXP2_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH_EXP2
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH_EXP2_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP2_DEV_S =
{
    &PPC_SSE300_PERIPH_EXP2_CFG_S,
    &PPC_SSE300_PERIPH_EXP2_DATA_S
};

static struct ppc_sse300_dev_cfg_t PPC_SSE300_PERIPH_EXP3_CFG_S =
{
    .sacfg_base  = SACFG_BASE_ADDRESS,
    .nsacfg_base = NSACFG_BASE_ADDRESS,
    .ppc_name = PPC_SSE300_PERIPH_EXP3
};
static struct ppc_sse300_dev_data_t PPC_SSE300_PERIPH_EXP3_DATA_S =
{
    .sacfg_ns_ppc  = 0,
    .sacfg_sp_ppc  = 0,
    .nsacfg_nsp_ppc = 0,
    .int_bit_mask = 0,
    .is_initialized = false
};
struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP3_DEV_S =
{
    &PPC_SSE300_PERIPH_EXP3_CFG_S,
    &PPC_SSE300_PERIPH_EXP3_DATA_S
};


/****************** ARM MPC SSE 300 driver structures ******************/

/**
 *  Ranges controlled by this VM0_MPC
 */
static const struct mpc_sie_memory_range_t MPC_VM0_RANGE_S =
{
    .base         = VM0_BASE_ADDRESS,
    .limit        = VM0_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_SECURE,
};

static const struct mpc_sie_memory_range_t MPC_VM0_RANGE_NS =
{
    .base         = VM0_NS_BASE_ADDRESS,
    .limit        = VM0_NS_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_NONSECURE,
};

static const struct mpc_sie_memory_range_t* MPC_VM0_RANGE_LIST[MPC_VM0_RANGE_LIST_LEN] =
{
	&MPC_VM0_RANGE_S,
	&MPC_VM0_RANGE_NS
};

static const struct mpc_sie_dev_cfg_t MPC_VM0_DEV_CFG_S =
{
    .base = VM0_MPC_BASE_ADDRESS
};

static struct mpc_sie_dev_data_t MPC_VM0_DEV_DATA_S =
{
    .range_list = MPC_VM0_RANGE_LIST,
    .nbr_of_ranges = MPC_VM0_RANGE_LIST_LEN,
    .is_initialized = false
};

struct mpc_sie_dev_t MPC_VM0_DEV_S =
{
    &(MPC_VM0_DEV_CFG_S),
    &(MPC_VM0_DEV_DATA_S)
};

/**
 *  Ranges controlled by this VM1_MPC
 */
static const struct mpc_sie_memory_range_t MPC_VM1_RANGE_S =
{
    .base         = VM1_BASE_ADDRESS,
    .limit        = VM1_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_SECURE,
};

static const struct mpc_sie_memory_range_t MPC_VM1_RANGE_NS =
{
	.base         = VM1_NS_BASE_ADDRESS,
	.limit        = VM1_NS_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_NONSECURE,
};


static const struct mpc_sie_memory_range_t* MPC_VM1_RANGE_LIST[MPC_VM1_RANGE_LIST_LEN] =
{
	&MPC_VM1_RANGE_S,
	&MPC_VM1_RANGE_NS
};

static const struct mpc_sie_dev_cfg_t MPC_VM1_DEV_CFG_S =
{
    .base = VM1_MPC_BASE_ADDRESS
};
static struct mpc_sie_dev_data_t MPC_VM1_DEV_DATA_S =
{
    .range_list = MPC_VM1_RANGE_LIST,
    .nbr_of_ranges = MPC_VM1_RANGE_LIST_LEN,
    .is_initialized = false
};

struct mpc_sie_dev_t MPC_VM1_DEV_S =
{
    &(MPC_VM1_DEV_CFG_S),
    &(MPC_VM1_DEV_DATA_S)
};

/**
 *  Ranges controlled by this ROM_MPC
 */
static const struct mpc_sie_memory_range_t MPC_ROM_RANGE_S =
{
    .base         = ROM_BASE_ADDRESS,
    .limit        = ROM_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_SECURE,
};

static const struct mpc_sie_memory_range_t MPC_ROM_RANGE_NS =
{
    .base         = ROM_NS_BASE_ADDRESS,
    .limit        = ROM_NS_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_NONSECURE,
};


static const struct mpc_sie_memory_range_t* MPC_ROM_RANGE_LIST[MPC_ROM_RANGE_LIST_LEN] =
{
	&MPC_ROM_RANGE_S,
	&MPC_ROM_RANGE_NS
};


static const struct mpc_sie_dev_cfg_t MPC_ROM_DEV_CFG_S =
{
    .base = ROM_MPC_BASE_ADDRESS
};
static struct mpc_sie_dev_data_t MPC_ROM_DEV_DATA_S =
{
    .range_list = MPC_ROM_RANGE_LIST,
    .nbr_of_ranges = MPC_ROM_RANGE_LIST_LEN,
    .is_initialized = false
};

struct mpc_sie_dev_t MPC_ROM_DEV_S =
{
    &(MPC_ROM_DEV_CFG_S),
    &(MPC_ROM_DEV_DATA_S)
};

/**
 *  Ranges controlled by this XSPI_MPC
 */
static const struct mpc_sie_memory_range_t MPC_XSPI_RANGE_S =
{
    .base         = XSPI_XIP_BASE_ADDRESS,
    .limit        = XSPI_XIP_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_SECURE,
};

static const struct mpc_sie_memory_range_t MPC_XSPI_RANGE_NS =
{
    .base         = XSPI_XIP_NS_BASE_ADDRESS,
    .limit        = XSPI_XIP_NS_END_ADDRESS,
    .range_offset = 0,
    .attr         = MPC_SIE_SEC_ATTR_NONSECURE,
};


static const struct mpc_sie_memory_range_t* MPC_XSPI_RANGE_LIST[MPC_XSPI_RANGE_LIST_LEN] =
{
	&MPC_XSPI_RANGE_S,
	&MPC_XSPI_RANGE_NS
};


static const struct mpc_sie_dev_cfg_t MPC_XSPI_DEV_CFG_S =
{
    .base = XSPI_MPC_BASE_ADDRESS
};
static struct mpc_sie_dev_data_t MPC_XSPI_DEV_DATA_S =
{
    .range_list = MPC_XSPI_RANGE_LIST,
    .nbr_of_ranges = MPC_XSPI_RANGE_LIST_LEN,
    .is_initialized = false
};

struct mpc_sie_dev_t MPC_XSPI_DEV_S =
{
    &(MPC_XSPI_DEV_CFG_S),
    &(MPC_XSPI_DEV_DATA_S)
};
