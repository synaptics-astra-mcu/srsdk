# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - image_proc - dhub - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/imgproc_dhub_intr.c
    ${CMAKE_CURRENT_LIST_DIR}/imgproc_dhub_drv.c
    ${CMAKE_CURRENT_LIST_DIR}/imgproc_api_dhub_config.c
    ${CMAKE_CURRENT_LIST_DIR}/hal_dhub.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/image_proc/dhub>
)
