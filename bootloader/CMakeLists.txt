# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK - BOOTLOADER - CMakeLists.txt

if(CONFIG_BUILD_TYPE STREQUAL "bootloader")

    add_executable(${TARGET})
    # Automatically find and conditionally add subdirectories based on CONFIG_SOC_<SOC_NAME>
    file(GLOB soc_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

    foreach(dir ${soc_dirs})
        if(IS_DIRECTORY "${dir}")
            get_filename_component(soc_name "${dir}" NAME)

            if(CONFIG_SOC_${soc_name})
                message(STATUS "Including bootloader directory for SOC: ${soc_name}")
                add_subdirectory(${dir})
            else()
                message(STATUS "Skipping bootloader directory: ${soc_name}")
            endif()
        endif()
    endforeach()

    # Add required include directories
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/${CONFIG_PROJECT_UPPER}/bootloader/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/${CONFIG_PROJECT_UPPER}/bootloader/hw/${CONFIG_BOARD_UPPER}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/${CONFIG_PROJECT_UPPER}/config>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../soc/${CONFIG_PROJECT_UPPER}/common/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../soc/${CONFIG_PROJECT_UPPER}/ca55/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../soc/${CONFIG_PROJECT_UPPER}/${CONFIG_SYNA_CORE}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../soc/${CONFIG_PROJECT_UPPER}/common/security>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../soc/${CONFIG_PROJECT_UPPER}/common/include/registers>
        $<INSTALL_INTERFACE:include/bootloader/${CONFIG_PROJECT_UPPER}/config>
    )

    # AC6
    if(CONFIG_COMPILER STREQUAL "ac6")
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".axf" OUTPUT_NAME "${TARGET}" )
        set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR} LINK_DEPENDS ${LD_SCRIPT})
    endif()
    # GCC
    if(CONFIG_COMPILER STREQUAL "gcc")
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".elf" OUTPUT_NAME "${TARGET}" )
        set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR} LINK_DEPENDS ${LD_SCRIPT})
    endif()

endif()
