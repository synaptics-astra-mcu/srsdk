<!--
Copyright (c) 2025 Synaptics Incorporated
SPDX-License-Identifier: Apache-2.0
-->

# IIM423XX Driver Sample Application

## Description

The IIM423XX sample application validates I3C controller-side communication with the IIM423XX sensor driver integration on supported boards. It covers I3C bus bring-up, Dynamic Address Assignment (DAA), and sensor feature validation flows such as accelerometer read, FIFO burst read, tilt detection, tap detection, and wake-on-motion.

The sample includes the following validation flows:
- **Controller-mode bus bring-up:** initialize I3C controller stack and run DAA.
- **IIM423XX feature tests:** run selected sensor test flow from Kconfig/defconfig.
- **Feature-specific runtime validation:** verify register access, polling flow, and pass/fail logs for each selected test case.

During each run, the app logs initialization status, test execution progress, and pass/fail output.

The example uses a common app source tree with board-specific setup under `hw/<BOARD>/`:
- Common application sources are in app root (`main.c`, `iim423xx_sample_app.c`, `iim423xx_sample_app.h`).
- Application defconfigs are under `configs/`.
- Board-specific setup is selected from `hw/<BOARD>/`.

The IIM423XX reference driver is integrated via submodule under:

`examples/driver_examples/iim423xx_sample_app/Iim423xx`

## Supported Boards

This application supports:
- `SL2610_PEK`

## Prerequisites

- Choose **one** setup path:
  - **CLI**: [Setup and Install SDK using CLI](../../../docs/Astra_MCU_SDK_Setup_and_Install_CLI.md)
  - **VS Code**: [Setup and Install SDK using VS Code](../../../docs/Astra_MCU_SDK_Setup_and_Install_VsCode.md)

## Repository Clone and Submodule Setup

Use the following steps to clone and initialize this branch:

```bash
git clone git@github.com:syna-eepd/srsdk-iot-srsdk.git
cd srsdk-iot-srsdk
git checkout br_iim423xx_sensor_validation
git submodule sync --recursive
git submodule update --init --recursive
```

Verify submodule checkout:

```bash
git submodule status
ls examples/driver_examples/iim423xx_sample_app/Iim423xx
ls examples/driver_examples/iim423xx_sample_app/Iim423xx/Iim423xx
```

## Required Driver Patch (After Pull)

After pulling this branch, apply the bundled patch from the SDK root:

```bash
git -C examples/driver_examples/iim423xx_sample_app/Iim423xx apply ../iim423xx_i3c_init_fix.patch
```

To inspect the applied code change from the SDK root, run:

```bash
git -C examples/driver_examples/iim423xx_sample_app/Iim423xx diff -- Iim423xx/Iim423xxDriver_HL.c
```

To restore the driver file back to its original submodule state, run:

```bash
git -C examples/driver_examples/iim423xx_sample_app/Iim423xx restore Iim423xx/Iim423xxDriver_HL.c
```

Patch file:

`examples/driver_examples/iim423xx_sample_app/iim423xx_i3c_init_fix.patch`

For the `IIM423XX_UI_I3C` path, this block skips `inv_iim423xx_device_reset()` and performs only the minimum initialization needed to keep the I3C communication context intact. It reinitializes transport, ensures bank 0 is selected, restores `endianess_data`, and sets the default internal fields required by the driver helper flow. Unlike `inv_iim423xx_device_reset()`, it does not perform a soft reset, wait for reset completion, or run the full post-reset recovery sequence.

## Project Configuration Selection

Before building, choose the project configuration (defconfig) from `configs/`.

You can:
- Select required defconfig directly from the app's `configs/` directory.
- Run `make list_defconfigs` from this app directory.

**Available defconfigs (`SL2610_PEK`):**
- `sl2610_pek_cm52_i3c_iim_read_accel_data_defconfig`: accelerometer data read validation.
- `sl2610_pek_cm52_i3c_iim_read_fifo_defconfig`: FIFO burst read validation.
- `sl2610_pek_cm52_i3c_iim_tilt_detection_defconfig`: tilt detection validation.
- `sl2610_pek_cm52_i3c_iim_tap_detection_defconfig`: tap detection validation.
- `sl2610_pek_cm52_i3c_iim_wake_on_motion_defconfig`: wake-on-motion validation.

Default defconfig for this app:
- `sl2610_pek_cm52_i3c_iim_read_accel_data_defconfig`

## Mode Configuration (Important)

This app is configured for **controller-only** validation flow in this branch.

### Validation

