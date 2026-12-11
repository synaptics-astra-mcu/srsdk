#SRSDK - Tflite_micro - tensorflow compiler - mlir - lite - core - api -CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/error_reporter.cc
)

target_include_directories(${TARGET} PUBLIC ${CMAKE_CURRENT_LIST_DIR})