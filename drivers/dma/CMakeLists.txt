# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - dma - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/dma.c
)

if(CONFIG_MODULE_DMA_250_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/dma_250.c
    )
endif()

if(CONFIG_MODULE_DMA_350_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/dma_350.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/dma>
)
