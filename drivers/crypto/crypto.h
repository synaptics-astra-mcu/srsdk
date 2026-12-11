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
 * @file	crypto.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the cryptographic driver.
 *
 * @details
 */
#ifndef INC_CRYPTO_H_
#define INC_CRYPTO_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "nvm.h"

//**************************** Macro definitions *******************************

#define RANDOM_NUMBER_ARRAY_SIZE				(8)

#define CRYPTO_SECURITY_STRUST_NVM_OFFSET	    (0x0000) //need to be updated

#define CRYPTO_AXI_OTF_MAX_NUM_OF_SECTIONS		(0x8)

#define CRYPTO_AXI_OTF_CTRL_POS				(0)
#define CRYPTO_AXI_OTF_CTRL_WIDTH           (1)
#define CRYPTO_AXI_OTF_CTRL_MASK            (0x1 << CRYPTO_AXI_OTF_CTRL_POS)
#define CRYPTO_AXI_OTF_CTRL_CLEAR           (~CRYPTO_AXI_OTF_CTRL_MASK)


//***************************** Type definitions *******************************

typedef enum 
{
    CRYPTO_SPK 				= 0,
	CRYPTO_APBL 			= 1,
	CRYPTO_M55_TF			= 2,
	CRYPTO_M4_TF			= 3,
	CRYPTO_LX7_TF			= 4,
	CRYPTO_MODEL_TF			= 5
} en_crypto_image_type;

typedef enum
{
    CRYPTO_OK   			= 0,
    CRYPTO_FAIL 			= 1
} en_crypto_rc;

typedef enum
{
    CRYPTO_AXI_OTF_DISABLE 	= 0,
	CRYPTO_AXI_OTF_ENABLE  	= 1
} en_crypto_axi_otf;

typedef enum
{
    CRYPTO_SPK_A 			= 0,
	CRYPTO_SPK_B  			= 1
} en_crypto_spk_indicator;

typedef struct
{
	uint32_t 					ctl;            // write to region_ctl register
	uint32_t 					start_addr;     // write to region_start_addr register
	uint32_t 					end_addr;       // write to region_end_addr register
	uint32_t 					addr_offset;    // write to region_addr_offset register
} st_axi_crypto_config_data;

typedef struct
{
	short 						num_of_sections;
	st_axi_crypto_config_data	axi_crypto_config_data[CRYPTO_AXI_OTF_MAX_NUM_OF_SECTIONS];
} st_axi_crypto_otf;


typedef struct
{
	uint32_t 					pmu_buck_cal;
	uint32_t 					pmu_bg_cal;
	uint32_t 					pmu_prc_cal;
	short 	 					security_mode;
} st_crypto_otp;

typedef struct
{
	uint32_t 					nspe_version;
	uint32_t 					tf_version;
	uint32_t 					bl_version;
	uint32_t 					boot_version;
} st_crypto_otp_version;

typedef struct
{
	st_axi_crypto_otf			axi_crypto_otf_db;
	st_crypto_otp				otp_db;
	st_crypto_otp_version		otp_version;
	en_crypto_spk_indicator		otp_boot_partition;
} st_crypto_internal;

typedef struct
{
	uint32_t 					SDKImage_A_Offset;
    uint32_t 					SDKImage_B_Offset;
}st_sdk_offsets;


 //*************************** Function Declarations ****************************

/**
 * @brief	    Verify image consisted of: header, signature and body
 * @param[in]   p_addr_hdr_sig - pointer to the image header in MainSoC SRAM. The signature must follow the header.
 * @param[in]   p_addr_body - pointer to the image body in MainSoC SRAM
 * @param[in]   img_size - size of the image in bytes: size of header + size of signature + size of body
 * @param[in]   img_type -  image type (see en_crypto_image_type)
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_verify_image(uint32_t *p_addr_hdr_sig, uint32_t *p_addr_body, uint32_t img_size, en_crypto_image_type img_type);

/**
 * @brief	    Check the security state of the chip based on the OTP value SPE_Secure_Boot_Enable
 *              0x0000_0000 disable (non-secure)
 *              0x0101_0101 enable  (secure)
 *
 * @return	    true/ false
 */
uint32_t crypto_is_secure_chip(void);

