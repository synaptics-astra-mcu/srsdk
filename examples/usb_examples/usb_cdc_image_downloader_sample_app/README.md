# USB CDC IMAGE DOWNLOADER SAMPLE APP

This application facilitates two-way serial communication for handling raw image frames. It can receive raw image data from a connected serial device (e.g., an embedded vision system), convert it into a viewable image file, and optionally display it in real-time. Additionally, it can send pre-defined raw image files to the device upon receiving a specific trigger sequence.

## Build Instructions
 
### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra SR MCU VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

- Before running this script, ensure you have Python installed on your system along with the following libraries:

    * `pyserial`
    * `Pillow` (PIL)
    * `matplotlib`
    * `numpy`

    You can install them using pip:

    ```bash
    pip install pyserial Pillow matplotlib numpy
    ```
 
### Configuration and Build Steps
 
1. **Select Default Configuration**
   ```bash
   make cm55_usb_cdc_image_downloader_sample_app_defconfig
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
    python detect_frame.py -c <COM_PORT> -b <BAUD_RATE> -s
    ```


## Features of python script

* **Serial Port Communication:** Establishes and manages a serial connection with a specified COM port and baud rate.
* **Receive Raw Image Frames:** Listens for specific "magic tags" (`[$MAGIC~IMAGE!$]`, `[$MAGIC~IMAGE~INT8!$]`) in the serial stream. Upon detection, it receives the raw image pixel data.
* **Image Processing & Saving:** Processes the received raw image data (supporting UINT8 and INT8 formats), converts it into a grayscale TIFF (`.tif`) image file, and saves it.
* **Real-time Image Display:** Optionally displays the received image in a pop-up window using `matplotlib` for immediate visual feedback.
* **Send Image Frames:** Upon detecting the specific "OPEN" string sequence from the serial device, the script sends pre-defined raw image files (`sample_app_frame_qvga_01.raw` and `sample_app_frame_qvga_03.raw`) to the device. It includes a custom header and checksum in the transmitted data.
* **COM Port Listing:** Allows you to list all available serial ports on your system to help identify the correct one.
