# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SL2610 - CM52 - CMakeLists.txt

target_sources(soc PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/source/startup_sl2610_hw_platform.c
    ${CMAKE_CURRENT_LIST_DIR}/source/system_sl2610_hw_platform.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/soc>
    $<INSTALL_INTERFACE:include/soc/SL2610/cm52/include>
)

install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/config
    DESTINATION .
    FILES_MATCHING
    PATTERN "*.ld"
    PATTERN "*.sct"
)
