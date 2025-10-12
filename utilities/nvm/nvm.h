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
* @file nvm.h
* @brief implementation of NVM data driver to provide access to flash NVM area (read/write)
* @details	TBD.
*/

#ifndef _NVM_H
#define _NVM_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

//**************************** Macro definitions *******************************
#define FW_NVM_SECTOR_SIZE_IN_BYTES		(0x1000) 										// Flash sector size in Bytes
#define FW_NVM_DATA_A 					(0x4A000) 										// NVM data A offset on flash
#define FW_NVM_DATA_B 					(FW_NVM_DATA_A +FW_NVM_SECTOR_SIZE_IN_BYTES) 	// NVM data B offset on flash
#define FW_NVM_DATA_C 					(FW_NVM_DATA_B + FW_NVM_SECTOR_SIZE_IN_BYTES) 	// NVM data B offset on flash
#define FW_NVM_MAGIC_NUM 				(0x46574E56) 									// ASCII of "NVFW"
#define FW_NVM_UPDATE_MAX_COMPONENTS 	(5) 											// Maximum FW Update Components (APP, SDK, APBL, SPK, MODEL)
#define FW_NVM_UPDATE_MAX_SLOTS 		(2) 											// Maximum FW Update Slots (A/B or Primary/Secondary) per component


//***************************** Type definitions *******************************
/**
 * @enum nvm_rc
 * @brief
 * Possible NVM return codes
 */
typedef enum nvm_rc
{
	NVM_RC_OK = 0,			// 0x00 - Success
	NVM_RC_RD_FLASH_ERR, 	// 0x01 -
	NVM_RC_MAGIC_NUM_ERR, 	// 0x02 -
	NVM_RC_CRC_ERR, 		// 0x03 -
	NVM_RC_NVM_A_ERR, 		// 0x04 -
	NVM_RC_NVM_A_B_ERR, 	// 0x05 -
	NVM_MARK_SEC_RW_ERR,	// 0x06 -
	NVM_SE_ERR,				// 0x07 -
	NVM_PP_ERR				// 0x08 -
} en_nvm_rc;

/**
 * @struct image_offset
 * @brief
 * Flash offsets for SDK, App and Model
 */
typedef struct image_offset
{
	uint32_t SDK_image_A_offset; 	// 
	uint32_t SDK_image_B_offset; 	// 
	uint32_t App_Image_A_offset; 	// 
	uint32_t App_image_B_offset; 	// 
	uint32_t Model_A_offset; 		// 
	uint32_t Model_B_offset; 		// 
	uint32_t reserved_1; 			//
	uint32_t reserved_2; 			//
} st_nvm_image_offset;

/**
 * @struct section_control_block
 * @brief
 * Define a structure representing a section control block
 */
typedef struct section_control_block
{
    uint32_t control;            // Control flags
    uint32_t key;                // Key for this section
    uint32_t start_offset;       // Start offset of the section
    uint32_t end_offset;         // End offset of the section
    uint32_t crypto_offset;      // Offset for cryptographic data
} st_nvm_section_control_block;

/**
 * @struct security
 * @brief
 * Define the main structure holding all the sections
 */
typedef struct security
{
    uint32_t num_of_defined_sections; 		// Number of sections defined
    st_nvm_section_control_block section_1; // Details for section 1
    st_nvm_section_control_block section_2; // Details for section 2
    st_nvm_section_control_block section_3; // Details for section 3
    st_nvm_section_control_block section_4; // Details for section 4
    st_nvm_section_control_block section_5; // Details for section 5
    st_nvm_section_control_block section_6; // Details for section 6
    st_nvm_section_control_block section_7; // Details for section 7
    st_nvm_section_control_block section_8; // Details for section 8
} st_nvm_security;

/**
 * @struct image_slot
 * @brief
 * image slot structure (A/B)
 */
