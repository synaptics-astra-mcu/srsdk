# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - image_proc - CMakeLists.txt


add_subdirectory(bcm)
add_subdirectory(csi_device)
add_subdirectory(csihost)
add_subdirectory(demo_task)
add_subdirectory(dhub)
add_subdirectory(osal)
add_subdirectory(pipe)
add_subdirectory(source)
add_subdirectory(util)

target_include_directories(sdk_includes INTERFACE
$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/fw_include>
$<INSTALL_INTERFACE:include/drivers/image_proc>
$<INSTALL_INTERFACE:include/drivers/image_proc/include>
$<INSTALL_INTERFACE:include/drivers/image_proc/fw_include>
)
