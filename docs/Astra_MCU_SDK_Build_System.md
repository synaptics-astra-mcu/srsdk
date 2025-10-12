# Astra MCU SDK Build System
## contents
- [Requirements ](#requirements)
- [Build system](#project-build-system)
- [Build via cli](#building-astra-mcu-sdk-via-native-cli-tools)
    - [Load Default Configuration](#load-default-configuration)
    - [Menuconfig](#menuconfig)
    - [Build project](#build-project)
    - [Clean the build](#clean-the-build)
    - [Help](#help)
- [Generate Binary Images](#binary-generation)
    - [Generate Flash Binary](#generate-flash-binary)
    - [Generate Host Binary](#generate-host-binary)
    - [Arguments Description](#arguments-description)

The purpose of this document is to provide an overview of the build systems used in the Astra MCU SDK.

---

## Requirements

Please ensure that your system was set up according to one of the installations listed below
- Astra MCU SDK setup for Windows with ARM Compiler : [Setup_for_Astra_MCU_SDK_in_Windows_for_ARM_Compiler](./build_env/Astra_MCU_SDK_Windows_env_with_ARM_Compiler.md)
- Astra MCU SDK setup for Windows with GCC : [Setup_for_Astra_MCU_SDK_in_Windows_for_GCC](./build_env/Astra_MCU_SDK_Windows_env_with_gcc.md)
- Astra MCU SDK setup for linux with ARM Compiler : [Setup_for_Astra_MCU_SDK_in_Linux_for_ARM_Compiler](./build_env/Astra_MCU_SDK_Linux_env_with_ARM_Compiler.md)
- Astra MCU SDK setup for linux with GCC : [Setup_for_Astra_MCU_SDK_in_Linux_for_GCC](./build_env/Astra_MCU_SDK_Linux_env_with_gcc.md)

---

## Project build system
- The configuration of parameters and the build process are handled by Kconfig configuration system and CMake build system along with Ninja generator respectively.
- Windows native CMD or Powershell as well as VS CODE, ... internal terminals can be used as  Command line build environment
- The Astra MCU SDK is built and compiled using the CMake build flow, this flow requires manually calling several commands. To automate this flow a makefile has been created that automates all the steps. You can use this makefile to execute all the functionalities.

---

## Building Astra MCU SDK via Native CLI Tools

### Load Default Configuration

- The Astra MCU SDK offers several example applications, each demonstrating different features and use cases of the platform. 
- To configure the build system for a specific application or project, you need to select an appropriate defconfig file. 
- These files define the default configuration options and are located in the *astra_mcu_sdk/examples/configs directory*.

These are the available defconfig files in Astra MCU SDK

- cm55_audio_mic_defconfig
- cm55_clk_sample_app_defconfig
- cm55_cmsis_dap_fw_defconfig
- cm55_demo_sample_app_defconfig
- cm55_doorbell_defconfig
- cm55_fatfs_sample_app_defconfig
- cm55_gpio_sample_app_defconfig
- cm55_i2c_sample_app_defconfig
- cm55_inference_basic_flash_sample_app_defconfig
- cm55_inference_basic_sample_app_defconfig
- cm55_person_classification_defconfig
- cm55_person_detection_defconfig
- cm55_person_pose_detection_defconfig
- cm55_person_segmentation_defconfig
- cm55_pinmux_sample_app_defconfig
- cm55_serial_camera_door_bell_defconfig
- cm55_sdio_sample_app_defconfig
- cm55_spi_sample_app_defconfig
- cm55_sr110_bootloader_defconfig
- cm55_tflite_micro_defconfig
- cm55_uart_sample_app_defconfig
- cm55_usb_cdc_camera_sensor_tx_sample_app_defconfig
- cm55_usb_cdc_echo_sample_app_defconfig
- cm55_usb_cdc_image_downloader_sample_app_defconfig
- cm55_usb_cdc_rx_sample_app_defconfig
- cm55_usb_cdc_tx_counter_sample_app_defconfig
- cm55_usb_cdc_tx_sample_app_defconfig

> *The actual list of available defconfig files may vary. Please refer to the astra_mcu_sdk/examples/configs directory for the latest options.*

Run the following to apply a default configuration:

```
make <application>_defconfig
```

>💡Tip: Run *make list_defconfigs / make help* to list the available defconfig files.

This applies the corresponding application_defconfig from *examples/configs/* and generates a .config file.

Example:

```
make cm55_demo_sample_app_defconfig
```

Expected Output:

```
Loaded configuration 'astra_mcu_sdk/examples/configs cm55_demo_sample_app_defconfig'
Configuration saved to '.config'
```

After selecting the application, you can verify that the correct configurations are applied by inspecting the generated .config file:

```
cat .config
```

This step ensures the expected features and modules are enabled before building the project.

> Note: By default, these applications are configured to compile with GCC and are set to target the RDK board.

---

### Menuconfig

A GUI based menuconfig interface is available to modify the project settings


```makefile
make menuconfig
```

This command will:

- Launch an interactive, terminal-based GUI interface.
- Display categorized configuration menus and options available for the project.
- Allow the user to enable, disable, or modify various settings.

    - In the *Astra MCU SDK Build Configuration* menu, you can select the Project, Build Type (Release / Debug / UnitTestDebug), Compiler (GCC / AC6), Board (SR110_RDK).

Changes made using menuconfig will update the .config file, which is used in subsequent build steps.

> *Make sure to save your changes before exiting the interface, otherwise modifications will be discarded.*

---

### Select Board Revision

After loading the default configuration, you can select the desired board and its revision using the interactive menuconfig interface.

   >💡Tip: Run `make menuconfig` to modify the board configuration via a GUI.

   | Configuration | Menu Navigation | Action |
   |---------------|-----------------|---------|
   | **Board Revision** | `SRSDK BUILD CONFIGURATION → Board → <Board> Revisions` | Select the required Board Revision |

> Note: The default Board Revision is set to REV B. To change this, follow the steps mentioned above to select the appropriate revision.

---

### Build project

After selecting the desired application, the corresponding configuration is loaded into the .config file. This configuration determines which features, modules, and settings are included in the build.

#### To start the build process

```makefile
make build
```
>💡Tip: Running make without any arguments will automatically trigger the build

What This Command Does

- Generate Configuration Header.

- The build system invokes Kconfiglib's genconfig script to generate the configuration header file (*config.h*) from the .config file.

- The generated *config.h* file is saved in the build directory.

- CMake is then configured using the project’s CMakeLists and the generated configuration.

- The Ninja build system is used to compile the sources and link them to produce the final executable.

#### Output

The final output is an executable in AXF or ELF format.

Output Path:
out/<project_name>/<build_type>/<project_name>.elf or .axf

*Example:
out/sr110_cm55_fw/debug/sr110_cm55_fw.elf*

### Clean the build

To clean the build

```makefile
make clean
```

### Help

The `make help` command displays a list of available build commands and their descriptions. It provides a quick reference for users to understand the available build targets, configuration options, and other utility commands within the build system.

Usage:

```
make help
```

Output:
```
To apply default settings for an application, run:
  make <name_of_application>
  example: make cm55_demo_sample_app

To build the project, just run:
  make
  or
  make build
Other useful targets:
  clean                 Remove build output directories
  help                  Show this help message
  list_defconfigs       List all available defconfig options
  menuconfig            Run interactive Kconfig menu
  save_defconfig       Save current minimal configuration as defconfig

Available defconfigs:

  - cm55_audio_mic_defconfig
  - cm55_clk_sample_app_defconfig
  - cm55_cmsis_dap_fw_defconfig
  - cm55_demo_sample_app_defconfig
  - cm55_doorbell_defconfig
  - cm55_gpio_sample_app_defconfig
  - cm55_i2c_sample_app_defconfig
  - cm55_inference_basic_flash_sample_app_defconfig
  - cm55_inference_basic_sample_app_defconfig
  - cm55_person_classification_defconfig
  - cm55_person_detection_defconfig
  - cm55_person_pose_detection_defconfig
  - cm55_person_segmentation_defconfig
  - cm55_pinmux_sample_app_defconfig
  - cm55_serial_camera_door_bell_defconfig
  - cm55_sr110_bootloader_defconfig
  - cm55_tflite_micro_defconfig
  - cm55_uart_sample_app_defconfig
  - cm55_usb_cdc_camera_sensor_tx_sample_app_defconfig
  - cm55_usb_cdc_echo_sample_app_defconfig
  - cm55_usb_cdc_image_downloader_sample_app_defconfig
  - cm55_usb_cdc_rx_sample_app_defconfig
  - cm55_usb_cdc_tx_counter_sample_app_defconfig
  - cm55_usb_cdc_tx_sample_app_defconfig
```
---

## Binary Generation

After building the application, the generated .elf/.axf executable must be converted into a downloadable .bin image for flashing or host-based download.
Use the following commands to generate the required Flash and Host binary images from your build output.
The image conversion utility is located under *tools/srsdk_image_generator*.

### Generate Flash Binary

```bash
python srsdk_image_generator.py \
    -B0 \
    -flash_image \
    -sdk_secured \
    -spk "<path_to_spk_bin>" \
    -apbl "<path_to_apbl_axf>" \
    -m55_image "<path_to_m55_elf>" \
    -model "<model_name_or_empty>" \
    -flash_type "<flash_part_number>" \
    -flash_freq "<flash_frequency_mhz>"
```

### Generate Host Binary

```bash
python srsdk_image_generator.py \
    -B0 \
    -host_image \
    -sdk_secured \
    -spk "<path_to_spk_bin>" \
    -apbl "<path_to_apbl_axf>" \
    -m55_image "<path_to_m55_elf>"
```

---

### **Arguments Description**

| Argument       | Description                                                      | Default Value                                                                           |
| -------------- | ---------------------------------------------------------------- | --------------------------------------------------------------------------------------- |
| `-B0`          | Target chip revision                                             | B0                                                                                      |
| `-flash_image` | Generate flash image (used for programming the external flash)   | —                                                                                       |
| `-host_image`  | Generate host image (used for USB/UART download)                 | —                                                                                       |
| `-sdk_secured` | Use secured SDK flow                                             | Enabled by default                                                                      |
| `-spk`         | Path to secure provisioning key `.bin` file (SPK)                | `tools/srsdk_image_generator/B0_input_examples/spk_rc3_0_secure_otpk_0605.bin`          |
| `-apbl`        | Path to AP Bootloader `.axf` file                                | `tools/srsdk_image_generator/B0_input_examples/sr100_b0_bootloader_ver_0x012F_ASIC.axf` |
| `-m55_image`   | Path to the generated application `.elf` / `.axf` from SDK build | Generated by SDK build flow (e.g., `out/<project>/<type>/*.elf`)                        |
| `-model`       | Optional model name to be added to image metadata                | `""` (empty)                                                                            |
| `-flash_type`  | External flash part number                                       | `GD25LE128` *(Supported: GD25LE128, W25Q128, MX25U128)*                                 |
| `-flash_freq`  | SPI clock frequency for external flash (MHz)                     | `67` *(Supported: 34, 67, 100, 134)*                                                    |

---

> Note
The default *spk* and *apbl* files are located at:

```
tools/srsdk_image_generator/B0_input_examples/
```

> These defaults will work for typical SR110\_RDK secure flashing.
> Only override them if using a custom key or bootloader.
