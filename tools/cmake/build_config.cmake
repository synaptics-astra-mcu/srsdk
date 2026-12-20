# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  SDK Build Configuration
# ------------------------------------------------------------------------------
#  Configures build settings for SDK builds based on:
#      - Compiler (AC6, GCC, LLVM)
#      - Build Mode (release, debug, unittestdebug)
#  
#  Sets the following variables in parent scope:
#      - OUT_DIR: Output directory for build artifacts
#      - DEFINES: Preprocessor definitions
#      - ASM_FLAGS: Assembly flags (if applicable)
#      - LIB_FILES: Selected library file (set after checking existence)
# ==============================================================================

# ==============================================================================
# Firmware Build Configuration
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

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/release/tflm.lib"
            )
        endif() #AC6 RELEASE

        # ---------------------------------------------------------------------
        # AC6 DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set_build_config("${CONFIG_SYNA_CORE}" "AC6" "DEBUG")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/tflm.lib"
            )
        endif() #AC6 DEBUG

        # ---------------------------------------------------------------------
        # AC6 UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unitestdebug)
            set_build_config("${CONFIG_SYNA_CORE}" "AC6" "DEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/tflm.lib"
            )
        endif() #AC6 UNITESTDEBUG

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

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/release/libtflm.a"
            )
        endif() #GCC RELEASE

        # ---------------------------------------------------------------------
        # GCC DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)
            set_build_config("${CONFIG_SYNA_CORE}" "GCC" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            ) #Disabled semihosting by default.
            #Enable this for debug context to redirect logs to the debugger.

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/libtflm.a"
            )
        endif() #GCC DEBUG

        # ---------------------------------------------------------------------
        # GCC UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unitestdebug)
            set_build_config("${CONFIG_SYNA_CORE}" "GCC" "UNITESTDEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/libtflm.a"
            )
        endif() #GCC UNITESTDEBUG

    # =========================================================================
    # LLVM Compiler Configuration
    # =========================================================================
    elseif(CONFIG_COMPILER STREQUAL "llvm")

        # ---------------------------------------------------------------------
        # LLVM RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR ${OUT_DIR_BASE}/release)
            set_build_config("CM55" "LLVM" "RELEASE")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/release/libtflm.a"
            )
        endif() # LLVM RELEASE

        # ---------------------------------------------------------------------
        # LLVM DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_BASE}/debug)
            set_build_config("CM55" "LLVM" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            ) #Disabled semihosting by default.
            #Enable this for debug context to redirect logs to the debugger.

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/libtflm.a"
            )
        endif() # LLVM DEBUG

        # ---------------------------------------------------------------------
        # LLVM UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_BASE}/unitestdebug)
            set_build_config("CM55" "LLVM" "UNITESTDEBUG")

            list(APPEND DEFINES
                DRIVER_TESTS_ENABLED=1
                SERVICES_TESTS_ENABLED=1
                RUN_UNITY_TEST=1
            )

            set(LIB_FILES
                "${SRSDK_DIR}/prebuilt/${CONFIG_PROJECT}/tflite_micro/debug/libtflm.a"
            )
        endif() #LLVM UNITESTDEBUG
    endif() #LLVM CONFIGURATION

# ==============================================================================
# Bootloader Build Configuration
# ==============================================================================

elseif(CONFIG_BUILD_TYPE STREQUAL "bootloader")

    # =========================================================================
    # AC6 Compiler Configuration
    # =========================================================================
    if(CONFIG_COMPILER STREQUAL "ac6")
        set(ASM_FLAGS ${ASM_FLAGS_BOOTLOADER_AC6})

        # ---------------------------------------------------------------------
        # AC6 RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR "${OUT_DIR_BASE}/release")
            set_build_config("BOOTLOADER" "AC6" "RELEASE")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )
        endif() #AC6 Release

        # ---------------------------------------------------------------------
        # AC6 DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR "${OUT_DIR_BASE}/debug")
            set_build_config("BOOTLOADER" "AC6" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )
        endif() #AC6 Debug
        # ---------------------------------------------------------------------
        # AC6 UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR "${OUT_DIR_BASE}/unitestdebug")
            set_build_config("BOOTLOADER" "AC6" "DEBUG")
        endif() #AC6 UnitestDebug
    endif() #AC6 CONFIGURATION

    # =========================================================================
    # GCC Compiler Configuration
    # =========================================================================
    if(CONFIG_COMPILER STREQUAL "gcc")

        # ---------------------------------------------------------------------
        # GCC RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR "${OUT_DIR_BASE}/release")
            set_build_config("BOOTLOADER" "GCC" "RELEASE")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
            )
        endif()

        # ---------------------------------------------------------------------
        # GCC DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR "${OUT_DIR_BASE}/debug")
            set_build_config("BOOTLOADER" "GCC" "DEBUG")

            list(APPEND DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
            )
        endif()

        # ---------------------------------------------------------------------
        # GCC UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR "${OUT_DIR_BASE}/unitestdebug")
            set_build_config("BOOTLOADER" "GCC" "UNITESTDEBUG")
        endif()
    endif()

# ==============================================================================
# Tflite Micro Build Configuration
# ==============================================================================
elseif(CONFIG_BUILD_TYPE STREQUAL "tflite_micro")

    list(APPEND DEFINES
        TF_LITE_STATIC_MEMORY
        TF_LITE_STRIP_ERROR_STRINGS
        CMSIS_NN
    )

    # =========================================================================
    # AC6 Compiler Configuration
    # =========================================================================
    if(CONFIG_COMPILER STREQUAL "ac6")
        set(AS_FLAGS_GLOBAL ${AS_FLAGS_TENSORFLOW})

        # ---------------------------------------------------------------------
        # AC6 RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR ${OUT_DIR_TFLM}/release)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "RELEASE")
        endif() #AC6 RELEASE

        # ---------------------------------------------------------------------
        # AC6 DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_TFLM}/debug)
            set(OPTIMIZE none)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "DEBUG")
        endif() #AC6 DEBUG

        # ---------------------------------------------------------------------
        # AC6 UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_TFLM}/unitestdebug)
            set(OPTIMIZE none)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "DEBUG")
        endif() #AC6 UNITESTDEBUG
    endif() #AC6 CONFIGURATION

    # =========================================================================
    # GCC Compiler Configuration
    # =========================================================================
    if(CONFIG_COMPILER STREQUAL "gcc")

        # ---------------------------------------------------------------------
        # GCC RELEASE
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "release")
            set(OUT_DIR ${OUT_DIR_TFLM}/release)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "GCC" "RELEASE")
        endif() #GCC RELEASE

        # ---------------------------------------------------------------------
        # GCC DEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "debug")
            set(OUT_DIR ${OUT_DIR_TFLM}/debug)
            set(OPTIMIZE none)
            set_build_config("TENSORFLOW" "GCC" "DEBUG")
        endif() #GCC DEBUG

        # ---------------------------------------------------------------------
        # GCC UNITTESTDEBUG
        # ---------------------------------------------------------------------
        if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
            set(OUT_DIR ${OUT_DIR_TFLM}/unitestdebug)
            set(OPTIMIZE none)
            set_build_config("TENSORFLOW" "GCC" "DEBUG")
        endif() #GCC UNITESTDEBUG
    endif() #GCC CONFIGURATION
endif()
