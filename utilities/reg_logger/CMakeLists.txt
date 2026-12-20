# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - reg_logger - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/reg_logger.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/reg_logger>
)
