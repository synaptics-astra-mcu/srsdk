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
 * \file    emmc.h
 * \brief   eMMC High-Level Driver interface
 * \details Exported enumerations, data structures, and function declarations
 *          for the instance-aware eMMC driver (HLD). This header mirrors the
 *          style and documentation structure used by gpio.h.
 */

#ifndef EMMC_H
#define EMMC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"

/*******************************************************************************
* \defgroup group_emmc_driver eMMC Driver
* \addtogroup group_emmc_driver
* \{
* Instance-aware High-Level Driver (HLD) for embedded MultiMediaCard (eMMC).
*
* The driver exposes APIs to initialize a controller instance, read/write data,
* switch partitions and speed modes, control the bus clock, and query device
* properties. The interface is organized similarly to the GPIO driver header
* with clear groups for enums, types, and functions.
*
********************************************************************************
* \section group_emmc_configuration Configuration Considerations
********************************************************************************
* Typical usage:
* - Call ::emmc_init to initialize a controller instance.
* - Optionally enable interrupts via ::emmc_intr_enable.
* - Use ::emmc_read_bytes / ::emmc_write_bytes for data transfers (512-byte aligned).
* - Use ::emmc_switch_part to change the active access partition.
* - Query capacity via ::emmc_get_capacity_bytes and manage erase via ::emmc_erase_bytes.
* - Use ::emmc_set_mode to switch legacy/HS/HS200/HS400 modes, and
*   ::emmc_set_clock to control the output clock.
*
********************************************************************************
* \defgroup group_emmc_enums Enumerated Types
* \defgroup group_emmc_type_definitions Data Structures
* \defgroup group_emmc_functions Functions
* \{
* \defgroup group_emmc_general_functions General
* \defgroup group_emmc_data_functions Data Path
* \}
*/

/*******************************************************************************
*                                Enumerated Types
*******************************************************************************/
/** \addtogroup group_emmc_enums
 *  \{
 *  \brief Enumerations for eMMC Driver
 */

/** \brief General status / return codes for the eMMC driver. */
typedef enum
{
    EMMC_OK                     = 0,  /**< Operation succeeded */
    EMMC_ERROR                  = 1,  /**< Unspecified error */
    EMMC_ERROR_TIMEOUT          = 2,  /**< Timeout occurred */
    EMMC_ERROR_UNSUPPORTED      = 3,  /**< Operation not supported */
    EMMC_ERROR_PARAMETER        = 4,  /**< Parameter error */
    EMMC_ERROR_ALIGN            = 5,  /**< Address/size alignment error */
    EMMC_ERROR_INVALID_INSTANCE = 6,  /**< invalid instance */
} emmc_status_en;

/** \brief eMMC hardware partition values (EXT_CSD PARTITION_ACCESS). */
typedef enum {
    EMMC_HWPART_DEFAULT = 0,  /**< User area */
    EMMC_HWPART_BOOT1   = 1,  /**< Boot partition 1 */
    EMMC_HWPART_BOOT2   = 2,  /**< Boot partition 2 */
    EMMC_HWPART_RPMB    = 3,  /**< RPMB */
    EMMC_HWPART_GP1     = 4,  /**< General Purpose partition 1 */
    EMMC_HWPART_GP2     = 5,  /**< General Purpose partition 2 */
    EMMC_HWPART_GP3     = 6,  /**< General Purpose partition 3 */
    EMMC_HWPART_GP4     = 7,  /**< General Purpose partition 4 */
    EMMC_HWPART_COUNT   = 8,  /**< Number of hardware partitions */
} emmc_hwpart_en;

/** \brief Human-readable names for eMMC hardware partition IDs 0..7. */
extern const char * const emmc_hwpart_names[];

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/
/** \addtogroup group_emmc_general_functions
 *  \{
 *  \brief General Functions for eMMC Driver
 */

