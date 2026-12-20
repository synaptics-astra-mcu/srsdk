# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK Drivers - lcdc - CMakeLists.txt

target_sources(drivers PRIVATE
${CMAKE_CURRENT_LIST_DIR}/source/framequeue.c
${CMAKE_CURRENT_LIST_DIR}/lcdc.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_bcm.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_dhub.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_dhub_hal.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_fb.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_hal.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_osal.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_shm.c
${CMAKE_CURRENT_LIST_DIR}/source/lcdc_wrap.c
)

target_compile_definitions(drivers PRIVATE
    DISPLAYS
    # Frame buffer count for LCDC display driver.
    # 1 = single buffer (default), 2 = double buffering.
    # Change the value here to switch modes at compile time.
    LCDC_FB_COUNT=1
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/drivers/lcdc>
)
