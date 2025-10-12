#SRSDK Sample Applications - USB CDC Camera Sensor TX Sample App - CMakeLists.txt

if(CONFIG_USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    ${CMAKE_CURRENT_LIST_DIR}/usb_cdc_camera_sensor_tx_sample_app.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