/*******************************************************************************
* Function Name: emmc_init
****************************************************************************//**
*
* Initialize an eMMC controller instance.
*
* \param id
* The eMMC instance ID to initialize.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_init(emmc_instance_en id);

/*******************************************************************************
* Function Name: emmc_intr_enable
****************************************************************************//**
*
* Enable or disable NVIC interrupt for an eMMC instance.
*
* \param id
* The eMMC instance ID for interrupt control.
*
* \param enable
* Interrupt enable control flag.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_intr_enable(emmc_instance_en id, int enable);

/*******************************************************************************
* Function Name: emmc_switch_part
****************************************************************************//**
*
* Switch active eMMC partition for an instance.
*
* \param id
* The eMMC instance ID for partition switching.
*
* \param partition_number
* The target partition number to switch to.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_switch_part(emmc_instance_en id, uint32_t partition_number);

/*******************************************************************************
* Function Name: emmc_switch_bootpart
****************************************************************************//**
* Switch active eMMC boot partition for an instance.
*
* \param id
* The eMMC instance ID for partition switching.
*
* \param partition_number
* The target boot partition number to switch to (0-2).
*
* \param ack
* Acknowledgment control for boot partition switching (0 or 1).
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_switch_bootpart(emmc_instance_en id, uint32_t partition_number, uint32_t ack);

/*******************************************************************************
* Function Name: emmc_set_mode
****************************************************************************//**
*
* Switch eMMC operating mode for enhanced performance.
*
* \param id
* The eMMC instance ID for mode switching.
*
* \param mode
* The target eMMC operating mode.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_set_mode(emmc_instance_en id, uint8_t mode);

/*******************************************************************************
* Function Name: emmc_set_clock
****************************************************************************//**
*
* Control eMMC bus clock output and frequency.
*
* \param id
* The eMMC instance ID for clock control.
*
* \param enable
* Clock output enable control.
*
* \param rate
* Clock divider or selector value for frequency control.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_set_clock(emmc_instance_en id, unsigned int enable, unsigned int rate);

/*******************************************************************************
* Function Name: emmc_get_capacity_bytes
****************************************************************************//**
*
* Get total eMMC capacity in bytes from EXT_CSD register.
*
* \param id
* The eMMC instance ID for capacity query.
*
* \return uint64_t
* Total eMMC capacity in bytes if successful, 0 if failed.
*
*******************************************************************************/
uint64_t emmc_get_capacity_bytes(emmc_instance_en id);

/*******************************************************************************
* Function Name: emmc_get_vendor_phase
****************************************************************************//**
*
* Get vendor-derived default DLL phase for the eMMC card.
*
* \param id
* The eMMC instance ID for phase query.
*
* \return unsigned int
* DLL phase value if successful, 0 if failed.
*
*******************************************************************************/
unsigned int emmc_get_vendor_phase(emmc_instance_en id);
/** \} group_emmc_general_functions */

/** \addtogroup group_emmc_data_functions
 *  \{
 *  \brief Data Path APIs for eMMC Driver
 */

/***************************************************************************//**
* Read bytes from eMMC with block alignment.
*
* \param id
* The eMMC instance ID for the read operation.
*
* \param start
* The byte address to start reading from.
*
* \param size
* The number of bytes to read from the eMMC device.
*
* \param buf
* Pointer to the destination buffer for read data.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_read_bytes(emmc_instance_en id,
                               uint64_t start,
                               uint32_t size,
                               uint8_t *buf);

/***************************************************************************//**
* Switch partition and read data from the eMMC device.
*
* \param id
* The eMMC instance ID for the operation.
*
* \param partition_number
* The target partition number to switch to and read from.
*
* \param start
* Start address/offset within the selected partition in bytes.
*
* \param size
* The number of bytes to read from the partition.
*
* \param buf
* Pointer to the destination buffer for read data.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_switch_part_read_bytes(emmc_instance_en id, uint32_t partition_number,
                            uint64_t start, uint32_t size, uint8_t *buf);

/***************************************************************************//**
* Write bytes to eMMC with block alignment.
*
* \param id
* The eMMC instance ID for the write operation.
*
* \param start
* The byte address to start writing to.
*
* \param size
* The number of bytes to write to the eMMC device.
*
* \param buf
* Pointer to the source buffer containing data to write.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_write_bytes(emmc_instance_en id,
                                uint64_t start,
                                uint32_t size,
                                const uint8_t *buf);

/***************************************************************************//**
* Switch partition and write data to the eMMC device.
*
* \param id
* The eMMC instance ID for the operation.
*
* \param partition_number
* The target partition number to switch to and write to.
*
* \param start
* Start address/offset within the selected partition in bytes.
*
* \param size
* The number of bytes to write to the partition.
*
* \param buf
* Pointer to the source buffer containing data to write.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_switch_part_write_bytes(emmc_instance_en id, uint32_t partition_number,
                            uint64_t start, uint32_t size, uint8_t *buf);


/***************************************************************************//**
* Erase a specified byte range on the eMMC device.
*
* \param id
* The eMMC instance ID for the erase operation.
*
* \param start
* The starting byte address for the erase operation.
*
* \param size
* The number of bytes to erase from the start address.
*
* \return emmc_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
emmc_status_en emmc_erase_bytes(emmc_instance_en id, uint64_t start, uint64_t size);

/** \} group_emmc_data_functions */

/*******************************************************************************
*                         Interrupt Service Routines (ISRs)
*******************************************************************************/
/***************************************************************************//**
* Top-level interrupt service routine trampoline.
*
* \param id
* The eMMC instance ID for interrupt handling.
*
* \return void
*
*******************************************************************************/
void emmc_handle_isr(emmc_instance_en id);

/** \} group_emmc_driver */

#ifdef __cplusplus
}
#endif

#endif /* EMMC_H */