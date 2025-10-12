#SRSDK Drivers - image_proc - dhub - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/imgproc_dhub_intr.c
${CMAKE_CURRENT_LIST_DIR}/imgproc_dhub_drv.c
${CMAKE_CURRENT_LIST_DIR}/imgproc_api_dhub_config.c
${CMAKE_CURRENT_LIST_DIR}/hal_dhub.c

)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
