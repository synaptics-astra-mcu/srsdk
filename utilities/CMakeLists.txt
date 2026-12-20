# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK Utilities - CMakeLists.txt

# ------------------------------------------------------------------------------
# Gate utilities module based on selected components
# ------------------------------------------------------------------------------
set(_UTILITIES_ENABLED FALSE)

if(DEFINED CONFIG_INFRA_BT_ENABLED AND CONFIG_INFRA_BT_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_COMMON_UTILITIES_ENABLED AND CONFIG_INFRA_COMMON_UTILITIES_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_DAP_ENABLED AND CONFIG_INFRA_DAP_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_DATA_FLOW_ENABLED AND CONFIG_INFRA_DATA_FLOW_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_DMEM_ENABLED AND CONFIG_INFRA_DMEM_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_FLASH_AUX_ENABLED AND CONFIG_MODULE_FLASH_AUX_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_FW_UPDATE_ENABLED AND CONFIG_MODULE_FW_UPDATE_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_SERVICE_HOST_API_ENABLED AND CONFIG_SERVICE_HOST_API_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_IMAGE_PARSER_ENABLED AND CONFIG_INFRA_IMAGE_PARSER_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_IMAGE_PROCESSING_ENABLED AND CONFIG_INFRA_IMAGE_PROCESSING_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_LOGGER_ENABLED AND CONFIG_INFRA_LOGGER_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_MAILBOX_ENABLED AND CONFIG_INFRA_MAILBOX_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_NVM_ENABLED AND CONFIG_INFRA_NVM_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_PROFILER_ENABLED AND CONFIG_INFRA_PROFILER_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_REG_LOGGER_ENABLED AND CONFIG_INFRA_REG_LOGGER_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_SHELL_ENABLED AND CONFIG_INFRA_SHELL_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_EPUG_ENABLED AND CONFIG_INFRA_EPUG_ENABLED)
    set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_FWUG_ENABLED AND CONFIG_INFRA_FWUG_ENABLED)
    set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_LOADER_UTILITY_ENABLED AND CONFIG_INFRA_LOADER_UTILITY_ENABLED)
    set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_INFRA_PRINT_ENABLED AND CONFIG_INFRA_PRINT_ENABLED)
    set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_SERVICE_SYNA_ENABLED AND CONFIG_SERVICE_SYNA_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_SYS_EVENT_ENABLED AND CONFIG_MODULE_SYS_EVENT_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_SYS_MNG_ENABLED AND CONFIG_MODULE_SYS_MNG_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_LP_DISP_ENABLED AND CONFIG_MODULE_LP_DISP_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_WIFI_ENABLED AND CONFIG_MODULE_WIFI_ENABLED)
	set(_UTILITIES_ENABLED TRUE)
endif()

if(NOT _UTILITIES_ENABLED)
	message(STATUS "Skipping utilities directory; all supported modules are disabled")
	return()
endif()

message(STATUS "Including utilities module (at least one off-chip component enabled)")

# Always create utilities library (allow empty)
add_library(utilities STATIC)
add_library(syna::utilities ALIAS utilities)

set_target_properties(utilities PROPERTIES
    OUTPUT_NAME "utilities"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(utilities PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(utilities PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(utilities PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

include(${CMAKE_CURRENT_LIST_DIR}/utilities_include.cmake)

# ------ Service auto-discovery ------
file(GLOB utility_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")
set(_utility_header_install_dirs "")

foreach(utility_dir ${utility_dirs})

    if(NOT IS_DIRECTORY "${utility_dir}")
        continue()
    endif()

    get_filename_component(utility_name "${utility_dir}" NAME)

    # Skip non-utility directories
    if(utility_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${utility_name}" UTILITY_UC)

    # Service/Infra/Module enable config
    set(CONFIG_VAR_SERVICE "CONFIG_SERVICE_${UTILITY_UC}_ENABLED")
    set(CONFIG_VAR_INFRA   "CONFIG_INFRA_${UTILITY_UC}_ENABLED")
    set(CONFIG_VAR_MODULE  "CONFIG_MODULE_${UTILITY_UC}_ENABLED")

    # Only include if service, infra, or module is enabled
    set(SERVICE_ENABLED FALSE)
    set(INFRA_ENABLED FALSE)
    set(MODULE_ENABLED FALSE)
    
    if(DEFINED ${CONFIG_VAR_SERVICE} AND ${CONFIG_VAR_SERVICE})
        set(SERVICE_ENABLED TRUE)
    endif()
    
    if(DEFINED ${CONFIG_VAR_INFRA} AND ${CONFIG_VAR_INFRA})
        set(INFRA_ENABLED TRUE)
    endif()

    if(DEFINED ${CONFIG_VAR_MODULE} AND ${CONFIG_VAR_MODULE})
        set(MODULE_ENABLED TRUE)
    endif()

    if(SERVICE_ENABLED OR INFRA_ENABLED OR MODULE_ENABLED)
        if(EXISTS "${utility_dir}/CMakeLists.txt")
            add_subdirectory("${utility_dir}")
            list(APPEND _utility_header_install_dirs "${utility_dir}")
            message(STATUS "Including component: ${utility_name}")
        endif()
    else()
        message(STATUS "Skipping component: ${utility_name}")
    endif()

endforeach()

# Add stub only if no real source files were added
get_target_property(collected_sources utilities SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

if(NOT real_sources)
    target_sources(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/utilities_stub.c
    )
endif()

target_link_libraries(utilities PUBLIC sdk_includes)

# ----------------------------------------
# Install + Export
# ----------------------------------------
install(TARGETS utilities
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

list(REMOVE_DUPLICATES _utility_header_install_dirs)
foreach(_utility_header_dir IN LISTS _utility_header_install_dirs)
    get_filename_component(_utility_name "${_utility_header_dir}" NAME)
    install(DIRECTORY
        "${_utility_header_dir}/"
        DESTINATION "include/utilities/${_utility_name}"
        FILES_MATCHING PATTERN "*.h"
    )
endforeach()

list(FIND _utility_header_install_dirs "${CMAKE_CURRENT_LIST_DIR}/logger" _logger_idx)
if(NOT _logger_idx EQUAL -1)
    install(DIRECTORY
        ${CMAKE_CURRENT_LIST_DIR}/logger/
        DESTINATION include/utilities/logger
        FILES_MATCHING PATTERN "kconfig"
    )
endif()
