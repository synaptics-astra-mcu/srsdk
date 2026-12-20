# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - irq - CMakeLists.txt

set(_irq_arch "${CONFIG_SYNA_ARCH}")
if("${CONFIG_SYNA_CPU_FAMILY}" STREQUAL "cortex_m")
    set(_irq_arch "arm")
elseif("${CONFIG_SYNA_CPU_FAMILY}" STREQUAL "cortex_a")
    set(_irq_arch "arm")
elseif("${CONFIG_SYNA_CPU_FAMILY}" STREQUAL "hifi")
    set(_irq_arch "xtensa")
endif()

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/irq.c
    ${SRSDK_DIR}/arch/${_irq_arch}/${CONFIG_SYNA_CPU_FAMILY}/irq.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${SRSDK_DIR}/arch/include>
    $<INSTALL_INTERFACE:include/drivers/irq>
    $<INSTALL_INTERFACE:include/arch>
)
