#SRSDK third_party - CMSIS-freertos - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/rtos2/arm/clib_arm.c
${CMAKE_CURRENT_LIST_DIR}/rtos2/os_systick.c
${CMAKE_CURRENT_LIST_DIR}/rtos2/cmsis_os2.c
${CMAKE_CURRENT_LIST_DIR}/source/timers.c
${CMAKE_CURRENT_LIST_DIR}/source/tasks.c
${CMAKE_CURRENT_LIST_DIR}/source/stream_buffer.c
${CMAKE_CURRENT_LIST_DIR}/source/queue.c
${CMAKE_CURRENT_LIST_DIR}/source/list.c
${CMAKE_CURRENT_LIST_DIR}/source/event_groups.c
${CMAKE_CURRENT_LIST_DIR}/source/croutine.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/rtos2/
${CMAKE_CURRENT_LIST_DIR}/source/include
)
