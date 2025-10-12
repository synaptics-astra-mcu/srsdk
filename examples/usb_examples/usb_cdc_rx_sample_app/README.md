# USB CDC RX SAMPLE APP

This Application is designed to measure the write throughput of a serial port. It sends a large amount of pre-generated data over a specified serial port and calculates the data transfer rate in bytes per second (B/s), kilobytes per second (KB/s), or megabytes per second (MB/s).

## Build Instructions
 
### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra SR MCU VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

- Before running this script, you need to have Python installed on your system along with the `pyserial` library.

    You can install `pyserial` using pip:

    ```bash
    pip install pyserial
    ```
 
### Configuration and Build Steps
 
1. **Select Default Configuration**
   ```bash
   make cm55_usb_cdc_rx_sample_app_defconfig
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
    python ser_test.py <PORT_NAME>
    ```

## Features of python script

* **Serial Port Throughput Measurement:** Accurately measures the speed at which data can be written to a serial port.
* **Human-Readable Output:** Displays the calculated throughput in a user-friendly format (B/s, KB/s, MB/s).
* **Simple Usage:** Requires only the serial port name as a command-line argument.
