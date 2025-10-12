import os
import sys
import glob
import re
from enum import IntEnum
import struct
import argparse
import collections
import collections.abc
from colorama import Fore, Style

from common.config import SECTOR_SIZE, DEFAULT_BAUD_RATE, ROM_DEFAULT_BAUD_RATE, I2C_SPEED, CMD_SUCCESS

# To solve readline compatibility to python 3.10 and up this must come before import readline
collections.Callable = collections.abc.Callable
import readline


def get_current_synatoolkit_version():
    app_version = ''
    try:
        sys.path.append(os.path.join(os.getcwd(), '..', 'syna_gui', 'syna_main_gui_app'))
        from version import TOOLKIT_APP_VERSION
        app_version = TOOLKIT_APP_VERSION
        print('SynaTool CLI version:', app_version)
    except Exception as e:
        pass


def arrayPrint(array, respRequired=True):
    if array is not None and array is not False:
        if isinstance(array, (bytes, bytearray, list)):
            if array != CMD_SUCCESS and respRequired is True:
                hex_values = ' '.join(f'0x{byte:02X}' for byte in array)
                print(hex_values)
        else:
            print(Fore.RED + f'Invalid array type: {type(array)}' + Style.RESET_ALL)
    else:
        print(Fore.RED + 'No response arrived' + Style.RESET_ALL)

def image_bigger_than_flash(size_in_mega_bits, image_path) -> bool:
    '''Check if the image size is bigger than the flash size'''
    BYTES_IN_MEGA_BIT = 1024 * 128
    flash_size_in_bytes = size_in_mega_bits * BYTES_IN_MEGA_BIT
    if os.path.getsize(image_path) > flash_size_in_bytes:
        return True
    return False

def byte_array_to_dword(byte_array):
    '''Convert byte array to dword (4 bytes)'''
    if len(byte_array) != 4:
        print('byte_array must be of length 4')
        print(' '.join('{:02x}'.format(x) for x in byte_array))
        return 0
    return struct.unpack('<I', byte_array)[0]

