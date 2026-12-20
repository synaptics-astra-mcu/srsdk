# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Off-Chip-Components - image_sensor - k251 - CMakeLists.txt

target_sources(off_chip_components PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/k251_def_cfg.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/k251>
)
