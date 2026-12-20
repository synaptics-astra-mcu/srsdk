# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - sys_event - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/default_event_loop.c
    ${CMAKE_CURRENT_LIST_DIR}/sys_event.c
    ${CMAKE_CURRENT_LIST_DIR}/sys_event_private.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/sys_event>
)
