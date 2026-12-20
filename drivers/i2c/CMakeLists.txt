# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Common Drivers - I2C - CMakeLists.txt

target_sources(drivers PRIVATE
${CMAKE_CURRENT_LIST_DIR}/i2c.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/i2c>
)
