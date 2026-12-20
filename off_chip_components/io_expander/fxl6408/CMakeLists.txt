# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - io_expander - fxl6408 - CMakeLists.txt

if(CONFIG_MODULE_FXL6408_ENABLED)
    target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/fxl6408.c
    )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/off_chip_components/io_expander/fxl6408>
    )
endif()
