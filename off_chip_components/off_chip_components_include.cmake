# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if (CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER" OR CONFIG_BUILD_CATEGORY STREQUAL "DOWNLOADER")
    message(STATUS "Including off_chip_components headers for ${CONFIG_BUILD_CATEGORY} build")
    target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/common>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/h63>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/k251>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/k351>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/ov02c10>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_sensor/ov5647>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/xspi_flash>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/common>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/h63>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/k251>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/k351>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/ov02c10>
            $<INSTALL_INTERFACE:include/off_chip_components/image_sensor/ov5647>
            $<INSTALL_INTERFACE:include/off_chip_components/xspi_flash>
    )
endif()
