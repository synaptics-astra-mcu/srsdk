# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_MODULE_SYS_MNG_ENABLED)
    if(CONFIG_APP_SYSTEM_MANAGER_ENABLED)
        set(SYS_BOOT_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/../../examples/system_manager/boot")
        if(EXISTS "${SYS_BOOT_INCLUDE_DIR}/process_bootsource.h")
            target_include_directories(utilities PRIVATE
                ${SYS_BOOT_INCLUDE_DIR}
            )
        endif()
    endif()

    target_sources(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/source/sys_mng.c
        ${CMAKE_CURRENT_LIST_DIR}/source/sm_rt_module.c
        ${CMAKE_CURRENT_LIST_DIR}/source/sm_main.c
        ${CMAKE_CURRENT_LIST_DIR}/source/sm_ipc.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/utilities/sys_mng>
    $<INSTALL_INTERFACE:include/utilities/sys_mng/include>
)
