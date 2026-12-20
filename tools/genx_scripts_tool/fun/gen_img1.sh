#!/bin/bash

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0


BIN_DIR=$(dirname $0)/../bin
GENX_IMG=$BIN_DIR/genx_img
#GENX_IMG=$BIN_DIR/genx_img_dbg

in_img_type=${1}
in_aes_key=${2}
in_signing_key=${3}
in_seg_id=${4}
in_seg_id_mask=${5}
in_version=${6}
in_version_mask=${7}
in_extras=${8}
in_length=${9}
in_payload=${10}
out_store=${11}

# TODO Check params validity and if of valid size

# usage : genx_img -t K0_BOOT_A -f -n priv.pem -s <seg-id> -S <seg-id-mask> -r <version> -R <version-mask> -i K1.pub -o store.bin
if [ $in_img_type == "UBOOT" ];then
  $GENX_IMG -t $in_img_type -k $in_aes_key -n $in_signing_key  -s $in_seg_id  -S $in_seg_id_mask  -r $in_version  -R $in_version_mask -x $in_extras -l $in_length -i $in_payload -o $out_store --noenc
else
  $GENX_IMG -t $in_img_type -k $in_aes_key -n $in_signing_key  -s $in_seg_id   -r $in_version   -x $in_extras -l $in_length -i $in_payload -o $out_store
fi
# TODO Check error, expected size
