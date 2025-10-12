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

import argparse
from PIL import Image

#python script_name.py input_image.png output_image.h image_array

import argparse
from PIL import Image

def save_image_as_c_header_8bit(input_image_path, output_header_path, array_name):
    try:
        image = Image.open(input_image_path)
    except IOError as e:
        print("Error opening the image:", e)
        return

    width, height = image.size
    pixel_data = list(image.getdata())

    with open(output_header_path, 'w') as f:
        f.write("#ifndef {}_H\n".format(array_name.upper()))
        f.write("#define {}_H\n".format(array_name.upper()))
        f.write("\n")
        f.write("#define IMAGE_WIDTH {}\n".format(width))
        f.write("#define IMAGE_HEIGHT {}\n".format(height))
        f.write("\n")
        f.write("const unsigned char {}[] = {{\n".format(array_name))
        for i, intensity in enumerate(pixel_data):
            if i % 16 == 0:
                f.write("    ")
            f.write("0x{:02X}".format(intensity))
            if i != len(pixel_data) - 1:
                f.write(",")
            if (i + 1) % 16 == 0 or i == len(pixel_data) - 1:
                f.write("\n")
        f.write("};\n")
        f.write("\n")
        f.write("#endif /* {}_H */\n".format(array_name.upper()))

    print("Image saved as C header array in", output_header_path)


def save_image_as_c_header_24bit(input_image_path, output_header_path, array_name):
    try:
        image = Image.open(input_image_path)
    except IOError as e:
        print("Error opening the image:", e)
        return

    width, height = image.size
    pixel_data = list(image.getdata())

    with open(output_header_path, 'w') as f:
        f.write("#ifndef {}_H\n".format(array_name.upper()))
        f.write("#define {}_H\n".format(array_name.upper()))
        f.write("\n")
        f.write("#define IMAGE_WIDTH {}\n".format(width))
        f.write("#define IMAGE_HEIGHT {}\n".format(height))
        f.write("\n")
        f.write("const unsigned char {}[] = {{\n".format(array_name))
        for i, pixel in enumerate(pixel_data):
            if i % 16 == 0:
                f.write("    ")
            f.write("0x{:02X}, ".format(pixel[0]))
            f.write("0x{:02X}, ".format(pixel[1]))
            f.write("0x{:02X}".format(pixel[2]))
            if i != len(pixel_data) - 1:
                f.write(",")
            if (i + 1) % 16 == 0 or i == len(pixel_data) - 1:
                f.write("\n")
        f.write("};\n")
        f.write("\n")
        f.write("#endif /* {}_H */\n".format(array_name.upper()))

    print("Image saved as C header array in", output_header_path)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Convert an image to a C header array.")
    parser.add_argument("input_image", help="Path to the input image")
    parser.add_argument("output_header", help="Path to the output C header file.")
    parser.add_argument("array_name", help="Name for the C array.")
    args = parser.parse_args()

    save_image_as_c_header_8bit(args.input_image, args.output_header, args.array_name)
