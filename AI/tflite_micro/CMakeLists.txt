#SRSDK - Tflite_micro - CMakeLists.txt

add_subdirectory(tensorflow)
add_subdirectory(third_party)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
