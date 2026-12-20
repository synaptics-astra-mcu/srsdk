# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK third_party - CMSIS-freertos - CMakeLists.txt

add_subdirectory(${CONFIG_FREERTOS_VERSION})

target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/${CONFIG_FREERTOS_VERSION}/rtos2>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/${CONFIG_FREERTOS_VERSION}/source/include>
        $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/rtos2>
        $<INSTALL_INTERFACE:include/third_party/cmsis-freertos/${CONFIG_FREERTOS_VERSION}/source/include>
)
