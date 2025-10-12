import ctypes
import time
from colorama import Fore, Style

from common.exceptions import * 
from common.config import *
from common.common_classes import TransportInterface, TransportType, DeviceInfo, ChannelConfig
import os


class SPITransport(TransportInterface):
    ''' SPI transport class for SPI communication with the device'''
    SPI_CONFIG_OPTION_MODE0 = 0x00000000
    SPI_CONFIG_OPTION_MODE1 = 0x00000001
    SPI_CONFIG_OPTION_MODE2 = 0x00000002
    SPI_CONFIG_OPTION_MODE3 = 0x00000003
    SPI_CONFIG_OPTION_CS_DBUS3 = 0x00000000
    SPI_CONFIG_OPTION_CS_DBUS4 = 0x00000004
    SPI_CONFIG_OPTION_CS_DBUS5 = 0x00000008
    SPI_CONFIG_OPTION_CS_DBUS6 = 0x0000000C
    SPI_CONFIG_OPTION_CS_DBUS7 = 0x00000010
    SPI_CONFIG_OPTION_CS_ACTIVE_HIGH = 0x00000000
    SPI_CONFIG_OPTION_CS_ACTIVE_LOW = 0x00000020

    SPI_TRANSFER_OPTIONS_SIZE_IN_BYTES = 0x00000000
    SPI_TRANSFER_OPTIONS_SIZE_IN_BITS = 0x00000001
    SPI_TRANSFER_OPTIONS_CHIP_SELECT_ENABLE = 0x00000002
    SPI_TRANSFER_OPTIONS_CHIP_SELECT_DISABLE = 0x00000004
    SPI_TRANSFER_OPTIONS_LSB_FIRST = 0x00000008

    SPI_TRANSFER_OPTIONS_CONFIG = (SPI_CONFIG_OPTION_MODE0 +
                                    SPI_CONFIG_OPTION_CS_DBUS3 +
                                    SPI_CONFIG_OPTION_CS_ACTIVE_LOW
                                    )
    SPI_TRANSFER_OPTIONS_DEFAULT = (SPI_TRANSFER_OPTIONS_SIZE_IN_BYTES +
                                    SPI_TRANSFER_OPTIONS_CHIP_SELECT_DISABLE +
                                    SPI_TRANSFER_OPTIONS_CHIP_SELECT_ENABLE
                                    )

    def getNumChannels(self):
        chn_count = ctypes.c_uint32()
        ret = self.dll.SPI_GetNumChannels(ctypes.byref(chn_count))
        if ret:
            raise SpiError("Error: getNumChannels ret=%d" % ret)
        return chn_count.value

    def getChannelInfo(self, chn_no):
        dev_info = DeviceInfo()
        ret = self.dll.SPI_GetChannelInfo(chn_no, ctypes.byref(dev_info))
        if ret:
            raise SpiError("Error: getChannelInfo ret=%d" % ret)

        chn_info = {
            'Flags': dev_info.Flags,
            'Type':  dev_info.Type,
            'ID': dev_info.ID,
            'LocID': dev_info.LocID,
            'SerialNumber': ''.join(map(chr, dev_info.SerialNumber)).split('\x00')[0],
            'Description': ''.join(map(chr, dev_info.Description)).split('\x00')[0]
        }

        return chn_info

    def __init__(self, baudRate=None, channel=1):
        super().__init__(transType=TransportType.SPI)
        self.handle = ctypes.c_void_p()
        self.dll = None
        self.init_ftdi_dll()

        # set default channel to 1
        if channel < 0:
            channel = 1

        self.chn_no = channel
        self.latency = 16
        self.spi = None
        self.ftdi = None
        if baudRate is not None:
            self.baudrate = baudRate

    def init_ftdi_dll(self):
        exe_path = sys.argv[0]
        exe_dir = os.path.dirname(os.path.abspath(exe_path))
        libmpsse_dll_path = os.path.join(exe_dir, 'bin', 'libMPSSE.dll')

        if IS_WINDOWS_OS:
            try:
                self.dll = ctypes.cdll.LoadLibrary(libmpsse_dll_path)
            except Exception as e:
                print(e)
        else:
            self.dll = None
        
    def connect(self, is_rom=False)->bool:
        # Open channel
        ret = self.dll.SPI_OpenChannel(self.chn_no, ctypes.byref(self.handle))
        if ret:
            raise SpiError("Error: Could not open channel %d ret=%d" % (self.chn_no, ret))
        # Init Channel
        chn_conf = ChannelConfig(self.baudrate, self.latency, SPITransport.SPI_TRANSFER_OPTIONS_CONFIG, 0x00000000)
        ret = self.dll.SPI_InitChannel(self.handle, ctypes.byref(chn_conf))
        if ret:
            raise SpiError("Error: could not initialize channel ret=%d" % ret)

        if is_rom is True and config_manager.get_config('TAHITIPROTOCOL') is True:
            time.sleep(0.5)
            rom_version = get_rom_version_command_bytes()
            self.write(rom_version)
            time.sleep(0.1)
            resp = self.read(8)
            if resp:
                if resp[0] == 0x5B:
                    return True
                else:
                    print(Fore.RED + 'fail to connect: returned version is:')
                    print(' '.join('{:02x}'.format(x) for x in resp))
                    return False
        else:
            return True

        return True
        
    def is_connected(self):
        pass

    def set_timeout(self, timeout):
        # Dummy function for filter class
        timeout = timeout

    def write(self, write_buffer, size_bytes=None, options=SPI_TRANSFER_OPTIONS_DEFAULT):

        if size_bytes is None:
            size_bytes = len(write_buffer)

        buffer = ctypes.create_string_buffer(size_bytes)

        for i in range(size_bytes):
            buffer[i] = write_buffer[i]

        size_to_transfer = ctypes.c_uint32()
        size_to_transfer.value = size_bytes

        size_transferred = ctypes.c_uint32()

        ret = self.dll.SPI_Write(
                self.handle,
                buffer,
                size_to_transfer.value,
                ctypes.byref(size_transferred),
                options
        )

        if ret:
            raise SpiError("Error: read write failed ret=%d" % ret)

        if size_transferred.value != size_to_transfer.value:
            raise SpiError("Error: transfer=%d != transferred=%d", size_to_transfer.value,
                                        size_transferred.value)

    def read(self, size_bytes, options=SPI_TRANSFER_OPTIONS_DEFAULT) -> bytes:
        if size_bytes is None:
            size_bytes = 1

        buffer = ctypes.create_string_buffer(size_bytes)

        size_to_transfer = ctypes.c_uint32()
        size_to_transfer.value = size_bytes

        size_transferred = ctypes.c_uint32()

        ret = self.dll.SPI_Read(
                self.handle,
                buffer,
                size_to_transfer.value,
                ctypes.byref(size_transferred),
                options
        )

        if ret:
            raise SpiError("Error: read write failed ret=%d" % ret)

        if size_transferred.value != size_to_transfer.value:
            raise SpiError("Error: transfer=%d != transferred=%d", size_to_transfer.value,
                                        size_transferred.value)

        return buffer.raw

    def readWrite(self, write_buffer, size_bytes=None, options=SPI_TRANSFER_OPTIONS_DEFAULT):
        if size_bytes is None:
            size_bytes = len(write_buffer)

        out_buffer = ctypes.create_string_buffer(size_bytes)
        in_buffer = ctypes.create_string_buffer(size_bytes)

        for i in range(size_bytes):
            out_buffer[i] = write_buffer[i]

        size_to_transfer = ctypes.c_uint32()
        size_to_transfer.value = size_bytes

        size_transferred = ctypes.c_uint32()

        ret = self.dll.SPI_ReadWrite(
                self.handle,
                in_buffer,
                out_buffer,
                size_to_transfer,
                ctypes.byref(size_transferred),
                options
        )

        if ret:
            raise SpiError("Error: read write failed ret=%d" % ret)

        if size_transferred.value != size_to_transfer.value:
            raise SpiError("Error: transfer=%d != transferred=%d", size_to_transfer.value,
                                        size_transferred.value)

        return [ord(in_buffer[i]) for i in range(size_bytes)]

    def dispose(self):
        if self.spi:
            self.spi.flush()
            self.spi = None
