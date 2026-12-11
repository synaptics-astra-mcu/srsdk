#SRSDK - Tflite_micro - tensorflow lite - core - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/api/flatbuffer_conversions.cc
${CMAKE_CURRENT_LIST_DIR}/api/tensor_utils.cc
${CMAKE_CURRENT_LIST_DIR}/c/common.cc
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)