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

import os
import sys
import ctypes


IS_WINDOWS_OS = True
if not sys.platform.startswith('win'):
    IS_WINDOWS_OS = False


class ConfigurationManager:
    '''Singleton class to manage global configuration settings'''
    _instance = None

    def __new__(cls):
        if cls._instance is None:
            cls._instance = super(ConfigurationManager, cls).__new__(cls)
            cls._instance._config_data = {
                'DEBUG_MODE': False,
                'ADVANCE': False,
                'DEVELOPER_MODE': False,
                'TRANSPORT_SIMULATION': False,
                'TRANSPORT_BAUDRATE': 0,
                'B0PROTOCOL': False,
                'C0PROTOCOL': False,
                'TAHITIPROTOCOL': False,
                'HOST_API_04': False,
                'ROM_KEY': False,
            }
        return cls._instance

    def get_config(self, key: str) -> bool:
        '''Get the value of a configuration setting'''
        return self._config_data.get(key)

    def set_config(self, key:str, value: bool):
        '''Set the value of a configuration setting'''
        self._config_data[key] = value


# Create a single instance of the ConfigurationManager
config_manager = ConfigurationManager()

# ==================================== CONSTANTS VARS ONLY ====================================

ACTION_REQUIRED = 'ACTION REQUIRED'

# transport consts
SYNC_LEN = 2
SYNC_BYTES = b'\x5b\x5a'

TIMEOUT_MS = 2000
POLLING_UART_READ_TIMEOUT = 1
DEFAULT_UART_READ_TIMEOUT = 3
EXTENDED_UART_READ_TIMEOUT = 15
DEVELOPER_UART_READ_TIMEOUT = 50000
DEFAULT_BAUD_RATE = 230400
ROM_DEFAULT_BAUD_RATE = 1000000
I2C_ADDRESS = 0x42
I2C_SPEED = 400000
FT4222_SLAVE_ADDRESS = 0x42
APBL_ACK_TIMEOUT = 0.1       # Delay for APBL to acknowledge the command
APBL_ACK_TIMEOUT_LONG = 0.5  # Delay for APBL to acknowledge the command in FPGA debug mode

SERVICE_ID_B0 = 0x33
PAYLOAD_LEN_B0 = 32

# BCM takes variable time to decrypt image depending on the image size but need extra for medium size images
BCM_PROCESS_TIME_ADJUSTMENT = 0.05  # Delay for BCM to process the command

SIMULATION_VERSION = b'\x11\x22\x33\x44'

ROM_VERSION_B0_RD  = b'\x5B\xB0\x01\x03'
ROM_VERSION_B0_WR  = b'\x5B\x5A\x33\x0A'

ROM_VERSION_C0_RD  = b'\x5B\xC0\x00\x02'
ROM_VERSION_C0_WR = (b'\x5B\x5A\x33\x0A\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00'
                     b'\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00')

ROM_VERSION_TAHITI_RD  = b'\x5B\x00\x00\x00'
ROM_VERSION_TAHITI_WR  = (b'\x5B\x5A\x33\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00'
                          b'\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00')
CMD_SUCCESS = b'\x00\x00\x00\x00'
FILE_MAGIC_NUMBER = 0x46696C65
IMAGE_HEADER_SIZE = 16
FILE_HEADER_SIZE = 12
CDC_COM1 = 1
CDC_COM0 = 0
# TARGET_VID = '06CB'
# TARGET_PID = '00BA'
TARGET_VID = 'CAFE'
TARGET_PID = '4002'

# Tahiti Lite USB CDC
TL_TARGET_VID = '06CB'
TL_TARGET_PID = '0066'

AXI_PADDING = 8  # 8 bytes padding for AXI bus communicate with xSPI bus
SECTOR_SIZE = 4 * 1024
BLOCK_SIZE = 32 * 1024
PAGE_SIZE = 256
WORD_SIZE = 4
BUFFER_ADDRESS = 0x30010100  # Address in SRAM to store the page burn bytes

GLOBAL_CFG_SW_GENERIC0 = 0x5813008C

AVAILIABLE_CHIPS = ['SR110 Rev. B']

def get_rom_version_command_bytes() -> bytes:
    '''Get the ROM version command bytes based on the protocol'''
    if config_manager.get_config('TAHITIPROTOCOL') is True:
        rom_version = ROM_VERSION_TAHITI_WR
    elif config_manager.get_config('B0PROTOCOL') is True:
        rom_version = ROM_VERSION_B0_WR
    else:
        rom_version = ROM_VERSION_C0_WR

    return rom_version

# C:\Windows\System32 and/or C:\Windows\SyWOW64
def is_ftd2xx_dll_installed():
    '''Check if the ftd2xx.dll is installed in the system'''
    try:
        # Try to load the DLL
        xoxo = ctypes.WinDLL(r"C:/Windows/System32/ftd2xx.dll")
    except OSError as e:
        try:
            xoxo = ctypes.WinDLL(r"C:/Windows/SyWOW64/ftd2xx.dll")
        except Exception as ee:
            # OSError is raised if the DLL cannot be found or loaded
            exe_path = sys.argv[0]
            exe_dir = os.path.dirname(os.path.abspath(exe_path))
            print("I2C initialization failed.ftd2xx.dll not found!\n Install FTDI drivers CDM212364_Setup.exe from " +
                  os.path.join(exe_dir, 'bin'))
            raise
