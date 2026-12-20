# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Common Drivers - IPC - CMakeLists.txt

if(CONFIG_MODULE_IPC_V2_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/ipc.c
    )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/drivers/ipc_v2>
    )
endif()