Use any one of the following defconfigs:
- `sl2610_pek_cm52_i3c_iim_read_accel_data_defconfig`
- `sl2610_pek_cm52_i3c_iim_read_fifo_defconfig`
- `sl2610_pek_cm52_i3c_iim_tilt_detection_defconfig`
- `sl2610_pek_cm52_i3c_iim_tap_detection_defconfig`
- `sl2610_pek_cm52_i3c_iim_wake_on_motion_defconfig`

## Logger Interface Configuration

The checked-in defconfigs enable UART0 logger:
- `CONFIG_LOGGER_IF_UART_0=y`

Observe runtime logs on UART0 unless you intentionally change logger configuration.

## Connections

### General host connections

- Power the board using designated adapter.
- Connect UART0 to host machine for serial logs.
- Connect USB2 if using USB image-loading workflow.

### Single-board validation

- Use one `SL2610_PEK` board.
- Ensure the board has the required IIM423XX sensor connection for this sample path.
- Optional: connect a logic analyzer to I3C lines for bus-level monitoring.

## Building and Flashing the Example using VS Code

Use VS Code flow from platform guides:
- [SL2610 Build and Flash with VS Code](../../../docs/SL2610/SL2610_Build_and_Flash_with_VSCode.md)
- [Astra MCU SDK VS Code Extension User Guide](../../../docs/Astra_MCU_SDK_VSCode_Extension_User_Guide.md)

**Build (VS Code):**
1. Open **Build and Deploy** -> **Build Configurations**.
2. Select **iim423xx_sample_app** in project configuration dropdown.
3. Choose required defconfig for the feature you want to validate.
4. Build with **Build (SDK+Project)** for first build.
5. Use **Build (Project)** for rebuilds.

**Flash (VS Code):**
1. Generate required sub-image (`sysmgr.subimg.gz`) using image generation flow.
2. Open **Image Flashing (SL2610)**.
3. Select **Flash Target** as **M52 Image**.
4. Select generated image path.
5. Start flashing.

---

## Building and Flashing the Example using CLI

Use CLI flow from:
- [SL2610 Build and Flash with CLI](../../../docs/SL2610/SL2610_Build_and_Flash_with_CLI.md)
- [Astra MCU SDK User Guide](../../../docs/Astra_MCU_SDK_User_Guide.md)

**Build (CLI):**
1. From app directory:
   ```bash
   cd <sdk-root>/examples/driver_examples/iim423xx_sample_app
   export SRSDK_DIR=<sdk-root>
   ```
2. Build selected defconfig:
   ```bash
   make <iim423xx_testcase_defconfig> BUILD=SRSDK
   make build
   ```
3. For faster rebuilds after first SDK package generation:
   ```bash
   make <iim423xx_testcase_defconfig> BUILD=NONE
   make build
   ```

**Build outputs (CLI):**
- Application binary: `<app-dir>/out/<target>/release/<target>.elf`
- App-local SDK package: `<app-dir>/install/<BOARD>/<BUILD_TYPE>/`

**Flash (CLI):**

1. Build the SL2610 bootloader image.
   ```bash
   cd <sdk-root>
   export SRSDK_DIR=<sdk-root>
   make <SL2610_Bootloader_defconfig> BOARD=<BOARD>
   make astrasdk
   ```

2. Generate system sub-image.
   ```bash
   cd <sdk-root>/examples/driver_examples/iim423xx_sample_app
   export SRSDK_DIR=<sdk-root>
   make imagegen
   ```

3. Load image to target using your standard workflow (USB drive or USB boot tool), as documented in:
   [SL2610 Build and Flash with CLI](../../../docs/SL2610/SL2610_Build_and_Flash_with_CLI.md)

**USB drive flash workflow**

Ensure eMMC is already flashed on the device, then:
1. Copy `sysmgr.subimg.gz` to a USB pendrive.
2. Insert the USB pendrive into the device.
3. In the U-Boot console, run:
   ```text
   img2sd usbh sysmgr.subimg.gz sd6
   ```

**USB boot tool RAM-execution workflow**

1. Copy the shared `preboot.subimg.gz` to a USB drive and flash it to partition `b1`:
   ```text
   img2sd usbh preboot.subimg.gz b1
   ```
2. Reset the board so it loads the preboot image with USB boot support.
3. Extract `sysmgr.subimg.gz` to `sysmgr.subimg`.
4. Update the provided USB boot script with:
   - The COM port connected to the device.
   - The path to `sysmgr.subimg`.
5. Run the script:
   ```bash
   python flash_script.py
   ```

For other supported loading methods, refer to the [SL2610 Build and Flash with CLI](../../../docs/SL2610/SL2610_Build_and_Flash_with_CLI.md) guide.

---

## Running the Application

1. Complete board connections from **Connections** section.
2. Flash image for selected defconfig.
3. Open UART0 serial console.
4. Reset the board and observe logs.
5. Confirm test pass/fail for selected feature testcase.
