# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK thrid_party - FATFS - CMakeLists.txt

target_sources(third_party PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/ff.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/third_party/fatfs>
)