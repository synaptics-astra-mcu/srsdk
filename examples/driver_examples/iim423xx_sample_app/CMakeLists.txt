# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.22)

# ==============================================================================
#  iim423xx Sample App - Standalone Build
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

if(BUILD STREQUAL "SRSDK")
    message(STATUS "Configuring SRSDK library build")
endif()

# =============================================================================
# 2. Board Configuration (Auto-detected from SDK config)
# =============================================================================
include(${TOOLS_DIR}/cmake/ParseConfigHeader.cmake)

# =============================================================================
# 3. Parse Configurations
# =============================================================================
include(${TOOLS_DIR}/cmake/example_config_setup.cmake)
setup_configs()

# ==============================================================================
# 4. Core Target Identification
# ==============================================================================

include(${TOOLS_DIR}/cmake/case_handler.cmake)

# Auto-detect target and derive SYNA_CORE/SYNA_CPU if not already set
include(${TOOLS_DIR}/cmake/example_target_detector.cmake)
detect_target_config()

set(TARGET ${CONFIG_PROJECT}_${CONFIG_BUILD_TYPE})
set(CPU    "${CONFIG_SYNA_CPU}")
set(FPU    "${CONFIG_SYNA_FPU}")

# Board is now extracted from CONFIG_BOARD
set(CONFIG_BOARD_UPPER ${CONFIG_BOARD})
string(TOUPPER ${CONFIG_BOARD_UPPER} CONFIG_BOARD_UPPER)

include(${TOOLS_DIR}/cmake/toolchain.cmake)
include(${TOOLS_DIR}/cmake/example_flags.cmake)

# =============================================================================
# 5. Setup Conditional Features
# =============================================================================
if(CONFIG_SYNA_CPU_HAS_DSP)
    set(DSP DSP)
endif()

if(CONFIG_TZ)
    set(TZ TZ)
endif()

if(CONFIG_SECURE)
    set(SECURE Secure)
endif()

set(MVE ${CONFIG_SYNA_MVE})
set(BYTE_ORDER ${CONFIG_BYTE_ORDER})

if(CONFIG_SYNA_ARM_CMSE_ENABLED)
    set(CMSE_LIB "${TARGET}_CMSE_Lib.o")
endif()

# ==============================================================================
# 6. Extract current git commit hash and timestamp
# ==============================================================================
include(${TOOLS_DIR}/cmake/get_git_info.cmake)
get_git_info()

# ==============================================================================
# 7. App Output Directory Definition (in app directory, not examples/)
# ==============================================================================

set(OUT_DIR_BASE ${CMAKE_CURRENT_LIST_DIR}/out/${TARGET})

# =============================================================================
# 8. Build Configuration
# =============================================================================
include(${TOOLS_DIR}/cmake/example_build_config.cmake)

# =============================================================================
# 9. Toolchain Configuration
# =============================================================================
include(${TOOLS_DIR}/cmake/toolchain_setup.cmake)
setup_toolchain(${CONFIG_COMPILER})

if(${BUILD} STREQUAL "SRSDK")
    include("${SRSDK_DIR}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake")
else()
    if(NOT EXISTS "${INSTALL_ROOT}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake")
        message(FATAL_ERROR
            "Toolchain config not found in INSTALL_ROOT: "
            "${INSTALL_ROOT}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake"
        )
    endif()
    include("${INSTALL_ROOT}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake")
endif()

# ==============================================================================
# 10. Global Compiler, Assembler, and Linker Flags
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

# =============================================================================
# 11. SDK Library Build
# =============================================================================
if(${BUILD} STREQUAL "SRSDK")
    message(STATUS "Building SRSDK libraries for this application")

    project(srsdk_lib LANGUAGES ASM C CXX)

    add_subdirectory("${SRSDK_DIR}" "${CMAKE_BINARY_DIR}/srsdk_build")

    if(CONFIG_USE_CUSTOM_FREERTOS_CONFIG)
        set(FREERTOS_CONFIG_DIR "${CMAKE_CURRENT_LIST_DIR}/config" CACHE PATH "FreeRTOS config directory")
        target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${FREERTOS_CONFIG_DIR}>
        )
    endif()

    # No subdirectories.cmake needed - this is a single app
endif()

