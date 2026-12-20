#!/bin/bash

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0


function getPath()
{
  firstC=`dirname $1|cut -c 1`
  if  [ $firstC = '/' ] || [ $firstC = '~' ]; then
    echo $1
  else
    echo "`pwd`/$1"
  fi
}

function get_dirs()
{
  script=`getPath $0`
  script_dir=`dirname $script`
}

# ----------------------------------------------------------------------------------------
function gen_bl()
{
  local bin_path=$1
  in_img_type="BL"
  #in_aes_key=$data_dir/dev/SCGK_BL.bin
  in_aes_key=$data_dir/SCGK_BL.bin
  in_signing_key=$data_dir/K1_SPE_A.rsa.priv.pem
  # TODO: Take below 4 params as parameter
  in_seg_id=0x00000000
  in_seg_id_mask=0xFFFFFFFF
  in_version=0x00000000
  in_version_mask=0xFFFFFFFF
# in_extras=$data_dir/dev/in_bl_extras_sysm.bin
# in_extras=$data_dir/in_bl_extras_sysm.bin
# in_extras=$data_dir/dev/in_bl_extras_sram.bin
#  in_extras=$data_dir/in_bl_extras_sram.bin
  in_extras=$data_dir/firmware/in_bl_extras.bin

  #in_payload_length=0x16800
  in_payload_length=0x0
  #in_payload=$data_dir/in_dummy_bl.bin
  in_payload=$bin_path

  out_BL=$out_dir/out_bl.bin

  echo "Generating $in_img_type"

  if [ ${clear_bl} -eq 1 ]; then
    echo "no encryption, no sign for BL image"
    shellCheckCall $fun_dir/gen_clear_bl.sh $in_img_type $in_aes_key $in_signing_key  $in_seg_id  $in_seg_id_mask  $in_version  $in_version_mask $in_extras $in_payload_length $in_payload $out_BL
  else
    shellCheckCall $fun_dir/gen_img1.sh $in_img_type $in_aes_key $in_signing_key  $in_seg_id  $in_seg_id_mask  $in_version  $in_version_mask $in_extras $in_payload_length $in_payload $out_BL
  fi
}


# ----------------------------------------------------------------------------------------
function gen_sdk()
{
  in_img_type=${1}
  in_aes_key=$data_dir/SCGK_${1}.bin
  in_signing_key=$data_dir/K1_SPE_A.rsa.priv.pem
  # TODO: Take below 4 params as parameter
  in_seg_id=0x00000000
  in_seg_id_mask=0xFFFFFFFF
  in_version=0x00000000
  in_version_mask=0xFFFFFFFF
  in_extras=$data_dir/in_${1}_extras.bin

  in_payload_length=0x0
  in_payload=$data_dir/in_dummy_${1}.bin
  out_SDK=$out_dir/out_${1}.bin

  echo "Generating $in_img_type"

  shellCheckCall $fun_dir/gen_img1.sh $in_img_type $in_aes_key $in_signing_key  $in_seg_id  $in_seg_id_mask  $in_version  $in_version_mask $in_extras $in_payload_length $in_payload $out_SDK

}




# ----------------------------------------------------------------------------------------

function main()
{
  get_dirs
  source $script_dir/fun/fun.sh

  data_dir=$script_dir/data
  out_dir=$script_dir/out
  fun_dir=$script_dir/fun
  k0_store_dir=$data_dir
  out_K0_SYNA_store=$k0_store_dir/K0_SYNA_store.bin

  if [ "$1" == "clear" ]; then
    echo "---------------------------------------------"
    echo "Use none encryption on BL image"
    echo "---------------------------------------------"
    clear_bl=1
  else
    clear_bl=0
  fi
  
  mkdir -p $out_dir
  rm -f $out_dir/genx.log
  LogFile=$out_dir/genx.log
  #echo "log is in $LogFile"

  out_K1_SPE_A_store=$data_dir/K1_SPE_A_store.bin
  out_K1_SPE_B_store=$data_dir/K1_SPE_B_store.bin
  out_K1_SPE_C_store=$data_dir/K1_SPE_C_store.bin
  out_K1_NSPE_A_store=$data_dir/K1_NSPE_A_store.bin

  gen_bl $2

  # gen_sdk "TF_M"
  # gen_sdk "RTOS"
  # gen_sdk "HIFI5_SW"
  # gen_sdk "LX7_SW"
  # gen_sdk "ASIP_LLE_SW"
  # gen_sdk "ASIP_CAPE2_1_SW"
  # gen_sdk "ASIP_CAPE2_2_SW"


  echo "Generating BL image.."

  cat $out_K0_SYNA_store \
      $out_K1_SPE_A_store \
      $out_K1_SPE_B_store \
      $out_K1_SPE_C_store \
      $out_K1_NSPE_A_store \
      $out_BL \
      > $3/tmp_$4

  shellCheckCall $fun_dir/gen_host_head.sh $3/tmp_$4 $3/$4

}

main $@

