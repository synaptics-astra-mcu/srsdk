target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/demosaic.c
${CMAKE_CURRENT_LIST_DIR}/pre_process.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)