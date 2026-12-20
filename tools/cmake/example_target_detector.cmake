# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# Target Detector Module (Example Builds)
# ==============================================================================
# Detects active firmware core from:
#   CONFIG_SYNA_CORE_<CORE>
#
# Derives:
#   CONFIG_SYNA_CORE
#   CONFIG_SYNA_CPU
# ==============================================================================

function(detect_target_config)

    get_cmake_property(_all_vars VARIABLES)
    set(TARGET_SELECTED "")

    # ----------------------------------------------------------
    # Detect firmware core
    # ----------------------------------------------------------
    foreach(_var ${_all_vars})
        if(_var MATCHES "^CONFIG_SYNA_CORE_(.+)$" AND ${_var})
            set(TARGET_SELECTED "${CMAKE_MATCH_1}")
            break()
        endif()
    endforeach()

    # ----------------------------------------------------------
    # Validation
    # ----------------------------------------------------------
    if(TARGET_SELECTED STREQUAL "")
        message(FATAL_ERROR
            "No target CPU selected. Enable exactly one CONFIG_SYNA_CORE_<CORE> option."
        )
    endif()

    # ----------------------------------------------------------
    # Derive exported configuration
    # ----------------------------------------------------------
    string(TOLOWER "${TARGET_SELECTED}" DERIVED_SYNA_CORE)
    string(REGEX REPLACE "^C" "Cortex-" DERIVED_SYNA_CPU "${TARGET_SELECTED}")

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

    # ----------------------------------------------------------
    # Logging
    # ----------------------------------------------------------
    message(STATUS "Target Configuration (Example):")
    if(DEFINED CURRENT_BUILD_TYPE)
        message(STATUS "    Build Type     : ${CURRENT_BUILD_TYPE}")
    endif()
    message(STATUS "    SYNA_CORE      : ${DERIVED_SYNA_CORE}")
    message(STATUS "    SYNA_CPU       : ${DERIVED_SYNA_CPU}")
    message(STATUS "    CPU_FAMILY     : ${DERIVED_SYNA_CPU_FAMILY}")
    message(STATUS "--------------------------------------------------")

endfunction()
