#SRSDK Drivers - image_proc - source - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/imgproc.c
${CMAKE_CURRENT_LIST_DIR}/imgproc_wrapper.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
