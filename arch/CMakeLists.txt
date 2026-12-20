# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK Architecture - CMakeLists.txt
# Top-level CMake for architecture-specific implementations
# Architecture selection is based on Kconfig settings

# Static library that holds arch-specific implementations (e.g., arch_pwr.c)
# and exposes the common arch/include/ directory to all consumers.
add_library(arch STATIC "")
add_library(syna::arch ALIAS arch)

set_target_properties(arch PROPERTIES
    OUTPUT_NAME "arch"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(arch PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(arch PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(arch PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/arch>
)

install(TARGETS arch
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
)

# Install the common arch header
install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/include/
    DESTINATION include/arch
    FILES_MATCHING
    PATTERN "*.h"
)

# ------ Architecture component auto-discovery ------
file(GLOB arch_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(arch_dir ${arch_dirs})

    if(NOT IS_DIRECTORY "${arch_dir}")
        continue()
    endif()

    get_filename_component(component_name "${arch_dir}" NAME)

    # Skip non-architecture directories
    if(component_name MATCHES "^(CMakeFiles|build|out|include)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)
    string(REPLACE "-" "_" COMPONENT_UC "${COMPONENT_UC}")

    set(CONFIG_VAR "CONFIG_ENABLE_ARCH_${COMPONENT_UC}")

    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping arch component: ${component_name} (${CONFIG_VAR}=OFF)")
        continue()
    endif()

    if(EXISTS "${arch_dir}/CMakeLists.txt")
        add_subdirectory("${arch_dir}")
        message(STATUS "Including arch component: ${component_name}")
    endif()

endforeach()

target_link_libraries(arch PUBLIC sdk_includes)
