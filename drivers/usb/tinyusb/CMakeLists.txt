#SRSDK Drivers - usb - tinyusb - CMakeLists.txt

if(CONFIG_MODULE_USB_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/portable/synopsys/dwc2/dcd_dwc2.c
    ${CMAKE_CURRENT_LIST_DIR}/portable/synopsys/dwc2/dwc2_sr100.c
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/class/cdc/cdc_device.c
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/common/tusb_fifo.c
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/device/usbd.c
    ${CMAKE_CURRENT_LIST_DIR}//tinyusb-stack/src/device/usbd_control.c
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/tusb.c
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/class/hid/hid_device.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src
    ${CMAKE_CURRENT_LIST_DIR}/config/cdc
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/common
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/class/hid
    ${CMAKE_CURRENT_LIST_DIR}/tinyusb-stack/src/device
    )

endif()