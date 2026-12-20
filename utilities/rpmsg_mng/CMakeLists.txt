# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_MODULE_RPMSG_MNG_ENABLED)
    target_sources(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/rpmsg_mng.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
)