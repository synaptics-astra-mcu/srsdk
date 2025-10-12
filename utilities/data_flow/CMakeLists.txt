#SRSDK Utilities - data_flow - CMakeLists.txt

if(CONFIG_MODULE_DATA_FLOW_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/dfm_recorder.c
    ${CMAKE_CURRENT_LIST_DIR}/memblk.c
    ${CMAKE_CURRENT_LIST_DIR}/processing_elements.c
    ${CMAKE_CURRENT_LIST_DIR}/processing_pipe.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
