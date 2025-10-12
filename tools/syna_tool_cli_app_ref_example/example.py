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

import pathlib
from syna_cli_wrapper import SynaToolExecutor  # replace with your actual import
import time


# Define your signal handler functions outside of the methods
def handle_output(output):
    print(f"{output}")

def handle_error(error_message):
    print(f"Error: {error_message}")

def handle_connect():
    print("Connection established.")
    time.sleep(1)

# Helper function to send input commands
def send_input(executor:SynaToolExecutor, commands):
    for command in commands:
        time.sleep(1)
        while not executor.prompt_received:
            if executor.synatool_error:
                time.sleep(1)
                return
            time.sleep(0.05)
        
        executor.input_signal.emit(command)
        executor.prompt_received = False
    
    time.sleep(1)
        

# Common function to create and manage SynaToolExecutor
def setup_and_execute_synatool(cmd_arr, input_commands):
    tool_exe_path = str(pathlib.Path.cwd())
    executor = SynaToolExecutor(cmd_arr, tool_exe_path)

    # Connect the custom signals to handling functions
    executor.output_signal.connect(handle_output)
    executor.error_signal.connect(handle_error)
    executor.connect_signal.connect(handle_connect)

    # Start the executor thread
    executor.start()

    # Send all input commands
    send_input(executor, input_commands)

    # Disconnect the signals
    executor.output_signal.disconnect(handle_output)
    executor.error_signal.disconnect(handle_error)
    executor.connect_signal.disconnect(handle_connect)

# Now, use the common function in your specific operations
def connect_rom_load_image_to_ram():
    cmd_arr = ['synatool.exe', '--rom', '--uart', '--comport', COM_PORT]
    input_commands = [
                        "loadImage C:/Synaptics/Apps/SynaToolkit_0.4.1/sdk_releases/SABRE_SDK_0.7.0_R6P0_09NOV2023/bin/sabre_fw/sabre_fw_fpga/Release/sabre_fw_host.bin"
                      , "ver"
                      , "exit"
                      ]
    setup_and_execute_synatool(cmd_arr, input_commands)

def connect_fw_get_flash_id():
    cmd_arr = ['synatool.exe', '--fw', '--uart', '--comport', COM_PORT]
    input_commands = [
                        "ver"
                      , "readFlashId"
                      , "exit"
                      ]
    setup_and_execute_synatool(cmd_arr, input_commands)

def connect_and_burn_to_flash():
    cmd_arr = ['synatool.exe', '--rom', '--uart', '--comport', COM_PORT]
    input_commands = [
                        "flashBurn C:/Synaptics/Apps/SynaToolkit_0.4.1/sdk_releases/SABRE_SDK_0.7.0_R6P0_09NOV2023/bin/sabre_fw/sabre_fw_fpga/Release/sabre_fw_flash_GD_67MHz.bin"
                      , "exit"
                      ]
    setup_and_execute_synatool(cmd_arr, input_commands)
    
# Example usage
if __name__ == "__main__":
    COM_PORT = 'COM8'
    
    # connect_and_burn_to_flash()
    # connect_rom_load_image_to_ram()
    connect_fw_get_flash_id()
    connect_fw_get_flash_id()