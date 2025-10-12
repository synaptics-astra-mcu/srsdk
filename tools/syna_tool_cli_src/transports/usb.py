
import serial
import usb.core

from colorama import Fore, Style

from serial.tools import list_ports


from common.exceptions import *
from common.common_classes import *
from common.config import *

if IS_WINDOWS_OS:
    import win32com.client
    from winusbcdc import ComPort
else:
    print(f'unsupported library in current OS: winusbcdc and win32com, in file {__file__}')

# ==================== CDC class of device ====================
# This class can be used both as Transport and as logger device


class USBTransport(TransportInterface):
    def __init__(self, comPort=-1):
        super().__init__(transType=TransportType.USB_CDC)
        self.device = None
        self.dev = None
        if comPort is not None:
            self.comPort = comPort

    def connect(self, is_rom=False)->bool:
        # list of USB devices under : Universal Serial Bus devices
        device_name = self.list_usb_devices('CDC')
        if device_name is not None:
            for device in device_name:
                # if COM port usb device is found
                if device[-1] == str(self.comPort):
                    self.sp = ComPort(name=device, vid=None, pid=None)
                    self.dev = self.sp.device
                    return True
        else:
            # print(Fore.YELLOW + 'No USB device was detected' + Style.RESET_ALL)
            print('List of Zadig devices:', device_name)

        pid = TARGET_PID
        vid = TARGET_VID
        
        if config_manager.get_config('TAHITIPROTOCOL') is True:
            pid = TL_TARGET_PID
            vid = TL_TARGET_VID

        # Find the COM port of the device specified by vid and pid
        found_port = self.find_com_port(vid, pid)
        if found_port:
            self.sp = serial.Serial(found_port)
            print(f"COM port found: {found_port}")
            return True
        else:
            print(Fore.YELLOW + 'No USB device was detected' + Style.RESET_ALL)
            print(Fore.YELLOW + 'Make sure USB cable is plugged' + Style.RESET_ALL)
            print(Fore.YELLOW + 'Reset chip' + Style.RESET_ALL)
            print(Fore.YELLOW + 'Verify that you have usb devices connected' + Style.RESET_ALL)
            return False

    def write(self, data):
        status = self.sp.write(data)
        return status
        # self.sp.write(bytes(data))
        # self.device.write(0x04, data)

    def read(self, numBytes) -> bytes:
        data = self.sp.read(numBytes)
        # data = self.device.read(0x84, numBytes)
        return data

    def set_timeout(self, timeout):
        self.sp.timeout = timeout
        pass

    def is_connected(self):
        return hasattr(self, 'sp') and self.sp is not None and self.sp.is_open

    def dispose(self):
        super().dispose()

    def list_usb_devices(self, target_name):
        # Create a connection to the WMI service
        wmi = win32com.client.GetObject("winmgmts:")

        # Query for all devices in the Win32_PnPEntity class
        devices = wmi.ExecQuery("SELECT * FROM Win32_PnPEntity")

        if not devices:
            print("No devices found.")
            return

        found_devices = []
        for device in devices:
            if device is not None:
                device_name = device.Caption
                if device_name is not None:
                    if target_name in device_name:
                        found_devices.append(device_name)
        return found_devices

    # Find the COM port of the device specified by vid and pid
    def find_com_port(self, vid, pid):
        com_ports = list(serial.tools.list_ports.comports())

        for port, desc, hwid in com_ports:
            if vid in hwid and pid in hwid:
                if config_manager.get_config('TAHITIPROTOCOL') is True:
                    return port
                if "LOCATION" in hwid and hwid.split("LOCATION=")[1].endswith("2"):
                    return port

        print("No matching COM port found.")
        return None
