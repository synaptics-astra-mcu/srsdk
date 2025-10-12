#SRSDK SOC - SR110 - CM55 - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/source/system_sr110_cm55.c
${CMAKE_CURRENT_LIST_DIR}/source/startup_sr110_cm55.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
${CMAKE_CURRENT_LIST_DIR}/include
${CMAKE_CURRENT_LIST_DIR}/config
)
