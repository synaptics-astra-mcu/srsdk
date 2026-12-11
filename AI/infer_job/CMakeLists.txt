# SRSDK - AI- Infer Job - CMakeLists.txt

target_sources(AI PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/infer_job.cc
)

target_include_directories(AI
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include/AI/infer_job>
)

target_link_libraries(AI PUBLIC sdk_includes)
