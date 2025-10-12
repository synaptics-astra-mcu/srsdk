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
 * @file	ppc_cfg.c
 *
 * @brief	This file implements the peripheral configurations
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/

#include "platform_regs.h"
#include "syna_device.h"

#include "secure_device_definition.h"
#include "ppc_cfg.h"
#include "ppc_sse300_drv.h"
#include "Driver_SSE300_PPC.h"

//**************************** Macro definitions *******************************
#define PPC0    PPC_SSE300_PERIPH0_DEV_S
#define PPC1    PPC_SSE300_PERIPH1_DEV_S
#define PPCEXP0 PPC_SSE300_PERIPH_EXP0_DEV_S
#define PPCEXP1 PPC_SSE300_PERIPH_EXP1_DEV_S
#define PPCEXP2 PPC_SSE300_PERIPH_EXP2_DEV_S
#define PPCEXP3 PPC_SSE300_PERIPH_EXP3_DEV_S

/* Throw out bus error when an access causes security violation */
#define CMSDK_SECRESPCFG_BUS_ERR_MASK   (1UL << 0)

//***************************** Type definitions *******************************

/* Import PPC drivers */
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_MAIN0;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_MAIN_EXP0;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_MAIN_EXP1;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_MAIN_EXP2;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_MAIN_EXP3;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH0;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH1;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH_EXP0;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH_EXP1;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH_EXP2;
extern DRIVER_PPC_SSE300 Driver_PPC_SSE300_PERIPH_EXP3;

/*----------------------------------------------------------------------------
 Function Implementation
 *---------------------------------------------------------------------------*/

/**
 * @brief	    configure the PPC to secure and non secure regions
 * @return	    ARM driver return code
 */
int32_t crypto_ppc_init_cfg(void)
{
    struct sse300_sacfg_t *sacfg =
                                (struct sse300_sacfg_t*) MEMMAP_SACFG_BASE_ADDRESS;
    int32_t err = ARM_DRIVER_OK;

	/* Grant secure access to peripherals on PERIPH0 */
	/* Grant un-privileged access to peripherals on PERIPH0 in S domain */
	// PPC0
	err |= Driver_PPC_SSE300_PERIPH0.Initialize();
	err |= Driver_PPC_SSE300_PERIPH0.ConfigSecurity(
										SYSTEM_TIMER0_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigPrivilege(
										SYSTEM_TIMER0_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigSecurity(
										SYSTEM_TIMER1_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigPrivilege(
										SYSTEM_TIMER1_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigSecurity(
										SYSTEM_TIMER2_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigPrivilege(
										SYSTEM_TIMER2_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigSecurity(
										SYSTEM_TIMER3_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigPrivilege(
										SYSTEM_TIMER3_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigSecurity(
										WATCHDOG_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH0.ConfigPrivilege(
										WATCHDOG_PERIPH_PPC0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);

   /* Grant secure access to peripherals on PERIPH1 */
   /* Grant un-privileged access to peripherals on PERIPH1 in S domain */
   // PPC1
	err |= Driver_PPC_SSE300_PERIPH1.Initialize();
	err |= Driver_PPC_SSE300_PERIPH1.ConfigSecurity(
										SLOWCLK_TIMER_PERIPH_PPC1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH1.ConfigPrivilege(
										SLOWCLK_TIMER_PERIPH_PPC1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);

   /* Grant secure access to peripherals on PERIPH EXP0 */
   /* Grant un-privileged access to peripherals on PERIPH EXP0 in S domain */
   // PPCEXP0
	err |= Driver_PPC_SSE300_PERIPH_EXP0.Initialize();
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										USB2_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										USB2_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										BCM_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										BCM_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										XSPI_MPC_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										XSPI_MPC_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										NPU_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										NPU_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										DMA0_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										DMA0_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										DMA1_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										DMA1_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigSecurity(
										ROM_MPC_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP0.ConfigPrivilege(
										ROM_MPC_PERIPH_PPCEXP0_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);

   /* Grant secure access to peripherals on PERIPH EXP1 */
   /* Grant un-privileged access to peripherals on PERIPH EXP1 in S domain */
   // PPCEXP1
	err |= Driver_PPC_SSE300_PERIPH_EXP1.Initialize();
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigSecurity(
										IMG_CSI2_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigPrivilege(
										IMG_CSI2_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigSecurity(
										SDIO0_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigPrivilege(
										SDIO0_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigSecurity(
										SDIO1_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigPrivilege(
										SDIO1_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigSecurity(
										LP_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP1.ConfigPrivilege(
										LP_PERIPH_PPCEXP1_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);


   /* Grant secure access to peripherals on PERIPH EXP2 */
   /* Grant un-privileged access to peripherals on PERIPH EXP2 in S domain */
   // PPCEXP2
	err |= Driver_PPC_SSE300_PERIPH_EXP2.Initialize();

	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										AON_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										AON_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										SOC_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										SOC_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										GLOBAL_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										GLOBAL_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										PVT_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										PVT_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										GPIO0_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										GPIO0_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigSecurity(
										GPIO1_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP2.ConfigPrivilege(
										GPIO1_PERIPH_PPCEXP2_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);

   /* Grant secure access to peripherals on PERIPH EXP3 */
   /* Grant un-privileged access to peripherals on PERIPH EXP3 in S domain */
   // PPCEXP3
	err |= Driver_PPC_SSE300_PERIPH_EXP3.Initialize();

	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I2CM0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I2CM0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I2CM1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I2CM1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I2CS_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I2CS_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										SPIM_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										SPIM_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										SPIS_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										SPIS_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										UART0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										UART0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										UART1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										UART1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I3C0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I3C0_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I3C1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I3C1_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										XSPI_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										XSPI_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										I2S_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										I2S_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigSecurity(
										SWIRE_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG);
	err |= Driver_PPC_SSE300_PERIPH_EXP3.ConfigPrivilege(
										SWIRE_PERIPH_PPCEXP3_POS_MASK,
										PPC_SSE300_SECURE_CONFIG,
										PPC_SSE300_PRIV_AND_NONPRIV_CONFIG);


   /* Initialize not used PPC drivers */
	err |= Driver_PPC_SSE300_MAIN0.Initialize();
	err |= Driver_PPC_SSE300_MAIN_EXP0.Initialize();
	err |= Driver_PPC_SSE300_MAIN_EXP1.Initialize();
	err |= Driver_PPC_SSE300_MAIN_EXP2.Initialize();
	err |= Driver_PPC_SSE300_MAIN_EXP3.Initialize();

   /* initialize and config NPU */
//       err |= ethosu_dev_init(&ETHOS_S); // ethos init is at ethosu_driver.c

	/*
	* Configure the response to a security violation as a
	* bus error instead of RAZ/WI
	*/
	sacfg->secrespcfg |= CMSDK_SECRESPCFG_BUS_ERR_MASK;

	if (err != ARM_DRIVER_OK) {
		return ARM_DRIVER_ERROR;
	}
    return ARM_DRIVER_OK;
}
