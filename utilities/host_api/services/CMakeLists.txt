# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - host_api - services CMakeLists.txt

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

    set(CONFIG_VAR "CONFIG_${COMPONENT_UC}_ENABLED")

    # --- Directly evaluate CONFIG_<NAME> ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping Host API Service: ${component_name} (CONFIG_${COMPONENT_UC}_ENABLED=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${component_dir}/CMakeLists.txt")
        add_subdirectory("${component_dir}")
        message(STATUS "Including Host API Service: ${component_name}")
    endif()

endforeach()
