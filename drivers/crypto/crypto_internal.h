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
 * @file	crypto_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the cryptographic driver.
 *
 * @details
 */
#ifndef CRYPTO_INTERNAL_H_
#define CRYPTO_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//**************************** Macro definitions *******************************


// BCM CMD is 16 bits. 4 bits for category, 4 bits for chip class, and 8 bits for command id
#define BCM_CREATE_CMD(category, class, id)         ((((category & 0xf) << 12) | ((class & 0xf) << 8) | (id & 0xff)) & 0x0000ffff)


#define BCM_CMD_CATEGORY							(0x00)        // 4 bits
#define BCM_CMD_CHIP_CLASS							(0x01)        // 4 bits

#define BCM_CMD_ID_CONFIG_AXI_CRYPTO				(0x03)        // 8 bits
#define BCM_CMD_ID_CONTROL_AXI_CRYPTO				(0x04)		// 8 bits
#define BCM_CMD_ID_VERIFY_M55_RTOS					(0x05)		// 8 bits
#define BCM_CMD_ID_VERIFY_M55_TF					(0x06)        // 8 bits
#define BCM_CMD_ID_VERIFY_M4_TF						(0x07)        // 8 bits
#define BCM_CMD_ID_VERIFY_LX7_TF					(0x08)        // 8 bits
#define BCM_CMD_ID_VERIFY_AI_MODEL					(0x09)        // 8 bits
#define BCM_CMD_ID_GET_RANDOM_NUMBER				(0x0A)        // 8 bits
#define BCM_CMD_ID_RESEED_RNG						(0x0B)        // 8 bits
#define BCM_CMD_ID_UPDATE_OTP_VERSION				(0x0C)        // 8 bits
#define BCM_CMD_ID_UPDATE_BOOT_PARTITION_IND		(0x0D)        // 8 bits

#define BCM_SPK_PI_CONFIG_AXI_CRYPTO				BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_CONFIG_AXI_CRYPTO)
#define BCM_SPK_PI_CONTROL_AXI_CRYPTO				BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_CONTROL_AXI_CRYPTO)
#define BCM_PI_VERIFY_M55_TF						BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_VERIFY_M55_TF)
#define BCM_PI_VERIFY_M4_TF							BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_VERIFY_M4_TF)
#define BCM_PI_VERIFY_LX7_TF						BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_VERIFY_LX7_TF)
#define BCM_PI_VERIFY_RTOS_TF						BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_VERIFY_M55_RTOS)
#define BCM_PI_VERIFY_MODEL_TF						BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_VERIFY_AI_MODEL)
#define BCM_PI_GET_RANDOM_NUMBER					BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_GET_RANDOM_NUMBER)
#define BCM_PI_RESEED_RNG							BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_RESEED_RNG)
#define BCM_PI_UPDATE_OTP_VERSION					BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_UPDATE_OTP_VERSION)
#define BCM_PI_UPDATE_BOOT_PARTITION_IND			BCM_CREATE_CMD(BCM_CMD_CATEGORY, BCM_CMD_CHIP_CLASS, BCM_CMD_ID_UPDATE_BOOT_PARTITION_IND)

#define BYPASS_SPK_BUG								(0)
#define UPDATE_OTP_VER								(0xFFFFFFFF)
#define MASK_BIT_0									(0x1)
#define MASK_BIT_1									(0x2)
#define MASK_BIT_2									(0x4)
#define MASK_BIT_3									(0x8)

#define WAIT_FOR_BCM_REPLY							(20) // after measurements equal to ~256 cycles
#define MAX_ITTERATIONS_OF_WAIT_TO_BCM				(500000) //@40Mhz max value is 3.2s, @100MHz max value is 320ms

#define CRYPTO_BOOT_PARTITION_INDICATOR_SIZE		(32)
#define CRYPTO_VERSION_SIZE							(32)

#define AXI_CRYPTO_INVALID_SECTION  	        	(-1)

#define SECURITY_MODE_UNSECURED						(0)
#define SECURITY_MODE_DEVELOPMENT					(1)
#define SECURITY_MODE_SECURED						(2)
#define SECURITY_MODE_RMA							(3)

// OTP dump addresses and offsets
#define CRYPTO_OTP_DUMP_START_ADDRESS				(0x33F00000)

#define CRYPTO_OTP_DUMP_RMA_OFFSET					(0x0010)
#define CRYPTO_OTP_DUMP_SECURE_OFFSET				(0x000C)
#define CRYPTO_OTP_DUMP_DEV_OFFSET					(0x0008)
#define CRYPTO_OTP_DUMP_UNSECURE_OFFSET				(0x0004)
#define CRYPTO_OTP_DUMP_U55_LOCK_OFFSET				(0x0000)

#define CRYPTO_OTP_DUMP_ANALOG_BUCK_CAL_OFFSET		(0x03C8)
#define CRYPTO_OTP_DUMP_ANALOG_BG_CAL_OFFSET		(0x03CC)
#define CRYPTO_OTP_DUMP_ANALOG_PRC_CAL_OFFSET		(0x03D0)

#define CRYPTO_OTP_DUMP_NSPE_VERSION_OFFSET			(0x01AC)
#define CRYPTO_OTP_DUMP_TF_VERSION_OFFSET			(0x022C)
#define CRYPTO_OTP_DUMP_BL_VERSION_OFFSET			(0x02AC)
#define CRYPTO_OTP_DUMP_BOOT_VERSION_OFFSET			(0x032C)

#define CRYPTO_OTP_DUMP_BOOT_PARTITION_OFFSET		(0x0060)

//axi section control block definitions
#define AXI_CRYPTO_CTL_INDEX  		     			(0)
#define AXI_CRYPTO_KEY_INDEX  		     			(1)
#define AXI_CRYPTO_START_ADDRESS_INDEX   			(2)
#define AXI_CRYPTO_END_ADDRESS_INDEX     			(3)
#define AXI_CRYPTO_OFFSET_INDEX   					(4)
#define AXI_CRYPTO_FIELDS_PER_SECTION    			(5) // Number of fields in st_section_control_block

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_INTERNAL_H_ */
