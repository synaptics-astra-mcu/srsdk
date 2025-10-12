# Inference basic flash sample Application

## Description

The Inference Basic Flash Sample application is designed to estimate the inference parameters of your TFLite models by running the model directly from flash, it provides a realistic assessment of its performance. The application automatically reports critical error metrics such as MSE, MAE, and PSNR, enabling you to quickly gauge the model's accuracy and streamline its deployment.

## Build Instructions

### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra MCU SDK VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

### Configuration and Build Steps

1. **Select Default Configuration**
   ```bash
   make cm55_inference_basic_flash_sample_app_defconfig
   ```

2. **Build the Application**
   The build process will generate the required `.elf` or `.axf` files for deployment.
   ```bash
   make build or make
   ```

## Deployment and Execution

### Setup and Flashing

1. **Model files**
   Replace the model_flash_io.cc and model_flash.cc files with vela generated model.cc and model_io.cc, refer to the [Vela compilation guide](../../../docs/Astra_MCU_SDK_vela_compilation_tflite_model.md). Remove model weights from model_flash.cc as they are now burned directly to flash memory.

2. **Open the Astra MCU SDK VSCode Extension and connect to the Debug IC USB port on the Astra Machina Micro Kit.**
   For detailed steps refer to the [Astra Machina Micro Eval Kit](../../../docs/Astra_MCU_SDK_Quick_Start_Guide.md).

3. **Generate Binary Files**
   - FW Binary generation
      - Navigate to **AXF/ELF TO BIN** → **Bin Conversion** in Astra MCU SDK VSCode Extension
      - Load the generated `sr110_cm55_fw.elf` or `sr110_cm55_fw.axf` file
      - Click **Run Image Generator** to create the binary files
      - Refer to [Astra MCU SDK VSCode Extension User Guide](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf).
   - Model Binary generation (to place the Model in Flash)
      - To generate `.bin` file for TFLite models, please refer to the [Vela compilation guide](../../../docs/Astra_MCU_SDK_vela_compilation_tflite_model.md).

4. **Flash the Application** 

   To flash the application:

   * Navigate to **IMAGE LOADING** in the SRSDK VSCode Extension.
   * Select **SWD/JTAG** as the service type.
   * Choose the respective image bins and click **Flash Execute**.
   * Flash the pre-generated model binary: `Model.bin`. Due to memory constraints, need to burn the Model weights to Flash. 
     - Location(Windows): `Bin_Location\Output\B0_Flash\Components`
     - Location(Linux): `bin\Output\B0_Flash\Components`
     - Flash address: `0x629000`
     - **Calculation Note:** Flash address is determined by the sum of the `host_image` size and the `image_offset_SDK_image_B_offset` (parameter, which is defined within `NVM_data.json`). It's crucial that the resulting address is aligned to a sector boundary (a multiple of 4096 bytes).This calculated resulting address should then be assigned to the `image_offset_Model_A_offset` macro in your `NVM_data.json` file.
   - Flash the generated `B0_flash_full_image_GD25LE128_67Mhz_secured.bin` or `B0_host_full_image_secured.bin` file

   Refer to the [Astra MCU SDK VSCode Extension User Guide](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf) for detailed instructions on flashing.

### Running the Application

1. **Open SynaToolkit_2.5.0**

2. **Before running the application, make sure to connect a USB cable to the Application SR110 USB port on the Astra Machina Micro board and then press the reset button**
   - For logging output, connect to DAP logger port  

   ![Serial Connection](assets/image_1.png)

3. **The example logs will then appear in the logger window.**  

   ![Usecase Logs](assets/image_2.png)
     