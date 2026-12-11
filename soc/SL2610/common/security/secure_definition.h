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

#ifndef _SECURE_DEFINITION_H_
#define _SECURE_DEFINITION_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief Initialize the Security Attribution Unit (SAU).
 *
 * This function enables the SAU and configures memory regions to define
 * secure, non-secure, or non-secure callable areas. It should be called
 * during system startup in the secure state before transitioning to
 * non-secure execution.
 *
 * The specific regions and attributes are defined inside this function
 * using calls to @ref sau_cfg().
 *
 * @note Must be executed from the secure state. Assumes SAU is implemented.
 */
void sau_init(void);


/**
 * @brief Configure an individual SAU region.
 *
 * This function selects and configures a specific SAU region with the given
 * base and limit addresses, and sets its secure attributes.
 *
 * @param[in]  region     SAU region number (typically 0–7, depending on hardware).
 * @param[in]  base_addr  Base address of the region (must be 32-byte aligned).
 * @param[in]  end_addr   End address of the region (must be 32-byte aligned).
 * @param[in]  enable     Set to 1 to enable the region, 0 to disable.
 * @param[in]  nsc        Set to 1 to mark region as Non-Secure Callable (NSC), 0 otherwise.
 *
 * @return  0 on success, -1 on invalid region number or input.
 *
 * @note Alignment requirements are imposed by the ARMv8-M architecture.
 */
int sau_cfg(int region, unsigned int base_addr, unsigned int end_addr, int enable, int nsc);


/**
 * @brief Configure all SAU regions and secure attributes.
 *
 * This function sets up the SAU (Security Attribution Unit) to define
 * memory regions as secure, non-secure, or non-secure callable.
 * It should be called during system initialization before enabling
 * the secure state or jumping to non-secure code.
 *
 * @note Must be called from secure state.
 */
void set_secure_attributes(void);

/**
 * @brief Setup SoC
 *
 * @details Configures memory mappings between MCU and SoC, releases ASOC
 *          resets, sets up peripheral access control, and configures ATB clock.
 *          Also establishes mappings for MCU ITCM, DTCM, XSPI, SDMA, and Timer0
 *          to corresponding SoC address ranges.
 *
 * @note This function is critical for proper interoperation between MCU and SoC
 *       components and should be called during early system initialization.
 */
void setup_soc(void);

/**
 * @brief Peripheral PPC interrupt handler.
 */
int PERIF_ppc_Hanler(void);

/**
 * @brief Initialize ASOC clocks
 *
 * @details Configures the ASOC clock settings required for proper operation.
 */
void asoc_init_clock(void);

/**
 * @brief    Set ACPU isolation and power control for low-power transitions.
 * @return    none
 */
void acpu_power_off(bool en);

/**
 * @brief Check if ACPU power state is okay for low-power entry.
 * @return true if ACPU is in a state that allows entering low-power mode, false otherwise.
 */
bool is_acpu_pwr_okay(void);

/**
 * @brief Send WFI (Wait-For-Interrupt) command to the secure processor via mailbox.
 *
 * This puts the secure processor into a low-power WFI state during suspend,
 * allowing the MCU to safely enter deep-sleep.
 *
 * @return 0 on success, negative error code on failure.
 */
int32_t seclib_enter_wfi_sm(void);

void sec_attibutes_set(void);
void sec_attibutes_clear(void);

/**
 * @brief Configure PPC security setting for a peripheral
 *
 * @param[in] peripheral_name  Name of the peripheral (e.g., "MCU_WD0")
 * @param[in] is_secure        true to set as secure, false to set as non-secure
 * @return 0 on success, -1 if peripheral not found
 */
int32_t ppc_set_peripheral_secure(const char *peripheral_name, bool is_secure);

#ifdef __cplusplus
}
#endif

#endif	// _SECURE_DEFINITION_H_


