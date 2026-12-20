# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# Source configuration for the Watchdog Sample Application

if(${BUILD} STREQUAL "EXAMPLE")
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/watchdog_sample_app.c
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}/hw_init.c
    )

    if(CONFIG_SECLIB_ENABLED)
        set(SEC_LIB_FILES
            "${INSTALL_ROOT}/prebuilt/seclib/libs/libseclib.a"
            CACHE STRING "seclib library"
        )

        set(SEC_LIB_FILES "${SEC_LIB_FILES}" CACHE STRING "seclib library")
    else()
        set(SEC_LIB_FILES "" CACHE STRING "seclib library")
    endif()

    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}
    )
else()
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}>
    )
endif()
