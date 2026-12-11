/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.data
	.globl	jumptbl
	.align	4
jumptbl:	.quad	0x11000000

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_getprop
	.globl	fdt_getprop
fdt_getprop:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #0
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_get_property
	.globl	fdt_get_property
fdt_get_property:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #4
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_getprop_namelen
	.globl	fdt_getprop_namelen
fdt_getprop_namelen:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #8
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_setprop_inplace
	.globl	fdt_setprop_inplace
fdt_setprop_inplace:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #12
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_check_header
	.globl	fdt_check_header
fdt_check_header:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #16
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_node_offset_by_compatible
	.globl	fdt_node_offset_by_compatible
fdt_node_offset_by_compatible:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #20
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_node_offset_by_prop_value
	.globl	fdt_node_offset_by_prop_value
fdt_node_offset_by_prop_value:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #24
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_setprop_inplace_namelen_partial
	.globl	fdt_setprop_inplace_namelen_partial
fdt_setprop_inplace_namelen_partial:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #28
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_first_subnode
	.globl	fdt_first_subnode
fdt_first_subnode:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #32
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_next_subnode
	.globl	fdt_next_subnode
fdt_next_subnode:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #36
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_path_offset
	.globl	fdt_path_offset
fdt_path_offset:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #40
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_path_offset_namelen
	.globl	fdt_path_offset_namelen
fdt_path_offset_namelen:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #44
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_subnode_offset
	.globl	fdt_subnode_offset
fdt_subnode_offset:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #48
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_address_cells
	.globl	fdt_address_cells
fdt_address_cells:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #52
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_size_cells
	.globl	fdt_size_cells
fdt_size_cells:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #56
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_parent_offset
	.globl	fdt_parent_offset
fdt_parent_offset:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #60
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_stringlist_search
	.globl	fdt_stringlist_search
fdt_stringlist_search:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #64
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_get_alias_namelen
	.globl	fdt_get_alias_namelen
fdt_get_alias_namelen:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #68
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_get_name
	.globl	fdt_get_name
fdt_get_name:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #72
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_get_alias
	.globl	fdt_get_alias
fdt_get_alias:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #76
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_node_offset_by_phandle
	.globl	fdt_node_offset_by_phandle
fdt_node_offset_by_phandle:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #80
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.fdt_add_subnode
	.globl	fdt_add_subnode
fdt_add_subnode:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #84
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_crc32
	.globl	rom_lib_crc32
rom_lib_crc32:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #88
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_crc32_comp
	.globl	rom_lib_crc32_comp
rom_lib_crc32_comp:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #92
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hkdf
	.globl	rom_lib_hkdf
rom_lib_hkdf:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #96
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_os2ip
	.globl	rom_lib_rsa_os2ip
rom_lib_rsa_os2ip:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #100
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_i2osp
	.globl	rom_lib_rsa_i2osp
rom_lib_rsa_i2osp:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #104
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_exp_core
	.globl	rom_lib_rsa_exp_core
rom_lib_rsa_exp_core:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #108
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_emsa_pkcs15_encode
	.globl	rom_lib_rsa_emsa_pkcs15_encode
rom_lib_rsa_emsa_pkcs15_encode:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #112
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_public_key_dec
	.globl	rom_lib_rsa_public_key_dec
rom_lib_rsa_public_key_dec:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #116
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_rsa_pkcs15_verify
	.globl	rom_lib_rsa_pkcs15_verify
rom_lib_rsa_pkcs15_verify:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #120
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_misc_math_is_bn_zero
	.globl	rom_lib_misc_math_is_bn_zero
rom_lib_misc_math_is_bn_zero:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #124
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_misc_math_is_bn_less_than
	.globl	rom_lib_misc_math_is_bn_less_than
rom_lib_misc_math_is_bn_less_than:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #128
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_point_add_sub_core
	.globl	rom_lib_ecc_point_add_sub_core
rom_lib_ecc_point_add_sub_core:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #132
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_point_init
	.globl	rom_lib_ecc_point_init
rom_lib_ecc_point_init:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #136
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_point_assignment
	.globl	rom_lib_ecc_point_assignment
rom_lib_ecc_point_assignment:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #140
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_load_base_point
	.globl	rom_lib_ecc_load_base_point
rom_lib_ecc_load_base_point:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #144
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_are_points_equal
	.globl	rom_lib_ecc_are_points_equal
rom_lib_ecc_are_points_equal:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #148
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_point_multiplication
	.globl	rom_lib_ecc_point_multiplication
rom_lib_ecc_point_multiplication:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #152
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_point_add
	.globl	rom_lib_ecc_point_add
rom_lib_ecc_point_add:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #156
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_mod_conversion
	.globl	rom_lib_ecc_mod_conversion
rom_lib_ecc_mod_conversion:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #160
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_verify_core
	.globl	rom_lib_ecc_verify_core
rom_lib_ecc_verify_core:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #164
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_ecc_verify
	.globl	rom_lib_ecc_verify
rom_lib_ecc_verify:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #168
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_misc_string_byte_reversion
	.globl	rom_lib_misc_string_byte_reversion
rom_lib_misc_string_byte_reversion:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #172
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_init_engine
	.globl	rom_lib_aes_init_engine
rom_lib_aes_init_engine:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #176
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_process
	.globl	rom_lib_aes_process
rom_lib_aes_process:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #180
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_process_ext
	.globl	rom_lib_aes_process_ext
rom_lib_aes_process_ext:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #184
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes
	.globl	rom_lib_aes
rom_lib_aes:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #188
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_ext
	.globl	rom_lib_aes_ext
rom_lib_aes_ext:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #192
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_secure
	.globl	rom_lib_aes_secure
rom_lib_aes_secure:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #196
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_aes_rkek_sel
	.globl	rom_lib_aes_rkek_sel
rom_lib_aes_rkek_sel:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #200
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hamming_encode64
	.globl	rom_lib_hamming_encode64
rom_lib_hamming_encode64:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #204
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hamming_decode64
	.globl	rom_lib_hamming_decode64
rom_lib_hamming_decode64:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #208
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_init
	.globl	rom_lib_hash_init
rom_lib_hash_init:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #212
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_update
	.globl	rom_lib_hash_update
rom_lib_hash_update:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #216
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_update_ext
	.globl	rom_lib_hash_update_ext
rom_lib_hash_update_ext:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #220
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_final
	.globl	rom_lib_hash_final
rom_lib_hash_final:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #224
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_final_ext
	.globl	rom_lib_hash_final_ext
rom_lib_hash_final_ext:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #228
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash
	.globl	rom_lib_hash
rom_lib_hash:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #232
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_hash_ext
	.globl	rom_lib_hash_ext
rom_lib_hash_ext:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #236
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_get_stack_cookie
	.globl	rom_get_stack_cookie
rom_get_stack_cookie:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #240
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.bcm_drv_dma_init
	.globl	bcm_drv_dma_init
bcm_drv_dma_init:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #244
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.rom_lib_test_writetcm
	.globl	rom_lib_test_writetcm
rom_lib_test_writetcm:
	ldr	ip, =jumptbl
	ldr	ip, [ip]
	add	ip, ip, #488
	orr	ip, ip, #1
	bx	ip
