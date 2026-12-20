# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK OS - CMakeLists.txt

# ------------------------------------------------------------------------------
# Skip building FreeRTOS for HiFi5/HiFi1 cores if none of the selected modules are enabled
# ------------------------------------------------------------------------------
set(_FREERTOS_ENABLED FALSE)

if(DEFINED CONFIG_FREERTOS_OS_ENABLED AND CONFIG_FREERTOS_OS_ENABLED)
    set(_FREERTOS_ENABLED TRUE)
elseif(DEFINED CONFIG_RTOS_FreeRTOS_HEAP_5 AND CONFIG_RTOS_FreeRTOS_HEAP_5)
    set(_FREERTOS_ENABLED TRUE)
elseif(DEFINED CONFIG_RTOS_FreeRTOS_HEAP_4 AND CONFIG_RTOS_FreeRTOS_HEAP_4)
    set(_FREERTOS_ENABLED TRUE)
endif()

message(STATUS "Including FreeRTOS module (at least one of the selected FreeRTOS configs enabled)")

add_library(os STATIC)
add_library(syna::os ALIAS os)

set_target_properties(os PROPERTIES
    OUTPUT_NAME "os"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(os PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(os PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(os PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

if(CONFIG_FREERTOS_OS_ENABLED)
    message(STATUS "FreeRTOS support enabled.")
    add_subdirectory(freertos/${CONFIG_FREERTOS_VERSION})
else()
    target_sources(os PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/freertos_stub.c
    )
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/freertos/11.1.0/portable/GCC/ARM_CM55_NTZ/non_secure>
        $<INSTALL_INTERFACE:include/os/freertos/11.1.0/portable/GCC/ARM_CM55_NTZ/non_secure>
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/os>
)

# Link against the namespaced include lib
target_link_libraries(os PUBLIC sdk_includes)

# -------------------------------
# Export + Install
# -------------------------------
install(TARGETS os
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

# Install top-level OS headers (if any)
file(GLOB os_root_headers
    "${CMAKE_CURRENT_LIST_DIR}/*.h"
    "${CMAKE_CURRENT_LIST_DIR}/*.hpp"
)
if(os_root_headers)
    install(FILES ${os_root_headers}
        DESTINATION include/os
    )
endif()

# Install only the FreeRTOS headers for the active version
if(DEFINED CONFIG_FREERTOS_OS_ENABLED AND CONFIG_FREERTOS_OS_ENABLED)
    set(_freertos_install_version "${CONFIG_FREERTOS_VERSION}")
else()
    # Keep stub/include behavior aligned with the non-FreeRTOS path above.
    set(_freertos_install_version "11.1.0")
endif()

set(_freertos_install_dir "${CMAKE_CURRENT_LIST_DIR}/freertos/${_freertos_install_version}")
if(IS_DIRECTORY "${_freertos_install_dir}")
    message(STATUS "Installing OS headers for FreeRTOS version: ${_freertos_install_version}")
    install(DIRECTORY
        ${_freertos_install_dir}/
        DESTINATION include/os/freertos/${_freertos_install_version}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
        PATTERN "kconfig"
        PATTERN "Kconfig"
    )
else()
    message(FATAL_ERROR "FreeRTOS install directory not found: ${_freertos_install_dir}")
endif()
