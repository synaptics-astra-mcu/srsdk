import ctypes
import struct
from ctypes import *
from common.config import *
from services.Fw.fw_utils import *


NO_ACK = 0b0
ACK = 0b1
RESPONSE = 0b0
NO_RESPONSE = 0b1

OPCODE_TOGGLE_CRC_CHECK = 0x0
OPCODE_HOST_API_VERSION = 0x1
OPCODE_READ_REGISTER = 0x2
OPCODE_WRITE_REGISTER = 0x3
OPCODE_READ_PENDING_MESSAGE = 0x4
OPCODE_CONFIG_ACTIVE_INTERFACE = 0x5

PINMUX_OPCODE_GET_MUX_FUNCTION = 0x01
PINMUX_OPCODE_GET_IS_GPIO = 0x02
PINMUX_OPCODE_GET_STRENGTH = 0x03
PINMUX_OPCODE_GET_PULL_MODE = 0x04
PINMUX_OPCODE_GET_GPIO_NUM = 0x05

GPIO_OPCODE_CONFIG = 0x01
GPIO_OPCODE_TOGGLE = 0x02
GPIO_OPCODE_SET = 0x03
GPIO_OPCODE_CLEAR = 0x04
GPIO_OPCODE_GET_VAL = 0x05
GPIO_OPCODE_GET_DIR = 0x06

I2S_OPCODE_INIT = 0x1
I2S_OPCODE_UNINIT = 0x2
I2S_OPCODE_START = 0x3
I2S_OPCODE_STOP = 0x4
I2S_OPCODE_MUTE_UNMUTE = 0x5
I2S_OPCODE_GET_STATUS = 0x6
I2S_OPCODE_RECORD = 0x7
I2S_OPCODE_TRANSMIT = 0x8
I2S_OPCODE_SINUS_TEST = 0x9
I2S_OPCODE_SEND_RECORDING_USB = 0xA
I2S_OPCODE_STREAM_RX_USB = 0xB
I2S_OPCODE_STREAM_AUDIO = 0xC

FLASH_SERVICE_OPCODE_START = 0x01
FLASH_SERVICE_OPCODE_ERASE_BLOCK = 0x02
FLASH_SERVICE_OPCODE_ERASE_SECTION = 0x03
FLASH_SERVICE_OPCODE_WRITE_PAGE = 0x04
FLASH_SERVICE_OPCODE_SWITCH_IMAGE = 0x05
FLASH_SERVICE_OPCODE_READ_PAGE = 0x06
FLASH_SERVICE_OPCODE_READ_FLASH_ID = 0x07
FLASH_SERVICE_OPCODE_INIT_WITHOUT_ATTR = 0x08
FLASH_SERVICE_OPCODE_COMPLETED_SUCCESSFULLY = 0x09


class HeaderUnion(ctypes.Union):
    _fields_ = [
        ("header_bytes", ctypes.c_uint8 * 6)  # Header bytes field (6 bytes)
    ]


ADDRESS_LENGTH = 4
DATA_LENGTH = 4
CRC_LENGTH = 4


class ServicesIds(IntEnum):
    system = 1
    interrupt = 2
    flash_auxiliary = 3
    timer = 4
    watchdog = 5
    use_case_manager = 6
    pinmux = 7
    gpio = 8
    i2s = 9
    fw_upgrade = 11


