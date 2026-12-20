# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - profiler - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_profiler.c
    ${CMAKE_CURRENT_LIST_DIR}/timer_mps3.c
    ${CMAKE_CURRENT_LIST_DIR}/Profiler.cc
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/profiler>
)
