# USB CDC ECHO SAMPLE APP

This application provides a simple command-line interface to connect to a serial port, send a specified message, and read any response from the connected device. It's ideal for testing basic communication with microcontrollers, IoT devices, or any hardware that communicates over a serial interface.

## Build Instructions
 
### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra SR MCU VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

- Before running this script, need to have Python installed on your system along with the `pyserial` library.

    You can install `pyserial` using pip:

    ```bash
    pip install pyserial
    ```
 
### Configuration and Build Steps
 
1. **Select Default Configuration**
   ```bash
   make cm55_usb_cdc_echo_sample_app_defconfig
   ```
 
2. **Build the Application**
   The build process will generate the required `.elf` or `.axf` files for deployment.
   ```bash
   make build or make
   ```
 
## Deployment and Execution
 
### Setup and Flashing
 
1. **Open the Astra MCU SDK VSCode Extension and connect to the Debug IC USB port on the Astra Machina Micro Kit.**
   For detailed steps refer to the [Astra Machina Micro Eval Kit](../../../docs/Astra_MCU_SDK_Quick_Start_Guide.md).
 
2. **Generate Binary Files**
   - FW Binary generation
      - Navigate to **AXF/ELF TO BIN** → **Bin Conversion** in Astra MCU SDK VSCode Extension
      - Load the generated `sr110_cm55_fw.elf` or `sr110_cm55_fw.axf` file
      - Click **Run Image Generator** to create the binary files.
      - Refer to [Astra MCU SDK VSCode Extension User Guide](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf).
 
3. **Flash the Application**
 
   To flash the application:
 
   * Navigate to **IMAGE LOADING** in the Astra MCU SDK VSCode Extension.
   * Select **SWD/JTAG** as the service type.
   * Choose the respective image bins and click **Flash Execute**.
   * Flash the generated `B0_flash_full_image_GD25LE128_67Mhz_secured.bin` file.
 
   Refer to the [Astra MCU SDK VSCode Extension User Guide](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf) for detailed instructions on flashing.
 
4. **Device Reset**
   - Reset the target device
 
### Running the Application
 
1. **Open SynaToolkit_2.5.0**
 
2. **Before running the application, make sure to connect a USB cable to the Application SR110 USB port on the Astra Machina Micro board and then press the reset button**
   - For logging output, connect to DAP logger port

3. **Update COM port driver: In Device Manager, right-click your COM port, select "Update driver," and manually choose "USB Serial Device." Use the newly appearing COM port (e.g., COM3) as an argument for your Python script.**

4. **Run the script and start listening for data on a specified COM port**

    ```bash
    python serial_sender.py -c <COM_PORT> -b <BAUD_RATE> -m "<MESSAGE_TO_SEND>"
    ```


## Features of python script

* **Customizable Serial Port:** Easily specify the COM port (e.g., `COMx` on Windows, `/dev/ttyUSBx` on Linux/macOS).
* **Adjustable Baud Rate:** Set the communication speed (baud rate) to match your device's requirements.
* **Send Custom Messages:** Send any string message to the connected serial device. The script automatically appends `\r\n` (CRLF) for common line-ending conventions.
* **Read Responses:** Attempts to read and display a response from the serial device within a set timeout.
* **Error Handling:** Provides informative error messages for common issues like port not found or permission denied.
