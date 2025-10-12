#SRSDK - AI - CMakeLists.txt

add_subdirectory(infer_job)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/tflite_micro
${CMAKE_CURRENT_LIST_DIR}/tflite_micro/third_party/flatbuffers/include
${CMAKE_CURRENT_LIST_DIR}/tflite_micro/third_party/gemmlowp
)
