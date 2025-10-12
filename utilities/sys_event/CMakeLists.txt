#SRSDK Utilities - sys_event - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/default_event_loop.c
    ${CMAKE_CURRENT_LIST_DIR}/sys_event.c
    ${CMAKE_CURRENT_LIST_DIR}/sys_event_private.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
