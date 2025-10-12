import struct

from common.config import *
from colorama import Fore, Style


# Byte#	    0	    1	    2	    3	        4-7	          8-11	 12-15	 16-19	20-23	24-27	28-31
# Field	    Sync#1	Sync#2	SRVID	OpcodeNum	PlaceHolder	  RSV#1  RSV#2	 RSV#3	RSV#4	RSV#5	RSV#6
# Constants for ROM Commands
CMD_WRITE_BLOCK_TO_MEMORY = 0x01
CMD_WRITE_WORD_TO_MEMORY = 0x02
CMD_READ_WORD_FROM_MEMORY = 0x03
CMD_WRITE_MASK_VALUE_TO_REG = 0x04
CMD_CALL_FUNCTION_ADDRESS = 0x05
CMD_SET_GENERAL_PARAMETERS = 0x06
CMD_READ_CHECKSUM = 0x07
CMD_RESET_CHECKSUM = 0x08
CMD_AUXILIARY_SERVICE = 0x09
CMD_READ_VERSION = 0x0A
TAHITI_CMD_READ_VERSION = 0x0
CMD_SET_JUMP_ADDRESS = 0x0B
CMD_RUN_IMAGE = 0x0C
CMD_RUN_IMAGE_BY_CHECKSUM = 0x0D
CMD_FLASH_SERVICE = 0x0E
CMD_DOWNLOAD_SPK_IMAGE = 0x11
CMD_DOWNLOAD_SECURE_IMAGE = 0x12
CMD_DOWNLOAD_SECURE_IMAGE_NONXIP = 0x13
FUNC_DETECT_FLASH_DEVICE = 0
FUNC_ERASE_SECTOR = 1
FUNC_PAGE_PROGRAM = 2
FUNC_READ_PAGE = 3
FUNC_READ_JEDEC_ID = 4
FUNC_CHIP_ERASE = 5

services_dict = {
    0x00: "Tahiti Read Version",
    0x01: "Write Block to Memory",
    0x02: "Write Word to Memory",
    0x03: "Read Word from Memory",
    0x04: "Write Mask Value to a Register",
    0x05: "Call Function Address",
    0x06: "Set General Parameters",
    0x07: "Read Checksum",
    0x08: "Reset Checksum",
    0x09: "Auxiliary Service",
    0x0A: "Read Version",
    0x0B: "Set Jump Address",
    0x0C: "Run Image",
    0x0D: "Run Image by Checksum",
    0x0E: "Flash Service",
    0x11: "Download SPK Image",
    0x12: "Download Secure Image, execute in place",
    0x13: "Download Secure Image, execute not in place"
}
flash_operations = {
    0: "Initialize flash device.",
    1: "Erase Sector.",
    2: "Page Program.",
    3: "Read Page.",
    4: "Read the JEDEC ID.",
    5: "Chip Erase."
}


class RomCommand:
    commandName = None
    funcIdx = [0x00, 0x00]  # stub
    serviceIdx = 0xFF
    header = [0x5B, 0x5A]
    padding = [0x00]
    response = False
    payload = bytearray()

    def __init__(self, *args):
        noDispatch = False
        self.commandName = self.__class__.__name__
        params = list(args)

        payload = bytearray(self.header+self.funcIdx+self.padding)
        
        if self.serviceIdx != 0xFF:
            payload.extend(struct.pack('<L', self.serviceIdx))
        if args:
            if (self.funcIdx == 1) and len(params) > 4:
                payload.extend(params[1])
            else:
                if len(params) == 1:
                    if isinstance(params[0], str):
                        print(Fore.YELLOW + 'Input value must be number (use 0x for hex numbers)' + Style.RESET_ALL)
                    else:
                        if (params[0] < 0) or (params[0] > 0xFFFFFFFF):
                            print(Fore.YELLOW + 'Input value is outside the range of a 32-bit uint.' + Style.RESET_ALL)
                            noDispatch = True
                        else:
                            payload.extend(struct.pack('<L', *params))
                if len(params) == 2:
                    payload.extend(struct.pack('<LL', *params))
                if len(params) == 3:
                    if isinstance(params[2], bytes):
                        payload.extend(struct.pack(f'LL{len(params[2])}s', *params))
                        pass
                    else:
                        payload.extend(struct.pack('<LLL', *params))
                        pass
                if len(params) == 4:
                    payload.extend(struct.pack('<LLLL', *params))
        if noDispatch is not True:
            if payload:
                self.payload = payload
            else:
                self.payload = bytearray()


class rom_writeBlockToMemory(RomCommand):
    funcIdx = [CMD_WRITE_BLOCK_TO_MEMORY]
    response = False

    def __init__(self, WordNum, address, *buf):
        super().__init__(WordNum, address, *buf)


class rom_writeWordToMemory(RomCommand):
    funcIdx = [CMD_WRITE_WORD_TO_MEMORY]
    response = False

    def __init__(self, address, data):
        super().__init__(address, data)


class rom_readWordFromMemory(RomCommand):
    funcIdx = [CMD_READ_WORD_FROM_MEMORY]
    response = True

    def __init__(self, address):
        super().__init__(address)


