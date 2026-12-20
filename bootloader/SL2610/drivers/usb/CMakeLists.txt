# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SL2610 Bootloader Drivers - usb - CMakeLists.txt

add_subdirectory(tinyusb)

target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/usb.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_phy.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_platform.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_descriptors.c
)

target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)
