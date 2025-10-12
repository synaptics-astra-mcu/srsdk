
import ft4222 as FT
import ft4222.I2CMaster
import time
from colorama import Fore, Style

from common.exceptions import * 
from common.config import *
from common.common_classes import TransportInterface, TransportType


class Ft4222I2cTransport(TransportInterface):
    ''' FT4222 I2C transport class for I2C communication with the device'''
    
    def __init__(self, baudRate=None):
        super().__init__(transType=TransportType.FTDI_4222)
        is_ftd2xx_dll_installed()
        self.baudrate = I2C_SPEED
        if baudRate is not None:
            self.baudrate = baudRate
        self.dev = None

    def connect(self, is_rom=False)->bool:

        nbDev = ft4222.createDeviceInfoList()
        if config_manager.get_config('ADVANCE') is True:
            for i in range(nbDev):
                print(ft4222.getDeviceInfoDetail(i, False))
        # Open the first available FT4222 device and initialize it as an I2C master
        self.dev = ft4222.openByDescription('FT4222 A')
        
        self.dev.i2cMaster_Init(self.baudrate)
        if is_rom is True:
            time.sleep(0.5)
            rom_version = get_rom_version_command_bytes()
            self.write(rom_version)
            time.sleep(0.5)
            resp = self.read(8)
            if resp:
                if resp[0] == 0x5B:
                    return True
                else:
                    print(Fore.RED + 'fail to connect: press the onboard reset button and restart within 3 sec' +
                          Style.RESET_ALL)
                    return False
        else:
            return True
        
    def write(self, data):
        status = self.dev.i2cMaster_Write(FT4222_SLAVE_ADDRESS, data)

    def read(self, numBytes) -> bytes:
        # You will need to specify the slave address to read from
        data = self.dev.i2cMaster_Read(FT4222_SLAVE_ADDRESS, numBytes)
        return data

    def set_timeout(self, timeout):
        # to be implemented in inheriting classes
        pass

    def is_connected(self):
        # to be implemented in inheriting classes
        pass

    def dispose(self):
        # Close the I2C master and the FT4222 device
        if self.dev:
            pass
            # self.dev.Close(self.dev)
