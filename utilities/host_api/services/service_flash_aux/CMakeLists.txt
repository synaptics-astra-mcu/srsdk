# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - host_api - service_flash_aux - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_flash_aux.c
    ${CMAKE_CURRENT_LIST_DIR}/service_flash_aux_opcodes.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/host_api/services/service_flash_aux>
)
