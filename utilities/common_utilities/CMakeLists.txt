# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - common - CMakeLists.txt

file(GLOB component_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(component_dir ${component_dirs})

    if(NOT IS_DIRECTORY "${component_dir}")
        continue()
    endif()

    get_filename_component(component_name "${component_dir}" NAME)

    if(component_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)

    set(CONFIG_VAR "CONFIG_SERVICE_${COMPONENT_UC}_ENABLED")

    # --- Directly evaluate CONFIG_<NAME> ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping common utility: ${component_name} (CONFIG_SERVICE_${COMPONENT_UC}_ENABLED=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${component_dir}/CMakeLists.txt")
        add_subdirectory("${component_dir}")
        message(STATUS "Including commmon utility: ${component_name}")
    endif()

endforeach()

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/sys_override.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/api>
    $<INSTALL_INTERFACE:include/utilities/common_utilities>
    $<INSTALL_INTERFACE:include/utilities/common_utilities/api>
)
