# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/rom_lib.s
    ${CMAKE_CURRENT_LIST_DIR}/seclib_hal.c
)

install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/lib/
    DESTINATION prebuilt/seclib/libs
    FILES_MATCHING
    PATTERN "*.a"
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/inc>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/inc/seclib>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/inc/psa>
    $<INSTALL_INTERFACE:include/drivers/crypto/seclib/inc>
    $<INSTALL_INTERFACE:include/drivers/crypto/seclib/inc/seclib>
    $<INSTALL_INTERFACE:include/drivers/crypto/seclib/inc/psa>
)