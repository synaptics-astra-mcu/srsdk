# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# toolchain_vars.cmake - GCC Toolchain path for cross-platform compatibility

# Get GCC_TOOLCHAIN_ROOT from environment variable
set(ENV_GCC_TOOLCHAIN_ROOT $ENV{GCC_TOOLCHAIN_ROOT})

if(ENV_GCC_TOOLCHAIN_ROOT STREQUAL "")
    message(FATAL_ERROR "GCC_TOOLCHAIN_ROOT environment variable is not set. Please set it to your ARM GCC toolchain installation path.")
endif()

# Normalize path separators for cross-platform compatibility (Windows backslash to forward slash)
string(REPLACE "\\" "/" GCC_TOOLCHAIN_ROOT "${ENV_GCC_TOOLCHAIN_ROOT}")

message(STATUS "GCC_TOOLCHAIN_ROOT: ${GCC_TOOLCHAIN_ROOT}")
