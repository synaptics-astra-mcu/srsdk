#SRSDK - Board - SR110_EVB - CMakeLists.txt

target_sources(board PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/board.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/board/SR110_EVB>

)
