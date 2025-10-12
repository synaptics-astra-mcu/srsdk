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

import subprocess
import threading
    

# Custom Signal class to replace pyqtSignal
class Signal:
    def __init__(self):
        self.__subscribers = []

    def connect(self, subscriber):
        self.__subscribers.append(subscriber)

    def disconnect(self, subscriber):
        try:
            self.__subscribers.remove(subscriber)
        except ValueError:
            print(f"Warning: '{subscriber}' not found in subscribers.")

    def emit(self, *args, **kwargs):
        for subscriber in self.__subscribers:
            subscriber(*args, **kwargs)

# Modified SynaToolExecutor class
class SynaToolExecutor(threading.Thread):
    def __init__(self, cmd_arr, tool_exe_path):
        super().__init__()
        self.output_signal = Signal()
        self.input_signal = Signal()
        self.error_signal = Signal()
        self.connect_signal = Signal()

        self.synatool_exec_path = tool_exe_path
        self.command = cmd_arr
        self.input_signal.connect(self.readInput)
        self.process = None
        self.inputStr = ''
        self.prompt_received = False
        self.synatool_error = False
        
    def run(self):
        try:
            self.process = subprocess.Popen(
                self.command,
                stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                universal_newlines=True, cwd=self.synatool_exec_path, shell=True
            )

            self.process.stdin.flush()
            self.connect_signal.emit()
            last_output = ''
            while self.process.poll() is None:
                user_input = self.inputStr
                self.process.stdin.write(user_input + "\n")
                self.process.stdin.flush()
                self.flushInput()
                
                if user_input == 'exit':
                    self.process.terminate()
                    return

                output = self.process.stdout.readline().rstrip()
                self.process.stdout.flush()

                if 'Enter the command and' in output:
                    self.prompt_received = True

                if 'NULL expression encountered' in output and 'libMPSSE' in output:
                    self.error_signal.emit("FTDI driver error:" + output)
                    self.process.terminate()
                    return
                if last_output != output:
                    last_output = output
                    self.output_signal.emit(output)
                    
            self.process.stdout.close()
            self.process.stdin.close()
        except Exception as ex:
            provided_command = ' '.join(self.command)
            self.error_signal.emit("SynaTool cannot connect with provided parameters:\n" + f'{provided_command}')
            self.synatool_error = True
            self.dispose()
            
    def readInput(self, input):
        self.inputStr = input
        
    def flushInput(self):
        self.inputStr = ''
        
    def dispose(self):
        if self.process:
            self.process.terminate()
        self.output_signal.emit(f'Disconnected from SynaTool CLI.')
