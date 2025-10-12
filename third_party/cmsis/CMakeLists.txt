#SRSDK third_party - CMSIS - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/unity/unity_memory.c
${CMAKE_CURRENT_LIST_DIR}/unity/unity_fixture.c
${CMAKE_CURRENT_LIST_DIR}/unity/unity.c
)
target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/unity
${CMAKE_CURRENT_LIST_DIR}/core/include
${CMAKE_CURRENT_LIST_DIR}/driver/include
)