def init_arg_parser() -> argparse.ArgumentParser:
    '''Initialize argument parser with all possible options'''

    usage_message = 'python synatool.py [-h] (--rom | --fw) [--uart | --spi | --i2c | --usb_cdc | --ft4222] ' \
                    '[--b0protocol --comport | --baudrate | --i2cspeed | --simulation | --advance | --developer] ' \
                    '[--hostapi04 --rom_key]\n'
    usage_message += ('usage example: python synatool.py --fw --uart --comport COM2 --baudrate 57600\n'
                      '               python synatool.py --rom --i2c --i2cspeed 400000\n')
    
    parser = argparse.ArgumentParser(exit_on_error=False, epilog='Thanks for using Syna Toolkit!', usage=usage_message)
    group = parser.add_mutually_exclusive_group(required=False)
    parser = argparse.ArgumentParser(exit_on_error=False, epilog='Thanks for using Syna Toolkit!', usage=usage_message)
    
    group = parser.add_mutually_exclusive_group(required=False)  
    group.add_argument('--rom', action='store_true', help='Run in ROM mode')
    group.add_argument('--fw', action='store_true', help='Run in Firmware (FW) mode', default=True)  # Default set to True

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--uart', action='store_true', help='Use UART transport (MUST specify COM port or device name --comport)', default=False)
    group.add_argument('--spi', action='store_true', help='Use SPI transport', default=False)
    group.add_argument('--i2c', action='store_true', help='Use I2C transport', default=False)
    group.add_argument('--usb_cdc', action='store_true', help='Use USB CDC transport', default=False)
    group.add_argument('--ft4222', action='store_true', help='Use ft4222 transport', default=False)
    
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--b0protocol', action='store_true', help='B0/C0/TL ROM protocol', default=False)

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--c0protocol', action='store_true', help='B0/C0/TL ROM protocol', default=False)

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--tahitiprotocol', action='store_true', help='B0/C0/TL ROM protocol', default=False)

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--simulation', action='store_true', help='Initialize SynaTool in simulation mode', default=False)
    
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--advance', action='store_true', help='Initialize SynaTool with advance support', default=False)
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--developer', action='store_true', help='Initialize SynaTool with development debug support', default=False)
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--rom_key', action='store_true', help='Use SPK and bootLoader with ROM key', default=False)
    group = parser.add_mutually_exclusive_group(required=False)

    group.add_argument('--hostapi04', action='store_true', help='Use latest host API protocol', default=False)

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--comport', help='COM port or device name (e.g., windows: COM5, linux: /dev/ttyUSB2)', type=str)
    
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--baudrate', help=f'BaudRate speed (FW default:{DEFAULT_BAUD_RATE}, ROM default:{ROM_DEFAULT_BAUD_RATE}', type=int)
    
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--channel', help='I2C or SPI channel ID (I2C default 1, SPI default is 0)', type=int, default=-1)

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('--i2cspeed', help=f'I2C speed (or --baudrate) (default:{I2C_SPEED})', type=int)

    return parser


def check_args_dependencies(args, parser: argparse.ArgumentParser) -> None:
    '''Check if the arguments are correctly specified'''
    if args.uart and not args.comport:
        parser.error("The --uart option requires --comport to be specified.")

# TODO: explain what this function does
def extract_bits(num, field_size, bit_width, bit_offset) -> str:
    '''Extract bits from a number or byte array'''
    if "bytearray" in str((type(num))):
        binary = ''.join(format(byte, '08b') for byte in num)
    else:
        binary = bin(num) 
    
    # remove first two characters
    binary = binary[2:]
    
    # add missed bits to according field size
    while len(binary) < int(field_size):
        binary = '0' + binary
    len_binary = len(binary)
    
    start = int(len_binary - bit_offset - bit_width)
    end = int(len_binary - bit_offset)

    return binary[start:end]


def register_value_parser(register_data_dict, dword: any, addr: any) -> None:
    '''Parse register value and print fields values '''
    if register_data_dict is None:
        return 
    
    for current_addr in register_data_dict:
        if hex(addr) == current_addr:
            # Check size field
            current_register = register_data_dict[current_addr]
            print(Fore.LIGHTYELLOW_EX + 'Module_name :           ', current_register["Module_name"])
            print('Register Name :         ', current_register["Register_name"])
            print('Register Description :  ', current_register["Description"])
            field_size = int(current_register["Size"])
            fields = current_register["Fields"]
            print('\n')
            for current_field in fields:
                current_bits_offset = int(current_field["Bit_Offset"])
                current_bits_width = int(current_field["Bit_Width"])

                # Parse 32 bit value
                field_value = extract_bits(dword, field_size, current_bits_width, current_bits_offset)
                if current_bits_width == 1:
                    print(f'Field_Name: {current_field["Field_Name"]:<30} '
                        f'bit  [{current_bits_offset}{"]":<5} \tvalue {hex(int(field_value, 2))}')
                else:
                    print(f'Field_Name: {current_field["Field_Name"]:<30} '
                        f'bits [{current_bits_offset+current_bits_width-1}:{current_bits_offset}{"]":<5} '
                        f'\tvalue {hex(int(field_value, 2))}')
            print('\n')


# IEEE CRC calculation
class CRC32:
    def __init__(self):
        self.crc32_table = self.generate_crc32_table()
        self.crc = 0xFFFFFFFF  # Initialize the CRC value

    @staticmethod
    def generate_crc32_table():
        table = [0] * 256
        for i in range(256):
            crc = i
            for _ in range(8):
                if crc & 1:
                    crc = (crc >> 1) ^ 0xEDB88320
                else:
                    crc >>= 1
            table[i] = crc
        return table

    def calculate_crc32(self, data):
        crc = 0xFFFFFFFF
        crc32_table = self.crc32_table
        xor_mask = 0xFFFFFFFF
        and_mask = 0xFF
        for byte in bytearray(data):
            crc = (crc >> 8) ^ crc32_table[(crc ^ byte) & and_mask]
        return crc ^ xor_mask

    def update_crc32(self, data):
        """
        Update the CRC with new data without reinitializing the CRC value.

        Args:
        data (bytes): The data to update the CRC with.
        """
        crc32_table = self.crc32_table
        and_mask = 0xFF
        for byte in bytearray(data):
            self.crc = (self.crc >> 8) ^ crc32_table[(self.crc ^ byte) & and_mask]

    def finalize_crc32(self):
        """
        Finalize the CRC calculation by applying the XOR mask.

        Returns:
        int: The final CRC32 value.
        """
        return self.crc ^ 0xFFFFFFFF


def bin_to_byte_array(buf) ->  bytes:
    return struct.pack(f"<{len(buf)}B", *buf)


def print_status(addr, offset, size, status, num=0, overwrite=False) -> None:
    '''Print status of the flash operation'''
    if size == 0:
        size = SECTOR_SIZE
    percent = round((addr-offset) / size * 100)
    if addr >= offset + size - SECTOR_SIZE:
        percent = 100
    if overwrite:
        print('\r                                                                            ', end='')
        print('\r[{:3d}%] @{:#010x} {} {}'.format(percent, addr, status, int(num)), end='')
    else:
        print('\n')
        print('\r[{:3d}%] @{:#010x} {} {}'.format(percent, addr, status, int(num)))


def divide_chunks(length, size):
    '''Yield successive n-sized chunks from length.'''
    for offset in range(0, len(length), size):
        yield length[offset:offset + size]


def remove_placeholders(option) -> str:
    ''' Remove <xxx> and [] placeholders and everything in between them '''
    option = re.sub('<.*?>', '', option)
    option = re.sub('\[.*?\]', '', option)
    option = re.sub('\|', '', option)
    return option


class Completer(object):
    '''Custom completer class for commands completion in the CLI'''
    def __init__(self, wordList):
        self.options = []
        self.input_text = wordList

    def complete(self, text, state, wordList):
        if text.startswith('-'):
            # Get a list of possible completions for the current input
            options = [word for word in wordList if word.startswith(text)]

            # If there are no more completions, return None
            if state >= len(options):
                return None

            # Otherwise, return the next completion
            return remove_placeholders(options[state])
        else:
            if state == 0:
                self.options = [word for word in wordList if word.startswith(text)]
                if os.path.isdir(text):
                    self.options = [file for file in os.listdir(text)]
                else:
                    self.options = [file for file in glob.glob(text + '*')]
            try:
                return remove_placeholders(self.options[state])
            except IndexError:
                return None
