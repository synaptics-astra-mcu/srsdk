#SRSDK Utilities - syna_service - CMakeLists.txt

if(CONFIG_SYNA_SERVICE_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/fw_tasks.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
