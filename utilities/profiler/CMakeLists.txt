#SRSDK Utilities - profiler - CMakeLists.txt

if(CONFIG_MODULE_PROFILER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_profiler.c
    ${CMAKE_CURRENT_LIST_DIR}/timer_mps3.c
    ${CMAKE_CURRENT_LIST_DIR}/Profiler.cc
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
