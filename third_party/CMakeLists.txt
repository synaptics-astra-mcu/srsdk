# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK third_party - CMakeLists.txt

# ------------------------------------------------------------------------------
# Gate third_party module for HiFi cores based on selected components
# ------------------------------------------------------------------------------
set(_THIRD_PARTY_ENABLED FALSE)

if(DEFINED CONFIG_CMSIS_ENABLED AND CONFIG_CMSIS_ENABLED)
	set(_THIRD_PARTY_ENABLED TRUE)
elseif(DEFINED CONFIG_CMSIS_FREERTOS_ENABLED AND CONFIG_CMSIS_FREERTOS_ENABLED)
	set(_THIRD_PARTY_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_FATFS_ENABLED AND CONFIG_MODULE_FATFS_ENABLED)
	set(_THIRD_PARTY_ENABLED TRUE)
elseif(DEFINED CONFIG_RPMSG_ENABLED AND CONFIG_RPMSG_ENABLED)
    set(_THIRD_PARTY_ENABLED TRUE)
elseif(DEFINED CONFIG_SECLIB_ENABLED AND CONFIG_SECLIB_ENABLED)
	set(_THIRD_PARTY_ENABLED TRUE)
endif()

if(NOT _THIRD_PARTY_ENABLED)
	message(STATUS "Skipping third_party directory for HiFi cores (baremetal); all three modules are disabled")
	return()
endif()

message(STATUS "Including third_party module (at least one of CMSIS, CMSIS_FREERTOS, FATFS, RPMSG enabled)")

# Always create third_party library (allow empty)
add_library(third_party STATIC "")
add_library(syna::third_party ALIAS third_party)

set_target_properties(third_party PROPERTIES
    OUTPUT_NAME "third_party"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(third_party PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(third_party PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(third_party PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

target_include_directories(third_party PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/third_party>
)

include(third_party_include.cmake)

# ------ Third-party component auto-discovery ------
file(GLOB third_party_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(third_party_dir ${third_party_dirs})

    if(NOT IS_DIRECTORY "${third_party_dir}")
        continue()
    endif()

    get_filename_component(component_name "${third_party_dir}" NAME)

    # Skip CMake build directories
    if(component_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)
    string(REPLACE "-" "_" COMPONENT_UC "${COMPONENT_UC}")

    set(CONFIG_VAR "CONFIG_${COMPONENT_UC}_ENABLED")

    # --- Check if component is enabled via Kconfig ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping third_party component: ${component_name} (CONFIG_${COMPONENT_UC}_ENABLED=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${third_party_dir}/CMakeLists.txt")
        add_subdirectory("${third_party_dir}")
        message(STATUS "Including third_party component: ${component_name}")
    endif()

endforeach()

target_link_libraries(third_party PUBLIC sdk_includes)

# Add stub only if no real source files were added
get_target_property(collected_sources third_party SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

if(NOT real_sources)
    target_sources(third_party PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/third_party_stub.c
    )
endif()

# ---- Export + Install ----
install(TARGETS third_party
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

# Install only headers/kconfig for enabled third_party components
foreach(third_party_dir ${third_party_dirs})

    if(NOT IS_DIRECTORY "${third_party_dir}")
        continue()
    endif()

    get_filename_component(component_name "${third_party_dir}" NAME)

    if(component_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)
    string(REPLACE "-" "_" COMPONENT_UC "${COMPONENT_UC}")
    set(CONFIG_VAR "CONFIG_${COMPONENT_UC}_ENABLED")

    if(DEFINED ${CONFIG_VAR} AND ${CONFIG_VAR})
        message(STATUS "Installing headers for third_party component: ${component_name}")
        install(DIRECTORY
            ${third_party_dir}/
            DESTINATION include/third_party/${component_name}
            FILES_MATCHING
            PATTERN "*.h"
            PATTERN "*.hpp"
            PATTERN "kconfig"
            PATTERN "Kconfig"
        )
    else()
        message(STATUS "Skipping headers for disabled third_party component: ${component_name}")
    endif()
endforeach()
