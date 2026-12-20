# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - SR110_BOOTLOADER - Drivers - i3c - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/dev_i3cs.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
