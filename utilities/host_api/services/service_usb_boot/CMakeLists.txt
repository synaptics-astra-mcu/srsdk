# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - host_api - service_usb_boot - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_usb_boot_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_usb_boot.c
    ${CMAKE_CURRENT_LIST_DIR}/service_usb_verify.c
    ${CMAKE_CURRENT_LIST_DIR}/sparse.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/host_api/services/service_usb_boot>
)
