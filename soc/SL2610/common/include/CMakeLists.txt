#SRSDK SOC - SL2610 - common - include - CMakeLists.txt
add_subdirectory(registers)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/soc/SL2610/common/include>
)
