#SRSDK - Tflite_micro - Third_party - Kissfft - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/kiss_fft.c
${CMAKE_CURRENT_LIST_DIR}/tools/kiss_fftr.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
${CMAKE_CURRENT_LIST_DIR}/tools
)
