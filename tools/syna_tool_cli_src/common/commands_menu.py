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

''' This file contains the menu options for the commands that can be executed on the firmware and rom.'''

from common.config import config_manager

# ==================== FW MENU OPTIONS ==================== #
fw_memory_options = [
    '---------------------------MEMORY---------------------------',
    'rd                         <addr>[len]',
    'wr                         <addr><word32>|[<inputFile>]',
]

fw_flash_options = [
    '---------------------------FLASH---------------------------',
    'fwUpdate                   <binary file>',
    'fwUpdateInstall            [reboot] Install the FW update {0-No reboot 1-Reboot}',
    'flashBurn                  <binary file>[sector addr offset]',
    'flashReadId                Display the flash type',
]

fw_gpio_options = [
    '---------------------------GPIO---------------------------',
    'gpioConfig                 <gpio num><gpio dir{0-in 1-0ut}><pull state{0-p_dn 1-p_up 0xFF-p_none>}',
    'gpioToggle                 <gpio num>[repeat num]',
    'getPinMux                  <pin num in chip> get all pins mux options',
]

fw_i2s_options = [
    '---------------------------Audio----------------------------',
    'configI2s                  <mode{I2s=0}><role{slave=0, master=1}><chNum><bitsNum><sampleRate>',
    'recordAudio                Record the I2S signal',
    'recordAudioStream          <time in sec> Stream Audio via USB',
]

fw_general_options = [
    '---------------------------GENERAL---------------------------',
    'ver                        Read Host API version',
    # 'swReset                    Software reset', TBD when implemented by B0
]

fw_flash_advance_options = [
    'flashSectorErase           <sector address>[<Num of sectors>]',
    'flashReadPage              <page address>',
    'flashWrite                 <address offset><byte stream> e.g. flashWrite 0x04 0x55 0xAA...',
]

fw_i2s_advance_options = [
    'toggleMute                 <direction{RX=0, TX=1}>',
    'getI2sStatus               Get I2S State',
    'playback                   playback recorded signal',
    'sineTest                   Initiate a Sine transmission',
]

fw_general_advance_options = [
    'SetReadTimeout             <timeout in sec>',
    '',
    'BuildCmd creates host API command, ',
    'to enforce payload type use H/I/Q to create w16/w32/w64 respectively ',
    'e.g. buildcmd 0 0 1 3 I 0x30 0x44 H 0x55 Q 0x6677889955443322',
    'buildCmd                   <ack><no resp><service ID><opcode>[payload]',
]

fw_base_options = [
    'help                       Print this menu',
    'exit'
]

# ==================== ROM MENU OPTIONS ==================== #

rom_memory_options = [
]

rom_flash_options = [
                '---------------------------FLASH---------------------------',
                'flashBurn                  <binary file>[sector addr offset]',
                'flashReadId                Display the flash type',
                'altSpk                     [binary file]',
                'altBootLoader              [binary file]',
]

rom_image_options = [
                '---------------------------IMAGE---------------------------',
                'loadImage                  <binary file>',
                'loadBootLoader             Load bootloader using the same ROM transport and speed',
]

rom_general_options = [
                '---------------------------GENERAL---------------------------',
                'ver                        read rom version',
]

rom_flash_advanced_options = [
    'flashSectorErase           <sector addr offset>[<Num of sectors>]',
    'flashChipErase             Erase the entire flash memory',
    'flashRead                  <flash addr offset><num Bytes>',
    'flashWrite                 <flash addr offset><input bytes>[<inputFile>]',
]

rom_general_advanced_options = [
    'SetReadTimeout             <timeout in sec>',
    'rawCommand                 <cmd>[recv length] e.g. 0x5b5a330a 8',
]

rom_base_options = [
    'help                       print this menu',
    'exit'
]

rom_image_advanced_options = [
    'runLoadedImage             <Address>',
    'runBootLoader              <Address>',
]