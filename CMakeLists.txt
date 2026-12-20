# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.22)
# ==============================================================================
#  Synaptics SRSDK – Top-Level CMake (Multi-Core Aware)
# ==============================================================================

# ==============================================================================
# 1. SDK Environment Validation
# ==============================================================================

if(DEFINED ENV{SRSDK_DIR})
    file(TO_CMAKE_PATH "$ENV{SRSDK_DIR}" SRSDK_DIR)
else()
    message(FATAL_ERROR
        "Environment variable SRSDK_DIR is not set. "
        "Please define it before invoking CMake."
    )
endif()

# ==============================================================================
# 2. Parse Kconfig Output (config.h)
# ==============================================================================

include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/ParseConfigHeader.cmake)
parse_config_header(${CMAKE_SOURCE_DIR}/build/config.h)

include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/case_handler.cmake)

# --------------------------------------------------
# CONFIG_BUILD_TYPE override from CMake invocation
# --------------------------------------------------
if(NOT DEFINED CURRENT_BUILD_TYPE)
    message(FATAL_ERROR "CONFIG_BUILD_TYPE not provided")
endif()

set(CURRENT_BUILD_TYPE "${CURRENT_BUILD_TYPE}")

# --------------------------------------------------
# Derive SYNA_CORE from BUILD_TYPE
# --------------------------------------------------

# Auto-detect target and derive SYNA_CORE/SYNA_CPU if not already set
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/target_detector.cmake)
detect_target_config()

set(TARGET ${CONFIG_PROJECT}_${CURRENT_BUILD_TYPE})
set(CPU    "${CONFIG_SYNA_CPU}")
set(FPU    "${CONFIG_SYNA_FPU}")

# ==============================================================================
# 3. Core CMake Utility Modules
# ==============================================================================

include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/toolchain_setup.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/linker_setup.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/toolchain.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/flags.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/get_git_info.cmake)

# ==============================================================================
# 4. Setup Conditional Features
# ==============================================================================

if(CONFIG_SYNA_CPU_HAS_DSP)
    set(DSP DSP)
endif()

if(CONFIG_TZ)
    set(TZ TZ)
endif()

if(CONFIG_SECURE)
    set(SECURE Secure)
endif()

set(MVE        ${CONFIG_SYNA_MVE})
set(BYTE_ORDER ${CONFIG_BYTE_ORDER})

if(CONFIG_SYNA_ARM_CMSE_ENABLED)
    set(CMSE_LIB "${TARGET}_CMSE_Lib.o")
endif()

# ==============================================================================
# 5. Global Output Directory Definition
# ==============================================================================

set(OUT_DIR_BASE ${CMAKE_SOURCE_DIR}/out/${TARGET})
set(OUT_DIR_TFLM ${CMAKE_SOURCE_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro)

# ==============================================================================
# 6. Extract current git commit hash and timestamp for standalone SDK Builds
# ==============================================================================

# Get Git commit hash
get_git_info()

# ==============================================================================
# 7. Linker Script Selection
# ------------------------------------------------------------------------------
# Selects and configures the global LD_SCRIPT based on build type
# ==============================================================================

if(CONFIG_BUILD_TYPE STREQUAL "${CONFIG_SYNA_CORE}_fw")
    setup_linker(${CONFIG_PROJECT_UPPER} ${CONFIG_SYNA_CORE})
elseif(CONFIG_BUILD_TYPE STREQUAL "bootloader")
    setup_linker_bl(${CONFIG_PROJECT_UPPER})
elseif(CONFIG_BUILD_TYPE STREQUAL "tflite_micro")
    setup_linker_tflm()
endif()

# ==============================================================================
# 8. Build Configuration Finalization
# ------------------------------------------------------------------------------
# Consumes LD_SCRIPT and applies flags, defines, and output paths
# ==============================================================================
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/build_config.cmake)

# ==============================================================================
# 9. Toolchain Configuration
# ==============================================================================

setup_toolchain(${CONFIG_COMPILER})
include(${CMAKE_CURRENT_LIST_DIR}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake)

# ==============================================================================
# 10. Project Declaration
# ==============================================================================

project(${TARGET} LANGUAGES ASM C CXX)

# ==============================================================================
# 11. Global Compiler, Assembler, and Linker Flags
# ==============================================================================

string(JOIN " " CC_FLAGS_GLOBAL_STR  ${CC_FLAGS_GLOBAL})
string(JOIN " " CXX_FLAGS_GLOBAL_STR ${CXX_FLAGS_GLOBAL})
string(JOIN " " LD_FLAGS_GLOBAL_STR  ${LD_FLAGS_GLOBAL})
string(JOIN " " ASM_FLAGS_STR        ${ASM_FLAGS})

