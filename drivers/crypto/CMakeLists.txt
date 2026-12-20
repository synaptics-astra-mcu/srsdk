# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - crypto - CMakeLists.txt

if(CONFIG_SECLIB_ENABLED)
    add_subdirectory(seclib)
endif()

if(CONFIG_MODULE_CRYPTO_SECURE_DEVICE)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/secure_device_definition.c
    )
endif()
if(CONFIG_MODULE_CRYPTO_SAU_CFG)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/sau_cfg.c
    )
endif()
if(CONFIG_MODULE_CRYPTO_MPC_CFG)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/mpc_sie_drv.c
        ${CMAKE_CURRENT_LIST_DIR}/mpc_cfg.c
    )
endif()
if(CONFIG_MODULE_CRYPTO_PPC_CFG)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/ppc_sse300_drv.c
        ${CMAKE_CURRENT_LIST_DIR}/ppc_cfg.c
    )
endif()

if(CONFIG_MODULE_CRYPTO_BOOT_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/crypto.c
    )

    target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/drivers/crypto>
    )
endif()
