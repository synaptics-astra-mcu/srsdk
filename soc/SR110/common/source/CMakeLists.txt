#SRSDK SOC - SR110 - common - source - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/sr110_device.c
${CMAKE_CURRENT_LIST_DIR}/sr110_clk.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)