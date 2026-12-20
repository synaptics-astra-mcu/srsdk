# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK third_party - CMSIS - CMakeLists.txt

# Public include directories for CMSIS
target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/core/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/driver/include>
    $<INSTALL_INTERFACE:include/third_party/cmsis/core/include>
    $<INSTALL_INTERFACE:include/third_party/cmsis/driver/include>
)

file(GLOB third_party_cmsis_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(third_party_cmsis_dir ${third_party_cmsis_dirs})

    if(NOT IS_DIRECTORY "${third_party_cmsis_dir}")
        continue()
    endif()

    get_filename_component(component_name "${third_party_cmsis_dir}" NAME)

    # Skip CMake build directories
    if(component_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)
    string(REPLACE "-" "_" COMPONENT_UC "${COMPONENT_UC}")

    set(CONFIG_VAR "CONFIG_${COMPONENT_UC}_ENABLED")

    # --- Check if component is enabled via Kconfig ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping third_party_cmsis component: ${component_name} (CONFIG_${COMPONENT_UC}_ENABLED=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${third_party_cmsis_dir}/CMakeLists.txt")
        add_subdirectory("${third_party_cmsis_dir}")
        message(STATUS "Including third_party_cmsis component: ${component_name}")
    endif()

endforeach()