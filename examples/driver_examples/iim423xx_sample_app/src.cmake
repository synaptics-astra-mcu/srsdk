# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(${BUILD} STREQUAL "EXAMPLE")
    set(IIM423XX_DRIVER_DIR
        ${CMAKE_CURRENT_LIST_DIR}/Iim423xx/Iim423xx
    )

    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/iim423xx_sample_app.c
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}/hw_init.c
        ${IIM423XX_DRIVER_DIR}/Iim423xxDriver_HL.c
        ${IIM423XX_DRIVER_DIR}/Iim423xxTransport.c
        ${IIM423XX_DRIVER_DIR}/ErrorHelper.c
        ${IIM423XX_DRIVER_DIR}/Iim423xxDriver_HL_apex.c
    )

    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}
        ${IIM423XX_DRIVER_DIR}
    )
else()
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}>
    )
endif()
