#SRSDK Sample Applications - USB CDC RX Sample App - CMakeLists.txt

if(CONFIG_USB_CDC_RX_SAMPLE_APP_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_cdc_rx_sample_app.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()