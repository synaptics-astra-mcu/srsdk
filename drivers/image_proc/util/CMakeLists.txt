# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - image_proc - util - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/shm/source/imgproc_shm.c
    ${CMAKE_CURRENT_LIST_DIR}/rqstq/source/imgproc_rqstq.c
    ${CMAKE_CURRENT_LIST_DIR}/framemgmt/source/imgproc_frmq.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/shm/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/framemgmt/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/rqstq/include>
    $<INSTALL_INTERFACE:include/drivers/image_proc/util>
    $<INSTALL_INTERFACE:include/drivers/image_proc/util/include>
    $<INSTALL_INTERFACE:include/drivers/image_proc/util/shm/include>
    $<INSTALL_INTERFACE:include/drivers/image_proc/util/framemgmt/include>
    $<INSTALL_INTERFACE:include/drivers/image_proc/util/rqstq/include>
)
