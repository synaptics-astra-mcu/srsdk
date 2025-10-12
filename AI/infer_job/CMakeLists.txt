# SRSDK - AI- Infer Job - CMakeLists.txt

if(CONFIG_MODULE_NPU_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/infer_job.cc
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
