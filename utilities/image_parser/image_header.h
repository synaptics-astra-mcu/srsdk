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
 * @file    image_header.h
 *
 * @brief    Contains application related definitions and declarations
 */

#ifndef __IMAGE_HEADER_H__
#define __IMAGE_HEADER_H__

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "image_parser.h"
#include "seclib.h"

#pragma pack(push, 1) // Ensure no padding between fields

typedef struct {
    uint32_t image_type;                // 0x000: IMAGE_ID_OPTEE_CONTAINER_HEADER
    uint32_t image_format_version;      // 0x004: Must be 1
    uint32_t length;                    // 0x008: Total length including all sub-images
    // Sub-images follow immediately after the header
    // These are defined by their respective structures
    // - ATF image (e.g., atf_image_t)
    // - OP-TEE image (e.g., optee_image_t)
    // - TEE Boot Parameters image (e.g., tee_boot_param_image_t)
} image_info_header_t;

typedef struct {
    uint32_t image_type;                 // 0x00: IMAGE_ID_ATF (S)
    uint32_t image_format_version;       // 0x04: 0 (S)
    uint32_t length;                     // 0x08: 620 + image body size (S)
    uint8_t iv[16];                      // 0x0C: IV for AES-CBC (S)
    uint8_t checksum[64];                // 0x1C: SHA512 hash of cleartext of image body (S)
    uint32_t seg_id;                     // 0x5C: Control data (S)
    uint32_t version;                    // 0x60: Control data (S)
    uint32_t production_image_flag;      // 0x64: 0 = Development, 1 = Production (S)
    uint32_t destination_address;        // 0x68: Address in secure D (S)
    uint8_t signature[512];              // 0x6C: Signature (RSA4096 - 512 bytes)
    // 0x274: ATF executable binary (C)
} atf_image_t;

typedef struct {
    uint32_t image_type;                 // 0x000: IMAGE_ID_ATF (S)
    uint32_t image_format_version;       // 0x004: 0 (S)
    uint32_t length;                     // 0x008: 620 + image body size (S)
    uint8_t iv[16];                      // 0x00C: IV for AES-CBC (S)
    uint8_t checksum[64];                // 0x01C: SHA512 hash of cleartext of image body (S)
    uint32_t seg_id;                     // 0x05C: Control data (S)
    uint32_t version;                    // 0x060: Control data (S)
    uint32_t production_image_flag;      // 0x064: 0 = Development, 1 = Production (S)
    uint32_t destination_address;        // 0x068: Address in secure D (S)
    uint8_t signature[512];              // 0x06C: Signature (RSA4096 - 512 bytes)
    // 0x274: ATF executable binary (C)
} optee_format_image_t;

typedef struct {
    uint32_t image_type;                 // 0x000: IMAGE_ID_TEE_BOOT_PARAMETER (S)
    uint32_t image_format_version;       // 0x004: 0 (S)
    uint32_t length;                     // 0x008: Total length including header and image body (S)
    uint8_t iv[16];                      // 0x00C: IV for AES-CBC (S)
    uint8_t checksum[64];                // 0x01C: SHA512 checksum of cleartext image (S)
    uint32_t seg_id;                     // 0x05C: Control data checked against OTP TEE_SegID (S)
    uint32_t version;                    // 0x060: Control data checked against OTP TEE_Version (S)
    uint32_t production_image_flag;      // 0x064: 0 = Development, 1 = Production (S)
    uint32_t destination_address;        // 0x068: Address in secure DDR (S)
    uint8_t signature[512];              // 0x06C: Signature (RSA4096 - 512 bytes)
    // 0x154: Boot parameter image (C)
} tee_boot_param_image_t;

typedef struct {
    uint32_t image_id;                   // 0x000: IMAGE_ID_UBOOT (S)
    uint32_t image_format_version;       // 0x004: 0 (S)
    uint32_t length;                     // 0x008: 628 + image body size (S)
    uint8_t iv[16];                      // 0x00C: IV for AES-CBC (S)
                                         //         If IV = 0, image is not encrypted
    uint8_t checksum[64];                // 0x01C: SHA512 hash of cleartext of image body (S)
    uint32_t seg_id;                     // 0x05C: OEM_SegID (S)
    uint32_t version;                    // 0x060: OEM_Version (S)
    uint32_t production_image_flag;      // 0x064: 0 = Development, 1 = Production (S)
    uint32_t rfu;                        // 0x068: Reserved for future use (S)
    uint32_t destination_address;        // 0x06C: Destination address for decrypted image (S)
    uint32_t uboot_entry_point;          // 0x070: SM entry point (S)
    uint8_t signature[512];              // 0x074: Signature (RSA4096 - 512 bytes)
    // 0x274: uBoot executable binary (E or Clear)
} uboot_image_t;

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#endif // __IMAGE_HEADER_H__

