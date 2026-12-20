# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SL2610 - CA52 - CMakeLists.txt
target_sources(soc PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/asoc_gpio.c
    ${CMAKE_CURRENT_LIST_DIR}/asoc_pinmux.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/soc/SL2610/ca55>
    $<INSTALL_INTERFACE:include/soc/SL2610/ca55/include>
)