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

from abc import ABC, abstractmethod
from enum import Enum
import struct
import ctypes

# Utilities, exceptions, mailbox, etc.(all the infra) are common for all layers
class TransportType(Enum):
    """ Enum for transport types: UART, SPI, FTDI_4222, I2C, USB_CDC """
    UART = 'uart'
    SPI = 'spi'
    FTDI_4222 = 'ft4222'
    I2C = 'i2c'
    USB_CDC = 'usb_cdc'
    

class ServiceType(Enum):
    """ Enum for service types: ROM, FW """
    ROM = 'rom'
    FW = 'fw'


class ServiceInterface(ABC):
    """
    Abstract base class for service interfaces.
    """
    @abstractmethod
    def __init__(self, serviceType: ServiceType = None):
        """
        Initializes a new instance of the Service:Rom, Fw, Common.

        Args:
            serviceType (ServiceType, optional): The service type. Defaults to None.
        """
        self.serviceType = serviceType

    @abstractmethod
    def dispatchCommand(self, cmd, printRead=True):
        """
        Dispatches the given command to be implemented in inheriting classes.

        Args:
            cmd (str): The command to be dispatched.
            printRead (bool, optional): Whether to print the read command. Defaults to True.
        """
        pass


class TransportInterface(ABC):
    '''Abstract base class for transport interfaces.'''
    @abstractmethod
    def __init__(self, comPort=None, baudRate=None, transType: TransportType = None):
        '''Initializes a new instance of the TransportInterface class.'''
        self.name = type(self).__name__
        self.transportType = transType
                
    def get_transport_type(self) -> TransportType:
        '''Returns the transport type as a TransportType enum.'''
        return self.transportType

    def get_transport_name(self) -> str:
        '''Returns the transport name as a string.'''
        return self.transportType.value
                           
    @abstractmethod
    def connect(self, is_rom: bool = False) -> bool:
        # to be implemented in inheriting classes
        raise NotImplementedError("This method should be implemented by subclasses.")

    @abstractmethod
    def set_timeout(self, timeout: int) -> None:
        # to be implemented in inheriting classes
        pass

    @abstractmethod
    def is_connected(self) -> bool:
        # to be implemented in inheriting classes
        raise NotImplementedError("This method should be implemented by subclasses.")

    @abstractmethod
    def write(self, data) -> None:
        # to be implemented in inheriting classes
        pass
    
    @abstractmethod
    def read(self, numBytes) -> bytes:
        # to be implemented in inheriting classes
        pass
    
    @abstractmethod
    def dispose(self) -> None:
        # to be implemented in inheriting classes
        pass


class MemBlockHeader:
    """
    Represents the header of a memory block.

    Attributes:
        usage_count (int): The usage count of the memory block.
        producer_id (int): The ID of the producer.
        num_channels (int): The number of channels.
        element_size (int): The size of each element.
        num_elements (int): The number of elements.
        data_format (int): The data format.
        pool_id (int): The ID of the memory pool.
        start_time (int): The start time.
        sampling_rate_khz (int): The sampling rate in kHz.
        frame_count (int): The frame count.
        aux_data (int): The audio auxiliary data.
    """
    def __init__(self, data):
        """
        Initializes a MemBlockHeader object.

        Args:
            data (bytes): The data to unpack and initialize the attributes.
        """
        def __init__():
            # Set default values for the attributes
            self.usage_count = 0
            self.producer_id = 0
            self.num_channels = 0
            self.element_size = 0
            self.num_elements = 0
            self.data_format = 0
            self.pool_id = 0
            self.start_time = 0
            self.sampling_rate_khz = 0
            self.frame_count = 0
            self.aux_data = 0
        # Define the format string based on the structure
        format_string = '<BBBBHBBIBBH'

        # Unpack the data using the struct module
        (
            self.usage_count,
            self.producer_id,
            self.num_channels,
            self.element_size,
            self.num_elements,
            self.data_format,
            self.pool_id,
            self.start_time,
            self.sampling_rate_khz,
            self.frame_count,
            self.aux_data,
        ) = struct.unpack(format_string, data[:16])

    def __str__(self):
        """
        Returns a string representation of the MemBlockHeader object.

        Returns:
            str: A string representation of the object.
        """
        return (
            f"Usage Count: {self.usage_count}\n"
            f"Producer ID: {self.producer_id}\n"
            f"Number of Channels: {self.num_channels}\n"
            f"Element Size: {self.element_size}\n"
            f"Number of Elements: {self.num_elements}\n"
            f"Data Format: {self.data_format}\n"
            f"Pool ID: {self.pool_id}\n"
            f"Start Time: {self.start_time}\n"
            f"Sampling rate[kHz]: {self.sampling_rate_khz}\n"
            f"Frame count: {self.frame_count}\n"
            f"Audio Aux Data: {self.aux_data}\n"
        )

class Device(Enum):
    """ Enum for device types: XSPI, I3CS, I2CS, SPIS, UART, SPIM"""
    DEVICE_XSPI = 0
    DEVICE_I3CS = 1
    DEVICE_I2CS = 2
    DEVICE_SPIS = 3
    DEVICE_UART = 4
    DEVICE_SPIM = 5
    

# Create translation dictionaries
transport_to_device = {
    TransportType.UART: Device.DEVICE_UART,
    TransportType.SPI: Device.DEVICE_SPIS,
    TransportType.I2C: Device.DEVICE_I2CS,
    TransportType.FTDI_4222: Device.DEVICE_I2CS
}



# FTDI classes 
class DeviceInfo(ctypes.Structure):
    ''' FTDI device information structure '''
    _fields_ = [
        ('Flags', ctypes.c_ulong),
        ('Type', ctypes.c_ulong),
        ('ID', ctypes.c_ulong),
        ('LocID', ctypes.c_ulong),
        ('SerialNumber', ctypes.c_ubyte*16),
        ('Description', ctypes.c_ubyte*64),
        ('ftHandle', ctypes.c_void_p)]
    

class ChannelConfig(ctypes.Structure):
    ''' FTDI channel configuration structure '''
    _fields_ = [("ClockRate", ctypes.c_uint32),
                ("LatencyTimer", ctypes.c_uint8),
                ("Options", ctypes.c_uint32),
                ("Pins", ctypes.c_uint32),
                ("reserved", ctypes.c_uint16)]
    

# i2c
class I2c_ChannelConfig(ctypes.Structure):
    _fields_ = [("ClockRate", ctypes.c_uint32),
                ("LatencyTimer", ctypes.c_uint8),
                ("Options", ctypes.c_uint32)]
    