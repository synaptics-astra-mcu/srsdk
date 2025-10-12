#SRSDK Utilities - host_api - service_system - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/service_system_opcodes.c
${CMAKE_CURRENT_LIST_DIR}/service_system.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)

