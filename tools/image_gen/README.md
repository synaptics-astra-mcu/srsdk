<!--
Copyright (c) 2025 Synaptics Incorporated
SPDX-License-Identifier: Apache-2.0
-->

# syna_img_tool — Image Generation Tool

A multi-boot-source firmware image generation and inspection tool for the SL2610 (CM52) platform.

Supports three boot sources: **XSPI** (external SPI flash), **eMMC**, and **USB** boot.

---

## Directory Structure

```
tools/image_gen/
├── syna_img_tool.py          # Main tool (all functionality)
├── bin/
│   └── genx_img_v3           # genx_img signing binary
└── sl2610/
    ├── inp.json              # Image configuration (ELF paths, image IDs, packing rules)
    ├── xspi.pt               # XSPI flash partition map
    ├── emmc.pt               # eMMC GPT partition list
    └── xspi/
        └── flash_attr/
            ├── W25Q128JW-1BIT   # Flash attribute binary (1-bit SPI)
            └── W25Q128JW-4BIT   # Flash attribute binary (4-bit QSPI)
```

---

## Required Environment Variables

| Variable      | Purpose                                                                             |
|---------------|-------------------------------------------------------------------------------------|
| `SRSDK_DIR`   | SDK root — all `filepath` entries in `inp.json` are relative to this               |
| `APP_DIR`     | Application (`examples/`) root — output is written here under `out/image/`         |
| `TOOLS_DIR`   | Tools root — signing binary (`bin/genx_img_v3`) and signing keys resolved from here |

These are set automatically when invoking the tool via the SDK `make imagegen` target.

---

## Quick Start

```bash
# From the examples/ directory (recommended — sets all env vars automatically)
make imagegen BOARD=SL2610_RDK

# Or invoke directly (env vars must be set manually)
cd $APP_DIR
python $SRSDK_DIR/tools/image_gen/syna_img_tool.py --imagegen \
    --boot_source xspi \
    --xspi_map $SRSDK_DIR/tools/image_gen/sl2610/xspi.pt
```

---

## CLI Reference

```
python syna_img_tool.py [OPTIONS] [file]

Image generation:
  --imagegen                        Generate firmware images
  --boot_source {emmc,xspi,usb,all} [...]
                                    Boot source(s) to build (default: all)
  --config_file FILE                Image config JSON (default: sl2610/inp.json)
  --gpt_pt FILE                     GPT partition list for eMMC (default: sl2610/emmc.pt)
  --xspi_map FILE                   XSPI flash map (default: sl2610/xspi.pt)
  --xspi_flash_attr FILE            Flash attribute binary
                                    (default: sl2610/xspi/flash_attr/W25Q128JW-1BIT)
  --xspi_total_size HEX             Total XSPI flash size (default: 0x4000000 = 64 MB)
  --genx_tool PATH                  Override path to genx_img signing binary

Inspection / parsing:
  --parse [file]                    Parse and dump a signed sub-image binary
  --parse_xspi [file]               Parse a flat xspi.bin (infers layout from boot table
                                    or uses --xspi_map; defaults to
                                    out/image/XSPIimg/<name>)
  --parse_gpt [file]                Parse a gpt.bin and print the GPT header + partition
                                    table (defaults to out/image/eMMCimg/gpt.bin)

Common:
  --debug                           Enable verbose debug output
  -h, --help                        Show this help
```

---

## Two-Stage Generation Flow

Image generation always runs in two sequential stages regardless of how many boot sources are selected.

```mermaid
flowchart TD
    A(["fa:fa-terminal  make imagegen / syna_img_tool.py --imagegen"])
    A --> B["SynaImgTool\nread CONFIG_PROJECT from .config\nresolve inp.json / xspi.pt / emmc.pt"]

    B --> S1

    subgraph S1 ["Stage 1 — Sign Binaries  (runs once, shared by all boot sources)"]
        direction TB
        J1["For each entry in\nboot_stage1_images + boot_stage2_images"]
        J1 --> J2{sign field?}
        J2 -- "none\n(raw key store)" --> J3["copy file as-is\nto intermediate/"]
        J2 -- "presigned\n(SPK, tzk, bl)" --> J4["copy & truncate/pad\nto declared size"]
        J2 -- "required\n(BL, SM, …)" --> J5["objdump → sections\nobjcopy → flat binary"]
        J5 --> J6["append segment trailer\n0xDEADC0DE magic"]
        J6 --> J7["write extras.bin\n(load_addr + entry_point)"]
        J7 --> J8["genx_img\n-t type -n K1_B.EC521.priv.pem\n→ image_name.subimg"]
        J8 --> J9[("intermediate/\n*.subimg")]
        J3 --> J9
        J4 --> J9
    end

    J9 --> S2

    subgraph S2 ["Stage 2 — Pack Boot Images  (once per requested boot source)"]
        direction LR
        P1["XSPI packer\nXspiImageGenerator"] --> O1[("XSPIimg/spi.bin")]
        P2["eMMC packer\nEmmcImageGenerator"] --> O2[("eMMCimg/\npreboot.subimg.gz\nsysmgr.subimg.gz\ngpt.bin")]
        P3["USB packer\nUsbImageGenerator"] --> O3[("USBimg/\nkeys.bin  spk.bin\nm52bl.bin  sysmgr.subimg")]
    end
```

