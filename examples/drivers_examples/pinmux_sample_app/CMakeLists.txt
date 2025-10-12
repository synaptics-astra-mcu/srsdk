if(CONFIG_PINMUX_SAMPLE_APP)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/pinmux_sample_app.c
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/config 
    )
endif()