# =============================================================================
# 12. Application Build
# =============================================================================
if(${BUILD} STREQUAL "EXAMPLE")
    message(STATUS "Building iim423xx Sample App application using SynapticsSDK package")

    # Setup project
    project(${TARGET} LANGUAGES ASM C CXX)

    # Per-app cache toggle. Default ON for reproducible, relocatable builds.
    option(USE_APP_CACHE "Use per-app minimal cache of SDK artifacts (headers/libs)" ON)

    # Strict preinstalled SDK checks.
    set(_sdk_required_paths
        "${INSTALL_ROOT}/config.h"
        "${INSTALL_ROOT}/include"
        "${INSTALL_ROOT}/lib"
        "${INSTALL_ROOT}/tools/cmake/${CONFIG_TOOLCHAIN}.cmake"
        "${INSTALL_ROOT}/lib/cmake/SynapticsSDK/SynapticsSDKTargets.cmake"
    )
    foreach(_req IN LISTS _sdk_required_paths)
        if(NOT EXISTS "${_req}")
            message(FATAL_ERROR "Required preinstalled SDK artifact missing: ${_req}")
        endif()
    endforeach()

    file(GLOB _sdk_libs_a "${INSTALL_ROOT}/lib/*.a")
    file(GLOB _sdk_libs_lib "${INSTALL_ROOT}/lib/*.lib")
    if(NOT _sdk_libs_a AND NOT _sdk_libs_lib)
        message(FATAL_ERROR "No SDK libraries found under ${INSTALL_ROOT}/lib")
    endif()

    find_package(SynapticsSDK 1.0 REQUIRED CONFIG
        PATHS "${INSTALL_ROOT}"
        NO_DEFAULT_PATH
    )

    macro(link_if_exists target_name)
        if(TARGET ${target_name})
            target_link_libraries(${TARGET} PRIVATE ${target_name})
        endif()
    endmacro()

    # --------------------------------------------------------------------------
    # Linker script selection (example-side, from INSTALL_ROOT)
    # --------------------------------------------------------------------------
    include(${TOOLS_DIR}/cmake/example_linker_setup.cmake)
    setup_example_linker_scripts(${CONFIG_PROJECT} ${CONFIG_SYNA_CORE})

    # --------------------------------------------------------------------------
    # Create the executable
    # --------------------------------------------------------------------------
    add_executable(${TARGET})

    # Include the target sources
    include(${CMAKE_SOURCE_DIR}/src.cmake)

    # --------------------------------------------------------------------------
    # Application-local SDK cache (hash-based)
    # --------------------------------------------------------------------------
    if(USE_APP_CACHE)
        # Collect SDK inputs under INSTALL_ROOT to fingerprint
        file(GLOB_RECURSE SDK_HEADERS "${INSTALL_ROOT}/include/*")
        file(GLOB SDK_LIBS_A "${INSTALL_ROOT}/lib/*.a")
        file(GLOB SDK_LIBS_LIB "${INSTALL_ROOT}/lib/*.lib")
        set(SDK_LIBS ${SDK_LIBS_A} ${SDK_LIBS_LIB})
        file(GLOB SDK_TOOLCHAINS "${INSTALL_ROOT}/tools/cmake/*.cmake")
        set(SDK_INPUTS "${INSTALL_ROOT}/config.h" ${SDK_HEADERS} ${SDK_LIBS} ${SDK_TOOLCHAINS})
        list(SORT SDK_INPUTS)

        # Reconfigure when any SDK input changes
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${SDK_INPUTS})

        # Compute a stable content hash over SDK inputs
        set(_per_file_hashes "")
        foreach(f IN LISTS SDK_INPUTS)
            if(EXISTS "${f}")
                file(SHA256 "${f}" h)
                set(_per_file_hashes "${_per_file_hashes}${h}\n")
            endif()
        endforeach()

        set(_hash_salt "${TARGET}|${EXAMPLE_DEFCONFIG}|${_DEF_TXT}")

        if(CONFIG_COMPILER STREQUAL "ac6")
            set(_toolchain_kind "AC6")
        elseif(CONFIG_COMPILER STREQUAL "gcc")
            set(_toolchain_kind "GCC")
        elseif(CONFIG_COMPILER STREQUAL "llvm")
            set(_toolchain_kind "LLVM")
        else()
            set(_toolchain_kind "UNKNOWN")
        endif()
        set(_toolchain_salt "${_toolchain_kind}|${CMAKE_C_COMPILER_ID}|${CMAKE_C_COMPILER_VERSION}|${REGISTERED_TOOLCHAIN_ROOT}")
        string(SHA256 SDK_HASH "${_per_file_hashes}${_hash_salt}${_toolchain_salt}")

        # App-local cache directories
        set(APP_CACHE "${CMAKE_BINARY_DIR}/srsdk_build/.cache")
        set(CACHE_INC "${APP_CACHE}/include")
        set(CACHE_LIB "${APP_CACHE}/lib")
        set(SDK_HASH_FILE "${APP_CACHE}/hash")

        # Generate cache update script
        set(UPDATE_CACHE_SCRIPT "${CMAKE_BINARY_DIR}/update_cache.cmake")
        file(WRITE "${UPDATE_CACHE_SCRIPT}"
            "cmake_minimum_required(VERSION 3.22)\n"
            "set(APP_CACHE \"${APP_CACHE}\")\n"
            "set(CACHE_INC \"${CACHE_INC}\")\n"
            "set(CACHE_LIB \"${CACHE_LIB}\")\n"
            "set(INSTALL_ROOT \"${INSTALL_ROOT}\")\n"
            "set(SDK_HASH_FILE \"${SDK_HASH_FILE}\")\n"
            "set(NEW_HASH \"${SDK_HASH}\")\n"
            "file(MAKE_DIRECTORY \"${APP_CACHE}\")\n"
            "set(DO_COPY TRUE)\n"
            "if(EXISTS \"${SDK_HASH_FILE}\")\n"
            "  file(READ \"${SDK_HASH_FILE}\" OLD_HASH)\n"
            "  if(OLD_HASH STREQUAL NEW_HASH)\n"
            "    set(DO_COPY FALSE)\n"
            "  endif()\n"
            "endif()\n"
            "file(GLOB CACHED_A \"${CACHE_LIB}/*.a\")\n"
            "file(GLOB CACHED_LIB \"${CACHE_LIB}/*.lib\")\n"
            "if(NOT CACHED_A AND NOT CACHED_LIB)\n"
            "  set(DO_COPY TRUE)\n"
            "endif()\n"
            "if(DO_COPY)\n"
            "  message(STATUS \"[sdk_cache] Refreshing cache: copying headers and libs\")\n"
            "  file(REMOVE_RECURSE \"${CACHE_INC}\")\n"
            "  file(REMOVE_RECURSE \"${CACHE_LIB}\")\n"
            "  file(MAKE_DIRECTORY \"${CACHE_INC}\")\n"
            "  file(MAKE_DIRECTORY \"${CACHE_LIB}\")\n"
            "  message(STATUS \"[sdk_cache] Copying headers -> ${CACHE_INC}\")\n"
            "  file(COPY \"${INSTALL_ROOT}/include/\" DESTINATION \"${CACHE_INC}\")\n"
            "  file(GLOB LIBS_A \"${INSTALL_ROOT}/lib/*.a\")\n"
            "  file(GLOB LIBS_LIB \"${INSTALL_ROOT}/lib/*.lib\")\n"
            "  if(LIBS_A)\n"
            "    list(LENGTH LIBS_A _nA)\n"
            "    message(STATUS \"[sdk_cache] Copying \${_nA} *.a libs -> ${CACHE_LIB}\")\n"
            "    foreach(f IN LISTS LIBS_A)\n"
            "      message(STATUS \"[sdk_cache]   + \${f}\")\n"
            "    endforeach()\n"
            "    file(COPY \${LIBS_A} DESTINATION \"${CACHE_LIB}\")\n"
            "  endif()\n"
            "  if(LIBS_LIB)\n"
            "    list(LENGTH LIBS_LIB _nLIB)\n"
            "    message(STATUS \"[sdk_cache] Copying \${_nLIB} *.lib libs -> ${CACHE_LIB}\")\n"
            "    foreach(f IN LISTS LIBS_LIB)\n"
            "      message(STATUS \"[sdk_cache]   + \${f}\")\n"
            "    endforeach()\n"
            "    file(COPY \${LIBS_LIB} DESTINATION \"${CACHE_LIB}\")\n"
            "  endif()\n"
            "  if(NOT LIBS_A AND NOT LIBS_LIB)\n"
            "    message(WARNING \"[sdk_cache] No SDK libraries found under ${INSTALL_ROOT}/lib to copy\")\n"
            "  endif()\n"
            "  file(WRITE \"${SDK_HASH_FILE}\" \"${SDK_HASH}\")\n"
            "  message(STATUS \"[sdk_cache] Cache updated. Hash=${SDK_HASH}\")\n"
            "else()\n"
            "  message(STATUS \"[sdk_cache] Cache up-to-date. Skipping copy. Hash=${SDK_HASH}\")\n"
            "endif()\n"
        )

        # Target to ensure cache exists and is up-to-date
        set(CACHE_STAMP "${APP_CACHE}/.cache.stamp")
        add_custom_command(OUTPUT "${CACHE_STAMP}"
            COMMAND ${CMAKE_COMMAND} -P "${UPDATE_CACHE_SCRIPT}"
            COMMAND ${CMAKE_COMMAND} -E touch "${CACHE_STAMP}"
            DEPENDS "${UPDATE_CACHE_SCRIPT}"
            COMMENT "Refreshing app-local SDK cache only when SDK content changes"
            VERBATIM
        )
        add_custom_target(sdk_cache DEPENDS "${CACHE_STAMP}")

        if(DEFINES)
            target_compile_definitions(${TARGET} PRIVATE ${DEFINES})
            message(STATUS "SDK INTERFACE definitions applied: ${DEFINES}")
        endif()

        # Prefer cache includes
        target_include_directories(${TARGET} PRIVATE "${CACHE_INC}" "${INSTALL_ROOT}/include")
    else()
        # No app cache: build directly from install root
        if(DEFINES)
            target_compile_definitions(${TARGET} PRIVATE ${DEFINES})
        endif()

        target_include_directories(${TARGET} PRIVATE "${INSTALL_ROOT}/include")
    endif()

    target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR})

    # ==============================================================================
    # Linker Configuration
    # ==============================================================================
    separate_arguments(LD_CPU_LIST UNIX_COMMAND "${LD_CPU}")
    separate_arguments(LD_SECURE_LIST UNIX_COMMAND "${LD_SECURE}")
    separate_arguments(LD_FLAGS_GLOBAL_LIST UNIX_COMMAND "${LD_FLAGS_GLOBAL_STR}")
    separate_arguments(LD_FLAGS_LIST UNIX_COMMAND "${LD_FLAGS}")
    separate_arguments(LD_SCRIPT_LIST UNIX_COMMAND "${LD_SCRIPT}")
    string(REPLACE "\\" "" LD_SCRIPT "${LD_SCRIPT}")

    if(CONFIG_COMPILER STREQUAL "ac6")
        target_link_options(${TARGET} PRIVATE
            ${LD_CPU_LIST}
            ${LD_SECURE_LIST}
            ${LD_FLAGS_GLOBAL_LIST}
            ${LD_FLAGS_LIST}
            "--scatter=${LD_SCRIPT_LIST}"
        )
    elseif(CONFIG_COMPILER STREQUAL "gcc")
        target_link_options(${TARGET} PRIVATE
            ${LD_CPU_LIST}
            ${LD_SECURE_LIST}
            ${LD_FLAGS_GLOBAL_LIST}
            ${LD_FLAGS_LIST}
            "-T${LD_SCRIPT}"
        )
    elseif(CONFIG_COMPILER STREQUAL "llvm")
        target_link_options(${TARGET} PRIVATE
            ${LD_CPU_LIST}
            ${LD_SECURE_LIST}
            ${LD_FLAGS_GLOBAL_LIST}
            ${LD_FLAGS_LIST}
            ${LLVM_ARCH_FLAGS}
            "${LD_SCRIPT}"
            "-L${GCC_GCC_LIB_SUBARCH}"
            "-L${ARM_EABI_LIB_SUBARCH}"
        )
    endif()

    message(STATUS "Using linker script: ${LD_SCRIPT}")

    # ==============================================================================
    # SDK Libraries
    # ==============================================================================
    if(NOT TARGET syna::sdk_includes)
        message(FATAL_ERROR "Missing required SDK target: syna::sdk_includes")
    endif()
    target_link_libraries(${TARGET} PRIVATE syna::sdk_includes)
    link_if_exists(syna::AI)
    link_if_exists(syna::os)
    link_if_exists(syna::soc)
    link_if_exists(syna::drivers)
    link_if_exists(syna::third_party)
    link_if_exists(syna::utilities)
    link_if_exists(syna::board)
    link_if_exists(syna::off_chip_components)

    # Link additional libraries if specified
    if(LIB_FILES)
        target_link_libraries(${TARGET} PRIVATE ${LIB_FILES})
    endif()

    file(GLOB SRSDK_LIB_FILES_A "${INSTALL_ROOT}/lib/*.a")
    file(GLOB SRSDK_LIB_FILES_LIB "${INSTALL_ROOT}/lib/*.lib")
    list(SORT SRSDK_LIB_FILES_A)
    list(SORT SRSDK_LIB_FILES_LIB)

    # Filter out libtests.a / tests.lib for non-unittest builds
    if(CONFIG_BUILD_MODE STREQUAL "unittestdebug")
        message(STATUS "Including test libraries for UNITY_TEST build type")
    else()
        list(FILTER SRSDK_LIB_FILES_A EXCLUDE REGEX ".*/libtests\\.a$")
        list(FILTER SRSDK_LIB_FILES_LIB EXCLUDE REGEX ".*/tests\\.lib$")
    endif()

    # Set linker options
    if(CONFIG_COMPILER STREQUAL "ac6")
        set(SRSDK_LIB_FILES ${SRSDK_LIB_FILES_LIB} ${BT_LIB_FILES} ${SEC_LIB_FILES})
        target_link_options(${TARGET} PRIVATE ${SRSDK_LIB_FILES} ${LIB_FILES})
    elseif(CONFIG_COMPILER STREQUAL "gcc")
        set(SRSDK_LIB_FILES ${SRSDK_LIB_FILES_A} ${BT_LIB_FILES} ${SEC_LIB_FILES})
        target_link_options(${TARGET} PRIVATE
            -Wl,--whole-archive
            ${SRSDK_LIB_FILES} ${LIB_FILES}
            -Wl,--no-whole-archive
        )
    elseif(CONFIG_COMPILER STREQUAL "llvm")
        set(SRSDK_LIB_FILES ${SRSDK_LIB_FILES_A} ${BT_LIB_FILES} ${SEC_LIB_FILES})
        target_link_options(${TARGET} PRIVATE
            -Wl,--whole-archive
            ${SRSDK_LIB_FILES} ${LIB_FILES}
            -Wl,--no-whole-archive
        )
    endif()

    set(SRSDK_LIB_FILES_NORMAL ${MHD_LIB} ${WL_LIB})
    target_link_libraries(${TARGET} PRIVATE ${SRSDK_LIB_FILES_NORMAL})

    unset(MHD_LIB CACHE)
    unset(WL_LIB CACHE)
    unset(BT_LIB_FILES CACHE)

    # Ensure dependencies
    if(USE_APP_CACHE)
        add_dependencies(${TARGET} sdk_cache)
    endif()

    # ==============================================================================
    # Output Artifacts
    # ==============================================================================
    if(CONFIG_COMPILER STREQUAL "ac6")
        set_target_properties(${TARGET} PROPERTIES
            PREFIX ""
            SUFFIX ".axf"
            OUTPUT_NAME "${TARGET}"
            RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR}
            LINK_DEPENDS ${LD_SCRIPT}
        )
        add_custom_command(TARGET ${TARGET} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} --bin --output ${OUT_DIR}/${TARGET}.bin $<TARGET_FILE:${TARGET}>
            COMMENT "Generating binary file from ${TARGET}"
        )
    elseif(CONFIG_COMPILER STREQUAL "gcc")
        set_target_properties(${TARGET} PROPERTIES
            PREFIX ""
            SUFFIX ".elf"
            OUTPUT_NAME "${TARGET}"
            RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR}
            LINK_DEPENDS ${LD_SCRIPT}
        )
        add_custom_command(TARGET ${TARGET} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET}> ${OUT_DIR}/${TARGET}.bin
            COMMENT "Generating binary file from ${TARGET}"
        )
    elseif(CONFIG_COMPILER STREQUAL "llvm")
        set_target_properties(${TARGET} PROPERTIES
            PREFIX ""
            SUFFIX ".elf"
            OUTPUT_NAME "${TARGET}"
            RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR}
            LINK_DEPENDS ${LD_SCRIPT}
        )
        add_custom_command(TARGET ${TARGET} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET}> ${OUT_DIR}/${TARGET}.bin
            COMMENT "Generating binary file from ${TARGET}"
        )
    endif()

endif()