### Stage 1 — Sign Binaries (once, shared)

All ELF and binary inputs from `inp.json` are processed:

1. `arm-none-eabi-objdump` extracts CODE/DATA/LOAD sections from each ELF.
2. `arm-none-eabi-objcopy` writes each section to a flat binary.
3. A 16-byte **extras** file is written (`load_address` + `entry_point`).
4. A trailer (segment descriptors + `0xDEADC0DE` magic) is appended to the flat binary.
5. `genx_img` signs the binary → `<image_name>.subimg` written to `intermediate/`.

Only entries with `"sign": "required"` go through this pipeline. Entries with
`"sign": "none"` (raw key stores) and `"sign": "presigned"` (pre-built binaries
such as SPK) are copied directly without re-signing.

Signed sub-images land in:
```
$APP_DIR/out/image/intermediate/
```

### Stage 2 — Pack Boot Images (once per boot source)

Each requested boot source reads from `intermediate/` and assembles its final image:

| Boot Source | Output directory           | Output files                                          |
|-------------|----------------------------|-------------------------------------------------------|
| XSPI        | `out/image/XSPIimg/`       | `spi.bin` (flat flash image)                          |
| eMMC        | `out/image/eMMCimg/`       | `preboot.subimg.gz`, `sysmgr.subimg.gz`, `gpt.bin`   |
| USB         | `out/image/USBimg/`        | `keys.bin`, `spk.bin`, `m52bl.bin`, `sysmgr.subimg`  |

### XSPI Packing Detail

```mermaid
flowchart TD
    subgraph IN ["intermediate/  (from Stage 1)"]
        I1(["m52bl.subimg\n(signed BL)"])
        I2(["sysmgr.subimg\n(signed SM)"])
        I3(["K0_SYNA … K1_D\n(raw key stores)"])
        I4(["spk.bin\n(presigned SPK)"])
        I5(["tzk.subimg / bl.subimg\n(presigned stage-2)"])
    end

    subgraph PB ["_build_preboot()"]
        direction TB
        PB1["concatenate in inp.json order:\nK0_SYNA K0_OEM K0_3RD\nK1_A K1_B K1_C K1_D\nSPK  m52bl"]
        PB1 --> PB2(["intermediate/preboot.subimg"])
    end

    subgraph BI ["XspiBootinfoBuilder.generate()"]
        direction TB
        BI1["parse xspi.pt → flash_map\nload preboot_layout from inp.json\nbuild flash_attr block\n(offsets @ 0x74–0x8C)"]
        BI1 --> BI2["generate boot entries\n(16 B each: pt_entry_off, pt_id,\npt_size_KB, flash_offset)"]
        BI2 --> BI3["assemble:\nflash_attr x2 + bp_indicate x2\n+ boot entries A [+ B]\ntruncate to 20 KB"]
        BI3 --> BI4(["XSPIimg/bootinfo.subimg"])
    end

    subgraph FI ["_assemble_flat_image()"]
        direction TB
        FI1["walk flash_map in order\nplace each partition at\ncumulative offset\npad remainder with 0xFF"]
        FI1 --> FI2(["XSPIimg/spi.bin"])
    end

    I3 --> PB1
    I4 --> PB1
    I1 --> PB1
    PB2 --> BI1
    PB2 --> FI1
    BI4 --> FI1
    I2 --> FI1
    I5 --> FI1
```

---

## XSPI Image Layout

The XSPI flat image is assembled from the partition map in `xspi.pt`. Each partition is placed
at its cumulative flash offset and padded with `0xFF` to its declared size.

```
Flash Map (xspi.pt):
  0x000000   bootinfo    64 KB   — BootROM partition table (generated by XspiBootinfoBuilder)
  0x010000   preboot    256 KB   — Key stores + SPK + bootloader (m52bl)
  0x050000   sysmgr     256 KB   — System manager firmware (signed sub-image)
  0x090000   tzk        700 KB   — TrustZone kernel (presigned)
  0x13D000   bl         800 KB   — AP bootloader (presigned)
```

