# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - io_expander - CMakeLists.txt

add_subdirectory(fxl6408)
add_subdirectory(pi4ioe5v6416)
add_subdirectory(tca9534)
add_subdirectory(tca6416a)

target_sources(off_chip_components PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/io_expander.c
    ${CMAKE_CURRENT_LIST_DIR}/io_expander_helper.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/off_chip_components/io_expander>
)
