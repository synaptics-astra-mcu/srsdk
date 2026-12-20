# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - CMakeLists.txt

if(NOT CONFIG_BUILD_TYPE STREQUAL "bootloader")
# Always create soc library (allow empty)
add_library(soc STATIC)
add_library(syna::soc ALIAS soc)

set_target_properties(soc PROPERTIES
    OUTPUT_NAME "soc"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(soc PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(soc PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(soc PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/soc>
)

if(DEFINED CONFIG_PROJECT_UPPER)
    set(selected_soc "${CONFIG_PROJECT_UPPER}")
else()
    string(TOUPPER "${CONFIG_PROJECT}" selected_soc)
endif()

set(selected_soc_dir "${CMAKE_CURRENT_LIST_DIR}/${selected_soc}")
if(EXISTS "${selected_soc_dir}/CMakeLists.txt")
    add_subdirectory("${selected_soc_dir}")
    message(STATUS "Including selected SOC component: ${selected_soc}")
else()
    message(FATAL_ERROR "Selected SOC component directory not found: ${selected_soc_dir}")
endif()

target_link_libraries(soc PUBLIC sdk_includes)

# -------------------------------
# Export + Install
# -------------------------------
install(TARGETS soc
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

# Install SOC common headers from soc/ root
install(FILES
    ${CMAKE_CURRENT_LIST_DIR}/syna_device.h
    ${CMAKE_CURRENT_LIST_DIR}/syna_version.h
    DESTINATION include/soc
)

# Install only headers for selected SOC
if(IS_DIRECTORY "${selected_soc_dir}")
    message(STATUS "Installing headers for selected SOC component: ${selected_soc}")
    install(DIRECTORY
        ${selected_soc_dir}/
        DESTINATION include/soc/${selected_soc}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
        PATTERN "kconfig"
    )
endif()
endif()
