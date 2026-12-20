# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - hw_sem - CMakeLists.txt

target_sources(drivers PRIVATE
${CMAKE_CURRENT_LIST_DIR}/hw_sem.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/hw_sem>
)
