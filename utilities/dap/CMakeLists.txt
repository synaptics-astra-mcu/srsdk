#SRSDK Utilities - dap - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/dap.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities>
)
