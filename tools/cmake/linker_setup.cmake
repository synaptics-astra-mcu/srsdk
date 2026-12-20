# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Linker Script Selection Utilities
# ------------------------------------------------------------------------------
#  Provides helper functions to locate and select the appropriate linker script
#  based on:
#      - Build type (firmware / bootloader / TFLM)
#      - Target project and core
#      - Selected compiler toolchain
#      - Build context (SDK vs Example)
#
#  The selected linker script path is exported via the variable:
#      LD_SCRIPT (PARENT_SCOPE)
#
#  This module is shared between SDK and Example builds.
# ==============================================================================


# ==============================================================================
#  Firmware Linker Setup
# ------------------------------------------------------------------------------
#  Used for <core>_fw build types (e.g., cm55_fw, cm4_fw)
#  Handles both SDK and Example build contexts
# ==============================================================================

function(setup_linker PROJECT CORE)

    if(${BUILD} STREQUAL "SRSDK")
        # SDK Build: Use CMAKE_CURRENT_LIST_DIR to reference SDK structure
        file(GLOB LD_SCRIPT_AC6_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/*_gcc_arm.ld"
        )
        file(GLOB LD_SCRIPT_LLVM_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/*_llvm_arm.ld"
        )

        # Validate that scripts exist
        if(NOT LD_SCRIPT_AC6_LIST)
            message(FATAL_ERROR "No linker script found for AC6 at ${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/")
        endif()
        
        if(NOT LD_SCRIPT_GCC_LIST)
            message(FATAL_ERROR "No linker script found for GCC at ${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/")
        endif()

        if(NOT LD_SCRIPT_LLVM_LIST)
            message(FATAL_ERROR "No linker script found for LLVM at ${CMAKE_CURRENT_LIST_DIR}/soc/${PROJECT}/${CORE}/config/")
        endif()

    elseif(${BUILD} STREQUAL "EXAMPLE")
        # Example Build: Use INSTALL_ROOT for installed SDK artifacts
        if(NOT DEFINED INSTALL_ROOT)
            message(FATAL_ERROR "INSTALL_ROOT is not defined for EXAMPLE build")
        endif()
        
        file(GLOB LD_SCRIPT_AC6_LIST 
            "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*_gcc_arm.ld"
        )
        file(GLOB LD_SCRIPT_LLVM_LIST 
            "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*_llvm_arm.ld"
        )

    else()
        message(FATAL_ERROR "BUILD variable must be set to either 'SRSDK' or 'EXAMPLE'")
    endif()

    # Get first script from each list (only if list is not empty)
    if(LD_SCRIPT_AC6_LIST)
        list(GET LD_SCRIPT_AC6_LIST 0 LD_SCRIPT_AC6)
    endif()

    if(LD_SCRIPT_GCC_LIST)
        list(GET LD_SCRIPT_GCC_LIST 0 LD_SCRIPT_GCC)
    endif()

    if(LD_SCRIPT_LLVM_LIST)
        list(GET LD_SCRIPT_LLVM_LIST 0 LD_SCRIPT_LLVM)
    endif()

    # For Example builds, cache the script paths for user editability
    if(${BUILD} STREQUAL "EXAMPLE")
        set(LD_SCRIPT_AC6 "${LD_SCRIPT_AC6}" CACHE FILEPATH 
            "Path to AC6 scatter file (.sct) under ${INSTALL_ROOT}/config"
        )
        set(LD_SCRIPT_GCC "${LD_SCRIPT_GCC}" CACHE FILEPATH 
            "Path to GCC linker script (.ld) under ${INSTALL_ROOT}/config"
        )
        set(LD_SCRIPT_LLVM "${LD_SCRIPT_LLVM}" CACHE FILEPATH 
            "Path to LLVM linker script (.ld) under ${INSTALL_ROOT}/config"
        )

        # Normalize Windows-style paths to CMake-style, if provided by user
        if(DEFINED LD_SCRIPT_AC6)
            file(TO_CMAKE_PATH "${LD_SCRIPT_AC6}" LD_SCRIPT_AC6)
        endif()
        if(DEFINED LD_SCRIPT_GCC)
            file(TO_CMAKE_PATH "${LD_SCRIPT_GCC}" LD_SCRIPT_GCC)
        endif()
        if(DEFINED LD_SCRIPT_LLVM)
            file(TO_CMAKE_PATH "${LD_SCRIPT_LLVM}" LD_SCRIPT_LLVM)
        endif()
    endif()

    # Select appropriate script based on compiler
    if(CONFIG_COMPILER STREQUAL "ac6")
        if(NOT DEFINED LD_SCRIPT_AC6 OR NOT EXISTS "${LD_SCRIPT_AC6}")
            message(FATAL_ERROR 
                "AC6 linker script not found.\n"
                "Expected location: ${LD_SCRIPT_AC6}\n"
                "Please verify the path is correct."
            )
        endif()
        set(LD_SCRIPT "${LD_SCRIPT_AC6}" PARENT_SCOPE)
        message(STATUS "Selected AC6 linker script: ${LD_SCRIPT_AC6}")

    elseif(CONFIG_COMPILER STREQUAL "gcc")
        if(NOT DEFINED LD_SCRIPT_GCC OR NOT EXISTS "${LD_SCRIPT_GCC}")
            message(FATAL_ERROR 
                "GCC linker script not found.\n"
                "Expected location: ${LD_SCRIPT_GCC}\n"
                "Please verify the path is correct."
            )
        endif()
        set(LD_SCRIPT "${LD_SCRIPT_GCC}" PARENT_SCOPE)
        message(STATUS "Selected GCC linker script: ${LD_SCRIPT_GCC}")

    elseif(CONFIG_COMPILER STREQUAL "llvm")
        if(NOT DEFINED LD_SCRIPT_LLVM OR NOT EXISTS "${LD_SCRIPT_LLVM}")
            message(FATAL_ERROR 
                "LLVM linker script not found.\n"
                "Expected location: ${LD_SCRIPT_LLVM}\n"
                "Please verify the path is correct."
            )
        endif()
        set(LD_SCRIPT "${LD_SCRIPT_LLVM}" PARENT_SCOPE)
        message(STATUS "Selected LLVM linker script: ${LD_SCRIPT_LLVM}")

    else()
        message(FATAL_ERROR "Unknown compiler: ${CONFIG_COMPILER}")
    endif()

endfunction()


# ==============================================================================
#  Bootloader Linker Setup
# ------------------------------------------------------------------------------
#  Handles both SDK and Example build contexts
# ==============================================================================

function(setup_linker_bl PROJECT)

    if(${BUILD} STREQUAL "SRSDK")
        # SDK Build: Use CMAKE_CURRENT_LIST_DIR to reference SDK structure
        file(GLOB LD_SCRIPT_AC6_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/bootloader/${PROJECT}/device/config/*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/bootloader/${PROJECT}/device/config/*_gcc_arm.ld"
        )

        # Validate that scripts exist
        if(NOT LD_SCRIPT_AC6_LIST)
            message(FATAL_ERROR "No bootloader linker script found for AC6 at ${CMAKE_CURRENT_LIST_DIR}/bootloader/${PROJECT}/device/config/")
        endif()

        if(NOT LD_SCRIPT_GCC_LIST)
            message(FATAL_ERROR "No bootloader linker script found for GCC at ${CMAKE_CURRENT_LIST_DIR}/bootloader/${PROJECT}/device/config/")
        endif()

    elseif(${BUILD} STREQUAL "EXAMPLE")
        # Example Build: Use INSTALL_ROOT for installed SDK artifacts
        if(NOT DEFINED INSTALL_ROOT)
            message(FATAL_ERROR "INSTALL_ROOT is not defined for EXAMPLE build")
        endif()

        file(GLOB LD_SCRIPT_AC6_LIST 
            "${INSTALL_ROOT}/config/${PROJECT}_bootloader*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${INSTALL_ROOT}/config/${PROJECT}_bootloader*_gcc_arm.ld"
        )

    else()
        message(FATAL_ERROR "BUILD variable must be set to either 'SRSDK' or 'EXAMPLE'")
    endif()

    # Get first script from each list (only if list is not empty)
    if(LD_SCRIPT_AC6_LIST)
        list(GET LD_SCRIPT_AC6_LIST 0 LD_SCRIPT_AC6)
    endif()

    if(LD_SCRIPT_GCC_LIST)
        list(GET LD_SCRIPT_GCC_LIST 0 LD_SCRIPT_GCC)
    endif()

    # For Example builds, cache the script paths for user editability
    if(${BUILD} STREQUAL "EXAMPLE")
        set(LD_SCRIPT_AC6 "${LD_SCRIPT_AC6}" CACHE FILEPATH 
            "Path to AC6 bootloader scatter file (.sct) under ${INSTALL_ROOT}/config"
        )
        set(LD_SCRIPT_GCC "${LD_SCRIPT_GCC}" CACHE FILEPATH 
            "Path to GCC bootloader linker script (.ld) under ${INSTALL_ROOT}/config"
        )

        # Normalize Windows-style paths to CMake-style
        if(DEFINED LD_SCRIPT_AC6)
            file(TO_CMAKE_PATH "${LD_SCRIPT_AC6}" LD_SCRIPT_AC6)
        endif()
        if(DEFINED LD_SCRIPT_GCC)
            file(TO_CMAKE_PATH "${LD_SCRIPT_GCC}" LD_SCRIPT_GCC)
        endif()
    endif()

    # Select appropriate script based on compiler
    if(CONFIG_COMPILER STREQUAL "ac6")
        if(NOT DEFINED LD_SCRIPT_AC6 OR NOT EXISTS "${LD_SCRIPT_AC6}")
            message(FATAL_ERROR 
                "AC6 bootloader linker script not found.\n"
                "Expected location: ${LD_SCRIPT_AC6}\n"
                "Please verify the path is correct."
            )
        endif()
        set(LD_SCRIPT "${LD_SCRIPT_AC6}" PARENT_SCOPE)
        message(STATUS "Selected AC6 bootloader linker script: ${LD_SCRIPT_AC6}")

    elseif(CONFIG_COMPILER STREQUAL "gcc")
        if(NOT DEFINED LD_SCRIPT_GCC OR NOT EXISTS "${LD_SCRIPT_GCC}")
            message(FATAL_ERROR 
                "GCC bootloader linker script not found.\n"
                "Expected location: ${LD_SCRIPT_GCC}\n"
                "Please verify the path is correct."
            )
        endif()
        set(LD_SCRIPT "${LD_SCRIPT_GCC}" PARENT_SCOPE)
        message(STATUS "Selected GCC bootloader linker script: ${LD_SCRIPT_GCC}")

    else()
        message(FATAL_ERROR "Unknown compiler: ${CONFIG_COMPILER}")
    endif()

endfunction()


# ==============================================================================
#  TensorFlow Lite Micro Linker Setup
# ------------------------------------------------------------------------------
#  Handles both SDK and Example build contexts
# ==============================================================================

function(setup_linker_tflm)

    if(${BUILD} STREQUAL "SRSDK")
        # SDK Build: Use CMAKE_CURRENT_LIST_DIR to reference SDK structure
        file(GLOB LD_SCRIPT_AC6_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/AI/tflite_micro/config/*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${CMAKE_CURRENT_LIST_DIR}/AI/tflite_micro/config/*_gcc_arm.ld"
        )
        
        # Note: TFLM might not have linker scripts in all cases
        # So we don't enforce FATAL_ERROR here unless actually needed

    elseif(${BUILD} STREQUAL "EXAMPLE")
        # Example Build: Use INSTALL_ROOT for installed SDK artifacts
        if(NOT DEFINED INSTALL_ROOT)
            message(FATAL_ERROR "INSTALL_ROOT is not defined for EXAMPLE build")
        endif()

        file(GLOB LD_SCRIPT_AC6_LIST 
            "${INSTALL_ROOT}/config/tflm*.sct"
        )
        file(GLOB LD_SCRIPT_GCC_LIST 
            "${INSTALL_ROOT}/config/tflm*_gcc_arm.ld"
        )

    else()
        message(FATAL_ERROR "BUILD variable must be set to either 'SRSDK' or 'EXAMPLE'")
    endif()

    # Get first script from each list (only if list is not empty)
    if(LD_SCRIPT_AC6_LIST)
        list(GET LD_SCRIPT_AC6_LIST 0 LD_SCRIPT_AC6)
    endif()

    if(LD_SCRIPT_GCC_LIST)
        list(GET LD_SCRIPT_GCC_LIST 0 LD_SCRIPT_GCC)
    endif()

    # For Example builds, cache the script paths for user editability
    if(${BUILD} STREQUAL "EXAMPLE")
        set(LD_SCRIPT_AC6 "${LD_SCRIPT_AC6}" CACHE FILEPATH 
            "Path to AC6 TFLM scatter file (.sct) under ${INSTALL_ROOT}/config"
        )
        set(LD_SCRIPT_GCC "${LD_SCRIPT_GCC}" CACHE FILEPATH 
            "Path to GCC TFLM linker script (.ld) under ${INSTALL_ROOT}/config"
        )
        
        # Normalize Windows-style paths to CMake-style
        if(DEFINED LD_SCRIPT_AC6)
            file(TO_CMAKE_PATH "${LD_SCRIPT_AC6}" LD_SCRIPT_AC6)
        endif()
        if(DEFINED LD_SCRIPT_GCC)
            file(TO_CMAKE_PATH "${LD_SCRIPT_GCC}" LD_SCRIPT_GCC)
        endif()
    endif()

    # Select appropriate script based on compiler
    if(CONFIG_COMPILER STREQUAL "ac6")
        if(DEFINED LD_SCRIPT_AC6 AND EXISTS "${LD_SCRIPT_AC6}")
            set(LD_SCRIPT "${LD_SCRIPT_AC6}" PARENT_SCOPE)
            message(STATUS "Selected AC6 TFLM linker script: ${LD_SCRIPT_AC6}")
        else()
            message(STATUS "No AC6 TFLM linker script found (may not be required)")
        endif()

    elseif(CONFIG_COMPILER STREQUAL "gcc")
        if(DEFINED LD_SCRIPT_GCC AND EXISTS "${LD_SCRIPT_GCC}")
            set(LD_SCRIPT "${LD_SCRIPT_GCC}" PARENT_SCOPE)
            message(STATUS "Selected GCC TFLM linker script: ${LD_SCRIPT_GCC}")
        else()
            message(STATUS "No GCC TFLM linker script found (may not be required)")
        endif()

    else()
        message(FATAL_ERROR "Unknown compiler: ${CONFIG_COMPILER}")
    endif()

endfunction()
