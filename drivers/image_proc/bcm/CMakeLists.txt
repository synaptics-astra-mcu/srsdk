#SRSDK Drivers - image_proc - bcm - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/imgproc_bcmbuf_queue.c
${CMAKE_CURRENT_LIST_DIR}/imgproc_bcmbuf.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
