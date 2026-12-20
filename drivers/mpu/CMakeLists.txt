# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - mpu - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/mpu.c
    ${CMAKE_CURRENT_LIST_DIR}/mpu_table.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/mpu>
)
