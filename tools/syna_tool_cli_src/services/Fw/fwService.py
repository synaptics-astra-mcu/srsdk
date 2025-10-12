import math
import time
from ctypes import *
from threading import Lock

from common.common_classes import *
from common.util import *
from common.config import *
from common.exceptions import *
from common.flashIDsDB import *
from services.Fw.fwCommands import *
from services.Fw.fw_utils import *
from services.Fw.fw_audio_utils import *
from transports.uart import *


uart_lock = Lock()

def verify_header_received(headerLen, header, sync, cmd, transports):
    # Test if the header was received; break the while loop if it did
    if len(header) == headerLen:
        if len(sync) == SYNC_LEN or config_manager.get_config('HOST_API_04') is True:
            cmdHeadStart = 2  # Skip SYNC bytes
            cmdBytes = [x for x in cmd]
            if cmdBytes[cmdHeadStart] is not header[0] or cmdBytes[cmdHeadStart+1] is not header[1]:
                if handle_host_api_errors(header):
                    return True
                else:
                    print(Fore.YELLOW + '\nNACK')
                    print(Fore.YELLOW + 'Sent Header:      ', end='')
                    print(Fore.YELLOW + ''.join('{:02x} '.format(x) for x in cmdBytes[2:]))
                    print(Fore.YELLOW + 'Reception Header: ', end='')
                    print(Fore.YELLOW + ''.join('{:02x} '.format(x) for x in header))
                    print(Fore.YELLOW + 'First 2 bytes of reception header should be the same as the sent header')
                    if transports == UARTTransport:
                        transports.flushUartFifo()
                    return False
            else:
                return True
        else:
            return False
    else:
        return False


