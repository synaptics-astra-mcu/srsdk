# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

add_subdirectory(ca55)
add_subdirectory(cm52)
add_subdirectory(common)

# target_include_directories(${TARGET} PUBLIC
# ${CMAKE_CURRENT_LIST_DIR}/ca55/include
# )

if(DEFINED CONFIG_USE_CUSTOM_FREERTOS_CONFIG AND CONFIG_USE_CUSTOM_FREERTOS_CONFIG)
    message(STATUS "Using custom FreeRTOSConfig from application; skipping SDK FreeRTOS config includes for SL2610")
else()
    message(STATUS "Using SDK-provided FreeRTOSConfig for SL2610")
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config/${CONFIG_FREERTOS_VERSION}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config>
        $<INSTALL_INTERFACE:include/soc/SL2610/config/${CONFIG_FREERTOS_VERSION}>
        $<INSTALL_INTERFACE:include/soc/SL2610/config>
    )
endif()
