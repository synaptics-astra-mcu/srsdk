#SRSDK Drivers - usb - CMakeLists.txt

add_subdirectory(tinyusb)

if(CONFIG_MODULE_USB_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/sr100-hal-tinyusb.c
    ${CMAKE_CURRENT_LIST_DIR}/usb.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_cdc.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_dev.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_phy.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_queue.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_hid.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_descriptors.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
