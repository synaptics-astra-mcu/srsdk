# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SR110 - CMakeLists.txt

add_subdirectory(cm55)
add_subdirectory(common)

if(DEFINED CONFIG_USE_CUSTOM_FREERTOS_CONFIG AND CONFIG_USE_CUSTOM_FREERTOS_CONFIG)
    message(STATUS "Using custom FreeRTOSConfig from application; skipping SDK FreeRTOS config includes for SR110")
else()
    message(STATUS "Using SDK-provided FreeRTOSConfig for SR110")
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config/${CONFIG_FREERTOS_VERSION}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config>
        $<INSTALL_INTERFACE:include/soc/SR110/config/${CONFIG_FREERTOS_VERSION}>
        $<INSTALL_INTERFACE:include/soc/SR110/config>
    )
endif()
