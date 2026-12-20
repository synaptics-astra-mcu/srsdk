# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Example Application Build Configuration
# ------------------------------------------------------------------------------
#  Configures build settings for example applications based on:
#      - Compiler (AC6, GCC, LLVM)
#      - Build Mode (release, debug, unittestdebug)
#  
#  Sets the following variables in parent scope:
#      - OUT_DIR: Output directory for build artifacts
#      - DEFINES: Preprocessor definitions
#      - ASM_FLAGS: Assembly flags (if applicable)
#      - PRIMARY_LIB: Primary TensorFlow Lite Micro library path
#      - FALLBACK_LIB: Fallback TensorFlow Lite Micro library path
#      - LIB_FILES: Selected library file (set after checking existence)
# ==============================================================================

# ==============================================================================
# Firmware Build Configuration for Examples
# ==============================================================================

set(DEFINES "")

if(CONFIG_BUILD_TYPE STREQUAL "${CONFIG_SYNA_CORE}_fw")

    # =========================================================================
    # AC6 Compiler Configuration
    # =========================================================================
    if(CONFIG_COMPILER STREQUAL "ac6")
        set(ASM_FLAGS ${ASM_FLAGS_AC6})

        # ---------------------------------------------------------------------
        # AC6 RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set_build_config("${CONFIG_SYNA_CORE}" "AC6" "RELEASE")
            set(OUT_DIR ${OUT_DIR_BASE}/release)
            
            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/release/tflm.lib")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/release/tflm.lib")

        # ---------------------------------------------------------------------
        # AC6 DEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "debug")
            set_build_config("${CONFIG_SYNA_CORE}" "AC6" "DEBUG")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)
            
            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )
            # Note: Semihosting disabled by default
            # Enable this for debug context to redirect logs to the debugger

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/tflm.lib")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/tflm.lib")

        # ---------------------------------------------------------------------
        # AC6 UNITTESTDEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unittestdebug)
            set_build_config("${CONFIG_SYNA_CORE}" "AC6" "DEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/tflm.lib")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/tflm.lib")

        else()
            message(FATAL_ERROR "Unknown build mode for AC6: ${CONFIG_BUILD_MODE}")
        endif()

    # =========================================================================
    # GCC Compiler Configuration
    # =========================================================================
    elseif(CONFIG_COMPILER STREQUAL "gcc")

        # ---------------------------------------------------------------------
        # GCC RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR ${OUT_DIR_BASE}/release)
            set_build_config("${CONFIG_SYNA_CORE}" "GCC" "RELEASE")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/release/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/release/libtflm.a")

        # ---------------------------------------------------------------------
        # GCC DEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)
            set_build_config("${CONFIG_SYNA_CORE}" "GCC" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )
            # Note: Semihosting disabled by default
            # Enable this for debug context to redirect logs to the debugger

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/libtflm.a")

        # ---------------------------------------------------------------------
        # GCC UNITTESTDEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unittestdebug)
            set_build_config("${CONFIG_SYNA_CORE}" "GCC" "UNITESTDEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/libtflm.a")

        else()
            message(FATAL_ERROR "Unknown build mode for GCC: ${CONFIG_BUILD_MODE}")
        endif()

    # =========================================================================
    # LLVM Compiler Configuration
    # =========================================================================
    elseif(CONFIG_COMPILER STREQUAL "llvm")

        # ---------------------------------------------------------------------
        # LLVM RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR ${OUT_DIR_BASE}/release)
            set_build_config("${CONFIG_SYNA_CORE}" "LLVM" "RELEASE")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/release/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/release/libtflm.a")

        # ---------------------------------------------------------------------
        # LLVM DEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)
            set_build_config("${CONFIG_SYNA_CORE}" "LLVM" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )
            # Note: Semihosting disabled by default
            # Enable this for debug context to redirect logs to the debugger

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/libtflm.a")

        # ---------------------------------------------------------------------
        # LLVM UNITTESTDEBUG
        # ---------------------------------------------------------------------
        elseif(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unittestdebug)
            set_build_config("${CONFIG_SYNA_CORE}" "LLVM" "UNITESTDEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(PRIMARY_LIB "${INSTALL_ROOT}/prebuilt/tflite_micro/libs/debug/libtflm.a")
            set(FALLBACK_LIB "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/debug/libtflm.a")

        else()
            message(FATAL_ERROR "Unknown build mode for LLVM: ${CONFIG_BUILD_MODE}")
        endif()

    else()
        message(FATAL_ERROR "Unknown compiler: ${CONFIG_COMPILER}")
    endif()

endif()

# ==============================================================================
# TensorFlow Lite Micro Library Selection
# ==============================================================================

if(CONFIG_MODULE_NPU_ENABLED)
    if(EXISTS "${PRIMARY_LIB}")
        message(STATUS "Using tflm library from: ${PRIMARY_LIB}")
        set(LIB_FILES "${PRIMARY_LIB}")
    elseif(EXISTS "${FALLBACK_LIB}")
        message(STATUS "Using fallback tflm library from: ${FALLBACK_LIB}")
        set(LIB_FILES "${FALLBACK_LIB}")
    else()
        message(FATAL_ERROR 
            "TensorFlow Lite Micro library not found in either path:\n"
            "  Primary:  ${PRIMARY_LIB}\n"
            "  Fallback: ${FALLBACK_LIB}\n"
            "Please ensure SDK is properly installed or built."
        )
    endif()
endif()