
from services.Fw.fwCommands import *
from services.Fw.fw_utils import *
from services.Fw.fwService import SabreFwService
from services.Fw.fw_audio_utils import parse_audio_stream
from services.commonServices import SabreCommonService
from common.config import *
from common.common_classes import TransportInterface
from common.commands_menu import *
from colorama import Fore, Style
from common.util import *
import time

from transports.usb import USBTransport

# Temporary, need to move to GUI to support both B0 and the upcoming versions
pinmuxlist = (29, 30, 31, 32, 38, 39, 40, 41, 44, 85, 86, 94, 95, 98, 99, 104, 105, 106,
              107, 177, 192, 193, 194, 195)

MAX_GPIO_NUM = 47


def fwApi(fw_main_transport: TransportInterface):
    flash_init_done = False
    i2s_is_configured = False
    fwService = SabreFwService(transport=fw_main_transport)
    commonService = SabreCommonService(transport=fw_main_transport, service=fwService)

    inputOptions = []

    if config_manager.get_config('DEVELOPER_MODE') is True:
        inputOptions += fw_memory_options
    inputOptions += fw_flash_options
    if config_manager.get_config('ADVANCE') is True:
        inputOptions += fw_flash_advance_options
    
    if not config_manager.get_config('B0PROTOCOL'):
        inputOptions += fw_gpio_options

    inputOptions += fw_general_options
    if config_manager.get_config('ADVANCE') is True:
        inputOptions += fw_general_advance_options
    inputOptions += fw_base_options
    hostApiVer = fwService.dispatchCommand(ReadVersionCommand())

    if hostApiVer is False:
        print(Fore.RED + 'ERROR: FW Failed to connect. Steps to resolve:' + Style.RESET_ALL)
        print(Fore.RED + '1. Verify FW is operational and logging.' + Style.RESET_ALL)
        print(Fore.RED + '2. If no logs, reload FW via ROM interface.' + Style.RESET_ALL)
        print(Fore.RED + '3. Ensure API version is either 0.3 or 0.4.' + Style.RESET_ALL)
        fw_main_transport.dispose()

    if hostApiVer is not False:
        for i, option in enumerate(inputOptions):
            print(f' {option}')

    completer = Completer(inputOptions)

    # Set the completer function to be used by readline
    readline.set_completer(lambda text, state: completer.complete(text, state, inputOptions))
    readline.parse_and_bind('tab: complete')

    while True:
        if fw_main_transport.is_connected() is False:
            print(Fore.RED + 'ERROR: Transport is disconnected' + Style.RESET_ALL)
            break
        if hostApiVer is not False:
            time.sleep(0.01)
            # Read input from the user
            print(Fore.GREEN + 'Enter the command and the parameters separated by spaces:' + Style.RESET_ALL)
        userChoice = input(Fore.GREEN + '>')
        if userChoice == 'exit':
            # disconnect and dispose interface
            fw_main_transport.dispose()
            break

        # Use regular expressions to extract individual components
        matches = re.findall(r'"([^"]*)"|(\S+)', userChoice)

        # Initialize an empty list to store the values
        param = []
        for item in matches:
            for value in item:
                if value:
                    if value.startswith('0x'):
                        param.append(int(value, 16))
                        break
                    elif value.isdigit():
                        param.append(int(value))
                        break
                    else:
                        param.append(value)
                        break
        if param is not None and len(param) > 0:
            command = param.pop(0)

            if command.lower() == 'rd'.lower():
                if param and len(param) >= 2:
                    value = param[1]
                else:
                    value = 1
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least one parameter' + Style.RESET_ALL)
                else:
                    if commonService.read(param[0], value) is False:
                        print(Fore.RED + 'ERROR: Read function failed' + Style.RESET_ALL)

            elif command.lower() == 'wr'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least one parameter' + Style.RESET_ALL)
                else:
                    if isinstance(param[0], str):
                        commonService.write(file=param[0])
                    else:
                        if len(param) < 2:
                            print(Fore.YELLOW + 'INFO: This function needs at least two parameters' + Style.RESET_ALL)
                        else:
                            commonService.write(param[0], param[1])

            elif command.lower() == 'configI2s'.lower():
                if len(param) < 5:
                    print(Fore.YELLOW + 'INFO: This function needs at least 5 parameter' + Style.RESET_ALL)
                else:
                    chNum = param[2]
                    bitNum = int(param[3], 10)
                    sampleRate = int(param[4], 10)
                    status = fwService.dispatchCommand(initI2s(param[0], param[1], param[2],
                                                               0, int(param[3], 10), int(param[4], 10)))
                    i2s_is_configured = True
                    arrayPrint(status, False)

            elif command.lower() == 'startPlayback'.lower():
                if i2s_is_configured is False:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    if len(param) == 0:
                        print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                    else:
                        status = fwService.dispatchCommand(StartI2s(param[0]))
                        arrayPrint(status, False)

            elif command.lower() == 'stopPlayback'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    status = fwService.dispatchCommand(StopI2s(param[0]))
                    arrayPrint(status, False)

            elif command.lower() == 'toggleMute'.lower():
                if i2s_is_configured is False:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    if len(param) == 0:
                        print(Fore.YELLOW + 'INFO:  This function needs at least 1 parameter' + Style.RESET_ALL)
                    else:
                        status = fwService.dispatchCommand(muteUnmuteI2s(param[0]))
                        arrayPrint(status, False)

            elif command.lower() == 'getI2sStatus'.lower():
                status = fwService.dispatchCommand(GetI2sStatus())
                print('TX status:', switch_status(status[4]))
                print('RX status:', switch_status(status[5]))

            elif command.lower() == 'recordAudio'.lower():
                if i2s_is_configured is False:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    fwService.setTimeout(EXTENDED_UART_READ_TIMEOUT)
                    status = fwService.dispatchCommand(recordI2s())
                    fwService.setTimeout(DEFAULT_UART_READ_TIMEOUT)
                    if status is not False:
                        addr = hex(byte_array_to_dword(status[4:8]))
                        print('recording buffer address is:', addr)

            elif command.lower() == 'getRecordAudio'.lower():
                if i2s_is_configured is False:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    usbLogger = USBTransport(comPort=CDC_COM1)
                    if usbLogger.connect() is True:
                        if usbLogger.is_connected() is True:
                            fwService.dispatchCommand(getRecordingData())
                            fwService.get_fw_buffer_via_usb(usbLogger)
                    else:
                        print(Fore.YELLOW + 'INFO: No USB device was detected, try to connect without HUB' + Style.RESET_ALL)

            elif command.lower() == 'recordAudioStream'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    usbLogger = USBTransport(comPort=CDC_COM1)
                    if usbLogger.connect() is True:
                        timeToRec = param[0]
                        fwService.dispatchCommand(i2sStreamAudio(timeToRec))
                        fwService.get_fw_buffer_via_usb(usbLogger)

            elif command.lower() == 'i2sStreamRxUsb'.lower():
                parse_audio_stream('./out/record.txt')
                if i2s_is_configured is False:
                    print(Fore.YELLOW + 'INFO: Please configure the i2s before running this function' + Style.RESET_ALL)
                else:
                    if len(param) == 0:
                        print(Fore.YELLOW + 'INFO: Please enter recording time in seconds' + Style.RESET_ALL)
                    else:
                        if usbLogger.is_connected() is True:
                            timeToRec = param[0]
                            #status = fwService.dispatchCommand(i2sStreamRxUsb(timeToRec))
                            if status == CMD_SUCCESS:
                                parse_audio_stream(usbLogger)
                            else:
                                print('Fore.RED + ERROR: i2sStreamRxUsb failure', status)
                        else:
                            print(Fore.YELLOW + 'No USB device was detected, try to connect without HUB' +
                                  Style.RESET_ALL)

            elif command.lower() == 'playback'.lower():
                fwService.setTimeout(EXTENDED_UART_READ_TIMEOUT)
                status = fwService.dispatchCommand(transmitI2S())
                fwService.setTimeout(DEFAULT_UART_READ_TIMEOUT)
                arrayPrint(status, False)

            elif command.lower() == 'sineTest'.lower():
                fwService.setTimeout(EXTENDED_UART_READ_TIMEOUT)
                status = fwService.dispatchCommand(sineTest())
                fwService.setTimeout(DEFAULT_UART_READ_TIMEOUT)
                arrayPrint(status, False)

            elif command.lower() == 'ver'.lower():
                hostApiVer = fwService.dispatchCommand(ReadVersionCommand())
                arrayPrint(hostApiVer)
            elif command.lower() == 'buildCmd'.lower():
                if verify_params(param):
                    fwService.buildCommand(param)

            elif command.lower() == 'flashSectorErase'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    if flash_init_done is False:
                        status = fwService.dispatchCommand(FlashCommandStart())
                        arrayPrint(status, False)
                        flash_init_done = True
                    if len(param) > 1:
                        sectorNum = param[1]
                    else:
                        sectorNum = 1
                    offset = param[0]
                    for i in range(sectorNum):
                        status = fwService.dispatchCommand(FlashCommandFwEraseSector('I', offset))
                        print('Erasing sector address', hex(offset))
                        offset += 0x1000

                    arrayPrint(status, False)
            elif command.lower() == 'flashReadId'.lower():
                fwService.readFlashId()

            elif command.lower() == 'flashInit'.lower():
                status = fwService.dispatchCommand(FlashCommandStart())
                flash_init_done = True
                arrayPrint(status, False)

            elif command.lower() == 'flashInitNoAttributes'.lower():
                status = fwService.dispatchCommand(FlashCommandInitNoAttribute())
                flash_init_done = True
                if status == CMD_SUCCESS:
                    print('Init OK')
                else:
                    print(Fore.YELLOW + 'INFO: Init Failure' + Style.RESET_ALL)
                    arrayPrint(status, False)

            elif command.lower() == 'SetReadTimeout'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    fwService.setTimeout(param[0])
                    print(Fore.YELLOW + 'UART read Timeout was set to', str(param[0]) + Style.RESET_ALL)

            elif command.lower() == 'flashReadPage'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    if flash_init_done is False:
                        status = fwService.dispatchCommand(FlashCommandStart())
                        arrayPrint(status, False)
                        flash_init_done = True
                    page = fwService.dispatchCommand(FlashCommandReadPage('I', param[0], PAGE_SIZE))
                    arrayPrint(page)

            elif command.lower() == 'flashWrite'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter' + Style.RESET_ALL)
                else:
                    AddrOffset = int(param[0])
                    pageChunk = param[1:]
                    if len(param) == 0:
                        print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter' + Style.RESET_ALL)
                    elif len(pageChunk) < 4:
                        print(Fore.YELLOW + 'INFO: Length of entered bytes should be larger or equal to 4 bytes' + Style.RESET_ALL)
                    else:
                        if flash_init_done is False:
                            status = fwService.dispatchCommand(FlashCommandStart())
                            arrayPrint(status, False)
                            flash_init_done = True
                        if fwService.flashWrite(AddrOffset, pageChunk) is False:
                            print(Fore.RED + 'ERROR: Write failure' + Style.RESET_ALL)

            elif command.lower() == 'fwUpdate'.lower():
                if len(param) < 1:
                    print(Fore.YELLOW + 'INFO: This function needs 1 parameters' + Style.RESET_ALL)
                else:
                    if len(param) == 1:
                        fwService.fw_update(param[0])
                    if len(param) == 2:
                        fwService.fw_update(param[0], param[1])

            elif command.lower() == 'fwUpdateInstall'.lower():
                if len(param) > 0:
                    fwService.fw_update_install(param[0])
                else:
                    fwService.fw_update_install(1)


            elif command.lower() == 'FwusOpcode'.lower():
                fwusParam = [0, 0, ServicesIds.fw_upgrade.value, param[0]]
                fwService.buildCommand(fwusParam)


            elif command.lower() == 'flashBurn'.lower():
                if len(param) < 1:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    if param and len(param) >= 2:
                        sectorOffset = param[1]
                    else:
                        sectorOffset = 0
                    if flash_init_done is False:
                        status = fwService.dispatchCommand(FlashCommandStart())
                        arrayPrint(status, False)
                        flash_init_done = True
                    commonService.flashBurn(param[0], sectorOffset)
            elif command.lower() == 'swReset'.lower():
                fwService.make_sw_reset()

            elif command.lower() == 'gpioToggle'.lower():
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    if int(param[0]) < MAX_GPIO_NUM:
                        if param and len(param) > 2:
                            repeat = int(param[1])
                        else:
                            repeat = 1
                        if (fwService.dispatchCommand(gpioGetDir(int(param[0])))[0]) == 1:
                            for i in range(repeat):
                                status = fwService.dispatchCommand(gpioToggle(int(param[0])))
                                arrayPrint(status, False)
                        else:
                            print(Fore.YELLOW + 'INFO: GPIO', int(param[0]),
                                  'is configured as input\nUse gpioConfig to set it to output' + Style.RESET_ALL)
                    else:
                        print(Fore.YELLOW + 'INFO: Wrong gpio number' + Style.RESET_ALL)

            elif command.lower() == 'gpioConfig'.lower():
                if len(param) < 3:
                    print(Fore.YELLOW + 'INFO: Please enter GPIO number direction and pull' + Style.RESET_ALL)
                else:
                    if int(param[0]) < MAX_GPIO_NUM:
                        status = fwService.dispatchCommand(gpioConfig(int(param[0]), param[1], param[2]))
                        arrayPrint(status, False)
                    else:
                        print(Fore.YELLOW + 'INFO: Wrong GPIO number' + Style.RESET_ALL)

            elif command.lower() == 'getPinMux'.lower():

                for pad in pinmuxlist:
                    pinMuxVal = fwService.dispatchCommand(getPinMux(pad))
                    if pinMuxVal is not False:
                        pinMuxVal = byte_array_to_dword(pinMuxVal)
                        isGpio = byte_array_to_dword(fwService.dispatchCommand(getPinisGpio(pad)))
                        if isGpio == 1:
                            gpioNum = byte_array_to_dword(fwService.dispatchCommand(getPiniGpioNum(pad)))
                            direction = fwService.dispatchCommand(gpioGetDir(gpioNum))[0]
                            if direction == 1:
                                direction = 'OUT'
                            else:
                                direction = 'IN'
                            print('pad', pad, 'is MUX', pinMuxVal, 'gpioNum:', gpioNum, 'direction', direction)
                        else:
                            print('pad', pad, 'is MUX', pinMuxVal)

            elif command.lower() == 'help'.lower():
                for i, option in enumerate(inputOptions):
                    print(f' {option}')
            else:
                print(Fore.YELLOW + 'INFO: Invalid choice, please try again' + Style.RESET_ALL)
