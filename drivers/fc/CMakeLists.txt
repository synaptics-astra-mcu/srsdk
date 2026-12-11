#SRSDK Drivers - fc - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/fc.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/fc>
)