### Preboot Container Layout

The `preboot` partition is a flat container assembled by concatenating `boot_stage1_images`
entries in JSON order. Offsets and sizes come from the `"offset"` and `"size"` fields in
`inp.json`:

```
preboot @ 0x010000:
  +0x000000  K0_SYNA    4 KB   (raw key store, sign=none)
  +0x001000  K0_OEM     4 KB   (raw key store, sign=none)
  +0x002000  K0_3RD     4 KB   (raw key store, sign=none)
  +0x003000  K1_A       4 KB   (raw key store, sign=none)
  +0x004000  K1_B       4 KB   (raw key store, sign=none)
  +0x005000  K1_C       4 KB   (raw key store, sign=none)
  +0x006000  K1_D       4 KB   (raw key store, sign=none)
  +0x007000  SPK      128 KB   (presigned, truncated/padded to "size")
  +0x027000  m52bl  remainder  (signed BL, sign=required)
```

### Bootinfo Partition Layout

`bootinfo.subimg` is generated by `XspiBootinfoBuilder` and placed at flash offset 0.
BootROM reads it to locate every sub-image on flash. The final binary is truncated to 20 KB.

```
bootinfo (truncated to 20 KB):
  0x0000  flash_attr copy 1  (4 KB)  — Flash attributes + offset fields
            0x74  Boot_partition_indicator_offset (SPK) -> 0x2000
            0x78  Boot_partition_indicator_offset (MCU) -> 0x3000
            0x7C  Partition_Table_A_Offset               -> 0x4000
            0x80  Partition_Table_B_Offset               -> PT_B or 0xFFFFFFFF (no B-slot)
            0x84  Partition_table_AP_partA_offset        -> 0xFFFFFFFF
            0x88  Partition_table_AP_partB_offset        -> 0xFFFFFFFF
            0x8C  Partition_entries count
  0x1000  flash_attr copy 2  (4 KB)  — Identical duplicate of copy 1
  0x2000  bp_indicate_spk    (4 KB)  — SPK boot-partition indicator
  0x3000  bp_indicate_apbl   (4 KB)  — APBL boot-partition indicator
  0x4000  Boot entries A     (16 B x N_a)
  PT_B    Boot entries B     (16 B x N_b)  [only when B-slot partitions present]
```

Each boot entry is 16 bytes: `[pt_entry_offset 4B LE][pt_id 4B LE][pt_size_KB 4B LE][flash_offset 4B LE]`

---

## eMMC Image Layout

```
GPT partition table (emmc.pt):
  16M@16M   factory_setting   16 MiB  (starts at 16 MiB offset)
  1M        key_a              1 MiB
  7M        tzk_a              7 MiB
  1M        key_b              1 MiB
  7M        tzk_b              7 MiB
  2M        sysmgr_a           2 MiB
  14M       bl_a              14 MiB
  2M        sysmgr_b           2 MiB
  14M       bl_b              14 MiB
```

Output files:
- `preboot.subimg.gz` — gzip-compressed preboot container
- `sysmgr.subimg.gz` — gzip-compressed system manager sub-image
- `gpt.bin` — full GPT binary (Protective MBR + GPT header + 64 partition entries)

---

## Configuration File (`inp.json`)

### `memory_map`

Defines named address ranges used to classify ELF segments into region types
(ITCM, DTCM, XIP, DDR, etc.) during ELF processing.

### `boot_stage1_images`

BootROM stage-1 components (key stores, SPK, bootloader). Processed in JSON order.

| Field          | Description                                                                     |
|----------------|---------------------------------------------------------------------------------|
| `filepath`     | Path relative to `SRSDK_DIR`                                                    |
| `image_type`   | Component identifier (e.g. `K0_SYNA`, `SPK`, `BL`)                             |
| `image_id`     | Numeric PT-ID used in `bootinfo` boot entries                                   |
| `image_name`   | Output filename stem for the signed sub-image (e.g. `m52bl`)                   |
| `load_address` | Load address embedded in the signed image extras                                |
| `sign`         | `"required"` (sign with genx), `"presigned"` (copy as-is), `"none"` (raw blob) |
| `offset`       | Intra-preboot byte offset — determines position inside the preboot container    |
| `size`         | Slot size in bytes — binary is truncated or zero-padded to this size            |

### `boot_stage2_images`

Firmware images placed as standalone XSPI/eMMC/USB partitions. Same schema as
`boot_stage1_images`; `offset` is not used (these are not packed inside preboot).

