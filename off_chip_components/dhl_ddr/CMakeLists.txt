# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK off_chip_components - DHL DDR - CMakeLists.txt

target_sources(off_chip_components PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/dhl_lib.c
)

set(_DDR_LIBDIR "${CMAKE_CURRENT_LIST_DIR}/libs")  # default


if (CONFIG_DDR_TYPE_DDR4)
    set(_DDR_LIBDIR "${CMAKE_CURRENT_LIST_DIR}/libs/ddr4")
elseif (CONFIG_DDR_TYPE_DDR3)
    set(_DDR_LIBDIR "${CMAKE_CURRENT_LIST_DIR}/libs/ddr3")
elseif (CONFIG_DDR_TYPE_LPDDR4)
    set(_DDR_LIBDIR "${CMAKE_CURRENT_LIST_DIR}/libs/lpddr4")
endif()

find_library(DHL_M52_LIB
    NAMES dhl_m52 dhl_m52
    PATHS "${_DDR_LIBDIR}"
    NO_DEFAULT_PATH
)

if (NOT DHL_M52_LIB)
    message(DHL_M52_LIB)
    message(FATAL_ERROR "dhl_m52 library not found in ${_DDR_LIBDIR}")
endif()

target_link_libraries(off_chip_components PUBLIC ${DHL_M52_LIB})

install(DIRECTORY
    ${CMAKE_CURRENT_LIST_DIR}/libs/
    DESTINATION prebuilt/dhl_ddr/libs
    FILES_MATCHING
    PATTERN "*.a"
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/param_tbl>
    $<INSTALL_INTERFACE:include/off_chip_components/dhl_ddr>
    $<INSTALL_INTERFACE:include/off_chip_components/dhl_ddr/param_tbl>
)
