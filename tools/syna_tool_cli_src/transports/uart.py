import serial
import serial.tools.list_ports
from serial import SerialException

import time
from threading import Thread, Event
from colorama import Fore, Back, Style

from common.exceptions import * 
from common.common_classes import *
from common.config import *


class UARTTransport(TransportInterface):
    ''' UART transport class for UART communication with the device'''
    def __init__(self, comPort=None, baudRate=None):
        super().__init__(transType=TransportType.UART)

        self.readTimeout = DEFAULT_UART_READ_TIMEOUT

        self.comPort = comPort
        if IS_WINDOWS_OS:
            self.comPort = comPort.upper()

        self.baudrate = baudRate

        self.serial_device = None
        self.connection_alive = False

        self.simulation_mode = False
        if config_manager.get_config('TRANSPORT_SIMULATION') is True:
            self.simulation_mode = True

        self.stop_thread = Event()
        self.connection_checker_thread = Thread(target=self.check_device_is_connected_background, daemon=True)

    @staticmethod
    def is_com_port_available(com_port):
        """Check if the specified COM port is available."""
        available_ports = [port.device for port in serial.tools.list_ports.comports()]
        return com_port in available_ports

    def set_timeout(self, timeout):
        self.serial_device.timeout = timeout

    def flushUartFifo(self):
        self.serial_device.flushInput()

    def check_device_is_connected_background(self):
        """Background thread function to check if the COM port is still available."""
        while not self.stop_thread.is_set():
            if self.is_com_port_available(self.comPort):
                self.connection_alive = True
            else:
                print(Fore.RED + f'Connection with {self.serial_device.port} lost. Device not availiable.' + Style.RESET_ALL)
                self.connection_alive = False
                self.dispose()
            time.sleep(0.1)

    def connect(self, is_rom=False) -> bool:
        if self.comPort is None and is_rom is True:
            # TODO: this is not clear
            if self.scan_uart_ports() != None:
                return True
        else:
            if self.comPort is None:
                print(Fore.RED, 'Please specify com port:')
                raise
            try:
                self.serial_device = serial.Serial(self.comPort,  self.baudrate)
                self.serial_device.flushInput()
            except Exception as e:
                raise Exception('Could not open com port:' + self.comPort + '\n' + str(e))
            
            self.serial_device.timeout = 0.1
            is_synced = False
            sync_time_cnt = 0
            while is_synced is False and is_rom is True:
                time.sleep(0.25)
                print('.', end='', flush=True)
                sync_time_cnt += 1
                self.serial_device.flushInput()
                is_synced = self.sync()
                if sync_time_cnt == 5:
                    print(Fore.YELLOW + '\nINFO: Current interface is ROM' + Style.RESET_ALL)
                    print(Fore.YELLOW + 'Please press on board reset button for auto baud rate detection'
                          + Style.RESET_ALL)
            self.serial_device.flushInput()
            self.serial_device.timeout = DEFAULT_UART_READ_TIMEOUT

            # Start the background thread after successful connection
            self.connection_alive = True
            self.stop_thread.clear()
            self.connection_checker_thread.start()
            return True

    def is_connected(self) -> bool:
        try:
            if self.serial_device and self.serial_device.isOpen():
                return True
            else:
                return False
        except Exception as ex:
            print('ERROR:' + self.get_transport_name() + ' not connected', ex)
            return False
    
    def read(self, numBytes) -> bytes:
        return self.serial_device.read(numBytes)

    def write(self, data):
        if self.simulation_mode:
            return

        try:
            if self.serial_device and self.serial_device.isOpen():
                self.serial_device.write(data)
        except SerialException as e:
            print(f'Error writing to {self.serial_device.port}: {str(e)}')

    def sync(self):
        syncOk = b'OK\n'
        self.serial_device.write(b'\x00' * 20)
        resp = self.serial_device.read(4)  # b'OK\n'
        if resp == syncOk:
            return True
        else:
            rom_version = get_rom_version_command_bytes()
            self.serial_device.write(rom_version)
            time.sleep(0.2)
            resp = self.serial_device.read(8)
            if config_manager.get_config('ADVANCE') is True:
                print('ROM response:', end='')
                print(''.join('{:02x}'.format(x) for x in resp))
            if resp:
                if resp[0] == 0x5B:
                    return True
            else: # if no response, Test to warn the user to select the correct chip version
                self.serial_device.write(ROM_VERSION_B0_WR)
                time.sleep(0.2)
                resp = self.serial_device.read(8)
                little_endian_resp = resp[::-1]
                if little_endian_resp[0:4] == ROM_VERSION_B0_RD:
                    print (Fore.YELLOW + 'INFO: make sure you select the correct chip version' + Style.RESET_ALL)
                else:
                    self.serial_device.write(ROM_VERSION_C0_WR)
                    time.sleep(0.2)
                    resp = self.serial_device.read(8)
                    little_endian_resp = resp[::-1]
                    if little_endian_resp[0:4] == ROM_VERSION_C0_RD:
                        print(Fore.YELLOW + 'INFO: make sure you select the correct chip version' + Style.RESET_ALL)
                        
            return False

    def scan_uart_ports(self):
        scannedAllPort = False
        exceptionOccurred = False

        # Get a list of all available serial ports
        ports = list(serial.tools.list_ports.comports())

        print('scanning for UART COM ports:')
        time.sleep(0.5)
        
        is_synced = False
        sync_time_cnt = 0
        
        while is_synced is False:
            time.sleep(0.5)
            print('.', end='', flush=True)
            sync_time_cnt += 1
            if sync_time_cnt == 10 and exceptionOccurred is True:
                print(Fore.YELLOW + '\n Make sure the comport is not used by other program' + Style.RESET_ALL)

            for index, port in enumerate(ports):
                if index >= 2:  # Start from the 3rd port (index 2)
                    try:
                        self.serial_device = serial.Serial(port.device, baudrate=self.baudrate)
                        self.serial_device.timeout = 0.1
                        is_synced = self.sync()
                        if is_synced is True:
                            print('\nConnected to port:', port.device)
                            return port.device
                    except (OSError, serial.SerialException):
                        exceptionOccurred = True
                        pass
                    
            if scannedAllPort is False:
                scannedAllPort = True
                print(Fore.YELLOW + 'INFO: Current interface is ROM' + Style.RESET_ALL)
                print(Fore.YELLOW + 'Please press on board reset button for auto baud rate detection' + Style.RESET_ALL)

    def dispose(self):
        try:
            # Stop the background thread
            if self.stop_thread:
                self.stop_thread.set()

            if self.serial_device and self.serial_device.isOpen():
                self.serial_device.close()
                print(f'Disconnected from {self.serial_device.port}.')
        except serial.SerialException as e:
            print(f'Error disconnecting from {self.serial_device.port}: {str(e)}')
        
        super().dispose()
