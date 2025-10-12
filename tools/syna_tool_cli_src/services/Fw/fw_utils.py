from colorama import Fore, Style
from common.util import *
from enum import IntEnum


def is_digit_or_special_format(value) -> bool:
    '''Check if the value is a digit or a special format (e.g., 'A1')'''
    return str(value).isdigit() or re.match(r'[A-Z]\d+', str(value))


def verify_params(param) -> bool:
    '''Verify the header parameters'''
    if len(param) < 4:
        print(Fore.YELLOW + 'INFO: Header parameters are missing' + Style.RESET_ALL)
        return False

    # Check if the parameters are digits or special format
    for index, val in enumerate(param):
        if index < 4:
            if not is_digit_or_special_format(val):
                print(Fore.YELLOW + f"INFO: '{val}' is not a digit." + Style.RESET_ALL)
                return False
        else:
            if not (str(val).isdigit() or isinstance(val, str)):
                print(Fore.YELLOW + f"INFO: '{val}' is not a digit or string." + Style.RESET_ALL)
                return False
            elif re.match(r'[A-Z]\d+', str(val)):
                print(Fore.YELLOW + f"INFO: '{val}' is a special format and not allowed." + Style.RESET_ALL)
                return False
    return True

def process_internal_list(params, index) -> tuple:
    '''Process the internal list of parameters'''
    format_string = ''
    value_list = []
    dataLen = 0
    
    while index < len(params):
        value = params[index]

        if isinstance(value, bytes):
            # Byte array (list of bytes)
            value_list.extend(value)
            byte_format = convert_byte_array_to_format(value)
            format_string += byte_format
            index += 1
            dataLen += len(value)
        elif isinstance(value, str):
            next_byte = params[index + 1]
            format_string += value
            value_list.append(next_byte)
            index += 2
            if value == 'Q':
                dataLen += 8
            elif value == 'I':
                dataLen += 4
            elif value == 'H':
                dataLen += 2
        else:
            length, valFormat = get_word_format(value)
            format_string += valFormat
            dataLen += length
            value_list.append(value)

            index += 1
    return format_string, value_list, dataLen


def convert_byte_array_to_format(byte_array)-> str:
    ''' Convert the byte array to a packed format string (e.g., 'BBBB' for 4 bytes) '''
    format_string = 'B' * len(byte_array)
    return format_string


def get_word_format(value) -> tuple:
    '''Get the format and length of the value (e.g., 'B' for 1 byte, 'H' for 2 bytes)'''
    if isinstance(value, int):
        if 0 <= value <= 0xFF:  # 16-bit word range is from 0 to 65535
            return 1, 'B'
        elif 0xFF < value <= 0xFFFF:  # 16-bit word range is from 0 to 65535
            return 2, 'H'  # Unsigned short (16-bit)
        elif 0xFFFF < value <= 0xFFFFFFFF:
            return 4, 'I'  # Unsigned int (32-bit)
        else:
            return 8, 'Q'  # Unsigned long (64-bit)
    elif isinstance(value, str):
        return len(str), 's'  # String
    else:
        raise ValueError("Unsupported data type.")


def calculate_crc(data) -> int:
    '''Calculate the CRC-16/CCITT-FALSE of the data'''
    crc = 0xFFFF  # initial value of the CRC register
    for byte in data:
        crc ^= (byte << 8)  # XOR the current byte with the CRC register
        for _ in range(8):
            if crc & 0x8000:  # check if the MSB (most significant bit) is set
                crc = (crc << 1) ^ 0x1021  # perform the XOR operation with the polynomial
            else:
                crc <<= 1  # shift the CRC register to the left
        crc &= 0xFFFF  # ensure that the CRC register remains 16 bits
    return crc


def switch_status(status_code) -> str:
    '''Switch the status code to a status message'''
    status_dict = {
        0: "uninit",
        1: "stopped",
        2: "active",
        3: "muted"
    }
    return status_dict.get(status_code, "unknown")


class FlashErrorCode(IntEnum):
    SUCCESS = 0x0
    API_CALLED_WITHOUT_START = 0x01
    OFFSET_OUT_OF_RANGE = 0x02
    XSPI_NOT_INITIALIZED = 0x03
    INVALID_DATA_SIZE = 0x04
    RECEIVED_DATA_CORRUPTED = 0x05
    FAILED_TO_WRITE_TO_FLASH = 0x06
    FAILED_TO_CHANGE_SECTOR_RW_MODE = 0x07
    FAIL_TO_ERASE_FLASH_SECTOR = 0x08
    FAILED_TO_WRITE_DATA_TO_FLASH = 0x09
    FAILED_TO_READ_DATA = 0x0A
    NOT_SUPPORTED = 0x0B
    INIT_VAL = 0xFF
    

