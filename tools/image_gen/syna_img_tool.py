#!/usr/bin/env python3
"""
utility tool for image generation.

Class hierarchy
---------------
Logger                        - centralised log_info / log_warn / log_error
ImageUtils                    - pure static helpers (crc32, be2le_4, …)
GptBuilder                    - GPT / partition-table construction for eMMC
SubImageBuilder               - ELF→binary conversion, trailer packing, genx signing
XspiFlashMap                  - parser for xspi.pt
XspiBootinfoBuilder           - assembles bootinfo.subimg from the flash map
BootSourceImageGenerator      - abstract base: one subclass per boot source
  └─ EmmcImageGenerator       - current eMMC flow (preboot + GPT)
  └─ XspiImageGenerator       - XSPI flat-image flow (bootinfo + flat image named by packing.xspi[].name)
SynaImgTool                   - reads .config, resolves paths, dispatches to generator
"""

## Supports SL2610 (CM52).  XSPI boot flow (bootinfo.subimg + flat image) and eMMC boot flow (preboot + GPT) are both supported.

import sys
import os
import struct
import binascii
import uuid
import gzip
import shutil
import argparse
from abc import ABC, abstractmethod
from pathlib import Path
from typing import List, Optional, Tuple, Union
import subprocess
import json
import re
import gzip as _gzip

# ---------------------------------------------------------------------------
# Sizes
# ---------------------------------------------------------------------------
BLOCK_SIZE              = 512
MB_SIZE                 = 1024 * 1024
CHUNK_SIZE_MB           = 32
LARGE_FILE_THRESHOLD_MB = 100
STREAM_CHUNK_SIZE       = 3 * 1024 * 1024

# ---------------------------------------------------------------------------
# GPT constants
# ---------------------------------------------------------------------------
PART_ENTRIES   = 64
PART_ENTRY_SIZE = 128
GPT_TABLE_SIZE  = 0x4000
GPT_HEADER_SIZE = 92
GPT_REVISION    = 0x00010000
PART_TYPE_GUID  = uuid.UUID("EBD0A0A2-B9E5-4433-87C0-68B6B72699C7")

# ---------------------------------------------------------------------------
# XSPI / bootinfo constants
# ---------------------------------------------------------------------------
KB_SIZE = 1024

# Boot-entry record size in bytes (offset 4 + id 4 + size 4 + flash_offset 4 = 16)
BOOT_ENTRY_SIZE = 16

# Bootinfo partition-table header size (magic 4 + reserved 4 + offset 4 + reserved2 4 = 16? Using 16)
BOOT_PT_SIZE = 16

# Default bootinfo sizes
BOOTINFO_FLASH_ATTR_SIZE   = 4096   # bytes - flash_attr block
BOOTINFO_BP_INDICATE_SIZE  = 4096   # bytes - bp_indicate_spk / bp_indicate_apbl
BOOTINFO_SECURE_SPIBOOT_SIZE = 20480  # bytes - final truncation

# ---------------------------------------------------------------------------
# Struct formats
# ---------------------------------------------------------------------------
SEGMENT_INFO_FORMAT  = 'HHIII'        # mem_type, needs_copy, offset, length, load_address
HEADER_FORMAT        = 'I I I 16s 64s I I I I I I 512s'
IMAGE_TRAILER_FORMAT = 'I I'          # magic, num_sections
TRAILER_MAGIC        = 0xDEADC0DE
CODE_DATA_FLAGS      = {'CODE', 'DATA', 'LOAD'}


def get_tools_root():
    tools_dir = os.environ.get("TOOLS_DIR")
    if not tools_dir:
        print("[ERROR] TOOLS_DIR not set")
        sys.exit(1)
    return os.path.abspath(tools_dir)


def get_app_root():
    app_dir = os.environ.get("APP_DIR")
    if not app_dir:
        print("[ERROR] APP_DIR not set")
        sys.exit(1)
    return os.path.abspath(app_dir)

def get_sdk_root():
    sdk_dir = os.environ.get("SRSDK_DIR")
    if not sdk_dir:
        print("[ERROR] SRSDK_DIR not set")
        sys.exit(1)
    return os.path.abspath(sdk_dir)

# ---------------------------------------------------------------------------
# Logger
# ---------------------------------------------------------------------------
class Logger:
    """Centralised, level-prefixed console logger."""

    _debug_enabled: bool = False

    @staticmethod
    def _log(level: str, msg: str) -> None:
        print(f"[{level}] {msg}")

    @staticmethod
    def info(msg: str)  -> None: Logger._log("INFO",  msg)
    @staticmethod
    def warn(msg: str)  -> None: Logger._log("WARN",  msg)
    @staticmethod
    def error(msg: str) -> None: Logger._log("ERROR", msg)
    @staticmethod
    def debug(msg: str) -> None:
        if Logger._debug_enabled:
            Logger._log("DEBUG", msg)


# Module-level aliases kept for backward compatibility with any external callers.
def log_info(msg):  Logger.info(msg)
def log_warn(msg):  Logger.warn(msg)
def log_error(msg): Logger.error(msg)


# ---------------------------------------------------------------------------
# ImageUtils - pure static helpers
# ---------------------------------------------------------------------------
class ImageUtils:
    """Stateless utility methods shared by all image-generation classes."""

    @staticmethod
    def crc32(data: bytes) -> int:
        return binascii.crc32(data) & 0xFFFFFFFF

    @staticmethod
    def be2le_4(hex_value: Union[str, int]) -> bytes:
        value = int(str(hex_value), 16) if isinstance(hex_value, str) else int(hex_value)
        return value.to_bytes(4, byteorder="big")[::-1]

    @staticmethod
    def get_filebase_name(filepath: str) -> str:
        return os.path.basename(filepath).split('.')[0]

    @staticmethod
    def classify_memory_region(address: int, memory_map: Optional[list] = None) -> int:
        """Return region type from the memory map, or 0 if not matched."""
        if memory_map is None:
            memory_map = []
        for entry in memory_map:
            start = int(entry["start"], 16)
            end   = int(entry["end"],   16)
            if start <= address <= end:
                return entry["type"]
        return 0

    @staticmethod
    def write_inextras(path: str, dest: Union[str, int], entry: Union[str, int]) -> None:
        """Write the 16-byte extras binary (flags + dest + entry)."""
        data = (
            ImageUtils.be2le_4("00000000")  # production_image_flag
            + ImageUtils.be2le_4("00000000")  # rfu
            + ImageUtils.be2le_4(dest)
            + ImageUtils.be2le_4(entry)
        )
        with open(path, "wb") as f:
            f.write(data)

    @staticmethod
    def is_up_to_date(src: str, derived: List[str]) -> bool:
        """Return True if every path in *derived* exists and is newer than *src*."""
        try:
            src_mtime = os.path.getmtime(src)
        except OSError:
            return False
        return all(
            os.path.isfile(d) and os.path.getmtime(d) >= src_mtime
            for d in derived
        )


