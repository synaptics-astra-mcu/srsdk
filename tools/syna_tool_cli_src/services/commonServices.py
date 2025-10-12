import math
import struct
import threading
from colorama import Fore
from common.util import *
from common.config import *
from common.exceptions import * 
from common.common_classes import *
from common.mongo_client import MongoDbClient
from transports.uart import *
from services.Rom.romCommands import *
from services.Fw.fwCommands import *
from common.flashIDsDB import *
from services.Rom.romService import *
from services.Fw.fwService import *


class SabreCommonService:
    '''This class is a common service class that is used by both the ROM and FW services.'''
    def __init__(self, transport: TransportInterface, service: ServiceInterface):
        '''Initializes the SabreCommonService class with the transport and service objects.'''
        self.transport = transport
        self.service = service
        self.register_data_dict = {}
        dBthread = threading.Thread(target=self.load_data_thread)
        dBthread.start()

    def load_data_thread(self):
        try:
            self.mongoClient = MongoDbClient()
            self.load_data_from_db()
        except Exception as e:
            # Handle the exception in the thread if needed
            pass

    def load_data_from_db(self, chip_type='SR100 Rev. A'):
        '''Loads the register data to dict from the mongo database based on the chip type.'''
        if self.mongoClient:
            self.register_data_dict = self.mongoClient.get_registers_info_dict(chip_type)
        else:
            self.register_data_dict = {}
        
    def read(self, addr, size):
        buf = bytearray()
        dword = 0
        if size == 1:

            if self.service.serviceType == ServiceType.FW:
                dword = self.service.dispatchCommand(FwReadWordFromMemoryCommand(addr))
                if dword is not False:
                    arrayPrint(dword)
                    dword = byte_array_to_dword(dword)
                else:
                    return dword
            if self.service.serviceType == ServiceType.ROM:
                dword = self.service.dispatchCommand(rom_readWordFromMemory(addr))

            # Check address that is not out of range, can be address from dictionary only
            if dword is not None:
                register_value_parser(self.register_data_dict, dword, addr)
            # In case of address is out of registers address the method returns dword
            return dword
        else:
            if not os.path.exists('./out'):
                os.makedirs('./out')
            with open('./out/readData.txt', 'w') as f:
                print(Fore.LIGHTYELLOW_EX + 'Address = {:#010x} size ={}'.format(addr, size)+Style.RESET_ALL)
                if size > 1:
                    f.write('Address='+hex(addr)+' Length='+str(size))
                    f.write('\n')
                for i in range(0, size, 1):
                    if self.service.serviceType == ServiceType.FW:
                        dword = self.service.dispatchCommand(FwReadWordFromMemoryCommand(addr + (i * WORD_SIZE)),
                                                             False)
                        dword = struct.unpack('<I', dword)[0]
                    if self.service.serviceType == ServiceType.ROM:
                        dword = self.service.dispatchCommand(rom_readWordFromMemory(addr + (i * WORD_SIZE)),
                                                             False)
                    if dword is not None:
                        buf.extend(struct.pack('<L', int(dword)))
                        if size > 1:
                            f.write(str('0x{0:08X}'.format(dword)) + ' ')
                        print('0x{0:08X}'.format(dword), ' ', end='')
                        if divmod(i + 1, 8)[1] == 0:
                            print('\n')
                            f.write('\n')
            print(Fore.GREEN + '\nThis dump can also be found in ./out/readData.txt\n' + Style.RESET_ALL)
            return bytes(buf)

    def write(self, addr=None, dword=None, file=None):
        bytes_array = []
        dwordBuf = []
        status = False
        if isinstance(addr, int):
            if addr <= 0xFFFFFFFF and dword <= 0xFFFFFFFF:
                if self.service.serviceType == ServiceType.FW:
                    status = self.service.dispatchCommand(FwWriteWordToMemoryCommand(addr, dword))
                if self.service.serviceType == ServiceType.ROM:
                    status = self.service.dispatchCommand(rom_writeWordToMemory(addr, dword))
                if status is True:
                    print(Fore.LIGHTYELLOW_EX + 'wrote:', 'to address:', hex(addr), 'value', hex(dword) +
                          Style.RESET_ALL)
            else:
                print(Fore.YELLOW + 'Argument out of range', 'address:', hex(addr), 'value', hex(dword) +
                      Style.RESET_ALL)
        else:
            if file is not None and dword is None:
                print(file)
                try:
                    with open(file) as f:
                        line = f.readline().strip()  # read the first line and remove newline character
                        tmp, size = line.split(' ')[0].split('=')[1], line.split(' ')[1].split('=')[1]
                        addr = int(tmp, 16)
                        print('Address = {:#010x} size ={}\n'.format(addr, size))
                        numbers = f.read().split()
                        for number in numbers:
                            integer = int(number, base=16)
                            byte_array = struct.pack('<L', integer)
                            bytes_array.append(byte_array)
                        buf = bytes().join(bytes_array)
                        pbytes = bin_to_byte_array(buf)

                        if self.service.serviceType == ServiceType.FW:
                            for i in range(0, len(numbers)*4, 4):
                                dword = (buf[i] << 24) | (buf[i + 1] << 16) | (buf[i + 2] << 8) | buf[i + 3]
                                dwordBuf.append(dword)
                            for number in dwordBuf:
                                self.service.dispatchCommand(FwWriteWordToMemoryCommand(addr, number),
                                                             False)
                                addr += WORD_SIZE
                        if self.service.serviceType == ServiceType.ROM:
                            self.service.dispatchCommand(rom_writeBlockToMemory(int(size), int(addr), pbytes))
                except Exception as e_x:
                    print(Fore.RED + str(e_x) + Style.RESET_ALL)
            else:
                print(Fore.RED + '\nMixed parameters, expected address + data or file name:', file + Style.RESET_ALL)

    def flashBurn(self, imageData, startSector=0):
        useBlock = False
        startTime = time.time()

        if self.service.serviceType == ServiceType.FW:
            pageWriteRetryCount = 0
            pageWriteMaxRetries = 5
            stat = FlashErrorCode.INIT_VAL
            crcCalculator = CRC32()

        #mute developer printing
        devStat = config_manager.get_config('DEVELOPER_MODE')
        config_manager.set_config('DEVELOPER_MODE', False)


        if startSector % SECTOR_SIZE != 0:
            print(Fore.RED + 'Sector offset need to be multiples of sector size:', str(SECTOR_SIZE) + Style.RESET_ALL)
            return
        
        flashSize, flashType, flashId = self.service.readFlashId()

        if flashId is False:
            print(Fore.RED + 'Flash burn cannot be completed' + Style.RESET_ALL)
            return

        if image_bigger_than_flash(flashSize, imageData):
            print(Fore.RED + f'Image size is bigger than flash size({flashSize}Mbit)' + Style.RESET_ALL)
            return

        if useBlock:
            blockSizeInPages = BLOCK_SIZE / PAGE_SIZE
        else:
            blockSizeInPages = SECTOR_SIZE / PAGE_SIZE
        blockSizeInBytes = int(blockSizeInPages * PAGE_SIZE)

        if imageData is not None:
            try:
                with (open(imageData.strip('""'), 'rb') as f):
                    # Skipping file header if exists
                    file_header = f.read(FILE_HEADER_SIZE)
                    magic, version, num_images = struct.unpack('<III', file_header)
                    if magic == FILE_MAGIC_NUMBER:
                        f.seek(FILE_HEADER_SIZE + IMAGE_HEADER_SIZE * num_images + WORD_SIZE)
                    else:
                        f.seek(0)  # Return to the beginning of the file
                    image = f.read()

                    # Attribute verification only for images that includes the attributes (startSector = 0)
                    if startSector == 0 and config_manager.get_config('TRANSPORT_SIMULATION') is False:
                        # Verify if file has attributes
                        Flag = image[:4][::-1]
                        expected_flags = [b'\x55\x00\xA0\x5B', b'\x55\x00\xB0\x5B']
                        if Flag not in expected_flags:
                            print(Fore.RED + '\nImage does not have attributes' + Style.RESET_ALL)
                            print(Fore.RED + 'Use image with attribute or burn to non 0 offset' + Style.RESET_ALL)
                            return False
                        if image[0x18] != 0x35 and image[0x18] != 0x00:
                            print(Fore.RED + '\n Unknown flash type, Flash attribute in image is:',
                                  hex(image[0x18]), Style.RESET_ALL)
                            return False
                        if (image[0x18] == 0x35 and flashId != FlashIds['GIGADEVICE_ID'] and
                                                    flashId != FlashIds['WINBOND_NEX_ID']):
                            print(Fore.RED + '\nImage is compiled to GD flash ID is:', hex(flashId), Style.RESET_ALL)
                            return False
                        if image[0x18] == 0 and flashId != FlashIds['MACRONIX_ID']:
                            print(Fore.RED + '\nImage compiled to Macronix, Device flash ID is:', hex(flashId),
                                  Style.RESET_ALL)
                            return False

            except OSError as ex:
                print(Fore.RED + '\n', str(ex) + Style.RESET_ALL)
                return

            imageArray = bytearray(image)
            imageSize = len(imageArray)
            padding = (AXI_PADDING - (imageSize % AXI_PADDING)) % AXI_PADDING
            if padding:
                padding_bytes = bytes([0xFF] * padding)
                imageArray.extend(padding_bytes)
                imageSize += padding
            alignedImageSize = math.floor(imageSize / SECTOR_SIZE) * SECTOR_SIZE

            print('Start flash burning:', imageData)
            if self.service.serviceType == ServiceType.FW:
                status = self.service.check_xfer(FlashCommandStart(), False)
                if handle_flash_error_codes(status) is False:
                    return False

            enumerated_chunks = enumerate(divide_chunks(imageArray, blockSizeInBytes),
                                          start=startSector // blockSizeInBytes)
            for sectorIndex, sectorChunk in enumerated_chunks:
                sectorAddr = sectorIndex * blockSizeInBytes
                print_status(sectorAddr, startSector, alignedImageSize, 'Flash Programming sector#', sectorIndex, True)

                if self.service.serviceType == ServiceType.FW:
                    status = self.service.check_xfer(FlashCommandFwEraseSector('I', sectorAddr), False)
                    if handle_flash_error_codes(status) is False:
                        return False
                if self.service.serviceType == ServiceType.ROM:
                    self.service.check_xfer(FlashCommandEraseSector(sectorAddr, 0, 0, 0), False)

                if config_manager.get_config('TRANSPORT_SIMULATION') is True:
                    time.sleep(0.2)  # Max sector erase time 200mSec
                for pageNumInSector, pageChunk in enumerate(divide_chunks(sectorChunk, PAGE_SIZE)):
                    pageNum = (sectorIndex * blockSizeInPages) + pageNumInSector
                    pageOffset = int(pageNum * PAGE_SIZE)
                    pageBytes = bin_to_byte_array(pageChunk)

                    if self.service.serviceType == ServiceType.FW:
                        crc = crcCalculator.calculate_crc32(pageBytes)
                        while stat != FlashErrorCode.SUCCESS and pageWriteRetryCount < pageWriteMaxRetries:
                            status = self.service.check_xfer(FlashCommandFwWritePage('I', int(pageOffset),
                                                                                    'I', crc, pageBytes), False)
                            if status is False:
                                return False
                            if config_manager.get_config('TRANSPORT_SIMULATION') is True:
                                time.sleep(0.003)  # Max page write time 3mSec
                            stat = byte_array_to_dword(status)
                            if stat == FlashErrorCode.RECEIVED_DATA_CORRUPTED:
                                pageWriteRetryCount += 1
                                print(f"\nRetrying... Attempt {pageWriteRetryCount}/{pageWriteMaxRetries}")
                            elif stat != FlashErrorCode.SUCCESS:
                                handle_flash_error_codes(status)
                                return False
                        if pageWriteRetryCount == pageWriteMaxRetries:
                            print(Fore.RED + "Transport max retry failure")
                            return False
                        stat = FlashErrorCode.INIT_VAL
                    if self.service.serviceType == ServiceType.ROM:
                        self.service.writePage(pageOffset, len(pageChunk), pageBytes, False, True)

            if self.service.serviceType == ServiceType.FW:
                self.service.check_xfer(FlashCommandCompletedSuccessfully(), False)
            elapsedTime = time.time() - startTime
            print('\nFlash burn completed successfully, Programming time:', int(elapsedTime), 'sec')
            config_manager.set_config('DEVELOPER_MODE', devStat)  # restore developer printing
