# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - io_expander - tca6416a - CMakeLists.txt

if(CONFIG_MODULE_TCA6416A_ENABLED)
    target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/tca6416a.c
    )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/off_chip_components/io_expander/tca6416a>
    )
endif()