class SabreFwService(ServiceInterface):
    def __init__(self, transport: TransportInterface):
        super().__init__(serviceType=ServiceType.FW)
        self.transport = transport
        self.updated_image_ids = []

        if config_manager.get_config('DEVELOPER_MODE') is True:
            # set developer timeout for UART
            self.setTimeout(DEVELOPER_UART_READ_TIMEOUT)

    def setTimeout(self, timeout):
        self.transport.set_timeout(timeout)

    def make_sw_reset(self):
        # set the jump address to Boot ROM 041B entry point
        self.check_xfer(FwWriteWordToMemoryCommand(0x3001ffec, 0x110018d5))
        # write the SW Reset cmd
        self.check_xfer(FwWriteWordToMemoryCommand(0x58130600, 1))

    # TODO: this function returns boolean, bytearray or None. It should return only one type
    def dispatchCommand(self, cmd: FwCommand, printRead=True):
        # Legacy Header format - v0.3
        # ----------------------------------------------------------------------------#
        # reserved | ACK | No_resp | service ID | opcode | data length | header CRC   #
        #    2b    |  1b |    1b   |     6b     |   6b   |     16b     |   16b        #
        # ----------------------------------------------------------------------------#

        # New Header format - v0.4
        # ----------------------------------------------------#
        #  ACK | No_resp | service ID | opcode | data length  #
        #   1b |    1b   |     6b     |   8b   |     32b      #
        # ----------------------------------------------------#

        if config_manager.get_config('HOST_API_04') is True:
            HEADER_LEN = 8
        else:
            HEADER_LEN = 6

        with uart_lock:
            self.transport.write(cmd.payload)
            if self.transport.transportType == TransportType.I2C:
                time.sleep(0.5)
            if cmd.ack == 1:
                ack_header = self.transport.read(HEADER_LEN)
                arrayPrint(ack_header)
            if cmd.noResp != 0:
                return None
            try:
                header_sync_bytes = self.transport.read(HEADER_LEN)
                if config_manager.get_config('DEVELOPER_MODE') is True:
                    print('RX:', end='')
                    print(' '.join('{:02x}'.format(x) for x in header_sync_bytes))

                if config_manager.get_config('HOST_API_04') is True:
                    sync = header_sync_bytes[0:2]
                    header = header_sync_bytes[2:]
                    headerSize = HEADER_LEN - len(SYNC_BYTES)
                else:
                    sync = SYNC_BYTES
                    header = header_sync_bytes
                    headerSize = HEADER_LEN
            except (OSError, serial.SerialException):
                raise Exception('Cannot write to transport: ' + self.transport.get_transport_name() +
                                '\nCheck device connection')
            
            if verify_header_received(headerSize, header, sync, cmd, self.transport) is True:
                dataLength = header[3] * 0x100 + header[2]
                if dataLength != 0:
                    try:
                        data = self.transport.read(dataLength)
                        if config_manager.get_config('DEVELOPER_MODE') is True:
                            print('RX:', end='')
                            print(' '.join('{:02x}'.format(x) for x in data))
                        if printRead is True:
                            print(Fore.LIGHTYELLOW_EX + cmd.commandName,
                                  'successfully acknowledged' + Style.RESET_ALL)

                        return data
                    except Exception as e:
                        print(f'cannot get response for {cmd.commandName}', e)
                        pass
                elif cmd.noResp == RESPONSE:
                    return header
            return False

    def verify_state(self, image_id):
        if image_id == 0:
            fwState = self.check_xfer(FWUS_CommandGetState(), False)
        else:
            fwState = self.check_xfer(FWUS_CommandGetComponentState(image_id), False)
        if fwState is not False:
            if byte_array_to_dword(fwState) != FWUSState.FWUS_STATE_READY.value:
                print(Fore.YELLOW + f"Invalid state value: {fwState}" + Style.RESET_ALL)
                print(Fore.YELLOW + 'FW update ', FWUSState(byte_array_to_dword(fwState)).description() + Style.RESET_ALL)
                print(Fore.YELLOW + 'Start FW update from scratch? [y/n]' + Style.RESET_ALL)
                userChoice = input(Fore.GREEN + '>')
                if userChoice == 'y':
                    if self.check_xfer(FWUS_CommandClean(image_id), False) is False:
                        return False
                    if self.check_xfer(FWUS_CommandStart(image_id), False) is False:
                        return False
                    print(Fore.YELLOW + 'FW update started' + Style.RESET_ALL)
                    return True
                else:
                    return False
                     
    def get_fw_update_info(self):
        info = self.check_xfer(FWUS_CommandGetInfo())
        fw_udate_version = info[:4]
        max_write_num_byte = byte_array_to_dword(info[4:])
        print('FW update version:',  ' '.join('{:02x}'.format(x) for x in fw_udate_version))
        print('FW update max_packet_size:',  max_write_num_byte)
        if config_manager.get_config('TRANSPORT_SIMULATION') is True:
            return 256
        return max_write_num_byte

    def fw_update(self, firmware_file_path, image_id=0, auto_install=False):
        start_time = time.time()
        self.updated_image_ids = []
        try:
            with open(firmware_file_path, 'rb') as file:
                crc_calculator = CRC32()
                # Read the file header
                file_header = file.read(FILE_HEADER_SIZE)
                crc_calculator.update_crc32(file_header)
                magic, version, num_images = struct.unpack('<III', file_header)

                if magic != FILE_MAGIC_NUMBER:
                    print(Fore.RED + 'File structure not supported (No Magic number)' + Style.RESET_ALL)
                    return False
                else:
                    images = []
                    for _ in range(num_images):
                        img_desc = file.read(IMAGE_HEADER_SIZE)
                        crc_calculator.update_crc32(img_desc)
                        img_type, img_size, enabled, offset = struct.unpack('<IIII', img_desc)
                        if enabled:
                            images.append((img_type, img_size, offset))
                    final_crc = crc_calculator.finalize_crc32()
                    file_crc = file.read(WORD_SIZE)
                    if final_crc != byte_array_to_dword(file_crc):
                        print(Fore.RED + 'Wrong CRC on file header' + Style.RESET_ALL)
                        return False

                    chunk_size = self.get_fw_update_info()
                    for index, (img_type, img_size, offset) in enumerate(images):
                        file.seek(offset)
                        image_data = file.read(img_size)
                        if self.update_single_image(image_data, img_type, chunk_size):
                            if auto_install is True:  # Future feature
                                is_last_image = int(index == len(images) - 1)
                                if is_last_image:
                                    self.fw_update_install(True, img_type)
                        else:
                            print(f"Failed to update image type {img_type}")
                            return False

        except Exception as e:
            print(f"Error during firmware update: {e}")
            return False

        elapsed_time = time.time() - start_time
        print(f'\nAll updates completed successfully. Total programming time: {int(elapsed_time)} sec')
        return True

    def update_single_image(self, image_data, image_id, chunk_size):
        self.updated_image_ids.append(image_id)
        image_array = bytearray(image_data)
        image_size = len(image_array)
        padding = (AXI_PADDING - (image_size % AXI_PADDING)) % AXI_PADDING
        if padding:
            image_array.extend(b'\xFF' * padding)
            image_size += padding
        aligned_image_size = math.floor(image_size / SECTOR_SIZE) * SECTOR_SIZE

        print(f'\nStart flashing image ID {image_id}')
        status = self.check_xfer(FWUS_CommandStart(image_id), False)
        if not self.handle_fw_update_error(status, image_id):
            if not self.verify_state(image_id):
                return False

        # Mute developer printing
        developer_mode_status = config_manager.get_config('DEVELOPER_MODE')
        config_manager.set_config('DEVELOPER_MODE', False)

        for page_index, page_chunk in enumerate(divide_chunks(image_array, chunk_size), start=0):
            page_addr = page_index * chunk_size
            if page_addr % SECTOR_SIZE == 0:
                print_status(page_addr, 0, aligned_image_size, 'Flash Programming sector#', page_index // 16, True)

            page_bytes = bin_to_byte_array(page_chunk)
            status = self.check_xfer(FWUS_CommandFwWritePage(image_id, page_bytes), False)
            if not self.handle_fw_update_error(status, image_id):
                return False

        config_manager.set_config('DEVELOPER_MODE', developer_mode_status)  # Restore developer printing
        if developer_mode_status:
            print('\n')

        status = self.check_xfer(FWUS_CommandCompletedSuccessfully(image_id), False)
        return self.handle_fw_update_error(status, image_id)

    def clean_up_images(self):
        # Loop through all updated image IDs and clean each one
        for image_id in self.updated_image_ids:
            self.check_xfer(FWUS_CommandClean(image_id), False)
            print(f"Cleanup command sent for image ID {image_id}")

    def fw_update_install(self, reboot, image_id=0):
        self.transport.set_timeout(POLLING_UART_READ_TIMEOUT)  # Decrease timeout for polling
        if image_id == 0:
            fw_state = self.check_xfer(FWUS_CommandGetState(), False)
        else:
            fw_state = self.check_xfer(FWUS_CommandGetComponentState(image_id), False)

        state = FWUSState(byte_array_to_dword(fw_state))
        print(Fore.YELLOW + '\nFW update ' + state.description() + Style.RESET_ALL)

        if state == FWUSState.FWUS_STATE_CANDIDATE or state == FWUSState.FWUS_STATE_WRITING:
            print('Install in progress', end='')
            status = self.check_xfer(FWUS_CommandInstall(reboot), False)
            if not self.handle_fw_update_error(status, image_id):
                self.clean_up_images()
                return False

        # Wait and poll FW loading after restart
        time.sleep(0.1)
        if image_id == 0:
            state = self.poll(FWUS_CommandGetState)  # No arguments needed
        else:
            state = self.poll(FWUS_CommandGetComponentState, image_id)  # Pass image_id as an argument

        if state is not False:
            if byte_array_to_dword(state) == FWUSState.FWUS_STATE_TRIAL:
                if not self.check_xfer(FWUS_CommandAccept(), False):
                    self.clean_up_images()
                    return False
                # Verify FW functionality
                version = self.check_xfer(ReadVersionCommand())
                if version is False:
                    print('Upgrade install FAIL')
                    self.clean_up_images()
                else:
                    print('\nUpgrade install success, new version is:', ' '.join('{:02x}'.format(x) for x in version))
                    self.transport.set_timeout(DEFAULT_UART_READ_TIMEOUT)
                    self.clean_up_images()
            else:
                fw_state = FWUSState(byte_array_to_dword(state))
                print(Fore.YELLOW + f"Upgrade install FAIL, FW state is: {fw_state.description()}" + Style.RESET_ALL)
        else:
            print(Fore.RED + 'Cannot communicate with FW after reboot' + Style.RESET_ALL)
            return False

    # TODO: move HostApiCommand to fwCommands.py
    def buildCommand(self, param):
        class HostApiCommand(FwCommand):
            ack = param[0]
            noResp = param[1]
            serviceId = param[2]
            opcode = param[3]
            dataLength = 0
            index = 0

            if len(param) > 4:
                payload = param[4:]
                while index < len(payload):
                    value = payload[index]
                    if isinstance(value, int):
                        dataLength += math.ceil(value.bit_length() / 8)
                        index += 1
                    elif isinstance(value, str):
                        if value == 'H':
                            dataLength += 2
                        if value == 'I':
                            dataLength += 4
                        if value == 'Q':
                            dataLength += 8
                        index += 2
            if ack == 1 or noResp == 0:
                response = True
            else:
                response = False

            def __init__(self, *payload):
                super().__init__(*payload)

        try:
            data = self.check_xfer(HostApiCommand(param[4:]))
            if data is not None:
                arrayPrint(data)
        except Exception as e:
            print(Fore.RED + '\nCommand API error:' + Style.RESET_ALL)
            print(e)

    def readFlashId(self) -> tuple:
        status = self.check_xfer(FlashCommandReadid())
        if status is not False:
            if status == b'\x00\x00\x00\x00' or status == b'\x00\x00\x00':
                print(Fore.RED + 'Flash is corrupted' + Style.RESET_ALL)
                return False, False, False
            
            status = int.from_bytes(status, 'big')
            flashSize, flashType, flashId = flashLookup(status)
            print('FlashType is:', flashType)
            print('FlashSize is:', flashSize, 'Mbits')
            return flashSize, flashType, flashId
        return False, False, False

    def flashWrite(self, AddrOffset, pageChunk):
        if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
            FLASH_OFFSET = 0x3C000000
        else:
            FLASH_OFFSET = 0x60000000

        crc_calculator = CRC32()
        # Test if the area to be burn is erased
        for i in range(len(pageChunk) // 4):
            dword = self.check_xfer(FwReadWordFromMemoryCommand(FLASH_OFFSET + AddrOffset + i))
            if dword != b'\xFF\xFF\xFF\xFF':
                print(Fore.RED + 'Please Erase the area before writing' + Style.RESET_ALL)
                return False
        pageBytes = bin_to_byte_array(pageChunk)
        crc = crc_calculator.calculate_crc32(pageBytes)
        status = self.check_xfer(FlashCommandFwWritePage('I', int(AddrOffset), 'I', crc, pageBytes))
        if status != CMD_SUCCESS:
            return False
        return True

    # TODO: this function returns different data types. It should return only one type
    def check_xfer(self, cmd, printRead=True):
        '''Check if the command was sent and received correctly'''
        if config_manager.get_config('ADVANCE') is False:
            printRead = False
        resp = self.dispatchCommand(cmd, printRead)
        if resp:
            return resp
        if config_manager.get_config('TRANSPORT_SIMULATION') is False:
            if resp is False:
                print(Fore.RED + '\nNo response arrived:' + Style.RESET_ALL)
                return False
            else:
                return resp

    def get_fw_buffer_via_usb(self, usbLogger:UARTTransport):
        CHUNK_SIZE = 978
        startTime = time.time()
        receivedData = bytearray()
        print('stream fetching...')
        while True:
            usbLogger.set_timeout(1)
            recData = usbLogger.read(CHUNK_SIZE)
            if not recData:
                print('Reached end of recording (usb timeout)')
                break
            else:
                receivedData.extend(recData)
        if len(receivedData) != 0:
            print('data size=', len(receivedData))
            print('elapsed time for stream fetching:', int(time.time() - startTime), 'sec')
            if not os.path.exists('./out'):
                os.makedirs('./out')
            try:
                with open('./out/record.txt', 'wb') as f:
                    f.write(receivedData)
                parse_audio_stream('./out/record.txt')
            except Exception as e:
                print(f"Error: {e}")
        else:
            print('Could not read stream data from USB')

    def poll(self, func, *args, **kwargs):
        """
        Polls a function or a method until it returns a non-False result, up to 10 times.

        Parameters:
        func (callable): The function or method to call.
        *args: Positional arguments to pass to the callable.
        **kwargs: Keyword arguments to pass to the callable.

        Returns:
        The result of the callable if not False, otherwise False after 10 attempts.
        """
        for i in range(10):
            print('.', end='', flush=True)
            try:
                # Check if args or kwargs are empty and call the function without them if so
                if args or kwargs:
                    func_result = self.dispatchCommand(func(*args, **kwargs))
                else:
                    func_result = self.dispatchCommand(func())
            except TypeError as e:
                print(f"Error calling function: {e}")
                return False

            if func_result is not False:
                return func_result
        return False

    def handle_fw_update_error(self, error_code, image_id) -> bool:
        '''Handle the firmware update error codes. Print the error message and return False if an error is detected.'''
        w_error_code = 0
        try:
            w_error_code = byte_array_to_dword(error_code)
            error = FW_UPDATE_RC(w_error_code)
            if error == FW_UPDATE_RC.FW_UPDATE_RC_OK:
                return True
            else:
                print(Fore.RED + f"\nError: {error.name.replace('FW_UPDATE_RC_', '')}" + Style.RESET_ALL)
                if image_id == 0:
                    failure = self.check_xfer(FWUS_CommandGetFailure())
                else:
                    failure = self.check_xfer(FWUS_CommandGetComponentFailure(image_id), False)
                w_failure_code = byte_array_to_dword(failure[:4])
                Failure = FWUpdateFailReason(w_failure_code)
                print(Fore.RED + f"\nFailure: {Failure.name.replace('FWUpdateFailReason', '')}" + Style.RESET_ALL)
                pass
                return False
        except ValueError:
            print(f"Unknown error code: {w_error_code}")
            return False