# ---------------------------------------------------------------------------
# GptBuilder
# ---------------------------------------------------------------------------
class GptBuilder:
    """Builds a GUID Partition Table binary for eMMC images."""

    def __init__(self) -> None:
        self._disk_guid = uuid.uuid4()

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------
    def generate(self, gpt_pt_file: str, out_dir: str) -> None:
        """Parse *gpt_pt_file*, build GPT binary, write gpt.bin to *out_dir*."""
        try:
            parts = self._parse_part_list(gpt_pt_file)
        except Exception as exc:
            Logger.error(str(exc))
            return

        Logger.debug("Building GPT...")
        Logger.debug(f"  {'Name':<20} {'Start LBA':<12} {'End LBA':<12} Size")
        Logger.debug(f"  {'-'*20} {'-'*11} {'-'*11} ----")
        for part_name, slba, elba in parts:
            size_b = (elba - slba + 1) * BLOCK_SIZE
            size_str = (
                f"{size_b // MB_SIZE} MiB" if size_b % MB_SIZE == 0
                else f"{size_b // KB_SIZE} KiB"
            )
            Logger.debug(f"  {part_name:<20} {slba:<12} {elba:<12} {size_str}")
        gpt_bin, _ = self._build_primary(parts)
        os.makedirs(out_dir, exist_ok=True)
        gpt_path = os.path.join(out_dir, "gpt.bin")
        with open(gpt_path, "wb") as f:
            f.write(gpt_bin)
        Logger.info(f"GPT binary written: {gpt_path}  ({len(gpt_bin)} bytes)")

    # ------------------------------------------------------------------
    # Internal helpers
    # ------------------------------------------------------------------
    @staticmethod
    def _parse_size_spec(spec: str) -> Tuple[int, Optional[int]]:
        """Parse a layout size specifier into ``(size_bytes, start_bytes_or_None)``.

        Understood formats (case-insensitive suffix):

        * ``16M@16M``  - size 16 MiB, explicit start 16 MiB
        * ``1M``       - size 1 MiB, start derived sequentially
        * ``512K@2M``  - size 512 KiB, explicit start 2 MiB
        * ``0``        - remainder / fill to end (size 0)
        """
        spec = spec.strip().upper()

        def _to_bytes(s: str) -> int:
            if s.endswith("M"):
                return int(s[:-1]) * MB_SIZE
            if s.endswith("K"):
                return int(s[:-1]) * KB_SIZE
            return int(s, 0)

        if "@" in spec:
            sz_part, off_part = spec.split("@", 1)
            return _to_bytes(sz_part), _to_bytes(off_part)
        return _to_bytes(spec), None

    @staticmethod
    def _parse_part_list(path: str) -> List[Tuple[str, int, int]]:
        """Parse *path* (``emmc.pt``) into
        ``(name, start_lba, end_lba)`` tuples ready for GPT entry construction.

        File format (whitespace-delimited, ``#`` comment lines):

        .. code-block:: text

            #layout         partition_name  erase/format  first_action  write_protection
            16M@16M         factory_setting format        default       none
            1M              key_a           default       default       none
            7M              tzk_a           default       default       none

        * Column 0 - layout specifier: ``<size>[K|M]`` or ``<size>[K|M]@<offset>[K|M]``
        * Column 1 - partition name
        * Remaining columns - ignored

        Partitions without an explicit ``@offset`` are placed immediately after
        the previous partition.
        """
        if not os.path.exists(path):
            raise FileNotFoundError(f"Partition list not found: {path}")

        lbas_per_byte = 1 / BLOCK_SIZE   # convenience
        parts: List[Tuple[str, int, int]] = []
        cursor_lba = 34          # first usable LBA (after MBR + GPT header + entries)

        with open(path, "r", encoding="utf-8", errors="ignore") as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith("#"):
                    continue
                cols = line.split()
                if len(cols) < 2:
                    continue
                layout_spec = cols[0]
                part_name   = cols[1]

                size_bytes, start_bytes = GptBuilder._parse_size_spec(layout_spec)
                if size_bytes == 0:
                    continue  # fill-to-end entries not yet supported; skip

                start_lba = (start_bytes // BLOCK_SIZE) if start_bytes is not None else cursor_lba
                end_lba   = start_lba + (size_bytes // BLOCK_SIZE) - 1
                parts.append((part_name, start_lba, end_lba))
                cursor_lba = end_lba + 1

        return parts

    @staticmethod
    def parse_gpt_bin(gpt_bin_path: str) -> None:
        """Parse and pretty-print the GPT header and partition table from *gpt_bin_path*.

        Expects the standard layout written by :meth:`generate`:

        * Byte 0…511    - Protective MBR
        * Byte 512…1023 - Primary GPT header
        * Byte 1024…    - Partition entries (128 B x 128)
        """
        MBR_SIZE        = 512
        HDR_SIZE        = 512
        ENTRY_SIZE      = 128
        NUM_ENTRIES     = 128
        ENTRIES_OFFSET  = MBR_SIZE + HDR_SIZE

        if not os.path.isfile(gpt_bin_path):
            Logger.error(f"GPT binary not found: {gpt_bin_path}")
            return

        with open(gpt_bin_path, "rb") as f:
            data = f.read()

        if len(data) < ENTRIES_OFFSET + ENTRY_SIZE:
            Logger.error(f"File too small to be a GPT binary: {len(data)} bytes")
            return

        # ---- Header -------------------------------------------------------
        hdr = data[MBR_SIZE: MBR_SIZE + HDR_SIZE]
        sig = hdr[0:8]
        if sig != b"EFI PART":
            Logger.error(f"Bad GPT signature: {sig!r} (expected b'EFI PART')")
            return

        revision      = struct.unpack_from("<I", hdr,  8)[0]
        hdr_size      = struct.unpack_from("<I", hdr, 12)[0]
        my_lba        = struct.unpack_from("<Q", hdr, 24)[0]
        alt_lba       = struct.unpack_from("<Q", hdr, 32)[0]
        first_usable  = struct.unpack_from("<Q", hdr, 40)[0]
        last_usable   = struct.unpack_from("<Q", hdr, 48)[0]
        disk_guid_raw = hdr[56:72]
        part_start    = struct.unpack_from("<Q", hdr, 72)[0]
        num_entries   = struct.unpack_from("<I", hdr, 80)[0]
        entry_size    = struct.unpack_from("<I", hdr, 84)[0]

        def _guid_str(b: bytes) -> str:
            """Convert 16 raw bytes (mixed-endian GPT GUID) to standard string."""
            return (
                f"{b[3]:02X}{b[2]:02X}{b[1]:02X}{b[0]:02X}-"
                f"{b[5]:02X}{b[4]:02X}-"
                f"{b[7]:02X}{b[6]:02X}-"
                f"{b[8]:02X}{b[9]:02X}-"
                f"{b[10]:02X}{b[11]:02X}{b[12]:02X}{b[13]:02X}{b[14]:02X}{b[15]:02X}"
            )

        disk_guid = _guid_str(disk_guid_raw)
        Logger.info("=" * 72)
        Logger.info("GPT Header")
        Logger.info("=" * 72)
        Logger.info(f"  Signature      : {sig.decode()}")
        Logger.info(f"  Revision       : {revision >> 16}.{revision & 0xFFFF}")
        Logger.info(f"  Header size    : {hdr_size} bytes")
        Logger.info(f"  My LBA         : {my_lba}")
        Logger.info(f"  Alternate LBA  : {alt_lba}")
        Logger.info(f"  First usable   : {first_usable}  ({first_usable * BLOCK_SIZE // MB_SIZE} MiB offset)")
        Logger.info(f"  Last usable    : {last_usable}")
        Logger.info(f"  Disk GUID      : {{{disk_guid}}}")
        Logger.info(f"  Part entry LBA : {part_start}")
        Logger.info(f"  Num entries    : {num_entries}")
        Logger.info(f"  Entry size     : {entry_size} bytes")

        # ---- Partition entries --------------------------------------------
        entries_blob = data[ENTRIES_OFFSET: ENTRIES_OFFSET + num_entries * entry_size]
        active = []
        for i in range(num_entries):
            e = entries_blob[i * entry_size: (i + 1) * entry_size]
            if e[:16] == b"\x00" * 16:   # empty / unused slot
                continue
            type_guid  = _guid_str(e[0:16])
            part_guid  = _guid_str(e[16:32])
            start_lba  = struct.unpack_from("<Q", e, 32)[0]
            end_lba    = struct.unpack_from("<Q", e, 40)[0]
            attr       = struct.unpack_from("<Q", e, 48)[0]
            try:
                part_name = e[56:128].decode("utf-16le").rstrip("\x00")
            except Exception:
                part_name = repr(e[56:128].rstrip(b"\x00"))
            size_bytes = (end_lba - start_lba + 1) * BLOCK_SIZE
            size_str   = (
                f"{size_bytes // MB_SIZE} MiB" if size_bytes % MB_SIZE == 0
                else f"{size_bytes // KB_SIZE} KiB" if size_bytes % KB_SIZE == 0
                else f"{size_bytes} B"
            )
            offset_str = (
                f"{start_lba * BLOCK_SIZE // MB_SIZE} MiB" if (start_lba * BLOCK_SIZE) % MB_SIZE == 0
                else f"{start_lba * BLOCK_SIZE // KB_SIZE} KiB"
            )
            active.append((i, part_name, start_lba, end_lba, size_str, offset_str, part_guid))

        Logger.info("")
        Logger.info("=" * 72)
        Logger.info(f"Partition Table  ({len(active)} active entries)")
        Logger.info("=" * 72)
        Logger.info(f"  {'#':<4} {'Name':<20} {'Start LBA':<14} {'End LBA':<14} {'Size':<12} {'Offset':<12} GUID")
        Logger.info(f"  {'-'*4} {'-'*20} {'-'*13} {'-'*13} {'-'*11} {'-'*11} {'-'*36}")
        for idx, name, slba, elba, sz, off, guid in active:
            Logger.info(f"  {idx:<4} {name:<20} {slba:#010x}     {elba:#010x}     {sz:<12} {off:<12} {{{guid}}}")
        Logger.info("=" * 72)

    def _uuid_to_gpt_bytes(self, u: uuid.UUID) -> bytes:
        b = u.bytes
        return b[0:4][::-1] + b[4:6][::-1] + b[6:8][::-1] + b[8:]

    def _build_protective_mbr(self) -> bytes:
        mbr = bytearray(512)
        entry = struct.pack("<B3sB3sII", 0x00, b"\x00\x02\x00", 0xEE, b"\xFF\xFF\xFF", 1, 0xFFFFFFFF)
        mbr[0x1BE:0x1BE + 16] = entry
        mbr[510] = 0x55
        mbr[511] = 0xAA
        return bytes(mbr)

    def _build_partition_entry(self, name: str, start_lba: int, end_lba: int) -> bytes:
        part_guid = uuid.uuid4()
        entry = bytearray(PART_ENTRY_SIZE)
        entry[0:16]  = self._uuid_to_gpt_bytes(PART_TYPE_GUID)
        entry[16:32] = self._uuid_to_gpt_bytes(part_guid)
        entry[32:40] = struct.pack("<Q", start_lba)
        entry[40:48] = struct.pack("<Q", end_lba)
        entry[48:56] = struct.pack("<Q", 0)
        name_utf16   = name.encode("utf-16le")[:72]
        entry[56:56 + len(name_utf16)] = name_utf16
        return bytes(entry)

    def _build_primary(self, part_desc_list: List[Tuple[str, int, int]]) -> Tuple[bytes, int]:
        """Build primary GPT binary from *part_desc_list* = [(name, start_lba, end_lba), ...]."""
        part_bytes   = bytearray(PART_ENTRIES * PART_ENTRY_SIZE)
        max_used_lba = 0

        for idx, (name, start_lba, end_lba) in enumerate(part_desc_list):
            entry_bin = self._build_partition_entry(name, start_lba, end_lba)
            part_bytes[idx * PART_ENTRY_SIZE:(idx + 1) * PART_ENTRY_SIZE] = entry_bin
            if end_lba > max_used_lba:
                max_used_lba = end_lba

        part_array_crc = ImageUtils.crc32(part_bytes)
        header = bytearray(512)
        struct.pack_into("<8sI I I I", header, 0, b"EFI PART", GPT_REVISION, GPT_HEADER_SIZE, 0, 0)
        struct.pack_into("<Q Q Q Q",   header, 24, 1, 0, 34, max_used_lba)
        header[56:72] = self._uuid_to_gpt_bytes(self._disk_guid)
        struct.pack_into("<Q I I I",   header, 72, 2, PART_ENTRIES, PART_ENTRY_SIZE, part_array_crc)
        hdr_crc = ImageUtils.crc32(header[:GPT_HEADER_SIZE])
        struct.pack_into("<I", header, 16, hdr_crc)
        part_bytes += b"\x00" * (GPT_TABLE_SIZE - len(part_bytes))
        return self._build_protective_mbr() + header + part_bytes, GPT_TABLE_SIZE // BLOCK_SIZE


# ---------------------------------------------------------------------------
# SubImageBuilder
# ---------------------------------------------------------------------------
class SubImageBuilder:
    """
    Converts ELF / binary inputs into signed sub-images.

    Responsibilities
    ----------------
    - ELF → flat binary (with optional section trailer)
    - Write extras (.bin metadata)
    - Run genx_img to sign the image
    - Optional gzip compression
    """

    def __init__(self, mcu_soc: Optional[str],
                 boot_source_dir: str = "eMMCimg",
                 genx_tool: Optional[str] = None) -> None:
        self.mcu_soc  = mcu_soc
        self._boot_src_dir = boot_source_dir

        # Signing/path resolution is only needed for image-generation, not for
        # parse-only operations.  When mcu_soc is None these are left unset.
        if mcu_soc:
            self.sdk_dir  = get_sdk_root()
            self.app_dir  = os.path.abspath(os.environ.get("APP_DIR", "")) or ""
            tools_dir = get_tools_root()
            self.security_tools_path   = os.path.join(tools_dir, "image_gen", "bin") + os.sep
            self.security_keys_path    = os.path.join(tools_dir, "signingKeys", mcu_soc, "security")
            self.preboot_outdir        = os.path.join(self.sdk_dir, "out", "image")
            self.intermediate_dir      = os.path.join(self.preboot_outdir, "intermediate")
            # Allow caller to override the genx_img binary path; fall back to the
            # default location under TOOLS_DIR/image_gen/bin/genx_img.
            self._genx_tool = genx_tool

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------
    def generate_binary_files(self, input_json_file: str, output_path: str,
                               trailer_flag: bool) -> None:
        """Convert every signable file listed in *input_json_file* to a signed sub-image.

        Processes all entries from both ``boot_stage1_images`` and
        ``boot_stage2_images`` using the same schema.  For every entry,
        ``"sign"`` defaults to ``"required"`` when absent.  Entries with
        ``"sign": "none"`` or ``"sign": "presigned"`` are skipped (raw blobs
        or pre-built binaries).  All other fields (``enc_key``, ``image_type``,
        ``load_address``, etc.) are treated identically regardless of which
        list the entry appears in.

        Each input file is compared against its derived outputs
        (``<name>_output.bin``, ``<name>_extras.bin``, and
        ``<name>.subimg`` in the intermediate directory).  If all three
        already exist and are newer than the input file, the entry is
        skipped so repeated invocations across boot-source generators
        do not re-sign unchanged binaries.
        """
        os.makedirs(output_path, exist_ok=True)

        with open(input_json_file, 'r') as f:
            config = json.load(f)

        memory_map = config.get('memory_map', [])

        # Merge both image lists — same schema, same defaults.
        # sign defaults to "required" when absent; "none" and "presigned" are skipped.
        all_entries = [
            e for e in (
                config.get('boot_stage1_images', []) +
                config.get('boot_stage2_images', [])
            )
            if e.get('sign', 'required').lower() == 'required'
        ]

        for file_config in all_entries:
            filepath = file_config.get('filepath')
            if not filepath:
                Logger.warn("filepath not provided in JSON, skipping...")
                continue

            full_filepath = os.path.join(self.sdk_dir, filepath)
            if not os.path.isfile(full_filepath) and getattr(self, 'app_dir', ''):
                app_candidate = os.path.join(self.app_dir, filepath)
                if os.path.isfile(app_candidate):
                    full_filepath = app_candidate
            in_filename   = ImageUtils.get_filebase_name(full_filepath)

            if not os.path.isfile(full_filepath):
                Logger.warn(f"File not found: {in_filename}")
                continue

            load_address        = file_config.get('load_address') or "0x0"
            destination_address = int(load_address, 16) if isinstance(load_address, str) else load_address
            output_filename     = os.path.join(output_path, f"{in_filename}_output.bin")
            extras_filename     = os.path.join(output_path, f"{in_filename}_extras.bin")
            subimg_filename     = os.path.join(
                self.intermediate_dir,
                f"{file_config.get('image_name')}.subimg",
            )

            Logger.debug(f"Processing file: {in_filename}, Load Address: {destination_address:#x}, Output: {output_filename}")

            self._process_single_file(
                full_filepath, in_filename, output_filename,
                destination_address, output_path, memory_map, trailer_flag,
            )
            img_type = file_config.get('image_type')
            if not img_type:
                Logger.error(
                    f"'image_type' is missing for entry '{file_config.get('image_name') or in_filename}' "
                    f"in inp.json - cannot select genx_img type and AES key (expected e.g. 'BL' or 'SM')"
                )
                sys.exit(1)
            self.prepare_subimg(
                file_config.get('image_name'),
                img_type,
                output_path,
                in_filename,
                enc_key=file_config.get('enc_key'),
            )

    def prepare_subimg(self, subimg_out: str, img_type: str, in_syna_bin: str,
                       f_input: str, gzip_compress: bool = False,
                       enc_key: Optional[str] = None) -> None:
        """Sign *f_input* and write the result to the shared intermediate directory.

        *img_type* is passed to genx_img as ``-t <img_type>``.

        *enc_key*, when provided, selects the AES encryption key:
        ``SCGK_<enc_key>.bin`` is passed as ``-k`` and encryption is enabled.
        When *enc_key* is ``None`` the ``--noenc`` flag is passed instead and
        no ``-k`` argument is added (sign-only mode).
        """
        if not os.path.isdir(in_syna_bin):
            return

        f_img_out    = os.path.join(in_syna_bin, f"{f_input}_output.bin")
        f_img_extras = os.path.join(in_syna_bin, f"{f_input}_extras.bin")
        output_      = os.path.join(self.intermediate_dir, f"{subimg_out}.subimg")
        key_path     = os.path.join(self.security_keys_path, "generic", "ree") + os.sep

        if not self._run_genx_img(img_type, f_img_out, f_img_extras, output_,
                        os.path.join(self.security_tools_path, self._genx_tool), key_path,
                        enc_key=enc_key):
            return

        Logger.info(f"Generated subimage: {output_}")

    # Sign field values that carry a signed image header:
    # "presigned" (SPK) and "required" (BL / m52bl).
    # "none" entries are raw blobs with no header.
    # Kept as a reference comment; actual check uses the sign field from inp.json.

    def parse_binary_file(self, binary_file: str,
                           layout: Optional[List[Tuple[str, int, int]]] = None) -> None:
        """Dump header and trailer fields of a signed binary for inspection.

        Special handling for ``preboot.subimg`` / ``preboot.subimg.bin``:
        preboot is a *container* image, not a standalone signed image.  It
        holds key stores (raw blobs) followed by SPK and BL/m52bl (both of
        which carry a normal signed-image header).  Only SPK and BL are parsed
        with the full header/trailer logic; the key stores are just reported
        with their name and size.

        *layout* is a list of ``(image_type, slot_0, size, sign, slot_1)`` tuples
        loaded from ``slot_0``/``preboot_size`` in inp.json.
        Pass it when parsing a preboot container to enable per-component output.
        """
        basename = os.path.basename(binary_file)
        # Match 'preboot.subimg', 'preboot.subimg.bin', 'preboot_a.subimg', …
        if re.match(r'preboot', basename):
            self._parse_preboot_subimg(binary_file, layout=layout)
            return

        Logger.info(f"File name {binary_file} size: {os.path.getsize(binary_file):#x}")
        with open(binary_file, 'rb') as f:
            data = f.read()
        self._parse_signed_image_from_data(data, label=os.path.basename(binary_file))

    def _parse_preboot_subimg(self, binary_file: str,
                               layout: Optional[List[Tuple[str, int, int, str, Optional[int]]]] = None) -> None:
        """
        Parse a ``preboot.subimg`` container.

        preboot is a special container that packs key stores + SPK + BL (m52bl)
        into one contiguous binary.  The key stores are raw (no header); only
        SPK and BL carry a signed image header and are parsed in full.

        *layout* is a list of ``(image_type, offset, size, sign)`` tuples as
        loaded from ``offset`` fields in inp.json via
        :func:`load_preboot_layout`.  When omitted the caller should supply it;
        if ``None`` is passed the preboot binary cannot be decomposed and only
        the total size is reported.
        """
        total_size = os.path.getsize(binary_file)
        Logger.info(f"preboot container: {binary_file}  size: {total_size:#x}")
        Logger.info("  (preboot is a special container image - sub-images parsed individually)")

        if not layout:
            Logger.warn("  No preboot layout available - pass --config_file to see sub-image details")
            return

        with open(binary_file, "rb") as f:
            preboot_data = f.read()

        for comp_name, slot_0, comp_size, sign, _slot_1 in layout:
            # preboot_size=0 means remainder of preboot
            effective_size = comp_size if comp_size > 0 else (total_size - slot_0)
            if slot_0 + effective_size > total_size:
                Logger.warn(
                    f"  [{comp_name}] slot_0 0x{slot_0:06X} + size 0x{effective_size:06X} "
                    f"exceeds preboot size 0x{total_size:06X} - skipping"
                )
                continue

            Logger.info(f"")
            Logger.info(f"  [{comp_name}]  slot_0: 0x{slot_0:06X}  size: 0x{effective_size:06X}")

            if sign == "none":
                # Raw key store - just report, no header to parse
                Logger.info(f"    Type   : raw key store blob (no signed header)")
                Logger.info(f"    Size   : {effective_size} bytes")
                continue

            # presigned (SPK) or required (BL / m52bl) - parse the signed header
            chunk = preboot_data[slot_0: slot_0 + effective_size]
            Logger.info(f"    Parsing signed header for '{comp_name}':")
            self._parse_signed_image_from_data(chunk, label=comp_name)

    def _parse_signed_image_from_data(self, data: bytes, label: str = "") -> None:
        """
        Parse and print header + trailer fields from *data* (a bytes object
        holding a complete signed sub-image).  Used internally by
        ``_parse_preboot_subimg`` so we avoid writing a temp file for each
        component.
        """
        prefix = f"    "  # indentation for sub-image output
        data_size = len(data)
        Logger.info(f"{prefix}File size: {data_size:#x}")

        header_size = struct.calcsize(HEADER_FORMAT)
        if data_size < header_size:
            Logger.warn(f"{prefix}Data too small for header ({data_size} < {header_size})")
            return

        header = struct.unpack(HEADER_FORMAT, data[:header_size])
        Logger.info(f"{prefix}Header details:")
        Logger.info(f"{prefix}  image_id:               {header[0]:08X}")
        Logger.info(f"{prefix}  image_format_version:   {header[1]:08X}")
        Logger.info(f"{prefix}  length:                 {header[2]:08X}")
        Logger.info(f"{prefix}  seg_id:                 {header[5]:08X}")
        Logger.info(f"{prefix}  version:                {header[6]:08X}")
        Logger.info(f"{prefix}  production_image_flag:  {header[7]:08X}")
        Logger.info(f"{prefix}  rfu:                    {header[8]:08X}")
        Logger.info(f"{prefix}  destination_address:    {header[9]:08X}")
        Logger.info(f"{prefix}  sm_entry_point:         {header[10]:08X}")

        # Trailer: use header[2] (length) as the image boundary, not data_size.
        # The last 4 bytes within that length are num_segments; the magic sits
        # move_offset bytes before the end of the declared image length.
        img_length = header[2]
        trailer_fmt_size = struct.calcsize('<I')
        if img_length < trailer_fmt_size or img_length > data_size:
            Logger.warn(f"{prefix}header length field (0x{img_length:08X}) out of range")
            return
        num_segments = struct.unpack_from('<I', data, img_length - trailer_fmt_size)[0]

        move_offset = (struct.calcsize(IMAGE_TRAILER_FORMAT)
                       + num_segments * struct.calcsize(SEGMENT_INFO_FORMAT))
        Logger.info(f"{prefix}Trailer size: {move_offset}")

        trailer_magic_off = img_length - move_offset
        if trailer_magic_off < 0 or trailer_magic_off + 4 > data_size:
            Logger.warn(f"{prefix}Trailer offset out of range")
            return
        trailer_magic = struct.unpack_from('<I', data, trailer_magic_off)[0]

        if trailer_magic != TRAILER_MAGIC:
            Logger.warn(f"{prefix}Invalid magic number in trailer: {trailer_magic:08X}")
            return

        Logger.info(f"{prefix}Trailer details:")
        Logger.info(f"{prefix}  num_sections: {num_segments:08X}")
        Logger.info(f"{prefix}  magic:        {trailer_magic:08X}")

        seg_start = trailer_magic_off + struct.calcsize('<I')
        Logger.info(f"{prefix}Segment details:")
        for _ in range(num_segments):
            if seg_start + struct.calcsize(SEGMENT_INFO_FORMAT) > data_size:
                break
            seg = struct.unpack_from(SEGMENT_INFO_FORMAT, data, seg_start)
            Logger.info(
                f"{prefix}  segment_info_t(type={seg[0]:04X}, needs_copy={seg[1]:04X}, "
                f"offset={seg[2]:08X}, length={seg[3]:08X}, load_address=0x{seg[4]:08X})"
            )
            seg_start += struct.calcsize(SEGMENT_INFO_FORMAT)

    # ------------------------------------------------------------------
    # Internal helpers
    # ------------------------------------------------------------------
    def _process_single_file(self, filename: str, in_filename: str, output_filename: str,
                              destination_address: int, output_path: str,
                              memory_map: list, trailer_flag: bool) -> None:
        segment_infos = []
        with open(output_filename, 'wb+') as output_file:
            sm_entry_point = 0

            if filename.endswith('.elf'):
                sm_entry_point = self._read_elf_entry_point(filename)

            pattern = r"(apbl|bootloader|bl)"
            if re.search(pattern, in_filename):
                sm_entry_point = destination_address

            current_offset = 0
            if filename.endswith('.elf') and trailer_flag:
                current_offset = self._process_elf_sections(
                    filename, output_file, segment_infos, memory_map
                )
            elif filename.endswith('.elf') and not trailer_flag:
                bin_path = filename.replace('.elf', '.bin')
                with open(bin_path, 'rb') as tmp:
                    data = tmp.read()
                    output_file.write(data)
                    current_offset += len(data)
            else:
                Logger.debug(f"Processing binary file: {filename}")
                with open(filename, 'rb') as src:
                    data = src.read()
                    output_file.write(data)
                    sm_entry_point = destination_address
                    segment_infos.append((0, 1, 0, len(data), destination_address))
                    current_offset += len(data)

            extras_path = os.path.join(output_path, f"{os.path.splitext(in_filename)[0]}_extras.bin")
            ImageUtils.write_inextras(extras_path, destination_address, sm_entry_point)

            if trailer_flag:
                self._write_trailer(output_file, segment_infos, current_offset)

    @staticmethod
    def _read_elf_entry_point(filename: str) -> int:
        try:
            out = subprocess.check_output(["arm-none-eabi-readelf", "-h", filename])
            try:
                out = out.decode('utf-8')
            except Exception:
                pass
            for line in out.splitlines():
                if "Entry point address:" in line:
                    return int(line.split()[-1], 16)
        except subprocess.CalledProcessError as exc:
            Logger.error(f"readelf failed: {exc}")
        return 0

    @staticmethod
    def _process_elf_sections(filename: str, output_file, segment_infos: list,
                               memory_map: list) -> int:
        try:
            objdump_out = subprocess.check_output(["arm-none-eabi-objdump", "-h", filename])
            try:
                objdump_out = objdump_out.decode('utf-8')
            except Exception:
                pass
        except subprocess.CalledProcessError as exc:
            Logger.error(f"objdump failed: {exc}")
            return 0

        section_lines  = objdump_out.splitlines()
        current_offset = 0
        i = 1
        while i < len(section_lines) - 1:
            line      = section_lines[i]
            next_line = section_lines[i + 1]
            parts     = line.split()
            i += 2
            if not (len(parts) > 1 and parts[0].isdigit()):
                continue
            section_name = parts[1]
            flags        = next_line.split()
            if not CODE_DATA_FLAGS.intersection(flags):
                continue

            temp_bin = f"temp_{section_name.replace('.', '')}.bin"
            try:
                subprocess.check_call([
                    "arm-none-eabi-objcopy", "-O", "binary",
                    f"--only-section={section_name}", filename, temp_bin
                ])
                with open(temp_bin, 'rb') as tmp:
                    section_data   = tmp.read()
                    section_length = len(section_data)
                    output_file.write(section_data)

                lma = None
                for ln in section_lines:
                    if section_name in ln:
                        cols = ln.split()
                        lma  = int(cols[4], 16)
                        break

                os.remove(temp_bin)
                if lma is None:
                    continue

                region_type = ImageUtils.classify_memory_region(lma, memory_map)
                segment_infos.append((region_type, 1, current_offset, section_length, lma))
                current_offset += section_length

            except subprocess.CalledProcessError as exc:
                Logger.error(f"objcopy failed for section {section_name}: {exc}")
                continue

        return current_offset

    @staticmethod
    def _write_trailer(output_file, segment_infos: list, current_offset: int) -> None:
        trailer_size      = (struct.calcsize(IMAGE_TRAILER_FORMAT)
                             + len(segment_infos) * struct.calcsize(SEGMENT_INFO_FORMAT))
        body_trailer_size = current_offset + trailer_size
        padding_needed    = (32 - (body_trailer_size % 32)) % 32
        if padding_needed > 0:
            output_file.write(b"\x00" * padding_needed)
        output_file.write(struct.pack('<I', TRAILER_MAGIC))
        for seg in segment_infos:
            output_file.write(struct.pack(SEGMENT_INFO_FORMAT, *seg))
        output_file.write(struct.pack('<I', len(segment_infos)))

    @staticmethod
    def _run_genx_img(img_type: str, f_input: str, in_extras: str, f_output: str,
                      genx_tool: str, privkey_path: str,
                      enc_key: Optional[str] = None) -> bool:
        if not os.path.isfile(f_input):
            Logger.warn(f"Input file {f_input} not found!")
            return False
        if not os.path.isfile(in_extras):
            Logger.error(f"Extras file {in_extras} not found!")
            return False

        exec_args = [
            "-t", img_type,                                              # image type (BL / SM / RTOS / …)
            "-n", os.path.join(privkey_path, "K1_B.EC521.priv.pem"),    # RSA signing key
            "-s", "0x00000000",
            "-r", "0x00000000",
            "-x", in_extras,
            "-l", "0x0",
            "-i", f_input,
            "-o", f_output,
        ]
        if enc_key:
            exec_args += ["-k", os.path.join(privkey_path, f"SCGK_{enc_key}.bin")]  # AES encryption key
        else:
            exec_args += ["--noenc"]  # sign only, no encryption
        try:
            result = subprocess.run([genx_tool] + exec_args, check=True, capture_output=True, text=True)
            if result.stdout:
                Logger.debug(result.stdout)
            if result.stderr:
                Logger.error(result.stderr)
            return True
        except subprocess.CalledProcessError as exc:
            Logger.error(f"Error executing {genx_tool}: {exc}")
            if exc.stderr:
                Logger.error(f"Error output: {exc.stderr}")
        except FileNotFoundError:
            Logger.error(f"Error: {genx_tool} not found!")
        return False

# ---------------------------------------------------------------------------
# BootSourceImageGenerator - abstract base class
# ---------------------------------------------------------------------------
class BootSourceImageGenerator(ABC):
    """
    Abstract base for boot-source-specific image generators.

    Each boot source (eMMC, XSPI, …) subclasses this and implements
    ``generate()``.  All subclasses share the same ``SubImageBuilder`` and
    ``GptBuilder`` instances provided by ``SynaImgTool``.
    """

    #: Human-readable name used in log messages and output directory naming.
    BOOT_SOURCE: str = "unknown"

    def __init__(self, mcu_soc: str,
                 sub_builder: SubImageBuilder,
                 input_json_file: str) -> None:
        self.mcu_soc          = mcu_soc
        self.sub_builder      = sub_builder
        self.input_json_file  = input_json_file
        self.app_dir          = get_app_root()
        self.sdk_dir          = get_sdk_root()
        self.tools_dir        = get_tools_root()

        self.preboot_outdir   = os.path.join(self.app_dir, "out", "image")
        # Shared intermediate dir across all boot sources - keeps signed subimgs for
        # the up-to-date check so they are only regenerated when the input changes.
        self.intermediate_dir = os.path.join(self.preboot_outdir, "intermediate")
        self.bin_file_outdir  = os.path.join(self.app_dir, "out", "syna_bin")
        self.out_dir          = os.path.join(self.preboot_outdir, f"{self.BOOT_SOURCE}img")

        # Keep SubImageBuilder's paths aligned with this generator
        self.sub_builder.preboot_outdir   = self.preboot_outdir
        self.sub_builder.intermediate_dir = self.intermediate_dir
        self.sub_builder._boot_src_dir    = f"{self.BOOT_SOURCE}img"

        # Partition role names read from packing.xspi[0].partitions in inp.json.
        # Shared by all boot-source generators because _build_preboot (base class)
        # uses _preboot_part_name to name the preboot blob consistently.
        self._bootinfo_part_name, self._preboot_part_name = \
            load_xspi_partition_roles(input_json_file)

    # ------------------------------------------------------------------
    # Stage 1 — Signing (called once by SynaImgTool before any packing)
    # ------------------------------------------------------------------
    def sign_binaries(self) -> None:
        """Sign all stage1+stage2 binaries and populate *intermediate_dir*.

        Called exactly once by :meth:`SynaImgTool.run_imagegen` before any
        boot-source packing begins.  Clears ``bin_file_outdir``,
        ``intermediate_dir``, and ``preboot_outdir`` so every run starts
        from a clean state.
        """
        Logger.info("--- Stage 1: signing binaries ---")
        for d in [self.preboot_outdir, self.intermediate_dir, self.bin_file_outdir]:
            if os.path.exists(d):
                shutil.rmtree(d)
            os.makedirs(d)
        self.sub_builder.generate_binary_files(
            self.input_json_file, self.bin_file_outdir, trailer_flag=True
        )

    # ------------------------------------------------------------------
    # Stage 2 — Packing (one call per boot source)
    # ------------------------------------------------------------------
    def generate(self) -> None:
        """Prepare the per-source output directory then run :meth:`_pack`."""
        self._prepare_output_dirs()
        self._pack()

    @abstractmethod
    def _pack(self) -> None:
        """Assemble the final boot image(s) for this boot source.

        Called by :meth:`generate` after the output directory is ready.
        All signed sub-images are already present in ``intermediate_dir``.
        """

    # ------------------------------------------------------------------
    # Shared helpers available to all subclasses
    # ------------------------------------------------------------------
    def _prepare_output_dirs(self) -> None:
        """Wipe and recreate the per-boot-source output directory only.

        ``intermediate_dir`` and ``bin_file_outdir`` are left intact —
        they were populated by :meth:`sign_binaries`.
        """
        Logger.debug(f"Preparing output directory: {self.out_dir}")
        if os.path.exists(self.out_dir):
            shutil.rmtree(self.out_dir)
        os.makedirs(self.out_dir)

    def _copy_subimgs_to_outdir(self) -> None:
        """Copy every ``*<ext>`` file from *intermediate_dir* into *out_dir*.

        Called by eMMC and XSPI generators after signing so downstream steps
        (GPT builder, flat-image assembler) can find sub-images in *out_dir*.
        USB intentionally does *not* call this - it picks only the files it
        needs by type and then cleans up.
        """
        for entry in os.listdir(self.intermediate_dir):
            if entry.endswith(".subimg"):
                src  = os.path.join(self.intermediate_dir, entry)
                dest = os.path.join(self.out_dir, entry)
                shutil.copy2(src, dest)

    def _get_subimg_path_by_type(self, image_type: str) -> Optional[str]:
        """Return the intermediate-dir path of the sub-image whose
        ``image_type`` in the input JSON matches *image_type* (case-insensitive).

        Searches ``boot_stage1_images`` then ``boot_stage2_images`` sections.
        Returns ``None`` and logs a warning if no matching entry is found.
        """
        try:
            with open(self.input_json_file, "r") as f:
                config = json.load(f)
        except Exception as exc:
            Logger.error(f"Could not read input JSON: {exc}")
            return None
        all_entries = config.get("boot_stage1_images", []) + config.get("boot_stage2_images", [])
        for entry in all_entries:
            if entry.get("image_type", "").upper() == image_type.upper():
                image_name = entry.get("image_name")
                if not image_name:
                    continue
                candidate = os.path.join(self.intermediate_dir, f"{image_name}.subimg")
                if os.path.isfile(candidate):
                    return candidate
                Logger.warn(
                    f'image_name "{image_name}" (type {image_type}) not found '
                    f"in {self.intermediate_dir}"
                )
        return None

    def _get_preboot_file_path(self, image_type: str) -> Optional[str]:
        """Return the absolute path for a ``boot_stage1_images`` entry by ``image_type``.

        Paths in ``boot_stage1_images`` are relative to ``sdk_dir`` (``SRSDK_DIR``).
        Returns ``None`` and logs a warning if no matching entry exists.
        """
        try:
            with open(self.input_json_file, "r") as f:
                config = json.load(f)
        except Exception as exc:
            Logger.error(f"Could not read input JSON: {exc}")
            return None
        for entry in config.get("boot_stage1_images", []):
            if entry.get("image_type", "").upper() == image_type.upper():
                rel = entry.get("filepath")
                if not rel:
                    continue
                return os.path.join(self.sdk_dir, rel)
        Logger.warn(f'No boot_stage1_images entry with image_type "{image_type}" in {self.input_json_file}')
        return None

    def _build_preboot(self) -> str:
        """Concatenate key stores + SPK + BL (m52bl) into preboot<ext>.

        Preboot blob internal layout (components from inp.json boot_stage1_images,
        concatenated in JSON order; offsets computed from actual file sizes):

          Component        Size       PT-ID  sign
          ---------        ----       -----  ----
          K0_SYNA (4 KB)  0x01000    0x01   none
          K0_OEM  (4 KB)  0x01000    0x02   none
          K1_A    (4 KB)  0x01000    0x03   none
          K1_B    (4 KB)  0x01000    0x04   none
          K1_C    (4 KB)  0x01000    0x05   none
          K1_D    (4 KB)  0x01000    0x06   none
          K0_3RD  (4 KB)  0x01000    0x07   none
          SPK   (128 KB)  0x20000    0x10   presigned  (truncated/padded to "size")
          BL (m52bl, rem)  0x00      0x11   required   (remainder of preboot)

        A/B slot flash offsets for the preboot partition come from the .pt
        flash map (preboot / preboot_a / preboot_b partition names).
        """
        preboot_file = os.path.join(self.intermediate_dir, f"{self._preboot_part_name}.subimg")

        apbl_path = self._get_subimg_path_by_type("BL")
        if apbl_path is None:
            Logger.error('_build_preboot: no entry with "image_type": "BL" found in input JSON')
            sys.exit(1)

        # Build the ordered list of preboot components from inp.json boot_stage1_images.
        # All entries except BL (sign=required, handled separately as apbl) are
        # concatenated in JSON order: key stores (none) → SPK (presigned) → apbl.
        try:
            with open(self.input_json_file, "r") as _f:
                _cfg = json.load(_f)
        except Exception as exc:
            Logger.error(f"_build_preboot: cannot read input JSON: {exc}")
            sys.exit(1)

        key_files = []
        for entry in _cfg.get("boot_stage1_images", []):
            sign = entry.get("sign", "").lower()
            itype = entry.get("image_type", "").upper()
            if itype == "BL":
                continue   # added as apbl_path at the end
            if sign in ("none", "presigned"):
                # Raw blob (key store) or presigned binary (SPK):
                # copy to intermediate dir and truncate/pad to "size" if declared.
                path = self._get_preboot_file_path(itype)
                if path is None:
                    Logger.error(f'_build_preboot: no boot_stage1_images entry for "{itype}"')
                    sys.exit(1)
                size_raw = entry.get("size")
                declared_size = (int(size_raw, 0) if isinstance(size_raw, str) else int(size_raw)) if size_raw else None
                fp = entry.get("filepath")
                if not fp:
                    Logger.error(f'_build_preboot: "filepath" is missing for "{itype}" entry in inp.json')
                    sys.exit(1)
                cached_name = os.path.basename(fp)
                cached_dest = os.path.join(self.intermediate_dir, cached_name)
                shutil.copy2(path, cached_dest)
                if declared_size:
                    with open(cached_dest, 'r+b') as f:
                        current = os.path.getsize(cached_dest)
                        if current > declared_size:
                            f.truncate(declared_size)
                        elif current < declared_size:
                            f.seek(0, 2)
                            f.write(b"\x00" * (declared_size - current))
                key_files.append(cached_dest)
        key_files.append(apbl_path)

        missing = [f for f in key_files if not os.path.isfile(f)]
        if missing:
            Logger.error("Missing required files:")
            for mf in missing:
                Logger.error(f"  - {mf}")
            sys.exit(1)

        with open(preboot_file, 'wb') as out:
            for kf in key_files:
                with open(kf, 'rb') as inp:
                    out.write(inp.read())

        return preboot_file

    def _build_id_map(self, cfg: dict, ext: str) -> dict:
        """Return a dict mapping ``image_id`` (int) → absolute source file path.

        Shared by all boot-source generators.  Sources come from:
        - ``boot_stage1_images`` with ``sign=none``       → raw blob in prebuilts dir
        - ``boot_stage1_images`` with ``sign=presigned``  → truncated SPK in intermediate_dir
        - ``boot_stage1_images`` with ``sign=required``   → signed subimg in intermediate_dir
        - ``boot_stage2_images`` entries                      → signed subimg in intermediate_dir
        """
        ext = ".subimg"
        id_map: dict = {}
        for entry in cfg.get("boot_stage1_images", []):
            id_str = entry.get("image_id")
            if id_str is None:
                continue
            id_int = int(id_str, 0) if isinstance(id_str, str) else int(id_str)
            sign   = entry.get("sign", "required").lower()
            itype  = entry.get("image_type", "").upper()
            if sign == "none":
                path = self._get_preboot_file_path(itype)
                if path:
                    id_map[id_int] = path
            elif sign == "presigned":
                spk_fp = entry.get("filepath")
                if not spk_fp:
                    Logger.error(f'_build_id_map: "filepath" is missing for "{itype}" entry in inp.json')
                    sys.exit(1)
                spk_cached = os.path.join(self.intermediate_dir, os.path.basename(spk_fp))
                path = spk_cached if os.path.isfile(spk_cached) else self._get_preboot_file_path(itype)
                if path:
                    id_map[id_int] = path
            elif sign == "required":
                image_name = entry.get("image_name")
                if image_name:
                    candidate = os.path.join(self.intermediate_dir, f"{image_name}{ext}")
                    if os.path.isfile(candidate):
                        id_map[id_int] = candidate
        for entry in cfg.get("boot_stage2_images", []):
            id_str = entry.get("image_id")
            if id_str is None:
                continue
            id_int = int(id_str, 0) if isinstance(id_str, str) else int(id_str)
            sign2  = entry.get("sign", "required").lower()
            image_name = entry.get("image_name")
            if sign2 == "presigned":
                # Presigned stage-2 images are never run through the signer;
                # resolve directly from their filepath relative to sdk_dir.
                rel = entry.get("filepath", "")
                if rel:
                    path = os.path.join(self.sdk_dir, rel)
                    if os.path.isfile(path):
                        id_map[id_int] = path
                    else:
                        Logger.warn(f"_build_id_map: presigned file not found: {path}")
            elif image_name:
                candidate = os.path.join(self.intermediate_dir, f"{image_name}{ext}")
                if os.path.isfile(candidate):
                    id_map[id_int] = candidate
        return id_map


# ---------------------------------------------------------------------------
# EmmcImageGenerator
# ---------------------------------------------------------------------------
class EmmcImageGenerator(BootSourceImageGenerator):
    """Full eMMC image flow: binary files → signed sub-images → GPT → preboot."""

    BOOT_SOURCE = "eMMC"

    def __init__(self, mcu_soc: str,
                 sub_builder: SubImageBuilder,
                 input_json_file: str,
                 gpt_part_file: str) -> None:
        super().__init__(mcu_soc, sub_builder, input_json_file)
        self.gpt_part_file = gpt_part_file
        self._gpt_builder  = GptBuilder()

    def _pack(self) -> None:
        self._build_preboot()
        self._copy_subimgs_to_outdir()
        self._gpt_builder.generate(self.gpt_part_file, self.out_dir)
        Logger.info("Done pack of SYNA eMMC firmware")

    def _copy_subimgs_to_outdir(self) -> None:
        """Copy (and optionally compress) sub-images to eMMC out_dir.

        Each ``packing.emmc`` entry specifies an output ``name`` and a list of
        ``image_id`` values.  A single ``image_id`` maps to one sub-image;
        a list of IDs causes all matching raw blobs to be concatenated into
        one output file.

        If ``name`` ends in ``.gz`` (e.g. ``preboot.subimg.gz``) the raw
        concatenated data is gzip-compressed on the fly so the output file is
        a valid gzip archive.
        """
        try:
            with open(self.input_json_file, "r") as f:
                cfg = json.load(f)
        except Exception as exc:
            Logger.error(f"eMMC: cannot read input JSON: {exc}")
            sys.exit(1)

        # Build image_id (int) → (image_name, source_path) lookup
        id_map = self._build_id_map(cfg, ".subimg")

        for out_entry in cfg.get("packing", {}).get("emmc", []):
            out_name = out_entry.get("name")
            if not out_name:
                Logger.error("eMMC: a 'packing.emmc' entry is missing the 'name' field in input JSON")
                sys.exit(1)
            dest = os.path.join(self.out_dir, out_name)
            compress = out_name.endswith(".gz")

            # If the output filename stem matches the preboot partition name
            # (e.g. "preboot.subimg.bin" → stem "preboot"), use the pre-built
            # preboot blob from intermediate_dir directly.  This blob was assembled
            # by _build_preboot() in the correct order (key stores → SPK → signed BL)
            # and must not be re-assembled by concatenating individual image_ids,
            # which would mix raw and signed formats incorrectly.
            out_stem = out_name.split(".")[0]  # "preboot.subimg.bin" → "preboot"
            if out_stem == self._preboot_part_name:
                preboot_src = os.path.join(self.intermediate_dir,
                                           f"{self._preboot_part_name}.subimg")
                if not os.path.isfile(preboot_src):
                    Logger.error(f"eMMC: pre-built preboot blob not found: {preboot_src}")
                    sys.exit(1)
                if compress:
                    with _gzip.open(dest, "wb") as gz_out:
                        with open(preboot_src, "rb") as in_f:
                            shutil.copyfileobj(in_f, gz_out)
                    Logger.info(f"eMMC: {out_name} (gzip) → {dest}")
                else:
                    shutil.copy2(preboot_src, dest)
                    Logger.info(f"eMMC: {out_name} → {dest}")
                continue

            ids = out_entry.get("image_id", [])
            if isinstance(ids, str):
                ids = [ids]

            # Gather source paths in order
            sources = []
            for id_str in ids:
                id_int = int(id_str, 0)
                entry = id_map.get(id_int)
                if entry is None:
                    Logger.warn(f"eMMC: no source found for image_id {id_str} (output: {out_name})")
                    continue
                sources.append(entry)
            if not sources:
                continue

            if compress:
                with _gzip.open(dest, "wb") as gz_out:
                    for src in sources:
                        with open(src, "rb") as in_f:
                            shutil.copyfileobj(in_f, gz_out)
                Logger.info(f"eMMC: {out_name} (gzip) → {dest}")
            elif len(sources) == 1:
                shutil.copy2(sources[0], dest)
                Logger.info(f"eMMC: {out_name} → {dest}")
            else:
                with open(dest, "wb") as out_f:
                    for src in sources:
                        with open(src, "rb") as in_f:
                            shutil.copyfileobj(in_f, out_f)
                Logger.info(f"eMMC: {out_name} → {dest}")


# ---------------------------------------------------------------------------
# UsbImageGenerator
# ---------------------------------------------------------------------------
class UsbImageGenerator(BootSourceImageGenerator):
    """
    USB boot image generator.

    Reads the ``packing.usb`` section of inp.json to determine which output files
    to produce and which ``image_id`` values to collect for each.  A single
    ``image_id`` copies one source file; multiple IDs concatenate raw blobs
    (e.g. ``keys.bin`` collects all seven key-store IDs).

    The SPK entry (``sign=presigned``) is truncated to 128 KB.
    """

    BOOT_SOURCE = "USB"

    def _pack(self) -> None:
        # Ensure SPK truncated copy exists in intermediate_dir for _build_id_map
        spk_src = self._get_preboot_file_path("SPK")
        if spk_src is None:
            Logger.error('USB: no boot_stage1_images entry with "image_type": "SPK"')
            sys.exit(1)
        # Read "size" and cached filename from inp.json SPK entry
        try:
            with open(self.input_json_file, "r") as _tf:
                _tcfg = json.load(_tf)
            _spk_entry = next((e for e in _tcfg.get("boot_stage1_images", [])
                               if e.get("image_type", "").upper() == "SPK"), None)
            if _spk_entry is None:
                Logger.error('USB: no boot_stage1_images entry with "image_type": "SPK" in inp.json')
                sys.exit(1)
            _trunc_raw = _spk_entry.get("size")
            spk_trunc_size = (int(_trunc_raw, 0) if isinstance(_trunc_raw, str) else int(_trunc_raw)) if _trunc_raw else None
            _fp = _spk_entry.get("filepath")
            if not _fp:
                Logger.error('USB: "filepath" is missing for SPK entry in inp.json')
                sys.exit(1)
            spk_cached_name = os.path.basename(_fp)
        except (SystemExit, KeyboardInterrupt):
            raise
        except Exception as exc:
            Logger.error(f"USB: cannot read SPK entry from inp.json: {exc}")
            sys.exit(1)
        spk_cached = os.path.join(self.intermediate_dir, spk_cached_name)
        shutil.copy2(spk_src, spk_cached)
        if spk_trunc_size:
            with open(spk_cached, "r+b") as f:
                current = os.path.getsize(spk_cached)
                if current > spk_trunc_size:
                    f.truncate(spk_trunc_size)
                elif current < spk_trunc_size:
                    f.seek(0, 2)
                    f.write(b"\x00" * (spk_trunc_size - current))

        # Load config and build id → source map
        try:
            with open(self.input_json_file, "r") as _f:
                cfg = json.load(_f)
        except Exception as exc:
            Logger.error(f"USB: cannot read input JSON: {exc}")
            sys.exit(1)

        id_map = self._build_id_map(cfg, ".subimg")
        keep: set = set()

        # 1. Walk packing.usb entries and produce each output file
        for out_entry in cfg.get("packing", {}).get("usb", []):
            out_name = out_entry.get("name")
            if not out_name:
                Logger.error("USB: a 'packing.usb' entry is missing the 'name' field in input JSON")
                sys.exit(1)
            ids = out_entry.get("image_id", [])
            if isinstance(ids, str):
                ids = [ids]
            dest = os.path.join(self.out_dir, out_name)
            sources = []
            for id_str in ids:
                id_int = int(id_str, 0)
                src = id_map.get(id_int)
                if src is None:
                    Logger.warn(f"USB: no source for image_id {id_str} (output: {out_name})")
                    continue
                sources.append(src)
            if not sources:
                Logger.warn(f"USB: skipping {out_name} - no source files resolved")
                continue
            if len(sources) == 1:
                shutil.copy2(sources[0], dest)
            else:
                with open(dest, "wb") as out_f:
                    for src in sources:
                        with open(src, "rb") as in_f:
                            shutil.copyfileobj(in_f, out_f)
            keep.add(out_name)
            Logger.info(f"USB: {out_name} → {dest}")

        # 2. Remove everything except declared USB output files
        self._clean_usb_outdir(keep)
        Logger.info("Done - USB boot images assembled in: " + self.out_dir)

    def _clean_usb_outdir(self, keep: set) -> None:
        """Remove every file in ``out_dir`` that is not in *keep*."""
        for entry in os.listdir(self.out_dir):
            if entry in keep:
                continue
            entry_path = os.path.join(self.out_dir, entry)
            if os.path.isfile(entry_path):
                os.remove(entry_path)
                Logger.debug(f"USB: removed {entry_path}")
            elif os.path.isdir(entry_path):
                shutil.rmtree(entry_path)
                Logger.debug(f"USB: removed dir {entry_path}")

# ---------------------------------------------------------------------------
# XspiFlashMap - parser for xspi.pt
# ---------------------------------------------------------------------------
class XspiFlashMap:
    """
    Parses an XSPI flash-map text file with the format::

        #layout   partition_name   erase/format   first_action   write_protection
        20K       bootinfo         default         default         none
        252K      preboot          default         default         none
        200K      sysmgr           default         default         none

    Size suffixes supported: K (kilobytes), M (megabytes), 0 (remainder of flash).
    """

    @staticmethod
    def parse(flash_map_file: str) -> List[Tuple[str, int]]:
        """
        Return a list of ``(partition_name, size_bytes)`` tuples in order.
        A size of ``0`` means "fill to end of flash".
        """
        entries: List[Tuple[str, int]] = []
        if not os.path.isfile(flash_map_file):
            raise FileNotFoundError(f"XSPI flash-map file not found: {flash_map_file}")
        with open(flash_map_file, "r", encoding="utf-8", errors="ignore") as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith("#"):
                    continue
                cols = line.split()
                if len(cols) < 2:
                    continue
                size_str  = cols[0].upper()
                part_name = cols[1]
                size_bytes = XspiFlashMap._parse_size(size_str)
                entries.append((part_name, size_bytes))
        return entries

    @staticmethod
    def _parse_size(size_str: str) -> int:
        """Convert '20K', '252K', '4M', '0' etc. to bytes."""
        size_str = size_str.strip().upper()
        if size_str.endswith("K"):
            return int(size_str[:-1]) * KB_SIZE
        if size_str.endswith("M"):
            return int(size_str[:-1]) * MB_SIZE
        return int(size_str, 0)


# ---------------------------------------------------------------------------
# XspiBootinfoBuilder - generates bootinfo.subimg from the flash map
# ---------------------------------------------------------------------------

def load_preboot_layout(inp_json: str,
                        sdk_dir: str = "") -> List[Tuple[str, int, int, str]]:
    """Load the preboot internal component layout from *inp_json*.

    Returns a list of ``(image_type, offset, size_bytes, sign)`` tuples for
    every ``boot_stage1_images`` entry that carries an ``"offset"`` field,
    in JSON order.

    """
    try:
        with open(inp_json, "r") as f:
            cfg = json.load(f)
    except Exception as exc:
        Logger.warn(f"load_preboot_layout: cannot read {inp_json}: {exc}")
        return []

    layout: List[Tuple[str, int, int, str]] = []
    expected_next = 0  # tracks end of previous entry to detect gaps/overlaps

    for entry in cfg.get("boot_stage1_images", []):
        name    = entry.get("image_type", "")
        sign    = entry.get("sign", "none").lower()
        off_raw = entry.get("offset")
        if not name or off_raw is None:
            continue
        offset = int(off_raw, 0) if isinstance(off_raw, str) else int(off_raw)

        if expected_next != 0 and offset != expected_next and sdk_dir:
            Logger.warn(
                f"load_preboot_layout: '{name}' offset 0x{offset:05X} does not follow "
                f"previous entry end 0x{expected_next:05X} — gap or overlap in preboot packing"
            )

        size_raw = entry.get("size")
        size = (int(size_raw, 0) if isinstance(size_raw, str) else int(size_raw)) if size_raw is not None else 0

        if size == 0:
            rel   = entry.get("filepath", "")
            fpath = os.path.join(sdk_dir, rel) if rel else ""
            # No size declared: derive from actual file on disk.
            # When sdk_dir is empty (e.g. --parse_xspi without a build tree) we
            # cannot resolve the path, so leave size=0 (caller treats it as
            # "remainder of preboot partition") rather than aborting.
            if fpath and os.path.isfile(fpath):
                size = os.path.getsize(fpath)
            elif sdk_dir:
                Logger.error(f"load_preboot_layout: file not found for '{name}': {fpath}")
                sys.exit(1)
            else:
                Logger.debug(f"load_preboot_layout: size=0 for '{name}' (no sdk_dir, treating as remainder)")

        layout.append((name, offset, size, sign))
        expected_next = offset + size

    if not layout:
        Logger.warn(f"load_preboot_layout: no boot_stage1_images entries with 'offset' found in {inp_json}")
    return layout


def load_xspi_partition_roles(inp_json: str) -> Tuple[str, str]:
    """Return ``(bootinfo_part_name, preboot_part_name)`` by inspecting
    ``packing.xspi[0].partitions`` in *inp_json*.

    - The **bootinfo** partition is identified by ``image_id == "None"``.
    - The **preboot** partition is identified by ``image_id`` being a list
      (it aggregates all ``boot_stage1_images`` IDs).

    Falls back to ``("bootinfo", "preboot")`` with a warning if the
    structure cannot be parsed.
    """
    try:
        with open(inp_json, "r") as f:
            cfg = json.load(f)
        xspi_entries = cfg.get("packing", {}).get("xspi", [])
        if not xspi_entries:
            raise ValueError("packing.xspi is empty")
        partitions = xspi_entries[0].get("partitions", [])
        bootinfo_name: Optional[str] = None
        preboot_name:  Optional[str] = None
        for pt in partitions:
            name = pt.get("name", "")
            ids  = pt.get("image_id")
            if ids is None:
                bootinfo_name = name
            elif isinstance(ids, list):
                preboot_name = name
        if not bootinfo_name:
            raise ValueError('could not identify bootinfo partition')
        if not preboot_name:
            raise ValueError("could not identify preboot partition (image_id is a list)")
        return bootinfo_name, preboot_name
    except Exception as exc:
        Logger.warn(f"load_xspi_partition_roles: could not resolve partition roles from {inp_json}: {exc} "
                    f"\u2013 falling back to 'bootinfo'/'preboot'")
        return "bootinfo", "preboot"


class XspiBootinfoBuilder:
    """
    Builds the ``bootinfo.subimg`` binary that BootROM reads to locate
    sub-images on XSPI flash.

    Flash layout (from xspi.pt)
    ------------------------------------------
    0x00000  bootinfo  ( 20 KB)  - this bootinfo binary
    0x05000  preboot   (252 KB)  - contains key stores + SPK + BL internally
    0x44000  sysmgr    (200 KB)  - PT-ID 0x12 (image_name: sysmgr)

    Preboot internal layout (computed from boot_stage1_images file sizes)
    -----------------------------------------------------------------------
    preboot+computed  K0_SYNA  (4 KB)    PT-ID 0x01  none
    preboot+computed  K0_OEM   (4 KB)    PT-ID 0x02  none
    preboot+computed  K1_A     (4 KB)    PT-ID 0x03  none
    preboot+computed  K1_B     (4 KB)    PT-ID 0x04  none
    preboot+computed  K1_C     (4 KB)    PT-ID 0x05  none
    preboot+computed  K1_D     (4 KB)    PT-ID 0x06  none
    preboot+computed  K0_3RD   (4 KB)    PT-ID 0x07  none
    preboot+computed  SPK    (128 KB)    PT-ID 0x10  presigned
    preboot+computed  BL (m52bl, rem)    PT-ID 0x11  required

    A/B slot preboot partitions (preboot_a / preboot_b) are identified by
    name suffix in the .pt flash map; each gets its own set of boot entries.

    bootinfo.bin structure
    ----------------------
    [flash_attr copy 1   (4 KB, zero-padded)]  ← flash_attr data (0x00-0x73)
                                                  + SPK_Boot_Index_Partition      @ 0x74
                                                  + MCU_Boot_Index_Partition      @ 0x78
                                                  + Partition_Table_A_Offset      @ 0x7C
                                                  + Partition_Table_B_Offset      @ 0x80
                                                  + Partition_table_AP_partA_offset @ 0x84
                                                  + Partition_table_AP_partB_offset @ 0x88
                                                  + Partition_entries             @ 0x8C
    [flash_attr copy 2   (4 KB, zero-padded)]  ← identical duplicate
    [bp_indicate_spk     (4 KB)]
    [bp_indicate_apbl    (4 KB)]
    [boot entries        (16 B x N)]  ← preboot-internal components + fw partitions

    """

    def __init__(self, flash_map: List[Tuple[str, int]],
                 flash_attr_file: str,
                 intermediate_dir: Path,
                 pt_ids: dict,
                 preboot_layout: List[Tuple[str, int, int]],
                 xspi_total_size: int = 0x4000000) -> None:
        """
        Parameters
        ----------
        flash_map        : parsed list of (partition_name, size_bytes)
        flash_attr_file  : absolute path to the flash-attribute binary
        intermediate_dir : Path where all scratch files are written
        pt_ids           : dict mapping partition/component name → PT-ID int,
                           loaded from boot_stage1_images + boot_stage2_images
        preboot_layout   : list of (image_type, offset, size, sign) tuples
                           computed by load_preboot_layout()
        xspi_total_size  : total flash size in bytes (default 64 MB)

        Partition roles are derived automatically at generate() time:
        - bootinfo  : always flash_map[0]
        - preboot   : any partition (with optional _a/_b suffix) whose base name
                      has no direct pt_ids entry — meaning it is a container
                      whose sub-components are listed in preboot_layout
        """
        self.flash_map        = flash_map
        self.flash_attr_file  = Path(flash_attr_file)
        self.intermediate_dir = intermediate_dir
        self.pt_ids           = pt_ids
        self.preboot_layout   = preboot_layout
        self.xspi_total_size  = xspi_total_size

        # Derive partition role names from flash_map and pt_ids — no hardcoding.
        # bootinfo: always the first partition in the flash map.
        # preboot:  the partition whose base name (strip _a/_b) has no direct
        #           pt_ids entry; its sub-components are in preboot_layout instead.
        self._bootinfo_part_name: str = flash_map[0][0] if flash_map else "bootinfo"
        self._preboot_part_name:  str = self._detect_preboot_name()

    def _detect_preboot_name(self) -> str:
        """Return the base preboot partition name by scanning the flash map.

        A partition is the preboot container when its base name (with any
        ``_a`` / ``_b`` suffix stripped) has **no** direct entry in
        ``pt_ids`` — meaning it is not a standalone signed image but a
        container whose sub-components are listed in ``preboot_layout``.
        Falls back to ``"preboot"`` with a warning if nothing is found.
        """
        bootinfo_name = self._bootinfo_part_name
        for pt_name, _ in self.flash_map[1:]:  # skip bootinfo at index 0
            base = pt_name[:-2] if pt_name.endswith(("_a", "_b")) else pt_name
            if base == bootinfo_name:
                continue
            if base.lower() not in self.pt_ids:
                Logger.debug(f"XspiBootinfoBuilder: detected preboot partition name: '{base}'")
                return base
        Logger.warn("XspiBootinfoBuilder: could not auto-detect preboot partition name — falling back to 'preboot'")
        return "preboot"

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------
    def generate(self, output_subimg: Path) -> None:
        """
        Build ``bootinfo.subimg`` and copy it to *output_subimg*.

        bootinfo.bin layout
        -------------------
        0x0000  flash_attr copy 1  (4 KB) - flash attributes (0x00-0x73)
                                           + SPK_Boot_Index_Partition             @ 0x74
                                           + MCU_Boot_Index_Partition             @ 0x78
                                           + Partition_Table_A_Offset             @ 0x7C  → 0x4000
                                           + Partition_Table_B_Offset             @ 0x80  → PT_B_OFFSET or 0xFFFFFFFF
                                           + Partition_table_AP_partA_offset      @ 0x84  → 0xFFFFFFFF
                                           + Partition_table_AP_partB_offset      @ 0x88  → 0xFFFFFFFF
                                           + Partition_entries                    @ 0x8C
        0x1000  flash_attr copy 2  (4 KB) - identical duplicate of copy 1
        0x2000  bp_indicate_spk    (4 KB) - SPK boot-partition indicator
        0x3000  bp_indicate_apbl   (4 KB) - APBL boot-partition indicator
        0x4000  boot entries A     (16 B x N_a) ← _a / no-suffix partitions
        PT_B    boot entries B     (16 B x N_b) ← _b partitions (omitted if no B-slot)

        When the flash map has only A-slot (or un-suffixed) partitions, N_b=0 and
        ``Partition_table_MCU_partB_offset`` is set to ``0xFFFFFFFF``.
        When both ``_a`` and ``_b`` partitions are present, PT_B = 0x4000 + N_a*16
        and ``Partition_table_MCU_partB_offset`` is set to that value.
        """
        d = self.intermediate_dir
        d.mkdir(parents=True, exist_ok=True)

        flash_attr_src = self.flash_attr_file
        if not flash_attr_src.exists():
            raise FileNotFoundError(f"flash_attr file not found: {flash_attr_src}")

        # Verify bootinfo is the first partition
        if not self.flash_map or self.flash_map[0][0] != self._bootinfo_part_name:
            raise RuntimeError(f"'{self._bootinfo_part_name}' must be the first partition in the flash map")

        # -- Build flash_attr block and append the four offset fields -------
        #
        # Each flash_attr copy is 4 KB and placed at:
        #   flash_attr copy 1 @ bootinfo 0x0000
        #   flash_attr copy 2 @ bootinfo 0x1000  (identical duplicate)
        #
        # Byte layout within each 4 KB copy:
        #   0x00 … 0x73  flash attribute data (from flash_attr file)
        #   0x74         SPK_Boot_Index_Partition               → 0x2000
        #   0x78         MCU_Boot_Index_Partition               → 0x3000
        #   0x7C         Partition_Table_A_Offset               → 0x4000
        #   0x80         Partition_Table_B_Offset               → PT_B_OFFSET or 0xFFFFFFFF
        #   0x84         Partition_table_AP_partA_offset        → 0xFFFFFFFF
        #   0x88         Partition_table_AP_partB_offset        → 0xFFFFFFFF
        #   0x8C         Partition_entries
        BP_INDICATE_SPK_OFFSET  = 0x2000
        BP_INDICATE_MCU_OFFSET  = 0x3000
        PT_A_OFFSET             = 0x4000
        FLASH_ATTR_FIELDS_BASE  = 0x74

        # Detect whether the flash map contains _b slot partitions.
        # A _b slot exists when any partition name ends with "_b" whose base
        # name matches a known _a counterpart in the flash map.
        has_b_slot = any(
            pt_name.endswith("_b")
            for pt_name, _ in self.flash_map[1:]
        )

        shutil.copy2(flash_attr_src, d / "flash_attr_1")
        # Pad up to the fields base so the values land at exact offsets
        self._truncate(d / "flash_attr_1", FLASH_ATTR_FIELDS_BASE)
        self._write_4le(BP_INDICATE_SPK_OFFSET,  d / "bp_ind_spk_off")      # 0x74  SPK_Boot_Index_Partition
        self._write_4le(BP_INDICATE_MCU_OFFSET,  d / "bp_ind_mcu_off")      # 0x78  MCU_Boot_Index_Partition
        self._write_4le(PT_A_OFFSET,             d / "appartAoffset")       # 0x7C  Partition_Table_A_Offset
        # PT_B offset is filled in after we know how many _a entries there are.
        # Write a placeholder now; overwrite before assembling bootinfo.bin.
        self._write_4le(0xFFFFFFFF,              d / "appartBoffset")       # 0x80  Partition_Table_B_Offset
        self._write_4le(0xFFFFFFFF,              d / "ap_partAoffset")      # 0x84  Partition_table_AP_partA_offset
        self._write_4le(0xFFFFFFFF,              d / "ap_partBoffset")      # 0x88  Partition_table_AP_partB_offset
        for field in ("bp_ind_spk_off", "bp_ind_mcu_off",
                      "appartAoffset", "appartBoffset", "ap_partAoffset", "ap_partBoffset"):
            self._append_file(d / "flash_attr_1", d / field)

        # -- Boot-partition indicator blobs ---------------------------
        self._make_bp_indicate(d / "bp_indicate_spk",  0xFFFF0000, 0xFFFFFFFF)
        self._make_bp_indicate(d / "bp_indicate_apbl", 0xFFFF0000, 0xFFFFFFFF)

        # -- Walk flash map and build _a and _b entry lists separately --------
        # pt_offset_a / pt_offset_b track the bootinfo-relative byte offset of
        # the next entry within each respective table.  They start at PT_A_OFFSET
        # and PT_B_OFFSET (calculated after the _a table is fully sized).
        boot_entries_a: List[Path] = []
        boot_entries_b: List[Path] = []

        flash_offset = self.flash_map[0][1]  # bootinfo size

        for idx in range(1, len(self.flash_map)):
            pt_name, pt_size = self.flash_map[idx]
            if pt_size == 0:
                pt_size = self.xspi_total_size - flash_offset

            is_b = pt_name.endswith("_b")
            entry_list = boot_entries_b if is_b else boot_entries_a

            preboot_base = self._preboot_part_name
            is_preboot = (pt_name == preboot_base or
                          pt_name == preboot_base + "_a" or
                          pt_name == preboot_base + "_b")

            if is_preboot:
                preboot_flash_base = flash_offset
                for comp_name, offset, comp_size, _sign in self.preboot_layout:
                    comp_flash_off = preboot_flash_base + offset
                    effective_size = comp_size if comp_size > 0 else (pt_size - offset)
                    pt_id = self.pt_ids.get(comp_name.lower(), 0)
                    if pt_id == 0:
                        Logger.warn(f"  No PT-ID for preboot component '{comp_name}' - entry will have pt_id=0")
                    slot_tag = "b" if is_b else "a"
                    entry_file = d / f"entry_{comp_name}_{slot_tag}"
                    self._gen_boot_entry(0, pt_id, effective_size, comp_flash_off, entry_file)
                    entry_list.append(entry_file)
                    Logger.debug(
                        f"  preboot sub-entry [{pt_name}]: {comp_name}  pt_id=0x{pt_id:08X}"
                        f"  offset=0x{offset:05X}  flash=0x{comp_flash_off:08X}  size=0x{effective_size:08X}"
                    )
            else:
                pt_name_base = pt_name[:-2] if pt_name.endswith(("_a", "_b")) else pt_name
                # Look up standalone partition pt_id. The "fw_<name>" key is used when
                # a stage2 image_name collided with a stage1 image_type (e.g. "bl").
                pt_id = (self.pt_ids.get(f"fw_{pt_name.lower()}", 0)
                         or self.pt_ids.get(f"fw_{pt_name_base.lower()}", 0)
                         or self.pt_ids.get(pt_name.lower(), 0)
                         or self.pt_ids.get(pt_name_base.lower(), 0))
                if pt_id == 0:
                    Logger.warn(f"No PT-ID defined for partition '{pt_name}' (base: '{pt_name_base}') - skipping boot entry")
                else:
                    entry_file = d / f"entry_{pt_name}"
                    self._gen_boot_entry(0, pt_id, pt_size, flash_offset, entry_file)
                    entry_list.append(entry_file)
                    Logger.debug(
                        f"fw entry: {pt_name}  pt_id=0x{pt_id:08X}"
                        f"  flash=0x{flash_offset:08X}  size=0x{pt_size:08X}"
                    )

            flash_offset += pt_size

        # -- Assign pt_entry_offset fields and compute PT_B_OFFSET ------------
        # Each entry's first field (pt_entry_offset) holds its own bootinfo-relative
        # byte offset so BootROM can locate it directly.
        pt_offset = PT_A_OFFSET
        for ef in boot_entries_a:
            self._patch_4le(ef, 0, pt_offset)   # overwrite pt_entry_offset in-place
            pt_offset += BOOT_ENTRY_SIZE
        entry_num_a = len(boot_entries_a)

        PT_B_OFFSET = PT_A_OFFSET + entry_num_a * BOOT_ENTRY_SIZE
        for ef in boot_entries_b:
            self._patch_4le(ef, 0, pt_offset)
            pt_offset += BOOT_ENTRY_SIZE
        entry_num_b = len(boot_entries_b)
        entry_num   = entry_num_a + entry_num_b

        # -- Patch Partition_Table_B_Offset in flash_attr_1 -----------
        # The field sits at FLASH_ATTR_FIELDS_BASE + 0x0C = 0x80 within the
        # flash_attr block.  We overwrite the placeholder 0xFFFFFFFF written earlier.
        if has_b_slot and entry_num_b > 0:
            PT_B_OFFSET_FIELD = FLASH_ATTR_FIELDS_BASE + 0x0C  # 0x80
            with (d / "flash_attr_1").open("r+b") as _fa:
                _fa.seek(PT_B_OFFSET_FIELD)
                _fa.write(struct.pack("<I", PT_B_OFFSET))
            Logger.debug(
                f"flash_attr offsets: bp_ind_spk=0x{BP_INDICATE_SPK_OFFSET:04X}  "
                f"bp_ind_mcu=0x{BP_INDICATE_MCU_OFFSET:04X}  "
                f"pt_a=0x{PT_A_OFFSET:04X}  pt_b=0x{PT_B_OFFSET:04X}"
            )
        else:
            Logger.debug(
                f"flash_attr offsets: bp_ind_spk=0x{BP_INDICATE_SPK_OFFSET:04X}  "
                f"bp_ind_mcu=0x{BP_INDICATE_MCU_OFFSET:04X}  "
                f"pt_a=0x{PT_A_OFFSET:04X}  pt_b=0xFFFFFFFF (no B slot)"
            )

        # -- Append Partition_entries to flash_attr_1 and pad to 4 KB -------
        # Partition_entries @ 0x8C  (FLASH_ATTR_FIELDS_BASE + 0x18)
        self._write_4le(entry_num, d / "entry_num")
        self._append_file(d / "flash_attr_1", d / "entry_num")
        self._truncate(d / "flash_attr_1", BOOTINFO_FLASH_ATTR_SIZE)

        # flash_attr copy 2 @ 0x1000 — identical duplicate of copy 1
        shutil.copy2(d / "flash_attr_1", d / "flash_attr_2")

        Logger.info(f"bootinfo: {entry_num} PT boot entries generated")

        # -- Assemble bootinfo.bin ------------------------------------
        # Layout:
        #   0x0000  flash_attr copy 1    (BOOTINFO_FLASH_ATTR_SIZE bytes)
        #   0x1000  flash_attr copy 2    (BOOTINFO_FLASH_ATTR_SIZE bytes)
        #   0x2000  bp_indicate_spk      (BOOTINFO_BP_INDICATE_SIZE bytes)
        #   0x3000  bp_indicate_apbl     (BOOTINFO_BP_INDICATE_SIZE bytes)
        #   0x4000  boot entries A       (entry_num_a x BOOT_ENTRY_SIZE bytes)
        #   PT_B    boot entries B       (entry_num_b x BOOT_ENTRY_SIZE bytes) [if B slot]
        bootinfo_bin = d / "bootinfo.bin"
        self._concat_files(bootinfo_bin, [
            d / "flash_attr_1",
            d / "flash_attr_2",
            d / "bp_indicate_spk",
            d / "bp_indicate_apbl",
        ])

        # Append A-slot entries, then B-slot entries (if any)
        with bootinfo_bin.open("ab") as out:
            for entry_file in boot_entries_a:
                self._copy_into(out, entry_file)
            for entry_file in boot_entries_b:
                self._copy_into(out, entry_file)

        # Truncate to 20 KB as required by BootROM
        self._truncate(bootinfo_bin, BOOTINFO_SECURE_SPIBOOT_SIZE)

        Logger.debug(
            f"bootinfo entry counts: A={entry_num_a}  B={entry_num_b}  total={entry_num}"
        )
        if has_b_slot and entry_num_b > 0:
            Logger.debug(
                f"PT_A @ 0x{PT_A_OFFSET:04X}  "
                f"PT_B @ 0x{PT_B_OFFSET:04X}  "
                f"(0x{PT_A_OFFSET:04X} + {entry_num_a} x {BOOT_ENTRY_SIZE} = 0x{PT_B_OFFSET:04X})"
            )

        shutil.copy2(bootinfo_bin, output_subimg)
        Logger.debug(f"Generated bootinfo.subimg: {output_subimg} "
                     f"({output_subimg.stat().st_size} bytes)")

    # ------------------------------------------------------------------
    # Low-level binary helpers
    # ------------------------------------------------------------------
    @staticmethod
    def _write_4le(value: int, path: Path) -> None:
        """Write *value* as a 4-byte little-endian binary file."""
        path.write_bytes(struct.pack("<I", value & 0xFFFFFFFF))

    @staticmethod
    def _append_file(dest: Path, src: Path) -> None:
        """Append the contents of *src* to *dest*."""
        with dest.open("ab") as out, src.open("rb") as inp:
            shutil.copyfileobj(inp, out)

    @staticmethod
    def _copy_into(out_fh, src: Path) -> None:
        """Write the contents of *src* into already-open file handle *out_fh*."""
        with src.open("rb") as inp:
            shutil.copyfileobj(inp, out_fh)

    @staticmethod
    def _concat_files(dest: Path, sources: List[Path]) -> None:
        """Create (or overwrite) *dest* by concatenating all *sources*."""
        with dest.open("wb") as out:
            for src in sources:
                with src.open("rb") as inp:
                    shutil.copyfileobj(inp, out)

    @staticmethod
    def _truncate(path: Path, size: int) -> None:
        """Pad with zeros and/or truncate *path* to exactly *size* bytes."""
        current = path.stat().st_size
        if current < size:
            with path.open("ab") as f:
                f.write(b"\x00" * (size - current))
        elif current > size:
            with path.open("r+b") as f:
                f.truncate(size)

    def _make_bp_indicate(self, dest: Path, vidx0: int, vidx1: int) -> None:
        """
        Build a boot-partition-indicator block of BOOTINFO_BP_INDICATE_SIZE bytes:
        [vidx0 (4 B LE)] [vidx1 (4 B LE)] [zeros to fill]
        """
        d = self.intermediate_dir
        v0 = dest.with_name(dest.name + "_vidx0")
        v1 = dest.with_name(dest.name + "_vidx1")
        self._write_4le(vidx0, v0)
        self._write_4le(vidx1, v1)
        self._concat_files(dest, [v0, v1])
        self._truncate(dest, BOOTINFO_BP_INDICATE_SIZE)

    @staticmethod
    def _gen_boot_pt(pt_base_offset: int, flash_offset: int, dest: Path) -> None:
        """
        Write a 16-byte partition-table boot header record:
        [pt_base_offset (4 B LE)] [flash_offset (4 B LE)] [reserved 8 B]
        """
        data = struct.pack("<II", pt_base_offset, flash_offset) + b"\xFF" * 8
        dest.write_bytes(data)

    @staticmethod
    def _gen_boot_entry(pt_entry_offset: int, pt_id: int,
                        pt_size: int, flash_offset: int, dest: Path) -> None:
        """
        Write a 16-byte boot-entry record:
        [pt_entry_offset (4 B LE)] [pt_id (4 B LE)] [pt_size (4 B LE)] [flash_offset (4 B LE)]
        """
        data = struct.pack("<IIII", pt_entry_offset, pt_id, pt_size//1024, flash_offset)
        dest.write_bytes(data)

    @staticmethod
    def _patch_4le(path: Path, byte_offset: int, value: int) -> None:
        """Overwrite 4 bytes at *byte_offset* in *path* with *value* (little-endian)."""
        with path.open("r+b") as f:
            f.seek(byte_offset)
            f.write(struct.pack("<I", value & 0xFFFFFFFF))


# ---------------------------------------------------------------------------
# XspiImageGenerator  - full XSPI flat-image assembler
# ---------------------------------------------------------------------------
class XspiImageGenerator(BootSourceImageGenerator):
    """
    XSPI (external SPI flash) image generator.

    Layout (from xspi.pt)
    ---------------------
    Reads ``xspi.pt`` to determine partition order and sizes.
    Builds a flat binary (name taken from ``packing.xspi[].name`` in inp.json,
    e.g. ``xspi_image.bin``) where every partition is placed at its
    cumulative flash offset (zero-padded to its declared size)::

        0x00000  bootinfo  ( 20 KB)
        0x05000  preboot   (252 KB)
        0x44000  sysmgr    (200 KB)

    Partition sources
    -----------------
    - **bootinfo** : assembled by ``XspiBootinfoBuilder`` → ``bootinfo.subimg``
    - **preboot**  : built by ``_build_preboot()`` → ``preboot<ext>``
    - **sysmgr**   : signed sub-image built from ``boot_stage2_images`` entry
                     (image_name: sysmgr, PT-ID 0x12)
    - Key-store blobs (K0_SYNA … K0_3RD): packed inside preboot only;
      not written as standalone partitions.

    Steps
    -----
    1. Prepare output directories.
    2. Build binary sub-images from the input JSON.
    3. Build the preboot blob (key-stores + SPK + BL/m52bl).
    4. Generate ``bootinfo.subimg`` from the flash map.
    5. Assemble the flat image (filename from ``packing.xspi[].name``).
    """

    BOOT_SOURCE = "XSPI"

    def __init__(self, mcu_soc: str,
                 sub_builder: SubImageBuilder,
                 input_json_file: str,
                 xspi_flash_map_file: str,
                 xspi_flash_attr_file: str,
                 xspi_total_size: int = 0x4000000) -> None:
        super().__init__(mcu_soc, sub_builder, input_json_file)
        self.xspi_flash_map_file  = xspi_flash_map_file
        self.xspi_flash_attr_file = xspi_flash_attr_file
        self.xspi_total_size      = xspi_total_size
        # Set of image_type names (lowercased) that are packed only inside the
        # preboot blob and must NOT appear as standalone XSPI partitions.
        # Derived from boot_stage1_images entries with sign=none in inp.json.
        self._preboot_only_parts: set = self._load_preboot_only_parts(input_json_file)
        # _bootinfo_part_name and _preboot_part_name are set by BootSourceImageGenerator.__init__

    @staticmethod
    def _load_preboot_only_parts(inp_json: str) -> set:
        """Return the set of lowercase image_type names from ``boot_stage1_images``
        entries whose ``sign`` is ``"none"``.

        These are raw key-store blobs that are concatenated inside the preboot
        partition and must not be written as separate XSPI partitions.
        """
        result: set = set()
        try:
            with open(inp_json, "r") as f:
                cfg = json.load(f)
            for entry in cfg.get("boot_stage1_images", []):
                if entry.get("sign", "").lower() == "none":
                    name = entry.get("image_type", "")
                    if name:
                        result.add(name.lower())
        except Exception as exc:
            Logger.warn(f"XspiImageGenerator: could not load preboot-only parts from {inp_json}: {exc}")
        return result

    # ------------------------------------------------------------------
    # _pack()
    # ------------------------------------------------------------------
    def _pack(self) -> None:
        # 1. Promote sub-images from shared intermediate_dir into this boot-source's out_dir
        self._copy_subimgs_to_outdir()

        # 2. Build preboot blob (key-stores + SPK + APBL)
        self._build_preboot()

        # 3. Parse the flash map
        Logger.debug(f"Parsing XSPI flash map: {self.xspi_flash_map_file}")
        flash_map = XspiFlashMap.parse(self.xspi_flash_map_file)
        if not flash_map:
            Logger.error("Flash map is empty - cannot assemble XSPI image")
            sys.exit(1)

        # Load pt_ids from inp.json ("boot_stage1_images" section)
        try:
            with open(self.input_json_file, "r") as _f:
                _cfg = json.load(_f)
        except Exception as exc:
            Logger.error(f"Cannot read input JSON for pt_ids: {exc}")
            sys.exit(1)
        # Load pt_ids from inp.json (boot_stage1_images + boot_stage2_images, using image_id field)
        # Keys are normalised to lowercase so lookups work regardless of JSON capitalisation.
        # boot_stage1_images uses "image_type" as the key (e.g. "BL", "SPK", "K0_SYNA").
        # boot_stage2_images uses "image_name" as the key (e.g. "sysmgr", "tzk", "bl").
        # Stage1 entries take priority: a stage2 entry whose image_name collides with a
        # stage1 image_type (e.g. "bl" vs "BL") must NOT overwrite the stage1 pt_id,
        # because the stage1 component is packed inside preboot while the stage2 entry
        # is a standalone flash partition — they have different image_ids.
        pt_ids: dict = {}
        for entry in _cfg.get("boot_stage1_images", []):
            name = entry.get("image_type")
            pid  = entry.get("image_id")
            if name and pid is not None:
                pt_ids[name.lower()] = int(pid, 0) if isinstance(pid, str) else int(pid)
        for entry in _cfg.get("boot_stage2_images", []):
            name = entry.get("image_name")
            pid  = entry.get("image_id")
            if name and pid is not None:
                key = name.lower()
                if key in pt_ids:
                    # Stage2 image_name collides with a stage1 image_type — keep a
                    # separate key so the standalone partition can still be resolved.
                    pt_ids[f"fw_{key}"] = int(pid, 0) if isinstance(pid, str) else int(pid)
                else:
                    pt_ids[key] = int(pid, 0) if isinstance(pid, str) else int(pid)
        if not pt_ids:
            Logger.warn("No image_id entries found in inp.json - bootinfo boot entries may be incomplete")

        Logger.debug("XSPI flash map partitions:")
        cumulative = 0
        for name, sz in flash_map:
            Logger.debug(f"  0x{cumulative:08X}  {name}  ({sz // KB_SIZE} KB)")
            cumulative += sz

        # 4. Generate bootinfo.subimg
        bootinfo_dir  = Path(self.intermediate_dir) / "bootinfo_build"
        bootinfo_out  = Path(self.out_dir) / "bootinfo.subimg"

        preboot_layout = load_preboot_layout(self.input_json_file,
                                              self.sdk_dir)
        bootinfo_builder = XspiBootinfoBuilder(
            flash_map        = flash_map,
            flash_attr_file  = self.xspi_flash_attr_file,
            intermediate_dir = bootinfo_dir,
            pt_ids           = pt_ids,
            preboot_layout   = preboot_layout,
            xspi_total_size  = self.xspi_total_size,
        )
        bootinfo_builder.generate(bootinfo_out)

        # 5. Assemble the flat XSPI image using the output filename from packing.xspi[].name
        xspi_out_entries = _cfg.get("packing", {}).get("xspi", [])
        if not xspi_out_entries:
            Logger.error("XSPI: no 'packing.xspi' entries found in input JSON")
            sys.exit(1)
        xspi_out_name = xspi_out_entries[0].get("name")
        if not xspi_out_name:
            Logger.error("XSPI: 'packing.xspi[0].name' is missing in input JSON")
            sys.exit(1)
        self._assemble_flat_image(flash_map, bootinfo_out, output_name=xspi_out_name)
        Logger.debug("Done - XSPI firmware image assembled.")

    # ------------------------------------------------------------------
    # Internal helpers
    # ------------------------------------------------------------------
    def _assemble_flat_image(self, flash_map: List[Tuple[str, int]],
                              bootinfo_out: Path,
                              output_name: str) -> None:
        """
        Walk *flash_map* and place each partition's binary into *output_name*
        at the correct cumulative offset.  Each partition region is
        zero-padded to its declared size.

        *output_name* is taken from ``packing.xspi[].name`` in inp.json
        (e.g. ``xspi_image.bin``).
        """
        xspi_bin_path = os.path.join(self.out_dir, output_name)
        flash_offset  = 0

        Logger.debug(f"Assembling flat XSPI image: {xspi_bin_path}")

        with open(xspi_bin_path, "wb") as out:
            for part_name, part_size in flash_map:
                Logger.debug(f"  [{part_name}] @ 0x{flash_offset:08X}  size={part_size} B")

                part_data = self._load_partition_binary(part_name, bootinfo_out)

                if part_data is None:
                    # Partition not found - write empty (erased) region
                    Logger.debug(f"    No binary for '{part_name}', writing empty region")
                    out.write(b"\xFF" * part_size)
                else:
                    if len(part_data) > part_size:
                        Logger.warn(
                            f"    '{part_name}' binary ({len(part_data)} B) exceeds "
                            f"partition size ({part_size} B) - truncating"
                        )
                        part_data = part_data[:part_size]
                    out.write(part_data)
                    # Pad remainder with 0xFF (typical erased-flash value)
                    padding = part_size - len(part_data)
                    if padding > 0:
                        out.write(b"\xFF" * padding)

                flash_offset += part_size

        Logger.info(f"XSPI image: {xspi_bin_path}")

        # Remove all files in the output directory except the assembled image itself
        out_basename = os.path.basename(xspi_bin_path)
        for entry in os.listdir(self.out_dir):
            if entry == out_basename:
                continue
            entry_path = os.path.join(self.out_dir, entry)
            if os.path.isfile(entry_path):
                os.remove(entry_path)
            elif os.path.isdir(entry_path):
                shutil.rmtree(entry_path)
        Logger.debug(f"Cleaned output directory: kept only {out_basename} in {self.out_dir}")

    def _load_partition_binary(self, part_name: str,
                                bootinfo_out: Path) -> Optional[bytes]:
        """
        Resolve and load the binary for *part_name*.

        Slot-suffix rules
        ----------------
        Partition names in ``xspi.pt`` follow a naming convention that mirrors
        the A/B slot layout:

        * No suffix  (e.g. ``sysmgr``)    - single-slot; look for
          ``<name><ext>``.
        * ``_a`` suffix (e.g. ``sysmgr_a``) - slot_0 copy; strip the suffix
          and look for ``<base><ext>`` (the default signed output).
        * ``_b`` suffix (e.g. ``sysmgr_b``) - slot_1 copy; look for
          ``<base>_b<ext>`` first, then fall back to ``<base><ext>``
          (allows a separate B-slot binary while defaulting to the same image
          when only one build exists).

        Search order
        ------------
        1. ``bootinfo``                  → freshly generated ``bootinfo.subimg``
        2. ``preboot`` / ``preboot_a``   → ``<out_dir>/preboot<ext>`` or
                                           ``<intermediate_dir>/preboot<ext>``
        3. Preboot-only key stores       → return ``None`` (packed inside preboot)
        4. ``<base>_a`` (slot_0)         → ``<base>.subimg`` (strip ``_a``)
        5. ``<base>_b`` (slot_1)         → ``<base>_b.subimg`` then ``<base>.subimg``
        6. Everything else               → ``<name>.subimg``
        """
        candidates: List[str] = []
        ext = ".subimg"

        if part_name == self._bootinfo_part_name:
            candidates.append(str(bootinfo_out))

        elif part_name in (self._preboot_part_name, self._preboot_part_name + "_a"):
            candidates.append(os.path.join(self.out_dir,         f"{self._preboot_part_name}{ext}"))
            candidates.append(os.path.join(self.intermediate_dir, f"{self._preboot_part_name}{ext}"))

        elif part_name.lower() in self._preboot_only_parts:
            # Key stores live only inside preboot - not a standalone partition
            return None

        elif part_name.endswith("_a"):
            # slot_0: strip the "_a" suffix to get the base image name
            base = part_name[:-2]
            candidates.append(os.path.join(self.out_dir,         f"{base}{ext}"))
            candidates.append(os.path.join(self.intermediate_dir, f"{base}{ext}"))
            Logger.debug(f"  slot_0 partition '{part_name}' → looking for '{base}{ext}'")

        elif part_name.endswith("_b"):
            # slot_1: prefer a dedicated _b image, fall back to the same base image
            base = part_name[:-2]
            candidates.append(os.path.join(self.out_dir,         f"{part_name}{ext}"))
            candidates.append(os.path.join(self.intermediate_dir, f"{part_name}{ext}"))
            candidates.append(os.path.join(self.out_dir,         f"{base}{ext}"))
            candidates.append(os.path.join(self.intermediate_dir, f"{base}{ext}"))
            Logger.debug(f"  slot_1 partition '{part_name}' → looking for '{part_name}{ext}' "
                         f"then '{base}{ext}'")

        else:
            # Single-slot partition (e.g. sysmgr with no A/B suffix)
            candidates.append(os.path.join(self.out_dir,         f"{part_name}{ext}"))
            candidates.append(os.path.join(self.intermediate_dir, f"{part_name}{ext}"))

        for candidate in candidates:
            if os.path.isfile(candidate):
                with open(candidate, "rb") as f:
                    return f.read()

        # Last resort: check inp.json boot_stage2_images for a presigned entry
        # whose image_name matches part_name and use its filepath directly.
        try:
            with open(self.input_json_file, "r") as _f:
                _cfg = json.load(_f)
            base_part_name = part_name[:-2] if part_name.endswith(("_a", "_b")) else part_name
            for entry in _cfg.get("boot_stage2_images", []):
                if entry.get("sign", "").lower() == "presigned":
                    entry_name = entry.get("image_name", "")
                    name_match = entry_name == part_name or entry_name == base_part_name
                    if name_match:
                        rel = entry.get("filepath", "")
                        if rel:
                            path = os.path.join(self.sdk_dir, rel)
                            if os.path.isfile(path):
                                Logger.debug(f"  presigned fallback '{part_name}' → {path}")
                                with open(path, "rb") as f:
                                    return f.read()
        except Exception:
            pass

        return None


# ---------------------------------------------------------------------------
# SynaImgTool - top-level orchestrator
# ---------------------------------------------------------------------------
class SynaImgTool:
    """
    Reads .config to determine SOC, resolves all paths, and
    dispatches to the correct ``BootSourceImageGenerator`` subclass.

    Supported boot sources
    ----------------------
    "emmc"       → EmmcImageGenerator
    "xspi"       → XspiImageGenerator
    "usb"        → UsbImageGenerator
    "all" / both → runs eMMC then XSPI then USB
    """

    _GENERATORS = {
        "emmc": EmmcImageGenerator,
        "xspi": XspiImageGenerator,
        "usb":  UsbImageGenerator,
    }

    def __init__(self, config_file: str = ".config") -> None:
        self.mcu_soc = self._read_config_key(config_file, "CONFIG_PROJECT")
        if not self.mcu_soc:
            Logger.error(f"No SOC set in {config_file}")
            sys.exit(1)
        Logger.info(f"Selected SOC: {self.mcu_soc}")

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------
    def run_imagegen(self, input_json_file: str,
                     boot_sources: List[str],
                     gpt_part_file: Optional[str] = None,
                     xspi_flash_map_file: Optional[str] = None,
                     xspi_flash_attr_file: Optional[str] = None,
                     xspi_total_size: int = 0x4000000,
                     genx_tool: Optional[str] = None) -> None:
        """
        Run image generation for one or more boot sources.

        Parameters
        ----------
        boot_sources : list of 'emmc', 'xspi', or 'all' (expands to both)
        genx_tool    : optional path to genx_img binary; falls back to
                       $TOOLS_DIR/image_gen/bin/genx_img when None
        """
        if not os.path.isfile(input_json_file):
            Logger.error(f"Configuration file not found: {input_json_file}")
            sys.exit(1)

        # Expand 'all' to the full ordered list
        expanded: List[str] = []
        for src in boot_sources:
            if src.lower() == "all":
                expanded.extend(["emmc", "xspi", "usb"])
            else:
                expanded.append(src.lower())

        # Deduplicate while preserving order
        seen: set = set()
        sources: List[str] = []
        for src in expanded:
            if src not in seen:
                seen.add(src)
                sources.append(src)

        unknown = [s for s in sources if s not in self._GENERATORS]
        if unknown:
            Logger.error(f"Unknown boot source(s): {', '.join(unknown)}. "
                         f"Choose from: {', '.join(self._GENERATORS)} or 'all'")
            sys.exit(1)

        # ------------------------------------------------------------------
        # Stage 1: sign all binaries once, shared across all boot sources.
        # Uses a temporary SubImageBuilder; the signed subimgs land in the
        # shared intermediate_dir that every packing stage reads from.
        # ------------------------------------------------------------------
        sign_builder = SubImageBuilder(self.mcu_soc, genx_tool=genx_tool)
        # Borrow any generator to resolve shared paths and drive signing.
        _first_src = sources[0]
        if _first_src == "emmc":
            _sign_gen = EmmcImageGenerator(self.mcu_soc, sign_builder, input_json_file,
                                           gpt_part_file or "")
        elif _first_src == "xspi":
            _sign_gen = XspiImageGenerator(self.mcu_soc, sign_builder, input_json_file,
                                           xspi_flash_map_file or "",
                                           xspi_flash_attr_file=xspi_flash_attr_file,
                                           xspi_total_size=xspi_total_size)
        elif _first_src == "usb":
            _sign_gen = UsbImageGenerator(self.mcu_soc, sign_builder, input_json_file)
        else:
            Logger.error(f"Unexpected boot source for signing stage: {_first_src}")
            sys.exit(1)

        _sign_gen.sign_binaries()

        # ------------------------------------------------------------------
        # Stage 2: pack each requested boot source from the signed subimgs.
        # ------------------------------------------------------------------
        for src in sources:
            Logger.info(f"--- Stage 2: packing {src.upper()} image ---")
            if src == "emmc":
                if not gpt_part_file:
                    Logger.error("eMMC image generation requires --gpt_pt")
                    sys.exit(1)
                sub_builder = SubImageBuilder(self.mcu_soc, boot_source_dir="eMMCimg", genx_tool=genx_tool)
                gen = EmmcImageGenerator(
                    self.mcu_soc, sub_builder, input_json_file, gpt_part_file,
                )
            elif src == "xspi":
                if not xspi_flash_map_file:
                    Logger.error("XSPI image generation requires --xspi_map")
                    sys.exit(1)
                sub_builder = SubImageBuilder(self.mcu_soc, boot_source_dir="XSPIimg", genx_tool=genx_tool)
                gen = XspiImageGenerator(
                    self.mcu_soc, sub_builder, input_json_file, xspi_flash_map_file,
                    xspi_flash_attr_file=xspi_flash_attr_file,
                    xspi_total_size=xspi_total_size
                )
            elif src == "usb":
                sub_builder = SubImageBuilder(self.mcu_soc, boot_source_dir="USBimg", genx_tool=genx_tool)
                gen = UsbImageGenerator(
                    self.mcu_soc, sub_builder, input_json_file
                )
            gen.generate()
            Logger.debug(f"--- {src.upper()} image done ---")

    def run_parse(self, binary_file: str) -> None:
        """Delegate binary parsing to a temporary SubImageBuilder.

        Parsing does not require signing tools or environment variables;
        ``mcu_soc=None`` is passed so that ``SubImageBuilder`` skips all
        toolchain/key path resolution.
        """
        sub_builder = SubImageBuilder(mcu_soc=None)
        sub_builder.parse_binary_file(binary_file)

    @staticmethod
    def parse_standalone(binary_file: str, inp_json: Optional[str] = None) -> None:
        """Parse *binary_file* without requiring any environment variables or .config.

        This is the entry point used by the CLI ``--parse`` flag so that
        ``TOOLS_DIR``, ``APP_DIR``, and a ``.config`` file are not needed.

        *inp_json* is optional; when provided, ``offset`` fields are used
        to decompose preboot containers.
        """
        layout = load_preboot_layout(inp_json) if inp_json else []
        sub_builder = SubImageBuilder(mcu_soc=None)
        sub_builder.parse_binary_file(binary_file, layout=layout)

    @staticmethod
    def parse_xspi_standalone(xspi_bin: str,
                              xspi_flash_map_file: Optional[str] = None,
                              inp_json: Optional[str] = None,
                              parse_headers: bool = False) -> None:
        """Parse a flat ``xspi.bin`` without requiring ``.config`` or env vars.

        Both *xspi_flash_map_file* and *inp_json* are optional.  When the
        flash map is absent the partition layout is inferred from the binary
        boot table at offset 0x4000 inside the bootinfo partition.
        """
        # Construct a minimal instance — mcu_soc is set to empty string so
        # run_parse_xspi can log a name, but no env vars are read.
        instance = object.__new__(SynaImgTool)
        instance.mcu_soc = ""
        instance.run_parse_xspi(
            xspi_bin            = xspi_bin,
            xspi_flash_map_file = xspi_flash_map_file,
            inp_json            = inp_json,
            parse_headers       = parse_headers,
        )

    def run_parse_xspi(self, xspi_bin: str,
                       xspi_flash_map_file: Optional[str] = None,
                       inp_json: Optional[str] = None,
                       parse_headers: bool = False) -> None:
        """
        Parse a flat ``xspi.bin`` image.

        When *xspi_flash_map_file* is provided, walks its entries to determine
        partition offsets and sizes.  When omitted, the flash map is inferred
        from the binary boot table at offset 0x4000 inside the bootinfo
        partition (always the first 0x5000 bytes of the image).

        Partitions whose content is entirely 0xFF (erased) are skipped.

        For the **bootinfo** partition the boot partition table is always
        decoded from offset 0x4000 within the partition and printed.

        Parameters
        ----------
        xspi_flash_map_file : optional path to ``xspi.pt``; when *None* the
                              layout is inferred from the binary boot table.
        inp_json      : path to ``inp.json`` used to resolve PT-ID names.
                        When *None* all names are shown as raw PT-ID hex.
        parse_headers : if True, also decode and print the signed image header +
                        trailer for every non-bootinfo partition.
                        Pass False to show only the flash-map / bootinfo summary.
        """
        if not os.path.isfile(xspi_bin):
            Logger.error(f"XSPI image not found: {xspi_bin}")
            sys.exit(1)

        xspi_size = os.path.getsize(xspi_bin)

        # Build the flash map — either from xspi.pt or inferred from the binary.
        if xspi_flash_map_file and os.path.isfile(xspi_flash_map_file):
            flash_map = XspiFlashMap.parse(xspi_flash_map_file)
            if not flash_map:
                Logger.error(f"Flash map is empty or not found: {xspi_flash_map_file}")
                sys.exit(1)
            flash_map_source = xspi_flash_map_file
        else:
            if xspi_flash_map_file:
                Logger.info(f"xspi.pt not found ({xspi_flash_map_file}) — inferring layout from binary")
            else:
                Logger.info("No xspi.pt provided — inferring partition layout from binary boot table")
            flash_map = self._infer_flash_map_from_binary(xspi_bin, xspi_size)
            if not flash_map:
                Logger.error("Could not infer flash map from binary — is this a valid xspi.bin?")
                sys.exit(1)
            flash_map_source = "<inferred from binary>"

        # Parsing never needs signing tools — mcu_soc=None avoids TOOLS_DIR/SDK_DIR lookups
        sub_builder = SubImageBuilder(mcu_soc=None)
        tmp_dir = os.path.join(os.getcwd(), "out", "xspi_parse_tmp")
        os.makedirs(tmp_dir, exist_ok=True)

        # Resolve inp.json for PT-ID name resolution
        if inp_json and not os.path.isfile(inp_json):
            Logger.info(f"No inp.json found ({inp_json}) — will parse from binary boot table")
            inp_json = None
        pt_ids: dict = {}
        preboot_layout: List[Tuple[str, int, int]] = []
        bootinfo_part_name = "bootinfo"
        preboot_part_name  = "preboot"
        if inp_json:
            try:
                with open(inp_json, "r") as _f:
                    _cfg = json.load(_f)
                for entry in _cfg.get("boot_stage1_images", []):
                    name = entry.get("image_type")
                    pid  = entry.get("image_id")
                    if name and pid is not None:
                        pt_ids[name.lower()] = int(pid, 0) if isinstance(pid, str) else int(pid)
                for entry in _cfg.get("boot_stage2_images", []):
                    name = entry.get("image_name")
                    pid  = entry.get("image_id")
                    if name and pid is not None:
                        key = name.lower()
                        if key not in pt_ids:
                            pt_ids[key] = int(pid, 0) if isinstance(pid, str) else int(pid)
                        else:
                            pt_ids[f"fw_{key}"] = int(pid, 0) if isinstance(pid, str) else int(pid)
                preboot_layout = load_preboot_layout(inp_json, sdk_dir="")
                # Resolve bootinfo/preboot partition names from packing.xspi[0].partitions
                xspi_entries = _cfg.get("packing", {}).get("xspi", [])
                if xspi_entries:
                    for pt in xspi_entries[0].get("partitions", []):
                        ids = pt.get("image_id")
                        if ids is None:
                            bootinfo_part_name = pt.get("name", bootinfo_part_name)
                        elif isinstance(ids, list):
                            preboot_part_name = pt.get("name", preboot_part_name)
            except Exception as exc:
                Logger.warn(f"Could not load pt_ids/layout from {inp_json} - PT-ID names will show as unknown: {exc}")

        Logger.info(f"Parsing XSPI image: {xspi_bin} ({xspi_size:#x} bytes)")
        Logger.info(f"Flash map:          {flash_map_source}")
        Logger.info("")

        # --- FLASH_MAGIC (first 4 bytes of the image) -------------------------
        with open(xspi_bin, "rb") as _mf:
            _magic_raw = _mf.read(4)
        if len(_magic_raw) >= 4:
            magic_val = struct.unpack_from("<I", _magic_raw)[0]
            Logger.info(f"  FLASH_MAGIC @ 0x00000000 : "f"{magic_val:#010x}  ")
        else:
            Logger.warn("  Image too small to read FLASH_MAGIC")
        Logger.info("")

        # --- Flash map summary table -----------------------------------------
        HDR  = f"  {'#':<4} {'Partition':<20} {'Offset':<14} {'Size (hex)':<14} {'Size (KB)'}"
        SEP  = f"  {'-'*4} {'-'*20} {'-'*13} {'-'*13} {'-'*9}"
        Logger.info(SEP)
        Logger.info(HDR)
        Logger.info(SEP)
        acc = 0
        for idx, (part_name, part_size) in enumerate(flash_map):
            eff = part_size if part_size > 0 else xspi_size - acc
            Logger.info(f"  {idx:<4} {part_name:<20} {acc:#012x}   {eff:#012x}   {eff // KB_SIZE}")
            acc += eff
        Logger.info(SEP)
        Logger.info("")

        # --- Per-partition detail ---------------------------------------------
        flash_offset = 0
        with open(xspi_bin, "rb") as f:
            for part_name, part_size in flash_map:
                # Resolve size=0 as "remainder of image"
                effective_size = part_size if part_size > 0 else xspi_size - flash_offset

                Logger.info(f"{'='*60}")
                Logger.info(f"Partition : {part_name}  |  offset {flash_offset:#010x}  |  {effective_size // KB_SIZE} KB")

                f.seek(flash_offset)
                data = f.read(effective_size)

                # Skip erased (all-0xFF) regions
                if all(b == 0xFF for b in data):
                    Logger.info("Content   : <erased / empty>")
                    flash_offset += effective_size
                    continue

                # For bootinfo: decode the partition table at offset 0x4000
                if part_name == bootinfo_part_name:
                    self._print_bootinfo_table(data, flash_map, pt_ids, preboot_layout,
                                               preboot_part_name=preboot_part_name)
                    # bootinfo is not a signed image - skip header parsing
                    flash_offset += effective_size
                    continue

                # preboot is a special container: key stores (raw) + spk + apbl (signed).
                # Only spk and apbl carry a signed-image header; parse them individually.
                if part_name in (preboot_part_name, preboot_part_name + "_a"):
                    if preboot_layout:
                        preboot_pt_size = effective_size
                        Logger.info(f"  Preboot layout (from inp.json):")
                        Logger.info(f"  {'image_type':<14} {'image_id':<14} {'size':<16} {'Size (bytes)'}")
                        Logger.info(f"  {'-'*60}")
                        for comp_name, size, comp_sz, _sign in preboot_layout:
                            eff_sz = comp_sz if comp_sz > 0 else (preboot_pt_size - size)
                            pt_id  = pt_ids.get(comp_name.lower(), 0)
                            id_str = f"0x{pt_id:08X}" if pt_id else "N/A"
                            Logger.info(
                                f"  {comp_name:<14} {id_str:<14} 0x{size:06X}          {eff_sz}"
                            )
                        Logger.info(f"  {'-'*60}")
                    else:
                        Logger.info(f"  (preboot is a container image - pass --config_file to see layout)")
                    if parse_headers and preboot_layout:
                        Logger.info(f"  Parsing signed sub-images:")
                        self._parse_preboot_partition(data, sub_builder, tmp_dir, preboot_layout)
                    flash_offset += effective_size
                    continue

                # All other partitions: optionally decode the signed image header
                if parse_headers:
                    tmp_file = os.path.join(tmp_dir, f"{part_name}.bin")
                    with open(tmp_file, "wb") as tmp:
                        tmp.write(data)
                    try:
                        sub_builder.parse_binary_file(tmp_file)
                    except Exception as exc:
                        Logger.warn(f"  Could not parse {part_name} as signed subimage: {exc}")

                flash_offset += effective_size

        Logger.info(f"{'='*60}")
        Logger.info("XSPI parse complete.")

    # ------------------------------------------------------------------
    # Flash map inference from binary boot table
    # ------------------------------------------------------------------
    @staticmethod
    def _infer_flash_map_from_binary(xspi_bin: str,
                                     xspi_size: int) -> List[Tuple[str, int]]:
        """Reconstruct a flash map from the boot entry table at offset 0x4000.

        The bootinfo partition always starts at flash offset 0.  Its size is
        the lowest ``flash_offset`` seen in the boot table (i.e. the start of
        the first non-bootinfo partition).  Every distinct contiguous region
        referenced by the boot entries is collected; gaps between them are
        labelled ``unknown_<offset>``.

        Returns a list of ``(name, size_bytes)`` tuples in flash order,
        suitable as a drop-in replacement for :func:`XspiFlashMap.parse`.
        """
        BOOTINFO_BOOT_TABLE_OFF = 0x4000

        try:
            with open(xspi_bin, "rb") as f:
                # Read enough to cover the full boot table area (bootinfo ≤ 20 KB)
                header_data = f.read(BOOTINFO_SECURE_SPIBOOT_SIZE)
        except OSError as exc:
            Logger.error(f"_infer_flash_map_from_binary: cannot read {xspi_bin}: {exc}")
            return []

        if len(header_data) < BOOTINFO_BOOT_TABLE_OFF + BOOT_ENTRY_SIZE:
            Logger.warn("_infer_flash_map_from_binary: file too small to contain boot table")
            return []

        # Collect all unique (flash_offset, pt_size) pairs from the boot table.
        # Entry layout: [pt_entry_offset 4B][pt_id 4B][pt_size_KB 4B][flash_offset 4B]
        # pt_size is stored in KB units — multiply by KB_SIZE to get bytes.
        regions: dict = {}   # flash_offset -> size_bytes
        pos = BOOTINFO_BOOT_TABLE_OFF
        while pos + BOOT_ENTRY_SIZE <= len(header_data):
            raw = header_data[pos: pos + BOOT_ENTRY_SIZE]
            if raw == b'\x00' * BOOT_ENTRY_SIZE or raw == b'\xff' * BOOT_ENTRY_SIZE:
                break
            _pt_entry_off, _pt_id, pt_size_kb, flash_off = struct.unpack_from("<IIII", header_data, pos)
            pos += BOOT_ENTRY_SIZE
            if flash_off == 0 or flash_off == 0xFFFFFFFF:
                continue
            pt_size = pt_size_kb * KB_SIZE
            # Accumulate: if multiple entries share the same flash_off (preboot internals),
            # keep the maximum extent so the region covers all of them.
            if flash_off not in regions:
                regions[flash_off] = pt_size
            else:
                regions[flash_off] = max(regions[flash_off], pt_size)

        if not regions:
            Logger.warn("_infer_flash_map_from_binary: no valid boot entries found at 0x4000")
            return []

        # Sort by flash offset
        sorted_regions = sorted(regions.items())

        # Bootinfo: offset 0, size = first entry's flash_offset
        bootinfo_size = sorted_regions[0][0]
        flash_map: List[Tuple[str, int]] = [("bootinfo", bootinfo_size)]

        # Walk the collected regions, filling gaps as unknown
        cursor = bootinfo_size
        for i, (off, sz) in enumerate(sorted_regions):
            if off > cursor:
                gap = off - cursor
                flash_map.append((f"unknown_{cursor:#x}", gap))
            # Group entries that share the same flash offset into one partition.
            # Use the combined extent: from off to off+sz (or next region start).
            next_off = sorted_regions[i + 1][0] if i + 1 < len(sorted_regions) else xspi_size
            part_size = next_off - off
            # Label: if the region contains only one entry, call it by index;
            # the bootinfo table name lookup happens in _print_bootinfo_table.
            flash_map.append((f"partition_{i}", part_size))
            cursor = off + part_size

        # Fill remainder to end of image
        if cursor < xspi_size:
            flash_map.append(("remainder", xspi_size - cursor))

        Logger.debug("Inferred flash map:")
        acc = 0
        for name, sz in flash_map:
            Logger.debug(f"  0x{acc:08X}  {name}  ({sz // KB_SIZE} KB)")
            acc += sz

        return flash_map

    # ------------------------------------------------------------------
    # preboot container parser (used by run_parse_xspi)
    # ------------------------------------------------------------------
    @staticmethod
    def _parse_preboot_partition(data: bytes,
                                  sub_builder: "SubImageBuilder",
                                  tmp_dir: str,
                                  layout: Optional[List[Tuple[str, int, int, str, Optional[int]]]] = None) -> None:
        """
        Walk *data* (the raw preboot partition bytes) according to *layout*
        and parse each sub-component.

        *layout* is a list of ``(image_type, slot_0, size, sign, slot_1)`` tuples
        loaded from ``slot_0``/``preboot_size`` in inp.json.
        When *None* the preboot data cannot be decomposed and only the size
        is reported.

        - Key stores (K0_SYNA … K0_3RD) are raw blobs with *no* signed
          image header - they are reported with their name/size only.
        - ``spk`` and ``apbl`` carry a normal signed-image header and are
          extracted to a temp file then passed to ``parse_binary_file``.
        """
        if not layout:
            Logger.warn("  No preboot layout available - pass --config_file to see sub-image details")
            return
        total_size = len(data)

        for comp_name, slot_0, comp_size, sign, _slot_1 in layout:
            effective_size = comp_size if comp_size > 0 else (total_size - slot_0)
            if slot_0 + effective_size > total_size:
                Logger.warn(
                    f"  [{comp_name}] slot_0 0x{slot_0:06X} + "
                    f"size 0x{effective_size:06X} exceeds preboot data - skipping"
                )
                continue

            Logger.info("")
            Logger.info(
                f"  [{comp_name}]  slot_0: 0x{slot_0:06X}  "
                f"size: 0x{effective_size:06X}"
            )

            if sign == "none":
                Logger.info(f"    Type : raw key store blob (no signed header)")
                Logger.info(f"    Size : {effective_size} bytes")
                continue

            # presigned (SPK) or required (BL / m52bl) - parse the signed header
            chunk = data[slot_0: slot_0 + effective_size]
            tmp_file = os.path.join(tmp_dir, f"{comp_name}.subimg")
            with open(tmp_file, "wb") as tmp:
                tmp.write(chunk)
            Logger.info(f"    Parsing signed header for '{comp_name}':")
            try:
                sub_builder.parse_binary_file(tmp_file)
            except Exception as exc:
                Logger.warn(f"    Could not parse '{comp_name}' sub-image: {exc}")

    # ------------------------------------------------------------------
    # XSPI bootinfo partition table decoder
    # ------------------------------------------------------------------
    @staticmethod
    def _print_bootinfo_table(bootinfo_data: bytes,
                              flash_map: List[Tuple[str, int]],
                              pt_ids: dict,
                              preboot_layout: Optional[List[Tuple[str, int, int]]] = None,
                              preboot_part_name: str = "preboot") -> None:
        """
        Decode and print the boot partition table embedded in *bootinfo_data*.

        For preboot-internal components (key stores, SPK, BL/apbl) the entries
        are rendered from *preboot_layout* + *pt_ids* loaded from inp.json so
        that the correct image_type and image_id are always shown, regardless
        of what pt_id value the binary actually stores (which may be stale).

        For standalone firmware partitions the raw binary entries are decoded
        and resolved via the *pt_ids* reverse map.
        """
        FLASH_ATTR_FIELDS_BASE  = 0x74
        BP_IND_SPK_OFF_FIELD    = FLASH_ATTR_FIELDS_BASE + 0x00   # 0x74
        BP_IND_MCU_OFF_FIELD    = FLASH_ATTR_FIELDS_BASE + 0x04   # 0x78
        PT_MCU_PARTA_OFF_FIELD  = FLASH_ATTR_FIELDS_BASE + 0x08   # 0x7C
        PT_MCU_PARTB_OFF_FIELD  = FLASH_ATTR_FIELDS_BASE + 0x0C   # 0x80
        PT_TABLE_OFFSET         = 0x4000

        if len(bootinfo_data) < PT_TABLE_OFFSET + BOOT_PT_SIZE:
            Logger.warn("  bootinfo too small to contain partition table at 0x4000")
            return

        # Build id→name reverse map from pt_ids (all keys already lowercase)
        id_to_name = {v: k for k, v in pt_ids.items()}

        # --- flash_attr offset fields ------------------------------------------------
        Logger.info("")
        Logger.info(f"  Flash Attribute Offset Fields  (flash_attr copy 1 @ 0x0000)")
        Logger.info(f"  {'-'*72}")
        if len(bootinfo_data) >= PT_MCU_PARTB_OFF_FIELD + 4:
            bp_ind_spk = struct.unpack_from("<I", bootinfo_data, BP_IND_SPK_OFF_FIELD)[0]
            bp_ind_mcu = struct.unpack_from("<I", bootinfo_data, BP_IND_MCU_OFF_FIELD)[0]
            pt_parta   = struct.unpack_from("<I", bootinfo_data, PT_MCU_PARTA_OFF_FIELD)[0]
            pt_partb   = struct.unpack_from("<I", bootinfo_data, PT_MCU_PARTB_OFF_FIELD)[0]
            Logger.info(f"  0x{BP_IND_SPK_OFF_FIELD:04X}  Boot_partition_indicator_offset (SPK) : {bp_ind_spk:#010x}")
            Logger.info(f"  0x{BP_IND_MCU_OFF_FIELD:04X}  Boot_partition_indicator_offset (MCU) : {bp_ind_mcu:#010x}")
            Logger.info(f"  0x{PT_MCU_PARTA_OFF_FIELD:04X}  Partition_table_MCU_partA_offset      : {pt_parta:#010x}")
            Logger.info(f"  0x{PT_MCU_PARTB_OFF_FIELD:04X}  Partition_table_MCU_partB_offset      : {pt_partb:#010x}")
        else:
            Logger.warn("  flash_attr too small to decode offset fields at 0x74-0x80")
        Logger.info(f"  {'-'*72}")

        # --- Determine the flash base of the preboot partition -----------------------
        # Walk flash_map to find preboot's flash offset so we can compute
        # component flash addresses from intra-offsets.
        preboot_flash_base: Optional[int] = None
        acc = 0
        for p_name, p_size in flash_map:
            base = p_name[:-2] if p_name.endswith(("_a", "_b")) else p_name
            if base == preboot_part_name:
                preboot_flash_base = acc
                break
            acc += p_size

        # When the flash map was inferred from binary (partition names are generic
        # like "partition_N"), the name-based walk above will not find "preboot".
        # Fall back: use the flash_offset of the first preboot-internal boot entry
        # (K0_SYNA, image_id=0x1) as the preboot partition base.  Its intra-preboot
        # offset is always 0x0 (first component), so flash_offset == preboot base.
        if preboot_flash_base is None and preboot_layout:
            first_entry_offset = preboot_layout[0][1]  # intra-preboot offset of first component
            pos = PT_TABLE_OFFSET
            while pos + BOOT_ENTRY_SIZE <= len(bootinfo_data):
                raw = bootinfo_data[pos: pos + BOOT_ENTRY_SIZE]
                if raw == b'\x00' * BOOT_ENTRY_SIZE or raw == b'\xFF' * BOOT_ENTRY_SIZE:
                    break
                _pt_entry_off, _pt_id, _pt_size_kb, flash_off = struct.unpack_from("<IIII", bootinfo_data, pos)
                pos += BOOT_ENTRY_SIZE
                if flash_off != 0 and flash_off != 0xFFFFFFFF:
                    preboot_flash_base = flash_off - first_entry_offset
                    break

        # --- Boot Partition Table (from inp.json where possible) --------------------
        Logger.info("")
        Logger.info(f"  Boot Partition Table  (bootinfo @ 0x{PT_TABLE_OFFSET:04X})")
        Logger.info(f"  {'-'*72}")
        Logger.info(f"  {'image_type':<14} {'image_id':<14} {'Flash Offset':<16} {'Size (bytes)'}")
        Logger.info(f"  {'-'*72}")

        entry_count = 0

        if preboot_layout and preboot_flash_base is not None:
            # -- Preboot-internal components from inp.json (authoritative) -----------
            preboot_pt_size = next(
                (s for n, s in flash_map
                 if (n[:-2] if n.endswith(("_a", "_b")) else n) == preboot_part_name), 0
            )
            for comp_name, size, comp_size, _sign in preboot_layout:
                effective_size = comp_size if comp_size > 0 else (preboot_pt_size - size)
                comp_flash_off = preboot_flash_base + size
                pt_id = pt_ids.get(comp_name.lower(), 0)
                id_str = f"0x{pt_id:08X}" if pt_id else "0x????????"
                Logger.info(
                    f"  {comp_name:<14} {id_str:<14} {comp_flash_off:#010x}      "
                    f"{effective_size}"
                )
                entry_count += 1

            # -- Standalone firmware entries: read from binary, skip preboot-internal --
            # Compute the preboot partition size: prefer the flash_map entry; fall back
            # to computing it from the preboot_layout (last component offset + size).
            preboot_pt_size_fw = next(
                (s for n, s in flash_map
                 if (n[:-2] if n.endswith(("_a", "_b")) else n) == preboot_part_name), 0
            )
            if preboot_pt_size_fw == 0 and preboot_layout:
                last = preboot_layout[-1]
                preboot_pt_size_fw = last[1] + last[2]  # last offset + last size
            pos = PT_TABLE_OFFSET
            while pos + BOOT_ENTRY_SIZE <= len(bootinfo_data):
                raw = bootinfo_data[pos: pos + BOOT_ENTRY_SIZE]
                if raw == b'\x00' * BOOT_ENTRY_SIZE or raw == b'\xFF' * BOOT_ENTRY_SIZE:
                    break
                pt_entry_off, pt_id, pt_size_kb, flash_off = struct.unpack_from("<IIII", bootinfo_data, pos)
                pos += BOOT_ENTRY_SIZE
                if preboot_pt_size_fw > 0 and preboot_flash_base <= flash_off < preboot_flash_base + preboot_pt_size_fw:
                    continue
                name = id_to_name.get(pt_id, f"unknown(0x{pt_id:08X})")
                id_str = f"0x{pt_id:08X}"
                Logger.info(
                    f"  {name:<14} {id_str:<14} {flash_off:#010x}      "
                    f"{pt_size_kb * KB_SIZE}"
                )
                entry_count += 1
        else:
            # No inp.json available — read all entries directly from the binary table.
            # Every entry is shown as-is; PT-ID names resolved via id_to_name if possible.
            Logger.info(f"  (no inp.json — reading all entries from binary boot table)")
            pos = PT_TABLE_OFFSET
            while pos + BOOT_ENTRY_SIZE <= len(bootinfo_data):
                raw = bootinfo_data[pos: pos + BOOT_ENTRY_SIZE]
                if raw == b'\x00' * BOOT_ENTRY_SIZE or raw == b'\xFF' * BOOT_ENTRY_SIZE:
                    break
                pt_entry_off, pt_id, pt_size_kb, flash_off = struct.unpack_from("<IIII", bootinfo_data, pos)
                pos += BOOT_ENTRY_SIZE
                name = id_to_name.get(pt_id, f"0x{pt_id:08X}")
                id_str = f"0x{pt_id:08X}"
                Logger.info(
                    f"  {name:<14} {id_str:<14} {flash_off:#010x}      "
                    f"{pt_size_kb * KB_SIZE}"
                )
                entry_count += 1

        Logger.info(f"  {'-'*72}")
        Logger.info(f"  Total entries: {entry_count}")
        Logger.info("")

    # ------------------------------------------------------------------
    # Internal helpers
    # ------------------------------------------------------------------
    @staticmethod
    def _read_config_key(config_file: str, key: str, lower: bool = False) -> Optional[str]:
        if not os.path.isfile(config_file):
            Logger.error(f"{config_file} not found!")
            return None
        try:
            with open(config_file, 'r') as f:
                for line in f:
                    if line.startswith(f"{key}="):
                        value = line.split('=', 1)[1].strip().strip('"\'')
                        return value.lower() if lower else value
            Logger.error(f"Key '{key}' not found in {config_file}")
            return None
        except Exception as exc:
            Logger.error(f"Error reading {config_file}: {exc}")
            return None

# ---------------------------------------------------------------------------
# CLI entry point
# ---------------------------------------------------------------------------
def main() -> None:
    script_dir = os.path.dirname(os.path.abspath(__file__))

    parser = argparse.ArgumentParser(description="SYNA image generation tool")
    parser.add_argument("--debug",      action='store_true', help="Enable verbose debug output")
    parser.add_argument("--imagegen",    action='store_true', help="Generate image")
    parser.add_argument("--parse",       action='store_true', help="Parse a single signed sub-image binary")
    parser.add_argument("--parse_xspi",  action='store_true',
                        help="Parse a flat xspi.bin: infer layout from boot table or walk --xspi_map")
    parser.add_argument("--parse_gpt",   action='store_true',
                        help="Parse a gpt.bin file and dump the GPT header and partition table")
    parser.add_argument("--config_file", default=None,
                        help="Image configuration JSON (default: inp.json)")
    parser.add_argument("--boot_source", default=['all'], nargs='+',
                        choices=['emmc', 'xspi', 'usb', 'all'],
                        help="Boot source(s) to build: emmc, xspi, usb, all, or a combination "
                             "e.g. --boot_source emmc xspi usb  (default: all)")
    parser.add_argument("--gpt_pt",  default=None,
                        help="Path to GPT partition list file (eMMC only)")
    parser.add_argument("--xspi_map", default=None,
                        help="Path to XSPI flash-map file (XSPI only)")
    parser.add_argument("--xspi_flash_attr",  default=None,
                        help="Path to flash-attr binary "
                             "(default: <xspi_map_dir>/xspi/flash_attr/W25Q128JW-1BIT)")
    parser.add_argument("--xspi_total_size",  default="0x4000000",
                        help="Total XSPI flash size in bytes, hex or decimal (default: 0x4000000 = 64 MB)")
    parser.add_argument("--genx_tool",  default=None,
                        help="Path to the genx_img signing binary")
    parser.add_argument("file",               nargs='?',
                        help="Binary file to parse (for --parse) or xspi.bin path (for --parse_xspi)")
    args = parser.parse_args()
    Logger._debug_enabled = args.debug

    # --parse and --parse_xspi only need the provided files — no .config or env vars.
    if args.parse:
        if not args.file:
            Logger.error("--parse requires a file argument")
            sys.exit(1)
        SynaImgTool.parse_standalone(args.file, inp_json=args.config_file)
        return

    if args.parse_xspi:
        # Build a list of candidate directories to search for inp.json / xspi.pt:
        #   1. Directory of --config_file (highest priority)
        #   2. Directory of --xspi_map
        #   3. Each SOC subdirectory under the script directory (e.g. sl2610/)
        _search_dirs: list = []
        if args.config_file:
            _search_dirs.append(os.path.dirname(os.path.abspath(args.config_file)))
        if args.xspi_map:
            _search_dirs.append(os.path.dirname(os.path.abspath(args.xspi_map)))
        try:
            for _e in os.scandir(script_dir):
                if _e.is_dir() and os.path.isfile(os.path.join(_e.path, "inp.json")):
                    _search_dirs.append(_e.path)
        except OSError:
            pass

        # xspi_map: --xspi_map takes precedence; otherwise find xspi.pt in search dirs.
        xspi_map = args.xspi_map
        if not xspi_map:
            for _d in _search_dirs:
                _c = os.path.join(_d, "xspi.pt")
                if os.path.isfile(_c):
                    xspi_map = _c
                    break

        # inp.json: --config_file takes precedence; otherwise find inp.json in search dirs.
        inp_json = args.config_file if args.config_file else None
        # Resolve the XSPI output filename from packing.xspi[0].name in inp.json.
        xspi_out_name = "xspi.bin"  # fallback if inp.json is not provided
        if inp_json:
            try:
                with open(inp_json, "r") as _f:
                    _cfg = json.load(_f)
                _xspi_entries = _cfg.get("packing", {}).get("xspi", [])
                if _xspi_entries and _xspi_entries[0].get("name"):
                    xspi_out_name = _xspi_entries[0]["name"]
            except Exception:
                pass
        # Determine xspi_bin path:
        #   1. Explicit positional arg → use as-is (user knows what they want).
        #   2. No arg → default to <cwd>/out/image/XSPIimg/<xspi_out_name>.
        if args.file:
            xspi_bin = args.file
            # If the explicit path doesn't exist, try replacing its basename with
            # the name from inp.json (handles stale 'xspi.bin' in the command).
            if not os.path.isfile(xspi_bin):
                Logger.error(f"'{xspi_bin}' not found")
                sys.exit(1)
        else:
            xspi_bin = os.path.join("out", "image", "XSPIimg", xspi_out_name)
        # dummy SynaImgTool-free call via the static path
        SynaImgTool.parse_xspi_standalone(
            xspi_bin            = xspi_bin,
            xspi_flash_map_file = xspi_map,
            inp_json            = inp_json,
            parse_headers       = False,
        )
        return

    if args.parse_gpt:
        gpt_bin_path = args.file
        if not gpt_bin_path:
            # Default: look for gpt.bin in the standard eMMC output directory
            gpt_bin_path = os.path.join("out", "image", "eMMCimg", "gpt.bin")
        GptBuilder.parse_gpt_bin(gpt_bin_path)
        return

    # --imagegen needs the SOC identity from .config and signing env vars.
    tool = SynaImgTool(config_file=".config")
    gpt_part_file   = args.gpt_pt or os.path.join(script_dir, tool.mcu_soc, "emmc.pt")
    input_json_file = args.config_file or os.path.join(script_dir, tool.mcu_soc, "inp.json")
    xspi_map        = args.xspi_map or os.path.join(script_dir, tool.mcu_soc, "xspi.pt")
    xspi_flash_attr = args.xspi_flash_attr or os.path.join(os.path.dirname(xspi_map), "xspi", "flash_attr", "W25Q128JW-1BIT")
    xspi_total_size = int(args.xspi_total_size, 0)

    if args.imagegen:
        tool.run_imagegen(
            input_json_file      = input_json_file,
            boot_sources         = args.boot_source,
            gpt_part_file        = gpt_part_file,
            xspi_flash_map_file  = xspi_map,
            xspi_flash_attr_file = xspi_flash_attr,
            xspi_total_size      = xspi_total_size,
            genx_tool            = args.genx_tool,
        )

    if not args.imagegen:
        parser.print_help()

if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
    except Exception as exc:
        Logger.error(str(exc))
