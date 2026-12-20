# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - Power Meter - CMakeLists.txt

if(CONFIG_MODULE_PMIC_ENABLED)
    target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/power_mon_ina220.c
        ${CMAKE_CURRENT_LIST_DIR}/power_mon_ina3221.c
        ${CMAKE_CURRENT_LIST_DIR}/power_mon.c
    )
endif()

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/off_chip_components/power_mon>
)