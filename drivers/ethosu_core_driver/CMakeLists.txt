# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - ethosu_core_driver - CMakeLists.txt

target_sources(drivers PRIVATE
${CMAKE_CURRENT_LIST_DIR}/ethosu_device_u55_u65.c
${CMAKE_CURRENT_LIST_DIR}/ethosu_driver.c
${CMAKE_CURRENT_LIST_DIR}/ethosu_pmu.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/ethosu_core_driver>
)
