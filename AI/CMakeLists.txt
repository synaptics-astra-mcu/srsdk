# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK - AI - CMakeLists.txt

# Check if any AI/NPU-related module is enabled
if(
    (DEFINED CONFIG_MODULE_NPU_ENABLED AND CONFIG_MODULE_NPU_ENABLED) OR
    (DEFINED CONFIG_MODULE_ARM_NPU_ENABLED AND CONFIG_MODULE_ARM_NPU_ENABLED) OR
    (DEFINED CONFIG_MODULE_INFER_JOB_ENABLED AND CONFIG_MODULE_INFER_JOB_ENABLED)
)
    message(STATUS "Including AI module (NPU-related config enabled)")
else()
    message(STATUS "Skipping AI module (no NPU-related config enabled)")
    return()
endif()

# Always create AI library as STATIC (similar to drivers)
add_library(AI STATIC)
add_library(syna::AI ALIAS AI)

# Set output directory for the static library
set_target_properties(AI PROPERTIES
    OUTPUT_NAME "AI"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler (similar to drivers)
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(AI PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(AI PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(AI PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

# Link against 'soc' and 'sdk_includes'
target_link_libraries(AI PUBLIC soc sdk_includes)

# Add base include directory
target_include_directories(AI PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/AI>
)

# --------------------------------------------
# Explicitly handle 'tflite_micro' based on CONFIG_BUILD_TYPE
# --------------------------------------------

# Check if CONFIG_BUILD_TYPE is set to "tflite_micro"
if(CONFIG_BUILD_TYPE STREQUAL "tflite_micro") 
    
    # Include the tflite_micro subdirectory 
    if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/tflite_micro/CMakeLists.txt")
        add_subdirectory(tflite_micro)
        message(STATUS "Including AI component: tflite_micro (Enabled by CONFIG_BUILD_TYPE=${CONFIG_BUILD_TYPE})")
    endif()
endif()

# The public TFLite Micro includes are still exposed via sdk_includes
# for other SDK components that need to use the headers:
target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/tflite_micro>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/tflite_micro/third_party/flatbuffers/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/tflite_micro/third_party/gemmlowp>
    $<INSTALL_INTERFACE:include/AI/tflite_micro>
    $<INSTALL_INTERFACE:include/AI/tflite_micro/third_party/flatbuffers/include>
    $<INSTALL_INTERFACE:include/AI/tflite_micro/third_party/gemmlowp>
)

# --------------------------------------------
# AI component auto-discovery (Standard Logic)
# --------------------------------------------
file(GLOB component_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")
set(_ai_header_install_dirs "")

# The sdk_includes target always exports TFLM include paths.
# Ensure those headers are always installed with the SDK package.
if(IS_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/tflite_micro")
    list(APPEND _ai_header_install_dirs "${CMAKE_CURRENT_LIST_DIR}/tflite_micro")
endif()

foreach(component_dir ${component_dirs})

    if(NOT IS_DIRECTORY "${component_dir}")
        continue()
    endif()

    get_filename_component(component_name "${component_dir}" NAME)

    # Exclude build-related, third_party, and the explicitly-handled 'tflite_micro' directory
    if(component_name MATCHES "^(CMakeFiles|build|out|third_party|tflite_micro)$")
        continue()
    endif()

    string(TOUPPER "${component_name}" COMPONENT_UC)

    # Check for specific component enablement flag (e.g., CONFIG_MODULE_INFER_JOB_ENABLED)
    set(CONFIG_VAR "CONFIG_MODULE_${COMPONENT_UC}_ENABLED")

    # --- Directly evaluate CONFIG_MODULE_<NAME>_ENABLED ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping AI component: ${component_name} (${CONFIG_VAR}=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${component_dir}/CMakeLists.txt")
        add_subdirectory("${component_dir}")
        list(APPEND _ai_header_install_dirs "${component_dir}")
        message(STATUS "Including AI component: ${component_name}")
    endif()

endforeach()

# Link against the namespaced include lib
target_link_libraries(AI PUBLIC sdk_includes)

# Add stub only if no real source files were added
get_target_property(collected_sources AI SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

if(NOT real_sources)
    target_sources(AI PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/ai_stub.c
    )
endif()

# -------------------------------
# Export + Install
# -------------------------------
install(TARGETS AI
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

list(REMOVE_DUPLICATES _ai_header_install_dirs)
foreach(_ai_header_dir IN LISTS _ai_header_install_dirs)
    get_filename_component(_ai_component "${_ai_header_dir}" NAME)
    install(DIRECTORY
        "${_ai_header_dir}/"
        DESTINATION "include/AI/${_ai_component}"
        FILES_MATCHING
        PATTERN "*.hpp"
        PATTERN "*.h"
        PATTERN "kconfig"
    )
endforeach()