class writeMaskWordToRegister(RomCommand):
    funcIdx = [CMD_WRITE_MASK_VALUE_TO_REG]
    response = False
    
    def __init__(self, address, data):
        super().__init__(address, data)


class callFunctionAddress(RomCommand):
    funcIdx = [CMD_CALL_FUNCTION_ADDRESS]
    response = True
    
    def __init__(self, address):
        super().__init__(address)


class setGeneralParameters(RomCommand):
    funcIdx = [CMD_SET_GENERAL_PARAMETERS]
    response = False
    
    def __init__(self, param1, param2, param3):
        super().__init__(param1, param2, param3)


class readChecksum(RomCommand):
    funcIdx = [CMD_READ_CHECKSUM]
    response = True
    
    def __init__(self):
        super().__init__()


class resetChecksum(RomCommand):
    funcIdx = [CMD_RESET_CHECKSUM]
    response = False

    def __init__(self):
        super().__init__()


class auxiliaryService(RomCommand):
    # Available services:
    # 1 – PLL service. Reconfigure the PLL using “param1” as PLL pre-divider and “param2” as FBDIV.
    # INFO: Function parameters should be provided using Set General Parameters (0x6) Boot API command.
    funcIdx = [CMD_AUXILIARY_SERVICE]
    response = False

    def __init__(self, serviceNum):
        super().__init__(serviceNum)


class readBootRomVersion(RomCommand):
    funcIdx = [CMD_READ_VERSION]
    response = True

    def __init__(self):
        super().__init__()


class setJumpAddress(RomCommand):
    funcIdx = [CMD_SET_JUMP_ADDRESS]
    response = False

    def __init__(self, address):
        super().__init__(address)


class runImageB0(RomCommand):
    funcIdx = [CMD_RUN_IMAGE]
    response = True

    def __init__(self, dummy0, address):
        super().__init__(dummy0, address)


class runImageNoRespB0(RomCommand):
    funcIdx = [0x0D]
    response = False

    def __init__(self, dummy0, address):
        super().__init__(dummy0, address)

class runApblB0(RomCommand):
    funcIdx = [0x0C]
    response = False

    def __init__(self, dummy0, address):
        super().__init__(dummy0, address)

class runImage(RomCommand):
    funcIdx = [0x0C]
    response = False

    def __init__(self):
        super().__init__()


class runImageByChecksum(RomCommand):
    funcIdx = [CMD_RUN_IMAGE_BY_CHECKSUM]
    response = False

    def __init__(self, checksum):
        super().__init__(checksum)



class flashServices(RomCommand):
    funcIdx = CMD_FLASH_SERVICE

    def __init__(self):
        super().__init__()


class flashCommandInit(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_DETECT_FLASH_DEVICE
    response = True

    def __init__(self, dummy0, dummy1, dummy2, dummy3):
        super().__init__(dummy0, dummy1, dummy2, dummy3)


class FlashCommandEraseSector(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_ERASE_SECTOR
    response = True

    def __init__(self, sectorNum, dummy1, dummy2, dummy3):
        super().__init__(sectorNum, dummy1, dummy2, dummy3)


class FlashCommandWritePage(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_PAGE_PROGRAM
    response = None
    def __init__(self, addrOffset, numBytes, dummy1, dummy2):
        super().__init__(addrOffset, numBytes, dummy1, dummy2)
        self.response = not config_manager.get_config('B0PROTOCOL')


class FlashCommandReadPage(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_READ_PAGE
    response = None

    def __init__(self, addrOffset, numBytes, dummy1, dummy2):
        super().__init__(addrOffset, numBytes, dummy1, dummy2)
        self.response = not config_manager.get_config('B0PROTOCOL')


class FlashCommandReadId(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_READ_JEDEC_ID
    response = True

    def __init__(self, dummy1, dummy2, dummy3, dummy4):
        super().__init__(dummy1, dummy2, dummy3, dummy4)


class flashChipErase(RomCommand):
    funcIdx = [CMD_FLASH_SERVICE]
    serviceIdx = FUNC_CHIP_ERASE
    response = True

    def __init__(self):
        super().__init__()



class DownloadSpkImage (RomCommand):
    funcIdx = [CMD_DOWNLOAD_SPK_IMAGE]
    response = False

    def __init__(self, dummy1, WordNum, address, *buf):
        super().__init__(dummy1, WordNum, address, *buf)


class DownloadSecureImage (RomCommand):
    funcIdx = [CMD_DOWNLOAD_SECURE_IMAGE]
    response = False

    def __init__(self, dummy1, WordNum1, WordNum2, ImAddr, exeAddr, imgType, *buf):
        super().__init__(dummy1, WordNum1, WordNum2, ImAddr, exeAddr, imgType, *buf)


class DownloadSecureImageNonXIP (RomCommand):
    funcIdx = [CMD_DOWNLOAD_SECURE_IMAGE_NONXIP]
    response = False

    def __init__(self, dummy1, WordNum1, WordNum2, ImAddr, exeAddr, imgType, *buf):
        super().__init__(dummy1, WordNum1, WordNum2, ImAddr, exeAddr, imgType, *buf)

