# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(${BUILD} STREQUAL "EXAMPLE")
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/boot/emmc_boot.c
        ${CMAKE_CURRENT_LIST_DIR}/boot/process_bootsource.c
        ${CMAKE_CURRENT_LIST_DIR}/boot/xspi_boot.c
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}/hw_init.c
    )
    if(CONFIG_APP_SD_BOOT_ENABLED)
        target_sources(${TARGET} PRIVATE
            ${CMAKE_CURRENT_LIST_DIR}/boot/sd_boot.c
        )
    endif()
    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}
        ${CMAKE_CURRENT_LIST_DIR}/boot
    )
    set(SEC_LIB_FILES
    "${INSTALL_ROOT}/prebuilt/seclib/libs/libseclib.a"
    CACHE STRING "seclib library"
    )

    set(SEC_LIB_FILES "${SEC_LIB_FILES}" CACHE STRING "seclib library")
else()
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/sys_boot>
    )
endif()
