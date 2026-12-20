# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(${BUILD} STREQUAL "EXAMPLE")
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/uc_hand_gesture_hid_mouse.c
        ${CMAKE_CURRENT_LIST_DIR}/main.c
        ${CMAKE_CURRENT_LIST_DIR}/infer.cc
        ${CMAKE_CURRENT_LIST_DIR}/gesture_mouse_interpreter.c
        ${CMAKE_CURRENT_LIST_DIR}/gesture_mouse_hid.c
        ${CMAKE_CURRENT_LIST_DIR}/usb_mouse_descriptors.c
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}/hw_init.c
        ${CMAKE_CURRENT_LIST_DIR}/model_hd.cc
        ${CMAKE_CURRENT_LIST_DIR}/model_320_320.cc
    )

    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}
    )
else()
    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw/${CONFIG_BOARD_UPPER}>
    )
endif()
