# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# Target Detector Module
# ==============================================================================
# Priority Logic:
#   1. If CURRENT_BUILD_TYPE is "bootloader" -> Use bootloader config
#   2. If CURRENT_BUILD_TYPE is "tflite_micro" -> Use TFLite config  
#   3. If CURRENT_BUILD_TYPE contains firmware -> Derive from Build Type
#   4. Fallback: Check Kconfig symbols for bootloader/tflite cores
# ==============================================================================

function(detect_target_config)
    get_cmake_property(_all_vars VARIABLES)
    set(TARGET_SELECTED "")
    set(TARGET_NAMESPACE "")
    set(BUILD_TYPE_CATEGORY "")
    set(BUILD_FUNCTION "")
    set(SECURITY_ZONE "UNSPECIFIED")

    # ----------------------------------------------------------
    # 1. Check CURRENT_BUILD_TYPE first (from Makefile)
    # ----------------------------------------------------------
    if(DEFINED CURRENT_BUILD_TYPE)
        set(BUILD_TYPE_RAW "${CURRENT_BUILD_TYPE}")
        
        message(STATUS "Parsing CURRENT_BUILD_TYPE: ${BUILD_TYPE_RAW}")
        
        # Remove _fw suffix if present
        string(REGEX REPLACE "_fw$" "" _base_name "${BUILD_TYPE_RAW}")
        
        # Pattern matching for different formats
        # Format 1: <core>_<function> where function is bootloader, downloader, secure, nonsecure, tflite_micro
        if(_base_name MATCHES "^([^_]+)_(bootloader|downloader|secure|nonsecure|tflite_micro)$")
            set(_core_raw "${CMAKE_MATCH_1}")
            set(BUILD_FUNCTION "${CMAKE_MATCH_2}")
            string(TOUPPER "${_core_raw}" TARGET_SELECTED)
            
            # Check if original BUILD_TYPE_RAW has _fw suffix
            set(IS_FW_BUILD FALSE)
            if(BUILD_TYPE_RAW MATCHES "_fw$")
                set(IS_FW_BUILD TRUE)
            endif()
            
            # Determine build category based on function and whether it's a _fw build
            if(BUILD_FUNCTION STREQUAL "bootloader")
                if(IS_FW_BUILD)
                    set(BUILD_TYPE_CATEGORY "FIRMWARE")
                    set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
                else()
                    set(BUILD_TYPE_CATEGORY "BOOTLOADER")
                    set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
                endif()
            elseif(BUILD_FUNCTION STREQUAL "downloader")
                if(IS_FW_BUILD)
                    set(BUILD_TYPE_CATEGORY "FIRMWARE")
                    set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
                else()
                    set(BUILD_TYPE_CATEGORY "DOWNLOADER")
                    set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
                endif()
            elseif(BUILD_FUNCTION STREQUAL "tflite_micro")
                set(BUILD_TYPE_CATEGORY "TFLITE_MICRO")
                set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
            elseif(BUILD_FUNCTION STREQUAL "secure")
                set(BUILD_TYPE_CATEGORY "FIRMWARE")
                set(SECURITY_ZONE "SECURE")
                set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
            elseif(BUILD_FUNCTION STREQUAL "nonsecure")
                set(BUILD_TYPE_CATEGORY "FIRMWARE")
                set(SECURITY_ZONE "NONSECURE")
                set(TARGET_NAMESPACE "PARSED_FROM_BUILD_TYPE")
            endif()
            
        elseif(BUILD_TYPE_RAW STREQUAL "bootloader")
            set(BUILD_TYPE_CATEGORY "BOOTLOADER")
            set(BUILD_FUNCTION "bootloader")
            
            # Find which core has bootloader enabled from Kconfig
            foreach(_var ${_all_vars})
                if(_var MATCHES "^CONFIG_BOOTLOADER_CORE_(.+)$" AND ${_var})
                    set(TARGET_SELECTED "${CMAKE_MATCH_1}")
                    set(TARGET_NAMESPACE "BOOTLOADER_FROM_KCONFIG")
                    break()
                endif()
            endforeach()
            
            if(TARGET_SELECTED STREQUAL "")
                message(FATAL_ERROR
                    "Bootloader build requested but no CONFIG_BOOTLOADER_CORE_<CORE> is set.\n"
                    "Please ensure your bootloader defconfig defines the target core."
                )
            endif()
            
        # Case 2: TFLite Micro build
        elseif(BUILD_TYPE_RAW STREQUAL "tflite_micro")
            set(BUILD_TYPE_CATEGORY "TFLITE_MICRO")
            set(BUILD_FUNCTION "tflite_micro")
            
            # Find which core has TFLite enabled from Kconfig
            foreach(_var ${_all_vars})
                if(_var MATCHES "^CONFIG_TFLITE_MICRO_CORE_(.+)$" AND ${_var})
                    set(TARGET_SELECTED "${CMAKE_MATCH_1}")
                    set(TARGET_NAMESPACE "TFLITE_FROM_KCONFIG")
                    break()
                endif()
            endforeach()
            
            if(TARGET_SELECTED STREQUAL "")
                message(FATAL_ERROR
                    "TFLite Micro build requested but no CONFIG_TFLITE_MICRO_CORE_<CORE> is set.\n"
                    "Please ensure your TFLite defconfig defines the target core."
                )
            endif()
            
        # Case 3: Firmware build (e.g., "cm55_fw", "cm4_fw")
        else()
            set(BUILD_TYPE_CATEGORY "FIRMWARE")
            set(BUILD_FUNCTION "fw")
            string(TOUPPER "${_base_name}" TARGET_SELECTED)
            set(TARGET_NAMESPACE "FIRMWARE_FROM_BUILD_TYPE")
        endif()
    endif()

    # ----------------------------------------------------------
    # 2. Fallback: Check Kconfig directly if still not set
    # ----------------------------------------------------------
    if(TARGET_SELECTED STREQUAL "")
        # Try bootloader core from Kconfig
        foreach(_var ${_all_vars})
            if(_var MATCHES "^CONFIG_BOOTLOADER_CORE_(.+)$" AND ${_var})
                set(TARGET_SELECTED "${CMAKE_MATCH_1}")
                set(TARGET_NAMESPACE "BOOTLOADER_FROM_KCONFIG")
                set(BUILD_TYPE_CATEGORY "BOOTLOADER")
                set(BUILD_FUNCTION "bootloader")
                break()
            endif()
        endforeach()
    endif()

    if(TARGET_SELECTED STREQUAL "")
        # Try TFLite Micro core from Kconfig
        foreach(_var ${_all_vars})
            if(_var MATCHES "^CONFIG_TFLITE_MICRO_CORE_(.+)$" AND ${_var})
                set(TARGET_SELECTED "${CMAKE_MATCH_1}")
                set(TARGET_NAMESPACE "TFLITE_FROM_KCONFIG")
                set(BUILD_TYPE_CATEGORY "TFLITE_MICRO")
                set(BUILD_FUNCTION "tflite_micro")
                break()
            endif()
        endforeach()
    endif()

    # ----------------------------------------------------------
    # Validation
    # ----------------------------------------------------------
    if(TARGET_SELECTED STREQUAL "")
        message(FATAL_ERROR
            "No target CPU selected. Provide CURRENT_BUILD_TYPE or enable one of:\n"
            "  CONFIG_BOOTLOADER_CORE_<CORE>\n"
            "  CONFIG_TFLITE_MICRO_CORE_<CORE>\n"
            "\n"
            "Current CURRENT_BUILD_TYPE: ${CURRENT_BUILD_TYPE}"
        )
    endif()

    # ----------------------------------------------------------
    # Derive exported configuration
    # ----------------------------------------------------------
    # TARGET_SELECTED is expected to be uppercase (e.g., CM55, CM4)
    string(TOLOWER "${TARGET_SELECTED}" DERIVED_SYNA_CORE)

    if(TARGET_SELECTED MATCHES "^M([0-9]+)$")
        # M33 -> Cortex-M33
        set(DERIVED_SYNA_CPU "Cortex-M${CMAKE_MATCH_1}")
    elseif(TARGET_SELECTED MATCHES "^CM([0-9]+)$")
        # CM55 -> Cortex-M55
        set(DERIVED_SYNA_CPU "Cortex-M${CMAKE_MATCH_1}")
    else()
        # Fallback: prepend Cortex-M
        set(DERIVED_SYNA_CPU "Cortex-M${TARGET_SELECTED}")
    endif()

    set(CONFIG_SYNA_CORE "${DERIVED_SYNA_CORE}" PARENT_SCOPE)
    set(CONFIG_SYNA_CPU  "${DERIVED_SYNA_CPU}"  PARENT_SCOPE)

    # ----------------------------------------------------------
    # Derive CPU family (e.g., Cortex-M55 -> cortex_m)
    # ----------------------------------------------------------
    string(TOLOWER "${DERIVED_SYNA_CPU}" DERIVED_SYNA_CPU_LOWER)
    if(DERIVED_SYNA_CPU_LOWER MATCHES "^cortex-m")
        set(DERIVED_SYNA_CPU_FAMILY "cortex_m")
    elseif(DERIVED_SYNA_CPU_LOWER MATCHES "^cortex-a")
        set(DERIVED_SYNA_CPU_FAMILY "cortex_a")
    elseif(DERIVED_SYNA_CPU_LOWER MATCHES "^hifi")
        set(DERIVED_SYNA_CPU_FAMILY "hifi")
    else()
        # Generic fallback: strip digits and normalize delimiters
        string(REGEX REPLACE "[0-9]+" "" DERIVED_SYNA_CPU_FAMILY "${DERIVED_SYNA_CPU_LOWER}")
        string(REPLACE "-" "_" DERIVED_SYNA_CPU_FAMILY "${DERIVED_SYNA_CPU_FAMILY}")
    endif()

    set(CONFIG_SYNA_CPU_FAMILY "${DERIVED_SYNA_CPU_FAMILY}" PARENT_SCOPE)

    # Export build type category for other scripts if needed
    set(CONFIG_BUILD_CATEGORY "${BUILD_TYPE_CATEGORY}" PARENT_SCOPE)
    set(CONFIG_BUILD_FUNCTION "${BUILD_FUNCTION}" PARENT_SCOPE)
    set(CONFIG_SECURITY_ZONE "${SECURITY_ZONE}" PARENT_SCOPE)

    # ----------------------------------------------------------
    # Logging
    # ----------------------------------------------------------
    message(STATUS "--------------------------------------------------")
    message(STATUS "Target Configuration (SDK):")
    if(DEFINED CURRENT_BUILD_TYPE)
        message(STATUS "    Build Type     : ${CURRENT_BUILD_TYPE}")
    endif()
    message(STATUS "    Build Category : ${BUILD_TYPE_CATEGORY}")
    message(STATUS "    SYNA_CORE      : ${DERIVED_SYNA_CORE}")
    message(STATUS "    SYNA_CPU       : ${DERIVED_SYNA_CPU}")
    message(STATUS "    CPU_FAMILY     : ${DERIVED_SYNA_CPU_FAMILY}")
    message(STATUS "--------------------------------------------------")

endfunction()
