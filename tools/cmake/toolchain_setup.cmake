# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Toolchain Configuration Utilities
# ------------------------------------------------------------------------------
#  Maps the selected compiler toolchain to its associated:
#      - Static library naming convention
#      - Registered toolchain root path
#
#  Exported variables (PARENT_SCOPE):
#      - LIB_PREFIX
#      - LIB_SUFFIX
#      - REGISTERED_TOOLCHAIN_ROOT
# ==============================================================================

function(setup_toolchain COMPILER)

    # --------------------------------------------------------------------------
    # Arm Compiler 6 (AC6)
    # --------------------------------------------------------------------------
    if(COMPILER STREQUAL "ac6")

        set(LIB_PREFIX ""        PARENT_SCOPE)
        set(LIB_SUFFIX ".lib"    PARENT_SCOPE)
        set(_TOOLCHAIN_ROOT
            "$ENV{AC6_TOOLCHAIN_6_19_0}"
        )

    # --------------------------------------------------------------------------
    # GNU Arm Embedded Toolchain (GCC)
    # --------------------------------------------------------------------------
    elseif(COMPILER STREQUAL "gcc")

        set(LIB_PREFIX "lib"     PARENT_SCOPE)
        set(LIB_SUFFIX ".a"      PARENT_SCOPE)
        set(_TOOLCHAIN_ROOT
            "$ENV{GCC_TOOLCHAIN_13_2_1}"
        )

    # --------------------------------------------------------------------------
    # LLVM CLANG Compiler (LLVM)
    # --------------------------------------------------------------------------
    elseif(COMPILER STREQUAL "llvm")

        set(LIB_PREFIX "lib"     PARENT_SCOPE)
        set(LIB_SUFFIX ".a"      PARENT_SCOPE)
        set(_TOOLCHAIN_ROOT
            "$ENV{LLVM_TOOLCHAIN_ROOT}"
        )

    endif()

    file(TO_CMAKE_PATH "${_TOOLCHAIN_ROOT}" _TOOLCHAIN_ROOT)
    set(REGISTERED_TOOLCHAIN_ROOT "${_TOOLCHAIN_ROOT}" PARENT_SCOPE)

endfunction()
