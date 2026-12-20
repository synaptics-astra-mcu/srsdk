# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# =============================================================================
# example_linker_setup.cmake
# =============================================================================

function(setup_example_linker_scripts PROJECT CORE)
    file(GLOB LD_SCRIPT_AC6_LIST "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*.sct")
    file(GLOB LD_SCRIPT_GCC_LIST "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*_gcc_arm.ld")
    file(GLOB LD_SCRIPT_LLVM_LIST "${INSTALL_ROOT}/config/${PROJECT}_${CORE}*_llvm_arm.ld")

    if(LD_SCRIPT_AC6_LIST)
        list(GET LD_SCRIPT_AC6_LIST 0 LD_SCRIPT_AC6)
    endif()

    if(LD_SCRIPT_GCC_LIST)
        list(GET LD_SCRIPT_GCC_LIST 0 LD_SCRIPT_GCC)
    endif()

    if(LD_SCRIPT_LLVM_LIST)
        list(GET LD_SCRIPT_LLVM_LIST 0 LD_SCRIPT_LLVM)
    endif()

    # Cache LD script inputs
    set(LD_SCRIPT_AC6 "${LD_SCRIPT_AC6}" CACHE FILEPATH "Path to AC6 scatter file")
    set(LD_SCRIPT_GCC "${LD_SCRIPT_GCC}" CACHE FILEPATH "Path to GCC linker script")
    set(LD_SCRIPT_LLVM "${LD_SCRIPT_LLVM}" CACHE FILEPATH "Path to LLVM linker script")

    # Normalize paths
    if(DEFINED LD_SCRIPT_AC6)
        file(TO_CMAKE_PATH "${LD_SCRIPT_AC6}" LD_SCRIPT_AC6)
    endif()
    if(DEFINED LD_SCRIPT_GCC)
        file(TO_CMAKE_PATH "${LD_SCRIPT_GCC}" LD_SCRIPT_GCC)
    endif()
    if(DEFINED LD_SCRIPT_LLVM)
        file(TO_CMAKE_PATH "${LD_SCRIPT_LLVM}" LD_SCRIPT_LLVM)
    endif()

    # Select appropriate script
    if(CONFIG_COMPILER STREQUAL "ac6")
        if(NOT DEFINED LD_SCRIPT_AC6 OR NOT EXISTS "${LD_SCRIPT_AC6}")
            message(FATAL_ERROR "AC6 linker script not found")
        endif()
        set(LD_SCRIPT ${LD_SCRIPT_AC6} PARENT_SCOPE)
    elseif(CONFIG_COMPILER STREQUAL "gcc")
        if(NOT DEFINED LD_SCRIPT_GCC OR NOT EXISTS "${LD_SCRIPT_GCC}")
            message(FATAL_ERROR "GCC linker script not found")
        endif()
        set(LD_SCRIPT ${LD_SCRIPT_GCC} PARENT_SCOPE)
    elseif(CONFIG_COMPILER STREQUAL "llvm")
        if(NOT DEFINED LD_SCRIPT_LLVM OR NOT EXISTS "${LD_SCRIPT_LLVM}")
            message(FATAL_ERROR "LLVM linker script not found")
        endif()
        set(LD_SCRIPT ${LD_SCRIPT_LLVM} PARENT_SCOPE)
    endif()
endfunction()