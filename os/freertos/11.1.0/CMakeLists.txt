# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK FreeRTOS - 11.1.0 - CMakeLists.txt

target_sources(os PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/portable/GCC/ARM_CM55_NTZ/non_secure/portasm.c
    ${CMAKE_CURRENT_LIST_DIR}/portable/GCC/ARM_CM55_NTZ/non_secure/port.c
    ${CMAKE_CURRENT_LIST_DIR}/portable/Common/mpu_wrappers.c
    ${CMAKE_CURRENT_LIST_DIR}/portable/Common/mpu_wrappers_v2.c
)

# Conditionally include heap implementation
if(CONFIG_RTOS_FreeRTOS_HEAP_5)
    message(STATUS "Using FreeRTOS heap_5")
    target_sources(os PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/portable/MemMang/heap_5.c
    )
elseif(CONFIG_RTOS_FreeRTOS_HEAP_4)
    message(STATUS "Using FreeRTOS heap_4")
    target_sources(os PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/portable/MemMang/heap_4.c
    )
else()
    message(WARNING "No FreeRTOS heap implementation selected.")
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/portable/GCC/ARM_CM55_NTZ/non_secure>
    $<INSTALL_INTERFACE:include/os/freertos/${CONFIG_FREERTOS_VERSION}/portable/GCC/ARM_CM55_NTZ/non_secure>
)
