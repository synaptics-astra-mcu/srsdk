target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/nms.c
${CMAKE_CURRENT_LIST_DIR}/motion_detector.c
${CMAKE_CURRENT_LIST_DIR}/tracker_manager.c
${CMAKE_CURRENT_LIST_DIR}/post_process.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)