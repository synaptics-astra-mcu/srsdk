"""
This module provides a CLI tool for Synaptics devices. It allows the user to communicate with the device via UART,
SPI or I2C transport protocols. The tool provides options to update firmware, perform ROM and FW operations.
The main entry point is the `main_menu()` function, which initializes the CLI and parses the command line arguments.The
`switch_to_script_directory()` function changes the current working directory to the directory containing the script.
"""
import sys
import colorama
from colorama import Fore

from common.util import *
from common.config import *
from common.common_classes import TransportType
# from common.log_infra.internal_logger import *

from services.Rom.romApi import *
from services.Rom.romCommands import *
from services.Fw.fwApi import *
from transports.transport_utils import initialize_transport


def main_menu():
    """main menu entrypoint."""
    get_current_synatoolkit_version()
    colorama.init()
    parser = init_arg_parser()
    
    # for debug purposes only!
    if config_manager.get_config('DEBUG_MODE'):
        command_line = ['--fw', '--uart', '--comport', 'COM15', '--baudrate', '230400']
        
        args = parser.parse_args(command_line)
        # log_info(EventType.SynaToolKit_Run, "Application runs in Debug mode")
    else:
        args = parser.parse_args()
        # log_info(EventType.SynaToolKit_Run, "Application runs in Release mode")
    
    check_args_dependencies(args, parser)

    transport_type = None
    device_name = None
    baudrate = None
    
    if args.spi:
        transport_type = TransportType.SPI
        args.uart = False
    elif args.i2c:
        transport_type = TransportType.I2C
        args.uart = False
    elif args.ft4222:
        transport_type = TransportType.FTDI_4222
    elif args.uart:
        transport_type = TransportType.UART
    elif args.usb_cdc:
        transport_type = TransportType.USB_CDC
    else:
        if args.simulation:
            config_manager.set_config('TRANSPORT_SIMULATION', True)
        else:
            print(Fore.RED, "Must specify transport: --uart | --spi | --i2c | --usb_cdc | --ft4222")
            parser.print_usage()
            sys.exit(-1)

    try:
        if args.advance:
            config_manager.set_config('ADVANCE', True)
        if args.developer:
            config_manager.set_config('DEVELOPER_MODE', True)
        if args.rom_key:
            config_manager.set_config('ROM_KEY', True)
        if args.b0protocol:
            config_manager.set_config('B0PROTOCOL', True)
        if args.c0protocol:
            config_manager.set_config('C0PROTOCOL', True)
        if args.hostapi04:
            config_manager.set_config('HOST_API_04', True)
        if args.tahitiprotocol:
            config_manager.set_config('TAHITIPROTOCOL', True)
        if args.comport:
            device_name = args.comport
        if args.baudrate:
            baudrate = args.baudrate
            config_manager.set_config('TRANSPORT_BAUDRATE', baudrate)
        # override baudrate if i2c speed is specified
        if args.i2cspeed:
            baudrate = args.i2cspeed

        if args.rom is True:
            args.fw = False
            if baudrate is None:
                if transport_type == TransportType.I2C:
                    baudrate = I2C_SPEED
                else:
                    baudrate = ROM_DEFAULT_BAUD_RATE
            config_manager.set_config('TRANSPORT_BAUDRATE', baudrate)
            
        main_transport = initialize_transport(transport_type, comPort=device_name, baudRate=baudrate, channel=args.channel)
        connection_status = main_transport.connect(is_rom=args.rom)

        if connection_status is True:
            if args.fw:
                fwApi(fw_main_transport=main_transport)
            if args.rom:
                romApi(rom_main_transport=main_transport)
        else:
            print(Fore.RED + 'Failed to connect to ' + main_transport.get_transport_name() + Style.RESET_ALL)
            
    except Exception as ex:
        print(Fore.YELLOW + str(ex) + Style.RESET_ALL)
        # log_error(EventType.Error, str(ex))
        sys.exit(-1)


def switch_to_script_directory():
    # Get the absolute path of the current script (the one calling this function)
    script_path = os.path.abspath(__file__)
    # Get the directory path containing the script
    script_directory = os.path.dirname(script_path)
    # Change the current working directory to the script directory
    os.chdir(script_directory)
    

if __name__ == '__main__':
    try:
        switch_to_script_directory()
        main_menu()
    except KeyboardInterrupt:
        print('Application stopped by user')
