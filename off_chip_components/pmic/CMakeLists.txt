# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - PMIC Driver - CMakeLists.txt

if(CONFIG_MODULE_PMIC_ENABLED)
    target_sources(off_chip_components PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/voltage.c
        ${CMAKE_CURRENT_LIST_DIR}/pmic.c
        ${CMAKE_CURRENT_LIST_DIR}/pmic_sy8827.c
    )
endif()

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/off_chip_components/pmic>
)