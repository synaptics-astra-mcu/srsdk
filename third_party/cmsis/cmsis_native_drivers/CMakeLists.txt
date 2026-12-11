#SRSDK - CMSIS - Native Drivers - CMakeLists.txt

target_include_directories(sdk_includes INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/Native_Driver>
)
