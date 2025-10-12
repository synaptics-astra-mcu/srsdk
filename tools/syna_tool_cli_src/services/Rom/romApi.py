import time
from colorama import Fore, Style
from common.util import *
from common.common_classes import TransportInterface
from common.commands_menu import *
from services.Rom.romCommands import *
from services.Rom.romService import SabreRomService
from services.commonServices import SabreCommonService


def romApi(rom_main_transport:TransportInterface):
    '''This function is the entry point for the ROM API. It is called from the main menu of the synatool.'''
    romService = SabreRomService(transport=rom_main_transport)
    commonService = SabreCommonService(transport=rom_main_transport, service=romService)

    inputOptions = []

    if config_manager.get_config('B0PROTOCOL') is True or config_manager.get_config('C0PROTOCOL') is True:
        inputOptions += rom_memory_options
    
    inputOptions += rom_flash_options
    if config_manager.get_config('ADVANCE') is True:
        inputOptions += rom_flash_advanced_options
    inputOptions += rom_image_options
    if config_manager.get_config('ADVANCE') is True:
        if config_manager.get_config('B0PROTOCOL') is True or config_manager.get_config('C0PROTOCOL') is True:
            inputOptions += rom_image_advanced_options
    inputOptions += rom_general_options
    if config_manager.get_config('ADVANCE') is True:
        inputOptions += rom_general_advanced_options
    inputOptions += rom_base_options

    print('\n')
    for i, option in enumerate(inputOptions):
        print(f' {option}')

    completer = Completer(inputOptions)

    # Set the completer function to be used by readline
    readline.set_completer(lambda text, state: completer.complete(text, state, inputOptions))
    readline.parse_and_bind('tab: complete')

    while True:
        time.sleep(0.01)
        # Read input from the user
        print(Fore.GREEN + 'Enter the command and the parameters separated by spaces:' + Style.RESET_ALL)
        userChoice = input(Fore.GREEN + '>')
        if userChoice == 'exit':
            # reset board - SW reset after exiting from ROM to enable FW connection
            romService.make_sw_reset()
            # disconnect and dispose interface
            rom_main_transport.dispose()
            break

        # regex will match quoted strings or individual words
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
        try:
            command = param.pop(0)
        except IndexError:
            # print(Fore.YELLOW + 'INFO: No command entered' + Style.RESET_ALL)
            continue
        
        if command.lower() == 'flashBurn'.lower():
            if len(param) < 1:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                if len(param) >= 2:
                    sectorOffset = param[1]
                else:
                    sectorOffset = 0
                commonService.flashBurn(param[0], sectorOffset)
        elif command.lower() == 'SetReadTimeout'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.setTimeout(param[0])
                print(Fore.YELLOW + 'UART read Timeout was set to', str(param[0]) + Style.RESET_ALL)
        elif command.lower() == 'rawCommand'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.rawCommand(param, len(param))
        elif command.lower() == 'loadImage'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                status = romService.loadImage(param[0])
                if status == CMD_SUCCESS:
                    print('\nImage loaded successfully', param[0])

        elif command.lower() == 'altSpk'.lower():
            if len(param) == 0:
                if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
                    romService.load_from_file()
                    print('Current SPK file:', romService.spkImage)
                else:
                    print(Fore.RED + 'chip ver A doesn\'t support SPK' + Style.RESET_ALL)
            else:
                romService.spkImage = param[0]
                # Save the configuration to a file
                if romService.save_to_file() is True:
                    print('Using alternative SPK image: ', param[0])
                else:
                    print("Save operation failed.")

        elif command.lower() == 'altBootLoader'.lower():
            if len(param) == 0:
                print('Current bootLoader file:', romService.bootLoaderImage)
            else:
                romService.bootLoaderImage = param[0]
                print('Using alternative BootLoader image: ', param[0])
                # Save the configuration to a file
                if romService.save_to_file() is True:
                    print('Using alternative SPK image: ', param[0])
                else:
                    print("Save operation failed.")

        elif command.lower() == 'rd'.lower():
            if len(param) >= 2 and param[1] is not None:
                value = param[1]
            else:
                value = 1
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                commonService.read(param[0], value)
        elif command.lower() == 'wr'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                if isinstance(param[0], str):
                    commonService.write(file=param[0])
                else:
                    if len(param) < 2:
                        print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter' + Style.RESET_ALL)
                    else:
                        if isinstance(param[0], int) and (isinstance(param[1], int)):
                            commonService.write(param[0], param[1])
                        else:
                            print(Fore.YELLOW + 'INFO: Mixed parameters, expected address+ data or file name: \n'
                                  + Style.RESET_ALL)
        elif command.lower() == 'flashSectorErase'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter' + Style.RESET_ALL)
            else:
                if len(param) > 1:
                    sectorNum = param[1]
                else:
                    sectorNum = 1
                offset = param[0]
                for i in range(sectorNum):
                    romService.eraseSector(offset)
                    print('erasing sector address', hex(offset))
                    offset += 0x1000
        elif command.lower() == 'flashChipErase'.lower():
            romService.flashInit()
            romService.setTimeout(EXTENDED_UART_READ_TIMEOUT)
            romService.dispatchCommand(flashChipErase())
            romService.setTimeout(DEFAULT_UART_READ_TIMEOUT)
        elif command.lower() == 'flashRead'.lower():
            if len(param) < 2:
                print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter' + Style.RESET_ALL)
            else:
                romService.readFlash(param[0], param[1], commonService)
        elif command.lower() == 'flashWrite'.lower():
            if len(param) < 2:
                print(Fore.YELLOW + 'INFO: This function needs at least 2 parameter ' + Style.RESET_ALL)
            elif len(param) - 1 > 256:
                print(Fore.YELLOW + 'INFO: The number of bytes to write cannot exceed 256.' + Style.RESET_ALL)
            else:
                if all(0 <= byte <= 255 for byte in param[1:]) is True:
                    numBytes = (len(param)-1)
                    bytesToProgram = bytes(param[1:])
                    romService.writePage(param[0], numBytes, bytesToProgram)
                else:
                    print(Fore.YELLOW + 'INFO: Please enter only bytes' + Style.RESET_ALL)

        elif command.lower() == 'flashReadId'.lower():
            romService.readFlashId()
            
        elif command.lower() == 'callFunction'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(callFunctionAddress(param[1]))
        elif command.lower() == 'generalParam'.lower():
            if len(param) < 3:
                print(Fore.YELLOW + 'INFO: This function needs at least 3 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(setGeneralParameters(param[0], param[1], param[2]))
        elif command.lower() == 'checksumRead'.lower():
            romService.dispatchCommand(readChecksum())
        elif command.lower() == 'checksumReset'.lower():
            romService.dispatchCommand(resetChecksum())
        elif command.lower() == 'auxService'.lower():
            romService.dispatchCommand(auxiliaryService(1))
        elif command.lower() == 'ver'.lower():
            romService.dispatchCommand(readBootRomVersion())
        elif command.lower() == 'setJumpAddress'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(setJumpAddress(param[0]))
        elif command.lower() == 'runLoadedImage'.lower():
            if config_manager.get_config('B0PROTOCOL') or config_manager.get_config('C0PROTOCOL') is True:
                if len(param) == 0:
                    print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
                else:
                    romService.dispatchCommand(runImageNoRespB0(0, param[0]))
            else:
                romService.dispatchCommand(runImage())
        elif command.lower() == 'runBootLoader'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(runApblB0(0, param[0]))
        elif command.lower() == 'runLoadedImageByChecksum'.lower():
            if len(param) == 0:
                print(Fore.YELLOW + 'INFO: This function needs at least 1 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(runImageByChecksum(param[0]))
        elif command.lower() == 'loadBootLoader'.lower():
            romService.flashInit()
        elif command.lower() == 'DownloadSpkImage'.lower():
            if len(param) < 3:
                print(Fore.YELLOW + 'INFO: This function needs at least 3 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(DownloadSpkImage(param[0], param[1], param[2]))
        elif command.lower() == 'DownloadSecureImage'.lower():
            if len(param) < 5:
                print(Fore.YELLOW + 'INFO: This function needs at least 5 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(DownloadSecureImage(param[0], param[1], param[2], param[3],
                                                               param[4], param[5]))
        elif command.lower() == 'DownloadSecureImageNonXIP'.lower():
            if len(param) < 5:
                print(Fore.YELLOW + 'INFO: This function needs at least 5 parameter' + Style.RESET_ALL)
            else:
                romService.dispatchCommand(DownloadSecureImageNonXIP(param[0], param[1], param[2], param[3],
                                                                     param[4], param[5]))
        elif command.lower() == 'help'.lower():
            for i, option in enumerate(inputOptions):
                print(f' {option}')
        else:
            print(Fore.YELLOW + 'INFO: Invalid choice, please try again' + Style.RESET_ALL)
