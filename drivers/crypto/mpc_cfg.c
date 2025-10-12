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
 * @file	mpc_cfg.c
 *
 * @brief	This file implements the peripheral configurations
 *
 * @details
 */

//****************************** Include files *********************************

#ifdef CRYPTO_DEBUG
#include "utils.h"
#endif

#include "mpc_cfg.h"
#include "Driver_MPC_Sie.h"
#include "Driver_SSE300_PPC.h"
#include "cmsis_compiler.h"
#include "syna_device.h"

#include "device_definition.h"

//***************************** Type definitions *******************************
#if (defined (RTE_VM0_MPC) && (RTE_VM0_MPC == 1))
ARM_DRIVER_MPC(MPC_VM0_DEV, Driver_VM0_MPC);
#endif /* RTE_VM0_MPC */

#if (defined (RTE_VM1_MPC) && (RTE_VM1_MPC == 1))
ARM_DRIVER_MPC(MPC_VM1_DEV, Driver_VM1_MPC);
#endif /* RTE_VM1_MPC */

#if (defined (RTE_ROM_MPC) && (RTE_ROM_MPC == 1))
ARM_DRIVER_MPC(MPC_ROM_DEV, Driver_ROM_MPC);
#endif /* RTE_ROM_MPC */

#if (defined (RTE_XSPI_MPC) && (RTE_XSPI_MPC == 1))
ARM_DRIVER_MPC(MPC_XSPI_DEV, Driver_XSPI_MPC);
#endif /* RTE_XSPI_MPC */

//**************************** Function implementation ****************************



/**
 * @brief	    configure the MPC to secure and non secure regions
 * @return	    ARM driver return code
 */
int32_t crypto_mpc_init_cfg(void)
{
    int32_t ret = ARM_DRIVER_OK;

    /* All memory not used by TF-M should be set to Non-Secure. */


    ret = Driver_VM0_MPC.Initialize();
    if (ret != ARM_DRIVER_OK)
    {
#ifdef CRYPTO_DEBUG
    	p_utils_dbg_msg("Failed to Initialize MPC for VM0!");
#endif
        return ret;
    }

    ret = Driver_VM1_MPC.Initialize();
    if (ret != ARM_DRIVER_OK)
    {
#ifdef CRYPTO_DEBUG
    	p_utils_dbg_msg("Failed to Initialize MPC for VM1!");
#endif
        return ret;
    }

    ret = Driver_ROM_MPC.Initialize();
    if (ret != ARM_DRIVER_OK)
    {
#ifdef CRYPTO_DEBUG
    	p_utils_dbg_msg("Failed to Initialize MPC for ROM!");
#endif
        return ret;
    }

    ret = Driver_XSPI_MPC.Initialize();
    if (ret != ARM_DRIVER_OK)
    {
#ifdef CRYPTO_DEBUG
    	p_utils_dbg_msg("Failed to Initialize MPC for XSPI!");
#endif
        return ret;
    }


    /* Lock down the MPCs */
    Driver_VM0_MPC.LockDown();
    Driver_VM1_MPC.LockDown();
    Driver_ROM_MPC.LockDown();
    Driver_XSPI_MPC.LockDown();


    /* Add barriers to assure the MPC configuration is done before continue
     * the execution.
     */
    __DSB();
    __ISB();

    return ret;
}
