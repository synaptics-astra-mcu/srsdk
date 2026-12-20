# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_MODULE_SYS_MNG_ENABLED AND CONFIG_MODULE_LP_DISP_ENABLED)
    if(NOT CONFIG_MODULE_DISP_RPMSG_ENABLED)
        message(FATAL_ERROR "LP display requires CONFIG_MODULE_DISP_RPMSG_ENABLED=y")
    endif()

    target_sources(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/source/lp_disp.c
        ${CMAKE_CURRENT_LIST_DIR}/source/lp_disp_frame.c
        ${CMAKE_CURRENT_LIST_DIR}/source/lp_disp_lcdc.c
    )

    if(CONFIG_MODULE_DISP_RPMSG_ENABLED)
        target_sources(utilities PRIVATE
            ${CMAKE_CURRENT_LIST_DIR}/source/lp_disp_rpmsg.c
        )
        target_compile_definitions(utilities PRIVATE
            CONFIG_MODULE_DISP_RPMSG_ENABLED
        )
    endif()

    target_include_directories(utilities PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    target_compile_definitions(utilities PRIVATE
        CONFIG_MODULE_LP_DISP_ENABLED
        LCDC_FB_COUNT=1
    )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
        $<INSTALL_INTERFACE:include/utilities/lp_disp/include>
    )

    if(NOT CONFIG_MODULE_RPMSG_MNG_ENABLED)
        target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include/rpmsg>
	    $<INSTALL_INTERFACE:include/utilities/lp_disp/include/rpmsg>
        )
    endif()

endif()
