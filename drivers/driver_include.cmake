# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

if ((CONFIG_BUILD_CATEGORY STREQUAL "BOOTLOADER" OR CONFIG_BUILD_CATEGORY STREQUAL "DOWNLOADER"))
    message(STATUS "Including driver headers for ${CONFIG_BUILD_CATEGORY} build")
    target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/aon>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/cache>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/clk>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/crypto>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/dma>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/dmic>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/emmc>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/ethosu>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/ethosu_core_driver>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/gpio>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/hw_sem>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/i2c>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/i2s>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/ipc>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/irq>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/lp_sense>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/mpu>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/pinmux>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/pmu>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/pwr_mng>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/sdio>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/spi>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/timer>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/uart>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/usb/${CONFIG_TINYUSB_VERSION}>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/xspi>
            $<INSTALL_INTERFACE:include/drivers/aon>
            $<INSTALL_INTERFACE:include/drivers/cache>
            $<INSTALL_INTERFACE:include/drivers/clk>
            $<INSTALL_INTERFACE:include/drivers/crypto>
            $<INSTALL_INTERFACE:include/drivers/dma>
            $<INSTALL_INTERFACE:include/drivers/dmic>
            $<INSTALL_INTERFACE:include/drivers/emmc>
            $<INSTALL_INTERFACE:include/drivers/ethosu>
            $<INSTALL_INTERFACE:include/drivers/ethosu_core_driver>
            $<INSTALL_INTERFACE:include/drivers/gpio>
            $<INSTALL_INTERFACE:include/drivers/hw_sem>
            $<INSTALL_INTERFACE:include/drivers/i2c>
            $<INSTALL_INTERFACE:include/drivers/i2s>
            $<INSTALL_INTERFACE:include/drivers/ipc>
            $<INSTALL_INTERFACE:include/drivers/irq>
            $<INSTALL_INTERFACE:include/drivers/lp_sense>
            $<INSTALL_INTERFACE:include/drivers/mpu>
            $<INSTALL_INTERFACE:include/drivers/pinmux>
            $<INSTALL_INTERFACE:include/drivers/pmu>
            $<INSTALL_INTERFACE:include/drivers/ppu>
            $<INSTALL_INTERFACE:include/drivers/pwr_mng>
            $<INSTALL_INTERFACE:include/drivers/sdio>
            $<INSTALL_INTERFACE:include/drivers/spi>
            $<INSTALL_INTERFACE:include/drivers/timer>
            $<INSTALL_INTERFACE:include/drivers/uart>
            $<INSTALL_INTERFACE:include/drivers/usb/${CONFIG_TINYUSB_VERSION}>
            $<INSTALL_INTERFACE:include/drivers/xspi>
    )
endif()
