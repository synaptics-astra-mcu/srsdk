# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# CENTRALIZED COMPILER FLAGS - SDK
# ==============================================================================
# This file orchestrates compiler, assembler, and linker flag definitions.
# It selects appropriate flag sets based on:
#   - Build category (FIRMWARE, BOOTLOADER, TFLITE_MICRO)
#   - Project type
#   - Compiler (GCC, LLVM, AC6)
#   - Build mode (RELEASE, DEBUG, UNITESTDEBUG)
# ==============================================================================

# ==============================================================================
# SDK-SPECIFIC INCLUDES
# ==============================================================================

if(BUILD STREQUAL "SRSDK")
    # Config header path
    set(CONFIG_HEADER
        "${CMAKE_SOURCE_DIR}/build/config.h"
    )

    # SDK includes with config header
    set(SRSDK_INCLUDES
        "-include \"${CONFIG_HEADER}\""
    )

    # Add platform device config if NPU is enabled
    if(CONFIG_MODULE_NPU_ENABLED)
        set(PLATFORM_DEVICE_CONFIG
            "${SRSDK_DIR}/soc/${CONFIG_PROJECT_UPPER}/config/platform_device_config.h"
        )

        list(APPEND SRSDK_INCLUDES
            "-include \"${PLATFORM_DEVICE_CONFIG}\""
        )
    endif()
endif()

# ==============================================================================
# INCLUDE BUILD CATEGORY-SPECIFIC FLAG FILES
# ==============================================================================

if(CONFIG_BUILD_CATEGORY STREQUAL "FIRMWARE")
    include(${SRSDK_DIR}/soc/${CONFIG_PROJECT_UPPER}/${CONFIG_SYNA_CORE}/flags.cmake)
endif()

if(CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER")
    include(${SRSDK_DIR}/bootloader/${CONFIG_PROJECT_UPPER}/flags.cmake)
endif()

if(CONFIG_BUILD_CATEGORY STREQUAL "TFLITE_MICRO")
    include(${SRSDK_DIR}/AI/tflite_micro/flags.cmake)
endif()

# ==============================================================================
# FIRMWARE FLAGS - APPEND SDK INCLUDES
# ==============================================================================

if(CONFIG_BUILD_CATEGORY STREQUAL "FIRMWARE")

    # GCC FLAGS
    list(APPEND CC_FLAGS_CORE_GCC_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_GCC_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_GCC_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_GCC_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_GCC_UNITESTDEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_GCC_UNITESTDEBUG ${SRSDK_INCLUDES})

    # LLVM FLAGS
    list(APPEND CC_FLAGS_CORE_LLVM_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_LLVM_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_LLVM_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_LLVM_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_LLVM_UNITESTDEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_LLVM_UNITESTDEBUG ${SRSDK_INCLUDES})

    # AC6 FLAGS
    list(APPEND CC_FLAGS_CORE_AC6_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_AC6_RELEASE ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_AC6_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_AC6_DEBUG ${SRSDK_INCLUDES})
    list(APPEND CC_FLAGS_CORE_AC6_UNITESTDEBUG ${SRSDK_INCLUDES})
    list(APPEND CXX_FLAGS_CORE_AC6_UNITESTDEBUG ${SRSDK_INCLUDES})

endif()

# ==============================================================================
# BOOTLOADER FLAGS - APPEND BOOTLOADER INCLUDES
# ==============================================================================

if(CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER")

    # Bootloader common include flags
    set(BOOTLOADER_INCLUDES
        -include
        ${CMAKE_SOURCE_DIR}/build/config.h
        -Wno-implicit-int
    )

    # GCC FLAGS
    list(APPEND CC_FLAGS_BOOTLOADER_GCC_RELEASE ${BOOTLOADER_INCLUDES})
    list(APPEND CXX_FLAGS_BOOTLOADER_GCC_RELEASE ${BOOTLOADER_INCLUDES})
    list(APPEND CC_FLAGS_BOOTLOADER_GCC_DEBUG ${BOOTLOADER_INCLUDES})
    list(APPEND CXX_FLAGS_BOOTLOADER_GCC_DEBUG ${BOOTLOADER_INCLUDES})

    # AC6 FLAGS
    list(APPEND CC_FLAGS_BOOTLOADER_AC6_RELEASE ${BOOTLOADER_INCLUDES})
    list(APPEND CXX_FLAGS_BOOTLOADER_AC6_RELEASE ${BOOTLOADER_INCLUDES})
    list(APPEND CC_FLAGS_BOOTLOADER_AC6_DEBUG ${BOOTLOADER_INCLUDES})
    list(APPEND CXX_FLAGS_BOOTLOADER_AC6_DEBUG ${BOOTLOADER_INCLUDES})

endif()

# ==============================================================================
# BUILD CONFIGURATION SELECTOR
# ==============================================================================

function(set_build_config project compiler build_type)
    string(TOUPPER "${project}" project_upper)
    string(TOUPPER "${compiler}" compiler_upper)
    string(TOUPPER "${build_type}" build_type_upper)

    # Compose variable names for project-specific flags
    set(flag_prefix "CC_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(cxx_flag_prefix "CXX_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(ld_flag_prefix "LD_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")

    # Fallback to CORE namespace if project-specific variables are not defined
    if(NOT DEFINED ${flag_prefix})
        set(flag_prefix "CC_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()
    if(NOT DEFINED ${cxx_flag_prefix})
        set(cxx_flag_prefix "CXX_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()
    if(NOT DEFINED ${ld_flag_prefix})
        set(ld_flag_prefix "LD_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()

    # Export to parent scope
    set(CC_FLAGS_GLOBAL ${${flag_prefix}} PARENT_SCOPE)
    set(CXX_FLAGS_GLOBAL ${${cxx_flag_prefix}} PARENT_SCOPE)
    set(LD_FLAGS_GLOBAL ${${ld_flag_prefix}} PARENT_SCOPE)
endfunction()
