if(CONFIG_USB_SAMPLE_APP)
    add_subdirectory(usb_cdc_rx_sample_app)

    add_subdirectory(usb_cdc_tx_counter_sample_app)

    add_subdirectory(usb_cdc_tx_sample_app)

    add_subdirectory(usb_cdc_echo_sample_app)

    add_subdirectory(usb_cdc_camera_sensor_tx_sample_app)

    add_subdirectory(usb_cdc_image_downloader_sample_app)

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/config
    )
endif()
