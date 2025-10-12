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
import serial
from time import perf_counter

def format_bytes(size):
   B = float(size)
   KB = float(1024)
   MB = float(KB ** 2) # 1,048,576
   if B < KB:
      return '{0} {1}'.format(B,'B')
   elif KB <= B < MB:
      return '{0:.2f} KB'.format(B/KB)
   else :
      return '{0:.2f} MB'.format(B/MB)

def main():
    if len(sys.argv) != 2:
        print("No port name specified")
        exit()
    num_of_buffers = 4096
    buffer_size = 256
    times = 16
    ser = serial.Serial(sys.argv[1])
    
    data = bytes()
    for i in range(num_of_buffers):
        data = data + bytes(range(256))

    print("Testing port", sys.argv[1])
    
    t_start = perf_counter()
    for i in range(times):
        ser.write(data)
    t_stop = perf_counter()
    
    print("Throughput:", format_bytes(num_of_buffers * buffer_size * times/ (t_stop - t_start)) + "/s")

if __name__ == "__main__":
    main()