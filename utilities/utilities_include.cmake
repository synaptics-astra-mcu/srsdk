# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if (CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER" OR CONFIG_BUILD_CATEGORY STREQUAL "DOWNLOADER")
    message(STATUS "Including utility headers for ${CONFIG_BUILD_CATEGORY} build")
    target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/nvm>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/logger>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/fw_update>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/image_parser>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/nand_randomizer>
            $<INSTALL_INTERFACE:include/utilities/nvm>
            $<INSTALL_INTERFACE:include/utilities/logger>
            $<INSTALL_INTERFACE:include/utilities/fw_update>
            $<INSTALL_INTERFACE:include/utilities/image_parser>
            $<INSTALL_INTERFACE:include/utilities/nand_randomizer>

    )
endif()