def handle_flash_error_codes(status)-> bool:
    '''Handle the flash error codes. Print the error message and return False if an error is detected.'''
    if status is False:
        return False
    status = byte_array_to_dword(status)

    if status == FlashErrorCode.SUCCESS:
        return True
    if status == FlashErrorCode.API_CALLED_WITHOUT_START:
        print(Fore.YELLOW + "\nError: FW API called without start command" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.OFFSET_OUT_OF_RANGE:
        print(Fore.YELLOW + "\nError: FW Offset out of range" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.XSPI_NOT_INITIALIZED:
        print(Fore.YELLOW + "\nError: FW xSPI not initialized" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.INVALID_DATA_SIZE:
        print(Fore.YELLOW + "\nError: FW Invalid data size" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.RECEIVED_DATA_CORRUPTED:
        print(Fore.YELLOW + "\nError: FW Received data corrupted" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.FAILED_TO_WRITE_TO_FLASH:
        print(Fore.YELLOW + "\nError: FW Failed to write to flash" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.FAILED_TO_CHANGE_SECTOR_RW_MODE:
        print(Fore.YELLOW + "\nError: FW Failed to change sector to read-write mode" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.FAIL_TO_ERASE_FLASH_SECTOR:
        print(Fore.YELLOW + "\nError: FW Fail to erase flash sector" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.FAILED_TO_WRITE_DATA_TO_FLASH:
        print(Fore.YELLOW + "\nError: FW Failed to write data to flash" + Style.RESET_ALL)
        return False
    elif status == FlashErrorCode.FAILED_TO_READ_DATA:
        print(Fore.YELLOW + "\nError: FW Failed to read data" + Style.RESET_ALL)
        return False
    else:
        print(Fore.RED + "\nError: FW unrecognized error")
        return False


class FW_UPDATE_RC(IntEnum):
    '''Firmware update error codes'''
    FW_UPDATE_RC_OK = 0
    FW_UPDATE_RC_START_OPCODE_BAD_STATE = 1
    FW_UPDATE_RC_WRITE_OPCODE_BAD_STATE = 2
    FW_UPDATE_RC_FINISH_OPCODE_BAD_STATE = 3
    FW_UPDATE_RC_INSTALL_OPCODE_BAD_STATE = 4
    FW_UPDATE_RC_ACCEPT_OPCODE_BAD_STATE = 5
    FW_UPDATE_RC_REJECT_OPCODE_BAD_STATE = 6
    FW_UPDATE_RC_CLEAN_OPCODE_BAD_STATE = 7
    FW_UPDATE_RC_DEPENDENCY_CHECK_ERR = 8
    FW_UPDATE_RC_FW_POST_ERR = 9
    FW_UPDATE_RC_APP_POST_ERR = 10
    FW_UPDATE_RC_GET_NVM_ERR = 11
    FW_UPDATE_RC_SET_NVM_ERR = 12
    FW_UPDATE_RC_WRITE_ERR = 13
    FW_UPDATE_RC_ERS_STORAGE_ERR = 14
    FW_UPDATE_RC_NOT_SUPPORTED = 15
    FW_UPDATE_RC_INIT_VAL = 0xFF



def handle_fw_update_failure(failure_code) -> bool:
    '''Handle the firmware update failure reasons. Print the failure reason and return False if a failure is detected.'''
    try:
        failure = FWUpdateFailReason(failure_code)
        if failure == FWUpdateFailReason.NO_FAILURE:
            return True
        else:
            failure_name = failure.name.replace('FW_UPDATE_FAIL_REASON_', '').capitalize().replace('_', ' ')
            print(f"Failure: {failure_name}")
            return False
    except ValueError:
        print(f"Unknown failure code: {failure_code}")
        return False

class HostApiErrorCode(IntEnum):
    '''Host API error codes'''
    INVALID_CRC = 0x01
    SERVICE_ID_NOT_FOUND = 0x02
    OPCODE_FAILURE = 0x03
    EMPTY_EVENT_BUFFER = 0x04


def handle_host_api_errors(status) -> bool:
    '''Handle the host API error codes. Print the error message and return False if an error is detected.'''
    status = byte_array_to_dword(status[:4])
    if status == HostApiErrorCode.INVALID_CRC:
        print(Fore.YELLOW + "\nError: FW Invalid CRC" + Style.RESET_ALL)
        return True
    if status == HostApiErrorCode.SERVICE_ID_NOT_FOUND:
        print(Fore.YELLOW + "\nError: FW Service ID not found" + Style.RESET_ALL)
        return True
    if status == HostApiErrorCode.OPCODE_FAILURE:
        print(Fore.YELLOW + "\nError: FW Opcode failure / not found" + Style.RESET_ALL)
        return True
    if status == HostApiErrorCode.EMPTY_EVENT_BUFFER:
        print(Fore.YELLOW + "\nError: FW Empty event buffer" + Style.RESET_ALL)
        return True
    return False

class FWUpdateFailReason(IntEnum):
    NO_FAILURE = 0           # No failure
    START = 1                # Start failure
    WRITE = 2                # Write failure
    FINISH = 3               # Finish failure
    INSTALL = 4              # Install failure
    CANCEL = 5               # Cancel failure
    REBOOT = 6               # Reboot failure
    ACCEPT = 7               # Accept failure
    REJECT = 8               # Reject failure
    CLEAN = 9                # Clean failure
    GET_INFO = 10            # Get info failure
    GET_STATE = 11           # Get state failure
    LAST = 12                # End of list (placeholder)


class FWUSOpcode(IntEnum):
    '''Firmware update operation codes'''
    FWUS_OPCODE_START = 0x01                    # Start a firmware update operation
    FWUS_OPCODE_WRITE = 0x02                    # Write all or part of the firmware image
    FWUS_OPCODE_FINISH = 0x03                   # Completed preparation of a candidate firmware image
    FWUS_OPCODE_INSTALL = 0x04                  # Start installation of a candidate firmware image
    FWUS_OPCODE_CANCEL = 0x05                   # Abandon a firmware image that is being prepared
    FWUS_OPCODE_REBOOT = 0x06                   # Software reboot of the system
    FWUS_OPCODE_ACCEPT = 0x07                   # Accept a new firmware image
    FWUS_OPCODE_REJECT = 0x08                   # Abandon an installation
    FWUS_OPCODE_CLEAN = 0x09                    # Erase the NVM storage
    FWUS_OPCODE_GET_INFO = 0x0A                 # Get information on firmware
    FWUS_OPCODE_GET_STATE = 0x0B                # Get current state of firmware update process
    FWUS_OPCODE_GET_COMPONENT_STATE = 0x0C      # Get current state of firmware update process
    FWUS_OPCODE_GET_FAILURE = 0x0D              # Get failure details of the firmware update process
    FWUS_OPCODE_GET_COMPONENT_FAILURE = 0x0E    # Get failure details of the firmware update process

    def description(self) -> str:
        descriptions = {
            self.FWUS_OPCODE_START: "Start a firmware update operation",
            self.FWUS_OPCODE_WRITE: "Write all or part of the firmware image",
            self.FWUS_OPCODE_FINISH: "Completed preparation of a candidate firmware image",
            self.FWUS_OPCODE_INSTALL: "Start installation of a candidate firmware image",
            self.FWUS_OPCODE_CANCEL: "Abandon a firmware image that is being prepared",
            self.FWUS_OPCODE_REBOOT: "Software reboot of the system",
            self.FWUS_OPCODE_ACCEPT: "Accept a new firmware image",
            self.FWUS_OPCODE_REJECT: "Abandon an installation",
            self.FWUS_OPCODE_CLEAN: "Erase the NVM storage",
            self.FWUS_OPCODE_GET_INFO: "Get information on firmware",
            self.FWUS_OPCODE_GET_STATE: "Get current state of firmware update process",
            self.FWUS_OPCODE_GET_COMPONENT_STATE: "Get current state of component update process",
            self.FWUS_OPCODE_GET_FAILURE: "Get failure details of the firmware update process",
            self.FWUS_OPCODE_GET_COMPONENT_FAILURE: "Get failure details of the component update process",

        }
        return descriptions[self]
    
class FWUSState(IntEnum):
    '''Firmware update state codes'''
    FWUS_STATE_READY = 0       # State Machine is Ready
    FWUS_STATE_WRITING = 1     # State Machine is Writing
    FWUS_STATE_CANDIDATE = 2   # State Machine is Candidate
    FWUS_STATE_STAGED = 3      # State Machine is Staged
    FWUS_STATE_TRIAL = 4       # State Machine is Trial
    FWUS_STATE_REJECTED = 5    # State Machine is Rejected
    FWUS_STATE_FAILED = 6      # State Machine is Failed
    FWUS_STATE_UPDATED = 7     # State Machine is Updated
    FWUS_STATE_LAST = 8        # End of list

    def description(self) -> str:
        descriptions = {
            self.FWUS_STATE_READY: "FW State Machine is Ready",
            self.FWUS_STATE_WRITING: "FW State Machine is Writing",
            self.FWUS_STATE_CANDIDATE: "FW State Machine is Candidate",
            self.FWUS_STATE_STAGED: "FW State Machine is Staged",
            self.FWUS_STATE_TRIAL: "FW State Machine is Trial",
            self.FWUS_STATE_REJECTED: "FW State Machine is Rejected",
            self.FWUS_STATE_FAILED: "FW State Machine is Failed",
            self.FWUS_STATE_UPDATED: "FW State Machine is Updated",
            self.FWUS_STATE_LAST: "End of list",
        }
        return descriptions[self]

