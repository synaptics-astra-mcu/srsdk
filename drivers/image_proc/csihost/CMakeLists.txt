# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - image_proc - csihost - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_wrap.c
    ${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_gen3.c
    ${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_csi2.c
    ${CMAKE_CURRENT_LIST_DIR}/source/dw_mipi_wrapper.c
    ${CMAKE_CURRENT_LIST_DIR}/source/dw_mipi_csi.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/drivers/image_proc/csihost>
    $<INSTALL_INTERFACE:include/drivers/image_proc/csihost/include>
)
