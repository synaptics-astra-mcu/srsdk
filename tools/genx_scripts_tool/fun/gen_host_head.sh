#!/bin/bash

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0


if [ $# != "2" ]; then
  echo "Usage: $0 <IMAGE_INPUT> <IMAGE_OUTPUT>"
  exit 1
fi

if [ ! -f $1 ]; then
  echo "$1: Image file not exist!!!"
  exit 1
fi

HEADER=0x01335a5b
NUM_BYTES=$(stat -c %s $1)
NUM_WORDS=$((NUM_BYTES / 4))

#DEST_ADDR=0x13ffc000 #need -14d0
#DEST_ADDR=0x13FFAB30
DEST_ADDR=0x13FF5B30
ZERO=0x00000000

l_endian32() {
  echo `printf "%08x"  $1` | grep -o .. | tac | echo "$(tr -d '\n')" | xxd -r -p
}

echo "==========Image header check=========="
if xxd -e -l 32 $1 | grep "01335a5b"; then
  echo "$1: Image already has the boot command header!!! Do nothing."
else
  l_endian32 $HEADER > header
  l_endian32 $NUM_WORDS >> header
  l_endian32 $DEST_ADDR >> header
  l_endian32 $ZERO >> header
  l_endian32 $ZERO >> header
  l_endian32 $ZERO >> header
  l_endian32 $ZERO >> header
  l_endian32 $ZERO >> header

  cat header $1 > $2
  rm header

  echo "==========BL header added============="
fi
