# AUDIO MIC Application

## Description

The UC_AUDIO_MIC use case demonstrates the seamless routing of audio data from the Microphone Digital Data Format (DDF) to both the I2S interface and LP_Sense memory. It serves as a reference implementation for validating audio data compatibility across interfaces and can be effectively utilized by following the build, run, and results guidelines provided.

> Note: The audio use case involves getting DMIC input and converting it to PCM data in I2S format. Since the on-board doesn't have ADC, we need to interface the signals in 40 pin header(J25.3, J25.4, J25.5) with an external board that supports ADC, thereby achieving audio output at the speaker.

## Build Instructions

### Prerequisites
- [GCC/AC6 build environment setup](../../../docs/build_env)
- [Astra SR MCU VS Code Extension installed and configured](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.pdf)
- [SynaToolkit installed and configured](../../../docs/Synatoolkit_User_Guide.pdf)

### Configuration and Build Steps

1. **Select Default Configuration**
   ```bash
   make cm55_audio_mic_defconfig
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
   - Connect to the newly enumerated COM port
   - For logging output, connect to DAP logger port

   ![Audio mic logs](assets/image_1.png)

2. **Enter the build command and Execute**

   The following build commands can be used to create, start, stop, and kill the use case.

   • **buildcmd 0 1 6 1 12** – Create 
   
   ![audio mic logs](assets/image_2.png)

   • **buildcmd 0 1 6 2 12** – Start 
   
   ![audio mic logs](assets/image_3.png)

   • **buildcmd 0 1 6 3 12** – Stop 
   
   ![audio mic logs](assets/image_4.png)

   • **buildcmd 0 1 6 5 12** – Kill 
   
   ![audio mic logs](assets/image_5.png)
