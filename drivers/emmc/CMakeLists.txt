# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK Drivers - EMMC - CMakeLists.txt


if(CONFIG_USE_ROM_EMMC_DRIVER)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/rom/wrappers.s
        ${CMAKE_CURRENT_LIST_DIR}/rom/jmpvar.s )
else()
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/sdhc.c)
endif()
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/emmc.c
        ${CMAKE_CURRENT_LIST_DIR}/emmchc.c
    )

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/emmc>
)
