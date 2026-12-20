# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - image_parser - CMakeLists.txt

if (CONFIG_MODULE_EMMC_ENABLED OR CONFIG_MODULE_SDIO_ENABLED)
    target_sources(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/gpt_parser.c
        ${CMAKE_CURRENT_LIST_DIR}/gpt_blockdev_emmc.c
        ${CMAKE_CURRENT_LIST_DIR}/gpt_blockdev_sdio.c
    )
endif()
target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/image_parser.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/image_parser>
)
