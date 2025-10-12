#SRSDK Drivers - hw_sem - CMakeLists.txt

if(CONFIG_MODULE_HW_SEM_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/hw_sem.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    )
endif()
