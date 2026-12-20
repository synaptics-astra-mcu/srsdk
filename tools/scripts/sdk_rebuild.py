#!/usr/bin/env python3

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0


import sys
import os

def extract_relevant_lines(path):
    """
    Read file1 and:
    - Return a set of valid config lines
    """
    lines = set()

    with open(path, 'r', encoding='utf-8') as f:
        for raw_line in f:
            line = raw_line.strip()

            # Ignore blank lines
            if not line:
                continue

            # Ignore commented lines
            if line.startswith("/*") or line.startswith("//"):
                continue

            if line.startswith("#define CONFIG_APP"):
                continue

            lines.add(line)

    return lines

def main():
    if len(sys.argv) != 3:
        print("Usage: python compare_files.py <relative_file> <absolute_file>")
        sys.exit(0)

    file1 = os.path.abspath(sys.argv[1])
    file2 = os.path.abspath(sys.argv[2])

    if not os.path.isfile(file1):
        print(f"Error: File not found: {file1}")
        sys.exit(0)

    if not os.path.isfile(file2):
        print(f"Error: File not found: {file2}")
        sys.exit(0)

    lines1 = extract_relevant_lines(file1)
    lines2 = extract_relevant_lines(file2)

    missing_lines = lines1 - lines2

    if not missing_lines:
        # All required lines are present
        sys.exit(1)
    else:
        print("Missing configs in default package defconfig:\n")
        for line in sorted(missing_lines):
            print(line)
        print("\nBuilding SDK again...\n")
        sys.exit(0)


if __name__ == "__main__":
    main()
 