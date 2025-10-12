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

# How to run - example:
# python detect_frame.py -c COM25 -b 1536000 -s

import getopt
import hashlib
import logging
import math
import os
import re
import sys
import time
import serial
import serial.tools.list_ports
import errno
import time
from PIL import Image
import matplotlib.pyplot as plt
from datetime import datetime
import numpy as np

#Tags need to send out as [$TAGNAME$] [D3] [D1] [D1] [D0] xxxx
#                                     0x[D3..D0] will be number of bytes after D0
tag_name_1 = "[$MAGIC~IMAGE!$]"
tag_name_int8 = "[$MAGIC~IMAGE~INT8!$]"

INT8 = 0
UINT8 = 1

file_sent = False
file_recieved = False

def sendfile(ser, filename, width, height):
    byte_list = []
    checksum = 0
    data = bytes()
    HEADER = [0x5A, 0x6B, 0x7C, 0x8D, 0x40, 0x01, 0x40, 0x01, 0x01, 0x01, 0xFF, 0xFF, 0xFF ,0xFF, 0xFF, 0xFF, 0xFF ,0xFF]
    #Cut Image from 324x324 to 320x320
   
    with open(filename, "rb") as f:
        #while True:
        for y in range(height):
            for x in range(width):
                byte = f.read(1)
                if not byte:
                    break
#                if x > 1 and x < 322 and y > 1 and y < 322:
                byte_list.append(byte)
                data = data + bytes(byte)
    
    f = open(file_name + "_sent.raw", 'wb')

    #Calculate Checksum
    for i in range(0, len(byte_list), 2):
        val_l = int.from_bytes(byte_list[i], byteorder='little')
        val_h = int.from_bytes(byte_list[i+1], byteorder='little')
        cur_word = (((val_h << 8) & 0xFF00) | (val_l & 0xFF))
        checksum += int(cur_word)
    

    print("Calculated checksum is ", hex(checksum))

    checksum_bytes = checksum.to_bytes(8, 'little')
    HEADER[10] = checksum_bytes[0]
    HEADER[11] = checksum_bytes[1]
    HEADER[12] = checksum_bytes[2]
    HEADER[13] = checksum_bytes[3]
    HEADER[14] = checksum_bytes[4]
    HEADER[15] = checksum_bytes[5]
    HEADER[16] = checksum_bytes[6]
    HEADER[17] = checksum_bytes[7]

    ser.write(HEADER)
    ser.write(data);
    f.write(data)
#    for b in byte_list:
 #       ser.write(b)
 #       f.write(b)
    
    f.close()

def parser_input():
    list_dev = 0
    com_port = ''
    baudrate = 0
    file_name = 'uart_recv.raw'
    show_img = 0

    try:
        options, args = getopt.getopt(sys.argv[1:], "hlc:b:f:s")
    except:
        sys.exit(0)

    for name, value in options:
        if name in "-h":
            print("-l\tlist COM ports")
            print("-c\tSelect COM")
            print("-b\tSelect Baudrate")
            print("-f\tSave file name")
            print("-s\tSave file format: RAW/JPG")
            sys.exit(0)
        if name in "-l":
            list_dev = 1
        if name in "-c":
            if value.strip() != '':
                com_port = value.strip()
        if name in "-b":
            if value.strip() != '':
                baudrate = int(value.strip())
        if name in "-f":
            if value.strip() != '':
                file_name = value.strip()
        if name in "-s":
            show_img = 1

    if list_dev == 0:
        if com_port == '':
            print("ERROR: Wrong COM port")
            sys.exit(-1)
        if baudrate == 0:
            print("ERROR: Wrong baudrate")
            sys.exit(-1)

    return list_dev, com_port, baudrate, file_name, show_img


