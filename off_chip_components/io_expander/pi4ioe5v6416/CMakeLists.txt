# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - io_expander - pi4ioe5v6416 - CMakeLists.txt

if(CONFIG_MODULE_PI4IOE5V6416_ENABLED)
        target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/pi4ioe5v6416.c
        )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/off_chip_components/io_expander/pi4ioe5v6416>
    )
endif()
