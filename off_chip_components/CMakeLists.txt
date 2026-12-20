# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Off-Chip-Components - CMakeLists.txt

# ------------------------------------------------------------------------------
# Gate off_chip_components module based on selected components
# ------------------------------------------------------------------------------
set(_OFF_CHIP_COMPONENTS_ENABLED FALSE)

if(DEFINED CONFIG_MODULE_IMAGE_SENSOR_ENABLED AND CONFIG_MODULE_IMAGE_SENSOR_ENABLED)
	set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_IO_EXPANDER_ENABLED AND CONFIG_MODULE_IO_EXPANDER_ENABLED)
	set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_PMIC_ENABLED AND CONFIG_MODULE_PMIC_ENABLED)
	set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_POWER_MON_ENABLED AND CONFIG_MODULE_POWER_MON_ENABLED)
	set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_XSPI_FLASH_ENABLED AND CONFIG_MODULE_XSPI_FLASH_ENABLED)
	set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_DHL_DDR_ENABLED AND CONFIG_MODULE_DHL_DDR_ENABLED)
    set(_OFF_CHIP_COMPONENTS_ENABLED TRUE)
endif()

if(NOT _OFF_CHIP_COMPONENTS_ENABLED)
	message(STATUS "Skipping off_chip_components directory; all supported modules are disabled")
	return()
endif()

message(STATUS "Including off_chip_components module (at least one off-chip component enabled)")

# Always create off_chip_components library (allow empty)
add_library(off_chip_components STATIC "")
add_library(syna::off_chip_components ALIAS off_chip_components)

set_target_properties(off_chip_components PROPERTIES
    OUTPUT_NAME "off_chip_components"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(off_chip_components PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(off_chip_components PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(off_chip_components PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

target_include_directories(off_chip_components PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/off_chip_components>
)

# ------ off_chip_components auto-discovery ------
file(GLOB offchip_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(offchip_dir ${offchip_dirs})

    if(NOT IS_DIRECTORY "${offchip_dir}")
        continue()
    endif()

    get_filename_component(offchip_name "${offchip_dir}" NAME)

    if(offchip_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${offchip_name}" OFFCHIP_UC)

    set(CONFIG_VAR "CONFIG_MODULE_${OFFCHIP_UC}_ENABLED")

    # --- Directly evaluate CONFIG_<NAME> ---
    if(NOT ${CONFIG_VAR})
        message(STATUS "Skipping off_chip_component: ${offchip_name} (CONFIG_MODULE_${OFFCHIP_UC}_ENABLED=OFF)")
        continue()
    endif()

    # If it has a CMakeLists.txt, include it
    if(EXISTS "${offchip_dir}/CMakeLists.txt")
        add_subdirectory("${offchip_dir}")
        message(STATUS "Including off_chip_component: ${offchip_name}")
    endif()

endforeach()

# Add stub only if no real source files were added
get_target_property(collected_sources off_chip_components SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

if(NOT real_sources)
    target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/off_chip_component_stub.c
    )
endif()

# -------------------------------
# Export + Install
# -------------------------------
install(TARGETS off_chip_components
EXPORT SynapticsSDKTargets
ARCHIVE DESTINATION lib
INCLUDES DESTINATION include
LIBRARY DESTINATION lib
)

# Install headers (off-chip component headers)
# Install only headers for enabled off-chip components
foreach(offchip_dir ${offchip_dirs})

    if(NOT IS_DIRECTORY "${offchip_dir}")
        continue()
    endif()

    get_filename_component(offchip_name "${offchip_dir}" NAME)

    if(offchip_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${offchip_name}" OFFCHIP_UC)
    set(CONFIG_VAR "CONFIG_MODULE_${OFFCHIP_UC}_ENABLED")

    if(DEFINED ${CONFIG_VAR} AND ${CONFIG_VAR})
        message(STATUS "Installing headers for off_chip_component: ${offchip_name}")
        install(DIRECTORY
            ${offchip_dir}/
            DESTINATION include/off_chip_components/${offchip_name}
            FILES_MATCHING
            PATTERN "*.h"
            PATTERN "*.hpp"
            PATTERN "kconfig"
        )
    else()
        message(STATUS "Skipping headers for disabled off_chip_component: ${offchip_name}")
    endif()
endforeach()

target_link_libraries(off_chip_components PUBLIC sdk_includes)
