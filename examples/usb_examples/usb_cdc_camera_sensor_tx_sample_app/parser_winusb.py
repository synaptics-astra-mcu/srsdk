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

import getopt
import sys
import serial.tools.list_ports
from PIL import Image
import matplotlib.pyplot as plt
from datetime import datetime
import numpy as np
from cv2 import putText, rectangle, LINE_AA, FONT_HERSHEY_PLAIN
from winusbcdc import ComPort


#Image print should be enabled from Katana when using -r / -s flags
#Tags need to send out as [$TAGNAME$] [D3] [D1] [D1] [D0] xxxx
#                                     0x[D3..D0] will be number of bytes after D0
tag_name_1 = "[$MAGIC~IMAGE!$]"
tag_name_int8 = "[$MAGIC~IMAGE~INT8!$]"

INT8 = 0
UINT8 = 1



def detections(serial_stream):
    """ In order to read the KPD Katana stream, the demo code expects:
        (1) "Count" or "counted" keyword to be printed in the output stream.
        (2) Right after the printed keyword, the number of detected people is printed.
        (3) If any person is detected, after an empty line, the keyword "Boxes" is displayed.
        Then, detected boxes coordinates are printed on separate lines.
    """

    while True:
        line = serial_stream.readline().decode("utf-8", errors='ignore')
        print(line, end='')
        line = line.strip()
        if len(line) and 'counted' in line or 'Count' in line:
            boxes = []
            scores = []
            count_person = int(line[-1])
            count = 0
            for ite in range(count_person):
                count += 1
                b_line = serial_stream.readline().decode("utf-8")
                print(b_line, end='')
                box_line = b_line.strip()
                box = box_line[box_line.find('Box'):]
                if box == -1:
                    break
                box = box[5:box.find(']')].split()
                score_line = box_line[box_line.find('score'):]
                score_line = score_line[7:score_line.find(']')].split()
                for i in range(len(box) - 1):
                    box[i] = box[i][:-1]
                if len(box) == 4:
                    boxes.append([float(i) for i in box])
                    scores.append([float(i) for i in score_line])
            boxes = np.array(boxes)
            return boxes, scores, count



def parser_input():
    list_dev = 0
    com_port = "COM4"
    baudrate = 115200
    file_name = 'uart_recv.raw'
    show_img = 0
    draw_rec = 0

    try:
        options, args = getopt.getopt(sys.argv[1:], "hlc:b:f:rs")
    except:
        sys.exit(0)

    for name, value in options:
        if name in "-h":
            print("-l\tlist COM ports")
            print("-c\tSelect COM")
            print("-b\tSelect Baudrate")
            print("-f\tSave file name")
            print("-s\tShow image")
            print("-r\tDraw rec")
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
        if name in "-r":
            draw_rec = 1

    if list_dev == 0:
        if com_port == '':
            print("ERROR: Wrong COM port")
            sys.exit(-1)
        if baudrate == 0:
            print("ERROR: Wrong baudrate")
            sys.exit(-1)

    return list_dev, com_port, baudrate, file_name, show_img, draw_rec


def tag_image(file_name, show_img, sp, format, draw):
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
                if show_img == 1 and draw == 0:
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


def draw_detections(image, boxes, scores, count):
    """ Draws detections in an image.

    # Arguments
        image           : The image to draw on.
        boxes           : A [N, 4] matrix (x1, y1, x2, y2).
        scores          : A list of N classification scores.  Used as label
    """
    i = 0
    if count != 0:
        i_box = [boxes[0]]
        i_score = [scores[0]]
        i_box = np.array(i_box)
        i_score = np.array(i_score)
    while count != 0:
        i_box[0] = boxes[i]
        i_score[0] = scores[i]
        for box, score in zip(i_box.astype(int), i_score):
            rectangle(image,
                      (box[0], box[1]),
                      (box[2], box[3]),
                      (255, 0, 0),
                      1, LINE_AA)
            putText(image, f'{score[0]:.3f}',
                    (box[0] + 7, box[1] - 5),
                    FONT_HERSHEY_PLAIN, 1,
                    (255, 0, 0), 1)
        count -= 1
        i += 1


def visualize_output(boxes, scores, count, image_path):
    plt.clf()
    image_path = image_path + ".tif"
    c_img = np.array(Image.open(image_path))
    scores = np.array(scores)
    draw_detections(c_img, boxes, scores, count)
    plt.imshow(c_img, cmap='gray')
    plt.title('KSPD post-processing visualization')
    plt.axis('off')
    plt.show()
    plt.pause(0.1)




#-------------------------------------------------------------------------------------------

list_dev1, com_port, baudrate, file_name, show_img, draw_rec = parser_input()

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
    sp = ComPort(vid=0xCAFE, pid=0x4002)  # friendly name as shown in device manager
    #sp.open()

    #if sp.is_open == false:
    #    print("SUKA")
    #    sys.exit(-1)
    #else:
    #    print("Com port is open")


    #sp = serial.Serial(com_port, baudrate, timeout=10)
except:
    print("Error: Open port failure")
    sys.exit(-1)


plt.ion()

print("Serial Opened", com_port, baudrate, "bps")

magic = ''
pattern_start = 0

try:
    while True:
        raw_data = sp.read(1)
        val = int.from_bytes(raw_data, "big")
#        if val >= 32 and val <= 126:
#            print(chr(val), end='', file=sys.stdout, flush=True)
#        if val == 10:
#            print("")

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
                    if magic == tag_name_1:
                        tag_image(file_name, show_img, sp, UINT8, draw_rec)
                        print("Finished!\n\n\n")
                        if draw_rec == 1:
                            boxes, scores = detections(sp)
                            visualize_output(boxes, scores, file_name)
                    elif magic == tag_name_int8:
                        tag_image(file_name, show_img, sp, UINT8, draw_rec)
                        print("Finished!\n\n\n")
                        if draw_rec == 1:
                            boxes, scores, count = detections(sp)
                            visualize_output(boxes, scores, count, file_name)
                    else:
                        print("No service find")
                    pattern_start = 0
                    magic = ''

                else:
                    pattern_start = 2

except KeyboardInterrupt:
    print("Key Break")
print("\nExit..")
sp.close()
