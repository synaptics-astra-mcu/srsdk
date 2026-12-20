# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - usb - tinyusb - CMakeLists.txt

set(USB_HOST_API_DIR ${CMAKE_CURRENT_LIST_DIR}/../../../../utilities/host_api/usb/${CONFIG_TINYUSB_VERSION})

target_sources(drivers PRIVATE
${USB_HOST_API_DIR}/tinyusb_device.c
${USB_HOST_API_DIR}/usb.c
${USB_HOST_API_DIR}/usb_cdc.c
${USB_HOST_API_DIR}/usb_dev.c
${USB_HOST_API_DIR}/usb_phy.c
${USB_HOST_API_DIR}/usb_queue.c
${USB_HOST_API_DIR}/usb_hid.c
${USB_HOST_API_DIR}/usb_descriptors.c
)

target_sources(drivers PRIVATE
${CMAKE_CURRENT_LIST_DIR}/src/class/cdc/cdc_device.c
${CMAKE_CURRENT_LIST_DIR}/src/common/tusb_fifo.c
${CMAKE_CURRENT_LIST_DIR}/src/device/usbd.c
${CMAKE_CURRENT_LIST_DIR}/src/device/usbd_control.c
${CMAKE_CURRENT_LIST_DIR}/src/tusb.c
${CMAKE_CURRENT_LIST_DIR}/src/class/hid/hid_device.c
)

if(CONFIG_TINYUSB_IP_SYNOPSYS_DWC2)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2/dcd_dwc2.c
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2/dwc2_syna.c
    )
endif()

# Public USB interface: host_api provides "tusb_config.h"; TinyUSB provides
# "tusb.h" from the stack src path.
target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${USB_HOST_API_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
    $<INSTALL_INTERFACE:include/drivers/usb/${CONFIG_TINYUSB_VERSION}>
    $<INSTALL_INTERFACE:include/drivers/usb/tinyusb/${CONFIG_TINYUSB_VERSION}/src>
)

install(DIRECTORY
    ${USB_HOST_API_DIR}/
    DESTINATION include/drivers/usb/${CONFIG_TINYUSB_VERSION}
    FILES_MATCHING PATTERN "*.h"
)