class FwCommand:
    commandName = None
    ack = None
    noResp = None
    serviceId = None
    opcode = None
    payload = None
    response = bytearray()

    def __init__(self, *args):
        value_list = []
        magic = [0x5B, 0x5A]
        dataLength = 0

        self.commandName = self.__class__.__name__
        if args and isinstance(args[0], list):
            params = args[0]
        else:
            params = list(args)

        if len(params) > 0:
            # format_string = '<'
            format_string, value_list, dataLength = process_internal_list(params, 0)

        header_union = HeaderUnion()
        header_bytes = header_union.header_bytes
        if config_manager.get_config('HOST_API_04') is True:
            # New header format
            header_bytes[0] = (self.ack << 7) | (self.noResp << 6) | (self.serviceId & 0x3F)
            header_bytes[1] = self.opcode
            header_bytes[2:6] = dataLength.to_bytes(4, 'little')
        else:
            header_bytes[1] = (0b00 << 6) | (self.ack << 5) | (self.noResp << 4) | (self.serviceId >> 2)
            header_bytes[0] = (self.serviceId & 0x03) << 6 | self.opcode
            header_bytes[3] = dataLength >> 8
            header_bytes[2] = dataLength & 0xFF
            headerCRC = calculate_crc(header_bytes[:4])
            header_bytes[5] = headerCRC >> 8
            header_bytes[4] = headerCRC & 0xFF

        Header = bytearray(header_union.header_bytes)

        syncHeader = Header
        syncHeader[0:0] = magic

        if len(params) > 0:
            # Use the format string to pack the data
            Header.extend(struct.pack(format_string, *value_list))

        if config_manager.get_config('DEVELOPER_MODE') is True:
            print('TX:', end='')
            print(' '.join('{:02x}'.format(x) for x in syncHeader))

        if Header:
            self.payload = Header
        else:
            self.payload = bytearray()

    def to_bytes(self):
        buf = bytearray()
        buf.extend(self.payload)
        return bytes(buf)
    
    def __iter__(self):
        return iter(self.to_bytes())
    

