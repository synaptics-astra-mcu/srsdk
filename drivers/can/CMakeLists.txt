#SRSDK SOC - SR110 - common - drivers - can - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/can.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/can>
)
