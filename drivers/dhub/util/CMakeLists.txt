# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - dhub - util - CMakeLists.txt

# target_sources(drivers PRIVATE
#     ${CMAKE_CURRENT_LIST_DIR}/shm/source/dhub_shm.c
#     ${CMAKE_CURRENT_LIST_DIR}/rqstq/source/dhub_rqstq.c
#     ${CMAKE_CURRENT_LIST_DIR}/framemgmt/source/dhub_frmq.c
# )

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/shm/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/framemgmt/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/rqstq/include>
    $<INSTALL_INTERFACE:include/drivers/dhub/util>
    $<INSTALL_INTERFACE:include/drivers/dhub/util/include>
    $<INSTALL_INTERFACE:include/drivers/dhub/util/shm/include>
    $<INSTALL_INTERFACE:include/drivers/dhub/util/framemgmt/include>
    $<INSTALL_INTERFACE:include/drivers/dhub/util/rqstq/include>
)
