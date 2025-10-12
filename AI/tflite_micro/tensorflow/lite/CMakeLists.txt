#SRSDK - Tflite_micro - Tensorflow Lite - CMakeLists.txt

add_subdirectory(core)
add_subdirectory(kernels)
add_subdirectory(micro)
add_subdirectory(schema)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
