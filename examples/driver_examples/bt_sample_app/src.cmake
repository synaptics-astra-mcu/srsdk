# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# Source configuration for the BT Sample Application

if(${BUILD} STREQUAL "EXAMPLE")
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/bt_sample_app.c
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}/hw_init.c
        ${SRSDK_DIR}/utilities/bt/bt_utils/bt_logger.c
    )

    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}
        ${SRSDK_DIR}/utilities/bt/bt_utils/
    )

    if(CONFIG_BUILD_MODE STREQUAL "debug")
        target_link_libraries(${TARGET} PRIVATE ${INSTALL_ROOT}/prebuilt/bt/libs/libSR110_BTA_debug.a)
    else()
        target_link_libraries(${TARGET} PRIVATE ${INSTALL_ROOT}/prebuilt/bt/libs/libSR110_BTA_release.a)
    endif()
else()
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}>
    )
endif()
