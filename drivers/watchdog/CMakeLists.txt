# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - watchdog - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/watchdog.c
    ${CMAKE_CURRENT_LIST_DIR}/watchdog_lld.c
)

if(CONFIG_MODULE_WATCHDOG_SLOWCLK_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/watchdog_lld_slowclk.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/watchdog>
)
