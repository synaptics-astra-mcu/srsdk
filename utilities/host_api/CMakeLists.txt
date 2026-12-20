# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - host_api - CMakeLists.txt

add_subdirectory(services)

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/host_api.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/host_api>
)
