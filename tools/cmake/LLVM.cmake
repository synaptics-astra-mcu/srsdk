# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# This file maps CMSIS and project configuration options to LLVM/Clang
# toolchain settings using an ARM GCC sysroot.

############### EDIT BELOW ###############
# Set base directory of toolchain
set(TOOLCHAIN_ROOT "")

############ DO NOT EDIT BELOW ###########

set(CC "clang")
set(CXX "clang++")
set(AS "clang")
set(CPP "clang")
set(OC "llvm-objcopy")

if(DEFINED REGISTERED_TOOLCHAIN_ROOT)
  set(TOOLCHAIN_ROOT "${REGISTERED_TOOLCHAIN_ROOT}")
endif()
if(DEFINED REGISTERED_TOOLCHAIN_VERSION)
  set(TOOLCHAIN_VERSION "${REGISTERED_TOOLCHAIN_VERSION}")
endif()

if(TOOLCHAIN_ROOT)
  if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    set(EXT )
  elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
    set(EXT .exe)
  endif()
  set(CC ${TOOLCHAIN_ROOT}/${CC}${EXT})
  set(CXX ${TOOLCHAIN_ROOT}/${CXX}${EXT})
  set(AS ${TOOLCHAIN_ROOT}/${AS}${EXT})
  set(CPP ${TOOLCHAIN_ROOT}/${CPP}${EXT})
  set(OC ${TOOLCHAIN_ROOT}/${OC}${EXT})
endif()

# Helpers

# Compiler Target Settings
set(CMAKE_C_COMPILER_TARGET arm-none-eabi)
set(CMAKE_CXX_COMPILER_TARGET arm-none-eabi)
set(CMAKE_ASM_COMPILER_TARGET arm-none-eabi)

# GCC Toolchain and Sysroot Detection
set(ENV_GCC_TOOLCHAIN_ROOT $ENV{GCC_TOOLCHAIN_ROOT})
if(ENV_GCC_TOOLCHAIN_ROOT STREQUAL "")
  message(FATAL_ERROR "GCC_TOOLCHAIN_ROOT environment variable is not set.")
endif()
string(REPLACE "\\" "/" GCC_TOOLCHAIN_ROOT "${ENV_GCC_TOOLCHAIN_ROOT}")
set(SYSROOT_PATH "${GCC_TOOLCHAIN_ROOT}/arm-none-eabi")
set(CMAKE_SYSROOT "${SYSROOT_PATH}")

file(GLOB GCC_VER_DIR RELATIVE "${GCC_TOOLCHAIN_ROOT}/lib/gcc/arm-none-eabi" "${GCC_TOOLCHAIN_ROOT}/lib/gcc/arm-none-eabi/[0-9]*")
list(GET GCC_VER_DIR 0 LIBSTDCPP_VERSION)
set(LIBSTDCPP_VERSION ${LIBSTDCPP_VERSION} CACHE INTERNAL "")

set(GCC_LIB_DIR          "${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/lib")
set(GCC_GCC_LIB_DIR      "${GCC_TOOLCHAIN_ROOT}/lib/gcc/arm-none-eabi/${LIBSTDCPP_VERSION}")
set(GCC_GCC_LIB_SUBARCH  "${GCC_GCC_LIB_DIR}/thumb/v8.1-m.main+mve/hard")
set(ARM_EABI_LIB_SUBARCH "${SYSROOT_PATH}/lib/thumb/v8.1-m.main+mve/hard")

# Architecture Flags
if(CPU STREQUAL "Cortex-M33")
    set(CPU_BASE "cortex-m33")
    set(HAS_MVE FALSE)
elseif(CPU STREQUAL "Cortex-M55")
    set(CPU_BASE "cortex-m55")
    set(HAS_MVE TRUE)
else()
    message(FATAL_ERROR "Unsupported CPU: ${CPU}. Please add it to the CPU Mapping section.")
endif()

