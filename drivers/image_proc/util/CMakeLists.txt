#SRSDK Drivers - image_proc - util - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/shm/source/imgproc_shm.c
${CMAKE_CURRENT_LIST_DIR}/rqstq/source/imgproc_rqstq.c
${CMAKE_CURRENT_LIST_DIR}/framemgmt/source/imgproc_frmq.c)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
${CMAKE_CURRENT_LIST_DIR}/include
${CMAKE_CURRENT_LIST_DIR}/shm/include
${CMAKE_CURRENT_LIST_DIR}/framemgmt/include
${CMAKE_CURRENT_LIST_DIR}/rqstq/include
)
