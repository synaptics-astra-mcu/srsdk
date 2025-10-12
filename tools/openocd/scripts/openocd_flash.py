'''
SPDX-License-Identifier: Apache-2.0
Copyright 2025 Synaptics Incorporated
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at
    http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
'''

#!/usr/bin/python3
import sys
import os
import re
import openocd_tools
import argparse

def print_usage():
    print("Usage: openocd_flash.py <image_flash.bin> <file_offset> <flash_offset> <full_flash_erase(0/1)>")

args = len(sys.argv)

if(args < 5):
    print_usage()
    exit(-1)
else:
    file_name = sys.argv[1]
    file_offset = sys.argv[2]
    flash_offset = sys.argv[3]
    flash_erase = sys.argv[4]
	
    flash_erase = int(flash_erase, 10)

if (re.match(r"0x.*", file_offset)):
	file_offset = int(file_offset, 16)
else:
	file_offset = int(file_offset, 10)

if (re.match(r"0x.*", flash_offset)):
	flash_offset = int(flash_offset, 16)
else:
	flash_offset = int(flash_offset, 10)

ocd_ctrl = openocd_tools.OPENOCD_CONTROL()
ocd_ctrl.flash_image(file_name, file_offset, flash_offset, flash_erase)