set(CPU_EXTS "")
if(FPU STREQUAL "NO_FPU")
    string(APPEND CPU_EXTS "+nofp")
endif()

if(HAS_MVE)
    if(MVE STREQUAL "NO_MVE")
        string(APPEND CPU_EXTS "+nomve")
    elseif(MVE STREQUAL "MVE_FP")
        string(APPEND CPU_EXTS "+mve.fp")
    endif()
endif()

set(_FLAGS "")
list(APPEND _FLAGS "-mcpu=${CPU_BASE}${CPU_EXTS}")
list(APPEND _FLAGS "-mthumb")

# ABI Selection
if(FPU STREQUAL "NO_FPU")
    list(APPEND _FLAGS "-mfloat-abi=soft")
else()
    list(APPEND _FLAGS "-mfloat-abi=hard")
    if(CPU_BASE STREQUAL "cortex-m55")
        list(APPEND _FLAGS "-mfpu=fpv5-sp-d16")
    endif()
endif()

if(SECURE STREQUAL "Secure")
    list(APPEND _FLAGS "-mcmse")
endif()

if(BYTE_ORDER STREQUAL "Big-endian")
    list(APPEND _FLAGS "-mbig-endian")
else()
    list(APPEND _FLAGS "-mlittle-endian")
endif()

string(REPLACE ";" " " LLVM_ARCH_FLAGS "${_FLAGS}")
set(LLVM_ARCH_FLAGS "${LLVM_ARCH_FLAGS}" CACHE STRING "LLVM architecture flags" FORCE)

# Global Flag Initialization
set(COMMON_TARGET_FLAGS "--target=arm-none-eabi --gcc-toolchain=\"${GCC_TOOLCHAIN_ROOT}\"")

set(CMAKE_C_FLAGS_INIT "${COMMON_TARGET_FLAGS} ${LLVM_ARCH_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${COMMON_TARGET_FLAGS} ${LLVM_ARCH_FLAGS}")
set(CMAKE_ASM_FLAGS_INIT "${COMMON_TARGET_FLAGS} ${LLVM_ARCH_FLAGS}")

set(CC_CPU "${LLVM_ARCH_FLAGS}" CACHE INTERNAL "")
set(CXX_CPU "${LLVM_ARCH_FLAGS}" CACHE INTERNAL "")
# LD_CPU represents toolchain-derived ABI/architecture flags applied during the link stage.
set(LD_CPU "${LLVM_ARCH_FLAGS}" CACHE INTERNAL "") 
set(ASM_CPU "${LLVM_ARCH_FLAGS}" CACHE INTERNAL "")

# Inclusion and Linker paths
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES
  ${CPP_INC}
  ${CPP_INC_FIXED}
  ${CPP_INC_CXX}
  ${CPP_INC_CXX_TARGET}
)

# CMake Toolchain Setup
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_CROSSCOMPILING TRUE)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_C_COMPILER "${CC}")
set(CMAKE_CXX_COMPILER "${CXX}")
set(CMAKE_ASM_COMPILER "${AS}")
set(CMAKE_OBJCOPY "${OC}")

if(TOOLCHAIN_ROOT AND NOT TOOLCHAIN_ROOT STREQUAL "")
  set(CMAKE_LINKER "${TOOLCHAIN_ROOT}/ld.lld${EXT}" CACHE FILEPATH "Linker")
  set(CMAKE_AR "${TOOLCHAIN_ROOT}/llvm-ar${EXT}" CACHE FILEPATH "Archiver")
  set(CMAKE_RANLIB "${TOOLCHAIN_ROOT}/llvm-ranlib${EXT}" CACHE FILEPATH "Ranlib")
else()
  set(CMAKE_LINKER "ld.lld" CACHE FILEPATH "Linker")
  set(CMAKE_AR "llvm-ar" CACHE FILEPATH "Archiver")
  set(CMAKE_RANLIB "llvm-ranlib" CACHE FILEPATH "Ranlib")
endif()