def tag_image(file_name, show_img, sp, format):
    size_list = [0,0,0,0]
    data_cnt = 0
    read_cnt = 0

    f = open(file_name, 'wb')

    while True:
        raw_data = sp.read(1)
        if data_cnt < 4:
            val = int.from_bytes(raw_data, "big")
            size_list[data_cnt] = val
            data_cnt += 1
            if data_cnt == 4:
                row_size = (size_list[2]) << 8 | (size_list[3])
                col_size = (size_list[0]) << 8 | (size_list[1])
                read_cnt = row_size * col_size
                print("Read Count=", read_cnt)
                print("Receiving image..")
                time1 = datetime.now()
                raw_data = sp.read(read_cnt)
                time2 = datetime.now()
                timestamp1 = datetime.timestamp(time1)
                timestamp2 = datetime.timestamp(time2)
                time_int = (timestamp2 - timestamp1)
                print("Done, time = ", time_int)
                f.write(raw_data)
                print("Processing image..")
                raw_image = []
                for i in range(len(raw_data)):
                    b = raw_data[i]
                    if format == INT8:
                        b = np.int8(b)
                        b = b + 128
                    raw_image.append(b)
                new_img = Image.new("L", (row_size, col_size), "white")
                new_img.putdata(raw_image)
                new_file_name = file_name + ".tif"
                new_img.save(new_file_name)
                if show_img != 0:
                    #new_img.show()
                    plt.figure("Image")
                    plt.imshow(new_img, cmap='gray')
                    plt.axis('on')
                    plt.xticks([])
                    plt.yticks([])
                    plt.show()
                    plt.pause(0.1)
                    plt.clf()
                break
    f.close()


#-------------------------------------------------------------------------------------------

list_dev1, com_port, baudrate, file_name, show_img = parser_input()
#list_dev1 = 0
#com_port = "COM25"
#baudrate = 1536000
#file_name = "tests"
#show_img = 1


if list_dev1 != 0:
    port_list = list(serial.tools.list_ports.comports())
    if len(port_list) <= 0:
        print("No serial port connected")
        sys.exit(0)
    else:
        ls = len(port_list)
        for i in range(ls):
            print(list(port_list[i])[0], list(port_list[i])[1])
    sys.exit(0)

try:
    sp = serial.Serial(com_port, baudrate, timeout=2)
except:
    print("Error: Open port failure")
    sys.exit(-1)


plt.ion()

print("Seiral Opened", com_port, baudrate, "bps")

magic = ''
pattern_start = 0
pattern_open_start = 0
pattern_box_start = 0
img_index = 0

try:
    while True:

        #if file_recieved == True:
        #    break;
        raw_data = sp.read(1)
        val = int.from_bytes(raw_data, "big")
        if val >= 32 and val <= 126:
            print(chr(val), end='', file=sys.stdout, flush=True)
        if val == 10:
            print("")


        if val == ord('[') and pattern_start == 0:
            pattern_start = 1
            magic = chr(val)
            continue

        if pattern_start == 1:
            if val == ord('$'):
                pattern_start = 2
                magic += chr(val)
            else:
                magic = ''
                pattern_start = 0
            continue

        if pattern_start >= 1:
            magic += chr(val)
            if(val == ord('$')) and (pattern_start <= 2):
                pattern_start = 3
                continue
            if pattern_start == 3:
                if val == ord(']'):
                    pattern_start = 999
                    print("\n\n\n===>find<===\n", magic)
                    if magic == tag_name_1 :
                        tag_image(file_name, show_img, sp, UINT8)
                    elif magic == tag_name_int8:
                        tag_image(file_name, show_img, sp, INT8)
                    else:
                        print("No service find")
                    print("Finished!\n\n\n")
                    pattern_start = 0
                    magic = ''
                    if file_sent == True:
                        file_recieved = True

                else:
                    pattern_start = 2

        if val == ord('O') and pattern_open_start == 0:
            pattern_open_start = 1
            continue

        if pattern_open_start == 1:
            if val == ord('P'):
                pattern_open_start = 2
            else:
                pattern_open_start = 0
            continue

        if pattern_open_start == 2:
            if val == ord('E'):
                pattern_open_start = 3
            else:
                pattern_open_start = 0
            continue

        if pattern_open_start == 3:
            pattern_open_start = 0
            if val == ord('N'):
                print("\nSending Files...")
                #sendfile(ser=sp, filename=r'test_frame_vga.raw',width=640,height=480)
                if img_index % 2 == 0:
                    sendfile(ser=sp, filename=r'test_frame_qvga_01.raw',width=320,height=320)
#                elif img_index % 3 == 1:
#                    sendfile(ser=sp, filename=r'test_frame_qvga_02.raw',width=320,height=320)
                else:
                    sendfile(ser=sp, filename=r'test_frame_qvga_03.raw',width=320,height=320)
                
                img_index = img_index + 1
#               sendfile(ser=sp, filename=frames[i])
                file_sent=True
            continue
 

except KeyboardInterrupt:
    print("Key Break")
#raw_data = sp.read(read_bsize)
print("\nExit..")
sp.close()
