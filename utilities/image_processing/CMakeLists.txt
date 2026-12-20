# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - image_processing - CMakeLists.txt

    add_subdirectory(post_process)
    add_subdirectory(pre_process)

if(CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER" OR CONFIG_BUILD_CATEGORY STREQUAL "DOWNLOADER")
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/pre_process>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/post_process>
        $<INSTALL_INTERFACE:include/utilities/image_processing/pre_process>
        $<INSTALL_INTERFACE:include/utilities/image_processing/post_process>
    )
endif()