set(CMAKE_ASM_FLAGS
    "${ASM_CPU} ${ASM_BYTE_ORDER} ${ASM_DEFINES} ${ASM_FLAGS_STR}"
)

set(CMAKE_C_FLAGS
    "${CC_CPU} ${CC_BYTE_ORDER} ${CC_DEFINES} ${CC_SECURE} \
    ${CC_FLAGS} ${CC_FLAGS_GLOBAL_STR} ${CC_SYS_INC_PATHS}"
)

set(CMAKE_CXX_FLAGS
    "${CXX_CPU} ${CXX_BYTE_ORDER} ${CXX_DEFINES} ${CXX_SECURE} \
    ${CXX_FLAGS} ${CXX_FLAGS_GLOBAL_STR} ${CXX_SYS_INC_PATHS}"
)

set(GLOBAL_LINK_FLAGS
    "${LD_CPU} ${_LS}\"${LD_SCRIPT}\" ${LD_SECURE} \
    ${LD_FLAGS_GLOBAL_STR} ${LD_FLAGS}"
)

set(CMAKE_CXX_LINK_FLAGS "${CMAKE_CXX_LINK_FLAGS} ${GLOBAL_LINK_FLAGS}")

set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} ${GLOBAL_LINK_FLAGS}")

# ==============================================================================
# 12. SDK Library Build (Non–TensorFlow Targets)
# ==============================================================================

if(NOT CONFIG_BUILD_TYPE STREQUAL "tflite_micro")


    # SDK Interface Target
    add_library(sdk_includes INTERFACE)
    add_library(syna::sdk_includes ALIAS sdk_includes)

    if(DEFINES)
        target_compile_definitions(sdk_includes INTERFACE ${DEFINES})
        message(STATUS "SDK INTERFACE definitions applied: ${DEFINES}")
    endif()

    # SDK Export Configuration
    install(EXPORT SynapticsSDKTargets
        FILE SynapticsSDKTargets.cmake
        NAMESPACE syna::
        DESTINATION lib/cmake/SynapticsSDK
    )

    include(CMakePackageConfigHelpers)

    configure_package_config_file(
        ${CMAKE_CURRENT_LIST_DIR}/tools/cmake/SynapticsSDKConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/SynapticsSDKConfig.cmake
        INSTALL_DESTINATION lib/cmake/SynapticsSDK
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/SynapticsSDKConfigVersion.cmake
        VERSION 1.0.0
        COMPATIBILITY SameMajorVersion
    )

    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/SynapticsSDKConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/SynapticsSDKConfigVersion.cmake
        DESTINATION lib/cmake/SynapticsSDK
    )


    # SDK Component Discovery
    file(GLOB subdirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

    foreach(subdir ${subdirs})
        if(IS_DIRECTORY "${subdir}")
            get_filename_component(dir_name "${subdir}" NAME)

            if(dir_name MATCHES "^(build|out|examples|docs|tools|cmake)$")
                continue()
            endif()

            if(EXISTS "${subdir}/CMakeLists.txt")
                message(STATUS "Including SDK module: ${dir_name}")
                add_subdirectory(${dir_name})
            endif()
        endif()
    endforeach()


    # Installation Artifacts
    install(FILES ${CMAKE_SOURCE_DIR}/build/config.h DESTINATION .)

    install(TARGETS sdk_includes
        EXPORT SynapticsSDKTargets
        INCLUDES DESTINATION include
    )

    install(FILES
        ${CMAKE_CURRENT_LIST_DIR}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake
        DESTINATION tools/cmake
    )

    install(DIRECTORY
        ${CMAKE_CURRENT_LIST_DIR}/prebuilt/${CONFIG_PROJECT_UPPER}/tflite_micro/
        DESTINATION prebuilt/tflite_micro/libs
        FILES_MATCHING
            PATTERN "*.a"
            PATTERN "*.lib"
    )

endif()

# ==============================================================================
# 13. TensorFlow Lite Micro Build
# ==============================================================================

if(CONFIG_BUILD_TYPE STREQUAL "tflite_micro")

    add_library(${TARGET})

    if(DEFINES)
        target_compile_definitions(${TARGET} PUBLIC ${DEFINES})
        message(STATUS "TFLM INTERFACE definitions applied: ${DEFINES}")
    endif()

    add_subdirectory(AI/tflite_micro)

    if(CONFIG_COMPILER STREQUAL "ac6")
        set_target_properties(${TARGET} PROPERTIES
            PREFIX ""
            SUFFIX ".lib"
            OUTPUT_NAME "tflm"
            ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR}
        )
    endif()

    if(CONFIG_COMPILER STREQUAL "gcc")
        set_target_properties(${TARGET} PROPERTIES
            PREFIX ""
            SUFFIX ".a"
            OUTPUT_NAME "libtflm"
            ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR}
        )
    endif()

endif()