### `packing`

Describes per-boot-source output files.

**`packing.xspi`**: One entry with `name` (output filename, e.g. `spi.bin`) and a `partitions`
list. The partition with `"image_id": null` is the bootinfo partition (auto-generated); the
partition with an array `image_id` is the preboot container.

**`packing.emmc`**: List of `{name, image_id}` entries. A `name` ending in `.gz` triggers
on-the-fly gzip compression. The entry whose name stem matches the preboot partition name uses
the pre-built preboot blob assembled by `_build_preboot()`.

**`packing.usb`**: List of `{name, image_id}` entries. A list `image_id` concatenates multiple
raw blobs into one file (e.g. all seven key stores concatenated into `keys.bin`).

---

## Output Directories

All output is written relative to `$APP_DIR`:

```
$APP_DIR/out/image/
├── intermediate/           # Shared signed sub-images used by all boot sources
│   ├── m52bl.subimg
│   ├── sysmgr.subimg
│   ├── preboot.subimg      # Assembled preboot container
│   └── bootinfo_build/     # Scratch files for bootinfo assembly
├── eMMCimg/                # eMMC output
│   ├── gpt.bin
│   ├── preboot.subimg.gz
│   └── sysmgr.subimg.gz
├── XSPIimg/                # XSPI output
│   └── spi.bin
└── USBimg/                 # USB output
    ├── keys.bin
    ├── spk.bin
    ├── m52bl.bin
    └── sysmgr.subimg
```

---

## Class Architecture

```mermaid
classDiagram
    class Logger {
        +bool _debug_enabled
        +info(msg)
        +warn(msg)
        +error(msg)
        +debug(msg)
    }

    class ImageUtils {
        +crc32(data) int
        +be2le_4(hex_value) bytes
        +classify_memory_region(address, memory_map) int
        +write_inextras(path, dest, entry)
        +is_up_to_date(src, derived) bool
    }

    class GptBuilder {
        -UUID _disk_guid
        +generate(gpt_pt_file, out_dir)
        +parse_gpt_bin(gpt_bin_path)$
        -_parse_part_list(path)$
        -_build_primary(part_desc_list)
    }

    class SubImageBuilder {
        +str mcu_soc
        +str intermediate_dir
        +generate_binary_files(input_json, output_path, trailer_flag)
        +prepare_subimg(subimg_out, img_type, in_syna_bin, f_input)
        +parse_binary_file(binary_file, layout)
        -_process_single_file()
        -_run_genx_img()$
        -_process_elf_sections()$
        -_write_trailer()$
    }

    class XspiFlashMap {
        +parse(flash_map_file)$  List
        -_parse_size(size_str)$  int
    }

    class XspiBootinfoBuilder {
        +List flash_map
        +Path flash_attr_file
        +dict pt_ids
        +List preboot_layout
        +generate(output_subimg)
        -_detect_preboot_name() str
        -_gen_boot_entry()$
        -_make_bp_indicate()
        -_truncate()$
    }

    class BootSourceImageGenerator {
        <<abstract>>
        +str BOOT_SOURCE
        +str mcu_soc
        +SubImageBuilder sub_builder
        +str intermediate_dir
        +sign_binaries()
        +generate()
        #_pack()*
        #_build_preboot() str
        #_build_id_map(cfg, ext) dict
        #_get_subimg_path_by_type(image_type)
    }

    class EmmcImageGenerator {
        +str BOOT_SOURCE = "eMMC"
        +str gpt_part_file
        -GptBuilder _gpt_builder
        #_pack()
    }

    class XspiImageGenerator {
        +str BOOT_SOURCE = "XSPI"
        +str xspi_flash_map_file
        +str xspi_flash_attr_file
        #_pack()
        -_assemble_flat_image()
        -_load_partition_binary()
    }

    class UsbImageGenerator {
        +str BOOT_SOURCE = "USB"
        #_pack()
        -_clean_usb_outdir(keep)
    }

    class SynaImgTool {
        +str mcu_soc
        +run_imagegen(input_json, boot_sources, ...)
        +run_parse(binary_file)
        +parse_standalone(binary_file, inp_json)$
        +parse_xspi_standalone(xspi_bin, ...)$
        +run_parse_xspi(xspi_bin, ...)
        -_read_config_key(config_file, key)$
        -_infer_flash_map_from_binary()$
        -_print_bootinfo_table()$
    }

    BootSourceImageGenerator <|-- EmmcImageGenerator
    BootSourceImageGenerator <|-- XspiImageGenerator
    BootSourceImageGenerator <|-- UsbImageGenerator
    BootSourceImageGenerator o-- SubImageBuilder
    EmmcImageGenerator o-- GptBuilder
    XspiImageGenerator ..> XspiFlashMap : uses
    XspiImageGenerator ..> XspiBootinfoBuilder : creates
    SynaImgTool ..> BootSourceImageGenerator : instantiates
    SynaImgTool ..> SubImageBuilder : creates
    SubImageBuilder ..> ImageUtils : uses
    SubImageBuilder ..> Logger : uses
```

