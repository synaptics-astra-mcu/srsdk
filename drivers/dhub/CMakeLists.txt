# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - dhub - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/hal_dhub.c
    ${CMAKE_CURRENT_LIST_DIR}/dhub_drv.c
    ${CMAKE_CURRENT_LIST_DIR}/dhub_config.c
)

add_subdirectory(osal)
add_subdirectory(util)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/dhub>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/drivers/dhub/include>
)
