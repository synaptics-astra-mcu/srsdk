# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - power management - CMakeLists.txt

if (CONFIG_SERVICE_PM_ENABLED)

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/pm_domain.c
    ${CMAKE_CURRENT_LIST_DIR}/pm_core.c
    ${CMAKE_CURRENT_LIST_DIR}/pm_wakeup.c
    ${CMAKE_CURRENT_LIST_DIR}/pm_runtime.c
)

endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/pm>
)

