import time
import math
import pickle
from serial import SerialException
from colorama import Fore
from transports import *
from common.util import *
from common.config import *
from common.exceptions import * 
from common.common_classes import *
from services.commonServices import *
from transports.uart import *
from services.Rom.romCommands import *
from common.flashIDsDB import *

# Service - business logic of command execution according to protocol and command type. all decisions are here.
# business logic of communicating with specific SoC model should be implemented in service layer
# Service will instantiate Device Interface and use it to process the workflow logic.

# Device interface(transport) - low level comm implementation, can be reused for other SoCs. 
#                               no specific implementation for any SoC. SoC - agnostic!!!


class SabreRomService(ServiceInterface):
    '''Service class for ROM operations'''
    FlashInitialized = False

    def __init__(self, transport: TransportInterface):
        '''Initialize the ROM service with the transport interface'''
        self.spkImage = None
        self.bootLoaderImage = None
        if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
            if config_manager.get_config('ROM_KEY') is True:
                self.spkImage = './bin/spk_apbl_bin/B0/RomKey/0_spk_rc3_0_nosecure_romk_dbg_0605_host_secured.bin'
                self.bootLoaderImage = './bin/spk_apbl_bin/B0/RomKey/1_sr100_b0_bootloader_ver_0x012F_ASIC_host.bin'
            else:
                self.spkImage = './bin/spk_apbl_bin/B0/Devkey/0_spk_rc3_host_devkey.bin'
                self.bootLoaderImage = './bin/spk_apbl_bin/B0/Devkey/1_sr100_b0_bootloader_ver_0x012F_ASIC_host_devkey.bin'                                                                     
        super().__init__(serviceType=ServiceType.ROM)
        self.transport = transport

    def setTimeout(self, timeout):
        self.transport.set_timeout(timeout)

    def make_sw_reset(self):
        # set the jump address to Boot ROM 041B entry point
        self.dispatchCommand(rom_writeWordToMemory(0x3001ffec, 0x110018d5))
        # write the SW Reset cmd
        self.dispatchCommand(rom_writeWordToMemory(0x58130600, 1))

    def save_to_file(self, filename='config.pkl'):
        try:
            with open(filename, 'wb') as file:
                data_to_save = {
                    'spkImage': self.spkImage,
                    'bootLoaderImage': self.bootLoaderImage
                }
                pickle.dump(data_to_save, file)
                print(Fore.GREEN + "Configuration saved successfully." + Style.RESET_ALL)
        except Exception as e:
            print(Fore.RED + f"Failed to save configuration: {e}" + Style.RESET_ALL)
            return False
        return True

    def load_from_file(self, filename='config.pkl'):
        try:
            with open(filename, 'rb') as file:
                # Check if file is empty
                if file.peek(1):  # Peek if there is at least one byte in the file
                    data = pickle.load(file)
                    # Check for the presence of each key individually and load if available
                    if 'spkImage' in data:
                        self.spkImage = data['spkImage']
                        print(Fore.GREEN + 'Loaded SPK image.' + Style.RESET_ALL)
                    if 'bootLoaderImage' in data:
                        self.bootLoaderImage = data['bootLoaderImage']
                        print(Fore.GREEN + 'Loaded Bootloader image.' + Style.RESET_ALL)

                    if not self.spkImage and not self.bootLoaderImage:
                        print(Fore.RED + 'ERROR: No valid data found in file.' + Style.RESET_ALL)
                else:
                    print(Fore.RED + 'ERROR: File empty, retry' + Style.RESET_ALL)

        except FileNotFoundError:
            print(Fore.YELLOW + 'INFO: Using default spk and bootloader images' + Style.RESET_ALL)
        except pickle.UnpicklingError:
            print(Fore.RED + 'ERROR: Corrupted file or unpickling error' + Style.RESET_ALL)
        except Exception as e:
            print(Fore.RED + f'ERROR: An unexpected error occurred: {str(e)}' + Style.RESET_ALL)
            if not self.spkImage and not self.bootLoaderImage:
                print(Fore.RED + 'ERROR: No valid data found in file.' + Style.RESET_ALL)
            else:
                print(Fore.RED + 'ERROR: File empty, retry' + Style.RESET_ALL)

        except FileNotFoundError:
            print(Fore.YELLOW + 'INFO: File not found. Using default spk and bootloader images' + Style.RESET_ALL)
        except pickle.UnpicklingError:
            print(Fore.RED + 'ERROR: Corrupted file or unpickling error' + Style.RESET_ALL)
        except Exception as e:
            print(Fore.RED + f'ERROR: An unexpected error occurred: {str(e)}' + Style.RESET_ALL)

    # TODO: this function return int, bytearray or None. It should return only one type
    def dispatchCommand(self, cmd: RomCommand, printRead=True):
        value = 0
        wordPad = b'\x00\x00\x00\x00'
        data = []
        try:
            # code for semaphore between command and console
            # self.transport.setTimeout(0)
            # with uart_lock:
            if (config_manager.get_config('B0PROTOCOL') or
                    config_manager.get_config('C0PROTOCOL') or
                    config_manager.get_config('TAHITIPROTOCOL') is True):

                if config_manager.get_config('TAHITIPROTOCOL') is True:
                    if cmd.payload[2] == CMD_READ_VERSION:
                        cmd.payload[2] = TAHITI_CMD_READ_VERSION

                # add service id and switch between the bytes to accommodate new protocol
                cmd.payload[3] = cmd.payload[2]
                cmd.payload[2] = SERVICE_ID_B0

                # Get data for write commands (only commands that need data)
                if cmd.funcIdx[0] == FUNC_ERASE_SECTOR or cmd.funcIdx[0] == FUNC_PAGE_PROGRAM or cmd.funcIdx[0] == FUNC_READ_JEDEC_ID:
                    data = cmd.payload[len(cmd.payload)-4:]

                cmd.payload = cmd.payload if len(data) == 0 else cmd.payload[:-len(data)]
                if (cmd.funcIdx[0] == FUNC_ERASE_SECTOR or cmd.funcIdx[0] == FUNC_READ_PAGE or
                        cmd.funcIdx[0] == CMD_FLASH_SERVICE):
                    cmd.payload = cmd.payload[:4] + wordPad + cmd.payload[4:]
                padding_Len = PAYLOAD_LEN_B0 - len(cmd.payload)
                if cmd.funcIdx[0] == FUNC_ERASE_SECTOR:
                    cmd.payload = cmd.payload[:16] + bytearray([0x00]*16) + cmd.payload[16:]

                else:
                    # Bypass protocol mistake in B0 protocol
                    if (cmd.funcIdx[0] != CMD_READ_VERSION or config_manager.get_config('C0PROTOCOL') or
                            config_manager.get_config('TAHITIPROTOCOL') is True):
                        cmd.payload.extend([0x00] * padding_Len)
                if (cmd.funcIdx[0] == FUNC_PAGE_PROGRAM or cmd.funcIdx[0] == FUNC_READ_JEDEC_ID or
                        cmd.funcIdx[0] == FUNC_ERASE_SECTOR):
                    cmd.payload.extend(data)
                    #print(''.join('{:02x}'.format(x) for x in cmd.payload))

            self.transport.write(cmd.payload)
            if config_manager.get_config('TAHITIPROTOCOL') is True:
                # this delay because of slow response from TL ROM on FPGA
                time.sleep(0.2)

            opcodeHeader_L = cmd.payload[0]
            opcodeHeader_H = cmd.payload[1]
            if opcodeHeader_H != 0x5A or opcodeHeader_L != 0x5B:
                print(Fore.YELLOW + 'Protocol error'+Style.RESET_ALL)
            if printRead is True:
                if config_manager.get_config('DEVELOPER_MODE') is True:
                    print('TX:', ' '.join('{:02x}'.format(x) for x in cmd.payload))

            if not cmd.response:
                return None
            if self.transport.transportType == TransportType.I2C:
                if cmd.payload[2:5] == b'\x0e\x00\x01':
                    # Timeout for Erase, otherwise bootloader will be stuck in clock stretching
                    time.sleep(0.15)
                else:
                    time.sleep(0.05)
            else:  # UART/ SPI
                time.sleep(0.01)

            # wait for magic byte
            try:
                data = self.transport.read(8)
                if config_manager.get_config('DEVELOPER_MODE') is True:
                    print('RX:', ' '.join('{:02x}'.format(x) for x in data))
                if len(data) == 8:
                    (opcodeHeader, serviceid, opcodeNum, value) = struct.unpack('<HBBL', data)
                    if printRead is True:
                        hex_string = format(value, '08x')  # Convert to hexadecimal string with 8 characters
                        hex_string_with_zeros = '0x'+hex_string.zfill(8)  # Add leading zeros if necessary
                        print('<< value  =', hex_string_with_zeros)
                        if opcodeNum == CMD_FLASH_SERVICE:
                            opcode = cmd.payload[8]
                            print(Fore.LIGHTYELLOW_EX + 'Command', flash_operations[opcode],
                                  'successfully acknowledged' + Style.RESET_ALL)
                        else:
                            try:
                                service = services_dict[opcodeNum]
                            except KeyError:
                                service = str(opcodeNum)

                            print(Fore.LIGHTYELLOW_EX + 'Command', service,
                                  'successfully acknowledged' + Style.RESET_ALL)
                else:
                    print(Fore.RED + 'No response arrived ' + Style.RESET_ALL)

            except (OSError, serial.SerialException):
                print('serial exception')

        except Exception as ex:
            print(Fore.RED + f'dispatch {cmd.commandName} \nfailed', str(ex) + Style.RESET_ALL)
        
        try:
            # TODO: why returning is done in except block?
            return value
        except Exception as ex:
            print(f'cannot get response for {cmd.commandName}', ex)
        if config_manager.get_config('TRANSPORT_SIMULATION') is True:
            data = [0x12, 0x34, 0x56, 0x78]
            print('<< data =', hex(int.from_bytes(data, byteorder='little')))
        return data

    def check_xfer(self, cmd, printRead=True):
        resp = self.dispatchCommand(cmd, printRead)
        if not config_manager.get_config('TRANSPORT_SIMULATION'):
            if resp is None:
                raise ResponseError()

    def loadImage(self, image_file):
        cnt = 0
        maxCount = 100
        TL_BETWEEN_WRITE_DELAY = 0.05
        TL_ROM_DATACHUNK_SIZE = 32
        TL_ROM_DATACHUNK_SIZE_I2C = 32
        TL_ROM_DATACHUNK_SIZE_SPI = 32
        TL_ROM_DATACHUNK_SIZE_UART = 32
        TL_ROM_DATACHUNK_SIZE_USB = 32
        
        if config_manager.get_config('TAHITIPROTOCOL') is True:
            if self.transport.transportType == TransportType.SPI:
                TL_ROM_DATACHUNK_SIZE = TL_ROM_DATACHUNK_SIZE_SPI
            elif self.transport.transportType == TransportType.I2C:
                TL_ROM_DATACHUNK_SIZE = TL_ROM_DATACHUNK_SIZE_I2C
            elif self.transport.transportType == TransportType.UART:
                TL_ROM_DATACHUNK_SIZE = TL_ROM_DATACHUNK_SIZE_UART
            elif self.transport.transportType == TransportType.USB_CDC:
                TL_ROM_DATACHUNK_SIZE = TL_ROM_DATACHUNK_SIZE_USB
        
        chunkNum = 100

        BYTES_IN_WORD = 4
        HEADER_SIZE = 32
        SPK_IMAGE = 0x11
        XIP_IMAGE = 0x12
        NON_XIP_IMAGE = 0x13
        BOOT_LOADER_RUN = 0x0C
        BOOT_LOADER_RUN_NO_RESP = 0x0D

        selectedDevice = transport_to_device.get(self.transport.transportType, None)
        baud = config_manager.get_config('TRANSPORT_BAUDRATE')
        if baud == 0:
            baud = DEFAULT_BAUD_RATE

        if image_file is not None:
            try:
                with open(image_file, 'rb') as f:
                    data = f.read()
                    bytes_in_one_percent = len(data) // 100

                    if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
                        # In B0 protocol, the image contains multiple images and the module should read the status at
                        # the end of each image, thus it needs to be divided into chunks
                        dataLength = len(data)
                        dataPtr = 0
                        status = b'\x00\x00\x00\x00\x00\x00\x00\x00'  # Initialize status
                        TotalImage = 100  # Initialize TotalImage to protect against no header image
                        while dataLength >= HEADER_SIZE:
                            header = data[dataPtr:dataPtr + HEADER_SIZE]
                            if header[0] != 0x5B or header[1] != 0x5A:
                                print(Fore.RED + 'Invalid image header in file:', image_file  + Style.RESET_ALL)
                                return False
                            imageType = header[3]
                            if imageType > NON_XIP_IMAGE:
                                print(Fore.RED + 'Invalid image type' + Style.RESET_ALL)
                                return False
                            if imageType >= SPK_IMAGE:
                                imageHeaderSizeBytes = header[8:12]
                                imageHeaderSize = (struct.unpack('<I', bytes(imageHeaderSizeBytes))[0])*BYTES_IN_WORD
                                imageSizeBytes = header[12:16]
                                if imageType != SPK_IMAGE:
                                    imageSize = (struct.unpack('<I', bytes(imageSizeBytes))[0])*BYTES_IN_WORD
                            # print(imageSize)
                            if imageType == BOOT_LOADER_RUN or imageType == BOOT_LOADER_RUN_NO_RESP:  # Bootloader run image
                                dataChunk = data[dataPtr:dataPtr+HEADER_SIZE]
                                dataPtr += HEADER_SIZE
                                dataLength -= HEADER_SIZE
                                if config_manager.get_config('TRANSPORT_SIMULATION') is False:
                                    self.transport.write(dataChunk)
                                    time.sleep(APBL_ACK_TIMEOUT) # Delay for ACK
                                    if imageType == BOOT_LOADER_RUN:
                                        status = self.transport.read(8)
                            else:
                                if imageType == SPK_IMAGE:  # SPK image (for BCM)
                                    TotalImage = imageHeaderSize + HEADER_SIZE
                                    version, versionPrint = self.readRomVersion(False)
                                    if version == ROM_VERSION_B0_RD or config_manager.get_config('C0PROTOCOL') is True:
                                        print('\nLoading secure image, Size:', TotalImage)
                                    else:
                                        # SPK element download restriction information
                                        print(
                                            Fore.YELLOW + f'INFO: Using flash services has automatically switched to'
                                                          f' bootloader mode version {versionPrint}\n'
                                                          f'INFO: The current image requires ROM mode for security '
                                                          f'reasons.\n' f'{ACTION_REQUIRED}: Please restart the board '
                                                          f'to return to ROM mode.' + Style.RESET_ALL)
                                        return False
                                    
                                if imageType == XIP_IMAGE:  # XIP image
                                    TotalImage = imageHeaderSize + imageSize + HEADER_SIZE
                                    print(f'\nLoading image, Size:{TotalImage} Bytes')
                                if imageType == NON_XIP_IMAGE:  # Non XIP image
                                    TotalImage = imageHeaderSize + imageSize + HEADER_SIZE
                                    print(f'\nLoading image, Size:{TotalImage} Bytes')
                                cnt = 0

                                if config_manager.get_config('TAHITIPROTOCOL') is True:
                                    TotalImage = len(data)

                                alignedImageSize = math.floor(TotalImage / chunkNum)
                                enumerated_chunks = enumerate(divide_chunks(data[dataPtr:dataPtr+TotalImage],
                                                                           alignedImageSize), start=0 // alignedImageSize)

                                for block, dataChunk in enumerated_chunks:
                                    if cnt < maxCount:  # Verify that percentage will not increase 100%
                                        cnt += 1
                                    print('\rLoad image', cnt, '%', end='')
                                    if config_manager.get_config('TRANSPORT_SIMULATION') is False:
                                        self.transport.write(dataChunk)
                                    else:
                                        print(''.join('{:02x}'.format(x) for x in dataChunk))
                                if config_manager.get_config('TRANSPORT_SIMULATION') is False:
                                    if imageType != BOOT_LOADER_RUN_NO_RESP:  # Bootloader run image without response
                                        if self.transport.get_transport_name() != 'uart':
                                            # Delay depend on image size for secure images
                                            sleepTime = TotalImage/1000000 + BCM_PROCESS_TIME_ADJUSTMENT
                                            if config_manager.get_config('ADVANCE') is True:
                                                print('\n', sleepTime*1000, 'mSec delay')
                                            time.sleep(sleepTime)
                                        status = self.transport.read(8)
                                    else:
                                        status = b'\x00\x00\x00\x00\x00\x00\x00\x00'
                                else:
                                    status = b'\x00\x00\x00\x00\x00\x00\x00\x00'
                                if status[4:8] != CMD_SUCCESS:
                                    printedStatus = ' '.join("{:02x}".format(x) for x in status[4:8])
                                    print(Fore.RED + '\nFail loading image, status=', printedStatus + Style.RESET_ALL)
                                    print(Fore.YELLOW + 'Probably the chip uses rom key run with --rom_key' + Style.RESET_ALL)
                                    return False

                                dataLength -= TotalImage
                                dataPtr += TotalImage
                        return status[4:8]
                    else:  # tahiti protocol
                        if config_manager.get_config('TAHITIPROTOCOL') is False:
                            genericSetVal = selectedDevice.value << 24 | baud
                            print('writing GLOBAL_CFG_SW_GENERIC0', hex(genericSetVal))
                            self.dispatchCommand(rom_writeWordToMemory(GLOBAL_CFG_SW_GENERIC0, genericSetVal))
                            self.dispatchCommand(resetChecksum(), False)

                        bytes_written = 0
                        for block, dataChunk in enumerate(divide_chunks(data, TL_ROM_DATACHUNK_SIZE)):
                            bytes_written += TL_ROM_DATACHUNK_SIZE
                            percents_written = bytes_written // bytes_in_one_percent
                            # Ensure the percentage does not exceed 100%
                            percents_written = percents_written if percents_written <= 100 else 100
                            print('\rLoad image', image_file, percents_written, '%', end='')

                            if config_manager.get_config('TRANSPORT_SIMULATION') is True:
                                print(''.join('{:02x}'.format(x) for x in dataChunk))
                                continue

                            self.transport.write(dataChunk)
                            if config_manager.get_config('TAHITIPROTOCOL') is True:
                                time.sleep(TL_BETWEEN_WRITE_DELAY)
                        
                        if config_manager.get_config('TAHITIPROTOCOL') is True:
                            # Since Bootloader is running, the response is not expected
                            status = b'\x00\x00\x00\x00\x00\x00\x00\x00'
                            if status[4:8] == CMD_SUCCESS:
                                print(Fore.LIGHTYELLOW_EX + '\nImage loaded successfully'+Style.RESET_ALL)
                                return True
                            else:
                                print(Fore.RED + '\nFail Image loading'+Style.RESET_ALL)
                                return False
                        else:
                            return True
            except Exception as ex:
                print(Fore.RED + '\n' + Style.RESET_ALL, ex)
                return False

    def rawCommand(self, cmd, resLength):
        byte_list = None
        if resLength >= 2:
            resLength = cmd[1]
        else:
            resLength = 0
        if type(cmd[0]) is int:
            if cmd[0] <= 0xFFFFFFFF:
                byte_list = struct.pack('>I', cmd[0])
            elif cmd[0] <= 0xFFFFFFFFFFFFFFFF:
                byte_list = struct.pack('>Q', cmd[0])
            else:
                byte_len = int((len(str(hex(cmd[0])))-2)/2)
                byte_list = int.to_bytes(cmd[0], byte_len, byteorder='big', signed=False)
            self.transport.write(byte_list)
            time.sleep(0.01)
            if resLength > 0:
                result = self.transport.read(resLength)
                print('<< value  = ', end='')
                print(''.join('{:02x}'.format(x) for x in result))
        else:
            print(Fore.YELLOW + 'Input value must be number (use 0x for hex numbers)' + Style.RESET_ALL)

    def readRomVersion(self, printRead=True):
        version = (self.dispatchCommand(readBootRomVersion(), printRead))
        if config_manager.get_config('TRANSPORT_SIMULATION') is False:
            if version != 0:
                length = math.ceil(math.log(version, 256))
            else:
                length = 1
            version = int.to_bytes(version, length=length, byteorder='big', signed=False)
            versionPrint = ''.join('{:02x}'.format(x) for x in version)
        else:
            version = ROM_VERSION_B0_RD
            versionPrint = ''.join('{:02x}'.format(x) for x in version)
        return version, versionPrint

    def flashInit(self):
        version, versionPrint = self.readRomVersion(False)
        if self.FlashInitialized is False:
            if config_manager.get_config('B0PROTOCOL') is True or config_manager.get_config('C0PROTOCOL') is True:
                if version == ROM_VERSION_B0_RD or config_manager.get_config('C0PROTOCOL') is True:
                    self.load_from_file()
                    status = self.loadImage(self.spkImage)
                    if status == CMD_SUCCESS:
                        print(Fore.LIGHTYELLOW_EX + '\nsuccessfully load security image' + Style.RESET_ALL)
                    else:
                        print(Fore.RED, '\nFail to load security image', self.spkImage, Style.RESET_ALL)
                        return status
                    status = self.loadImage(self.bootLoaderImage)
                    if status is not False:
                        if status == CMD_SUCCESS:
                            version, versionPrint = self.readRomVersion(False)
                            print(Fore.LIGHTYELLOW_EX + '\nsuccessfully load bootloader image ver:',
                                  versionPrint + Style.RESET_ALL)
                        else:
                            print(Fore.RED, '\nFail to load bootloader image', self.bootLoaderImage, Style.RESET_ALL)
                            return status
                    else:
                        print(Fore.RED, '\nFail to load bootloader image', self.bootLoaderImage, Style.RESET_ALL)
                        return status
                else:
                    print('Bootloader is already loaded version:', versionPrint)
        self.dispatchCommand(flashCommandInit(0, 0, 0, 0), False)
        return True

    def readFlash(self, addrOffset, bytesNum, commonService):
        rawSize = 16
        headerSize = 4
        self.flashInit()
        time.sleep(0.15)
        self.dispatchCommand(FlashCommandReadPage(addrOffset, bytesNum, 0, 0))
        time.sleep(0.15)
        if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
            data = self.transport.read(bytesNum+headerSize)
            for i in range(headerSize, len(data), rawSize):
                chunk = data[i:i + rawSize]
                print(' '.join('{:02x}'.format(x) for x in chunk))
            if config_manager.get_config('DEVELOPER_MODE') is True:
                print('RX:', hex(int.from_bytes(data, byteorder='little')))
#            print('<< data =', hex(int.from_bytes(data, byteorder='little')))
        else:
            commonService.read(BUFFER_ADDRESS, math.ceil(bytesNum / 4))

    def writePage(self, addrOffset, bytesNum, byteArray, printRead=True, duringProgramming=False):
        if bytesNum % 4 != 0:
            print('ERROR: writePage: bytesNum must be multiple of 4')
            return False
        if duringProgramming is False:
            self.flashInit()
        if config_manager.get_config('B0PROTOCOL') is False and config_manager.get_config('C0PROTOCOL') is False:
            self.dispatchCommand(rom_writeBlockToMemory(int(bytesNum / 4), BUFFER_ADDRESS, byteArray), printRead)
        self.dispatchCommand(FlashCommandWritePage(addrOffset, bytesNum, 0, 0), printRead)
        if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
            if config_manager.get_config('TRANSPORT_SIMULATION') is False:
                self.transport.write(byteArray)
            status = self.transport.read(8)  # Read the Status
            if status[4:8] != CMD_SUCCESS:
                print('ERROR: Fail to write to Flash, status=', status[4:8])
                return False
            else:
                if duringProgramming is False:
                    print('Flash write success')
                return True

    def eraseSector(self, SectorOffset):
        self.flashInit()
        self.dispatchCommand(FlashCommandEraseSector(SectorOffset, 0, 0, 0),True)

    def readFlashId(self) -> tuple:
        if self.flashInit() is True:
            flashId = self.dispatchCommand(FlashCommandReadId(0, 0, 0, 0), False)
            if flashId is not False:
                if flashId == 0:
                    print(Fore.RED + 'Cannot communicate with flash' + Style.RESET_ALL)
                    return False, False, False
                little_endian_bytes = flashId.to_bytes(4, byteorder='little')
                big_endian_bytes = int.from_bytes(little_endian_bytes, byteorder='big').to_bytes(4, byteorder='big')
                flashId = int.from_bytes(big_endian_bytes, byteorder='big')
                flashSize, flashType, flashId = flashLookup(flashId)
                
                print('\nFlashType: {}'.format(flashType))
                print('Flash size: {} MBit'.format(flashSize))
                return flashSize, flashType, flashId
            return False, False, False
        else:
            return False, False, False
