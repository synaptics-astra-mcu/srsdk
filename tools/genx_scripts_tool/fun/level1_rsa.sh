#!/bin/bash

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0


BIN_DIR=$(dirname $0)/../bin
GENX_IMG=$BIN_DIR/genx_img

in_img_type=${1}
in_production_flag=${2}
in_signing_key=${3}
in_seg_id=${4}
in_seg_id_mask=${5}
in_version=${6}
in_version_mask=${7}
in_rsa_key_payload=${8}
out_store=${9}

# TODO Check params validity and if of valid size

# usage : genx_img -t K0_SYNA_A -f -n priv.pem -s <seg-id> -S <seg-id-mask> -r <version> -R <version-mask> -i K1.pub -o store.bin
# ./genx_img -f 0 -t K0_SYNA_A -n ../test_data/in_rsa_key.pem -s 0xAA -S 0xFF -r 0x11 -R 0xFF -i ../test_data/test_key.pub -o ../test_data/out_K0_SYNA_A_store.bin

$GENX_IMG -t $in_img_type -f $in_production_flag -n $in_signing_key -s $in_seg_id   -r $in_version   -i $in_rsa_key_payload -o $out_store


# TODO Check error, expected size
