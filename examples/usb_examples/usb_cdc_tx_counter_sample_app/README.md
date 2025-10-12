# USB CDC TX COUNTER SAMPLE APP

This sample application showcases fundamental USB CDC (Virtual COM Port) transmit capabilities, periodically sending an incrementing 'Keep Alive' message when the USB connection is active.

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
   make cm55_usb_cdc_tx_counter_sample_app_defconfig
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

3. **Navigate to Tools → Video Streamer in SynaToolkit and click on Connect Image source**

## Functionality

The core purpose of this application is to serve as a "keep-alive" signal or a basic test of the USB CDC transmit capabilities from the device to a host PC.