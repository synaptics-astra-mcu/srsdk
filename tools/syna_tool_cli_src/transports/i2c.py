import ctypes
import time
from colorama import Fore, Style

from common.exceptions import * 
from common.config import *
from common.common_classes import TransportInterface, TransportType, DeviceInfo, I2c_ChannelConfig


class I2CTransport(TransportInterface):
    ''' I2C transport class for I2C communication with the device'''
    I2C_CLOCK_STANDARD_MODE = 100000
    I2C_CLOCK_FAST_MODE = 400000
    I2C_CLOCK_FAST_MODE_PLUS = 1000000
    I2C_CLOCK_HIGH_SPEED_MODE = 3400000

    I2C_CMD_GET_DEVICE_ID_RD = 0xF9
    I2C_CMD_GET_DEVICE_ID_WR = 0xF8
    I2C_GIVE_ACK = 1
    I2C_GIVE_NACK = 0

    I2C_ENABLE_3PHASE_CLOCKING = 0x00
    I2C_DISABLE_3PHASE_CLOCKING = 0x01
    I2C_DISABLE_ONLY_ZERO = 0x00
    I2C_ENABLE_DRIVE_ONLY_ZERO = 0x02

    I2C_TRANSFER_OPTIONS_START_BIT = 0x01
    I2C_TRANSFER_OPTIONS_STOP_BIT = 0x02
    I2C_TRANSFER_OPTIONS_BREAK_ON_NACK = 0x04
    I2C_TRANSFER_OPTIONS_NACK_LAST_BYTE = 0x08
    I2C_TRANSFER_OPTIONS_FAST_TRANSFER = 0x30
    I2C_TRANSFER_OPTIONS_FAST_TRANSFER_BYTES = 0x10
    I2C_TRANSFER_OPTIONS_FAST_TRANSFER_BITS = 0x20
    I2C_TRANSFER_OPTIONS_NO_ADDRESS = 0x40

    I2C_TRANSFER_OPTIONS_DEFAULT = I2C_TRANSFER_OPTIONS_START_BIT + \
                                   I2C_TRANSFER_OPTIONS_STOP_BIT +  \
                                   I2C_TRANSFER_OPTIONS_FAST_TRANSFER_BYTES


    def __init__(self, baudRate=None, channel=0):
        super().__init__(transType=TransportType.I2C)
        self.dll = None
        is_ftd2xx_dll_installed()
        self.init_ftdi_dll()

        # set default channel to 0
        if channel < 0:
            channel = 0

        self.chn_no = channel
        self.handle = ctypes.c_void_p()
        self.i2c = None
        self.ftdi = None
        self.i2c_address = I2C_ADDRESS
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
                print(libmpsse_dll_path + ' not found!')
        else:
            self.dll = None

    def set_timeout(self, timeout):
        # Dummy function for filter class
        timeout = timeout

    def connect(self, is_rom=False)->bool:
        max_retries = 10
        retry_count = 0
        latency=1
        options=0x00

        while retry_count < max_retries:
            retry_count += 1
            time.sleep(0.5)
            try:
                ret = self.dll.I2C_OpenChannel(self.chn_no, ctypes.byref(self.handle))
                if ret:
                    raise I2cError(f"Error: Could not open channel {self.chn_no} ret={ret}")
                chn_conf = I2c_ChannelConfig(self.baudrate, latency, options)
                ret = self.dll.I2C_InitChannel(self.handle, ctypes.byref(chn_conf))
                if ret == 0:
                    break  # Break out of the loop if successful
            except Exception as e:
                if retry_count == max_retries:
                    print(f"Error occurred: {e}")
                if retry_count == max_retries:
                    if ret:
                        raise I2cError(f"Error: could not initialize channel ret={ret}")

        if is_rom is True:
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

    def is_connected(self):
        pass
    
    def write(self, buffer, size_bytes=None, options=I2C_TRANSFER_OPTIONS_DEFAULT):

        if size_bytes is None:
            size_bytes = len(buffer)

        out_buffer = ctypes.create_string_buffer(size_bytes)

        for i in range(size_bytes): 
            out_buffer[i] = buffer[i]

        size_transferred = ctypes.c_uint32()

        ret = self.dll.I2C_DeviceWrite(
                self.handle,
                self.i2c_address,
                size_bytes,
                out_buffer,
                ctypes.byref(size_transferred),
                options
        )

        if ret:
            if ret == 4:
                print(Fore.RED + 'Device not found verify FTDI connection and restart the tool' + Style.RESET_ALL)
            raise I2cError(f"Error: deviceWrite ret={ret}")

        if size_transferred.value != size_bytes:
            raise I2cError(f"Error: transfer={size_bytes} != transferred={size_transferred.value}")

    def read(self, size_bytes, options=I2C_TRANSFER_OPTIONS_START_BIT |
                                       I2C_TRANSFER_OPTIONS_STOP_BIT |
                                       I2C_TRANSFER_OPTIONS_NACK_LAST_BYTE) -> bytes:
        device_address = self.i2c_address & 0x7F

        buffer = ctypes.create_string_buffer(size_bytes)

        size_to_transfer = ctypes.c_uint32()
        size_to_transfer.value = size_bytes

        size_transferred = ctypes.c_uint32()

        ret = self.dll.I2C_DeviceRead(
                self.handle,
                device_address,
                size_to_transfer,
                buffer,
                ctypes.byref(size_transferred),
                options
        )
        if ret:
            if ret == 2:
                print(Fore.RED + 'Device stuck on clock stretching -> press on board reset' + Style.RESET_ALL)

        return buffer.raw

    def getNumChannels(self):
        chn_count = ctypes.c_uint32()
        ret = self.dll.I2C_GetNumChannels(ctypes.byref(chn_count))
        if ret:
            raise I2cError(f"Error: getNumChannels ret={ret}")
        return chn_count.value

    def getChannelInfo(self, chn_no):
        dev_info = DeviceInfo()
        ret = self.dll.I2C_GetChannelInfo(chn_no, ctypes.byref(dev_info))
        if ret:
            raise I2cError(f"Error: getChannelInfo ret={ret}")

        chn_info = {
            'Flags': dev_info.Flags,
            'Type':  dev_info.Type,
            'ID': dev_info.ID,
            'LocID': dev_info.LocID,
            'SerialNumber': ''.join(map(chr, dev_info.SerialNumber)).split('\x00')[0],
            'Description': ''.join(map(chr, dev_info.Description)).split('\x00')[0]
        }

        return chn_info

    def dispose(self):
        if self.i2c:
            self.i2c.flush()
            self.i2c = None