typedef struct image_slot
{
	uint32_t slot_address; 			// slot address
	uint32_t image_is_bootable; 	// image is bootable?
	uint32_t image_is_functional; 	// image is functional?
} st_nvm_image_slot;

/**
 * @struct fw_update_component
 * @brief
 * component update structure info
 */
typedef struct fw_update_component
{
	uint32_t 		state; 								// component update state
	uint32_t 		failure_cause; 						// component failure cause
	uint32_t 		max_size; 							// component max size on flash
	uint32_t 		num_slots;							// number of slots
	uint32_t 		primary_slot;						// primary slot id
	uint32_t        secondary_slot;						// secondary slot id
	st_nvm_image_slot 	slots[FW_NVM_UPDATE_MAX_SLOTS]; // array of slots
} st_nvm_fw_update_component;

/**
 * @struct fw_update_global
 * @brief
 * global update structure for the device for one update
 */
typedef struct fw_update_global
{
	uint32_t 				state; 											// global update state
	uint32_t 				reset_cause;									// global reset cause
	uint32_t 				failure_cause; 									// global failure cause
	uint32_t 				num_components; 								// number of components
	st_nvm_fw_update_component 	components[FW_NVM_UPDATE_MAX_COMPONENTS]; 	// array of components
} st_nvm_fw_update_global;

/**
 * @struct tracking
 * @brief
 * tracking cases like watchdog reset, reset cause etc.
 */
typedef struct tracking
{
	uint32_t wd_reset; 				// Lower 16 bits  to track M55 WD reset and upper 16 bits for M4 WD reset
	uint32_t oom_reset; 			// Lower 16 bits  to track M55 OOM reset and upper 16 bits for M4 OOM reset
	uint32_t fault_reset; 			// Lower 16 bits  to track M55 Fault reset and upper 16 bits for M4 Fault reset
	uint32_t os_panic; 				// Lower 16 bits  to track M55 Os panic  reset and upper 16 bits for M4 Os panic reset
	uint32_t program_reset; 		// Lower 16 bits  to track M55 program assert  reset and upper 16 bits for M4  program assert reset
	uint32_t fw_updtae_failure; 	// fw update failure cause
	uint32_t app_sw_reset; 			// Lower 16 bits APP SW reset and upper 16 bits App SW reset
	uint32_t fw_update_reset_cause; // Used to track  FW update reset cause
	uint32_t reserve_1; 			//
	uint32_t reserved_2; 			//
} st_nvm_tracking;

/**
 * @struct data
 * @brief
 * data part of the NVM structure (st_nvm below)
 */
typedef struct _data
{
	uint32_t 				magic_number; 	// magic number
	uint32_t 				fw_nv_size; 	// size of actual NV data
	uint32_t				apbl_slot; 		// Indicates for running APBL (A/B)
	st_nvm_image_offset 	image_offset; 	//
	st_nvm_security			security; 		//
	st_nvm_fw_update_global sw_update; 		//
	st_nvm_tracking 		tracking; 		//
} st_nvm_data;


/**
 * @struct nv_data
 * @brief
 * NVM main structute to hold nvm data and crc value of the data item
 */
typedef struct _nvm
{
	st_nvm_data data; 	// nvm data
	uint32_t 	crc32; 	// crc32 to sign the nvm data
} st_nvm_fw;

//*************************** Variable Declarations ****************************


//*************************** Function Declarations ****************************
/**
 * @fn void nvm_get_data(void)
 * @brief
 * fetch nvm data from the flash at fixed address
 * @param p_st_nvm - pointer of nvm structure
 * @return en_nvm_rc
 */
int32_t nvm_get_data(st_nvm_fw *p_st_nvm);

/**
 * @fn void nvm_set_data(void)
 * @brief
 * write nvm data into the flash at fixed address
 * @param p_st_nvm - pointer of nvm structure
 * @return en_nvm_rc
 */
int32_t nvm_set_data(st_nvm_fw *p_st_nvm);

#ifdef __cplusplus
}
#endif

#endif // _NVM_H

