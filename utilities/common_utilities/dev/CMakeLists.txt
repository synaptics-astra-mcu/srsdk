# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - common - dev - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/hal_common.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/common_utilities/dev>
)