# noinspection PyPep8Naming
class ReadVersionCommand(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.system.value
    opcode = OPCODE_HOST_API_VERSION
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FwWriteWordToMemoryCommand(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.system.value
    opcode = OPCODE_WRITE_REGISTER
    response = True
    payload = bytearray(0x0)

    def __init__(self, address, data):
        super().__init__('I', address, 'I', data)


class FwReadWordFromMemoryCommand(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.system.value
    opcode = OPCODE_READ_REGISTER
    response = True
    payload = bytearray(0x0)

    def __init__(self, address):
        super().__init__('I', address)


class FlashCommandStart(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_START
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FlashCommandInitNoAttribute(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_INIT_WITHOUT_ATTR
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FlashCommandEraseBlock(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_ERASE_BLOCK
    response = True
    payload = bytearray(0x0)

    def __init__(self, bitSizeFormat, blockAddress):
        super().__init__(bitSizeFormat, blockAddress)


class FlashCommandFwEraseSector(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_ERASE_SECTION
    response = True
    payload = bytearray(0x0)

    def __init__(self, bitSizeFormat, sectorAddress):
        super().__init__(bitSizeFormat, sectorAddress)


class FlashCommandFwWritePage(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_WRITE_PAGE
    response = True
    payload = bytearray(0x0)

    def __init__(self, bitSizeFormat, address, bitSizeFormat2, crc, data):
        super().__init__(bitSizeFormat, address, bitSizeFormat2, crc, data)


class FWUS_CommandStart(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_START.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__('I', image_id)

class FWUS_CommandFwWritePage(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_WRITE.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id, data):
        super().__init__('I', image_id, data)


class FWUS_CommandCompletedSuccessfully(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_FINISH.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__('I', image_id)


class FWUS_CommandInstall(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_INSTALL.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, reboot=0x0):
        super().__init__(reboot)

class FWUS_CommandCancel(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_CANCEL.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__('I', image_id)

class FWUS_CommandReboot(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_REBOOT.value
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()

class FWUS_CommandAccept(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_ACCEPT.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, reboot=0x0):
        super().__init__(reboot)

class FWUS_CommandReject(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_REJECT.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, reboot=0x0):
        super().__init__(reboot)

class FWUS_CommandClean(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_CLEAN.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__('I', image_id)

class FWUS_CommandGetInfo(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_INFO.value
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()

class FWUS_CommandGetState(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_STATE.value
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()

class FWUS_CommandGetComponentState(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_COMPONENT_STATE.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__(image_id)

class FWUS_CommandGetFailure(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_FAILURE.value
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()

class FWUS_CommandGetComponentFailure(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_COMPONENT_FAILURE.value
    response = True
    payload = bytearray(0x0)

    def __init__(self, image_id):
        super().__init__(image_id)

class FWUS_CommandGetInfo(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.fw_upgrade.value
    opcode = FWUSOpcode.FWUS_OPCODE_GET_INFO.value
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FlashCommandSwitchImage(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_SWITCH_IMAGE
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FlashCommandCompletedSuccessfully(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_COMPLETED_SUCCESSFULLY
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()


class FlashCommandReadPage(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_READ_PAGE
    response = True
    payload = (0x12, 0x34, 0x56, 0x78)

    def __init__(self, bitSizeFormat, address, size):
        super().__init__(bitSizeFormat, address, size)


class FlashCommandReadid(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.flash_auxiliary.value
    opcode = FLASH_SERVICE_OPCODE_READ_FLASH_ID
    response = True
    payload = bytearray(0x0)

    def __init__(self):
        super().__init__()

class getPinMux(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.pinmux.value
    opcode = PINMUX_OPCODE_GET_MUX_FUNCTION
    response = True
    payload = bytearray(0x00)

    def __init__(self, pin):
        super().__init__('H', pin)


class getPinisGpio(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.pinmux.value
    opcode = PINMUX_OPCODE_GET_IS_GPIO
    response = True
    payload = bytearray(0x00)

    def __init__(self, pin):
        super().__init__('H', pin)


class getPinStrength(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.pinmux.value
    opcode = PINMUX_OPCODE_GET_STRENGTH
    response = True
    payload = bytearray(0x00)

    def __init__(self, pin):
        super().__init__('H', pin)


class getPinPullMode(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.pinmux.value
    opcode = PINMUX_OPCODE_GET_PULL_MODE
    response = True
    payload = bytearray(0x00)

    def __init__(self, pin):
        super().__init__('H', pin)


class getPiniGpioNum(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.pinmux.value
    opcode = PINMUX_OPCODE_GET_GPIO_NUM
    response = True
    payload = bytearray(0x00)

    def __init__(self, pin):
        super().__init__('H', pin)


class gpioConfig(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 1
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio, direction, pull):
        super().__init__('H', gpio, direction, pull)


class gpioToggle(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 2
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio):
        super().__init__('H', gpio)


class gpioSetVal(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 3
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio):
        super().__init__('I', gpio)


class gpioClear(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 4
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio):
        super().__init__('H', gpio)


class gpioGetVal(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 5
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio):
        super().__init__('H', gpio)


class gpioGetDir(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.gpio.value
    opcode = 6
    response = True
    payload = bytearray(0x00)

    def __init__(self, gpio):
        super().__init__('H', gpio)


# Initialize the I2S driver using a desired configuration
class initI2s(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_INIT
    response = True
    payload = bytearray(0x00)

    def __init__(self, mode, role, channelNum, DMA, bitsNum, sampleRate):
        super().__init__(mode, role, 'H', channelNum, 'H', DMA, 'H', bitsNum, 'H', sampleRate)


# Start I2S operation for a desired direction (receive or transmit
class StartI2s(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_START
    response = True
    payload = bytearray(0x00)

    def __init__(self, direction):
        super().__init__(direction)


# Stop I2S operation for a desired direction (receive or transmit)
class StopI2s(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_STOP
    response = True
    payload = bytearray(0x00)

    def __init__(self, direction):
        super().__init__(direction)


class muteUnmuteI2s(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_MUTE_UNMUTE
    response = True
    payload = bytearray(0x00)

    def __init__(self, direction):
        super().__init__(direction)


class GetI2sStatus(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_GET_STATUS
    response = True
    payload = bytearray(0x00)

    def __init__(self):
        super().__init__()


class recordI2s(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_RECORD
    response = True
    payload = bytearray(0x00)

    def __init__(self):
        super().__init__()


class transmitI2S(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_TRANSMIT
    response = True
    payload = bytearray(0x00)

    def __init__(self):
        super().__init__()


class sineTest(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_SINUS_TEST
    response = True
    payload = bytearray(0x00)

    def __init__(self):
        super().__init__()


class getRecordingData(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_SEND_RECORDING_USB
    response = True
    payload = bytearray(0x00)

    def __init__(self):
        super().__init__()


class i2sStreamRxUsb(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_STREAM_RX_USB
    response = True
    payload = bytearray(0x00)

    def __init__(self, recTime):
        super().__init__('H', recTime)


class i2sStreamAudio(FwCommand):
    ack = NO_ACK
    noResp = RESPONSE
    serviceId = ServicesIds.i2s.value
    opcode = I2S_OPCODE_STREAM_AUDIO
    response = True
    payload = bytearray(0x00)

    def __init__(self, recTime):
        super().__init__(recTime)
