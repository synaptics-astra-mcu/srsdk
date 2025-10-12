from colorama import Fore, Back, Style
from datetime import datetime

from common.exceptions import *
from common.common_classes import *
from common.config import *


class DummyTransport(TransportInterface):
    writtenData = 0
    serviceId = 0
    opcode = 0
    ack = 0
    noResponse = 0
    alreadyAcked = False

    def __init__(self):
        super().__init__(transType=TransportType.UART)
        self.writtenDataIndex = 0

    def connect(self, is_rom=False) -> bool:
        self.is_rom = is_rom
        # to be implemented in inheriting classes
        if config_manager.get_config('TRANSPORT_SIMULATION') is True:
            return True
        return False

    def set_timeout(self, timeout):
        # to be implemented in inheriting classes
        pass

    def is_connected(self):
        # to be implemented in inheriting classes
        pass

    def write(self, data):
        self.writtenDataIndex = 0
        self.writtenData = data
        headerOffset = 2  # Skip TX_SYNC header
        if self.is_rom is False:
            # Emulated return value
            if config_manager.get_config('HOST_API_04') is True:
                self.serviceId = self.writtenData[headerOffset] & 0b00111111
                self.opcode = self.writtenData[headerOffset + 1]
                self.ack = (self.writtenData[headerOffset] & 0b10000000) >> 7
                self.noResponse = (self.writtenData[headerOffset] & 0b01000000) >> 6
            else:
                self.serviceId = ((self.writtenData[headerOffset + 1] & 0b11001111) << 2) | (
                            (self.writtenData[headerOffset] &
                             0b11000000) >> 6)
                self.opcode = self.writtenData[headerOffset] & 0b00111111
                self.ack = (self.writtenData[headerOffset + 1] & 0b00100000) >> 5
                self.alreadyAcked = False
                self.noResponse = (self.writtenData[headerOffset + 1] & 0b00010000) >> 4

            if self.serviceId == 1 and (self.opcode == 1 or self.opcode == 2):  # ver/rd
                self.writtenData[headerOffset + 2] = 0x4
            elif self.serviceId == 3 and (
                    self.opcode == 4 or self.opcode == 1 or self.opcode == 3):  # page write/ start
                self.writtenData[headerOffset + 2] = 0x4
                self.writtenData[headerOffset + 3] = 0x0
            elif self.serviceId == 3 and (self.opcode == 6):  # page read
                self.writtenData[headerOffset + 2] = 0x80
            else:
                self.writtenData[headerOffset + 2] = 0x0
            # to be implemented in inheriting classes
        pass

    def read(self, numBytes):
        if self.is_rom is False:
            if config_manager.get_config('HOST_API_04') is True:
                HEADER_LEN = 8
                RX_SYNC_LEN = 2
                data = bytearray(numBytes + 2)
                data[0] = 0x5B  # Sync byte 1
                data[1] = 0x5A  # Sync byte 2
                numBytes = HEADER_LEN - 2  # Adjust the number of bytes to read minus sync bytes
            else:
                RX_SYNC_LEN = 0
                HEADER_LEN = 6
                data = bytearray(numBytes)

            # Simulate the acknowledgment requirement
            if self.ack == 1 and self.alreadyAcked is False:
                data = self.writtenData[self.writtenDataIndex:self.writtenDataIndex + HEADER_LEN]
                self.alreadyAcked = True
                return data

            if self.writtenDataIndex < HEADER_LEN:
                # First read to get the header and deduct the data size
                self.writtenDataIndex += 2  # Skip sync bytes
                data[RX_SYNC_LEN:] = self.writtenData[self.writtenDataIndex:self.writtenDataIndex + numBytes]
                if data[3] == 0x01:
                    data[3 + RX_SYNC_LEN] = 0
                    data[2 + RX_SYNC_LEN] = 4
                self.writtenDataIndex += numBytes

            else:
                # Second read to get the data
                data = bytearray(numBytes - RX_SYNC_LEN)
                for i in range(numBytes - RX_SYNC_LEN):
                    data[i] = 0
                if self.serviceId == 1 and (self.opcode == 1):  # Ver
                    if config_manager.get_config('HOST_API_04') is True:
                        data[0 + RX_SYNC_LEN] = 0x04
                    else:
                        data[0 + RX_SYNC_LEN] = 0X03
                    data[1 + RX_SYNC_LEN] = 0X00
        else:
            data = b'00000000'
        return data

    def dispose(self):
        # to be implemented in inheriting classes
        pass