### Key Design Points

- **Single signing pass**: `sign_binaries()` is called once before any boot-source packing.
  All generators share the same `intermediate/` directory, so binaries are signed only once
  even when `--boot_source all` is used.

- **Partition role auto-detection**: `bootinfo` is always `flash_map[0]`. The `preboot`
  container is detected as the partition whose base name has no direct PT-ID entry in
  `pt_ids` — because its sub-components (K0_SYNA, SPK, BL, ...) are listed in
  `preboot_layout` rather than as top-level partitions.

- **A/B slot support**: Flash map entries ending in `_a`/`_b` produce separate boot entry
  tables in `bootinfo`. `Partition_Table_B_Offset` in `flash_attr` is set to `0xFFFFFFFF`
  when no `_b` partitions are present.

- **Clean runs**: `sign_binaries()` wipes `intermediate/`, `syna_bin/`, and `image/` at the
  start of every run to prevent stale artifacts.

- **Presigned fallback**: `_load_partition_binary()` falls back to resolving the raw
  `filepath` from `inp.json` for `sign=presigned` stage-2 entries (e.g. `tzk`, `bl`).

- **Flash map inference**: `--parse_xspi` without `--xspi_map` reconstructs the partition
  layout directly from the binary boot entry table at offset `0x4000` inside `bootinfo`.

---

## Parsing / Inspection Examples

```bash
# Parse a signed sub-image and dump its header + segment trailer
python syna_img_tool.py --parse out/image/intermediate/sysmgr.subimg

# Parse a preboot container with full component breakdown
python syna_img_tool.py --parse \
    --config_file tools/image_gen/sl2610/inp.json \
    out/image/intermediate/preboot.subimg

# Parse a flat XSPI image using xspi.pt for the layout
python syna_img_tool.py --parse_xspi out/image/XSPIimg/spi.bin \
    --xspi_map tools/image_gen/sl2610/xspi.pt \
    --config_file tools/image_gen/sl2610/inp.json

# Parse a flat XSPI image without xspi.pt (layout inferred from boot table at 0x4000)
python syna_img_tool.py --parse_xspi out/image/XSPIimg/spi.bin

# Parse and dump the GPT partition table from an eMMC image
python syna_img_tool.py --parse_gpt out/image/eMMCimg/gpt.bin
```

---

## Signing Keys and Tools

The signing pipeline requires:

| Path (relative to `TOOLS_DIR`)                   | Contents                             |
|--------------------------------------------------|--------------------------------------|
| `image_gen/bin/genx_img_v3`                      | Signing binary                       |
| `signingKeys/<soc>/security/generic/ree/`        | `K1_B.EC521.priv.pem` (signing key)  |
| `signingKeys/<soc>/SPK/spk.bin`                  | Pre-built SPK binary                 |
| `signingKeys/<soc>/SPK/key_stores/`              | Seven raw key-store binaries         |

The SOC name (e.g. `sl2610`) is read from `CONFIG_PROJECT` in `.config` at runtime.

For `sign=required` entries, `genx_img` is invoked with:
- `-t <image_type>` — image type selector (e.g. `BL`, `SM`)
- `-n K1_B.EC521.priv.pem` — EC521 signing key
- `-x <extras.bin>` — load address + entry point metadata
- `-i <binary>` / `-o <subimg>` — input / output paths
- `--noenc` — sign only, no AES encryption (when `enc_key` is absent in `inp.json`)

---

## Adding a New Firmware Image

1. Add a new entry to `boot_stage2_images` in `inp.json`:
   ```json
   {
       "filepath": "examples/my_app/out/my_target/release/my_app.elf",
       "image_id": "0x00000013",
       "image_type": "MYAPP",
       "image_name": "my_app",
       "load_address": "0xB8100000"
   }
   ```
2. Add a corresponding partition to `xspi.pt`:
   ```
   512K    my_app    default    default    none
   ```
3. Reference it in `packing.xspi[0].partitions`:
   ```json
   {"name": "my_app", "image_id": "0x00000013"}
   ```
4. Rebuild: `make imagegen BOARD=SL2610_RDK`
