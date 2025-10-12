# USB CDC CAMERA SENSOR TX SAMPLE APP

This application facilitates communication with a Astra Machina Micro Eval Kit over a **USB CDC (Communication Device Class) serial port** to receive image data and object detection results. It can capture raw image streams, convert them into viewable image files, and visualize detected objects with bounding boxes and confidence scores.

## Build Instructions
 
### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra SR MCU VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

- Before running the python script, ensure you have the following Python libraries installed:

    * `pyserial`
    * `Pillow` (PIL)
    * `matplotlib`
    * `numpy`
    * `opencv-python` (for `cv2` functions)

    You can install python libraries using pip:

    ```bash
    pip install pyserial Pillow matplotlib numpy opencv-python
    ```
 
### Configuration and Build Steps
 
1. **Select Default Configuration**
   ```bash
   make cm55_usb_cdc_camera_sensor_tx_sample_app_defconfig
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
    python parser.py -c <COM_PORT> -b <BAUDRATE> -s
    ```
 

## Features of python script

* **List Available Connections:** Easily discover and display all connected **USB CDC serial ports** on your system.
* **Receive Image Data:** Capture and process raw image data streamed directly from the KPD Katana device.
* **Save Images:** Automatically convert the received raw image data into standard `.tif` image files for easy viewing and storage.
* **Real-time Image Display:** View the received images in real-time within a pop-up window, allowing immediate visual feedback.
* **Visualize Detections:** Overlay detected objects with clear bounding boxes and their associated confidence scores directly onto the displayed images.
* **Customizable Settings:** Adjust the **USB CDC serial port**, communication speed (baud rate), and output file name through simple command-line options.