/**
 * @fn	    	uint32_t crypto_save_crypto_db_addr(void)
 * @brief	save crypto_db address to sw generic register 3
 * @return	Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_save_crypto_db_addr(void);

/**
 * @fn	    	uint32_t crypto_restore_crypto_db(uint32_t *p_crypto_db)
 * @brief	restore crypto_db from sw generic register 3
 * @return	Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_restore_crypto_db(void);

/**
 * @fn uint32_t crypto_init(void)
 * @brief	Init CryptoDriver (latch data from OTP dump, allocate memory)
 *
 * @return PASS / FAIL
 */
uint32_t crypto_init(void);

/**
 * @brief	    Config LP proc to secure, enable SAU and configure mpc ppc and msc to secure
 *
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_config_security_access(void);

/**
 * @fn uint32_t crypto_set_calibration_regs(void)
 * @brief	write PMU calibration values to AON registers
 *
 * @return PASS / FAIL
 */
uint32_t crypto_get_calibration_regs(uint32_t *prc_cal, uint32_t *bg_cal, uint32_t *buck_cal);

/**
 * @fn uint32_t crypto_AXIcryptOTF_init(void)
 * @brief	send PI to SPK to update sections of AXIcryptOTF
 *
 * @return PASS / FAIL
 */
uint32_t crypto_AXIcryptOTF_init(st_nvm_security* st_regions_param);

/**
 * @fn uint32_t crypto_AXIcryptOTF_enable(void)
 * @brief	1. if NULL - enable all sections
 * 			2. check if the address in flash and in which section
 * 			3. enable this section
 * @param[in]   p_flash_address - pointer to an address in flash.
 * @return PASS / FAIL
 */
uint32_t crypto_AXIcryptOTF_enable(uint32_t flash_address);

/**
 * @fn uint32_t crypto_AXIcryptOTF_disable(void)
 * @brief	1. if NULL - enable all sections
 * 			2. check if the address in flash and in which section
 * 			3. disable this section
 * @param[in]   p_flash_address - pointer to an address in flash.
 * @return PASS / FAIL
 */
uint32_t crypto_AXIcryptOTF_disable(uint32_t flash_address);

/**
 * @brief	    get random number of 256 bits.
 * @param[out]  p_rnd_num 	- pointer to the output random number.
 * 							  MSB is store in p_rnd_num[7].
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_get_random_number(uint32_t p_rnd_num[RANDOM_NUMBER_ARRAY_SIZE]);

/**
 * @brief	    create new seed to create new random numbers
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_reseed_rng(void);

/**
 * @brief	    increment OTP version by 1. This function performs an IRREVERSIBLE action!
 * 				Use with extreme caution!
 * 				To read the updated values from the OTP the user must reset the system to get new OTP dump!
 * @param[in]   update_boot - should increment boot version, Enable (=1) or Disable (=0).
 * @param[in]   update_bl   - should increment bl version, Enable (=1) or Disable (=0).
 * @param[in]   update_tf   - should increment tf version, Enable (=1) or Disable (=0).
 * @param[in]   update_nspe - should increment nspe version, Enable (=1) or Disable (=0).
 * @param[out]  p_status 	- pointer to status in case of failure, otherwise 0.
 * 							  bit 0 - value 1 in case of failure with increment boot version.
 * 							  bit 1 - value 1 in case of failure with increment bl version.
 * 							  bit 2 - value 1 in case of failure with increment tf version.
 * 							  bit 3 - value 1 in case of failure with increment nspe version.
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_update_otp_version(int8_t update_boot, int8_t update_bl, int8_t update_tf, int8_t update_nspe, int8_t* p_status);

/**
 * @brief	    increment boot partition indicator by 1. This function performs an IRREVERSIBLE action!
 * 				Use with extreme caution!
 * 				To read the updated values from the OTP the user must reset the system to get new OTP dump!
 * @return	    Crypto driver return code - see en_crypto_rc
 * 				Return fail in case that all 32 fields are programmed.
 */
uint32_t crypto_update_boot_partition_indicator_otp(void);

/**
 * @brief	    function to get the current boot partition that should be loaded.
 * @return	    return the current boot partition from the OTP.
 */
en_crypto_spk_indicator crypto_get_boot_partition(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_CRYPTO_H_ */
