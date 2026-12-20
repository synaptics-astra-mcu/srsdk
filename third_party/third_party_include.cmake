# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if (CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER" OR CONFIG_BUILD_CATEGORY STREQUAL "DOWNLOADER")
        message(STATUS "Including third_party headers for ${CONFIG_BUILD_CATEGORY} build")
        if(CONFIG_FREERTOS_OS_ENABLED)
                target_include_directories(sdk_includes INTERFACE
                        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/source/include>
                        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/rtos2>
                        $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/source/include>
                        $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/rtos2>
                )
else()
               target_include_directories(sdk_includes INTERFACE
                                $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/cmsis-freertos/11.1.0/source/include>
                                $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/cmsis-freertos/11.1.0/rtos2>
                                $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/11.1.0/source/include>
                                $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/11.1.0/rtos2>
                        )
        endif()
endif()