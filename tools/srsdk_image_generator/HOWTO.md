# SRSDK Image Generator User Guide

## Overview

`srsdk_image_generator` builds SR110 B0 deployment images from SPK/APBL/FW inputs.

- Generates **flash full images**, **host full images**, or both.
- Supports **secure** and **non-secure** SDK flows.
- Produces component binaries, full images, FW update images, and logs under `Output/`.

This local guide replaces the external Confluence reference and is aligned with:
- Tool implementation in `srsdk_image_generator.py` and `Services/`
- Input JSON templates in `Input_Config/`
- Internal PDF reference file: `/home/somes/tools_cleanup/srsdk/srsdk_img_gen_usr_guide.pdf`

## Tool Location

From SDK root:

```sh
cd tools/syna_toolkit/syna_gui/syna_main_gui_app/srsdk_image_generator
```

Main files:

- `srsdk_image_generator.py`: CLI entry point
- `Input_Config/`: flash attributes and image config JSONs
- `Inputs/`: sample SPK/APBL/FW/model inputs
- `Output/`: generated artifacts (created at runtime)
- `Log/Image_generator_Logger.txt`: run log (created at runtime)

## Prerequisites

### Python

- Python 3.x
- Dependency:

```sh
pip install -r requirements.txt
```

`requirements.txt` currently includes:
- `pycryptodome`

### Toolchain Binaries in PATH

The generator invokes ARM GNU tools directly. Ensure these commands are available in `PATH`:

- `arm-none-eabi-objcopy`
- `arm-none-eabi-objdump`
- `arm-none-eabi-readelf`

If they are missing, `.axf/.elf` conversion and section parsing will fail.

## Supported Inputs

| Input | Argument | Required | Expected Type |
|:---|:---|:---|:---|
| SPK image | `-spk` | Yes (for full flow) | `.bin` |
| APBL image | `-apbl` | Yes (for full flow) | `.axf` or `.elf` |
| M55 image | `-m55_image` | Yes (for full flow) | `.axf` or `.elf` |
| M4 image | `-m4_image` | Optional | `.axf` |
| NPU_C image | `-npu_c_image` | Optional, requires M4 | `.bin` |
| Model image | `-model` | Optional | `.bin` |
| Flash attributes JSON | `-json_attr` | Optional | `.json` |
| Parse attributes from flash image | `-parse_attr` | Optional | `.bin` |

## CLI Arguments

### Core Selection

- `-B0`: select B0 chip flow (required for normal generation)

### Output Type

- `-flash_image`: generate flash full image only
- `-host_image`: generate host full image only
- if neither is provided, both are generated

### Security Mode

- `-sdk_secured`: secured SDK image flow
- `-sdk_non_secured`: non-secure SDK image flow
- `-model_secured`: secured model flow
- `-model_non_secured`: non-secure model flow

Note: model cannot be secured if SDK is non-secured.

### Flash Parameters

- `-flash_type`: `GD25LE128` | `W25Q128` | `MX25U128`
- `-flash_freq`: `34` | `67` | `100` | `134`
- `-Q4`: `1` or `0` (4-bit support flag)
- `-single_slot`: generate A-slot-only package (no B images)

### Misc

- `-v` / `--version`: print tool version

## Typical Commands

### Generate Flash + Host (secure, single-slot)

```sh
python srsdk_image_generator.py \
  -B0 \
  -sdk_secured \
  -spk "Inputs/spk_rc4_1_0_secure_otpk.bin" \
  -apbl "Inputs/sr100_b0_bootloader_ver_0x012F_ASIC.axf" \
  -m55_image "Inputs/cm55_fw_example.axf" \
  -m4_image "Inputs/cm4_fw_example.axf" \
  -npu_c_image "Inputs/npu_c_example.bin" \
  -model "Inputs/model_a_example.bin" \
  -flash_type GD25LE128 \
  -flash_freq 67 \
  -single_slot
```

### Generate Flash Only

```sh
python srsdk_image_generator.py \
  -B0 \
  -flash_image \
  -sdk_secured \
  -spk "<path_to_spk.bin>" \
  -apbl "<path_to_apbl.axf_or_elf>" \
  -m55_image "<path_to_m55.axf_or_elf>" \
  -flash_type GD25LE128 \
  -flash_freq 67
```

### Generate Host Only

```sh
python srsdk_image_generator.py \
  -B0 \
  -host_image \
  -sdk_non_secured \
  -spk "<path_to_spk.bin>" \
  -apbl "<path_to_apbl.axf_or_elf>" \
  -m55_image "<path_to_m55.axf_or_elf>"
```

### Parse Flash Attributes from an Existing Binary

```sh
python srsdk_image_generator.py -B0 -parse_attr "<path_to_flash_image.bin>"
```

## Input Configuration Files

Default configuration files in `Input_Config/`:

- `Flash_attributes.json`: flash attributes structure and offsets
- `Images_Parameters.json`: image metadata, key/IV/crypto paths
- `Config_Parameters.json`: image load addresses and memory regions
- `NVM_data.json`: NVM payload data
- `Fw_Update_Parameters.json`: FW update file header layout

You can override flash attributes at runtime using `-json_attr`.

## Output Artifacts

Generated under `Output/`:

- `B0_Flash/`
- `B0_Host/`
- `Components/` subfolders under each output type
- Optional FW update composites (when not using `-single_slot`)
- `Sub_Images/` temporary workspace (zipped/cleaned by tool flow)

Run logs:

- `Log/Image_generator_Logger.txt`

## Build Windows Executable

From this directory:

```sh
pyinstaller --onefile --clean srsdk_image_generator.py
```

Executable output is created by PyInstaller in its standard `dist/` folder.

## Troubleshooting

- `ModuleNotFoundError: No module named 'Crypto'`
  - Run `pip install -r requirements.txt`

- `arm-none-eabi-objcopy/readelf/objdump not found`
  - Install ARM GNU toolchain and add its `bin` directory to `PATH`

- `Wrong File extention`
  - Validate file extensions for each input argument

- `Missing FW M4 Image. The NPU_C can not run without M4`
  - Provide `-m4_image` when using `-npu_c_image`

- `Missing FW (M55) Input Files`
  - Provide `-m55_image` when providing APBL/full flow arguments

- Security/key related failures in GenX/APBL packaging
  - Verify key/IV paths in `Input_Config/Images_Parameters.json`

## Notes

- Current tool flow is B0-focused (`-B0`).
- If `-flash_image` and `-host_image` are both omitted, both image types are generated by default.
- `run_srsdk_image_generator.bat` includes a ready-to-run Windows example command.
