# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Common Drivers - I2S - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/i2s_memintf.c
)

if(CONFIG_MODULE_I2S_DHUB_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/i2s_dhub.c
    )
endif()

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/i2s.c
)

if(CONFIG_MODULE_I2S_SYNA_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/i2s_syna.c
    )
endif()

if(CONFIG_MODULE_I2S_CNXT_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/i2s_cnxt.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/i2s>
)
