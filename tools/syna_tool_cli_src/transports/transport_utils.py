
import sys
from serial import SerialException

from common.exceptions import * 
from common.common_classes import *
from common.config import *

from transports.uart import *
from transports.usb import *
from transports.spi import *
from transports.i2c import *
from transports.i2c_ft4222h import *
from transports.dummy_transport import *

from colorama import Fore


# TODO: we should not pass comPort or baudRate to abstract function
def initialize_transport(transportType=TransportType.UART, comPort=None, baudRate=None, channel=-1) -> TransportInterface:
    """Initializes the transport layer based on the specified transport type."""
    if config_manager.get_config('TRANSPORT_SIMULATION') is True:
        print(Fore.YELLOW, 'Using SIMULATION')
        dummy_transport = DummyTransport()
        return dummy_transport
    
    try:
        if transportType == TransportType.UART:
            try:
                if baudRate is None:
                    baudRate = DEFAULT_BAUD_RATE
                transport = UARTTransport(comPort=comPort, baudRate=baudRate)
            except SerialException as exception:
                raise DeviceError(transportType.value) from exception
        elif transportType == TransportType.USB_CDC:
            transport = USBTransport()
        elif transportType == TransportType.SPI:
            transport = SPITransport(baudRate=baudRate, channel=channel)
        elif transportType == TransportType.FTDI_4222:
            baudRate = I2C_SPEED
            transport = Ft4222I2cTransport(baudRate=baudRate)
        elif transportType == TransportType.I2C:
            transport = I2CTransport(baudRate=baudRate, channel=channel)
        else:
            raise UnknownTransportError('Not supported transport type:' + transportType.value)

        print(f'Using {transportType.value} transport')
        return transport
        
    except UnknownTransportError as e_x:
        print(Fore.RED, 'unknown transport specified:', str(e_x))
        sys.exit(-1)
    except DeviceError as e_x:
        print(Fore.RED, 'could not open serial port:', str(e_x))
        sys.exit(-1)
    except SyncError as e_x:
        print(Fore.RED, 'UART baudRate detection failed press reset button and retry (got response: "{}")'
              .format(e_x.resp.hex()), str(e_x))
        sys.exit(-1)
    except Exception as e_x:
        print(Fore.RED, str(e_x))
        sys.exit(-1)
