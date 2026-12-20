# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SR110 - CM55 - CMakeLists.txt

target_sources(soc PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/source/system_sr110_cm55.c
    ${CMAKE_CURRENT_LIST_DIR}/source/startup_sr110_cm55.c
    ${CMAKE_CURRENT_LIST_DIR}/source/syna_system_init.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/soc>
    $<INSTALL_INTERFACE:include/soc/SR110/cm55/include>
)

install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/config
    DESTINATION .
    FILES_MATCHING
    PATTERN "*.ld"
    PATTERN "*.sct"
)
