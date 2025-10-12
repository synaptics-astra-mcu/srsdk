#SRSDK Sample Applications - USB CDC TX Sample App - CMakeLists.txt

if(CONFIG_USB_CDC_TX_SAMPLE_APP_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_cdc_tx_sample_app.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
