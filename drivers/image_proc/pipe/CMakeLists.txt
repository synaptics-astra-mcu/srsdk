#SRSDK Drivers - image_proc - pipe - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/imgp_ctrl_stat.c
${CMAKE_CURRENT_LIST_DIR}/imagepipe.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
