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

#ifndef __SECLIB_H
#define __SECLIB_H

#include <psa/error.h>
#include <psa/crypto.h>

typedef enum {
	SSCHEME_SHA256_RSA3072 = 0,
	SSCHEME_SHA384_RSA4096,
	SSCHEME_SHA384_ECDSA_P384,
	SSCHEME_SHA512_ECDSA_P521
} SIGNATURE_SCHEME;

#define IMAGE_ID_BL								(0x00000011)
#define IMAGE_ID_SM								(0x00000012)
#define IMAGE_ID_ATF							(0x00020013)
#define IMAGE_ID_OPTEE_CONTAINER_HEADER			(0x00020014)
#define IMAGE_ID_OPTEE							(0x00020015)
#define IMAGE_ID_TEE_BOOT_PARAMETER				(0x00020016)
#define IMAGE_ID_UBOOT							(0x00020017)
#define IMAGE_ID_KEY							(0x00020018)
#define IMAGE_ID_FW								(0x00020019)
#define IMAGE_ID_BOOT							(0x0002001A)
#define IMAGE_ID_GPT							(0x10)

typedef union {
	uint32_t val32;
	struct {
		uint32_t decrypt_en			: 1;  /* Whether decryption is enabled for this region. 0: disabled, 1: enabled. */
		uint32_t decrypt_key_len	: 2;  /* 0: AES 128; 1: AES 192; 2 AES 256; */
		uint32_t decrypt_key_sel	: 4;  /* Select a decryption key for this region by specifying the start byte address in the key table divided by 8. */
		uint32_t decrypt_nonce_sel	: 2;  /* Select a decryption nonce for this region by specifying the start byte address in the nonce table divided by 12. */
		uint32_t tag_en				: 1;  /* 0: disabled, 1: enabled. */
		uint32_t auth_en			: 1;  /*  Whether authentication is enabled for this region. 0: disabled, 1: enabled. */
		uint32_t auth_key_len		: 2;  /* 0: AES 128; 1: AES 192; 2 AES 256; */
		uint32_t auth_key_sel		: 4;  /* Select an authentication key for this region by specifying the start byte address in the key table divided by 8 */
	};
} region_ctrl_t;

typedef struct otf_crypto_resion_config_data {
	region_ctrl_t region_ctl; // write to region_ctl register;

	uint32_t region_start_addr; // write to region_start_addr register

	uint32_t region_end_addr; // write to region_end_addr register

	uint32_t resion_addr_offset; // write to region_addr_offset register
} otf_crypto_config_data_t;

psa_status_t sec_lib_mcu_security_init(void);

psa_status_t sec_lib_configure_ddr(uint32_t ddr_start_address,
								   uint32_t ddr_size,
								   uint32_t secure_ddr_start,
								   uint32_t secure_ddr_size);

psa_status_t sec_lib_get_random_number(uint8_t *random_number_buff,
				  					   uint32_t size_in_byte);

psa_status_t sec_lib_initialize_otf_crypto(uint32_t number_of_keys);

psa_status_t sec_lib_configure_otf_crypto(uint32_t num_region,
				     					  otf_crypto_config_data_t* config_data);

psa_status_t sec_lib_control_otf_crypto(uint8_t region_id,
										uint8_t auth_ctrl,
                                        uint8_t tag_ctrl,
                                        uint8_t decrypt_ctrl);

psa_status_t sec_lib_compute_sha(psa_algorithm_t sha_mode,
								 uint8_t *payload,
								 uint32_t payload_size,
								 uint8_t *digest,
								 size_t digest_len);

psa_status_t sec_lib_verify_rsa_signature(uint8_t *key,
                                           uint32_t key_size,
                                           uint8_t *hash_digest,
                                           psa_algorithm_t hash_mode,
                                           uint8_t *signature,
                                           uint32_t signature_size);

psa_status_t sec_lib_verify_ecc_signature(uint8_t *key,
                                           uint32_t ecc_curve,
                                           uint8_t *hash_digest,
                                           psa_algorithm_t hash_mode,
                                           uint8_t *signature,
                                           uint32_t signature_size);

psa_status_t sec_lib_verify_sw_image(uint32_t image_id,
					 				 SIGNATURE_SCHEME scheme,
									 uint8_t *image_header,
									 uint8_t *image_body);

psa_status_t sec_lib_hold_release_acpu(void);

uint32_t sec_lib_get_version(void);

#endif /* __SECLIB_H */