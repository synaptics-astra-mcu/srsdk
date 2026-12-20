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
  k0_store_dir=`dirname $script`
}

# ----------------------------------------------------------------------------------------
function gen_k0_syna()
{
  in_modulus=$data_dir/K0_SYNA.rsa.pub.pem
  out_K0_SYNA_store=$k0_store_dir/K0_SYNA_store.bin
  out_K0_SYNA_hash=$k0_store_dir/K0_SYNA_hash.bin

  echo "Generating K0 SYNA ..."
  shellCheckCall $fun_dir/root_rsa.sh $in_modulus $out_K0_SYNA_store $out_K0_SYNA_hash
}

# ----------------------------------------------------------------------------------------
function gen_k0_oem()
{
  in_modulus=$data_dir/K0_OEM.rsa.pub.pem
  out_K0_OEM_store=$k0_store_dir/K0_OEM_store.bin
  out_K0_OEM_hash=$k0_store_dir/K0_OEM_hash.bin

  echo "Generating K0 OEM ..."
  shellCheckCall $fun_dir/root_rsa.sh $in_modulus $out_K0_OEM_store $out_K0_OEM_hash
}

function main()
{
 get_dirs
 source $k0_store_dir/../fun/fun.sh

 data_dir=$k0_store_dir/../data
 fun_dir=$k0_store_dir/../fun
 out_dir=$k0_store_dir/../out

 rm $out_dir/genx_k0.log
 LogFile=$out_dir/genx_k0.log

#generate k0 key store
 gen_k0_syna
 #gen_k0_oem
}

main $@
