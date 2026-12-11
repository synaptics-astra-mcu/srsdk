#SRSDK - Tflite_micro - tensorflow compiler - mlir - lite - schema - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/schema_utils.cc
)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR})