#SRSDK SOC - SR110 - common - include - registers CMakeLists.txt

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/soc/SR110/common/include/registers>
)
